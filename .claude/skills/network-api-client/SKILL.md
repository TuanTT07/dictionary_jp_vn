---
name: network-api-client
description: Add or modify an external HTTP API integration (QNetworkAccessManager-based client) in this app, following the TatoebaClient pattern. Use when adding a new external API or touching existing ones (KanjiVG, kanjiapi.dev, Tatoeba).
---

# Network API Client Pattern

Reference implementation: `tatoebaclient.h/.cpp`. New clients should follow the same shape:

1. **One `QObject` subclass per API**, owning its own `QNetworkAccessManager` created with `this` as parent.
2. **URL building** — use `QUrl::toPercentEncoding` for any interpolated user data; watch for API-specific escaping quirks (Tatoeba's `trans:lang` param needs literal `%3A`, not `QUrlQuery`'s re-encoding — see the comment in `tatoebaclient.cpp`).
3. **Signals, not return values** — expose `finished(ResultType)` and `failed(QString message)` signals; never block waiting for the reply.
4. **Reply lifecycle** — `connect(reply, &QNetworkReply::finished, this, [this, reply]() { reply->deleteLater(); ... });` — `deleteLater()` first thing in the lambda, on every exit path.
5. **Parse defensively** — check `reply->error()` before touching the body; check `QJsonParseError` before treating the result as the expected shape; empty/missing fields should skip that item, not crash.
6. **Attribution** — if the API/data has a license requirement (KanjiVG is CC BY-SA 3.0, kanjiapi.dev sources EDICT/KANJIDIC), note it in `README.md`'s API section like the existing entries.
7. **Consumer side** — the calling dialog connects to `finished`/`failed`, updates UI only in those slots, and disables the triggering control while the request is in flight.
