# Run setup and mutators

For developers: how the Run Setup screen and its mutators work, and how to add one (current). "QC" below means the game
code, C++ in `Quake/game/` since 2026-11-29.

A **run** is a game from its start to the next start: Single Player > New Game, the Map Library's Play, an Official
Campaign's row, the hub's teleporter to the start map. Each of those opens the **Run Setup** screen first (a VR page,
`vr_menu_runsetup.inc`, opened from the flat menus too): Start first (always the first row, the cursor on it), then
Difficulty (Easy .. Nightmare), the presets (Style = the Gameplay preset, Gore) and the mutators. Difficulty, the
Starting gun and melee weapon and Enemy Count are icon pickers (`vr_menu_icons.inc`), their cards spaced alike.
`vr_runsetup_ask 0` skips the screen (the last choices are used). A start map with skill halls (id's start, a pack's
hall, every campaign, New Game, the hub): its halls choose, so the screen has no Difficulty at all (Start, then the
presets and mutators).

Bloody Nightmare (Dawn of the Machine's hidden difficulty) is not in the menus (the author's call, 2026-11-15): the
game's own way in only (its hub's relay, Chthon on skill 3: QC `vr_mg3_*`). A save of such a game (`bn=1`) loads and
says so in its summary; an old config's `vr_maps_skill 4` or `vr_runpick_bn 1` becomes Nightmare. `vr_mg3_bn_start 1`
(with skill 3, before Dawn of the Machine's start map) is left as a console and test aid.

## How a choice works

Everything is one registry, `registry[]` in `Quake/vr/vr_runsetup.cpp`; each line is a `runsetup::Mutator`, written with
designated initializers (a line names only the fields it needs; the others default as below):

| field | what |
| --- | --- |
| `id` | `vr_runpick_<id>` (the screen's choice, archived, selected next time) and `vr_run_<id>` (the run's; archived only for the presets, Armed Humanoids and Smarter AI) |
| `label`, `options`, `def`, `help`, `section` | the screen's row (a cycle, up to 4 options), its default (0), its help line, its header (Mutators) |
| `pick`, `active` | `&vr_runpick_<id>`, `&vr_run_<id>` (`vr_runsetup_test` checks the names) |
| `tags` | the run's summary ("Hard / Unleashed / Glass cannon": console, `vr_run`): each value's word, `""` for none |
| `oldSave` | a saved game without the run line loads with this (default 0; -1: left as it is: the presets) |
| `apply(value, phase)` | what it sets beyond its cvar, at a run's start (`Phase::Start`) and on a save's load (`Phase::Load`); `nullptr` when the QC just reads `vr_run_<id>` |
| `forced()`, `heldBy` | a rule: the value another choice holds this one at (-1: free). The screen shows it as a line "Starting gun: Nothing (Melee Only)", and `start()` uses it |
| `shown()` | hidden while false (none uses it now) |

- **Start** (`runsetup::start()`, also `vr_run start`): every `vr_run_<id>` from its pick (forced ones held), then each
  `apply(Start)` in registry order (the presets before the rows they set over).
- **A new game without the screen's Start** (`map`: the VR menu's Firing Range and Tutorial buttons, the debug menu's
  maps, the console; `runsetup::newGame()`, from Host_Map_f): the screen's mutators (the rows without an `apply`)
  made the run's with a new seed, never the last run's; the difficulty, presets, Armed Humanoids and Smarter AI only by
  the Start (they write settings). Kept as set when the Start, the hub's end of a run or `vr_run <id> <value>` set the
  run since the last map, or a `vr_run_<id>` was set by hand (a scenario's).
- **Changelevel:** the cvars stay. **Saved games** (normal, quick, auto: all go through `SaveData_Fill`): the line
  `// qvr_run skill=2 bn=0 style=3 ...` (`saveLine()`, written with the save's context). **Loading** reads it before the
  old game ends (`readSaveLines`, from `VR_ReadSaveInfo`) and sets the run when the load goes ahead (`onLoadGame`, from
  `VR_OnBeginLoadGame`). A save without the line: the mutators at `oldSave`, the presets left, a console line says so.
- **Your settings and a load** (issue 93): a second line, `// qvr_settings <number> vr_reload_mode=0 ...`
  (`settingsLine()`). The number says which run's settings the game is played with: `vr_run_settings_id`, a new one at
  each Start, kept in the config. After it, the rows of the Gameplay and Gore presets that are not as the run's Style,
  Gore, Armed Humanoids and Smarter AI set them (`chosenValue()`).
  - The number is the one in use (a death, Load, Continue after the program was started again): no setting changes.
  - Another number: that run's `apply(Load)`, then the rows in the line; its number is the one in use from then on.
  - No such line (an older save): `apply(Load)` alone.
  - A game without the Start (`map`, the Firing Range, the tutorial) keeps the number: it plays with the same settings.
- **The hub** is no run: `playHub` ends one (the mutators back to their defaults; the presets stay).
- **Your settings:** the presets go through their own machinery (`vr_presets.cpp`): the first apply keeps My Settings,
  and "My Settings" is a Style and Gore choice; Armed Humanoids and Smarter AI ("As Style", Off, On) set their Gameplay
  rows after keeping My Settings (`Kind::keepMine`). Nothing else of yours is written.

## Adding a mutator

1. `Quake/vr/vr_cvars.inc`: `vr_runpick_<id>` (CVAR_ARCHIVE, its default) and `vr_run_<id>` (CVAR_NONE), beside the
   others.
2. `vr_run_choices.cpp`: one `registry[]` line, e.g.
   `{.id = "glasscannon", .label = "Glass Cannon", .options = {"Off", "On"}, .tags = {"", "Glass cannon"}, .help = "...",
   .pick = &vr_runpick_glasscannon, .active = &vr_run_glasscannon},`
   (an `apply` only if it sets settings beyond its cvar; a rule as a `forced` function reading the other's
   `vr_runpick_`, with `heldBy`). The screen, the save line, the summary, `vr_run`, a load and the hub's end of a run
   all follow the table: nothing else on the engine's side.
3. `Quake/game/vr_run_<id>.cpp` (a new file: [QUAKEC_MIGRATION.md](QUAKEC_MIGRATION.md) section 3.6; its cvar:
   section 3.5): its gameplay, reading `qvr::vr_run_<id>.value`, called from the hooks in `Quake/game/vr_run.cpp` (one line
   each). The game's code calls the hooks only, never a mutator's functions: a place no hook reaches gets a new hook (a
   row in the table below), not an `if` on the mutator.
4. Tests: a line in `vr_run_check` (or its own), a checklist line and scenario.
5. `packedRows[]` (vr_run_choices.cpp): its id and bits at the end, for a guest's Next Run panel (1 bit is left;
   `vr_runsetup_test` fails without it).

### What a new weapon, monster or item needs

- **A weapon** (a row of the weapon table, `VR_WEAPONS` in `vr_weaponutil.cpp`): Melee Only classifies it from that
  row (a gun: a weapon that uses ammunition, or an enemy's gun; `VR_RunMeleeOnly_IsGun`), nothing to add. Randomized
  Pickups: a weapon with a map pickup (its row's classname) needs `pickup_tier` in its slot of
  `quakevr/data/weapons.txt` (0 the shotgun's tier .. 3 the rocket launcher's; -1 never swapped: melee, tools, the
  enemies' guns); its ammo is the weapon table's, its spawn function its classname's (`callspawn`). The default, -2, is
  "not classified": `vr_runpickups_test 1` fails ("every weapon with a map pickup classified") until it has one. AD's
  upgrades are `AD_UPGRADES` rows (`vr_ad_bridge.cpp`: their map classname) with their own slots' tier. The armed
  humanoids' mutators follow the armed humanoids' own weapon tables.
- **An item** (ammo, health, armour, powerup): Randomized Pickups swaps only the kinds of its item table
  (`VR_RPK_ITEMS`, `vr_run_pickups.cpp`: class, variant, kind, tier, ammo); a new kind stays as the map placed it until
  it has a row (no check: items have no table to enumerate). Melee Only refuses an ammo box
  by its touch (`ammo_touch`, AD's `ad_ammo_touch`, `VR_Reload_IsAmmoBox`): a new ammo kind with its own touch
  function adds it in `VR_RunMeleeOnly_RefusesEnt`.
- **A monster:** a row of `VR_MONSTER_KINDS` (`Quake/game/vr_monster_kinds.cpp`, the one monster table): a kind (how it
  moves, its hull, its threat tier 1-3, whose, its box's top, the file its data needs) that Randomized Enemies swaps and
  Enemy Count copies, or a never row (tier 0: a boss, a scripted or placed-for-its-trick one, a minion, one not tiered
  yet). `vr_run_enemies_check` fails ("every monster spawn function a kind or never swapped") on a spawn function named
  `monster_*` (AD's `ad_monster_*`) in neither, by the progs' function names (`functionname`); a helper so named goes in
  `VR_MonsterKinds_Helper`. An official expansion's kind (`RUN_ER_EXP`) is swapped either way while its probe file is
  there; an unofficial pack's (`RUN_ER_PACK`, Honey's) is copied, never swapped.

### The QC hooks (`Quake/game/vr_run.cpp`)

| hook | called from | for |
| --- | --- | --- |
| `VR_Run_NewParms()` | `SetNewParms`'s end | a new game's loadout (Starting Weapon) |
| `VR_Run_Damage(targ, attacker, damage)` | `T_DamageImpl`'s start (every blow: T_Damage's and a hand's, T_Damage_VRMelee's) | damage scaling (Glass Cannon) |
| `VR_Run_RefusesPickup(wid)` | `weapon_touch` | weapons not taken (Melee Only) |
| `VR_Run_RefusesEnt(e)` | force grab eligibility and sparkles, `wpnthrow_handtouch_ent_hand`, `VR_Carry_Handtouch`, `VR_PickupObj_Handtouch`, `ammo_touch`, `BackpackTouch`, AD's and the horde's ammo; the engine's loot beams (`vr_server.cpp`, asked only while Melee Only is on) | a gun or ammunition lying about neither grabbed nor taken (Melee Only) |
| `VR_Run_RefusesFire(wid)` | `W_AttackImpl`'s start | weapons that only click (Melee Only) |
| `VR_Run_ItemSpawned()` | `StartItem` (self: the item) | Randomized Pickups: the map's items of its table marked |
| `VR_Run_MapSpawned(held)` | the engine (`VR_OnSpawnServerSpawned`): a new map's entities all spawned, precaches open; not a saved game's load. `held`: the IT_ bits he enters with (0: a new game) | Randomized Pickups: the marked items swapped |
| `VR_Run_Respawn()` | `respawn` (a dead single player), after the tutorial's checkpoints; TRUE: taken over | Ironman: `restart fresh` |
| `VR_Run_MonsterSpawning()` | the engine's `ED_LoadFromFile`, before a map's `monster_*` spawns, while Enemy Count or Randomized Enemies is on (self: its keys parsed, its spawn function not run). Nothing for one its co-op flags keep out of this game (`VR_SF_NotInThisGame`) | Randomized Enemies' swap (its classname: the new kind spawns from the map's own keys), then Enemy Count's number of copies (0..2) |
| `VR_Run_MonsterCopy(k)` | `ED_LoadFromFile`, once the whole map has spawned (self: copy k, its monster's keys parsed again; other: its monster) | Enemy Count's placement beside its monster; FALSE: no room, no copy |
| `VR_Run_ForcesElite(e)` | `VR_Attr_Spawned` (`VR_AM_Spawn`'s end: every armed humanoid, the arena's waves too) | All Elites: TRUE makes it an elite (no roll) |
| `VR_Run_MonsterCopied()` | `ED_LoadFromFile`, right after a placed copy's spawn function (self: the copy; other: its monster) | its own box tested where it stands: in solid, logged and counted for `vr_run_enemies_check` |

A mutator that keeps state of its own in QC (Ironman's lives, say) keeps it in a saved global or field; the run's
choices themselves are the engine's line.

## The ones there are

| id | options | does |
| --- | --- | --- |
| `skill` | Easy..Nightmare | Quake's skill (pick: `vr_maps_skill`; an old config's 4 becomes 3); not shown with skill halls |
| `bn` | Off, On | A saved game's Bloody Nightmare (an older save's `skill=3 bn=1`: its summary says "Bloody Nightmare"): no row, no pick (an old config's `vr_runpick_bn 1` becomes Nightmare), 0 at every start; the game's serverflags carry the real thing |
| `style` | My Settings, Classic, Light, Unleashed (default) | the Gameplay preset |
| `gore` | My Settings (default), Full, Minimal, Off | the Gore preset |
| `armed` | As Style, Off, On | `vr_agrunt_repl`, `vr_agknight`, `vr_agdknight` |
| `smartai` | As Style, Off, On | `vr_ai_enhanced` |
| `startgun` | Shotgun, Nail Pistol, Heavy Revolver, Nothing | a new game's gun in the hip holster (`vr_run_startgun.cpp`); held at Nothing by Melee Only |
| `startmelee` | Axe, Dagger, Spear, Nothing (values 0, 1, 3, 2: the screen's order, `Mutator::order`; saved picks keep their numbers) | a new game's melee weapon (`vr_run_startgun.cpp` too); Nothing and Nothing: bare fists. An old save's `startweapon=N` reads as gun and melee (revolver: Revolver and Axe; axe alone: Nothing and Axe; unarmed: Nothing and Nothing) |
| `meleeonly` | Off, On | guns and ammunition can't be force grabbed, grabbed, caught or walked over; a gun in the hand only clicks (`vr_run_meleeonly.cpp`) |
| `glasscannon` | Off, On | the player and monsters take double damage (`vr_run_glasscannon.cpp`) |
| `pickups` | Off, Balanced, Anything Goes | the map's pickups swapped as it loads (`vr_run_pickups.cpp`, below) |
| `ironman` | Off, On | no saving; a death restarts the level with what you entered it with (`vr_run_ironman.cpp`, below) |
| `enemycount` | 1x, 2x, 3x | one or two copies of each map monster beside it as the map loads (`vr_run_enemycount.cpp`; below) |
| `enemyrandom` | Off, Balanced, Anything Goes | map monsters swapped as the map loads (`vr_run_enemyrandom.cpp`; below) |
| `rangedknights` | Off, On | knights and death knights spawn with and take up guns (`vr_armedrepl.cpp` `VR_AKN_Pick`; below); held Off while Armed Humanoids is off |
| `wildweapons` | Off, On | armed humanoids' rolled weapons ignore what you own and the rare tier's map (`VR_AGR_Eligible`, `VR_AGR_RareOk`); held Off likewise |
| `armoredfoes` | Off, On | armed humanoids armoured far more often (`vr_agarmor.cpp` `VR_AgArmor_Roll`); held Off likewise |
| `promote` | Off, Rare, Common, Extreme | a map's humanoids stepped up the ladder grunt, enforcer, knight, death knight as the map loads, keeping their guns (`vr_run_promote.cpp`; below) |
| `allelites` | Off, On | every armed humanoid spawns an elite (`vr_run_allelites.cpp`): the map's, replacements', copies, swaps, the arena's waves; never the tools' or deathmatch's. Not held by Armed Humanoids (Arena Mode shows it and always has them; without them it changes nothing) |

### Randomized Pickups

- **What is swapped:** only the kinds of `vr_run_pickups.cpp`'s table (ammo, health, armour, weapons, powerups; Rogue's
  and Hipnotic's when their data is there: a kind whose spawn function refuses is not tried again on that map, the item
  stays). Never an item the map names or counts: a targetname, target or killtarget, HONEY's secret items, items a
  trigger brings (trigger-spawned, Dawn of the Machine's SPAWNED, AD's STARTOFF). Keys, runes, sigils, the MG3 upgrades
  are not in the table. Not on Quake VR's own maps (vr*), not in deathmatch.
- **How:** StartItem marks; once the map has spawned (the engine calls `VR_Run_MapSpawned`), each marked item is rolled
  and the kind that comes up is spawned in its place by its own spawn function (a map's item in every way), the old one
  removed. A saved game's load keeps the save's items.
- **Balanced:** ammo for ammo of a weapon kind he enters with (his level-start parm1; the shells always) or one placed
  within 1536 units, the box's size kept; health 15 <-> 25 (the megahealth alone); armour a step away (green <-> yellow
  <-> red); a weapon of its tier (shotgun, revolver / super shotgun, nailgun, AD's Widowmaker / super nailgun, grenade
  and proximity launchers / rocket launcher, thunderbolt, laser cannon, Mjolnir, AD's Plasma Gun; the nail pistol is
  tier 0 beside the shotgun and revolver; the tiers are weapons.txt's `pickup_tier`); a powerup of its tier (quad,
  pentagram / ring, empathy shields, power shield / suits, belt: a ring never becomes a pentagram). Armour moves one
  step at most (never green <-> red). AD's upgrades only with AD mounted and its rules
  on. **Anything Goes:** a kind first, then any of it. **Melee Only:** nothing becomes a gun that was not one.
- **The rolls:** a hash of the item's place and the run's seed (`vr_run_seed`, set at the run's start; sv_random_seed's
  when a test fixes it): a map gets the same pickups all through a run (an Ironman restart too), a loaded one too
  (`seed=` in its save). `vr_run_seed 0`: the server's random numbers.

### Ironman

- Every save is refused (host_cmd.c's save: save, quicksave and the autosaves all go through it), said on the console and
  the screen; no autosave is tried (host.c); the Single Player menu's Save is greyed and refused, the VR toolbar's
  Quick Save greyed ("Ironman: no saving"); no death menu (no saves to load: a press respawns). Loading is still allowed
  (a save of another run brings that run back).
- A death: `restart fresh` (never Ironwail's autoload of the last save), the level from its start.
- **"The start" (decided):** the start of the level he is on, as he entered it (by a changelevel, a new game), not the
  campaign's or the episode's first map; a hub (id's start, a pack's hall) is a level like any other.
- **The loadout (decided):** the engine's level-start parms (parm1..16 in its client record, parm17..72 beside them:
  `vr_progs.cpp`), set as he enters a level and written in every save: the restart gives them back, as Quake's own
  single-player restart did. Not a QC saved global: the restart loads the progs again, so a global would not outlive it.

### Enemy Count and Randomized Enemies

- **Order:** the swap first, then the copies, of the swapped kind (a copy is its monster's map keys parsed again).
- **Kinds** (`VR_MONSTER_KINDS`, `vr_monster_kinds.cpp`): Quake's, AD's (only while AD's data is mounted, and outside
  AD's maps with `vr_ad_everywhere`), the official expansions' (Scourge of Armagon's gremlin and scourge, Dissolution's
  mummy, wrath and eel, Dimension of the Machine's demodog, ranged knight, rocket ogre and orb: while their data is
  there, both ways), Honey's (copied, never swapped); each with how it moves, its width (Quake's two hulls) and its
  threat tier. Bosses and scripted monsters are never rows: never swapped or copied; nor a crucified
  zombie or AD's ceiling spider; in AD's maps a monster with AD's class bits (2, 4: a lying zombie...) is not swapped.
- **Balanced:** the same tier and movement; **Anything Goes:** any tier, a walker's spot may hold a flyer. Never a
  larger kind than the spot's (doors and lifts spawn after it: a hull test then would miss them). The map's health and
  skin keys and the class bits are dropped; a zombie's ambush (2) becomes everyone's (1). Armed Humanoids: a grunt,
  enforcer, knight or death knight swapped in is armed as the run says (its spawn function decides).
- **Hidden until a trigger:** a swapped-in kind waits as the map's own would have, by the map's flags
  (`vr_run_kindflags`; AD's kinds: `VR_SF_ADKindWaits`), and none kills its neighbour as the map starts. By Quake VR's own
  flags (16384, 32768, id's rules) it is not swapped.
- **Copies:** placed after the whole map spawned: a ring around the monster, reached in a straight line, clear of the
  world, entities and other monsters (their kinds' boxes, solid or not yet), in no trigger volume the monster is not in
  (closet teleporters), on a floor within 24 units of its monster's (walkers), in the same water (swimmers), and clear
  with the box its spawn function gives it (its monster's), as the engine traces that box: Quake's hulls lay hull 1
  from a narrower box's corner (id's grunt, dog, knight, zombie are 24 wide), so with `vr_mhull 0` (Classic) such a
  monster stands in hull 1 shifted 4 units along x and y (archive/ROUND25.md "stuckgrunts"). A copy with no room is logged
  ("Enemy Count: no room ...", developer 1); one whose own box is in solid as it spawns too (the check fails on it). They keep
  the targetname (wake, appear, are killtargeted together), never fire anything (no target, killtarget, AD deathtarget):
  the map's death-counting triggers count the map's own, as made. They count in `total_monsters`.
- **Saved games and changelevel:** the entities are saved as they are; a new map gets its own. The roll: the map's name,
  the spawn point and its content seed (`vr_map_content_seed`): deterministic per seed.

### Ranged Knights, Wild Weaponry, Armored Foes (the armed humanoids' mutators)

The menu calls them Knights Use Guns, Randomized Enemy Guns and Foes Wear More Armour.

- **Held Off without Armed Humanoids** (`armedOnlyForced`, `heldBy` "Armed Humanoids off"): the screen's Armed
  Humanoids On, or As Style with Unleashed (or My Settings with any of `vr_agrunt_repl`, `vr_agknight`, `vr_agdknight`
  on) frees them. Their gameplay lives in the armed humanoids' own code (no `vr_run_<id>.cpp`): the replacements' rolls.
- **Ranged Knights** (`vr_run_rangedknights`): a map's knight or death knight with no "weapon" key is rolled from his own
  pool (`VR_AKN_Pick`, through `VR_AGR_Pick`, `VR_AGR_SeedOf`, the pending roll once a player is in: the grunts' path).
  Weights (Combat > Armed Grunts > Armed Humanoid Replacements, "Run Mutators: Ranged Knights"):
  `vr_rangedknights_w_sword` 6 (`_dual` 0.2: two swords), `_w_crossbow` 2.5 (AD's rules on; `_xbow_sword` 0.35: the
  crossbow and his sword, the gun-and-blade loadout), `_w_chainsaw` 0.6, `_w_gun` 0.3 (any other gun of the
  replacements' tiers, uniform). Decided: the sword, crossbow and chainsaw are a knight's own (no ownership rule); the
  other guns follow the replacements' (owned, rare from its map). Without AD: 87% sword, 8% chainsaw, 4% gun. The
  knights take up guns lying about (the rows' `vr_am_takes_ranged`). Aim, fire, reloads, melee: the armed layer's, as
  with `vr_agknight_ranged_pickup` (his posed arms on the grunt's keys; archive/ROUND23.md "Armed knights: shipped poses and
  every weapon class"). Precached at worldspawn while on.
- **Wild Weaponry** (`vr_run_wildweapons`): `VR_AGR_Eligible` skips the ownership rule and `VR_AGR_RareOk` the rare
  tier's map (`vr_agrunt_repl_rare_map`), for the grunts' and enforcers' variety and Ranged Knights' other guns; the
  chances are the variety's own (`vr_agrunt_repl_common` ...). AD's guns still need AD's rules.
- **Armored Foes** (`vr_run_armoredfoes`): the skill's armour chance c becomes 1 - (1 - c)(1 - `vr_armoredfoes_chance`)
  (0.75: Easy 75%, Normal 80%, Hard 84%, Nightmare 90%); the type and pieces stay the skill's. Every armed kind,
  knights included; the Survival Arena's waves keep their own roll.

### Promote Humanoids (runpreset2)

- **What:** a map's grunt may become an enforcer, a knight or a death knight, an enforcer a knight or a death knight, a
  knight a death knight. In `VR_Run_MonsterSpawning` after Randomized Enemies' swap (a swapped-in humanoid may be
  promoted too) and before Enemy Count's copies (they take their monster's kind and its `vr_run_promo`). Not on AD's
  placed-for-its-kind ones (AD class bits 2, 4), never onto a statue (a knight's spawnflag 2). Not in the arena (not in
  `arenaRows`). id's maps and the expansions' and AD's maps alike (the four id classnames: each map's own spawn
  functions spawn them).
- **The rolls:** one a rung, chained while they come up (a grunt may climb three times), each at
  `vr_promote_<rare|common|extreme>_<easy|normal|hard|nightmare>` (tunables: Rare 4-12%, Common 12-32%, Extreme
  35-65% a step by the skill). Seeded as Randomized Enemies' swap (`VR_RunEnemyRandom_Seed`, salt 53: the place, the
  map, its content seed): the same map the same all through a run, on every machine.
- **The gun:** an armed humanoid keeps the gun its old kind would have spawned with: `vr_run_promo` (its old kind + 1)
  makes `VR_AGR_Replace`, `VR_AKN_Replace` and `VR_AGR_Resolve` roll its loadout as that kind on its place's seed
  (`VR_RunPromote_RollKind`): a grunt's shotgun or burst rifle, or with the variety (and Randomized Enemy Guns, the
  ownership rules) whatever the grunt there would roll; a knight's sword (or Ranged Knights' pool) for a knight made a
  death knight. An armed one never climbs onto a rung whose replacements are off (a knight with `vr_agknight 0` would
  drop its gun). Without Armed Humanoids it is Quake's own enforcer or knight (`vr_run_promo` negative: nothing to
  keep). A knight's gun is never marked native (`VR_AGR_MarkNative`: a native gun fires with a grunt's own frames).
- **Test:** `vr_run_promote_check <promote>` / `verdict` ("runpromote: N passed"; QC `VR_Run_PromoteCheck`,
  `vr_run_promote_test.cpp`): none promoted with it off; some on, each a step or more up from its old kind, armed as
  marked, holding the gun its old kind rolls at its seed (`VR_AGR_Pick`); the same promotions on the same map, choice
  and seed (a restart, a save's load). ROUND28 "runpreset2" has the script.

### Destruction (the Run Setup's World row; not a run choice)

`vr_geomod` itself (0 Off, 1 Normal, 2 Unrestricted, named Extreme until beta 14: geomodprotect2), the World > Destructible World setting, shown after the
World group's rows on the Run Setup screen and vrstart's Next Run panel (`runSetupDestructionRow`, vr_menu_runsetup.inc).
Not in the registry: no `vr_run_` cvar, no save line from here, kept as set.

### Arena Mode (the arena's own run)

Select Campaign's **Arena Mode** row (under Arcane Dimensions, "experimental") opens, past its notice, a Run Setup screen
with only Start, Difficulty, Gore, Glass Cannon and Melee Only (`runsetup::arenaShows`: the player's own
picks). Everything else is fixed for the arena's balance (`runsetup::arenaValue`, `startArena`): Style Unleashed, Armed
Humanoids and Smarter AI on, Ranged Knights off (the arena's waves bring gun knights in themselves from wave 12), every
other mutator at its default (no starting gun with Melee Only). The `vr_runpick_*` picks are never written, so the next
run's Start is the player's own again. A new mutator is off in the arena unless it is added to `arenaRows`
(vr_runsetup.cpp). Ironman is forced off for the arena run (`arenaValue`; the player's pick untouched): the arena allows no saving of any kind. The arena never autosaves (`VR_AutosaveAllowed`: Quake VR's own maps), and `save`, quicksave (key, gesture, menu) and the Save menu are refused there with "No saving in Arena Mode" (`VR_ArenaNoSave`, `VR_RunIronmanRefusesSave`); loading other saves stays allowed. No Continue row.
`vr_runsetup arena` opens its screen directly (tests, screenshots).

### Network games: whose choices

The run starts on the host's side alone (a guest's `vr_runpick_*` never reach it), so a guest's Next Run panel is locked under
"The host chooses the run." and shows what the teleporter would start with: `STAT_QVR_NEXTRUN`, every row's value in one
number (`runsetup::portalValues`, `packValues`; sent in the hub of a game with more than one player slot). From a host
without it (beta 13) each row says "Host's choice". The guest's own picks are neither shown nor written; the Run Setup
screen keeps them, as its Start leaves the host for a game of his own.
**Co-op, network and splitscreen:** whoever walks into the teleporter starts the run with the host's picks (player 1's in
splitscreen) as his panel shows them at that moment. The teleporter stays a plain changelevel, which takes everyone along
(QC `VR_Run_HubAsks` asks nothing in co-op); as it begins, `runsetup::portalStart` (from `VR_CanChangeCampaignMap`) makes
the picks the run's. Where the host has no panel (`vr_worldui 0`, a dedicated server) and in deathmatch the run keeps the
`vr_run_*` set when the hub's `map` ran (`newGame()`), and no Run Setup screen opens. Arena Mode takes the host's picks in
every mode. Tests: mp_test.py guestpanels, guestpanels_dedicated; hub_mode_test.py split.

## Console and tests

- `vr_runpickups_test 1` ("runpickups: N passed", `vr_run_test.cpp`): Balanced on e1m1 with seed 777 (rules, the map's
  named items kept), the same layout on a reload, a save and its load (the run's choice and the items back), e1m2 by
  changelevel, Anything Goes with Melee Only and Glass Cannon (kinds crossed, no new guns, the map's links and monster
  count unchanged, `VR_Run_TestCheck`), a new run without it; every weapon of the weapon table with a map pickup
  classified (`VR_RPK_Unclassified`). `vr_runpickups_test 2`: the map loaded now (any game's:
  AD's with `-game ad`), then again with it off: the rules, its unresolved targets, trigger_counter links and monsters.
- `vr_ironman_test 1` ("ironman: N passed"): save and the menu's Save refused (`vr_ironman_refused` counts them), e1m1's
  rocket launcher carried into e1m2, a death there restarts e1m2 with it (and not the grenade launcher given in e1m2),
  no death menu, the run's other choices kept; a new run without it saves.

- `vr_run` prints the run (and the screen's picks); `vr_run <id> <value>` sets one (applied); `vr_run start`;
  `vr_runsetup [hub|newgame]` opens the screen.
- `vr_runsetup_test` (80): the registry (Bloody Nightmare's migration and old saves), a run's start, the held rows, the save line round trip (a run's choices and
  the presets' values; the line fits its buffer with every choice at its longest), an old save, the hub. Presets' My Settings in the test files; settings set back.
- `vr_runsetup_screen_test` (50): each way in opens the screen with Start its first row and the cursor on it, skill
  halls hide Difficulty (elsewhere it is second, then Style and Gore), Difficulty's four cards spaced as the weapon
  pickers', the icon pickers' clicks and keys, a held row is a line, Back, Start.
- `vr_runlaunch_test` ("runlaunch: N passed"; menu side `vr_menu_instances.inc`, QC `VR_Run_LaunchCheck`): every way
  in (Levels, the Map Library's Start, New Game, Official Campaigns, the hub's teleporter, a load, the Firing Range
  button, `vr_run` then `map`), each with other choices than the run before: the map spawned with the run's values,
  Glass Cannon on a monster and the dummy by a gun's and a hand's blow, Melee Only on the
  map's guns and ammunition, the enemy and pickup swaps on e1m1. Script `vr_runlaunch_test`, `-QuitOn "runlaunch:
  [0-9]+ passed"`.
- `vr_run_check <startgun> <startmelee> <glasscannon> <meleeonly> <gore>` / `vr_run_check verdict` ("runmutators: N passed"):
  the end-to-end check in a running game (QC `VR_Run_TestCheck`); the round notes' script starts run A, saves, starts
  run B, loads A, changes level.
- `vr_run_enemies_check <enemycount> <enemyrandom>` / `vr_run_enemies_check verdict` ("runenemies: N passed"): the
  running map as those choices spawned it (QC `VR_Run_EnemiesCheck`: copies beside their kind, not stuck (none whose
  own box was in solid as it spawned: `VR_Run_MonsterCopied`, the engine's call after each copy's spawn), firing nothing,
  most monsters copied; swaps of allowed kinds; nothing dead at the start; `total_monsters` in id's maps) and its trigger
  chains (`VR_Run_EnemiesChains`: targets and killtargets resolved, trigger_counter uses) equal to the same map's first
  check with both off. archive/ROUND25.md "mutenemies" has the scripts.
- `vr_run_armed_check <rangedknights> <wildweapons> <armoredfoes>` / `verdict` ("runarmed: N passed";
  `Quake/vr/vr_runsetup.cpp`): the knights' pool over 1000 seeds in its weights' shares, the
  grunts' rolls over 800 (nothing unowned or rare-early without Wild Weaponry, some with it), 2000 armour rolls at the
  expected chance, the map's own (every roll resolved, knights' swords / guns and pickups as the run says, most
  armoured with Armored Foes). `vr_runsetup_test` checks the held rows. archive/ROUND25.md "mutknights" has the scripts.
