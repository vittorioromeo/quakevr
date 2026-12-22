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
  two places (see twoarms).
- Off the flaky list after 18 to 61 passes in a row: arena_11, agrunt 65, 66, 67.
- **mp_test**: every scenario's run has a folder of its own. Suites started in the same second shared one, and one game's quit
  closed another's.

## tidyleft: texts and comments name what is there (branch agent/tidyleft, 2026-12-22)

About 350 places: menu help, console lines and scenario texts give today's page paths and keys; comments and docs no longer name
retired settings, functions and QuakeC files. No code changed. Left for the next time those maps are built: the words baked into
vrtutorial, vrcrush and vrarena.

## twoarms: a grunt's grip after a reset (branch agent/twoarms, 2026-12-22)

- Resetting all settings near an armed grunt (`resetall`, the menu's too) put the Grip Editor's six sliders at 0, and the editor
  took that for an edit: the grunt held its gun 3 units off, and the zero grip was saved. A reset is now told from an edit in
  one place for the three studios (`cvars::slidersReset`). This was BACKLOG's "drawn arm rests in one of two places".
- A config that saved the zero grip is mended once, when it is loaded (configVersion 233, `aggrip::dropZeroed`).
- agrunt 50 to 59 check the forearm's chance more narrowly, so the wrong place fails them.
- Tests: vr_agrunt_grip_sliders_test 6/0 (new), vr_adunshare_test 20/0, vr_agrunt_grip_handframe_test 37/0: all three are in the
  baseline suite now. agrunt 74 is off the flaky list.

## lateshots: launchers no longer dig up the test's floor (branch agent/lateshots, 2026-12-22)

The late first shots in agrunt 1, 12 and 248 were craters: the launchers tested first dug a pit round you, and the guns after
them had no line of fire. These tests run with `vr_geomod_explosions 0` now. In the game nothing changed: beside such a pit the
grunts find a line and hit you within about 5 seconds, at all four seeds tried.

## leftovers: broken and dead leftovers (branch agent/leftovers, 2026-12-22)

- `vr_run_armed_check` works again: its game functions had been taken out because only a name built at run time used them. A new
  build check, `game_names`, finds such names: every game function and field looked up by name has to exist.
- Gone: the three QuakeC importers (`ad_import.py`, `copper_import.py`, `qc_import.py`; in the history at bbc88b192), 16-bit
  programs, compatibility mode's server half and `vr_compat_muzzle`. A mod's own progs.dat is refused as before.
- Eight scripts that still read QC/ read the C++ now. ragdoll_ragtest's "grab" asks for the death animation (43/0).
- agrunt 67's running foe comes again, up to three times, if it was on you before your hand closed.
