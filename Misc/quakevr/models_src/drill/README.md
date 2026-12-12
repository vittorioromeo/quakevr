# Drill: art source

Quake VR's two-handed drill: a huge Quake-styled drill that destroys geometry and can be used to fight, held like a
chainsaw. Made after Vittorio's mockup (`qvr-kit/scratch/his_drill_mockup_1211.webp`, 2026-12-11: "try to be as
faithful to ChatGPT's mockup as possible"): a bit (a
real spiral since drillfeel, 2026-12-12: his note on the mockup's stepped one was "it looks like a bunch of stacked
circles, it doesn't look like a spiral"): a cone with two flutes cut in it, winding right-handed to the point, tighter as
it narrows (the same slant all along), each land's cutting edge ground bright, the flutes dark; on a
chuck sleeve, a chunky round riveted collar and a smaller riveted ring; a bulky rusty brown-grey housing in two blocks
(the front motor block with the louvred vents, the deflector plates and a round (octagonal) bolted cover low on each
side; the smaller rear block with the yellow/black hazard-striped panel and the amber light, whose lens is fullbright:
it glows), a riveted strap at their seam, a knurled brass fuel cap on a raised top block, a bent exhaust pipe on the top
rear (its outlet facing back); a tubular handlebar leather-wrapped all along, arching over the top from a clamp on each
side (the other hand's grip, as the chainsaw's front handle loop); a rear D-handle with
a red throttle trigger; a pull-start ripcord with a wooden T-handle hanging on the left side near the rear handle (the
chainsaw's ripcord system); a flat skid plate underneath. Everything is made by our scripts: no third-party assets.

| File | What |
| --- | --- |
| `drill.blend` | The source: objects `Body` (everything still), `Bit` (what turns: the chuck sleeve, the spiral bit), `Ripcord` (the T-handle and its stub of cord), one material `DrillSkin` (the skin, nearest filtering), one UV atlas. Empties `_Muzzle`, `_RearGrip`, `_BarTop`, `_BarEndL`, `_BarEndR`, `_BarFootL`, `_BarFootR`, `_CordHole`, `_HandleMid`, `_Exhaust`, `_ExhaustDir` (children of Body, not exported) mark the points below; `export_mdl.py` reads `_CordHole` and `_HandleMid` for the ripcord's frames. |
| `drill_skin.png` | The skin, 512x512 RGB, already in Quake's palette: paint this one. |
| `drill_skin_pal.png` | The skin as palette indices (8-bit), written by every export. |
| `export_mdl.py` | Writes `quakevr/progs/v_drill.mdl` from the .blend (below). |
| `build_drill.py` | Makes the .blend from nothing (shapes, UVs, a procedurally painted skin) and exports. It **overwrites** the .blend and the skin (`-- --from-scratch` required): once they are edited by hand, don't run it. |
| `render_previews.py` | Renders the exported MDL into `renders/` (below). |

Triangles: 2236 in the MDL (`Body` 1284, `Bit` 896: a 12-cornered section every 30 degrees of its winding, the sleeve
16 sides, `Ripcord` 56); 3772 vertices. Skin 512x512, one skin.
No baked normal map (as the other `models_src` guns loaded under their own names).

## Axes, origin, frames

Quake's view weapon axes, **+X forward (along the bit, towards its tip), +Y left, +Z up**. The origin is the middle of
the rear D-handle's grip bar (the main hand holds it like a pistol grip, the red throttle in front of its fingers).
From the grip's back (x -1.78) to the bit's point (x 69.4): 71.2 units (the chainsaw's rear handle to bar tip: 68).

| Point (model units) | Where |
| --- | --- |
| 0 0 0 | the rear grip's middle (the grip bar from 0.45 0 4.4 to -0.45 0 -4.4, radius 1.4) |
| 29.0 0 14.2 | the handlebar's top middle (the tube's axis; radius 1.15): the other hand's grip |
| 26.8 5.4 14.2 / 31.2 -5.4 14.2 | the handlebar's top bar's two ends (its left and right upper bends) |
| 24.6 6.5 -3.6 / 33.4 -6.5 -1.6 | the handlebar's feet (left side, right side: the front block's sides) |
| 69.4 0 -3.0 | the bit's point (muzzle) |
| 12.8 6.45 -3.6 | the cord's hole (the brass boss's face, left side) |
| 11.8 7.7 -9.0 | the T-handle's middle (it runs along x, 8.6..15.0, radius 0.85) |
| 8.3 -2.6 14.2 | the exhaust's outlet (facing -x, back) |

The housing: the rear block x 8.0..17.6 (half width 6.0, z -10.5..5.5), the front block x 17.2..35.5 (half width
6.5, z -11.5..6.2). The bit's axis: y 0, z -3.0 (`export_mdl.BIT_Z`), along x. The collar x 35.3..38.8 (round, radius
8.0), the riveted ring 38.7..40.6 (radius 7.0); the chuck sleeve 40.4..44.3, radius 6.3; the spiral bit's
radius along x (`BIT_RADII`): 5.82 to 45.6, 5.0 at 51.0, 3.75 at 57.0, 2.35 at 62.8, 1.5 at 65.8, 0.95 at 67.4, the point
at 69.4; its section (`SECTION`: the lands and the flutes, down to 0.54 of the radius) turns with x (`BIT_WIND`), about
2.6 turns. `drill_measure.py --check` holds vr_drill.cpp's table of its radius to the model.

`v_drill.mdl`'s 35 frames: `vr0`..`vr8` at rest (the weapon animations' frame numbers); `pulled` frame 0 with only the
Ripcord's vertices collapsed onto the cord's hole (the engine finds the handle as the vertices that differ between frames
0 and 9, the hole as where they collapse); `handle` the T-handle alone (every other vertex collapsed onto its middle:
drawn in the fist); `spin0`..`spin23` the Bit turned about its axis through a whole turn in 24 steps of 15 degrees,
clockwise seen from behind (the top goes towards -y): the way a right-handed spiral bites. The game
(`Quake/vr/vr_drillspin.cpp`) draws the two its turn is between blended, so it turns smoothly at any frame rate: the turn
is a whole one because each vertex must go on to its own place. The cord's stub is part of the Ripcord (it goes into the hole with the
handle, and is drawn in the fist with it).

## Editing in Blender

Open `drill.blend` (Blender 5.2). Keep the objects, their origins and the Bit centred on its axis (anything parented to
`Bit` turns with it; anything parented to `Ripcord` is the T-handle). A new face needs UVs in the atlas. Paint on
`drill_skin.png` (any colour: the export takes the nearest of Quake's 224 ordinary colours, never the fullbright ones).
The face attribute `dr_part` only tells `build_drill.py` what to paint where. An object whose name starts with `_` is
left out of the export.

## Exporting

From the repository root:

    "C:\Program Files\Blender Foundation\Blender 5.2\blender.exe" -b Misc/quakevr/models_src/drill/drill.blend -P Misc/quakevr/models_src/drill/export_mdl.py

It uses `Misc/quakevr/mdlgen.py` and the flare gun's exporter's palette and triangle helpers, and prints the points
above as the markers stand.

Renders: `blender -b --factory-startup -P Misc/quakevr/models_src/drill/render_previews.py [-- <view> ...]` writes
`renders/`: `three_quarter` (the left side from the front and above, as the mockup's top half), `first_person` (from
behind and above, over the handlebar, as its bottom half), `side`, `side_r`, `top`, `front`, `back`, `spin` (frame
spin3), `pulled`, `handle`, `compare_mockup` (the mockup's halves on the left, ours on the right), `sheet` (side, side_r,
top, pulled, front, back, spin, handle on one page).
