# Quake VR's GLM fork

This folder is **our fork of GLM**, not a plain copy: upstream is <https://github.com/g-truc/glm>, version **1.0.1**
(`detail/setup.hpp`, `GLM_VERSION_MESSAGE`). The license is upstream's, unchanged (`COPYING.txt`: the Happy Bunny
License or the MIT License).

## What we changed and why

**No standard headers in the core.** Upstream includes `<limits>`, `<cmath>`, `<cfloat>`, `<climits>`, `<cstddef>`,
`<cstdint>`, `<cstring>` and `<type_traits>`. With the MSVC STL, `<limits>` alone pulls `<cwchar>` -> the UCRT's
`wchar.h` -> `intrin.h` (every x86 intrinsic header): ~0.35 s of parsing in every file that includes a GLM vector,
which is every generated game-code file (`Quake/game`, through `game_rt.h` -> `glm/vec3.hpp`) and every VR file.
In the 2026-11-30 profile that was ~260 of the build's ~840 CPU-s of parsing (docs/vr-port/BUILD_SPEED.md,
"GLM fork").

- `detail/qvr_std.hpp` (new) provides the pieces GLM used from those headers, in `glm::qstd`: `numeric_limits` (the
  members GLM reads), `size_t`, the `intN_t`/`uintN_t` types, `make_unsigned`, the `<cmath>` functions as float,
  double and long double overloads that call the compiler builtins (`__builtin_sinf` for `sin(float)`: the same C
  function the standard library's overload calls), `abs`, `isnan`, `isinf`, `memcpy`, `memcmp`. The limits, integer
  types and `make_unsigned` come from Zancle (`Quake/vr/external/zancle`, `Base/Limits.hpp`, `Base/IntTypes.hpp`,
  `Trait/MakeUnsigned.hpp`). Clang only (Quake VR builds with clang-cl and the NDK's clang).
- Every `std::<name>` for those names became `glm::qstd::<name>` (also `using std::sin;` -> `using glm::qstd::sin;`),
  and the unqualified `memcpy` calls in `gtc/type_ptr.inl` and `gtc/packing.inl` became `glm::qstd::memcpy`.
- The eight headers above are no longer included; `<cassert>` became `<assert.h>` (the same `assert`, without
  `<yvals_core.h>`). `detail/setup.hpp` includes `qvr_std.hpp`.
- `gtx/common.inl` and `gtx/compatibility.inl` include `<cmath>` themselves (`std::fpclassify`, `std::isfinite`):
  experimental headers Quake VR doesn't use, kept compiling. The other gtx headers that need the standard library
  (`gtx/io`, `gtx/string_cast`, `gtx/hash`, `gtc/random`'s `std::rand`) still include what they use.

**Quaternions without the matrix headers** (includes-7). Upstream's `detail/type_quat.hpp` includes
`gtc/matrix_transform.hpp` (all of mat4 plus the projection/clip-space/transform functions), `gtc/constants.hpp` and
the mat3x3/mat4x4 types, and `gtc/quaternion.hpp` includes them again: ~45 ms in each of the ~360 VR files that use a
quaternion. Neither needs them to declare its functions: `qua`'s matrix constructors and conversion operators and
`mat3_cast` / `mat4_cast` / `quat_cast` take or return `mat<3/4, 4, T, Q>`, which `detail/qualifier.hpp` declares, and
their bodies are templates, complete only where called. So `type_quat.hpp` includes only the vec3/vec4 types and the
relational headers, and `gtc/quaternion.hpp` drops `matrix_transform.hpp`, the two matrix types and
`gtc/constants.hpp` (its `epsilon` comes from `ext/scalar_constants.hpp`). A file that converts between quaternions and
matrices includes `<glm/mat3x3.hpp>` / `<glm/mat4x4.hpp>` itself (the compiler says so: "implicit instantiation of
undefined template").

Nothing else differs from upstream (no parts removed: unused headers cost nothing to parse).

## Same results

`Misc/quakevr/glm_check/glm_check.sh` builds a program that runs the GLM functions Quake VR uses (a grep of `glm::`
in the code) on fixed inputs and special values, with the engine's compiler and Release optimisation, and compares a
hash of every result with `glm_check_upstream.txt` (the same program built against upstream 1.0.1): bit-exact.
`--all-headers` also compiles every ext/gtc/gtx header. Run it after any change here.

## Updating from upstream

Copy the new release over this folder, keep `qvr_std.hpp` and this file, and redo the replacement: the
`std::<name>` -> `glm::qstd::<name>` rename for the names `qvr_std.hpp` provides and the removal of those includes
(a script did it: the regular expression `(?<![\w:])(?:::)?std::(<names>)\b`, the include lines of the eight
headers dropped, `<cassert>` -> `<assert.h>`). Then the glm_check (with `--glm` on a pristine upstream copy and
`--out` to refresh the reference first, if the release changes results), the build, and the tests.
