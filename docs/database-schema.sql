PRAGMA foreign_keys = ON;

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
