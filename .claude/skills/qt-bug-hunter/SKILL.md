---
name: qt-bug-hunter
description: Diagnose runtime Qt bugs in this app — crashes, dangling pointers, UI not updating, duplicate signal firing, use-after-free in network callbacks. Use when something misbehaves at runtime, not for static code review.
---

# Qt Bug Hunting

Common failure modes to check first in this codebase's shape:

1. **Use-after-free in async callbacks** — every `QNetworkReply::finished` lambda that captures `this` (a dialog or client) must guard against the object being destroyed before the reply returns. Check `worddetaildialog.cpp`'s KanjiVG/kanjiapi.dev calls and `tatoebaclient.cpp` for this pattern.
2. **Missing `reply->deleteLater()`** — every branch of a `finished` handler (success, parse error, network error) must call it exactly once.
3. **Stale table view** — after insert/update/delete in `DatabaseManager`, confirm `MainWindow` actually re-runs its query/refresh; a missed refresh call is the most likely cause of "change didn't show up."
4. **Duplicate `connect()`** — a `connect()` called from a constructor or setup function that can run more than once (e.g. re-opening a dialog) causes signals to fire multiple times.
5. **SQLite migration order** — `openDatabase` → `createTable` → `migrateExampleColumns` must run in that order on every open, including on a pre-existing DB file; verify with a DB file from before the affected schema change.
6. **CSV edge cases** — quoted fields containing commas, embedded quotes, trailing empty lines — check `parseCsvLine`/`parseCsvFile` against the specific input that failed.

Reproduce first, then bisect by layer (DB → dialog → main window) before proposing a fix.
