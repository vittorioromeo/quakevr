# Credits and attributions

Everyone and everything this port builds on, uses, or learned from. Kept up to date as work is done; please add to it
when something new is used. Licences are noted where code or data is included; ideas and techniques taken from
articles, talks and other engines' source are credited with where they came from.

## Code included or built upon

| What | Who | Licence | Where |
|---|---|---|---|
| **Quake** engine and QuakeC game code | id Software | GPL-2.0 | the whole engine, `Quake/game/` |
| **Ironwail** (the base engine) | Andrei Drexler and contributors | GPL-2.0 | the whole engine |
| **QuakeSpasm** | Ozkan Sezer, Eric Wasylishen, Sander van Dijk, Steven and contributors | GPL-2.0 | through Ironwail |
| **FitzQuake** | John Fitzgibbons ("johnfitz") | GPL-2.0 | through QuakeSpasm |
| **QuakeSpasm-Spiked** | Spike (David Walton) | GPL-2.0 | the original Quake VR's base |
| **vkQuake** ([Novum/vkQuake](https://github.com/Novum/vkQuake)) | Axel Gneiting and contributors | GPL-2.0 | ported 2026-11-14: the pushers' spatial grid (`sv_fastpushmove`), the physics fixes for entities freed mid-move (`sv_phys.c`; archive/ROUND25.md, "vkfixes", "vkperf") |
| **FTE QuakeWorld** ([fteqw](https://github.com/fte-team/fteqw)) | Spike (David Walton) and the FTE team | GPL-2.0 | ported 2026-11-14: the hull trace (`sv_fte_hulltrace`, off by default) |
| Mission packs' QuakeC (Scourge of Armagon, Dissolution of Eternity) | Hipnotic Interactive, Rogue Entertainment (released by id Software) | GPL-2.0 | `Quake/game/hip_*`, `Quake/game/rogue_*` |
| **Arcane Dimensions** 1.80 patch 1 QuakeC (`my_progs/` of `ad_v1_80p1final.zip`, SHA-256 `7ad993da...a7d`) | Simon "sock" O'Callaghan and the AD team (QC also by AndrewD, CoreyJ, Spike, EricW, and from the RRP/RMQ and Rubicon2 mods, Hipnotic and Rogue: AD's `ad_v1_80_credits.txt`) | GPL-2.0-or-later (AD's readme) | `Quake/game/ad/`, converted from the QuakeC that `Misc/quakevr/ad_import.py` generated (in git at bbc88b192; names prefixed `ad_`; reviewed patches listed in the script); AD's assets are read from the player's AD install, never shipped ([ARCANE_DIMENSIONS.md](ARCANE_DIMENSIONS.md)) |
| **Copper** QuakeC (github.com/itslunaranyo/copper, master `379dd5d`) | Lunaran, on id Software's 1.06 QuakeC (Copper's README) | GPL-2.0-or-later (its README; LICENSE: GPL-2.0) | `Quake/game/copper/`, converted from the QuakeC that `Misc/quakevr/copper_import.py` generated (in git at bbc88b192; names prefixed `cu_`; reviewed patches listed in the script); inert until Copper's ruleset is detected ([DWELL.md](DWELL.md)) |
| Official rerelease expansion QuakeC (Dimension of the Past, Dimension of the Machine, Dawn of the Machine) | id Software and MachineGames | GPL-2.0 (file headers also permit later versions) | native expansion ports under `Quake/game/`; [source provenance](OFFICIAL_QC_SOURCE.md). Their maps, models, sounds and language tables are read from the player's own copy, not shipped |
| **GLM** (OpenGL Mathematics) | G-Truc Creation | MIT / Happy Bunny | `Quake/vr/external/glm` |
| **OpenXR SDK** (loader and headers) | The Khronos Group | Apache-2.0 | `Windows/OpenXR` |
| **OpenXR core validation API layer** (`XrApiLayer_core_validation.dll`, built unchanged from [OpenXR-SDK-Source release-1.1.63](https://github.com/KhronosGroup/OpenXR-SDK-Source/releases/tag/release-1.1.63), the loader's version) | The Khronos Group, LunarG, Valve Corporation | Apache-2.0 | `quakevr/xr_layers` (the DLL, its manifest, `LICENSE.txt`, `NOTICE.txt` with the build options; loaded only in diagnostics mode: archive/ROUND22.md, "OpenXR core validation layer") |
| **SDL2** | Sam Lantinga and contributors | zlib | `Windows/SDL2` |
| **AMD FidelityFX Super Resolution 1** (`ffx_fsr1.h` v1.20210629: EASU upscaling, RCAS sharpening; [GPUOpen-Effects/FidelityFX-FSR](https://github.com/GPUOpen-Effects/FidelityFX-FSR)) | Advanced Micro Devices, Inc. | MIT | `Quake/vr/external/fsr1` (unchanged; its GLSL path compiled by `vr_upscale.cpp`, with a stand-in for the few `ffx_a.h` helpers it uses) |
| **NVIDIA Image Scaling SDK** v1.0.3 (`NIS_Scaler.h`, `NIS_Config.h`; [NVIDIAGameWorks/NVIDIAImageScaling](https://github.com/NVIDIAGameWorks/NVIDIAImageScaling)) | NVIDIA Corporation & affiliates | MIT | `Quake/vr/external/nis` (unchanged; the scaler's GLSL compute path and the config/coefficients, in `vr_upscale.cpp`) |
| **Box3D** 0.2.0 (alpha; main `042be58`, 2026-11-25, [erincatto/box3d](https://github.com/erincatto/box3d)): rigid-body physics, the successor to Box2D | Erin Catto | MIT | `Quake/vr/external/box3d` (the library sources and headers, a few local changes marked `QVR` and listed in its README.md; used by `vr_box3d.cpp`, run on the engine's job pool) |
| **Recast/Detour** 1.6.0 (tag `v1.6.0`, commit `6dc1667`, [recastnavigation/recastnavigation](https://github.com/recastnavigation/recastnavigation)): navigation-mesh building and pathfinding for walking monsters | Mikko Mononen and contributors | zlib | `Quake/vr/external/recastnavigation` (Recast's sources and headers unchanged, Detour's with our changes marked `QVR`, listed in its `README.md`; with its `License.txt`; used by `vr_nav.cpp`) |
| **Opus** 1.6.1 ([opus-codec.org](https://opus-codec.org/), [xiph/opus](https://github.com/xiph/opus); release tarball SHA-256 `6ffcb593207be92584df15b32466ed64bbec99109f007c82205f0194572411a1`): the voice chat's codec | Xiph.Org Foundation, Skype Limited, Octasic, Jean-Marc Valin, Timothy B. Terriberry, CSIRO, Gregory Maxwell, Mark Borgerding, Erik de Castro Lopo, Mozilla, Amazon and contributors | BSD-3-Clause | `Quake/vr/external/opus` (unchanged float-codec sources and headers, without the optional DNN parts, with its `COPYING`; used by `vr_voice.cpp`; shipped as `licenses/opus.txt`) |
| **RNNoise** 0.2 ([xiph/rnnoise](https://github.com/xiph/rnnoise), release `v0.2`; tarball SHA-256 `90fce4b00b9ff24c08dbfe31b82ffd43bae383d85c5535676d28b0a2b11c0d37`): the voice chat's noise suppression, with its built-in model | Jean-Marc Valin, Xiph.Org Foundation, Mozilla, Amazon and contributors | BSD-3-Clause | `Quake/vr/external/rnnoise` (unchanged library sources, headers and model data with its `COPYING`; used by `vr_voice.cpp`; shipped as `licenses/rnnoise.txt`) |
| **curl** 8.24.0 ([curl.se](https://curl.se); `curl-8.24.0.tar.xz`, SHA-256 `fc2186817a3966cc99567da5d7284bcd5ed0538d654a634f666ebeeeebe4b174`): the Windows build's downloads (the Map Library, add-ons, the update check) | Daniel Stenberg and contributors | curl (MIT-like) | `Quake/vr/external/curl` (the library files our settings use, unchanged, with its `COPYING` and our `qvr/curl_config.h`; used by `Quake/filelist.c`; shipped as `licenses/curl.txt`) |
| **FLAC** 1.5.0 ([xiph.org/flac](https://xiph.org/flac/); `flac-1.5.0.tar.xz`, SHA-256 `f2c1c76592a82ffff8413ba3c4a1299b6c7ab06c734dee03fd88630485c2b920`): the Windows build's FLAC music decoder | Josh Coalson, Xiph.Org Foundation and contributors | BSD-3-Clause (libFLAC) | `Quake/vr/external/flac` (the decoder's sources and headers, unchanged, with `COPYING.Xiph` and our `qvr/config.h`; used by `snd_flac.c`; shipped as `licenses/flac.txt`) |
| **mpg123** 1.34.1 ([mpg123.de](https://www.mpg123.de); `mpg123-1.34.1.tar.bz2`, its signature checked): the Windows build's MP3 music decoder | Michael Hipp, Thomas Orgis and contributors | LGPL-2.1 | `Quake/vr/external/mpg123` (libmpg123's sources, unchanged, with its `COPYING` and our `qvr/config.h`: the portable C decoder; used by `snd_mpg123.c`; shipped as `licenses/mpg123.txt`) |
| **libogg** 1.3.6 and **opusfile** 0.12 ([xiph.org](https://xiph.org/); `libogg-1.3.6.tar.xz`, `opusfile-0.12.tar.gz`, SHA-256s in their READMEs): the Windows build's Opus music, on the Opus above | Xiph.Org Foundation and contributors | BSD-3-Clause | `Quake/vr/external/ogg`, `Quake/vr/external/opusfile` (unchanged but for opusfile's upstream fix 0a4cd79, CVE-2022-47021; used by `snd_opus.c`; shipped as `licenses/ogg.txt`, `licenses/opusfile.txt`) |
| **libxmp-lite** 4.7.4 ([libxmp/libxmp](https://github.com/libxmp/libxmp); `libxmp-lite-4.7.4.tar.gz`, SHA-256 `d4b6108b6e8c7ecc106403bc4bab28fb46686867a7b5247567371ad557634c12`): the Windows build's MOD, S3M, XM and IT music | Claudio Matsuoka, Hipolito Carraro Jr and contributors | MIT | `Quake/vr/external/libxmp-lite` (its sources, unchanged, with its `README` (the licence); used by `snd_xmp.c`; shipped as `licenses/libxmp-lite.txt`) |
| **stb_vorbis** 1.22 ([nothings/stb](https://github.com/nothings/stb), via miniaudio's `extras/stb_vorbis.c`; SHA-256 `4c7cb2ff1f7011e9d67950446b7eb9ca044f2e464d76bfbb0b84dd2e23e65636`): the Ogg Vorbis music decoder (the Quest's, and Windows' since 2026-12-20) | Sean Barrett and contributors | MIT or public domain | `Quake/vr/external/stb_vorbis` (unchanged single file with its `LICENSE`; used by `snd_vorbis.c`; shipped as `licenses/stb_vorbis.txt`) |
| **ONNX Runtime** 1.22.0 ([microsoft/onnxruntime](https://github.com/microsoft/onnxruntime), NuGet `Microsoft.ML.OnnxRuntime.DirectML`): runs the relief models in Setup (DirectML, CPU fallback) | Microsoft Corporation and contributors | MIT | the installer only (`Installer/src/QuakeVR.Installer.Core/Reliefs`); not in the game |
| **PBRify** 1.7.2 normal and height models (exported to ONNX by `Misc/quakevr/pbr_export_onnx.py`) | the PBRify authors | CC0-1.0 | `Installer/src/QuakeVR.Installer.Core/Reliefs/Models/`: Setup's "Make reliefs for Dwell and Quoth" runs them on the player's own copies; nothing made from Dwell's or Quoth's files is shipped |
| **Tracy** 0.14.1 ([wolfpld/tracy](https://github.com/wolfpld/tracy)): optional profiler client, only compiled in the Release-Tracy configuration | Bartosz Taudul | BSD-3-Clause | `Quake/vr/external/tracy` (unmodified `public/` client; bridge in `vr_tracy.cpp`) |
| **mimalloc** 3.5.4 (tag `v3.5.4`, commit `f8401bef`, [microsoft/mimalloc](https://github.com/microsoft/mimalloc)): the general-purpose allocator serving the process's heap (malloc/free, new/delete) | Daan Leijen, Microsoft Corporation | MIT | `Quake/vr/external/mimalloc` (unchanged library sources and headers with its `LICENSE`; the override: `vr_crtheap.c`) |
| **Steam Audio** 4.8.1 ([ValveSoftware/steam-audio](https://github.com/ValveSoftware/steam-audio), release `v4.8.1`): HRTF binaural rendering, occlusion and transmission, reflections and reverb (the spatial audio, archive/ROUND21.md "Spatial audio (Steam Audio)") | Valve Corporation | Apache-2.0 (the library bundles Intel IPP, FFTS, PFFFT, MySOFA, Embree, the CIPIC HRTF database and others under their own licences: `THIRDPARTY.md`) | `Quake/vr/external/steamaudio` (the C headers and `phonon.dll` for Windows x64, unchanged; loaded at run time by `vr_steamaudio.cpp`) |
| **Zancle** (commit `e5abd2cc`, [vittorioromeo/zancle](https://github.com/vittorioromeo/zancle)): the containers, strings, threads and utilities the VR code is written on, instead of the C++ standard library | Vittorio Romeo (a fork of SFML: Laurent Gomila and the SFML contributors); moodycamel's concurrent queue by Cameron Desrochers | zlib (moodycamel's queue: simplified BSD; its semaphore: zlib) | `Quake/vr/external/zancle` (upstream's files, unchanged; `license.md`, its README) |
| **FrikBot X** 0.10.2 (the bots) | Ryan "FrikaC" Smith | Public domain (its notice kept in `Quake/game/frikbot/bot.cpp`) | `Quake/game/frikbot/` |
| **FTEQCC** (QuakeC compiler) | the FTE team | GPL-2.0 | used to build `progs.dat` |
| **ericw-tools** 2.0.0-alpha11 (`light`, used by `relight_maps.py`, `relight_quakevr_maps.py` and the in-game relighting, `vr_relight.cpp`; `qbsp`, `vis` and `light` for `vrexample` and the TrenchBroom profiles; [release](https://github.com/ericwa/ericw-tools/releases/tag/2.0.0-alpha11)) | Eric Wasylishen, Kevin Shanahan (Tyrann), David Walton (Spike) and contributors | GPL-3.0 | `light.exe` shipped unchanged in the package's `quakevr/tools/ericw-tools` (with `gpl_v3.txt` and a notice saying where its source is), run as a separate program by the in-game relighting: an aggregate, not linked (docs/RELIGHTING.md, "ericw-tools' licence"); the committed `quakevr/maps` are its output |
| **Embree** 4 (`embree4.dll`) and **oneTBB** (`tbb12.dll`, `tbbmalloc.dll`), the libraries ericw-tools' `light` needs | Intel Corporation | Apache-2.0 | shipped beside `light.exe` in `quakevr/tools/ericw-tools` (its release zip's, unchanged; `LICENSE-embree.txt`) |
| **doomgeneric** (commit `dcb7a8db`, [ozkl/doomgeneric](https://github.com/ozkl/doomgeneric)): Doom with a few platform functions, the wrist gadget's Doom (docs/vr-port/DOOM.md) | ozkl; built on **Chocolate Doom** (Simon Howard and contributors) and the **Doom** source release (id Software, 1997) | GPL-2.0 | `Quake/vr/external/doomgeneric` (upstream's files with small `QVR_DOOM` patches listed in its `README.QVR.md`; `LICENSE`), built into `qvr_doom.dll` with `Quake/vr/doom/qvr_doom_dll.c` |
| **TrenchBroom** 2026.2's `Quake.fgd` and Quake game configuration ([TrenchBroom](https://github.com/TrenchBroom/TrenchBroom); the FGD by autolycus, CZG and later authors) | the TrenchBroom authors | GPL-3.0 | `Misc/trenchbroom/vendor/Quake.fgd` (unchanged), the base of `Misc/trenchbroom/QuakeVR/GameConfig.cfg` and `quakevr.fgd` (docs/vr-port/MAPPING.md) |

## Contributors

- **Kasper Olesen (kblood)**: the Steam Frame port (PR #75, a native Linux ARM64 + OpenXR build first run on the
  headset in October 2026). From it: the Steam Frame controller profile (`XR_VALVE_frame_controller_interaction`, its
  bindings tested on the headset), `-vr-hide-mirror` (now `-hidemirror`; no desktop window on a standalone headset) and the pause when
  the headset is taken off (`XR_EXT_user_presence`, `vr_xr_user_presence`); also the Turnip findings
  (`TU_DEBUG=sysmem`). His commits keep his authorship, or carry a `Co-authored-by` line where we re-did them on our
  code.

## Quake VR (the original port)

- The original Quake VR by Vittorio Romeo. It was built on these ports:
  - [Fishbiter's OpenVR port](https://github.com/Fishbiter/Quakespasm-OpenVR);
  - [Zackin5's OpenVR port](https://github.com/Zackin5/Quakespasm-OpenVR);
  - [Dominic Szablewski's (Phoboslab) Oculus port](https://github.com/phoboslab/Quakespasm-Rift);
  - QuakeSpasm-Spiked.
- **Hand models** with finger tracking: [CrazyHairGuy](https://www.crazyhairguy.com/).
- **Weapon ironsights:** based on the [Authentic Model Improvements](https://github.com/NightFright2k19/authmdl) project.
- **Models:** many of the models in Quake VR's game folder (`quakevr/progs/`) come from the
  [Authentic Model Improvements](https://github.com/NightFright2k19/authmdl) project (NightFright and contributors).
- **Beta testers:** carn1x, GeekyGami, Sly VR.
- **QuakeC and engine help:** Spike.

## Data and assets

- **Freedoom** 0.13.0 (Phase 1 and Phase 2: `freedoom1.wad`, `freedoom2.wad`, [freedoom.github.io](https://freedoom.github.io), the release zip's SHA-256 checked against its signed CHECKSUM): the free IWADs the wrist gadget's Doom plays when the player owns no DOOM. Contributors to the Freedoom project, BSD-3-Clause: `quakevr/doom/FREEDOOM-COPYING.txt`, `FREEDOOM-CREDITS.txt`, shipped unchanged. id Software's DOOM WADs are never shipped: the player's own are found (Steam, GOG, `quakevr/doom/wads`).
- Quake's own models, sounds, textures and maps belong to id Software. The player's copies are used; `relight_maps.py`
  re-lights them locally and nothing derived from them is distributed.
- **Dwell** v2.2 (`dwellv2p2.zip`): two episodes on Copper by Fairweather (project lead) and the Dwell team, from its
  README: Alekswithak (lead composer), Bal, bmFbr, Danz, Greenwood, h4724, JCR, Juzley, Khreathor, Makkon, Markie,
  Mazu, Pinchy, PoolboyQ, ptoing, Shamblernaut and VoidForce (level design, QuakeC, models, textures, sounds, music and
  art). Its maps, models, sounds and music are read from the player's install (the installer downloads the authors'
  zip from Quaddicted, unmodified); none of it is shipped, and its `progs.dat` is never run: its maps play by Copper's
  rules (Lunaran's Copper, above; [DWELL.md](DWELL.md)). Underdark Overbright (Lunaran and Scampie) and other Copper
  maps come through the Map Library, their authors'.
- **The Map Library** (`vr_mapindex.cpp`, `vr_mapinstall.cpp`) lists and downloads custom maps from
  [Quaddicted](https://www.quaddicted.com/) (its package index, `https://www.quaddicted.com/api/v1/`, and its
  downloads), run by Spirit and the Quaddicted contributors, and from [Slipseer](https://www.slipseer.com/)
  (`vr_slipseer.cpp`: its map pages read at a person's pace, with the site's permission, 2026-11-11), whose maps the
  page credits to their authors and to Slipseer. Nothing of it is shipped: the index, the pages and the maps are
  fetched by the player's game, and each map stays its authors'. (`Misc/quakevr/slipseer_fixtures/` holds trimmed
  copies of three Slipseer pages, test data only.)
- **Ko-fi's logo** (`quakevr/gfx/vr/kofi_symbol.png`, the installer's `Assets/kofi_symbol.png`) is Ko-fi's (ko-fi.com),
  unaltered from its brand assets, used only to link to the author's Ko-fi page (the menus' version box).
- **Generated by this port's scripts** (`Misc/quakevr/`): the body (`make_vrbody.py`), the bloody hand skins
  (`make_bloody_hands.py`), the view models' round-21 details and edge wear
  (`polish_weapons.py` with `mdlpolish.py`, on top of the port's own weapon models). All colours are taken from
  Quake's palette and its own models (for example, the armour colours come from `progs/armor.mdl`). `mdlpolish.py`
  embeds Quake's palette (id Software's `gfx/palette.lmp`, as GPL tools such as ericw-tools embed it) to match
  colours.
- **Enemy footsteps** (`make_footstep_sounds.py`, `quakevr/sound/vr/step_*.wav`): boots, metal and bare feet synthesised,
  nothing recorded. The great bare feet and the worn pack's rip are recordings, cut by `make_recorded_steps.py` (its header has
  the steps), all [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/), each page checked to say so; Freesound's HQ MP3
  previews, as the originals need a login:
  - `step_thud1..5.wav`: [542858](https://freesound.org/people/thebestmaker/sounds/542858/) *Giant footsteps*, thebestmaker
    (stamps at 0.64, 2.13, 3.42, 4.73 s) over [721601](https://freesound.org/people/DasWaff/sounds/721601/) *Giant step*, DasWaff
    (its stomps at 0.70 and 1.09 s, low-passed at 900 Hz).
  - `pack_rip.wav`: [591527](https://freesound.org/people/Rudmer_Rotteveel/sounds/591527/) *Cloth Rip Even Long*, Rudmer_Rotteveel
    (the first 0.62 s of the tear).
  - `armor_crack.wav`: [51263](https://freesound.org/people/RutgerMuller/sounds/51263/) *Metal Cracking 2.wav*, RutgerMuller
    (0.42 s from its crack at 1.281 s, at 0.85 its rate, over the same crack an octave down low-passed at 2.5 kHz; lightly driven).
- **Synthesised sounds** (`make_sounds.py`, in `quakevr/sound/vr/`): made from sine partials and filtered noise by
  the script, with no recordings. They are the headshot tick, the shells' tinks, the shove, bash, parry-bash and
  parry, and (round 21) the pommel, hilt and butt knocks `pommel1..3.wav`.
- **The body's clothes and pauldrons** (`make_vrbody.py`; the pauldrons are a .blend now) follow the Quake ranger, id Software's
  `progs/player.mdl` and its skin: his vest, belt, camouflage trousers, thigh plates, boots and quilted pauldrons, in
  his skin's own palette colours. Nothing of the model itself is copied.
- **The ogres' chainsaw** (`progs/v_chainsaw.mdl`, made by `make_chainsaw.py`) is cut out of Quake VR's own ogre model
  (`quakevr/progs/ogre.mdl`, from the same project as the knights below), with its skin; the cord's handle is added. Its
  sounds (`sound/vr/saw_*.wav`) are recordings: see "Chainsaw sounds" below.
- **The crowbar** (`progs/v_crowbar.mdl`, its skin and normal map; `quakevr/sound/vr/crowbar_hit1..3.wav`,
  `crowbar_wall1..2.wav`) is our own: built and painted from scratch by `make_crowbar.py`, its sounds synthesised by
  `make_sounds.py` (a design inspired by Half-Life's crowbar; nothing of Valve's or id's is used).
- **The grunts' shotgun and the enforcers' laser rifle** (`progs/v_gruntgun.mdl`, `v_enfrifle.mdl`, made by
  `make_enemyguns.py`) are cut out of Quake VR's own soldier and enforcer models (`quakevr/progs/soldier.mdl`,
  `enforcer.mdl`, from the same project as the knights below), with their skins; the pistol grips, trigger guards, bands
  and bolt heads are added (`mdlpolish.py`).
- **The knights' swords** (`progs/v_ksword.mdl`, `v_hksword.mdl`, made by `make_swords.py`) are cut out of Quake VR's
  own knight models (`quakevr/progs/knight.mdl`, `hknight.mdl`), and the engine hides those swords in the models'
  death frames. These models appear to come from the
  [Authentic Model Improvements](https://github.com/NightFright2k19/authmdl) project. Its credits give the knight to
  **Lunaran**, and a Death Knight converted from the Quake remaster to **MachineGames / Nightdive Studios**
  (**Chillo** remade many others; **Seven** made fixes). *To confirm:* which of these made Quake VR's two models.

### Model packs evaluated (round 21, archive/ROUND21.md "Model bump maps")

Nothing of these is shipped or used by default; they are listed as the evaluation's record.

- **Quake Reforged, "Quake Monster Pack" (the Bestiary), high version** by Alfader and Nergal
  ([quakeone.com/reforged](https://quakeone.com/reforged)). Downloaded once for evaluation from its official page:
  `QR_QuakeBestiary_2048.7z`, <https://quakeone.com/reforged/Bestiary/files/QR_QuakeBestiary_2048.7z>,
  207,728,813 bytes (SHA-256 `1b34eb462f01674f6b28f1244cbe61fb05fa2fda5d2b7ce3d8e87e9c500cfd3e`), kept outside the
  repository (`C:\OHWorkspace\downloads\reforged_bestiary\`). Licence (the project's FAQ): free to use in any
  project if the credits name the project and its URL; "delivered ... under the GPL license", modifications to be
  reported to the authors; "the terms of license may change". Not redistributed here. Verdict: not used (its skins
  are repaints in another palette and self-lit through their `_luma`, and they fit id's original models, not Quake
  VR's). How to try it anyway: archive/ROUND21.md.
- **Authentic Model Improvements / Authentic Models for Quake** (NightFright and contributors;
  [github.com/NightFright2k19/quake_authmdl](https://github.com/NightFright2k19/quake_authmdl)): faithful, 8-bit, no
  normal maps; Quake VR's monster models already appear to come from it (above).
- **QRP (Quake Retexturing Project) item textures** (qrp.quakeone.com): hi-res skins for id's original weapon and item
  models, no model normal maps found; not downloaded.

### Water sounds (`quakevr/sound/vr/`)

Recordings from [Freesound](https://freesound.org), all released under
[CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (public domain: no attribution needed, credited here
anyway). They replace round 15's synthesized water sounds (`make_sounds.py` no longer makes them). Each was taken from
Freesound's high-quality preview, cut at the times below, high-passed at 40 Hz, mixed to mono, resampled to 22050 Hz
(16-bit PCM, like the port's other sounds), trimmed to start 5 ms before the sound, faded in and out, stray clicks in
the tail held down, and brought to a loudness matched to Quake's own splashes (the loudest 200 ms, band-limited as
Quake's mixer plays it) with a look-ahead peak limiter (at most 6 dB off the peaks, which stay at -1 dBFS). The engine
picks one of the variants at random (`vr_physics.cpp`, `variant`). Round 20's notes (`ROUND20.md`, removed 2026-10-06; git history) have the details.

| Files | Used for | Source (Freesound id: title, author) | Cut (s) |
|---|---|---|---|
| `splash_big1..3.wav` | a body, a rocket, a heavy thing going in | [585744](https://freesound.org/people/Nox_Sound/sounds/585744/): *Foley_Natural_Water_Jump_Mono.wav*, Nox_Sound | 0.02-1.9, 5.15-7.0, 9.62-11.5 |
| `splash_big4.wav` | the same | [434978](https://freesound.org/people/felix.blume/sounds/434978/): *Water Splash* (diving into a pool), felix.blume | 0.08-1.9 |
| `splash_small1.wav`, `splash_small3.wav` | a hand or a gun slapping the surface; a thrown thing going in | [390391](https://freesound.org/people/N-RAZM/sounds/390391/): *Small_Splashes.wav*, N-RAZM | 2.50-3.30, 15.45-16.30 |
| `splash_small2.wav` | the same | [212143](https://freesound.org/people/qubodup/sounds/212143/): *SPLASH (by blaukreuz)*, qubodup, from [195877](https://freesound.org/people/blaukreuz/sounds/195877/) by blaukreuz (CC0 too) | 0.0-1.0 |
| `splash_small4.wav` | the same | [390006](https://freesound.org/people/morganveilleux/sounds/390006/): *moving around in water- woosh, splash*, morganveilleux | 4.95-6.0 |
| `splash_out1.wav` | a hand pulled out fast | [389987](https://freesound.org/people/morganveilleux/sounds/389987/): *coming out of water- woosh*, morganveilleux | 0.05-1.2 |
| `plip1.wav`, `plip2.wav` | a shot, a nail or a grenade into water | [50623](https://freesound.org/people/vibe_crc/sounds/50623/): *water_splash_10shots.wav* (stones into a bucket), vibe_crc | 13.94-14.30, 4.27-4.60 |
| `plip3.wav` | the same | [420227](https://freesound.org/people/14FPanska_Nemec_Petr/sounds/420227/): *37 - 2 Water drop - stone.WAV*, 14FPanska_Nemec_Petr | 0.10-0.45 |
| `plip4.wav` | the same | [272392](https://freesound.org/people/danhelbling/sounds/272392/): *Object Drops In Water.wav*, danhelbling | 0.42-0.80 |
| `shell_plip1..3.wav` | a spent casing dropping into water (round 21) | `plip1`, `plip3` and `plip4` above, pitched up 1.5, 1.4 and 1.65 times and cut to 0.2 s by `make_sounds.py` | |
| `slosh1..4.wav` | wading | [342932](https://freesound.org/people/ryansitz/sounds/342932/): *Wading in Shallow Water.wav*, ryansitz | 4.83-5.50, 6.30-6.95, 12.35-13.00, 24.20-24.95 |
| `stroke1..4.wav` | swimming strokes | [390006](https://freesound.org/people/morganveilleux/sounds/390006/): *moving around in water- woosh, splash*, morganveilleux | 1.15-2.05, 2.45-3.30, 3.55-4.50, 7.00-7.80 |
| `swim_soft1..3.wav`, `swim_hard1..3.wav` | a hand's stroke under water (2026-10-10) | `slosh1..3.wav` above, slowed to 0.58-0.78 of their speed, low-passed, their loudness evened out and laid on a gentle swell, a few low bubbles added, by `make_sounds.py` (`swim_stroke`) | |
| `swim_top1..3.wav` | a hand's stroke at the surface (2026-12-22) | `stroke1..3.wav` above, slowed to 0.76-0.84 of their speed, low-passed, their loudness evened out and laid on a gentle swell, two low bubbles added, by `make_sounds.py` (`swim_stroke`) | |
| `rope_creak1..3.wav`, `rope_strain1..3.wav` | a climbable rope taking a player's weight (2026-12-22) | made by `make_rope_sounds.py` from `pack_rip.wav` (its thread pops), `phys/scrape_wood1..3.wav` and `reload_empty.wav` (credited in their own rows) | |

### Glass sounds (`quakevr/sound/vr/glass_*.wav`)

The shot-out lights' glass (2026-12-18; they replace round 28's synthesised ones). Recordings from
[Freesound](https://freesound.org), all released under [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/)
(public domain: no attribution needed, credited here anyway), each page checked to say so. Taken from Freesound's
high-quality MP3 preview (the originals need a login), cut by `Misc/quakevr/make_glass_sounds.py` (its header has the
steps): high-passed, started 5 ms before the sound, faded, brought to the loudness the synthesised ones had (as loud as
a crate's knock and smash) with a peak limiter taking at most 6 dB off the peaks (10 dB off the dropped tube's crash), 44100 Hz mono 16-bit (glass is
bright). The engine picks one of the three at random (`vr_shootlights_client.cpp`, `glassSound`).

| Files | Used for | Source (Freesound id: title, author) | Cut (s) |
|---|---|---|---|
| `glass_hit1.wav` | a lamp's glass hit and holding | [418194](https://freesound.org/people/deleted_user_3656686/sounds/418194/): *Hard Glass Impact*, deleted_user_3656686 | 0.00-0.40 |
| `glass_hit2.wav` | the same | [608677](https://freesound.org/people/eben-frostey/sounds/608677/): *Small Crack*, eben-frostey (high-passed at 1.5 kHz) | 0.20-0.45 |
| `glass_hit3.wav` | the same | [778608](https://freesound.org/people/BlondPanda/sounds/778608/): *Glass_Shards_Impact_05*, BlondPanda | 0.00-0.32 |
| `glass_break1.wav` | a lamp breaking | [126465](https://freesound.org/people/pillonoise/sounds/126465/): *lightbulb_smash.wav*, pillonoise | 0.97-2.20 |
| `glass_break2.wav` | the same | [558969](https://freesound.org/people/sandb1ns/sounds/558969/): *Fluorescent Lightbulb Break.wav*, sandb1ns | 0.00-1.25 |
| `glass_break3.wav` | the same | [365097](https://freesound.org/people/filmsndfx/sounds/365097/): *Fluorescent Bulb Drop_Empty Room.wav*, filmsndfx | 0.40-1.75 |

### Wind sounds (`quakevr/sound/vr/weather/wind_bed.wav`, `quakevr/sound/vr/weather/wind_gust.wav`)

Ours, synthesised by `Misc/quakevr/make_wind_sounds.py` (2026-12-19): a stand-in until recordings are picked.

### Thunder (`quakevr/sound/vr/weather/thunder_*.wav`)

Ours, synthesised by `Misc/quakevr/make_thunder_sounds.py` (2026-12-20): no recording in them. The player's own
`ambience/thunder1.wav` (id Software's) is played quietly under the nearer ones where their pak has it; it is not shipped.

### Rain sounds (`quakevr/sound/vr/weather/*.wav`)

The rain (2026-12-19; he picked them by ear). Recordings from [Freesound](https://freesound.org), all released under
[CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (public domain: no attribution needed, credited here
anyway), each page checked to say so. Taken from Freesound's high-quality MP3 preview (the originals need a login), cut
by `Misc/quakevr/make_rain_sounds.py` (its header has the steps): one channel, rumble cut, the steadiest stretch, its
end laid over its start so that it loops, every loop to the same loudness. Mono 16-bit, 44100 Hz; the two roofs 22050 Hz
(they have next to nothing above that rate's reach). The untouched downloads are not in the repository.

| Files | Used for | Source (Freesound id: title, author) | Cut (s) |
|---|---|---|---|
| `rain_light_bed.wav` | the rain all round, under an open sky | [200273](https://freesound.org/people/jmbphilmes/sounds/200273/): *Rain light 2 (rural)*, jmbphilmes | 32.1-52.1 |
| `rain_roof_wood.wav` | overhead, under a wooden roof | [414148](https://freesound.org/people/felix.blume/sounds/414148/): *Rain inside a small hut in the forest*, felix.blume | 52.3-70.3 |
| `rain_roof_stone.wav` | overhead, under any other roof | [466241](https://freesound.org/people/richwise/sounds/466241/): *Soft rain on a tile roof*, richwise | 289.0-307.0 |
| `rain_on_water.wav` | near, on a liquid | [827833](https://freesound.org/people/Sassaby/sounds/827833/): *Rain at Lake at Night - Easing Off*, Sassaby | 75.0-93.0 |
| `rain_on_foliage.wav` | near, on grass and leaves | [667775](https://freesound.org/people/yaya-dc/sounds/667775/): *Pluie calme sur feuilles, Nuit, Foret.wav*, yaya-dc | 4.9-22.9 |
| `rain_on_stone.wav` | near, on stone and the rest | [81731](https://freesound.org/people/silencyo/sounds/81731/): *Silencyo_RAIN_NIGHT_Village_Drips_Courtyard.aif*, silencyo | 7.9-27.9 |
| `drop1.wav` | a single drop, on stone | [81731](https://freesound.org/people/silencyo/sounds/81731/): *Silencyo_RAIN_NIGHT_Village_Drips_Courtyard.aif*, silencyo | 90.05-90.35 |
| `drop2.wav` | the same, on wood | [683783](https://freesound.org/people/Elements-Library/sounds/683783/): *Water Dripping on Wood (off mic)*, Elements-Library | 7.35-7.57 |
| `drop3.wav` | the same, into water | [609772](https://freesound.org/people/xkeril/sounds/609772/): *Water dripping mono clean*, xkeril | 8.20-8.42 |
| `drop4.wav` | the same, into deeper water | [442480](https://freesound.org/people/BonnyOrbit/sounds/442480/): *Water dripping under bridge in small town.wav*, BonnyOrbit | 10.38-10.83 |

### Chainsaw sounds (`quakevr/sound/vr/saw_*.wav`)

Recordings by **Joseph Sardin**, [BigSoundBank](https://bigsoundbank.com), released under
[CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (public domain: no attribution needed, credited here
anyway). They replace the synthesised ones (2026-09-30). `Misc/quakevr/make_chainsaw_sounds.py` cuts them from the
downloaded originals (not in the repository; the script's header has the links): mixed to mono, high-passed at 25 Hz,
resampled to 22050 Hz 16-bit, faded; the loops crossfaded into themselves (0.12 s) and given cue points.

| Files | Used for | Source (BigSoundBank number: title) | Cut (s) |
|---|---|---|---|
| `saw_pull_weak.wav` | a pull too slow, or with no fuel or the engine running | [0982](https://bigsoundbank.com/sound-0982-chainsaw-starting.html): *Chainsaw (Starting)*, a Stihl MS260 | 0.40-1.20 |
| `saw_pull.wav` | a pull that fires and dies | 0982 | 1.60-3.60 |
| `saw_start.wav` | the pull that starts it, then idling (its loop) | 0982 | 6.35-12.8 |
| `saw_idle.wav` | idling (a loop) | 0982 | 11.00-12.80 |
| `saw_stall.wav` | out of fuel | 0982 | 35.40-37.90 |
| `saw_run.wav` | the chain running free, flat out (a loop) | [0707](https://bigsoundbank.com/chainsaw-2-s0707.html): *Chainsaw #2* | 28.35-29.44 |
| `saw_cut.wav` | cutting (a loop) | 0707 (cutting a log) | 43.00-45.82 |

### Drill sounds (`quakevr/sound/vr/drill/`)

Recordings from [Freesound](https://freesound.org), each page checked (2026-12-11) to say
[CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (public domain: no attribution needed, credited here
anyway). They replace the drill's synthesised sounds (ROUND28 "drillsound"; the original samples remain for demo playback).
`Misc/quakevr/make_drill_recorded.py` cuts, layers and loops them from Freesound's high-quality OGG previews (no login
needed; downloaded 2026-12-11, not in the repository; the script checks each download's SHA-256 below): mixed to mono,
resampled to 22050 Hz 16-bit, shaped (high-passed; the motor slowed to 0.85 and given weight under 150 Hz), the loops
crossfaded into themselves and given cue points, each brought to a loudness and soft-limited under -1 dBFS.

| Freesound id: title, author (preview URL) | SHA-256 of the preview | Used in (cut, s) |
|---|---|---|
| [637387](https://freesound.org/s/637387/): *construction concrete cutter saw close2 working, idle, spin up down*, kyles (`https://cdn.freesound.org/previews/637/637387_612689-hq.ogg`) | `f02bc8ffb9f20f96ca69851c5273595038384971e2dbfdc27895ffe5f597e8f6` | `idle.wav` 20.0-23.2, `run.wav` 140.0-143.2, `stop.wav` 0.0-3.6, `start.wav`'s tail 23.2-24.4, `bind.wav` 150.0-152.0 (bogged) |
| [453260](https://freesound.org/s/453260/): *chainsaw start and saw nearby*, kyles (`https://cdn.freesound.org/previews/453/453260_612689-hq.ogg`) | `89f0819c22c14bb3815ffc8ce3c088daf3e98f9b72082f3716419fe015379a6b` | `start.wav` 5.9-10.7 |
| [870687](https://freesound.org/s/870687/): *Drilling and Grinding through Cinder Block*, CHallSmith (`https://cdn.freesound.org/previews/870/870687_18412227-hq.ogg`) | `b68866f0615740406192cf17115272b9f9438066025ac05a41e3685f338e1726` | `grind_stone.wav` 48.0-54.2, `bind.wav`'s knock 50.0-50.3 |
| [339147](https://freesound.org/s/339147/): *Angle Grinder_Cutting Concrete*, Beethovenboy (`https://cdn.freesound.org/previews/339/339147_5931043-hq.ogg`) | `11495ce058e62c816066c967ec6c3de7d809a8aef82171f5747b56d6cbe462d0` | `grind_stone.wav` 100.0-106.2 |
| [512992](https://freesound.org/s/512992/): *angle grinder, electric, big (230), Flex, grinding metal, incl. some delicate moves, close up*, be_a_hero_not_a_patriot (`https://cdn.freesound.org/previews/512/512992_5804919-hq.ogg`) | `81db955f82329fe8555b2fea7b105eeecfcd8c36fa9608621e67f97ce28d7632` | `grind_metal.wav` 120.0-126.2 |
| [501172](https://freesound.org/s/501172/): *Angle Grinder On Metal (2).wav*, shelbyshark (`https://cdn.freesound.org/previews/501/501172_8644110-hq.ogg`) | `a9a583bfdfd972da83a76b103c3931a53d2eb31c6c9cfc87a3d9c05ab4471657` | `grind_metal.wav` 8.0-14.2 |
| [501175](https://freesound.org/s/501175/): *Corded Drill Drilling Into Wood.wav*, shelbyshark (`https://cdn.freesound.org/previews/501/501175_8644110-hq.ogg`) | `6926859e270b0f10e3ac4ba9f034960dd816be023a0aa8153c6f7f0066ff3979` | `grind_wood.wav` 10.0-16.2 |
| [185579](https://freesound.org/s/185579/): *Chainsaw Cutting.wav*, lonemonk (`https://cdn.freesound.org/previews/185/185579_230160-hq.ogg`) | `4b3b778cf5317207eb1c06fb046fadd1c182e728881dc04d0c17601d546d8057` | `grind_wood.wav` 44.0-49.8 (at 0.9), `flesh.wav` 52.0-56.2 (at 0.8, muffled) |

The files: `start.wav` (the cord's pull, the motor catching and settling: the game's), `idle.wav` and `run.wav` (the
motor's loops: the client's, crossfaded and pitched by the bit's spin and load; `idle.wav` also a dropped drill's),
`grind_stone/metal/wood.wav` (the bit on a wall, by its material: the client's), `flesh.wav` (the bit in a body), `flesh_motor.wav` (the same with the running motor, a monster's),
`bind.wav` (bound in a tough foe: a jolt, the motor bogging; a synthesised thump under it), `stop.wav` (out of fuel).

### Burst rifle sounds (`quakevr/sound/vr/burst1..3.wav`)

The burst rifle's rounds (a grunt's and yours; archive/ROUND21.md, "The grunts' burst rifles"), since 2026-12-21 from
**Snake's Authentic Gun Sounds** by SnakeF8 ([itch.io](https://f8studios.itch.io/snakes-authentic-gun-sounds)): the
page says "All sounds can be used commercially, and credit is not needed" and the author calls the packs public domain
(credited here anyway; the download has no licence file). A 7.62x39 rifle's single shot recorded beside the shooter;
they replace the AK-47 heard downrange from The Free Firearm Sound Library (CC0, `make_burst_sounds.py`, 2026-09-30 to
2026-12-21). `Misc/quakevr/make_burst_alt_sounds.py` makes them from the downloaded file (not in the repository; the
script's header has the link) as its "dry" set: mixed to mono, high-passed at 30 Hz, a +5 dB shelf under 160 Hz (the
take is thin at the bottom), the first 0.12-0.14 s kept and faded (the room left to the gunfire layers' tail), resampled
to 22050 Hz 16-bit, a burst of three brought to the loudness of Quake's shotgun blast, peaks rounded off under -1 dBFS.

| Files | Source | Kept |
|---|---|---|
| `burst1.wav` | `Isolated/7.62x39/WAV/762x39 Single Isolated WAV.wav` | 0.12 s from the onset |
| `burst2.wav` | the same shot, 3% slower | 0.13 s |
| `burst3.wav` | the same shot, 3% faster | 0.14 s |

### Player disarm sounds (`quakevr/sound/vr/disarm_clang.wav`, `disarm_sting.wav`)

Your weapon knocked out of your hand (QC `vr_playerdisarm.qc` `VR_PD_DisarmSound`): the clang from **StarNinjas**'
"20 Sword Sound Effects" ([OpenGameArt](https://opengameart.org/content/20-sword-sound-effects), `sword_clash.1.ogg`),
the alert sting from **Kenney**'s "Interface Sounds" ([kenney.nl](https://kenney.nl/assets/interface-sounds),
`error_003.ogg`), both [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (public domain: no attribution
needed, credited here anyway). `Misc/quakevr/make_disarm_sounds.py` cuts them from the downloaded packs (not in the
repository): mono, 22050 Hz 16-bit, high-passed at 30 Hz, trimmed to 0.9 s and 0.5 s with a fade-out, peaks at -1 dBFS.

### Shotgun shell insert sounds (`quakevr/sound/vr/reload_shell_in*.wav`)

Immersive reloading's shell pushed into the shotgun's port (QC `vr_reload.qc`), from **Shotgun Reload Sound effects** by
**zer0_sol** ([OpenGameArt](https://opengameart.org/content/shotgun-reload-sound-effects)), released under
[CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (public domain: no attribution needed, credited here
anyway). They replace the synthesised insert (2026-10-07). `Misc/quakevr/make_reload_shell_sounds.py` cuts them from the
downloaded MP3s (not in the repository; the script's header has the link): each shell's push into the tube (the scrape
and the shell latch's click), high-passed at 30 Hz, kept at 44100 Hz 16-bit, faded, brought to the A-weighted loudness
of the synthesised insert, peaks rounded off under -1 dBFS. One of the three is picked at random per insert.

| Files | Source | Cut (s) |
|---|---|---|
| `reload_shell_in.wav` | `First Shell.mp3` | 0.720-0.900 |
| `reload_shell_in_2.wav` | `Subsequent Shells.mp3` | 1.069-1.299 |
| `reload_shell_in_3.wav` | `5 Shell Reload.mp3`: the fourth shell | 4.515-4.745 |

### Recorded foley replacing synthesised sounds (shell tinks, magazine insert, pouch empty, tube full, flashlight clamp)

Chosen 2026-12-06 (docs/vr-port/archive/ROUND26.md, "soundpass") for the synthesised ones he found too artificial. All released
under [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (public domain: no attribution needed, credited here
anyway), each page checked to say so. `Misc/quakevr/make_foley_sounds.py` cuts them (its header has the links and the
decoding step; Freesound's HQ MP3 previews, as the originals need a login): high-passed at 30 Hz, faded in over 3 ms and out
over 30 ms, brought to the A-weighted loudness of the file each replaced (a click driven at most 2 dB into the -1 dBFS soft
knee, so a short one stays a little under it). Bright clicks at 44100 Hz, the dull ones at 22050 Hz.

| Files | Source | Cut (s) |
|---|---|---|
| `shell_tink1.wav`, `shell_tink2.wav`, `shell_tink3.wav` | Freesound [147261](https://freesound.org/people/JohnDelayniKIng/sounds/147261/) *Shotgun shell ejection.aif*, JohnDelayniKIng (spent shells falling on a hard floor): three first impacts, each cut before its next bounce | 2.716-2.956, 4.494-4.714, 8.145-8.385 |
| `reload_mag_in.wav` | Freesound [171209](https://freesound.org/people/brianhanson2nd/sounds/171209/) *Magazine Insert*, brianhanson2nd (its catch's click at 0.054 s, as the old file's; since 2026-12-07 with our old synthesised insert's body under it) | 1.185-1.485 |
| `reload_empty.wav` | **Kenney**, *RPG Audio* ([kenney.nl](https://kenney.nl/assets/rpg-audio); also [OpenGameArt](https://opengameart.org/content/50-rpg-sound-effects)), `dropLeather.ogg` | 0.112-0.362 |
| `reload_full.wav` | Kenney, *RPG Audio*, `bookPlace2.ogg`, low-passed at 1.5 kHz (two poles): the weight under the last insert's click | 0.024-0.284 |
| `flashlight_detach.wav`, `flashlight_attach.wav` | Kenney, *RPG Audio*, `metalClick.ogg` (the attach: the detach played backwards, ending on its latch, 2026-12-07) | 0.030-0.400 |
| `flashlight_on.wav`, `flashlight_off.wav` | Kenney, *Interface Sounds* ([kenney.nl](https://kenney.nl/assets/interface-sounds)), `switch_002.ogg` (a push-button pressed and let go; the on a semitone up, the off a semitone down, 2026-12-07) | 0.000-0.160 |

### Shotgun auto pump sounds (`quakevr/sound/vr/autopump_back.wav`, `autopump_home.wav`)

The shotgun's auto pump's two clacks (archive/ROUND21.md, "Shotgun auto pump"), from **zer0_sol**'s *Shotgun Reload Sound
effects* ([OpenGameArt](https://opengameart.org/content/shotgun-reload-sound-effects)), released under
[CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (public domain: no attribution needed, credited here
anyway). `Misc/quakevr/make_autopump_sounds.py` cuts them from the downloaded `ShotgunSounds/Rack.mp3` (not in the
repository): high-passed at 30 Hz, kept at 44100 Hz 16-bit, faded, peaks rounded off and brought to 0.7.

| File | What | Cut (s) |
|---|---|---|
| `autopump_back.wav` | the action unlocking, the slide starting back | 0.628-0.733 |
| `autopump_home.wav` | the slide slammed home (its loudest moment 0.053 s in) | 0.864-1.004 |

The nail pistol's re-rack (`quakevr/sound/vr/nailpistol_rack.wav`, round 23) layers these two cuts (the click, then the
slam) over our own synthesised clack: `Misc/quakevr/make_nailpistol_sounds.py`.

The super shotgun broken open (phase 2b) uses two more cuts of the same pack, by `Misc/quakevr/make_reload_ssg_sounds.py`
(same treatment, a little louder: the action is heavier); the shells' pop as they are thrown out (`reload_ssg_eject.wav`)
is synthesised (`make_sounds.py`).

| Files | Source | Cut (s) |
|---|---|---|
| `reload_ssg_open.wav` | `Rack.mp3`: the action pulled back and run forward | 0.60-1.02 |
| `reload_ssg_close.wav` | `Shell in Chamber.mp3`: its last slam | 1.06-1.34 |

### Physics sounds (`quakevr/sound/vr/phys/`)

The props' knocks, scrapes and the climbing grab (`vr_physsound.cpp`; archive/ROUND21.md, "Physics sounds"), all from sources
released under [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (public domain: no attribution needed,
credited here anyway). `Misc/quakevr/make_physics_sounds.py` makes them from the downloads (not in the repository; the
script's header has the links; the OGG and MP3 files are decoded with the engine's own codec DLLs): mixed to mono,
high-passed, resampled to 22050 Hz 16-bit, trimmed and faded, brought to one loudness per weight or kind, peaks
limited to -1 dBFS. Stone and brick props use the port's synthesised `rock1..3.wav` and `brick1..3.wav`; heavy flesh
also Quake's own `zombie/z_miss.wav` (the player's copy, not distributed).

| Files | Used for | Source |
|---|---|---|
| `wood_l/m/h1..4.wav`, `metal_l/m/h1..4.wav`, `soft_m/h1..4.wav`, `flesh_m/h1..4.wav` | knocks by material and weight (wood; metal; backpacks; gibs and heads) | **Kenney**, [*Impact Sounds* 1.0](https://kenney.nl/assets/impact-sounds): `impactWood_*`, `impactMetal_*`, `impactSoft_*`, `impactPunch_*` (`_000..003`) |
| `grab_wood/metal/stone1..3.wav` | a climbing hand taking a hold | Kenney, *Impact Sounds*: `impactSoft_medium` (the palm) with `impactWood_light`, `impactMetal_light` (low-passed) or `footstep_concrete` (`_002..004`) |
| `scrape_wood1..3.wav` | wood sliding (and, low-passed, `scrape_soft1..4.wav`: a backpack, a gib) | [481861](https://freesound.org/people/craigsmith/sounds/481861/): *R18-33-Drag Wood Box on Wood Floor.wav*, craigsmith; 0.5 s at 1.20, 20.76, 21.56 s |
| `scrape_wood4.wav` | the same | [690010](https://freesound.org/people/matth3wc04/sounds/690010/): *Wooden Crate dragging on Concrete.mp3*, matth3wc04; 0.5 s at 0.48 s |
| `scrape_metal1..4.wav` | metal sliding | [844755](https://freesound.org/people/MeanRaccoon/sounds/844755/): *steel plate dragging on wooden floor B*, MeanRaccoon; 0.5 s at 1.28, 3.60, 17.52, 34.44 s |
| `scrape_stone1..4.wav` | stone and brick sliding | [545562](https://freesound.org/people/rsellick/sounds/545562/): *kettlebell concrete drag metal rock stone earth.wav*, rsellick; 0.5 s at 11.16, 15.04, 27.12, 30.92 s |

### Gore sounds (`quakevr/sound/vr/gore/`)

The gore's spurts, blood streams, chokes, tears, squelches, wet steps, pool splashes and wall slaps (`vr_goresound.cpp`; archive/ROUND22.md,
"Gore sounds: recordings"), all cut from sources released under
[CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (each page checked to say so; public domain: no attribution
needed, credited here anyway). `Misc/quakevr/make_gore_sounds.py` cuts them from the downloads (Freesound's
high-quality MP3 previews and the OpenGameArt pack's FLAC files, not in the repository; the script's header has the
links and every cut): mixed to mono, high-passed, resampled to 22050 Hz 16-bit, trimmed to the onset and faded, layered
where noted, brought to one loudness per kind on the physics sounds' scale, peaks limited to -1 dBFS. Times are seconds in
the source.

| Files | Used for | Source |
|---|---|---|
| `spurt1.wav` | a stump's spurt (low-passed at 2.5 kHz) | [654101](https://freesound.org/people/FlaxGod/sounds/654101/): *Blood Gush*, FlaxGod; 3.22-3.62 |
| `spurt2.wav` | the same | [563315](https://freesound.org/people/magnuswaker/sounds/563315/): *Gushing Flesh*, magnuswaker; 0.00-0.36 |
| `spurt3.wav` | the same (low-passed at 2.5 kHz) | [800865](https://freesound.org/people/TyrantTim/sounds/800865/): *Blood squirting*, TyrantTim; 1.78-2.16 |
| `pour1.wav`, `pour2.wav` | a blood stream splattering (0.6 s grains) | [518474](https://freesound.org/people/phonoflora/sounds/518474/): *wringing wet cloth onto paving.WAV*, phonoflora; 0.6 s at 2.76, 3.46 |
| `choke1.wav` | a monster's choke (played at 0.85 speed) | [482836](https://freesound.org/people/craigsmith/sounds/482836/): *R08-56-Man Choking on Water.wav*, craigsmith; the gargle 0.22-0.98, the cough 11.53-11.76 |
| `choke2.wav` | the same (played at 0.9 speed) | [545723](https://freesound.org/people/Bronxio/sounds/545723/): *Gargles*, Bronxio; 13.00-13.75; the cough: [826999](https://freesound.org/people/JadeW40/sounds/826999/): *Gurgling-Choking*, JadeW40; 4.58-4.78 |
| `tear1.wav` | a limb or a head torn off | [411683](https://freesound.org/people/neilsher/sounds/411683/): *Cabbage Rip.wav*, neilsher; 1.20-1.62; with [814734](https://freesound.org/people/MalikArsYasakani/sounds/814734/): *Gore Tear 1*, MalikArsYasakani; 3.90-4.32; the crack: [574752](https://freesound.org/people/ericnorcross81/sounds/574752/): *Bone Breaks (celery snaps)*, ericnorcross81; 0.36-0.56 |
| `tear2.wav` | the same | [697398](https://freesound.org/people/CJspellsfish/sounds/697398/): *Watermelon Ripping*, CJspellsfish; 4.84-5.30; with 411683 (above) 2.84-3.20; the crack: [762893](https://freesound.org/people/FelixL-H/sounds/762893/): *Bones Breaking*, FelixL-H; 0.14-0.42 |
| `squelch1.wav` | a hand taking a gib or a body | [684877](https://freesound.org/people/ominouswhoosh/sounds/684877/): *Tomato Squish*, ominouswhoosh; 5.84-6.10 |
| `squelch2.wav` | the same | [840618](https://freesound.org/people/MrGungus/sounds/840618/): *bloody_jab_squelch*, MrGungus; 0.00-0.28 |
| `squelch3.wav` | the same | **Independent.nu** (Ljudbank), [*8 wet squish, slurp impacts*](https://opengameart.org/content/8-wet-squish-slurp-impacts) (OpenGameArt): `impactsplat04`; 0.12-0.40 |
| `step1..3.wav` | wet steps after a pool of blood (low-passed at 3 kHz) | [531571](https://freesound.org/people/patchytherat/sounds/531571/): *squishy footsteps to walking in a puddle.wav*, patchytherat; 3.02-3.28, 3.75-4.01, 6.72-6.98 |
| `slap1.wav` | a gib slapping a wall | [540077](https://freesound.org/people/magnuswaker/sounds/540077/): *Meat Slap 1*, magnuswaker; 0.10-0.34 |
| `slap2.wav` | the same | [223967](https://freesound.org/people/dav0r/sounds/223967/): *d0 Meatslap on Glass 1*, dav0r; 0.05-0.29 |
| `slap3.wav` | the same | Independent.nu, *8 wet squish, slurp impacts*: `impactsplat03`; 0.09-0.31 |
| `splash1..3.wav` | a foot stepping into a pool of blood (low-passed at 4 kHz) | 531571 (above): 7.10-7.40, 6.70-7.04, 2.28-2.56; under the second and third a wet splat: Independent.nu, *8 wet squish, slurp impacts*: `impactsplat08` 0.06-0.32, `impactsplat05` 0.04-0.32 |
| `drip1..3.wav` | a drop of blood hitting the floor (low-passed at 5 kHz) | 518474 (above), the wrung cloth's last drips on the paving: 5.155-5.29, 6.51-6.60, 6.725-6.85 |

### Wooden crates (`quakevr/progs/vr_crate*.mdl`, `vr_plank*.mdl`; `quakevr/sound/vr/crate_*.wav`)

The crates and their pieces, their skins and normal maps are the port's own, generated (`Misc/quakevr/make_crates.py`:
the shapes, and skins painted from 3D value noise, in full colour (`vr_crate*.mdl_<skin>.png`) and in Quake's palette;
the normal maps from the generator's own relief, `bake_normals.py`). No texture pack's wood is used: the QRP textures the
tests run with (`qbase3/id1`: loose `textures/*.tga`, `pak10..12.pak`) come with no licence file, and they are
retextures of id Software's art (`wood1_1`, `crate0_side`...), not ours to put in the port's own files (they are
offered separately, as the HQ texture pack release, below). The skins are only matched to them by
measurement (their mean colour and fine detail; archive/ROUND21.md, "Crates: wood dust, stacks, a grittier texture"). Their sounds
(`Misc/quakevr/make_crate_sounds.py`): `crate_break1..3.wav` layer two or three of the physics sounds' wood knocks above
(Kenney's *Impact Sounds*, CC0), pitched down, over synthesised splinter crackle and a thump, then more of them as the
boards come down; `crate_hit1..3.wav` a heavy knock of the same over a crack and a thump; `crate_dust1..2.wav` a
light wood knock pitched up, a crackle and a synthesised hiss. Nothing downloaded.

### HQ texture pack (a separate download, not in the port's files)

The author's installed **Quake Revitalization Project (QRP)** map textures for Quake and both mission packs (Urgefor,
RaRe, Up2nOgOoD[ROCK], Primevil, My-Key, Moon[Drunk], [Win]Elchtest and the QRP team; retextures of id Software's art),
converted losslessly from TGA to PNG, with the Quetoo maps below, as the `textures-2026-10-03` release on GitHub. The
QRP packages came with no licence file: they are offered free, unchanged in content and credited. Contents, every
author and the licence notes: [TEXTURES.md](TEXTURES.md).

### Quetoo material maps (`quakevr/textures_quetoo/`; CC BY-SA 4.0)

The world's normal, specular and glow maps and material files (`vr_extmaps`, on by default; archive/ROUND21.md, "Quetoo's
maps shipped") are from the **[Quetoo](https://github.com/jdolan/quetoo) game data** by **Jay Dolan (jdolan)** and
the Quetoo contributors ([quetoo-data](https://github.com/jdolan/quetoo-data), `target/default/textures/quake/`,
commit `fcb502b3fa0a`), under the
[Creative Commons Attribution-ShareAlike 4.0](https://creativecommons.org/licenses/by-sa/4.0/) licence (its text is
`quakevr/textures_quetoo/LICENSE.md`; the folder's `README.md` has the full credits).

- Their pictures come from **Rygel's "Texturepack Ultra for Quake/DarkPlaces"**, which credits: Yves "evillair"
  Allaire (hfx); Jon "Starbuck" Miles (Debaser Texture Set v1); the **Quake Retexture Project** (QRP: Urgefor, RaRe,
  Up2nOgOoD[ROCK], Primevil, My-Key, Moon[Drunk], [Win]Elchtest and the QRP team); Pez/Mortuality (Aerowalk
  textures); woodsk7 (CTF & EXMX Map Texture Pak); Randy's Quake Textures (QExpo style); Alexander "_argv[-1]";
  William Smith and Mayang Murni Adnin (free textures, mayang.com); Filter Forge; MoonDrunk; Ruohis; n30g3n3s1s;
  Jose "Jaj" Arcediano; LordHavoc; and **id Software**, whose Quake textures they retexture.
- Shipped: 1076 of the folder's files, unchanged (46.4 MB): the 327 texture names of Quake and its mission packs whose
  picture matches the texture drawn (id's or QRP's), picked by `Misc/quakevr/select_quetoo_maps.py`. The pictures are
  only compared with the textures, never drawn. Changed at load only, never in the files: the normal maps' green
  turned where it runs against their heights, the specular brightness scaled.
- **Obligations** (CC BY-SA 4.0, these files only; the rest of Quake VR stays GPLv2): keep the attribution (authors,
  licence and link, source) and say what was changed; a modified version of these files (resized, recoloured, turned
  maps) must be shared under CC BY-SA 4.0 or a compatible licence; no added terms or DRM on them.

## Techniques, research and references

### Body IK
- Parger, Mueller, Schmalstieg, Steinberger, [Human upper-body inverse kinematics for increased embodiment in
  consumer-grade VR](https://dl.acm.org/doi/10.1145/3281505.3281529), VRST 2018. There is also an
  [author's post](https://dabeschte.github.io/paper/2018/12/01/vrarmik.html) and [VRArmIK](https://github.com/dabeschte/VRArmIK)
  (MIT).

### Throwing and grabbing
- Valve: [SteamVR Unity plugin](https://github.com/ValveSoftware/steamvr_unity_plugin) (`Throwable.cs`,
  `SteamVR_Behaviour_Pose.cs`), and the Half-Life: Alyx developer commentary.
- Unity XR Interaction Toolkit (`XRGrabInteractable`).
- Meta Interaction SDK (`StandardVelocityCalculator`, `RANSACVelocity`, physics guidance).
- Godot XR Tools (`function_pickup.gd`, `velocity_averager.gd`).
- HurricaneVR and Auto Hand documentation.
- Articles:
  - [Why throwing in VR sucks](https://www.gamedeveloper.com/design/why-throwing-in-vr-sucks--and-how-to-make-it-better);
  - NormalVR, [Throwing throw-down](https://www.normalvr.com/blog/throwing-throw-down/);
  - Wilco Schoneveld, [Challenges of a WebVR throwing game](https://dev.to/wilcoschoneveld/challenges-of-a-web-vr-throwing-game-1c66).
- Papers: arXiv [2208.02166](https://arxiv.org/pdf/2208.02166), CEUR-WS [Vol-2470 p33](https://ceur-ws.org/Vol-2470/p33.pdf).
- Rec Room, patent US10990169B2 (aim assist), for reference only.

### Fitted hands (archive/ROUND21.md)
- **Andrew T. Miller, Peter K. Allen:** "GraspIt! A Versatile Simulator for Robotic Grasping", IEEE Robotics &
  Automation Magazine, 2004: the auto-grasp idea (joints close together at coupled rates; a link in contact stops the
  joints before it). Idea only; `vr_grasp.cpp` is written from scratch for Quake's triangles.
- **Christer Ericson:** *Real-Time Collision Detection* (2005), 5.1.5, the closest point on a triangle.
- **Tomas Möller, Ben Trumbore:** "Fast, Minimum Storage Ray/Triangle Intersection", 1997: the segment and ray tests
  against triangles.
- **Brian Mirtich:** "Impulse-based Dynamic Simulation of Rigid Body Systems", PhD thesis, UC Berkeley, 1996:
  conservative advancement (each step as far as the distance over the fastest a point can move), used to close the
  fingers (second pass).
- **Wolfgang Kabsch:** "A solution for the best rotation to relate two sets of vectors", Acta Crystallographica A32,
  1976; **Nicholas J. Higham:** "Computing the Polar Decomposition, with Applications", SIAM J. Sci. Stat. Comput.,
  1986 (the Newton iteration): the firing animation's rigid motion near the hand (second pass).
- The jointed hand is fitted to Quake VR's own six hand models (`progs/hand_base.mdl` and the five `progs/finger_*.mdl`) by
  `Misc/quakevr/make_hand_rig.py`; no outside assets.

### Graphics (archive/GRAPHICS.md, LIGHTING.md)
- **DarkPlaces** (LordHavoc and contributors):
  - the shadow-map face-size LOD `radius × precision / √(distance / radius)`;
  - halving and repacking when the atlas is full;
  - guard bands, side culling, and the idea of excluding a light's own entity.
- **FTE QuakeWorld** (Spike and the FTE team): per-light cached world shadow meshes, and presets.
- **Quetoo** (Jay Dolan): shadow tiles redrawn only when a hash of the light and casters changes (planned).
- **Bloom's blur:** the 9-tap Gaussian in five linear taps (its weights and offsets) is from Daniel Rákos,
  ["Efficient Gaussian blur with linear sampling"](https://www.rastergrid.com/blog/2010/09/efficient-gaussian-blur-with-linear-sampling/)
  (2010).
- **Decals** blend by modulating the surface (the scene times the mark), as DarkPlaces' decals do (LordHavoc).
- **Glowing textures' light:** ericw-tools' surface lights (`_surface` light entities), by Eric Wasylishen and
  contributors.
- **q2pro-ng** (skullernet): per-pixel dynamic lights shared by world and models, a D32F shadow atlas with a static
  world-only cache under the moving casters, which is the same split used here.
- **RBDOOM-3-BFG** (Robert Beckebans): shadow-atlas LOD and presets. **The Dark Mod:** soft-shadow quality settings.
- **vkQuake** (Axel Gneiting "Novum" and contributors): GPU lightmap dynamic lights and ray-query shadows (`r_rtshadows`);
  **Ironwail** issues #16, #191, #262, #329 (the author's notes on shadows and per-pixel dynamic lights).
- **Hexenwail** (issues #78, #97), **yquake2** (GL3/GL4 per-pixel dynamic lights, normal nudge), and the **Quake / Quake II re-releases** (id Software, Nightdive;
  released QuakeC and game code: `dynamiclight` and `shadowlight*`).
- **ericw-tools documentation and source:** `-dirt`, `-bounce`, `-extra4`, `-lit`, `-lux`, `-lightgrid`, BSPX; the
  `.lux` format (per style, in the face's (s, -t, normal) frame) and the `LIGHTGRID_OCTREE` layout from its
  `light/write.cc`, `light/lightgrid.cc` and `common/bspxfile.cc`.
- **Deluxemaps** (the baked light's direction per luxel for bump mapping): LordHavoc's DarkPlaces (`.dlit`,
  `r_glsl_deluxemapping`) and Spike's `.lux` for FTE and QuakeSpasm-Spiked.
- **Xonotic** effect presets.
- **Alex Vlachos (Valve):** "Advanced VR Rendering", GDC 2015, and "Advanced VR Rendering Performance",
  GDC 2016. Also [the_lab_renderer](https://github.com/ValveSoftware/the_lab_renderer).
- **id Tech 6/7:** Tiago Sousa and Jean Geffroy, "The devil is in the details", SIGGRAPH 2016;
  [Adrian Courrèges, Doom (2016) graphics study](https://www.adriancourreges.com/blog/2016/09/09/doom-2016-graphics-study/);
  [Simon Coenen, Doom Eternal graphics study](https://simoncoenen.com/blog/programming/graphics/DoomEternalStudy).
- **Matt Pettineo (MJP):** [A Sampling of Shadow Techniques](https://therealmjp.github.io/posts/shadow-maps/).
- **Ola Olsson, Markus Billeter, Ulf Assarsson:** Clustered Deferred and Forward Shading, HPG 2012. Also Olsson
  et al., More Efficient Virtual Shadow Maps for Many Lights.
- **Emil Persson:** Practical Clustered Shading.
- **Holbert:** normal-offset shadows, GDC 2011.
- **Meta:** display guidance, and the Oculus Unreal renderer notes (MSAA over TAA; forward shading).
- **Unity:** HDRP cached shadows, URP shadow atlas.
- **NVIDIA:** VRSS, and the shading-rate-image and multiview samples.
- **Ilias Kapouranis:** Is single-pass stereo worth it?
- **UploadVR:** Doom 3 Quest performance notes.
- **Virtual Desktop / VDXR:** [mbucchia's VirtualDesktop-OpenXR](https://github.com/mbucchia/VirtualDesktop-OpenXR).
- **OpenXR Toolkit** (Matthieu Bucchianeri, Jean-Luc Dupiot; [mbucchia/OpenXR-Toolkit](https://github.com/mbucchia/OpenXR-Toolkit)):
  running FSR/NIS only within a radius of the lens centre (bilinear outside), and fixed foveated rendering by
  variable-rate shading with rings around each eye's projection centre (`vr_upscale_radius`, `vr_foveated`). Ideas
  only; no code.
- **NVIDIA:** the `GL_NV_shading_rate_image` extension specification (Khronos registry), used by `vr_foveated.cpp`.
- **Khronos:** the OpenXR specification.

### Ragdoll goals (RAGDOLL_GOALS.md; ideas only, no code)
- **delirium-physics** (PVCPC, [github.com/PVCPC/delirium-physics](https://github.com/PVCPC/delirium-physics), GPL-3.0):
  a Rust re-implementation of NaturalMotion's Euphoria. Ideas taken: behaviours writing joint targets and stiffness into
  owned body-part masks, range-proportional sharing of a turn over a chain, the no-overshoot clamp on a joint's drive,
  per-effector gravity compensation, a head look led by its target's motion. No code copied or translated (GPLv3-only).
- **Tamar Flash, Neville Hogan:** "The coordination of arm movements", J. Neuroscience, 1985: the minimum-jerk profile.
- **Jie Tan, Karen Liu, Greg Turk:** "Stable Proportional-Derivative Controllers", IEEE CG&A, 2011.
- Epic's UE5 PhysicsControl, RootMotion's PuppetMaster, Blade & Sorcery's SDK, NaturalMotion's Euphoria: design ideas.

## Development

- This port's rebuild on Ironwail was done with Claude (Anthropic), working with Vittorio Romeo.
