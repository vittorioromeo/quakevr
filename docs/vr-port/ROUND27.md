# Round 27: from 2026-12-07, towards 1.2

A per-feature reference: current behaviour only. Round 26 (2026-11-24 to 12-07, about 30,000 lines) is history:
`archive/ROUND26.md`; earlier: `archive/ROUND25.md` to `archive/ROUND22.md`. Grep them; never read one whole.

Open work and bugs: BACKLOG.md.

## Adding a section

One short section per feature, appended at the end (never rewrite others' sections; the file merges as `union`):
a heading "## <what it does> (branch agent/<name>, <date>)", then what it does, settings and defaults, files, tests with their
numbers, open issues. Fold a follow-up into its feature's section instead of adding a new one. Start ROUND28.md when
this file passes about 2,000 lines.
