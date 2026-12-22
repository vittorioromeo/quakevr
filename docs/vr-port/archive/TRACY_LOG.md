# TRACY: the log (archived 2026-12-22)

The interpreter-era QC zones with their overhead, and the validation and overhead runs of the Tracy integration (October 2026), verbatim.
The live document is [TRACY.md](../TRACY.md).

### QC zones (`vr_tracy_qc_detail`)

Since qcprofile (2026-12-01) the game code is C++ with no interpreter hooks: level 1 zones the engine's calls into it (VR_QCCpp_Run: a think, touch, use, spawn function, the player's pre/post think), named by function; levels 2 and 3 no longer add builtin zones (the game code calls builtins straight). The costly game functions (ai_run/walk/stand, FindTarget, CheckAttack, T_Damage, T_RadiusDamage, PlayerPreThink/PostThink, StartFrame, SUB_UseTargets, the armed humanoids' thinks, AD's and Copper's AI) carry `QVR_TRACY_SCOPE` zones of their own, "game: <name>", in every Tracy build. The rest of this section is the interpreter-era design.

Every QC function and builtin of a VM gets one persistent source location when its progs load (server and client
VMs, rebuilt at every load), interned by name: map changes reuse the same rows. The zone's name is the function's;
its function field says `QC function` or `QC builtin` (the capture checker counts QC zones by it); its file is the
progs' source file when the compiler kept it. Builtins whose names fteqcc stripped take the engine's table's name
(else `builtin #N`). A call costs a table lookup and Tracy's plain zone begin/end: no allocation, no string copy, no
zone text, and no callstack in any build (it would be the interpreter's loop; a QC zone's callers are its parents).

| Level | Zones | Use it for |
|---|---|---|
| 0 | coarse `QC VM` entries only | timing anything that is not QuakeC |
| 1 | + every QC function call | timing with QuakeC named: cheap enough to leave on during captures |
| 2 | + builtins except the trivial list | which builtins (traces, finds, sounds, movement) cost QuakeC its time |
| 3 | + the trivial builtins too (the old coverage) | call counts of everything; the trivial zones inflate QuakeC's times |

Trivial builtins (vector and scalar math, conversions, cached lookups: `qcTrivialBuiltins` in `vr_tracy.cpp`) are
called often and finish in well under a microsecond; a zone costs about what they measure. They were picked from
level-3 captures of `combat_48`, `play_e1m1_fight` and `play_ad_tfuma_fight` by calls a frame x mean time: `cvar_hget`
(about 100 calls a frame, 16 ns), `max`/`min`/`vlen`/`fabs`/`normalize` (14-24 ns), `makevectors` (69 ns), `isragdoll`,
`nextent`, `anglemod`, `random`, `rint`, `vectoyaw`, `sin`/`cos`, `ceil`, `makeforward`, `ChangeYaw`, plus their
unmeasured siblings. `cvar` (163 ns, a string lookup) stays at level 2. Edit the list there and its comment.

Overhead, 2026-10-16: Release-Tracy at callstack depth 8, his config, 2048 eyes, 90 Hz paced, exclusive, connected
`tracy-capture`, GPU and memory detail 0, 900-frame window, 2 reps. CPU busy p50 / p95 ms (difference from level 0's
p50); "old" is the previous implementation (an allocated, copied source location, a zone text and, in callstack builds,
a stack walk per call). QC VM is the capture's `QC VM` zone time a frame (load, warm-up and window), the QC zones'
own cost showing directly; whole-frame numbers move by +-0.3 ms between runs of the fights on their own.

| scenario | level 0 | level 1 | level 2 | level 3 | old |
|---|---|---|---|---|---|
| `combat_48` CPU | 4.34 / 5.93 * | 4.30 / 5.93 (-0.04) * | 4.30 / 6.05 (-0.04) | 4.25 / 5.78 (-0.09) | 4.91 / 6.84 (+0.57) |
| `play_e1m1_fight` CPU | 2.45 / 3.11 | 2.46 / 3.17 (+0.01) | 2.60 / 3.31 (+0.15) | 2.53 / 3.29 (+0.08) | 3.25 / 4.21 (+0.80) |
| `play_ad_tfuma_fight` CPU | 5.57 / 7.73 | 5.84 / 8.35 (+0.27) | 5.86 / 8.55 (+0.29) | 5.68 / 8.29 (+0.11) | 6.41 / 12.46 (+0.84) |
| `combat_48` QC VM ms, QC zones a frame | 0.544, 0 * | 0.584, 1034 * | 0.574, 1239 | 0.585, 1684 | 1.215, 1684 |
| `play_e1m1_fight` QC VM, zones | 0.413, 0 | 0.445, 968 | 0.454, 1147 | 0.461, 1549 | 1.027, 1549 |
| `play_ad_tfuma_fight` QC VM, zones | 1.064, 0 | 1.144, 1527 | 1.155, 1961 | 1.175, 2515 | 2.083, 2518 |

(*) Rerun on a quiet machine (worktree tghost, 2026-10-16 14:39-14:42): the second reps of `combat_48` levels 0 and 1
had overlapped a VR session on the same machine (level 1's 5.37 / 9.01 ms, which read as +0.40 and as a QC VM of 0.641);
the reruns gave 4.26 / 5.71 (level 0) and 4.28 / 6.11 (level 1), QC VM 0.544 and 0.584. Before: level 0 4.45 / 6.17,
level 1 4.85 / 7.38 (+0.40), QC VM 0.540 and 0.641; the other levels' differences moved with level 0. A QC zone now costs about 25-45 ns (old: about 400 ns), so the
levels add 0.03-0.11 ms of QC time a frame against the old 0.6-1.0 ms (and the old AD p95 +4.7 ms). Level 3 records
exactly the old zones (same counts). Guidance: capture with **1** whenever QuakeC might matter, also for timing; **2**
to see which builtins cost; **3** only for complete call counts, not for timing QuakeC's leaves.

## Validation of the foundation

Normal and profiling Release builds passed the kit checks; the normal profiler emitted its CPU/GPU report on e1m1.
A no-viewer profiling smoke exited cleanly with zero drops and no GPU queries/context allocated.

Matching v0.14.1 capture/export tools decoded a real e1m1 + 32 brick props trace with `vr_profile 0`:
1783 host frames; **171 CPU scope names / 443679 events**, **43 GPU names / 128004 events**, and
**39 Box3D scope names / 45307 events**. Two captures from one process both decoded, including an intentional
Host_Error, reload, reconnect and explicit GL query teardown/recreation (context generations 1, 2, 3).
`vr_tracy_test_stack` restored depth 1 to depth 1 after 320 nested begins/ends, overflow 0, and 65 deliberate drops.
`vr_tracy_test_error` intentionally disconnects the map with Host_Error; `vr_tracy_test_gl_reset` exercises query
destruction/recreation. These diagnostics exist only in profiling builds; use them in disposable test sessions.

Raw captures/exports and benchmark JSONs from implementation are private scratch/test outputs, not game assets.
The following measurement section records workload-specific overhead rather than a universal percentage.

### Representative overhead measurement

Three sequential repetitions of each variant, e1m1 at its spawn with `notarget`, 300 warmup frames then 1200 recorded
frames, exclusive kit slots. RTX 4090, 1024x1024 mock eyes, 4x MSAA, same config, `vr_profile 0`, coarse Tracy GPU zones,
mock fast mode. The existing `host_maxfps 250` cap keeps frame period near 4 ms; these runs measure CPU busy/GPU time
and cannot establish an uncapped FPS penalty or real-headset overhead. Raw per-run values: [archive/data/TRACY_OVERHEAD.csv](data/TRACY_OVERHEAD.csv).

| Build/capture state | Mean CPU busy (ms) | CPU range across runs (ms) | Mean GPU eyes (ms) |
|---|---:|---:|---:|
| Normal Release, compiled out | 1.0362 | 1.0107–1.0768 | 0.9858 |
| Profiling Release, no viewer | 1.1364 | 1.0821–1.2101 | 0.8484 |
| Profiling Release, connected coarse capture | 1.1015 | 1.0450–1.1815 | 0.7894 |

Mean CPU differences here were +0.1002 ms idle and +0.0653 ms connected versus normal. Connected was lower than idle,
and GPU time varied substantially, indicating run-to-run/system variability: do not attribute those differences
entirely to instrumentation or treat them as universal overhead. All nine runs completed 1200 frames with no >33 ms
hitches; profiling statuses reported zero drops. Repeat with an uncapped, representative workload and real headset
when evaluating a particular optimization; enable detailed GPU/QC scopes only as needed.


## Validation of stage 2 (2026-10-14)

Normal/default profiling optimized builds and kit QC/FGD/statics checks passed. Normal e1m1 retained the original
CPU/GPU profiler report; both build variants report `menu paths: 5 found, 0 missing`. The no-viewer profiling state
has zero drops, GPU context/pending queries 0. The legacy melee runner returned 0 with 111 hits in 111 takes (6 statistical spread flags; no melee tuning).

Matching official tools plus the native reader decoded these real captures (all have zero nesting/invalid allocation
errors and zero truncated zones):

| Workload | CPU events | GPU events | Named QC events/functions | Exact decoded checkpoints |
|---|---:|---:|---:|---|
| e1m1/e1m2, save/load, cache move/realloc/hunk reset, detail changes and Host_Error | 1,114,502 | 4,512 | 565,761 / 782 | 11 each Zone/Hunk/Cache, 1 native default |
| Hipnotic hip1m1 + native AD campaign ad_crucial (this build's integrated AD QC) | 1,464,919 | 1,713 | 802,931 / 1,301 | 21 each Zone/Hunk/Cache, 2 native default |
| Simple-CSQC Init/Shutdown, nested leaf/builtin and deliberate unsupported-client-builtin error/reload | 545,522 | 2,097 | 269,045 / 683 | 1 each named pool |
| Late connection with 32 existing bodies; first capture | 159,711 | 1,377 | detail off | 1 native default; named checkpoints also match |
| Same bodies survive disconnect/reconnect, +64 then +128, remove 224, world reload, GPU recreation | 733,505 | 4,055 | detail off | 3 native default; named checkpoints also match |

Survivor default-pool event counts were 868 alloc/130 frees and 4,553 alloc/3,427 frees in the two captures. Every
recorded checkpoint matched both the independent engine state and decoded events. Contexts advanced 1→3 with
zero drops. The CSQC fixture validates the supported Init/Shutdown path; this VR workload did not render its custom
DrawHud callback. AD uses `vr_campaign_native ad` with Quake VR progs highest; it is not unmodified external AD progs.

The optimized callstack build decoded 178,919 stacked CPU zones and 1,506 stack payloads; statistical samples and
context switches stayed zero. ETW was compile-tested only. Earlier scratch captures before the pool-announcement
fix have bad memory timestamps and are superseded by the clock/survivor/campaign captures above.


### Optimized stage 2 overhead

RTX 4090, three sequential exclusive repetitions of each state: e1m1 spawn, `notarget`, seed 7, 1024×1024 mock eyes, 4× MSAA,
`vr_profile 0`, `host_maxfps 0`, fixed game frames at 90 Hz, mock fast mode, 300 warmup and 1200 recorded frames.
These runs are uncapped throughput measurements of this scene, not a headset frame-budget/compositor measurement.
No callstacks or ETW. Detailed capture enables QC, named pool and detailed GPU events together. Native Box3D/default
allocation instrumentation and its survivor mirror are included in all profiling variants. No compile ran during
measurement. Every run recorded 1200 frames with no >33 ms hitches and zero Tracy drops. Raw per-run values:
[archive/data/TRACY_STAGE2_OVERHEAD.csv](data/TRACY_STAGE2_OVERHEAD.csv); full JSONs/scripts/captures stay private in scratch/profile.

| State | Mean CPU busy ms | CPU range ms | Mean frame ms | Mean GPU eyes ms |
|---|---:|---:|---:|---:|
| Normal Release | 1.0758 | 1.0266–1.1536 | 1.1031 | 0.7070 |
| Profiling, no viewer | 1.0288 | 1.0077–1.0519 | 1.0545 | 0.6748 |
| Connected coarse | 1.1434 | 1.1305–1.1512 | 1.1735 | 0.7053 |
| Connected QC + pool + GPU detail | 1.5053 | 1.4632–1.5600 | 1.5416 | 0.7693 |

Mean CPU differences versus normal were -0.0470 ms idle,
+0.0676 ms coarse capture and
+0.4295 ms detailed capture. Idle being faster and the
normal run range show run-to-run variability; do not call these universal instrumentation penalties. Detail has
a clear cost here; repeat with the actual workload/headset when deciding which detail modes to enable. The final
campaign annotation, non-evaluating compile-out macros and allocator transition guard were added afterward; the
annotation/hunk work runs before warmup, and disabled Release hooks already optimized away, so recorded steady frame paths are unchanged.


## Ragdoll callstack experiment (2026-10-14)

An exclusive optimized Release-Tracy depth-8 e1m1 capture at 250 FPS, QC/memory detail off and coarse GPU,
recorded 5,607,014 completed stacked CPU zones, 1,096 stack payloads and 16,188 decoded source frames.
The matching reader found zero nesting errors, unresolved frames, truncation, samples or context switches.
Eight grunts were spawned/killed with seed 7, then observed while driven, settled and awakened by a blast;
a separate mock capture proved a held shin. These are explicit zone timings, not sampled functions or scheduler data.

Narrow regions now isolate ragdoll creation/bone hulls/active updates/publication and body publication/after callbacks.
Benchmark begin annotates existing vr_bench_begin names for exact phase boundaries. No gameplay/cvar defaults changed.
Each death took 0.148-0.286 ms, including 0.082-0.132 ms for 11 bone hulls. The 35.496 ms sync hitch occurred
0.653 s before the first ragdoll creation and reproduced without callstacks (36.810 ms): bone hulls are not its cause.
Decoded stack 527 follows syncEntities -> createBody -> addPropShapes -> gunPieces -> cutGun -> convex::decompose -> jobs::parallelFor.
Six nested dispatches are annotated convex cuts; 30.414 ms remains exclusive to the coarse sync zone, so this proves
gun decomposition executes there without assigning all unscoped time to its internals. Next targeted scopes would bracket
whole decomposition/voxelisation/hull work and record cache hit/key reasons; preserve the existing concave collision shapes.

| Phase | State | Box3D mean / p99 ms per physics step (depth 8) | Mean CPU busy ms, depth 8 / depth 0 |
|---|---|---:|---:|
| Active | 8 ragdolls, 3 driven initially; 117.2 world bodies awake on average | 0.737 / 0.904 | 0.7424 / 0.5579 |
| Settled | all 88 ragdoll parts asleep, 16 other world bodies awake | 0.134 / 0.156 | 0.5686 / 0.4672 |
| Blast/contact | 95.4 world bodies awake on average | 0.659 / 0.754 | 0.7251 / 0.5340 |

The 600-render-frame active benchmark contains 171 physics steps; distinguish per-render-frame and per-step costs.
Native Solve Constraints dominates active/contact physics; pose publication and after-step callbacks remain small.
One held corpse raises Box3D mean/p99 from 0.0657/0.0831 to 0.1325/0.1899 ms per step.
Depth-8 CPU-busy overhead versus the identical connected depth-0 scenario is approximately 7% empty, 18% creation,
33% active, 22% settled and 36% contact. This is one sequential pair, not a universal overhead or tail-regression estimate.
Normal Release/QC/FGD/statics/precedence checks and e1m1 smoke passed; both optimized builds and three captures passed.
Local evidence in retained adpbrload/scratch: RAGDOLL_PROFILE.md, rag_stack_flat.tracy, rag_stack_mock.tracy,
rag_nostack_flat.tracy, analysis JSON/stack exports, and reusable rag_capture.ps1/rag_analyze.py/rag_reader.cpp.
