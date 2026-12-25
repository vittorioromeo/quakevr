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

## wallsound: punches and gun bashes on a wall sound of the wall; no sound lost on a wall's face (agent/wallsound, 2026-12-25)
- **Punch, gun bash on the level**: one short dull hit from the contact (the kick's recordings, 1.12 times higher) and a light knock of
  the wood or metal struck; a gun: a medium one, on stone its own light metal. No slap, axe clink, bullet hit or ricochet.
  `VR_Melee_WallSound` (vr_melee_bash.cpp) from `W_FistMelee` and `W_GunMelee`, `physsound::wallBlow`; it goes out before the dust, whose
  bullet hit it silences as the kick's does. Tunable `vr_melee_wall_volume` 0.9. With `vr_physsound 0`: the old sounds. A carried blade or
  debris, corpses, axes and swords: as before.
- **Sounds on a face**: the network rounds a contact to 1/8 unit, exactly onto the face, and Steam Audio hid it: 1 to 5 dB lost on
  average on the level, 4 to 13 on doors and lifts (which `outOfSolid` didn't know), up to 21 singly. `outOfSolid` (vr_audio.cpp) now keeps
  a place 4 units off the nearest face, on its own side; one up to 3 units deep comes out of that face, no longer through a thin
  wall towards the head. The kick's and the wall jump's own 8 units are gone.
- **Cost**: 0.1 to 0.5 us in the open (as before), 1.5 to 2.4 us on a wall (before: up to 0.6). So a voice keeps its place until it moves, and
  is looked at again ten times a second. Not covered: a rotated door, and the mix thread's stand-in guess, which knows the world alone.
- Tests: `vr_snd_test walls` (new: 6 kinds of senders against 8 units off, thin walls, the time), `kick_sound_test.py --only fist|gun`.
