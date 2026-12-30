# Making maps for Quake VR with TrenchBroom

For mappers, and for whoever changes the game's entities or its generated maps (current). "QC" below means the game
code, C++ in `Quake/game/` since 2026-11-29.

TrenchBroom has no plugins: Quake VR is a **game configuration** ("Quake VR") with its own **entity definitions**
(`quakevr.fgd`), generated from the game code so that every entity the game can spawn is in TrenchBroom's entity
browser with help, key types, choices and model previews where available. Entities that need optional campaign
assets may use a bounding box or a base-game stand-in. For silver and gold keys, **Key style** selects the preview.
With **Use map theme**, the editor previews the medieval key and the game chooses the model from the map's theme.

## Your steps (the author's)

1. **Close TrenchBroom** (it rewrites `Preferences.json` when it quits).
2. **Install** from your checkout: `powershell -ExecutionPolicy Bypass -File Misc\trenchbroom\install.ps1`
   It refuses to run while TrenchBroom is open, backs up `%APPDATA%\TrenchBroom\Preferences.json`
   (`Preferences.json.<date>.bak`), copies `Misc\trenchbroom\QuakeVR\` to `%APPDATA%\TrenchBroom\games\QuakeVR\`, and
   sets only the four `Games/Quake VR/...` keys (your "Quake" game keeps its settings). It finds by itself:
   - the game path: the Steam Quake with a `quakevr` folder (`C:\Program Files (x86)\Steam\steamapps\common\Quake`);
   - the tools: `C:\OHWorkspace\ericw-tools-2.0.0-alpha11-win64\qbsp.exe`, `vis.exe`, `light.exe` (2.0, not the old
     0.18.1 your Quake game points to);
   - the engine: the `ironwail.exe` of the checkout that `Quake\quakevr` links to.
   It prints what it set. Options: `-Quake <folder>`, `-EricwTools <folder>`, `-Engine <ironwail.exe>`, `-Force`
   (replace compile and engine profiles you have edited). Run it again after pulling a change to the FGD or the config.
3. **Start TrenchBroom**, *New map*, pick **Quake VR** (the headset icon), format **Valve**. If it asks for the game
   path, check *Preferences > Games > Quake VR*: Game Path = the Quake folder above; under *Compilation Tools* qbsp, vis and
   light = the three 2.0 exes. Nothing else to set there.
4. The new map starts with a floor, a player start, the mods **hipnotic, rogue, quakevr** (*Map > Mods*, or the
   worldspawn key `_tb_mod`: the engine layers the mission packs under quakevr the same way) and the Quake VR texture
   WAD (`wad` = `quakevr/wads/quakevr_dev.wad`, relative to the game path). Check in the **console** (the Info panel at the bottom of the window,
   its *Console* tab) that there is no red line: no "Could not load wad", no FGD error, no "Could not get
   entity model".
5. **Entities**: the entity browser (right panel, *Entity* tab) lists them all; the Quake VR ones are
   `func_worldtext_banner` (text boards), `func_weapon_grabbable` (a weapon lying about), `func_weapon_dispenser`,
   `func_enemy_dispenser`, `func_particle_emitter` (point entities despite their names), `vr_dummy` (training dummy)
   and `weapon_shotgun`; `func_button` has the label and command keys. Select one to read its help at the bottom of the
   entity inspector; keys with choices get a drop-down, spawnflags get check boxes.
6. **Open the example**: `quakevr\maps\vrexample.map` (in your checkout; TrenchBroom finds its WAD through the game
   path). Look at the weapon models on the `func_weapon_grabbable`s (change `weapon` and `weaponflags` and the model
   should follow), the ammo boxes (tick "Large box"), the dispensers.
7. **Compile**: *Run > Compile Map*, profile **Quake VR: full (ericw-tools 2.0)** (or **fast** while blocking out). It
   exports the map, runs qbsp, vis and light with Quake VR's settings, and leaves `<map>.bsp`, `.lit` and `.lux` in
   `<Quake>\quakevr\maps` (the checkout's `quakevr\maps`). **Run**: *Run > Launch*, **Quake VR (headset)** or
   **Quake VR (flat screen)**.
8. **Report back**: any red line in TrenchBroom's console panel (with the entity or file it names), any entity whose
   model is missing or wrong, the compile output if a tool fails, and anything that looks wrong in game.

## What is where

| File | What |
|---|---|
| `Misc/trenchbroom/QuakeVR/GameConfig.cfg` | the game ("Quake VR"): TrenchBroom 2026.2's Quake config (version 9) with its own name, icon, FGD and initial maps |
| `Misc/trenchbroom/QuakeVR/quakevr.fgd` | the entity definitions, **generated**: do not edit |
| `Misc/trenchbroom/QuakeVR/initial_valve.map`, `initial_standard.map` | a new map: mods, WAD, floor, player start |
| `Misc/trenchbroom/QuakeVR/CompilationProfiles.cfg`, `GameEngineProfiles.cfg` | profile templates (the installer fills in the engine's path) |
| `Misc/trenchbroom/QuakeVR/Icon.png` | the game list's icon (drawn by `make_assets.py`) |
| `Misc/trenchbroom/fgdgen.py` | generates `quakevr.fgd`; `--check` is the build's check |
| `Misc/trenchbroom/entities.fgd` | the hand-written definitions merged into it (help, types, choices, previews) |
| `Misc/trenchbroom/vendor/Quake.fgd` | TrenchBroom's own Quake.fgd, unchanged: the id entities' base definitions |
| `Misc/trenchbroom/make_assets.py` | draws `Icon.png` and `quakevr/wads/quakevr_dev.wad` |
| `Misc/trenchbroom/install.ps1` | the installer |
| `quakevr/wads/quakevr_dev.wad` | Quake VR's own textures for mapping |
| `Misc/trenchbroom/make_id_wad.py` | makes `quakevr/wads/id_textures.wad` (git-ignored) from your own `id1` paks: every texture of id's maps |
| `quakevr/maps/vrcalibration.map` (`.bsp`, `.lit`, `.lux`) | the VR Calibration room (`Misc/quakevr/make_vrcalibration_map.py`; id's textures) |
| `quakevr/maps/vrtesthall.map` (`.bsp`, `.lit`, `.lux`) | the test hall: the old calibration room's open floor, pool and climbing (`Misc/quakevr/make_vrtesthall_map.py`) |
| `quakevr/maps/vrexample.map` (`.bsp`, `.lit`, `.lux`) | the example map and its compiled files |
| `quakevr/maps/vrclimb.map` (`.bsp`, `.lit`, `.lux`) | the climbing test map (`Misc/quakevr/climb/make_vrclimb_map.py`) |
| `quakevr/maps/vrteleporters.map` (`.bsp`, `.lit`, `.lux`) | the teleporter test map, id's textures (`Misc/quakevr/teleporters/make_vrteleporters_map.py`; archive/ROUND21.md, "Teleporter test map") |
| `quakevr/maps/vrstart.map` (`.bsp`, `.lit`, `.lux`) | the island hub at night (`Misc/quakevr/maps/vrstart_gen.py`, its geometry library `mapgeom.py`; the sky box `make_vs2_sky.py`, `quakevr/gfx/env/vs2night*.png`): below |
| `quakevr/maps/vrtrailer.map` (`.bsp`, `.lit`, `.lux`) | the trailer's opening scene: a bridge across a night lake, the Super Axe on a pedestal, a grunt on the far islet (`Misc/quakevr/maps/vrtrailer_gen.py`, vrstart's parts; QC `vr_trailer.cpp`): below |
| `quakevr/maps/vrtrailer2.map` (`.bsp`, `.lit`, `.lux`) | vrtrailer, shorter (the recording's timing): `vrtrailer_gen.py --variant 2`, below |

## The entities

`quakevr.fgd` has every spawn function of the game code (id's Quake, the mission packs, the other packs Quake VR runs
natively, Quake VR's own; `fgdgen.py --check` prints the count, 458 on 2026-12-22) and the compiler entities
(func_group, func_detail and its ericw-tools variants, func_illusionary_visblocker, misc_external_map). Functions that
look like spawn functions but are not entities have a `//! internal` line in `entities.fgd`, with the reason.

**Quake VR's own:**

| Entity | What | Keys |
|---|---|---|
| `func_worldtext_banner` | a floating text board (a small screen); point entity | `worldtext` (`\n` new line, `$` new page), `worldtext_halign` (left, centre, right), `worldtext_scale` (letters are 8 units x this), `speed` (seconds per letter before the next page: needed with pages; 0.085 reads well), `angle` (the way it faces; it turns round for a reader behind); `{menu:<page title>}` (or `{menu:<title>><row label>}`) in the text shows that VR menu page's path from the main menu as the menus are ("Advanced Settings > Movement > Locomotion"; `vr_menu_path_check` lists them and flags one gone: archive/ROUND21.md, "VR Calibration") |
| `func_weapon_grabbable` | a weapon as a physics object: it drops, settles, is gripped, holstered, thrown, force-grabbed; no ammo | `weapon` (1 hook, 2 axe, 3 Mjolnir, 4 shotgun ... 12 laser cannon, 13 sword, 14 chainsaw: a full tank, 15 a grunt's shotgun, 16 an enforcer's laser rifle: full, of their own ammo, 17 the crowbar), `weaponflags` (1: the lava nailguns, multi launchers, plasma gun, the hell knight's sword) |
| `func_weapon_dispenser` | throws out a new weapon when triggered | `targetname`, `weapon` |
| `func_enemy_dispenser` | spawns a monster when triggered (vrfiringrange's buttons); refuses, with a message, a monster whose game is not installed | `targetname`, `weapon` (0 grunt ... 17 Overlord), `angle` |
| `func_particle_emitter` | smoke, forever | |
| `vr_dummy` | a training dummy (a grunt) that cannot be hurt and shows every hit's damage | `angle` |
| `weapon_shotgun` | the shotgun as a pickup (id's Quake has none) | |
| `weapon_crowbar` | a crowbar lying ready to be picked up (a melee weapon, one hand or two): `func_weapon_grabbable` with weapon 17; QC places one with `VR_Crowbar_Spawn` | `angles` (how it lies before it falls; none: any way) |
| `trigger_vr_health_gate` | a trigger (brush) firing its `target` once the player touches it at full health (his max_health, or `health`); below it `message` is centerprinted every 2 s (vrtutorial's door that opens only at full health) | `target`, `message`, `health` |
| `func_vr_spawner` | makes monsters when used, with teleport fog; fires `target` once every monster of its latest use is dead (waves: chain them with `trigger_counter` and `trigger_relay`). Spawnflags 1 ONE_AT_A_TIME (a use while one lives makes none: `message`), 2 ANGRY (they come for the user at once) | `weapon` (as `func_enemy_dispenser`: 0 grunt, 7 dog, 8 enforcer...), **`vr_spawn_arm`** (with `weapon` 0: the grunt is an armed grunt holding exactly that weapon code, never rolled: 15 its own rifle, 2 an axe, 4 a shotgun... as `monster_vr_grunt`'s `weapon`, -1 fists; unset: the armed-grunt replacement rolls one, `vr_agrunt_repl_*`), `count`, `wait`, `angle`, `target`, `message` |
| `func_vr_target` | a target board (brush) that breaks into splinters when shot, struck or blown up, firing its `target` | `health` (10), `target` |
| `func_vr_restock` | keeps a supply going: every `wait` s, when fewer than `count` of `contents` lie within `distance` of it, a new one here (single player) | `contents` (item_shells, item_spikes, item_rockets, item_cells, item_health, item_key1/2, weapon_shotgun, weapon_supershotgun, weapon_nailgun, weapon_supernailgun, vr_debris_piece, vr_crate), `contentsflags` (its spawnflags), `model` (a rock's or brick's), `count` (1), `distance` (96), `wait` (5; -1: only when used) |
| `info_vr_checkpoint` | where a dead player comes back (single player) instead of the level restarting: taken when he comes within `distance` (96) or when used; the latest taken counts: a new life there (the level's starting items, his keys kept), the level as he left it | `targetname`, `angle`, `distance` |
| `target_vr_music` | when used, the music changes to CD track `sounds` (as worldspawn's: 2-11 are Quake's own), or back to the map's own with `sounds` 0; it plays from the player's own Quake at his music volume, and a saved game keeps it (QC `vr_music_track`; the engine tells a connecting client that track in place of worldspawn's). With `music_folder` (`hipnotic`, `rogue`, `dopa`, `mg1`, `mg3`, `id1`) `sounds` is that campaign's own track (2-15) whatever the game (the engine's number for it: 128 + 16 * the folder's place + the track, vr_music.cpp; QC `campaignmusic`); a player without it: no change at all | `targetname`, `sounds`, `music_folder` |
| `target_vr_message` | `message` floating in the middle of every player's view (at eye level, as VR Calibration's text; not in the wrist's hologram; its first line gold when a blank line follows) for `wait` s (8); a flat screen centre-prints it that long. No new tip shows while it is up. With no `targetname` it starts by itself `delay` s (1) after the map starts | `message`, `wait`, `delay`, `targetname` |

Also: `vr_crate`'s **`contents`** (what it holds instead of the random box: a classname as `func_vr_restock`'s, or
`none`), **`contents_name`** (the targetname given to what it holds: a tip's `target`) and **`target`** (fired as it
breaks); `func_vr_tip`'s **TRIGGERED** flag (8: not shown until its `targetname` is fired, a monster's death or a
crate broken; a saved game keeps it shown) and **GRABBED** flag (16: not shown until a hand takes what it follows, its
`target`; then on it at once, gone with it: the tutorial's keycard, `t2_key_held`, with ANYANGLE and `tip_delay` 0); **OFF** (32: never shown by itself) and **HEADSET** (64: not in
flat-screen play).
A tip let out either way takes over from the tip showing; the one cut short comes back if it was up for less than
`vr_tips_read_time` (3 s). A TRIGGERED tip's `tip_delay` runs from its firing. What a tip is about out of the view:
its screen stays within `vr_tips_keep_angle` (22 degrees) of it, without the cable. A tip about no place (the
tutorial's crouch): ANYANGLE and a `distance` over the lessons it may come up in; it waits until no tip before it in
the map has its turn.

**Climbing (what counts as a ledge).** With Climbing on, a hand takes hold of a ledge (archive/ROUND21.md, "Ledge map"; the
engine finds them when the map loads, `vr_debug_ledges 1` shows them):
- the lip of a walkable top (a drawn face at most about 45 degrees from flat; not sky, not a liquid's surface) with open
  space beyond it and under it, room over it for a hand (8 units), and a **drop of at least 32 units** within 16 units
  out from the lip. A trim or a step under the lip is passed over on the way out (a moulding, the next rung down); a
  wall within 16 units at hand height (2 over the top) means no drop.
- so: ledges, window sills over a drop, beams, rungs (a rung against a wall: its front and its ends), a wall's top.
  Not: floors, stairs (their treads come every 8 to 16 units down), the edge of a step, a sill over a floor within 32.
- clip brushes aren't in the hands' collision and make no ledge of their own, but in a map compiled with `qbsp
  -wrbrushes` (its BRUSHLIST lump says where they are) they take one away: a top whose hold lies inside a clip brush is
  no ledge. So a clip over a wall's trim leaves it to be seen and touched, not climbed (`vrarena`'s walls). Without the
  lump (id's maps, most of ours) clip brushes don't count. `func_illusionary` doesn't count (not solid); sky and liquid
  tops don't.
- brush entities (`func_plat`, `func_train`, `func_door`, `func_wall`...) have their own ledges, which move with them:
  a hand holds on and rides it. A ledge on one only counts where the world (or another brush entity) doesn't fill its
  drop now: a plat level with the floor is no ledge. Rotating brushes don't rotate their ledges (Quake's collision
  doesn't rotate brush models; the mission packs' rotating things collide through `func_movewall` boxes, which move).
- the mantle needs the player's box (32 by 32, 56 tall) to fit on the top: a top at least 3 units deep with the box's
  middle over it, and room above.
- Lowest Ledge (`vr_climb_min_height`, 30 units over the feet) is the player's setting: ledges lower than that aren't
  taken.

**What Quake VR changed in id's entities** (all in their help):
- `func_button`: pressed by a hand or a weapon (vertical ones also by stepping on them); a label (`worldtext`,
  `worldtext_halign`, `worldtext_scale`, drawn on its face); `buttonEffect` 3 runs its `targetname` as a console
  command (the hubs' setting and campaign buttons; end it with `\n`); Honey's "Starts disabled" flag and `items`.
- Weapons, armour, keys, powerups: they float at torso height (`vr_item_float_height`, 26 units) and are taken by hand:
  a weapon by a grip, armour by letting go of it over the torso, keys and runes at a holster. Place them on the floor.
- Ammo and health boxes: physics objects (carried, thrown, nudged, force-grabbed), taken at a holster or by walking
  over them.
- Knights and hell knights always drop their swords (not statues); ogres always drop their chainsaws; grunts their
  shotguns and enforcers their laser rifles.
- **Rocks and bricks** (archive/ROUND21.md, "Rocks and bricks"): at map load, loose rocks and bricks are placed at the foot of
  walls by what the textures are named (grass, dirt, ground, `rock<N>_*`: rocks; `*brick*`, `city2_*`: bricks; the full
  table is in archive/ROUND21.md), clear of doors, lifts, teleporters, triggers, items, monsters and starts, the same places at
  every load. The worldspawn key **`_vr_debris`** (Rocks and bricks) turns them off for a map (`0`) or scales their
  chance (`0.5` half as many places, `2` twice); name your textures so (a grass floor `grass_...`, a brick wall
  `..._brick...`) and they come by themselves. Single player only.
- **Wooden crates** (archive/ROUND21.md, "Wooden crates"): at map load, small and large crates (sometimes two stacked) are
  placed by walls and in corners, clear of every entity, with open floor in front of them (a passage stays passable),
  the same places at every load; they break into light pieces, may hold a small box of ammo or health, and hide the
  player from monsters. The worldspawn key **`_vr_crates`** turns them off for a map (`0`) or scales their chance. Place
  your own with **`vr_crate`** (spawnflag 1: LARGE; `angle`, `skin` 0-2; one placed after another and over it rests on
  it: stack them so). Single player only (placed ones everywhere). `vr_crates_list` names any two placed into each other.
- Monsters and items: Honey's trigger-spawn flags (appear when triggered, teleport fog, angry, several copies with
  `cnt`, remove corpse, silent wake-up...). Items' "Floating" and "Secret" flags only work on Honey's maps and are not
  listed.
- The mission packs' entities come with their help and a note that their models and sounds come from hipnotic or
  rogue; Honey's with a note that Quake VR does not ship Honey's files (`misc_tree`'s model is missing: the map would
  not load without Honey).

## VR scale

- **1 metre = 31.5 units** at the default `vr_world_scale` 1.2 (26.25 units x the scale; the generated maps below were
  measured at 1.25, 32.8 units). The player's collision
  box is Quake's (32 x 32 x 56, the origin 24 units above the floor): corridors and doors as in Quake, but in VR the
  player sees them at real scale, so rooms feel small: give them height (the example's ceiling is at 160, ~4.9 m).
- **Hand reach** is the player's real arm: roughly 0.6-0.7 m (20-23 units) from the body. A hand takes a box, a weapon or
  armour when the fist touches it (`vr_carry_grab_bias` 0 cm). Put buttons and things to grab **16-48 units** above the
  floor (0.5-1.5 m: waist to chest), and within an arm's length of where the player's body can stand (the box's
  edge is 16 units from its centre).
- **Force grab** pulls things from up to `vr_forcegrab_distance` (260 units, ~10 m) away.
- **Pickups float** at `vr_item_float_height` (26 units) above the floor they drop to.
- **Text**: letters are 8 units x `worldtext_scale`: 0.3 (2.4 units, ~7 cm) is readable at arm's length, 0.45 across a
  room. Place boards at eye height (about 50-60 units above the floor) or a little above.
- The **example map** is laid out with these numbers: a 64-unit floor grid (16-unit lines) to judge distances, a
  40-unit barrier with buttons on its face at 8-40, a 32-unit table.

## Textures and id's data

id's textures, models and maps are not distributed: nothing of them is committed. Maps reference them from your own
install (models through the game path and the mods; textures from a WAD you add). A compiled `.bsp` **embeds** its
textures, so a committed `.bsp` must only use textures we may distribute. Hence `quakevr/wads/quakevr_dev.wad`: 14
textures drawn by `Misc/trenchbroom/make_assets.py` (grids at Quake VR's scale, trim, panel, a glowing strip, a
button, water, the calibration spot `qvrc_pad`, and qbsp's clip, skip, trigger, hint and origin), mapped to Quake's palette read from your
`id1/pak0.pak` (the palette itself is not committed; the WAD holds indices). `vrexample.bsp` embeds only these.
A second one, `quakevr/wads/qvr_destruct.wad`, holds the destruction yard's 21 (brick, stone, concrete, steel, wood,
rock, grass, earth, a lamp): drawn by `Misc/quakevr/make_vrdestruct_textures.py` from noise and shapes, none from a game,
so `vrdestruct.bsp` (`Misc/quakevr/make_vrdestruct_map.py --compile`) is committed and shipped. (Since 2026-12-13 the yard itself uses id's textures for all but its concrete and its wooden door, filled in by name: below.) Their names carry the
material the destructible world reads off them (`*brick*`, `*stone*`, `*concrete*`, `*metal*`, `*wood*`, `*rock*`,
`*dirt*`, `*grass*`): use them for a map that is to be broken.
For your own maps you may add id's textures (a WAD of your own, as `C:\OHWorkspace\TrenchBroom\Q.wad`): then the
`.bsp` carries id's textures and should not be committed or shipped. **The one exception** (the author's decision,
round 21): the VR Calibration room, `vrcalibration.bsp`, is built from id's base textures and committed with them.
Its WAD is made from your own paks, never committed: `python Misc/trenchbroom/make_id_wad.py` writes
`quakevr/wads/id_textures.wad` (every texture of id1's maps, git-ignored; the same bytes from the same paks), and the
map's worldspawn names both WADs (`quakevr/wads/id_textures.wad;quakevr/wads/quakevr_dev.wad`).

**id's textures, built from your paks** (`Misc/trenchbroom/make_id_wad.py`): `python Misc/trenchbroom/make_id_wad.py
[--quake <Quake folder>] [--list]` reads every map in `id1`'s paks (and `hipnotic/pak0.pak`, `rogue/pak0.pak` when you
have them), takes each texture they embed (by name: id1's first, then the mission packs') and writes them as they are
(8-bit, their mip levels) to `quakevr/wads/id_textures.wad`: 893 textures, 8.4 MB. The WAD is **git-ignored**: id's
data never enters the repository. A map lists it in its worldspawn `wad` before Quake VR's own
(`quakevr/wads/id_textures.wad;quakevr/wads/quakevr_dev.wad`); qbsp finds both with `-wadpath <checkout>`. The
compiled `.bsp` then embeds id's textures: **the author's decision is that the hub maps may ship so** (vrstart:
`Misc/quakevr/maps/vrstart_gen.py`). Keep that to the maps that need it. `--list` prints each texture, its size and
the map it came from (find names there; TrenchBroom shows them once the WAD is built).

**id's textures by name: a shipped map without id's pictures** (yardmaps, 2026-12-13). A map built with id's textures
need not carry them: `python Misc/quakevr/maps/bsp_strip_textures.py <map.bsp>` zeroes the pixels of every texture that
is not in our own WADs (`--keep <wad>`; default quakevr_dev.wad and qvr_destruct.wad) and leaves its name and size; the
game fills each in at the map's load from the player's own Quake maps (Quake/vr/vr_maptex.cpp: the same name and size in
any map it can load; not found: a plain check and one console line; `vr_maptex` counts them). The tool reports where a
player will find each one: **use only textures of the shareware's pak0** (every install has them, the Quest's too; the
report names any that is only in pak1 or a mission pack) and run the tool after each compile (it changes nothing else:
the .lit, .lux and vis stay). `vrdestruct.bsp` ships so (its generator runs the tool); `Misc/quakevr/maptex_test.sh`.
The hub maps and the tutorial still carry id's textures (they use pak1's and a mission pack's: BACKLOG.md section 8).

The WAD path in the worldspawn is **relative to the game path**: TrenchBroom looks for it there (and beside the map);
the compile profiles pass `-wadpath <game path>` to qbsp. It resolves through `Quake\quakevr` (the link to the
checkout's `quakevr`). `make_assets.py` makes the same bytes every time (fixed seeds).

## Compiling

The profiles (`CompilationProfiles.cfg`) work in `<game path>\<last mod>\maps` (`quakevr\maps`): the `.bsp`, `.lit` and
`.lux` land where the game loads them, and the temporary `<map>-compile.map`, `.prt` and `.json` files are deleted.
**Full**, as for the committed maps (their own, moodier look: no bounced light; with a light grid):

```
qbsp  -nolog -nopercent -wadpath "<Quake>" <map>-compile.map <map>.bsp
vis   -nolog -nopercent <map>.bsp
light -nolog -nopercent -extra4 -dirt -dirtscale 1.5 -dirtdepth 96 -lit -lux -lightgrid -lightgrid_dist 64 64 64 <map>.bsp
```

qbsp compiles liquids see-through by default (`-transwater`), so vis leaves water see-through; the engine loads the
`.lit` (colour), the `.lux` (light directions, `vr_deluxemap`) and the light grid. **Fast** skips vis and uses plain
`light -lit -lux`. Keep entity values under 127 characters (qbsp warns; split long banner texts).

To rebuild the example from the checkout (what was committed):
`cd quakevr\maps`, copy `vrexample.map` to `vrexample-compile.map`, run the three commands with
`-wadpath <checkout>` (the WAD path is relative to a folder that has `quakevr\`), delete the temporary files.

## Weather

Rain, wind, wet ground and storms are not entities: each map's line in `quakevr/data/weather.txt` says them, so any map can have
them without being compiled again. Easiest in the game: `vr_weatherstudio` (flat screen; Debug menu > Weather Studio)
has a slider for each key, shows what is sheltered, and writes the line with Save for This Map or Save for the Campaign.

    <campaign> <map or *> <key> <value> ...

- **campaign**: its game folder (`id1`, `hipnotic`, `ad`...; `quakevr` for Quake VR's own maps). **map**: without
  `.bsp`; `*` is every map of the campaign, and a map's own line wins over it.
- `rain` 1 is a light rain, 3 a downpour, 0 none. `length`, `speed`, `size`, `splash`, `sound`, `drops` (single drops
  heard): times the usual.
- `angle`: degrees off straight down. `winddir`: degrees, the way it blows to. `wind`: the steady wind in the grass, the
  moss, the trees and the motes, times the player's own.
- `gust`, 0 to 1: how strong its gusts of wind are (0, or left out: none). Each bends the grass, the moss, the trees, the
  dust and the rain the same way as it passes over the field, and is heard. `gustmin`, `gustmax`: the fewest and the most
  seconds between two (6 and 16). `gustlength`: how many seconds one lasts, about (5). `gustturn`: how many degrees off
  `winddir` one may blow (25). `windsound`: how loud the wind is heard, times the usual (0: silent), with rain or without.
- `wet`, `puddles`, 0 to 1: how wet what the rain can reach looks, with rain or without. `wet` is an even film;
  `puddles` is how high water stands in the ground's relief, fitted to each texture as it loads: 0 dry, about 0.6 the
  best mix of wet and dry, 1 flooded. A texture that gets too much or too little: Puddles in `vr_texstudio`.
- `wetdark`, 0 to 0.95: how much darker stone and wood get where they are wet. `wetlights`, 0 to 4: how strongly
  lights lie on wet ground. Left out: the tunables `vr_rain_wet_dark` and `vr_rain_wet_lights`.
- `lightning`, 0 to 1: a storm, and how strongly its flashes light up the sky and what lies under it (0, or left out: no
  storm, no thunder). `flashmin`, `flashmax`: the fewest and the most seconds from one strike to the next (14 and 45; 3 at
  the least). `strikenear`, `strikefar`: how many km off they are (1 and 5): the farther, the dimmer, and the thunder comes
  3 seconds later for each km; under 0.9 km it is a hard crack, over 2.6 a dull rumble. `bolts`, 0 to 1: how many of them
  show a bolt in the sky (0.5). `thunder`: how loud it is, times the usual (0: silent). A strike never hits anything.
- A key left out is as usual. A map without a line (and without its campaign's) is exactly as before.

**Random weather** (Options > Display and Graphics > **Weather Effects**, `vr_rain`): Authored + Random (1, the default)
gives a map its line, and a map without one random weather; Authored Only (2) only the lines; Always Random (3) ignores
the file; Off (0) no rain, wet ground or storm (a map's own wind still blows). The kinds are in
`quakevr/data/weather_random.txt`: clear (a third of the time), damp, windy, drizzle, rain, storm and downpour, each a
chance and a range for each key, with the keys above. A map draws one from its name and the server's seed
(`vr_weather_seed`: the map content seed of `vr_srvrandom.hpp`, the crates' and barrels', a server rule its guests
get): the same seed and map give everyone in the game the same weather, at every load; in a run the seed is the run's.
A player's own Weather Effects choice is his (Off turns it off for him alone). `vr_weather` says which kind was drawn;
the Weather Studio's Save keeps a drawn one as the map's own line. In a test session (`vr_backend mock`) without a map
seed (`vr_map_seed`), Authored + Random draws none.

**Trees that sway.** The cut-out (`{`) faces of a brush entity (func_illusionary, func_wall...) whose texture has bough,
twig, branch, leaf, leaves, fern or foliage in its name sway in the map's wind. Give each bough a texture placement of its own:
the faces that share one swing as one, about the vertex nearest the bottom edge of the picture (its foot, at the trunk).
Trunks, and any face of the world itself, stand still. The baked shadows stay where they are. Not on the Quest.

**What stops the rain.** A map of what is open to the sky is made at load, along the rain's slant, in cells of 8 units;
only sky brushes let rain in. So a room needs a real ceiling, and a hole under 8 units wide may be missed. Brush
entities count where they rest (a moving door lets rain in once it has stopped), and a carved or broken roof is worked
out again within a few frames. A gust slants the rain further, but it still falls only where this map says it can. Monsters, players and crates don't stop it.

**Things in the rain.** Players, weapons, monsters and props the rain falls on get wet and drip after some seconds, and
dry soon under a roof. No key: the tunables `vr_drips_rain`, `vr_drips_rain_time`, `vr_drips_rain_dry`.

**What lightning lights.** The sky, and what the rain's map says lies open to it (so a room needs a real ceiling here too);
in a room only what the sky reaches. Everyone in a game sees the same strikes. Players can make the flashes soft or turn
them off (Lightning Flashes, beside Rain): never hide anything a player needs in the dark between two of them.

**Not in it:** grass and moss don't get the wet look; the Quest has the rain at half the drops, no wet ground, and
lightning on the sky, the rain and the models only, not on the ground and the walls.

## Adding an entity

1. Write its spawn function in the game code ([QUAKEC_MIGRATION.md](QUAKEC_MIGRATION.md) section 3.4). Give it a
   `/*QUAKED name (r g b) (mins) (maxs) FLAG1 FLAG2 ... help */` comment (`?` in place of the sizes for a brush entity):
   colour, size, flags and help come from it. The generator needs this comment to discover a native C++ spawn
   function without a QuakeC line marker, such as `weapon_drill`.
2. If it has no QUAKED comment, or to do better (key types, choices, a model preview, better help), add a definition to
   `Misc/trenchbroom/entities.fgd` (FGD syntax; it is merged into the generated one, key by key). A model preview
   that depends on keys uses TrenchBroom's expression language: `&&` and `||` take Booleans only, so test a bit as
   `(spawnflags & 1) == 1`, a key as `weapon == "6"` (keys are strings; unset keys are null).
3. `python Misc/trenchbroom/fgdgen.py` regenerates `quakevr.fgd`; `--report` lists the keys spawn functions read that
   no definition documents; `--verify-models <Quake folder>` checks every model path in the paks and folders.
4. Run `install.ps1` again (TrenchBroom closed).

**The check.** `Windows/package-quakevr.ps1` and the source checks (`qvr_checks fgd`; there it only warns) run
`fgdgen.py --check`. It fails when
a spawn function has no definition, when `quakevr.fgd` lacks an entity or has one the game code no longer spawns, when a
definition in `entities.fgd` names no spawn function, and when the FGD or the game config is broken: classes defined
twice, unknown base classes, missing help, repeated keys, spawnflags that are not single bits, and every `model()`
expression evaluated the way TrenchBroom does (types included) for each value of the keys it reads (unset, each
choice, the default, each spawnflag, pairs, all). It only warns when `quakevr.fgd` is merely out of date (help or keys
changed): run the generator then.

A spawn function is a `void()` function that is not a frame function and has a QUAKED comment, or whose name has a
map entity's prefix (`info_`, `item_`, `weapon_`, `monster_`, `func_`, `trigger_`, `light`, `misc_`, `path_`,
`ambient_`, `trap_`, `vr_`...), is never used as a value (think, touch, use...) and has no helper suffix (`_think`,
`_use`...). A helper that still looks like one goes in `entities.fgd` as `//! internal <name> <reason>`.

## Adding an arena map

1. Name it in `arenaMapNames` (`Quake/vr/vr_arenawaves.cpp`): the one list. C++ asks `arenawaves::isArenaMap`, QC
   `isarenamap(mapname)`; the waves, the editor's map list and everything off `VR_ARENA_On` follow. A map named only in the
   editor's assignments, or with `vr_arena 1`, runs the waves too.
2. Place its points: `info_arena_spawn`, `info_arena_item`, `info_arena_nav`.
3. Place its boards: `info_arena_banner` (origin the middle of the face, `angle` the way it faces, `worldtext_scale`:
   units a pixel of its 250 x 40 face, default 2.2: 550 x 88, 566 x 104 with its bezel, 5.6 x the scale deep). They need
   nothing else: the engine lays their numbers out with the wrist gadget's screen code (`vr_gadget_panel.inc`).
4. A menu row for it, if players should reach it from the menus.

## vrstart: the island hub (a generated map)

`quakevr/maps/vrstart.map` is written by `Misc/quakevr/maps/vrstart_gen.py`: **edit the script, not the .map** (it
rewrites it). The .map opens in TrenchBroom (Valve format; each part a group: the terrain's three func_detail groups,
each structure a func_detail, and the things spread over the map, pines, boulders, torch posts, crystals,
func_details by 768-unit tile; ropes and brackets func_detail_illusionary, the pines' boughs func_illusionary, not solid; the barrels `vr_barrel` physics
props; the structural world is only the sealing box, the water and upright hint planes every 512 units, `HINT_STEP`:
they are there for qbsp's tree, not for vis. Without them the tree starts with the detail brushes' planes, each of
which cuts every face it meets across the whole map: an open map made of detail wants some)
for looking, measuring and trying things; carry what you keep back into the script.

```
python Misc/trenchbroom/make_id_wad.py                 # once: id's textures from your paks (git-ignored WAD)
python Misc/quakevr/maps/vrstart_gen.py               # the .map (about 10 s)
python Misc/quakevr/maps/vrstart_gen.py --compile --preset fast    # iterating: vis -fast, plain light (~1.5 min)
python Misc/quakevr/maps/vrstart_gen.py --compile     # the shipped build (preset final: full vis, light -extra4
                                                       #   -dirt -bounce, the light grid): ~8 min
python Misc/quakevr/maps/vrstart_gen.py --compile --check 1000000  # and the hole test over the result
python Misc/quakevr/maps/bsp_holes.py quakevr/maps/vrstart.bsp --rays 300000   # the hole test alone, any BSP
python Misc/quakevr/maps/map_framed.py quakevr/maps/vrstart.map   # framed pictures (lanterns, targets, buttons) whole?
python Misc/quakevr/maps/make_vs2_sky.py --hub         # the sky box (quakevr/gfx/env/vs2hub*.png, committed)
python Misc/quakevr/make_hubground_textures.py         # the ground and the lake (qvr_hubground.wad and materials)
python Misc/quakevr/make_hubpine_textures.py           # the pines' bark, needles and boughs (qvr_hubpine.wad)
```

**Compiling**: qbsp is **ericw-tools 0.18.1's** (`-bsp2 -splitturb`; `--qbsp`), vis and light 2.0's (the author's
decision). 2.0-alpha11's qbsp makes faces from its BSP's portals and fills through them; on this map, even with the
geometry cleaned up for it (below), a few portals failed in every build: missing faces and air made solid, 0-9 holes in
600,000 rays and moving with any edit. 0.18.1's makes faces by CSG: 0 holes in a million rays. `-splitturb` cuts the
water's faces to lightmap size and leaves them lit (no patch needed). The presets (`--preset`, `--help`): **fast**
(vis -fast; light -lit -lux and a 128-unit light grid: no ambient occlusion, bounce or extra samples) and **final**
(full vis; light -extra4 -dirt -dirtscale 1.5 -dirtdepth 96 -bounce -lit -lux -lightgrid 64). The shipped .bsp is a
final build. `bsp_splice.py` (hull 0 from one compile, the clipping hulls from another) is from the 2.0 attempt, unused.

**What the geometry avoids** (kept from the 2.0 attempt: fewer brushes, and 2.0 could be tried again; 2.0 makes faces from portals: a portal whose brush side it
can't find gets none, "N sides not found"; a sliver thinner than its epsilons breaks its portals): no two faces nearly
but not exactly coplanar, no corner a fraction of a unit through another brush's face, no nearly straight runs of
terrain edges. The generator ensures it (`mapgeom.py`): `terrain_mesh` (neighbouring tops exactly coplanar or at least
1.5 degrees / a unit apart, corners moved onto each other's planes, the island's walkable ground left as it is; tops
within 0.6 degrees of level made level; corners near the water's surface put on it, the clearance 4 units across the
slope); `unbend` (the terrain's points moved off nearly straight lines of edges); `hull` (a brush's faces within 3
degrees of each other merged, faces within 1.5 degrees of an axis turned to it, corners within 1.5 units of the ground
or the water's surface moved clear of it); pines' cones end inside the cone above (they shared a tip); boulders' flat
undersides buried 4 units; ropes in two pieces. Exactly coplanar terrain triangles of one texture are merged into convex
prisms. Neighbouring tops under 0.1 units apart are made exactly coplanar even at the walkable ground's pinned corners
(`terrain_mesh`'s `tiny`): 0.18.1's qbsp puts one of such a pair on the other's plane and lists only the other in its
leaves, so the first is never drawn (2026-10-09: a terrain triangle by the pines on the hill above the firing range,
0.004 units off its neighbour's plane). Check a build with `--check` (or `bsp_holes.py`; a compile always runs its
face list check): rays from random open points; a hit where the contents change with no face there is a hole, and so
is one whose face no leaf the ray's start can see (by vis) lists; and every world face must be listed by a leaf
("unlisted faces": exact, the whole map, a second). A compile stops when qbsp finds a texture missing (no
`id_textures.wad`: `make_id_wad.py`; the faces would be checkerboards).

- **Layout** (x east, y north, the water's surface at z 0): a lake 8000 units across ringed by cliffs and mountains,
  the island in its middle (about 3100 x 2200), and the path from the south-west: the pier (the player's start) ->
  the arrival beach (welcome board, PLAY TUTORIAL and VR CALIBRATION buttons, a campfire; VR CALIBRATION's label starts `{vronly}`: greyed
  and not pressable on a flat screen, vr_msgtokens.hpp) -> a staircase up the bank ->
  the campaign terrace (six lecterns, the teleporter) -> a bridge over the ravine -> the settings pavilion (four menu
  panels, `func_vr_worldui`: `SETTINGS_PANELS`) -> a staircase down -> the firing range (guns and
  ammunition on the benches; boards, crates, a dummy, an explosive box, rocks on a shelf) -> the shore path -> the
  lookout tower (a ladder of rungs at vrclimb's heights; a diving board over deep water). The places are dicts at the
  top of the script (`PIER`, `TERRACE`, `GATE`, `BRIDGE`, `PAVILION`, `RANGE`, `TOWER`, `STAIR1`, `STAIR2`).
- **Terrain**: a height function (the island's coast spline, hills, the flattened places and paths, the ravine, the
  lake's floor, the cliffs' ring), sampled on a jittered lattice (64 units on the island, 128-512 further out) plus
  the places' and paths' outlines, simplified away from the island (`simplify_points`: a point is left out where the
  surface without it is within 3 units on the lake's floor, 2 on the cliffs, 6 on the mountains), triangulated
  (Delaunay, exact integer arithmetic), cleaned for qbsp (above) and built as convex prisms down to z -1024 (the tops
  written as exact reals, 6 decimals). Textures by slope and height: rock5_2/rock3_8 on
  slopes over 44 degrees, grass1_1/ground1_2 on the island,
  qvr_hubdirt on the paths, rock3_2 on the beach, ground1_5 under water.
- **Light and ground** (hubmood): the moon stands over the lake, left of the arch as the terrace sees it (`MOON_LIGHT`,
  the sky box's `HUB_MOON_MANGLE` the same), a fainter light from the other side (`_sun2`) keeping the cliffs behind it
  readable; fires in tight pools (`BRAZIER`, `TORCH`); faint lights before every carved name; the terrace paved in three
  textures of one stone: worn flags, a border of setts, a way of dressed slabs to the arch and the bridge. They are dry
  stone, drawn to stand beside wswamp2_1 (its relief's slopes, near-black joints: `textures_quetoo/qvr_hub*`).
  Worldspawn `_qvr_moon` `"<yaw> <height>"`: the water's glints run towards a moon standing there (any map).
- **Campaigns**: the lecterns (two rows of three either side of the way to the gate: id's Quake, Scourge of
  Armagon and Dissolution of Eternity on the left, the rerelease's Dimension of the Past, Dimension of the Machine and
  Dawn of the Machine on the right; `LECTERNS_X`) run `vr_activestartpaknameidx 0` to `5` (the teleporter, a
  `trigger_changelevel` to `start` without intermission, starts that one; ARENA MODE's runs `vr_activestartpaknameidx 100`, `VR_HUB_ARENA`: the teleporter starts the arena and
  the Next Run panel shows its choices). A ray of light stands on the chosen lectern, up to the sky: an `info_null` on each one's top,
  `_vr_choice` its number and `_vr_mark` `ray` (vr_hubmark.hpp). Its button stays in, glowing yellow, until another is chosen
  (a `func_button` whose command starts `vr_activestartpaknameidx `: buttons.cpp `VR_Buttons_ChoiceFrame`) (the labels:
  QC buttons.cpp `button_campaign_unavailable` adds "(unavailable)" without the campaign's data). 3, 4 and 5 have game
  folders of their own: at a hub the teleporter's changelevel runs `vr_campaign_select dopa`, `mg1` or `mg3` instead
  (`VR_CanChangeCampaignMap`), which starts e5start or the campaign's start; one left over anywhere else is ignored.
- **The hub**: it is `vrstart`, the hub VR starts in and the menus' VR Hub returns to (`VR_HubMap`).
- **Checks**: `vr_menu_path_check maps/vrstart.map` (the boards' `{menu:...}` names: 4 found, 0 missing).

## vrtrailer: the trailer's opening scene (a generated map)

`quakevr/maps/vrtrailer.map` is written by `Misc/quakevr/maps/vrtrailer_gen.py` (**edit the script, not the .map**). It
is a much smaller vrstart made of vrstart_gen.py's parts (imported: its planks, logs, railings, ropes, boulders, pines,
torches, braziers, lanterns, materials, water, sky box, moonlight and fog; its cliff ring and mountains at 1/1.75 scale)
and compiled as vrstart is (qbsp 0.18.1, vis and light 2.0, `--preset fast|final`, `--check RAYS`; worldspawn
`_qvr_prelit 1`). For recording the trailer's first shot in VR: the player looks round, walks across the bridge, takes
the Super Axe from its pedestal, creeps up behind the grunt and beheads him with a two-handed swing.

```
python Misc/quakevr/maps/vrtrailer_gen.py                              # the .map (about 6 s)
python Misc/quakevr/maps/vrtrailer_gen.py --compile --preset fast      # iterating (~45 s)
python Misc/quakevr/maps/vrtrailer_gen.py --compile --check 1000000    # the shipped build (final) and the hole test
bash Misc/quakevr/vrtrailer_test.sh <agent> ["vr_ai_enhanced 0"]       # the headless take (below)
```

- **Layout** (x east, y north, the water at z 0, 32.8 units a metre; the box 5120 across, sky to 1600): a lake ringed
  by cliffs (1700-2100 out) and mountains; a south islet and a north islet, their shores crossing the bridge's line at
  y -440 and 440; the bridge along x = 0 from y -470 to 470, deck at z 40 (1.2 m over the water), 96 wide, railings
  38 high, widening half way to a landing (208 x 144) with the pedestal in its middle. **Player start** (0, -444, 66),
  facing north (yaw 90), at the bridge's south end. **Pedestal**: top at z 73 (33 units, 1.0 m over the deck), the Super
  Axe across it (func_weapon_grabbable weapon 18, spawnflags 3: lies as placed, "angles" `0 90 90`, its handle along x;
  taken by its handle wherever the hand closes on it). **Grunt** (monster_army, `vr_oblivious 1`) at (0, 760, 64)
  facing north (yaw 90), the water ~110 units ahead of him, his back to the bridge. Nothing else: no tips, no boards, no
  ambient sounds, no other monsters or items.
- **vrtrailer2** (`--variant 2`, the same scene for the recording's timing; `VARIANTS` in the script): the bridge's
  first half (start to pedestal) 25% shorter, its second half (pedestal to land) 50%, the north islet 30% smaller (all
  on it scaled about its centre): deck y -352..235, start (0, -326, 66), grunt (0, 429, 60) with ~77 units of water
  ahead, torch pillars' pairs at y -180, 0, 180. `--variant 1` (the default) writes vrtrailer.map unchanged.
- **The scene** (`info_vr_trailer`, QC `vr_trailer.cpp`): recording mode on while the map is loaded
  (`vr_recording_clean_map 1`, set at every map load: 0 elsewhere): no tips, no wrist-gadget messages (log and
  hologram), no head-locked text, in the headset too (Body and Display > Recording (Window View) > Recording Mode is the
  player's own switch, `vr_recording_clean`). The player starts empty-handed (no weapons in hands, holsters or
  inventory). `vr_trailer_reset 1` (Debug > Tests > Reset Trailer Scene) puts it back for a retake: the grunt again
  where he stood (his body, head, gibs, gun and backpack taken away), the Super Axe on its pedestal (out of your hands
  and holsters), you at the start facing along the bridge, health 100. `vr_trailer_log 1` prints the grunt's state and
  the axe's and your places four times a second.
- **The grunt is oblivious until hurt** (`vr_oblivious`, any monster): FindTarget never sees anyone, no shove, and the
  stealth AI leaves him out (`VR_Stealth_Applies`: no meter, noise, footsteps, touch, bodies, beams); the first damage
  clears it (T_Damage). A beheading cut on him always kills (`VR_Trailer_Take`: the blow's damage raised to his health
  when it is armed to behead), so the cut that beheads never leaves him alive. What beheads is decapitation's own rule
  (vr_decap.cpp): the Super Axe's head (not its handle) swung across his head's sphere (3 forward, 23 up of his origin,
  7.2 + 3.5 round: z 77-98 here) at `vr_decap_speed` or more, held by its handle (a weapon carried by a hotspot never
  beheads: hence spawnflag 2). A swing at his shoulders (lower) kills him without beheading.
- **The headless take** (`Misc/quakevr/vrtrailer_test.sh`; the swing `Misc/quakevr/vrtrailer_swing.py` ->
  `vrtrailer_swing.mock`): walk (the stick) to the pedestal, the main fist onto the axe, grip: taken by its handle; walk
  on to 30 units behind the grunt (he stays idle, oblivious, stealth state 0 at every log line); the off hand onto the
  handle, grip (two hands); the swing right to left at his head (hands 0.40 m under the eye, 0.62 m out half way):
  "monster_army beheaded by player (a slash at ~20 m/s)", dead; then the reset: a living oblivious grunt, the axe on its
  pedestal, the player at the start. 9/9 checks, 3 runs out of 3, and with `vr_ai_enhanced 0`.

**Lighting** (for anything lit to match, e.g. the trailer's flying head; directions with x east, y north, z up):

| Light | Where | Value |
|---|---|---|
| Moon (sun 1) | `_sunlight_mangle 240 -30 0`: the light travels towards yaw 240, 30 degrees down; **the moon is at yaw 60 (north-north-east), 30 degrees up**: unit vector to it (0.433, 0.750, 0.500). Seen from the bridge (facing north) 30 degrees right of ahead and 30 up (the sky box `vs2night` has its disc there) | `_sunlight 230`, colour `0.62 0.72 1.0` (cold blue-white) |
| Sky fill (sun 2) | the dome | `_sunlight2 75`, colour `0.30 0.38 0.62` |
| Ambient (minlight) | everywhere | `light 14`, `_minlight_color 0.55 0.62 1` (dim blue) |
| Torch pillars' flames, 6 | `light_flame_large_yellow` at (+-168, -300 / 0 / 300, 146): 106 over the deck, 168 either side of the bridge's middle | `light 300`, `_color 1 0.55 0.25` (orange), `wait 0.9` |
| Bridge-end torches, 4 | `light_torch_small_walltorch` at (+-50, -450, 96) and (+-50, 450, 96) | `light 230`, `_color 1 0.6 0.28`, `wait 1.1` |
| Grunt's torch post | (-111, 695, 94): behind him on his left, 135 units off, facing him (yaw 30) | `light 230`, `_color 1 0.6 0.28`, `wait 1.1` |
| Start's torch post | (101, -555, 94), behind the start | `light 230`, `_color 1 0.6 0.28`, `wait 1.1` |
| Pedestal's lanterns, 2 | `light` at (+-68, 62, 82), under lanterns on posts at the landing's far corners | `light 170`, `_color 1 0.75 0.45`, `wait 0.8` |

Every fire and lamp has `_dirt -1` (no ambient occlusion). The final build adds `-bounce` (`_bounce 1`) and `-dirt
-dirtscale 1.5 -dirtdepth 96` (vrstart's). **Fog** `0.035 0.045 0.055 0.08`: density 0.035, colour (0.045, 0.055, 0.08)
(near-black blue). **So at the grunt**: lit from behind-left by warm orange (his torch post, and the bridge-end
torches 300 units back), his front and right side rimmed by the cold blue moon from ahead-right and above; the water
and mountains behind him near black. Reference shots (the mock headset; `-Out` composes them):

```
bash <kit>/run.sh <agent> -Out vrtrailer_sheet.png -Script "map vrtrailer;wait90;setpos 0 -444 64 0 78 0;vr_mock_look -14 0;wait10;screenshot;setpos 0 -110 64 0 90 0;vr_mock_look 12 0;wait10;screenshot;noclip;setpos 0 -42 82 0 90 0;vr_mock_look 42 0;wait10;screenshot;noclip;setpos 0 260 64 0 85 0;vr_mock_look -4 0;wait10;screenshot;setpos 0 690 64 0 90 0;vr_mock_look 4 0;wait10;screenshot;setpos 0 640 64 0 72 0;vr_mock_look -16 0;wait10;screenshot;toggleconsole;quit"
```

(the start, looking north-north-east up to the moon; the landing and the pedestal; the Super Axe on it from above; the
bridge's north end and the grunt; behind the grunt, 70 units back; behind him looking up to the moon.)

**Checks** (2026-10-08, the final build): `--check 1000000`: 0 holes; qbsp, vis and light without warnings (the
terrain's lattice seed, `TERRAIN_SEED` 6: seeds 5 and 7 gave a clip hull's fill warning, 8 six portal ones); 6552
brushes, the .bsp 7.2 MB (vrstart's 17.7). Map load (`vr_startup_times`, `--exclusive`): 1016 ms as the first map of a
start, 180 ms again, 313 ms after vrstart (vrstart's 989).

### Not built: taking the headset off

A trailer (the author's idea, 2026-11-19; once flat play is fully polished). It opens in VR; the player lifts both hands to their
face as if taking the headset off; cut to an in-game room with a desk and a computer; Ranger sits down and starts playing
the flat-screen version. Three in-engine shots joined in Resolve:

1. A VR take: the hands fill the view, cut on black (optional: a fade when both hands are within ~15 cm of the head).
2. A small generated map (desk, chair, monitor, lamp). The monitor's face is fullbright green, replaced in Resolve by flat
   gameplay.
3. Ranger as a scripted actor (the body drawn for bots, along path_corners), filmed by a scripted camera from behind so the
   chair hides the legs (player.mdl has no sit), then a push into the monitor and a cross-fade to a real flat take.

## vrtutorial: the tutorial (a generated map)

`quakevr/maps/vrtutorial.map` is written by `Misc/quakevr/maps/vrtutorial_gen.py` (**edit the script, not the .map**;
its geometry helpers are `mapgeom.py`'s). A military base by day: 14 lessons and an arena, then a teleporter to the hub.
It is the tutorial (the main menu's and the hub's VR TUTORIAL, and a new install's first start: below). It was `vrtutorial2` until
2026-10-09, when it replaced the old tutorial (removed) under its name. Its worldspawn's `_vr_tips_reset_on_start` 1 shows
every tip again in each play of it: every start of the map (`map vrtutorial`, the hub's and the menu's VR TUTORIAL, a new
game into it, `restart`, a changelevel into it) forgets its tips in `tips_seen.txt` (`vrtutorial:...`), and within the
play each shows once; loading a saved game of it keeps the tips that play has shown. (Any map can set it; the engine
reads it, as QC never sees `_` keys. `_vr_tips_repeat` 1 instead shows every tip each time the player comes near it.)

```
python Misc/trenchbroom/make_id_wad.py                    # once: id's textures (git-ignored WAD)
python Misc/quakevr/maps/make_day_sky.py                   # the day sky box (quakevr/gfx/env/qvrday*.png, committed)
python Misc/quakevr/maps/vrtutorial_gen.py                # the .map (under a second)
python Misc/quakevr/maps/vrtutorial_gen.py --compile --preset fast          # iterating
python Misc/quakevr/maps/vrtutorial_gen.py --compile --check 1000000        # the shipped build (final), the hole test
```

**How it is built.** The rooms, halls, doorways, pools and shafts are boxes of air (`Air`); the structural world is
their shells (each box grown by the walls' 16 on every side, a side left open where a curved hall joins) minus every
air box, cut into disjoint boxes and at the walls' bands' heights (`carve()`). A face's texture is the style of the air
in front of it: floor, ceiling (or sky), the wall's band (skirting 0-16, panel 16-144, rail 144-160, upper wall), a
doorway's jambs and lintel, a pool's tiles. Textures are laid with Valve 220 axes from the room's corners; rooms are
multiples of 128 (the panels), doorways 128 wide on the panels' grid: panels, tiles and trims fit their faces. The
bending hall is annular sectors (`arc_hall`), its walls banded too, the texture running on round the curve. Fittings are
func_detail (door frames, lamps, corner columns and crown mouldings, skylights' frames and grilles, pipes, railings,
ladders, tables, bars); the painted arrows func_detail_illusionary sheets (`{qvr_arrow`, quakevr_dev.wad). qbsp is
ericw-tools 0.18.1's (`-bsp2`), vis and light 2.0's, with vrstart's presets. The worldspawn has `_qvr_prelit 1` (the
in-game relight skips it), `worldtype 2` (keycards), `sky qvrday` (`make_day_sky.py`: the sun where `_sunlight_mangle`
puts it).

**The lessons** (x east, y north; floors at z 0, 256 and -144):

| | Rooms | What it teaches | Its gate |
|---|---|---|---|
| 1 | room1, the bending hall | moving, turning (a board, floor arrows, two curves) | none |
| 2 | room2a, room2b | buttons (hand, held thing, body, thrown thing); the moving and turning settings (two menu panels on the north wall; the south wall bare) | a door opened by its button |
| 3 | room3 (a courtyard) | jumping, climbing (a ladder), a ledge caught at a jump's top | barriers 32 and 40 high, a 144 block with rungs, a wall 112 higher; a CLIMBING button if it is off |
| 4 | room4a, 4b, 4c | swimming (a SWIMMING button), falling | a passage under water (down, round a corner, up); a hole to the floor below (400: 5 damage) |
| 5 | room5 | healing, grabbing, force grabbing, collecting | a door that opens only at full health (`trigger_vr_health_gate`) |
| 6 | room6 | melee | the one crate, small, holding the keycard (`vr_crate` contents `item_key1`, `vr_hpscale` 0.7: 70% of a crate's health); the keycard door, a blue keycard sign (`key01_1`) either side |
| 7 | room7 | a fist fight, the enemy's rifle; grabbing, shoving and parrying (two boards by the way out) | a grunt from the alcove (`func_vr_spawner`; ANOTHER ENEMY makes one more); three shootable buttons |
| 8 | room8 | the shotgun, hand reloading, holsters and their chains, two hands; weapon settings | ten target boards (`func_vr_target`): more shots than a load |
| 9 | room9v, room9 | the flashlight (taking it, switching it, flipping it, clipping it to a gun, the head torch) | a dark serpentine with blocks to jump and one (48) to climb |
| 10 | room10 (a courtyard) | throwing; rockets, the grenade pouch | a button behind bars, pressed by a thrown rock |
| 11 | room11a, 11b | fire (wall torches, burning crates; you burn too); lava nails | a passage stacked with crates to burn |
| 12 | room12b | blades: a sword, a dagger, an axe on a table (restocked); cutting and stabbing a training dummy (`vr_dummy`), the reverse grip; bayonets: a second table (east wall) with a shotgun, a nailgun, two bayonets, two daggers and a board on putting them on and taking them off | an axe thrown into a button high on the wall (a thrown thing presses it) |
| 13 | room13 | bash and shove, disarming, batting and catching: an armed grunt with an axe (`func_vr_spawner`'s `vr_spawn_arm`) comes over a bridge across a deadly pit (`trigger_hurt`); SPIKE and GRENADE buttons (`trap_vr_shooter`) fire at the player | the grunt dead (shoved off or beaten) |
| 14 | room14 | ropes: a rope and a chain (`vr_rope`, `vr_chain`) over a 192-deep pit (a ladder back up its near wall); armour (`item_armor1`, restocked) past it | the pit |
| 15 | room12 (a courtyard) | an arena (its checkpoint, in hall_15 before its door, has the SAVE flag: a death in the arena loads the save made there): the door shuts, a countdown, three waves (grunts, dogs, enforcers) | the waves (`func_vr_spawner`s, `trigger_counter`s); then the teleporter to `vrstart` |

Everything a gate uses has a supply that comes back (`func_vr_restock`: health, shells, nails, rockets, rocks and bricks,
the shotgun, the nailgun); a player who dies comes back at the lesson's checkpoint (`info_vr_checkpoint`), his keycard
kept. He starts with no weapon, armour or shells and 100 health (client.cpp's tutorial parms). Music (Quake's CD tracks
from the player's own install; `MUSIC`, `MUSIC_ARENA` in the generator): 3 through the lessons, Scourge of Armagon's
track 4 ("Ranger Infiltration", `MUSIC_ARENA_FOLDER`; none in the player's Quake: 3 plays on) from the arena's door
shutting until it is cleared (`target_vr_music`); a welcome in the middle of the view for 8 s at the start
(`target_vr_message`; the tips wait). The calibration room plays 6 (`make_vrcalibration_map.py`'s `MUSIC`).

**The start flow**: `vr_tutorial_started` (archived; 0 in a new install's config, 1 in any config from before
vr_cfg_version 103) sends `vr_startgame` (and the first calibration's way out: QC changelevel_touch) to `skill 0; map
vrtutorial`; the map sets it to 1 as it loads, so the hub is where VR starts from then on. The hub's and the main
menu's VR TUTORIAL run `skill 0; map vrtutorial` too (vrstart.bsp's entity lump edited in place with
`bsp_set_entities.py`; `vrstart_gen.py` says the same).

**Tests**: `python Misc/quakevr/maps/vrtutorial_playtest.py script [--god]` writes the headless playthrough
(`quakevr/vrtut2play.cfg`: the mock autopilot `vr_mock_walk_to`, `vr_mock_turn_to`, `vr_mock_hand_aim`; punches,
climbs, throws and loads with the mock hands), `bash <kit>/run.sh <agent> -Timeout 3600 -Script "exec vrtut2play.cfg"
-Full > out.txt`, then `... check < out.txt` prints the gate table. `--softlock`: the death, save and load, wasted
rifle and restock checks; `--from <gate>`: from that gate. Debug > Tests > Tutorial: the map, the old one, First Start
Again, Go to a Lesson (`vr_tutorial_goto`).
