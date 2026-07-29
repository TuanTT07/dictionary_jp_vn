---
name: sqlite-review
description: Review SQLite/QSqlQuery code in this project for SQL injection risk, correct parameter binding, safe schema migrations, and transaction usage. Use for any change to databasemanager.cpp/.h or new persisted fields.
---

# SQLite Review

1. **Parameter binding** — every `QSqlQuery` that includes user- or CSV-derived data MUST use `:placeholder` + `bindValue`/`addBindValue`, never string concatenation/`QString::arg` into SQL text. Flag any query building SQL with `+` or `.arg()`.
2. **Schema migration safety** — new columns follow the `migrateExampleColumns()` pattern: check `PRAGMA table_info`/query the sqlite_master schema before `ALTER TABLE ADD COLUMN`, so opening an old DB file doesn't error.
3. **Transactions for bulk writes** — `insertWords` (and any future bulk operation) wraps multiple `INSERT`s in one transaction.
4. **`keyExists`/duplicate logic** — confirm the `excludeId` exclusion is correct so editing a word doesn't false-positive against itself.
5. **CSV↔schema contract** — if the CSV column order/names in `parseCsvFile` change, `README.md`'s "Khớp với file CSV" table must be updated to match.
6. **PostgreSQL portability** — per `README.md`'s migration note, avoid SQLite-only syntax (e.g. `AUTOINCREMENT` quirks, `PRAGMA`) in new code without a documented PostgreSQL equivalent.

Report each finding as file:line with the concrete injection/migration/correctness risk.
