# Overnight report — 2026-12-09

Branch `agent/cleanup4`, on `c43ff9e2df` (= `next` at writing), committed as `e06df96d50`; §2's sweep results were
appended in a follow-up once the sweep chain finished. Both commits are tooling and docs only (no engine source),
gated: `iw_diff --check --strict` 0 unmarked hunks, `qvr_checks all` EXIT=0; no compile re-verification was needed
(nothing compiled changed).

## 0. TL;DR

1. **Compile verification: passed** — `next` compiles clean in release, with and without tests (§1).
2. **Retired-cvar sweep — done**: the corrected token-exact sweep (291 retired names) found **no live-code straggler**
   — its 658 hits are module-name collisions, retirement notes, allowlists and migration tooling. The one true find is
   a dead data line, `game_defs.cpp:75849`'s `{51729, "vr_climb"}`, held for their call (§2, §8). `canonical
   --tighten`: 0 lines changed; `cvar_inventory --dead`: nothing dead.
3. **Build speed**: a fresh full-tree baseline is measured (34.9-35.9 s wall, 895 CPU-s); the `_CL_` trace-flag
   mechanism turned out broken under ninja with VS2026's clang-cl — both profiling tools fixed and verified
   end-to-end; the header-hygiene assessment says the easy wins are spent after includes-N + unityall, with the
   remaining levers listed and numbered for their call (§4).
4. **Prep reports**: the Family D two-stage plan (§5.1), the QC-compat inventory — the layer is fully gone (§5.2),
   and the normalmap-cache mode-2 scoping (§5.3).

## 1. Compile verification — passed

`bash <kit>/scratch/ship_relcheck.sh docroll`: **release-check 46 s / 982 compiles**, **release-check-tests 41 s /
982**, both exit 0 (QVR_RELEASE, one game file a compile, warm ccache). This verifies the three rounds that were
gated source-level only — cleanup3 `3df1264585`, cleanup4 `1fcdd5d596`, cleanup4b `c43ff9e2df` — in one pass. The
tree compiles clean; the gates remain source-level, as before.

## 2. Retired-cvar straggler sweep — done: no live stragglers, one dead-data line for their call

The chain: a straggler scan → `qvr_checks.exe canonical --tighten` → `cvar_inventory.py --dead`. All three finished.

**The first sweep's output was garbage and was redone.** `scratch/sweep_retired.py` matched bare substrings (`vr_climb`
inside `vr_climbope_*`), parsed 322 "names" including comment words ("on" from "the pre-pass on"), read binaries as
text (.obj/.dll byte luck) and printed each hit three times: 57,752 hits, 5.9 MB, near-total noise. Its useful output
was legs 2-3 (below).

**The corrected sweep (`scratch/sweep2.py`)** parses only `retiredCvars[]` string literals → **291 names** (plus
`r_scale`, the legacy Ironwail cvar, flagged as a non-`vr_` name but legitimate); walks Quake/Misc/Windows (not docs —
they document retired names by design — not scratch/build); skips binaries by extension, by a NUL in the first 8 KB and
over 20 MB; matches **whole tokens** (a hit is a maximal `[A-Za-z0-9_]` run equal to a retired name — word-boundary
semantics); skips `vr_cvars.cpp` itself (the list). Its first version's 291-alternation regex was pathological (CPython
probes every alternative at every position on the multi-MB files) — killed after ~15 min; rewritten as one token pass
plus a set lookup (seconds). `scratch/sweep2_lines.py` dumps each hit's line text for triage: **658 hits in 248 files**
(`scratch/sweep2_out.txt`, `scratch/sweep2_lines_out.txt`).

**Result: no live-code straggler.** No code reads, registers or branches on any of the 291 retired cvars. The 658 hits
decompose as:

- **~600 of them module-name collisions and by-design references.** The token split means `vr_climb.cpp` matches as
  `vr_climb` + `cpp`, so every comment or `#include` naming a module whose base name matches a retired cvar hits:
  vr_climb, vr_agarms, vr_rig2 / vr_rig2_game, vr_permdecals, vr_autopump, vr_dirparry(.qc), vr_menu_icons(.inc),
  vr_struggle and vr_agarmor_bridge all kept their modules and features while the toggle cvars went always-on. Plus
  the codebase's retirement-note convention ("its switch vr_hull_method retired 2026-10-16", "was cvar_t r_scale =
  ..."), feature-label comments on live knobs ("vr_agarms: ..." on `vr_agarms_second` et al.), the baked-value pattern
  (vr_agarms.cpp's constexprs carry the retired sub-cvars' names as comments), allowlists and baselines keyed by file
  path (canonical_allowlist 2, seat_state_allowlist 38, clang_tidy_baseline 10), retirement/migration tooling
  (upgrade11's checker + fixture generator, flatscale_test's r_scale→render-scale migration, flatkeybind_test's
  old-config "no Unknown command" check, vr_climbrope_touchtest.inc:229's `!Cvar_FindVar("vr_rope_cut")` retirement
  assertion, vr_mgroups.cpp:896's retirement notice, vr_msgtokens.cpp:145's vr_flat_key_drop→vr_flat_key_throw compat
  remap — "existing baked maps keep working"), build artefacts (`Windows/.../gameunity`), vendored box3d's port notes
  and the test registries (test_numbers.txt, seat_local_reviewed.txt).
- **1 dead-data straggler — the only true find (their call, §8):** `Quake/game/game_defs.cpp:75849`,
  `{51729, "vr_climb"},` in `initstrings[]`. The evidence it is a miss from the 2026-12-01 retirement: the only one of
  the 291 names anywhere in the 3 MB file; no code references offset 51729 or the literal "vr_climb" (tree-wide greps:
  this line plus the retiredCvars[] record at vr_cvars.cpp:1742); no qglobals member comment at 517xx in
  game_globals.h; the QC handle field `cvarh_vr_climb` is gone while its neighbours' (`cvarh_vr_climb_ladders` et al.,
  game_defs.cpp:1979-1982) remain — the handles were removed at the retirement, this string line was not. Its
  neighbours initialise live cvars' name strings. Recommendation: drop the line — entries carry explicit offsets (no
  renumbering), the string table is rebuilt in table order at each load (QC_TO_CPP.md §12) and nothing reads the slot.
  Held because it is vmimage infrastructure and the raw-offset space is not documented for removals; one line, gates +
  relcheck on their go.
- **Stale kit scripts (findings — not touched, per "do not remove the tests"):** `Misc/quakevr/climb/
  flush_mantle_test.sh:22` still issues `vr_climb 1` — a harmless no-op now (the retired record answers; climbing
  always-on is the old `1`), the test stays valid. `Misc/quakevr/mp/pmtrace_all.sh:4` (with `pmtrace_sp.sh`,
  `pmtrace_cmp.py`) A/Bs `vr_pmove_own` 0-vs-1 — retired, so the comparison is vacuous now (both runs behave alike);
  the family is obsolete history — this is the audit's pmtrace-trio item (:88-91), park or keep is theirs.
- **Stale comments (optional, their call):** comments describing retired gating as if live: "vr_menu_icons 0 draws them
  as plain rows" (vr_menu_instances.inc:1037, vr_menu_internal.hpp:216, vr_menu_runsetup.inc:30), "with
  vr_menu_vr_style on / 0 without" (vr_menuui.hpp:105,124), vr_menu_flat_shortcuts (vr_menuui.cpp:5497,5967),
  vr_menu_fold (vr_menu_internal.hpp:202); two strings carry retired names as labels (vr_posestudio.cpp:1411
  "(vr_agarms_limits)", vr_rig2_game.cpp:1233 "(vr_rig2 1)"). Distinct from the label convention ("Menu Look ...
  (vr_menu_big_hl)") which reads fine.

**Leg 2 — `canonical --tighten`:** "0 allowlist line(s) lowered or dropped"; `Misc/quakevr/canonical_allowlist.txt`
**unchanged** in `git status` — the allowlist already covers exactly what remains.

**Leg 3 — `cvar_inventory --dead`:** printed nothing, exit 0 — no dead cvars reported, consistent with the audit's five
dead artefacts having been removed in the cleanup rounds.

**`Misc/quakevr/menu_paths.txt` confirmed clean**: word-boundary greps for the suspicious names (vr_menu_big_hl /
vr_menu_fold / vr_menu_recolor) find zero — the first sweep's hits there were substring noise; the real matches are the
retiredCvars[] entries at vr_cvars.cpp:1745-1752.

## 3. PERF_DECISIONS marks — resolved, no edit needed

The precedent for a "Kept for an A/B" mark: `vr_gl_world_dlmap_coalesce` (vr_cvars.inc:2536) keeps its note as a
**cvar comment only** — exactly the form cleanup4b used for the stereo-passes and foveation-bits-log comments. No
code-side marks are required anywhere; the tree is consistent with the precedent.

## 4. Build speed

### 4.1 The fresh baseline (first full-tree ClangBuildAnalyzer data after unity and the source switch)

Method: preset `release`, clean full rebuild, `-ftime-trace` granularity 500, PCH on, no ccache, `QVR_STABLE_DATE=1`,
machine shared with the sweep task (walls slightly optimistic). Two independent runs agree: a scratch script 34.9 s
(`scratch/inc_prof/reports/2026-12-09_032327_overnight02/report.md`) and the fixed `cba_report.ps1` 35.9 s
(`build/cba/2026-12-09_032658/report.md`).

| | this run |
|---|---|
| wall | 34.9-35.9 s |
| compile CPU | 895 s |
| frontend (parsing) | 218 s |
| backend (codegen) | 664 s |
| translation units | 649 |

By part (CPU-s): engine-c 468.4 (202 TU), game 313.1 (110), engine-vr 72.3 (86 — the unity groups), opus 13.2 (137),
doom 9.4 (83), mimalloc 5.2 (1), recast 5.1 (17), rnnoise 3.6 (10), zancle 2.7 (1), stb_vorbis 1.1, dlss 0.7.

Findings:

- **The backend is now 3x the frontend** (664 vs 218 s): what remains is `/O2 /Ob3` codegen, not parsing. Header
  hygiene attacks the FE pool; the BE moves only with optimisation-level / unity / LTO decisions.
- **Libraries total ~41 CPU-s** — off the critical path, confirming the opus-split deprioritisation (BUILD_SPEED
  :731). Library unity is not worth it.
- Historical context: ~350 s wall under load (2026-11-22, MSBuild) → 41.0 s plain clean (unityall, 2026-12-02) →
  34.9 s today with tracing on.
- Top FE files are unity groups plus generated/vendored monsters: the beastarmour group 2429 ms, vr_menu.cpp 2287,
  zancle unity 1870, rnnoise_data 1790, game_defs.cpp 1472. Top BE: the flatkick_restagger group 8240 ms, climbrope
  7750, vr_menu.cpp 6451, motion_review 6438, avatar 5764. Longest single functions: `climbrope::serverFrame` 1480 ms,
  `flatplay::poseHands` 724, the menu's `pageDebugTests` 711, `worldui::frame` 704, `VR_SetupViewEntities` 685,
  `mi_stats_get_json_from` 644. Templates are all sub-second (the GLM fork holds).

Top headers (total s / includers / avg ms):

| header | s | xN | avg ms |
|---|---|---|---|
| ucrt/stdio.h | 10.2 | 384 | 26 |
| um/windows.h | 10.2 | 34 | 299 |
| Quake/q_windows.h | 7.7 | 22 | 351 |
| Quake/game/game_rt.h | 6.4 | 111 | 57 |
| ucrt/stdlib.h | 5.9 | 354 | 16 |
| Quake/q_stdinc.h | 4.4 | 70 | 63 |
| ucrt/string.h | 4.3 | 403 | 10 |
| Quake/vr/vr_menu_internal.hpp | 3.7 | 8 | 459 |
| include/intrin.h | 3.7 | 12 | 306 |
| glm/vec3.hpp | 3.2 | 119 | 26 |

The 2026-11-22 top-20 table is superseded: windows.h sits behind `vr_platform.h` (34 direct includers left, all "genuine
Win32"); the tunables and cvars area splits landed (tunables: 59 area headers, 264 users, 2 umbrella includers —
includes14's "next (1)" merged after that doc's note); the C-library headers now top the count with genuine callers
(§4.3).

### 4.2 The `_CL_` mechanism is broken under ninja — both tools fixed

Found (reproduced twice, from PowerShell and from bash): `cba_report.ps1` and `profile_build.sh` set
`_CL_="/clang:-ftime-trace /clang:-ftime-trace-granularity=500"`; in a ninja-driven build, clang-cl reads `_CL_` and
**takes its tokens for input files** (`clang-cl: error: no such file or directory: '/clang:-ftime-trace'; did you mean
'/clang:-ftime-trace'?` — the suggestion looks identical, i.e. the token never matches the option table in that
context). A direct clang-cl call with the same environment variable applies them fine (trace JSONs appear, from both
bash and PowerShell). Inline `/clang:` flags on the command line work everywhere (`/clang:-O1` proves it). The root
cause inside clang-cl's env parsing is unknown — worth a look if `_CL_` matters elsewhere; the empirical map above is
what the fixes rest on.

Fixes (committed): both scripts now pass the trace flags **inline** through `-DCMAKE_CXX_FLAGS` / `-DCMAKE_C_FLAGS`
(the defines repeated are CMake's MSVC-like defaults — the cache's values). `cba_report.ps1` additionally had its PS
5.1 stderr trap fixed: `$ErrorActionPreference = "Stop"` with `*>` redirection wrapped cmake's deprecation warning as
a fatal ErrorRecord and killed the script mid-configure (the original failure); every call's exit code is checked, so
`Continue` keeps the failure behaviour. **Verified**: the fixed script ran end-to-end, exit 0, wall 35.9 s, report
written (§4.1). `profile_build.sh` carries the same flags as the proven scratch run; its typeperf load line still
prints `?%` on this machine (a separate small issue, left untouched).

### 4.3 Header-hygiene assessment — the easy wins are spent

- **stdio/stdlib/string (x384/x354/x403)**: the direct includers left are vendored externals (doomgeneric, opus,
  rnnoise, box3d, stb, imgui), the deliberate hub (`q_stdinc.h`, 70 users), single-file `*_internal.hpp` headers, and
  genuine callers (printf/fopen/qsort...). `q_filefwd.h` is already applied in 9 places. No behaviour-neutral trim
  with meaningful ROI is left.
- **windows family (x34 + x22, ~18 s FE)**: includes10 moved the bulk behind `vr_platform.h`; the remainder are the
  42 "genuine Win32" files whose calls would need moving behind sys wrappers — code movement, not obj-provable,
  explicitly left for their decision (BUILD_SPEED :1048). NOGDI/NOUSER for those files: ~20 ms each, ~1 s CPU total
  (:1015).
- **game_rt.h (x111)**: the game's runtime hub; narrowing it is a large project, and game unity already parses it
  once per group.
- **vr_menu_internal.hpp (x8, 459 ms avg) / vr_menu.cpp**: the tree's longest TU (fe 2287 + be 6451 ms), the menu
  the backend long pole; splitting it is surgery, not hygiene.
- **tunables**: done — see §4.1.

### 4.4 Remaining levers, with numbers (not applied — for their call)

1. **gline-tables-only for the engine and libraries** — the game code already has it (gamedebug, 2026-11-30); the
   engine/library compiles still show `-Z7`. Faster compiles, smaller objects; costs full debug info for engine
   stepping on the PC. Not behaviour, but debuggability.
2. **windows.h wrappers** — the largest single FE item left (~17 s of the 218 s pool, plus per-edit cost); code
   movement.
3. **NOGDI/NOUSER for the 42 Win32 files** — ~1 s CPU, small.
4. **vr_menu split** — fe 2.3 s + be 6.5 s in one TU; the largest single-file item, surgery.
5. **Process-start overhead** (~1 s/process, system-level, endpoint-protection suspects, BUILD_SPEED :177-180) —
   now amortised across 649 TUs at ~25x parallelism, but still the biggest lever on a cold build; a system setting,
   untouched here.
6. **Library unity** — rejected by the numbers (~41 CPU-s, off the critical path).
7. **ccache** — already on in the kit path (ship_relcheck 46 s warm; shared across trees via `UNITY_BUILD_RELOCATABLE`,
   unityall :2016).

## 5. Prep reports (read-only research)

### 5.1 Family D — the armed-humanoid "(before)" knobs: a two-stage plan

The eight knobs (CVAR audit §3.4) span 36 files across engine and game code, carry `cvarh_*` handles (game_globals.h /
game_defs.cpp / vr_cvars_gen.cpp / gview), and `vr_armedgrunt_lod_test.cpp` reads one. The audit's wait was the rig
(adrigs2) settling plus "a focused follow-up pass with builds between steps" — the builds-between-steps concern is now
answered by `ship_relcheck` (46 s per verification).

| knob | default | the "0 (before)" side |
|---|---|---|
| `vr_agrunt_think_lod` | 1 | every frame (the A/B) |
| `vr_think_spread` | 12 | every due think in its frame |
| `vr_agposesend` | 1 | QuakeC's ~50 Write calls |
| `vr_agarms_jobs` | 1 | each solved in place on the main thread |
| `vr_agarms_jobs_order` | 1 | in the order queued |
| `vr_agarms_elbow_rate` | 720 | anywhere at once |
| `vr_agrunt_upper` | 1 | the frames' own chest/shoulder motion |
| `vr_agarms_fast` | 1 | the steps (bisection slide vs steps) |

The two experiments stay, per instruction: `vr_agarms_warm`, `vr_agarms_retarget` (both default 0, "off until
chosen" / adrigs2).

**Stage 1 — collapse the "before" sides, keep the cvars registered.** Batched by subsystem; each batch: edit →
`clang_checks.py format --fix` → gates → ship_relcheck:

- 1a the engine think pair (`vr_agrunt_think_lod`, `vr_think_spread`): the "0" branches out, readers stay; setting
  them clamps to the default behaviour.
- 1b the jobs trio (`vr_agarms_jobs`, `vr_agarms_jobs_order`, `vr_agarms_elbow_rate`): one subsystem (the ArmedRig
  solve) — collapse together.
- 1c pose/upper/fast (`vr_agposesend`, `vr_agrunt_upper`, `vr_agarms_fast`).
- 1d the game plumbing: the `cvarh_*` handles stay valid (no-ops); `vr_armedgrunt_lod_test.cpp`'s "0"-path
  assertions get trimmed (reduced, not deleted).

**Stage 2 — full retirement** (the proven pattern, now x7): QVR_CVAR lines out → dated `retiredCvars[]` entries →
menu rows → cvar area headers regenerated → handles removed (game_defs.cpp is the generated explicit-id table that
feeds the prog build — handle removal to be resolved at execution; cleanup4b showed a gap cannot be verified at
source level) → format → gates → relcheck. Configs setting any of the eight drop via retiredCvars (logged), as the
Family A keeps did.

**Preconditions**: their go-ahead and the rig settled. **Risk**: 36 files; the gates alone do not compile — the
per-batch relcheck is what makes this safe now.

### 5.2 QC-compat-layer inventory — fully gone, nothing to cut

- `vr_qcexec`: a retired cvar — only its record remains (`retiredCvars[]`, vr_cvars.cpp:1756, "qcprofile
  (3269ce885): QuakeC statement counts"), plus the `RETIRED` set in `Misc/quakevr/upgrade11/check.py:63-65` that
  carries 1.1→current config migration ("their lines dropped quietly"). Zero engine references.
- `Misc/quakevr/review/review_regressions.qc`: an isolated regression fixture — "not part of the production
  progs.src" (its line 1); `prepare_review_regressions.py` installs test-only wall-torch hooks 99/98/97;
  `ReviewProbe` exercises the zombie melee chain (`VR_Melee_Positional`, `VR_Zombie_SawHurt`, the downed-zombie gib,
  the body-contact multiplier). A test asset — kept, per "do not remove the tests".
- Verdict: no compat code remains; the inventory is complete.

### 5.3 Normalmap-cache mode 2 — scoping

Semantics (vr_cvars.inc:2855, default 1): `0` made every time; `1` the skin-made normal maps kept on disk
(cache/normalmaps; "the same texels, 0.2 s less in the first load"); `2` made **and compared with the file**
(vr_diskcache.cpp) — a validation/debug mode.

Entanglement (audit :86-87): the same/differed counters serve the hull/mdl cache paths too, there is a second compare
path, and `vr_skinrelief.cpp` consumes the cache. Files: vr_normalmaps.cpp, vr_diskcache.{cpp,hpp}, vr_skinrelief.cpp,
vr_api_runtime.h, cvars/vr_cvars_misc_n.hpp (generated).

Options:

- **(a) stay as they are** — the audit's verdict: the 0/1 knob stays; mode 2 costs nothing at the default and is the
  only tool that verifies cache fidelity.
- **(b) retire mode 2 only**: clamp the mode parse 2→1 and drop the compare branch; the shared counters stay for
  hull/mdl. ~1-2 files, gates + relcheck, no behaviour change for 0/1 users — worth it only if the debug value is not
  wanted.
- **(c) full separation** (the normalmap cache out of diskcache): large, no measured gain.

Recommendation: (a) now; (b) is cheap if mode 2 ever becomes dead weight.

## 6. Changes this round

| file | change |
|---|---|
| `Misc/quakevr/cba_report.ps1` | the EAP stderr trap fixed; `_CL_` → inline trace flags. Verified end-to-end (exit 0, 35.9 s). |
| `Misc/quakevr/includes/profile_build.sh` | `_CL_` → inline trace flags (the same mechanism as the proven run). |
| `docs/vr-port/BUILD_SPEED.md` | a new dated section: the baseline, the `_CL_` finding, the tunables status. |
| `docs/vr-port/OVERNIGHT_REPORT_2026-12-09.md` | this report. |

Gates after the edits: `iw_diff --check --strict` 0 unmarked hunks; `qvr_checks all` EXIT=0. No engine source
changed → no compile re-verification needed.

## 7. Files to delete (moved or parked, not deleted, per the rules)

- `scratch/old_triv/` — triv_cba.{obj,json}, triv_ps.{obj,json}, a-triv_cba.json (the clang-cl test artefacts, moved
  out of the repo root).
- `scratch/triv_cba.c`, `scratch/envtest.{c,obj,json}` — test inputs/outputs.
- `scratch/cba_prof2.sh` — the scratch script that proved the inline-flag mechanism (superseded by the
  profile_build.sh fix; kept as the evidence).
- `build/cba/2026-12-09_031504/`, `scratch/inc_prof/overnight01*` — the failed runs' logs (kept as the `_CL_`
  evidence).
- `build/prof/`, `build/cba/obj-release/` — build folders (gitignored, reused by later runs).
- `scratch/sweep_retired.py`, `scratch/sweep2.py`, `scratch/sweep2_lines.py`, `scratch/sweep2_out.txt`,
  `scratch/sweep2_lines_out.txt`, `scratch/sweep_real_hits.txt` — the sweep tooling and its raw output (kept as the
  §2 evidence; gitignored — copy into the kit if a re-run is wanted).

## 8. Pending / for their call

- Their call, from the sweep (§2): dropping `game_defs.cpp:75849`'s dead `{51729, "vr_climb"}` line (one line, gates +
  relcheck on go); the stale kit-script lines (`climb/flush_mantle_test.sh:22`'s `vr_climb 1` no-op — trim or leave;
  the `mp/pmtrace*` family is the pmtrace-trio item below); the stale-comment cluster (the `vr_menu_icons 0` /
  `vr_menu_vr_style` / `vr_menu_flat_shortcuts` / `vr_menu_fold` comments and the two label strings).
- Their call: the windows.h wrappers (§4.4.2), gline-tables for the engine (§4.4.1), NOGDI/NOUSER (§4.4.3), the
  vr_menu split (§4.4.4), Family D's go and timing (§5.1), the pmtrace trio (audit :88-91), normalmap mode 2 (§5.3).
- Should a future sweep run write `Misc/quakevr/canonical_allowlist.txt`, it joins the next commit (`--tighten`
  changed nothing; unchanged).