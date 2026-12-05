<!-- DRAFT: written 2026-12-03 for editing. Built from PATCH_NOTES_1.2.md, the beta 1-9 notes (docs/vr-port/RELEASE_NOTES_1.2.md; brought up to beta 9 on 2026-12-05), the commits since beta 8 and BACKLOG.md. [CHECK] marks what I could not confirm as shipped, default-on or player-visible. Delete this comment (and the [CHECK] tags) before publishing. -->

**Quake VR: UNLEASHED 1.2.0**: the update that makes Quake VR a shared game and puts it on the headset itself. **Multiplayer is back**, rebuilt for VR; **splitscreen** brings up to four players to one PC; Quake VR runs **standalone on a Meta Quest** (experimental); the flat-screen game is finished; beasts wear armour, elites hunt harder, and armed humanoids keep shooting from the floor. Dwell and Quoth join Arcane Dimensions as playable campaigns. Everything from the nine 1.2 betas is in, plus a lot since beta 9. Please report bugs: Options > Create Bug Report makes a zip you can attach.

**The full patch notes** (every change since 1.1.0, by area): [PATCH_NOTES_1.2.md](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/PATCH_NOTES_1.2.md).

## Before you update

- **Multiplayer: everyone must be on 1.2.0** (network version 56 or newer [CHECK: final number]). A server says which version to install when versions differ.
- **Mods that bring their own progs.dat don't run** (the game code is built into the engine now). Arcane Dimensions, Quoth and Dwell are unaffected.
- **On the Quest**, players coming from beta 1 or beta 2 must uninstall the old app once, and back up their saves first. Later betas update normally.
- Your settings carry over: configs from 1.0.x, 1.1 and the 1.2 betas are migrated on first start. Settings you left at an old default move to the new one, and values you changed stay yours.

## Highlights

- **Splitscreen: up to four players on one PC** (flat screen). Plug in controllers, open Multiplayer > Splitscreen, press A on each pad: every player gets a tile with his own hands, gun, menu, bindings and HUD, in co-op or deathmatch. Two flat seats run about five times faster than in beta 7. A headset player can share a PC with a desk seat.
- **Multiplayer, rebuilt for VR**: co-op and deathmatch for up to 16 players, 6-letter room codes (no port forwarding on most routers), proximity voice chat, a server browser, bots with hands, and everything you do alone working together (throwing, grabbing, disarming, ropes, the toolgun).
- **Quake VR on the Meta Quest itself (standalone, experimental)**: install it from Setup on your PC; it starts with a Standalone graphics preset aimed at a steady 72 frames a second, with foveation, music and mods.
- **Armoured beasts**: rottweilers, ogres, scrags and fiends wear plates (breastplates, helmets, pauldrons, shin plates, a scrag's tail segments) that break piece by piece, in multiplayer too.
- **Elites**: faster, sharper, tougher, gold-marked enemies, from the toolgun, the Survival Arena, the All Elites mutator, or a rule on Hard and Nightmare.
- **Dazzle and fire from the floor**: shine your flashlight in an armed humanoid's face and it throws a forearm across its eyes and shoots worse. Knocked flat, downed gunmen fire every gun, roll and swivel to aim, and reload lying down.
- **Reloads you perform**: flat-screen procedural reloads for every gun family (the free hand takes the shell or magazine from the pouch and seats it), dual-wield reloads; in the headset the magazine or round you load decides the ammo, with a lava nail magazine for the nail pistol.
- **Bayonets and attachments**: a socket bayonet, or your own dagger, sits on the shotguns, nailguns and launchers; the gun stabs, sticks, fires and reloads while stuck, and thrown guns stick by it.
- **Climbing**: ropes, chains, poles and monkey bars, hand over hand, with a rope that bends round edges; a spear; ledge grabs that take the fall; wall jumps; a new mantle animation.
- **Flat-screen play, finished**: weapon wheel and a TAB holster menu, grenades in each hand, jabs and a guard with empty hands, throwing and grabbing with a crosshair that shows where things land, a visor boot-up, a Controller Bindings screen and a real gamepad layout.
- **Dwell and Quoth (experimental)**: Dwell's two episodes and Quoth 2.2's maps play, with Dwell's weapons made for VR (the two-handed Crystal Lance, the gauntlet Rotary Shotgun); the installer offers both.
- **Faster everywhere**: relighting about twice as fast, much quicker loading (the hub's first load about 6 s on a PC, 17 s on a Quest), a body that draws 62% cheaper, lighter crowds, and a shipped cache of the start maps' collision. Saving a default no longer hitches.
- **NVIDIA DLSS, Frame Generation and Reflex** for RTX cards on the flat screen (also in every splitscreen tile).
- **Ambient life**: grass, hanging moss, cobwebs, flies, embers and rebuilt light shafts with dust motes; blades cut them and fire burns them.
- **New menus**: a main menu in folding sections, the VR layout on every flat screen, a filter on every list, a searchable map picker and a colour picker.

## VR

- **Floor Calibration**: touch the floor with a held controller as the first step of VR Calibration; per-profile, with a grid to confirm and 0.5 cm steps.
- **Equipment Anchor: Headset** (Holster Calibration): holsters and pouches stay put relative to your head, whatever your body does. **Pouch Grab Button**: take ammo with the trigger, the grip, or either.
- Swapping faces buttons for left-handed players (Swap Face Buttons).
- **Kick in VR**: click the right stick for a front kick, a jump kick or a stomp. **No reload button in VR**: Simple reloads happen at the holsters.
- **Revolver spin**: flick your wrist to twirl the revolver (the nail pistol and flare gun too) round your trigger finger.
- **Arm-swing sprint** with a Sprint Leniency setting; holding a prop or melee weapon no longer pauses it, only real gunfire does (Firing Stops the Sprint, off by default).
- Lying down: crawling moves your legs as on a flat screen; lying on your back with your head raised stays lying; your hips' gear stays at your hips.
- A weapon you stab in from a free grip comes out carried exactly as it went in; a force-grab catch takes a handled thing (bayonet, torch) by its handle.
- A two-handed weapon's helping hand eases off the grip onto a rope or ladder and back (Climbing Needs A Free Hand).
- Pad rumble in splitscreen and VR now follows each seat's own sounds (the hurt player's pain no longer leaks to the others).

## Flat screen

- Wall jumps (up to three in the air, they cost stamina), a **stomp** on enemies on the floor, aimable kicks and a leg sweep that knocks down the training dummy, a **mantle animation** with your forearms on the ledge (also in first person), crawling that slides instead of stepping.
- Rope, pole and chain climbing redone; a rope jump takes your view's way up, and rope to rope turns.
- The ammo/flip key (N) works with a weapon in the left hand too; with dual weapons it acts on the right hand.
- A third-person camera that follows your ragdoll when you die (F10 toggles it); the underwater view matches the headset's.
- A stomp's sideways weapon poses are mirrored for a left-hand weapon.
- A free hand presses wall buttons: it points with an open palm and you walk into the button.
- The menus always use the VR layout (the classic flat menus and Eyes At Body Height are retired).

## Armed humanoids and enemies

- Beasts' armour, elites and dazzle as above; AD's death guard and crossbow knight now have their own poses, grips and arm limits [CHECK: crossbow knight's neutral stand and arm reach were still being tuned].
- The enforcer wears its fuel tank on its own pack; the pyro's flamethrower and the fumigator's poison sprayer are new models.
- Monsters hear through closed doors less (a shut door muffles noises) and no longer get crushed by a lift (it waits while one stands under it).
- Enemies near a lift, ledge or teleporter find their way as in 1.1, with fewer crashes in the expansions.

## Weapons, melee and reloading

- Bayonets and attachments, procedural reloads and dual-wield reloads as above; pouch reloading, magazines that slide home, a Reload Studio for tuning.
- Kicks and shoves throw enemies less far; a kick on an enemy's gun knocks it away; Quad Damage makes kicks hit and push harder.
- A blade dropped from a still hand no longer turns point down and sticks; a gun the other hand holds stuck is not knocked loose by this hand.
- Weapons can be used in more places: holding a gun in either hand, melee on a rope or ladder, and any weapon [CHECK: the "any weapon in any hand" work, wpnany] on the toolgun's and props' paths.

## Locomotion and climbing

- Ropes, chains and poles climbed hand over hand; the climber's rope bends round the world's edge and the bob stops there; a rope bridge scenario on e1m1; a rope's swing back is cancelled by the jump push.
- Ledge grabs that take the fall; wall jumps let the mantle follow; the camera sits at your body's eye height.
- Chains and ropes no longer bunch up; climbing ropes, chains and poles cast shadows.

## Splitscreen and multiplayer

- Each player's own underwater view, own bindings and HUD; kicks, stomps, sweeps and wall jumps are seen by the others; icons for each player's controls beside the floating names.
- A player joining on a map with a single start appears beside it instead of telefragging the host.
- A remote player's toolgun actions work (picking, scaling, ladders and ropes made with the creator's settings).
- Other players' hands stay smooth at any frame rate.
- The Splitscreen screen redesigned with a searchable map picker; the Player Effects colour has saturation and lightness too, synced to every seat and online player.
- The Next Run panel in the hub (a slab beside the teleporter) starts a new run without the menu [CHECK: name and where it shows].

## Tutorial, menus and calibration

- The tutorial always plays on Easy with the basic run setup, its rooms were polished, and the Moving panels teach the arm-swing sprint.
- The Pose Studio is now available in VR (Subject, Aim, Strike, Helpers, Compare, Problems and bone pages, Snapshots) [CHECK: confirm it is meant to be player-facing, not a creator tool].
- A Pose Line-up in the Debug menu shows one humanoid per weapon category.
- Advanced Options is now **Advanced Settings**; niche rows moved there.
- A hub board lists the settings with wall buttons; the calibration boards match the menu.
- A new main menu in folding sections, in the big Quake letters; a filter panel on every list; one row per colour with an HSL colour picker.

## Modding and tools

- Toolgun: ghosts of ropes, chains and poles drawn as they will be made; every toolgun action syncs through one path and works for remote players.
- The Reload Studio, Texture Studio (edits AD's armed death guard and crossbow knight), Rig Studio and Pose Studio are for creators.
- Dwell, Quoth and Arcane Dimensions play natively; AD's weapons are VR models.
- The game code now lives in the engine; the Windows build uses CMake + Ninja, and Linux has the Flatpak and a plain tarball.

## Performance

- Two-player splitscreen about 54 to about 275 frames a second on our test PC; Quest first load 17 s; relighting about twice as fast; room reverb on the Quest costs about 1 ms less in big open maps; DLSS starts in the background so the hub's first frame comes sooner.
- Intel integrated graphics no longer stop at start-up (also the "shader storage buffer binding" crash on Iris Plus and similar, fixed in beta 9 [PENDING ssbo16]).

## Fixes

- Crashes: holding one enemy with both hands, quickload, The Matriarch of Decay and The Sacrifice, Shub-Niggurath's teleporter after a save.
- e1m4's armour rides its platform; Save Default no longer stutters; a 1.1 config and Arcane Dimensions save load cleanly.
- Enemies stay active ragdolls after loading a save; sounds no longer cut each other off.
- Rope, pole and chain hands no longer left off after a mantle; the flashlight beam barely bobs while running; a held wall torch's flame keeps up with you; the underwater view no longer warps the menu and HUD.
- Many smaller fixes; see the patch notes.

## Known issues

- **Multiplayer is a beta**: little real internet play yet; no relay for routers that room codes can't get through (forward UDP 26000 or use a virtual LAN); custom maps that aren't Map Library packages aren't sent to joiners.
- **The Quest version is experimental**: big close-up fights with many gibs and the largest maps can dip below 72 frames a second; tested on the Quest 3 only; the first start after installing or updating spends about 30 s on the loading panel.
- **Dwell, Quoth and Arcane Dimensions** are experimental: expect bugs and balance changes.
- **Splitscreen is flat screen only.**
- **AD knights**: their elbows limit how close a pistol or two-handed weapon comes to the chest [CHECK].
- A few automated checks still fail intermittently (the Lance pulled out of an ogre once in ten runs; a lift ride for a knight); no known player impact [CHECK: drop this line before publishing].
- The installer and the game are not code-signed, so Windows SmartScreen may warn you (More info > Run anyway).

## Notes

- Every change and fix since 1.1.0: [PATCH_NOTES_1.2.md](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/PATCH_NOTES_1.2.md). Developer notes: `docs/vr-port/ROUND26.md` in the repository.
