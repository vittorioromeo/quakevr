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
