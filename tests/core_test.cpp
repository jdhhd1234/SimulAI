#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>

#include "src/main/Core/engine.hpp"
#include "src/main/Database/database.hpp"
#include "src/main/LuaBind/LuaBind.hpp"

namespace fs = std::filesystem;

static int failures = 0;

static void Check(bool ok, const std::string &what)
{
    if (!ok)
    {
        ++failures;
        std::cerr << "FAIL: " << what << std::endl;
    }
}

static void Near(double actual, double expected, const std::string &what)
{
    Check(std::abs(actual - expected) <= 1e-9 * std::fmax(1.0, std::abs(expected)),
          what + ": " + std::to_string(actual) + " != " + std::to_string(expected));
}

static void Throws(const std::function<void()> &run, const std::string &part)
{
    try { run(); }
    catch (const std::exception &e)
    {
        Check(std::string(e.what()).find(part) != std::string::npos, "expected '" + part + "', got: " + e.what());
        return;
    }
    Check(false, "expected an error: " + part);
}

static const Variable &Find(const WorldState &world, const std::string &id)
{
    for (const Variable &v : world.Variables)
        if (v.Id() == id)
            return v;
    throw std::runtime_error("test: no variable " + id);
}

static double Eval(const std::string &source)
{
    return Expression::Parse(source, [](const std::string &n) -> size_t { throw std::runtime_error("unknown " + n); }).Eval({}, 3.0);
}

static void TestExpression()
{
    Near(Eval("1 + 2 * 3"), 7, "precedence");
    Near(Eval("10 - 4 - 3"), 3, "left associative");
    Near(Eval("-2 ^ 2"), -4, "unary below power");
    Near(Eval("2 ^ 3 ^ 2"), 512, "power right associative");
    Near(Eval("2 ^ -1"), 0.5, "negative exponent");
    Near(Eval("(1 + 2) * 1.5e2"), 450, "parentheses, exponent");
    Near(Eval("if(time >= 3, 10, 20)"), 10, "if, time");
    Near(Eval("if(time < 3, 10, 20)"), 20, "if false");
    Near(Eval("clamp(5, 0, 2) + min(1, 2) + max(1, 2)"), 5, "functions");
    Near(Eval("sigmoid(0)"), 0.5, "sigmoid");
    Throws([] { Eval("1 +"); }, "unexpected end");
    Throws([] { Eval("1 2"); }, "unexpected '2'");
    Throws([] { Eval("min(1)"); }, "expected ','");
    Throws([] { Eval("foo(1)"); }, "unknown function");
    Throws([] { Eval(std::string(5000, '(')); }, "nested too deeply");
    Throws([] { Eval(std::string(5000, '-') + "1"); }, "nested too deeply");
}

struct TempDir
{
    fs::path path = fs::temp_directory_path() / "simulai_core_test";
    TempDir() { fs::remove_all(path); fs::create_directories(path); }
    ~TempDir() { std::error_code ignored; fs::remove_all(path, ignored); }
};

static WorldState LoadLua(const fs::path &dir, const std::string &code)
{
    std::ofstream(dir / "main.lua") << code;
    return LuaBinding::LoadMod(dir);
}

static void TestDynamics(const fs::path &dir)
{
    WorldState world = LoadLua(dir, R"(
        Simulation { steps_per_turn = 4 }
        Country "A" { g = {
            money = Stock { value = 100 }, r = 0.1,
            interest = Flow { to = "money", rate = "money * r" },
            left = Stock { value = 60 }, right = Stock { value = 0 },
            move = Flow { from = "left", to = "right", rate = "left * half" },
            a_total = Aux { expr = "z_double / 2" },
            z_double = Aux { expr = "(left + right) * 2" },
            half = 0.5,
        } }
        Country "B" { g = { copy = Aux { expr = "A.g.money" } } })");
    Engine engine(world);
    Near(Find(world, "A.g.a_total").value, 60, "aux order at turn 0");
    for (int i = 0; i < 3; ++i)
        engine.RunTurn();
    Near(Find(world, "A.g.money").value, 100 * std::pow(1 + 0.1 / 4, 12), "Euler growth");
    Near(Find(world, "A.g.left").value, 60 * std::pow(1 - 0.5 / 4, 12), "Euler decay");
    Near(Find(world, "A.g.a_total").value, 60, "flow conserves total");
    Near(Find(world, "B.g.copy").value, Find(world, "A.g.money").value, "cross-country reference");
    Check(world.turn == 3, "turn count");
}

static void TestModErrors(const fs::path &dir)
{
    const auto run = [&](const std::string &body)
    {
        WorldState world = LoadLua(dir, "Country 'A' { g = { " + body + " } }");
        Engine engine(world);
        for (int i = 0; i < 2000; ++i)
            engine.RunTurn();
    };
    Throws([&] { run("x = Aux { expr = 'y' }, y = Aux { expr = 'x' }"); }, "circular");
    Throws([&] { run("x = Aux { expr = 'nope' }"); }, "unknown variable 'nope'");
    Throws([&] { run("s = 'text', x = Aux { expr = 's' }"); }, "is text");
    Throws([&] { run("c = 1, f = Flow { to = 'c', rate = '1' }"); }, "not a Stock");
    Throws([&] { run("f = Flow { rate = '1' }"); }, "needs 'from' or 'to'");
    Throws([&] { run("x = Aux { expr = '1 / 0' }"); }, "A.g.x is not a finite");
    Throws([&] { run("s = Stock { value = 1 }, f = Flow { to = 's', rate = 's * 9' }"); }, "not a finite");
    Throws([&] { run("s = Stock { valeu = 1 }"); }, "unknown field 'valeu'");
    Throws([&] { run("s = Stock { value = 1, min = 0 }"); }, "max: must be a number");
    Throws([&] { run("s = { value = 1 }"); }, "use Const, Stock");
    Throws([&] { LoadLua(dir, "Include '../secret'"); }, "outside the mod folder");
    Throws([&] { LoadLua(dir, "io.open('x')"); }, "io");
    Throws([&] { LoadLua(dir, "load('return 1')"); }, "load");
    Throws([&] { LoadLua(dir, "Simulation { steps_per_turn = 0 }"); }, "steps_per_turn");
}

static void TestBaseModAndDatabase(const fs::path &dir)
{
    const WorldState source = LuaBinding::LoadMod(SIMULAI_BASE_MOD);
    const fs::path file = dir / "world.db";
    WorldState world;
    {
        Database db(file);
        Throws([&] { db.Load(); }, "run 'build' first");
        db.Save(source);
        db.Save(source); // 다시 빌드해도 된다
        world = db.Load();
    }
    Check(world.Variables.size() == source.Variables.size() && world.Actions.size() == source.Actions.size(), "round trip size");
    for (size_t i = 0; i < source.Variables.size(); ++i)
    {
        const Variable &a = source.Variables[i], &b = world.Variables[i];
        Check(a.Id() == b.Id() && a.kind == b.kind && a.value == b.value && a.text == b.text && a.min == b.min && a.max == b.max &&
                  a.best == b.best && a.expr == b.expr && a.from == b.from && a.to == b.to, "round trip " + a.Id());
    }
    for (size_t i = 0; i < source.Actions.size(); ++i)
        Check(source.Actions[i].name == world.Actions[i].name && source.Actions[i].params == world.Actions[i].params, "round trip action");

    Engine engine(world);
    // 계산으로 바뀐 지표가 원래 통계와 맞는지 확인
    Check(std::abs(Find(world, "USA.economy.unemployment_rate").value - 4.0) < 0.01, "unemployment 4.00%");
    Check(std::abs(Find(world, "USA.economy.gdp_per_capita").value - 85380) < 50, "gdp per capita 85380");
    Check(std::abs(Find(world, "USA.economy.budget_balance").value / -1.83e12 - 1) < 0.001, "budget balance -1.83T");
    Near(Find(world, "USA.economy.trade_balance").value, -919e9, "trade balance");

    for (int i = 0; i < 600; ++i)
        engine.RunTurn();
    const double unemployment = Find(world, "USA.economy.unemployment_rate").value;
    const double inflation = Find(world, "USA.economy.inflation_rate").value;
    Check(unemployment > 2 && unemployment < 8, "50 years: unemployment stable, got " + std::to_string(unemployment));
    Check(inflation > 0 && inflation < 5, "50 years: inflation stable, got " + std::to_string(inflation));

    std::ofstream(dir / "other.db") << "this is not a database, it is some other important file........................................................";
    Throws([&] { Database other(dir / "other.db"); }, "not a database");
}

int main()
{
    try
    {
        TempDir temp;
        TestExpression();
        TestDynamics(temp.path);
        TestModErrors(temp.path);
        TestBaseModAndDatabase(temp.path);
    }
    catch (const std::exception &e)
    {
        std::cerr << "FAIL: unexpected error: " << e.what() << std::endl;
        return 1;
    }
    std::cout << (failures ? "FAILED" : "OK") << std::endl;
    return failures ? 1 : 0;
}
