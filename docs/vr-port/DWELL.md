# Dwell and Copper: native support

How Quake VR plays Dwell (two episodes built on Copper) and maps made for Copper: what the mods contain, the rules, the
detection, the installer's part and what was built. For anyone who works on this support. It shipped in November 2026
(phases P0.5 to P4 below); sections 1 to 5 are the analysis it was built from and still describe the data. The plan in
detail, the probe and each phase's build notes are in [archive/DWELL_LOG.md](archive/DWELL_LOG.md).

The support is modelled on `ARCANE_DIMENSIONS.md` (AD): a campaign entry, data and rules switches, a spawn-prefix hook,
a scripted import plus a hand-written bridge, `owned/` paths and an installer pin.

The author's request (2026-11-19):

1. Dwell (both episodes) in the installer, **on by default**, as a recommended optional dependency.
2. All Dwell-unique entities (weapons, monsters, powerups) available in any game mode when Dwell is installed.
3. Maps made for Dwell **or Copper** work seamlessly when Dwell is installed.
4. The OST is downloaded and played as intended.
5. Conflicting entities are renamed or adapted to coexist.
6. New monsters and weapons fit Quake VR's systems (smarter AI, stealth, ragdolls, dismemberment, ...).
7. While integrating, simplify the amalgamation: fewer special cases and bespoke branches (section 8).

Sources (read-only, never committed):

- `qvr-kit/downloads/dwell/dwellv2p2.zip`: Dwell v2.2 (2023-02-12), 384,629,995 bytes, SHA-256
  `15bbc5dc0eb3fee5763835cea1aa62ab263545ca8c04aaa019982d45d1e8d11d` (Quaddicted's hash).
- `qvr-kit/downloads/copper_src`: Lunaran's Copper QuakeC, GitHub `itslunaranyo/copper` master `379dd5d` (v1.30,
  `constants.qc:5`), GPL-2.

`Misc/quakevr/dwell_scan.py` made the tables below and can be run on another version of Dwell or Copper.

---

## 1. Licence and source strategy

| Item | Terms | Consequence |
|---|---|---|
| Dwell data (maps, models, sounds, gfx, music) | **No licence text** anywhere in the release. README: install notes, story, credits. Credits include "Croteam for Serious Sam, and for the extra models, ripped by Danz", and Raven Software, Digital Extremes and Lobotomy Software under "Additional Credits". | Some Dwell models are ripped from commercial games, so nobody (not even the Dwell team) can license them to us. **Read Dwell's files in place from the player's install; never ship, convert or host them.** A re-rig or VR edit of a Dwell model is our own model, or a runtime adaptation through metadata (as for MG3 and AD). |
| Dwell `progs.dat` | Compiled 2023-02-09 by fteqcc 5630 (the decompile's banner). No source released. | A derivative of Copper, so GPL-2 covers it (Copper's licence requires derivative source). The Dwell team never published the source. |
| Copper QuakeC | GPL-2 or later, derived from id 1.06 (`LICENSE`, `README.md`). Lunaran asks extenders to "use the complete corpus of Copper gameplay tweaks" rather than cherry-pick. | **We may merge it.** Our QC is GPL-2 and public. Keep file headers, credit Lunaran in CREDITS.md, list adaptations as in OFFICIAL_QC_SOURCE.md. His request suggests taking Copper's rules as a whole set per map, not a mix: that matches "Copper rules" as one ruleset (section 2.4). |
| Names | No naming clause in either. | Say "plays Dwell", "Copper maps supported". Never brand our build as Dwell or Copper. |

Credit lines (CREDITS.md, P1): "Dwell (2023) by Fairweather (lead), Khreathor, bmFbr, Shamblernaut, VoidForce (QuakeC),
Alekswithak (music) and the Dwell team; read from the player's install." "Copper by Lunaran (GPL-2); Quake VR's Copper
support adapts its QuakeC."

### 1.1 The decompile

`fteqcc64 -d progs.dat` decompiles Dwell completely: 74 files, **56,276 lines**, with the original **file names, function
names, field names and local names** kept (the progs was not stripped). 15 "Indentation structure corrupt" warnings (in
`initiateProgram`, `runProgramA`, `chooseRandomTask`, `target_bullethell_fire`: the bullet-hell boss).

Its quality limits:

- **Constants are renamed by value.** The decompiler picks any named constant with the same value: `self.health =
  DEMON_LEAP_HVEL`, `WriteByte(FL_SWIM, endtrack)` (FL_SWIM = 2 = MSG_ALL), `intertrack = MOVETYPE_WALK` (3). Numbers
  must be read through the values, not the names.
- **It does not recompile.** fteqcc on the decompile stops with 12 errors in the third file (`maths.qc`: lookup-table
  arrays). Fixing it is hand work of unknown size.
- Dwell forked an **older Copper** than the public master. 473 functions of Copper 1.30 are absent from Dwell (its CSQC
  and extension builtins, the fish dash, the flytrain ghost, the door lock refactor...), and Dwell adds 1,410 functions
  (section 2.2). So "Copper rules" from the public source and Dwell's own Copper differ in details.

### 1.2 Source strategy

Three ways were weighed: rebuild Dwell's unique entities on Copper's public source with the decompile as a behaviour
reference; import the decompile (it does not compile, its constants are wrong, and its authors never published it); or
ask the Dwell team for the source. **Decision: rebuild on Copper (`Quake/game/dwell/`), and never ship the decompile.**
The author contacts Fairweather (lead) and Khreathor (QuakeC) for the source and their OK (section 11, 2). If the source
arrives, it can replace the rebuilt parts: the same `dw_` names, the same bridge.

---

## 2. Inventory

Counts are over Dwell's 24 playable maps (`start`, `d1m1`-`d1m9`, `d1end`, `d2m1`-`d2m9`, `d2end`, `dwelldm2`,
`dwelldm3`, `dwelldm7`) plus 11 brush-model BSPs (`b_*`). About 38,400 entity placements in total (12,930 of them
`light`).

### 2.1 Dwell-only content (no Copper, Quake VR or AD spawn function)

| Kind | Classname | Name in game | Placed (maps) | Notes |
|---|---|---|---|---|
| Monster | `monster_kamikaze` | Kamikaze | 334 (17) | `progs/e1/mon_kami.mdl`, 40 HP; explodes on contact |
| Monster | `monster_brute` | Brute | 131 (11) | `progs/e2/mon_brute.mdl` + `h_brute.mdl`; grenades and punch (`m_brute.qc`, 1,486 lines) |
| Monster | `monster_excavator` | Construct | 99 (10) | `progs/e2/mon_excavator.mdl`, 4 gib models; charges ("Construct" in its changelog) |
| Boss | `monster_d1boss` | Episode 1 boss | 1 (`d1end`) | `mon_d1boss.mdl`, homing missiles, sleep/channel phases |
| Boss | `monster_d2boss` | Episode 2 boss | 1 (`d2end`) | `mon_d2boss*.mdl`, crystals, shield, bullet-hell phase (`target_bullethell` 5, `m_d2boss_hell.qc`) |
| Monster (unplaced) | `monster_boss_egypt`, `monster_morph` | | 0 | In the code, in no map. `monster_morph` **clashes with Rogue's** (`rogue_morph.qc`) |
| Weapon | `weapon_quad_shotgun` | Rotary Shotgun | 30 (18) | `v_shot3`/`g_shot3`; shares the SSG key (impulse 33) |
| Weapon | `weapon_railgun` | Crystal Lance | 21 (12) | `v_rail`/`g_rail`, `proj_crystal.mdl`; shares the LG key (impulse 38) |
| Weapon (unplaced) | `weapon_rifle` | Rifle | 0 | `v_rifle`/`g_rifle`; a cheat impulse only. **Removed from Quake VR 2026-11-23** (9.5) |
| Powerup | `item_artifact_haste` | Haste | 32 (11) | `progs/e2/item_haste.mdl` |
| Powerup | `item_artifact_berserk` | Berserk | 27 (15) | 50% damage reduction while active (patch 2.1) |
| Powerup | `item_artifact_wetsuit` | Wetsuit | 31 (7) | **Clashes with Hipnotic's wetsuit** (`hip_items.qc`) and AD's (`adOwnedClashes`) |
| World | `misc_crystal` 99, `func_fade` 84, `info_storycamera` 1, `trigger_killboss` 1, `target_bullethell` 5 | | | Story camera (`storycam.qc`), text books (`misc_textbook.qc`; AD has the same names: `misc_textbook`, `misc_textstory`, `info_book_displaystory`) |

Also in the code: Dwell's alternate weapon models `v_axe2`, `v_axeb`, `v_nail3`, `v_rock2` (skins/variants), the
`fly.qc` player state, and new impulses 23/28/33/38 (weapon picks), 110 (shotgun start), 111 (coop monsters in single
player).

### 2.2 What Dwell changed in Copper's code

The decompile against Copper 1.30's source ( a function present in both may still differ in body):

| File | Functions added | |
|---|---:|---|
| new monster files (`m_brute`, `m_d1boss`, `m_boss_egypt`, `m_morph`, `m_d2boss`, `m_excavator`, `m_kamikaze`, `m_d2boss_hell`) | 1,154 | Section 2.1 |
| `misc_textbook.qc`, `storycam.qc`, `fly.qc` | 127 | Books, cameras |
| `m_hknight.qc` | 27 | **A Dwell change to a vanilla monster**  |
| `plats`, `utility`, `misc`, `item_powerups`, `fog`, `impulse`, `combat`, `player`, `explobox`, `w_shotguns`, `weapons`, `doors`, `item_weap_ammo` and 10 others | 102 | Haste/Berserk/Wetsuit, weapon picks, fog fixes, autosave, coop tweaks |

So the vanilla monsters in Dwell maps are Copper's (section 2.4) with a few Dwell edits (the hell knight above all).

### 2.3 Copper-only classnames (Dwell inherits them; any Copper custom map can use them)

48 spawn functions that neither Quake VR nor AD has, from Copper's `/*QUAKED` blocks and the maps' use. Placed in
Dwell (placements/maps): `ambient_sound` 627/14, `target_explosion` 350/11, `misc_particlefield` 159/10, `func_bobbing`
148/10, `target_meat_fireworks` 115/7, `target_sound` 109/11, `target_screenshake` 97/17, `func_void` 72/15,
`target_autosave` 68/23, `target_lock` 47/4, `target_state` 22/2, `trigger_fogblend` 21/8, `target_fogblend` 16/5,
`target_telefog` 13/5, `func_wall_point` 11/3, `target_secret` 11/6, `target_lightstyle` 3, `info_player_start_test` 2,
`target_items` 2, `func_flytrain`, `info_teleport_target`, `misc_particlefield_box`, `target_changelevel`,
`target_drop`, `target_kill`, `trigger_once_box` 1 each. Unplaced in Dwell but Copper's: `target_music`,
`target_heal`, `target_debris`, `target_fade`, `target_multiprint`, `target_playercount`, `func_static`,
`func_button_skill`, the `*_box` triggers, `misc_external_map`, `func_detail*`/`func_group` (compiler-only).

**Shared with AD** (an AD spawn function exists, not ours): `func_explobox` 81/7, `item_backpack` 133/17,
`trigger_timer` 22/4. Same names, different code: in a Copper map Copper's version wins.

**Shared with Quake VR** (the 70 vanilla classnames, `misc_model`, `light_candle`, `trigger_fog`,
`monster_ogre_marksman`, `misc_noisemaker`, `trigger_reactivate`...): Copper redefines their spawnflags and keys
(section 2.4). This is the larger conflict, and it is semantic, not by name.

### 2.4 Copper's rules vs id 1.06 (they become the "Copper ruleset", per map)

Summarised from Copper's source; the point is that it is one coherent set:

- **Spawnflags on shared classnames** (the most important; the counts are Dwell's):
  - monsters: 1 ambush (as id; flag 2 no longer ambushes), **16 triggered spawn** (hidden until used: 3,343 of 6,082
    monster placements in Dwell, 2,926 on vanilla monsters), 32 no teleflash (879), 64 do not telefrag, wait (1,071),
    128 spawn angry (2,347), 16384 alternate target; zombie 4 lying down; `monster_boss` 1 shootable; `monster_oldone`
    1 do not end the level;
  - every entity: **4096 coop only** (450 monsters, 309 items in Dwell) and **8192 not in coop** (75 monsters, 26
    items);
  - items: 4 suspended (137); doors 64 crusher, 128 start invisible; `func_wall` 1/2/4 illusionary/toggle/invisible;
    `func_train` 1/2/4; triggers 4 start disabled, 8 monsters fire it, 16 all clients; `trigger_push` 2/4/8;
    `trigger_hurt` 1/2/8; `trigger_teleport` 4/8/16/32; `trigger_relay` 1/2/4; `trigger_counter` 2/4;
    `trigger_monsterjump` 1/2/8/16/32/64; `path_corner` 16 bezier.
- **Weapons**: pellets pass through bodies shot to death (2-4 damage, 8 hops); nailgun 1996 speed; SNG two 9-damage nails;
  rockets fire straight (no autoaim); grenade direct hits use the rocket path; LG range 720, chain and side prongs,
  pushes players up; axe 24 damage, delayed hit, knocks zombies down; no auto-switch to explosives under quad.
- **Monsters**: ranges 120/500/900/1250; nightmare refire volleys instead of zeroed attack_finished; waist-deep
  lava/slime hurts; infighting gives up after about 150 frames; same-class damage halved. Grunt 35 HP and a 0.3 s aim
  lock; dog and fish 35 HP; knight 72; ogre Z-aware grenades (50%, 66% on nightmare) and 1 rocket drop; enforcer keeps
  firing, 12-damage laser; shambler 640 range; vore limited homing; zombies ignore damage under 9, are knocked down by
  25+, explode on ZKILL, come back on nightmare.
- **Items**: Ring of Shadows jitters monster aim (`enemy_vispos`) and hides the player until they fire; armour pickup
  breakpoints and kept excess; overheal to 250, rotting 1/s after 5 s; drowning damage regenerates; placed backpacks turn
  excess ammo into armour; keys stack (16 per colour) and are consumed by doors.
- **World**: fall damage 5 below -650 (not in water or `func_void`); level-change health floor; coop weapon sharing;
  `notrace 1` brushes (creatureclip) and shooting through dying monsters; `version` key removes newer-version entities;
  `impulse` 20-39 key makes an entity usable by impulse.
- **Keys read on shared classnames**: worldspawn `fog`, `fog_density`, `fog_color`, `fog_sky`, `sky`, `gravity`; monster
  spawner keys `count`, `wait`, `rand`, `netname`, `movedir`, `rmovedir`, plus `deathtype`, `target2-4`, `delay`, `alpha`,
  `armortype/armorvalue`, powerup timers, `type` (infight group); items `wait`/`count` (respawn), `message`. Ours follow
  the spawner keys, the targets, the item keys and flags and the lying zombie: ROUND30.md, copperkeys.

Which become **Copper rules** (gated per map, as AD's are): all of the spawnflag and key meanings (they are the
map's language), the world rules, and the monsters' and items' numbers. The weapons are the player's: **Quake VR's
weapons stay ours in every map** (as in AD), with two exceptions proposed at the time: rockets without autoaim (we
have none in VR anyway) and pellets through dying bodies (a small generic option; AD's `VR_AD_PelletsPass` already
exists). Decision 1 in section 11.

---

## 3. Assets

| | Files | Bytes |
|---|---:|---:|
| Whole release | 529 | 799,404,786 |
| `pak0.pak` (gfx, some progs/sounds) | 87 | 4.1 M |
| `progs/` | 170 (145 MDL v6 `IDPO`, 1 SPR v1) | |
| `sound/` | 161 | |
| `gfx/` (skies, menu) | 106 | |
| `maps/` (35 BSP + `.lit`) | 59 | (`d2m8` is BSP2, the others BSP29) |
| `music/` | 30 | 178,852,815 |

- **Formats**: every model is MDL v6 and the sprite SPR v1, which the engine reads. No IQM/MD3/SPR32.
- **Overlap**: Dwell replaces 50 id1 files (none identical: its own `v_*`, `g_*` weapons, `h_*` heads, items, sounds), 4
  Hipnotic, 9 Rogue, 2 MG1, 3 MG3, 1 Dopa files, 75 AD names (29 identical, 46 different) and 21 of `quakevr/` (1
  identical). 134 `progs/` and 151 `sound/` files are Dwell-unique.
- **So Dwell is mounted like AD**: as a campaign folder that supplies only its own files outside its campaign
  (`VR_SkipSearchPath`, `skipOutside` pattern), and its overriding files only inside it. Dwell's code needs its own
  `v_shot`, `v_nail`, `v_rock`, `v_light`, `v_axe` only for its own HUD view models, which VR never draws: our weapons
  stay ours. Its colliding models it needs (e.g. `progs/h_zombie.mdl`, `progs/lavaball.mdl`, `misc_player.mdl`) are
  read through `owned/dwell/<path>` when a Dwell entity asks for them.

---

## 4. Music

- **Each map plays the CD track in worldspawn `sounds`**, as id's maps do, but numbered 69-254 so Dwell's music never
  collides with Quake's tracks: `start` 254, `d1m1`-`d1m9` 101, 102, 103, 104, 105, 192, 107, 108, 109, `d1end` 69, `d2m1`
  201, `d2m2` 112, `d2m3` 113, `d2m4` 115, `d2m5` 225, `d2m6` 222, `d2m7` 207, `d2m8` 208, `d2m9` 249, `d2end` 229,
  `dwelldm2` 107, `dwelldm3` 102, `dwelldm7` 113.
- **Intermission and end tracks**: Dwell's `t_level.qc` sends the intermission track from worldspawn
  `track_intermission` (one map sets 4) and the end track from `track_end`, with worldtype-dependent defaults (2, 3 or
  5: the decompile's constant names are guessed by value). Copper's `target_music` (switch tracks on trigger, saved in
  `cdtrack`) is not in Dwell's progs and no Dwell map places it; Copper maps may.
- **Formats**: 13 OGG Vorbis and 17 MP3. Our build compiles `USE_CODEC_VORBIS` and `USE_CODEC_MP3` (and Opus, FLAC,
  WAV, mods); `bgmusic.c` finds `music/trackNN.<ext>` for any byte-sized track number. **Both play today.**
- **Duplicates**: 27 distinct contents for 30 files: `track03.mp3` = `track110.mp3`, `track113.mp3` = `track66.mp3`,
  `track255.mp3` = `track69.mp3` (18 MB). Kept as they are (the install is unmodified).
- **Case**: `Track107.ogg` has a capital T, which a case-sensitive file system (Linux, the Quest) would not find as
  `track107`. The installer renames it on install, and the engine's track names include `Track` too.
- **"As intended"**: the OST comes inside the release zip (179 MB of the 799 MB), so installing Dwell installs its
  music; the campaign's music folder is on the search path while a Dwell map plays and plays by the maps' own tracks.
  Copper custom maps from the Map Library play their packages' music the same way.

---

## 5. Detection

### 5.1 Two switches, as for AD, but one ruleset

| Switch | Set by | Effect |
|---|---|---|
| **Dwell data** | The engine finds a valid `dwell` folder (the installer's, or a `dwell`/`dwellv2p2` folder in an owned Quake root, validated by `progs.dat`'s hash) | Dwell-only entities spawn in any map (toolgun, custom maps, other campaigns), under the default ruleset |
| **Copper rules** (per map) | The engine, before spawn: the Dwell campaign; a Map Library package made for Copper or Dwell (Quaddicted's install folder `copper`/`dwell`, `vr_mapinstall.cpp`); or the entity lump's signals (5.2) | Copper's spawnflags, keys, world logic and numbers on shared classnames; Dwell's edits to them when the map is Dwell's |

Dwell is a campaign (entry 7 in `vr_campaign_registry.cpp`'s table) for the same reasons as AD: isolated `start`, its
`progs.dat`/`quake.rc`/menu art never used, saves record the campaign, the Main Menu and Map Library entries.

### 5.2 Signals and the false-positive check

- **Copper signals**: the 48 Copper-only classnames minus the compiler-only ones (`func_detail*`, `func_group`,
  `misc_external_map`), plus the worldspawn `_tb_mod` key naming `copper` or `dwell*` (TrenchBroom's game configuration:
  17 of Dwell's 24 maps carry `dwell*` in some spelling, 2 `copper`). Threshold 2, as AD's.
- **Dwell signals**: the Dwell-only classnames of 2.1 (one is enough once Copper's are 2).
- **Dwell's maps**: all 24 have 2 or more Copper signals (the thinnest: `d1m2`, `d2m9`, `dwelldm3`, `dwelldm7` with
  exactly 2), 20 have Dwell signals (`d1m1`, `d1m2`, `d1m7`, `d1m9` have none: the campaign recognises them).
- **False positives: none.** 0 of 205 official maps (id1 51, re-release id1 55, Hipnotic 18, Rogue 23, MG1 25, MG3 20,
  Dopa 13) and 0 of AD's 38 maps have a Dwell signal or 2 Copper signals.
- **Installed Map Library packages** (Steam folder's `qvr_addons`, 21 packages, 50 maps): one hit, `ancient`
  ("Ancient (v1.1)"), with 4 Copper signals. Quaddicted installs it into `{base}/copper/`: a **true positive**.
- **Quaddicted's index** (the cached `maps_index.txt`): 30 packages install into `copper/` and 2 into `dwell/`; 31 more
  mention Copper in their description (most "tested with Copper, not required": vanilla maps, which keep id rules unless
  their signals say otherwise).
- **Cross-detection with AD**: `func_explobox`, `item_backpack` and `trigger_timer` are names of both mods. The detector
  scores the rulesets together, and a name two of them share is nobody's signal (section 8, S1).

---

## 6. Engine needs: the probe (2026-11-19)

Before any feature code, the build of the day ran Dwell's 24 maps headless: 23 loaded and ran, and 2,594 placements of
42 classnames had no spawn function. What it asked of the engine is built:

- a campaign entry, because the campaign switch at `map` drops an unknown game folder;
- `ED_ParseEdict` skips a function-typed key that names an unknown function, with one warning, where it used to stop the
  server (`d2end` sets `"think" "bmodel_vanish"`);
- the ruleset detector, the spawn-prefix table and the coop spawn filter of section 8.

---

## 7. Installer

- **Component** `dwell` ("Dwell, free, by Fairweather and the Dwell team: two episodes, 24 maps, music included"). **On
  by default, recommended**, as the author asked: `Dwell.OnByDefault` (Installer Core, `Packaging/Dwell.cs`), on the
  third-party path AD uses (`ModComponent`).
- **Pinned file** `dwellv2p2.zip`, **384,629,995 bytes**, SHA-256
  `15bbc5dc0eb3fee5763835cea1aa62ab263545ca8c04aaa019982d45d1e8d11d`. In `Misc/release/support_assets.json` and
  `BuiltInComponents`, overridable by latest.json's `components.dwell`, as AD's.
- **URLs in order**:
  1. `https://www.quaddicted.com/files/by-sha256/15/15bbc5dc0eb3fee5763835cea1aa62ab263545ca8c04aaa019982d45d1e8d11d/dwellv2p2.zip`
  2. `https://www.quaddicted.com/filebase/dwellv2p2.zip`

  Slipseer (`resources/dwell.21/download`) is not used: its hash was never checked. (ModDB is a landing page, not a
  direct link.) Never hosted by us: the ripped third-party models (section 1).
- **Install** into `<Quake VR base>/dwell/`, unmodified (the zip's `dwellv2p2/` folder renamed `dwell`, the READMEs kept
  beside it). Quaddicted's own packages already use `{base}/dwell/`. Music included; `Track107.ogg` renamed to lower case
  (section 4).
- **Size shown first**: 385 MB download, 800 MB on disk (the installer's units show 367 MB and 762 MB).
- The README placement: inside `dwell/`, so the install root stays clean and the uninstall removes them with the folder.
- **"I already have it"**: a `dwell` or `dwellv2p2` folder in an owned Quake root, validated by `progs.dat`'s hash (v2.2),
  used in place. Older Dwell versions reported, not used. The engine's `vr_campaign_status` reports it.

---

## 8. Simplification of the amalgamation

Three mechanisms used to answer one question ("which ruleset does this map speak?"): the campaign id range for MG, a
cvar with its own detector for AD, and a wrapper over both. Copper would have been a fourth. They were unified first
(P0.5), each step proven by the spawn census (TESTING.md, "The spawn census"). The audit with its table of gates is in
the log.

### 8.1 Built: P0.5

| Step | What there is now |
|---|---|
| **S1** One ruleset id | `Quake/vr/vr_rules.cpp`: a row for each ruleset (`ID`, `MG`, `AD`, `COPPER`...: name, import prefix, signals, threshold), a campaign to ruleset table, and one detector that scores every row together. A classname two rows both have is nobody's signal. The campaign's own ruleset decides first. Published as `vr_ruleset` before spawn; game code asks `VR_Ruleset()`, and `AD_Rules()` and `MG_WorldCampaign()` are wrappers of it. `vr_ruleset_info` prints the verdict and every row's signals. |
| **S2** One spawn-prefix table | `VR_Rules_SpawnName(classname, ours)` answers for `ED_SpawnFunction` and the toolgun: the ruleset's `<prefix><classname>` where its row plays it, else Quake VR's, else a content row's (`spawnsOutside`). MG's `MG_WorldGuard` stayed as it is: an engine row would print "no spawn function" where the guard removes the entity silently. |
| **S3** One spawnflag table, one spawn filter | `VR_SF_Bit` and `VR_SF_SpawnInhibited()` (`Quake/game/vr_spawnflags.cpp`). The filter stays in the spawn functions and not in `ED_LoadFromFile`, where it would run before their precaches. |
| **S4** One content-presence table | Skipped twice: the `vr_*_status` cvars carry four states that the menus, the installer and the tests read, so a bitmask would be added beside them and replace nothing. |
| **S5** One fog path | `Quake/game/vr_fog.cpp` (`VR_Fog_Set`, `VR_Fog_InfoEntity`, `VR_Fog_PushFrom`) for MG, AD and Copper. |
| **S6** One pickup path, numbers by ruleset | `Quake/game/vr_rules_numbers.cpp`, `VR_RN[]`: a row for each ruleset; ID, MG and AD rows are Quake's numbers. |
| **S7** Monster registration by archetype | AD's row format (`VR_AD_Mon`, `VR_AD_MonKd`) takes any monster on our own code (the `VR_ADM_OURS` bit); Dwell's are rows (`DW_MonsterRow`). Our own and MG3's monsters keep their per-class chains: moving them removes no code. |

---

## 9. What was built, by phase

Code comments cite these phases by name ("DWELL.md P2b") or by section number. The build notes, measurements and test
results of each are in the log under the same headings.

| Phase | What | Section |
|---|---|---|
| P0 | Analysis, plan, probe | 1-6 |
| P0.5 | The simplification, with no behaviour change | 8.1 |
| P1a | Copper's code compiled in, inert | 9.1 |
| P1b | Copper rules; Dwell's maps and Copper custom maps play | 9.2 |
| P2a, P2b | Dwell's entities; its monsters made VR-native; the bosses | 9.3, 9.4, 9.6 |
| P3 | Dwell's weapons and powerups on our player, as VR models | 9.5, 9.6, 9.9 |
| P4 | Copper's numbers, the fog path, d2m8's cost | 9.7 |

### 9.1 P1a: Copper's code, inert

Copper's code is `Quake/game/copper/` (`cu_<file>.cpp`), every name prefixed `cu_`. It came through a scripted import of
the pinned QuakeC (`copper_import.py`; in the history with AD's `ad_import.py` since 2026-12-22: ARCANE_DIMENSIONS.md
5.2) and was then converted to C++ with the rest of the game (2026-11-29, [QC_TO_CPP.md](QC_TO_CPP.md)).
Copper's CSQC and its `test.qc` were left out. Its spawn functions are reached only through the COPPER row and the
toolgun's explicit `cu_` names. Map keys Quake VR already has with the same type stay bare (`wait`, `delay`,
`speed`...); the others are `cu_<key>` fields. `check_copper_entities.py` checks Dwell's 24 maps' classnames and keys
against ours.

### 9.2 P1b: Copper rules, Dwell's maps

- **Campaign 7, `dwell`** (`vr_campaign_registry.cpp`, `vr_dwell.cpp`): `<root>/dwell` or `<root>/dwellv2p2` in any
  owned root, v2.2 only, by `progs.dat`'s size and SHA-256; `vr_dwell_status` (3: another version). Its folder never
  supplies its progs, `quake.rc`, `default.cfg` or the 64 files an official pak has (`vr_dwell_data.inc`, written by
  `Misc/quakevr/dwell_data.py`). It is marked experimental, as AD's is.
- **Copper detected**: its own classnames, Dwell's, and the worldspawn's `_tb_mod`; threshold 2. The Dwell campaign and
  a Map Library package made for Copper or Dwell play by it too.
- **`misc_explobox(2)` stays ours** under Copper: Copper's brush box died under our prop physics.
- **Map keys**: `ED_FindRulesetKeyField` fills `cu_<key>` in Copper maps, and a function key resolves to
  `cu_<function>`.
- **One adapter for our monsters** under every ruleset (`vr_rules_monsters.cpp`): delayed, angry, quiet and no-telefrag
  spawns. Every ruleset's `path_corner` hands our monsters to our `t_movetarget` (`VR_Rules_PathCornerTouch`).
- **Bridge** (`vr_copper_defs.cpp`, `vr_copper_bridge.cpp`): damage goes each way to the target's own code (`CU_Run`);
  Copper's `worldspawn` and `StartFrame` work runs in Copper maps; `target_autosave` runs `vr_autosave_now`.
- **Copper's own 11 models** (`v_axe2`, `s_explo2`, `debris1-3`...) ship with Copper, not with maps made for it: each is
  `VR_ModelOr(<Copper's>, <stock>)`.
- **Installer**: `Dwell.OnByDefault = true`.
- **Tests**: `Misc/quakevr/dwell_maps.sh` (every map loaded, saved, run and its exit chain; two Copper custom maps set
  up by `copper_custom_setup.py`), `vr_ad_test 199`.

### 9.3 P2a: Dwell's own entities

`Quake/game/dwell/` (GPL-2, headers credit the Dwell team), hand-written from Dwell's behaviour.

- **A content row** in `vr_rules.cpp` (`DWELL`, prefix `dw_`, never a map's ruleset): with Dwell's folder there, its
  entities spawn in any map with their own behaviour, and the toolgun's `dw_<name>` anywhere. `ownedClashes` with
  `clashesUnder` gives Dwell its `item_artifact_wetsuit` under Copper's rules and leaves Hipnotic's and AD's elsewhere.
- **Not rebuilt**: `monster_morph` and `monster_boss_egypt`, which no map places.
- **Monsters** (our monster start, `ai_*` and `T_Damage`, so stealth, smarter AI, infighting and parries work): the
  Kamikaze (40 health; bursts for 60 within 32 units, falling to 0 at 190), the Brute (600), the Construct (600, a
  flyer).
- **Guards in liquid**. Under Copper rules, walking and flying monsters that start in slime, lava or fully underwater
  keep their health while in that liquid. Leaving it clears the protection. Wet status still applies. D2M1 starts
  three ogres and two death knights in slime and two enforcers underwater. `dwell_maps.py` checks all seven.
- **Bosses** (`dw_bosses.cpp`): the Awoken (`d1end`, three phases through `th_survive`, a generic field: a monster's
  refusal to die) and the Sculptor (`d2end`).
- **Powerups**: Haste 20 s (refire x0.6), Berserk 30 s (melee x11, damage taken halved), Wetsuit 60 s (breath, a swim
  speed cap of 1.3x).
- **World**: `misc_crystal`, `func_fade`, `info_storycamera` (its pages are centre-printed 5 s each).

### 9.4 P2b: Dwell's monsters VR-native

- **Kamikaze**: head zone, never beheaded (it bursts), no rig (no death frames).
- **Brute**: rigged, beheading, limbs, knockdowns, corpse gibbing, its punch can be parried.
- **Construct**: no head zone and no rig (a crystal and stone machine that breaks into four pieces); armour sounds.
- **The Awoken**: a head zone and a box up to 140; as a boss, never beheaded or knocked down, no corpse, stealth off.
- **Test**: `Misc/quakevr/dwell_monsters_test.sh`, verdict by `dwell_monsters_check.py`.

### 9.5 P3: weapons and powerups on our player

- **Variants, not new weapon ids** (AD's precedent): each weapon shares its base weapon's ammo, holster, reloading,
  wheel slot, ammo screen and flat HUD, so a variant on the weapon record (`wi_dwvar`) gets all of that. The Rotary
  Shotgun is a super shotgun (20 pellets of 2, a shell, every 0.2 s), the Crystal Lance a lightning gun (a beam that
  pierces up to 8 bodies, 150 each). Identity rules: WEAPON_IDENTITY.md.
- The variant is saved with the record and crosses a level change in parm76. An AD upgrade and a Dwell variant exclude
  each other.
- The Rotary Shotgun and Crystal Lance also work without Dwell installed. Map pickups use the base
  game's models if Dwell is absent. The variant still determines the held and holstered models,
  weapon name, grip, firing behaviour and ammunition. See [weapon tests](WEAPON_IDENTITY.md#tests).
- The Rotary reloads as AD's Widowmaker (a tube, a handful at a time) and spins up before its first shot.
- A Crystal Lance beam shoves crates farther than a super shotgun blast. Pellets arriving at one
  spot share the crate's remaining speed allowance. Four pellets and one super nail carry the
  same momentum. `crateshot_test.py` compares them on 40 kg and 65 kg crates. `vr_ad_test 225`
  also checks that the beam actually strikes and moves a settled ragdoll without gibbing it.
- Armed grunts fire Dwell's shot from a Dwell weapon and drop it as one.
- Powerups show on the wrist gadget and the flat visor as text with seconds left (Dwell ships no icons), and tint the
  screen through AD's tint.
- **The Rifle was removed** (the author's note, 2026-11-23): no Dwell map places it. `weapon_rifle` stays a detection
  signal, slot 54 of `weapons.txt` stays empty, and `DW_VAR_RIFLE` in an older save is a plain shotgun.
- **Tests**: `dwell_weapons_test.sh` (`vr_ad_test 201`-`204`, `208`, `213`).

### 9.6 P3: Dwell's weapons as VR models; P2b: the bosses' motion

- **Recipes** (`vr_adweapons.cpp`; `vr_adweapon_models` prints them) make `progs/dw_shot3.mdl#vr` and
  `progs/dw_rail.mdl#vr` as they load from Dwell's own view models, read in place (`owned/dwell/<path>`) and pinned by
  their vertex and triangle counts.
- **Own records, not shared**: slot 52 (the Rotary) and 53 (the Lance) began as copies of slots 2 and 7 but are read
  alone. Tune 52 and 53; editing 2 or 7 changes neither. `vr_dwell_slots_check` asserts it.
- **Housings** ("dwellgun"): the ammo screens' frames are made with the models (`housing()`, `vr_screenstyle.cpp`).
- **`target_bullethell`** (`dw_bosses.cpp`, table `DW_HELL`): styles 1 to 8 and 0 for a random one; `d2end` uses 1 to 5.
  The shots are enemy projectiles, so a swing bats them back. For VR the aimed lines are slower (500 and 550 for Dwell's
  700 and 800), and a hit never pushes the player.
- **The Sculptor** lies flat while dormant, spins on its path, shields, teleports and rests between phases.
- **Tests**: `dwell_vrmodels_test.sh` (`vr_ad_test 205`-`207`), `vr_ad_test 200` (the fights).

### 9.7 P4: numbers, fog, d2m8

- **Copper's numbers** (S6 above): armour protection and pickup breakpoints, the megahealth's rot, key stacks, monsters'
  health and the enforcer's laser. A placed `item_backpack` is Copper's own in Copper maps. Test `vr_ad_test 209`.
- **The imports' one rule for look-alike bugs** (a precedence bug the mod shipped with): kept as shipped, unless the
  shipped reading changes what a Quake VR player gets and the mod's intent is plain; then fixed and marked "bug fixed as
  meant".
- **The Sculptor's box** is 288 units, so its ring's stones are inside it and shots meet its triangles (`vr_ad_test
  210`).
- **d2m8's cost** came from its 251 armed grunts, not from Dwell's code; the armed grunts' think LOD answered it
  (archive/ROUND25.md, "Armed grunts' cost on crowded maps").

### 9.8 Fixed after the first playtest (2026-11-21)

Music from Dwell's folder no longer plays over Quake's (`vr_music_which`, `music_test.sh`); its weapons can be picked
up; `start`'s rune gates open (Copper's spawn points fire their targets: `CU_PlayerSpawnedAt`); a deathmatch started on
a map without deathmatch starts uses the coop ones; the Kamikaze no longer bursts on sight. Details: archive/ROUND25.md
"expbugs". Test: `dwell_monster_fixes_test.sh` (`vr_ad_test 215`, `216`).

### 9.9 The author's weapon notes of 2026-11-21

- **The Crystal Lance as a two-handed lance** (`vr_dw_lance_pole`, on by default; off: the pistol of 9.6):
  `progs/dw_lance.mdl#vr`, made from Dwell's world model, slot 55. The other hand slides along the pole (`FREE_POLE` in
  `vr_twohand.cpp`, a weapon's Other Hand Anywhere 3: any long weapon can use it). Test `dwell_lance_test.sh`. How pole
  weapons are held now: [POLEWEAPONS.md](POLEWEAPONS.md).
- **The Rotary Shotgun as a gauntlet** (`vr_dw_rotary_gauntlet`, on by default; off: the super shotgun's grip):
  `progs/dw_rotary.mdl#vr`, held as the super nailgun is, slot 56, with a loading port on its inner side. Test
  `dwell_rotary_test.sh`.
- **Reliefs for Dwell and Quoth, option A** (the author's choice): reliefs made from their textures may not be shipped,
  so Setup makes them on the player's PC (Installer/README.md, "Reliefs for Dwell and Quoth"). `pbr_export_onnx.py`
  exported PBRify's two CC0 models to ONNX; onnxruntime runs them (DirectML, CPU fallback) and writes `<Quake VR
  folder>\reliefs\textures\pbr`, which the engine appends to its search path (`VR_AddReliefsPath`). Measured: 1,768
  reliefs in 115 s, 82 MB; Setup grew by 9.7 MB. The rejected options (the models run in the engine, a Python script for
  players, normal maps only) are in the log.

### Still open

- Copper's behaviour rules for our monsters in Copper maps: the ogre's rocket drop, nightmare refire, the end of
  infighting (section 2.4).
- Copper drops no monster that comes by a trigger to the floor; ours are dropped, unless the map throws them.
- The storybook camera's flight (`info_storycamera` only prints its pages).
- Dwell's weapons have no shell ejection port or magazine mounts of their own.
- The Awoken's scale was never reviewed in the headset.

---

## 10. Open questions

All six were answered on 2026-11-19: section 11.

---

## 11. The author's decisions (2026-11-19)

| # | Question | Decision | Phase |
|---|---|---|---|
| 1 | Weapons and monsters in Copper maps | **Ours everywhere** (our weapons, our vanilla monsters with VR melee, limbs, knockdowns), with Copper's keys, spawnflags and numbers applied to them in Copper maps. Copper's own code runs only the world logic (triggers, doors, trains, targets). | P1b |
| 2 | Source | The author contacts Fairweather/Khreathor for Dwell's source and their OK. Dwell is rebuilt on Copper's public source; the decompile is a behaviour reference only, never shipped. | P2 |
| 3 | Clashes `item_artifact_wetsuit`, `monster_morph` | **Dwell's own in Copper/Dwell maps**, the current owner (Hipnotic's/AD's, Rogue's) elsewhere; Dwell's version spawnable anywhere as `dw_<name>` by the toolgun. | P2/P3 |
| 4 | Dwell content outside Dwell maps | **Keeps its own Dwell/Copper behaviour** (content, not rules: AD's decision 9). | P2 |
| 5 | Installer default | **On by default from P1b's build** (when Dwell's maps play), not before. | P1b |
| 6 | Order | **S1-S3 land before Copper's import** (P0.5 before P1a). The author's standing direction with it: fewer special cases and bespoke branches. | P0.5 |
