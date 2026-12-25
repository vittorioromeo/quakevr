# Round 30: from 2026-12-26, towards 1.2

One section per task, added at the end of this file, at most 15 lines:
`## <name>: <what changed for the player> (agent/<name>, <date>)`, then why, the files, and what was tried and dropped.
No test logs and no worker diaries. A follow-up goes into its task's section. Never rewrite another task's section.

Open work: [BACKLOG.md](BACKLOG.md). Earlier rounds: [archive/](archive/README.md); search them, don't read them through.

## handhold: the hand stays on a crate the other lets go of, and on a gib taken off a blade (agent/handhold, 2026-12-25)
- **Crate**: let go of by one hand, it left the other hand's skin 8 to 13 cm off it. `carry2h::keep` laid it by the controller's
  turn, not by the turn the hand was drawn at. Now by the drawn one (`carry2h::drawnTurn`, one helper with vr_held.cpp).
  Measured (`carry/grip_reach_test.py`, which now judges the hand that keeps it): nearest skin 0.1 cm, but the palm 1.8 cm in and
  fingers up to 1.8 cm off, where 1.5 was asked. Open: a wrist twisted over 40 degrees (BACKLOG.md).
- **Gib on a blade** (`vr_embed_test` 34): the other hand took it from 2 cm further than a loose thing, then snapped 8.3 cm onto
  it. It has to touch it now (`carry2h::reaches`): 4.5 cm, the hold 1.34 units from the hand. `held::surfaceFit` found the hand's
  axes only for a point exactly at a hand; it takes the nearest hand. It still measures the fist by the old hand model's grid
  (5 cm deeper than the drawn fist's spheres along the palm): not changed, as every first pickup goes through it.
  Run 34 without a `setpos` first: its crate half failed five checks from 0 300 25 (why: not looked into).
- **Gibs in both hands**: the game was right, the tests' hands were wrong. A gib lies on the palm by its surface since "gripmodel"
  and is 45 cm wide; the hands were 14 cm apart, inside it. `twohand_regrip_test.sh`, `gib_2h_throw_test.sh`: as far apart as it is.

## mpbit: the Quest's medium precision is a setting again, and on (agent/mpbit, 2026-12-25)

Nothing changes to the eye or in speed: the Quest had been drawing colours and light at medium precision since 2026-11-23, by
mistake. "Medium Precision Colours" (`vr_gl_mediump`, off by default) and "No Fullbright Read" (`vr_gl_alias_nofb`, on) had
the same bit, so the first did nothing. Each has its own now, and two settings on one bit no longer compile.
Turning it off was the plan; measured on the headset, it is what makes a gib fight 0.2 to 0.6 ms a frame faster, with no
difference at e1m1's start or in the hub and none to see in the pictures. So it stays, now as the default.
Files: `vr_glsafe.cpp`, `vr_api_fs.h`, `iw/gl_shaders_async.c`, `iw/gl_shaders_strings.c`, `vr_tunables.inc`. Numbers:
QUEST_OPTIMISATIONS.md "Medium precision".
