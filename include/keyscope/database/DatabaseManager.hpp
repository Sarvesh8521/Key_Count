#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <sqlite3.h>
#include <string>

namespace keyscope::database {

class DatabaseManager {
public:
    DatabaseManager() = default;
    explicit DatabaseManager(std::filesystem::path databasePath);
    ~DatabaseManager();

    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    DatabaseManager(DatabaseManager&& other) noexcept;
    DatabaseManager& operator=(DatabaseManager&& other) noexcept;

    void open();
    void close() noexcept;
    void execute(const std::string& sql);
    void transaction(const std::function<void()>& work);

    [[nodiscard]] sqlite3* handle() const noexcept { return db_; }
    [[nodiscard]] const std::filesystem::path& path() const noexcept { return databasePath_; }

private:
    std::filesystem::path databasePath_;
    sqlite3* db_ = nullptr;
};

class Statement {
public:
    Statement(sqlite3* db, const std::string& sql);
    ~Statement();

    Statement(const Statement&) = delete;
    Statement& operator=(const Statement&) = delete;

    void bind(int index, const std::string& value);
    void bind(int index, std::int64_t value);
    void bindNull(int index);
    [[nodiscard]] bool step();
    void reset();

    [[nodiscard]] std::int64_t columnInt64(int index) const;
    [[nodiscard]] int columnInt(int index) const;
    [[nodiscard]] std::string columnText(int index) const;

private:
    sqlite3_stmt* statement_ = nullptr;
};

} // namespace keyscope::database
