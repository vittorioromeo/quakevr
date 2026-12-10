# Round 28: from 2026-12-10, towards 1.2

A per-feature reference: current behaviour only. Round 27 is `ROUND27.md`; earlier rounds: `archive/`. Grep them; never
read one whole. Each section: one feature or fix, appended at the end (branch, date in its title).

Open work and bugs: BACKLOG.md.

## reviewfix: menu notes' tag and keys; a monster's stand/walk loop in a lift shaft, at its root (branch agent/reviewfix, 2026-12-10)

From the coordinator's review of a2297543..b3a2b531 (his words: "fix all the issues you've encountered in a proper way,
backed by tests").

- **Menu notes' tag leaked into ordinary notes.** `menuNoteTitle` (vr_voicenotes.cpp) was cleared only when the next
  menu note began, so an ordinary note recorded after a menu note showed the old "Recording note: page > entry" status
  line (menuNoteTarget). Now `stop()` (the one place every note ends: saved, too short and dropped, the 3:00 cap) clears
  the title and the context lines, and `startMenuNote` does nothing while a note already records (an ordinary note is
  never turned into a tagged one half way). A note's .txt already took the context only at its start (consumed there).
- **Two notes in one second shared a name** (notes/<map>_<date>_<time>: the second overwrote the first's files). `newBase`
  adds `_2`, `_3`... when the name is the last note's or a .txt of it exists.
- **The VR menu swallowed every key while ANY note recorded.** VR_Menu_Key now holds the menu only for a MENU note
  (menuNoteTarget): Enter, a click or the trigger stop and save it, other keys are ignored. Escape and the other back
  keys (B, right click, mouse 4) always work: they **save** the menu note (nothing lost; a note under 0.8 s is dropped as
  ever) and then go back as usual. Chosen over cancel: a cancelled note's words are gone, a saved one can be ignored.
  The status line says so. An ordinary note (+voicenote, the off hand at the mouth) never blocks the menu.
- **Test:** `vr_menu_note_test` (19 checks, was 6): after the Enter note, a second click records another menu note,
  Escape stops and saves it and the VR menu goes back (Quake's menu at the top); then +voicenote with the VR menu open:
  no menu tag on the status line, a down arrow moves the cursor while it records, its .txt under a name of its own has no
  `menu:` lines.
- **The shaft stand/walk loop, at its root.** 84dfe8b0ae (ai_walk deferring th_stand by 0.1 s) stopped the stack
  overflow but not its cause: a monster standing under a raised lift for no reason is put to its walk (VR_Shaft_Stand,
  .vr_shaft_walked) and its walk stands it again once VR_Shaft_Leave declines (out of the shaft). Leave also declines a
  frame with no step (dist <= 0): the zombie's walk begins on `ai_walk(0)` (the Shalrath's and the mummy's have such
  frames too), so it was stood again while still in the shaft, VR_Shaft_Stand walked it again at once, for ever --
  recursively before 84dfe8b0ae, every 0.1 s after it, never leaving (the lift, meeting it, bounced for ever too).
  Now ai_walk asks navshaft itself on a no-step frame and, still in the shaft, walks on (its next frame steps out).
  VR_Shaft_Leave is unchanged (changing it to TRUE on dist 0 slowed an alerted grunt's way out: stealth 133 failed).
  Belt and braces: VR_Shaft_Stand sets .vr_shaft_walked to 2 while its own th_walk call runs and returns FALSE if
  re-entered (a mod whose th_walk is a stand), ai_walk leaves a 2 alone (its next walk frame stands it): no recursion
  whatever disagrees, in a field (a Host_Error's longjmp leaves no C++ static stale). ai_walk calls th_stand directly
  again (the original QC; no 0.1 s deferral).
- The other direct calls checked: ai_stand's `th_walk()` when its pausetime is past (vanilla; ai_walk stands it again
  only through .vr_shaft_walked, then VR_Shaft_Stand's guard ends it), ai_run's `th_walk()`/`th_stand()` when its enemy
  is gone (entries into the same pair, the same guard): bounded. A monster whose th_walk is its stand AND a pausetime
  in the past would loop in vanilla Quake too (pausetime is 99999999 without a path).
- **Test:** `vr_shaft_crushtest <name> <shaft> monster_zombie <trials> 16 <seed> 3` (under mode 3, vr_navshaft.cpp; scenario
  `shaft_stand`): e1m1's lift, the zombie put standing under the raised lift as he arrives, never woken. Checks: out of
  the footprint within 15 s (7.8 s), at most 2 stand/walk changes of its think once out, never back under, not hurt.
  On origin/next's game code: never out (its think stuck on zombie_stand1), the lift timed out bouncing on it.

Tests: vr_menu_note_test 19/0, shaft_stand 8/0, shaft_crush (knight) 8/0, vr_note_test 9/0, voicemic 4/0, lift_ride
24/0, stealth 133 4/0; stealth 132 9/1 (ride timed out: the same on origin/next); targeted run_baseline (agrunt incl.
infectdog 283, arena, judo, selfchecks): all pass.

- **Source checks fixed (srcchecks):** vr_worldholes.cpp uses Zancle (za::Atomic, fabs, sqrt, fmin, fmax), marks its registry and buffer globals seat-shared, takes the server VM with progs::ServerVm and has a hullMove helper over constexpr hull bounds; vr_deform.cpp's icosahedron table is static constexpr. No allowlist widened, no behaviour change (worldholes_test 6/0).
