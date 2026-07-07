#include "keyscope/database/DatabaseManager.hpp"
#include "keyscope/utils/Error.hpp"

#include <filesystem>
#include <utility>

namespace keyscope::database {
namespace {

[[nodiscard]] std::string sqliteError(sqlite3* db)
{
    return db ? sqlite3_errmsg(db) : "SQLite handle is null";
}

} // namespace

DatabaseManager::DatabaseManager(std::filesystem::path databasePath)
    : databasePath_(std::move(databasePath))
{
}

DatabaseManager::~DatabaseManager()
{
    close();
}

DatabaseManager::DatabaseManager(DatabaseManager&& other) noexcept
    : databasePath_(std::move(other.databasePath_))
    , db_(std::exchange(other.db_, nullptr))
{
}

DatabaseManager& DatabaseManager::operator=(DatabaseManager&& other) noexcept
{
    if (this != &other) {
        close();
        databasePath_ = std::move(other.databasePath_);
        db_ = std::exchange(other.db_, nullptr);
    }
    return *this;
}

void DatabaseManager::open()
{
    if (db_ != nullptr) {
        return;
    }

    if (!databasePath_.parent_path().empty()) {
        std::filesystem::create_directories(databasePath_.parent_path());
    }
    if (sqlite3_open_v2(databasePath_.string().c_str(), &db_, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX, nullptr)
        != SQLITE_OK) {
        const auto message = sqliteError(db_);
        close();
        throw utils::KeyScopeError("Unable to open SQLite database: " + message);
    }

    execute("PRAGMA foreign_keys = ON;");
    execute("PRAGMA journal_mode = WAL;");
    execute("PRAGMA synchronous = NORMAL;");
}

void DatabaseManager::close() noexcept
{
    if (db_ != nullptr) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
}

void DatabaseManager::execute(const std::string& sql)
{
    char* error = nullptr;
    if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &error) != SQLITE_OK) {
        std::string message = error != nullptr ? error : sqliteError(db_);
        sqlite3_free(error);
        throw utils::KeyScopeError("SQLite execute failed: " + message);
    }
}

void DatabaseManager::transaction(const std::function<void()>& work)
{
    execute("BEGIN IMMEDIATE TRANSACTION;");
    try {
        work();
        execute("COMMIT;");
    } catch (...) {
        execute("ROLLBACK;");
        throw;
    }
}

Statement::Statement(sqlite3* db, const std::string& sql)
{
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &statement_, nullptr) != SQLITE_OK) {
        throw utils::KeyScopeError("SQLite prepare failed: " + sqliteError(db));
    }
}

Statement::~Statement()
{
    sqlite3_finalize(statement_);
}

void Statement::bind(const int index, const std::string& value)
{
    if (sqlite3_bind_text(statement_, index, value.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK) {
        throw utils::KeyScopeError("SQLite text bind failed");
    }
}

void Statement::bind(const int index, const std::int64_t value)
{
    if (sqlite3_bind_int64(statement_, index, value) != SQLITE_OK) {
        throw utils::KeyScopeError("SQLite integer bind failed");
    }
}

void Statement::bindNull(const int index)
{
    if (sqlite3_bind_null(statement_, index) != SQLITE_OK) {
        throw utils::KeyScopeError("SQLite null bind failed");
    }
}

bool Statement::step()
{
    const auto rc = sqlite3_step(statement_);
    if (rc == SQLITE_ROW) {
        return true;
    }
    if (rc == SQLITE_DONE) {
        return false;
    }
    throw utils::KeyScopeError("SQLite step failed: " + sqliteError(sqlite3_db_handle(statement_)));
}

void Statement::reset()
{
    sqlite3_reset(statement_);
    sqlite3_clear_bindings(statement_);
}

std::int64_t Statement::columnInt64(const int index) const
{
    return sqlite3_column_int64(statement_, index);
}

int Statement::columnInt(const int index) const
{
    return sqlite3_column_int(statement_, index);
}

std::string Statement::columnText(const int index) const
{
    const auto* value = sqlite3_column_text(statement_, index);
    return value != nullptr ? reinterpret_cast<const char*>(value) : "";
}

} // namespace keyscope::database
