#include "database.hpp"

#include <sqlite3.h>
#include <iterator>
#include <stdexcept>

namespace
{
constexpr int ApplicationId = 0x53494D41; // "SIMA"
constexpr int SchemaVersion = 1;

const char *const KindNames[] = {"const", "stock", "flow", "aux", "text"}; // VarKind 순서

[[noreturn]] void Fail(sqlite3 *db)
{
    throw std::runtime_error(std::string("database: ") + sqlite3_errmsg(db));
}

class Statement
{
public:
    Statement(sqlite3 *db, const char *sql) : db(db)
    {
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
            Fail(db);
    }
    ~Statement() { sqlite3_finalize(stmt); }
    Statement(const Statement &) = delete;
    Statement &operator=(const Statement &) = delete;

    void Bind(int i, double v) { Check(sqlite3_bind_double(stmt, i, v)); }
    void Bind(int i, int v) { Check(sqlite3_bind_int(stmt, i, v)); }
    void Bind(int i, const std::string &v)
    {
        Check(sqlite3_bind_text(stmt, i, v.c_str(), static_cast<int>(v.size()), SQLITE_TRANSIENT));
    }
    void Bind(int i, const std::optional<double> &v)
    {
        if (v)
            Bind(i, *v);
        else
            Check(sqlite3_bind_null(stmt, i));
    }

    bool Step()
    {
        const int result = sqlite3_step(stmt);
        if (result != SQLITE_ROW && result != SQLITE_DONE)
            Fail(db);
        return result == SQLITE_ROW;
    }
    void Run()
    {
        Step();
        Check(sqlite3_reset(stmt));
    }

    int Int(int c) { return sqlite3_column_int(stmt, c); }
    double Double(int c) { return sqlite3_column_double(stmt, c); }
    std::string Text(int c)
    {
        const unsigned char *text = sqlite3_column_text(stmt, c);
        return text ? reinterpret_cast<const char *>(text) : "";
    }
    std::optional<double> Optional(int c)
    {
        if (sqlite3_column_type(stmt, c) == SQLITE_NULL)
            return std::nullopt;
        return Double(c);
    }

private:
    void Check(int result)
    {
        if (result != SQLITE_OK)
            Fail(db);
    }
    sqlite3 *db;
    sqlite3_stmt *stmt = nullptr;
};

VarKind KindFromName(const std::string &name)
{
    for (size_t i = 0; i < std::size(KindNames); ++i)
        if (name == KindNames[i])
            return static_cast<VarKind>(i);
    throw std::runtime_error("database: unknown variable kind '" + name + "'");
}
}

Database::Database(const std::filesystem::path &path)
{
    const auto utf8 = path.u8string(); // /Zc:char8_t-면 std::string, 아니면 std::u8string
    try
    {
        if (sqlite3_open(reinterpret_cast<const char *>(utf8.c_str()), &db) != SQLITE_OK)
            Fail(db);
        // 다른 프로그램의 DB를 실수로 덮어쓰지 않는다
        if (QueryInt("PRAGMA application_id") != ApplicationId && QueryInt("SELECT count(*) FROM sqlite_master") > 0)
            throw std::runtime_error("database: not a SimulAI file: " + path.string());
    }
    catch (...)
    {
        sqlite3_close(db);
        throw;
    }
}

Database::~Database()
{
    sqlite3_close(db); // 열린 트랜잭션은 자동으로 롤백된다
}

void Database::Exec(const char *sql)
{
    if (sqlite3_exec(db, sql, nullptr, nullptr, nullptr) != SQLITE_OK)
        Fail(db);
}

int Database::QueryInt(const char *sql)
{
    Statement query(db, sql);
    return query.Step() ? query.Int(0) : 0;
}

void Database::Begin() { Exec("BEGIN IMMEDIATE"); }
void Database::Commit() { Exec("COMMIT"); }

void Database::Save(const WorldState &world)
{
    Begin();
    try
    {
        Exec(R"sql(
            DROP TABLE IF EXISTS history;
            DROP TABLE IF EXISTS action_param;
            DROP TABLE IF EXISTS action;
            DROP TABLE IF EXISTS variable;
            DROP TABLE IF EXISTS simulation;
            CREATE TABLE simulation (time_unit TEXT NOT NULL, steps_per_turn INTEGER NOT NULL);
            CREATE TABLE variable (
                id INTEGER PRIMARY KEY,
                country TEXT NOT NULL, grp TEXT NOT NULL, key TEXT NOT NULL,
                kind TEXT NOT NULL, value REAL NOT NULL, text TEXT NOT NULL,
                min REAL, max REAL, best TEXT NOT NULL,
                expr TEXT NOT NULL, flow_from TEXT NOT NULL, flow_to TEXT NOT NULL,
                UNIQUE (country, grp, key)
            );
            CREATE TABLE action (id INTEGER PRIMARY KEY, country TEXT NOT NULL, name TEXT NOT NULL, UNIQUE (country, name));
            CREATE TABLE action_param (
                action_id INTEGER NOT NULL REFERENCES action(id), key TEXT NOT NULL, value REAL NOT NULL,
                PRIMARY KEY (action_id, key)
            );
            CREATE TABLE history (
                turn INTEGER NOT NULL, variable_id INTEGER NOT NULL REFERENCES variable(id), value REAL NOT NULL,
                PRIMARY KEY (turn, variable_id)
            ) WITHOUT ROWID;
        )sql");
        Exec(("PRAGMA application_id = " + std::to_string(ApplicationId)).c_str());
        Exec(("PRAGMA user_version = " + std::to_string(SchemaVersion)).c_str());

        Statement simulation(db, "INSERT INTO simulation VALUES (?, ?)");
        simulation.Bind(1, world.time_unit);
        simulation.Bind(2, world.steps_per_turn);
        simulation.Run();

        Statement variable(db, "INSERT INTO variable VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)");
        for (size_t i = 0; i < world.Variables.size(); ++i)
        {
            const Variable &v = world.Variables[i];
            variable.Bind(1, static_cast<int>(i));
            variable.Bind(2, v.country);
            variable.Bind(3, v.group);
            variable.Bind(4, v.key);
            variable.Bind(5, std::string(KindNames[static_cast<int>(v.kind)]));
            variable.Bind(6, v.value);
            variable.Bind(7, v.text);
            variable.Bind(8, v.min);
            variable.Bind(9, v.max);
            variable.Bind(10, v.best);
            variable.Bind(11, v.expr);
            variable.Bind(12, v.from);
            variable.Bind(13, v.to);
            variable.Run();
        }

        Statement action(db, "INSERT INTO action VALUES (?, ?, ?)");
        Statement param(db, "INSERT INTO action_param VALUES (?, ?, ?)");
        for (size_t i = 0; i < world.Actions.size(); ++i)
        {
            action.Bind(1, static_cast<int>(i));
            action.Bind(2, world.Actions[i].country);
            action.Bind(3, world.Actions[i].name);
            action.Run();
            for (const auto &[key, value] : world.Actions[i].params)
            {
                param.Bind(1, static_cast<int>(i));
                param.Bind(2, key);
                param.Bind(3, value);
                param.Run();
            }
        }
        Commit();
    }
    catch (...)
    {
        sqlite3_exec(db, "ROLLBACK", nullptr, nullptr, nullptr);
        throw;
    }
}

WorldState Database::Load()
{
    if (QueryInt("PRAGMA application_id") != ApplicationId)
        throw std::runtime_error("database: empty, run 'build' first");
    if (QueryInt("PRAGMA user_version") != SchemaVersion)
        throw std::runtime_error("database: different schema version, run 'build' again");

    WorldState world;
    Statement simulation(db, "SELECT time_unit, steps_per_turn FROM simulation");
    if (!simulation.Step())
        throw std::runtime_error("database: missing simulation settings");
    world.time_unit = simulation.Text(0);
    world.steps_per_turn = simulation.Int(1);

    // AppendHistory가 벡터 위치를 variable.id로 쓰므로 순서가 같아야 한다
    Statement variable(db, "SELECT id, country, grp, key, kind, value, text, min, max, best, expr, flow_from, flow_to FROM variable ORDER BY id");
    while (variable.Step())
    {
        if (variable.Int(0) != static_cast<int>(world.Variables.size()))
            throw std::runtime_error("database: variable ids are not continuous");
        Variable v;
        v.country = variable.Text(1);
        v.group = variable.Text(2);
        v.key = variable.Text(3);
        v.kind = KindFromName(variable.Text(4));
        v.value = variable.Double(5);
        v.text = variable.Text(6);
        v.min = variable.Optional(7);
        v.max = variable.Optional(8);
        v.best = variable.Text(9);
        v.expr = variable.Text(10);
        v.from = variable.Text(11);
        v.to = variable.Text(12);
        world.Variables.push_back(std::move(v));
    }

    Statement action(db, "SELECT a.id, a.country, a.name, p.key, p.value FROM action a LEFT JOIN action_param p ON p.action_id = a.id ORDER BY a.id, p.key");
    int last_id = -1;
    while (action.Step())
    {
        if (action.Int(0) != last_id)
        {
            last_id = action.Int(0);
            world.Actions.push_back({action.Text(1), action.Text(2), {}});
        }
        if (const std::string key = action.Text(3); !key.empty())
            world.Actions.back().params[key] = action.Double(4);
    }
    return world;
}

void Database::ClearHistory() { Exec("DELETE FROM history"); }

void Database::AppendHistory(const WorldState &world)
{
    Statement insert(db, "INSERT INTO history VALUES (?, ?, ?)");
    for (size_t i = 0; i < world.Variables.size(); ++i)
    {
        const VarKind kind = world.Variables[i].kind;
        if (kind == VarKind::Const || kind == VarKind::Text)
            continue;
        insert.Bind(1, world.turn);
        insert.Bind(2, static_cast<int>(i));
        insert.Bind(3, world.Variables[i].value);
        insert.Run();
    }
}
