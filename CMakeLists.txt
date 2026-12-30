cmake_minimum_required(VERSION 3.10.0)
project(SimulAI VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB LUA_SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/external/Lua/*.c
)

list(REMOVE_ITEM LUA_SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/external/Lua/lua.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/external/Lua/luac.c
)

add_library(lua_lib STATIC ${LUA_SRC})

target_include_directories(lua_lib PUBLIC 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/external/Lua"
)

include(FetchContent)
if (POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
FetchContent_Declare(
    sqlite3
    URL https://www.sqlite.org/2025/sqlite-amalgamation-3500400.zip
    URL_HASH SHA256=1d3049dd0f830a025a53105fc79fd2ab9431aea99e137809d064d8ee8356b032
)
FetchContent_MakeAvailable(sqlite3)

add_library(sqlite3_lib STATIC ${sqlite3_SOURCE_DIR}/sqlite3.c)
target_include_directories(sqlite3_lib PUBLIC ${sqlite3_SOURCE_DIR})
target_compile_definitions(sqlite3_lib PRIVATE SQLITE_OMIT_LOAD_EXTENSION SQLITE_THREADSAFE=0)

# GUI가 필요 없는 엔진 부분. 실행 파일과 테스트가 함께 쓴다
add_library(simulai_core STATIC
    src/main/Core/engine.cpp
    src/main/Core/expression.cpp
    src/main/Database/database.cpp
    src/main/LuaBind/LuaBind.cpp
)
target_include_directories(simulai_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/external
)
target_link_libraries(simulai_core PUBLIC lua_lib sqlite3_lib)
target_compile_definitions(simulai_core PUBLIC
    SOL_ALL_SAFETIES_ON=1
    SOL_PRINT_ERRORS=0 # 오류는 main이 한 번만 출력한다
    SIMULAI_BASE_MOD="${CMAKE_CURRENT_SOURCE_DIR}/mods/base"
)
if (MSVC)
    target_compile_options(simulai_core PUBLIC
        /utf-8
        /bigobj
        /Zc:char8_t-
    )
endif()

enable_testing()
add_executable(core_test tests/core_test.cpp)
target_link_libraries(core_test PRIVATE simulai_core)
add_test(NAME core_test COMMAND core_test)

add_executable(${PROJECT_NAME}
    "src/main/SimulAI.cpp"
    "src/main/SimulAI.hpp"
    "src/main/cppGUI/gui_main.cpp"
    "src/main/cppGUI/gui_main.hpp"
    "src/main/cppGUI/WorldStateLoader.cpp"
    "src/opengl_setting/glad/src/glad.c"
    src/main/UtilityAI/Core/utilityCore.cpp
    src/main/UtilityAI/Core/utilityCore.hpp
)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4 # 2026년 기준 최신 안정 버전
)
# GLFW 자체 내부 빌드 옵션 조정 (문서/테스트 빌드 제외로 속도 업)
set(GLFW_BUILD_DOCS OFF CACHE INTERNAL "")
set(GLFW_BUILD_TESTS OFF CACHE INTERNAL "")
set(GLFW_BUILD_EXAMPLES OFF CACHE INTERNAL "")
FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        docking # 가로/세로 도킹 윈도우 기능을 위해 docking 브랜치 추천
)
FetchContent_MakeAvailable(imgui)

target_sources(${PROJECT_NAME} PRIVATE
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    # 백엔드 소스 파일 추가 (GLFW + OpenGL3 예시)
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    src/opengl_setting/glad/include              # 본인의 GLAD 헤더 등이 들어있는 폴더
    ${imgui_SOURCE_DIR}       # ImGui 핵심 헤더 경로
    ${imgui_SOURCE_DIR}/backends # ImGui 백엔드 헤더 경로
)

if(WIN32)
    set(OPENGL_LIBRARY opengl32)
else()
    set(OPENGL_LIBRARY GL)
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE simulai_core)

target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    ${OPENGL_LIBRARY}
)


set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/src"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/src"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/src"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
