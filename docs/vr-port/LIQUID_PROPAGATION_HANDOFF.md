# Liquid Propagation + Destruction — Agent Handoff

## 0. Project & Repo Quick-Start

- **Project:** **Quake VR: UNLEASHED** — a C/C++23 engine fork of Ironwail targeting VR (up to 120 Hz, Windows + standalone Quest), flatscreen, local splitscreen, online multiplayer, and dedicated server.
- **Repo & Branch:** `c:\OHWorkspace\quakevr-iw`, working branch `next`.
- **Shell:** Windows PowerShell 5.1 (do not use `&&` or `||`; chain commands with `;` and check `$LASTEXITCODE`).
- **Build & Format:**
  - Format modified C/C++ files: `.\qvr.ps1 format -Fix <file1> <file2> ...`
  - Build release (`clang-cl`, `/W3 /WX`, 0 warnings required): `.\qvr.ps1 build` (close `ironwail.exe` before linking or `lld-link` fails with `permission denied`).
  - Run flatscreen for quick testing: `.\qvr.ps1 run release -Flat -- +vr_scenario liquid_propagation`
- **Architecture & Style Rules:**
  - Every C++ source in `Quake/vr/` is classified in `Quake/vr/modules.txt` as **client**, **server**, or **shared** (`QVR_CLIENT_TU`, `QVR_SERVER_TU`, `QVR_SHARED_TU`). Do not leak client state into server/shared modules or vice versa.
  - Features must work consistently across **VR, flatscreen, splitscreen, and online multiplayer** (route Toolgun/player actions through `vr_toolact` / server-authoritative paths; avoid raw mutable globals for per-seat state).
  - Prefer **Zancle** (`Zancle/...`, `za::*`) over C++ stdlib containers/math, avoid per-frame heap allocations in hot paths, and keep code simple and data-oriented.
  - Reference docs if needed: `docs/vr-port/ARCHITECTURE.md`, `docs/vr-port/CODE_STYLE.md`, `docs/vr-port/SPLITSCREEN.md`.

---

## 1. Objective & Design Philosophy

Implement intuitive **Terraria / Minecraft-style liquid propagation** integrated with Quake VR: UNLEASHED's world destruction (`vr_geomod 1`) and Toolgun, **without** complex pressure simulation or full CFD.

Core principles:
- **Gravity-first finite-volume redistribution:** Finite BSP pools (and Toolgun-poured volumes) conserve volume, fall straight down through breaches to the lowest reachable basin, fill layer-by-layer upward, equalize across connected rooms, and spill over sills/dams only when a basin actually overtops.
- **Huge bodies (oceans/rivers > `maxPoolCells`):** Fall back cleanly to infinite-source gravity-constrained flooding.
- **Full gameplay parity:** Dynamic flooded/drained volumes must update player swimming, client prediction, Box3D buoyancy/prop waking, bullet/projectile splashes, `vr_water` wave mesh + shoreline foam, and the 3D caustics/refraction `volumeTex`.
- **Multiplayer / splitscreen / dedicated-server safe:** Follow the separated client/server/shared module architecture (`vr_geomod_water.cpp` shared, `vr_geomod_water_server.cpp` server, `vr_geomod_water_client.cpp` client; Toolgun actions routed through `vr_toolact`).

---

## 2. Test Map & Verification Setup

- **Generator:** [make_vrliquidtest_map.py](file:///c:/OHWorkspace/quakevr-iw/Misc/quakevr/make_vrliquidtest_map.py)
- **Compiled map:** `quakevr/maps/vrliquidtest.{map,bsp,lit}` (compiled with `C:/OHWorkspace/ericw-tools-2.0.0-alpha11-win64`, 0 leaks, 0 warnings)
- **Scenario:** `quakevr/scenarios/liquid_propagation.txt` — launch in-game with `vr_scenario liquid_propagation`
- **8 test bays:**
  1. **Bay 1 — Shared Wall:** Pre-filled water room (`z=0..96`) + dry room separated by breakable wall. Tests equalization, downward drain animation vs upward rise animation, caustics adaptation, and shoreline foam.
  2. **Bay 2 — Closed Tunnel:** Two rooms connected by a plugged conduit. Tests multi-step breach propagation.
  3. **Bay 3 — Floating Pool:** Elevated pool (`z=128..192`) above an enclosed room with a `z=0..64` south sill. Tests vertical drop without mid-air horizontal escape over the sill, and drained pool returning `CONTENTS_EMPTY`.
  4. **Bay 4 — Stepped Terraces:** Upper pool (`z=128..208`) behind Dam 1 → middle terrace (`z=64..160`) behind Dam 2 → lower floor (`z=0`). Tests sequential dam breaches and containment behind Dam 2.
  5. **Bay 5 — Split Fork:** Deep basin (`z=-64..0`) + split channels.
  6. **Bay 6 — Multi-Height Wall:** Breaching at multiple heights (only the highest/connected equilibrium level should apply, no stacked double surfaces).
  7. **Bay 7 — U-Tube / Sump Conduit:** Submerged U-bend (`z=-64`) with 2 floor plugs.
  8. **Bay 8 — Floor Drain + Obstacles:** Shallow pool (`z=0..48`) over subterranean chamber (`z=-144..-16`) with 32×32 pillar, half-height divider wall, and 16u sealed pocket.

---

## 3. What Is Implemented & Committed

Key commits on `next` (in chronological order):

| Commit | Summary |
|---|---|
| `cf5ebf8527` | Step 1: `vrliquidtest` map + scenario, gravity-constrained FIFO air-room flooding, 2D greedy rectangle meshing, `VR_LiquidContents` / `crossing()` fixes, `box3d::wakeIn()` for sleeping props. |
| `a4b593a661` | Step 2: Promote-on-breach finite-volume draining (`maxPoolCells = 32768`), gravity-first water-fill, downward drain animations, `VR_GeomodPointContents` & `vr_trace.cpp` drained-pool fixes, dynamic caustics `volumeTex` rebuilds, `SrcFace::suppressed` lightmap template preservation, vertical-dig lowering, liquid reactions (Water/Slime + Lava → Obsidian + Steam; Water + Slime → Slime; same-liquid merge), Toolgun `Tool::Liquid` (`toolact::Op::LiquidPour`), and optimization pass (`promoLo/promoHi` AABB fast path, `passCache`, hoisted loop buffers, single-pass 2D mesher, `ZA_MEMSET` leaf fill). |
| `ef7322283b` | Fixed obsidian infinite-loop (`gatherPieces()` & `passable()` now include standalone solid runtime brushes) + fixed Brush tool `no {` bug (`brushAction()` now strips `//` comments before flattening newlines). |
| `175a8d99ee` | Fixed `Tool::Liquid` aiming against runtime `func_qvr_brush` containers (`min(worldDistance, targetDistance) - 8`) + single-click pour + 6-neighbor corner fallback. |
| `b8d33c8292` | Added procedural fallback liquid textures (`*qvr_water`, `*qvr_slime`, `*qvr_lava`) for maps without BSP liquids + `blockedBetween()` midpoint check so 8u half-grid Brush-tool walls never leak. |
| `1194030a7c` | Upgraded fallback liquid textures to 64×64 multi-octave patterns with `TEXPREF_MIPMAP | TEXPREF_BINDLESS` (missing `TEXPREF_BINDLESS` made them transparent). |
| `ca3baa4245` | Made generated obsidian brushes destructible (`b.group = geomod::worldGroup`, while map-boundary `geomod::bedrockGroup` remains indestructible). |
| `1b47c9982e` / `19280c3512` | Architecture cleanup (merged from `codex/menu-preview`): view-context flood lighting, shared steam replication, caustics cache generation tracking, and excluding suppressed lighting templates from water mesh visibility lookup. |
| `f7c45d0680` | Fixed Bay 8 hole blocking player fall: `clipLeafClips()` and `boxInTree()` in `vr_hull_query.cpp` now ignore uncarved `hull 1` clip-brush hits whose world-space contact point lies inside a geomod carve box. |

---

## 4. Architecture Overview (Key Files)

- **[vr_geomod_water.hpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_geomod_water.hpp) / [vr_geomod_water_internal.hpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_geomod_water_internal.hpp):** Public API (`contents`, `suppressedPoint`, `bounds`, `inject`, `clearInjections`, `meshFaces`, `meshGeneration`) and shared `Scene` (`sources`, `rises`, `surfaces`, `spills`, `pendingObsidian`).
- **[vr_geomod_water.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_geomod_water.cpp):**
  - 8×8×8 unit voxel grid (`cell = 8.0`), async job-pool solver (`listsOf` → `solve` → `apply`).
  - `gatherPieces()` collects all solid non-ghost runtime brushes (carved world pieces, Toolgun brushes, and obsidian crusts).
  - `solve()` runs:
    1. Carved-box crater flood (original `geomodwater` behavior) + collects `allAirSeeds`.
    2. Finite-pool promotion (`<= maxPoolCells`, triggered by air breaches OR carved floor/wall cells) into `j.promotedPool` (with `promoLo..promoHi` AABB).
    3. Unified `Basin` list combining promoted BSP pools + Toolgun `j.injections`.
    4. Gravity-first `fillBasin()` with `blockedBetween()` midpoint wall check and shared `basePassCache`.
    5. Up to 4 interaction passes: same-liquid merge, `Water + Slime -> Slime`, and `(Water|Slime) + Lava -> 3D greedy-merged ObsidianBox`es (both basin-vs-basin and basin-vs-unpromoted BSP liquid).
    6. Fallback Step 1 infinite-source FIFO flood for non-finite pools (`> maxPoolCells`).
    7. `makeSurfaces()`: exact polygon slicing for carved cells + single-pass 2D greedy rectangle meshing for air/promoted cells.
  - `apply()` matches unchanged cells by `(contents, level)` against `oldSources` to prevent spurious splash replays, creates upward `riseOf` or downward `drainRiseOf` animations, and queues `pendingObsidian`.
- **[vr_geomod_water_server.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_geomod_water_server.cpp):** Calls `updateFloods()`, wakes Box3D props in newly flooded bounds, spawns destructible obsidian brushes (`geomod::worldGroup` + `geomod::bedrockTexture()`) with steam + flow sound, and drives breach/spill audio & splashes.
- **[vr_geomod_water_client.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_geomod_water_client.cpp):** Builds transient `FloodModel` brush models during the 0.8s rise/drain animation (sampling room light via `R_LightPointColor`), provides 64×64 bindless procedural fallback textures (`*qvr_water`, `*qvr_slime`, `*qvr_lava`), and hands off to `vr_water` once `riseDone()`.
- **[vr_water.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_water.cpp):** Marks suppressed BSP liquid faces `SrcFace::suppressed = true` (kept as lightmap templates for `gatherFloods()`, excluded from rendering/rims/visibility) and rebuilds the 3D `volumeTex` (caustics, refraction, shoreline foam) whenever `geomodwater::meshGeneration()` changes.
- **[vr_liquid_contents.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_liquid_contents.cpp), [vr_geomod.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_geomod.cpp), [vr_trace.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_trace.cpp):** Route liquid point-contents queries through `geomodwater::contents()` so drained promoted pools return `CONTENTS_EMPTY` everywhere.
- **[vr_hull_query.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_hull_query.cpp):** `carvedBoxesContain()` filters uncarved `hull 1` clip-brush hits inside geomod carve boxes.
- **Toolgun Liquid mode:** [vr_toolact.hpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_toolact.hpp), [vr_toolact.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_toolact.cpp), [vr_toolgun.hpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_toolgun.hpp), [vr_toolgun_local.hpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_toolgun_local.hpp), [vr_toolgun.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_toolgun.cpp), [vr_toolgun_view.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_toolgun_view.cpp), [vr_toolgun_commands.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_toolgun_commands.cpp), [vr_toolgun_panel.cpp](file:///c:/OHWorkspace/quakevr-iw/Quake/vr/vr_toolgun_panel.cpp).

---

## 5. Known Limitations & Recommended Next Steps

1. **Multiplayer & Savegame persistence for Toolgun `injections`:**
   - Currently `state.injections` lives in `geomodwater`'s `ReplicatedMap<State>` on the server, and `solve()` runs on the server; however, **remote clients** and **save/load (`quick.sav`)** do not yet serialize/replicate `state.injections` (unlike `geomod` carve boxes and `brushes::` which are replicated and saved).
   - **Next:** Add `// qvrliq <x> <y> <z> <contents> <volume>` save/load lines (alongside `// qvrgeo`) and replicate `injections` to remote clients in `vr_geomod_net.cpp` (or a tiny reliable message) so Toolgun-poured pools survive save/load and match 1:1 on remote clients.
2. **Falling water visuals (waterfalls / spill columns):**
   - Currently water teleports down a vertical drop and animates rising in the lower basin (with splash particles at the breach/lip). Adding simple vertical waterfall ribbons/particles along `dropToFloor()` columns when a breach drops `> 24` units would make Bay 3 (Floating Pool), Bay 4 (Stepped Terraces), and Bay 8 (Floor Drain) look much more dramatic.
3. **Obsidian reaction polish & edge cases:**
   - Verify repeated blasting of obsidian walls between Water and Lava (each blast should re-seal at the new frontier with a fresh steam burst and consume a bit of liquid volume rather than infinitely growing obsidian).
   - Currently `obsidianCells` does not permanently decrement the `Injection::volume` of Toolgun-poured water/lava (only skips committing those cells in `j.cells`). Subtracting solidified cell count from the reacting `Injection` (or tracking `consumedVolume`) prevents infinite obsidian farming from a single poured puddle.
   - Check if `Tool::Liquid` pouring Water/Slime onto an *unpromoted* BSP Lava pool should also promote the BSP Lava pool if lava gets converted to obsidian (right now only the poured water cell at the contact solidifies, which is great for making an obsidian bridge across stock lava!).
4. **Bay 7 (U-Tube / Sump Conduit) & communicating vessels:**
   - Currently the solver is strictly **gravity-first** (no upward hydrostatic pressure through submerged U-bends: water fills the sump up to the bottom of the ceiling `z = -16` and stops there unless seeded from above). Decide with the user whether Bay 7 should stay gravity-only (Terraria-style without pressure) or support simple connected-component equalization up to the source surface height.
5. **Fallback textures in `vr_water` wave mesh:**
   - On maps with **no** matching BSP liquid texture (e.g. `vrragtriggers`), `vr_geomod_water_client.cpp` renders using the 64×64 procedural fallback `FloodModel`, while `vr_water.cpp`'s `gatherFloods()` skips faces whose texture isn't in `world->textures` (`noTex++`). Allowing `vr_water` to adopt `fallbackLiquidTexture` (or registering fallback textures into the wave mesh) would give poured liquids full waves, refraction, and shoreline foam even on completely dry maps.
6. **Automated regression tests (`vr_geomodwater_test.cpp`):**
   - Add automated assertions for:
     - Bay 1 equalization + drained underwater check (`contents()` returns `CONTENTS_EMPTY` above equalized level).
     - Bay 3 floating pool containment behind the `z = 64` sill.
     - Bay 8 player box trace (`size 32`) passing through carved floor hole.
     - Thin 8u half-grid runtime brush containment (`blockedBetween()`).
     - Water + Lava → destructible obsidian (`geomod::worldGroup`) without infinite-loop brush spawning.
7. **Performance profiling on large stock/AD maps:**
   - Profile `solve()` and `buildVolume()` (`vr_geomod_water cost on`) on large maps with huge water bodies (e.g. `ad_tears`, `e1m1`, `e4m2`) to ensure `maxPoolCells` cutoff and `volumeTex` rebuilds stay hitch-free at 120 Hz VR.

---

## 6. Pitfalls & Gotchas Learned

- **Build & format commands (Windows PowerShell 5.1 — no `&&` or `||`, use `;`):**
  - Format: `.\qvr.ps1 format -Fix <files>`
  - Build: `.\qvr.ps1 build` (`/W3 /WX` — 0 warnings required; close `ironwail.exe` before linking or `lld-link` fails with `permission denied`).
- **Bindless textures:** Any procedural `texture_t` loaded via `TexMgr_LoadImage` for Ironwail's world/brush shaders **must** pass `TEXPREF_BINDLESS`, otherwise it renders completely transparent.
- **Destructible vs indestructible runtime brushes:** `vr_blastcarve` only carves brushes with `geomod::isWorldPiece(b.group)` and skips `geomod::bedrockGroup`. Set `b.group = geomod::worldGroup` for destructible generated geometry (like obsidian).
- **Thin walls on half-grid coordinates:** An 8-unit brush placed at `100..108` has cell centers `100.0` and `108.0` lying directly on its outer faces (`inPiece()` treats a single face as open). Always keep the `blockedBetween(a, b)` midpoint test in `fillBasin()`.
- **Do not drop suppressed BSP water faces before `gatherFloods()`:** Keep them in `b.faces` with `SrcFace::suppressed = true` so dynamic floods inherit their own pool's lightmap template instead of borrowing another room's or failing with `noTmpl`.
- **Negative coordinates on CLI:** Passing negative numbers like `-446` directly on the `ironwail.exe` command line gets parsed as a CLI flag; put test commands in a temporary `.cfg` and run `+exec`.
