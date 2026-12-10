# Quake VR: UNLEASHED 1.2: patch notes (1.2 — draft)

**1.2 — draft.** Version 1.2, compared with 1.1.0 (whose notes, archive/PATCH_NOTES_1.1.md, are final). Drafted 2026-11-28 from
`git log v1.1.0..origin/next`, archive/PATCH_NOTES_1.1.1.md (the running notes of the betas, which this file replaces at the
release), RELEASE_NOTES_1.2.md (the betas), the ROUND docs up to ROUND28 (brought up to date 2026-12-10) and quakevr/checklist.txt; splitscreen
from agent/split's SPLITSCREEN.md (it merges into next soon). Defaults are the shipped ones on `next`; personal
settings never count. Lines I could not confirm as player-visible or default-on are listed in archive/DEVLOG_1_2.md, "Verify".

1.2 is the update that takes Quake VR from a solo game to a shared one and onto the headset itself. **Multiplayer is
back**, rebuilt for VR (co-op and deathmatch, room codes, voice chat, bots with hands), **splitscreen** brings up to
four players to one PC, and Quake VR now runs **standalone on a Meta Quest**. Enemies grow too: the beasts wear
armour, **elites** hunt harder, armed humanoids shield their eyes from your flashlight and keep shooting from the floor.
On the flat screen, reloads, melee, throwing, grabbing and gamepads are all rebuilt. Dwell and Quoth join Arcane
Dimensions as playable campaigns. Everything from the nine 1.2 betas is included.

Your settings carry over: configs from 1.0.x, 1.1 and the 1.2 betas are migrated on first start. Settings you left at an
old default move to the new one and values you changed stay yours.

## Highlights

- **Splitscreen: up to four players on one PC.** Plug in controllers, open Multiplayer > Splitscreen, press A on each pad:
  every player gets his own tile, hands, gun, menu, bindings and HUD; co-op or deathmatch, flat screen only.
- **Multiplayer, rebuilt for VR.** Co-op and deathmatch for up to 16 players, 6-letter room codes (no port forwarding on
  most routers), proximity voice chat, a server browser, and everything you do alone working together.
- **Quake VR on the Meta Quest itself (standalone).** Install it from Setup on your PC; it starts with a
  Standalone graphics preset made for a steady 72 frames a second, with foveation, music and mods.
- **Armoured beasts.** Rottweilers, ogres, scrags and fiends wear plates (breastplates, helmets, pauldrons, shin plates,
  a scrag's tail segments) that break piece by piece, on their drawn bodies, in multiplayer too.
- **Elites.** A new enemy attribute: faster, sharper, tougher and gold-marked; set from the toolgun, in the Survival
  Arena, from a mutator (All Elites) or by a rule on Hard and Nightmare.
- **Dazzle and fire from the floor.** Point your flashlight at an armed humanoid's face and it throws a forearm across
  its eyes and shoots worse; knocked flat on its back, it lifts its torso, looks at you and keeps firing.
- **Reloads you perform.** Flat-screen procedural reloads for every gun family (the free hand takes the shell or
  magazine from the pouch and seats it), dual-wield reloads, keyframed in a new Reload Studio; in the headset the
  magazine or round you load decides the ammo, with a lava nail magazine for the nail pistol.
- **Bayonets and attachments.** A socket bayonet, or your own dagger, sits on the shotguns, the nailguns and the
  launchers: the gun stabs, sticks, fires and reloads while stuck, thrown guns stick by it.
- **Ropes, chains and poles to climb**, plus a spear, ledge grabs that take the fall, and mantle options.
- **Flat-screen play, finished.** Weapon wheel and a TAB holster menu with your own body, grenades in each hand, jabs and
  a guard with empty hands, throwing and grabbing with a crosshair that shows where things land, a visor boot-up, a
  Controller Bindings screen and a real gamepad layout.
- **Dwell and Quoth (experimental).** Dwell's two episodes and Quoth 2.2's maps play, with Dwell's weapons made for VR
  (the two-handed Crystal Lance, the gauntlet Rotary Shotgun); the installer offers both.
- **Faster everywhere.** Relighting about twice as fast, loading much quicker (the hub's first load 17 s on a Quest,
  about 6 s on a PC), a body that draws 62% cheaper, lighter crowds, and a shipped cache of the start maps' collision.
- **Ambient life.** Grass, hanging moss and roots, cobwebs, flies, embers, drips and rebuilt light shafts with dust
  motes; blades cut them and fire burns them, and the damage is kept in saved games.
- **New menus.** A main menu in folding sections, the VR layout on every flat screen, a filter panel on every list,
  a searchable map picker and an HSL colour picker.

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
- **Splitscreen runs about five times faster** with two flat seats (about 54 to 275 frames a second on our test PC):
  each player's own underwater view, his kicks, stomps, leg sweeps and wall jumps seen by the others (online too), and
  an icon of each player's controls (headset, keyboard and mouse, gamepad) beside his floating name.
- **VR + desk seat**: the headset's controllers drive the VR player only, tools act for the player who used them, the
  VR player's iron sights keep his colour, a player joining a single-start map appears beside the start.
- **The Splitscreen screen redesigned** in the settings pages' look: a Players list, a clickable picture for each
  layout, the searchable map picker (a controller types in its filter), a joined controller's A confirms.
- Plugging a controller in no longer freezes the game; deathmatch on the first start, controllers present at start-up
  and the grid's empty tile work. The toolgun works for every seat through one sync path (online too).

## Multiplayer and bots (beta)

Quake VR's multiplayer, rebuilt for VR: play the campaigns together or against each other with your real hands, weapons,
bodies and voices. It is a **beta**: tested on every build, but with little play over the internet yet.
The guide: [MULTIPLAYER.md](MULTIPLAYER.md).

- **Coop and deathmatch, up to 16 players**, from Multiplayer > Host Game; everyone needs this version (network
  version 56).
- **Join by room code**: the host's Host Game page shows a 6-letter code; the others type it at Join Game > Join by room
  code (or `connect @CODE`). The room service only introduces the two games (UDP hole punching): no port forwarding
  through most home routers. Behind a router that doesn't allow it you are told so, and the host forwards UDP 26000.
  `vr_mp_room 0` hosts without a code.
- **Is your port reachable?** Host Game says whether your port 26000 can be reached from the internet; the net HUD shows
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
- **Everything you can do alone works together**: grabbing, throwing, melee and parries, climbing, the grapple,
  holsters, reloads, force grab; hand weapons and ammo to each other; knock weapons from each other's hands in
  deathmatch. Shots meet players' bodies as drawn (Debug > Show Hit Zones).
- **Your own movement predicted**, hits judged where you saw the others (lag compensation); the server runs your moves one
  a tick even on a jittery link.
- **Proximity voice chat** (Opus, RNNoise noise suppression): push-to-talk or voice activation, heard at the talker's
  head; per-player mute and volume (Options > Voice Chat).
- **Server Browser** with favourites, recent and LAN servers (maps, players, pings); a server whose version differs shows
  "v56" instead of a ping and refuses cleanly, naming the release to install. Map Library maps you lack install on
  joining; a joining player switches to the server's campaign (or is told why not), and his map file (with its
  permanent entities) is checked against the server's.
- **Coming and going**: friends join a coop game in progress; a player who leaves or crashes and comes back by the same
  name gets his slot and things back. A vanished server is reported after 3 seconds and ends after 30.
- **Bots with hands** (FrikBot, `impulse 100`; Play > Add Co-op Bot): dual wield, swing melee overhead, parry by skill,
  fire every gun they carry (heavy revolver and nail pistol included), are a player's size. Lower skills aim off,
  hesitate and raise swings you can parry; co-op bots follow you to the next level; you grab a bot's weapon where you see
  it. Bots keep clear of raised lifts. Opt-in `vr_bot_navmesh 1` (off): bots follow you through doors along the navmesh.
- **The scoreboard on your wrist**: the wrist gadget's outer button turns to a scoreboard (frags, names, who is talking;
  in coop the level's kills and secrets).
- **Dedicated servers** (`ironwail.exe -dedicated 8`) with `server.cfg`, pings in `status`; a net HUD and `vr_net_rate`;
  malformed packets drop only the sender.
- **Quest clients are not dropped** on slow map loads or overflow; every overflow names its buffer.
- **Single player only**: time scale and bullet time, saving at will, Quake VR's crates, Dimension of the Past and of
  the Machine.
- **Player Effects colour**: saturation and lightness besides the hue (Multiplayer > Setup), one colour everywhere,
  synced to the other seats and online players (network version 56).
- Other players' hands show on the gun in yours and on your holsters.
- Hosting on a PC with virtual adapters (WSL, Hyper-V, VMware) now works: no more "Network is unreachable" and no room code
  missing.
- Voice chat, the force grab, your own slide and muzzle wisps are in step for every player.

## VR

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
  no longer lies you down. **Arm-swing sprint** (opt-in): swing your arms to run faster.
- Mantling is easier standing flush against a crate or ledge; hands stay steady on fast-swinging ropes and chains; a
  bayonet gun stabs in and sticks wherever you hold it, and leaves no ghost gun in your hand.
- **Steam Frame controllers** are supported (thanks to Kasper Olesen).
- **Taking the headset off pauses** a single player game.
- **Equipment Anchor: Headset** (Holster Calibration): holsters and pouches keep their place from your head; **Pouch
  Grab Button** (Grip, Trigger or Either) for taking ammo; lying-down crawling moves the legs as on a flat screen.
- **Kick in VR**: the right stick's click kicks: a front kick, a jump kick while jumping, a stomp looking down.
- **No reload button in VR**: Simple reloads happen at the holsters, Immersive reloads as before.
- **Floor Calibration**: touch the floor with a controller's tip; the calibration room's side boards are menu panels.
- **Spectator camera in third person** (Graphics > Recording > Spectator Camera > Third Person); the menus' preview
  sits beside the bindings reminder, with quick buttons.
- The arm-swing sprint counts any alternating swing; lying on your back stays lying and a sit-up rises from the hips.
- Frame Rate Limit and V-Sync are neither shown nor applied in VR: the frame rate follows the headset's refresh rate.
- **The armoured helmet fits your head** instead of reading as a circlet.
- **Legs on stairs, slopes and when strafing.** Smoother feet on stairs and slopes, a calmer stride strafing, backing up
  and crouch-walking, and no crushed stride looking down in third person.

## Flat-screen play

- **Procedural reloads** (R): the shotgun, super shotgun, nailguns, thunderbolt, launchers, heavy revolver and nail
  pistol are loaded by your hands from the ammo pouch (shells, magazines, rockets at the muzzle, the cylinder); the free
  hand goes straight back to the gun's grip; reloads work running, jumping and sliding; **Reload Speed** scales them.
- **Dual wielding**: two guns reload one after the other (the other holstered just long enough, back to its own hand);
  stuck blades keep their hand; the right mouse button fires the left gun.
- **Weapon wheel and TAB holster menu**: hold 1 or 2 for the wheel (opens after 0.15 s; a tap cycles); **TAB opens the
  holster menu** with your own posed body, level bar, **BACK POUCH**, a grenade in each hand (drag, swap, unload), small
  props' preview, and the off hand's wheel; **MMB punches**. Number keys: 1 and 2 cycle the hands through the holsters,
  3 swaps, 4 and 5 holster, 6 and 7 drop.
- **Melee**: guard and parry (reverse-grip guard, flipped-grip poses and attacks); V stabs with swords and the dagger and
  thrusts the Lance and spear; V with both hands empty is a two-fisted overhead blow; **empty hands jab in turn** along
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
- **Flat-screen keys** live in Options > Controls (a "Quake VR (flat screen)" group, two keys per action, "!" marks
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

## Weapons and reloads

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
- **Fire While Down** (on): a humanoid knocked on its back lifts its torso, looks at you and aims its one-handed gun;
  on its sides it twists its chest and neck to you; on its front only the head lifts. It is driven by goals (the gun
  above the shoulder in about 0.75 s, torso about 45 degrees, head facing you).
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
- **Climbing monsters**: a knight or ogre knocked off a ledge catches the lip softly and pulls itself up.
- **Downed gunmen fire every gun**, sooner, reload lying, roll and swivel to aim, aim the gun (not the forearm); **Gun
  Collides With Owner** (on); the expansions' explosive boxes are loose props; lifts wait for a monster under them; the
  dazzle pose only while upright.
- **Hearing**: gunfire at e1m1's bridge no longer wakes most of the map (the same room and round a corner still do).
- **Procedural deaths**: holding the wound, stumbling the last hit's way, flailing falls, twitches, burning and poison
  deaths; dying gunmen hold their gun and fire last shots at its own rate. Monsters sent flying tumble; staggered
  humanoids keep their balance; a hit knocks a ledge-hanging body's hands off.
- **Armed humanoids**: a more natural arm solve, alternative ammo (lava nails, multi rockets and grenades, plasma), no
  more disarming themselves with their own shots; Quake's grunt and enforcer look at you as they fire. The enforcer's
  backpack and fuel tank are worn for real; the flamethrower, poison sprayer, rocket and grenade launchers, AD's plasma
  guns and Defender's shotgun are models of their own. AD's knights throw AD's heads.
- AD's fishing ogre sits on its ledge again, and AD's ceiling spiders stay on their ceilings.
- An armed humanoid infected with a dog turns into a living dog when it dies (AD's crossbow knight too), and drops its gun as
  it turns; a knocked-down enemy's gun stays out of its own body.

## Movement and physics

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
- **Slides crush the grass**, yours and other players' in multiplayer, leaving a body-wide trail that stays down.

## Gore, effects and sound

- Blood: other players bleed as you do; a hit player's copy carries its wound; **Thinner Blood Nearer** (off) thins
  blood near your eyes (Standalone).
- **Bloom** no longer spreads black or coloured blocks from one bright pixel.
- **Gun sounds**: your own shots crisp over reverb; super nailgun motor whirr; a weapon wheel makes no menu sound.
- **Discord status** shows the campaign, map, mode and wave (Menu Settings > Discord Status; on).
- **Ambient life** (Options > Display and Graphics > Ambient, each Off / Low / Medium / High): **grass** on grassy and
  mossy floors in Quake's blocky style (wind, crushed under bodies, bent by your hands, rustles, lit and shadowed; on
  on a PC, off on the Quest), **hanging moss and roots**, **cobwebs**, **flies** round corpses, flickering **embers**,
  **drips**; **steam** off by default.
- **Light shafts rebuilt** as a baked sun volume: one sun per map lights the air under every sky opening, soft beams
  widening past the hole, dust motes in the lit air and your torch's beam (off on the Quest).
- **Cut and burn**: blades cut grass (clippings fall), moss and cobwebs; any weapon or shot tears a web; fire burns
  grass, moss and webs and the burn stays; kept in saved games. Climbing ropes, chains and poles cast shadows.
- **Underwater guns.** No overheated or muzzle smoke under water; shots leave a trail of bubbles instead.
- **Sound touch-ups.** A recorded push-button for the flashlight, a new clamp attach and magazine insert, deeper footsteps.

## Performance

- **Your body draws 62% fewer triangles** (about a quarter less GPU time) in VR and flat, looking the same.
- **Crowded maps run lighter**: armed grunts you can't see cost far less (Dwell's d2m8, 250 grunts, about half); far,
  unseen ones think every fourth frame; melee against a crowd checks weapon strikes about a tenth cheaper; shared
  path searches (a chase's search time down by about three quarters in hip1m1); worn packs' placement 2.5 to 3 times
  faster; the holster menu's body and the beasts' armour cost less.
- **Loading**: a loading panel names each slow step with a bar (flat and VR); the release ships a read-only cache of
  the start maps' collision, light grids and navmeshes (the same files on any PC), collision trees are built after the
  first frame where possible, and Setup builds the rest at install time: the hub's first load on a PC went from 17.4 s
  to about 6 s, on a Quest 3 to about 17 s (it was over a minute).
- **Relighting about twice as fast** (a shipped build of ericw-tools' `light` with Bounced Light on): e1m1 4 s instead
  of 8, e3m5 8.5 s instead of 21, ad_mountain 50 s instead of 95 to 113, the installer's relight of Quake and the
  mission packs 6 minutes instead of 9, the look unchanged.
- **PC frame times** were checked against the 11-27 baseline after the new features: no regression beyond noise
  (the dazzle costs about 0.03 ms, 32 lying guns' mounts 0.055 ms).
- **Quest 3** (Standalone, 72 Hz): the hub holds a steady 72 with 0 to 4 of 216 frames missed; e1m1, the arena and the
  other start maps are paced by the runtime; the largest hip1m1 fights still miss refreshes (about 4% of frames). Big
  Arcane Dimensions fights run about twice as fast as in beta 6 (the server updates only what moves or thinks, cheaper
  decals, shared model buffers, at most 2 catch-up ticks a frame); close-up gore no longer stutters on a sound start.
  **SpaceWarp** (Options > Scaling, off by default, Quest) lets the runtime halve the rate and fill in frames.
- Shadow maps drawn once a frame for each player instead of once per view; splitscreen poses each armed humanoid
  once for every seat; dynamic light uploads packed tight.
- Fewer draw calls for the same picture, a ring of buffers for the permanent decals (the Quest's hitches in big fights are
  gone), the Quest uploads textures the faster way, a splitscreen seat's map-light shadows are its own, and the server's
  tick is cheaper.

## Quest standalone

- **Quake VR runs on the Meta Quest itself**, installed by Setup (Install on: Meta Quest, adb fetched for you), started
  from Library > Unknown Sources; made and tested on the Quest 3 (the 3S and 2 are untested). Setup copies your Quake
  files, expansions, HD textures and the mods it installed, and never deletes anything on the headset.
- **Standalone graphics preset** chosen at the first start: a smaller image with dynamic resolution, no MSAA, shadows
  or bloom, Quake's own dynamic lights, fewer particles, marks and gibs; the flashlight still lights unlit walls.
  Presets keep the Quest within its limits and put back a too-slow pick.
- **Quest Foveation** (High on the Quest 3, with a Top option and a vertical shift), FOV Reduction, one-pass eyes, a
  menu at native resolution at any Render Scale.
- **Music**: Ogg soundtracks and the expansions' own tracks; Dimension of the Past and of the Machine start (Setup copies
  the rerelease's language data).
- **Stable**: crashes with Foveation off, old PC configs, the VR view's start and entering the hub are fixed; closing the
  app no longer leaves the next launch loading; the app is named Quake VR: UNLEASHED and signed with Quake VR's own
  release key (a Quest cannot update from a differently signed build: beta 1 and 2 players uninstall once, saves backed up).
- The Quest cannot relight maps: Setup copies the maps your PC relit.
- The room's reverb at half the mix's rate: about 1 ms a frame less in big open maps.
- The "Quest 3 (90 Hz)" graphics preset now really asks the headset for 90 Hz.

## Graphics

- **Eye-tracked foveation** (on) follows your eyes with an eye-tracking headset (Quest Pro through Virtual Desktop,
  Varjo); a line under Options > Graphics says which is in use.
- **Arcane Dimensions' surface relief for Dwell and Quoth**, made by the installer on your PC from your copies
  ("Make reliefs for Dwell and Quoth"; Setup's Make reliefs only).
- **Intel integrated graphics** (HD 630) start again; the crash report lists your GPU's limits; GL safe mode turns on
  only after a real failed start.
- Standalone and the other presets (Graphics Presets page) put back what they changed when you pick another.
- Gear lights dim (9 flat, the wrist's side button in the headset); the elite's rim glow lights dark rooms.
- **NVIDIA DLSS** (DLAA to Ultra Performance), **DLSS Frame Generation** (2x to 4x) and **NVIDIA Reflex** (On, On +
  Boost) on a flat screen with an RTX card, Sharpening on top of DLSS, DLSS in every splitscreen tile.

## Menus, controls and quality of life

- **Controller Bindings** (Options > Controller Bindings, Options > Controls): your controller detected, its
  picture with every button labelled by its binding, drag to swap, click for a list of every action; the same for pads.
- **Flat-screen keys** in Options > Controls; the old Flat Keys page is gone.
- **Multiplayer menu** goes straight to Join and Host (no IPX / TCP/IP).
- **Launch options renamed**: `-hidemirror`, `-unattended`, `+vr_backend mock` (old names work until 1.3 and say so).
- **Search filter** (development builds) Both / Cvars / Tunables; the hub's lecterns in Select Campaign's order.
- **Create Bug Report** zips logs and crash data; the start-up trace names slow steps.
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
  Multiplayer > New Game.
- **Colours**: one row each, with a swatch and "H 40, S 0.25, L 0.45"; Enter, A or a click opens an HSL colour picker.
- Options: Grass one Off / Low / Medium / High row, an Ambient group, Visor Panel Size greyed unless the visor HUD is on,
  one Player Markers choice, desktop rows to Advanced Settings. Texts naming a control show its button's icon.
- At the developer menu detail (Menu Detail at the foot of a page) every row grows a record dot: a voice note tagged with its
  page and entry.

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
- **Linux**: a plain tarball beside the Flatpak (`./quakevr.sh`, `--flat`).
- **Installer**: Quest page, Dwell, Quoth, reliefs, collision prepared at install time, never installs an older
  QuakeVR.zip beside it.
- **Linux**: the Flatpak and tarball build again. The Windows build is CMake + Ninja (`qvr.ps1`), no Visual Studio
  solution; a faster start (DLSS starts in the background, the hub's first frame sooner).

## Fixes

- Fixed: a crash when a map loaded in VR with a centre message up; frozen grunts at low doorways; arms stuck and guns
  floating on maps with over 64 armed humanoids; a monster pressed into a wall by a shove; an unarmed grunt waiting for a
  weapon lying in the floor; thrown props jumping at joining players; a Quest client dropped with "overflow".
- Fixed: Dwell's Crystal Lance and map pickups, its Sculptor trapping you, runes, the Kamikaze and music; Telefrags only
  strike the living; a dead player's dagger dropping as a sword; coop-only campaigns started in deathmatch.
- Fixed: a thrown axe left floating; the flat Crystal Lance lost after a thrust; a lift bouncing a monster underneath.
- **Intel integrated graphics** (Iris Plus and similar): no more start-up crash "shader storage buffer binding must
  be less than GL_MAX_SHADER_STORAGE_BUFFER_BINDINGS (16)"; on a GPU with even fewer storage buffers the hot
  barrel glow and enemy recolours turn off instead (a console warning says so).
- e1m4's armour rides its platform; Save Default no longer stutters; the picture keeps moving after a Direct3D 12
  present fails; monsters are never left half through a see-through teleporter; a 1.1 config prints no "Unknown
  command" lines and a 1.1 Arcane Dimensions save wakes its waiting monsters.

## Experimental

- **Destructible world (off by default).** Rockets and grenades can blow rough craters in the map's own walls and floors,
  with rubble; props, ragdolls and corpses fall into craters, the flashlight lights them, the grass and moss over a floor
  crater go with it, multiplayer clients see and walk the same craters, and a save keeps them. Turn it on in Advanced
  Settings > World > Destructible World (`vr_geomod 1`); off, the walls stay whole as in 1.1. Expect rough edges.
- Dwell, Quoth and Arcane Dimensions are experimental too (see Mod and tool support).

## Known issues

- Multiplayer is a beta: little real internet play yet; no relay for routers that room codes can't get through (forward
  UDP 26000 or use a virtual LAN); custom maps that aren't Map Library packages aren't sent to joiners.
- The Quest version has known limits: big close-up fights with many gibs and the largest maps can dip below 72 frames a
  second; tested on the Quest 3 only (the 3S and 2 are untested); the first start after installing or updating spends about 30 s on the loading panel.
- Dwell, Quoth and the destructible world are experimental; the installer and game are not code-signed (SmartScreen may warn).
- Splitscreen is flat screen only.
