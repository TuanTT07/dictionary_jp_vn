---
name: qt-review
description: Review Qt/C++ changes in this project for idiomatic Qt style, correct QObject ownership, and consistency with existing classes (DatabaseManager, MainWindow, dialogs). Use before committing any .cpp/.h change.
---

# Qt Code Review

Checklist to apply to any changed `.cpp`/`.h` pair in this project:

1. **Ownership** — every `QObject`-derived pointer (`new QDialog(this)`, `new QNetworkAccessManager(this)`) has a parent, or an explicit `deleteLater()`/`delete` path. Flag raw `new` with no parent and no owner.
2. **Header hygiene** — public API documented with the existing terse Vietnamese comment style used in `databasemanager.h`; no unused includes; forward-declare Qt classes in headers where possible instead of `#include`.
3. **Signal/slot wiring** — prefer the function-pointer `connect(sender, &Class::signal, ...)` syntax already used throughout; check lambda captures don't dangle (e.g. capturing `this` in a callback that outlives the object).
4. **String handling** — `QString::arg`/`QUrl::toPercentEncoding` used correctly for anything going into a URL or SQL string (see `tatoebaclient.cpp` for the reference pattern).
5. **Consistency with existing patterns** — new dialogs follow the `WordDialog`/`ExampleDialog` shape (constructor takes parent + optional initial data, `accept()` validates before closing).
6. **CMakeLists.txt** — any new Qt module used (e.g. `QtTest`, `TextToSpeech`) is added to `find_package`/`target_link_libraries`.

Report findings as file:line + concrete fix, ranked most-important first.
