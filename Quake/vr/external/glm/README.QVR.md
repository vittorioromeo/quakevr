# Quake VR's GLM fork

This folder is **our fork of GLM**, not a plain copy: upstream is <https://github.com/g-truc/glm>, version **1.0.3** (1.0.1 until 2026-11-30)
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

**Function headers without the vector types** (glmup). Upstream's `exponential.hpp` and `detail/func_common.inl`
(`common.hpp`) include vec1..vec4, `geometric.hpp` vec3, `matrix.hpp` vec2..vec4, all to declare templates on
`vec<L, T, Q>` that need the types only where called (and the caller has the ones it passes). They now include vec1
only (the scalar overloads run through `vec<1>`), `matrix.hpp` none (the matrix types bring their columns). No-PCH
rebuild (ClangBuildAnalyzer, A/B/A-B): geometric.hpp 7.0 -> 4.9/5.8 s (x415), matrix.hpp 6.8 -> 4.0/4.7 s (x366),
mat3x3.hpp 7.9 -> 5.1/5.9 s, common.hpp 4.7 s -> under the report's threshold. With the PCH (vr_pch.hpp, PC and
Android) the VR files get glm.hpp whole, so this is for the no-PCH builds and the include tools. The quaternion headers
keep vec3/vec4: their bodies and relational results use them.

**1.0.3's operator rewrites not taken** (glmup, 2026-11-30). 1.0.3 reimplemented the vector and matrix operators for
its SIMD paths (Quake VR builds GLM without SIMD); where that changes results or compile time, the fork keeps 1.0.1's
code, so the fork's results are still 1.0.1's, bit for bit:
- `detail/type_vec3.inl`, `detail/type_vec4.inl`: 1.0.1's. 1.0.3 routes every vec3/vec4 operator through
  `compute_vector_decl.hpp` (which included `<functional>`) and `functor2`: +4-6 ms in every file that includes a
  vector, same arithmetic; and its `-vec3` is `0 - v`, which turns `-(+0)` into `+0` instead of `-0` (the sign
  reaches `atan2` & co.). `compute_vector_decl.hpp` is again unused; its `std::plus`... are `glm::qstd::plus`...
  (`qvr_std.hpp`), no `<functional>`.
- `detail/type_mat3x3.inl`, `detail/type_mat4x4.inl`: 1.0.1's. 1.0.3 computes `vec4 * mat4` with `dot` (pairwise
  sums: other rounding) and includes `common.hpp` / `geometric.hpp` from the matrix types.
- `detail/func_geometric.inl`: `dot(vec4, vec4)` keeps the pairwise sum under clang-cl too (1.0.3 sums left to right
  when `_MSC_VER` is defined, which clang-cl defines; the Android build never did).
- `detail/setup.hpp`: 1.0.3 dropped `GLM_VERSION_MESSAGE`; the fork keeps it ("GLM: version 1.0.3").
The rest of 1.0.3 is in (fixes such as vec4's swizzle constructors, `fclamp`, `quaternion_exponential`, the renamed
`type_vec_simd.inl` / `float_normalize.inl`, the new experimental `gtx/iteration` and `gtx/structured_bindings`,
which still include `<iterator>` / `<utility>` like the other standard-library gtx headers).

Nothing else differs from upstream (no parts removed: unused headers cost nothing to parse).

## Same results

`Misc/quakevr/glm_check/glm_check.sh` builds a program that runs the GLM functions Quake VR uses (a grep of `glm::`
in the code) on fixed inputs and special values, with the engine's compiler and Release optimisation, and compares a
hash of every result with `glm_check_upstream.txt` (the same program built against upstream 1.0.1, the results the
fork keeps): bit-exact. `--all-headers` also compiles every ext/gtc/gtx header. Run it after any change here.
Pristine 1.0.3 differs in 3 of the checks (`vec4`, `vec4_normalize_minmax`: the `dot` order; `quatLookAt`: `-vec3`),
and 1 more since glmup added the operator checks (`vec4_mul_mat4`).

## Updating from upstream

`Misc/quakevr/glm_check/glm_update.py <old release's glm/> <new release's glm/>` (the official release archives, in
C:/OHWorkspace/tools/glm-<version>): a 3-way merge of the fork with the new release, after giving both releases the
fork's mechanical edits (the `std::<name>` -> `glm::qstd::<name>` rename for the names `qvr_std.hpp` provides, the
regular expression `(?<![\w:])(?:::)?std::(<names>)\b`; the include lines of the eight headers dropped; `<cassert>` ->
`<assert.h>`). Resolve its conflicts by hand, check new code for standard includes and for changed arithmetic (the
list above), then the glm_check (with `--glm` on a pristine upstream copy and `--out` to see what the release
changes), the build, and the tests.
