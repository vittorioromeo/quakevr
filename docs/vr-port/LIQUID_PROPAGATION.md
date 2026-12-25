# Liquid propagation

How water, slime and lava move through a carved world, for whoever changes it (current guide). Finite pools drain, fall
and level out in the way of Terraria or Minecraft, with no pressure and no fluid simulation. The later work is told in
[ROUND28.md](archive/ROUND28.md): "fluidprop" (a pool's water moves), "fluidreact" (obsidian plugs), "fluidflow" (the visible
stream).

## 1. Principles

- **Gravity first, volume kept:** a finite pool (or a Toolgun pour) falls straight down through breaches to the lowest
  basin it can reach, fills it layer by layer, levels out across connected rooms, and spills over a sill only when a basin
  overtops.
- **Huge bodies** (more than `maxPoolCells`, 32768 cells) are endless: they flood under gravity without draining.
- **Everything agrees with the flood:** swimming, client prediction, Box3D buoyancy and waking, splashes, the `vr_water`
  waves and shoreline foam, the caustics and refraction volume.
- **Stateless:** the result is worked out from the carved world, so any order of carves, a save and a remote client all
  give the same water. Toolgun pours are the exception: they are saved (`// qvrliq x y z contents volume`) and sent by the
  host.

## 2. The test map

`Misc/quakevr/make_vrliquidtest_map.py` makes `quakevr/maps/vrliquidtest`; `vr_scenario liquid_propagation` opens it.

1. **Shared Wall:** a full water room (z 0..96) and a dry room behind a breakable wall: levelling, foam, caustics.
2. **Closed Tunnel:** two rooms joined by a plugged conduit: breaches in several steps.
3. **Floating Pool:** a pool at z 128..192 above a room with a sill at z 64: a straight fall with no sideways escape in
   mid-air; the drained pool is `CONTENTS_EMPTY`.
4. **Stepped Terraces:** an upper pool (z 128..208), a middle terrace (z 64..160) and a lower floor behind two dams.
5. **Split Fork:** a deep basin (z -64..0) and split channels.
6. **Multi-Height Wall:** breaches at several heights give one level, never stacked surfaces.
7. **U-Tube:** a submerged bend (z -64) with two floor plugs.
8. **Floor Drain and Obstacles:** a shallow pool (z 0..48) over a chamber (z -144..-16) with a pillar, a half-height
   divider and a sealed pocket.

Tests: `Misc/quakevr/fluidprop_test.sh`, `fluidflow_test.sh`, `carve_liquid_test.sh`, `geomodwater_test.sh`,
`pourfalls_test.sh` (a pour's stream shows only while it is poured); by hand
`vr_geomod_water pools`, `trace`, `slice xz`, `cost on`, and Debug > Carved World.

## 3. The code

- **`vr_geomod_water.hpp`, `vr_geomod_water_internal.hpp`:** the interface (`contents`, `suppressedPoint`, `bounds`,
  `inject`, `clearInjections`, `meshFaces`, `meshGeneration`) and the shared `Scene`.
- **`vr_geomod_water.cpp`** (shared): an 8-unit grid worked out on the job pool (`listsOf`, `solve`, `apply`).
  `gatherPieces()` collects the solid runtime brushes. `solve()` floods the carved craters, promotes finite pools that a
  breach or a carve touches (`promotedPool`), joins them with the pours in one list of basins, and fills each with
  `fillBasin()`. Then liquids meet: the same kind merges, water and slime make slime, water or slime and lava make
  obsidian. Endless pools flood last, and `makeSurfaces()` cuts the surfaces. `apply()` matches unchanged cells by contents
  and level, so nothing splashes twice, and starts the rising and draining.
- **`vr_geomod_water_server.cpp`:** wakes the props in newly flooded bounds, makes the obsidian brushes with their steam,
  and plays the sounds and splashes.
- **`vr_geomod_water_client.cpp`:** the moving surfaces' models, waterfalls and streams, and the fallback textures
  (`*qvr_water`, `*qvr_slime`, `*qvr_lava`) for maps without that liquid. It hands over to `vr_water` once a rise is done.
- **`vr_water.cpp`:** marks the map's own replaced liquid faces `SrcFace::suppressed` and rebuilds its volume when
  `geomodwater::meshGeneration()` changes.
- **`vr_liquid_contents.cpp`, `vr_geomod.cpp`, `vr_trace.cpp`:** ask `geomodwater::contents()`, so a drained pool is empty
  everywhere.
- **`vr_hull_query.cpp`:** `carvedBoxesContain()` ignores the map's clip brushes inside a carve, so a player falls through
  a blasted floor.
- **The Toolgun's Liquid tool:** `Tool::Liquid`, `toolact::Op::LiquidPour` (`vr_toolact.cpp`, `vr_toolgun*.cpp`).

## 4. Limits and open points

- **No pressure:** water fills bay 7's sump and does not rise on the far side. Whether it should was left to the author.
- **Poured liquid on a map without that liquid** has no waves, refraction or foam: `gatherFloods()` in `vr_water.cpp`
  skips faces whose texture the map does not have (`noTex`), so it keeps the fallback model.
- The solver's other open points are at the end of archive/ROUND28.md's "fluidflow" section.

## 5. Pitfalls

- **Bindless textures:** a texture made with `TexMgr_LoadImage` for the world or brush shaders must pass
  `TEXPREF_BINDLESS`, else it is drawn fully transparent.
- **Destructible or not:** `vr_blastcarve` carves only brushes with `geomod::isWorldPiece(b.group)`. Made geometry that
  should break (obsidian) takes `geomod::worldGroup`; `geomod::bedrockGroup` never breaks.
- **Thin walls off the grid:** an 8-unit brush at 100..108 has cell centres on its outer faces, which count as open. Keep
  the midpoint test (`blockedBetween(a, b)`) in `fillBasin()`.
- **Keep suppressed water faces until `gatherFloods()` has run:** a flood takes its own pool's lightmap template from them.
- **Negative numbers on the game's command line** are read as options: put such test commands in a .cfg and `+exec` it.
