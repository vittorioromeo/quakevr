# Round 30: from 2026-12-26, towards 1.2

One section per task, added at the end of this file, at most 15 lines:
`## <name>: <what changed for the player> (agent/<name>, <date>)`, then why, the files, and what was tried and dropped.
No test logs and no worker diaries. A follow-up goes into its task's section. Never rewrite another task's section.

Open work: [BACKLOG.md](BACKLOG.md). Earlier rounds: [archive/](archive/README.md); search them, don't read them through.

## bayostab: three failing tests looked into, the game was right (agent/bayostab, 2026-12-25)

Nothing changes for the player: only tests were mended.
- `attach_test.sh`, "the bayonet's stab hurts and sticks" in VR: the grunt stood inside vrtesthall's mantle block
  (x -32..32, y 352..416, 32 high), so the bayonet met the block's face first. The test starts 100 units further back.
- `waterzap_test.sh` case 3, Mjolnir in the mock headset, had three faults: it held the map's first monster instead of the
  knight it spawned; that knight couldn't be hurt (his start's think, which the test holds off, sets `takedamage`); and
  `vr_mock_swing` is a wave round the shoulder that comes too short a way for a blow (`VR_Melee_CameFar`,
  `VR_Melee_WristMoved`). The hand now goes back and is driven forward (`VR_EH_HandTo`). With tracked hands Mjolnir's
  lightning comes from a blow that lands, not from the trigger: by design (`W_Fire_Mjolnir`).
- `mp_attach`'s seldom failure (the online bayonet stab) didn't show in 5 runs; its cause is not known.

Files: `Misc/quakevr/attach_test.sh`, `Quake/game/vr_waterzap_test.cpp`.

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

## flatfix: a second shove throws a staggering enemy farther; rope to rope catches at once (agent/flatfix, 2026-12-25)

- **Shoved again as it staggers**, an enemy goes 1.4 times as far as with one shove (was 1.13) before it falls. The step it was in was sized
  for the first shove's slowing end: its hips ran out over the planted foot and it sagged. `restagger` now sizes that step anew
  (`Stagger::stepAnew`), and the next ones are quicker until the feet have caught up. A single shove is as before. Also in VR.
  `vr_ragactive.cpp/.hpp`; `vr_flat_restagger_test shots` takes pictures of it.
- **Flat screen, rope to rope**: jumping off a swinging rope, you catch the next one you fly into (0.14 s; was 0.79 s and the rope after it).
  The wait of 0.4 s before a new grab holds only for the rope you left. You hang half a unit farther off a rope (`flatRopeGap` 10.5), so that
  no elbow folds past 150 degrees. `vr_climb.cpp`; new scene `flat_rope_row`.
- **Tests that were outdated, the game right**: `flatpose_test.sh` (the eyes and the crouch are at the body's own height since deskcam; the look at
  the near knight went over its head; the visor's moving lines counted as a cut gun; dying knights stood in the next shot's way) and test 9 of
  `flatfg2h_test.sh` (the brick fell before the grab).
## mpbit: the Quest's medium precision is a setting again, and on (agent/mpbit, 2026-12-25)

Nothing changes to the eye or in speed: the Quest had been drawing colours and light at medium precision since 2026-11-23, by
mistake. "Medium Precision Colours" (`vr_gl_mediump`, off by default) and "No Fullbright Read" (`vr_gl_alias_nofb`, on) had
the same bit, so the first did nothing. Each has its own now, and two settings on one bit no longer compile.
Turning it off was the plan; measured on the headset, it is what makes a gib fight 0.2 to 0.6 ms a frame faster, with no
difference at e1m1's start or in the hub and none to see in the pictures. So it stays, now as the default.
Files: `vr_glsafe.cpp`, `vr_api_fs.h`, `iw/gl_shaders_async.c`, `iw/gl_shaders_strings.c`, `vr_tunables.inc`. Numbers:
QUEST_OPTIMISATIONS.md "Medium precision".

## packpull: an enemy held by its backpack stands its ground (agent/packpull, 2026-12-25)

Hold a standing enemy by its worn backpack and pull gently: it struggles on the spot and stays on its feet. Before, it was lifted off
them within a third of a second. A hard pull (1.5 m/s) still lifts it, after a quarter of a second; the limit of 1500 N is unchanged.
- **Cause**: the pull is how far the pack is from your hand. Grabbed, the enemy ran off and turned round, and its own way counted as
  your pull: 4 units of hand read as 11 to 17 (1741 N the grunt, 2348 the knight, 2624 the enforcer). Now 635 to 884 N.
- **Mend** (`foeStep`, `packGripOn` in `vr_foegrab.cpp`): its own step or turn that would take the pack farther from your hand isn't
  taken, if your hands are stronger than it. An ogre is stronger, and walks on as before. The hold also starts at 0 N: the hand put onto
  the pack's surface began 1.8 units stretched.
- **A lying one** dragged slowly still reads up to 1500 to 4000 N and may be lifted: its weight on the floor, as decided in ROUND23
  ("Lift only"). Not changed.
- `vr_wornpack_test` 3, 13, 33: 12/0 at 3 seeds on e1m1. The throw at their end still flips on vrtesthall: BACKLOG.md. Scene `pack_pull`.
