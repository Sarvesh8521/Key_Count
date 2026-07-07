# Class Diagram

```mermaid
classDiagram
    direction LR

    class ApplicationController {
      +start()
      +stop()
      +devices()
      +snapshot()
    }

    class IKeyboardMonitor {
      <<interface>>
      +start()
      +stop()
      +isRunning() bool
    }

    class IKeyboardDeviceProvider {
      <<interface>>
      +detectKeyboards() vector~KeyboardDevice~
    }

    class IKeyboardLayoutMapper {
      <<interface>>
      +detectLayout() KeyboardLayout
      +keyName(KeyIdentity) string
    }

    class WindowsKeyboardMonitor {
      -HHOOK hook
      -thread hookThread
      +start()
      +stop()
    }

    class WindowsKeyboardDeviceProvider {
      +detectKeyboards() vector~KeyboardDevice~
    }

    class AnalyticsEngine {
      -ThreadSafeQueue~KeyEvent~
      -unordered_map cache
      +start()
      +stop()
      +enqueue(KeyEvent)
      +snapshot()
    }

    class KeyStatsRepository {
      +upsertKeyboard(KeyboardDevice)
      +applyBatch(vector~KeyUsageDelta~)
      +loadSnapshot()
    }

    class DatabaseManager {
      -sqlite3 db
      +open(path)
      +execute(sql)
      +transaction(fn)
    }

    class MainWindow {
      -KeyboardWidget
      +refresh()
    }

    class KeyboardWidget {
      +setLayout(KeyboardLayout)
      +setStats(KeyStatsSnapshot)
      +paintEvent()
    }

    class ThreadSafeQueue~T~ {
      +push(T)
      +waitPop()
      +close()
    }

    ApplicationController --> IKeyboardMonitor
    ApplicationController --> IKeyboardDeviceProvider
    ApplicationController --> IKeyboardLayoutMapper
    ApplicationController --> AnalyticsEngine
    AnalyticsEngine --> KeyStatsRepository
    KeyStatsRepository --> DatabaseManager
    WindowsKeyboardMonitor ..|> IKeyboardMonitor
    WindowsKeyboardDeviceProvider ..|> IKeyboardDeviceProvider
    MainWindow --> ApplicationController
    MainWindow --> KeyboardWidget
```
