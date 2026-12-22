# The toolgun's Brush tool

How brushes made in the game work, and why they were designed so; for whoever changes them. Current: everything but the
full compile (qbsp) and multiplayer is built. The player's side of the tool is in [TOOLGUN.md](TOOLGUN.md). The research
into other editors, the first design in full, its risks and what was checked before building are in
[archive/BRUSH_TOOL_LOG.md](archive/BRUSH_TOOL_LOG.md).

In the game, the player makes textured convex brushes that behave like the map's own: solid to players, monsters and
props, climbable, lit, shadowed, marked by decals, saved with the game, and optionally baked into a copy of the map with
ericw-tools. Carved maps (DEFORMATION.md) are made of the same brushes.

## 3. The design in short

Sections 1, 2 and 4 to 6 are in the log. The numbers are kept because code comments cite them.

- **3.1 Data model.** A brush is its planes and each face's texture and alignment (Valve 220). Everything else
  (polygons, hulls, render mesh, physics hulls, ledges, light) is derived from them, the same way on every machine. The
  text form is .map brush syntax: one format for saves, files, copies and the bake. This is the lesson FTE's editor and
  TrenchBroom share.
- **3.2 In the running game.** One entity and one model per brush, named by its id and built in place on each edit.
  During a drag the brush is a ghost; the real one is made when the trigger is let go.
- **3.3 Rendering.** The brushes use slots at the end of Ironwail's own brush buffers, so the ordinary brush path draws
  them and every system that reads those buffers (the shadow casters) works unchanged.
- **3.4 Light.** Flat light at once, then a bake in the game, then the full bake of a copy of the map (section 8).
- **3.5 Editing.** See TOOLGUN.md and section 8.
- **3.6 Saving.** In the save itself, not in a second file (section 8).
- **3.7 Baking.** A: light only, the brushes appended as inline models (section 8); it works on every map. B: a full
  compile with qbsp for maps with a .map source; not built, as qbsp is not shipped.
- **3.8 Multiplayer.** Not built: section 8, "Coop / multiplayer".

## 7. The brush, its model and its hooks

Files: `Quake/vr/vr_brushes.cpp/.hpp` (the brush, its text, the registry, the model, the slots, commands),
`vr_toolgun_brush.cpp/.hpp` (the tool), `r_brush.c` (the reserve: `R_RuntimeBrushReserve/Upload/Lightmap`), `gl_model.c`
(`VR_RuntimeBrushModel` in `Mod_LoadModel`), hooks in `vr_box3d.cpp`, `vr_hull.cpp`, `vr_ledges.cpp`, `vr_decals.cpp`,
`vr_lighting.cpp`, `vr_audiosim.cpp`, `vr_modelcollide.cpp`, `vr_builtins.cpp` (edict freed), `vr_progs.cpp` (world
reset), `r_world.c` (decals' flag). archive/ROUND22.md has the measurements ("Runtime brushes: the toolgun's Brush tool,
stage 1").

Worth knowing:
- **Model name** `*qvrbrush/<id>` (the `*` makes it a submodel to every system that asks: `modelmeta`; worldtrace's
  brush entities, so hands and held weapons stop at a box), built in place on each edit (no revision in the name).
  Code that reads a submodel's number from its name (`atoi(name + 1)`) must skip runtime brushes (`vr_audiosim`
  did; `vr_ao` checks `n > 0`).
- **Model space** = world minus the entity's origin (the brush's bounds' middle, whole units); a move rebuilds (the
  texture stays world-aligned). The physgun refuses boxes (the tool moves them on the grid).
- **Rendering**: a reserve of slots in Ironwail's buffers, which grows as brushes come (`vr_brush_budget_mb`, 0 by
  default, is the most memory a map's brushes may use at once).
- **Lux** (deluxemaps): the reserve's directions "straight on" (the bump term flat).
- **Decals**: laid on brush faces like the world's, drawn by the world shader's decal grid (the brush instances flagged
  as the world's), each mark tagged with the brush it lies on; a move, resize or removal drops the marks laid on the
  brush, the world's beside it stay; a paint (only the textures changed) keeps them, and keeps the brush's revision: its
  Box3D hulls, ledge map and held weapons' triangles stay as they are.
- **Edits elsewhere**: a box's edit drops only its own ledge map (a hold on the world's or another box's keeps its
  depth and slide data), and Box3D frees the box's old hulls once its mover body is made again.
- **No QC spawn function** for `func_qvr_brush` yet (the engine makes the entity); a map or bake placing one needs it
  (and the FGD entry).

## 8. Shapes, light, saving, the full bake

The request (2026-10-11): "expand the brush tool to also support other shapes, baked lighting, saving, and full bake.
Keep multiplayer-specific features as a TODO for now." The numbers are in archive/ROUND22.md.

**Shapes and rotation.**
- `brushes::shape(Shape, lo, hi, up, rise, sides)`: box, wedge (a ramp: its slope from the low end's bottom edge to the
  high end's top edge), cylinder and pyramid (3..12 sides round the up axis, the polygon stretched to the box). The
  tool's Create makes the panel's shape (Shape row; Sides row) in the box dragged, its up the surface's normal, a
  wedge rising away from the gun.
- `rotate(brush, turn, pivot, lockTexture)`: planes turned about a pivot in doubles (`turnFromAngles`: Quake's
  AngleVectors, quarter turns exact: a box turned 90 degrees is axial again); with texture lock the Valve axes turn
  with the faces and the offsets keep the texture where it lay; without it each face gets the world's alignment.
  The tool's **Rotate** mode (value 6: the archived `vr_toolgun_brush_mode` numbers kept; the panel shows it after
  Resize): the trigger held on a brush turns it as the gun's hand turns since the grab, each angle in
  `vr_toolgun_snap` steps (15 if 0), about its bounds' middle on whole units; the ghost is the turned brush; let go,
  it is made. Panel: Tex Lock / Tex Free (`vr_toolgun_brush_texlock` 1).
- `scaleTo(brush, lo, hi, lo2, hi2)`: any shape stretched by its bounds (each plane through the affine map); Resize's
  six handles now stretch any shape (a box: its face's plane moves, as before); `vr_brush_set` likewise.
- **Bevels** (`bevels()` in `build`): the axial planes of the bounds and Quake 2's edge bevels (each non-axial edge
  crossed with each axis, kept when the whole brush is behind it). Hulls 1 and 2 are the faces and bevels pushed out
  by the boxes (the brush grown by the box, exactly: no snag off a turned box's corner or a wedge's edge); the narrow
  player box (`clipBox`, vr_hull_width) uses the same set (`Built::clipPlanes`).
- **Undo** (`vr_brush_undo`; the panel's Undo): the last 64 creates, changes and removals of this map (a change
  undone is the brush as it was; a removal made again with its id if free).
- `vr_brush_align <id> <face|all> <reset|shift du dv|scale su sv|turn deg>`: a face's alignment by hand. The tool's
  per-face painting is Paint: One Face. A slot has 96 corners now (16 faces have at most 84).

**Baked lighting in the game (plan's 3.4, strategy 2: `vr_brushlight.cpp`).**
- Each slot owns a 64 x 32 rectangle of the lightmap atlas (`QVR_BRUSH_SLOT_LMW/LMH`, one `AllocBlock` a slot at the
  map's load; `R_RuntimeBrushLightmap` writes the whole rectangle). A brush's faces get Quake-style lightmaps there
  (luxels `vr_brush_luxel` 16 texture units apart on the face's texinfo grid, doubled until they all fit; shelf
  packed), up to four styles side by side (the world shader's `lmofs`), the vertices' lightmap coordinates and styles
  written by `upload`.
- At once: each face one colour, the world's light under a point 4 units off its middle (`R_LightPoint`) **with every
  lightstyle at its average** (`cl_lightstyle[].average`), shaded (`vr_brush_shade`). Then the bake, `vr_brush_bake_ms`
  (3) a frame on the main thread: each luxel lit from the map's light entities as id's and ericw's light compute them
  (`light`/`_light`, `wait`, `delay` 0/1/2/3/5, `_color`, spotlights by `mangle` or `target` with `angle` (40) and
  `_softangle`, `_anglescale` 0.5; a light behind the face's plane skipped), each traced to the luxel through the
  world's hull 0 (solid and sky block, liquids don't) and the other brushes (`brushes::blocks`: their shadows); the
  sun (`_sunlight`, `_sun_mangle`, `_sunlight_color`) when the way to it meets the sky first; the minimum (`light`,
  `_minlight`); light.exe's rangescale (a value of 256 is a byte of 128). **Each light goes to its own lightstyle's
  map** (style 0 first, four at most a face, as Quake's), so a brush in a flickering room flickers with the room and a
  switched light's share comes and goes with the switch. What the map's own light has that its lights don't explain
  (bounce, the sky's dome, glowing textures, a relit map's extras) is added to style 0: the world's light under the
  face's middle less the same lights' sum at that floor spot (`vr_brush_bake_fill` 1). Luxels past a polygon's edge
  are lit at the edge; a luxel in the world's solid is moved toward the face's middle (light.exe's way). Light
  directions (deluxemaps) are the lights' weighted sum in the world shader's frame.
- A brush made, changed or removed rebakes the brushes within `vr_brush_bake_reach` (512) of it (its shadow on them).
  A paint keeps the light; an alignment change lays it out again. Results for an older layout are dropped (a serial).
- **Animated lightstyles**: the bake puts the flickering light in its style's map, so the
  box flickers as the walls do; the flat light before the bake (and with `vr_brush_bake 0`) reads every style at its
  average, never one frame's.
- `vr_brush_light <id>` (each face's luxels, spacing, styles, the first style's least/mean/most and the others' means),
  `vr_brush_light check [list]` (the carved world's pieces against the map's own light where they lie on it: ROUND28
  "darksquare"), `vr_brush_lights [x y z | styled]` (the lights the bake reads; near a point the nearest five and whether the sun is
  seen), `vr_brush_rebake [id|all]`, `vr_brush_bake_report`.

**Saving.**
- A saved game keeps its brushes in the save itself: `// qvrb ` comment lines after its model list (COM_Parse skips
  comments; an older build loads the save without them, as before). `VR_ReadSaveInfo` reads them; after the edicts
  and models are restored (`VR_OnLoadGame`, after `rebindLoadedModels`) each brush is made again with its id on its
  own entity (the one whose model is `*qvrbrush/<id>`; its model name was bound by the load already). The `.sav` and
  its brushes can't part (a sidecar could be lost when saves are moved or copied).
- Brush files: `vr_brush_save [name]` writes `<game folder>/brushes/<map>[-name].brushes` (`// qvrbrushes 1 map <map>
  bsp <hash of the map's planes>` and the brushes' .map text); `vr_brush_load [name | @othermap] [add]` makes them
  (the map's removed first unless "add"; another map's or another version's file warns and loads);
  `vr_brush_autoload 1` gives a map started afresh (not a saved game) its file's brushes. Undo doesn't take back a
  load. `allToText`/`fromAllText` are the format.
- Before the client has the map (a save's brushes, made as the server loads), the brushes' capacity is what the
  client's load will reserve (`R_RuntimeBrushSlotsFor`); uploads wait for the client to be in the game (its
  lightstyles: the flat light and the bake read them).

**Full bake (plan's 3.7 A: `vr_brushbake.cpp`, through vr_relight).**
- vr_brush_bake_map [new_name] (the panel's **Bake Copy**, Debug > Boxes) saves a separate playable map.
  Without a name it chooses map_baked1, map_baked2, etc. Existing names are refused. It preserves the map geometry
  and effective loaded entities, including CRC-qualified external entity overrides, then appends each runtime brush
  as a solid func_wall inline model. ericw-tools lights the copy with the relight settings. The BSP, LIT, LUX and
  relight note go to maps/new_name; the console gives the name to load. The source scene and source files stay
  unchanged. A failed augmentation aborts rather than publishing a copy without brushes. Exported brushes are
  permanent map geometry; continue editing the source scene. BSP29, BSP2 and 2PSB; per-face input BSPX lumps are
  regenerated by light as before. Existing light-only notes and read-back remain supported.
- `vr_brush_bake_write <name> [fake <level>]` (tests): the bake's input without light, written as a playable map
  (the submodels as func_walls, the notes in, each face lit `level`): the BSP writer and the read-back checked
  headless without light.exe.

**Plan's 4b (full compile: qbsp + vis + light, brushes as real world geometry)** is not built: qbsp isn't shipped.
The brush files are .map text a mapper can paste into TrenchBroom for that.

**Coop / multiplayer: not built.** The brushes are the listen server's and the toolgun is single-player. What's needed
(3.8): the edits as server commands (`vr_brush_*` with the brush text) validated and applied by the server, a
`QVR_SVC_BRUSH` sub-command (id, revision, compressed text) sent before the late precache so every client makes the
identical model (`build` is deterministic in doubles); joining clients get every brush in the signon (the `// qvrb` text
is the payload); the client-side light (flat, bake) runs on each client; the full bake stays the host's (its relit file
would have to be sent). Undo per player. `brushes::blocks` and the bake read the server's registry: a remote client
needs its own copy of the brushes (made from the svc).

**Limits now.** 16 faces a brush; 4 lightstyles a face (a fifth style's light is left out); the in-game bake has no
bounce of its own (the fill term borrows the map's) and no shadows from doors or other bmodels; brushes don't cast
shadows on the world's baked light until the full bake (dynamic and moving-things shadows only); a huge brush's
luxels are spaced wider (its rectangle is 64 x 32 texels).
