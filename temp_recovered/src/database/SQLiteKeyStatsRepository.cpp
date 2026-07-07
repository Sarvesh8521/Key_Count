#include "keyscope/database/SQLiteKeyStatsRepository.hpp"
#include "keyscope/utils/Time.hpp"

#include <chrono>
#include <utility>

namespace keyscope::database {
namespace {

constexpr const char* kSchemaSql = R"sql(
CREATE TABLE IF NOT EXISTS keyboards (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    device_name TEXT NOT NULL,
    vendor_id TEXT,
    product_id TEXT,
    layout_name TEXT NOT NULL,
    created_at TEXT NOT NULL DEFAULT (strftime('%Y-%m-%dT%H:%M:%fZ', 'now')),
    last_seen_at TEXT NOT NULL DEFAULT (strftime('%Y-%m-%dT%H:%M:%fZ', 'now')),
    UNIQUE(device_name, vendor_id, product_id)
);

CREATE TABLE IF NOT EXISTS key_stats (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    keyboard_id INTEGER NOT NULL,
    key_code INTEGER NOT NULL,
    scan_code INTEGER NOT NULL,
    key_name TEXT NOT NULL,
    press_count INTEGER NOT NULL DEFAULT 0,
    last_pressed TEXT,
    FOREIGN KEY(keyboard_id) REFERENCES keyboards(id) ON DELETE CASCADE,
    UNIQUE(keyboard_id, key_code, scan_code)
);

CREATE TABLE IF NOT EXISTS sessions (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    started_at TEXT NOT NULL,
    ended_at TEXT
);

CREATE TABLE IF NOT EXISTS daily_key_stats (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    keyboard_id INTEGER NOT NULL,
    key_code INTEGER NOT NULL,
    scan_code INTEGER NOT NULL,
    day TEXT NOT NULL,
    press_count INTEGER NOT NULL DEFAULT 0,
    FOREIGN KEY(keyboard_id) REFERENCES keyboards(id) ON DELETE CASCADE,
    UNIQUE(keyboard_id, key_code, scan_code, day)
);
)sql";

} // namespace

SQLiteKeyStatsRepository::SQLiteKeyStatsRepository(DatabaseManager database)
    : database_(std::move(database))
{
    database_.open();
}

void SQLiteKeyStatsRepository::initialize()
{
    std::lock_guard lock(mutex_);
    database_.execute(kSchemaSql);
}

std::int64_t SQLiteKeyStatsRepository::upsertKeyboard(const core::KeyboardDevice& device)
{
    std::lock_guard lock(mutex_);
    database_.transaction([&] {
        Statement upsert(database_.handle(), R"sql(
INSERT INTO keyboards(device_name, vendor_id, product_id, layout_name, last_seen_at)
VALUES(?1, ?2, ?3, ?4, ?5)
ON CONFLICT(device_name, vendor_id, product_id)
DO UPDATE SET layout_name = excluded.layout_name, last_seen_at = excluded.last_seen_at;
)sql");
        upsert.bind(1, device.deviceName);
        upsert.bind(2, device.vendorId);
        upsert.bind(3, device.productId);
        upsert.bind(4, device.layoutName);
        upsert.bind(5, utils::toIso8601Utc(std::chrono::system_clock::now()));
        upsert.step();
    });

    Statement select(database_.handle(), R"sql(
SELECT id FROM keyboards WHERE device_name = ?1 AND vendor_id = ?2 AND product_id = ?3;
)sql");
    select.bind(1, device.deviceName);
    select.bind(2, device.vendorId);
    select.bind(3, device.productId);
    if (select.step()) {
        return select.columnInt64(0);
    }
    return 0;
}

core::Session SQLiteKeyStatsRepository::startSession()
{
    std::lock_guard lock(mutex_);
    core::Session session;
    const auto startedAt = utils::toIso8601Utc(session.startedAt);

    database_.transaction([&] {
        Statement insert(database_.handle(), "INSERT INTO sessions(started_at) VALUES(?1);");
        insert.bind(1, startedAt);
        insert.step();
        session.id = sqlite3_last_insert_rowid(database_.handle());
    });
    return session;
}

void SQLiteKeyStatsRepository::endSession(const std::int64_t sessionId)
{
    if (sessionId <= 0) {
        return;
    }

    std::lock_guard lock(mutex_);
    Statement update(database_.handle(), "UPDATE sessions SET ended_at = ?1 WHERE id = ?2;");
    update.bind(1, utils::toIso8601Utc(std::chrono::system_clock::now()));
    update.bind(2, sessionId);
    update.step();
}

void SQLiteKeyStatsRepository::applyBatch(const std::vector<core::KeyUsageDelta>& batch)
{
    if (batch.empty()) {
        return;
    }

    std::lock_guard lock(mutex_);
    database_.transaction([&] {
        Statement keyStats(database_.handle(), R"sql(
INSERT INTO key_stats(keyboard_id, key_code, scan_code, key_name, press_count, last_pressed)
VALUES(?1, ?2, ?3, ?4, ?5, ?6)
ON CONFLICT(keyboard_id, key_code, scan_code)
DO UPDATE SET
    key_name = excluded.key_name,
    press_count = key_stats.press_count + excluded.press_count,
    last_pressed = excluded.last_pressed;
)sql");

        Statement daily(database_.handle(), R"sql(
INSERT INTO daily_key_stats(keyboard_id, key_code, scan_code, day, press_count)
VALUES(?1, ?2, ?3, ?4, ?5)
ON CONFLICT(keyboard_id, key_code, scan_code, day)
DO UPDATE SET press_count = daily_key_stats.press_count + excluded.press_count;
)sql");

        for (const auto& delta : batch) {
            const auto lastPressed = utils::toIso8601Utc(delta.lastPressed);
            const auto day = utils::localDay(delta.lastPressed);
            keyStats.bind(1, delta.keyboardId);
            keyStats.bind(2, static_cast<std::int64_t>(delta.key.virtualKey));
            keyStats.bind(3, static_cast<std::int64_t>(delta.key.scanCode));
            keyStats.bind(4, delta.keyName);
            keyStats.bind(5, static_cast<std::int64_t>(delta.pressDelta));
            keyStats.bind(6, lastPressed);
            keyStats.step();
            keyStats.reset();

            daily.bind(1, delta.keyboardId);
            daily.bind(2, static_cast<std::int64_t>(delta.key.virtualKey));
            daily.bind(3, static_cast<std::int64_t>(delta.key.scanCode));
            daily.bind(4, day);
            daily.bind(5, static_cast<std::int64_t>(delta.pressDelta));
            daily.step();
            daily.reset();
        }
    });
}

core::KeyStatsSnapshot SQLiteKeyStatsRepository::loadSnapshot()
{
    std::lock_guard lock(mutex_);
    core::KeyStatsSnapshot snapshot;

    Statement query(database_.handle(), R"sql(
SELECT keyboard_id, key_code, scan_code, key_name, press_count, COALESCE(last_pressed, '')
FROM key_stats
ORDER BY press_count DESC, key_name ASC;
)sql");

    while (query.step()) {
        core::KeyUsageStats stats;
        stats.keyboardId = query.columnInt64(0);
        stats.key.virtualKey = query.columnInt(1);
        stats.key.scanCode = query.columnInt(2);
        stats.keyName = query.columnText(3);
        stats.pressCount = static_cast<std::uint64_t>(query.columnInt64(4));
        const auto lastPressed = query.columnText(5);
        if (!lastPressed.empty()) {
            stats.lastPressed = utils::fromIso8601Utc(lastPressed);
        }
        snapshot.totalPresses += stats.pressCount;
        snapshot.keys.push_back(stats);
    }

    return snapshot;
}

} // namespace keyscope::database
