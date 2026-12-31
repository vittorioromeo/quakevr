**Quake VR: UNLEASHED 1.2.0** brings back online co-op and deathmatch, adds local splitscreen for up to four players, and runs standalone on Meta Quest. You can tear open Quake’s levels, drag a struggling enemy off balance, and play Dwell and Quoth alongside Arcane Dimensions. Report bugs through **Advanced Settings > Headset > Create Bug Report** and attach the ZIP.

**Updated for [1.2.0-beta18](https://github.com/vittorioromeo/quakevr/releases/tag/v1.2.0-beta18), 31 December 2026.**
Read the [full changes since 1.1.0](docs/vr-port/PATCH_NOTES_1.2.md) or the [beta history](docs/vr-port/RELEASE_NOTES_1.2.md).

## New in beta 18

- **The Spillway** has 32 PCVR practice stops. Enter `vr_scenario spillway` to try the course. [Tour guide](docs/vr-port/PCVR_SHOWCASE_1.2.md).
- **Options > Co-op Settings** lets hosts share keys, restock supplies and keep gear on death. Enhanced is the default for online and splitscreen campaigns.
- Grab a hovering scrag by its tail. In VR you can hold a different enemy in each hand. On a flat screen **H** uses both free hands on one enemy or catches an incoming grenade.
- Armed Ogres now appear by default. Their launchers come with two grenades when taken. Elites have glowing eyes, flames and adjustable embers.
- Lightning ignites vegetation. Shots cut branches and moss. Water flows across seams in blasted tunnels. Rocket craters take less work to open.
- Switch audio devices in play. Music fades on interruptions. The visor crosshair stays sharp during Frame Generation.

## Before you update

- **Windows and Linux require Vulkan 1.3.** Update your graphics driver. VR still uses OpenXR.
- **Multiplayer requires matching versions.** Update the host and all clients together. Beta 18 uses network version **87**. Earlier betas cannot join.
- **Mods that bring their own progs.dat don't run** (the game code is built into the engine now). Arcane Dimensions, Quoth and Dwell are unaffected.
- **On the Quest**, players coming from beta 1 or beta 2 must uninstall the old app once, and back up their saves first. Later betas update normally.
- Your settings carry over: configs from 1.0.1, 1.1 and the 1.2 betas are migrated on first start. Settings you left at an old default move to the new one, and values you changed stay yours.
- **Sound Volume** moves from 0.7 to 1.0 if you kept the old default. Check it before playing. **Destructible World** now calls its highest setting Unrestricted.
- **Choose VR or flat screen** at launch or use the dedicated shortcuts. Windows can retry a failed OpenXR startup without add-on layers. The fallback screen explains the failure and offers Try VR Again.

## Highlights

- **Destructible maps** start on Normal with protection around progression routes. Open the yard’s lights room roof to bring daylight inside, break into a river to flood a tunnel, or drag away a broken door. Try the drill, dynamite and pocket lighter in the Destruction Yard. Choose Off or Unrestricted under Advanced Settings > World.
- **Living enemies fight for balance.** Grab a limb in VR, lift or drag the enemy and watch for a shove. A downed enemy can roll and aim. Sword, axe and hammer attacks have distinct warnings. The main menu’s Update highlights panel offers playable destruction, melee and ropes scenes.
- **Movement and equipment.** A teleport preview shows where you will stand. Press a held weapon against a ledge to mantle. Body sway, steadier steps, holsters that follow the body and smoother handoffs make equipment easier to reach.
- **Flat-screen HDR** works with DLSS Frame Generation. Windows Setup can retry texture relief generation on CPU after a graphics driver failure.

- **Splitscreen for up to four players on one PC** (flat screen). Open Multiplayer > Splitscreen and press A on each pad. Every player gets a view, hands, weapons, menu, bindings and HUD. **Multiplayer > VR and flatscreen** lets one desk player join one headset player, with a choice of shared or separate audio.
- **Online co-op and deathmatch** for up to 16 players, six-letter room codes, proximity voice chat, a server browser and bots with hands. Load a friend's shotgun, pass them a torch or follow them through a hole they just blasted in the wall.
- **Armed Ogres** wield a chainsaw and grenade launcher. Switch them off in Advanced Settings > Combat > Armed Humanoid Replacements for classic campaign ogres. They resist disarms, shoves and sweeps. Survival Arena arms its own ogres. The flat-screen Loadout Rules editor previews weapon odds by skill.
- **Quake VR on the Meta Quest itself (standalone)**: install it from Setup on your PC; it starts with a Standalone graphics preset aimed at a steady 72 frames a second, with foveation, music and mods.
- **Armoured beasts**: rottweilers, ogres, scrags and fiends wear plates (breastplates, helmets, pauldrons, shin plates, a scrag's tail segments) that break piece by piece, in multiplayer too.
- **Elites**: faster, sharper, tougher, gold-marked enemies, from the toolgun, the Survival Arena, the All Elites mutator, or a rule on Hard and Nightmare.
- **Dazzle and fire from the floor**: shine your flashlight in an armed humanoid's face and it throws a forearm across its eyes and shoots worse. Knocked flat, armed enemies can roll and swivel to aim past their own bodies.
- **Reloads you perform**: flat-screen procedural reloads for every gun family (the free hand takes the shell or magazine from the pouch and seats it), dual-wield reloads; in the headset the magazine or round you load decides the ammo, with a lava nail magazine for the nail pistol.
- **Bayonets and attachments**: a socket bayonet, or your own dagger, sits on the shotguns, nailguns and launchers; the gun stabs, sticks, fires and reloads while stuck, and thrown guns stick by it.
- **Climbing**: ropes, chains, poles and monkey bars, hand over hand, with a rope that bends round edges; a spear; ledge grabs that take the fall; wall jumps; a new mantle animation.
- **Flat-screen play** adds a weapon wheel and TAB holster menu, grenades in each hand, jabs and a guard with empty hands, throw previews, a visor boot sequence, a Controller Bindings screen and a gamepad layout.
- **Dwell and Quoth (experimental)**: Dwell's two episodes and Quoth 2.2's maps play, with Dwell's weapons made for VR (the two-handed Crystal Lance, the gauntlet Rotary Shotgun); the installer offers both.
- **Faster loading** with cached model data, parallel texture preparation and prebuilt collision for the starting maps. The renderer does less work on crowds and the second eye.
- **NVIDIA DLSS, Frame Generation and Reflex** for RTX cards on the flat screen (also in every splitscreen tile).
- **Ambient life**: grass, hanging moss, cobwebs, flies, embers and rebuilt light shafts with dust motes; blades cut them and fire burns them.
- **New menus**: a main menu in folding sections, the VR layout on every flat screen, a filter on every list, a searchable map picker and a colour picker.

## VR

- **SlimeVR legs** on Windows PCVR (experimental, off by default). Align calf or thigh and calf trackers in Advanced Settings > Body. Nudge props, then enable Physical Kicks for sweeps, kicks and stomps. The server receives the tracked leg shapes for collisions. [Setup guide](docs/vr-port/SLIMEVR.md).
- Aim through seamless teleporters to preview your landing and facing beyond the exit. Choose Finger or Palm for force grabs and flick up when using Grip.
- Take the **pocket lighter** off your belt, flick it open and light a fuse. Your breath through the microphone can move or extinguish the flame. Water puts out a fuse and preserves the remaining length.

- **Floor Calibration**: touch the floor with a held controller as the first step of VR Calibration; per-profile, with a grid to confirm and 0.5 cm steps.
- **Equipment Anchor: Headset** (Holster Calibration): holsters and pouches stay put relative to your head, whatever your body does. **Pouch Grab Button**: take ammo with the trigger, the grip, or either.
- Swap Face Buttons mirrors the face buttons and stick clicks for left-handed play.
- **Kick in VR** by clicking the right stick. Crouch physically or use the crouch toggle for a leg sweep, jump for a flying kick or look down while standing to stomp. Simple reloads happen at the holsters.
- **Revolver spin**: flick your wrist to twirl the revolver (the nail pistol and flare gun too) round your trigger finger.
- **Arm-swing sprint** with a Sprint Leniency setting; holding a prop or melee weapon no longer pauses it, only real gunfire does (Firing Stops the Sprint, off by default).
- Lying down: crawling moves your legs as on a flat screen; lying on your back with your head raised stays lying; your hips' gear stays at your hips.
- To remove a mounted blade, put your empty hand on the mount and press Grip and B/Y in either order. Choose Grip alone under Bayonet Mount > Remove Blade if needed.
- Tracked boots press buttons and push props. Map weapons allow a fingertip of clearance even with magnetic pull off.
- A weapon you stab in from a free grip comes out carried exactly as it went in; a force-grab catch takes a handled thing (bayonet, torch) by its handle.
- A two-handed weapon's helping hand eases off the grip onto a rope or ladder and back (Climbing Needs A Free Hand).
- Pad rumble in splitscreen and VR now follows each seat's own sounds (the hurt player's pain no longer leaks to the others).

## Flat screen

- H grabs a nearby object, living enemy or held gun with your free hands. Mouse 4 force-grabs at a distance.

- Wall jumps (up to three in the air, they cost stamina), a **stomp** on enemies on the floor, aimable kicks and a leg sweep that knocks down the training dummy, a **mantle animation** with your forearms on the ledge (also in first person), crawling that slides instead of stepping.
- Rope, pole and chain climbing redone; a rope jump takes your view's way up, and rope to rope turns.
- The ammo/flip key (N) works with a weapon in the left hand too; with dual weapons it acts on the right hand.
- A third-person camera that follows your ragdoll when you die (F10 toggles it); the underwater view matches the headset's.
- A stomp's sideways weapon poses are mirrored for a left-hand weapon.
- A free hand presses wall buttons: it points with an open palm and you walk into the button.
- The menus always use the VR layout (the classic flat menus and Eyes At Body Height are retired).

## Armed humanoids and enemies

- A launcher carrier can shove you away and back up to shoot. When it falls, step in and take its weapon before it fires again. Aim for the gun or hand to disarm it.
- Blood runs down walls, collects in grooves and smears as you drag a body. Detached limbs bend at the joints. **Tear Limbs Off** is optional and disabled by default.

- AD’s death guard and crossbow knight have individual poses and grips. Elites can spawn by default on Hard and Nightmare.
- The enforcer wears its fuel tank on its own pack; the pyro's flamethrower and the fumigator's poison sprayer are new models.
- Monsters hear through closed doors less (a shut door muffles noises) and no longer get crushed by a lift (it waits while one stands under it).
- Enemies near a lift, ledge or teleporter find their way as in 1.1, with fewer crashes in the expansions.

## Weapons, melee and reloading

- **Reloading** is shared between VR and flat screen, including per-weapon overrides. Simple VR reloads happen at the holsters. One-use weapons show rounds or fuel on an amber display, then a red X when spent.

- Bayonets and attachments, procedural reloads and dual-wield reloads as above; pouch reloading, magazines that slide home, a Reload Studio for tuning.
- Kicks and shoves throw enemies less far; a kick on an enemy's gun knocks it away; Quad Damage makes kicks hit and push harder.
- A blade dropped from a still hand no longer turns point down and sticks; a gun the other hand holds stuck is not knocked loose by this hand.
- Use melee weapons on ropes and ladders. The basic shotgun fires more slowly with the same nominal sustained damage. Nails travel faster, and the Crystal Lance has new charge and release sounds.

## Locomotion and climbing

- Ropes, chains and poles climbed hand over hand; the climber's rope bends round the world's edge and the bob stops there; a rope bridge scenario on e1m1; a rope's swing back is cancelled by the jump push.
- Ledge grabs that take the fall; wall jumps let the mantle follow; the camera sits at your body's eye height.
- Chains and ropes no longer bunch up; climbing ropes, chains and poles cast shadows.

## Splitscreen and multiplayer

- In co-op Survival Arena you can watch the rest of the wave after dying and rejoin at the next wave. Co-op campaigns autosave at level start.

- Each player's own underwater view, own bindings and HUD; kicks, stomps, sweeps and wall jumps are seen by the others; icons for each player's controls beside the floating names.
- A player joining on a map with a single start appears beside it instead of telefragging the host.
- A remote player's toolgun actions work (picking, scaling, ladders and ropes made with the creator's settings).
- Other players' hands stay smooth at any frame rate.
- The Splitscreen screen redesigned with a searchable map picker; the Player Effects colour has saturation and lightness too, synced to every seat and online player.
- Run Setup lets you promote humanoids to stronger classes and choose the destruction mode for one run.

## Tutorial, menus and calibration

- The hub's campaign arch previews the destination. Weather Effects offers authored weather, random weather, both or neither. Watch the pines bend, take shelter from the rain and hear thunder follow a flash.
- Shoot out lamps and computer screens. Open a reservoir and watch the water drain into the next room. Water and lava form an obsidian barrier you can blast through.
- The game can track Steam playtime and award Quake's 38 achievements on id's own maps when using Steam's copy with Steam running. Live Steam delivery still needs player verification.

- The tutorial always plays on Easy with the basic run setup, its rooms were polished, and the Moving panels teach the arm-swing sprint.
- Pose and Rig Studio let creators compare poses, copy strikes and inspect hand placement. Texture Tweaks edits surface appearance, destruction material and vegetation.
- A Pose Line-up in the Debug menu shows one humanoid per weapon category.
- Advanced Options is now **Advanced Settings**; niche rows moved there.
- A hub board lists the settings with wall buttons; the calibration boards match the menu.
- A new main menu in folding sections, in the big Quake letters; a filter panel on every list; one row per colour with an HSL colour picker.

## Modding and tools

- Toolgun: ghosts of ropes, chains and poles drawn as they will be made; every toolgun action syncs through one path and works for remote players.
- The Reload Studio, Texture Studio (edits AD's armed death guard and crossbow knight), Rig Studio and Pose Studio are for creators.
- Death Studio lets you tune active ragdoll deaths. Weather Studio edits storms by map. Texture Tweaks can mark shootable lights and computer screens.
- Dwell, Quoth and Arcane Dimensions play natively; AD's weapons are VR models.
- The game code now lives in the engine; the Windows build uses CMake + Ninja, and Linux has the Flatpak and a plain tarball.

## Performance

- Two-player splitscreen, relighting, Quest room reverb and the first hub load take less work. DLSS starts in the background.
- Vulkan shares work across stereo views and skips more hidden models. The desktop mirror is less likely to stall the headset. Quest 3 and 3S have 72, 90 and 120 Hz targets. Quest Pro and Quest 2 start on a lighter 72 Hz preset.

## Fixes

- Virtual Desktop with SteamVR can reuse the same Vulkan device at startup. All four player models keep their proportions after death. Close thunder is quieter and a deeper knock signals a full shotgun.
- Dying, loading and continuing the same run keep your settings, including reload changes made after a save. A save from another run restores its own choices. Fixed a co-op guest crash on returning to the hub.

- Crashes: holding one enemy with both hands, quickload, The Matriarch of Decay and The Sacrifice, Shub-Niggurath's teleporter after a save.
- e1m4's armour rides its platform; Save Default no longer stutters; a 1.1 config and Arcane Dimensions save load cleanly.
- Enemies stay active ragdolls after loading a save; sounds no longer cut each other off.
- Rope, pole and chain hands no longer left off after a mantle; the flashlight beam barely bobs while running; a held wall torch's flame keeps up with you; the underwater view no longer warps the menu and HUD.
- Many smaller fixes; see the patch notes.

## Known issues

- **Multiplayer is a beta**: little real internet play yet; no relay for routers that room codes can't get through (forward UDP 26000 or use a virtual LAN); custom maps that aren't Map Library packages aren't sent to joiners.
- **Quest standalone** can miss its refresh target in heavy fights and on large maps. Quest 2 is untested and may run out of memory. First startup after an update can take longer.
- Bullet time and manual saves are single-player features. The campaigns Dimension of the Past, Dimension of the Machine, Dawn of the Machine and Arcane Dimensions are single player only.
- **Dwell, Quoth and Arcane Dimensions** are experimental: expect bugs and balance changes.
- Four-way splitscreen requires a flat screen. One desktop player can also join a headset player on the same PC.
- **Destructible World remains experimental.** Unrestricted can open unintended routes. Some hand and weapon overlap remains possible on struggling enemies.
- The installer and the game are not code-signed, so Windows SmartScreen may warn you (More info > Run anyway).

## Notes

- [Full patch notes since 1.1.0](docs/vr-port/PATCH_NOTES_1.2.md)
