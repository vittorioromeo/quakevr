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

## filesalone: every changed file is compiled alone (branch agent/filesalone, 2026-12-22)

The PC builds the game in groups of files, Android most of it one by one, so a missing include or `using` line showed on
Android first (three times on 12-22).

- `python Misc/quakevr/includes/syntax_check.py --changed [--base REF]` compiles, syntax only, each changed game, VR and engine
  file and every file that includes a changed header; `--no-includers` only the changed ones (seconds); `--all` all 1,930 (80 to
  110 s). Exit 1 when one fails.
- The kit's build.sh runs `--changed --no-includers` after a good build (`QVR_ALONE=0` skips it), ship_any.sh the full one.
- Fifteen files failed at first, three of them would have stopped an Android build (`vr_axestick.cpp` in play code). Mended.
- `compile_db.py` writes the `arguments` lists again that seven include tools read. Not seen by it: code under `__ANDROID__` or
  GLES, and the link.

## unsteady: tests that cried wolf (branch agent/unsteady, 2026-12-22)

- **decal_stack_test**: its lighter pixels were the map's idling grunt, that one's shadow and the wrist gadget's screen, never a
  mark. Nothing moves in its pictures now; the live marks and the baked layer are checked apart, with over 64 marks in a cell.
- **agrunt 71**: counted only the old backpack model; the enforcer has its own since 12-02. Balance untouched.
- **agrunt 50 to 59**, "hand only, the forearm": 40 dice against a limit near their mean, 1 to 7 of ten failed in every full run.
  Now 100, and the chance itself is checked against what the damage gives. It found that the grunt's drawn arm rests in one of
  two places (BACKLOG.md).
- Off the flaky list after 18 to 61 passes in a row: arena_11, agrunt 65, 66, 67.
- **mp_test**: every scenario's run has a folder of its own. Suites started in the same second shared one, and one game's quit
  closed another's.

## tidyleft: texts and comments name what is there (branch agent/tidyleft, 2026-12-22)

About 350 places: menu help, console lines and scenario texts give today's page paths and keys; comments and docs no longer name
retired settings, functions and QuakeC files. No code changed. Left for the next time those maps are built: the words baked into
vrtutorial, vrcrush and vrarena.
