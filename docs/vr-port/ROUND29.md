# Round 29: from the evening of 2026-12-22, towards 1.2

A per-feature reference: current behaviour only. Round 28 (2026-12-10 to 12-22) is history: `archive/ROUND28.md`; earlier
rounds beside it. Grep them; never read one whole.

Open work and bugs: BACKLOG.md. A picture or sound named `review/...` is in the kit: `qvr-kit/review/`.

## Adding a section

One short section per feature, appended at the end (never rewrite others' sections; the file merges as `union`): a heading
"## <name>: <what it does> (branch agent/<name>, <date>)", then what it does, settings and defaults, tests with their
numbers, open issues. Fold a follow-up into its feature's section instead of adding a new one. Start ROUND30.md when this
file passes about 2,000 lines: the old one goes to `archive/`, its links with it, both indexes (docs/README.md,
archive/README.md) and `.gitattributes`.

