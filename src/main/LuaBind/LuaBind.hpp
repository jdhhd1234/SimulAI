#pragma once
#include <filesystem>
#include "src/main/State/state.hpp"

// Lua 모드 폴더의 main.lua를 실행해 모델 정의를 읽는다. Lua는 정의만 하고 시뮬레이션 중에는 실행되지 않는다.
// 모드에 오류가 있으면 std::runtime_error
class LuaBinding
{
public:
    static WorldState LoadMod(const std::filesystem::path &mod_dir);
};
