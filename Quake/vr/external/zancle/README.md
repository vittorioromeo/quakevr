# Zancle (vendored: the modules Quake VR uses)

Vittorio Romeo's C++23 library (a fork of SFML grown into a general toolkit). zlib licence for the SFML-derived parts
and the author's own (`license.md`); moodycamel's queue is under the simplified BSD licence (the header of
`extlibs/moodycamel/concurrentqueue.h`), its semaphore under zlib (`lightweightsemaphore.h`).

- Upstream: https://github.com/vittorioromeo/zancle, branch `rebrand_to_zancle`
- Commit: `2f8a1ca5b147019a9587e342107da167e48637ed` (2026-10-07, branch `zancle-concurrency-fixes` off `7bd385db`:
  the five concurrency fixes of `docs/vr-port/archive/ZANCLE_CONCURRENCY_REVIEW_2026-10-04.md`, for `rebrand_to_zancle`);
  with the local changes listed under "Local changes" below (not upstream yet: an update must keep them).
- Plus three commits on branch `qvr/zancle3` (off `2f8a1ca5`; made by the zancle3 job, 2026-11-23, not yet upstream):
  `db1a6af6` `Base/FwdStdNew.hpp` (`std::nothrow_t`/`nothrow` and the nothrow allocation functions without `<new>`;
  `za::AlignValT`, `za::NothrowT`), `99163ba2` `Clock::nowUnixNanoseconds` (the wall clock since the Unix epoch:
  `Chrono/Clock.hpp`, `src/Zancle/Chrono/Clock.cpp`), `e1737e7a` (tests only: the math and algorithms against the
  standard library's, which replaced Quake VR's `vr_zancle_math_test`). The vendored files match `e1737e7a`.
- Added from `e1737e7a` (zanclelib, 2026-11-30, `zancle_vendor.py <checkout> <headers>`): `Base/FloatTypes.hpp`,
  `Base/Strncpy.hpp`, `Math/Cosh.hpp`, `Math/Frexp.hpp`, `Math/Ldexp.hpp`, `Math/Nextafter.hpp`, `Math/Rint.hpp` (the
  libc builtin macros the engine's C++ now calls instead of `<math.h>`/`<string.h>`).
- New, written for Quake VR (his ask 2026-12-01; the same files in his SFML checkout, not committed upstream yet):
  `Base/Strchr.hpp`, `Strrchr.hpp`, `Strcspn.hpp`, `Strspn.hpp`, `Strcpy.hpp` (`ZA_STRCHR` ..: `Strncpy.hpp`'s
  pattern), `Math/Tanh.hpp` (`ZA_MATH_TANH`/`F`/`L`: `Cosh.hpp`'s), `Base/IsFiniteBits.hpp` (`ZA_ISFINITE_BITS(x)`, a
  float or a double: the exponent bits, so right under `-ffast-math` too, unlike `ZA_ISFINITE`), and
  `Math/Constants.hpp`'s `za::piDouble` (`M_PI`'s value). Then (zanclelib2): `Base/Wcsncmp.hpp`, `Strpbrk.hpp`,
  `Strdup.hpp` (`ZA_WCSNCMP` ..: builtins), `Strnlen.hpp` (`ZA_STRNLEN`: a loop where there is no builtin) and
  `Stricmp.hpp` (`ZA_STRICMP` / `ZA_STRNICMP`: ASCII case-insensitive, no locale).

The Quake VR code is written on Zancle instead of the C++ standard library (`docs/vr-port/archive/ROUND21.md`, "Zancle
migration"; `docs/vr-port/CODE_STYLE.md`, "Zancle, not the standard library"). Vendored: the headers the VR code
includes and every header they reach, each reached header's source file, and moodycamel's three headers (upstream's
`extlibs/headers/moodycamel/`, here `extlibs/moodycamel/`): 202 files, about 1.5 MB.

- `include/Zancle/`: `Algorithm` (Sort, StableSort, NthElement, Find, AnyOf, Count, Copy, Erase, Remove, Rotate,
  Unique, MaxElement, Fill, Iota, Replace, LowerBound, UpperBound, StablePartition), `Base` (the builtin macros:
  Memcpy, Strcmp, BitCast, IsNan, IsInf, IsFinite..., Limits, Assert, Macros, Swap, IntTypes, SizeT, ReverseIterator...),
  `Chrono` (Clock, with nanosecond readings, and Time), `Concurrency` (Atomic, AtomicMutex, LockGuard, Thread,
  ThreadPool, ParallelFor), `Container` (Vector, SmallVector, InPlaceVector, Array, Bitset, AnkerlUnorderedDense), `Math` (the math
  wrappers, with Abs, Hypot, Cbrt, Log2, Exp2, Llround, Copysign, Trunc; MinMax, Clamp), `Random` (FastNonCryptoRng and
  its xoroshiro128++ generator), `String` (String, StringView, ToString, ToChars, FromChars), `Trait`, `Vocabulary`
  (Optional, Span, UniquePtr, Pair, FunctionRef, FixedFunction, InPlacePImpl), `Fmt/FmtAppendMixinFwd.hpp`,
  `Config.hpp`.
- `src/Zancle/`: `Base/{Abort,Assert,StackTrace}.cpp`, `Chrono/Clock.cpp`, `Concurrency/*.cpp` (with `ParallelFor.cpp`),
  `String/String.cpp`, `Vocabulary/Optional.cpp`, `Lifetime/LifetimeTrackingABICheck.cpp` (the symbol `Config.hpp`'s ABI
  check references).

The list is made by following the includes (a header's `#include`s, and its source file's if it has one, a private
`src/` header's too), from the
Zancle headers that `Quake/vr`'s files include; nothing else is kept. The whole engine is built as C++23 (its C files
as C) by GCC or Clang, on Windows by clang-cl (Zancle is written against the GCC/Clang builtins: `__atomic_*`,
`__has_builtin`), with Zancle's `include` on the include path and `ZA_STATIC` defined.

Build (every build file compiles the same set):

- Zancle's own sources: a static library, C++23, `ZA_STATIC`: `Windows/VisualStudio/zancle.vcxproj` (the ClangCL
  toolset, as the engine; the same runtime library as ironwail per configuration; ThinLTO in Release, as the engine),
  which `quakevr.props` references; CMake's `qvr_zancle`; the Makefiles' `ZANCLE_CXXFLAGS`. Links `synchronization.lib`
  (WaitOnAddress).
  - Release: optimised, `NDEBUG` (Zancle's asserts off).
  - Debug, by the switch `QVR_ZANCLE_DEBUG` (MSBuild property, CMake option, Makefile variable; `docs/BUILDING.md`):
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

Local changes (not upstream yet: `zancle_vendor.py --update` overwrites them; re-apply, or upstream them first):

- `Concurrency/ThreadPool.hpp` and `src/Zancle/Concurrency/ThreadPool.cpp`: `ThreadPool::setIdleHook` (a worker's
  timed wait; the hook runs once a worker has had no job that long): idle job workers give back their heap pages
  (`vr_jobs.cpp`, `vr_crtheap_info.c`; 6e5fc7980). Without it `vr_jobs.cpp` doesn't build.
- `Concurrency/ParallelFor.hpp`: a call made while every gate is in use (or the helper budget is used up) tries again
  after each of its chunks and posts its helpers once one frees, instead of running every chunk alone (gridstall: the
  light grid's probes ran 46-58 s on the main thread while the hull's nested calls held all 64 gates; ROUND26.md);
  `ParallelForSlots::getOutstandingHelpers` and `getSlotsInUse` (snapshots for `vr_jobs_info` and the stall line).
- `Base/InterferenceSize.hpp`: the cache line size for GCC/clang targets too (`__aarch64__`, `__x86_64__`,
  `__i386__`, `__arm__`), not only MSVC's macros (96f3490af: the Quest and Linux builds).
- `Trait/ReferenceConvertsFromTemporary.hpp`: older clang (the Android NDK's clang 18, whose libc++ lacks the trait):
  `__reference_binds_to_temporary` (96f3490af).
- `src/Zancle/String/String.cpp`: its `-Wclass-memaccess` pragmas for GCC only (clang has no such warning; 96f3490af).

Before those: none since 534219bf (and none at 304ea6c3 or 2f8a1ca5). The last ones went upstream at `fad225a4`: `MaxAlignT.hpp`'s `__float128` guard
(`__SIZEOF_FLOAT128__`, for 32-bit clang-cl), `InitializerList.hpp`'s real `<initializer_list>` under `_MSC_VER` (two
layouts of one type had corrupted memory: archive/ROUND21.md, "Zancle update to 4ed9c3cc"), and the assert hook
(`za::setAssertHandler`, in place of QVR's edit to `Assert.cpp`). `Config.hpp`'s clang-cl C++23 check went upstream at
4ed9c3cc.

To update: `python Misc/quakevr/zancle_vendor.py --update <upstream checkout>` copies every vendored file upstream
changed and adds what the VR code's includes now reach (without `--update`, only what is missing; with named headers,
those); `--list-unused` lists what nothing reaches any more (to delete). Then change the commit above.
