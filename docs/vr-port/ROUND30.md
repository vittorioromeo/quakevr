# Round 30: from 2026-12-26, towards 1.2

One section per task, added at the end of this file, at most 15 lines:
`## <name>: <what changed for the player> (agent/<name>, <date>)`, then why, the files, and what was tried and dropped.
No test logs and no worker diaries. A follow-up goes into its task's section. Never rewrite another task's section.

Open work: [BACKLOG.md](BACKLOG.md). Earlier rounds: [archive/](archive/README.md); search them, don't read them through.

## armyaw: monsters no longer spin on the spot, a gunner on its back fires its revolver (agent/armyaw, 2026-12-25)
- **Drawn spin** (`r_alias.c` `R_MoveLerpStart`): each lerp began where the last was drawn, never folded back, so a body that
  had turned two laps one way was drawn turning almost a full lap in a think. Kept within half a turn of 0; the same in the
  server's hit model (`vr_hitmodel.cpp`).
- **Turned too far** (`pr_cmds.c` `PF_TurnFrom`, `edict.h`, `sv_move.c`): `ChangeYaw` turns by `yaw_speed` at each call, and
  a blocked chase calls it for each way it tries: 40 to 160 degrees a think, there and back. Now a think turns a monster once,
  to the last way asked. Every monster, dogs and fiends too. Left as it was: the ogre's chainsaw swing (Quake's own random
  turn, up to 45 a think) and the yaw set as a ragdoll gets up (drawn from the ragdoll's pose).
- **Revolver on its back** (`vr_box3d_gunbody.cpp`, `vr_raggoals.cpp`): its barrel lay through its own hips, so each shot was
  refused. While it does, its hand is led up and outboard (`vr_raggoals_gun_clear_up`, `_side`), then slowly back.
- Measure: `vr_debug_drawn_moves <part of a model's name>` logs turns too ("drawnturn"), drawn and sent.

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
