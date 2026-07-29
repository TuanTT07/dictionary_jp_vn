---
name: qt-architecture
description: Design guidance for adding new features to this Qt Widgets + SQLite app so they follow the existing MainWindow/DatabaseManager/dialog/API-client structure. Use when planning a new feature before writing code, not for reviewing existing code.
---

# Qt Architecture Guidance

This app has four established layers — put new code in the matching one:

- **`DatabaseManager`** (static methods, no instance state) — all SQL lives here. New tables/columns get a migration function following `migrateExampleColumns()`.
- **Dialogs** (`WordDialog`, `WordDetailDialog`, `ExampleDialog`, `DuplicateImportDialog`) — one dialog per user-facing form/detail view, constructed with parent + optional seed data, talks to `DatabaseManager` directly (no separate service layer).
- **API clients** (`TatoebaClient`) — one `QObject` subclass per external API, owns its own `QNetworkAccessManager`, exposes `finished`/`failed` signals, never touches the UI directly.
- **`MainWindow`** — wires everything together: owns the table model, connects toolbar/menu actions to dialogs and `DatabaseManager` calls.

When adding a feature:
1. Does it need persisted data? → new column/table in `DatabaseManager`, with a migration guarded like the existing ones.
2. Does it need a new external API? → new `*Client` class mirroring `TatoebaClient`'s shape (see the `network-api-client` skill).
3. Does it need new UI? → new dialog, or extend an existing one — don't add business logic to `MainWindow` beyond wiring.
4. Update `README.md`'s file table and "Ý tưởng mở rộng" section to reflect the change.
