# Quake VR: UNLEASHED 1.2 patch notes

**Since 1.1.0, through [1.2.0-beta18](https://github.com/vittorioromeo/quakevr/releases/tag/v1.2.0-beta18), 31 December 2026.**
For installation and earlier releases see the [beta history](RELEASE_NOTES_1.2.md).
The sections below the beta summaries cover 1.2 as a whole.

[Beta 18](#new-in-beta-18) · [Beta 17](#new-in-beta-17) · [Beta 16](#new-in-beta-16) ·
[Beta 15](#new-in-beta-15) · [Highlights](#highlights) ·
[Multiplayer](#multiplayer-and-bots-beta) · [VR](#vr) · [Flat screen](#flat-screen-play) ·
[Weapons](#weapons-and-reloads) · [Enemies](#enemies-armed-humanoids-and-ragdolls) ·
[Destruction](#experimental) · [Known issues](#known-issues)

1.2 is the update that takes Quake VR from a solo game to a shared one and onto the headset itself. **Multiplayer is
back**, rebuilt for VR (co-op and deathmatch, room codes, voice chat, bots with hands), **splitscreen** brings up to
four players to one PC, and Quake VR now runs **standalone on a Meta Quest**. Enemies grow too: the beasts wear
armour, **elites** hunt harder, armed humanoids shield their eyes from your flashlight and keep shooting from the floor.
Their sword and axe blows now wind up where you can read them, and in the headset you take them by an arm or a leg and
pull them off their feet. On the flat screen, reloads, melee, throwing, grabbing and gamepads are all rebuilt. Dwell
and Quoth join Arcane Dimensions as playable campaigns, and an experimental **destructible world** lets rockets and a
drill open the maps' own walls. Visit the Destruction Yard to try dynamite, wall torches and the pocket lighter.

Your settings carry over: configs from 1.0.1, 1.1 and the 1.2 betas are migrated on first start. Settings you left at an
old default move to the new one and values you changed stay yours.

## New in beta 18

**Update the whole group together.** Beta 18 uses network version **87**. Beta 17 uses **81**, beta 16
uses **80** and betas 13–15 use **77**. The host, dedicated server and guests all need the same version.

### Campaign co-op

- **Options > Co-op Settings** lets the host choose Classic, Enhanced or Custom for online and splitscreen
  campaigns. Enhanced is the default. Friendly fire starts off. Players keep their weapons, attachments,
  loaded rounds and reserve ammo when they die. The host can adjust respawn health and minimum ammunition.
- **Shared keys** work for late joiners too. Pick up a silver key and a teammate can open the door.
  Opening it spends the team’s key. Map ammo and ordinary health packs return after 30 seconds by default.
  Each has its own timer. Crate loot, dropped items and power-ups stay gone.
- You can change whether returning players recover their inventory. The game checks their name and game
  identity. Personal setup is under **Player Appearance**. [Hosting and dedicated server settings](MULTIPLAYER.md).
- Guests see smoother rope climbs, feet that ride with moving platforms and more reliable weapon effects
  on the first shot. If two players hold an enemy and one lets go or leaves, the other keeps their grip.
  Busy fights use less bandwidth for bots and ragdolls, and nearby moving platforms take priority.

### Hands and combat

- **Catch a scrag by the tail.** Hold still and it keeps hovering. Yank it, run with it or grab it as you
  fall to bring it down. A surviving scrag needs room overhead to take off again.
- **Each hand has its own grip** on a limb, torso or worn backpack. In VR you can take two different enemies
  at once. Underwater they float freely. Light and Unleashed enable these grabs. Classic disables them.
  The old standing hold, pack lift and judo controls are gone.
- **On a flat screen**, aim at a nearby enemy and press **H** with both hands empty to grab it with both.
  Press again to release, or use Hold mode. Time a grab to catch a live grenade before it hits the next surface.
  Mouse 4 still pulls distant objects. Keys now have the same holster reach as supplies.
- **Armed Ogres are on by default.** Take an ogre’s disposable grenade launcher and it comes with two
  grenades. Set **Ogre Launcher Grenades** from 1 to 20, or turn off **Armed Ogres** for the original
  campaign enemies. Both settings are under **Advanced Settings > Combat > Armed Humanoid Replacements**.
  The launcher works without Arcane Dimensions installed. Special and map-assigned weapons keep their roles.
- Both classic and armed ogres struggle when held. With Limb Gore and the power-up option under **Tear Limbs
  Off**, Quad Damage or Berserk lets you tear off their limbs. Tearing stays off by default.
- **Stand Your Ground** under **Armed Humanoids’ AI Behaviour** adjusts how close each kind fights. Elites
  have glowing eyes, pulsing flames and adjustable embers. Grunts and ogres move their mouths as they speak.
  An ogre’s chainsaw or drill stays quiet until it finds a target.
- Downed enemies stay on moving floors and no longer jump back to a standing position when killed.
  Armed enemies keep a steadier footing when hurt or kneeling. Shots that pass through a gap around a gun
  can hit the body behind it. Pellet volleys push more consistently.

### World, sound and graphics

- Rockets open craters with less repeated work. Scorches survive the cut, floor shadows refresh and water
  flows through breaches that cross the seams between pieces of the original map.
- Shots cut hanging moss and tree branches. Lightning ignites grass, moss, webs and branches. Blades cut
  submerged kelp. Fences and vines cast shadows through their cutouts.
- Weapon smoke starts at the visible muzzle. Dual Thunderbolt beams follow both barrels as you move.
  One-use ammo screens have scanlines and occasional glitches. The visor crosshair stays out of DLSS
  Frame Generation, and HDR highlights stay within the display’s peak brightness.
- Switch audio devices during play. Music streams in the background and fades when interrupted.
  Wet footsteps follow footfalls, bullet time no longer slows sounds twice and loops stop on map changes.
  The desktop player sharing a PC with VR gets underwater filtering on separate audio. Flat play shows
  a **TALKING** indicator during voice chat.
- Vulkan does less work on hidden models, particles, portals and the second eye. Quest prepares foveated
  views earlier. Windows improves frame pacing after a stall and favours performance cores on hybrid CPUs.
  Set `vid_alwaysontop 1` to keep a focused window above the taskbar while recording.
- **For creators**, Texture Studio can recolour an armed ogre’s shirt and pack. TrenchBroom’s entity
  definitions include more native spawns, map properties and model previews.

### The Spillway and VR movement

**The Spillway** is a PCVR showcase and practice map. Run `vr_scenario spillway` for 32 short stops.
Start unarmed among the pines. Wall-jump, duck and crawl, shoot out the lights and monitors with dual
super nailguns, then blast open a roof for daylight and rain. Breach overhead tanks to swim a flooded gap
or drop lava into an enemy cage. Each stop has a small panel and its own physical checklist. Point and
press the trigger to tick a row. Checks survive full-map retakes for the session. See the [recording guide](PCVR_SHOWCASE_1.2.md).

Crouch physically or use the crouch toggle and click the right stick to sweep an enemy’s legs in VR.

## New in beta 17

- Virtual Desktop with SteamVR can start on the same GPU without the false “Headset needs another Vulkan
  device” error. All four player models keep their proportions as ragdolls, including online.
- Put your empty hand on the bayonet or dagger mount under the muzzle. Press Grip and B/Y on that hand
  in either order. **Bayonet Mount > Remove Blade > Grip** lets you use Grip alone on all weapons.
- You can grab a map weapon within a fingertip’s width even with magnetic pull off. Tracked legs push
  props at the point of contact. Boots, kicks, sweeps and stomps can press buttons.
- Elbows bend more naturally with fewer armour gaps. Close thunder is quieter. A deeper knock after the
  last shell click tells you when the gun is full.

## New in beta 16

### Graphics requirements and settings

- **PC now requires Vulkan 1.3.** Update your graphics driver. Vulkan replaces OpenGL on PC and OpenGL ES on
  standalone Quest. The headset still uses OpenXR. See the [installation guide](../INSTALL.md) for requirements.
- **Reloading** is shared between VR and flat screen under Options > Weapons and Bullet Time. Flat play shows
  Off or On. Turning it back on restores your last VR mode. Per-weapon overrides work in both modes, and guns
  that draw straight from reserves no longer show an unused clip. An old flat Off setting carries over if you
  left VR reloading at its default.
- **Dying, loading or continuing the same run keeps your changes**, including changes made after saving.
  Loading a different run restores that run's presets and overrides. Older saves keep the previous behaviour.

### Hands, feet and movement

- **SlimeVR legs on Windows PCVR** (experimental, off by default). Keep your OpenXR headset and controllers.
  Send local VMC data from SlimeVR Server, choose Calves or Thighs + calves in **Advanced Settings > Body > SlimeVR
  Legs** and use **Align Legs**. You can blend hip and chest tracking, adjust smoothing and reach, and record
  labelled motions. [Setup and calibration](SLIMEVR.md).
- **Foot Contacts** let you nudge a loose object with either tracked foot. Turn on **Physical Kicks** separately
  for directional kicks, low sweeps and downward stomps. A strike can knock a weapon loose if your foot reaches it.
  Other players see the attacks but don't receive continuous knee and ankle poses. Stick kicks still work.
- **Aim through seamless teleporters.** The arc continues out of the exit and the preview shows your final
  position and facing. Up to four passages share one distance budget. The server checks the route in multiplayer.
- **Grips follow the surface.** Each palm fits the part it takes, even with both hands on one object. Letting go
  with one hand leaves the other in place. Taking something off a blade and holding irregular pieces work better.
- **Flat screen** uses H for a close hand grab, including a living enemy or the gun it holds. Mouse 4 still
  force-grabs at a distance. Hands stay on their own sides. Jumping from a swinging rope can catch the next rope
  immediately.

### Ogres and close combat

- **Armed Ogres** were opt-in until beta 18. Most carry a chainsaw and grenade launcher, with alternatives
  such as a drill, shotguns and nailguns. Special ogres keep signature weapons, including the expansion hammer,
  mace, flak, rocket and multi-grenade variants. In **Survival Arena**, ogres carry a wave weapon and a chainsaw
  or drill even with campaign replacements off.
- **Loadout Rules** (flat screen, Advanced Settings > Combat > Armed Humanoid Replacements) lets you set weapon
  chances per hand, enemy, skill, map and player inventory. Preview the odds on each skill, reorder rules and
  restore defaults. The run seed keeps the choices consistent. Explicit map weapons take priority.
  [Weapon rules and variants](ARMED_MONSTERS.md).
- **Ogres hold their ground.** Disarms, surprise shoves and sweeps are less reliable against them. A clean saw
  stroke deals the classic ogre attack's damage. The saw idles once the ogre has a target. Watch the ogre turn its head
  to track you and roll onto its feet after a knockdown.
- **Armed enemies close the gap.** A launcher carrier can switch to a blade, shove you away, back up and fire.
  They give up a charge once they have room to shoot. An empty gun clicks before they throw it away.
  Feet plant more steadily while firing. Knights and ogres get stuck or spin in place less often.
- **Aim for the hand or gun to shoot it loose.** A forearm hit no longer counts. A second shove carries a
  staggering enemy farther. Once it's mostly down, step in and take the weapon. Pistol users can get off a
  second shot before standing up. A still grip on a grunt or its pack no longer counts its own motion as your yank.
- **Limbs bend at their joints** after separation. Hold either end, take both ends, or catch one on a blade.
  Severed heads match their owners. A torn limb bleeds from the moving cut and the flow tapers off. Optional
  tearing also works on bodies already dead when grabbed. Wounds stay on living armed enemies as they move.

### Playing together, maps and sound

- Guests see where armed enemies look and where their packs and tanks sit. The server acknowledges button
  presses separately from movement. Fixed a guest crash on returning to the hub after seeing a portal.
- **Steam achievements and playtime** with Steam running and its copy of Quake in use. The game checks the
  38 achievement conditions on id's own maps. Test scenes and motion playback don't submit awards.
  Use `-nosteamapi` to opt out. Live Steam delivery still needs player verification.
- The hub arch has a violet rim. Distant grass thins gradually across a longer view. The tutorial puts grab,
  parry and holster-chain instructions on the walls. Settings search builds its index in the background.
- Punches and gun bashes sound different on wood, stone and metal. The drill motor strains on contact.
  Pausing single player also pauses looping tools, flames and engines. Spent weapons have clearer block digits
  in a worn bezel. Old streams no longer reappear when pouring liquid again.

### Graphics, startup and performance

- **Vulkan stereo rendering** shares work between eyes, skips more models behind walls, prepares common effects
  ahead of time and reuses lighting, pose and particle data. A busy desktop mirror is less likely to stall the
  headset. Crowds, piles of bodies, collision setup and lighting updates need less repeated work.
- On Windows, if an OpenXR add-on interferes with startup, the game can retry once without implicit layers
  for that launch. The fallback screen names the failing step, runtime and error.
- Flat-screen HDR, DLSS, Frame Generation and Reflex now use Vulkan on supported hardware. V-Sync offers Off,
  On and Adaptive. Adaptive falls back to On if unavailable. The desktop player sharing a game with a headset
  has no TAA or DLSS. Selecting DLSS uses FSR for upscaling in that view.
- **Standalone Quest** uses Vulkan 1.1 with required extensions. Quest 3 and 3S gain a **120 Hz** preset
  alongside 72 and 90 Hz. Quest Pro and Quest 2 start on a lighter 72 Hz preset. These are targets.
  On one Quest 3 test pass, E1M1 averaged 119.8 fps at 120 Hz and full scale, while AD Tears averaged
  86.1 fps at 90 Hz and 75% scale. [Routes, frame times and limitations](vulkan/SPEED.md#repeat-on-the-integrated-quest-3-build).

## New in beta 15

### Combat

- Enable **Advanced Settings > Combat > Armed Humanoid Replacements > Armed Ogres** for campaign maps.
  Beta 15 kept classic ogres by default. To try one immediately, open **Toolgun > Spawn > Monsters > Armed
  Humanoid** and choose **Ogre**. Leave the weapons blank for its chainsaw and launcher.
- Downed enemies are less likely to trap a gun against their hips. Crossbow knights hold the grip higher to clear the floor. Some recoil and clipping issues remain during falls.
- Flat-screen hands follow the surface of a body or prop as you drag it. Limb tearing is optional and off by default.
- On a flat screen, the off-hand torch now reaches farther in front of a nailgun to light the nails. Gunfire is a little louder in the sound mix.

### Playing together

- In co-op Survival Arena, a fallen VR player can fly around the fight. On a flat screen, attack cycles teammates and jump switches to free flight. Return when the wave ends.
- Split-screen players see matching wounds on moving monsters. Local scenes can fit four players and three bots. A second player's spawn no longer blocks the axe in the limb test.
- Guests use their own volume settings for more combat sounds. Split-screen uses player one's settings. Walking sends fewer redundant equipment updates.

### Maps, performance and Quest

- Weather Effects lets you choose authored weather, random weather, a mix of both, or neither. Players on the same server share the weather.
- Large maps use less memory. Changes to pathfinding and collision setup reduce stalls during fights.
- Quest 2 starts with its own graphics preset. Shader changes address hardware limits, and new diagnostics help track down a black display.
- Texture Tweaks can mark breakable computer screens. The updated playtest checklist includes shortcuts to individual scenes.

## Highlights

- **Splitscreen: up to four players on one PC.** Plug in controllers, open Multiplayer > Splitscreen, press A on each pad:
  every player gets his own tile, hands, gun, menu, bindings and HUD; co-op or deathmatch, flat screen only.
- **Multiplayer, rebuilt for VR.** Co-op and deathmatch for up to 16 players, six-letter room codes, proximity
  voice chat and a server browser. A friend can load the shotgun you're holding. One headset player and one
  desktop player can also play together on a single PC.
- **Quake VR on the Meta Quest itself (standalone).** Install it from Setup on your PC; it starts with a
  Standalone graphics preset made for a steady 72 frames a second, with foveation, music and mods.
- **Armoured beasts.** Rottweilers, ogres, scrags and fiends wear plates (breastplates, helmets, pauldrons, shin plates,
  a scrag's tail segments) that break piece by piece, on their drawn bodies, in multiplayer too.
- **Elites.** A new enemy attribute: faster, sharper, tougher and gold-marked; set from the toolgun, in the Survival
  Arena, from a mutator (All Elites) or by a rule on Hard and Nightmare.
- **Dazzle and fire from the floor.** Point your flashlight at an armed humanoid's face and it throws a forearm across
  its eyes and shoots worse; knocked flat on its back, it lifts its torso, looks at you and keeps firing.
- **Enemy blows you can read.** Knights, death knights and armed grunts draw a sword, axe or hammer back to the side
  the blow will come from, hold it there for a moment, then strike along a clean line: parrying is a matter of
  watching, and Hard and Nightmare shorten the warning instead of speeding up the blow.
- **Grab enemies by the limbs in VR or on a flat screen.** Take a grunt, an enforcer, a knight, a zombie or an ogre by an arm, a leg or the
  belly: it struggles in your hand as a ragdoll that still tries to stand. Yank it off its feet, drag it by a leg, lift
  it with both hands and throw it; wait too long and it shoves you off.
- **A destructible world (experimental, Normal by default).** Explosions blow craters in the maps' own walls, floors and
  ceilings, a two-handed drill bores tunnels, doors break into pieces you can pick up, craters by a pool flood, a holed
  roof lets the daylight in and a shot lamp leaves its room dark. The main menu's Update highlights panel opens a
  Destruction Yard made for it.
- **Reloads you perform.** Flat-screen procedural reloads for every gun family (the free hand takes the shell or
  magazine from the pouch and seats it), dual-wield reloads, keyframed in a new Reload Studio; in the headset the
  magazine or round you load decides the ammo, with a lava nail magazine for the nail pistol.
- **Bayonets and attachments.** A socket bayonet, or your own dagger, sits on the shotguns, the nailguns and the
  launchers: the gun stabs, sticks, fires and reloads while stuck, thrown guns stick by it.
- **Ropes, chains and poles to climb**, plus a spear, ledge grabs that take the fall, and mantle options.
- **Flat-screen play.** Weapon wheel and a TAB holster menu with your own body, grenades in each hand, jabs and
  a guard with empty hands, throwing and grabbing with a crosshair that shows where things land, a visor boot-up, a
  Controller Bindings screen and a real gamepad layout.
- **Dwell and Quoth (experimental).** Dwell's two episodes and Quoth 2.2's maps play, with Dwell's weapons made for VR
  (the two-handed Crystal Lance, the gauntlet Rotary Shotgun); the installer offers both.
- **Performance.** Faster relighting, parallel map preparation and cached collision for the starting maps shorten
  load times. The renderer spends less time on the player’s body and large crowds.
- **Ambient life.** Grass, hanging moss and roots, cobwebs, flies, embers, drips and rebuilt light shafts with dust
  motes; blades cut them, and fire passes through grass, moss and webs as a fire you see and hear; the damage is kept
  in saved games.
- **New menus.** A main menu in folding sections, the VR layout on every flat screen, a filter panel on every list,
  a searchable map picker and an HSL colour picker.
- **A hub with weather (new in beta 12).** Rain that stops at roofs, wet stone that mirrors the torches, gusts of wind in
  the grass and the pines, and an arch that shows the campaign you are about to enter.
- **Shootable lamps (new in beta 12).** Lamps in the maps' textures flicker, smash and go dark, and the room dims.
- **One-use weapons say so (new in beta 12).** An amber screen counts the last rounds or fuel and ends in a red X.
- **VR or flat screen, chosen at the start (new in beta 14).** Shortcuts with a headset or a monitor icon; started any
  other way, the game asks (Remember My Choice). If VR can't start you play properly on the flat screen, with Try VR Again.
- **A storm over the hub (new in beta 14).** Lightning that lights the open ground and the lake, thunder after the
  distance's delay, Lightning Flashes Full, Soft or Off; rain and wind on 16 of the original episodes' maps too.
- **Pines that move and burn, screens that shatter (new in beta 14).** Boughs swing when pushed, lose needles to blades
  and shots, burn and light the ground round them; computer screens break when shot, glass, shards and sparks.

## Splitscreen and local play

- **Multiplayer > Splitscreen** (flat screen only; with a headset the menu is as before). Plug in one to three game
  controllers (any SDL pad: Xbox, PlayStation, Switch Pro): the keyboard and mouse are player 1, press A or Start on a
  pad to take the next seat, B to give it back. Choose Co-op or Deathmatch, the map, the skill and the layout (Auto, Side
  by side, Stacked, One wide on top, Grid), then Start Game. A free pad's A or Start in the game joins it mid-game; B or
  the menu's Splitscreen row leaves it.
- **Each player is a real player.** His own tile, view, field of view and visor HUD; his own hands, held weapons, ammo
  screens, holsters and pouches, procedural reloads, grenades and TAB menu; his own sounds, muffling and shadows; his own
  small menu on his pad's Start (Escape stays the first player's).
- **Each player rebinds his own controller** (Controller Bindings, below) and sees his own reminder panels.
- Everyone's features work as one: monsters chase whoever they are after, an elite shows its dye on every tile, armour on
  the beasts, dazzle, dual reloads, ropes. Up to four seats, the server keeping room for a later drop-in.
- Known: flat screen only, controllers for players 2 to 4 (the keyboard and mouse belong to player 1).
- **Two flat seats ran about five times faster than in beta 7** (about 54 to 275 fps on one test PC before Vulkan):
  each player's own underwater view, his kicks, stomps, leg sweeps and wall jumps seen by the others (online too), and
  an icon of each player's controls (headset, keyboard and mouse, gamepad) beside his floating name.
- **Multiplayer > VR and flatscreen** starts a headset player and a desktop player on one PC. The desktop
  window becomes the second player's view. In Options > HUD, Haptics and Sound, set **Desk Player Volume**
  or route **Desk Player Audio Output** to a second pair of headphones. The headset controllers stay with
  the VR player. Tools and sight colours follow each player. Rumble follows each player's own sounds.
- **The Splitscreen screen redesigned** in the settings pages' look: a Players list, a clickable picture for each
  layout, the searchable map picker (a controller types in its filter), a joined controller's A confirms.
- Plugging a controller in no longer freezes the game; deathmatch on the first start, controllers present at start-up
  and the grid's empty tile work. The toolgun works for every seat through one sync path (online too).
- **Map menu panels for every seat** (beta 14): each player's panels are drawn in his tile; only player 1's fire button
  clicks them. In co-op the hub's teleporter starts the run with the host's Next Run choices, whoever walks in.

## Multiplayer and bots (beta)

Quake VR's multiplayer, rebuilt for VR: play the campaigns together or against each other with your real hands, weapons,
bodies and voices. It is a **beta**: tested on every build, but with little play over the internet yet.
The guide: [MULTIPLAYER.md](MULTIPLAYER.md).

- **Co-op and deathmatch, up to 16 players**, from Multiplayer > Host a Game. Match the network versions
  (**87** in beta 18). A guest's Next Run panel shows the host's choices.
- **Join by room code**: the host's Host a Game page shows a 6-letter code; the others type it at Join a Game > Join by room
  code (or `connect @CODE`). The room service only introduces the two games (UDP hole punching): no port forwarding
  through most home routers. Behind a router that doesn't allow it you are told so, and the host forwards UDP 26000.
  `vr_mp_room 0` hosts without a code.
- **Is your port reachable?** New Game says whether your port 26000 can be reached from the internet; the net HUD shows
  it while you host.
- **You see each other as you are**: heads, hands, fingers, held weapons and bodies sized by each player's calibration,
  moving smoothly between updates; a sliding player is seen sliding; a dead player's body is his own body.
- **Everything he carries and does shows**: guns (the revolver's cylinder, a broken-open super shotgun, magazines,
  ammo-screen counts, spinning barrels), flashlights and where they point, power-up glow (Quad, Pentagram, Biosuit, the
  Ring fading him), holster sheaths, pouches and the wrist gadget, muzzle flashes, sparks, smoke and spent casings,
  wounds painted where he was hit and bleeding, his slide and mantle sounds.
- **Ragdolls the same for everyone**: dead, staggering, knocked-down and climbing monsters and dead players' bodies fall
  and get up the same way on every screen; thrown props and ropes move smoothly; armoured beasts show every plate on
  joined screens too; armed swings drawn with Show Melee Arcs follow on remote screens.
- **Shared interactions** include grabbing, throwing, parrying, climbing, grappling and force grabs. Pass weapons
  and ammo, change a magazine in a friend's gun or slap their open super shotgun shut. You can disable access to
  held guns and holsters in Advanced Settings > Combat > Armed Grunts. Disarm each other in deathmatch.
  Shots meet players' bodies as drawn (Debug > Show Hit Zones).
- **Guests** see toolgun ladders, portal views, permanent labels and weapon previews. Crouching under a low
  ceiling, finding a ledge with your feet and swinging a flail now work on a joined game too.
- **Your own movement predicted**, hits judged where you saw the others (lag compensation); the server runs your moves one
  a tick even on a jittery link.
- **Proximity voice chat** (Opus, RNNoise noise suppression): push-to-talk or voice activation, heard at the talker's
  head; per-player mute and volume (Options > Voice Chat).
- **Server Browser** with favourites, recent and LAN servers (maps, players, pings); a server whose version differs shows
  its network version instead of a ping and refuses cleanly, naming the release to install. Map Library maps you lack install on
  joining; a joining player switches to the server's campaign (or is told why not), and his map file (with its
  permanent entities) is checked against the server's.
- **Coming and going.** Friends can join mid-game. With Keep Inventory on Rejoin enabled, the same name and game identity restore your
  slot and gear. The host can reload the co-op autosave from the start of a level and everyone can rejoin.
  A vanished server is reported after 3 seconds and the connection ends after 30.
- **Bots with hands** (FrikBot, `impulse 100`; Play > Add Co-op Bot): dual wield, swing melee overhead, parry by skill,
  fire every gun they carry (heavy revolver and nail pistol included), are a player's size. Lower skills aim off,
  hesitate and raise swings you can parry; co-op bots follow you to the next level; you grab a bot's weapon where you see
  it. Bots keep clear of raised lifts. Opt-in `vr_bot_navmesh 1` (off): bots follow you through doors along the navmesh.
- **The scoreboard on your wrist**: the wrist gadget's outer button turns to a scoreboard (frags, names, who is talking;
  in coop the level's kills and secrets).
- **Dedicated servers** (`ironwail.exe -dedicated 8`) with `server.cfg`, pings in `status`; a net HUD and `vr_net_rate`;
  malformed packets drop only the sender.
- **Quest clients are not dropped** on slow map loads or overflow; every overflow names its buffer.
- **Single player only** includes time scale and bullet time, saving at will, automatically placed Quake VR
  crates and the campaigns Dimension of the Past, Dimension of the Machine, Dawn of the Machine and Arcane
  Dimensions. Mapper-placed crates still work in multiplayer.
- **Player Effects colour**: saturation and lightness besides the hue (Multiplayer > Setup), one colour everywhere,
  synced to the other seats and online players. **Clothes in Your Colour** (Options > Player Appearance, on): each
  player's shirt and trousers are dyed his colour, seams and patches kept, so you tell players apart at a glance.
- Other players' hands show on the gun in yours and on your holsters.
- **Arriving together**: players who spawn, join or change level onto a map with a single start (the hub, the tutorial)
  stand side by side instead of inside each other; nobody is telefragged on arrival.
- **The chainsaw and the drill cut other players** in every mode, as a sword does; the team rules still spare a
  teammate. A fast sword swing at another player no longer passes through without a hit when frames come unevenly.
- A Quest joins a game hosted on a PC without the 30 second stall that ended in "Server not responding"; on a jittery
  link the sounds and effects of a packet that arrived late still play.
- Hosting on a PC with virtual adapters (WSL, Hyper-V, VMware) now works: no more "Network is unreachable" and no room code
  missing.
- Voice chat, the force grab, your own slide and muzzle wisps are in step for every player.

- Split views keep independent grass contact around each player. Other players’ hands and held items
  move grass and moss. The server checks nearby vegetation fires even outside the host’s view.
- **Network updates** use less space for repeated movement, holsters, gear and ragdoll poses. Shared tracers
  leave more room for other events. The client reserves room for voice, ignores out-of-date arm poses and predicts
  flat-screen slides. Remote sights follow moving surfaces and players.
- **Co-op bots** can switch to their remaining weapon or empty hands after a disarm. Both weapons animate
  independently. Other players see missing limbs on corpses and the matching shadows.
- A Quest joining a server no longer waits for a reverse DNS lookup that could take longer than the join timeout.

## VR

- **Floor Calibration** starts VR Calibration. Touch the floor with a controller tip, check the grid and
  fine-tune the offset in half-centimetre steps. Each profile keeps its calibration.
- **Equipment Anchor** in Options > Holster Calibration follows the body by default. Choose Headset to keep
  the gear at a predictable offset as you lean. **Pouch Grab Button** in Advanced Settings > Weapons >
  Reloading lets an empty hand take ammunition and grenades with Grip (default), Trigger or Either.
- **Kick** by clicking the right stick on the default layout. Crouch physically or use the crouch toggle for a leg sweep.
  Jump for a flying kick or look down while standing to stomp.
  The VR reload button is gone. Simple reloads happen at the holster, immersive ones by hand.

- Both hands' pointers start at the extended index fingertip on menus, world panels and the Spillway tablet.
  Grabbing a wall torch now curls the thumb around its handle, including on the feminine hand preset.

- **Force grab by the grip** (beta 14; Advanced Settings > Carrying and Throwing > Force Grab, the hut's Body and
  Immersion panel): Force Grab Button (Trigger, Grip), Force Grab Aim (Finger, Palm) and Force Grab Leniency; with the
  grip, flick your hand up to pull. The tutorial's settings room has a practice corner with rocks and bricks.
- **The hub's arch shows its picture in the headset** (beta 14), standing in the room while the next map loads; you
  arrive facing the picture's way. Nothing moves the view.
- **Sliding is on by default** (Locomotion > Sliding): while running, pull the turning stick straight down. Your view
  eases to the desktop slide's eye height and legs point the way you slide (Slide View, Slide View Time).
- **Sprint by clicking the stick** (Speed Button: Toggle); **double-tap the stick for the other speed** (off by default);
  a bouncing click is debounced (Advanced > Movement > Locomotion).
- **Swap Face Buttons for left-handed players** (Locomotion and Controls; Handedness: Left-handed turns it on).
- **Climbing**: **Mantle When** (High Enough, Let Go, Jump, Let Go or Jump); ledge grabs take the fall softly and keep
  both hands on the lip; the **other hand closes round a spear's or the Lance's shaft** and stays fixed on it.
- **The belt flashlight grabs like a holster** (set up in Holster Setup: drag, turn and size its zone); a held grenade
  can be put back or swapped by the wheel and the holster menu.
- **Weapon wheel** (hold B or Y): empty hand, your holsters, drop, unload, **FLIP GRIP**, and a **BACK POUCH** entry that
  puts a grenade in that hand (normal and cluster in two halves); time slows while it is open. Off by default in VR
  (Weapons > Immersion > Weapon Wheel); on flat screen hold 1 or 2.
- **Controller reminder panels** with your controller's picture and labelled buttons sit above the weapon wheel and in
  the main menu; a pad's own glyphs show in flat and the main menu.
- **Centre messages** look like the flat visor's pill, 20% smaller (HUD > Screens > Messages > Centre Message Size).
- **Heavy revolver**: the cylinder stays shut in a melee swing but a wrist flick opens it; spent shells drop first and
  slugs load two at a time (a taped pair); a flick down drops shells whatever the other hand holds.
- **Your own gun's shot is crisp** over the room's reverb, no longer muffled (Sound > Walls and Rooms > Your Sounds'
  Reverb).
- **Ammo Pouch Forward, Right and Up** sliders in Holster Calibration; the pouches sit on your belt with Body Type Only
  Hands.
- **Ropes and poles**: see Movement and physics. **Eye-tracked foveation** by default with an eye-tracking headset.
- **World-space menu panels**: vrtutorial's and vrstart's settings are panels on the walls you point at; the laser
  leaves your index fingertip; the console sits inside the menu's area; the end-of-level stats appear in front of you.
- **Lying down** on your belly, a side or your back: the body rolls with you and the ammo pouch follows; a deep crouch
  no longer lies you down. **Arm-Swing Sprint** (opt-in) works while carrying props and melee weapons.
  Adjust Sprint Leniency or enable Firing Stops the Sprint to pause it when a gun fires.
- Mantling is easier standing flush against a crate or ledge; hands stay steady on fast-swinging ropes and chains; a
  bayonet gun stabs in and sticks wherever you hold it, and leaves no ghost gun in your hand.
- **Steam Frame controllers** are supported (thanks to Kasper Olesen).
- **Taking the headset off pauses** a single player game.
- Crawling moves your legs as on a flat screen. The calibration room's side boards are interactive menu panels.
- **Spectator Camera** now offers a third-person view with adjustable distance, height, shoulder offset,
  smoothing and field of view. Look under Advanced Settings > Body and Display > Recording (Window View).
  The menu preview sits beside the bindings reminder, with quick buttons.
- The arm-swing sprint counts any alternating swing; lying on your back stays lying and a sit-up rises from the hips.
- Frame Rate Limit and V-Sync are neither shown nor applied in VR: the frame rate follows the headset's refresh rate.
- **The armoured helmet fits your head** instead of reading as a circlet.
- **Legs on stairs, slopes and when strafing.** Smoother feet on stairs and slopes, a calmer stride strafing, backing up
  and crouch-walking, and no crushed stride looking down in third person.
- **Grab enemies by the limbs** (Grab Limbs as Ragdolls, on; Advanced Settings > Combat > Holding Enemies, also reached
  from Options > Gameplay > Holding Enemies). Close an empty hand on a living grunt, enforcer, knight, zombie, mummy or
  ogre, or try a fiend or Rottweiler. Grab a limb or the torso with one hand or two. The enemy fights for
  balance in your grip. Pull an arm to unbalance it, drag it by a leg, take its torso in both hands to lift and throw it (into
  a pit, say). Let go gently and it recovers at once; shove or yank as you let go and it staggers or falls. Kill it
  in your hand and you are left holding the body. Zombies are the easiest; knights, death knights and ogres are
  heavier, all of them easier once hurt or in pain; a healthy mini boss barely moves and your hand slips off it.
- **A firm pull fells a light enemy at once**: one quick pull of about 40 cm takes a grunt off its feet, about 50 cm an
  enforcer; a knight needs a long, very sharp yank, and the heavier kinds need hurting first.
  A direct upward lift can also break the stance. A free hand can tug at an armed enemy’s weapon or forearm.
- **They shove you off** (Held Enemies Shove You Off, on; the same page). An enemy you hold that is still on its feet
  after a while (a grunt about 4 seconds, a knight about 3, an ogre or a death knight about 2 and a half, a zombie 6;
  hurt ones later) draws its hands back, then shoves: both your hands lose it and you slide back half a metre, with no
  damage and without your view turning. Your answer: topple it before then, yank it hard (its time starts again), or
  let go while it winds up. One you have pulled to the ground never shoves and stays in your hands.
- **Your hand slips off** a held enemy that got away from it (Held Body Slips Beyond, Slips At Once Beyond, Slip
  Grace): no more pulling at a body metres away.
- **Automatic Mantling** (Advanced Settings > Movement > Climbing, on): push the weapon in your hand down onto the top
  of a ledge near your chest and it holds on by itself; keep pushing and you go up and over, the hand, gun and forearm
  resting on top of the ledge. **Only With Weapons** (on) keeps an empty hand from catching hold by accident: an empty
  hand grips the ledge as before. Only in Water and Strictness tune it. **Climbing Momentum** (on): let go of a ledge
  mid-pull and you keep your pull's speed, so a hard pull slings you up and over.
- **Out of the water by your hands**: nothing lifts you out of a pool by itself any more. Grip the edge and pull, or
  push a weapon down on it; a strong stroke down still lifts you.
- **Swimming, your gear stays on your real belt** (Options > Holster Calibration > Gear Upright Under Water, on): the
  ammo pouch and holsters no longer drift behind you when the drawn body tilts into a swim.
- **Slashes Never Lodge** (Options > Gameplay, on): a slash is no longer taken for a stab that leaves your sword in the
  enemy and tears it from your hand; following through gives a stuck blade back.
- **Teleport** (Options > Comfort, Teleport and Turning): a ghost of your body stands where you will land, the aim
  snaps to the nearest spot with room for you (a wall's foot, the step before a riser, the top of a ledge aimed at
  from below), never beyond a grate you could not pass, and you can aim into a teleporter and be carried through.
- Your body stays under your head on the edge of a stair step, and running, strafing or turning while you look down
  at your legs keeps the full stride. Holsters and pouches are where your hands expect them while you run (Options >
  Player Appearance > Body Lean and Sway in VR, Holsters and Pouches Follow the Sway).
- A magnetic holster's chained weapon comes home from water, lava and slime; the super shotgun no longer breaks open
  when the hand cupping its grip moves away.
- Recording Mode left on (it hides the tips, the wrist hologram and the messages) now shows a reminder in the headset.

- **Pocket lighter** on the hip opposite the flashlight. Grip the case to take it or pass it between hands.
  Flick your wrist, use the holding trigger or tap the trigger near the lid with your other hand. Opening strikes
  a miniature torch flame. It relights torches and lights fuses, grass, hanging moss and webs. It cannot heat metal, ignite enemies
  or crates, or turn nails into lava nails.
- A swipe or soft breath through the microphone moves the flame. A stronger breath, water, holding it upside down
  or covering it fully for about a second puts it out. Bring it closer to your face to blow it out.
  Close and reopen to relight. On flatscreen a fresh ignition attempt strikes the lighter again.
- **Magnetic tethers** follow the flashlight and lighter. Throw either to let it land and rest before returning.
  Both glow and buzz within reach. The return range is twice the pickup range by default.
  The lighter can stay lit in flight and closes on the belt. Choose Chain, Coil or None. Use Holster Setup to move
  the lighter and Flashlight > Lighter to adjust case and flame size, wrist flick and grip.
- Grab props at different angles and near their ends. The second hand eases into place as you take hold.
  Fingers fit around ammo boxes, health pickups and armour. Tiny items keep fingertip grips.
- **Player Marker Size** under Options > HUD, Haptics and Sound adjusts headset arrows, icons, names and distances.
  Another player’s fingertips no longer move your menu pointer. Invalid shoulder measurements no longer hide the arms.
- **Crouch with the stick**: pull the turning stick straight down to crouch and again to stand, standing or seated; running
  fast, the same pull slides. Options > Locomotion and Controls > Crouch Button (Off, Stick Down, Left Click, Right Click).
- **Force Grab Aim** defaults to Finger. Choose Palm to aim with the open palm instead. Increased reach and
  a wider angle make objects on shelves easier to catch.
- A blade stuck in an enemy comes back with your hand for up to 1.25 seconds; thrusts and axe blows stay in more often.
- With OBS running, one tip per session suggests the Spectator Camera.

## Flat-screen play

- **Play on the flat screen when VR fails** (beta 14): the game says why and offers Try VR Again or Play on Flat Screen;
  a flat-screen shortcut with a monitor icon (and `QuakeVR Flat Screen.bat`) starts it directly.
- **Your gun heard from your hand** (beta 14): its shots, reloads and holsters come from the gun you hold, in 3D and
  in the room's reverb, as in VR (not in splitscreen).
- **The tutorial's tips show on a flat screen** (beta 14), at the top of the view and clear of the crosshair.
- **Tapped throws** (beta 14): a tap throws a grenade about 0.4 of its old distance and dynamite about a quarter; a full
  charge is unchanged.
- **Sliding with two guns** (beta 14): the guns tilt with the shoulders and keep their sides of the screen; other players
  see your chest turned.
- **Procedural reloads** (R): the shotgun, super shotgun, nailguns, thunderbolt, launchers, heavy revolver and nail
  pistol are loaded by your hands from the ammo pouch (shells, magazines, rockets at the muzzle, the cylinder); the free
  hand goes straight back to the gun's grip; reloads work running, jumping and sliding; **Reload Speed** scales them.
- **Dual wielding**: two guns reload one after the other (the other holstered just long enough, back to its own hand);
  stuck blades keep their hand; the right mouse button fires the left gun.
- **Weapon wheel and TAB holster menu**: hold 1 or 2 for the wheel (opens after 0.15 s; a tap cycles); **TAB opens the
  holster menu** with your own posed body, level bar, **BACK POUCH**, a grenade in each hand (drag, swap, unload), small
  props' preview, and the off hand's wheel. Number keys: 1 and 2 cycle the hands through the holsters,
  3 swaps, 4 and 5 holster, 6 and 7 drop.
- **Melee** includes reverse-grip guards, flipped-grip poses and attacks. V is the punch key. It also stabs with
  a sword or dagger and thrusts with the Lance or spear. With both hands empty, V delivers an overhead blow.
  **Empty hands jab in turn** along
  the crosshair's ray and cross arms to guard; daggers and axes one-handed (options). Blades **stick** in enemies, the
  hand stays on its arm; fire or the ammo key pulls out, H lets go.
- **Kicks**: a front kick on the middle mouse button, a jump kick in the air and a leg sweep while crouched; kicks and
  shoves push props and stop at walls. A torch held at a nail weapon's muzzle makes lava nails. A **static crosshair**
  option, hidden under a world panel's cursor.
- **Throwing** (B): tap to toss, hold to wind up, cancel with the hand's attack button; the **crosshair shows where a
  throw or a quick grenade lands** and where every melee weapon's blow lands, in both grips.
- **Grab, hold and push** (H): props, ragdolls and gibs with every free hand; big props are dragged or pushed by their
  surface as you walk into them and let go when too steep or too heavy; hands never leave the wrists.
- **Gamepads**: a real default layout (wheel, holster menu, actions), a **stick cursor in the menus** (the d-pad keeps
  discrete navigation), the stick on the wheels, the pad's glyphs.
- **Flat-screen keys** live in Options > Keyboard, Mouse and Controller > Key Setup (a "Quake VR (flat screen)" group, two keys per action, "!" marks
  clashes). New defaults: ammo N, throw B, crouch C and Left Ctrl, 9 dims the gear lights.
- **Visor HUD boot-up** at every level start and respawn: a boot sound, panels fading in with a glitch, a scanline sweep.
- Climbing and swimming: ladders, ropes and poles (W and S climb when you look up or down); crouch slides down; hands
  make the strokes underwater with sounds and bubbles; prone is blocked underwater.
- Zoom aim with guns without iron sights brings the gun to the middle of the screen; aim sway reduction; the gun no
  longer jitters at a wall; the tutorial uses flat wording and your own keys; a pitched view no longer sinks through the
  floor in noclip.
- **Third-person camera and fly camera** behave with weapons lying around; `-window` makes a normal window, `-windowpos`
  places it; no attract-mode demos.
- **A flat player aiming down the sights looks the part** to others and in the third-person camera.
- **Wall jumps** (also in the headset): jump again in the air beside a wall to push off it, up to three an airtime, for
  stamina. **Stomp**: a kick looking almost straight down raises the knee and stamps, with a sound for the material.
- **Kicks**: aimed a little by the camera, a kick on a gun disarms, Quad Damage kicks harder, kicks and shoves throw 60%
  as far with less of your run in it, a second blow on a staggering enemy topples it; the leg sweep swooshes on a miss,
  moves the camera and fells the training dummy; Debug > Show Front Kick Spot.
- **Mantling** with the forearms on the ledge, weapons in the hands, also in first person (on); **rope, pole and chain
  climbing redone** (hand over hand, relaxed wrists, arms in front on monkey bars); a slower crawl that slides, with a
  one-handed weapon joining it; the camera at the body's eye height; the third-person camera follows your ragdoll, has
  angle offsets and F10 toggles it; the underwater view as in VR, without warping the menu; a calmer flashlight bob.
- **A free hand presses wall buttons**: it points at a nearby button with an open palm and walking in presses it; it
  glides along a row of buttons and goes straight back to a two-handed grip. Hands reach over a ledge.
- The flamethrower zooms on right-click.
- **Retired**: Eyes At Body Height (the camera is always at the body's eye height) and the classic flat menus (VR Menu
  Layout on a Flat Screen is always on).
- **Third-person camera stays out.** Standing flush against a wall or on a ladder, turning no longer snaps the camera
  forward to the wall and back.
- **Holsters follow the body.** In flat-screen play the hip holsters ride your thighs as you crouch, and the pouch and chest
  holsters stay on the drawn belt and chest.
- The mouse icons in the bindings reminder panel have a transparent background.
- **Firing out of a reload**: the fire button still cancels a procedural reload at once, but the shot waits until the
  gun is back on aim, so it no longer goes off in the wrong direction.
- Crouching and looking straight up no longer puts your own torso over the whole view; the body no longer sinks into
  the cracks between planks.
- **The game's window stays smooth in VR when another program takes the focus** (a notification, OBS, the chat), so a
  recording of it does too. If your graphics driver limits background windows, only the window slows down, never the
  headset, and the Recording page says what to change. **Window Frame Rate When Not Focused** (Options > Display and
  Graphics): Automatic by default, Same as When Focused (on a flat screen too), or Always Reduced.

- **L** draws and opens the lighter in a free hand, preferring the left. Press it again to stow.
  **3** swaps hands. The holster menu and wheel recognise the lighter and return it to the belt when dropped
  or replaced. Change Lighter Key under Flashlight > Lighter.
- With dynamite in the other hand, tap that hand’s attack button to bring the lighter to the fuse.
  Hold attack to wind up and release to throw. Holding through ignition works too.
- An idle drill backs away from the wall. A shot interrupting a procedural reload waits until the weapon
  returns to the crosshair. Changing map during a reload no longer triggers the reported crash.
- **Only the parry key parries**: holding a weapon in a blow's way no longer counts.
- The quick shove recovers fast and interrupts; the front kick hits harder and takes longer. Dragging something heavy slows
  you down (Heavy Drag Slowdown). Wall buttons are pressed with an open palm and a straight thumb.

## Weapons and reloads

- **The burst rifle** (beta 14): a new sound, a 7.62 mm rifle recorded beside the shooter, short and dry, with the
  gunfire layers (thump, action, room); 7 damage a round in your hands (21 a burst), the grunts' unchanged.
- **Touch takes them** (beta 14; Advanced Settings > Carrying and Throwing > Carrying > Weapons and Keys): walking over a
  map's floating weapon puts it in a free hand; with both hands full nothing happens. The default still asks for a grab.
- **Bayonets and attachments**: a socket bayonet (and your dagger, "Daggers as Bayonets") mounts on the shotgun, super
  shotgun, nailguns, launchers, thunderbolt, Plasma Gun, burst and laser rifles and the revolver, each on its own mount
  (Weapon Offsets > Attachments). A gun stuck by its bayonet fires as in the hand (flash, sparks, animated barrels), a
  stuck super shotgun breaks open in place, the other hand loads it; thrown or dropped guns land on the bayonet. Holstered
  and other players' guns show theirs. Flat: the Attach key slides it on; V thrusts the gun with both hands.
- **A spear**: steel head, no ammo, shared poles with the Crystal Lance; its point stabs and sticks, its edges cut, its
  shaft knocks and sweeps legs; thrown it flies point first. In the firing range, the toolgun, and `weapon_spear` for
  mappers; the campaigns don't place it.
- **Dwell's Crystal Lance**: a two-handed lance (slide your other hand along its pole), charged shot with sparks, hum and
  buzz, lightning-gun hits, cord to a cell in the pouch (Cell Cords); **Rotary Shotgun**: a gauntlet with four barrels
  that spin, shells loaded by hand at its port; both stay yours through saves, holsters and multiplayer.
- **Nail pistol lava nails**: a button on its inner side (N on flat) switches to lava nails (glowing cracks and vents),
  with a lava magazine; with immersive reloading the pouch splits into plain and lava halves and the **magazine you seat
  sets the ammo** (nailgun, super nailgun, thunderbolt, nail pistol, launchers loaded at the muzzle; no mixed loads).
- **Iron sights' front post** in its own colour (Colours > Front Sight Hue Shift).
- **Haste speeds every gun**, with full auto on the nail pistol, revolver and flare gun (Haste: Full Auto).
- **The super nailgun's barrels spin up and coast down**, its muzzle flash comes from the firing barrel only.
- **Blades**: reverse-grip throws settle point first; stuck blades in props; cuts follow each blade's drawn shape; thrown
  axes whose blow takes a head off fall.
- **Shotgun shells fly 30% faster** in Arcane Dimensions and Quoth.
- **Being disarmed is predictable** (still off by default): two jolts on a hand within three seconds knock the weapon out,
  the first warns you.
- **Reload Studio** (Debug): keyframes per gun, locks draw the gun open, an orbit camera, gun gizmo and pose paste
  (see Mod and tool support).
- **Revolver spin**: a wrist flick twirls the revolver round the trigger finger, the hand open while it spins; the
  nail pistol and the flare gun spin too; up flicks as easy as down flicks.
- **Blades**: a carried blade strikes as a blade in VR; a blade carried by momentum (a fall, a rope swing) hits as a
  swing of that speed; the loose bayonet is a makeshift dagger and sticks when thrown. Hot barrels quench in water.
- **Heat a bayonet in a wall torch** before or after fitting it. The blade glows independently of the gun and
  a hot stab can set an enemy on fire. A nailgun barrel dipped in water hisses and cools. Firing with the
  muzzle submerged prevents the barrel heating up.
- **Guns on the ground still work.** Spin an open revolver cylinder, push it shut or press the ejector rod
  while the gun lies on a surface. You can also seat a magazine in a gun lying on a table.
- **The drill**: a huge two-handed drill that bores through the destructible world (see Experimental) and cuts what
  it touches as the chainsaw does. Three lie on the bench in the Destruction Yard; the toolgun spawns one (Weapons >
  Drill). Hold its bit on a wall: sparks from metal, dust and chips from stone and wood, smoke, a shaking drill,
  buzzing controllers, its own recorded sounds straining as it bites, and a bit that heats up and glows. On a flat
  screen it bores at the crosshair.
- **One way to carry weapons**: the Quick Slots weapon mode is retired; the holsters are the one mode.

- **Dynamite** comes as throwable single sticks and bundles under Toolgun > Explosives and on the rear bench
  in the Destruction Yard. A force grab seats the prop upright. The braided fuse hangs, bends against your fingers
  and shortens with an initial sizzle, a hiss, sparks, smoke and a glowing tip. Fire can catch it held or loose.
  Defaults are four seconds for a stick and six for a bundle. Water puts it out with the remaining length intact.
  Shots and nearby explosions can also set it off. A bundle opens a larger hole.
- **Basic shotgun** fires six pellets at five damage each every 0.625 seconds by default, keeping nominal damage
  at 48 per second. It has more kick and a new report. Basic shotgun enemies fire more slowly too. The double barrel
  and nailgun also sound stronger.
- Weapon nails in every campaign and projectile pellets in AD and Quoth move 35% faster. Laser rifle, laser cannon, AD plasma
  rifle and crossbow shots travel 20% faster. Map traps and the player’s AD plasma gun keep their speeds.
  Rockets need more clearance through narrow openings.
- Stronger recoil for the two lasers, AD rocket launcher, Defender and crossbow. The lasers, Defender and enemy
  plasma rifles throw sparks. The Crystal Lance trembles as it charges, with new charge and release sounds.
  Flipping a pouch-fed Lance keeps its cells in place.
- A fuelled chainsaw or drill starts within three valid pulls. The drill and multi-grenade launcher have separate
  grip adjustments. Flamethrower and poison sprayer tanks match the loose props on players and enemies.
- **One-use weapons have an amber screen** (the burst rifle, the laser rifle, the flare gun, the chainsaw, the drill and
  Arcane Dimensions' enemy guns): rounds, or fuel in percent, and a red X when spent. A spent one crackles, arcs and smokes
  at each pull of the trigger; an empty chainsaw or drill lets its starter handle hang from the cord.

## Enemies, armed humanoids and ragdolls

- **Armoured beasts** (Combat > Armed Grunts > Armour > Armoured Beasts, on): rottweilers (barding, chanfron, spiked
  collar), ogres (cuirass, crowned helmet, pauldrons, bracers, tassets, shin plates), scrags (cuirass, mask-helmet, tail
  segments) and fiends (back plates, helmet, thigh plates) spawn armoured by the humanoids' rules; every piece takes
  hits, cracks and falls off on its own, fits the body as drawn (also leaping and shoved), with leather between plates;
  the toolgun's Monsters page dresses them. Their time to kill was tuned.
- **Elites**: an enemy attribute with its own look: gold dye pulsing, a gold rim glow and gold-trimmed plates; they fire
  faster, reload 1.5x quicker, react quicker, aim sharper, are more aggressive, run 1.25x, swing quicker, have 1.5x health and flinch less;
  shoves floor them less and they get up sooner. Set from the toolgun's Armed Humanoid page, the **All Elites** mutator,
  the Survival Arena (from wave 4), or Elites in Hard and Nightmare (on by default: about 15% of the armed humanoids a map
  spawns on Hard and Nightmare).
- **Dazzle**: shine the flashlight straight at an armed humanoid's eyes: it puts a forearm across them (every kind, dual
  wielders too) and shoots worse; in multiplayer it follows.
- **Fire While Down** is on by default. Armed enemies can roll and turn towards you on the ground, or twist to
  aim at the player holding them. Hands and compact guns resist clipping into the torso, hips and legs. The enemy
  checks the barrel and shot path for its own body before firing. The shapes are approximate, so some overlap remains.
- **Ragdolls knock living monsters down only when it convinces**: thrown or swung bodies with small forces no longer floor
  them; a monster shoved into a wall slumps; a shove never makes an enemy bleed from every limb.
- **The alarm spreads**: a monster you hurt or kill unseen cries out; those within earshot come to look (Stealth AI >
  Cries Heard). Monsters in ambush keep Quake's meaning.
- **They hear the fight**: enemies react to your shots in their room and join an ally they see fighting; they step off
  lifts at the bottom; their bullets leave their muzzles. The start map's crucified zombies fall off their walls when
  shot or hit.
- **Lighter chasers**: monsters chasing an unreachable foe share one path search.
- **Monsters keep clear of raised lift shafts and hurting fields**; no longer stuck at low doorways; armed humanoids'
  guns aim at a leaning player's visible parts (a cover advantage); monster fire meets your drawn body in single player.
- **Armed humanoids wear their weapon's colour** (rocket red, lightning blue, flame orange, poison green); Arcane
  Dimensions' and Quoth's soldiers are armed humanoids in their own looks; Dwell's monsters fight in its maps.
- **Armour on you** keeps its plates; armour dye and the armour skins are muted and grittier, tiers still told apart.
- **Ledge grabs.** Monsters can catch the lip and pull themselves back up. You can now knock one hand loose
  with a shot, a blow or a stomp. They hang from the other hand until they recover or lose that grip too.
- **Dropped weapons.** An armed enemy that fires its weapon dry with no spare ammunition discards it.
  Enemies who saw it happen also ignore the empty gun. Reload it and they'll take it again. A gun dropped
  with alternate ammunition keeps that load when it changes hands.
- **Downed gunmen fire every gun**, sooner, reload lying, roll and swivel to aim, aim the gun (not the forearm); **Gun
  Collides With Owner** (on); the expansions' explosive boxes are loose props; lifts wait for a monster under them; the
  dazzle pose only while upright.
- **Hearing**: gunfire at e1m1's bridge no longer wakes most of the map (the same room and round a corner still do).
- **Procedural deaths**: holding the wound, stumbling the last hit's way, flailing falls, twitches, burning and poison
  deaths. A dying gunner with a loaded weapon can squeeze off one to four last shots. A sudden death such as
  a headshot makes them drop it immediately. Monsters sent flying tumble. Staggered humanoids fight for balance.
- **Armed humanoids**: a more natural arm solve, alternative ammo (lava nails, multi rockets and grenades, plasma), no
  more disarming themselves with their own shots; Quake's grunt and enforcer look at you as they fire. The enforcer's
  backpack and fuel tank are worn for real; the flamethrower, poison sprayer, rocket and grenade launchers, AD's plasma
  guns and Defender's shotgun are models of their own. AD's knights throw AD's heads.
- **Melee blows you can read**: a knight's, death knight's or armed grunt's swing with a sword, an axe or a hammer
  shows its direction in the wind-up. The blade is drawn back to that side (overhead, the right shoulder, the right
  hip, low on the left), the torso and shoulders turn with it, and it holds still for a moment before the strike.
  Swords, axes and hammers each have their own timing. The chainsaw, punches, shoves and the bayonet thrust are as
  before. This is the only swing now: the old, faster one is gone.
- **Difficulty shortens the warning, not the blow**: the wind-up, its pause and the recovery of every enemy melee
  attack last 1.15 times as long on Easy, 0.85 on Hard and 0.7 on Nightmare; the strike keeps its speed.
- **Straight swings**: an enemy's sword or axe travels the straight way from one posed moment of a blow to the next,
  as one rigid thing, instead of curving and wobbling between them: an overhead blow comes down in one plane.
- **Steady hands on the run**: the hands and blades of sword and axe grunts, knights, enforcers and AD's death guard
  no longer shake or hop as they run at you.
- **Held enemies** wake when grabbed, turn towards you and grunt as they struggle. Armed enemies
  can occasionally panic-fire. Their hands and weapons resist sinking into their own bodies during a lift.
- AD's fishing ogre sits on its ledge again, and AD's ceiling spiders stay on their ceilings.
- An armed humanoid infected with a dog turns into a living dog when it dies (AD's crossbow knight too), and drops its gun as
  it turns; a knocked-down enemy's gun stays out of its own body.

## Movement and physics

- **Walking out of craters** (beta 14): slopes a blast carved are walkable up to 63 degrees and their small steps
  climbable, so you don't slide back in; the maps' own slopes and the walls of deep, stacked holes are unchanged.
- **Ropes and chains** hang in maps and swing; in VR grip one with either hand and climb hand over hand, your weight
  swings it; **poles** climb the same; a rope strung between two points is a **monkey traverse**. Spawn them with the
  toolgun (Props > Ropes). Flat: walk into one, look up or down and hold forward; crouch slides down. Everyone sees the
  same rope; two can share a pole; chains stop shots with sparks. Try the `vrropes` map.
- **No slipping through grates, bars, pillars or beside lifts**: invisible blockers close the gaps Quake's own box never
  fit (Movement > Player Hitbox > Close Gaps Quake's Box Never Fit, with limits and Rebuild Gap Blockers Now); opened bar
  gates take theirs along.
- **Riding a lift**: your eye and the monsters on it ride smoothly (`vr_view_lift_follow`).
- **Noclip flies where you look.** **Box3D** physics updated: ledge climbs finish on the top, fast grabs hold.
- **A dragged prop or body passes your hull** (pushed for real); a heavy prop lets go when too heavy for your pace.
- **Quoth's and AD's ladders** have rungs for your hands.
- **Chains and ropes no longer bunch up**: a chain's links are drawn where its physics has them, ropes keep their
  spacing, no snap when a rope swings clear of a brace. Ropes and chains bend round the world's edges while climbed;
  everything physical pushes them; blades cut them (experimental, on); cut ends look cut.
- Jumping off a rope, ladders out of water, mantling after a wall jump, a two-handed weapon's helping hand onto the
  hold and back (**Climbing Needs A Free Hand**, on); the VR Tarzan swing keeps its momentum.
- **Wall jumps** puff dust and sound; off an enemy it reacts, off a crate it is pushed.
- Footprints follow your feet when you crouch. Hands and held objects rustle the grass. Only a spear’s
  tip cuts it, and clippings can fall off ledges onto lower ground.
- **Slides crush the grass**, yours and other players' in multiplayer, leaving a body-wide trail that stays down.

- Walking and prediction handle shallow seams between sloped brushes more reliably, including the terrain in the hub.

## Gore, effects and sound

- **Dynamic blood** pools, runs down walls, branches over ledges and collects in the grooves of textured stone.
  Fresh blood loses its shine as it dries. Bodies, props, feet and hands leave smears. Tune the flow, smearing,
  sheen and impact mist in **Advanced Settings > Gore > Dynamic Blood**. These effects default to on for PC
  and off for standalone Quest.
- **Crushed by Doors** lets doors, lifts and crushers sever a trapped limb or crush a ragdoll's torso.
- **Tear Limbs Off** (Advanced Settings > Combat > Holding Enemies) requires Limb Gore and defaults to Off.
  Pull sharply with one hand or grip two different parts and pull apart. Brace the torso to take the whole
  arm, or grip either side of the elbow to take the forearm. A successful tear kills the enemy, even a zombie.
  The middle setting lets you do this to zombies and mummies without a power-up. Grunts, enforcers and
  knights and ogres require Quad Damage or Berserk under the standard group rules. Always waives that requirement
  for eligible groups.

- **Your guns over the monsters again** (beta 14): the mix ran about 8.6 dB hotter than Quake's and the limiter
  squeezed your own shots hardest; it is back at Quake's level, with every sound in one of 15 categories at its own
  loudness (your guns +4 dB, enemy fire and explosions +3, ambience -3.5). The world is quieter: raise the volume a little.
- **Lightning and thunder** (beta 14), set map by map: the sky flickers, the open ground, wet stone and water light up,
  bolts far off; thunder cracks near and rumbles far, muffled under a roof. Options > Display and Graphics > Lightning
  Flashes (Full, Soft, Off); never more than three flashes a second.
- **Pines that move and burn** (beta 14, the hub): boughs swing when pushed, lose needles to blades and shots, burn
  patch by patch with smoke; a burning pine lights the ground (the nearest casts shadows). Flames under the open sky
  lean in the wind.
- **Computer screens shatter** (beta 14) like the lamps: the whole glass, dark and cracked, shards, sound and sparks.
- **Level changes fade** (beta 14, single player): exits, secret exits, episode gates and the hub's buttons go through
  black with the portal's rim and sound; the portal plays Quake's own teleport sound, heard whole over the load.
- Blood: other players bleed as you do; a hit player's copy carries its wound; **Thinner Blood Nearer** (off) thins
  blood near your eyes (Standalone).
- **Bloom** no longer spreads black or coloured blocks from one bright pixel.
- **Gun sounds**: your own shots crisp over reverb; super nailgun motor whirr; a weapon wheel makes no menu sound.
- **Discord status** shows the campaign, map, mode and wave (Menu Settings > Discord Status; on).
- **Ambient life** (Options > Display and Graphics > Ambient, each Off / Low / Medium / High): **grass** on grassy and
  mossy floors in Quake's blocky style (wind, crushed under bodies, bent by your hands, rustles, lit and shadowed; on
  by default on PC, off on Quest), **hanging moss and roots**, **cobwebs**, **flies** round corpses, flickering **embers**,
  **drips**; **steam** off by default.
- **Light shafts rebuilt** as a baked sun volume: one sun per map lights the air under every sky opening, soft beams
  widening past the hole, dust motes in the lit air and your torch's beam (off on the Quest).
- **Cut and burn**: blades cut grass (clippings fall), moss and cobwebs; any weapon or shot tears a web; fire burns
  grass, moss and webs and the burn stays; kept in saved games. Climbing ropes, chains and poles cast shadows.
- **Fire you can watch**: burning grass no longer turns one flat orange. The fire leaves the middle of the blast with
  an uneven front; each blade catches at its own moment, burns from the tip down, shrivels, chars and leaves dying
  embers. **Hanging moss and cobwebs burn the same way**: strands glow along their length (easy to see from across a
  room), shrivel and turn black. All three crackle and smoke, a big patch louder. A wall torch in your hand, a rocket
  or any explosion sets them alight, and every player sees the same fire at the same moment. Options > Display and
  Graphics > Burning Glow (0: no fire drawn, the burn shows at once), Burning Smoke and Burning Smoke Size.
- Cobwebs are drawn sharper, none stretched; grass no longer pokes up through floors, bridges or walls built over
  turf; no light cones hang in mid-air in E1M5.
- **Underwater guns.** No overheated or muzzle smoke under water; shots leave a trail of bubbles instead.
- **Sound touch-ups.** A recorded push-button for the flashlight, a new clamp attach and magazine insert, deeper footsteps.

- Grass and moss follow changes of direction more smoothly. Hands and props must reach the blades, and feet
  flatten a smaller patch. Explosions bend the grass outwards in a wave. Ground blasts trade some of the original
  particles for sparks and drifting dust.
- **Rain, wet ground and wind** on the hub (and on any map given them): drops, splashes and rings that stop at roofs,
  puddles that follow each texture's relief, reflections of torches and the moon, and gusts that bend grass, moss, dust,
  rain and pine branches. You get wet and dry again, and rain washes the blood off you.
- **Weather Effects** in Options > Display and Graphics defaults to **Authored + Random**. Maps without their
  own weather use the run seed. Choose Authored Only, Always Random or Off. Players share the weather roll.
- **Shootable lamps** (on; Advanced Settings > World > Shootable Lights): bullets, nails, lightning, blasts, blades and
  thrown objects break the lamps in the maps' textures. Saved, and the same for everyone in multiplayer. Buttons never break.

## Performance

The figures below come from earlier 1.2 betas on the previous renderer. For newer builds see the
[Vulkan measurements](vulkan/SPEED.md). Flat-screen figures don't predict headset frame rates.

- **Your body draws 62% fewer triangles** (about a quarter less GPU time) in VR and flat, looking the same.
- **Crowded maps run lighter**: armed grunts you can't see cost far less (Dwell's d2m8, 250 grunts, about half); far,
  unseen ones think every fourth frame; melee against a crowd checks weapon strikes about a tenth cheaper; shared
  path searches (a chase's search time down by about three quarters in hip1m1); worn packs' placement 2.5 to 3 times
  faster; the holster menu's body and the beasts' armour cost less.
- **Loading**: a loading panel names each slow step with a bar (flat and VR); the release ships a read-only cache of
  the start maps' collision, light grids and navmeshes (the same files on any PC), collision trees are built after the
  first frame where possible, and Setup builds the rest at install time: the hub's first load on a PC went from 17.4 s
  to about 6 s in testing. Quest 3 load time depends on how much Setup prepared before the first visit.
- **Relighting about twice as fast** (a shipped build of ericw-tools' `light` with Bounced Light on): e1m1 4 s instead
  of 8, e3m5 8.5 s instead of 21, ad_mountain 50 s instead of 95 to 113, the installer's relight of Quake and the
  mission packs 6 minutes instead of 9, the look unchanged.
- **About twice as fast again in beta 12**, with the same result: on our test PC e1m1 went from 2.3 s to 1.4, e3m5 from 6.8
  to 2.7 and ad_mountain from 44 to 18.
- **Beta 11 against a build of 19 December**, on one PC in 14 test scenes, typical time per frame: 12.5 to 11.3 ms in a mixed
  scene, 5.7 to 5.0 with 500 props, 6.6 to 6.0 with 32 ragdolls, 6.4 to 5.9 in heavy gore, 5.0 to 4.5 with dense particles.
  A cratered scene did not change. Worse there: the slowest frame of a 48-monster fight, 19 to 48 ms against 9 to 11; its
  cause has since been changed, the full comparison not repeated. Taken before the hub's weather; not a headset or a Quest.
- **Fewer stutters in beta 13.** Longest pause in a frame (RTX 4090, 3440x1440, DLAA, flat screen): a light going out beside 40
  craters 12.6 to 0.3 ms, a crater's first step 1.6 to 0.4, the lights' shadows after a blast 1.1 to 0.2. Slowest frame in the
  hub: changing the campaign 11.8 to 7.0 ms, the first switch to Arena Mode 11.5 to 7.6. With DLSS on a flat screen the
  graphics card works about 0.2 ms less a frame; with Frame Generation the hub runs 175.1 real frames a second instead of
  170.5, and a short slow stretch no longer holds back the frames after it. A PC headset was not measured.
- **Beta 14 on the PC**: DLSS Frame Generation at the monitor's own rate gives its real frames more evenly (on a 359 Hz
  monitor the typical delay from a frame's start to its image 14.1 to 11.1 ms in e1m1); the hub's map has about a sixth
  fewer world triangles and draws a quarter to a half fewer in the views checked; its menu panels redraw only when they
  change; a flooding crater's water costs the main thread less.
- **PC frame times** were checked against the 11-27 baseline after the new features: no regression beyond noise
  (the dazzle costs about 0.03 ms, 32 lying guns' mounts 0.055 ms).
- **Quest 3** (Standalone, 72 Hz): the hub holds a steady 72 with 0 to 4 of 216 frames missed; e1m1, the arena and the
  other start maps are paced by the runtime; the largest hip1m1 fights still miss refreshes (about 4% of frames). Big
  Arcane Dimensions fights run about twice as fast as in beta 6 (the server updates only what moves or thinks, cheaper
  decals, shared model buffers, at most 2 catch-up ticks a frame); close-up gore no longer stutters on a sound start.
  **SpaceWarp** (Options > Scaling, off by default, Quest) lets the runtime halve the rate and fill in frames.
- Shadow maps drawn once a frame for each player instead of once per view; splitscreen poses each armed humanoid
  once for every seat; dynamic light uploads packed tight.
- Fewer draw calls, faster texture uploads and reusing buffers for permanent decals reduced hitches in large
  fights. Each splitscreen player has independent map-light shadows. The server spends less time on each tick.

## Quest standalone

- **Quake VR runs on the Meta Quest itself**, installed by Setup (Install on: Meta Quest, adb fetched for you), started
  from Library > Unknown Sources. Setup copies your Quake
  files, expansions, HD textures and the mods it installed, and never deletes anything on the headset.
- **Standalone graphics presets** adapt resolution and effects to the headset. They limit particles, marks and
  gibs, keeping the flashlight usable on unlit walls. See Options > Graphics Presets for the refresh targets.
- **Quest Foveation** can shade the edges at lower resolution. High (Top) keeps more detail below centre.
  Performance keeps the centre sharp on Quest 3 and 3S. Dynamic foveation reduces the effect when
  there's time to spare. The menu stays at native resolution as the game changes scale.
- **Music**: Ogg soundtracks and the expansions' own tracks; Dimension of the Past and of the Machine start (Setup copies
  the rerelease's language data).
- **Stable**: crashes with Foveation off, old PC configs, the VR view's start and entering the hub are fixed; closing the
  app no longer leaves the next launch loading; the app is named Quake VR: UNLEASHED and signed with Quake VR's own
  release key (a Quest cannot update from a differently signed build: beta 1 and 2 players uninstall once, saves backed up).
- The Quest cannot relight maps: Setup copies the maps your PC relit.
- The room's reverb at half the mix's rate: about 1 ms a frame less in big open maps.
- The **Quest 3 (90 Hz)** graphics preset requests 90 Hz. The 72 Hz preset switches back. Quest uses 24 spatial
  voices, 36 Hz torch and dynamic lightmap updates, and foveated depth in single-pass rendering.
- **An interrupted first start can no longer stop the next one** (beta 12): damaged cache files are found and made again.
- **The hub at 90 Hz** (beta 14, Quest 3 (90 Hz) level as installed, warm): 90 frames a second at the start, the gate,
  the pier, the range, among the trees and in the hut; the hills 83.5 to 85; the bridge looking along the valley about 79
  (72 at 72 Hz). **Foveation Off** with dynamic resolution no longer drops the rate (hills: 56 to 72 at 72 Hz, 64 to 73-77
  at 90 Hz). **Fewer hitches**: the first blast in a grove (main thread 20.6 to 16.7-18.7 ms), the first break of several
  screens at once (32.6-37.6 to 19.2-22.0 ms), standing in fire (GPU spikes every 6 s: 27-35 to 3-6, and smaller).
- A guide to [installing by hand](../INSTALL.md), without Setup.

## Graphics

- **Eye-tracked foveation** follows your gaze on supported headsets when the runtime supplies eye tracking
  and the GPU supports shading rates. See Options > Display and Graphics > Eye-Tracked Foveation.
- **Arcane Dimensions' surface relief for Dwell and Quoth**, made by the installer on your PC from your copies
  ("Make reliefs for Dwell and Quoth"; Setup's Make reliefs only).
- **Earlier OpenGL betas** fixed startup on Intel HD 630 and Iris Plus. For builds after beta 15,
  check Vulkan 1.3 support on your graphics card and driver.
- Standalone and the other presets (Graphics Presets page) put back what they changed when you pick another.
- Gear lights dim (9 flat, the wrist's side button in the headset); the elite's rim glow lights dark rooms.
- **NVIDIA DLSS** (DLAA to Ultra Performance), **DLSS Frame Generation** (2x to 4x) and **NVIDIA Reflex** (On, On +
  Boost) on supported flat-screen configurations. DLSS works per splitscreen tile. Frame Generation requires
  compatible hardware and does not generate headset frames.
- **HDR output on a flat screen** (Options > Display and Graphics > HDR Output, Auto by default) needs Windows
  HDR, Tone Mapping and a supported display format. Lights, fire and the flashlight can exceed paper white
  while the HUD and menus keep their usual brightness. HDR Paper White and HDR Peak Brightness fit the picture
  to your screen. HDR works with DLSS Frame Generation.

## Menus, controls and quality of life

- **Where do you want to play?** (beta 14): started without a VR or flat-screen shortcut, the game asks on a bright page
  of its own (VR after 15 s, the countdown stops when you touch anything); Remember My Choice, then Options > Start Game
  In. SteamVR is started when it is your runtime, with a panel to stop the wait; presses during it don't leak into the
  game. No Remastered or Original question: the game uses Setup's Quake folder.
- **Fewer files** (beta 14): no Visual C++ runtime needed for the game; curl, zlib and the music decoders are inside it.
  The Map Library's index, add-on list and update feed download compressed (a page of 200 maps 1.8 MB instead of 5.3).
- **Controller Bindings** (Options > Locomotion and Controls, or Key Setup): your controller detected, its
  picture with every button labelled by its binding, drag to swap, click for a list of every action; the same for pads.
- **Flat-screen keys** in Options > Keyboard, Mouse and Controller > Key Setup; the old Flat Keys page is gone.
- **Multiplayer menu** goes straight to Join and Host (no IPX / TCP/IP).
- **Launch options renamed**: `-hidemirror`, `-unattended`, `+vr_backend mock` (old names work until 1.3 and say so).
- **Search filter** (development builds) Both / Cvars / Tunables; the hub's lecterns in Select Campaign's order.
- **Advanced Settings > Headset > Create Bug Report** zips logs and crash data. The startup trace names slow steps.
- **Tutorial**: three new lessons (12 Blades, 13 Bash and Bat, 14 Ropes); the arena is lesson 15 with a checkpoint at
  its door; tips on disarming and bullet time.
- **Run Setup**: the melee row offers Axe, Dagger, Spear or Nothing; the All Elites mutator joins the list.
- **Toolgun**: Armed Humanoid page has Elite, AD kinds with pictures, beasts dressed in armour, ropes and poles (also
  between two points), ladders, a Crucified Zombie, a 5x3 panel; **Permanent** entities are saved with the map; Arcane
  Dimensions' fires in any game.
- **One Options menu** (VR settings and Ironwail's options merged, the other mode's rows hidden), a filter box on every
  settings page, one floating keyboard for every text field, a drop-down console with buttons. The tutorial always
  plays on Easy with the basic run setup.
- **Main menu** in folding sections (Resume Playing, First Steps, Single Player, Multiplayer, Settings & Custom
  Content), every row in the big Quake letters, Quit under Settings.
- **The VR menu layout on every flat screen**: the classic flat menus are gone.
- **A filter panel on every list**, in one place, matching near misses; a **searchable map picker** for Splitscreen and
  Multiplayer > Host a Game.
- **Colours**: one row each, with a swatch and "H 40, S 0.25, L 0.45"; Enter, A or a click opens an HSL colour picker.
- Options: Grass one Off / Low / Medium / High row, an Ambient group, Visor Panel Size greyed unless the visor HUD is on,
  one Player Markers choice, desktop rows to Advanced Settings. Texts naming a control show its button's icon.
- **Update highlights on the main menu**: a panel with a card for each of this version's big additions (the
  destructible world, the readable melee attacks, ropes and chains), each with a TRY IT OUT button that starts a scene
  made for it and puts your own settings back when you leave; under them a short list of what else is new and a FULL
  PATCH NOTES button that opens this page. Its X closes it until the next start.
- **Melee Practice room** (the melee card's scene): a plain hall with a rack of every melee weapon and a panel on a
  post. Pick the enemy (Grunt, Enforcer, Knight, Death Knight, Arcane Dimensions' Death Guard and Crossbow Knight) and
  its weapon, or tick Random, and press Spawn: one enemy at a time, only when you ask.
- **Destruction Yard** (the destruction card's scene): see Experimental.
- **Run Setup**: **Promote Humanoids** (Off, Rare, Common, Extreme): a map's grunt may become an enforcer, a knight or
  a death knight, likelier on harder difficulties, keeping the gun it spawned with; **Destruction** (Off, Normal,
  Unrestricted) under World; a roomier Next Run panel.
- **The hub's hut panels** are Moving and Turning, Graphics Quality, Body and Immersion and Advanced Graphics, each
  showing only the rows of the mode you play in (headset or flat screen). Advanced Graphics has Ambient Light, Light Contrast
  and Weather Effects.
- **Tutorial** teaches jumping, mantling over a fence and climbing in order. New short steps cover crouching,
  holsters, one-use weapons, the flashlight, chainsaw, kicks and stomps.
- At the developer menu detail (Menu Detail at the foot of a page) every row grows a record dot: a voice note tagged with its
  page and entry.
- **The hub, rebuilt in beta 12**: carved and burnt lettering, stone campaign buttons that stay pressed, a ray of light on
  the chosen pillar, Arena Mode chosen like a campaign, and a portal that shows where it leads (made by Setup, or by
  Relighting > Make Every Campaign's Picture; the Quest keeps the shimmer).
- **Window Frame Rate When Not Focused** is Automatic: the desktop window stays smooth during VR play when another window is
  in front. Under a graphics driver's background limit only the window slows down.
- The flashlight starts switched off on every new level.

## Mod and tool support

- **The game code is built into the engine** (C++): Quake VR no longer has a QuakeC interpreter, so a mod with its own
  progs.dat stops with a message. Arcane Dimensions, Quoth and Dwell are unaffected.
- **Dwell (experimental)**: Select Campaign > Dwell and Copper maps from the Map Library (such as Underdark Overbright);
  its monsters, weapons, powerups and music; Haste, Berserk and Wetsuit timers on the wrist and tinted screen.
- **Quoth (experimental)**: Quoth 2.2's maps and Quoth custom maps under AD's rules (needs AD); kellbase's energy field
  shows and monsters avoid it.
- **Arcane Dimensions**: soldiers and knights as armed humanoids in their own looks (death guard, crossbow knight with
  their own poses and grips), Plasma Gun beam fixed, wrist page follows the server's game.
- **Studios** (Debug > Tools, for modders and tuners): Armour Studio (3D gizmo, beasts and AD knights), Reload Studio,
  Pose and Rig Studio (the flashlight dazzle's shield is its Dazzle Shield pose), Texture Studio painting what you aim at.
- **[Death Studio](DEATHSTUDIO.md)** on the flat screen lets you stage and tune active ragdoll deaths in the
  test hall. The [motion recorder](MOTIONS.md) saves labelled VR movement data for replay and diagnosis.
  Texture Studio also has a Player Body page.
- **Rig Studio, for whoever poses the armed humanoids** (Advanced Settings > Debug > Views > Rig Studio (Flat Screen)):
  - the enemy swings' keys are data posed in the studio with the same handles as every other pose, and Add Key at
    Playhead adds a key where the weapon is;
  - Sword, Axe and Hammer are three pose classes of their own (they were One-Handed Melee), the guard part of the
    Ready key: what you place is what you get;
  - Off-Hand Grip picks which two-handed hotspot of a weapon a humanoid's off hand takes, per humanoid and weapon
    or for one pose only; the game's humanoids then hold it so, in saves and for other players too;
  - a Copy Pose window copies a pose, a class or a strike between weapon classes and between humanoids, whole or
    only an arm, the torso or the off hand (Window > Copy Pose), with a preview of the source beside the targets;
  - Window > Problems lists poses whose hands cannot reach, each row naming its cause and its button (Fix, Use grip),
    with Scan This Humanoid, a progress bar and Stop.
- **Texture Tweaks** (Advanced Settings > Debug > Texture Tweaks (Flat Screen)): pick the texture under the crosshair
  or from a searchable list with pictures; set its Look (Brightness, Contrast, Saturation, Relief), its Destruction
  material and multipliers, its Grass and Moss; Copy and Paste, Edit the Whole Family for related textures, Undo and
  Redo.
- **Linux**: a plain tarball beside the Flatpak (`./quakevr.sh`, `--flat`).
- **Installer**: Quest page, Dwell, Quoth, reliefs, collision prepared at install time, never installs an older
  QuakeVR.zip beside it.
- **Linux**: the Flatpak and tarball build again. The Windows build is CMake + Ninja (`qvr.ps1`), no Visual Studio
  solution; a faster start (DLSS starts in the background, the hub's first frame sooner).

- **Windows Setup** shows the device, model, elapsed time and output folder while making texture reliefs.
  A DirectML failure, crash or timeout retries on CPU. The limits are 60 seconds for initialisation and five minutes
  per texture. CPU failure skips the remaining optional reliefs with a warning and keeps completed work.
  Cancellation skips the retry. Make reliefs only and the command-line installer share the same recovery.
- **Weather Studio** (`vr_weatherstudio`, flat screen): a map's rain, wet ground, wind and gusts, live and saved for that map.
- **Texture Tweaks** also sets which textures are shootable lamps, their strength and how wet they get; Paint Lamps marks the
  texels that glow.
- **Setup keeps your saves** when it reinstalls (settings, saves, maps and other personal files are separate choices, none
  ticked), restores its own backups, and imports settings, saves and maps from another installation on the same PC.

## Fixes

- Fixed: a crash when a map loaded in VR with a centre message up; frozen grunts at low doorways; arms stuck and guns
  floating on maps with over 64 armed humanoids; a monster pressed into a wall by a shove; an unarmed grunt waiting for a
  weapon lying in the floor; thrown props jumping at joining players; a Quest client dropped with "overflow".
- Fixed: Dwell's Crystal Lance and map pickups, its Sculptor trapping you, runes, the Kamikaze and music; Telefrags only
  strike the living; a dead player's dagger dropping as a sword; coop-only campaigns started in deathmatch.
- Fixed: a thrown axe left floating; the flat Crystal Lance lost after a thrust; a lift bouncing a monster underneath.
- Fixed in beta 11. Blades cut weeds in cracks only when they reach the grass. Swinging over the bare tile
  beside a weed no longer produces clippings.
- e1m4's armour rides its platform. Save Default no longer stutters.
  Monsters are never left half through a see-through teleporter. A 1.1 config prints no "Unknown
  command" lines and a 1.1 Arcane Dimensions save wakes its waiting monsters.
- Fixed: a crash on a level change in splitscreen; a server dropped by one of Arcane Dimensions' boxes in ad_sepulcher;
  arms and the wrist gadget drawn far behind you after a bad shoulder measurement (Body > Placement's Shoulders Back
  row now shows its real value); a monster walking on the spot in a lift shaft.
- Fixed in beta 12: an armed enemy's sword or axe hurting you three times with one blow (betas 10 and 11); `MAX_MOD_KNOWN`
  after many large maps in one session; an armed enemy falling over in a save made while you held it; stacked crates left
  hanging in the air; the console and menus flickering while you are dead; ramps that caught your feet.
- Fixed in beta 14: armour plates floating above you after a long session; Doom on the wrist hanging the game when closed,
  restarted or running at a quit; a tracker music track's
  loop; the hub's lake calm and dark, without blotches or flecks.

## Experimental

**Destructible world (Normal by default).** Explosions can reshape Quake's maps. Change the mode in
Advanced Settings > World > Destructible World (Experimental) (Off, Normal, Unrestricted; `vr_geomod`), or for one run with
Run Setup > World > Destruction. Off, the walls stay whole as in 1.1 (a saved game's craters still load). The quickest
way in is the main menu's Update highlights panel: TRY IT OUT on its destruction card opens the **Destruction Yard**,
with the setting on for that visit only. Expect rough edges.

- **Craters.** Rockets, grenades and every other explosion blow a rough crater in the wall, floor or ceiling beside
  them, sized by the kind of explosion and the wall's material: holes you see, shoot and walk through. A crater shows
  what the wall is made of inside (torn steel plates, splintered timber, broken stone or brick, concrete, soil), chunks
  of it fly out and settle, and pieces left hanging in the air fall with it. Crater Size, Crater Roughness, Crater
  Rubble, Rubble Amount and Show Wall Insides are on the same page. Exposed brick courses stay horizontal.
- **The drill.** Hold the running drill's bit on a wall: a jagged pit in the wall's own material grows and slowly
  turns under the bit until the wall gives and a hole takes its place; keep going for a tunnel. Pull away half-way
  and the pit stays as a chipped mark. A successful cut adds a material-specific sound and a burst of debris. Soft walls give sooner (dirt 0.3 s, wood 0.4, stone 0.5, metal 0.8). Advanced
  Settings > Weapons > Weapon Effects > Drilling Time, Drilling Wear and Drill Grinding Effects.
- **Doors.** Unlocked panels accumulate blast damage. A typical one breaks after about two direct rockets,
  depending on size. Removing the frame can also bring it down (Doors Can Be Blown Off; Arcane Dimensions' doors too). **The pieces are props**: grab, drag,
  push and throw them as you do crates, in the headset and on a flat screen (H). A wooden piece the size of a small
  crate weighs what the crate does, smaller pieces less, metal and stone doors more; **Door Debris Weight** (0.25x to
  4x) scales them all, the pieces already lying about at once.
- **Water finds its way in.** Break into a pool and the crater below its surface fills with the pool's own water,
  slime or lava, rising with a splash and a flowing sound. Craters you cut on from a flooded one fill level with it,
  in any order; a dry crater fills once you blast the ground between it and the pool; a tunnel drilled off a flooded
  crater under the surface fills as you bore. Shots ripple and splash on these new surfaces too.
  Opening the floor above a pool exposes its surface.
- **Pools drain, and water and lava make obsidian** (beta 12). A breached pool loses its own water: a sheet pours out of the
  hole, the level falls and the next room fills; an emptied pool stays empty. Water or slime meeting lava sets a dark plug
  with a burst of steam, which you can blast open again. Teleporters in blasted walls keep working and no longer leak.
- **Dynamite in the campaigns**: about one crate or barrel in eight holds some. Advanced Settings > Carrying and Throwing >
  Crates > Dynamite Amount scales it (0 to 4 times).
- **Light follows.** The map's own light is worked out again round a crater and faded in. In a map with sun or sky lighting,
  opening the roof can cast a patch of sun and let in soft daylight. Stock Quake maps lack these sky settings.
  Shoot out a lamp and its part of the room goes dark, monsters and props standing there with it; its rubble and what
  is left of it on the wall no longer glow. The Destruction Yard's **lights room** (the "LIGHTS OUT" board) is there
  to try both: four lamps to break, then the roof.
- **What stood on the wall goes with it.** A wall torch falls with its wall and a flame goes out with its pedestal; a
  rope or chain whose anchors are blasted away drops, one strung between two points hangs on by the anchor it has left;
  blasted ledges and ladders can no longer be climbed; grass, moss and cobwebs over a crater go with it and cut grass
  falls into the hole.
- **The world keeps up.** Props, ragdolls and corpses fall into craters, the flashlight lights them, monsters find
  their way through blasted holes, and sound passes through a blown wall with the opened room's reverb.
- **Progression protection.** In Normal, walls by key doors, secret doors, lifts, trains, buttons and the episode
  gates lose only their surface: under it is a reinforced core no blast breaks (Protect Progression, Protection
  Radius). **Unrestricted** (named Extreme up to beta 14) removes it, and locked and secret doors come off too. Digging outward never reaches the void:
  there is rock all around the map.
- **Together and later.** Players who join, late ones too, see and walk the same craters, floods and door pieces, by
  the host's settings; a save keeps them.
- **The Destruction Yard**: a yard by day where each place is one material and asks to be broken its own way: a timber
  shelter with drills, a rocket launcher and a grenade launcher on its bench, a brick store, a stone chapel with a
  cellar under a thin floor, a stream with two bridges, a concrete bunker behind a locked steel door, a steel
  container and the lights room. Behind spawn are six sticks and six bundles of dynamite. Four torches flank
  the chapel and store entrances. START OVER puts everything back.

Dwell, Quoth and Arcane Dimensions are experimental too (see Mod and tool support).

## Known issues

- A lighting seam can remain at the edge of a newly flooded cavity in the Destruction Yard.
- Multiplayer is a beta: little real internet play yet; no relay for routers that room codes can't get through (forward
  UDP 26000 or use a virtual LAN); custom maps that aren't Map Library packages aren't sent to joiners.
- Large maps and close fights can miss the headset refresh target. First startup after installation or an
  update may take longer. Quest 2 is untested and the largest maps may exceed its 6 GB of memory.
- Dwell, Quoth, Arcane Dimensions and the destructible world are experimental; the installer and game are not code-signed (SmartScreen may warn).
- Hands and weapons can still overlap bodies during a struggle or a fall. Tracked foot positions are estimates.
- If the headset's session ends mid-game, the flat view is not fully playable until `vr_restart` or a restart.
- An axe swung at a body lying on the floor sometimes does not register.
- Four-way splitscreen requires flat-screen play. A headset player can share the PC with one desktop player.
