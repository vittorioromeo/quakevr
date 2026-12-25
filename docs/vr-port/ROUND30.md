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

## vrlayers: a VR start that an add-on's OpenXR layer stops is tried again without the layers (agent/vrlayers, 2026-12-25)
- **For the player**: when a runtime was loaded and VR then fails (`xrGetSystem`, the session, the swapchains, a crash caught in
  one) with implicit API layers on, the game starts the same runtime once more with them off, for that start only. If it works:
  "VR started without the add-on layers ...: one of them stopped it", in the console, `qvr_openxr.txt` and as a message in the game
  (on the wrist gadget by default, like every message). If not, the first try's reason is the one shown.
- **Why**: a beta 15 player's VDXR gave -6 (XR_ERROR_INITIALIZATION_FAILED) at `xrCreateSession`, not as administrator. A layer is
  suspected, not confirmed; the log now settles it.
- **Not tried again**: no headset found, no GL context of the game's own, `xrCreateInstance` failing, no layer that can be turned off.
  Once for each runtime: with Auto, the next runtime starts with its layers on again.
- **Limits**: a layer whose manifest has no `disable_environment` stays on; the log names it. Windows only (the layers are read from
  its registry). `xrCreateInstance`'s own second try drops only the debug messenger and the validation layer, never implicit layers.
- `vr_xr_api_layers 0` and the known-bad skip did nothing with an `XR_RUNTIME_JSON` set outside the game: they do now.
- `vr_backend_openxr.cpp` (start), `vr_xr_runtime.cpp` (use, layersOn); the test: `xr_runtime_test.sh` part 12.
