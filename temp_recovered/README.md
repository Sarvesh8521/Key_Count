# KeyScope

KeyScope is a cross-platform-ready native desktop application for local-only keyboard usage analytics. It detects physical keyboards, records scan-code and virtual-key metadata, aggregates per-key press counts, and renders a live virtual keyboard heatmap.

KeyScope does not store typed text, passwords, clipboard data, or transmit analytics externally.

## Current Target

- Windows 10/11
- C++20
- Qt 6 Widgets
- CMake
- SQLite3
- spdlog
- nlohmann/json

Linux and macOS are represented by platform interfaces and generic fallbacks, with concrete backends intended for later phases.

## Repository Layout

- `include/keyscope/core`: domain model and clean architecture interfaces
- `include/keyscope/platform`: platform abstraction layer
- `src/platform/windows`: Windows Raw Input enumeration and low-level keyboard hook
- `src/analytics`: real-time aggregation and batch flushing
- `src/database`: SQLite manager and repository implementation
- `src/ui`: Qt Widgets dashboard and keyboard renderer
- `src/services`: application orchestration and tray background service
- `docs`: architecture, schema, and Mermaid diagrams
- `tests`: CTest unit tests

## Build on Windows

Install:

- Visual Studio 2022 with MSVC
- CMake 3.24+
- Ninja
- vcpkg with `VCPKG_ROOT` set

Configure and build:

```powershell
cmake --preset windows-msvc-vcpkg
cmake --build --preset windows-msvc-vcpkg
ctest --preset windows-msvc-vcpkg
```

The executable is produced under `build/windows-msvc/keyscope.exe`.

## Security Model

Persisted data is limited to:

- key identifiers
- virtual key codes
- scan codes
- press counts
- timestamps
- keyboard device metadata

No typed text is derived or persisted. The Windows hook path uses `KBDLLHOOKSTRUCT` metadata and does not call text conversion APIs for captured input.

## Background Mode

The first Windows implementation runs as a tray daemon. Closing the main window hides the dashboard while monitoring continues. A Windows Service backend can be added behind the existing service abstraction.

The dashboard includes a `Start at login` toggle. On Windows this writes a `KeyScope` entry under `HKCU\Software\Microsoft\Windows\CurrentVersion\Run` using the `--background` argument, so startup remains per-user and does not require elevation.
