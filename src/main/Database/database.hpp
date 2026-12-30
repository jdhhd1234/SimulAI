#pragma once
#include <filesystem>
#include <string>
#include "src/main/State/state.hpp"

struct sqlite3;

// world.db (sqlite3). 실패하면 std::runtime_error
class Database
{
public:
    explicit Database(const std::filesystem::path &path);
    ~Database();
    Database(const Database &) = delete;
    Database &operator=(const Database &) = delete;

    void Save(const WorldState &world); // 기존 모델과 기록을 모두 교체한다
    WorldState Load();

    void Begin();
    void Commit();
    void ClearHistory();
    void AppendHistory(const WorldState &world);

private:
    void Exec(const char *sql);
    int QueryInt(const char *sql);

    sqlite3 *db = nullptr;
};
