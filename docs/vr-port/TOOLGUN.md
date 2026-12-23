# The toolgun

A current guide: how to use it, for players, then how it is made and tested, for developers. "QC" below means the game
code, C++ in `Quake/game/` since 2026-11-29.

A debug and sandbox tool held as a pistol, after Garry's Mod's toolgun and physgun (the author's request of
2026-10-09). A weapon like any other: held, holstered, dropped, thrown, taken. It has no ammunition and fires nothing;
its hand's buttons are the tool's. It works in single player, splitscreen and multiplayer ("Sync: tool actions" below).

## Getting one

- vrfiringrange: lying on the floor north of the crowbar, labelled "toolgun".
- Debug > Cheats and Recording > A Toolgun in Your Hand (`impulse 169`; `impulse 189` puts it in the off hand), or
  Debug > Tools > Toolgun; Debug > Tests > Spawn Pickup Weapons > Toolgun (one on the floor ahead).
- In a map: `weapon_toolgun`, or `func_weapon_grabbable` with weapon 19.

## Controls (the toolgun's hand)

| Button | What it does |
|---|---|
| Trigger | uses the tool (below) on what the gun points at (a beam in the tool's colour shows where) |
| Stick press | the next tool (A / X held: the one before); the gun's screen names it. Not when bullet time has that stick (`vr_bullettime_trigger`); neither stick's press does anything while the physgun holds something |
| B / Y | opens or closes the toolgun's panel over the gun |
| Sticks, while the physgun holds something | move and turn it, no button needed (no walking or turning until you let go) |
| A / X held | the physgun's hold: its angles snap to 15 degree steps (`vr_toolgun_snap`; the snap stays when let go). Scale: its sticks scale the aimed prop (no walking or turning meanwhile). Spawn, with a ghost showing: the other hand's A / X moves that ghost with the hand, the gun hand's turns it (no walking, no jump, no unreel from that hand while held; the sticks are still yours) |

The other hand: a thin laser points at the panel and its trigger clicks there (off the panel the trigger is its own
again: its weapon fires). While the physgun holds a prop, the other hand's trigger (off the panel) freezes it.

## The panel

Its own small panel (not the game's menu): `vr_toolgun_panel_size` units wide (6, about 23 cm), over the gun as
`vr_toolgun_menu_up`, `_forward` and `_tilt` place it. The game goes on while it is open: you can walk, and the gun's
trigger still uses the tool. A menu opened meanwhile hides it until it closes.

- **The top row:** the tools' tiles (Spawn, Remove, Physgun, Scale, Joint, Brush), each with its icon: a tap switches. More: the
  cheats and the panel's size. Under them a line: the tool and its choice.
- **Under it, only the chosen tool's choices:**
  - Spawn: tabs (Monsters, Props, Weapons, Items, Fire) and a grid of thumbnails (each model drawn from its file once,
    `vr_toolgun_icons.cpp`), eight a page (`<`, `>`); a tap chooses. Pick (the next shot picks from the world), Reset
    (the ghost's offsets and turn), Clear. Each tab lists id's and Quake VR's own first, then each pack's as a group
    from a fresh page, its label tagged (SoA: Scourge of Armagon, DoE: Dissolution of Eternity, MG / MG3: the Machine
    packs, Honey, Corpses; Arcane Dimensions' AD last); `>>` jumps to the next group. An entry whose pack's data (or
    rules: AD's map, Dawn of the Machine's campaign for its upgrades) is not there is dimmed, "(unavailable)"
    (`Quake/vr/vr_toolgun_packs.inc`; archive/ROUND22.md, "Every expansion's entities in the toolgun's spawn panel"). AD's
    entries come from `Misc/quakevr/ad_monsters_gen.py`: AD's maps (or Additional Content Everywhere), its Quoth
    monsters and backpacks AD's maps only (archive/ROUND22.md, "The rest of AD's monsters and pickups in the spawn panel").
    Monsters' **Armed Humanoid** tile (after id's and Quake VR's own) opens its page: three dropdowns, Kind (every row of
    the armed monsters' table), Right Hand (Random from Pool, Unarmed, every weapon that kind holds, AD's with its data)
    and Left Hand (None, or a weapon pairing with the right one: one-handed melee, or a gun not too big; asleep
    otherwise), the kind's and the weapons'
    pictures and a line on what it will do; each choice is the spawn tool's at once and its ghost holds the weapons
    (`docs/vr-port/ARMED_MONSTERS.md`, "The toolgun's spawn page"). Back, Choose. It replaces the per-weapon Armed
    Grunt / Armed Enforcer tiles on the grid (their entries stay: `vr_toolgun_select`; `vr_toolgun_armed_tiles 1` lists
    them too). A dropdown opens its list over the panel (a column or two of rows, `<` `>` for more pages, Close; a click
    off it closes it).
  - Remove: how; Clear Props Made Since the Map Loaded.
  - Physgun: Turn With the Wrist, Snap (X/A) Off/15/45/90, Sticks Turn Pitch/Yaw/Roll, Unfreeze Everything.
  - Scale: Proportional, Reset Its Size.
  - Joint: the seven joints as icon tiles (the chosen one lit, a line on what it does), Remove Every Joint.
  - Brush: its six modes as tiles, Grid 1/4/8/16/32/64, the map's textures as thumbnails (twelve a page, `<` `>`; the
    one chosen lit), Pick, Paint: Whole Box / One Face.
  - More: twenty cheats as buttons (Debug > Cheats and Recording's own rows: God Mode, Noclip, ..., Pause; a switch
    lit while on) and Panel Size.

The sticks: the physgun's hold always (A / X held: snapped), Scale with A / X held. Spawn takes no stick at all: you
walk with one and turn with the other as ever, and its ghost is held by the hands instead (below).

| Stick | Physgun | Scale |
|---|---|---|
| the gun's, forward / back | pushes it away / pulls it in | grows / shrinks the aimed prop |
| the gun's, left / right | turns it (about the panel's Sticks Turn: yaw by default) | - |
| the other, up / down | raises / lowers it | - |
| the other, left / right | moves it aside | - |

## The tools (the panel's top row, or the gun's stick press)

- **Spawn.** Choose what on the panel's grid (tabs: monsters, props, weapons, items, fire), or Pick (the next shot
  chooses what it hits). A see-through ghost of it stands where the gun points (on the floor; off a wall), facing you;
  the trigger makes it there, as a map would. The Fire tab's wall torches hang on the wall aimed at (10 units out,
  facing out of it); its flames are props that hang where placed until taken (archive/ROUND22.md, "Torches and fires from the
  toolgun"). Reset puts the ghost back (its offsets and turn); Clear empties the choice.
  Move and turn the ghost with your hands, not with a stick (no new settings):
  - **the other hand's A / X held, and move that hand** — the ghost goes with it, 1:1, along the gun's level forward,
    right and up (its own pitch and roll do not tilt the offsets). The ghost stays where the gun points: only the
    hand's movement from the press counts, and the ghost does not jump when you press. Turning that hand does nothing.
    Let go, the offsets stay.
  - **the gun hand's A / X held, and turn that hand** — the ghost's yaw only, from that hand's way, twice over: 90
    degrees of the hand's yaw turn it 180 (`ghostTurnRate`, a constant in `vr_toolgun.cpp`). While held the ghost
    stays where it stood at the press, facing as it did then plus the turn: aiming or moving the gun, or turning
    yourself (the stick: the hand's way counts in your play space, so the turn is unchanged), leaves it in place, so
    you can see the turn as you make it. Its pitch and twist do nothing, and its offsets stay. Let go, it follows the
    aim again (it may jump to where the gun now points), the turn kept. Damped as the physgun's wrist is when the hand
    points near straight up or down (`vr_toolgun_physgun_wrist`'s weight).
  While a ghost is held that hand's A / X is the tool's: no jump, and the hook does not unreel. With nothing chosen, or
  another tool in hand, A / X is exactly what it was. The gun's stick press still changes the tool (A / X held: the one
  before). `vr_toolgun_status` prints the ghost's offsets and turn and which hand holds it.
- **Remove.** What the gun points at glows red; the trigger removes it (as Debug > Cheats' Scene clean-up does: its
  fire out, a head's flies quiet). Never you.
- **Physgun.** Hold the trigger on something to drag it at its distance (a prop's physics body follows the beam and
  shoves the others; a monster or a pickup is carried); let go, it falls with the beam's swing. It turns as your hand
  turns (Turn With the Wrist, `vr_toolgun_physgun_wrist`): it keeps its way to the gun as it was when taken, as if on a
  skewer, so a twist of the wrist turns it and turning yourself turns it with you; while it is held both sticks move it and turn
  it more (no button; you neither walk nor turn until you let go), and A / X held snaps its angles to
  `vr_toolgun_snap` degree steps (15; the snapped angles stay when A / X is let go). A monster or a pickup only turns about the up
  axis, as the hand's way turns. The other hand's trigger freezes a prop where it is (it stays, others land on it); grab
  a frozen prop again and it falls when let go. Unfreeze Everything. A ragdoll (a corpse, a knocked-down monster) is
  held by a spring on the part the beam hit, at that point (its pull
  `vr_toolgun_physgun_ragdoll_force` times its weight): the rest of the body hangs from it and swings; the sticks move
  it, nothing turns it; let go, the part keeps the beam's swing.
- **Scale.** A physics prop's box is drawn with handles: cyan on its faces, white on its corners. Aim at one (it turns
  orange), hold the trigger and pull or push: the prop grows or shrinks about its middle. Proportional on (the default)
  scales it whole; off, a face handle stretches it along that face's axis alone (corners always whole). A / X held, the
  gun's stick grows and shrinks it. Reset Its Size: the prop aimed at back to its size. 0.1x to 10x.
- **Brush.** Boxes of the map's own kind (`BRUSH_TOOL.md`: solid, climbable, lit, shadowed, marked by shots; monsters
  walk on them, props land on them), everything on the panel's grid (8). The panel's modes: Create (the trigger on a
  surface starts a box's base there; held, the base follows the aim on that surface; let go, the box rises as you
  raise the aim; the trigger makes it), Move (hold the trigger on a box and swing it; X/A + the gun's stick: nearer,
  further), Resize (hold the trigger on a face's handle and pull), Paint (the texture tile chosen; Paint: Whole Box or
  One Face; Pick takes a texture from the next surface shot), Copy (shoot a box, then each trigger puts a copy where the
  gun points), Delete. A ghost shows the box and its size; a box is never made over you or a monster. The physgun
  doesn't move boxes; the Remove tool removes them.
- **Joint.** Choose the joint on the panel's tiles, then shoot a prop and another: Weld (stuck as they are), Ball (they
  turn about the second point), Hinge (about the second face's normal), Slider (along it), Rope (never further apart
  than now; drawn brown), Spring (pulls back to now's distance; drawn steel). Unjoin: a prop shot loses its joints.
  Remove Every Joint. Joints last while both props do (frozen, let go of or scaled, they are made again).

## Settings (cvars)

| Cvar | Default | |
|---|---|---|
| `vr_toolgun_tool` | 0 | 0 spawn, 1 remove, 2 physgun, 3 scale, 4 joint, 5 brush |
| `vr_toolgun_brush_mode` | 0 | the Brush tool: 0 create, 1 move, 2 resize, 3 paint, 4 copy, 5 delete |
| `vr_toolgun_brush_grid` | 8 | its grid (units) |
| `vr_toolgun_brush_paint_all` | 1 | Paint: the whole box (0: the face shot) |
| `vr_brush_shade` | 1 | boxes' flat light shaded by each face's way |
| `vr_toolgun_joint` | 0 | 0 weld, 1 ball, 2 hinge, 3 slider, 4 rope, 5 spring, 6 unjoin |
| `vr_toolgun_scale_uniform` | 1 | Proportional |
| `vr_toolgun_turn_axis` | 1 | the gun's stick turns about 0 pitch, 1 yaw, 2 roll |
| `vr_toolgun_move_speed` | 64 | units a second, a stick pushed all the way |
| `vr_toolgun_turn_speed` | 90 | degrees a second |
| `vr_toolgun_range` | 2048 | units |
| `vr_toolgun_panel_size` | 6 | the panel's width (units; its height three quarters of it); Panel Size on More |
| `vr_toolgun_menu_up`, `_forward`, `_tilt` | 4, 2, 20 | the panel's bottom edge over the controller, ahead of it, its lean back (degrees) |
| `vr_toolgun_laser_size` | 0.3 | the other hand's laser at the panel: its width and its spot, times the menus' laser's |
| `vr_toolgun_physgun_wrist` | 1 | what the physgun holds turns with the hand (0: only the sticks turn it) |
| `vr_toolgun_physgun_ragdoll_force` | 4 | the most pull of the spring that holds a ragdoll, times the ragdoll's weight |
| `vr_toolgun_snap` | 15 | A / X held, what the physgun holds turns in steps of this many degrees (0 never) |
| `vr_toolgun_screen_scale`, `_up` | 0.02, 3.2 | the gun's little screen (the tool's name): its letters, its height over the hand; 0 none |

Commands: `vr_toolgun_select <n|clear>`, `vr_toolgun_pick`, `vr_toolgun_reset`, `vr_toolgun_menu` (the panel),
`vr_toolgun_next [-1]`, `vr_toolgun_unfreeze_all`, `vr_toolgun_unjoin_all`, `vr_toolgun_scale_reset`,
`vr_toolgun_status`, `vr_toolgun_panel_dump`, `vr_toolgun_icons` (Debug > Tools > Toolgun); `vr_toolgun_mock_laser`
(tests). The Brush tool: `vr_toolgun_brush_status`, `vr_toolgun_brush_mode_set <n|name>`; the boxes themselves:
`vr_brush_box|here|set|move|texture|texture_set|delete|duplicate|list|text|textures|selftest` (Debug > Tools > Boxes);
tests: `vr_brush_spawn`, `vr_brush_ent`, `vr_brush_trace`, `brush_test [--shots] [--perf]`.

## How it is made

- QC: `WID_TOOLGUN` 19 (`IID_TOOLGUN` 49, `HIP_IT_TOOLGUN`), `Quake/game/vr_toolgun.cpp` (`weapon_toolgun`,
  `VR_Toolgun_Remove`), `weapons.cpp` W_AttackImpl does nothing for it. Weapon settings slot 26 (`vr_wofs_*_27`,
  `vr_weapons.inc`: the grunts' gun's, its Offset moved for the model's bounds; `vr_wofs_version` 40).
- The model: `Misc/quakevr/src_models/blend/v_toolgun/v_toolgun.blend` (its source; Ctrl+S exports; mdlgen boxes made it once; the grunts' gun's model space: the grip at the origin).
- The engine: `Quake/vr/vr_toolgun.cpp` (the tools, the aim, the ghost, the glow, the gun's screen, the physgun's
  wrist), its hooks in `vr_input.cpp` (the hand's buttons, the sticks); `vr_toolgun_panel.cpp` (the panel: one layout
  function run twice a frame, for the laser's input in the host frame and for its image in the 2D pass's end, drawn
  with the VR menus' widgets: `vr_menuui.cpp` paintButton, paintSwitch, paintSlider, drawLaser; shown in each eye from
  `vr_panel.cpp`); `vr_toolgun_icons.cpp` (the thumbnails: each model's file read again and drawn by a small CPU
  rasteriser, made a few a frame and kept); `vr_menu_toolgun.inc` (the More page's cheats: Debug > Cheats' own rows by
  their labels); `vr_box3d.cpp` (`spawnClass`, pins: a pinned prop is a kinematic Fixture body, the toolgun's joints
  and their re-making), the shaders' red glow (`vr_glsl.h`: glow 2..3).

## Tests (mock headset)

`impulse 169; vr_weapon_grip_mode 1` (the weapon stays in the open mock hand), `vr_mock_hand main 0.0 1.5 -0.3 70 0
0` (aims level, the panel in front of the eyes; a lower pitch aims down), `vr_mock_button main secondary 1/0` (the
panel), `vr_toolgun_mock_laser <x> <y>` (its 256 x 192 pixels from the top left) or `vr_toolgun_mock_laser <name>` (a
widget's middle: its label, as `vr_toolgun_panel_dump` lists them) then `vr_mock_button off trigger 1/0` (the laser
hand's: the off hand's while the gun is in the main hand), `vr_mock_button main stickclick 1/0` (the next tool),
`vr_mock_button main trigger 1/0` (the tool), `vr_mock_button main primary 1` with `vr_mock_stick main|off <x> <y>`
(the physgun's offsets), `vr_mock_button off primary 1` with `vr_mock_hand_to off by <x> <y> <z>` (`vr_mock_hand_glide
1.0`: the hand moves Spawn's ghost) or `vr_mock_hand main 0.0 1.5 -0.3 <pitch> <yaw> <roll>` (its way turns it; a
relative `vr_mock_hand_turn` turns about the hand's own axes, not the world's), `vr_debug_buttons 1` (who took a
button), `vr_toolgun_status` (the tool, the panel, the gun's screen, what the physgun holds and its angles, the ghost's
offsets, turn and which hand holds it).

- `toolgun_panel_test [--shots]`: the panel's tiles hit by their pixels, the tools cycled by the
  stick press (the gun's screen each time), the Joint and Hinge tiles, God Mode, the Panel Size slider dragged, the
  physgun turning a crate with the hand's roll and yaw, snapping, the stick press swallowed while the crate is held, a
  grunt by its yaw alone (and not spun as the hand goes over the top), Remove's long button found by name, More closed
  by the stick press (archive/ROUND22.md, "The toolgun's own panel" and "Review fixes").
- `toolgun_joint_menu_test [--debug]`: the joint tiles clicked with the laser (every choice from
  every other, 70 picks) after the physgun held a crate and with a joint half made, each kind then made and unjoined,
  the gun in either hand (archive/ROUND21.md, "Toolgun: the joint choice crash").
- `toolgun_spawn_6dof_test`: Spawn's ghost held by the hands: the off hand's A / X and its
  translation moving it 1:1 along the gun's level way, that hand's rotation doing nothing, the trigger placing the thing
  where the held ghost stands, the gun hand's A / X turning it by its way alone (its pitch and twist nothing), the
  sticks walking and turning the player all the while, Reset, A / X back to the game with no choice or another tool, and
  the gun in the off hand (archive/ROUND22.md, "The spawn tool's ghost, held by a hand").
- `toolgun_spawnall_test [<first> [<last>]]`: every spawn entry made once, eight at a time on a
  ring around the player (`vr_toolgun_spawn_test <first> <last>`, then `vr_toolgun_spawn_test check`: each still
  there, then all removed; Debug > Automation & Self-Tests, "Spawn Every Toolgun Entry"): each printed spawned and
  alive, gone, failed or unavailable; an alive one the client does not draw (no model there, or a brush model loaded
  after the map) is "invisible" and fails; the server's precaches the client lacks are printed.
  `MAPCMD="vr_campaign_native mg3;map map1"` for Dawn of the Machine's campaign-only ones (archive/ROUND22.md, "Every
  expansion's entities in the toolgun's spawn panel").
- `vr_toolgun_spawn_trace [entry] [frames]` (Debug > Tools, "Trace the Chosen Spawn"): one entry made ahead of you,
  its server model, scale, box and place and its client model and scale printed each frame (a pop, an invisible one).
  With `developer 1` each spawn prints where it was placed, at what scale and offset; `vr_toolgun_status` prints the
  ghost as drawn: the two match (archive/ROUND22.md, "The toolgun's spawns: loaded, placed and drawn at once").

## Permanent entities

The author's request (2026-12-01): ropes and other entities added to official Quake maps with the toolgun, shipped with
the game.

- **The switch:** the spawn tool's **Permanent** button at the right of the panel's info line (`vr_toolgun_permanent`,
  not saved in the config). While it is lit each spawn is also written to the map's companion file; the console says
  `permanent: <edict> <class> kept as entry <n> of <file>`.
- **The files:** `quakevr/permanent/<game>/<map>.ent` (`<game>` the folder the map comes from, as relit/ names it:
  `VR_MapGameFolder`: id1, hipnotic, rogue, a map package's). Each block is a map entity's keys with its number,
  `"_permanent" "<n>"` (a leading underscore: the map parser skips it); `// next <n>` keeps the numbers from being
  reused. They are committed: the Windows package ships every tracked file under `quakevr/` (package-quakevr.ps1's
  allowlist) and the Quest installer pushes the package's `quakevr/` (QuestFiles.cs; only tools/ and xr_layers/ are
  PC-only), so nothing else lists them. `vr_toolgun_permanent_dir` (debug) is the folder (the test's:
  `permanent_test`, git-ignored).
- **Loading:** every map load (a new game, a changelevel, `map`, a multiplayer server, a save's load) spawns the file's
  entities right after the map's own (`VR_OnSpawnServerSpawned`, precaches still open), each as a live spawn
  (`box3d::runLiveSpawn`, spawnClass's half: an item placed at once, a torch kept an entity). `vr_toolgun_permanent_load
  0` leaves the maps as they are.
- **Saves:** a save's edicts already hold its copies (taken, moved, broken as that game left them). Its
  `// qvrperm <known>` line is the highest entry that game knew and `// qvrperme <edict> <entry>` says which edicts are
  which: after the load (`restoreAfterLoad`) only the entries added to the file since the save are spawned, once.
- **Labels:** with the toolgun out, `permanent <n>` in gold beside each one (in a headset over the eye's image, about
  the same size near or far; flat screen in the 2D pass). The toolgun's Remove takes it out of the file too.
- **Recorded:** the spawn's keys (classname, origin, angles, its model, its float keys, weapon flags) and, for a class
  whose look is set after its spawn function, the fields that hold it (`keptFields` in vr_permanent.cpp: the ropes',
  chains' and poles' origin, `rope_*` and `rope_end`). Monsters keep their original spawn point and weapon keys. The
  Toolgun records the model for the translucent spawn marker and the armour, infection, elite and ammo choices in
  the companion file. Random choices roll again on a fresh map. Each local seat sees the marker only while holding
  the Toolgun, even after the monster has moved or died. Remote guests receive the existing live labels.
- **Adding a kind:** a class whose spawn reads all it needs from map keys needs nothing. One the toolgun changes after
  its spawn gets a keptFields line with those fields. A runtime brush
  (vr_brushes.cpp) has no spawn function: give `spawnEntry` a branch for a block whose classname is the brush tool's
  (its box, its textures as keys) that makes it with `brushes::` as the save's `// qvrb` lines do (a ladder is made
  so: `spawnEntry`'s `vr_ladder` branch, its keys `ladders::keysOf`).
- **Moved:** the physgun letting go of a permanent one (`dragEnd`: `permanent::moved`) rewrites its entry's origin and
  angles once it has come to rest (half a second still: a frozen one at once, a dropped prop where it lands).
- **Commands:** `vr_toolgun_permanent_list` (the map's file, its entries and their edicts), `vr_toolgun_permanent_test`
  (Debug > Tools > Toolgun).
- **Test:** `run.sh <tree> -Script "vr_toolgun_permanent_dir permanent_test;map e1m1;wait;vr_toolgun_permanent_test"
  -Filter "permanent" -QuitOn "vr_toolgun_permanent_test: [0-9]+ passed"`: a rope, a crate and an armour made
  permanent, then the map reloaded, a save, an entry added after it, the save loaded (that entry made once, the others
  the save's), saved and loaded again, the last entry removed, a coop server: each entry exactly once each time (its
  edict tracked, no other of its class there).
- **At load (permload):** they are there on the first frame drawn after a load, a map start or a changelevel. A loaded
  game's ropes used to be made at its first unpaused frame, after the player's spawn: the rope came a datagram later
  (or, lost before the player was in, half a second later at its next refresh). `climbrope::serverWriteAll` now makes
  any rope not made yet before writing them into the spawn's message. Test: `run.sh <tree> -Script
  "vr_toolgun_permanent_dir permanent_test;map e1m1;wait;vr_toolgun_permanent_loadtest" -Filter "FAIL|passed"
  -QuitOn "vr_toolgun_permanent_loadtest: [0-9]+ passed"`: a rope, a crate, an armour and a ladder made permanent, a
  save; then the save loaded, the map started again, a changelevel: on the first frame drawn after each sign-on (checked
  in the scene's opaque pass) each is drawn at its spot (the entity in the frame's list at its edict's origin, the
  rope's points received, the ladder drawn with its brushes made); a screenshot after the load.

## Ladders

The author's request (2026-12-01): "A way to spawn climbable ladders from the toolgun would be nice. The ladder in
vrtutorial is a good example." (`vr_ladders.cpp`.)

- **Spawning:** Spawn > Props > Ropes > **Ladder**; its settings on the Rope, Pole and Ladder Settings page's **Ladder** tab:
  Ladder Length (`vr_ladder_spawn_length`, 128), Ladder Width (`_width`, 24 between the rails), Rung Spacing (`_spacing`,
  20: vrtutorial's), Rail Thickness (`_rail`, 3), Rung Thickness (`_rung`, 3), Metal Ladder (`_metal`, 0: wood). Aimed at a
  wall its back goes on the wall (rungs 7 units off it: a hand's room), facing out, its foot on the floor under the aim,
  with brackets to the wall; aimed at a floor it stands there facing you. The ghost is the ladder itself, see-through.
- **Climbing:** its rails and rungs are runtime brushes (`vr_brushes.cpp`, group `1<<20` + the ladder's edict), so a
  headset's hands take its rungs and the flat ladder climbs it as vrtutorial's ladder (the same code: findHold, flatLadder).
  The brushes are what is seen (laddertex): drawn as the world (baked light, relief, parallax), with id1's wizwood1_3
  (dark wood) or metal5_1 (grimy rust) loaded from maps/start.bsp whatever the map (`ladders::texture`, faces named
  qvrladder_wood / qvrladder_metal), laid along each piece at 2 texels a unit; metal rails round, wooden ones square bars;
  a wall ladder's 4 brackets are brushes too. While the physgun moves it (or without the texture) the brushes are hidden
  (alpha 1/254) and it is drawn as the climbing poles are (`gfx::drawTube`). The first rung is 0.8 of a spacing up
  (vrtutorial's 16, 36, 56 at 20: the flat ladder's window over the feet holds two rungs at its foot).
- **The entity:** `vr_ladder` (no spawn function; SOLID_NOT, its box the ladder's: the aim, the label). Its settings are
  fields a save keeps (rope_length, rope_slack its width, rope_segments its spacing, rope_thickness, rope_mass its rungs',
  rope_style 1 metal, rope_pinned 1 on a wall); its brushes are made the frame after (`ladders::frame`), and again once it has
  stood still 8 frames after the physgun moved it. Remove and the physgun on a rail or rung take the whole ladder.
- **Permanent:** kept as `{ "classname" "vr_ladder" "origin" ... "angles" ... "length" "width" "spacing" "rail" "rung"
  "material" "wall" }`.
- **Limits:** listen server only (as the runtime brushes: a remote client neither sees nor collides with it); its brushes
  (2 + its rungs, + 4 brackets on a wall, each) count as the map's boxes and the Brush tool's Undo can take a rung.
- **Tests:** `Misc/quakevr/ladder_test.sh <tree>`: `vr_ladder_test flat|vr wood|metal [play]` in e1m1 (against a wall
  found round the player; flat: walked into, the flat ladder climbs 64; VR: climb_plays.py `ladderclimb` on a ladder
  of 23 spacing (the play's pull), both hands on its rungs, hand over hand 40 up; its brushes once, drawn with the look, no tubes), and `vr_toolgun_permanent_test` (a ladder among the permanent ones; the
  physgun's moves of the crate and the ladder written and reloaded at their new places). `vr_ladder_spawn [wood|metal]
  [side]` (Debug > Tools > Toolgun, "Spawn Ladders Ahead"): one against the wall ahead (a look for screenshots).

## Two-point ropes and poles

The author's request (2026-12-01): ropes and poles "by clicking on two points with the toolgun", as their own tiles
(`vr_toolgun_tworope.inc`).

- **Spawning:** Spawn > Props > Ropes > **Two-Point Rope** / **Two-Point Pole** (the group's second row; the settings
  button moves under it). The first trigger takes a point on the world (a wall, floor, ceiling or brush entity; things
  in front are looked past); a line then follows the aim (a rope's sag as it will hang, a pole straight; red when too
  short, under 16 units, or longer than a rope can be, 2048 with its slack). The second trigger strings it between the
  two points at any angle. The gun's screen says START / END. B/Y (flat: the toolgun menu key, mouse 3), the game menu or
  console, another tile or tool, or putting the toolgun down cancel a first point.
- **What it makes:** a strung `vr_rope` / `vr_pole` (its top the higher end, `rope_end` the other; ends out of the
  surfaces by half the thickness and a unit: `climbrope::strungEnd`), with the Rope Settings page's thickness, pieces,
  mass, stiffness, damping, Slack (0: taut) and a pole's metal or wood (`climbrope::toolgunStrung`, sharing
  `spawnSettings` with the hung tiles). So it climbs, hangs (a monkey traverse past `vr_rope_monkey_angle`), moves with the
  physgun and is kept by Permanent exactly as a map's strung rope or the Span option's.
- **Tests:** `Misc/quakevr/toolgun_tworope_test.sh <tree> [vr|flat|climb|shots]`: `vr_toolgun_tworope_test [flat]` in
  vrropes (the real trigger: the mock's or +attack; the aim turned to each end): a level rope wall to wall and a pole
  from the floor up a wall, their ends checked, a hold on each, monkey/pole as expected, kept by Permanent; a first end
  cancelled by the panel and by another tile; the map reloaded: both back, then removed (16 checks). `climb`:
  `vr_rope_flat_test strung|strungpole toolgun` and the mock's monkey_drop / pole_monkey plays with `... toolgun`, the
  rope strung by `toolgunStrung`.
- **Two-Point Chain** (the author's request, 2026-12-04): the third two-point tile, a strung `vr_chain` made exactly as
  the Two-Point Rope (same ghost, now drawn as a chain; same slack and cancel rules), with a chain's weight (20 kg
  unless the Mass setting), look, grip sounds and sparks, cut only as chains are. A map's `vr_chain` takes `target` /
  `rope_end` / `rope_slack` as `vr_rope` does (both ends pinned). The test strings one wall to wall too (a level chain:
  a monkey traverse), checks it is a chain on the server and the client, and saves and loads the game (each one there
  once, drawn). MP: `mp_test.py ropes` strings one on the dedicated server (`vr_rope_spawn 1 0 strung`): B has it, a
  chain.

## Known limits

- With the gun in the right hand, A (jump) is the tool's while you hold it: with the physgun it is the snap, and while
  a Spawn ghost shows it is the ghost's hold — that hand does not jump and the hook does not unreel for the duration.
  With nothing chosen, or another tool in hand, it jumps as ever.
- Saved games don't keep frozen props or joints (they fall, unjoined, when loaded).
- A brush model loaded after the map is never drawn (its lightmaps and vertices are built with the map): the toolgun's
  brush-model items and boxes (and AD's golems' rubble, `maps/ad_brk/rock01/02.bsp`) are precached with every map (QC
  `VR_Toolgun_Precache`); any other one loaded late prints "late brush model ... not drawn" (developer 1).
- AD's monsters appear after AD's own spawn delay (about 0.3-1.2 s, as in AD's maps); AD's items at once.

## Sync: tool actions (toolsync, 2026-12-03)

Every seat has its own toolgun (the headset's, a splitscreen seat's, the desk seat's, a remote client's): its aim,
tool and joint (seat 1's are `vr_toolgun_tool` / `_joint`; another seat's its own), panel, ghost and holds. Every
change a tool makes to the game goes through ONE path, the tool actions (`Quake/vr/vr_toolact.hpp`):

- The seat's toolgun (vr_toolgun.cpp, its .inc files, vr_toolgun_brush.cpp) builds an `Action` from its own aim and
  choices (Spawn, Remove, DragStart / DragMove / DragEnd, Scale, Joint, Unjoin, BrushCreate / Change / Remove) and
  calls `toolact::submit`. On this machine's server it is served at once for the seat's own player (the result, such
  as the entity made or the box's id, returned); a remote client sends it as a `vr_toolact` client command.
- The server's `dispatch` serves it for the sending player (server-authoritative: alive and holding the toolgun) with
  the op's serve function (`toolact::serve::*`, vr_toolact.cpp's `entries`); the game's own networking replicates
  the result to every client. The host's own console tests and scenarios use `toolact::submitHost` (trusted) or a
  `toolact::HostScope`.
- A new tool: a row in vr_toolgun.cpp's `toolOps` (the actions it submits: a static_assert counts the rows), a new
  `Op` with its serve function in `entries` (counted too), and every change of the game inside a serve function that
  begins with `TOOLACT_SERVES()`. `qvr_checks toolsync` fails a toolgun function that changes the game with neither
  `TOOLACT_SERVES()` nor `TOOLACT_HOST_ONLY("why")`; `vr_toolact_check` checks every tool's actions are served and
  each op crosses the wire whole (`toolact_check: N passed, M failed`).
- Debug: `vr_toolact_stats` (served by op, refused, sent, changes outside an action), `vr_toolact_wire 1` (a local
  seat's actions over the wire too, as a remote client's).
- Listen seats sample the current world through the typed queries in `vr_toolgun_session.hpp`. They submit actions
  synchronously. Console and test fixtures use a separate interface. Both sides build a selection with the same
  `vr_toolgun_choice.cpp` rules, including the creator's ladder and rope settings.
- Armed Humanoid reads a complete map roster from the host. A remote seat holding the tool asks for it with
  `vr_toolact armed` and requests a new weapon preview when the choice changes. Only the requesting connection
  receives service 75. Older hosts ignore the unknown action. The server checks the chosen row and weapon pair
  again on Spawn. The `toolsync` multiplayer test covers a remote shotgun-and-axe grunt and both players' copies.
- A remote client aims at its own copy of the world (the map's hull, its entities' boxes). The Spawn, Remove,
  Physgun, Scale and Joint tools and picking work there (toolsync3): the scale gizmo reads the prop as the client has
  it (`readProp`: its model, the replicated model_scale / model_scale_origin, a rigid body by U_QVR_NOROTATE); a pick
  is a query, the `Pick` action: the server reads the entity and answers the seat (`toolact::reply`: a seat here at
  once, a remote one by a `vr_toolact_reply` server command; an op with a reply has its handler in `entries`, and
  every action carries its seat). The Brush tool needs the host's game: a remote client has no copy of the boxes
  (BRUSH_TOOL.md, "Coop / multiplayer": said when fired).
- A Spawn of a ladder or a rope carries its creator's spawn panel settings (`Action::settings`, flag
  `spawnSettings`: `ladders::toNumbers`, `climbrope::SpawnSettings`): a remote player's are their own, not the host's.
- Every client command has to be on the server's allow list (sv_user.c, clc_stringcmd: `vr_toolact` was not, and
  every remote action was dropped unseen until toolsync3); `qvr_checks toolsync` checks each
  `Cmd_AddCommand_ClientCommand` is. A remote client's freeze (the other trigger while the physgun
  holds) is asked of the server, which freezes a prop and lets anything else go (toolsync2).
- The physgun's ragdoll spring is one per player (box3d `physgunRagdoll*(holder, ...)`, the holder's client slot; a
  RagdollGrab of player -slot): two players drag two ragdolls at once. The seat's hold learns the spring's real target
  (DragStart's `Result::value`, the part's point past the beam's) for its throw and `vr_toolgun_status`.
- Tests: `Misc/quakevr/toolsync_split_test.sh` (`vr_toolsync_split_test`, two splitscreen seats), `mp_test.py toolsync`
  (a remote client); `vr_toolgun_test_aim <x y z | ahead d up | off>`, `vr_toolgun_test_trigger 1|0`,
  `vr_toolgun_seen <ent>` drive and read a seat's toolgun as its hands would.
