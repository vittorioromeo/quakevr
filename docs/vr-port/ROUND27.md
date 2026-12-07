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
