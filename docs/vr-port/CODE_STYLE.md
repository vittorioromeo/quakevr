# Code conventions (Quake/vr)

How the VR module keeps state, and what it builds on. Formatting is clang-format's (next section); the rest of the
style (naming, comments) is the surrounding code's: read a neighbouring file and write like it. Where a feature lives,
a frame's flow and where new code goes: [ARCHITECTURE.md](ARCHITECTURE.md).

## Formatting and clang-tidy

Our first-party C/C++ is clang-formatted and clang-tidy-checked (his ask, 2026-12-01: "automatic clang-format and
clang-tidy checks to our first-party code", from Zancle's configurations). The tools are Visual Studio's own LLVM
(`VC/Tools/Llvm/x64/bin`, found as the toolchain finds clang-cl: `qvr_paths.find_llvm`, `QVR_LLVM_DIR` to override).

- **Scope**: `Misc/quakevr/clang_scope.txt`, one list both checks read: `Quake/vr/vr_*`, the 24 split headers
  (`Quake/q_*.h`, `client_seat.h`, ...; not the generated `q_glapi.h`), `Tools/qvr_checks`, and the game code
  `Quake/game` (format only, not tidy: a `-tidy` line) with its own `Quake/game/.clang-format` (tabs, `f (x)`, no column
  alignment, comments kept whole); a tool reading game code parses tokens, not spacing (`Misc/quakevr/game_src.py`:
  `tight`, `logical_lines`), since clang-format moves spaces and line breaks. Out: Ironwail's own files
  and every hook in them, `Quake/vr/iw/*.c`,
  `Quake/vr/external`, `Quake/thirdparty`, generated files (`Quake/vr/cvars`, `Quake/vr/tunables`, the generated
  `vr_*.inc` data: their generator's output is the truth). A new generated file goes into the list as a `-` line.
- **Configs**: `.clang-format` and `.clang-tidy` at the root, Zancle's with our changes marked `QVR:` (the first
  reformat changed whitespace and comments only: no include sorting, qualifier moves, semicolon removal, digit
  separators or string splitting; the tidy checks Zancle's minus the ones that flood, with their counts).
- **Gates**: code laid out as a table or aligned by hand (tunables/cvars rows, menu rows, `.inc` data, constant
  blocks, matrices, ASCII diagrams in code) goes between `// clang-format off` and `// clang-format on` lines (the
  comment exactly so, a reason on the line above); a file that is all table gets one `off` at its top and no `on` (rows another branch appends would merge past it). Gate a new table
  before formatting it, not after.
- **Run**: `qvr format` (the changed files: since the merge base with origin/next, committed or not, and new ones),
  `qvr format -All`, `qvr format -Fix` (formats them in place); the same as `python Misc/quakevr/clang_checks.py
  format [--all] [--fix] [files]` or `qvr_checks format`. The kit's build and the ship run it on the changed files
  (`qvr_checks all`: FORMAT CHECK FAILED). `qvr tidy [-All] [-Fix]` / `clang_checks.py tidy` / `qvr_checks tidy`:
  clang-tidy over the changed `.c`/`.cpp` files (and the in-scope headers they include) with the root
  `compile_commands.json` (`qvr compdb`; made when missing); on demand, not in the build (a few seconds a file).
  Findings already there are in `Misc/quakevr/clang_tidy_baseline.txt` (a file's count of a check may only shrink):
  fix a new one, or `// NOLINT(check): why`.
- **The reformat** is one mechanical commit, "clang-format first-party code", in `.git-blame-ignore-revs`
  (`git config blame.ignoreRevsFile .git-blame-ignore-revs`). `python Misc/quakevr/format_all.py --commit` makes it,
  `--redo` makes it again on a newer origin/next, `--check-tokens REV` proves it changed no token. A branch from
  before it: merge it, then `qvr format -Fix` your changed files.

## Includes and the build's speed

- Every file includes what it uses. The build forces the precompiled header `vr_pch.hpp` (glm, the common Zancle
  headers, `vr_engine.hpp`) into each `Quake/vr` .cpp, so a missing include still compiles there:
  `Misc/quakevr/check_nopch.sh` builds without it (incrementally after its first run) and fails on one. Only headers
  that rarely change go into `vr_pch.hpp`: a change to it rebuilds every VR file.
- Include what you use, no umbrella headers (includes-1). quakedef.h has only SDL's core headers (stdinc, assert,
  atomic, version, opengl) and no windows.h. A file that calls SDL includes the SDL headers it uses (`SDL_timer.h`,
  `SDL_video.h`, ...; `q_sdl.h`, all of SDL, only in the platform layers), never `SDL.h` for one function (it brings
  `<intrin.h>` on Windows: ~0.3 s a file). A file that uses the Windows API includes `q_windows.h` (lean, NOMINMAX),
  not `<windows.h>`, or declares the few functions it calls (as `vr_ao.cpp` does). New code includes the focused
  header (`q_limits.h`, `host.h`, `filelist.h`, `download.h`, ...) instead of quakedef.h where that is enough;
  `Misc/quakevr/includes/include_check.py <files>` (clang-include-cleaner) lists what a file includes and doesn't use.
- The QuakeC VM's struct (`qcvm_t`, progs.h) reaches every game file, so an edit of it recompiles nearly everything. A
  new field that only the VM's own files read goes in `qcvm_private_t` (`progs_private.h`: 9 includers), which lies
  inside `qcvm_t` (`qcvm_priv->x`: no extra load); its size there is fixed with room to spare.
- A file that only holds or reads entities (`edict_t`, `eval_t`) includes `edict.h`, not progs.h; progs.h is for the VM
  itself (`qcvm`, `G_FLOAT`, `EDICT_TO_PROG`, `PR_*`, `ED_*`). server.h and `game/game_rt.h` still bring progs.h: `sv`
  holds the server's `qcvm_t` by value, and the game code's inline entries, calls and stores work on it.
- Include the narrowest header (the tables' headers are the hot ones: an edit of a table recompiles every file that
  includes its header): a cvar by name its area's `cvars/vr_cvars_<area>.hpp` (vr_cvars.hpp: all), a tuning constant
  by name its area's `tunables/vr_tunables_<area>.hpp` (vr_tunables.hpp: all), their type and
  functions only `vr_tunables_api.hpp`, the data tables' named values
  `vr_monstervalues.hpp` / `vr_weaponvalues.hpp`, `cvars::Override/Snapshot/forEach` `vr_cvars_util.hpp`, the
  settings' registration and config writer `vr_config.hpp`. The engine hooks: `vr_api.h` / `vr_api_render.h`, included
  by the files that call or define a hook (no longer by quakedef.h or vr_engine.hpp, so not by every file).
- A file that includes `<windows.h>` defines `WIN32_LEAN_AND_MEAN` and `NOMINMAX` before it (and includes the extra
  Windows headers it needs, e.g. `<shellapi.h>`, `<mmsystem.h>`).
- A shared header doesn't include a heavy header (windows.h, phonon.h, OpenXR, box3d) for one inline function: the
  function goes into the .cpp. A large file splits into parts with an `_internal.hpp` (`vr_view_internal.hpp`,
  `vr_menu_internal.hpp`: the old anonymous namespace a named `*_detail` one).

## Zancle, not the standard library

The VR code is written on Zancle (`Quake/vr/external/zancle`, its README; archive/ROUND21.md, "Zancle migration"), not on the
C++ standard library: Zancle's types compile faster and run faster in Debug. Use:

- `za::Vector` (a list whose size has no small bound), `za::SmallVector<T, N>` (usually small, may grow),
  `za::InPlaceVector<T, N>` (never more than N: a hard bound, aborts past it), `za::Array<T, N>`, `za::Bitset<N>`;
  `ankerl::unordered_dense::map` / `set` for hashing. A dense map's values **move** when it grows or loses an entry:
  where a pointer or a reference into one is kept past the next insertion (a cache that hands out pointers), hold the
  values in `za::UniquePtr` (`qza::stableAt`). Its order is the insertion order (not sorted, not std's hash order):
  where the old `std::map`'s order was printed or summed, loop over `qza::sortedByKey(map)`.
- `za::String`, `za::StringView` (`substrByPosLen` returns a view: `za::String{...}` to keep it), `za::toString` for an
  integer (a float's text through `va`/`snprintf`, whose formats the code already uses), `za::Optional`, `za::Span`,
  `za::UniquePtr` / `za::makeUnique`, `za::FunctionRef` (a callback for the call's length), `za::FixedFunction`,
  `za::Pair` / `za::makePair` (where the two have no better names than a struct's), `za::reversed(c)` (a range-for
  backwards; `za::rbegin` / `za::rend`). `Array` and the vectors compare with `<` (element by element).
- `za::min` / `za::max` (also of 3 or more, all of one type) / `za::clamp`, `za::abs` (std's overloads), `za::sin` and
  the rest of `Zancle/Math` (exactly `float`, `double` or `long double`: a mixed call that std promoted needs its cast);
  `za::remainder` is the IEEE one (std's: an angle wrap to -180..180), `za::truncatedRemainder` fmod's (fast, inexact
  past large quotients). `ZA_FLOAT_NAN` / `ZA_FLOAT_INFINITY` (`Base/Limits.hpp`), `ZA_MEMCPY` / `ZA_STRCMP` and the
  other builtin macros, `ZA_MOVE`, `ZA_FORWARD`, `ZA_ASSERT` (on in Debug: its handler is `vr_zancle.cpp`'s, installed
  with `za::setAssertHandler`).
- `za::quickSort` (unstable: equal elements may come out in another order than `std::sort` left them; where that
  matters, a key that orders them all or `za::stableSort`, stable and allocation-free; `za::insertionSort` is stable
  too, for a few elements or a comparator that is not a strict weak order), `za::nthElement`, `za::fill` (a range, an
  array or two iterators), `za::find`, `za::anyOf`, `za::count`, `za::lowerBound` / `za::upperBound`, ...
  `za::vectorEraseIf` takes contiguous containers only; a dense map's is `erase_if(map, ...)` (ankerl's, by ADL).
- `za::Atomic`, `za::AtomicMutex` with `za::LockGuard` (to unlock early: the locked part in a scope of its own, or
  `za::Optional<za::LockGuard<...>>` and `reset()`), `za::Thread`,
  `za::ThisThread`; `za::Clock` / `za::Time` (microseconds); `za::Clock::nowNanoseconds()` and
  `za::nanosecondsToSeconds` / `ToMilliseconds` / `ToMicroseconds` for nanoseconds.
- Files: `qvr::files` (`vr_files.hpp`: whole files read and written, directories listed, std::filesystem's path parts),
  through the engine's `Sys_*` calls (UTF-8 paths).
- What Zancle lacks: `vr_zancle.hpp` (namespace `qza`: `stableAt` and `sortedByKey`, for the maps; still lacking at
  Zancle e5abd2cc), each a proposal for Zancle. Add a missing piece there (marked `ZANCLE-TODO`) rather than reach for `std::`. `std::` stays only where
  Zancle has no such thing and a stand-in would not do (an ordered map with stable nodes, `std::map` in
  `vr_motion_review.cpp`): each such place says `// ZANCLE-TODO: <what's missing>` (the list: archive/ROUND21.md, "Zancle
  migration", "Zancle follow-ups" and the Zancle updates). The vendored Zancle has no local changes: update it with
  `Misc/quakevr/zancle_vendor.py` (`external/zancle/README.md`).
- **No exceptions.** The engine's C++ and Zancle are built without them (clang-cl without `/EH`, `-fno-exceptions`):
  no `try`, `catch` or `throw`. A failure that can't go on ends the game with the crash report (`abort()`, or
  `Sys_Error` from the engine's side); the thread pool's tasks and loops are `noexcept`. No shared ownership either
  (`std::shared_ptr`): one owner, and others hold a pointer the owner provably outlives (or a copy).

## Scratch buffers and caches

**No function-local `static` (or `thread_local`) variables in `Quake/vr`, of any type, except `static constexpr`.** Global
state is marked as such, at file scope, where it can be seen: not hidden in a function. A local static is also paid for on
every call: one that is built at run time (`static const T x = f();`, `static const za::Vector<...> list = {...}`) or has a
destructor gets a thread-safe guard (MSVC/clang-cl: a `$TSS` guard variable checked on each call, `_Init_thread_header`
on the first), and a mutable one is state nobody sees. `static constexpr` is the exception because `constexpr` proves the
compiler initialises it at compile time and nothing changes it: no guard, no state. `static const` is not enough, even
when its value happens to be constant (`static const int n = 3;` has no guard; `static const int n = f();` does, and the
two read alike): spell a constant `static constexpr` (`static constexpr const char* names[] = {...}`).

A container kept only to avoid allocating it again next time (a scratch buffer), or results kept for a key (a cache), is
the main case. Hidden in a function it is never given back (a one-off peak stays for the session), never counted, never
emptied when what it was made from goes away, and nothing says which thread may touch it. It goes into its system's
state instead:

1. **Scratch** (its contents mean nothing from one call to the next): a member of the file's scratch struct, registered
   with `mem::Scratch` (`vr_mem.hpp`). The function takes a reference and clears it itself; the capacity stays from call
   to call (no allocation once warm), and the whole set is given back at every map change.

   ```cpp
   // The hold search's buffers (the server's frame: the main thread).
   struct ClimbScratch
   {
       za::Vector<int> nearby;      // the ledges of one model near the hand (gather)
       za::Vector<Candidate> found; // (findHold)
   };
   mem::Scratch<ClimbScratch> scratch{"climb"};

   void gather(...)
   {
       za::Vector<int>& nearby = scratch.nearby;
       nearby.clear();
   ```

   - One member per use: two functions that may be live at once (one calls the other) never share a buffer.
   - Keep the owner an aggregate. Zancle reflection visits each direct member for release and memory reporting.
     Use `za::Array` for fixed arrays and composition for shared data. If a member is move-only, add
     `using MoveOnlyBuffers = void;` inside the owner so the fallback compiler can count its fields without copying.
   - Give nested types that hold heap memory a `heldBytes(const T&)` next to the type, found by ADL.
     For a nested aggregate of containers, return `mem::memberBytes(value)` (see `cells::Index`).
   - A function that returns text by pointer (`const char* label()`, the menus' info lines) keeps it in a scratch set
     too ("readouts"): valid until the same function's next call, which is how the menu uses it (drawn at once). Text a
     cached structure points into lives as long as that structure, in the same owner (`vr_menu.cpp`'s `PageTexts`).
2. **Cache** (results kept for a key): `mem::Cache` with the events that make it stale: `mem::MapChange` (anything
   keyed by a pointer into the hunk: textures, edicts, the world), `mem::ModelSlots` (anything that keeps a
   `qmodel_t*` across maps: a map change or a game switch may give its slot to another model;
   `Quake/vr/iw/gl_model_slots.c`; an `AssetCache` always has it), `mem::GameDirChange` (game files),
   `mem::ModelReload` (`vr_model_reload`, `vr_hand_reload`), or `mem::Never` (only counted; its owner empties it). A key
   that can change otherwise (a setting) is part of the key and checked on use. `VR_OnGameDirChanged`'s explicit list
   stays; `mem::on(event)` is called from `VR_OnClearMemory`, `VR_OnModelSlotsEmptied`, `VR_OnGameDirChanged`
   and the two reload commands.
3. **Reset** (what a system keeps about the world it was made in, forgotten by its own function: a map keyed by entity
   number, by model, a hold, a time on the client's clock): `mem::Reset` next to the state, for its event and in its
   phase (archive/REVIEW_NEXT_2026-11-18.md, finding 20). `mem::ResetEvent::ServerWorld` runs at the server's world reset
   (`VR_OnClearMemory`, `VR_OnSpawnServerBeforeLoad`: a map, a changelevel, a loaded game), `ClientWorld` when
   seat 0's client is cleared (`VR_OnClientClearState`: what all players share), `ClientState` when any one player's is: its
   function takes the `const SeatCtx&` it is for and clears that player's only (another kind doesn't compile). An event's resets run by phase, then by the system's name (the
   list is kept sorted as each is made: never the static initialisation's order): `World` (Box3D's world, first),
   `State` (a reset that touches only its own state: nearly all), `Settings` (last: settings put back, whose change
   hooks reach other systems). A reset that reads or changes another system's state needs its phase, or a new one;
   anything that must run before or after the whole event, or between a load's steps, stays a call in its hook
   (`hull::keepForReload` before `mem::on(MapChange)` in `VR_OnClearMemory`; `VR_OnLoadGame`'s and
   `VR_OnSpawnServerAfterLoad`'s own climb, foegrab, box3d and physics resets).

   ```cpp
   void reset() { ... }   // (vr_ropesim.cpp: the ropes, by entity number)

   namespace
   {
   // Forgotten with the server's world (vr_mem.hpp's resets): the ropes, by entity number.
   mem::Reset serverWorldReset{"ropesim", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &reset};
   } // namespace
   ```

   `vr_resets` lists each event's resets in order (`vr_memstats` their counts), `vr_resets trace 1` prints each as it
   runs; `Misc/quakevr/resets_test.sh` checks the registry's order and that every run in play calls each registered
   reset once.
4. **State that is not a buffer** (what a frame built once and every view draws: `flashlight.cpp`'s `CordDraw`,
   `rope.cpp`'s `RopeDraw`; what a function remembers from one call to the next: the last
   print's time, a "registered" flag, a debug trace's open `FILE*`, an easing's last value): a named variable or struct
   at file scope in the anonymous namespace, next to the function (or the system's other state), with a comment saying
   who uses it and from which thread (`avatar.cpp`'s `ArmEase`, `view.cpp`'s `GrappleDebug`,
   `main.cpp`'s `UnpacedSwap`). A member of the class when the function is a member (`MockBackend::shake`). What
   moves on once a frame keeps no frame number: it takes a `WorldStep` or a `SeatStep` (vr_framestep.hpp;
   ARCHITECTURE_GUARDS.md 3.2; `qvr_checks canonical` counts the tests of `host_framecount` left). A debug
   command's working buffer is a plain local; a fixed array that is all written before it is read is a plain local too
   (`coil.cpp`'s forces), unless it is too big for the stack (then file scope: `throw.cpp`'s `bothHistory`).
5. **Constants**: `static constexpr` when the type allows (`bodycal`'s `splitList`, the name tables), else a
   namespace-scope `const` built before `main` (read by any thread, no guard): `ao`'s `rayDirs`, `ambient`'s `rayTable`,
   `avatar`'s `bindPose`, `unstick`'s `spotOffsets`, `motion`'s `categoryList`, `handrig`'s `referenceRig`. Its
   initialiser may use only constexpr data and pure functions: another file's globals may not be made yet (the static
   initialisation order). An empty object returned by reference (`none`) is a namespace-scope `const` too. Text handed
   out by pointer goes into the file's readouts set (`menu`'s `MenuReadouts`) or a file-scope `char` array (valid until
   the function's next call). An engine cvar is read through its `extern "C" cvar_t` (not a `Cvar_FindVar` cached in a
   static).

`vr_memstats` prints the registered sets' bytes (totals and the largest) and the resets' counts, `vr_limits` the totals.

`qvr_checks statics` (run by the kit's `build.sh`, which fails on it) rejects every function-local `static`
or `thread_local` in `Quake/vr` that is not `static constexpr`, of any type, in any function or lambda body (an
`if(static bool once = false; !once)` too); class members and namespace-scope variables are not function-local. It
reads the source's scopes (comments, strings and raw strings skipped), so it needs no compiler. A line that must stay
(a worker thread's own buffer) ends with `// statics-ok: <why>`; none does today. `--legacy` applies the old rule
(`static std::`/`za::`/`ankerl::` only) for comparison.

## Threads

Work for other threads goes to the game's thread pool (`vr_jobs.hpp`, Zancle's): `jobs::parallelFor` (on `za::parallelFor`) to share a
loop out (the calling thread takes part and returns when every chunk ran; each chunk writes only its own items, reduced in a
fixed order after, so the results never depend on the thread count), `jobs::async` for a task whose result comes later
(a `jobs::Future`; waiting runs it on the waiting thread if no worker has started it). No thread (`za::Thread`) or async
call of a system's own: a dedicated thread only for a loop that blocks or sleeps for its whole life (`gpustats`'s sampler),
which would hold a worker. A task never waits for anything but its own sub-tasks; `vr_jobs_parallel 0` runs every
`parallelFor` on its caller alone (the reference to compare with).

**Adding a job** (threadpool1, 2026-11-30): (1) measure first: the main thread's split under VTune
(`Misc/quakevr/bench/qvrprof.sh <agent> vtune-hotspots <scenario> <out>`, then `vtune -report top-down` filtered to the
main thread) or `vr_profile`; a loop under ~50 us a frame rarely pays for waking the workers (~5-10 us). (2) Split the
loop into what reads shared state (gathered on the calling thread first: lazily made caches such as `Mod_Extradata`,
`rig2::rigFor`, `bonesOf`, a model's metadata, are warmed or read there, never first touched on a worker) and a body that
writes only its own items. (3) A file-scope `jobs::Site name{"what"}` and `jobs::parallelFor(name, count, chunk, body)`;
uneven items (solves, bakes) take chunk 1 and the longest first when their cost is known (`vr_agarms.cpp` batchFlush:
last frame's time per item), so the caller does not wait out one long item a helper took last. (4) Prove it: a hash of
the outputs equal with `vr_jobs_parallel 0` and 1 (or the system's own switch), over a seeded scenario; keep the
switch as a cvar in the Debug menu. Inside the body: no console, no profiler scope, no cvar writes, no allocation from
the zone or hunk, no QuakeC, no GL; `QVR_TRACY_SCOPE` is fine (Tracy is thread-safe). (5) Items whose hooks write as
they go (a spring stepped, a kick resolved, a cache filled on a miss) go back to the caller: the body returns "serial"
for them and the caller runs them in the list's order with the pooled items' results, so the output and every side
effect keep their order (`vr_ao.cpp` build, threadpool2: armour, reacting, brain and flame models, your body; the first
model and a new map's first frames on the main thread, for the seat's `seat::part`s made on first use; `Cache_Peek`, not
`Mod_Extradata`, on a worker). A hook added later to a path a body runs (`VR_AliasPreTransform`'s list, say) must only
read, or be routed the same way.

A task owns what it touches: its job's copy of the data (`ao`'s `PoseJob`), locals, or a `thread_local` when the same
helper also runs on the main thread (`decals`'s atlas RNG). Registered sets are the main thread's alone (`mem::on` and
the reports walk them there), and so are the console, the profiler's scopes and the engine's globals: nothing a task
runs prints or profiles. Results come back through the owner's queue under its mutex (`ao`'s `BakeQueue`,
`imgprefetch`'s items) or a `jobs::Future` (`motion`'s saves, `decals`'s atlas). Box3D's step may run on the pool
(`vr_box3d_threads`; archive/ROUND21.md, "Box3D on the pool"): its callbacks (`shouldCollide`, `preSolve` and what they call)
then run on workers, with the stepping thread's QuakeC VM lent (`qcvm` and `pr_global_struct` are thread-local). They
only read the entities and the world's state, count with an atomic, and never print (`vr_debug_box3d 2` steps on one
thread).

**No lock and no `cvars::Override` held across a call that can run QuakeC or reach `Host_Error`** (a builtin, a
`progs::callQc`, a touch or think, `SV_Impact`, anything under the server's frame). `Host_Error` and `Host_EndGame`
`longjmp` back to `_Host_Frame` over the C++ frames between: no destructor runs, so a `za::LockGuard`'s mutex would
stay locked for good. `VR_OnHostError` (vr_hosterror.cpp), called before the jump, puts back what is frame-scoped:
every `cvars::Override` still alive (each named in the console: a sign of a broken rule; `vr_ragtest.cpp`'s scenes are
the known ones), slow motion's open pair (`VR_PhysicsEntityBegin` without its End) and
the profiler's open scopes. A new begin/end pair or flag that QuakeC can run inside gets its reset there (a
`<system>::onHostError()` in its list); a lock gets none: take it after the QuakeC call, or copy what it guards first.
`vr_hosterror_test` checks the list (a QuakeC error raised inside an open pair).

**The sound's channels are the mixer's while a mix is on the pool.** The frame's mix runs on a worker while the screen
draws (snd_dma.c `S_MixKick`, until the next `S_MixJoin`): main-thread code reads `snd_channels`, `paintedtime` or
`soundtime`, or a `channel_t` it kept, only after `S_MixJoin ()` (every sound entry point joins: `S_StartSound`,
`S_Update`, ...; hooks called from them run joined; but a precache of a sound already loaded does not join, so
`S_PrecacheSound` is no join: snd_dma.c `S_PrecacheLoaded`). The mixer's own hooks (`VR_SndPaint` and the rest: vr_audio.cpp's
head says which runs where) read them on either thread. In development builds (every build but a release) q_sound.h
checks each read of those names in the VR module's C++ (`S_MixCheckAt`): one on the main thread with a mix posted
ends the game with the crash report naming its file and line (`vr_snd_mixcheck_test` proves the check; `fatal` makes
it end the game on purpose). A channel kept by pointer is not checked, nor Ironwail's own C (it joins by hand).

## GL objects

GL names are plain ids (`gfx::Texture`, `gfx::RenderTarget`: no destructor), made and deleted by their system's functions
(its reset, `VR_ClientShutdown`), never by a static's destructor after the context is gone. What is sized by the eyes is
freed when VR stops (`stereo::releaseTargets`, from `stopBackend`: `vr_enabled 0`, the session lost, a restart), and made
again when the eyes are next drawn: a new eye-sized target gets its line there. `vid_restart` keeps the GL
context (only the engine's framebuffers are made again), so the VR module's GL objects live on.

## A view's two sizes: allocated and drawn

Under dynamic resolution (`vr_dynres`, vr_dynres.hpp) the eyes' targets are allocated once at its ceiling and a frame
draws their bottom left part, smaller at a lower bucket. So a view (an eye, the spectator camera, a view through a gate)
has two sizes, `stereo::ViewSize` (vr_stereo.hpp): **allocated** (`allocatedWidth/Height`: the textures'
size; what the engine's `vid.width`/`vid.height` hold while the view is drawn, as its framebuffers are made and read at
it) and **drawn** (`drawnWidth/Height`: the part drawn; the engine's `glwidth`/`glheight` and `r_refdef.vrect`, the
viewports). They are equal but for that, and for the window's flat view's render-scale corner (`vr_flat_render_scale`), which the engine already
draws so.

- A pass that sizes something by the view (its own target) sizes it by the **allocated** size, and draws the **drawn**
  part of it: not made again when the drawn size changes.
- A pass that reads a view's texture by a uv over the view (0..1) scales it by drawn / allocated and keeps its taps on
  the drawn part's texels, where clamp-to-edge kept them when the part was the whole texture: `QvrViewUV`
  (vr_viewuv_glsl.h, its map made on the CPU by `stereo::viewUvMap`: the post-process's `SceneMap` and `BloomMap`, the mirror's), a `Drawn` uniform of the texels'
  centres (the glow's chain, the half-size particles), the scene's viewport (`SceneViewport` in the frame data: the
  liquids' refraction and distances), `ViewSize` (TAA), or the drawn part's edge copied outward (`upscale::resample`,
  for the vendors' filters). Written so that with the two sizes equal it is the same uv and the same taps: the images
  are the same as before.
- A pixel-addressed read (`texelFetch(gl_FragCoord)`, `R_SceneViewport`'s viewport) needs nothing.
- Never `vid.width` for the drawn size: the view's own `width`/`height` (`r_view_t`, r_passes.h), or `glwidth`/`glheight`
  where no view is at hand.

## Rendering stays multiview-ready

Both stereo paths stay (two-pass and single-pass, `vr_stereo_single`; [STEREO.md](STEREO.md)), but the standalone
headsets (Quest, Steam Frame) render with multiview. So new rendering is written so that it
could be drawn in the multiview pass, even when it is not ported to it yet (decided 2026-11-02):

- **Per-view values come from the shared per-view block.** A shader reads the view-projection, the eye's position and
  anything else that differs per eye from the view's block by `QVR_VIEW` (`Quake/shaders/prelude.glsl`: `gl_ViewIndex`, 0 in
  a pass of one view); per-eye screen data is indexed by the view the same way (the light clusters). Never a per-eye CPU
  value baked into a draw (a setting taken from `r_refdef` / `vr_eye` for this eye, a matrix in a per-draw buffer): it
  would be eye 0's for both eyes in the pass. A new per-view value goes into the block.
- **A new program is a line in `Quake/shaders/programs.txt`.** Its texts are files of `Quake/shaders/`, compiled to SPIR-V
  with the game (`Misc/quakevr/vulkan/pack.py`, which checks its interface too). One form serves one view and both. The
  states it is drawn with go into `Quake/shaders/pipelines.txt` (`-vkrecordpipelines`), so that they are made at start
  and not at the first draw ("PIPELINE MISSED").
- **A new pass says where it sits.** `r_passes.c` orders the frame's passes; what a pass draws is said in its comment:
  for both eyes at once, or per eye and why (the views through teleporters and mirrors, two eyes in different liquids).
- **No device feature without a way for a device that lacks it.** `-vkmobile` runs the PC with the Quest's set of features;
  a new draw is tried under it too.

## Allocations a frame

The profiler counts the main thread's C++ allocations (`vr_profile_report`: "allocations", avg/max a frame; the systems
CSV's column): `vr_alloccount.cpp` replaces `operator new` with a counting one, including aligned forms. Engine-owned
C calls use `VR_HeapMalloc/Calloc/Realloc/Free` (`vr_alloccount.h`); Box3D uses aligned allocator callbacks and image
libraries use their allocator hooks. Do not use allocation-name macros across system/vendor headers. The wrappers
preserve CRT pointer ownership and failure semantics; C++ allocation uses raw C heap storage (malloc/free) to avoid double counting.
The C heap is mimalloc (`vr_crtheap.c`, `external/mimalloc/README.md`): every malloc, free, `_aligned_*`, strdup and so
new/delete in the executable; the DLLs (SDL2, libcurl, OpenXR, Steam Audio) keep the C runtime's. Never hand a DLL a
block to free, nor free one of theirs with `free` (theirs go back with `SDL_free`, `curl_free`, ...); `vr_heap` counts
the C runtime's own blocks freed here (`_fullpath(NULL)` and the like: handled, but each one a call to look at).
Counters are per thread; the frame profiler reads only the main thread. Its additional columns are `cpp_deletes`,
`c_heap_requests`, `c_heap_frees` and `heap_requested_kib` (request bytes floored to KiB per frame, not live heap usage).
C request counts include attempts; null frees are ignored. `vr_alloc_sites 300 50` records heap event kinds, exact
requested bytes, caller sites, and the peak allocation-request frame. Add a third argument of `1` to retain and print
that individual frame's stack counters (`peak_site`) as well as window totals. Windows stack resolution requires the build's
PDB. Tracing is opt-in and changes timing; do not benchmark CPU cost with it enabled. DLL-private heaps and zone/hunk
suballocations are outside these counters (the zone/hunk's CRT backing allocation is covered).

A system's frame should allocate nothing once warm; its first frames after a map load grow its scratch sets again.
Use retained scratch storage for sequential users and fixed inline storage for small bounded data. Do not reuse one
scratch vector across nested/reentrant calls or workers. `vr_alloc_test` checks wrapper semantics and counter deltas.

## Game code (Quake/game)

The game code is C++ since the source switch (2026-11-29, docs/vr-port/QC_TO_CPP.md): one `.cpp` per former QuakeC file
under `Quake/game/` (`ad/`, `copper/`, `dwell/`... as QC/ had them), each statement with the QuakeC line it came from
as a comment above it, on the VM's memory (globals `G->name`, fields `E(e)->name`, `game_rt.h`'s macros). An edit is
a C++ edit; QuakeC and FTEQCC are gone (`git log -- QC` has the history; tag-free: the last QuakeC is the parent of
the switch's commits). Rules while the code still has the converted shape:
- Keep its float semantics: the files build with `-ffp-contract=off` (no FMA) and off MSVC `-fno-strict-aliasing`;
  a field is read and written as float and int.
- **Game code: globals, fields and functions.** The engine builds the server's progs from the game's C++ tables at
  each load (vr_qccpp.cpp `VR_QCCpp_BuiltinProgs`; no progs.dat, no fixed image: QC_TO_CPP.md section 12), so a new
  name the engine, a map's entity keys or a save look up is in one of them (the build makes the definitions from the two
  headers' members: Misc/quakevr/game_gview.py):
  - a global: a member at the end of `qglobals` (game_globals.h, after the last one: the offsets above are fixed);
    a float, vec3, Str or Ent is defined and saved, by name. Its remark says otherwise: `// 88045, not saved`,
    `// 88045, no definition` (nothing looks it up: a constant). Its initial value, if it has one, goes in
    game_defs.cpp (`initfloats` `{QG (name), {5.0f}}`, `initints` `{QG (name), {FN (function)}}`, `initstrings`
    `{QG (name), {"text"}}`; an array's follow each other in the braces). C++ state only one file reads can be a
    file-scope variable.
  - a field: a member at the end of `qfields` (game_fields.h). Map keys of that name are then parsed into it, and saves
    keep it. (A second name of a field is a row in game_table.cpp's `qcpp_fields`.)
  - a function the engine or a save names (a spawn function, a think): a line at the end of game_table.cpp's
    `qcpp_functions` (`{"name", &game::entry<qc::name>}`, or `entrySelf` when its first parameter is self
    (game_entry.h); its number is its index there); a function only C++ calls needs none.
    Existing `QCPP_FUNCTIONS (file, first, last)` and `QCPP_TESTS` ranges use the declaration order in
    `decls/file.h`, including both ends. In a range, the VM supplies the initial `game::Ent self` argument.
    Add declarations outside those ranges. The build checks the converted slots for changes in order,
    name, implicit self or test status. `QCPP_UNUSED` preserves the old empty slots.
  - a function's declaration (`qc::name`, typed) goes in its file's decls header:
    the first `decls/<group>.h` the file includes (Quake/game/decls/, one header a group of files by name prefix,
    includes-4); a file calling it includes that header. A new file includes `game_rt.h`, its group's decls header
    (or a new one for a new group: Misc/quakevr/game_unity.py accepts any `decls/*.h`), the decls headers of what it
    calls, then `game_globals.h`, `game_fields.h`. `game_funcs.h` includes them all (game_table.cpp only).
  - the globals a file names: its view `gview/<path>.h` (G's type: only those members, at qglobals' offsets), made by
    the build. `python Misc/quakevr/game_gview.py` swaps a new file's game_globals.h for it. Only a
    file that needs the whole layout names `qglobals` (game_defs.cpp); `game::glob<QG_VIEW> ()` is the view as a
    reference.
  - a string the code makes: `PR_SetEngineString ("text")` (a static string), or an `initstrings` value of a global.
  - a frame function (QuakeC's `void() army_run2 = [$run2, army_run3] {ai_run(15);};`) is no function of its own but a
    row of its file's `frames_<file>[]` table: `{fnum::army_run2, 74, fnum::army_run3, [] (Ent) { qc::ai_run (15.0f); }},`
    (a longer action: `static void army_run2_act (Ent self)` above the table, named in the row). Its number comes from a
    line of game_table.cpp that covers consecutive rows of the table: `QCPP_FRAMES (<file>, army_run1, 8),` (new ones: a
    line at the end; the build stops at a row no line covers). A table's rows are in the order of their numbers.
    Called at once with `game::playFrame (G->army_run2)`. The build regenerates vr_mdl_frames.inc from the game code.
    Run `python Misc/quakevr/game_frames.py --check --out <build>/gameviews/vr` to verify the generated table.
  The build fails on a definition past `qglobals`/`qfields` (a Sys_Error at the load names it).
- Test code stays out of releases: a test file (`*_test.cpp`, the stealth tests, `vr_testutil.cpp`) is wrapped whole
  in `#ifdef QVR_TESTS` ... `#endif` (game_rt.h defines it unless `QVR_NO_TESTS`: the preset
  `release-dist`, or `-DQVR_NO_TESTS=ON`), and every call into it from game code
  is wrapped the same way; a test function's table entry is `QVR_TEST_FN(...)` (game_table.cpp). The release build
  (the preset `release-dist`, `QVR_NO_TESTS`) fails on anything missed (an unresolved test function).

## Settings and the config

The config (`quakevr/ironwail.cfg`) is sparse since configVersion 218: `Cvar_WriteVariables` writes a
`vr_config_defaults` line, then every archived Ironwail setting (`r_*`, `gl_*`, ...: all of them, as before) and only
the Quake VR ones (`vr_*`, the weapons' `vr_wofs_*` and props' `vr_prop_*` slots too) whose value differs from their
default (`VR_ConfigSaves`, vr_cvars.cpp; numbers compared as numbers), plus the version markers (`vr_cfg_version`,
`vr_wofs_version`, `vr_props_version`, `vr_bindings_version`), always. `vr_config_defaults` puts every Quake VR setting
back to its default first, so a config executed again or after a game switch gives what a full config gave. A line in
the config is the player's choice. The weapons', the props', the monsters' per-class and the monster groups' values
are data, not cvars (`quakevr/data/weapons.txt`, `props.txt`, `monsters.txt`, `groups.txt`, read at start; archive/ROUND23.md,
"Weapons as data", "Props as data", "Monsters as data", "Monster groups as data"): their `vr_wofs_<key>_NN`,
`vr_prop_<key>_NN`, old per-monster names (`vr_mhull_<m>`, `vr_smallgibs_mult_<m>`, `vr_ragdoll_<m>_mass`:
vr_monsterdata.inc), old per-group names (`vr_mgrp_<group>_<key>`, `vr_kdtrig_resist_<group>`,
`vr_knockdown_chance_<group>`) and the guns' reload values' old names (`vr_reload_<port|mag|well|hold>_<gun>_<key>`:
weapons.txt's `reload_*` keys, vr_weaponvalues.inc; archive/ROUND23.md "Named weapon values as data") are stand-ins (`DataTable`, vr_slottable.hpp; `monsterValues[]`, vr_monsterdata.cpp)
that the config, the console, the game's `bi::setting ()` and the menus reach as cvars; the changed ones are
written after the cvars (`VR_ConfigWriteTables`). His values become the defaults with `Misc/quakevr/weapons_data.py
promote <config>`, `props_data.py promote <config>`, `monsters_data.py promote <config>` and `groups_data.py promote
<config>`.

- **A shipped default changes: edit the default only** (`vr_cvars.inc`, `vr_defaults.cfg`, `quakevr/data/weapons.txt`,
  `props.txt`, `monsters.txt`, `groups.txt`). Every player who left the setting alone gets it. No `defaultChanges` row, no
  `configVersion` bump, no step in `vr_weapons.cpp` / `vr_props.cpp` (`settingsVersion`).
- **A setting is renamed, removed or changes its unit: just do it.** The old value is lost ("No compatibility with older
  builds", below).
- **Not a default:** a value code sets at start-up after the cvar's registration looks changed and is saved; set it
  before `host_initialized` (it becomes the default) or leave it out of `CVAR_ARCHIVE`.
- Check, only after a change to the config's reading or writing: `Misc/quakevr/config_sparse_test.sh <agent>` (a config
  written sparse and read back to the same values; a moved default reaches it; another copy's edits merged; the tracking
  that decides a write: `vr_config_test tracked` / `trackedit`, below).
- A menu or console close writes the config only when an archived setting changed since it was read or written
  (`saveConfigNow`; vr_cvars.cpp `ConfigTrack`, archive/REVIEW_NEXT_2026-11-18.md finding 4). The tracking is read from the file
  at the config's load only: the close compares each setting where it is (no map of them made: 0.6 ms and no
  allocations, against 2.5 ms and 6,110 allocations for the old map, `vr_config_test cost`), and a write updates the
  tracking with what it wrote (`VR_ConfigNoteWrite`, kept by `VR_ConfigWritten` once the file is in place: a failed
  write leaves the settings counted changed, and the next close writes again). A name that a stand-in and a cvar both
  have (none today) counts as the stand-in, as the map kept it.
- **Three tiers** (archive/ROUND23.md, "Settings tiers"). A **player option** (comfort, look, audio, controls, a feature
  switch, anything a test or cfg sets) is a `QVR_CVAR` in `vr_cvars.inc` with a menu row. A **tuning constant** (a
  number tuned once that no player sets) has a single `QVR_TUNABLE(name, "default", kind, ...)` line in
  `vr_tunables.inc`. Put its control label, range, step, format and help in the same record under the appropriate
  group. The build generates the area headers and default list under `<build>/gameviews/vr/tunables`.
  Read as `name.value` / `name.string` in every build (what names one by text, `cvar()` or
  `bi::setting`, finds its stand-in). A **development build** (every build but a release) tunes it live: `tune
  <name> [value]`, `tune_reset [name]`, Debug > Tunables (Search finds the rows), kept in `tunables.cfg` (only changed
  values, written at quit, read after the config; git-ignored); `Misc/quakevr/tune_promote.py <tunables.cfg>` writes
  those values into `vr_tunables.inc` as the new defaults (a worker's tree; the game never writes sources). A
  **release** (`QVR_RELEASE`: the preset `release-dist`, or `release-check` to build its code as a
  check) makes each a constexpr with its default folded in, and has none of the above. Code that differs between the
  two goes under `#ifndef QVR_RELEASE` (vr_tunables.cpp, the Tunables page). A setting that becomes a constant keeps the
  player's value in a development build: a sparse config's line for it goes to `tunables.cfg` with one console line
  (`tunablesTakeConfigLines`), any other line for it is ignored; `make_release.ps1` stops on a value not promoted. Its default is its value: changing it changes the game. A **test knob** is a `CVAR_NONE`
  cvar (never saved) whose row, if any, belongs on a Debug page. A new number starts as a tuning constant; it becomes a
  setting only for a player-facing reason. A constant can't be written (`&name`, `Cvar_Set`) or looked up with
  `Cvar_FindVar`: that one stays a cvar.
- **A setting's row is written once** (archive/ROUND23.md, "One settings schema"): its label, range, step, format, extent,
  help and choices are one `QVR_TOGGLE` / `QVR_SLIDER` / `QVR_CYCLE` line in `Quake/vr/vr_menu_rows.inc` (`_BYNAME`
  when the row finds its cvar by name), and a page lists `row(opt::<cvar>)` (plus `.advanced()` / `.developer()`). A
  row with code in it (a lambda, a computed range, `unavailableBecause`) stays written on its page. Don't write a
  setting's menu path in its `vr_cvars.inc` comment: `vr_menu_dump_paths` prints every row's, and
  `Misc/quakevr/menu_paths.txt` (`menu_paths.py`) keeps them for scripts; the board maps' `{menu:...}` come from it.

## No compatibility with older builds

The project is in heavy development (the author's decision, 2026-12-25). Unless the author asks:

- **Saves:** an older build's save may stop loading. Rename saved fields, globals and functions freely, or stop saving
  them. Table rows keep their places and new ones go at the end, because the code holds their numbers.
- **Configs:** no migration step, no table of old names or old defaults.
- **Network:** any change to what client and server send raises `QVR_NET_VERSION` (`vr_api_core.h`). A bump is free: never
  shape a change to avoid one. A game of another version is refused with a message, so no code reads an older one's data.
- **Tests:** none for any of these.

The migration code that exists stays until it is removed on purpose; don't add to it. A cache's version constant is another
matter: raise it whenever the same input would give another result ([CACHES.md](CACHES.md)).

## Canonical helpers

One implementation each; new code uses these, a local copy is a review finding. Other clusters add their own lists below.
`qvr_checks canonical` (run by the kit's build.sh) fails the build on a new copy of the main families
(ARCHITECTURE.md, "Checks the build runs"; today's left sites: `Misc/quakevr/canonical_allowlist.txt`).

### What is near a point, in game code (`Quake/game/vr_radiuslist.h`)

- `RadiusList inRange (at, radius); for (int e = inRange.next (); e; e = inRange.next ())`; `RadiusList::moving` for what
  flies, `RadiusList::portalCone` for the force grab. The list is yours: the body may hurt, remove and search again.
- Never `.chain` (rule `game-chain`): it is a mod's own links. `SharedChain` is for an imported blast that must be cut
  short as its mod's is, with a line saying so. Why: ARCHITECTURE_GUARDS.md, 3.1.

### Outside data, and entities that may be gone

- A number from a message used as an index: `MSG_ReadIndex (bytes, limit, "what")`, or `MSG_TryIndex` (common.h; rule
  `msg-index`). A name in a command's text: `va ("map %s\n", Cmd_Quote (name))` (cmd.h; rule `command-name`), without quotes
  of your own. Numbers written to be read back: `COM_ExactFloats` (common.h), never "%g" (`Q_atof` reads no exponent).
- An entity kept past the frame on the server: `EntRef`; something kept for each entity: `PerEdict<T>`
  (`Quake/vr/vr_entref.hpp`). A local `edict_t*` stays one. Why: ARCHITECTURE_GUARDS.md, steps 10 and 11.

### Weapon settings (`Quake/vr/vr_weapons.hpp`, namespace `qvr::weapons`)

- Reads: `weapons::value(slot, key)` (and `hotspot`, `vec`, `anchor`). Edits of a weapon's setting: `weapons::editCvar(slot,
  key)` (a menu row's stand-in), `weapons::setValue`, `weapons::edit(slot, key, write)` (with an undo record), `setHotspot`,
  `resetSlotToDefaults`: each writes where `slot` reads the key (its own value, or the one a look of the same mesh shares
  with its parent). Never `Cvar_Set*` on `weapons::cvar(slot, key)` or on the parent's slot to edit a held weapon:
  `weapons::cvar` is the slot's own stand-in (migrations, listings, the ID). `vr_wofs_test` proves every path.

### Geometry and math (`Quake/vr/vr_geom.hpp`, namespace `qvr::geom`)

- `geom::vec(const float*)` and `geom::store(vec3, float*)`: Quake `vec3_t` to/from `glm::vec3` (a file may write
  `using geom::vec;` to keep the short name). Not yet merged: the `setVec(float*, vec3)` spellings (climb, foegrab, portals).
- `geom::pi`, `geom::deg` (float pi; degrees to radians), `geom::up` (+z).
- `geom::safeNormalize(v, fallback = up, eps = 1e-5f)`: pass the site's eps when it differs.
- `geom::wrap180(a)` (round form, no loop: the old `while` wraps hung on inf/NaN), `geom::yawDelta(to, from)`,
  `geom::yawOf(dir)`.
- `geom::smooth01(t)`, `geom::smoothstep(e0, e1, x, minWidth)`, `geom::approachExp(now, target, dt, tau)`.
- `geom::closestOnSegment(p, a, b, &t, eps)`, `geom::segmentDistance(p, a, b, &t, eps)`, `geom::closestOnTriangle`.
- `geom::quakeFromTracking(v)`: tracking space to Quake axes.
- Angles to axes and back: `held::axesFromAngles` / `held::anglesFromAxes` (vr_held.hpp); the rest of the angle helpers
  are in `hands::`.
- A matrix from a float[16]: `glm::make_mat4` (no local `toMat4`). Angle between two vectors: `still::degreesBetween`.

### Engine access (refactor A2)

Use these; don't write a local copy (a file's own wrapper is fine only when it bakes in that site's own rule or
constants, and then its body calls the canonical one).

| need | helper | where |
|---|---|---|
| the server's VM current for a scope | `progs::ServerVm vm;` (RAII) | vr_progs.hpp |
| the local player | `progs::localPlayer()` (null when not hosting / client 0 not in game) | vr_progs.hpp |
| the first player slot (edict 1) | `progs::playerEdict()` (null only when not hosting; client 0 may not be in yet) | vr_progs.hpp |
| a server edict by number | `progs::edictAt(num)` (null: out of range, free, not hosting) | vr_progs.hpp |
| edict loops, nearest one | `progs::forEachEdict(first, fn)`, `progs::nearestBy(first, limit, distance, &best)` | vr_progs.hpp |
| calling QC | `progs::callQc(fn, a, b, c)`, `qcFloat`, `qcText(dst, size, fn, a)`, `qcVec(fn, a, fallback)`; by name with `progs::findFunction` (or bind it in `Bindings`) | vr_progs.hpp |
| builtin vector parms / returns | `progs::vecParm(OFS_PARMn)`, `returnVec(v)`, `setVecParm(ofs, v)`, `returnedVec()` | vr_progs.hpp |
| entity fields | `progs::fields().name` (add the field to vr_fields.inc; no `ED_FindFieldOffset("...")` for a fixed name) | vr_fields.inc |
| a hand's fields | `progs::handFields(hand).pos / rot / held / muzzle / shotRot / loadPortPos / loadPortAxis / loadPortFace / throwVel / avel` (`hand` nonzero: the main hand) | vr_progs.hpp |
| point contents, liquids | `worldtrace::contents(p)` (server), `clientContents(p)`, `clientLiquidContents(p), serverLiquidContents(p)`, `isLiquid(c, currents)`; each site keeps its own rule of what is liquid | vr_trace_client.hpp / vr_trace_server.hpp |
| a server line trace | `worldtrace::serverLine(a, b)` (passes the world) / `serverLine(a, b, pass, type)` | vr_trace_server.hpp |
| a controller buzz | `haptics::pulse(hand, seconds, amplitude, hz = 160)` (vr_disablehaptics and the hand's bounds inside) | vr_backend.hpp |
| a cvar set for a scope | `cvars::Override o{cvar, value};` (RAII) | vr_cvars_util.hpp |
| cvars kept and put back later | `cvars::Snapshot` (`keep(cvar)`, `restore()`) | vr_cvars_util.hpp |
| every cvar | `cvars::forEach(fn)` | vr_cvars_util.hpp |
| a VR cvar's value | `vr_x.value` directly, never `Cvar_VariableValue("vr_x")` (by name only for names typed or made at run time) | vr_cvars.hpp |
| a client entity's number | `client::entityNumber(e, limit)` (-1: null, the world, not one of cl_entities) | vr_client.hpp |

The player's edict: never `EDICT_NUM(1)` or `svs.clients[0].edict`. `localPlayer()` when the code needs client 0
in the game (its guard: `sv.active && svs.clients[0].active`): HUD, motion, climbing, traces from the hands.
`playerEdict()` when the server running is enough (its guard: `sv.active`; svs.maxclients is always at least 1):
console commands, tests and diagnostics, server-frame code, QC calls with the player as `self`. Single player only:
`svs.maxclients == 1 ? progs::playerEdict() : nullptr`. Neither depends on the current VM. Sites guarded by something
else (a test's state, `svs.maxclients` alone, nothing: the caller's) were left as they were (ROUND23, "player edict").

### Small libraries (refactor A3)

Do not write a local copy (a second `rnd`, `lower`, `trim`, `startsWith`, `appendf`, `nearestNormal`, LE reader, quantile, UI click or verdict line).

| need | helper | where |
|---|---|---|
| a float in [lo, hi] from a file's own `za::FastNonCryptoRng` (lo > hi allowed) | `vrand::range(rng, lo, hi)` | `vr_random.hpp` |
| the small seeded streams (xorshift32, the 1664525 LCG) as `[0,1)` floats / ranges | `vrand::xorshift32/xorshift01/xorshiftRange`, `vrand::lcg01/lcgRange` | `vr_random.hpp` |
| `startsWith` / `endsWith` on C strings, `lower`, `trim` (space, tab, CR, LF), `appendf(za::String&, fmt, ...)` (any length) | `strings::startsWith/endsWith/lower/trim/appendf` | `vr_strings.hpp` |
| a quantile of sorted samples; the rank rule is a parameter (`Floor`, `Nearest`, `Count`) | `vrstats::quantileSorted`, `rankIndex` | `vr_stats.hpp` |
| little-endian int/float from model bytes (unchecked); a bounds-checked reader (0 past the end) | `bytes::le32/lef32`, `bytes::View` | `vr_bytes.hpp` |
| the MDL normal index nearest to a direction | `mdlbuild::nearestNormal` | `vr_mdlbuild.hpp` |
| a verdict line `<name>: N passed, M failed`; a pass/fail counter | `testkit::verdict`, `testkit::Tally` | `vr_testkit.hpp` |
| a UI click / cue sound by kind (the path table) | `menuui::uiSound(UiSound::Move/Select/Adjust/Deny/Talk/Pickup)` | `vr_menuui.hpp` |
| a web page from a menu (the browser; a fixed address; never opened in a test run), and what the link says after | `menuui::openLink(url, opened)`, `menuui::linkOpenedText()` | `vr_menuui.hpp` |
| the canvas's colour with its alpha scaled, for fainter text | `menupaint::pushFaded(alpha)` | `vr_menupaint.hpp` |
| linking a GL program (info log, label, shader cleanup); a bound-FBO completeness check | `gfx::linkProgram`, `gfx::boundFramebufferComplete` | `vr_glutil.hpp` |

### Kits (refactor B2)

| need | helper | where |
|---|---|---|
| an offscreen texture + framebuffer made for a size (colour or depth, with mipmaps or not, completeness checked, labelled, counted by name for vr_memstats): every one, the canvases, screens and boards `gfx::begin2D` draws into too | `gfx::RenderTarget` (`ensure(w, h, RenderTargetFormat{...}, name)`, `destroy()`) | `vr_glutil.hpp` |
| an in-world tool panel's push buttons: a button's middle, a hand pressing it, the button under a hand | `toolpanel::Frame`, `Grid`, `buttonCentre`, `pressedBy`, `buttonUnder` | `vr_toolpanel.hpp` |
| a bounded undo stack (oldest dropped); a tool's feedback line (panel + console) | `toolpanel::pushUndo(stack, max, item)`, `toolpanel::say(line, until, tool, text, seconds)` | `vr_toolpanel.hpp` |
| a panel image's 2D text and boxes (Quake's font, gold/white, shrunk to fit) | `toolpanel::Rect`, `fill`, `text`, `textFit` | `vr_toolpanel.hpp` |
| a client one-shot sound at a place / on the local player | `audio::playAt(sfx, at, volume, attenuation, entity = 0)`, `audio::playLocal(sfx, volume)` | `vr_audio.hpp` |
| per-slot values from a data file (`quakevr/data/<x>.txt`; their `vr_<x>_<key>_NN` stand-ins): storage, names, a value's key | `DataTable<Key, Slots, Keys>` (`load`, `at`, `keyOf`, `find`, `set`, iteration); every table's stand-ins: `standInTables()` (vr_config.hpp) | `vr_slottable.hpp` |
| QC functions the engine calls every frame | a `progs::Bindings` member resolved once per map (`bindings().arenaCards.CardSerial`), never `findFunction("...")` per frame | `vr_progs.hpp` |
| work done at each map load, in order | a row of `prewarmSteps` (vr_main.cpp `VR_NewMap`) | `vr_main.cpp` |
| a new view entity (hands, weapons, body parts) | Declare the field in `Entities` in draw order and add its `drawGroup` range in the same position. `forEachEntity` reflects each field. Group parallel `za::Array` fields in a struct to visit all parts of one slot together. The compiler checks the ranges and slot counts. | `vr_view_internal.hpp` |
| client diagnostic totals sampled across maps | `mem::ClientMetrics<T>`, explicitly cleared by the report | `vr_client_metrics.hpp` |
| one client scene shared by all local views, keyed by entity and cleared on client world reset | `mem::ClientScene<T>` for presentation data such as NPC poses. Use per-seat storage for player input and view state. | `vr_client_scene.hpp` |
| state forgotten with the server's world or when the client's state is cleared (a map, a loaded game) | a `mem::Reset` next to the state (`ResetEvent::ServerWorld` / `ClientState`, its phase); per-map data rebuilt: compare `worldGeneration()` (with the world pointer) | `vr_mem.hpp`, `vr_main.hpp` |

### Game code (refactor A4)

Use these instead of a local copy (refactor 2026-10-29, cluster A4; QuakeC then, C++ in `Quake/game` now).

- All the players: `for (Ent p = VR_Player (); p; p = VR_NextPlayer (p))` (vr_util.cpp). One player is the one it
  is about (the activator, the owner, the enemy, the nearest), never the first: right alone, wrong in coop and split
  screen. `VR_Player ()`, `VR_PlayerAlive ()` (the first living one) or a `find` for "player" outside such a loop
  fails the build (qvr_checks canonical's game-first-player; its allowlist says why each of today's is meant).
- `vr_util.cpp`: `clamp(v, lo, hi)`, `VR_Wrap180(a)` (-180 .. 180,
  floor form; the base packs' one-step `if(d > 180) d -= 360` wraps are a different rule and stay), `VR_Cross(a, b)`,
  `VR_Lerp(a, b, t)`, `VR_Smooth(x)` (clamped smoothstep), `VR_PointSegmentDistance(p, a, b)`,
  `VR_SegmentDistance(a0, a1, b0, b1)` (closest points in `vr_seg_s`, `vr_seg_t`) and `VR_SegmentDistanceEps` (the
  same with a site's own thresholds).
- `vr_testutil.cpp` (tests only): `VR_Test_Begin("tag")`, `VR_Test_Check(ok, what)` (`<tag>: PASS|FAIL <what>`),
  `VR_Test_Verdict()` (`<tag>: <p> passed, <f> failed`), one tally (`vr_test_pass`, `vr_test_fail`);
  `VR_Test_BeginFlags(tag, VR_TEST_LOUD | VR_TEST_QUIET)`: lines broadcast (bprint), passes unprinted;
  `VR_Test_VerdictPart("part")` (`<tag>: <part> <p> passed, <f> failed`), `VR_Test_Count(ok)` (an older test's own
  check line, counted), `VR_Test_Nest(tag, flags)` / `VR_Test_Unnest()` (a test run inside another: agtest's agshot).
  One spawner: `VR_Test_Spawn(player, kind, at, yaw)` (the dispenser's numbers; impulse 241's). The armed
  grunts' harness (`VR_AGT_Check/Print/Spawn/Remove/Hunt`, vr_armedgrunt_test.cpp) and the arena's `VR_AT_Check` count
  on that tally. A new test never keeps its own pass/fail globals or verdict line (qvr_checks canonical's
  game-test-* families). Scripts: `Misc/quakevr/qvrtest.py` / `qvrtest.sh` (TESTING.md, "Writing a test").
- Include `game_test.h` for `game::check (ok, "plain message")` or `game::checkf (ok, QS ("distance %.1f"), distance)`.
  Both call `VR_Test_Check`. The latter passes the result of `bi::sprintf` directly, preserving the VM's temporary
  string lifetime. Evaluate any order-dependent calls before the assertion.
- Cvars and tuning constants: the variable itself, as the engine reads it (`qvr::vr_x.value`; an engine cvar
  `::skill.value`), with nothing to declare (the build's view does it); a player's preference `bi::clientpref (player,
  qvr::vr_x)`; one with no variable (a data file's) `bi::setting ("name")`. Never `bi::cvar ("...")` (qvr_checks canonical's game-cvar-by-name: only the allowlisted sites, names built at run time, tests' cvar
  tables put back by name and the imported mods' own). A `bi::setting` name that is no setting prints `which is no
  setting` and fails the game test that read it (VR_Test_Verdict).
- A per-hand field of a pair: `VR_HAND_FIELD(e, xHand, loadportpos, offloadportpos)` (vr_util.qc), not a hand-written
  `xHand == cVR_MainHand ? e.loadportpos : e.offloadportpos`.
- Tables, not if-chains (refactor B1): a weapon's numbers, model, name, ammo and pickup classname are its row of
  `VR_WEAPONS` (`Quake/game/vr_weaponutil.cpp`, game_defs.cpp; one row a weapon id, in id order: a new weapon is a new row; the
  `WeaponIdTo*` functions read their column); the arena perks' name, text, card model and colour are `VR_ARK_PERKS`
  (vr_arena_perks.cpp); ClientObituary's words are `VR_OBIT_MONSTERS` / `VR_OBIT_TRAPS` / `VR_OBIT_WEAPONS` (client.cpp);
  the waves' monster kinds (arena and horde) `VR_WAVE_KINDS` (vr_arena.cpp); the horde's squads and wave picks
  `MGH_SQUADS` / `MGH_WAVES` (vr_mg_horde.cpp); AD's weapon upgrades `AD_UPGRADES` (vr_ad_bridge.cpp).
  A struct array with an initializer (`MG_poses`, these) is the form; a value a setting or a function decides stays a
  line of code before the table read.
- Builtins: a `= #0` prototype is bound by name; `qvr_checks builtins` (run by the kit's build.sh) fails the
  build when one names no engine builtin, or a `vrBuiltins` entry has no prototype.

## Body actions are per player (flatanimsync, 2026-12-01)

His words: "animation/interaction paths should be consistent in singleplayer, splitscreen, and multiplayer". A body action
that moves a player's legs or trunk (the front kick, its stomp and jumping kick, the crouched leg sweep, the wall jump's
foot) lives in ONE per-player state, `bodyaction::State` (Quake/vr/vr_bodyaction.hpp): each seat's own taken from its seat
part (`ns::action()`, gathered by `bodyaction::local()`), sent up in the move's body pose (`VrBodyPose::action`) and passed
on in every avatar (QVR_SVC_AVATAR). Every body is posed from it by the same code: your own from your seat's, another
player's (a splitscreen seat's copy, a remote client's) from his avatar's, `avatar::poseOther` setting
`bodyaction::posingOther()` while it poses him. The action's module reads the body through that (its `st()` returns the
other body's state filled from his action; his view yaw, ground and origin from the Actor), never `cl.viewangles` /
`cl.onground` / `cl.viewentity` directly in its posing.

- Never gate a body action in the poser on whose body it is (`!posingOther() && flatkick::leg(...)` drew the kick on your
  own body only: nobody else saw it). `qvr_checks pose_sync` fails on it, and on a new `ns::leg / legPosed / footToes /
  footTurn / footPosed / torso / torsoLean` call in `vr_avatar*.cpp` whose namespace is not a wired body action (listed in
  Tools/qvr_checks/pose_sync.cpp and taken by vr_bodyaction.cpp's `local()`) or a reviewed local-only source (body
  tracking).
- Its sounds too: a sound tied to a body action is heard by every player, positional from the actor. One the game plays
  (SV_StartSound) already is; one his own client plays (a stomp's swooshes) is played by the other clients from his
  replicated action (`flatkick::otherSounds` from vr_mpavatar.cpp: seat 0's pass, never a local seat's own player).
- A new action: give its module a seat part, an `action(bodyaction::State&)`, a kind in `bodyaction::Kind`, read the
  posed body through `bodyaction::posingOther()`, add it to pose_sync's list, and add a row to `vr_seat_sync_test
  flatlegs` (Quake/vr/vr_seatsync.cpp `legsActions`: the other seat's copy follows the actor's own body frame by frame).

