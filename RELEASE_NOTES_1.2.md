<!-- DRAFT 1.2.0 | Updated through the beta 10 draft, 2026-12-14. Confirm the final protocol and release build before publishing. -->

**Quake VR: UNLEASHED 1.2.0** brings back online co-op and deathmatch, adds local splitscreen for up to four players, and runs standalone on Meta Quest. You can tear open Quake’s levels, drag a struggling enemy off balance, and play Dwell and Quoth alongside Arcane Dimensions. For the changes in each preview, see the [beta release notes](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/RELEASE_NOTES_1.2.md). Report bugs through Options > Create Bug Report and attach the ZIP.

**The full patch notes** (every change since 1.1.0, by area): [PATCH_NOTES_1.2.md](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/PATCH_NOTES_1.2.md).

## Before you update

- **Multiplayer requires matching versions.** Update the host and all clients together. The beta 10 draft uses network version 69.
- **Mods that bring their own progs.dat don't run** (the game code is built into the engine now). Arcane Dimensions, Quoth and Dwell are unaffected.
- **On the Quest**, players coming from beta 1 or beta 2 must uninstall the old app once, and back up their saves first. Later betas update normally.
- Your settings carry over: configs from 1.0.x, 1.1 and the 1.2 betas are migrated on first start. Settings you left at an old default move to the new one, and values you changed stay yours.

## Highlights

- **Destructible maps** start on Normal with protection around progression routes. Open the yard’s lights room roof to bring daylight inside, break into a river to flood a tunnel, or drag away a broken door. Try the drill, dynamite and pocket lighter in the Destruction Yard. Choose Off or Extreme under Advanced Settings > World.
- **Living enemies fight for balance.** Grab a limb in VR, lift or drag the enemy and watch for a shove. A downed enemy can roll and aim. Sword, axe and hammer attacks have distinct warnings. The main menu’s Update highlights panel offers playable destruction, melee and ropes scenes.
- **Movement and equipment.** A teleport preview shows where you will stand. Press a held weapon against a ledge to mantle. Body sway, steadier steps, holsters that follow the body and smoother handoffs make equipment easier to reach.
- **Flat-screen HDR** works with DLSS Frame Generation. Windows Setup can retry texture relief generation on CPU after a graphics driver failure.

- **Splitscreen: up to four players on one PC** (flat screen). Plug in controllers, open Multiplayer > Splitscreen, press A on each pad: every player gets a tile with his own hands, gun, menu, bindings and HUD, in co-op or deathmatch. Two flat seats run about five times faster than in beta 7. A headset player can share a PC with a desk seat.
- **Multiplayer, rebuilt for VR**: co-op and deathmatch for up to 16 players, 6-letter room codes (no port forwarding on most routers), proximity voice chat, a server browser, bots with hands, and everything you do alone working together (throwing, grabbing, disarming, ropes, the toolgun).
- **Quake VR on the Meta Quest itself (standalone)**: install it from Setup on your PC; it starts with a Standalone graphics preset aimed at a steady 72 frames a second, with foveation, music and mods.
- **Armoured beasts**: rottweilers, ogres, scrags and fiends wear plates (breastplates, helmets, pauldrons, shin plates, a scrag's tail segments) that break piece by piece, in multiplayer too.
- **Elites**: faster, sharper, tougher, gold-marked enemies, from the toolgun, the Survival Arena, the All Elites mutator, or a rule on Hard and Nightmare.
- **Dazzle and fire from the floor**: shine your flashlight in an armed humanoid's face and it throws a forearm across its eyes and shoots worse. Knocked flat, armed enemies can roll and swivel to aim past their own bodies.
- **Reloads you perform**: flat-screen procedural reloads for every gun family (the free hand takes the shell or magazine from the pouch and seats it), dual-wield reloads; in the headset the magazine or round you load decides the ammo, with a lava nail magazine for the nail pistol.
- **Bayonets and attachments**: a socket bayonet, or your own dagger, sits on the shotguns, nailguns and launchers; the gun stabs, sticks, fires and reloads while stuck, and thrown guns stick by it.
- **Climbing**: ropes, chains, poles and monkey bars, hand over hand, with a rope that bends round edges; a spear; ledge grabs that take the fall; wall jumps; a new mantle animation.
- **Flat-screen play, finished**: weapon wheel and a TAB holster menu, grenades in each hand, jabs and a guard with empty hands, throwing and grabbing with a crosshair that shows where things land, a visor boot-up, a Controller Bindings screen and a real gamepad layout.
- **Dwell and Quoth (experimental)**: Dwell's two episodes and Quoth 2.2's maps play, with Dwell's weapons made for VR (the two-handed Crystal Lance, the gauntlet Rotary Shotgun); the installer offers both.
- **Faster loading** with cached model data, parallel texture preparation and prebuilt collision for the starting maps. The renderer does less work on crowds and the second eye.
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

- AD’s death guard and crossbow knight have individual poses and grips. Elites can spawn by default on Hard and Nightmare.
- The enforcer wears its fuel tank on its own pack; the pyro's flamethrower and the fumigator's poison sprayer are new models.
- Monsters hear through closed doors less (a shut door muffles noises) and no longer get crushed by a lift (it waits while one stands under it).
- Enemies near a lift, ledge or teleporter find their way as in 1.1, with fewer crashes in the expansions.

## Weapons, melee and reloading

- Bayonets and attachments, procedural reloads and dual-wield reloads as above; pouch reloading, magazines that slide home, a Reload Studio for tuning.
- Kicks and shoves throw enemies less far; a kick on an enemy's gun knocks it away; Quad Damage makes kicks hit and push harder.
- A blade dropped from a still hand no longer turns point down and sticks; a gun the other hand holds stuck is not knocked loose by this hand.
- Use melee weapons on ropes and ladders. The basic shotgun fires more slowly with the same nominal sustained damage. Nails travel faster, and the Crystal Lance has new charge and release sounds.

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
- Run Setup lets you promote humanoids to stronger classes and choose the destruction mode for one run.

## Tutorial, menus and calibration

- The tutorial always plays on Easy with the basic run setup, its rooms were polished, and the Moving panels teach the arm-swing sprint.
- Pose and Rig Studio let creators compare poses, copy strikes and inspect hand placement. Texture Tweaks edits surface appearance, destruction material and vegetation.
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

- Two-player splitscreen, relighting, Quest room reverb and the first hub load take less work. DLSS starts in the background.
- Intel integrated graphics no longer stop at start-up (also the "shader storage buffer binding" crash on Iris Plus and similar, fixed in beta 9).

## Fixes

- Crashes: holding one enemy with both hands, quickload, The Matriarch of Decay and The Sacrifice, Shub-Niggurath's teleporter after a save.
- e1m4's armour rides its platform; Save Default no longer stutters; a 1.1 config and Arcane Dimensions save load cleanly.
- Enemies stay active ragdolls after loading a save; sounds no longer cut each other off.
- Rope, pole and chain hands no longer left off after a mantle; the flashlight beam barely bobs while running; a held wall torch's flame keeps up with you; the underwater view no longer warps the menu and HUD.
- Many smaller fixes; see the patch notes.

## Known issues

- **Multiplayer is a beta**: little real internet play yet; no relay for routers that room codes can't get through (forward UDP 26000 or use a virtual LAN); custom maps that aren't Map Library packages aren't sent to joiners.
- **The Quest version has known limits**: big close-up fights with many gibs and the largest maps can dip below 72 frames a second; tested on the Quest 3 only; the first start after installing or updating spends about 30 s on the loading panel.
- **Dwell, Quoth and Arcane Dimensions** are experimental: expect bugs and balance changes.
- Four-way splitscreen requires a flat screen. One desktop player can also join a headset player on the same PC.
- **Destructible World remains experimental.** Extreme can open unintended routes. Some hand and weapon overlap remains possible on struggling enemies.
- The installer and the game are not code-signed, so Windows SmartScreen may warn you (More info > Run anyway).

## Notes

- [Full patch notes since 1.1.0](https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/PATCH_NOTES_1.2.md)
