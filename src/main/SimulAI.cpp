#ifdef _WIN32
#include <windows.h>
#endif

#include <charconv>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "src/main/Core/engine.hpp"
#include "src/main/Database/database.hpp"
#include "src/main/LuaBind/LuaBind.hpp"
#include "src/main/State/state.hpp"
#include "src/main/cppGUI/gui_main.hpp"

void InitConsole()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

void Build(const std::string &mod_dir, const std::string &db_path)
{
    WorldState world = LuaBinding::LoadMod(mod_dir);
    WorldState check = world;
    Engine engine(check); // 잘못된 수식은 DB에 쓰기 전에 걸러낸다
    Database(db_path).Save(world);
    std::cout << "[Build] " << world.Variables.size() << " variables, " << world.Actions.size()
              << " actions -> " << db_path << std::endl;
}

void RequireFile(const std::string &db_path)
{
    if (!std::filesystem::exists(db_path)) // sqlite는 없는 파일을 새로 만들어 버린다
        throw std::runtime_error("file not found: " + db_path);
}

// 항상 초기 상태(0턴)부터 다시 시작한다
void Run(const std::string &db_path, int turns)
{
    RequireFile(db_path);
    Database db(db_path);
    WorldState world = db.Load();
    Engine engine(world);
    const std::vector<Variable> start = world.Variables;

    db.Begin();
    db.ClearHistory();
    db.AppendHistory(world);
    for (int i = 0; i < turns; ++i)
    {
        engine.RunTurn();
        db.AppendHistory(world);
    }
    db.Commit();

    std::printf("[Run] %d %s(s)\n%-40s %18s %18s\n", turns, world.time_unit.c_str(), "variable", "start", "end");
    for (size_t i = 0; i < start.size(); ++i)
    {
        if (start[i].kind != VarKind::Const && start[i].kind != VarKind::Text)
            std::printf("%-40s %18.8g %18.8g\n", start[i].Id().c_str(), start[i].value, world.Variables[i].value);
    }
}

void Gui(const std::string &db_path)
{
    RequireFile(db_path);
    WorldState world = Database(db_path).Load();
    Engine engine(world);
    MainImGUI().GUIMain(world, engine);
}

int ParseTurns(const std::string &text)
{
    int turns = 0;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), turns);
    if (error != std::errc() || end != text.data() + text.size() || turns < 0)
        throw std::runtime_error("turns must be a whole number, 0 or more: " + text);
    return turns;
}

int main(int argc, char **argv)
{
    InitConsole();
    const std::vector<std::string> args(argv + 1, argv + argc);

    try
    {
        if (args.empty())
        {
            Build(SIMULAI_BASE_MOD, "world.db");
            Run("world.db", 24);
        }
        else if (args.size() == 3 && args[0] == "build")
            Build(args[1], args[2]);
        else if (args.size() == 3 && args[0] == "run")
            Run(args[1], ParseTurns(args[2]));
        else if (args.size() == 2 && args[0] == "gui")
            Gui(args[1]);
        else
        {
            std::cerr << "Usage:\n"
                         "  SimulAI                          build mods/base, run 24 turns\n"
                         "  SimulAI build <mod_dir> <db>     Lua -> sqlite3\n"
                         "  SimulAI run <db> <turns>         simulate, save history\n"
                         "  SimulAI gui <db>                 state viewer\n";
            return 2;
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "[Error] " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
