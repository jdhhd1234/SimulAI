
//#include "UtilityAI/Core/aicore.hpp"
#ifdef _WIN32
#include <windows.h>
#endif

#include <vector>
#include <string>

#include <random>
#include <sol/sol.hpp>
#include "State/state.hpp"

#include "src/main/cppGUI/gui_main.hpp"
#include "src/main/vector/vector_init.hpp"
#include "src/main/LuaBind/LuaBind.hpp"

#include "src/main/UtilityAI/Core/aicore.hpp"

void InitConsole()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

int main()
{
    InitConsole();

    std::cout << "hello World!" << std::endl;

    sol::state lua;

    LuaBinding LB;
    WorldState WS;
    Country country;
    MainImGUI MIG;
    VectorCls VC;

    VC.VectorInit(WS); //Vector Init Function
    std::cout << "[Log] Vector Init Success!" << std::endl;
    
    /*
    Military.Update(
        WS.Countries[1].Root[0].uSA.economy_lowbest.budget_balance, 
        WS.Countries[1].Root[0].uSA.economy_lowbest.budget_balance_min,
        WS.Countries[1].Root[0].uSA.economy_lowbest.budget_balance_max, 
        WS.Countries[1].Root[0].uSA.economy_lowbest.budget_balance_norm, 
        WS.Countries[1].Root[0].uSA.economy_lowbest.budget_balance_sigmoid
    );
    */
    //std::cout << "[Start] Hello Engine!" << std::endl;
    //MIG.GUIMain(WS);
    //std::cout << "[DEBUG] GUI Main Success!" << std::endl;
    //LB.BindindToLua("C:/Users/kym10/Documents/VSCodeProj/SimulAI/src/ini_fld/DebugTestINI/main.lua", WS, lua);
    return 0;
}