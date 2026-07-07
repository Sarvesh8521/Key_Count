# Threading Diagram

```mermaid
sequenceDiagram
    participant OS as Windows Input Subsystem
    participant Hook as Keyboard Monitor Thread
    participant Queue as Thread-safe Queue
    participant Analytics as Analytics Worker Thread
    participant DB as SQLite Repository
    participant UI as Qt UI Thread

    OS->>Hook: low-level key event
    Hook->>Queue: push KeyEvent
    Analytics->>Queue: waitPop batch
    Analytics->>Analytics: update in-memory cache
    Analytics->>DB: periodic transaction flush
    UI->>Analytics: request snapshot on timer
    Analytics-->>UI: immutable KeyStatsSnapshot
    UI->>UI: repaint keyboard and panels
```
