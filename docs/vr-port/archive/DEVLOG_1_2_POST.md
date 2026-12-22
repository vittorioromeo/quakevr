# Quake VR: Unleashed 1.2 is out

<!-- DRAFT. Screenshot/clip slots are marked 📷 with what to capture (scene ids: `vr_scenario <id>` or the checklist's Test
buttons). Lines marked [check] depend on the verify list in DEVLOG_1_2.md. -->

1.1 was about making Quake VR feel solid on its own. 1.2 is about playing it with other people: online in VR, on the
same couch, and on a Quest with no PC at all.

There is also a lot of new stuff to shoot at, and a lot of new ways to shoot it.

📷 **Header clip (10-15 s):** three quick cuts: four-tile splitscreen on e1m1, a friend's hands passing you a shotgun in
VR, the Quest's own view of a gib fight.

## Playing together

### Multiplayer in VR

You can now host a coop or deathmatch game for up to 16 players. The host gets a six-letter room code, the others type
it in, and that's it. No port forwarding, no IP addresses. There's also a server browser with favourites and LAN games.

Other players have real bodies and real hands. You can see what they hold, where their flashlight points, and where
they got hurt. Voice chat is positional, so it comes from the other player's head. Bots have hands too, if your friends
are busy.

📷 **Clip:** host e1m1 coop, join by code from a second PC. Show the other player's hands holding a shotgun, then their
flashlight sweeping a room. One shot of the wrist scoreboard.

### Splitscreen

Plug in up to four controllers and everyone gets their own tile, with their own hands, guns, reloads and menu. It runs
on the flat screen, and you can pick a grid or side-by-side layout. [check: merged, which pads work]

This one surprised me. Watching four people reload, shove grunts and climb ropes on one screen is a lot more fun than I
expected.

📷 **Clip:** Multiplayer > Splitscreen, press A on each pad, start e1m1 coop in Grid. One player reloads while another
shoves a grunt. A second short clip of side-by-side deathmatch.

## Quake VR on the Quest

Quake VR now runs standalone on the Quest 3. The installer has a Quest page that sets it up for you, and the Standalone
graphics preset targets 72 Hz. It's still experimental. [check: Quest numbers on the
release APK]

📷 **Clip:** captured from the headset: the library, the hub, then a fight on e1m1 (scene `quest_gibfight`). Overlay a
still of Setup's Quest page.

## Enemies

### Armoured beasts

Ogres, scrags, fiends and rottweilers can now wear armour. Every plate is its own piece: shoot a helmet and it cracks,
shoot it again and it falls off. [check: appears in normal campaign play]

📷 **Screenshot pair:** an ogre in full plate, then the same ogre with its helmet and one shin plate gone (scene
`ogre_hall` or `armour_beasts`, slowed down with the time scale).

### Elites

Elites are grunts that are faster and tougher, with a gold rim glow so you can spot them across a dark room.
They show up in the Survival Arena from wave 4, and there's an All Elites mutator if you want to suffer. [check]

📷 **Screenshot:** an elite next to two normal grunts in a dark corner (scene `elite_marker`).

### Dazzle and firing from the floor

Shine your flashlight in a grunt's face and it covers its eyes. Knock an armed grunt over and it doesn't give up: it
lifts its torso, turns its head toward you and keeps shooting from the floor. The ragdolls now move towards goals
(where the gun should point, how high the torso should be, where to look) instead of just going limp.

📷 **Clip:** VR, flashlight into a grunt's face (scene `dazzlestudio`), then kick one onto its back and let it fire at
you from the ground (scene `agrunt_ragfire`).

## Weapons

### Bayonets

You can attach a bayonet to any gun. Stab, leave it stuck in the enemy and keep firing. You can also throw the gun and
it flies point first.

📷 **Clip:** scene `attach_bayonet`. Shotgun with a bayonet, stab an ogre and hold the trigger.

### The spear

There's a new spear. It needs no ammo and you hold it with both hands. The point stabs and sticks in enemies, the
edges cut, and the shaft knocks enemies back or sweeps their legs. Throw it and it flies point first. You can pick it
as your melee weapon in Run Setup, find it in the firing range, or spawn it with the toolgun. Mappers can place it
with `weapon_spear`.

📷 **Clip:** VR, stab a grunt with the spear and leave it stuck, then sweep a second grunt's legs with the shaft. End on
a throw into a third one.

### Lava nails

The nail pistol now has lava nails. Press the button on its inner side (N on the flat screen) to switch. The gun
glows through cracks and vents. With immersive reloading, your pouch holds plain and lava magazines, and the one you
seat decides what you fire.

📷 **Screenshot:** the nail pistol's lava skin in a dark corner so the vents glow (scene `nplava`). 📷 **Clip
(optional):** VR, take a lava magazine from the pouch, seat it, fire at a zombie.

### Reloads

On the flat screen, pressing R now plays a real reload: your free hand takes a shell from the pouch, seats it and
works the action. Dual-wielding swaps the guns between hands to reload both. Reload speed can be changed globally.
[check: default for R]

For modders and tinkerers there's also Reload Studio, a tool to edit reload animations with keyframes.

📷 **Clip:** flat screen, close on the free hand: shotgun, super shotgun, revolver, then dual shotguns (scenes
`flat_proc_reload`, `flat_dual_reload`, `revolver_reload`).

📷 **Screenshot (optional):** Reload Studio's keyframe strip.

## Ropes, chains and poles

There are ropes, chains, poles and monkey bars. Grab with either hand, swing, climb. Two players can share the same
pole.

📷 **Clip:** VR on the `vrropes` map: swing across the pit, climb a pole, cross the monkey bars.

## More to play

Dwell and Quoth are now supported. Dwell's Crystal Lance is a real two-handed weapon in VR.

📷 **Screenshot:** the Crystal Lance charged up (scene `dwell_lance`).

## Flat screen

The flat-screen version keeps getting better. There's a holster menu on TAB that uses your own body, empty-hand jabs,
a crosshair that shows where throws will land, a visor boot-up when you start, and a proper controller bindings screen
with a picture of your pad.

📷 **Screenshot:** the TAB holster menu.

## Faster

- The hub loads in about 6 seconds instead of 17 on PC.
- Relighting maps is about twice as fast, and only happens once.
- Maps full of armed grunts run much lighter. Grunts you can't see cost a lot less, and monsters looking for a path
  share their searches.
- The game logic and the sound mixing both use less CPU.

<!-- add PC/Quest numbers here only if re-measured on the release build -->

## Smaller things

- Loading screen with a progress bar.
- Sliding is on by default; sprint with a stick click.
- Weapon wheel (hold B or Y), with a back pouch for grenades.
- Flat key bindings with two keys per action.
- Discord status.
- Your own shots are no longer muffled.
- Linux tarball next to the Flatpak.

The full patch notes are here: [link].

## What's next

The game logic is written in QuakeC. Over the next while I'm moving all of it to C++ and dropping QuakeC completely. It
won't change how the game plays, but it will make new features much easier to build.

As always, if something breaks, use Create Bug Report in the menu and send it my way.

Have fun!
