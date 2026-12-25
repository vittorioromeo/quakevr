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
