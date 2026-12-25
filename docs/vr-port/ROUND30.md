# Round 30: from 2026-12-26, towards 1.2

One section per task, added at the end of this file, at most 15 lines:
`## <name>: <what changed for the player> (agent/<name>, <date>)`, then why, the files, and what was tried and dropped.
No test logs and no worker diaries. A follow-up goes into its task's section. Never rewrite another task's section.

Open work: [BACKLOG.md](BACKLOG.md). Earlier rounds: [archive/](archive/README.md); search them, don't read them through.

## reachyou: monsters that stood still on their way to you, and ad_tears' endless path searches (agent/reachyou, 2026-12-25)
- An ogre that dropped onto your head hung there for good: it slides off (`VR_MonsterOffHead`, vr_unstick.cpp).
- A monster at the rim of a crater, with you in it, walks in (`VR_NAV_UnevenStep`, vr_ai_props.cpp). One whose floor was
  blown away falls instead of standing in the air.
- A monster on a stair's step no longer tries to walk through the stair's side (`startPoly`, vr_nav.cpp).
- Dogs take a drop in short steps, and no longer run off a tower's top to their death.
- ad_tears: whether you can be reached is worked out once for a whole crowd, and a path that still fits is kept: searches
  that run out of nodes 1551 -> 423, 1.09 -> 0.39 ms a frame (PC, at the start, all awake). NAVMESH.md 27.
- The baked mesh is unchanged. `vr_nav_sharestats` and the `navstuck|` lines say more.
- `vr_arena_test 36` passes at 3 seeds; `vr_arena_test 41` at 2 of 3: what is left (dogs in a crater beside you, an ogre
  that falls off a tower) is at the end of NAVMESH.md 27.
