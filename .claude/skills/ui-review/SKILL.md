---
name: ui-review
description: Review Qt Widgets UI/UX changes in this app for consistency with existing dialogs — layout, Vietnamese copy/labeling, error messages, keyboard/mouse interaction (e.g. double-click to open detail). Use after adding or changing any dialog or MainWindow layout.
---

# UI/UX Review

Compare any new/changed screen against the existing four dialogs (`WordDialog`, `WordDetailDialog`, `ExampleDialog`, `DuplicateImportDialog`) and `MainWindow`:

1. **Language consistency** — all user-facing strings in Vietnamese, matching the tone/terms already used (e.g. "Thêm", "Sửa", "Xoá", "Chi tiết").
2. **Interaction patterns** — double-click opens detail (matches existing `MainWindow` behavior); destructive actions (delete) get a confirmation dialog, matching the existing pattern.
3. **Layout consistency** — form field order/labeling matches `WordDialog` for anything touching a `WordEntry` (word, reading, meaning, level, type, example).
4. **Error/empty states** — network failures (Kanji/Tatoeba lookups) show a user-visible message, not a silent failure, matching `TatoebaClient::failed` handling.
5. **Offline behavior** — per `README.md`, core DB info must still display without internet; only Kanji stroke-order/API enrichment should degrade gracefully.
6. **Accessibility basics** — tab order through form fields, sensible default focus, Enter/Esc behavior in dialogs.

Flag anything a user would experience as inconsistent between screens, not subjective visual taste.
