# Round 27: from 2026-12-07, towards 1.2

A per-feature reference: current behaviour only. Round 26 (2026-11-24 to 12-07, about 30,000 lines) is history:
`archive/ROUND26.md`; earlier: `archive/ROUND25.md` to `archive/ROUND22.md`. Grep them; never read one whole.

Open work and bugs: BACKLOG.md.

## Adding a section

One short section per feature, appended at the end (never rewrite others' sections; the file merges as `union`):
a heading "## <what it does> (branch agent/<name>, <date>)", then what it does, settings and defaults, files, tests with their
numbers, open issues. Fold a follow-up into its feature's section instead of adding a new one. Start ROUND28.md when
this file passes about 2,000 lines.

## The server tick made cheaper: vr_svtickprof, the wall torch fire test, the rigid bodies' buried test (branch agent/svtickopt, 2026-12-07)

- `vr_svtickprof start | print [rows] [caller rows] | stop | reset` (vr_svtickprof.cpp; Debug > Profiling and Memory):
  Host_ServerFrame's time by part (engine phases, SV_Move, links, every game entry function and builtin by name), own
  and inclusive, with callers; works on the Quest. `SvProfNamedScope("name")` times any other piece.
- VR_WallTorch_FireAt reads the fire spots straight and skips those over 50 units away (`sv_perf_off 65536`: the walk).
- keepInWorld (vr_rigid.cpp) keeps a rigid body's buried() answer with all its inputs (`shapeKeyOf`, origin, angles,
  frame, world) and asks again only when one changes (`sv_perf_off 131072`: always; `vr_prop_query_verify 1` checks).
- Same results (state hashes equal off/on in ad_sepulcher, fight48, gore crowd, hip1m1). Quest 3 ad_sepulcher tick 4.04 ->
  3.45 ms, frames held at 72 Hz (fixes off: 4 of 9 windows at half rate); PC 1.25 -> 0.98 ms. Details, proposals S2-S6:
  archive/ROUND26.md "svtickopt", "svtickopt2"; qvr-kit review/perf_1207/svtickopt.md.

## Fewer GPU timer queries and less second-eye set-up a frame (branch agent/eyerepeat, 2026-12-07)

qeyeprof's proposals E6 and E7 (qvr-kit review/perf_1207/qeyeprof.md).
- **E6, what the "~200 state reads" were:** `vr_gl_get_report` (new; Debug > Profiling "GL State Reads Report": the first
  call starts counting, each next prints per frame by call site, `stop` ends it; glquake.h's `VR_GLGET_SITE` on glGet*,
  glIsEnabled, queries, flushes, fence waits) finds **no glGetIntegerv a frame** in the PC's desktop or `-glescompat`
  profile nor on the Quest: the "sync" kind's ~180-200 calls were the always-on profiler phases' GPU timestamps
  (vr_profile.cpp beginPhase/endPhase: 49 pairs a frame) and their read-backs. Now only the eyes' phases (dynamic
  resolution's input, the wrist FPS counter's GPU) are timed in every frame; the other phases in 1 frame in 8
  (`phaseGpuEvery`), and in every frame while the perf recorder (`vr_perf_record`) or vr_bench records. Their averages
  (the log's and vr_memstats' per-phase GPU columns) divide by the frames they were timed in (`PhaseSums::gpuFramesAll`).
  `r_perf_off 268435456`: every phase every frame, as before. Calls a frame 182 -> 32 (Quest and PC).
- **E7:** the second eye already took the first's transform, light point and instance data (vr_alias_eye_cache). Now
  also the finished light (`R_AliasFinishShared`: where the shader adds the dynamic lights per pixel, `vr_dlight_models
  1`, the default; not your body's flat form; not view entities, whose finish writes the bare hands' light) and the view
  entities' instance data (`VR_AliasEyeShareable`): every one but your two jointed hands (with bare forearms they take
  your body's light as last drawn, which differs between the eyes). `r_perf_off 134217728`: as before.
  `vr_alias_eye_cache_stats` now also prints what the second eye still makes and the check's finished lights that differ.
- **Same output:** `vr_alias_eye_cache 2` (each kept part made again and compared): 0 differ, instance data and
  finished light, in the hub (bracers and bare forearms), a 6-monster firing-range fight, e1m1 and ad_sepulcher (-game ad).
  A cross-run rows hash or pixel A/B is not possible (the scenes are not deterministic run to run: two runs with
  `r_perf_off 268435456` hashed differently). stereo_single_es_test 16/0 (two-pass eyes as single-pass).
- **Quest 3** (release APK, his config, posed, `vr_profile_detail 2` + `vr_profile_glcalls 1`, 3 launches with the scenes
  rotated, each variant twice a scene in a rotated order n s e e s n; per launch differences off minus on):
  E6 off: GL "sync" time +0.10 / +0.12 / +0.13 ms a frame (hub / fight48 / AD, every launch), CPU busy hub +0.17..+0.25
  (3 of 3), AD +0.32/+0.41/-0.23, fight48 noisy. E7 off: eye R CPU hub +0.07..+0.09, AD +0.08..+0.12, fight48
  +0.15..+0.46 ms (every launch); CPU busy within noise. Both kept **on** (r_perf_off 0). Logcats and parses:
  F:/QVR-Work/eyerepeat/ (run_run_r*.logcat; scratch/qer/parse.py, mkcfg.py in the tree).
- Files: glquake.h, vr_glsafe.cpp (the site count), vr_profile.cpp/.hpp, vr_main.cpp (sampled phases), r_alias.c,
  vr/iw/r_alias_caches.c, vr_render.cpp, vr_view.cpp/.hpp, vr_api_render.h, vr_lighting.cpp (E7), gl_rmain.c (the bits),
  vr_menu_debug.inc.
- Open: with `vr_dlight_models 0` (the Low preset) the second eye still finishes every light (its own dynamic light list;
  comparing the eyes' lists would let it share those too).
