# Data Flow

```mermaid
flowchart LR
    A["Physical Keyboard Input"] --> B["WH_KEYBOARD_LL Hook"]
    A --> C["Raw Input Device Enumeration"]
    B --> D["KeyEvent: vk, scan code, state, timestamp"]
    D --> E["Thread-safe Event Queue"]
    E --> F["Analytics Engine Worker"]
    F --> G["In-memory Per-key Cache"]
    G --> H["Periodic SQLite Batch Flush"]
    G --> I["UI Snapshot"]
    H --> J["SQLite Database"]
    I --> K["Qt Keyboard Widget"]
    C --> L["KeyboardDevice Metadata"]
    L --> J
    L --> K
```
