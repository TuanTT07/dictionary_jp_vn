---
name: unit-test
description: Write QtTest unit tests for this project's testable logic (CSV parsing, duplicate detection, schema migration in DatabaseManager). Use when adding tests for new/changed logic — there is currently no test target in CMakeLists.txt.
---

# Unit Testing (QtTest)

No test target exists yet. When asked to add tests:

1. **Bootstrap once**: add a `QtTest`-linked executable target to `CMakeLists.txt` (separate from the main app target, reusing `databasemanager.cpp` etc. via a shared static lib or direct source list) and register it with `enable_testing()`/`add_test`.
2. **Priority targets** (highest-value, most testable as-is):
   - `DatabaseManager::parseCsvLine`/`parseCsvFile` — quoted fields with embedded commas/quotes, empty fields, missing trailing newline.
   - `DatabaseManager::keyExists`/dedup logic — exact match, case sensitivity, `excludeId` behavior.
   - Schema migration (`migrateExampleColumns`) — run against a DB file created with the old schema, confirm columns appear and no data loss.
3. **DB-touching tests** — use a temporary SQLite file per test (`QTemporaryDir`), never the real app DB; each test opens its own isolated `DatabaseManager` state.
4. **Don't test Qt itself** — skip tests that would just verify widget rendering or signal/slot mechanics Qt already guarantees; focus on this project's logic.
5. Use `QVERIFY`/`QCOMPARE`, one `TestClass` per source file under test (e.g. `tst_databasemanager.cpp`).
