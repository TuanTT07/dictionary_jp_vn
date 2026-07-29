---
name: qt-performance
description: Analyze and fix performance issues in this Qt app — slow CSV import, laggy search/filter, blocking network calls on the UI thread. Use when the app feels slow or before adding features touching large data volumes.
---

# Qt Performance Review

Check, in order of likely impact for this app's data shape (5000+ word rows):

1. **CSV import** — is `insertWords` batching inserts inside a single `QSqlDatabase::transaction()`/`commit()`, or committing per-row? Per-row commits on SQLite are the classic 100x slowdown.
2. **Search-as-you-type** — is `onSearch` re-querying the DB on every keystroke without debouncing? For 5000+ rows, prefer filtering an in-memory model or debouncing the query.
3. **Duplicate-detection on import** (`loadExistingKeys`) — confirm it's a single query building a `QSet`, not one `keyExists` query per imported row (O(n) vs O(n²)).
4. **Network calls blocking the UI** — `worddetaildialog.cpp`'s Kanji lookups must stay on `QNetworkAccessManager`'s async signal path, never a blocking wait loop; check for accidental `QEventLoop::exec()` spin-waits.
5. **Table view repopulation** — does opening `WordDetailDialog` or completing an edit reload the *entire* table model, or just the affected row?

For each finding: measure or estimate the row/request count where it becomes noticeable, not just "this could theoretically be slow."
