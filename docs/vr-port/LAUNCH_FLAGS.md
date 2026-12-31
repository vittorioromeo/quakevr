# Launch flags Quake VR adds

A current reference, for players, packagers and test scripts. Ironwail's own flags (`-window`, `-width`, `-basedir`,
`-game`, `-nosound`, `-condebug`, ...) are upstream's and not listed here. Naming follows upstream: lowercase, no
separators (`-nosound`, `-noclipcontrol`).

**Prefer a cvar.** A setting that can wait until the `+` commands run (after the configs) is a `+cvar value` on the
command line, not a new flag. A flag is for what must be known earlier (before the window, the VR backend, the thread
pool or the configs) or for a one-run version of an archived cvar. Where something must be read before the `+`
commands apply, the engine reads the `+cvar` from the command line early (`+vr_backend`, `+vr_enabled`,
`+vr_xr_runtime`, `+vr_jobs_threads`) instead of adding a flag.

## Flags

**The start's question** (VR or flat screen) is never asked by a dedicated server, on Android, with `-vrmode` or
`-flatscreenmode`, a remembered choice (`vr_start_in` 1 or 2), `-ragtool`, `-bugreport`, `-prepare*`, `-evalcopy`,
`-cmdinbox`, `-nostartmap`, `-foreignconfigs`, `-unattended`, `-hidemirror`, `-vrmock`, `+vr_backend`, `+vr_enabled`,
`vr_enabled 0`, a backend other than OpenXR, or a test run (`QVR_TEST_BACKGROUND`, `QVR_TEST_HIDDEN`,
`QVR_NO_ERROR_DIALOG`; `+vr_startmode_test 1` asks there too). Tested by `Misc/quakevr/startmode_test.sh`.

| Flag | What it does | Who uses it |
|---|---|---|
| `-vrmode` | Play in VR: the start asks nothing (vr_startmode.cpp). Without it or `-flatscreenmode` a start asks "VR or flat screen?" (VR after 15 s without an answer; Remember My Choice sets Options > Start Game In) | Setup's shortcuts, Play button and Steam launch options, `QuakeVR.bat`, the Linux launcher, qvr.ps1 |
| `-flatscreenmode` | Flat-screen mode: the VR gameplay on the desktop, no headset (vr_flatplay.cpp); nothing asked, no VR runtime started. With `-vrmode` too: flat | the installer's flat shortcut, `QuakeVR Flat Screen.bat`, README, ~180 tests |
| `-diagnostics` | Diagnostics mode for this run only (`vr_diagnostics 1` is the saved setting) | the diagnostics shortcut, INSTALL.md, xr_runtime_test.sh |
| `-nosteamapi` | Steam not contacted: no achievements nor playtime (vr_achievements.cpp). Any run nobody plays (the question's list above, the mock headset) never does either | players who don't want them; achievements_test.sh |
| `-bugreport` | The bug report bundle (vr_runlogs.cpp) | the bug-report shortcut, docs |
| `-hidemirror` | No desktop window, the game always "focused": a standalone headset's (the Steam Frame) | Steam Frame players, the Linux/WSL kit runs |
| `-unattended` | Nobody wears the headset: its presence sensor (XR_EXT_user_presence) is ignored | the Quest's unmanned perf scripts, xr_runtime_test.sh |
| `-glsafe` | Graphics safe mode for this run (`vr_glsafe 1` is the saved setting) | players after a start-up crash (INSTALL.md troubleshooting) |
| `-noglsafe` | No automatic safe mode | Quest APK READMEs |
| `-ragtool` | The ragdoll tool (vr_ragtool.cpp, RAGTOOL.md) | the author |
| `-prepare <file>`, `-preparerelight`, `-preparepictures [only[,all\|,missing][,<campaign or arena>]]` | The installer's preparation run (vr_prepare.cpp); the last: the hub gate's pictures, at its end or alone | the installer, `vr_gate_pictures` |
| `-preparemaps <map,map,...>` | With `-prepare`: only those maps, every cached product written (the shipped cache, CACHES.md) | make_shipped_cache.py |
| `-preparehulls [map,map,...]` | With `-prepare`: Quake's and the mission packs' maps (or those listed) loaded once for their hull trees | the installer |
| `-noconfigwrite`, `-noautoexec` | No config written at quit; autoexec.cfg skipped | the installer, the kit, tests |
| `-foreignconfigs` | Other engines' start-up configs allowed (they run before the `+` commands: no cvar can say it) | kit run.ps1, qvrprof.sh, mp_harness |
| `-testcopyhang <n>`, `-preparehang` | Tests: the first `n` copies `vr_gate_pictures` starts hang at their start (the second flag is what such a copy gets) | gate_pictures_hang_test.py |
| `-evalcopy` | A background copy of the game the game itself starts (the motion review's, `vr_gate_pictures`'s): never starts copies of its own, and its start-up logs are `startup_copy.log` and `crash/startup_steps_copy.log` | the engine itself |
| `-nomapindex` | No map index or Slipseer fetch | the installer, ~50 tests |
| `-noaddons` | The add-on server is not asked for its list | ad_hub_test.sh, dwell_maps.sh, dedicated_smoke.py, the engine's own copies |
| `-nostartmap` | No tutorial or hub map at start | mp_harness, mp_test |
| `-loopbackonly` | Networking on 127/8 only (before the drivers start) | the MP tests, scenario_check |
| `-natgateway <port>` | The NAT test shim (net_dgrm.c) | mp_test, mp_nat |
| `-cmdinbox <path>` | A command inbox file the game polls (vr_mptest.cpp) | the MP harness, hub_start_test |
| `-condebugfile <path>` | `-condebug`'s log somewhere else | mp_harness |
| `-windowpos x y` | The window's position | mp_local.ps1 |
| `-nomic` | No microphone capture | the MP harness |
| `-fakeandroid` (`QVR_FAKE_ANDROID`) | Android's paths and limits on the PC (no child processes among them) | questogg_test.sh, questdefaults_test.sh |
| `-memguard` (`QVR_MEMGUARD`) | Page-guarded allocations (a use-after-free hunt) | debugging only |
| `-novkwindow` | The game without a window or a device: nothing is drawn | questcrash_preset_test.sh, undrawn runs |
| `-vkmobile` | The Quest's form of the renderer on the PC: its shader pack, its pipelines, and only what its device has | gles_render_test.sh, stereo_single_es_test.sh, golden.py, bench cfgs |
| `-vkdebug` | Vulkan's validation layer and the passes' names (diagnostics mode turns it on too) | the renderer's tests, by hand |
| `-vkfullwarm` | On the Quest every sample count's pipelines of both its groups (`quest` and `mobile` in `pipelines.txt`) made at start, not only the chosen count's of `quest` | the memory comparison, selftest.py |
| `-vkwarm <group>` | The start waits for another group of pipelines (`play`: a first start on a slow headset) | the loading panel's tests |
| `-vkrecordpipelines <file>` | The pipelines a run asks for written to a file, for `Quake/shaders/pipelines.txt`; each draw waits for its own | by hand, when a draw is new |
| `-vkcache <file>`, `-vkcacheread` | The pipelines' file somewhere else; read, never written | the renderer's self-tests |
| `-vkpack <folder>` | Another shader pack than the built-in one | pack trials |
| `-vknocheck`, `-vkgoon` | A developer build's own checks of the renderer's calls off; or on, without stopping at the first error | debugging only |
| `-vkold` | The device treated as an older driver's: the start's message is checked | by hand |
| `-vknoalphatoone` | Simulates a device without `alphaToOne` to test the MSAA cutout fallback | by hand or with `-vkselftest draws` |
| `-vkselftest <what>`, `-vkseed <n>`, `-vkseen`, `-vkwarmlist <file>` | The renderer's self-tests instead of the game | Misc/quakevr/vulkan/selftest.py |

## Deprecated (until 1.3)

Each still works and prints a note at start-up naming its replacement.

| Old | Now |
|---|---|
| `-vrmock` | `+vr_backend mock` (read from the command line before the configs) |
| `-vr-hide-mirror` | `-hidemirror` |
| `-vr-unattended` | `-unattended` |

## Removed in 1.2

| Flag | Instead |
|---|---|
| `-jobs <n>` | `+vr_jobs_threads <n>` (read from the command line when the pool is made) |
| `-mpnetversion <n>` | `+vr_net_test_version <n>` (test cvar) |
| `-netlookupdelay <s>`, `-netlookupfail` | `+vr_net_test_lookup_delay <s>`, `+vr_net_test_lookup_fail 1` (test cvars) |
| `-campaignmissing <folder>` | `+vr_mp_test_campaign_missing <folder>` (test cvar) |
| `-glesfull` | `+vr_gl_world_lite 0` |
| `-glsafeauto`, `-nochildprocesses` (use `-fakeandroid`), `-rangerhead_nodetail`, `-shadersasynctest`, `-shaderloadshot`, `-epicmanifests` | nothing: nobody passed them |
| `-zone` (upstream's) | nothing: the heap has no maximum since 1.1 (ignored) |

Every flag added to the engine gets a row here (name, what it does, who passes it).

## Removed with OpenGL (the Vulkan renderer)

| Flag | Instead |
|---|---|
| `-glescompat` (`QVR_GLES_COMPAT`), `-glesclipcontrol` (`QVR_GLES_CLIP_CONTROL`), `-glesnoext` (`QVR_GLES_NOEXT`) | `-vkmobile` |
| `-glesdebug` and its words (`QVR_GLES_DEBUG`), `-glesdefine` (`+vr_gles_define`) | nothing: they worked around OpenGL ES drivers |
| `-shadersasync` (`QVR_SHADERS_ASYNC`), `-noparallelshaders` | nothing: shaders are compiled with the game, their pipelines always made beside the frames |
| `-glfakevendor`, `-noviewportlayer`, `-nobindless` and the rest of upstream's `-no<glcap>` | nothing |
| `-glmarkers` | `+vr_gl_markers 1` |
