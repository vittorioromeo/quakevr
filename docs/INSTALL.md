# Installing Quake VR: UNLEASHED

For players: installing, updating and removing Quake VR: UNLEASHED (**QVR:U** below), the optional extras, and what to
do when something goes wrong. The [README](../README.md#getting-started) has the short version.

- [Requirements](#requirements)
- [Your copy of Quake](#your-copy-of-quake)
- [Installing with the installer](#installing-with-the-installer)
  - [Installing to a Meta Quest](#installing-to-a-meta-quest), or [by hand](#installing-to-a-quest-by-hand)
- [Starting the game](#starting-the-game)
- [Updating and uninstalling](#updating-and-uninstalling)
- [Installing from the zip instead](#installing-from-the-zip-instead)
- [OpenXR runtimes: SteamVR or Virtual Desktop](#openxr-runtimes-steamvr-or-virtual-desktop)
- [Mission packs](#mission-packs)
- [Official campaigns](#official-campaigns)
- [Custom maps and mods](#custom-maps-and-mods)
- [HD textures (QRP)](#hd-textures-qrp)
- [Relit maps and see-through water](#relit-maps-and-see-through-water)
- [Doom on the wrist gadget](#doom-on-the-wrist-gadget)
- [Voice notes](#voice-notes)
- [Performance](#performance)
- [Troubleshooting and bug reports](#troubleshooting-and-bug-reports)

## Requirements

- **Windows 10 or 11, 64-bit.** VR works in the Windows x64 build and on Linux (the Flatpak, or
  the plain tarball `QuakeVR-linux-x86_64.tar.gz`: [LINUX.md](vr-port/LINUX.md)). GitHub makes both, as release builds,
  at every push: signed in to GitHub, open the newest finished run of the
  [Flatpak workflow](https://github.com/vittorioromeo/quakevr/actions/workflows/flatpak.yml) and take one from its
  Artifacts (kept for 30 days). There is no macOS build.
- **A graphics card with Vulkan 1.3** and a current driver. For VR, get the fastest card you can. The shipped
  settings are tuned on an RTX 4090. The [graphics presets](#performance) scale down a long way.
- **A PC VR headset and an OpenXR runtime.** QVR:U is tested mostly on a Meta Quest 3 through Virtual Desktop.
  Controller bindings are included for Oculus/Meta Touch (and Touch Plus), Valve Index, HTC Vive wands, Windows
  Mixed Reality controllers, and OpenXR's generic "simple controller".
- **The Microsoft Visual C++ Redistributable for Visual Studio 2015-2022 (x64), version 14.44 or later.** The
  installer checks it and, when it is missing or older, installs Microsoft's current one for you (Windows asks for
  permission once). You need to care about it only when you [install from the zip](#installing-from-the-zip-instead):
  - The Windows game includes its C and C++ runtimes. The tools that relight maps and generate relief maps
    still need the redistributable. If a tool reports a missing `MSVCP140.dll` or `VCRUNTIME140.dll`,
    install or repair the x64 redistributable.
  - **To check:** Settings > Apps > Installed apps, "Microsoft Visual C++ 2015-2022 Redistributable (x64)": its
    version is the last part of the name (e.g. 14.44.35211).
  - **To install or update it:** the latest x64 installer is always at
    [aka.ms/vs/17/release/vc_redist.x64.exe](https://aka.ms/vs/17/release/vc_redist.x64.exe) (Microsoft's
    permanent link; [the page listing it](https://learn.microsoft.com/en-us/cpp/windows/latest-supported-vc-redist)).
    Installing it over an older one updates it.
- **Disk space:** about 0.3 GB for the game, 0.6 GB more for the HD textures, about 0.2 GB for the relit maps, about
  0.15 GB for the prepared collision, and about 0.8 GB each for Dwell and Arcane Dimensions, if you add them.

## Your copy of Quake

QVR:U needs the full game (not the shareware): Steam, GOG or Epic, the original 1996 data or the 2021 re-release.
The installer finds it by itself; QVR:U reads it where it is and never changes it.

- **Steam:** the Quake folder (usually `C:\Program Files (x86)\Steam\steamapps\common\Quake`) has the original data
  in `id1` (`PAK0.PAK` and `PAK1.PAK`), the mission packs in `hipnotic` and `rogue`, and the 2021 re-release in
  `rerelease`. QVR:U plays the original data; the `rerelease` folder also supplies the newer official campaigns and
  their language tables (see [Official campaigns](#official-campaigns)).
- **GOG, Epic and other copies:** any Quake folder with `id1\PAK0.PAK` and `id1\PAK1.PAK` works the same way.
- **Music:** QVR:U plays the soundtrack from where your Quake keeps it (the Steam re-release's
  `rerelease\<game>\music`, or a GOG install's `music`), for each campaign; nothing to copy. A mod's own music still
  wins, and so does a soundtrack already copied into the game folders.

### Only the 2021 re-release?

The re-release's data works too, with the campaign and both mission packs (its folder is the one with `QuakeEX.kpf`
and an `id1\pak0.pak` of about 220 MB; on Steam, `Quake\rerelease`). The installer uses it by itself when there is no
original data. What changes:

- **Maps:** the re-release has its own versions of Quake's and Scourge of Armagon's maps. They're relit with
  coloured light, bounced light and ambient occlusion, and their water is already see-through.
- **Relit maps:** relighting in the game uses the maps the game plays, so the re-release's here. The relit maps get
  QVR:U's look, its bump shading, as the original maps do: the re-release's own light settings
  (its bounced light) are left out. `relight_maps.py` with `--quake "<re-release folder>"` relights the original
  maps instead, when they are there (see [RELIGHTING.md](RELIGHTING.md#what-you-need)). `--vis-dir` still gives
  Dissolution of Eternity's maps see-through water. For the other maps the script reports that the patch "is for
  another version of the map" and leaves them alone, which is fine: their water is see-through already. Relit maps
  replace a map whichever version they were made from, so make them from the data you play with.
- **Additional official campaigns:** the re-release includes Dimension of the Past (`dopa`), Dimension of the
  Machine (`mg1`) and Dawn of the Machine (`mg3`). See [Official campaigns](#official-campaigns).

## Installing with the installer

1. **Download `QuakeVR-Setup.exe`** from the latest release on the
   [Releases page](https://github.com/vittorioromeo/quakevr/releases/latest). It is a single file; it downloads the
   game and the optional HD textures itself, and checks every file's SHA-256.
2. **Run it.** It isn't code-signed, so Windows SmartScreen may say "Windows protected your PC": click **More info**,
   then **Run anyway**. The release page lists each file's SHA-256, if you want to check it first
   (`Get-FileHash QuakeVR-Setup.exe` in PowerShell). It needs no administrator rights.
3. **Statement:** a short statement from the author on how AI was used to make QVR:U.
4. **Your PC:** what it found, before anything is changed: your Quake (and whether it is the original or the
   re-release), the expansions you own and whether each is ready to play, your OpenXR runtimes (SteamVR, Virtual
   Desktop, Meta Quest Link, Windows Mixed Reality), and the Visual C++ runtime. If Quake is somewhere it didn't
   look, pick it with **Use another Quake folder…**.
5. **Options:**
   - **Install folder:** `%LOCALAPPDATA%\Programs\QuakeVR` by default. It must not be inside your Quake folder or in
     Program Files: the game writes its settings, saves and relit maps there.
   - **HD textures** (highly recommended, about 0.6 GB): the Quake Revitalization Project's map textures, for Quake and
     the mission packs you own. See [HD textures](#hd-textures-qrp).
   - **Relight the maps** (highly recommended): at the end of the install the game, started hidden, relights your
     maps with light from lamps, lava and glowing panels (about a minute on a fast PC; *Skip* leaves it to the game's
     first start, which then relights them in the background). VisPatch's data (about 2.5 MB, from
     SourceForge) comes with it, for see-through water. See [Relit maps](#relit-maps-and-see-through-water).
   - **Free packs:** *Dwell* (recommended), *Arcane Dimensions* (experimental) and *Quoth* (experimental, needs Arcane
     Dimensions), downloaded for you. *Make reliefs for Dwell and Quoth* gives their textures depth (a few minutes).
   - **NVIDIA DLSS:** for flat-screen play on RTX cards, downloaded from NVIDIA.
   - **Prepare collision for Quake's maps:** they load faster at their first visit (about a minute, about 150 MB;
     skipped, it is made at each map's first visit).
   - **Shortcuts** on the desktop and in the Start menu, and "Quake VR UNLEASHED (Flat Screen)" beside them: the game
     on your monitor with a mouse and keyboard, no headset (`-flatscreenmode`). The VR one has a small headset on its
     icon, the flat one a monitor. Started any other way (a shortcut of your own, Steam without launch options), the
     game asks *Play in VR* or *Play on Flat Screen*, and starts VR after 15 seconds without an answer. *Remember My
     Choice* skips the question; Options > *Start Game In* changes it later.
   - **Package:** downloaded from the latest release by default. A `QuakeVR.zip` (or a `QuakeVR` folder) next to
     `QuakeVR-Setup.exe` is used instead, with no download at all; *Use a local package…* picks one.
6. **Install:** the files are downloaded, checked and put in place; a failed or cancelled install changes nothing.
   If the Visual C++ runtime is missing or too old, Microsoft's is installed afterwards (one Windows permission prompt).
7. **Set up the game:** the settings players change most, before the first start. They can all be changed in the game.
8. **Play:** *Play in VR*, *Play on Flat Screen*, or open the folder. It also shows how to add QVR:U to Steam (so it
   appears in SteamVR's and Virtual Desktop's game lists): Steam > Games > Add a Non-Steam Game to My Library, pick the
   `ironwail.exe` it names, and paste the launch options it gives you into the shortcut's Properties.

The install folder holds everything QVR:U writes:

```
%LOCALAPPDATA%\Programs\QuakeVR\
    ironwail.exe, ironwail.pak, the DLLs
    quakevr\        QVR:U's game folder: its models, sounds, maps and configs;
                    your settings (ironwail.cfg), saves, screenshots, notes and relit maps
    quakevr\tools\  the relight scripts, ericw-tools' light.exe and VisPatch's data
    id1\, hipnotic\, rogue\   only the HD textures, if you chose them
    qvr_addons\, cache\       the Map Library's maps and downloads
    setup\          a copy of the installer, for updates and Apps & Features
    install.json    what was installed, for updates and the uninstall
```

Your Quake folder is only read. The game is started as
`ironwail.exe -basedir "<Quake>" -basedir "<install folder>" -game quakevr`, in the install folder.

### Installing to a Meta Quest

The same APK supports Quest 3, Quest 3S, Quest Pro and Quest 2. **Quest 2 is untested**, and the largest maps
may exceed its 6 GB of memory. The game checks for Vulkan 1.1 and the required driver extensions on startup.
Quest 3 and 3S start with Standalone level 0. Quest Pro and Quest 2 start with the lighter level 2.
Both target 72 Hz. You can change this under **Options > Graphics Presets**.

Tick **Meta Quest (standalone)** on the installer's first page (with **This PC**, or alone). After the PC steps the
Install page shows a Quest card:

1. **Developer mode:** in the Meta Horizon app on your phone, Devices > your Quest > Headset settings > Developer mode
   (the first time Meta asks you to register as a developer, for free). Restart the headset.
2. Connect the Quest to the PC with a USB cable that carries data.
3. Put the headset on and accept **Allow USB debugging** (tick *Always allow from this computer*).
4. Press **Check again**. The card says what is wrong if the headset is not found, not allowed yet, or if several
   devices are connected (unplug the others).

The installer uses adb from the Android SDK or your PATH, or downloads Google's official platform-tools
(`dl.google.com`) into `%LOCALAPPDATA%\QuakeVR-Installer\downloads\platform-tools`. It installs the app
(`QuakeVR.apk`, a release asset; a `QuakeVR.apk` beside `QuakeVR-Setup.exe` is used instead) and copies to the
headset's `Android/data/com.vittorioromeo.quakevr/files`: QVR:U's game folder, your `id1` paks, the
expansions you own, the HD textures, the mods and the maps the PC game relit (the headset cannot relight). Music is
copied in Ogg and WAV, the formats the Quest app plays (not MP3 or FLAC). Files already there and unchanged are
skipped, so running it again after an update copies only what changed; nothing on the headset is deleted and your
saves and configs there are never touched. With the Quest alone, the PC steps fill a staging folder,
`%LOCALAPPDATA%\QuakeVR-Installer\quest-files` (no shortcuts, no Apps & Features entry), that the headset is copied
from; it is kept for the next update.
Start the game in the headset from **Library > Unknown Sources** (it is listed as "Quake VR: UNLEASHED").

#### Installing to a Quest by hand

If you can't run the installer, copy the files yourself with [SideQuest](https://sidequestvr.com) or adb (Google's
[platform-tools](https://developer.android.com/tools/releases/platform-tools)), the headset in developer mode and
allowed as in steps 1-3 above. You need `QuakeVR.apk` and `QuakeVR.zip` from the same release, and your Quake.

1. **Install the app** (SideQuest's *Install APK* button, or `adb install -r QuakeVR.apk`), **but don't start it
   yet**: started without its files it stops with an error, and it makes a `quakevr` folder that only the game can
   write into, so your copy into it fails. If you already started it, uninstall it in the headset (that also clears its
   folder) and install it again.
2. **Copy the files** into `/sdcard/Android/data/com.vittorioromeo.quakevr/files/` (make the folders that are
   missing). Names are case-sensitive on the Quest: rename Quake's `PAK0.PAK` to `pak0.pak`.

   ```
   files/
       id1/pak0.pak, id1/pak1.pak   from your Quake's id1 (the 2021 re-release alone has only pak0.pak)
       quakevr/                     the quakevr folder at the top of QuakeVR.zip, without its
                                    tools/ and xr_layers/ (they are the PC's)
   ```

   Optional, all in lower case: the soundtrack in `id1/music/` (`track02.ogg` and so on, Ogg or WAV; see
   [Music](#your-copy-of-quake)); the [mission packs](#mission-packs) you own (`hipnotic/pak0.pak`, `rogue/pak0.pak`;
   the re-release's `dopa`, `mg1`, `mg3` also need its own `id1` paks in `files/rerelease/id1/`); a PC install's
   [HD textures](#hd-textures-qrp) (its `id1`, `hipnotic`, `rogue` folders, into the same folders); its
   [relit maps](#relit-maps-and-see-through-water) (`quakevr\relit_custom` into `quakevr/relit_custom`: the headset
   can't relight); and mod folders such as `ad`, without their saves.

   With adb, in Git Bash, from the folder you unzipped QuakeVR.zip into (one tar stream for `quakevr`: pushing the
   folder can fail part-way):

   ```
   export MSYS_NO_PATHCONV=1      # (Git Bash: leaves /sdcard/... as it is)
   D=/sdcard/Android/data/com.vittorioromeo.quakevr/files
   adb shell mkdir -p $D/id1
   adb push "<your Quake>/id1/PAK0.PAK" $D/id1/pak0.pak
   adb push "<your Quake>/id1/PAK1.PAK" $D/id1/pak1.pak
   tar -cf - --exclude=quakevr/tools --exclude=quakevr/xr_layers quakevr | adb exec-in "tar -xf - -C $D"
   ```
3. **Open the folders to the game.** What adb copies belongs to adb's shell: until opened, the game may not read
   them, or write its settings, saves and crash reports into them. SideQuest copies through adb too, so after any
   copy run this once (`D` as above; add any other folders you copied after `quakevr`):

   ```
   adb shell "cd $D && find id1 quakevr -type d -exec chgrp ext_data_rw {} + ; find id1 quakevr -type d -exec chmod 2777 {} + ; find id1 quakevr -type f -exec chmod 0666 {} +"
   ```
4. Start it from **Library > Unknown Sources**.

A file manager on the headset itself usually can't write into another app's `Android/data` folder.

**"…use the -basedir command-line option":** the game didn't find `id1/pak0.pak` in the folder the message names
(`Basedir is: …/com.vittorioromeo.quakevr/files`): the paks are missing, elsewhere, named in upper case, or not
readable yet (step 3). The Quest app never needs `-basedir`. A missing or half-copied `quakevr` folder stops it with an
error naming a file it didn't find instead. Each such error is also written to
`quakevr/crash/<date>_<time>.txt` in that folder. The files the game writes there can't be read over USB until the
Debug menu's *Android: Open the Game's Files to adb* (`vr_android_share`) has run in the game.

**The first start was interrupted** (the headset taken off, the Quest's home or passthrough, the app closed while it
compiled its shaders or loaded): just start it again. It picks up what it had finished and makes the rest; a cache file
cut short is found and made again on its own, so there is no need to delete the `cache` folder (from 1.2: older
versions could need it).

**Updating by hand:** install the new `QuakeVR.apk` over the old one (never uninstall: that deletes your saves), copy
the new `quakevr` folder over the old one, replacing its files, and run step 3 again. Your saves (`*.sav`) and settings
(`ironwail.cfg`) are the game's own files, not in the zip, and stay as they are. If an earlier installer copy left
`quakevr/data_version.txt`, delete it: the game would otherwise say its data is from another version.

## Starting the game

1. Start your OpenXR runtime (SteamVR, or Virtual Desktop connected to the PC) and put the headset on.
2. Start **Quake VR UNLEASHED** from the desktop or the Start menu. The Start menu folder also has
   *Quake VR UNLEASHED (Flat Screen)* (no headset), *(log for bug reports)* (writes `qconsole.log`), *(diagnostics)*
   and *(Create Bug Report)* (see [Troubleshooting](#troubleshooting-and-bug-reports)), and *Quake VR UNLEASHED files*
   (the `quakevr` folder: screenshots, notes, saves and settings).

The first time you start with the headset on, **VR Calibration** runs: it measures your height and body, and leads to
the **VR hub**. If the installer's relight was ticked, the maps are relit in the background meanwhile. The desktop
window shows a mirror of the left eye. If no headset is found, the game plays on the monitor instead. The console
(the `~` key on the desktop keyboard) then says why VR didn't start:

- `vr_restart` retries, for example after putting the headset on or starting the runtime.
- `vr_status` prints the runtime, the tracking state and the eye resolution.
- `vr_enabled 0` plays on the monitor on purpose, and `vr_enabled 1` goes back to VR.

## Updating and uninstalling

- **Update notice:** at start-up the game checks GitHub for a newer release (at most once an hour), and the menus say
  so in their bottom right corner, with a link to the release. It never installs anything by itself.
  *Advanced Settings > HUD and Menus > Menu > Check for Updates* (`vr_update_check 0`) turns the check off.
- **Updating:** download the new `QuakeVR-Setup.exe` and run it (or run the copy in the install's `setup` folder). It
  finds your install and opens on its **Update** screen: only the program files that changed are replaced. Your
  settings, saves, screenshots, notes, relit maps and Map Library maps are never touched; a program file you changed
  yourself is backed up first, in `backups\`. Settings whose default changed are updated once, on the next start,
  unless you changed them yourself. The relight runs again only if the update changes what it uses, and then only
  for the maps whose light changes.
- **Repair or start over:** the same screen offers *Repair* (replaces missing or damaged files) and *Reinstall…*
  (copies every program file again). Reinstall keeps all your data unless you tick what to take out of the game: your
  settings, saves, installed maps, or personal files (screenshots, voice notes and so on). Whatever it takes out is
  moved into `backups\`, never deleted, and *Restore Backup…* puts it back.
- **Uninstalling:** Windows' *Settings > Apps > Installed apps*, **Quake VR: UNLEASHED** > Uninstall, or *Remove…*
  on the installer's first page. It removes the files it installed and the shortcuts; it asks before removing the HD
  textures, and leaves your own files (settings, saves, screenshots, notes, relit maps, backups) in the folder.

## Installing from the zip instead

Each release also has the package itself, `QuakeVR.zip`, for people who'd rather not use the installer. Then:

- Install the [Visual C++ runtime](#requirements) yourself if needed.
- Unzip it **into your Quake folder**, so that `quakevr` sits next to `id1`, and run **`QuakeVR.bat`** (it runs
  `ironwail.exe -game quakevr -vrmode`; anything you add to its command line goes to the engine), or **`QuakeVR Flat
  Screen.bat`** to play on your monitor. Since 1.2 starting
  `ironwail.exe` itself, or a shortcut of your own without `-game quakevr`, works the same: the game adds Quake VR's
  `quakevr` folder whenever it is missing from the command line (under a mod given with `-game <mod>`), and says so
  in every menu when it can't find it (a broken install: reinstall). Your settings, saves,
  screenshots and notes go in `quakevr`; the Map Library writes `cache` and `qvr_addons` in the Quake folder.
  Don't unzip it into the re-release's own folder (`Quake\rerelease`): the package's `SDL2.dll` would replace the
  re-release's.
- Or keep it in a folder of its own and name both folders on the command line:
  `ironwail.exe -basedir "<Quake folder>" -basedir "<QVR:U folder>" -game quakevr`, started in the QVR:U folder.
  Don't end either path with a `\`. (Started without `-basedir` from its own folder, the game finds Quake as
  Ironwail does, from Steam, GOG or Epic, and its own folder's `quakevr`.)
- **Updating:** unzip the new package over the old one. Your settings, saves, relit maps and notes are kept.
- **Uninstalling:** delete `quakevr`, `ironwail.exe`, `ironwail.pak`, `ironwail.pdb`, `QuakeVR.bat`,
  `QuakeVR Flat Screen.bat`, the two `.ico` files, `README-QuakeVR.txt`, `manifest.json`, `licenses` and the DLLs from
  the folder you unzipped it into. Check first that nothing else in that folder uses the DLLs.

The package contains:

| File | What it is |
|---|---|
| `ironwail.exe`, `ironwail.pak` | the engine, with QVR:U built in |
| `ironwail.pdb` | the engine's debug symbols: a crash report names the functions on the stack only with it there |
| `openxr_loader.dll`, `SDL2.dll`, `phonon.dll`, `qvr_dlss.dll`, `qvr_doom.dll` | libraries: OpenXR, SDL, Steam Audio, DLSS support and the wrist gadget's Doom |
| `licenses\` | the licences of what the package includes |
| `QuakeVR.bat`, `QuakeVR Flat Screen.bat` | the launchers: in VR (`-vrmode`), or on the flat screen (`-flatscreenmode`) |
| `QuakeVR-VR.ico`, `QuakeVR-Flat.ico` | the shortcuts' icons (a headset, a monitor) |
| `README-QuakeVR.txt` | a quick-start note |
| `manifest.json` | every file's size and checksum, for the installer |
| `quakevr\` | the game folder: QVR:U's models, sounds, textures, maps (hub, tutorial, firing range) and configs |
| `quakevr\tools\` | the scripts that relight your own copy of Quake's maps, and ericw-tools' `light.exe` (in `ericw-tools\`, GPL-3) for the in-game relighting (see [RELIGHTING.md](RELIGHTING.md)) |

## If VR doesn't start

The **VR Didn't Start** screen shows the first failed runtime, the startup step and the error code when available.
For example, `VDXR / system / XR -35` means the runtime could not provide a headset. Connect the headset in Virtual
Desktop and choose **Try VR Again**. A failure at `instance` happens before the game checks for a headset.
If the error persists, include the whole message and the **Diagnostics** folder in your report. The OpenXR log
also lists any other runtimes the game tried.

## OpenXR runtimes: SteamVR or Virtual Desktop

QVR:U uses whichever OpenXR runtime you pick in **Advanced Settings > Headset > OpenXR Runtime**. Switching restarts VR
without restarting the game. The line under it says which runtime is in use and why.

- **Auto** (the default): the runtime whose app is running. Virtual Desktop's Streamer means Virtual Desktop's own
  runtime (VDXR), or SteamVR's when SteamVR is the OpenXR runtime chosen in the Streamer's options; SteamVR means
  SteamVR's, the Meta app's server means Meta's. With none running, it's the system's active runtime. If that runtime
  can't start (no headset connected through it, for example), the game tries the other installed ones before playing
  flat (*Try Other Runtimes*, an advanced row: an idle SteamVR is tried only with *On, SteamVR too*, as trying it
  starts SteamVR). The console command `vr_xr_runtime_explain` prints what Auto sees and the order it tries runtimes
  in. After starting or closing a VR app, *Restart VR* chooses again.
- **System default:** the runtime that Windows has marked as active. This is usually the one set in SteamVR's or
  the Meta app's settings. An `XR_RUNTIME_JSON` environment variable the game was started with always wins.
- **Virtual Desktop (VDXR):** Virtual Desktop's own OpenXR runtime. It skips SteamVR entirely, which can give
  smoother frame pacing on a Quest. In Virtual Desktop's settings, keep *Emulate Index controllers* **off**. The
  first time you use it, check that your guns point where your controllers point (see below).
- **SteamVR:** SteamVR's runtime, for any headset SteamVR drives, including a Quest over Virtual Desktop or Link.
- A specific runtime's manifest: set `vr_xr_runtime 3` and `vr_xr_runtime_json "<path to the runtime's .json>"`
  in the console.

**Guns at the wrong angle?** Different runtimes report the controllers' pose slightly differently. Adjust *Hand
Pitch* (and *Hand Yaw*) in **Options > Height and Hand Calibration**.

## Mission packs

**No expansion is required for Quake's campaign, the VR hub, tutorial or firing range.** Scourge of Armagon
(`hipnotic`) and Dissolution of Eternity (`rogue`) are independent optional packs. Each enables its own campaign,
weapons, monsters and items; either works without the other. Pack weapons/items and their random drops are disabled
when their data is unavailable. Rogue is also needed for lava nails made by shooting through a torch's flame.

The installer finds the packs you own next to your Quake. For a zip install, put the complete owned pack data in its
folder alongside `id1`. QVR:U validates the pack's own required maps, models and sounds before mounting it; an empty
directory or a VR replacement view model does not establish that the pack is installed. Missing, incomplete or
corrupt packs are reported at startup. Their hub buttons are marked *unavailable*, and selecting their campaign is
blocked with a message explaining which data to restore. Run `vr_pack_status`, or choose *Debug > Reports > Mission
Pack Status*, to see each pack's status. Restore the pack from your owned copy when validation reports missing files
or a damaged archive.

In the hub, press an available campaign's button (Quake, SoA or DoE) and step into the portal. Keep the same pack
installation when restoring a save: changing the set of packs changes the saved model indices, so an incompatible
save is rejected before loading.

Use the hub or the Official Campaigns selector to start a campaign you own. QVR:U's game code contains Quake, Scourge of
Armagon and Dissolution of Eternity, so all three play with QVR:U's gameplay.

## Official campaigns

Open the main menu's **Select Campaign**, **Advanced Settings > Play > Official Campaigns**, or the hub's campaign board link.
The selector shows Quake, the two mission packs, Dimension of the Past (`dopa`), Dimension of the Machine (`mg1`)
and Dawn of the Machine (`mg3`), and the free packs Dwell (`dwell`), Quoth (`quoth`, needs Arcane Dimensions) and
Arcane Dimensions (`ad`), which the installer can download. Each entry reports missing data, incomplete/corrupt data, or
installed data with its native gameplay readiness. **Dimension of the Past is ready for native single-player VR**,
including authored normal/secret routes, deferred monsters, fog/exploding geometry, VR inventory carry/save/reset and
readable completion text/menu. **Dimension of the Machine is ready for native single-player VR** too: its hub and five
episodes through the rune gates to the final gate, mgend and the credits, the electrode puzzle, the seven Horde arenas,
and VR inventory carry/save/reset. **Dawn of the Machine is ready for native single-player VR** as well: its hub,
chapters and secret levels through the four runes to Chthon and the credits, the health and ammunition upgrades, the
Super Axe, axe buttons, bloody shotguns and new monsters, and the hidden Bloody Nightmare difficulty (found in its hub,
not in the menus) with its own ending. Coop context/join/respawn behavior of these three is not accepted
yet (MG1's Horde coop is tested between two local processes only; MG3's co-op and `dm1` come later); ordinary launch
requires `coop 0`, `deathmatch 0`, and `maxplayers 1`. Installed maps alone do not establish support: each campaign
was made ready on its own.

For an owned Steam installation, QVR:U checks the original Quake folder and its `rerelease` folders. It also
checks explicit `-basedir` roots and the existing Steam/GOG discovery paths. No expansion download or separate
installer is needed when complete data is found. For other copies, keep each complete owned pack folder alongside
`id1`, or use the two `-basedir` options shown [above](#installing-from-the-zip-instead). Detection does not copy
assets or write into the borrowed installation. The last explicit base has priority; a damaged copy there is reported
rather than silently replaced by another installation.

**Steam achievements.** On a PC, when the Quake folder in use is Steam's own copy (or its `rerelease` folder) and Steam
is running, QVR:U counts as playing Quake: playtime is tracked, and id's own maps give the rerelease's achievements under
its own conditions. Copies from GOG or Epic, copied folders, standalone headsets, add-on maps and mods have none.
`vr_achievements` in the console lists this session's; `-nosteamapi` on the command line keeps the game off Steam.

The newer campaigns also need current language tables from the owned rerelease `id1` data; their expansion
PAKs do not contain them. QVR:U borrows only these tables from the configured roots or enabled Steam/GOG
discovery, without adding the borrowed `id1` maps/models to your campaign paths. `-nosteam`, `-nogog`, and
`-noepic` disable the corresponding store lookup; explicit `-basedir` roots and their rerelease subfolders still
work. Keep the writable QVR:U folder as the last `-basedir`.

Custom local translations have priority. Missing, empty, or untranslated entries are filled from owned tables
in that language, then owned English. An old/incomplete table alone blocks ordinary launch and reports which
identifiers are missing; point `-basedir` at updated owned rerelease data or enable store lookup. No commercial
language text is included in the VR package.

Run `vr_campaign_status`, or **Debug > Reports > Official Campaign Status**, to inspect resolved folders,
language coverage, and readiness. Language-load messages show actual table paths. `loc_probe $identifier
[arguments...]` previews resolved/formatted text and prints the specific table that supplied it; **Debug >
Reports > Dopa Finale Text** previews the ending. `vr_campaign_select <folder>` uses the same availability checks as the selector. `vr_campaign_hub`
returns to the VR hub and restores the base campaign paths. Saves restore their campaign context, but still require
the same optional mission-pack set described above. Newer expansion save schemas may change during development.

Official campaign arguments such as `-game mg1` play the pack with QVR:U's own game code; the pack's original
`progs.dat` is never run. Developer-only `vr_campaign_native <folder>` bypasses the readiness
gate for testing and warns that gameplay/progression is incomplete. Use the normal selector for supported play.
What is still open is in the [backlog](vr-port/BACKLOG.md); how each campaign was made and checked, in the
[expansion audit](vr-port/archive/EXPANSIONS.md).

## Custom maps and mods

Command-line options below (`-game <folder>`) go after the shortcut's target (its Properties), or after
`QuakeVR.bat` for a zip install. Folders such as `quakevr` and `qvr_addons` are in the QVR:U folder (the Quake
folder for a zip install).

- **The Map Library** (*Download Maps* in the main menu and in the menus' corner) lists
  [Quaddicted](https://www.quaddicted.com/)'s archive of custom maps (its index is fetched when the game starts and
  cached in `cache\maps_index.txt`) and [Slipseer](https://www.slipseer.com/)'s maps (its listing is read at a
  person's pace, a page every few seconds, and kept in `cache\slipseer\`; a map's own page is read when you pick it,
  its download only when you install it; `vr_maps_slipseer 0` leaves Slipseer out). Type to search; the bar under the
  list sorts (rating, newest, oldest, size, title) and filters them (type, size, rating, installed only, and source:
  all, Quaddicted or Slipseer; with all, each map is tagged with its source). Pick one to read its author and source,
  what it needs (Arcane Dimensions, Copper...), its description and (Slipseer) its screenshot, then **Install**:
  it is downloaded and unpacked in the background, into its own folder `qvr_addons\<id>\`, and
  **Play** starts it. An installed package also has **Uninstall** and **Reinstall** (press twice to confirm).
  Packages that bring their own `progs.dat` are left out, since QVR:U can't run them
  (`vr_maps_allow_progs 1` lists them all the same). The downloads are kept in `cache\maps\`, at most `vr_maps_cache_mb`
  (512) MB; `vr_maps_fetch 0` (or `-nomapindex`) stops the start-up fetch. The console has the same: `maps_list`,
  `maps_info`, `maps_install`, `maps_play`, `maps_installed`, `maps_uninstall`, `maps_status`, `maps_cancel`,
  `maps_fetch`.
- **A map without its own `progs.dat`:** put its `.bsp` in `quakevr\maps`, then load it with
  `map <name>` in the console or from the main menu's *Play Custom Map*. For a map pack in its own folder, start the
  game with `-game <folder>`: QVR:U's gameplay stays, and the folder's maps, textures and sounds are added on top.
- **Arcane Dimensions** is played natively (its monsters, items and effects with QVR:U's gameplay) while its 1.80
  (patch 1) folder `ad` is installed in the Quake folder; Map Library maps made for it play the same way, and say so
  on their page, or say that it is needed when it is not installed.
- **A mod with its own `progs.dat` doesn't run.** QVR:U has no QuakeC interpreter (its game code is C++), so loading
  such a mod stops at the map with a message saying so. The mission packs, the re-release's campaigns, Arcane
  Dimensions, Copper, Dwell and Quoth are built in as C++. For modders: the guide to
  porting a mod's code is [vr-port/QUAKEC_MIGRATION.md](vr-port/QUAKEC_MIGRATION.md).

## HD textures (QRP)

QVR:U looks best with high-resolution replacement textures. It uses the same texture packs as other Quake engines
based on QuakeSpasm: images in a `textures` folder, looked up in `textures\<map name>\` first, then `textures\`, in
the game folders (`quakevr`, the mission packs, then `id1`). They get smooth filtering, and QVR:U makes bump maps
from them. A pack's own normal maps (`<name>_norm`) are used as they are. Glow images (`<name>_luma`) glow, and the
relight lights rooms with them.

The author plays with the **Quake Revitalization Project (QRP)** map textures, for Quake and both mission packs.

**The easy way:** tick *HD textures* in the installer. It installs the author's pack, converted losslessly to PNG,
into the QVR:U folder's `id1`, and `hipnotic` and `rogue` for the packs you own (never into your Quake folder). The
same pack, `quakevr-hq-textures-png-2026-10-03.zip`, is on the
[support files release](https://github.com/vittorioromeo/quakevr/releases/tag/assets-2026-10-08): to install it by
hand, extract it into the QVR:U folder (the Quake folder for a zip install).
[vr-port/TEXTURES.md](vr-port/TEXTURES.md) has its contents, credits and licence. Then see step 3 below.

To install it from the QRP archive instead: QRP was completed in 2016. Its own site,
[qrp.quakeone.com](http://qrp.quakeone.com/), still lists the packs, but its download links no longer deliver the
files. Get them from the
**[Quake Revitalization Project Archive](https://www.moddb.com/addons/quake-revitalization-project-archive)** on
ModDB instead: `QuakeRevitalizationProject.7z` (1.26 GB), a complete compilation of every QRP release, mission packs
included.

1. Extract the archive with [7-Zip](https://www.7-zip.org/). You need the **map textures** packages:
   `QRP_map_textures_v.1.00.pk3` (Quake), `QRP_SoA_map_textures_add-on_v.1.00.pk3` (Scourge of Armagon) and the
   Dissolution of Eternity map textures. The normal-map add-ons are optional: QVR:U makes bump maps from the
   textures by itself, and the author plays without them. The item textures are made for other engines and aren't
   needed.
2. Ironwail doesn't read `.pk3` files, so extract them too. A `.pk3` is a zip file: 7-Zip opens it, or rename it to
   `.zip`. Each has a `textures` folder inside. Extract the Quake one into `id1` (in the QVR:U folder, or the Quake
   folder for a zip install), so that you get `id1\textures\` with the `.tga` files and the per-map subfolders
   (`e1m1`, `dm3`, ...). Scourge of Armagon's goes into `hipnotic` (`hipnotic\textures\`), and Dissolution of
   Eternity's into `rogue` (`rogue\textures\`).
3. If you use relit maps, install the textures first, or run the relight again afterwards: it relights the maps the
   textures change by itself. The relight gives textures that glow in QRP but not in Quake's own images (some lamps
   and panels) a light of their own. See [RELIGHTING.md](RELIGHTING.md).

To play without the pack, move its `textures` folders out of `id1`, `hipnotic` and `rogue`.

## Relit maps and see-through water

This is optional, but it changes the look more than anything else. Quake's 1996 lightmaps have no ambient
occlusion, no coloured light and no bounce, so the world looks flat in VR. The relight gives **your own copy** of
every map of Quake and the mission packs soft shadows, dark corners, coloured light, and lamps, light panels and
glowing buttons that light their rooms. The same step makes **water, slime and teleporters see-through**: id's maps
were compiled with liquids as solid walls for visibility, so engines keep their water opaque, and the VisPatch data
files add water-aware visibility. QVR:U loads the relit maps in place of the originals. id Software's maps can't be
redistributed, so they are made on your PC, once, into `quakevr\relit\` (about 210 MB).

**With the installer:** tick *Relight the maps*. It also downloads VisPatch's data into `quakevr\tools\vispatch`,
and at the end of the install the game (started hidden) relights every map; skipped or interrupted, the game relights
them in the background the first time it starts.

**In the game:** *Advanced Settings > Graphics > Relighting* (Menu Detail: Advanced) relights the map you are in, an
episode, a game or every map, in the background while you play, with brightness sliders. With the VisPatch files in
`quakevr\tools\vispatch` it makes the water see-through too (*See-Through Liquids*, on by default; dimmed without
the files). See [RELIGHTING.md](RELIGHTING.md#relighting-in-the-game).

**With the script** in `quakevr\tools\`: [RELIGHTING.md](RELIGHTING.md) has the step-by-step guide. In short, you
need Python 3, [ericw-tools 2.0.0-alpha11](https://github.com/ericwa/ericw-tools/releases/tag/2.0.0-alpha11) (the
package's own `quakevr\tools\ericw-tools\light.exe` works) and the
[VisPatch data files](https://sourceforge.net/projects/vispatch/files/vispatch%20data/1.0/), and, to get the same
result as the author, the QRP textures installed first. Then, from a Command Prompt in the QVR:U folder:

```
python quakevr\tools\relight_maps.py --quake "C:\Program Files (x86)\Steam\steamapps\common\Quake" --light "quakevr\tools\ericw-tools\light.exe" --vis-dir "C:\tools\vispatch"
```

It takes about a minute on a fast PC.

**Playing with them:** the relit maps are used from the next map you load. *Advanced Settings > Graphics > Relit Maps*
switches between the relit and the original lighting. Water on the relit maps is see-through (*Advanced Settings >
Graphics > Transparency > Water Alpha*, 0.3 by default; other maps keep opaque water whatever it says). Lava is
not water-vised by VisPatch, so it looks opaque.

QVR:U's own maps (the hub, tutorial and firing range) are already relit in the package.

## Doom on the wrist gadget

The wrist gadget plays Doom (**Options > HUD, Haptics and Sound > Doom on the Wrist Gadget**). Freedoom, free and
included, is played unless you own DOOM: a Steam copy (The Ultimate DOOM, DOOM II, Final DOOM, DOOM + DOOM II) or a GOG
one is found by itself. Any other copy: drop `DOOM.WAD` (or `DOOM1.WAD`, `DOOM2.WAD`, `TNT.WAD`, `PLUTONIA.WAD`) into
`quakevr\doom\wads\` (the Doom page's *Open the WAD Folder* opens it); the page shows which one is in use and lets you
pick another. Doom's settings and saves are in `quakevr\doom\`.

## Voice notes

Voice notes (off by default; see [FEATURES.md](FEATURES.md#playtesting-tools)) are saved as `.wav` files in
`quakevr\notes\`. To turn them into text, the repository has `Misc\quakevr\transcribe_notes.py`. It runs Whisper
locally, through [faster-whisper](https://github.com/SYSTRAN/faster-whisper), and writes `quakevr\notes\NOTES.md`: every
note with its transcript, context and screenshot.

```
python -m pip install --user faster-whisper
python Misc\quakevr\transcribe_notes.py --notes "<QVR:U folder>\quakevr\notes" [--device cpu|cuda]
```

The Whisper model (`large-v3-turbo` by default) downloads once, the first time. Only new notes are transcribed.

## Performance

In VR, a missed frame is felt. What helps most:

1. **Graphics preset:** *Options > Graphics Presets*. The presets are *Off (Quake)*, *Low*, *Medium*, *High* (as
   shipped), *Ultra* and *Standalone* (the Quest app's). It sets the shadows, lights and model lighting. You can adjust
   single settings afterwards.
2. **Render Scale** (Options > Display and Graphics, or Advanced Settings > Headset): below 1 renders fewer pixels and
   upscales them smoothly. Above 1 gives smoother edges if the GPU has headroom.
3. **The runtime's resolution:** QVR:U renders at the size the runtime asks for. SteamVR's per-application
   resolution should be 100%. With Virtual Desktop, its quality preset multiplies SteamVR's, so a high preset plus
   SteamVR supersampling can mean over twice the headset's pixels. A lower refresh rate (90 instead of 120 Hz) also
   helps.
4. **Try Virtual Desktop's VDXR runtime** on a Quest: it skips SteamVR's compositor.
5. **Hide Lens Corners** (Advanced Settings > Headset) skips pixels you can't see. **Anti-aliasing** (Graphics; 4x by
   default) costs GPU time: 2x or off is cheaper.

**Finding out what's slow:** *Advanced Settings > Graphics > Performance Profile* (`vr_profile 1`) times each part of
the frame, on the CPU and the GPU, and writes `quakevr\profile\profile_<map>_<date>.csv`. `vr_profile 2` also shows the
costliest parts on the wrist gadget.

**If it gets slower the longer you play:** the *Memory Log* (`vr_memstats_log 60`, off by default) writes a row a minute
to `quakevr\profile\memstats_<date>.csv`, with the game's memory, what it draws, and its frame times next to the
runtime's. `vr_memstats` prints the same in the console. To tell whether the game or the runtime is at fault:
once it has slowed down, restart only QVR:U on the same map. If the frame rate is back, it's the game. If it
only comes back after restarting SteamVR or Virtual Desktop too, it's them.

## Troubleshooting and bug reports

**If the game crashes, or VR doesn't start, run the Start menu's Quake VR UNLEASHED (diagnostics) shortcut and send us
the folder it names.** You can also add `-diagnostics` to the command line, or use `QuakeVR.bat -diagnostics` for a
zip install. Play until the problem happens, then quit. The game puts everything a report needs in one folder,
`quakevr\diagnostics\<date>_<time>`, and opens that folder when you quit:
- the console;
- the graphics driver's messages;
- the OpenXR runtime's and loader's messages;
- the crash report, if there is one;
- copies of SteamVR's and Virtual Desktop's logs from that run.

Zip the folder and attach it. This mode is slower, so use it only for a report. *Advanced Settings > Debug > Profiling
and Memory > Diagnostics Mode* turns it on from the next start.

**After a problem that has already happened,** the Start menu's **Quake VR UNLEASHED (Create Bug Report)** (or
*Advanced Settings > Headset > Create Bug Report* in the game) zips the last run's logs into `quakevr\bugreports`.

Start the game with the Start menu's **Quake VR UNLEASHED (log for bug reports)** (or add `-condebug` to its command
line; `QuakeVR.bat -condebug` for a zip install). The console goes to `qconsole.log` in the folder the game started
in (the QVR:U folder), which is the most useful thing to attach to a report. If the game crashes or stops on an
error, it writes a crash report, `quakevr\crash\<date>_<time>.txt`, and a `.dmp` beside it, and its message names
them: attach both.

Paths under *Advanced Settings* need *Menu Detail: Advanced* (the last row of every page) for most pages, and *Debug* pages
need *Developer*.

| Problem | What to try |
|---|---|
| Map preparation reports a missing Visual C++ DLL | Check the Visual C++ runtime in [Requirements](#requirements). Running the installer again (*Repair*) also checks it. |
| Nothing in the headset | Look for the `VR:` lines in the console: they name the OpenXR call that failed. Check that the runtime is running, then `vr_restart`. Try another runtime in Advanced Settings > Headset. |
| Guns point the wrong way, hands misplaced | Adjust *Hand Pitch* and the other *Hand* rows in Options > Height and Hand Calibration. *Weapon Offsets (Held Weapon)* (Weapons, at Menu Detail: Developer) moves a single weapon in the hand. |
| Double vision, wrong scale | Send the output of `vr_status`, and a screenshot of the desktop mirror with `vr_window_view 3` (both eyes; Advanced Settings > Body and Display > Recording (Window View) > Window View). |
| Too tall, too short, floor in the wrong place | *Set Height Now* while standing straight, *World Scale*, *Floor Offset*. |
| Water isn't see-through | Needs maps relit with the VisPatch files (by the installer, the script, or in the game with *See-Through Liquids*), and *Transparency > Water Alpha* below 1 (0.3 by default). See [RELIGHTING.md](RELIGHTING.md#troubleshooting). |
| No sound | Check the Windows output device (your headset's audio) and Ironwail's volume options. |
| Slow or stuttering | See [Performance](#performance). |
| A crash | Run the **Diagnostics** shortcut, make it crash again and send the `quakevr\diagnostics\<date>_<time>` folder. Otherwise send `qconsole.log` up to the crash, the crash report and its `.dmp` (`quakevr\crash\`). Either way, say what you were doing. |
| VR starts then fails, or crashes at the first frame | Set `vr_xr_api_layers 0` (Debug > Profiling and Memory > OpenXR API Layers). This turns off overlays' and toolkits' OpenXR layers (a VR start that fails with them on is tried once more without them by itself, on Windows, and says so). Close overlays such as RivaTuner, Discord's and Steam's. With Virtual Desktop, also try its OpenXR runtime set to SteamVR, with SteamVR started first. `vr_xr_runtime_explain` lists the layers and the other programs' DLLs in the game. |
| Crashes while starting, before the first map (often after a graphics driver update) | Add `-glsafe` to the command line: graphics safe mode for that start, what the renderer can do without (the driver's optional features, the pipelines kept from the last runs, MSAA, the large shadow atlas) off. The game turns it on by itself after such a crash; `vr_glsafe_status` says what is off and why. |
| Settings in a mess | *Options > Reset Controls and Every Setting*, or delete `quakevr\ironwail.cfg` for a completely fresh start (the installer's *Reinstall…* with the settings ticked does the same, keeping a backup). |
| "`<mod>`'s progs.dat is not supported" | The mod brings its own game code, which QVR:U can't run: see [Custom maps and mods](#custom-maps-and-mods). |

Report bugs and ideas on the [GitHub issues page](https://github.com/vittorioromeo/quakevr/issues), with the log,
your headset and runtime, and, for performance, a profile or memory log.
