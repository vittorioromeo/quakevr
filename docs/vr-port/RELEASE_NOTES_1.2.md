# Quake VR: UNLEASHED 1.2.0 beta 18

**Try The Spillway.** In PCVR, open the console and enter `vr_scenario spillway`. Wall-jump through the pines,
shoot out the lights, blast open a roof and flood a gap to swim across it. Each of the 32 stops has a checklist.
Use `vr_spill 21 reset` to jump to the flood lock or `vr_scenario stop` to finish.

**Multiplayer now uses network version 87.** Update the host, dedicated server and all guests together.
Beta 17 and earlier cannot join beta 18.

## What changed since beta 17

- **Campaign co-op** — Open **Options > Co-op Settings** as host. Enhanced shares keys, restocks ammo and
  health packs after 30 seconds and lets you keep your gear on death. Pick Classic for the earlier rules,
  or adjust friendly fire, respawn and rejoin settings individually. These apply online and in splitscreen.
- **Grabbing enemies** — Catch a scrag by the tail and pull it out of the air. In VR each hand can hold a
  different enemy, including by a backpack. On a flat screen, press **H** with both hands free to grab one
  enemy with both hands. Time it right and you can catch a live grenade. Crouch and kick in VR for a leg sweep.
- **Ogres** — Armed Ogres are now on by default. Steal a launcher and you get two grenades. Adjust the count
  or switch back to classic ogres under **Advanced Settings > Combat > Armed Humanoid Replacements**.
  Chainsaws and drills stay quiet until the ogre spots a target.
- **World and combat** — Shoot through branches and moss, set grass alight with lightning and flood tunnels
  across map seams. Elites have glowing eyes and embers. Gun smoke follows the muzzle, and fences cast
  shadows through their cutouts.
- **Sound and performance** — Switch audio devices in play. Music fades on interruptions and weapon loops
  stop on map changes. Rocket craters take less work to open. Vulkan skips more hidden effects, and DLSS
  Frame Generation keeps the crosshair sharp.

[Full 1.2 patch notes](PATCH_NOTES_1.2.md) · [Spillway guide](PCVR_SHOWCASE_1.2.md) · [Multiplayer guide](MULTIPLAYER.md)

## Installation

Back up your saves and settings. You need your own Quake game data. Windows and Linux require Vulkan 1.3.

- **Windows** — Run **QuakeVR-Setup.exe** from this release or use **QuakeVR.zip** for a manual installation.
- **Standalone Quest** — Choose Meta Quest in Setup or install the matching **QuakeVR.apk** and game files.
  Beta 3 and later update in place. For beta 1 or 2, [back up your saves before uninstalling](RELEASE_NOTES_1.2.md#beta-3-2026-11-24).
- **Linux** — [Build from the beta 18 tag](LINUX.md).

To report a problem, use **Advanced Settings > Headset > Create Bug Report**. Attach the ZIP and include the
map, game mode, GPU or headset and OpenXR runtime.

[Beta 18 downloads](https://github.com/vittorioromeo/quakevr/releases/tag/v1.2.0-beta18)

---

# Quake VR: UNLEASHED 1.2.0 beta 17

**Virtual Desktop + SteamVR** — Fixed a startup failure that could show “Headset needs another Vulkan device” even when the game and headset used the same GPU. If you switched to VDXR to work around that message, you can try SteamVR again.

**Player ragdolls** — All four player models now have matching physics rigs again. Your body keeps its proportions after death, including in multiplayer.

## Controls and sound

- **Bayonets and daggers** — Put your empty hand on the mount under the muzzle. Press grip and B/Y on that hand in either order. If your controller has no free B/Y, choose **Remove Blade → Grip** under **Bayonet Mount**. That setting applies to all weapons.
- **Picking up guns** — A hand closing just shy of a map weapon can now take it, even with magnetic pull off.
- **Storms** — Close thunder is quieter. Rain, wind and other effects keep their previous levels.
- **Reloading** — A deeper knock follows the final shell click so you can hear when the gun is full. [Issue #92](https://github.com/vittorioromeo/quakevr/issues/92)

## Other changes

- Arms bend more naturally at the elbow, with fewer gaps in the armour.
- Tracked boots and legs push props where they touch. You can press buttons with a boot, a kick, a sweep or a stomp.

## Before you update

- **Multiplayer uses network version 81.** Everyone in the group needs the update, including the host.
- Back up your saves and settings. You need your own Quake game data.
- Windows and Linux require Vulkan 1.3. Use a current graphics driver.

[Beta 17 downloads and installation](https://github.com/vittorioromeo/quakevr/releases/tag/v1.2.0-beta17)

---

# Quake VR: UNLEASHED 1.2.0 beta 16

**Vulkan replaced OpenGL** on Windows, Linux and standalone Quest. PC players need Vulkan 1.3.
Multiplayer moved from network version 77 to **80**.

- Quest gained a faster rendering path. Portal depth and lighting are more consistent between eyes.
- Headset sessions recover more reliably after interruptions. If the runtime asks for a restart,
  reconnect your headset before launching.
- DLSS keeps upscaling data separate for each splitscreen player and for Frame Generation.
- Tracked legs bend at the knee during sweeps and stomps.

[Beta 16 downloads and installation](https://github.com/vittorioromeo/quakevr/releases/tag/v1.2.0-beta16)

---

# Quake VR: UNLEASHED 1.2.0 beta 15

**Try a chainsaw in one hand and a grenade launcher in the other.** Armed Ogres join the Toolgun roster, fallen teammates can watch the rest of an arena wave, and split-screen scenes now make room for every local player and scripted bot.

[Full patch notes since 1.1.0](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/PATCH_NOTES_1.2.md)

## Before you update

- Network version 77 is unchanged from betas 13 and 14. For the new gameplay and animation fixes, update everyone in your group.
- Quest players on beta 3 or newer can update in place. If you still have beta 1 or 2, back up your saves and uninstall the old app once before installing. See the [beta 3 instructions](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/RELEASE_NOTES_1.2.md).
- Sound Volume now defaults to 1.0. If you used the old default of 0.7, check the volume before playing. Destructible World's Extreme setting is now called Unrestricted.
- For a bug report, use **Advanced Settings > Headset > Create Bug Report**. Attach the ZIP and tell us the map, game mode and what you were doing.

# New in beta 15

## Combat

- Enable **Advanced Settings > Combat > Armed Humanoid Replacements > Armed Ogres** to meet them in maps. The default keeps the classic ogres. To try one immediately, open **Toolgun > Spawn > Monsters > Armed Humanoid** and choose **Ogre**. Leave the weapons blank for its chainsaw and launcher.
- Downed enemies are less likely to trap a gun against their hips. Crossbow knights hold the grip higher to clear the floor. Some recoil and clipping issues remain during falls.
- Flat-screen hands follow the surface of a body or prop as you drag it. Limb tearing is optional and off by default.
- On a flat screen, the off-hand torch now reaches farther in front of a nailgun to light the nails. Gunfire is a little louder in the sound mix.

## Playing together

- In co-op Survival Arena, a fallen VR player can fly around the fight. On a flat screen, attack cycles teammates and jump switches to free flight. Return when the wave ends.
- Split-screen players see matching wounds on moving monsters. Local scenes can fit four players and three bots. A second player's spawn no longer blocks the axe in the limb test.
- Guests use their own volume settings for more combat sounds. Split-screen uses player one's settings. Walking sends fewer redundant equipment updates.

## Maps, performance and Quest

- Weather Effects lets you choose authored weather, random weather, a mix of both, or neither. Players on the same server share the weather.
- Large maps use less memory. Changes to pathfinding and collision setup reduce stalls during fights.
- Quest 2 starts with its own graphics preset. Shader changes address hardware limits, and new diagnostics help track down a black display.
- Texture Tweaks can mark breakable computer screens. The updated playtest checklist includes shortcuts to individual scenes.

# Beta 14 (2026-12-21)


**Choose VR or flat screen when you start, watch a storm roll over the hub, and hear your guns over the monsters again.** The pines sway, burn and light up the night, computer screens shatter when shot, and the burst rifle has a new, heavier sound.

The **FULL PATCH NOTES** button on the main menu opens the [cumulative changes since 1.1.0](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/PATCH_NOTES_1.2.md).

## Before you update

- **Beta 13 and beta 14 can play together.** Both use network version **77**. Beta 12 and earlier cannot join either one. A few new things need beta 14 on both sides: a guest's Next Run panel showing the host's choices, the force grab by the grip in someone else's game, and smooth climbing out of craters as a guest.
- **VR or flat screen.** Setup's shortcuts and Play buttons now say which one they start (an update adds this to the shortcuts it made before). Started any other way, the game asks you. Tick **Remember My Choice** to skip the question; change it later in **Options > Start Game In**.
- **The mix is quieter.** Your guns stand out over the monsters' again, but the world as a whole is several dB quieter than in beta 13. Turn your headset's or PC's volume up a little.
- **Quest standalone** players on betas 3 to 13 can update in place. If you still have beta 1 or 2, back up your saves and uninstall the old app once before installing. See the beta 3 instructions in the [release history](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/RELEASE_NOTES_1.2.md).
- **Destructible World is on Normal by default and is experimental.** For intact maps, select **Off** in **Options > Gameplay > Destructible World (Experimental)**.
- Mods that supply their own `progs.dat` are not supported. Arcane Dimensions, Quoth and Dwell are built in.
- Please report problems through **Advanced Settings > Headset > Create Bug Report**. Attach the ZIP and tell us the map, game mode and what you were doing.

# New in beta 14

## Starting the game

- **VR or flat screen, asked at the start.** "Where do you want to play?" fills the screen with two big choices. Without an answer it starts in VR after 15 seconds; touching a key, a pad or the mouse stops the countdown.
- **If VR can't start, you play properly on the flat screen.** The game says why (no headset, no runtime, and so on) and offers **Try VR Again** and **Play on Flat Screen**. **Try VR Again** stays in Options.
- **Two shortcuts with their own icons**: a headset for VR, a monitor for the flat screen. `QuakeVR Flat Screen.bat` and the Linux launcher's *Play on Flat Screen* do the same.
- **SteamVR is started for you** when it is your headset's runtime, and the game waits for it with a panel you can close with Escape or B. Buttons and triggers you press while it waits no longer reach the game afterwards.
- **No more Remastered or Original question.** The game uses the Quake folder Setup found. If you have both store versions, it takes the Remastered one.
- **Fewer files beside the game.** The game no longer needs the Visual C++ runtime, and curl, zlib and the music decoders are built into it. The only DLLs left are SDL2, the OpenXR loader, Steam Audio and our optional DLSS and Doom modules. The Map Library's index downloads compressed: a page of 200 maps is 1.8 MB instead of 5.3.

## The hub

- **A storm.** Every half minute to a minute and a half, lightning flickers in the sky, two to four uneven flashes at a time, sometimes with a visible bolt far off. The open ground, the wet stones and the lake light up with it; rooms stay dark except where the sky reaches in. Thunder follows after the distance's delay: a hard crack and a heavy roll when near, a long rumble when far, muffled under a roof.
- **Lightning Flashes** in **Options > Display and Graphics** (Full, Soft, Off) is there for anyone sensitive to flashing light. Even on Full there are never more than three flashes a second, and their brightness is capped. Off keeps the thunder.
- **The pines move and burn.** Push a bough with your hand, your body, a carried thing or a blast and it swings back. Blades and shots cut needles off. Fire spreads along the boughs from patch to patch, a tree burns bare in about 14 seconds and smokes, and a burning pine lights the ground around it (the nearest one casts shadows).
- **Flames lean in the wind** under the open sky: braziers, wall torches, a torch in your hand. Under a roof they stand still.
- **The lake** is calm and dark blue: no blotches, white dots or foam flecks.
- **The portal sounds like Quake's own teleporters**, one sound heard whole from stepping in to arriving.
- **In co-op the teleporter follows the host's Next Run panel**, whoever walks in first, in network games and in splitscreen. Guests' panels show the host's choices.
- **Rain, wind and wet ground on 16 of the original episodes' maps**, with distant storms on seven of them, in their open-air parts.

## Level changes (single player)

- **Leaving a level fades to black** with the portal's rim, sparks and sound, then comes up from black on the next map. Level exits, secret exits, episode gates and the hub's buttons do this; loading a save, dying, the console and the menus still cut straight. Multiplayer keeps the plain change, so nobody waits for anyone.
- **The hub's arch shows its picture in the headset too.** It stands in the room, so you can turn your head while the next map loads, and you arrive facing the way the picture faced. Nothing moves the view for you. On the Quest the arch shows its violet glow instead.

## Breakable screens

- **Computer screens shatter when shot**, the whole glass at once: it goes dark and cracked, with shards, the sound of breaking glass and sparks. Bezels, buttons and the wall around them don't break. We checked 109 screen pictures one by one. Saved, and the same for everyone in multiplayer.

## Weapons and sound

- **The burst rifle has a new sound**: a 7.62 mm rifle recorded beside the shooter, short and dry, with the gunfire layers under it (a thump, the action, the room). It replaces a recording made downrange. Credits: Snake's Authentic Gun Sounds by SnakeF8.
- **The burst rifle hits harder in your hands**: 7 damage a round instead of 6 (21 a burst). The grunts' bursts are unchanged.
- **Your guns stand out over the monsters' again.** The whole mix ran about 8.6 dB hotter than Quake's, so the game's limiter squeezed your own shots hardest: your shotgun could end up no louder than a grunt's at 3 metres. The mix is back at Quake's level, and your guns get a few dB more than the rest.
- **Every sound belongs to one of 15 categories** (your guns, enemy fire, explosions, impacts, monsters, ambience, weather and so on), each with its own loudness: your guns 4 dB up, enemy fire and explosions 3, the ambience 3.5 down. We balanced them with a new Sound Mixer in the Debug menu of development builds; in this release the levels are fixed.

## Playing on a flat screen

- **Your gun sounds like it is in your hand**, as in VR: its shots, reloads and holsters come from the gun you hold, in 3D and with the room's echo, instead of from the middle of your head.
- **The tutorial's tips finally show on a flat screen.** They were counted as seen but never drawn. They appear at the top of the view, clear of the crosshair and of other messages.
- **A tapped throw goes a shorter way**: a grenade about 0.4 of the old distance, dynamite about a quarter. A full charge throws as far as before.
- **Sliding with two guns**: the guns tilt with your shoulders and keep to their sides of the screen; one gun, a melee weapon or a torch stays in its place. Other players see your chest turned the right way too.

## Playing in VR

- **Force grab with the grip**, as in Half-Life: Alyx. **Advanced Settings > Carrying and Throwing > Force Grab** has **Force Grab Button** (Trigger or Grip), **Force Grab Aim** (Finger or Palm) and **Force Grab Leniency** (how wide and far it reaches). They are on the hut's Body and Immersion panel too, and the tutorial's settings room has a practice corner with tables of rocks and bricks. With the grip, flick your hand up to pull.

## Both

- **Touch takes them** (Advanced Settings > Carrying and Throwing > Carrying > Weapons and Keys): walking over a map's floating weapon now puts it in a free hand. With both hands full nothing happens. The default still asks you to grab them.
- **Climbing out of craters**: the slopes a blast carves can be walked up to 63 degrees, so you no longer slide back into a hole. Out of a one-blast hole you now walk out 71 of 72 ways we tried, instead of 58 of 71. The maps' own slopes and the walls of deep, stacked holes are unchanged.
- **Menu panels in splitscreen**: every player's map panels are drawn for him, and only the first player's fire button clicks them.

## Speed

- **Quest 3 at 90 Hz** (the Quest 3 (90 Hz) graphics level, as installed, warmed up): the hub holds 90 frames a second at the start, the gate, the pier, the range, among the trees and in the hut. The hills run at 83.5 to 85 and the bridge, looking along the valley, at about 79. At 72 Hz that view holds 72.
- **Quest with Foveation Off** no longer drops its frame rate under dynamic resolution: at the hills 72 instead of 56 frames a second at 72 Hz, 73 to 77 instead of 64 at 90 Hz.
- **Fewer hitches on the Quest 3**: the first blast in the hub's densest grove (the slowest frame's main thread 20.6 ms, now 16.7 to 18.7), the first break of several screens at once (32.6 to 37.6 ms, now 19.2 to 22.0) and standing in fire (27 to 35 GPU spikes every 6 seconds, now 3 to 6, and smaller).
- **The hub's map** has about a sixth fewer world triangles in the file and draws a quarter to a half fewer in the views we checked, with the same surfaces. Its menu panels are redrawn only when they change.
- **DLSS Frame Generation at your monitor's refresh rate** delivers its real frames more evenly. On a 359 Hz monitor the typical delay from a frame's start to its image went from 14.1 to 11.1 ms in e1m1.

## Fixes

- Armour plates no longer float above you after a long session.
- Doom on the wrist: closing it, restarting it or quitting the game while it runs no longer hangs the game.
- When the Direct3D 12 presentation fails, the game falls back to OpenGL's presentation.
- A tracker music track restarts cleanly when it loops.

## Known limitations

- The destructible world, including its liquids, is experimental. Keep a save before exploring shortcuts, especially in Extreme. Progression protection cannot anticipate every custom map.
- Arcane Dimensions, Quoth and Dwell are experimental.
- On the Quest the sky, the rain and models flash with the lightning, but the ground and walls don't yet.
- If your headset's session ends in the middle of a game, the flat view is not fully playable until you restart VR (`vr_restart` in the console) or the game.
- An axe swung at a body lying on the floor sometimes does not register.
- The hub's wind sounds are placeholders for now.
- Multiplayer is still in beta. Some routers need port forwarding or a virtual LAN. Custom maps outside Map Library packages must be installed separately.
- Quest testing has focused on the Quest 3. The first launch after an update can spend extra time preparing shaders.

# Beta 13 (2026-12-20)

**Fewer stutters.** Shooting out a lamp, blowing craters, flooding a tunnel and switching campaigns in the hub hold the game up for much less time. Guests in multiplayer see more of what the host sees.

The **FULL PATCH NOTES** button on the main menu opens the [cumulative changes since 1.1.0](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/PATCH_NOTES_1.2.md).

## Before you update

- **Update everyone together.** Beta 13 uses network version **77**. Beta 12 and earlier (version 76 and below) cannot join a beta 13 game or server, and beta 13 cannot join theirs. The game says which version to install.
- **Quest standalone** players on betas 3 to 12 can update in place. If you still have beta 1 or 2, back up your saves and uninstall the old app once before installing. See the beta 3 instructions in the [release history](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/RELEASE_NOTES_1.2.md).
- **Destructible World is on Normal by default and is experimental.** For intact maps, select **Off** in **Options > Gameplay > Destructible World (Experimental)**.
- Mods that supply their own `progs.dat` are not supported. Arcane Dimensions, Quoth and Dwell are built in.
- Please report problems through **Options > Create Bug Report**. Attach the ZIP and tell us the map, game mode and what you were doing.

# New in beta 13

## Speed

- **A light going out near craters no longer stops the game.** On a large map with 40 craters, the longest pause it caused in a frame went from 12.6 to 0.3 ms.
- **Explosions and floods are smoother.** The first step of making a crater went from 1.6 to 0.4 ms, and redrawing the lights' shadows after a blast from 1.1 to 0.2 ms. While water rises, its lighting now takes 0.02 ms a frame on average instead of 0.21.
- **The hub stutters less.** The slowest frame when you change the campaign went from 11.8 to 7.0 ms, and the first switch to Arena Mode from 11.5 to 7.6 ms. With frame generation off, a typical frame in the hub went from 3.98 to 3.82 ms.
- **DLSS on a flat screen** costs the graphics card about 0.2 ms less per frame, measured in three places, with the same picture.
- **DLSS Frame Generation on a flat screen.** The hub runs 2.7% more real frames: 175.1 a second instead of 170.5, or 350 instead of 341 with the generated ones. After a short slow stretch the game is back at full speed at once: 5.3 ms a frame right after it, instead of 9.3.
- We measured these on one quiet PC with an RTX 4090, at 3440x1440 with DLAA, against the build just before each change. They are typical results of repeated runs. Your gains depend on your PC, and we did not measure a PC headset.

## Playing with others

- **Toolgun ladders, portals and labels reach guests.** Guests see the ladders you place, the view through portals and the labels on permanent objects.
- **Toolgun previews for guests** show an armed enemy with the weapons it will carry.
- **Crouching under low ceilings** now works the same for guests: you stay down until there is room to stand up.
- **Guests' feet find ledges** while climbing, and the chain of a flail swings in a guest's hands.

## The hub

- The green specks on the lake are gone: the water is dark blue all over.
- Every lantern shows its whole flame inside its iron frame.
- The settings hut's **Advanced Graphics** screen has **Ambient Light**, **Light Contrast** and **Rain**. Changes show outside at once.

## Enemies

- Flies come to a body after it has lain still for about 16 seconds, instead of 4.

## Quest standalone

- We measured the new hub on a Quest 3, shortly before this release, with the rain on and Render Scale fixed at 0.55. Asking for 90 Hz, it ran at 67 to 90 frames a second, depending on where you look. At the default 72 Hz, the heaviest view ran at 69.5.
- Work on the hub's speed on the Quest goes on. If it runs slowly for you, lower **Render Scale**.

## Known limitations

- The destructible world, including its liquids, is experimental. Keep a save before exploring shortcuts, especially in Extreme. Progression protection cannot anticipate every custom map.
- Arcane Dimensions, Quoth and Dwell are experimental.
- An axe swung at a body lying on the floor sometimes does not register.
- The hub's wind sounds are placeholders for now.
- Multiplayer is still in beta. Some routers need port forwarding or a virtual LAN. Custom maps outside Map Library packages must be installed separately.
- Quest testing has focused on the Quest 3. The first launch after an update can spend extra time preparing shaders.

# Beta 12 (2026-12-20)

**The hub has weather, the lamps break, and water goes where you let it.** Start Quake VR and look around: rain on the stones, wind in the pines, and an arch that shows the place you are about to enter.

The **FULL PATCH NOTES** button on the main menu opens the [cumulative changes since 1.1.0](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/PATCH_NOTES_1.2.md).

## Before you update

- **Update everyone together.** Beta 12 uses network version **76**. Beta 11 and earlier (version 70 and below) cannot join a beta 12 game or server, and beta 12 cannot join theirs.
- **Quest standalone** players on betas 3 to 11 can update in place. If you still have beta 1 or 2, back up your saves and uninstall the old app once before installing. See the beta 3 instructions in the [release history](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/RELEASE_NOTES_1.2.md).
- **Destructible World is on Normal by default and is experimental.** For intact maps, select **Off** in **Options > Gameplay > Destructible World (Experimental)**.
- Mods that supply their own `progs.dat` are not supported. Arcane Dimensions, Quoth and Dwell are built in.
- Please report problems through **Options > Create Bug Report**. Attach the ZIP and tell us the map, game mode and what you were doing.

# New in beta 12

## The hub

- **It rains.** Light rain falls on the hub, splashes on the ground and rings the lake. Roofs keep it off, and the sound changes from open rain to a patter overhead as you walk inside. Exposed ground turns dark and wet, with puddles and long reflections of the torches and the moon. Switch it off with **Options > Display and Graphics > Rain**.
- **Wind gusts.** Every few seconds a gust leans the grass, hanging moss, dust, rain and pine branches the same way, and you hear it pass. The wind sounds are placeholders for now.
- **You get wet.** Your hands, body and weapons drip after a while in the rain and dry under a roof. Rain also washes blood off you in streaks, more slowly than swimming does. Open wounds bleed through again once you are dry.
- **The portal shows where it leads.** The arch holds a picture of the chosen campaign's first map, with real depth as you move your head. On a flat screen, stepping in opens that picture over your whole view until the map is ready. In the headset the view fades to violet instead, and nothing moves by itself.
- Setup makes these pictures at the end of an installation. To make them yourself, use **Advanced Settings > Graphics > Relighting > Make Every Campaign's Picture**. Until a picture exists, the arch shows the plain shimmer.
- **Clearer choices.** Campaign buttons are carved stone that stays pressed and glows, and a ray of light marks the chosen pillar. **Arena Mode** is now chosen at its pillar like a campaign, and the Next Run panel switches to the arena's options.
- A new look all round: burnt, carved lettering, dark cobbles, old pines, cliffs in the haze, and a settings hut whose four screens are the same size.

## Shootable lamps

- **Shoot the lights out.** Lamps that are part of the map's textures now flicker when hit, then smash and go dark. The room dims by that lamp's share of the light. Bullets, nails, lightning, explosions, melee blows and thrown objects all work.
- Broken lamps stay broken in saved games and look the same to everyone in multiplayer. Wall buttons and switches never break.
- It is on by default and separate from the destructible world: **Advanced Settings > World > Shootable Lights**.

## One-use weapons

- **An amber screen shows what is left** on every weapon you cannot reload: the burst rifle, the laser rifle, the flare gun, the chainsaw, the drill and Arcane Dimensions' enemy guns. Chainsaws, drills and flame weapons show fuel as a percentage. Empty, the screen turns red with a large X.
- A spent weapon crackles, arcs and smokes, and does it again each time you pull the trigger. An empty chainsaw or drill lets its starter handle hang from the cord. The burst rifle no longer has a magazine that suggested you could reload it.

## Liquids and the destructible world (Experimental)

- **Pools really drain.** Break a pool's wall or floor and its own water leaves through the hole: a sheet pours out with spray and foam, the level falls, and the next room fills. Several openings work in any order, and an emptied pool stays empty.
- **Water and lava make obsidian.** Where water or slime meets lava, a dark plug sets with a burst of steam and keeps the two apart. You can blast the plug open.
- **Teleporters survive.** Blasting the walls around one no longer makes it leak water or stop working.
- Crates and props no longer fall through the bottom of a crater, pieces of a broken door no longer hold you in the doorway, and craters beside a pool fill right up to the rock.
- **About one crate or barrel in eight holds dynamite** in the campaigns. **Dynamite Amount** scales it from none to four times as much.
- Shots push crates properly, and setting off one explosive box beside another now hurts you as it should.

## Playing in VR

- **Crouch with the stick.** Pull the turning stick straight down to crouch, and again to stand. It works standing or seated. Running fast, the same pull still slides. Change or disable it with **Crouch Button**.
- **Force grab with an open palm.** Facing your palm at an object now works as well as pointing at it. The reach and the aiming angle are more generous, and objects on shelves are easier to catch.
- **The desktop window stays smooth without focus.** Recordings and streams keep their frame rate when you click another window. If your graphics driver limits background windows, the game detects that, slows only the desktop window and names the setting to change.
- With OBS running, one tip per session suggests the Spectator Camera.
- The kick wins when you click the stick with an empty hand beside a holster. A lit flashlight is easier to grab than the lighter flying home past it.
- A blade stuck in an enemy comes back with your hand for a little longer, 1.25 seconds. Thrusts and axe blows stay in more often.

## Playing on a flat screen

- **Only the parry key parries.** Simply holding a weapon in the way of a blow no longer counts.
- The quick **shove** recovers fast and interrupts. The front **kick** hits harder and takes longer. Dragging something heavy slows you down (**Heavy Drag Slowdown**).
- You press wall buttons with an open palm and a straight thumb, and you can climb down Arcane Dimensions' wall ladders from the top.

## Fixes

- **An armed enemy's sword or axe could hurt you three times with one blow** when your own weapon was close to its path. This bug was in betas 10 and 11.
- The flashlight now starts switched off on every new level, so you no longer arrive already lit up. Loading a save keeps it as it was.
- Loading many large maps in one session no longer ends the game with `MAX_MOD_KNOWN`.
- An armed enemy saved while you were holding it stands again after loading. A tug at an enemy's weapon pulls the arm that holds it.
- Stacked crates fall when the one below breaks. Ramps no longer catch your feet.
- The console and menus no longer flicker or appear inside the visor's panels while you are dead.
- The player wears a new pullover vest and worn canvas trousers, and the body skins keep their full quality.
- The tutorial has new short steps for crouching, holsters, one-use weapons, the flashlight, the chainsaw, kicks and stomps.

## Speed

- **Relighting maps is about twice as fast again**, with the same result. The three maps we timed took between 40% and 60% of the previous time on our test PC. Setup's update installs the faster tool. If you downloaded the relighting tool from inside the game, it keeps working at its old speed.
- We compared beta 11 with a build from 19 December on one PC, in 14 test scenes. Typical time per frame fell from 12.5 to 11.3 ms in a mixed scene, 5.7 to 5.0 with 500 props, 6.6 to 6.0 with 32 ragdolls, 6.4 to 5.9 in heavy gore and 5.0 to 4.5 with dense particles. The first load of e1m1 went from 1.34 to 1.28 seconds. A heavily cratered scene did not change.
- One thing was worse in that comparison: in a 48-monster fight the single slowest frame took 19 to 48 ms, against 9 to 11 ms on beta 11. We have since changed the cause we found, but we have not repeated the full comparison.
- Those figures are older than the hub's rain, wind and pines, and they do not describe headset play or the Quest.

## Quest standalone

- **An interrupted first start can no longer stop the next one.** Damaged cache files are detected and made again, so taking the headset off during the first start should not leave the game unable to launch.
- The Quest gets the new hub with rain and wind, but not the wet ground, the swaying pines or the portal's picture. We have not measured the finished hub on a Quest. If it runs slowly there, switch Rain off.
- [A guide to installing by hand](https://github.com/vittorioromeo/quakevr/blob/next/docs/INSTALL.md) helps if Setup does not work for you.

## Windows Setup

- **Reinstalling keeps your saves.** Settings, saved games, downloaded maps and other personal files are four separate choices, all left alone unless you tick them.
- **Restore Backup** brings files back from a backup Setup made, and a new installation can **import** settings, saves and maps from another one on the same PC.

## Tools for mappers

- **Weather Studio** (`vr_weatherstudio`, flat screen) sets a map's rain, wet ground, wind and gusts live and saves them for that map.
- **Texture Tweaks** decides which textures are shootable lamps, how strong they are and how wet the ground gets. **Paint Lamps** marks the exact pixels that glow.

## Known limitations

- The destructible world, including its liquids, is experimental. Keep a save before exploring shortcuts, especially in Extreme. Progression protection cannot anticipate every custom map.
- Arcane Dimensions, Quoth and Dwell are experimental.
- An axe swung at a body lying on the floor sometimes does not register.
- Multiplayer is still in beta. Some routers need port forwarding or a virtual LAN. Custom maps outside Map Library packages must be installed separately.
- Quest testing has focused on the Quest 3. The first launch after an update can spend extra time preparing shaders.

# Beta 11 (2026-12-15)

- Swinging a blade across bare stone no longer sends grass clippings flying when grass grows in a nearby crack. Cutting checks for an actual blade of grass at the point of contact, and you can still trim the weeds in the cracks. This was the only gameplay change, and the network version stayed at 70.

# Beta 10 (2026-12-14)

**You can change the shape of a Quake level while you play.** Open the roof in the Destruction Yard’s lights room and daylight reaches the floor. Break through to a river and the tunnel fills with water. Monsters can follow you through the opening.

**Start with Update highlights on the main menu.** Choose **TRY IT OUT** to visit the Destruction Yard, practise against a melee opponent, or try the ropes and chains course. Each scene restores your settings when you leave. The **FULL PATCH NOTES** button opens the [cumulative changes since 1.1.0](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/PATCH_NOTES_1.2.md).

## Before you update

- **Update everyone together.** Beta 10 uses network version **70**. The host, dedicated server and all players need matching versions.
- **Destructible World starts on Normal.** This feature is experimental. For intact maps, select **Off** in Advanced Settings > World > Destructible World (Experimental), or choose a mode for one run in Run Setup > World > Destruction. Existing holes in a save still load.
- **Quest standalone** players on betas 3–9 can update in place. If you still have beta 1 or 2, back up your saves and uninstall the old app once before installing. See the beta 3 instructions in the [release history](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/RELEASE_NOTES_1.2.md).
- Mods that supply their own `progs.dat` remain unsupported. The built-in Arcane Dimensions (AD), Quoth and Dwell campaigns remain available.
- Please report problems through **Options > Create Bug Report**. Attach the ZIP and tell us the map, game mode and what you were doing.

# New in beta 10

## Destruction Yard and destructible maps

- **Try it in the yard.** The shelter has drills and launchers. Turn around at spawn for six single sticks and six bundles of dynamite. Look for four wall torches at the chapel and brick store. Try the cellar, the two bridges over the stream, the steel container, the bunker and the lights room. **START OVER** rebuilds the yard.
- **Normal protects progression.** Walls around key and secret doors, lifts, trains, buttons and episode gates have a reinforced core. You can chip the surface. **Extreme** removes that protection and lets locked and secret doors break too. Expect shortcuts and possible sequence breaks. Solid rock surrounds the outside of the level.
- **Material matters.** Blasts expose wood, stone, brick, dirt, concrete and metal inside the wall. Brick courses stay horizontal on sloping cuts. The size of a crater depends on the material and the explosion. Loose chunks fall, and unsupported pieces break away.
- **Two-handed drill.** Hold the running bit against a surface to grind a pit. Pull away early and the wear stays visible. When the wall gives way, you hear the material break and see a burst of dust and fragments. Keep going to bore a tunnel. Soil gives way faster than metal. Adjust Drilling Time, Drilling Wear and Drill Grinding Effects under Advanced Settings > Weapons > Weapon Effects.
- **Doors take cumulative damage.** A typical unlocked panel takes about two direct rockets. Size and splash damage matter. Removing the frame can bring the door down too. Grab the pieces in VR or drag them with **H** on a flat screen. Hands attach to the surface. Size and material affect weight, with a separate Door Debris Weight setting.
- **Flooding.** Connecting a crater to water, slime or lava fills it up to the source level, even if you dug the tunnel first. The surface reaches into deeper cuts and responds to shots with ripples and splashes. You can see water through a hole opened in the floor above it.
- **Light and sound.** Maps with authored sunlight or skylight, including the yard, can admit daylight through a broken roof. The original Quake maps lack those lighting settings. Destroy a light fixture to darken the room and the people in it. Steam Audio updates paths and reverb when a wall opens.
- **Things lose their support.** Wall torches fall, ledges and ladders disappear where you cut them away, and unsupported vegetation goes with them. A rope or chain with one anchor left swings from it and stays climbable. Lose both anchors and it drops.
- **Physics, navigation and saves.** Players, shots, props and ragdolls can pass through openings. Monsters can find new routes. Saves preserve damage and flooding. The host controls destruction and players joining late receive the changed level. The server also checks nearby vegetation fires for fuse contact outside the host’s view.
- Falling rubble and door pieces sound different according to their material.
- **World settings** let you adjust crater size and roughness, rubble, interior textures, door destruction and progression protection.

## Dynamite, lighter and fire

- **Single sticks and bundles** are throwable props. Both support two-handed grips by default. Find them in the yard or under **Toolgun > Explosives**. A force grab brings them to your palm upright. The default fuse lasts four seconds on a stick and six on a bundle. Bundles make larger holes.
- **Physical fuses** sag, swing and bend against your fingers and the world. Fire can catch a fuse in your hand or on a loose prop. Listen for the initial sizzle, then follow the glowing tip, sparks, smoke and hiss as the braid shortens. Water puts it out and preserves the remaining length. Shots and nearby explosions can set off an unlit prop too.
- **Pocket lighter.** In VR, grip it opposite the flashlight. Flick your wrist or press the holding hand’s trigger to flip the lid. With the other hand, press the trigger near the lid to flip it or grip the case to take it. On a flat screen, **L** draws or stows it, **3** swaps hands, and the holster menu and wheel recognise it.
- **Flatscreen dynamite.** With the lighter in one hand, tap the other hand’s attack button to light the fuse. Hold attack to wind up and release to throw. The lighter pauses at the fuse for half a second. You can also hold through ignition.
- **The lid strikes the flame.** The little torch casts light, relights torches and can ignite fuses, grass, hanging moss and cobwebs. It cannot heat blades, change nails, burn crates or hurt enemies. Close and reopen it to relight. On flatscreen, a fresh ignition attempt strikes it again.
- **Try a finger swipe or a gentle breath** through the headset microphone. The flame bends. A stronger breath close to your face, immersion or about a second of full coverage puts it out. Tilt it far enough and the flame shrinks before going out.
- **Magnetic chains** follow the flashlight and lighter. Both glow and buzz within reach, and the return range is twice the pickup range by default. Throw either and it can land and rest before retracting. A thrown lighter can stay lit until it returns, when the lid closes. Chain, Coil and None are available. Adjust placement in Holster Setup and case size, flame size, flick sensitivity, grip and fingers under Flashlight > Lighter.
- **Denser grass on PC.** Grass Shadows now defaults to All Lights on PC. If your frame rate drops near several lights, try Flashlight or Off under Display and Graphics. Grass shadows stay off by default on standalone Quest.
- **Vegetation reacts closer to contact.** Footprints follow your feet when you crouch. Hands and held objects rustle the grass. Only the spear tip cuts it. Clippings fall onto the ground below. Grass under a solid metal walkway stays untouched. Hands, moss and held props respond more smoothly when you reverse direction. Grass bends outwards in a passing blast wave. Ground explosions use hot streaks and a light dust cloud within the existing particle budget.
- Fire spreads through grass, hanging moss and webs with visible flames and sound. Saved games remember cut and burned vegetation. Sliding leaves a body-wide trail, including for other players.

## Living enemies, melee and ragdolls

- **Grab Limbs as Ragdolls** is on by default in VR. Take a living enemy by an arm, leg or torso. It steps and struggles for balance. A sharp pull or lift can take a light enemy off its feet. Use two hands for more control. Weight, injuries and pain affect how much it resists. Try it on a Rottweiler or a fiend as well as humanoids.
- A standing enemy can pull its arms back and **shove you away**. You slide back without taking damage or having your view turned. A prone enemy cannot shove you off. A grip slips if your hand gets too far away. Tune these behaviours in Advanced Settings > Combat > Holding Enemies.
- **Armed enemies fight from the floor and while held.** Grabbing a sleeping enemy wakes it. Held enemies look towards you, grunt and struggle. They can roll, twist and aim towards you, with occasional panic shots. The gun and hand resist sinking into the chest, hips and legs, and the enemy checks for a clear shot past its own body. Compact pistols received a separate clearance pass.
- Grabbing the gun in a fallen grunt’s hand takes the gun. Reaching for its body away from the gun takes the body. Loose guns require closer contact. An infected grunt drops its weapon when it turns into a dog.
- **Read the next swing.** Swords, axes and hammers have distinct windups and a brief pause. The weapon follows a straighter path, with steadier wrists while running and smoother guards. Difficulty changes the warning and recovery time while the strike keeps its speed.
- **Melee Practice** lets you choose an enemy and weapon or randomise them, then spawn one opponent at a time. The room has a rack of melee weapons.
- **Hard and Nightmare** can spawn elite armed humanoids by default. Elites reload faster. Map-spawned enemies use the selected difficulty for elite, alternate-ammo and bayonet rolls. **Promote Humanoids** in Run Setup can replace grunts with stronger classes while retaining their weapons.
- AD’s fishing ogre sits on its ledge, ceiling spiders stay attached, and monsters spend less time shuffling in swamps. The crossbow knight’s armour fits its limbs better.

## Weapons and sound

- **Basic shotgun.** The default cycle goes from 0.5 to 0.625 seconds. Six pellets at five damage each keep the nominal sustained rate at 48 damage per second. It kicks harder and has a stronger report. Enemies using basic shotguns also fire more slowly. The super shotgun and nailgun get fuller sounds.
- **Projectile speeds.** Weapon nails across campaigns and projectile-based shotgun pellets in AD and Quoth travel 35% faster by default. The Enforcer rifle, laser cannon, AD plasma rifles and crossbow get 20% faster projectiles. Map traps keep their authored speeds. The player’s AD plasma gun is unchanged.
- Lasers, the Defender shotgun and enemy plasma rifles throw sparks. Both lasers and the enemy AD rocket launcher, Defender and crossbow have stronger recoil. Rockets now need clearance through narrow openings in solid geometry.
- **Dwell’s Crystal Lance** has a new charge sound, stronger tremble and a matching full release. Cancelling early fades the sound. Flipping the pouch-fed Lance into its pole grip no longer ejects a magazine.
- A fuelled chainsaw or drill starts within three valid pulls. The drill and multi-grenade launcher have separate grip adjustments.
- Grabbing a seated magazine is more reliable across frame rates. Chained weapons return from water, slime and lava. A supporting hand cupped under the super shotgun no longer pries it open.
- Hot weapons leave bubbles underwater. Blade, parry, flashlight, magazine, footstep and gore sounds have been revised. Nail hit checks now wait for the closest pass before resolving a near miss.

## VR movement, hands and appearance

- **Automatic Mantling** is on by default for held weapons. Press a weapon down onto a chest-high ledge and keep pushing to get over it. The hand, forearm and weapon rest on top. An empty hand still needs a grip by default. Change Only With Weapons, Only in Water, Strictness and Climbing Momentum in Advanced Settings > Movement > Climbing.
- **Pool exits use your hands.** Grip the edge and pull, press down with a weapon or use a strong downward stroke. Let go partway through a climb and you keep the momentum of the pull. Gear Upright Under Water keeps equipment within reach while the avatar swims.
- **Teleport** shows a ghost of your landing pose and finds nearby ground with enough room. Aim at a step, a wall’s base, a ledge or a teleporter entrance. The preview respects blocked paths. Fixed weapons disappearing near back-to-back portals.
- **Body lean and sway** follow turns, acceleration and braking without moving the camera. You can choose how closely holsters and pouches follow the sway. Your feet plant more naturally on ramps, stairs and edges. Looking down no longer shortens the stride. Walking across shallow seams between terrain brushes is less likely to stop you.
- Elbows move more smoothly on ladders and ropes. The supporting hand blends back to a two-handed grip. Links stay evenly spaced after hard swings, and brushing a support is less likely to launch you away.
- **Palm grips and handoffs.** Grab a brick by its narrow end or a torch at an angle. Your other hand eases into place when you take hold, and your fingers adjust as you let go with either hand. Tiny items still allow a fingertip pinch.
- **Slashes Never Lodge** is on by default in Options > Gameplay to keep a sweeping cut from sticking like a stab.
- The hand opens around a spinning revolver while the index finger stays in place. Slow spins settle upright and a sideways cylinder flick is less likely to start one. Nail pistols and flare guns can spin too.
- **Player Effects Colour** dyes the shirt and trousers while retaining seams and wear. You see the colour in the mirror and on your fallen body. Team colours take precedence. The helmet fits around the head, and fabric joins the shoulders to the vest.
- Extreme shoulder calibration values no longer hide the arms and wrist gadget. Remote hands no longer move your menu pointer. **Options > HUD, Haptics and Sound > Player Marker Size** scales headset markers, names and distances.

## Flat-screen play and graphics

- **HDR output** defaults to Auto. On supported Windows HDR displays the game can output HDR through the Direct3D 12 bridge, including with DLSS Frame Generation. Set HDR Paper White and HDR Peak Brightness under Options > Display and Graphics.
- **Hip holsters ride the thighs** through crouching and running. Chest holsters and the pouch follow the body. The sight stays steadier through a crouch and the weapon curves around the shoulder near walls.
- Adjust sideways movement, roll and forward weapon bob in first and third person. The third-person camera handles walls and ladders more smoothly. The visor loses its glare streaks and sliding no longer plays footsteps.
- **Reload interruption.** A shot that cancels a procedural reload waits for the weapon to come back on target. Fixed a crash when changing maps during a reload. An idle drill backs away from the wall.
- Moving objects cast map-light shadows onto models. The flamethrower and poison sprayer tanks use the same models when worn, picked up or lying on the ground.
- **Window Frame Rate When Not Focused** lets you keep the full rate for streaming and recording. Reduced remains the default. This also applies to the desktop window during VR play.

## Multiplayer, bots and splitscreen

- **Shared starts.** If the spawn is occupied, the game looks for nearby walkable space. Teammates can pass through each other in narrow passages. Attacks still use their own hit checks.
- **Other players look and sound more like themselves.** You hear their selected jump and pain voices and see coloured force-grab beams, revolver spins, weapon smoke, thigh holsters, slides and held or thrown lighters. Player corpses show missing limbs and matching shadows.
- **Smoother remote movement.** Flat-screen movement prediction includes slides. Old arm poses can no longer replace newer ones. Late movement packets can still deliver sounds and effects. Remote sights account for moving geometry and other players.
- **Less repeated traffic.** Movement, equipment and ragdoll updates use less space. Tracers from a shared muzzle travel together. Busy updates reserve space for voice, persistent marks and other effects.
- **Combat.** Drill and chainsaw contact respects team damage rules. Melee hits register more consistently. Remote players see drill breakthroughs alongside the matching geometry changes.
- **Co-op bots** lose access to disarmed weapons, can move the other gun to the main hand and can fall back to empty hands. A second weapon animates independently and no longer stays on its firing frame.
- **Local multiplayer.** Each view has its own map-light shadows, fades and grass bending. Other players’ hands move grass and moss. Teleport previews, drill effects, queued shots and worn fuel tanks stay with the right player. Fixed a crash when changing maps in splitscreen.
- Fixed connection problems on PCs with virtual network adapters and a reverse DNS delay that could cause a Quest player to time out while joining.

## Quest standalone and performance

- **Quest 3 (90 Hz)** requests 90 Hz from the headset. The 72 Hz preset switches back. These are refresh-rate targets. Large fights and demanding maps can still drop below them.
- Setup prepares more data before the first hub visit. Texture uploads are faster. Quest uses 24 spatial sound voices, updates torch flicker and dynamic lightmaps at 36 Hz, and applies foveation to the single-pass depth buffer. The hub and AD have separate resolution limits.
- **Loading.** The game moves first-use work into the loading screen, builds light shafts, vegetation and texture levels on worker threads, and packs cached model data into fewer files.
- **Frame pacing.** Reduced stalls from permanent blood decals, ragdoll piles, teleporter views, blast sounds, crouching close to walls and the first cut through grass. More of the work for carving, flooding and relighting runs off the main thread.
- **Rendering and simulation.** The renderer combines compatible draws and repeats less setup for the second eye. Idle pickups, wall torches and buried bodies cost less server time. Grass uploads cover a smaller area during contact.

## Menus, tutorial and tools

- **Tutorial and hub.** Larger boards are easier to see on entry. Lesson 3 teaches jumping, mantling and climbing in that order. The settings room has binding panels and controller setup. Hub panels show controls for the current play mode. Keyboard and mouse prompts have keycaps and icons.
- **Run Setup** has a roomier Next Run panel and clearer mutator descriptions. The **B** button dismisses a filter keyboard first. Fixed colour popup placement, autosave selection, hidden menu focus and bindings disappearing on other pages.
- Ammo counters refresh when ammo is given. Voice notes warn about a silent microphone and try other inputs. A headset reminder tells you when Recording Mode hides a message.
- **Texture Tweaks** on flat screens lets you select a map texture under the crosshair or search thumbnails. Adjust brightness, contrast, saturation, relief, destruction material, grass and moss. Copy, paste or edit a family together. Undo preserves unrelated changes.
- **Rig Studio** separates sword, axe and hammer poses. Copy a pose, strike or selected body parts between humanoids, choose an off-hand grip and inspect unreachable poses in Problems. Texture Studio adds a Player Body page. Armour Studio supports AD’s Death Guard and Crossbow Knight.

## Windows installer

- **Reliefs starting** now reports the device, model, output folder, elapsed time and any fallback reason. The optional texture step runs in a separate process. If DirectML fails or stalls, Setup retries on the CPU.
- Each backend has 60 seconds to initialise and five minutes per texture. If the CPU attempt also fails, Setup keeps completed textures, warns and skips the rest. Cancelling skips the retry. This applies to normal installation, Make reliefs only and the command-line installer.

## Known limitations

- Destruction is experimental. Keep a save before exploring shortcuts, especially in Extreme. Progression protection cannot anticipate every custom map. A lighting seam can remain where a newly flooded cavity joins the river.
- Multiplayer is still in beta. Some routers require port forwarding or a virtual LAN. Custom maps outside Map Library packages must be installed separately. Up to four players can share a flat screen. When hosting in a PC headset, one additional player can use the desktop window for local co-op or deathmatch.
- Quest standalone testing has focused on Quest 3. The first launch after an update can spend extra time preparing shaders.
- AD, Quoth and Dwell are experimental. Enemy hand and weapon collision uses approximate shapes, so some overlap can still occur.

# Beta 9 (2026-12-05)

## Intel integrated graphics: the start-up crash fixed

- Quake VR starts again on **Intel integrated graphics** (Iris Plus and similar), which stopped at start-up with "shader storage buffer binding must be less than GL_MAX_SHADER_STORAGE_BUFFER_BINDINGS (16)". On a graphics chip with even fewer storage buffers, the two optional effects that need them (hot barrel glow and enemy recolours) turn themselves off instead of stopping the game. On these chips the first start (and the first after an update or a graphics driver change) can take a minute or two while the shaders compile; later starts reuse them and take a second or two.

## Menus

- **A new main menu**: sections (Resume Playing, First Steps, Single Player, Multiplayer, Settings & Custom Content) that fold open and shut and stay as you left them, every row in the big Quake letters; Single Player and Multiplayer open in place, and Quit is under Settings.
- **On a flat screen the menus always use the VR layout**: the classic flat menus are gone.
- **A filter panel on every list**, always in the same place, and it forgives typos and near misses. Select Campaign filters properly; Load Autosave and Play Custom Map have it too.
- **A searchable map picker** for Splitscreen and Multiplayer > Host a Game.
- **Colours**: each colour setting is one row with a swatch and its values ("H 40, S 0.25, L 0.45"); Enter, A or a click opens a **colour picker** (hue, saturation, lightness, the colour before and now, its RGB and hex).
- Options tidied: **Grass** is one Off / Low / Medium / High row, the new effects sit under **Ambient**, Visor Panel Size is greyed unless the visor HUD is on, Player Markers is one choice, and desktop-only rows moved to Advanced Settings. **Frame Rate Limit and V-Sync** are flat-screen settings only (in the headset the frame rate follows the headset's refresh rate).
- Texts that name a control show its button's icon; pausing the game also holds your body's animations.

## Splitscreen and multiplayer

- **The Splitscreen screen redesigned** in the settings pages' look: a Players list, a picture for each layout you can click, the map picker (a controller can type in its filter), and a joined controller's A confirms.
- **Player Effects colour**: saturation and lightness besides the hue, the same colour everywhere, and seen by the other seats and online players.
- Splitscreen fixes: plugging a controller in no longer freezes the game; deathmatch on the first start, controllers present at start-up and the grid's empty tile work.
- Other players' hands show on the gun in yours and on your holsters; the toolgun works for every seat and online player.
- **Network version 56: every player must update to beta 9.**

## Ambient life (new)

- **Grass** on grassy and mossy floors, in Quake's own blocky style: it sways in the wind, is crushed flat under bodies, bends round your hands and what they hold, rustles as you walk through it, and is lit and shadowed like the world. On by default on a PC, off on the Quest.
- **Hanging moss and roots** under ledges and arches, **cobwebs** in dark corners and door frames, **flies** round corpses and gibs, **embers** that flicker as they rise off lava, torches and burning bodies, and **drips** from damp ceilings. Each has its own Off / Low / Medium / High setting under Options > Display and Graphics > Ambient. **Steam** is off by default (it puffed out of closed metal floors).
- **Light shafts rebuilt**: one sun per map lights the air under every sky opening, soft beams that widen past the hole, with **dust motes** in the lit air and in your torch's beam. Off on the Quest.
- **Cut and burn**: blades cut grass (the clippings fall), moss, cobwebs and ropes; any weapon or shot tears a cobweb, but blunt weapons don't cut grass. **Fire burns grass, moss and cobwebs** (flamethrowers, dropped torches, flares, lava nails) and the burn stays. Cuts and burns are kept in saved games.
- Climbing ropes, chains and poles cast shadows; no more dark specks in your torch's light; flies hover over a body instead of in it.

## Weapons and hands

- **Revolver spin**: flick your wrist to twirl the revolver round your trigger finger; the hand opens while it spins, the nail pistol and the flare gun spin too, and upward flicks work as easily as downward ones.
- **Kick in VR** by clicking the right stick. Crouching physically or using the crouch toggle turns the kick into a low leg sweep. Jump to kick in midair or look down while standing to stomp.
- **No reload button in VR**: Simple reloads still happen at the holsters; Immersive reloads are as before.
- **Flat screen: a free hand presses wall buttons**: it points at a nearby button with an open palm and you walk into it; the hand glides along a row of buttons, sits on the button and goes straight back to a two-handed grip. Your hands reach over a ledge.
- Blades: a carried blade strikes as a blade in VR; a blade carried by your momentum (a fall, a rope swing) hits as a swing of that speed; the loose bayonet works as a makeshift dagger and sticks when thrown.
- Hot barrels are quenched in water; the flamethrower zooms on right-click on a flat screen.

## Climbing and movement

- **Chains and ropes no longer bunch up**: a chain's links are drawn where they really are, ropes keep their spacing, and a rope no longer snaps when it swings clear of a brace.
- Ropes and chains bend round the world's edges while you climb them, and everything physical pushes them by its shape.
- Jumping off a rope, ladders out of water, mantling after a wall jump; a two-handed weapon's helping hand eases onto the hold and back (**Climbing Needs A Free Hand**); the VR Tarzan swing keeps its momentum.
- **Wall jumps** puff dust and make a sound; jumping off an enemy makes it react, and off a crate pushes it.
- **Arm-swing sprint** counts any alternating swing.
- Lying on your back stays lying; a sit-up rises from the hips.

## Enemies

- **Hearing**: gunfire at e1m1's bridge no longer wakes most of the map; enemies in the same room or round a corner still come.
- **Deaths**: enemies hold the wound, stumble the way the last hit pushed them, flail as they fall, twitch, burn and choke; dying gunmen keep hold of their gun and fire last shots. Monsters sent flying tumble; staggered humanoids keep their balance; a hit knocks a ledge-hanging body's hands off.
- **Armed humanoids**: more natural arms, some carry other ammo (lava nails, multi rockets and grenades, plasma), and they no longer disarm themselves with their own shots. The enforcer wears a real backpack; the flamethrower, poison sprayer, rocket and grenade launchers and AD's plasma guns and Defender's shotgun are models of their own. Quake's grunt and enforcer look at you as they fire.
- Arcane Dimensions' knights throw AD's own heads; monsters are never left half through a see-through teleporter.

## VR, calibration and the hub

- **Floor Calibration**: touch the floor with a controller's tip; the calibration room's side boards are now menu panels.
- **The Next Run panel** on the dais before the hub's portal (on a flat screen too).
- **Spectator camera in third person** (Graphics > Recording > Spectator Camera > Third Person); its menu preview moved beside the bindings reminder, with quick buttons.

## Performance

- The shadow maps are drawn once a frame for each player instead of once per view (far less GPU time in VR); splitscreen poses each armed humanoid once for all seats; dynamic lights upload less.

## Retired settings and other fixes

- **Retired** (their defaults are now the only behaviour; an old config's value is ignored): **Eyes At Body Height** (always on), **VR Menu Layout on a Flat Screen** (always on), the Rig Studio's **Natural Arms** (always on), and five debug-only settings.
- **e1m4's armour rides its platform**; Save Default no longer stutters; the picture keeps moving after a Direct3D 12 failure (DLSS Frame Generation); a 1.1 config no longer prints "Unknown command" lines, and an Arcane Dimensions save from 1.1 wakes its waiting monsters.
- Beta 3's known issues below still apply.

# Beta 8 (2026-12-02)

## Flat-screen play

- **Wall jumps**: jump again in the air next to a wall to push off it, up to three times before you land (they cost stamina; also in the headset).
- **Stomp**: kick while looking almost straight down to stamp on an enemy on the floor: the knee comes up, holds, and the foot drives down, with a sound for what it lands on.
- **Kicks**: the camera tilts the front kick and the jump kick a little, so you can kick down at a grunt on the floor; a kick that lands on an enemy's gun knocks it away; **Quad Damage** makes kicks hit and push harder. Kicks and shoves throw enemies less far, and less of your run goes into the throw. A second shove or kick on a staggering enemy carries it on and usually topples it.
- **Leg sweep**: a swoosh even when it misses (and less stamina used), the camera follows the sweep, and it knocks down the training dummy.
- **Mantling**: a new animation with your forearms on the ledge and the body leaning in, the held weapons staying in your hands, now also seen **in first person** (on by default).
- **Rope, pole and chain climbing redone**: hand over hand again, the hands gripping by the side with relaxed wrists, the arms in front of you on monkey bars, and no more hands left off the rope after a mantle.
- **Crawling** lying down is slower and narrower and slides instead of stepping; a weapon held in one hand joins the crawl.
- The camera sits at your body's eye height (your legs are full length again); the flashlight beam barely bobs while running; a held wall torch's flame keeps up with you; the underwater view now matches VR's and no longer warps the menu and HUD.
- **Third-person camera**: it follows your ragdoll when you die, has angle offsets for other camera styles, and **F10** toggles it (instead of quitting).
- **Debug > Show Front Kick Spot** shows where the front kick will land.

## Graphics (flat screen, NVIDIA RTX)

- **NVIDIA DLSS** (Options > Scaling > Upscaling: DLSS, with DLAA to Ultra Performance modes), now in the download; **Sharpening** works on top of it.
- **DLSS Frame Generation** (2x, 3x, 4x) and **NVIDIA Reflex** (On, On + Boost). DLSS also works in every splitscreen tile.

## Splitscreen and mixed seats

- **Much faster**: two flat seats went from about 54 to about 275 frames a second on our test PC.
- Each player's own underwater view; kicks, stomps, leg sweeps and wall jumps are seen by the other players (in online multiplayer too); **icons for each player's controls** (headset, keyboard and mouse, gamepad) beside the floating names.
- **VR + desk seat**: the headset's controllers no longer move the flat-screen player, tools act for the player who used them, the VR player's iron sights keep his own colour, and a player joining on a map with a single start appears beside it instead of telefragging the host.
- Other players' hands stay smooth at any frame rate.

## VR

- **Equipment Anchor: Headset** (Holster Calibration): holsters and pouches stay where they are relative to your head, whatever your body does.
- **Pouch Grab Button**: take ammo from the pouches with the trigger, the grip, or either.
- Lying-down crawling moves your legs as on a flat screen (your arms stay yours).

## Enemies

- **Downed gunmen fire every gun** (shotguns, super nailgun, thunderbolt, launchers), sooner, reload lying down, roll and swivel on the floor to aim at you, and aim the gun itself instead of the forearm.
- **Gun Collides With Owner** (on): a knocked-down enemy's gun no longer passes through its own body.
- The expansions' **explosive boxes** (Dimension of the Past and of the Machine) are loose props: push, carry, throw or blow them up.
- Monsters no longer get crushed by a lift: it waits while one stands under it. The flashlight-dazzle pose only plays while the enemy stands upright.

## Quest standalone

- The room's reverb costs half as much (about 1 ms a frame less in big open maps).

## Start-up, Linux and multiplayer

- **Faster start**: DLSS starts in the background and the hub's first frame comes sooner.
- **Linux**: the Flatpak and the tarball build again.
- The Windows build moved to CMake + Ninja (no Visual Studio solution needed to build it).
- **Network version 55: every player must update to beta 8.**
- Beta 3's known issues below still apply.

# Beta 7 (2026-12-01)

## Quest standalone

- **Big fights are much faster**: an Arcane Dimensions map with every monster awake runs at about twice its beta 6 frame rate (the server only updates what moves or thinks, cheaper decals, models drawn from shared buffers, a cap on catch-up server ticks).
- Close-up melee and gore bursts no longer stutter (a sound start no longer waits for the whole mix).
- New options: **SpaceWarp** (off by default), Quest Foveation High (Top) with a vertical shift; the expansions play their own soundtracks.
- A Quest client is no longer dropped from a multiplayer game with "overflow".

## Splitscreen (flat screen)

- **Multiplayer > Splitscreen**: up to four players on one PC (keyboard and mouse plus game controllers), co-op or deathmatch, each player with his own view, hands, weapons, holsters, menu and controller bindings. Pads join mid-game with A or Start.

## Flat-screen play

- **Kicks**: a front kick (middle mouse button), a jump kick in the air and a leg sweep while crouched; kicks and shoves push props and stop at walls.
- **Procedural reloads** (R): your hands load the shotguns, nailguns, launchers, the revolver and the magazine guns from the ammo pouch; dual-wielded guns reload one after the other.
- **Empty hands** jab in turn and guard with crossed arms; H grabs ragdolls again, and your hands sit on what they hold.
- **The TAB holster menu** (with the back pouch and a grenade in each hand), a gamepad default layout with a stick cursor in the menus, and the Controller Bindings screen.
- A torch held at a nail weapon's muzzle makes **lava nails**; the nail pistol has its own lava nail switch.
- A **static crosshair** option (Options), and the crosshair hides under a panel's cursor; toolgun held offsets.

## VR

- **World-space menu panels** in vrtutorial and vrstart: their settings are now panels on the walls you point at.
- **Lying down**: prone on your belly, a side or your back; the body rolls with you and the ammo pouch follows. A deep crouch no longer lies you down.
- **Arm-swing sprint** (opt-in): swing your arms like running to run faster.
- The menu laser leaves your index fingertip; the console sits inside the menu's area; the end-of-level stats appear in front of you.
- Mantling onto crates and ledges is easier when standing flush; hands stay steady on fast-swinging ropes and chains.
- A gun stuck in an enemy by its bayonet no longer leaves a ghost gun in your hand; a bayonet gun stabs in and sticks wherever you hold it (it fires only from its grip).

## Weapons

- **Bayonets on 9 more guns**, attachments on holstered weapons; armed enemies spawn with bayonets and thrust with them.
- Every weapon keeps its identity (no weapon turns into another); a shell sliding into a gun lines up with it; magazines carry your motion.

## Enemies and AI

- **Armoured beasts**: rottweilers, ogres, scrags and fiends wear armour whose pieces break off one by one.
- **Elites** (gold rim glow, gold-trimmed plates): faster, tougher, sharper; the **All Elites** mutator.
- Armed humanoids **shield their eyes from your flashlight**, and keep firing one-handed guns from the floor.
- Enemies **hear your shots** in their room and **join an ally they see fighting**; they step off lifts at the bottom; their bullets come from their muzzles.
- The start map's **crucified zombies** fall off their walls when shot or hit.

## Toolgun

- **Permanent** entities saved with the map; **ladders** (wood, metal); **ropes and poles between two points**; a 5x3 panel; Arcane Dimensions' fires in any game; a Crucified Zombie.

## Menus and tutorial

- **One Options menu** (VR settings and Ironwail's options merged; rows of the other mode hidden), a filter box on every settings page, one floating keyboard for every text field, a new drop-down console with buttons.
- The tutorial always plays on Easy with the basic run setup, and its rooms were polished.

## Mods, multiplayer and known issues

- **The game code is now built into the engine**: Quake VR no longer has a QuakeC interpreter, so a mod with its own progs.dat stops with a message. Arcane Dimensions, Quoth and Dwell still work.
- **Network version 52: every player must update to beta 7.** A server from beta 7 on says which version to install when versions differ; a joining player's map file (and its permanent entities) is checked against the server's.
- Linux: a plain tarball beside the Flatpak. The installer never installs an older QuakeVR.zip lying beside it.
- Beta 3's known issues below still apply.

# Beta 6 (2026-11-27)

## Quest standalone

- **Crash fixes**: turning Foveation off, an old settings file carried over from an earlier beta, and a crash while the game starts its VR view no longer stop the game. Old settings with PC values are repaired at start.
- **The first hub load after installing or updating takes about 17 s** (it was well over a minute): the hub's collision now ships ready-made, and Setup builds it for Quake's and the mission packs' maps at install time.
- **Graphics presets keep the Quest within its limits**, and a setting that makes it too slow is put back. The flashlight now lights unlit walls on the Quest too.
- Closing the app no longer leaves it stuck on the loading screen at the next launch.
- The app is now called **Quake VR: UNLEASHED** on the headset.

## Loading

- A **loading panel** shows each slow step of a load with a progress bar (flat and VR) instead of a frozen screen.
- The game ships its own cache of the starting maps' collision and lighting, so the first visit to the hub is much quicker on PC too.

## Flat-screen play

- **Parry**: the guard works with a flipped grip (and has its own reverse-grip guard); the other hand rests near the blade.
- **Flip Grip** poses and attacks for daggers, swords and the spear; daggers and axes can be held one-handed (options).
- **Throwing** (B, hold): a follow-through before the release, cancel with the hand's attack button, and the crosshair shows where the throw (or a quick grenade) will land. Reverse-grip throws fly point first.
- **Crosshair**: every melee weapon shows where its blow lands, in both grips; melee blows widen it.
- **Grab, hold and push** (H): props, ragdolls and gibs with all free hands; big props are dragged or pushed by their surface and let go when too steep or too heavy.
- **V with both hands empty** is a two-fisted overhead blow (option, on).
- New default keys: ammo N, throw B, crouch C and Left Ctrl; every flat action can have two keys.
- Stuck blades: your hand stays on the weapon's arm, the other free hand joins stuck spears, and the ammo key ejects the loaded magazine.
- Climbing and swimming: rung ladders climb, elbows bend outwards on ropes and poles, crouch swims down underwater, and prone is blocked underwater.

## VR

- **Spear and Crystal Lance**: your other hand closes round the shaft and stays fixed on it (option, on), also while the blade is stuck.
- Reverse-grip throws settle point first.
- **The belt flashlight grabs like a holster** (grip press in its zone; position and grab zone in Holster Setup).
- The tutorial's hands close round thin rungs, and its hazards and rope pit are easier to read.

## Weapons

- **Bayonet** for the shotgun and super shotgun (the first weapon attachment): snap it on and it stays on; it stabs and sticks, and the gun still fires and reloads while stuck. A thrown gun sticks by its bayonet.
- The Crystal Lance fires while embedded.
- A thrown axe in a head that comes off drops instead of floating.

## Physics and monsters

- Box3D physics updated: ledge climbs finish on the top and fast grabs hold.
- Monsters keep raised lift shafts clear instead of being bounced by the lift.
- Monster fire hits your drawn body in single player.

## Arcane Dimensions, Quoth and Dwell

- Armed AD and Quoth humanoids hold their guns properly; AD crossbow knights are no longer replaced; Dwell no longer hides AD's monsters.

## Setup

- The Quest copy never loses a file (staged copies with a fallback), and collision for the installed maps is built at install time.

## Multiplayer and known issues

- **Network version 48: every player must update to beta 6** to play together (the bayonet needs it).
- Beta 3's known issues below still apply.

# Beta 5 (2026-11-25)

## Left-handed players: Swap Face Buttons

- New option **Swap Face Buttons** (Options > Locomotion and Controls, and Advanced Settings > Body and Display, right after Swap Stick Functions). On, each controller's face buttons and stick click do what the other controller's did: X does what A did (jump, by default), Y what B did, and the two stick clicks trade places. With the sticks swapped for the left hand, jump and the other buttons now sit on the hand that isn't moving you. Your own key bindings follow the swap; triggers and grips are unchanged.
- **Handedness: Left-handed now turns it on** (Right-handed turns it off). If you already set up the game left-handed, Handedness shows Custom: pick Left-handed again, or turn Swap Face Buttons on yourself.
- A button that works on its own hand still works on the hand you press it with: the reload buttons reload the gun in that hand.

## Flat-screen play

- **Blades stick into enemies again** (axes, swords, the dagger, the spear and the Crystal Lance). Your hand stays on the stuck weapon: press fire to pull it out (press again if it holds), or H to let go of it.
- **V stabs** with stabbing blades (swords, the dagger) as it already did with the Lance: a straight thrust at what the crosshair is on. Fire still swings them; axes and clubs are unchanged. (Advanced Settings > Debug > Tunables > Blade Thrust turns it off.)
- Zoom aim (right mouse button) with a gun that has no iron sights now brings the gun towards the middle of the screen, with a subtle visor look (Advanced Settings > Movement > Locomotion: Zoom Aim Gun To Centre, Zoom Aim Visor Look).
- The Crystal Lance's (and the spear's) other hand stays on the pole while you walk, strafe, turn, thrust or stand at a wall, and the arm jumps less while sliding down a pole.

## Weapons

- **A new spear**: a plain spear with a steel head and no ammo. Its point stabs and sticks, its shaft hits like a staff (and can sweep legs), and it flies point first when thrown and sticks in enemies. For now it is only in the firing range (swords row), the toolgun's Weapons list, and for mappers as `weapon_spear`: the campaigns don't place it yet. Armed grunts can carry one (toolgun) and fight with it two-handed.
- **FLIP GRIP on the weapon wheel** (VR and flat): turns a blade's grip round (point down / point up). On the flat screen, B now flips the grip of a weapon with no other ammo to switch to (the dagger, the Lance); weapons with other ammo cycle it as before.
- Iron sights: the front post now has its own colour, different from the rear notches, so it's easier to line up (Advanced Settings > HUD and Menus > Colours > Front Sight Hue Shift; 0 = one colour as before).
- Fixed: Arcane Dimensions' Plasma Gun drew a lightning gun beam on top of its plasma bolts.

## Monsters

- **Show Melee Arcs** (Advanced Settings > Combat > Enemy Melee) now also shows armed humanoids' weapon swings, not only the arc on the floor.
- Fixed: an unarmed grunt could wait forever by a dropped weapon lying slightly in the floor.

## Multiplayer and known issues

- Beta 3, beta 4 and beta 5 players can play together (network version 46, unchanged); the spear needs beta 5.
- Beta 3's known issues below still apply.

# Beta 4 (2026-11-24)

## Intel integrated graphics: the start-up error fixed

- On some Intel integrated graphics (reported on an **Intel HD Graphics 630**) the game stopped at start-up with "Error linking world depth ... Out of resource". The few shaders behind it are now built in a way these drivers accept, on Intel graphics and in safe mode (`-glsafe`); NVIDIA and AMD cards are unchanged.
- If the game still fails to start on your PC, its crash report now lists your graphics card's limits: please send it to us (the Start menu's Create Bug Report shortcut zips it with your logs).

## Flat-screen play

- Sliding down a rope or pole (crouch): your hands now stay steady on it instead of jittering.
- The Crystal Lance's ammo counter shows just your cells (it read "36/" as if the Lance had a magazine), and its default spear pose is retuned.
- Holding 1 or 2 opens the weapon wheel sooner (after about a sixth of a second); a quicker tap still cycles weapons.

## Monsters

- A monster shoved hard into a wall now slumps down it instead of staying stuck to the wall for a second or two.

## Multiplayer and known issues

- Beta 3 and beta 4 players can play together (network version 46, unchanged).
- Beta 3's known issues below still apply.

# Beta 3 (2026-11-24)

## Before you update on the Quest: uninstall once (back up your saves first)

- Beta 3's Quest app is signed with Quake VR's own release key. A Quest cannot update an app signed with a different key, so **if you installed beta 1 or beta 2 on your Quest, uninstall the old app once** before installing beta 3. Uninstalling deletes the app's folder on the headset, **your saves and settings there too**. Setup does not back them up for you (if you skip the uninstall, it stops and says the Quest has a differently signed build), so copy them yourself first:
  1. Connect the Quest to your PC with its USB cable and put the headset on: if it asks to allow access to its files, allow it.
  2. On the PC, open the Quest in File Explorer (This PC > your Quest > Internal shared storage) and go to `Android\data\com.vittorioromeo.quakevr\files`.
  3. Copy your saves (`*.sav`) and settings (`ironwail.cfg`) from the `quakevr` folder to your PC, and the saves in the folder of any mod you played there.
  4. In the headset: Library > Unknown Sources > Quake VR: UNLEASHED > Uninstall.
  5. Run Setup again with Meta Quest ticked: it installs beta 3 and copies the game to the headset again.
  6. Copy your files back into the same folders.
- From beta 3 on, updates install over the old app again, keeping your saves.

## Multiplayer: beta 2 players can't join beta 3

- **Network version 46**: everyone in a game needs beta 3 (a beta 2 player gets a "different version" message).
- **Your own holster places** are sent to the other players, so they see your holsters where you put them; bots wear the default ones. Holsters now show on bots and other players.
- A player joining a server now plays the **server's campaign** (Quake, an expansion or a mod), switching to it if they have it, with a clear message if they don't.
- Shots now meet players' bodies **as they are drawn** (head, arms, held weapon) instead of a plain box; Show Hit Zones shows them.

## Weapon wheel

- **Hold B or Y** to open a wheel around that hand: empty hand, your holsters, drop and unload. Time slows while it is open; point at a slot and let go to take it, or let go off the wheel to cancel. In VR the wheel is **off by default**: turn it on in Options > Weapons > Immersion > Weapon Wheel. It stays where you opened it as you walk and turn, and a quick press (under about a fifth of a second) still does the button's own job.
- On the flat screen: hold 1 or 2 for the same wheel (the mouse picks, Esc cancels); a tap still cycles as before.
- Holding the button for the wheel no longer ejects your magazine (a tap still does), and weapons put away through the wheel keep their rounds. Opening the wheel makes no menu sound.

## Flat-screen play

- **Throwing** (J by default): tap for a toss, hold to wind up. Blades stick, the throw leaves your hand towards the crosshair, and the tutorial's throwing lessons can be passed.
- **Melee**: guard + fire bashes; the Crystal Lance thrusts like a spear (V); long blades and the Lance are held properly.
- **Swimming**: your hands make the strokes, with water sounds and bubbles.
- The tutorial's messages use flat-screen wording and show **your own keys**.
- Ropes and poles: W and S climb when you look up or down and swing when you look level; crouch slides down or lets go; jumping off a pole pushes you away from it.
- Smaller fixes: the gun no longer jitters at a wall when you look down; the hub's lecterns stand in one row, in Select Campaign's order; your hands sit on a ladder's rungs.
- **The Crystal Lance is no longer lost after a thrust**: a flat-screen stab never leaves a weapon stuck in the enemy (it used to leave you with an empty lightning gun). New Spear Hand Forward / Up / Out settings place the holding hand alone, and the default spear, throw and thrust positions are retuned.
- Crouching on a rope slides you all the way down to the floor instead of letting go early; throws made while running carry your speed; parrying with the other hand faces the right way.

## Climbing

- Poles stop players and objects (crates rest on them); two climbers can share a pole; chains stop shots, nails and blows (with sparks) and still swing.
- Hands: under the rope on a monkey traverse, thumbs wrapped round ropes and thin poles, elbows out; your holsters stay on your hips while you climb.
- A level pole keeps the grip you took it with (it no longer follows your aim); legs swing more smoothly; the thumb on thick poles is back to the normal grip; letting go behaves the same in VR, on the flat screen and in multiplayer.

## Weapons

- **Dwell's Crystal Lance** is now a charged shot: hold to charge (sparks, light, a hum, a shake and a buzz in your hand), and let go when it is full to fire. Its beam hits like the lightning gun (it gibs, knocks objects and bodies about) with sparks and smoke, and pushes crates harder; no empty click; only its tip sticks in what it stabs; thrown, it flies point first; held the other way round it fires from the crystal along the shaft.
- **Dwell's Crystal Lance and Rotary Shotgun stay yours**: once you have one, every way of getting that weapon back (weapon keys and the wheel, picking it up again, holsters, throws, saves and level changes, multiplayer) gives the Lance or the Rotary, never a plain lightning gun or super shotgun.
- The super nailgun's barrels spin up quickly and coast down, with a motor whirr; its muzzle flash comes only from the barrel that fires, and never from an empty gun (the flash and the band baked into the old model are gone). The dark specks in the super shotgun's and nailgun's barrels are gone.
- Thrown blades' kills push the body less; Quake VR's own weapon models' caps no longer look white; Dwell's unused Rifle is gone (an old save holding it gets a shotgun instead).
- Armed grunts on big maps (Arcane Dimensions' largest) no longer stand with stuck arms and floating guns.
- Other players' and bots' left holsters are no longer drawn turned round.

## Quest (standalone)

- **Faster in fights**: **Quest Foveation** (Options > Graphics; High by default on the Quest 3) draws the edges of the view in less detail; each eye is drawn in one pass; the image is allowed to get smaller only during big fights; your own body and gore draw more cheaply; the Standalone preset turns retro (pixelated) lighting off, the most expensive way to draw the world there. Armed grunts' weapon poses are worked out by the engine now: less CPU in big fights.
- Changing Quest Foveation during a game no longer crashes.
- Taking the headset off pauses a single player game (Advanced > Headset > Headset Taken Off).
- **Fixed: a crash entering the hub** with the headset on (reported on a Quest 3S; beta 2 crashed the same way on the Quest 3). A start closed while the game prepares its shaders no longer turns safe mode on at the next start.
- **Mods and the rerelease's add-ons on the Quest**: Setup now makes every mod folder it copies readable by the game, each time it runs (a folder left unreadable by an older copy kept expansions and mods such as Arcane Dimensions and Quoth from starting), and it copies the rerelease's language data, so **Dimension of the Past** and **Dimension of the Machine** start on the Quest.
- Beta 3 is tested on the Quest 3; the Quest 3S and the Quest 2 are not tested by us yet.

## Other

- The Steam Frame's controllers are supported (thanks to Kasper Olesen).
- **Launch options renamed**: `-vr-hide-mirror` is now `-hidemirror`, `-vr-unattended` is `-unattended`, and `-vrmock` is `+vr_backend mock`. The old names still work until 1.3 and print a note.
- **Quoth needs Arcane Dimensions** installed: without it, Select Campaign marks Quoth "needs AD" and says why instead of stopping with an error when it starts.
- The tutorial always starts as a single player Quake game (also right after a multiplayer game); its spikes can be batted away; some surfaces that showed black are textured again.
- Centre messages are 20% smaller (HUD > Screens > Messages > Centre Message Size).

## Known issues (beta 3)

- **The Quest version has known limits**: close-up fights with many gibs and very large battles can dip below 72 frames a second; tested on the Quest 3 only (the Quest 3S is untested by us).
- Quest: the first start after installing or updating spends about 30 seconds on the loading panel while the game prepares its shaders (later starts take a few seconds).
- **Splitscreen is not included yet.**
- The rest of beta 1's known issues below still apply (multiplayer is a beta; single player only features; Dwell and Quoth experimental; no code signing).

# Beta 2 (2026-11-23)

(The second beta's notes, unchanged. Where they say Setup's Quest install keeps your saves: it does again from beta 3 on, after the one-time uninstall above. Where they say the Quest 3S should behave the same: it is untested.)

**Quake VR: UNLEASHED 1.2.0 beta 2**: the second preview of the next update, and the first with **Quake VR on the Meta Quest itself**, no PC needed to play. This is a **beta**: expect rough edges. Beta 2 also brings ropes, poles and monkey ropes to climb, three new tutorial lessons, Dwell's Crystal Lance and Rotary Shotgun finished, fixes for Quoth's kellbase, number keys for hands and holsters on the flat screen, and many fixes. What came in beta 1 (multiplayer, Dwell, Quoth and much more) is below.

## Quake VR on the Quest (standalone, experimental)

- **Play on the headset itself**, untethered. Made and tested on the Quest 3 (the Quest 3S should behave the same; the Quest 2 is not tested yet). This is the first public build: treat it as **experimental**.
- **Install it with Setup on your PC**: on Setup's first page, under **Install on**, tick **Meta Quest (standalone)** (with or without This PC). Setup installs the app and copies your Quake files, the expansions you own, the HD textures, the music and the mods it installed (Dwell, Quoth, Arcane Dimensions) to the headset. Running it again copies only what changed; it never deletes anything on the headset, so your saves and settings there stay.
- **Before you install**, turn on USB debugging (Setup shows these steps too, with a **Check again** button):
  1. In the Meta Horizon app on your phone: Devices > your Quest > Headset settings > **Developer mode**, on (the first time, Meta asks you to register as a developer, free). Restart the headset.
  2. Connect the Quest to your PC with a USB cable that carries data (the one that came with it does).
  3. Put the headset on: it asks "Allow USB debugging?". Tick "Always allow from this computer" and press **Allow**.
  4. Press Check again in Setup. Setup fetches Google's adb tool itself if your PC has none.
- **Start it** from the headset's Library > **Unknown Sources**.
- **Standalone graphics preset**: the Quest starts with it, made for a steady 72 frames a second (a smaller image with dynamic resolution, no MSAA, shadows or bloom, Quake's own dynamic lights, fewer particles, marks and gibs). On a PC it is the lightest preset with Quake VR's look (Options > Graphics Presets). Thinner Blood Nearer (off by default) thins out blood right in front of your eyes.
- **Music on the Quest**: the Ogg soundtracks of the store versions now play there too.
- Known limits: big close-up fights with lots of gibs can dip below 72 frames a second; the Quest cannot relight maps itself (Setup copies the maps your PC relit).

## Climbing: ropes, chains, poles and monkey ropes

- **Ropes and chains** hang in maps and swing, and you can climb them in VR: grip with either hand and go hand over hand; your weight swings the rope, your legs wrap round it, and jumping off mid-swing keeps the speed. Pump the swing with the stick. On the flat screen, walk or jump into one to grab it, look up or down and hold forward to climb.
- **Poles** (wood or metal) climb the same way, and **ropes strung between two points** become a **monkey traverse** when they are near level: hang under it and go hand over hand (flat screen: the move keys).
- Spawn them with the toolgun (Spawn > Props > Ropes); try them all in the new test map `vrropes`. Everyone in multiplayer sees the same rope and the climber on it.

## Tutorial

- **Three new lessons** before the arena: **12 Blades** (cut, stab and pull out, reverse grip, throw an axe), **13 Bash and Bat** (shove or disarm an armed grunt on a bridge, bat a spike back, catch a grenade and throw it back) and **14 Ropes** (swing across a pit; and putting on armour). The arena is now lesson 15, and the game is saved at its door: dying there brings you back to the door with what you had.
- Tips on disarming enemies and on bullet time.

## Dwell, Quoth and Arcane Dimensions

- **Dwell's Crystal Lance** is a two-handed lance: hold the pole like a spear, slide your hands along it, swing or thrust its crystal head, fire the beam from the tip. A cord runs from its butt to a cell in your pouch. Its beam now lasts as long as you fire (it used to stop at once), with violet sparks and glow.
- **Dwell's Rotary Shotgun** is worn as a gauntlet, as the super nailgun is, with a remade model (four round barrels, a shell port on the side to fill with a handful of shells).
- **Quoth's kellbase**: its energy field is visible now (pale blue sparks), monsters no longer keep walking into it and hurting themselves, and its ladders climb like ours (VR and flat screen).
- **Arcane Dimensions' and Quoth's soldiers fight as armed humanoids** (rocket, grenade and plasma soldiers, defenders, eliminators, pyros, fumigators, crossbow knights), dressed in the colour of their weapon, and the backpacks they drop match.
- Shotgun shells flying as projectiles (AD's and Quoth's rules) fly 30% faster; a heavy revolver headshot pops heads there too.

## Flat-screen play

- **Number keys for hands and holsters** (with holsters on): 1 and 2 cycle each hand through its holsters, 3 swaps hands, 4 and 5 holster, 6 and 7 drop. 9 dims the gear lights.
- The flat-screen keys moved into Options > Controls, in a "Quake VR (flat screen)" group, rebound like any other key; a key used twice is marked with "!".
- Mods' ladders climb as the tutorial's ladder; a blade stuck in an enemy keeps its hand on it; noclip flies where you look.

## Other changes and fixes

- **No more slipping through grates, bars, pillar rows or beside lifts**: invisible blockers close the gaps Quake's own box never fit (Movement > Player Hitbox > Close Gaps Quake's Box Never Fit).
- **Centre messages in the headset** (keys needed, secrets, map texts) use the flat visor's message look, smaller than before; the wrist hologram is back.
- **Being disarmed is predictable** (still off by default): two jolts on one hand within three seconds, and the first one warns you.
- **Haste speeds every gun**; the nail pistol, heavy revolver and flare gun fire full auto while it lasts. The heavy revolver's cylinder stays shut in a melee swing but a wrist flick still opens it.
- **Your body draws lighter** (62% fewer triangles, about a quarter less GPU time), looking the same.
- Multiplayer: other players bleed as you do; bots fire the revolver and no longer show floating hands; corpses keep their armour; deathmatch drops vanish after 20 seconds; ragdolls and tipped props no longer jump or spin at joining players. **Network version 44**: everyone needs beta 2.
- Fixed: a crash when a map loaded in VR while a centre message was up; grunts frozen at low doorways (e1m1's); a shove making an earlier-hurt enemy bleed from every limb.

## Known issues (beta 2)

- **The Quest version has known limits**: close-up fights with many gibs can dip below 72 frames a second; tested on the Quest 3 only.
- **Splitscreen is not included yet.**
- The rest of beta 1's known issues below still apply (multiplayer is a beta; single player only features; Dwell and Quoth experimental; no code signing).

# Beta 1 (2026-11-22)

(The first beta's notes, unchanged. Where they say the standalone Quest version is not included: beta 2 includes it.)

**Quake VR: UNLEASHED 1.2.0 beta 1**: a preview of the next update. This is a **beta**: expect rough edges. Multiplayer is back, rebuilt for VR: coop and deathmatch for up to 16 players with your real hands, weapons and bodies, room codes instead of port forwarding, proximity voice chat and bots that fight with their hands. Dwell and Quoth join the campaigns, and there is a long list of comfort, movement and performance improvements. Please report bugs: Options > Create Bug Report makes a zip you can attach.

**The full patch notes** (every change since 1.1.0, by area): [archive/PATCH_NOTES_1.1.1.md](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/archive/PATCH_NOTES_1.1.1.md) (they become the 1.2 notes at the final release).

## Pre-release: please test

This is a **pre-release** for testers, not the final 1.2.0: the installer and the game's update notice keep offering 1.1.0 until 1.2 is out. Please try multiplayer first (host a game with a friend by room code, or add a co-op bot), then Dwell and Quoth, and the new comfort options. Found a bug? **Options > Create Bug Report** makes a zip of your logs, crash reports and settings: attach it to a GitHub issue with a line on what happened.

## Highlights

- **Multiplayer beta**: coop and deathmatch for up to 16 players, from Multiplayer > Host Game. Everything you do alone works together: grabbing, throwing, melee and parries, climbing, holsters, reloads, the force grab.
- **Join by room code**: the host reads out a 6-letter code, the others type it at Join Game. No port forwarding behind most home routers.
- **Proximity voice chat**: push-to-talk or voice activation, heard from the talker's head, with noise suppression and per-player mute and volume.
- **Bots with hands**: deathmatch bots and co-op bots (Options > Play > Add Co-op Bot) that dual wield, swing, parry and follow you to the next level.
- **Dwell (experimental)**: Dwell's two episodes play by their own rules, with its own monsters and bosses and its weapons made for VR. The installer offers it for free.
- **Quoth (experimental)**: Quoth 2.2's maps and custom Quoth maps play under Arcane Dimensions' rules. The installer offers it when Arcane Dimensions is chosen.
- **Comfort**: sliding on by default, sprint by clicking the stick, double-tap for the other speed, and choose when you pull up onto a ledge.
- **Faster relighting and lighter crowds**: map relighting about twice as fast, and crowded maps with many armed grunts run much lighter.

## Multiplayer and bots

- Coop and deathmatch for up to 16 players; everyone needs this version. The guide: [MULTIPLAYER.md](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/MULTIPLAYER.md).
- Room codes (Join Game > Join by room code, or `connect @CODE`); behind a strict router you are told so, and the host forwards UDP port 26000.
- Host Game says whether your port can be reached from the internet.
- You see each other as you are: heads, hands, fingers, held weapons and bodies sized by each player's calibration.
- Other players' guns, torches, power-ups, worn gear, shots, casings, wounds and slides look and sound as your own.
- Ragdolls, staggering and climbing monsters, and dead players' bodies fall the same way for everyone; a dead player's body is his own.
- Your movement is predicted and hits are judged where you saw the others (lag compensation).
- The scoreboard on your wrist gadget, with who is talking and, in coop, the level's kills and secrets.
- Server Browser with favourites, recent servers and LAN games; Map Library maps you lack are installed on joining.
- Friends can join a coop game in progress; a player who drops and comes back gets his slot and his things back.
- A vanished server is reported after 3 seconds and you are back at the Server Browser after 30.
- Dedicated servers (`-dedicated`), with `server.cfg` and players' pings in the console.
- Bots toned down at the lower skills: slower to aim and notice you, with swings you can see coming and parry.
- Bots draw every gun they carry, are a player's size, and you grab a bot's weapon where you see it.
- Debug > Show Disarm Volumes and Show Hit Zones work on bots and other players.

## Quoth and Dwell

- **Dwell**: Select Campaign > Dwell, and Copper maps from the Map Library (such as Underdark Overbright).
- Dwell's Kamikaze, Brute, Construct and both bosses fight in its maps, and from the toolgun in any map.
- Dwell's Rotary Shotgun and Crystal Lance are VR weapons made from Dwell's own models, with ammo screens like ours.
- The Crystal Lance is two-handed: slide your other hand along its pole to aim, swing its crystal head as a blade.
- The Rotary Shotgun is worn as a gauntlet; load it by holding shells from the pouch at its shell port.
- Haste, Berserk and the Wetsuit show their time left on the wrist and tint the screen in Dwell's colours.
- Armed grunts that pick up Dwell's weapons fire them as Dwell does.
- **Quoth**: Select Campaign > Quoth; needs Arcane Dimensions. The installer downloads Quoth 2.2 from Quaddicted.
- **Surface relief for Dwell and Quoth**: the installer can give their bricks, panels and rock the depth AD's textures have, made on your PC from your own copies (a few minutes on a graphics card). Already have them installed? Setup's **Make reliefs only** does just that.

## Arcane Dimensions

- Quoth's maps run on Arcane Dimensions' rules, monsters and weapons.
- In multiplayer, the wrist's Arcane Dimensions page follows the server's game, not your last local map.
- The holster menu names AD's Widowmaker, Shadow Axe and Plasma Gun.

## Weapons and armed monsters

- Crowded maps run lighter: armed grunts you can't see and that haven't noticed you cost far less; Dwell's biggest map about half.
- Melee in a crowd of armed enemies is cheaper; what a blow strikes is unchanged.
- The alarm spreads further: a monster you hurt or kill unseen cries out, and those nearby come to look (Combat > Stealth AI > Cries Heard).
- The heavy revolver's cylinder stays shut during a melee swing; a deliberate flick still opens it.
- A gun-and-axe grunt no longer swings an axe it has just put away.

## VR body and comfort

- **Sliding on by default**: while running, pull the turning stick down. Your view eases down to a slide and your legs point the way you slide.
- **Sprint by clicking the stick** (Options > Locomotion and Controls > Speed Button: Toggle).
- **Double-tap for the other speed**: push the stick twice to run (or walk) until you let go (off by default).
- A stick click that bounces no longer counts twice.
- **Climbing: Mantle When**: pull up at once (as before), when you let go, on a jump, or either.
- Riding a lift no longer sinks your view or the monsters into it.
- Ammo Pouch Forward, Right and Up sliders in Holster Calibration.
- With the body hidden (Body Type Only Hands), the pouches sit on your belt again, within reach.
- **Eye-tracked foveation by default** with an eye-tracking headset (a Quest Pro through Virtual Desktop, Varjo...).

## Flat-screen play

- A flat-screen player aiming down the sights looks the part to others: head behind the sight, cheek on the stock.
- Ladders: only the back key lowers you onto a ladder from its top.
- The third-person camera and its fade behave with the fly camera and weapons lying around.
- `-window` makes a normal, resizable window; `-windowpos <x> <y>` places it.
- No attract-mode demos: flat goes straight to the main menu.

## Quest

- The standalone Quest version is not part of this pre-release: its renderer is still in progress, and it is tested in separate builds.
- Quest headsets through Link, Air Link, Steam Link or Virtual Desktop work as before; a Quest Pro's eye tracking now drives foveated rendering.

## Menus and other

- **Discord status**: with the Discord app running, your profile shows the campaign, map and mode (Menu Settings > Discord Status to turn it off).
- Multiplayer menu: Join and Host go straight to their page (the old IPX / TCP/IP choice is gone).
- Relighting (Graphics > Relighting and the installer) is about twice as fast with the same look.
- Safe mode turns on only after a real failed start, not after closing the game while it compiles its shaders.

## Fixes

- Bloom no longer spreads black or coloured blocks from one extremely bright pixel.
- A damaged network message or demo ends that game with the reason instead of closing Quake VR.
- Dwell: the Crystal Lance's first shot no longer ends the game; its map pickups no longer vanish; the start map's runes open the episodes; the Kamikaze chases before it bursts; the Sculptor no longer traps you inside it.
- Dwell's music no longer plays in Quake's maps; Dwell's maps play their own tracks.
- A dead player's holstered dagger no longer drops as a knight's sword.
- Starting a coop-only campaign in deathmatch no longer stops the game.
- Telefrags strike only the living, not corpses and gibs.
- Linux: SteamVR's logs are reachable from the Flatpak, and a failed VR start says why more clearly.

## Known issues / pre-release

- **Splitscreen is not included yet.**
- **Quest standalone**: renderer work in progress, not in this build.
- **Multiplayer is a beta**: little real internet play yet; no relay for routers that room codes can't get through (forward UDP 26000 or use a virtual LAN); custom maps that aren't Map Library packages aren't sent to joining players.
- Single player only: time scale and bullet time, saving at will, Quake VR's crates, Dimension of the Past and Dimension of the Machine.
- Dwell and Quoth are experimental: expect rough edges in some maps.
- The installer and the game are not code-signed, so Windows SmartScreen may warn you (More info > Run anyway).

## Notes

- Your settings carry over from 1.1: settings left at an old default move to the new one, values you changed stay yours.
- Every change since 1.1.0: [archive/PATCH_NOTES_1.1.1.md](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/archive/PATCH_NOTES_1.1.1.md).
