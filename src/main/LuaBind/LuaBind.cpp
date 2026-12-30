#include "LuaBind.hpp"

#include <sol/sol.hpp>
#include <algorithm>
#include <initializer_list>
#include <set>
#include <stdexcept>

namespace fs = std::filesystem;

namespace
{
[[noreturn]] void Fail(const std::string &where, const std::string &message)
{
    throw std::runtime_error(where + ": " + message);
}

std::string Name(const sol::object &object, const std::string &where)
{
    if (object.get_type() != sol::type::string)
        Fail(where, "name must be a string");
    const std::string name = object.as<std::string>();
    const bool valid = !name.empty() && !(name[0] >= '0' && name[0] <= '9') &&
                       std::all_of(name.begin(), name.end(), [](char c)
                                   { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'; });
    if (!valid)
        Fail(where, "'" + name + "' is not a valid name (use letters, digits, _)");
    if (name == "time")
        Fail(where, "'time' is reserved");
    return name;
}

double Number(const sol::object &object, const std::string &where)
{
    if (object.get_type() != sol::type::number)
        Fail(where, "must be a number");
    return object.as<double>();
}

std::string String(const sol::object &object, const std::string &where)
{
    if (object.get_type() != sol::type::string)
        Fail(where, "must be a string");
    return object.as<std::string>();
}

sol::table Table(const sol::object &object, const std::string &where)
{
    if (object.get_type() != sol::type::table)
        Fail(where, "must be a table");
    return object.as<sol::table>();
}

// 오타난 필드가 조용히 무시되지 않도록 허용 목록에 없으면 거부한다
void CheckFields(const sol::table &table, std::initializer_list<const char *> allowed, const std::string &where)
{
    for (const auto &[key, value] : table)
    {
        const std::string field = String(key, where + " field name");
        if (std::find(allowed.begin(), allowed.end(), field) == allowed.end())
            Fail(where, "unknown field '" + field + "'");
    }
}

Variable ReadVariable(const sol::object &object, Variable var)
{
    const std::string where = var.Id();
    if (object.get_type() == sol::type::number)
    {
        var.value = object.as<double>();
        return var;
    }
    if (object.get_type() == sol::type::string)
    {
        var.kind = VarKind::Text;
        var.text = object.as<std::string>();
        return var;
    }

    const sol::table table = Table(object, where);
    const sol::object kind = table["kind"];
    if (kind.get_type() != sol::type::string)
        Fail(where, "use Const, Stock, Flow or Aux");
    const std::string kind_name = kind.as<std::string>();

    if (kind_name == "const" || kind_name == "stock")
    {
        CheckFields(table, {"kind", "value", "min", "max", "best"}, where);
        var.kind = kind_name == "stock" ? VarKind::Stock : VarKind::Const;
        var.value = Number(table["value"], where + ".value");
    }
    else if (kind_name == "flow")
    {
        CheckFields(table, {"kind", "rate", "from", "to", "min", "max", "best"}, where);
        var.kind = VarKind::Flow;
        var.expr = String(table["rate"], where + ".rate");
        if (sol::object from = table["from"]; from.valid())
            var.from = String(from, where + ".from");
        if (sol::object to = table["to"]; to.valid())
            var.to = String(to, where + ".to");
    }
    else if (kind_name == "aux")
    {
        CheckFields(table, {"kind", "expr", "min", "max", "best"}, where);
        var.kind = VarKind::Aux;
        var.expr = String(table["expr"], where + ".expr");
    }
    else
    {
        Fail(where, "unknown kind '" + kind_name + "'");
    }

    const sol::object min = table["min"], max = table["max"], best = table["best"];
    if (min.valid() || max.valid())
    {
        var.min = Number(min, where + ".min");
        var.max = Number(max, where + ".max");
        if (!(*var.min < *var.max))
            Fail(where, "min must be less than max");
    }
    if (best.valid())
    {
        var.best = String(best, where + ".best");
        if (var.best != "high" && var.best != "low")
            Fail(where, "best must be \"high\" or \"low\"");
    }
    return var;
}

void RunFile(sol::state &lua, const fs::path &path)
{
    // text 모드만 허용: 조작된 Lua 바이트코드는 프로세스를 망가뜨릴 수 있다
    auto result = lua.safe_script_file(path.string(), sol::script_pass_on_error, sol::load_mode::text);
    if (!result.valid())
    {
        const sol::error error = result;
        throw std::runtime_error(error.what());
    }
}
}

WorldState LuaBinding::LoadMod(const fs::path &mod_dir)
{
    const fs::path root = fs::weakly_canonical(mod_dir);
    if (!fs::is_regular_file(root / "main.lua"))
        throw std::runtime_error("main.lua not found in " + root.string());

    WorldState world;
    std::map<std::string, Variable> variables; // 같은 이름은 나중 정의가 이긴다
    std::map<std::string, Action> actions;
    std::set<fs::path> included;

    // 모드는 남이 만든 코드일 수 있다: 파일, OS, 네이티브 모듈 접근을 주지 않는다
    sol::state lua;
    lua.open_libraries(sol::lib::base, sol::lib::string, sol::lib::table, sol::lib::math);
    for (const char *name : {"dofile", "loadfile", "load", "loadstring"})
        lua[name] = sol::lua_nil;

    lua.set_function("Include", [&](const std::string &name)
    {
        const fs::path path = fs::weakly_canonical(root / (name + ".lua"));
        const fs::path relative = path.lexically_relative(root);
        if (relative.empty() || *relative.begin() == "..")
            Fail("Include", "'" + name + "' is outside the mod folder");
        if (included.insert(path).second)
            RunFile(lua, path);
    });

    for (const auto &[function, kind] : {std::pair{"Const", "const"}, {"Stock", "stock"}, {"Flow", "flow"}, {"Aux", "aux"}})
    {
        lua.set_function(function, [kind = std::string(kind)](sol::table table)
        {
            table["kind"] = kind;
            return table;
        });
    }

    lua.set_function("Simulation", [&](sol::table table)
    {
        CheckFields(table, {"time_unit", "steps_per_turn"}, "Simulation");
        if (sol::object unit = table["time_unit"]; unit.valid())
            world.time_unit = String(unit, "Simulation.time_unit");
        if (sol::object steps = table["steps_per_turn"]; steps.valid())
        {
            const double number = Number(steps, "Simulation.steps_per_turn");
            if (!(number >= 1 && number <= 10000) || number != static_cast<int>(number))
                Fail("Simulation.steps_per_turn", "must be a whole number from 1 to 10000");
            world.steps_per_turn = static_cast<int>(number);
        }
    });

    // Country "USA" { group = { key = ... } }
    lua.set_function("Country", [&](sol::object country_name)
    {
        const std::string country = Name(country_name, "Country");
        return sol::as_function([&variables, country](sol::table groups)
        {
            for (const auto &[group_key, group_value] : groups)
            {
                const std::string group = Name(group_key, country);
                for (const auto &[key, value] : Table(group_value, country + "." + group))
                {
                    Variable var;
                    var.country = country;
                    var.group = group;
                    var.key = Name(key, country + "." + group);
                    variables[var.Id()] = ReadVariable(value, var);
                }
            }
        });
    });

    // Actions "USA" { TaxCut = { key = number } }
    lua.set_function("Actions", [&](sol::object country_name)
    {
        const std::string country = Name(country_name, "Actions");
        return sol::as_function([&actions, country](sol::table list)
        {
            for (const auto &[action_key, action_value] : list)
            {
                Action action{country, Name(action_key, "Actions " + country), {}};
                const std::string where = country + "." + action.name;
                for (const auto &[key, value] : Table(action_value, where))
                {
                    const std::string param = Name(key, where);
                    action.params[param] = Number(value, where + "." + param);
                }
                actions[where] = std::move(action);
            }
        });
    });

    RunFile(lua, root / "main.lua");

    for (auto &[id, var] : variables)
        world.Variables.push_back(std::move(var));
    for (auto &[id, action] : actions)
        world.Actions.push_back(std::move(action));
    return world;
}
