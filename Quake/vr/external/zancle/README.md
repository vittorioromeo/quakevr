# Zancle (vendored: the modules Quake VR uses)

Vittorio Romeo's C++23 library (a fork of SFML grown into a general toolkit). zlib licence for the SFML-derived parts
and the author's own (`license.md`); moodycamel's queue is under the simplified BSD licence (the header of
`extlibs/moodycamel/concurrentqueue.h`), its semaphore under zlib (`lightweightsemaphore.h`).

- Upstream: https://github.com/vittorioromeo/zancle, branch `master` (the one to use: his word,
  2026-12-01).
- Commit: `bf6715c400b9463e6c67e072858236b6229a85b5` (2026-12-24, `master`: the merge of vittorioromeo/zancle#64, the
  full review of the library; from `b794edb2` (2026-12-05) by zancleup2: the risk review in `docs/vr-port/archive/ROUND29.md`,
  "zancleup2"; the one before in `docs/vr-port/archive/ROUND26.md`, "zancleup"). The vendored files are upstream's,
  unchanged: no local changes.

The Quake VR code is written on Zancle instead of the C++ standard library (`docs/vr-port/archive/ROUND21.md`, "Zancle
migration"; `docs/vr-port/CODE_STYLE.md`, "Zancle, not the standard library"). Vendored: the headers the VR code
includes and every header they reach, each reached header's source file, and moodycamel's three headers (upstream's
`extlibs/headers/moodycamel/`, here `extlibs/moodycamel/`): 204 files, about 1.1 MB.

- `include/Zancle/`: `Algorithm` (Sort, StableSort, NthElement, Find, AnyOf, Count, Copy, Erase, Remove, Rotate,
  Unique, MaxElement, Fill, Iota, Replace, LowerBound, UpperBound, StablePartition), `Base` (the builtin macros:
  Memcpy, Strcmp, BitCast, IsNan, IsFinite..., Limits, Assert, Macros, Swap, IntTypes, SizeT, ReverseIterator...),
  `Chrono` (Clock, with nanosecond readings, and Time), `Concurrency` (Atomic, AtomicMutex, LockGuard, Thread,
  ThreadPool, ParallelFor), `Container` (Vector, SmallVector, InPlaceVector, ChunkedVector, Array, Bitset,
  AnkerlUnorderedDense), `Math` (the math wrappers, with Abs, Hypot, Cbrt, Log2, Exp2, Llround, Copysign; MinMax,
  Clamp), `Random` (FastNonCryptoRng and its xoroshiro128++ generator), `String` (String, StringView, ToString, ToChars,
  FmtAppendMixinFwd), `Trait`, `Vocabulary` (Optional, Span, UniquePtr, Pair, FunctionRef, FixedFunction,
  InPlacePImpl), `Config.hpp`.
- `src/Zancle/`: `Base/{Abort,Assert,StackTrace}.cpp`, `Chrono/Clock.cpp`, `Concurrency/*.cpp` (with `ParallelFor.cpp`),
  `String/String.cpp`, `Vocabulary/Optional.cpp`, `Lifetime/LifetimeTrackingABICheck.cpp` (the symbol `Config.hpp`'s ABI
  check references).

The list is made by following the includes (a header's `#include`s, and its source file's if it has one, a private
`src/` header's too), from the
Zancle headers that `Quake/vr`'s files include; nothing else is kept. The whole engine is built as C++23 (its C files
as C) by GCC or Clang, on Windows by clang-cl (Zancle is written against the GCC/Clang builtins: `__atomic_*`,
`__has_builtin`), with Zancle's `include` on the include path and `ZA_STATIC` defined.

Build (every build file compiles the same set):

- Zancle's own sources: a static library, C++23, `ZA_STATIC`: CMake's `qvr_zancle` (clang-cl,
  as the engine; the same runtime library as ironwail per preset; ThinLTO with QVR_LTO, as the engine),
  linked into the engine; the Makefiles' `ZANCLE_CXXFLAGS`. Links `synchronization.lib`
  (WaitOnAddress).
  - Release: optimised, `NDEBUG` (Zancle's asserts off).
  - Debug, by the switch `QVR_ZANCLE_DEBUG` (CMake option, Makefile variable; `docs/BUILDING.md`):
    on (the default while the migration settles), built as the engine's Debug (unoptimised, Zancle's asserts on; the
    engine gets the define `QVR_ZANCLE_DEBUG`); off, optimised with its asserts off, as in Release.
- In the engine's own files Zancle's headers follow the engine's settings: its asserts follow the engine's `NDEBUG`
  (on in Debug). A failure calls `Quake/vr/vr_zancle.cpp`'s handler (a Quake error; in a test run, the crash report
  with its stack), for the engine's files and, with `QVR_ZANCLE_DEBUG`, the library's: installed at startup with
  `za::setAssertHandler` (`VR_InstallCrashHandler`). Without `QVR_ZANCLE_DEBUG` the library has no assert function
  (`Assert.cpp` defines it with `ZA_DEBUG` only) and `vr_zancle.cpp` defines it for the engine's Debug files.
  `vr_crash_test assert` / `zassert` (Debug > Crashes) fail one, in the engine's code or the library's.
- CMake (`Quake/vr/vr.cmake`): on Windows configure with `-T ClangCL` (plain MSVC stops with a message). The Makefiles:
  `-pthread` or `-lsynchronization`; the engine's C++ files are `-std=c++23 -DZA_STATIC` with Zancle's `include`.

Local changes: none. The last ones went upstream with vittorioromeo/zancle#28 (merged at `826841b2`; `MakeUnsigned` followed with #29 at `d9b7b073`):
`ThreadPool::setIdleHook` (idle job workers give back their heap pages: `vr_jobs.cpp`), `ParallelFor`'s retry when
every gate is in use and its `getOutstandingHelpers`/`getSlotsInUse` snapshots (gridstall), `InterferenceSize.hpp`
for GCC/clang targets, `ReferenceConvertsFromTemporary.hpp` for the NDK's clang 18, `String.cpp`'s GCC-only
pragmas, `Base/FwdStdNew.hpp`, `Clock::nowUnixNanoseconds`, and the libc builtin headers written for Quake VR
(`Base/Str*.hpp`, `Wcsncmp`, `Stricmp`, `IsFiniteBits`, `Math/Tanh`, `za::piDouble`). Earlier ones went upstream at
`fad225a4` and `4ed9c3cc` (archive/ROUND21.md). A new edit to a vendored file goes upstream first (a pull request to
`master`), then comes back with `--update`.

To update: `python Misc/quakevr/zancle_vendor.py --update <upstream checkout>` copies every vendored file upstream
changed and adds what the VR code's includes now reach (without `--update`, only what is missing; with named headers,
those); `--list-unused` lists what nothing reaches any more (to delete). Then change the commit above.
