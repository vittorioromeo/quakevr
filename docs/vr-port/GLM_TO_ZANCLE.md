# Can Zancle's Vec2 / Vec3 replace GLM? A gap report (2026-12-01)

His words (2026-12-01, item 3): "Also can you check if Zancle's `Vector2<T>` and `Vector3<T>` classes could replace
GLM's? If we wanted to get rid of GLM in favour of Zancle, what functionality is missing from Zancle that we could
reimplement from GLM?"

Research only: no game code changed. Zancle's source of truth is `C:/OHWorkspace/SFML` (`include/Zancle`); the classes
are named **`za::Vec2<T>` / `za::Vec3<T>`** (`Geometry/Vec2.hpp`, `Vec3.hpp`, aliases `Vec3f/i/u/uz`), not `Vector2/3`
(`za::Vector<T>` is the container). The copy vendored in this tree (`Quake/vr/external/zancle`) is older: it has only
`Geometry/Priv/Vec2Base.hpp`, no `Vec3.hpp`, no `Vec2.hpp`: the zancle job must resync it first.

Scripts that produced the counts: `scratch/zv_survey.py`, `zv_pat.py`, `zv_only.py`, `zv_time.py` (not committed; the
tables below are their output on origin/next 910f69899, 2933 first-party `.c/.cpp/.h/.hpp/.inl` files).

## Verdict

**Technically feasible, bit-exact achievable, but not worth doing for build speed, and a half-migration is worse than
none.** Vec2/Vec3 alone cover about 70% of the references but the VR code mixes them with quaternions and matrices
(`q * v`, `m * v`) in 596 files, so Zancle needs Vec4, Mat3, Mat4 and Quat too (the bulk of the work) before the type
can flip. About 3 weeks of worker time plus review. Recommendation at the end.

## 1. What the code uses from GLM

63,008 `glm::` references, 86 distinct names, 1,776 files (no `using namespace glm`, no `GLM_FORCE_*`: so no swizzles,
no SIMD, no `GLM_FORCE_INTRINSICS`; every vector op is scalar code). Includes: `glm/vec3.hpp` x629, `geometric.hpp`
x339, `vec2.hpp` x206, `vec4.hpp` x195, `common.hpp` x187, `trigonometric.hpp` x174, `gtc/quaternion.hpp` x154,
`mat3x3.hpp` x149, `matrix.hpp` x91, `mat4x4.hpp` x69. No gtx extensions at all (gtc: quaternion, constants, type_ptr,
matrix_transform x1; ext: scalar_constants, matrix_transform x10).

| Where | files using GLM | glm refs | needs only vec2/vec3 + scalar functions |
|---|---|---|---|
| `Quake/vr` (hand-written VR code) | 596 | 45,250 | 259 files |
| `Quake/game` (generated QuakeC->C++, `ad`, `gview`, `decls`, `copper`, `waypoints`, `dwell`, `frikbot`) | 1,180 | 17,572 (all `glm::vec3`, nothing else) | all 1,180 |
| `Misc` (glm_check, convex fixture) | 2 | 186 | 1 |
| engine C files | 0 | 0 | |

Per feature (all directories; `Quake/vr` has everything except 17,572 of the vec3):

| Feature | refs | Feature | refs |
|---|---|---|---|
| `vec3` | 43,093 | `mix` | 426 |
| `dot` | 2,631 | `degrees` | 370 |
| `length` | 2,489 | `angleAxis` | 298 |
| `vec4` | 1,977 | `max` / `min` | 297 / 247 |
| `vec2` | 1,842 | `inverse` | 296 |
| `normalize` | 1,520 | `transpose` | 290 |
| `distance` | 1,209 | `mat3_cast` / `quat_cast` | 209 / 150 |
| `mat3` | 1,177 | `slerp` | 124 |
| `quat` | 1,029 | `abs` / `clamp` | 112 / 80 |
| `dvec3` (double) | 754 | `any`, `all`, `greaterThan`... | ~150 |
| `cross` | 671 | `ivec2/3/4`, `uvec3` | 80 |
| `radians` | 488 | `make_mat4` 31, `outerProduct` 26, `translate` 23, `determinant` 24, `conjugate` 25, `smoothstep` 26, `dmat3` 23 | |
| `mat4` | 437 | `rotate` 11, `value_ptr` 9, `mat4_cast` 9, `lookAt` 2, `quatLookAt` 2, `ortho` 1, `eulerAngles` 1 | |

Files blocked from "vec2/vec3 only" by: `vec4` 198 files, `mat3` 156, `quat` 129, `inverse` 81, `transpose` 74, `mat4`
71, `angleAxis` 68, `mat3_cast` 58, `quat_cast` 48, `slerp` 47.

Construction style: `glm::vec3{...}` 5,512 (all VR), `glm::vec3(...)` 8,015 (mostly generated: `glm::vec3(N, N, N)`
literals, `glm::vec3(0.0f)` broadcasts), 109 `constexpr glm::...` variables. Game code reads `.x/.y/.z` and a few `[0..2]`;
it does its own `qdot`, `normalize`, `vlen` in `game_rt.h` (double intermediates to match the VM), so it needs the
**type** and its operators, not GLM's functions. `za::Vector<glm::vec3>` (Zancle's container of GLM vectors) is used in
~140 TUs.

## 2. Zancle's API against that

Zancle has (source of truth, SFML repo):

| | `Vec2<T>` | `Vec3<T>` |
|---|---|---|
| members | `x`, `y` (aggregate, default-initialised to 0) | `x`, `y`, `z` |
| length / lengthSquared / normalized | yes (`normalized` = `x * (1/len)`, same sequence as GLM) | yes (asserts `len > 0 && !inf`) |
| dot / cross | yes (`cross` is the 2D scalar) | yes (3D cross, same expression structure as GLM's) |
| `+ - * /` (vec,vec / vec,scalar / scalar,vec), `+= -= *= /=`, unary `-`, `==` | yes | yes (scalar `/` vec only on Vec2) |
| componentWiseMul / Div | yes | yes |
| Vec2 extras | angle, angleTo, rotatedBy, projectedOnto, clampLength*, perpendicular, componentWiseFloor/Clamp, withX/addX... | |
| conversion | `to<OtherVec2>()`, `toVec2i/f/u/uz` | `to<OtherVec3>()` |
| aliases | `Vec2f/i/u/uz` | `Vec3f/i/u/uz` (no `Vec3d`, trivial) |

Also in Zancle: `za::sqrt/sin/cos/tan/asin/acos/atan/atan2/pow/exp/log/floor/ceil/fabs/fmod...` (compiler builtins,
the same C functions `glm::qstd` calls), `za::min/max/clamp`, `za::pi`/`tau` (float), `Angle` (radians/degrees type),
`Transform` (2D 3x3 affine only: `writeTo4x4Matrix`, not a general matrix), `Rect2`. No SIMD anywhere in the vector
types.

**Missing, with the GLM piece to reimplement and a rough effort** (Zancle style: header-only, `constexpr`,
`always_inline/flatten`, one fine-grained header each, doc comments, a test in `test/System`):

| Gap | What GLM has that we use | Effort |
|---|---|---|
| Vec3 completeness | broadcast ctor `vec3(s)`, `operator[]`, `vec*vec` (component-wise `*`, `/`, `+`), `vec+scalar`, `*=vec`, unary `+`, `!=`, explicit conversions `vec3(vec4)`, `vec3(vec2, z)`, `Vec3d`; relational (`greaterThan`, `any`, `all`...) | 0.5 day |
| Vec4 | everything above for 4 floats, `.xyz` helper, ctor from `(vec3, w)` | 0.5 day |
| free functions | `dot length normalize distance cross mix min max abs clamp floor ceil sign fract mod smoothstep radians degrees` on vectors and scalars, `inversesqrt`, `epsilon`/`pi`/`two_pi`/`half_pi` in the GLM constants. Zancle's style is member functions: add free wrappers (`za::dot(a, b)`) so the codemod is mechanical, then optionally convert to members | 1 day |
| Mat3 / Mat4 (+ `dmat3`) | column-major `m[col][row]`, diag/column ctors, `m*v`, `m*m`, `transpose`, `inverse` (GLM's cofactor formula, literally), `determinant`, `outerProduct`, `make_mat4`, `value_ptr` | 3-4 days |
| matrix transforms | `translate`, `rotate`, `scale`, `lookAt`, `ortho` (few uses: 48 refs) | 0.5 day |
| Quat | ctor `(w, x, y, z)` storing `x,y,z,w`, `normalize`, `conjugate`, `inverse`, `q*q`, `q*v` (GLM's `uv/uuv` formula), `angleAxis`, `angle`/`axis`, `slerp`, `mat3_cast`/`mat4_cast`/`quat_cast` (GLM's branchy trace form), `quatLookAt`, `eulerAngles`, `mix` | 2-3 days |
| Swizzles | **not used** (no `GLM_FORCE_SWIZZLE`; the `.xy`/`.rgb` hits are other structs and shader text) | none |
| gtx | **not used** | none |

Zancle's own time budget for this is about 8-10 days of careful work, dominated by the matrix/quaternion maths and
their tests; none of it is conceptually hard because GLM's code is the specification.

## 3. Migration cost (the part that costs)

The codemod itself: 63k references in 1,776 files; mostly `glm::vec3` -> `za::Vec3f` renames (a regex), the rest
function calls (`glm::dot(a,b)` -> `za::dot(a,b)`), compile-error driven. Where it bites: `glm::vec3(0.0f)` broadcasts
and `vec3(vec4)` conversions; implicit conversions GLM allows; `glm::vec<3,float>` spelled out in template code and
in `za::Vector<glm::vec3>`; `value_ptr` (10 sites) becoming `&v.x`; `glm::` overload sets that `normalize(v)` unqualified
(game_rt.h's `normalize` and `vlen` are separate, fine). 5-8 days including review. Total about 3 weeks.

## 4. Compile-time and runtime

Measured here (clang-cl `-fsyntax-only`, C++23, empty-ish TU = 27 ms process floor, median of 7 interleaved runs, loaded
machine; `scratch/zv_time.py`):

| TU includes | parse+analyse, ms | over the 27 ms floor |
|---|---|---|
| `glm/vec3.hpp` only | 40 | +13 |
| `glm/vec3.hpp` + `geometric.hpp`, uses dot/cross/normalize/length | 59 | +32 |
| GLM vec3+vec4+mat3+mat4+quat+geometric+trig+common, uses `q*(m*v)`, `mix` | 82 | +55 |
| Zancle `Vec3.hpp` + `Vec2.hpp`, same dot/cross/normalize/length | 36 | +9 |
| Zancle `Vec3.hpp` alone | 30 | +3 |

So per file, Zancle's vectors parse ~10x faster than our already-trimmed GLM fork. That matters little in this build:
VR files get GLM from the PCH (`glm.hpp` + quaternion, 164 ms, once, per BUILD_SPEED.md), the game group TUs (94) pay
`vec3.hpp` once each, and the GLM instantiations (top entries in the 2026-11-30 cba: `vec<3,float>` 1.2 s, `mat<4,4>`
1.2 s, `operator*` 1.0 s, the other mat sizes ~0.4-0.7 s each) were moved into the PCH by bs3headers (5.5 s -> 0.2 s).
Whole build: 737 CPU-s (fe 202, be 507). Everything GLM-attributable is now well under 10 CPU-s, ~1%: **a Zancle
swap would save about 5-8 CPU-s of 737, below build-to-build noise.** I did not run `cba_report.ps1`/timed full builds:
there is no Zancle implementation to build against, and the saving cannot exceed the above bound. When a prototype
exists, A/B it with `cba_report.ps1` interleaved, medians (the machine is shared).

Runtime: scalar-vs-scalar, identical machine code at -O2 for the same operation order. Debug and `/Ob1` code is faster
with Zancle's `always_inline`/`flatten` (GLM's functions are `inline` only). Quest: neither side uses SIMD (GLM's
`GLM_ARCH` SIMD bits are off without `GLM_FORCE_INTRINSICS`, which no build defines), so no loss; NEON for Vec4/quat
could be added later in Zancle only where results stay bit-identical (they only would for element-wise ops).

## 5. Risks

1. **Bit-identical results** (the main one). Game state, the AO bake's reference bits, QuakeC physics and Box3D's
   determinism depend on exact float results. Facts that help: `-ffp-contract=off` is global on Android
   (`Android/android.cmake`) and for game code on Windows (`vr.cmake`), so Zancle's single-expression
   `x*a.x + y*a.y + z*a.z` equals GLM's `tmp = a*b; tmp.x+tmp.y+tmp.z` (left-to-right, same products); GLM's `cross`
   and `normalize` (`v * (1/sqrt(dot))`) match Zancle's `cross`/`normalized` operation by operation (I compared the
   source). Things that do **not** match and must be ported literally from GLM, not "improved": `mix` (`x*(1-a)+y*a`),
   `radians`/`degrees` (GLM's long constants, not Zancle `Angle`'s `180/pi` formula), `slerp`, `quat_cast`, `inverse`,
   `quat * vec`, `angleAxis`. Any Windows target compiled without contraction-off (`vr.cmake` sets it for the game
   sources only) would need it checked per file.
2. **Safety net exists**: `Misc/quakevr/glm_check/glm_check.sh` hashes 96 GLM functions x 256 inputs (special values
   included) against the same program built with upstream GLM. Build that program against the Zancle implementation and
   compare to `glm_check_upstream.txt`; the swap is bit-exact when 96/96 match. Extend it as new functions are added.
3. **`Vec3::normalized()` asserts a non-zero finite length (`ZA_ASSERT_AND_ASSUME`)**: in release that is an *assume*, i.e.
   undefined behaviour on a zero vector, where GLM returns NaN silently and the VR code relies on that in places (and
   on `isnan` checks after). The migration needs a non-assuming `normalizedOrNaN()` (GLM semantics) behind the free
   `normalize`; only new code uses the checked one.
4. **Aggregate semantics**: `Vec3` has no constructors (aggregate with `{}` defaults), so `Vec3f(0.f)`, implicit
   conversions and narrowing differ from GLM; the codemod must rewrite broadcasts. Layout is the same 3 floats, standard
   layout, so memcpy/`reinterpret_cast` of `float[3]` users (QC vm, mock backend) are unaffected.
5. **Two vector types cannot coexist for long**: game code, `game_fields.h`/`game_globals.h` and VR share the type
   (`G->origin` etc.), so the vec3 type flips for both at once; the matrices and quaternions must exist before it flips
   because 596 VR files mix them with vec3. No clean phase "vec3 first, mat/quat later" without a conversion layer.
6. **Quat and matrix conventions**: GLM's `quat(w,x,y,z)` ctor vs `x,y,z,w` storage, column-major `m[col]`, `mat3(quat)`
   handedness. A mistake shows as a mirrored or flipped pose, not a crash; the glm_check hashes and the rig/pose tests
   (`vr_adrigs_test`, hands, armour fit) catch it.
7. The vendored Zancle is behind SFML's: resync first (the zancle job, `Quake/vr/external/zancle`).
8. Opportunity cost: 3 weeks of worker time for ~1% of build CPU, and the deleted code is ours only in the sense of a
   fork (804 files of GLM disappear from the repo, a real if small maintenance plus).

## 6. Migration plan (if he wants it)

0. Resync the vendored Zancle (SFML's `Geometry/Vec2.hpp`, `Vec3.hpp`) and commit.
1. Zancle (SFML repo), with tests: Vec3 completeness, Vec4, the free functions, constants (GLM-literal), `Vec3d`.
   Build `glm_check` against it for the vector/scalar functions: 100% match before going on.
2. Zancle: Mat3/Mat4/dmat3, matrix transforms, Quat; extend `glm_check` for those, 96/96 plus new rows.
3. Prototype on the leaf code: `vr_b3glm.hpp`, `Misc/quakevr/glm_check`, one VR `.cpp` using quat+mat3. A/B build time
   with `cba_report.ps1`: only continue if the measured gain is worth it to him.
4. Introduce an alias header (`qvr_math.hpp`: `using vec3 = ...`) and switch the whole tree in one change: generated
   game code first (the generator and `game_rt.h` emit the alias; 1,180 files, vec3 only; check with
   `game_idiom_hash` 5 scenes), then the VR directories per area (engine, hands/held, ragdoll/AD, menu/tools), the
   whole thing compile-error driven. Tests per area: the targeted suites `tests_for.py` lists; Android `build_native.sh`
   with `QVR_OPENXR_ANDROID_DIR=F:/QuakeVRDev/openxr/aar`.
5. Remove `Quake/vr/external/glm`, the PCH GLM includes, `README.QVR.md`, glm_check's upstream mode.

## Recommendation

Don't start the migration for build speed: measured bound ~5-8 CPU-s of 737. Do it only if he wants GLM gone for its
own sake (one fewer vendored library, "Zancle over std", faster Debug), and then as one dedicated task with steps 0-3
first. A cheaper adjacent step with a real but small benefit: make the game code's vec3 a smaller type (a Zancle
`Vec3f` with only the ops the generator emits) *only* if the VR code accepts conversions at the boundary: not
recommended, it adds a second vector type for a ~3 CPU-s gain.
