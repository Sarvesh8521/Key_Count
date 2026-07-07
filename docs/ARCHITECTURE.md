# KeyScope Architecture

KeyScope is a native C++20 / Qt 6 desktop application that records local-only keyboard usage analytics without storing typed text. The system is split into clean architecture layers so Windows Raw Input and low-level hook code can be replaced by Linux/macOS backends later.

## Phases

### Phase 1: Architecture, Folder Structure, Diagrams

Implemented in this repository:

- `/include/keyscope/core`: domain events, devices, key statistics, service contracts.
- `/include/keyscope/platform`: platform API factory contracts.
- `/include/keyscope/services`: orchestration and background service contracts.
- `/include/keyscope/database`: SQLite repository interfaces.
- `/include/keyscope/analytics`: cache and aggregation engine.
- `/include/keyscope/input_hooks`: keyboard monitoring service boundary.
- `/include/keyscope/keyboard_mapper`: physical layout and scan-code mapping.
- `/include/keyscope/ui`: Qt Widgets rendering contracts.
- `/include/keyscope/utils`: logging, configuration, errors, threading utilities.
- `/src`: concrete implementations.
- `/tests`: CTest unit-test entry points.
- `/docs/diagrams`: Mermaid architecture diagrams.

### Phase 2: CMake Setup, Dependencies, Bootstrap

The top-level CMake project expects:

- Qt 6 Widgets
- SQLite3
- spdlog
- nlohmann_json

Dependencies can be supplied by system packages, Visual Studio/vcpkg, or a developer-provided toolchain file.

### Phase 3: Keyboard Hook Engine

Windows implementation uses:

- `SetWindowsHookExW(WH_KEYBOARD_LL)` for key press/release analytics.
- `GetRawInputDeviceList` and `GetRawInputDeviceInfoW` for keyboard enumeration.
- `GetKeyboardLayout` and Win32 scan-code translation helpers.

The hook stores only:

- keyboard identifier when available
- virtual key
- scan code
- key state
- timestamp

It never calls text APIs such as `ToUnicode` and never stores typed strings.

### Phase 4: Database Layer

SQLite repositories batch writes through the analytics worker. Keystrokes are aggregated in memory and periodically flushed to reduce disk writes.

### Phase 5: UI Rendering Engine

Qt Widgets renders:

- device selector
- live keyboard visualization
- active-key animation
- heatmap coloring
- session stats

### Phase 6: Analytics Engine

The analytics engine consumes key events on a worker thread, updates a thread-safe cache, and periodically sends batches to SQLite.

### Phase 7: Service Integration

The default Windows build runs as a tray daemon that continues monitoring while the main window is hidden. The service boundary is separated so a Windows Service implementation can be added without changing the domain logic.

### Phase 8: Packaging and Release

The repository includes GitHub Actions for Windows builds. Packaging is intentionally isolated under `/cmake` so MSIX/WiX/CPack can be added incrementally.

## Security Boundary

KeyScope is analytics software, not a keylogger:

- No typed text is stored.
- No password detection or content inspection is attempted.
- No clipboard access is performed.
- No network transmission is implemented.
- The database is local only.

## Threading Model

- Keyboard monitor thread: owns the Win32 hook message pump.
- Analytics thread: consumes events, updates memory cache, emits snapshots.
- Database writer path: invoked from analytics flush cycles with SQLite transactions.
- UI thread: renders snapshots and never blocks on input capture.

## Data Stored

The persistent store contains only key metadata and aggregate counts:

- keyboard device metadata
- key identifier
- virtual key code
- scan code
- press count
- last press timestamp
- sessions
