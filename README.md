<p style="text-align: center" align="center">
<a href="https://ko-fi.com/vittorioromeovee"><img src="https://img.shields.io/badge/Ko--fi-Support%20me-FF5E5B?style=for-the-badge&logo=kofi&logoColor=white" alt="Support me on Ko-fi"></a>
<a href="https://paypal.me/vittorioromeocpp"><img src="https://img.shields.io/badge/PayPal-Donate-00457C?style=for-the-badge&logo=paypal&logoColor=white" alt="Donate with PayPal"></a>
<a href="https://discord.me/quakevr"><img src="https://img.shields.io/badge/Discord-Join%20us-5865F2?style=for-the-badge&logo=discord&logoColor=white" alt="Join the Discord"></a>
</p>

<br>

<p style="text-align: center" align="center"><img src="docs/images/quakevr-unleashed-wide.webp" alt="Quake VR: UNLEASHED" width="760"></p>

<p style="text-align: center" align="center">
<i>id Software's Quake (1996), rebuilt for virtual reality</i>
</p>

<p align="center">
<a href="https://www.moddb.com/groups/2026-mod-of-the-year-awards/features/editors-choice-mod-of-the-year-2026"><img src="art/moddb-2026/quake-vr-editors-choice-wide.svg" alt="ModDB Mod of the Year 2026 — Editor’s Choice for Best Unique Twist" width="280"></a>
</p>

<br>

Quake VR: UNLEASHED (**QVR:U**) is an opinionated VR mod for Quake (1996) by Vittorio Romeo.

The mod aims to give total freedom to the player, turning most interactions into physics-based ones and introducing fun
and immersive mechanics such as *dual wielding*, *melee*, *throwing*, *swimming*, *climbing*, and more.

The original campaign and all official mission packs are fully playable. QVR:U also features an in-game map browser to
play custom content from Quaddicted and Slipseer.

<table align="center">
<tr>
<td align="center" valign="top" style="padding: 12px">
<a href="https://www.youtube.com/watch?v=GFLCwhf_m-4"><img src="https://img.youtube.com/vi/GFLCwhf_m-4/mqdefault.jpg" alt="v1.1 Release Trailer"></a>
<br>
<a href="https://www.youtube.com/watch?v=GFLCwhf_m-4"><i><b>Quake VR: UNLEASHED 🔥 | v1.1 Release Trailer</b></i></a>
</td>
<td align="center" valign="top" style="padding: 12px">
<a href="https://www.youtube.com/watch?v=TRj7xRLuT64"><img src="https://img.youtube.com/vi/TRj7xRLuT64/mqdefault.jpg" alt="Release Trailer"></a>
<br>
<a href="https://www.youtube.com/watch?v=TRj7xRLuT64"><i><b>Quake VR: UNLEASHED 🔥 | Release Trailer</b></i></a>
</td>
</tr>
</table>

QVR:U runs on the [Ironwail](https://github.com/andrei-drexler/ironwail) engine and talks to your headset
through [OpenXR](https://www.khronos.org/openxr/). It is the successor of the
[original Quake VR](https://github.com/vittorioromeo/quakevr/tree/quakevr-old), which ran on QuakeSpasm-Spiked and
SteamVR's OpenVR (see [comparison](#compared-with-the-original-quake-vr)).

> [!WARNING]
> QVR:U is in active development. The PC version was playtested on a Meta Quest 3 through Virtual Desktop. Other
headsets and controllers should work through OpenXR but have not been tested. Expect rough edges, and please
[report](https://github.com/vittorioromeo/quakevr/issues) any issue.

---

[**Getting started**](#getting-started) | [**Configuration**](#configuration) | [**Features**](#features) | [**Compared with the original**](#compared-with-the-original-quake-vr) | [**Documentation**](#documentation) | [**Building from source**](#building-from-source) | [**Support**](#support) | [**Credits**](#credits-and-licence)

---

## Getting started

**Requirements:**

- An x64 Windows PC that can run PCVR. The graphics card needs Vulkan 1.3.
- A PCVR headset and an **OpenXR runtime**: VDXR (recommended), SteamVR, Meta Quest Link, or another.
- **Quake**, the full game, from [Steam](https://store.steampowered.com/app/2310/QUAKE/), GOG or Epic.
  - Optional, but highly recommended: the official mission packs and the re-release's newer campaigns.

**Installation:**

1. **Download and run `QuakeVR-Setup.exe`** from the latest release on the
   [Releases page](https://github.com/vittorioromeo/quakevr/releases/latest).
2. Start your OpenXR runtime (e.g. Virtual Desktop, SteamVR), put the headset on, and press **Play in VR** (or use the shortcuts on the desktop or in the Start menu).

The first start runs **VR Calibration**, which measures your height and body, then leads to the **VR Hub**, where you can select a campaign and start playing. The hub also leads to the tutorial and the firing range.

**Updating:**

- When a new version is out, the in-game menu will show an alert.
- Download and run the new `QuakeVR-Setup.exe`: it will automatically update your existing installation and keep your saves/settings.

> [!TIP]
> [docs/INSTALL.md](docs/INSTALL.md) has the details: each installer page, where everything goes, installing from the
`QuakeVR.zip` package by hand instead, the official campaigns, custom maps, HD textures, relit maps, performance and
troubleshooting.

> [!NOTE]
> The game connects to the internet, but sends nothing about you or your play. It only goes online for *update checks*,
custom *map downloads*, and downloading *relighting tools* when required, and for multiplayer: while you host an online
game, a small room service sees your public address so that friends can join by a room code
([MULTIPLAYER.md](docs/vr-port/MULTIPLAYER.md)).

## Configuration

**Default Meta Quest Touch controller bindings on VDXR:**

| Button | Action |
|--------|--------|
| Left stick | Move |
| Right stick | Turn |
| Left stick click | Switch between running and walking |
| Right stick click | Kick |
| Trigger | Fire / Curl index finger / Begin force grab (or the grip: *Force Grab Button*) |
| Grip | Grab / Hold / Climb |
| A | Jump |
| X | Nothing (free to bind) |
| B/Y | Eject that hand's magazine |
| Menu | Open in-game menu |

> [!WARNING]
> The SteamVR bindings might differ due to specific SteamVR settings.

> [!WARNING]
> The game was only tested on a Meta Quest Touch controller.

Every button can be rebound in-game in **Options > Locomotion and Controls > Controller Bindings** or with `bind` in the
console. They are named like gamepad keys (`RTRIGGER`, `LSHOULDER`, `ABUTTON`, ...): see
[docs/SETTINGS.md](docs/SETTINGS.md#controls-and-bindings) for more information. Keyboard keys are in **Options >
Keyboard, Mouse and Controller > Key Setup**.

The main menu's **Options** has the settings most people need.

The main menu's **VR Calibration** entry runs the calibration again. Worth checking first, all in **Options**:

1. **Height and hands:** *Height* (stand straight and pick *Set Height Now*), *World Scale*, *Floor Offset*; then
   *Show Controller* and the *Hand* rows (*Hand Forward* to *Hand Roll*) to line the drawn hands up with your real ones.
   - If shots go above or below where the gun seems to point, change *Hand Pitch* first.
2. **Moving:** *Move Towards* (head or a hand), *Default Speed*, *Swap Stick Functions*, the comfort *Vignette*,
   *Teleport*, and *Turning Mode* (smooth, or snap 30/45/90 degrees) with its speed or angle.
3. **Weapons and body:** *Weapon Grip* set to *Sticky* keeps weapons in your hand without holding the grip;
   *Two-Handed*, *Body Type*, *Wrist Gadget Arm*, the *Flashlight* and its side.
4. **Sound and display:** *Volume*, *Music Volume*, *HUD* (wrist gadget or status bar), *Crosshair*, *Headset Gamma*,
   *Render Scale* with its upscaling and foveated rendering, and *Graphics Presets*.

Everything else is in the main menu's **Advanced Settings**: there are over 2000 tweakable settings in this mod, so it
can be quite overwhelming. The search feature can help.

**Search:** the top-left corner's *Search* button finds any setting by its name or what it does, as you type, and opens its
page on it (a cvar's name works too, e.g. `vr_snap_turn`).

**Console:** the corner's *Console* button shows Quake's console with a keyboard under it, to type commands in the
headset: *Run* runs the line, *Tab* completes it, *Prev* and *Next* go through the history; the stick, the wheel or
Page Up and Down scroll the text.

> [!NOTE]
> The shipped settings are tuned for a fast PC. If frames drop, pick a lower preset in **Options > Graphics Presets**
(Off, Low, Medium, High as shipped, or Ultra) and lower *Render Scale* (**Options > Display and Graphics**) below 1.

**More:** every page ends with **Menu Detail**. *Standard* shows common options; *Advanced* shows every gameplay,
display and graphics setting; *Developer* adds the tuning pages, recording, debug and tests. A setting you changed has a
`*` by it; **Options > All Modified Settings** lists them all, and each page's *Reset This Page* puts its settings back.
[docs/SETTINGS.md](docs/SETTINGS.md) covers them.

**Starting over:** **Options > Reset Controls and Every Setting** restores the shipped settings and bindings (*Reset All
to Defaults*, above it, keeps your bindings and your calibration). Your settings are saved in
`quakevr\ironwail.cfg` in the install folder: delete it for a completely fresh start (VR Calibration then runs again).

## Features

> [!NOTE]
> For a more detailed explanation of each feature, see [docs/FEATURES.md](docs/FEATURES.md).

### Weapons

- **A weapon in each hand:** every weapon of Quake and both mission packs, with modelled grips, iron sights, a glowing
  ammo screen, recoil, muzzle flashes and tracers, and a button on top for a second ammo type.
- **Two-handed aiming** by the foregrip, an optional virtual stock, and weight: heavy guns lag, want two hands, and
  can be wrenched from your grip. Hands and barrels stop at walls.
- **Holsters** at your hips, chest and shoulders; reload by hand from the ammo pouch on your belt, or at a holster.
  **Hand grenades** from a pouch at your back.
- **New weapons to take:** knights' swords, the ogres' chainsaws (pull the cord), the grunts' burst rifles, the
  enforcers' laser rifles, crowbars from crates, and the grappling hook with a physical rope.

### Combat

- **Melee that reads real swings:** punches, blades, clubs and pistol-whips that land on the monster's real shape;
  axes that stick where you throw them.
- **Embedded blades:** a hard stab with a sword or a pointed blade, or a hard swing of an axe, stays in the body: slide it along its
  axis against the flesh, pull it out, let go and it stays and bleeds, grip it again or force grab it. A strong one staggers a light
  enemy, and you can move the body by the blade; heavy monsters and bosses don't budge. Thrown swords stick point first too. One
  setting, Combat > Embedded Blades.
- **Parry** with a weapon or crossed forearms (it stops the attack), **counter-attack**, **bash**, **shove**,
  **headbutt**, and **bat** spikes, lasers and grenades back. Catch grenades, or shoot them.
- **Bullet time**, from your wrist or a stick, with an optional Sandevistan mode.
- **Ragdolls and knockdowns:** corpses go limp as physical bodies you can drag and throw; a hard shove knocks a
  monster down to struggle back up, and off a ledge it always falls.
- **Stamina** and tired arms (optional), enemy shoves, and a **training dummy** that can be any enemy and fights
  back.
- **Positional damage** (headshots, arms and legs) and knockback in both directions.
- **Armed humanoids** (on by default): grunts, enforcers and knights carry real weapons, yours included; disarm them
  in a tug-of-war, shoot their armour plates off, and take what they drop. Monsters sneak and hunt with a stealth AI
  and find their way with a navmesh, through teleporters too.

### Physics and gore

- **Everything is physical:** thrown weapons, boxes, crates, rocks, explosive boxes you can stack and stand on, wall
  torches you take off the wall, gibs and heads, all rigid bodies with true-scale gravity. Throws are read from your
  hand as in Half-Life: Alyx and feel the same at any frame rate.
- **Force grab:** point, pull the trigger (or squeeze the grip: *Force Grab Button*), flick your wrist, and catch.
- **Gore you can tune:** blood on walls, you, your weapons and props (water washes it off), sticking and dripping gibs,
  small gibs and brain chunks, wounds, beheading, head pops and limb gore.
- **Fire and lightning:** flames spread over monsters, corpses and crates and smoulder out; lightning leaves arcs,
  convulsions and burns, on you too.

### Movement and body

- Smooth or teleport locomotion, smooth or snap turning, comfort options, and room-scale play with crouching,
  real jumps and leaning.
- **Swimming** with arm strokes, **climbing** ledges and rungs hand over hand, and the **grappling hook**.
- **Full body** with arms and legs (IK), three builds, your armour, wounds and powerups on it; hands fitted to what
  they hold. **VR Calibration** measures you at the first start.
- **Left- or right-handed**, every side-dependent option at once or one by one. **Haptics** for shots, hits,
  holsters and catches.

### Interface

- **Wrist gadget HUD:** health, armour, ammo and stamina on a CRT screen on your forearm, with the game's messages as
  a hologram. The classic status bar on a hand is still there.
- **Doom on your wrist:** a real game of Doom on the gadget's screen, running beside Quake: a touchscreen under your
  fingertip, or the gadget hand's stick while you look at it. Freedoom is included; your own DOOM (Steam, GOG, or
  `DOOM.WAD` dropped into `quakevr\doom\wads`) is found and played instead.
- **Flashlight** on your belt: a shadow-casting torch you switch, take in hand, flip with a flick, or clip on a gun
  or your head.
- **VR menus** with a laser, live previews, drop-down lists, **search** (with your recent results), a **console**
  with a keyboard, Menu Detail levels and per-page reset; **tips** for new players, also placed by mappers.

### Graphics and sound

- **Relit maps**, made on your PC **in the game** (one map or every map; the installer can queue them all for the
  first start) or by a script, with coloured light, ambient occlusion and lamps that light their rooms;
  **see-through water**.
- **HD textures:** the Quake Revitalization Project's, offered by the installer.
- A **darker, moodier look** like DarkPlaces: coloured dynamic lights, real-time shadows, bloom, lit particles,
  models lit by the map's lights, bump maps (Quetoo's material maps shipped), parallax and detail textures.
- **Teleporters that show where they lead**, live: you, your missiles and the monsters' sight pass through.
- **Water** with waves, reflections, refraction, caustics, splashes and foam; tone mapping and colour grades; an
  optional **retro look**; FSR/NIS upscaling and foveated rendering.
- **Spatial sound** with Steam Audio (HRTF, occlusion, reverb), physics sounds, and the soundtrack played from the
  Quake you own.

### Maps, campaigns and play

- **Quake and both mission packs** in one game, from a VR hub with a tutorial and a firing range. The re-release's
  **Dimension of the Past**, **Dimension of the Machine** (with its Horde mode) and **Dawn of the Machine** play
  natively in single player, when you own them. The free packs **Dwell**, **Quoth** and **Arcane Dimensions** (the last
  two experimental) play natively too: the installer offers all three.
- **Map Library:** browse [Quaddicted](https://www.quaddicted.com/)'s and [Slipseer](https://www.slipseer.com/)'s
  custom maps and download, install, uninstall and play them in the game. **Mods with their own game code don't run**:
  Quake VR's game code is C++ and has no QuakeC interpreter, so a map or mod that needs its own `progs.dat` is refused.
- **Multiplayer and bots** (FrikBot), co-op, deathmatch and splitscreen, with a fixed 72 Hz server tick: a **beta**,
  expect rough edges ([docs/vr-port/MULTIPLAYER.md](docs/vr-port/MULTIPLAYER.md)).
- The **Survival Arena**: waves of armed and armoured foes that grow with you.
- **Run Setup** before every new game: difficulty, a Classic / Light / Unleashed style, the gore preset, your
  starting weapons and mutators (Melee Only, Glass Cannon, Ironman, randomized pickups and enemies, more enemies).
- **VR or flat screen at the start**: the installer's two shortcuts (a headset or a monitor on the icon) say which;
  started any other way the game asks, and goes to VR after 15 seconds. VR that can't start plays on the flat screen
  and says why, with *Try VR Again*.
- **Flat-screen play** (`-flatscreenmode`, the installer's *Flat Screen* shortcut): Quake VR's physical game with a
  mouse and keyboard, guns held as in VR, ironsights, leaning, sliding, mantling and the force grab.
- **For recording and testing:** a spectator camera, slow motion and highlight markers for trailers; voice notes, an
  in-game checklist, a motion recorder and debug pages for playtesters.

## Compared with the original Quake VR

The [original Quake VR](https://github.com/vittorioromeo/quakevr/tree/quakevr-old) (the `quakevr-old` branch, up to
v0.0.7 beta) was built on QuakeSpasm-Spiked and OpenVR. QVR:U keeps its gameplay, with the QuakeC converted to
C++, and rebuilds the rest.

| | Original Quake VR (QSS + OpenVR) | QVR:U (Ironwail + OpenXR) |
|---|---|---|
| Engine | QuakeSpasm-Spiked (2020), converted to C++ | Ironwail 0.8.2. The VR code is (mostly) a separate module. |
| Headset API | OpenVR (SteamVR only) | OpenXR: SteamVR, Virtual Desktop (VDXR), Meta Quest Link and other runtimes, picked automatically |
| Controls | SteamVR Input bindings | Controller buttons are ordinary Quake keys: rebind them in the menus or the console |
| Installation | A separate folder: copy Quake's pak files into it (renamed, for the mission packs) | An installer: its own folder, your Quake read in place and never changed; the mission packs and the re-release's campaigns found automatically; updates replace only what changed |
| Body | A floating torso | A full body with arms and legs (IK) |
| HUD | Status bar on a hand | Wrist gadget with a CRT screen, or the status bar |
| Lighting | Quake's lightmaps (optional external `.lit` files) | Relit maps, real-time shadows, per-pixel lights, bump maps, bloom, tone mapping, a flashlight on your belt |
| New in combat | | Parry, bash, headbutt, bullet time, ragdolls and knockdowns, enemy weapons, hand grenades, batting projectiles back, physics props, gore |
| New in movement | | Swimming with strokes, leaning, climbing, the grappling hook's physical rope |
| Campaigns | Quake and the two mission packs | Also Dimension of the Past, Dimension of the Machine, Dawn of the Machine, Dwell, Quoth and Arcane Dimensions |

> [!WARNING]
> Saves and configs from the original Quake VR don't carry over.

## Documentation

For players:

- [docs/INSTALL.md](docs/INSTALL.md): installation in detail (the installer, or the zip by hand), OpenXR runtimes,
  mission packs and official campaigns, custom maps, HD textures, relit maps, performance, troubleshooting.
- [docs/RELIGHTING.md](docs/RELIGHTING.md): relighting your own copy of Quake's maps, for the relit look and
  see-through water, step by step.
- [docs/FEATURES.md](docs/FEATURES.md): every feature, and how to use it.
- [docs/SETTINGS.md](docs/SETTINGS.md): advanced settings, all the menu pages, console variables, config files.
- [docs/vr-port/MULTIPLAYER.md](docs/vr-port/MULTIPLAYER.md): hosting and joining games, room codes, dedicated servers,
  bots.
- [docs/vr-port/MAPPING.md](docs/vr-port/MAPPING.md): for mappers: making and testing maps for Quake VR.

[docs/README.md](docs/README.md) lists every document, with a line on each.

For developers (the project is in heavy development: a new build may not load old saves or settings, and players need the
same version to play together):

- [docs/BUILDING.md](docs/BUILDING.md): building the engine with its C++ game code and the release package, and the
  tool scripts.
- [Installer/README.md](Installer/README.md): the installer (C#, WPF): its build, command lines and tests.
- [docs/vr-port/RELEASING.md](docs/vr-port/RELEASING.md): making a release.
- [docs/vr-port/](docs/vr-port/): the port's design notes. [PLAYTEST.md](docs/vr-port/PLAYTEST.md) is the playtest
  guide, [TESTING.md](docs/vr-port/TESTING.md) how to test a change quickly, [ROUND30.md](docs/vr-port/ROUND30.md) the log of
  the current feedback round (the earlier rounds are in [archive/](docs/vr-port/archive/)), and there are deep dives
  into graphics, lighting, throwing, hitboxes and body IK.

## Building from source

On Windows you need x64, Visual Studio with the C++ desktop workload and its **C++ Clang tools for Windows** (the
engine is built by clang-cl). The game code is C++ (`Quake/game/`), built with the engine: no QuakeC compiler, no
`progs.dat` ([docs/vr-port/QUAKEC_MIGRATION.md](docs/vr-port/QUAKEC_MIGRATION.md) for modders coming from QuakeC).

- **Engine and game code:** CMake + Ninja with Visual Studio's clang-cl: in Visual Studio, File > Open > Folder on the
  repository and pick the `release` preset; or `cmake --preset release` then `cmake --build --preset release`, or
  `qvr build` (qvr.ps1) from a plain PowerShell (docs/vr-port/BUILD_SPEED.md, "Building with CMake on Windows").
- **Package:** `powershell -ExecutionPolicy Bypass -File Windows\package-quakevr.ps1 -Build`
  puts it in `dist\QuakeVR` and `dist\QuakeVR.zip`.
- **Installer:** `dotnet build Installer\QuakeVR.Installer.sln` (.NET 9 SDK): see
  [Installer/README.md](Installer/README.md).
- **Release:** one command, `Misc\release\make_release.ps1` (builds, tests, packages, tags and publishes on GitHub):
  see [docs/vr-port/RELEASING.md](docs/vr-port/RELEASING.md).
- **Linux** (VR through OpenXR): install the packages in [docs/vr-port/LINUX.md](docs/vr-port/LINUX.md#build), then
  `cmake --preset linux-release` and `cmake --build --preset linux-release` build the engine and the game code (with
  clang). Ready-made: the Flatpak, or the plain tarball
  `QuakeVR-linux-x86_64.tar.gz` (unpack, `./quakevr.sh`; glibc 2.38 or newer, the system's OpenXR runtime), both from
  the Flatpak CI job ([LINUX.md](docs/vr-port/LINUX.md#linux-tarball-2026-11-27)).
- **macOS and MinGW** (the Makefiles) build with a mock headset only.

[docs/BUILDING.md](docs/BUILDING.md) has the details.

## Support

QVR:U is *free* and *open-source*.

If you enjoy my work, please support the project on [Ko-fi](https://ko-fi.com/vittorioromeovee).

<p align=center>
<a href='https://ko-fi.com/P8D327QCSZ' target='_blank'><img height='36' style='border:0px;height:36px;' src='https://storage.ko-fi.com/cdn/kofi6.png?v=6' border='0' alt='Buy Me a Coffee at ko-fi.com' /></a>
</p>

Talk about it on [Discord](https://discord.me/quakevr), and report bugs and ideas on the [GitHub issues page](https://github.com/vittorioromeo/quakevr/issues).

## Coverage and pages elsewhere

- [Quake VR: UNLEASHED on UnflatVR](https://unflatvr.com/game/pcvr/quake-vr-unleashed-vittorioromeo/)

## Credits and licence

Quake VR: UNLEASHED is a project created by **Vittorio Romeo**. It builds on:

- **[Ironwail](https://github.com/andrei-drexler/ironwail)** by Andrei Drexler and contributors: a fast
  [QuakeSpasm](https://sourceforge.net/projects/quakespasm/) fork, which descends from FitzQuake and id Software's
  Quake. Ironwail's own features, such as playing the 2021 re-release content, the Mods menu and its HUD styles,
  are described in [its README](https://github.com/andrei-drexler/ironwail#readme).
- The **original Quake VR** and the ports it grew from: Fishbiter's and Zackin5's OpenVR ports, Dominic
  Szablewski's Oculus port, and Spike's QuakeSpasm-Spiked.
- Hand models by [CrazyHairGuy](https://www.crazyhairguy.com/). Weapon models are based on
  [Authentic Model Improvements](https://github.com/NightFright2k19/authmdl).
- The world's normal, specular and glow maps are from the [Quetoo](https://github.com/jdolan/quetoo) game data by
  Jay Dolan (jdolan) and contributors, made for Rygel's Texturepack Ultra (from the Quake Retexture Project and
  others; id Software's textures retextured), under
  [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/): see
  [quakevr/textures_quetoo/README.md](quakevr/textures_quetoo/README.md) for every author.
- The HD textures are the [Quake Revitalization Project](https://www.moddb.com/addons/quake-revitalization-project-archive)'s
  ([docs/vr-port/TEXTURES.md](docs/vr-port/TEXTURES.md): contents, credits, licence).
- Box3D (Erin Catto) for the physics, Steam Audio (Valve) for the spatial sound, Zancle (Vittorio Romeo), FrikBot
  (Ryan "FrikaC" Smith), the OpenXR SDK (Khronos), SDL2, GLM, FTEQCC, and ericw-tools. The Map Library's maps come
  from [Quaddicted](https://www.quaddicted.com/) and [Slipseer](https://www.slipseer.com/) (with Slipseer's permission),
  each credited to its author.

The full list, with the research and techniques used, is in [docs/vr-port/CREDITS.md](docs/vr-port/CREDITS.md).

QVR:U is free software under the **GNU General Public License v2** ([LICENSE.txt](LICENSE.txt)), like the Quake
engine it comes from. Quake's game data (maps, models, sounds, textures) belongs to id Software and isn't included:
you need your own copy of Quake.
