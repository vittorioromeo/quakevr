# Profiling with Tracy

How to build Quake VR with the Tracy profiler, take a capture and read it: a current guide for developers.

Quake VR vendors the official Tracy **v0.14.1** client, BSD licensed. Use matching v0.14.1 viewer and capture/export
tools from https://github.com/wolfpld/tracy/releases/tag/v0.14.1. The viewer/tools are not bundled with the game.

## Build and connect

The Tracy builds are CMake presets (CMakePresets.json; docs/vr-port/BUILD_SPEED.md, "Building with CMake on
Windows"): **release-tracy** (ThinLTO, as release-lto, with Tracy's client) and **release-tracyfull** (no ThinLTO; zone
call stacks at depth 8, sampling and context switches). In Visual Studio (File > Open > Folder on the repository root)
pick the preset in the configuration toolbar; from a plain PowerShell, `qvr build release-tracy` (qvr.ps1). From the
repository root, the helper builds release-tracy with the options below:

```powershell
./Misc/quakevr/build_tracy.ps1
```

The equivalent direct CMake commands are:

```powershell
cmake --preset release-tracy
cmake --build --preset release-tracy
```

No extra option is required: the preset sets `QVR_TRACY=ON`. Each preset has its own folder
(`build/win-release-tracy/ironwail.exe`, `build/win-release-tracyfull/ironwail.exe`; Misc/quakevr/qvr_paths.py knows
them), so the normal release/debug outputs are preserved. Those configurations compile Tracy out by default: no client,
listener, queries, Box3D instrumentation or wrapper state. Normal builds keep the existing in-game profiler. Disabled C
argument hooks are non-evaluating macros, so string lookups, resource expressions and conversions disappear even without
optimization; resource walks and capture metadata are also guarded by the profiling build/connection.

Launch the profiling executable with the same game arguments as the normal one (and from the same working directory).
Open Tracy v0.14.1 and connect to **127.0.0.1:8086**. The client is on demand and localhost only. By default, system
tracing, statistical sampling and callstacks are disabled; administrator privileges are unnecessary. Tracy's crash
handler remains disabled in every configuration, so the game's crash reporting stays in charge. Only one game can use
the default port: close other profiling builds first.

Capture is independent of `vr_profile`; leave that at **0** to avoid duplicating expensive detailed profiling.
Existing `vr_profile`, panel, CSV captures and benchmark commands remain functional in either build.

| Profiling-build control | Default | Purpose |
|---|---|---|
| `vr_tracy_status` | command | Connection, nesting depth, drops, GPU pending queries and context generation |
| `vr_tracy_gpu` | 1 | Enable GPU zones; 0 keeps CPU tracing and drains pending GPU timestamps |
| `vr_tracy_gpu_detail` | 0 | 0: whole 3D, eyes (and the single-pass multiview pass), shadow maps and window view; 1: every GPU scope, and the draws split where one call drew several passes (see "Full capture") |
| `vr_tracy_render_detail` | 0 | Per-model draw steps (r_alias.c: `alias model`, `alias frame`, `alias light point/finish`, `alias vr instance`, `alias smooth`, `alias motion`, `alias shadow model`): a few zones a model an eye |
| `vr_tracy_physics_detail` | 0 | A zone per server edict a tick, by its movetype (sv_phys.c) |
| `vr_tracy_preset full\|off` | command | Every detail cvar for a full capture, or all back to the defaults (Debug > Profiling and Memory: "Tracy Full Capture Preset") |
| `vr_tracy_qc_detail` | 0 | Game entry zones (see "QC zones"): 0 off (coarse `QC VM` only); 1 a zone named by the game function at each engine call into the game code |
| `vr_tracy_memory_detail` | 0 | Live baseline and allocation/free/reset events for Zone, Hunk and Cache |
| `vr_tracy_test_memory` | command | Realloc, forced cache relocation, hunk reset, detail changes and independent byte/count checks |

GPU queries are allocated lazily after the first connection. Collection only reads available results, never waits
per frame. Context/connection initialization synchronizes a timestamp once; exclude that warmup from measurements.
The existing always-on phase timers remain enabled for in-game stats. Default Tracy GPU coverage is coarse to avoid
duplicating all their queries. Detailed GPU zones and many tiny CPU zones can change performance: measure the
profiling overhead with the workload and settings you are investigating.

### QC zones (`vr_tracy_qc_detail`)

The game code is C++ (since 2026-12-01), so there is no interpreter to hook. Level 1 makes a zone of each call from the
engine into it (`VR_QCCpp_Run`: a think, a touch, a use, a spawn function, the player's pre and post think), named by
the game function. It costs about 25-45 ns a zone, so capture with 1 whenever the game code might matter. Levels 2 and 3
add nothing any more (they were the interpreter's builtins). The costly game functions (`ai_run`/`walk`/`stand`,
`FindTarget`, `CheckAttack`, `T_Damage`, `T_RadiusDamage`, `PlayerPreThink`/`PostThink`, `StartFrame`, `SUB_UseTargets`,
the armed humanoids' thinks, AD's and Copper's AI) carry `QVR_TRACY_SCOPE` zones of their own, "game: <name>", in every
Tracy build.

The interpreter-era design and its overhead tables are in [archive/TRACY_LOG.md](archive/TRACY_LOG.md).

## Command-line capture

Start capture before launching the profiling game, or attach to a running one:

```powershell
tracy-capture.exe -a 127.0.0.1 -o quakevr.tracy -s 30
tracy-csvexport.exe quakevr.tracy > cpu.csv
tracy-csvexport.exe -g quakevr.tracy > gpu.csv
check_tracy_capture cpu.csv gpu.csv --box3d
```

Omit `-s` to record until the game exits. `-f` explicitly permits overwriting your own capture output.
The capture checker verifies engine CPU scopes, both GPU eyes, valid GPU durations and optionally Box3D zones.
For headless kit tests, `run.sh --exclusive <name> -Tracy ...` selects the separate build while preserving run slots.
Use `--exclusive` for timing comparisons. A capture taken during shutdown can contain truncated final zones;
compare completed zones and warm frames. Use the viewer for frame, thread, call-tree and GPU timeline analysis.

## Full capture (`vr_tracy_preset full`)

One command sets every detail cvar for a capture meant to name where all the time goes; `vr_tracy_preset off` puts
them back to their defaults. Both are on Debug > Profiling and Memory ("Tracy Full Capture Preset", "Tracy Detail Off
(Defaults)"); `vr_tracy_status` prints the levels.

| cvar | full | what it adds |
|---|---|---|
| `vr_tracy_gpu` | 1 | GPU zones at all |
| `vr_tracy_gpu_detail` | 1 | every pass its own GPU zone, per eye (below) |
| `vr_tracy_qc_detail` | 1 | a zone at each engine call into the game code (see "QC zones") |
| `vr_tracy_physics_detail` | 1 | each server edict's physics by movetype |
| `vr_tracy_render_detail` | 1 | each alias model's draw steps |
| `vr_tracy_memory_detail` | **0** | left off: its allocation events cost about 5 ms of CPU a frame in a fight (`combat_48` busy p50 7.4 against 2.5 ms); turn it on by hand for an allocation capture, never a timing one |

Overhead, 2026-10-17 (Release-Tracy, `combat_48` 900 frames at 90 Hz paced, 2048 eyes, exclusive, connected
`tracy-capture`, the mock headset): CPU busy p50 / p95 / mean **2.49 / 3.78 / 2.61 ms** at the defaults against
**2.40 / 3.94 / 2.53 ms** with `vr_tracy_preset full`; GPU eyes 4.73 against 4.77 ms. That is within the run-to-run
noise (+-0.3 ms). The capture is about 3 times larger: 30 against 11 MB for the 25 s run.

Steps for a VR capture:

1. Build **release-tracy** (`./Misc/quakevr/build_tracy.ps1`) and start its `ironwail.exe` as usual (one Tracy game at a
   time).
2. Start the capture before the game, or attach: `tracy-capture.exe -a 127.0.0.1 -o quakevr.tracy` (or the viewer's
   Connect).
3. In the console (or Debug > Profiling and Memory): `vr_profile 0; vr_tracy_preset full`. Load the map after it, so the
   capture context records the levels and the load is covered.
4. Play (a 60 s fight is plenty). Quit or stop the capture; `vr_tracy_preset off` restores the defaults.
5. Export as usual (`tracy-csvexport -u -p`, `-g`).

GPU zones with `vr_tracy_gpu_detail 1`, under `eye L`/`eye R` (or `eyes: single pass`):

| Pass | Zone(s) |
|---|---|
| depth pre-pass (world and brush models) | `depth prepass` (inside `world` / `brush entities`) |
| world opaque, parallax, PBR, shadows, **carved decals** | `shading: opaque (parallax, carved decals)`; fences `shading: fences`, sky layers `shading: sky` |
| world against brush entities | `world`, `brush entities` (split only in this mode: the brush entities then miss the world's pre-pass, so the world shades a few more pixels) |
| alias models | opaque pass: `alias: world models` (monsters, items, gibs) and `alias: player models` (hands, body, gloves, held and holstered gear); translucent: `alias`; `view model`, `sprite models` |
| water, sky, particles | `water` (opaque and translucent), `sky`, `particles` (classic), `vr particles`, `sprites`, `half size`, `vr scene distances` |
| decals | `decals` (the stuck decals), `permanent decals bake`, `permdecal quads/clears/table`, `wounds`, `blob shadows` |
| lights and shadows | `lights` (clustering), `shadow maps` > `map light world`, `atlas clear`, `dlight shadows`, `portal light shadows`, `map light shadows` |
| TAA, render scale, post | `taa`, `taa mask/resolve/apply`, `resolve/warp`, `postprocess`, `bloom`, `upscale`, `refraction resolve`, `heat haze`, `haze` |
| mirror, window, UI | `mirror`, `window view`, `spectator`, `ui`, `hud panel`, `menu panels`, `hidden area`, `portal`, the gadget's zones |
| runtime | `xr acquire`, `xr release`, `xr submit` (the GPU between the eyes: the runtime's work on our context and its waits) |

The carved decals' parallax march has no pass of its own: it runs in the world's opaque shader. Measure it by A/B
(`vr_decal_carve 0`) in the same scene. Blood streams draw as particles, so they are in `vr particles`, and gore draws
as alias models and particles.

CPU additions: `console command` (the command in its text: `map`, `exec`, a cvar), `spawn: ...` (SV_SpawnServerRun's
steps), `model metadata and file`, `load alias/brush/sprite model`, `alias replacement md3/md5`, `frame setup: ...`,
`alias flush`, the Box3D sync and pre-step steps, `particle light: lightmap pass`, `text3d layout`,
`shadow alias layered draw`, `Job serial chunks`, and every OpenXR call (`xrWaitFrame`, `xrBeginFrame`,
`xrSyncActions`, `xrLocateViews`, `xrAcquireSwapchainImage`, `xrWaitSwapchainImage`, `xrReleaseSwapchainImage`,
`xrEndFrame`; the mock headset has none of them). Each `Job execute` carries its poster in its text
(`<posting zone> @ file:line`): group by it in Find Zone ("user text").

Plots added: `Frame CPU busy ms` and `Frame period ms` (the always-on phase timers' last frame), `GPU eyes ms` (the
newest read back, a few frames late), `Render scale` and `Eye render width`, `Process working set bytes` and
`Process private bytes` (every 60 frames).

## Coverage and integration API

The foundation routes all existing C `VR_ProfileBegin/BeginGPU/End` and C++ `QVR_PROFILE/QVR_GPU_PROFILE` scopes into
Tracy: rendering, named VR/OpenXR phases and existing gameplay/physics scopes. Box3D's native CPU instrumentation
is enabled, including its worker solver zones. Main and job-pool threads are named. The unnamed frame set is the
host frame; Box3D uses a separate **Box3D** frame set, so substeps do not pollute host-frame counts.

`Quake/vr/vr_tracy.h` exposes wrappers that compile to no-ops in normal builds:

```cpp
qvr::tracyprof::Scope scope{"load texture"}; // worker-safe, copied name, caller file/line
VR_TracyText(resourceName);                  // copied dynamic annotation of this zone
```

The C equivalent with return cleanup is `VR_TRACY_SCOPE("load texture");` (one per lexical block); Clang's
cleanup attribute handles ordinary returns, and the host recovery boundary handles longjmp. Legacy explicit
`VR_TracyBegin("load texture", 0); ...; VR_TracyEnd();` still requires balanced scopes and literal/process-lifetime
names. Dynamic annotations are copied and can be transient. The legacy in-game profiler remains main-thread-only: use
the Tracy-only wrapper, not `QVR_PROFILE`, in worker jobs. Existing bridged scopes point at the bridge source in Tracy;
new C scopes and C++ `Scope` use their caller file/line. Native Box3D zones keep their original file/line.

CPU stacks are per-thread and bounded at 256, with a bounded process-lifetime source-location cache (1024 names).
Overflow suppresses entire zones while preserving nesting; `vr_tracy_status` reports drops. Shared source locations
survive worker exit. GPU timestamps use a 4096-entry ring and reserve every open zone's end before accepting another
zone; a full ring drops whole zones rather than blocking. Connection IDs suppress cross-session ends. Main-thread
non-local Host_Error/Host_EndGame exits explicitly close outstanding bridge zones at the setjmp recovery boundary.
Before GL destruction, queries are deleted with the context current; the next connection/frame recreates them.
Tracy's 8-bit GPU context identifier is never wrapped: after 254 reconnect/recreation generations, restart the game
to restore GPU tracing (CPU tracing still works).

Stage 2 adds the following targeted coverage, independent of `vr_profile`:

| Area | Captured data and scope |
|---|---|
| Game code | Coarse `QC VM` with server/client annotation; level 1 adds a zone at each engine call into the game code (see "QC zones"). Nested entry/reentry and Host_Error use the same bounded recovery stack. |
| Jobs | Enqueue, actual execute (including a claiming main/waiting thread), wait-or-claim, blocking atomic wait, parallel dispatch/join and chunks. Workers retain names; source locations identify new call sites. Queue entries, executed/claimed tasks and parallel-loop counters. |
| Loading | File open/load, model preparation, texture preparation and GL upload, image decode/decompression, map load and save/load. Resource paths use copied annotations where available; vendor decoder inner loops are not individually instrumented. |
| Simulation/CPU | Server physics, network receive and audio update, plus all existing gameplay, ragdoll, rendering, OpenXR and native Box3D CPU regions. Wait regions are explicit CPU zones; there is no automatic lock ownership graph. |
| Frame plots | Draw calls over all views, alias triangles, world/sky polygons, classic active particles. These are engine counters, not an automatic GPU hardware counter set. |
| Periodic plots | Server edicts, visible client entities, published ragdolls/bodies, named pool bytes, registered VR scratch/cache totals and summed capacity by system; sampled once per 60 connected frames. Texture bytes are an RGBA estimate including mip/cubemap/depth multipliers, not measured VRAM or all framebuffer/buffer allocations. |
| VR timing | OpenXR predicted display period and estimated skipped display periods from predicted-time deltas in the current reporting window. They are not runtime-reported dropped/compositor frames. Mock starts reset unknown values to 0 ms and -1 respectively; otherwise plots retain the last reported runtime values. |
| Memory | Detail-controlled exact physical Zone/Hunk/Cache block events; native Box3D/default events remain available in coarse capture, with a worker-safe live mirror for late attach/reconnect. General heap allocation tracing, total process RSS and allocator internals are outside this coverage. |

Pool detail starts with a live baseline and handles frees, zone realloc, cache relocation and hunk low-mark resets.
Turning detail off closes its recorded baseline using MemoryDiscard; re-enabling snapshots current live blocks.
Only pools already announced in the current session are discarded: the v0.14.1 server does not advance its serial
clock for an unknown discard pool. Fresh/reconnected sessions start with allocations. Connection/detail snapshots are
deferred while a hunk header is temporarily uninitialized during cache relocation; cross-session frees are rejected, and
Host_Error clears the transition guard. The Box3D adapter changes
only its two allocation profiling macros, preserves native requested-byte sizes/default-pool events, and replays
surviving allocations before later native frees. Its independent reference is `b3GetByteCount`.

Named pool bytes include block headers/alignment. Hunk contains the Zone backing allocation, so pool totals are
not additive. Registered VR capacities use the existing `vr_memstats` accounting, including nested held capacity;
they are resource accounting rather than a complete malloc trace. Live blocks at a capture boundary are surviving
engine allocations, not automatically leaks. Heavy walks run at session/detail transitions or periodic samples.

`Capture context` annotates map, active campaign/native-launch flag, game directory, renderer, backend/runtime,
eye/window resolution and the existing benchmark settings catalogue, plus all PBR/parallax controls.
`native_launch` is the existing launch-detection API for `-game quakevr`, not an assertion that external campaign progs
were loaded. QC/memory/GPU detail flags are included. Take a new capture/context after changing graphics settings within
the same map. Tracy shows our CPU time in OpenXR and our GPU commands; compositor internals, Virtual Desktop
encoding/transport, and native headset runtime drop statistics remain outside the trace.

### Optional callstacks and Windows system tracing

```powershell
./Misc/quakevr/build_tracy.ps1 -CallstackDepth 8
./Misc/quakevr/build_tracy.ps1 -SystemTracing
./Misc/quakevr/build_tracy.ps1 # restore the default no-admin build before measurements
```

`-CallstackDepth` accepts 0–32 (default 0); it records stacks at instrumented CPU zones, not every function call.
QC zones never record one: a QC zone's callers are its parent zones.
Use the matching optimized executable/PDB for useful symbols. The engine pool adapters emit allocation
addresses/sizes/lifetimes, not allocation callstacks. Baselines cannot reconstruct original allocation callsites from
before attachment. `-SystemTracing` enables the official Windows ETW scheduler/context switch and statistical sampling
paths; Tracy requires administrator privileges for its kernel session. It was compile-tested only; unattended tests
never launched an elevated tracing session. Explicit CPU zones/wait markers, optional zone callstacks, statistical
samples and OS context switches are different datasets. The default build has the first dataset, with zero statistical
samples and zero scheduler context-switch events.

The equivalent CMake options are `QVR_TRACY_CALLSTACK=8` and `QVR_TRACY_SYSTEM_TRACING=ON` (e.g.
`cmake --preset release-tracy -DQVR_TRACY_CALLSTACK=8`); the preset release-tracyfull has both. Every variant stays in
its preset's own folder; normal outputs remain separate. Debug > Reports
contains Tracy status/detail/self-test controls in profiling builds and a build-information row in normal builds.

### Headless memory/nesting validation

`Misc/quakevr/tracy_capture_check` builds a test-only reader against pre-staged official v0.14.1 source, Capstone
6.0.0-Alpha10, zstd v1.5.7 and PPQSort v1.0.6. Set `TRACY_SOURCE`, `CAPSTONE_SOURCE`, `ZSTD_SOURCE` and
`PPQSORT_SOURCE` to existing directories in CMake; it never downloads dependencies. Apply Tracy's official
`cmake/ppqsort-semaphore.patch` to the private PPQSort source (Release also disables its debug instrumentation).
Run `qvr_tracy_capture_check capture.tracy --stage2` for required CPU/QC/jobs/loading/GPU/pool coverage, nesting,
allocation lifetime and decoded byte/checkpoint reconciliation. Omit `--stage2` for a coarse/partial capture.
The official `tracy-csvexport -u -p capture.tracy` additionally exports plot samples.

Independent live allocator walks validate Zone/Hunk/Cache counts/bytes, and Box3D validates against its native byte
counter. The reader reconstructs actual allocation/free/discard events and matches those bytes at each captured
checkpoint. No IGNORE_MEMORY_FAULTS option is used. Raw test captures stay private in scratch.

## What it costs

Measured in October 2026 (RTX 4090, the mock headset); the runs, their tables and the validation of the integration are
in [archive/TRACY_LOG.md](archive/TRACY_LOG.md).

- A Tracy build with no viewer, or with a coarse capture, is within the run-to-run noise of the normal build (about
  0.1 ms of CPU a frame on e1m1).
- `vr_tracy_preset full` is within the noise too (above); `vr_tracy_memory_detail` is not (about 5 ms a frame in a
  fight).
- Zone call stacks at depth 8 cost 7% of the CPU time in an empty scene and about a third with ragdolls moving: use them
  to find who calls what, not to time.
- These are the mock's numbers: measure again with the workload and headset in question.

The profiling builds have three self-tests: `vr_tracy_test_stack` (nesting past the limit), `vr_tracy_test_error` (ends
the map with a Host_Error) and `vr_tracy_test_gl_reset` (GPU queries made again). Use them in disposable sessions.
