# Quake VR settings

Everything you can adjust, and where to find it. The [README](../README.md#configuration) covers
the first things to set. This page goes further: every menu page, the controls, the console, and the config files.

- [The Options menu](#the-options-menu)
- [Advanced Settings](#advanced-settings)
- [Graphics presets](#graphics-presets)
- [Weapon offsets](#weapon-offsets)
- [Controls and bindings](#controls-and-bindings)
- [The console](#the-console)
- [Important settings by topic](#important-settings-by-topic)
- [Config files, shipped defaults and resetting](#config-files-shipped-defaults-and-resetting)
- [Diagnostic commands](#diagnostic-commands)

## The Options menu

Open the menu with the controller's menu button (on Index controllers, the left B button), or click both sticks
together (any controller: *Menu Button*, below), and pick **Options** or **Advanced Settings** (each also a corner
button). `menu_vr` in the console opens Options directly, and `menu_vr <n>` opens page *n* (0 is Options, 1 is Advanced
Settings, then the pages in the order listed below; `menu_vr list` prints the numbers). The same Options serve the
headset and the desktop screen: a row the current mode can't use is greyed.

**Using the menus:** point with the laser from your hand and pull the trigger to click. Drag sliders with the
trigger held. With the left stick (the off hand's), up and down move between rows, left and right change a value; A
selects and B goes back. The right stick (the main hand's) only scrolls or moves between rows: it never changes a
setting, so navigating can't change one by accident (with *Swap Stick Functions* on, the sticks swap). *Back to Game* is at the top left, or hold the menu button. Each setting shows a line
of help at the bottom when you select it. In the headset the menus are taller than on the desktop, so more rows show
at once (Menu page > *Menu Height*, `vr_menu_height`: 1.6 times Quake's height, about 35 degrees up and down with
the shipped menu distance and scale).

**Menu Detail** (the last row of every page, `vr_menu_level`): *Standard* (the default: what every player sets),
*Advanced* (every gameplay, display and graphics setting: Advanced Settings and its pages) or *Developer* (also
weapon and prop offsets and weights, ragdolls, hitboxes, the motion recorder, debug and tests, and the corner's
Checklist button). The corner's *Advanced Settings* button switches Standard to Advanced. `menu_vr <n>` opens any page,
whatever the level. Each setting has one home page; other pages link to it ("Grenade Pouch: Hip Holsters").

**Search** (the corner's *Search* button, in the headset or with the flat screen's corner buttons): a text box
and a keyboard on the left (the laser or the sticks press its keys; a real keyboard types too), the results on the right,
best first, updated as you type: each with the pages it is on in small letters. It looks at every setting, action and
page, whatever Menu Detail shows: names first, then the help, the pages above and the cvar's name; whole words, word
starts, letters in order and one typo are all matches ("sanp tur" finds *Turning*). Pick a result to open its page on
it (a result above Menu Detail, marked with its level, raises Menu Detail); Back returns to the results.
`vr_menu_search <text>` prints the same results in the console.

**Changes:** a setting changed from its default shows a `*` by its label. *Options > All Modified Settings*
lists them all, from every page, and lets you change them there. *Reset This Page* at the bottom of a page puts that
page's settings back to their defaults (press it twice, within 3 seconds).

**First start:** with no saved config, VR Calibration starts the first time the headset is on (`vr_setup_pending`): your
height, your body, and the room's buttons for the main options. *Run VR Calibration Again* (Advanced Settings > Setup) or the
main menu's *VR Calibration* runs it again.

**Live preview:** changes show in the game as you make them. In single player the game keeps running under the
settings pages, and it pauses while a monster is after you (Menu page > *Live Preview*).

Options is for a first-time player: its pages hold the settings most people need, every one with a line of help.
Everything else, and each of these again, is under *Advanced Settings* (at Menu Detail: Standard it raises Menu Detail to
Advanced). Search is the corner's *Search* button. The main rows of each page:

| Options page | Settings |
|---|---|
| **Height and Hand Calibration** | Height, *Set Height Now*, World Scale, Floor Offset; Show Controller (the real controllers drawn, to line the hands up; not saved), Hand Forward, Inward, Up (cm), Hand Pitch, Yaw, Roll (degrees), *Reset Hand Offsets* |
| **Body and Equipment** | Height, Legs Fit Your Height, Gear Fits Your Body, *Body Calibration*; the shoulders, torso, belt and flashlight; the ammo pouch's place, size, counter and rounds shown (its wobble: Advanced Settings > Weapons > Reloading > *Ammo Pouch Wobble*); *Reset Body and Equipment* (the holsters too) |
| **Holster Calibration** | *Holster Setup (drag and drop)* (the recommended way, below); Hip, Chest and Back Holsters and the Ammo Pouch: Forward, Inward, Up; *Seated Holsters*, *Reset Holsters*, Shoulder Holster Weapons (the guns in the back pair, over the shoulders, drawn: off by default) |
| **Seated Play** | Position, Seated Height, crouching and reaching the floor from a chair ([SEATED.md](vr-port/SEATED.md)) |
| **Locomotion and Controls** | Move Towards (Head, Left Hand, Right Hand), Default Speed (run or walk), Stick Deadzone, Swap Stick Functions, Arm-Swing Sprint, Swimming, Menu Button, Turning Stick Up, Crouch Button, *Controller Bindings* |
| **Keyboard, Mouse and Controller** | *Key Setup*, Mouse Speed, Invert Mouse, *Controller* (flat-screen play) |
| **Comfort, Teleport and Turning** | Vignette and its strength, Soften Flickering Lights, Death View, Teleport and its range, Turning Mode (smooth or snap), Turn Speed or Snap Angle, *Blood Feedback* |
| **Weapons and Bullet Time** | Weapon Grip (hold or sticky), Two-Handed (off, basic, virtual stock), Reloading, Shoot Yourself; bullet time's activation and refill |
| **Gameplay**, **Gameplay Presets** | Destructible World, armed humanoids, knockdowns, parry, Melee Bloodlust, Gore and the other rules; the presets Classic, Light and Unleashed ([GAMEPLAY_PRESET.md](vr-port/GAMEPLAY_PRESET.md)) |
| **Item Collection** | Item Pickup Mode (Immersive: grip boxes and backpacks to carry them, put them away at a holster; Auto-Collect: a box gripped or force-grabbed is taken at once; Vanilla: walk into them, as in Quake), Backpacks Too (Auto-Collect takes backpacks at once too). The detailed rows: Advanced Settings > Carrying and Throwing > Carrying |
| **Body and Flashlight** | Body Type (full, torso and arms, only hands), Wrist Gadget Arm, *Reset Position*, Flashlight, Flashlight Side, Belt Lighter |
| **Player Appearance** | Body Shape, Skin Tone, Bracers, Hand Shape, Voice, Gloves, Armour Plates, Ghost Hands |
| **HUD, Haptics and Sound** | HUD (wrist gadget or status bar), Crosshair, the desktop screen's HUD, Language, Vibration Strength (0: none), Volume, Music Volume, Spatial Audio |
| **Voice Chat** | Voice Chat, Push-to-Talk, the microphone's settings and test |
| **Saves and Autosaves** | Load an Autosave, when to autosave and how many to keep, the Death Menu |
| **Display and Graphics** | Gamma and Contrast, the window and frame rate, Ambient Light, Dynamic Lights, Render Scale, Upscaling, Sharpening, Foveated Rendering, Retro Textures, Antialiasing, Bloom, Bump and Parallax Mapping, weather and other effects |
| **Graphics Presets** | The [presets](#graphics-presets) (Off, Low, Medium, High as shipped, Ultra, Standalone), *My Settings*, *Save as My Settings*, and a line saying which the settings match now |
| on Options itself | *All Modified Settings*, *Reset All to Defaults* and *Reset Controls and Every Setting* (each pressed twice within 3 seconds), *Start Game In*, *Console* |

**Holster Setup (drag and drop)** places the holsters and pouches by hand, no sliders needed. The game pauses (single
player only) and every holster and pouch shows as a labelled see-through box on your body: grip one with either hand and
drag it where you want it (it follows your body afterwards); grip it with both hands and spread or close them to make it
bigger or smaller (or hold it with one hand and push that stick up or down). A panel in front of you (touch a button,
pull the trigger): **Symmetry** (on: the other holster of the pair moves mirrored; off: each on its own), **Undo** (also
B/Y), **Reset Holster** (the last one held or pointed at), **Reset All**, **Cancel** (everything back as it was) and
**Done** (also the menu button). A mirror image of your body stands beside the panel, the boxes on it too, so you see
each holster move from the front. VR Calibration offers it when it finishes (*Set Up Holsters* or *Not Now*). It sets
the same settings as the sliders; played seated, it sets the seated places. The
hip, chest and back holsters, the ammo pouch (Immersive reloading) and the grenade pouch (hand grenades) are covered.

Under Advanced Settings > **Setup**:

**Body and Display:** Handedness (a preset: right- or left-handed, or Custom), Swap Stick Functions, Wrist Gadget Arm
and Flashlight Side (Handedness sets all three), World Scale, Floor Offset (A), Chest Flashlight (Off, Immersive, Always on Head), Body (off, torso and
arms, full body), Build, Holster Models, Hip, Chest and Shoulder Holster Weapons (each pair's guns drawn or not; the shoulders' off by default), Status Bar hand, Desktop Mirror (off, left eye, both eyes), *Recording (Window
View)*. **Headset:** VR on or off, Restart VR, OpenXR Runtime, Render Scale, Upscaling (bilinear, FSR, NIS), Sharpness,
Foveated Rendering (off, conservative, balanced, aggressive), Hide Lens Corners; Near Clip, Held Items at the Eyes and
Float Depth (A).

Notes:

- **Height:** *Set Height Now* measures you while you stand straight. *World Scale* (1.2 by default) makes the
  world bigger or smaller around you. *Floor Offset* moves the floor up or down.
- **Hand Calibration:** one set for both hands, mirrored: *Inward* and *Yaw* are towards the other hand for each. 0 is
  the shipped calibration (`vr_menu_hands_*` stand for `vr_handcal_x/y/z/roll` with `vr_handcal_off_mirror 1`, and
  `vr_gunangle`/`vr_gunyaw` with `vr_offhandpitch`/`vr_offhandyaw`, each its default plus the row's value). If shots go
  above or below where the gun seems to point, change *Hand Pitch* first. Each hand's own values: Hand/Gun Calibration.
- **Move Towards:** `vr_movement_mode` 1 the head, 2 the left hand, 3 the right hand, 4 the torso (guessed from the head
  and hands, the tracked hips with body tracking); 0 (the moving stick's hand, as before) shows as that hand here.
- **Vignette:** darkens the view's edges while the sticks move or turn you (a snap turn at once), never for your own
  steps in the room or a teleport (`vr_comfort_vignette`, `vr_comfort_vignette_strength`; off by default).
- **Reset Position** (`vr_recenter`): puts the body back under your head (where its box fits) and turns the torso to
  face where you look.
- **Vibration Strength** (`vr_haptics_strength`, 0 to 2): every vibration times this; 0 none. Haptics on or off
  (`vr_disablehaptics`) is still on Immersion.
- **Reset All to Defaults:** every saved Quake VR setting (`vr_*`) and the other settings on this page back to their
  shipped defaults, but not your calibration: what was measured or fitted to you stays (`vr_height_calibration`,
  `vr_floor_offset`, Body Calibration's `vr_bodycal_*` but its preview, the tweaks on it `vr_body_tweak_*`, the body's
  proportions `vr_body_arm_length`, `vr_body_eye_forward`/`_up`, `vr_body_torso_back`, and both hands' calibration
  `vr_handcal_*`, `vr_gunangle`/`vr_gunyaw`, `vr_offhandpitch`/`vr_offhandyaw`: *Reset Hand Offsets* resets those).
  Also kept: the config's bookkeeping (`*_version`, the tips seen, VR Calibration pending, the pages' places), Menu
  Detail, VR on or off and the OpenXR runtime. World Scale is reset.
- **Render Scale:** from 0.5 to 1.5 times the runtime's resolution. The image is resampled to the headset, so
  dragging it doesn't restart anything.
- **Upscaling:** below Render Scale 1, how the eyes are enlarged to the headset's size. *FSR* (AMD FidelityFX Super
  Resolution 1) and *NIS* (NVIDIA Image Scaling) keep edges and text sharper than *Bilinear*; they run within 40
  degrees of the lens centre (`vr_upscale_radius`), bilinear beyond, where the lenses blur anyway. The menus, HUD and
  wrist log are drawn afterwards at the headset's full resolution. *Sharpening*: the upscaler's sharpening (too much
  makes edges shimmer).
- **Foveated Rendering:** shades the scene coarser towards the edges of the lenses (once per 2x2 pixels, then 4x4),
  which the lenses blur anyway: 18% (conservative) to 64% (aggressive) less GPU time for the world in the desktop
  test headset. NVIDIA GPUs only (variable-rate shading, `GL_NV_shading_rate_image`); elsewhere it does nothing.

## Advanced Settings

*Advanced Settings* (Menu Detail: Advanced; also a row of the main menu) opens these pages, grouped by topic as on
its own page: Play, Combat, Movement, Carrying and Throwing, World, Gore, Body, Flashlight, Weapons, HUD and Menus,
Graphics and, at Developer, Debug. Most settings are sliders with a line of help. Long topics are split into pages of
about a screenful each. Pages marked (D) show only at Menu Detail: Developer.

**Play and World**

| Page | What's on it |
|---|---|
| **Play** | Official Campaigns, VR Calibration, the VR hub, the tutorial and the firing range; add and kick bots |
| **World** | Enemies hurt by liquids, ogres aiming grenades; enemy weapons and weapon drops (from enemies and ammo boxes, and their chances); explosion rumble and the low-health heartbeat |

**Combat**

| Page | What's on it |
|---|---|
| **Melee** | Swing speed, pommel and gun-butt strikes, punch, damage and range multipliers, Quad's extra melee, bloodlust; headbutt (speed, damage) |
| **Parry and Bash** | Parry angle, reach, stagger, damage reduction, drop chance and cooldown, unarmed parry; bash and shove (speed, damage, push) and their sounds; counter-attacks (window, damage, glow) |
| **Stamina** | The stamina pool for parries, shoves, strikes and climbing: costs, recovery, the tiring warning, what being exhausted does (damage, shake, slower running) |
| **Batting and Catching** | Batting projectiles back (reach, swing speed, timing, aim assist); catching and shooting grenades, blows setting them off; hand grenades and the grenade pouch |
| **Damage and Knockback** | Precise hit detection and its tolerances; damage to enemies, to you, self damage; positional damage (head, arm and leg multipliers, the headshot sound); knockback per source; hits knocking your hands |
| **Weapon Damage** | Each weapon's damage, the enemies' weapons and throws |
| **Enemy Weapons** | Ogres' chainsaws (fuel, the engine, the cord), grunts' burst rifles, enforcers' laser rifles |
| **Enemy Shoves** | Enemies shoving you when you are too close: delay, cooldown, damage, push |
| **Knockdowns** | Shove knockdowns: the chance (per monster, damage, one or two hands, stamina, over a ledge), time down, struggling, getting up ([vr-port/KNOCKDOWNS.md](vr-port/KNOCKDOWNS.md)) |
| **Bullet Time** | Slow motion on demand: trigger (a stick press, a wrist tap, the gadget's button), time scale, duration, recharge, the Sandevistan mode and the look |
| **Burning** | Burn damage and time, flames spreading to monsters, corpses and crates, lava nails, torches, the flames' look |

**Movement**

| Page | What's on it |
|---|---|
| **Locomotion** | Movement speed, default speed and run multiplier, joystick turning, lean and its recentre, room-scale jump, the Comfort preset (the vignette: Options > Comfort, Teleport and Turning) |
| **Climbing** | Climbing ledges and rungs hand over hand (on by default): ledges, grab leniency, mantling onto slopes, the grunt, climbing stamina, the hand's pose on a hold |
| **Swimming** | The stick's speed in shallow water, wading and swimming; stroke strength, speed curve, palm, recovery; telling a stroke from the return of the arms; *Reset Swimming to Defaults* |
| **Grappling Hook** | Dissolution of Eternity's hook: the rope (length, physics, thickness), reeling in and out, its buttons, swinging (air drag, top speed), pulling props |
| **Player Hitbox**, **Monster Hitbox** (D) | The smaller player box (and its crouched heights) and the monsters' boxes ([vr-port/HULLS.md](vr-port/HULLS.md)) |

**Carrying and Throwing**

| Page | What's on it |
|---|---|
| **Carrying** | Carrying ammo and health boxes; grabbing weapons by the fist, by their hotspots or anywhere; two-handed carrying; held things colliding with walls, hands and the world |
| **Throwing and Physics** (D) | Two-hand throw speed, how the throw is measured, analogue release, slow-motion throws, spin, throws by weight, aim assist; bounciness, friction, hitbox |
| **Force Grab** | Distance, aim cone, flick speed and turn, flight time and speed, arc, catch window, pointing particles and haptics, the outline and effects, box size |
| **Wall Torches** | Taking torches off walls, force-grabbing them, blows before one dies, burning, lighting again, shooting them off |
| **Rocks and Bricks** | Throwable rocks and bricks placed in maps: where, how many (in a map, in multiplayer, in an area), sizes |
| **Crates** | Breakable wooden crates placed in maps: density, stacking, health, pieces, what's inside, the crowbar, hiding behind them |
| **Gibs and Corpses** | Grabbing gibs and heads, their damage, destroying gibs, hard throws bursting them; gibbing corpses; pushable corpses; ragdolls (and, at Developer, *Ragdolls* and per-monster pages; *Ragdolls* has whether a ragdoll's limbs meet each other and each active-ragdoll behaviour's strength, chance and time, and links to Debug > Tests > *Ragdoll Behaviours*) |
| **Held Object Offsets**, **Held Object Weights** (D) | Where each prop sits in the hand, and its weight |

**Gore**

| Page | What's on it |
|---|---|
| **Gore** | Gore level, blood sprays, splat size, pools, dripping, gibs sticking (and thrown gibs), flies on heads, gib speeds; your wounds, burns and wetness; lightning shock (arcs, convulsions, burn marks, smoke) |
| **Gore - Decapitation** | Beheading by blades, the chainsaw and thrown axes; head pops by shotguns, lightning, lasers, thrown things and blunt blows, and their chances |
| **Gore - Limb Gore** | Limbs cut off or popped: chances, corpses, explosions, limbs lying about, their weight |
| **Small Gibs** (D) | Small gibs per hit and weapon, brain chunks |

**Gore settings (all on the Gore page, Advanced Settings > Gore, unless noted)**

Gore Preset (`vr_gore_preset`, not saved: the settings are) sets the rows marked * together: **Full** (the defaults),
**Minimal** (a hit's blood at 0.6x and the small hit splats; no stains, streams, drips, pools, mist, bloody feet and hands,
no small or brain chunks, no beheading or limbs off) and **Off** (no blood at all). Change any of them by hand and the
row reads **Custom**.

| What | Setting (default) |
|---|---|
| Blood stains on the world (sprays, pools, runs, gib splats) * | `vr_gore` (2: 0 only the hit's small splats), `vr_gore_spray` (1), `vr_gore_pools` (1), `vr_gib_blood` (1), `vr_decals` (1), `vr_decal_max` (512), `vr_decal_life` (240 s) |
| Their size and darkness | `vr_gore_size` (1x), `vr_gore_decal_dark` (1x: how much they darken as they dry; 0 keeps their red) |
| Blood of a hit * | `vr_blood_amount` (1x, 0 none: Quake's dots too), `vr_gore_mist` * (1) and its look (`vr_gore_mist_*`) |
| Streams, spurts, back-splatter * | `vr_gore_streams` (1), `vr_gore_streams_spurts`, `_splash`, `_pool`, `_width`, `vr_gore_backsplatter` * (1) |
| Blood in the textures' relief | `vr_gore_relief` (1; 0 on the Quest) |
| Strands off stuck gibs | `vr_gore_strands` (1) |
| Drips | `vr_gore_drips` * (1), `vr_gore_wound_drips` * (1), `vr_player_gore_drips` |
| Gibs sticking, thrown gibs | `vr_gore_stick_thrown` * (1), `vr_head_flies` (0), `vr_gib_speed_*` |
| Wounds painted on models | `vr_wounds` (1: kept by Minimal, off in Off), `vr_wounds_burns`, `vr_wounds_wet`, `vr_gore_dents` (1: kept) |
| Small gibs (meat) | `vr_smallgibs` * (1), `vr_smallgibs_player` * (1), `vr_smallgibs_max` (64), `vr_smallgibs_*` counts and Per Enemy page |
| Brain chunks | `vr_smallgibs_brains` * (1: its own toggle, Small Gibs > Brain Chunks), `vr_smallgibs_brains_*` |
| Gibbing's limbs | `vr_gib_limbs` * (1: 0 Quake's gibs only) |
| Beheading, limbs off, teeth | `vr_decap` * (1), `vr_limbs` * (1), `vr_teeth` * (1), their chances on their pages |
| Bloody feet and hands | `vr_footprints` *, `vr_handprints` *, `vr_gore_hands` * (all 1) |
| Blood on you and your gear | `vr_gore_spatter` *, `vr_gore_spatter_gibs` *, `vr_gore_gear` *, `vr_gore_gear_nearby` *, `vr_gore_gear_drops` *, `vr_gore_spread` * (all 1) |
| Your own gore, your wounds | `vr_player_gore` * (1), `vr_body_blood` * (1.25), `vr_body_blood_marks` *, `vr_body_blood_floor` * |
| Blood in water | `vr_water_blood` * (1) |
| Corpses | `vr_corpse_dying` (1), the pools under corpses are `vr_gore_pools` |
| Sound | `vr_gore_sound` (1), `_choke`, `_drips` |

**Body and Flashlight**

| Page | What's on it |
|---|---|
| **Body** | Walking legs (step rate, turning before stepping), wading and swimming kicks, armour and wounds, powerups, anchors, body collisions; the body's placement (torso, legs, eyes), crouch tilt |
| **Body - Arms and Pauldrons** (D) | Tweaks on top of Body Calibration (upper arm, forearm, the shoulders' place, rise and swing), arm length and stretch; forearm twist, wrist limits, elbows; pauldrons |
| **Body Calibration** | Measures your body (VR Calibration does too) |
| **Player Calibration** | World scale, floor offset |
| **Flashlight** | The flashlight on your belt: brightness, range, visible beam, shadows, cord, hue; flicking it over; grabbing it, clipping it on a gun or your head; placement (and, at Developer, its grips) |

**Weapons**

| Page | What's on it |
|---|---|
| **Immersion** | Body picks up items, haptics; holster mode (immersive or quick slots), reloading mode, holster haptics, weapon cycling, throw mode, throw damage and speed, dropped weapon particles; shell casings |
| **Hand/Gun Calibration** | Gun angle and yaw, gun model pitch, scale and height, gun height offset, off-hand pitch and yaw, finger grip bias, auto-close thumb |
| **Aiming** | Two-handed mode, threshold, virtual stock factor, hand-off; weapon weight (position and turn, with two-handed help) |
| **Weight and Damage** | How a held thing's weight scales its melee damage (heavier than, lighter than, least and most damage) |
| **Hotspots** | The virtual stock's shoulder, and the shoulder and upper (chest) holsters: their positions and reach, with *Show...* switches that draw them |
| **Hip Holsters** | The hip holsters and the grenade pouch: positions, reach, the holster models |
| **Lightning Gun in Water** | Discharging the lightning gun in water: shock damage to you and others, reach, the electrified water |
| **Weapon Effects** | Programmatic recoil and muzzle flash, enemies' muzzle flashes and smoke, bullet tracers |
| **Weapon Offsets**, **Weapon Weights**, **Fingers and Collisions** (D) | Each held weapon's settings (see [Weapon offsets](#weapon-offsets)) |

**HUD and Menus**

| Page | What's on it |
|---|---|
| **Wrist Gadget** | HUD mode, which arm, size and placement |
| **Screens** | The wrist gadget's screen (level and stats, light, CRT look, glow, messages on the wrist); the weapons' ammo screens (weapon text, margin, CRT look); map boards as CRTs and their hue |
| **Colours** | The Player Effects Hue and saturation (that the force grab, teleport arc, crosshair and menu laser follow); the gadget's screen and casing; the iron sights, force grab, teleport arc, crosshair and menu laser hues; the iron sights' and the force grab's saturation |
| **Status Bar** | HUD mode, status bar hand, scale, offsets and angles |
| **Crosshair** | Crosshair type, depth, size, alpha, hue, height offset |
| **Menu** | Menu scale and distance, VR menu style, laser hue, row spacing, menu height, live preview, reopen where left |

**Sound** (Advanced Settings > Setup; Volume, Music Volume and Spatial Audio: Options > HUD, Haptics and Sound): Steam Audio's spatial sound (HRTF, occlusion, air absorption, room
reverb, sounds from your hands, Doppler, near field), the underwater muffle and the mix limiter.

**Tips** (Advanced Settings > Setup): the first-time tips (distance, line of sight, delay, time shown, the panel), *Show Tips
Again*.

**Debug** (D): the checklist, voice notes, and the Views, Logging, Profiling and Memory, Reports, Tools and Tests
pages. Tests > *Ragdoll Behaviours* sets each active-ragdoll behaviour going on the nearest grunt, enforcer, knight,
death knight, ogre or zombie (`vr_ragdoll_act <name>`; the console says whether it began).

**Graphics**

| Page | What's on it |
|---|---|
| **Graphics** | Which [preset](#graphics-presets) the settings match, and a link to the presets; anti-aliasing, smooth textures, fence coverage, relit maps, headset contrast (gamma: Options > Display and Graphics); links to the pages below; the performance profile and the FPS counter on the gadget (the memory log is on Debug - Profiling and Memory) |
| **Relighting** | Relighting maps in the game: this map or many, the light sliders, the progress ([RELIGHTING.md](RELIGHTING.md#relighting-in-the-game)) |
| **Teleporters** | Teleporter views and seamless teleporters (walking through), enemies seeing and shooting through them, the gates' look |
| **Retro Textures**, **Retro Lighting** | The retro look: blocky, palette-snapped textures per category of thing, and banded, dithered or blocky light (presets: Software Quake, Blocky Lightmaps, Banded and Dithered) |
| **Recording** | The desktop window's view for recording (smoothing, zoom, field of view, the spectator camera), slow motion for footage, highlight markers ([vr-port/TRAILER.md](vr-port/TRAILER.md)) |
| **Lights** | Light contrast, coloured lights, dynamic lights (falloff, uncapped, on models, angle); the lights of muzzle flashes, explosions, projectiles, lava nails, lightning beams, torches (count, brightness, shadows) and ammo screens |
| **Shadows** | Shadow-casting dynamic lights and map lights (count, detail, strength), muzzle-flash shadows, your shadow, softness, distance, atlas, bias, statistics; blob shadows |
| **Surfaces** | Light sheen and its anti-aliasing; bump maps (depth, in map light, real light directions, on models); parallax (depth, distance, items, models); detail textures |
| **Liquids** | Waves, reflection, refraction, glints, lava glow, real waves, shoreline foam, heat haze; under water (caustics, the view, wobble); splashes, rings, ripples and water sounds. *Shoreline Foam Settings*: each liquid's foam (water, lava, slime: on, opacity, frequency, strength, breathing, colour, foam particles) |
| **Post-processing** | Bloom (threshold, size, white and coloured lights, adapt); tone mapping, exposure, colour grade, dither |
| **Models and Effects** | Model lighting, models lit as the world, directional ambient, rim light, hands' least light, weapon reflections; screen, text and sight glow, sight hue; soft particles, decals, gib blood |
| **Particles** | Particles on/off, Quake VR particles, particle multiplier; large fireballs per explosion; *Explosion Debris* (physical chunks) and *Fire Particles* pages |
| **Transparency** | No vis (debug), water, lava, teleporter and slime alpha |

## Graphics presets

**Options > Graphics Presets** (also linked from Advanced Settings > Graphics) sets all the graphics settings at
once: shadows and dynamic lights, the look (contrast, bloom, tone mapping, sheen), lights from torches, flames and
projectiles, bumps and parallax, carved bullet holes, permanent marks, ambient occlusion, particles, liquids,
teleporter views and the heat haze. It never touches comfort, gameplay, your body, calibration or sound. Change single
settings afterwards to taste. Its first line says what the settings match now: a preset's name, *My Settings*, or
*Custom*.

| Preset | Shadowed dynamic lights | Map lights casting shadows | Shadow size, distance | What else | GPU |
|---|---|---|---|---|---|
| Off (Quake) | none | none | – | Quake's own look: flat lights, no bumps, AO, bloom, tone mapping, liquid effects | 1.3 ms |
| Low | 2 | none | 256, 1024 | no bumps, parallax, AO, carved holes, refraction, teleporter views, heat haze; fewer lights from things | 1.4 ms |
| Medium | 4 | 2 | 512, 1536 | everything (parallax without its depth, as in High: things meet the surface, not its relief) | 2.0 ms |
| High (as shipped) | 8 | 4 | 1024, 3072 | the shipped defaults (the parallax depth write off since config 192) | 2.0 ms |
| Ultra | 12 | 6 | 1024, 4096 | the parallax depth write (things meet the relief), more torch lights, particles at full resolution, the finer bloom, more parallax steps | 3.6 ms |
| Standalone | none | none | 256, 768 | for a standalone headset (picked on the Quest's first start): Low, then a steady 72 fps first: 0.9 of the eye size with dynamic resolution (floor 0.65), no MSAA, TAA, bloom, order-independent transparency, heat haze, reflections or rim light, dynamic lights Quake's way, 24-bit depth, and fewer particles, marks, small gibs, limbs and ragdolls | – |

GPU: the eyes' GPU time a frame in a 90 Hz benchmark of an Arcane Dimensions fight (`play_ad_tfuma_fight`,
2048-pixel eyes, a fast card). In a firing range fight with gore Low and Medium take 55% and 66% of High's; the CPU
time hardly changes (it is the game's, not the drawing's).

**My Settings:** the first time you pick a preset, your own values of every setting a preset changes are kept (in
`graphics_my_settings.cfg` in the game folder, next to `ironwail.cfg`). Switching between presets never changes them.
*My Settings* sets them all back exactly; *Save as My Settings* (press it twice) keeps the current values instead.
Standalone also sets settings the other presets leave alone (the image size, MSAA, the light paths): their values from
before are kept in `standalone_my_settings.cfg` and set back when you pick another preset or *My Settings* from it.
Standalone level 0 targets 72 Hz on Quest 3 and 3S. Use `vr_standalone_preset 1` for 90 Hz on either one.
`vr_standalone_preset 2` targets 72 Hz on Quest Pro and Quest 2. Quest 2 is untested, and the largest
maps may exceed its 6 GB of memory.

Everything else on the Graphics pages has its own switch or slider. Anti-aliasing is not part of a preset (Options
> Display and Graphics): 2x instead of 4x saves about 15% of the GPU time. For the cost of each effect, see the
profiler in [INSTALL.md](INSTALL.md#performance).

## Weapon offsets

Each weapon model has its own set of settings: where it sits in the hand, where the hand sits on it, the muzzle,
where the other hand holds it two-handed, the ammo screen, and its weight. **Advanced Settings > Weapons > Weapon
Offsets (Held Weapon)** (Menu Detail: Developer) edits the weapon your main hand is holding. Open it while holding the weapon in a game.

The main page has the weapon's title, *Edit the Other Hand's Weapon* (every page has it), *Inherit From* (use
another weapon's settings), **Posing Mode** (pose the weapon in your hand, its hotspots, or it in a holster), and a
page for each part of its settings:

- *Edit the Other Hand's Weapon* switches to the off hand. The pages show the weapon held when they were opened, so
  reopen them after changing weapons. With an empty hand, only **The Hand** is offered: it moves the hand model.
- **Hand and Grip:** where the weapon sits in the hand (offset, angles, scale, hide the hand), the tuning aids (Show
  Controller, its laser, the controller preview), the hand and weapon moved together, and the hand moved alone.
- **Fingers:** how the fingers wrap the weapon (automatic or manual curls), each finger's bias, the thumb's place.
- **Muzzle and Sights:** *Align Sights to My Aim*, the dominant eye, the sight line, where shots start (Muzzle) and
  where they go (Shot Pitch and Yaw).
- **Two-Handed and Hotspots:** whether the other hand may hold it, its hotspots (grip, blade, cup) and how that hand is
  drawn there, and the two-handed aim.
- **Virtual Stock:** how the aim turns while the weapon is steadied at your shoulder (*Stock Pitch*, *Yaw*, *Roll*,
  0 by default; `vr_wofs_stock_pitch|yaw|roll_NN`), how far the stock steadies it now, and the virtual stock's
  settings for every weapon.
- **Ammo Screen:** position, angles and scale, shown or hidden.
- **Holstered:** how it lies in each kind of holster, with a preview.
- **Effects:** recoil, muzzle flash and tracers for a model without its own.
- **Weight, Melee and Throwing** opens Weapon Weights: its mass, balance, spring, melee and throw damage.
- **This Weapon:** **Print Changes to Console** (prints this weapon's settings that differ from the defaults, as
  `vr_wofs_...` lines to copy into a config or send to the author), and **Reset This Weapon**.

In the console these are the `vr_wofs_<setting>_<NN>` variables, where `NN` is the weapon's slot. They are saved in
your config like everything else.

## Controls and bindings

Controller buttons are ordinary Quake keys, so they can be bound to any command or alias, in **Options > Locomotion
and Controls > Controller Bindings** or **Options > Keyboard, Mouse and Controller > Key Setup** (press the
controller button when asked for a key) or with `bind` in the console. They are named after a gamepad's buttons, **by role**: the main hand is the gamepad's right half, the off hand its left half. With *Left
Handed* on, nothing needs rebinding.

| Control | Main hand key | Off hand key | Default (main / off) |
|---|---|---|---|
| Trigger | `RTRIGGER` | `LTRIGGER` | `+attack` / `+offhandattack` |
| Grip | `RSHOULDER` | `LSHOULDER` | `+grabmain` / `+graboff` |
| A / X | `ABUTTON` | `XBUTTON` | `+jump` / unbound (no reload button in VR: a gun reloads at its holster, or by hand) |
| B / Y | `BBUTTON` | `YBUTTON` | `impulse 10` / `impulse 12` (next / previous weapon) |
| Stick click | `RTHUMB` | `LTHUMB` | `vr_kick` (the kick: front, jumping, a stomp looking down) / `+speed` (run/walk) |
| Stick | turns; up/down are `DPAD_UP` / `DPAD_DOWN` (`+moveup` / `+movedown`: swim up and down); on foot, flicked straight up: nothing by default, or the kick (Options > Locomotion and Controls > *Turning Stick Up*, `vr_stick_up` 1) | moves | |
| Menu button | Escape (not rebindable) | | |
| Both sticks clicked together | the menu, as the menu button (Options > Locomotion and Controls > *Menu Button*) | | |

- **Index controllers** have no menu button, so their left B opens the menu. **Quest (Touch) controllers under
  SteamVR** reach the game as Index controllers (SteamVR keeps the Touch menu button for its dashboard), so there
  the left Y opens the menu; under Virtual Desktop's VDXR they are Touch controllers and the left menu button opens
  it. **Vive wands** use the trackpads as
  sticks and their clicks as A/X, and the right menu button as B. **Windows Mixed Reality** controllers use the
  trackpad clicks as A/X and the right menu button as B. **Pico, Vive Cosmos and Focus 3, HP Reverb G2, Samsung
  Odyssey and Steam Frame** controllers get their own bindings when the runtime offers their profile
  (`vr_xr_vendor_profiles 1`, the default), each with its left menu button as the menu (the Steam Frame's: the left
  view button or the right menu button; its left d-pad's down and up are A/X and B/Y there, its bindings by Kasper
  Olesen, tested on the headset).
- **Controls that act as a gamepad's** (the left trigger jumps, the grips change weapons, A does nothing): another
  config's gamepad bindings over the VR ones. At each start, after every config (`autoexec.cfg` too), a controller
  with no grab on any of its keys gets the VR bindings again, said in the console (`vr_bindings_guard 1`, the
  default; 0 never). Another source port's `autoexec.cfg` or `config.cfg` in `id1` is not run (see below). Debug > Logging > *Restore
  Controller Bindings* (`vr_bindings_reset`) sets them by hand. `qvr_openxr.txt` (in `quakevr`) names the controller
  profile the runtime plays each hand as, and the buttons' bindings.
- **Menu Button** (Options > Locomotion and Controls, and Advanced Settings > HUD and Menus > Menu; `vr_menu_button`): for a controller whose menu
  button never reaches the game (a Pico under SteamVR, which keeps it for its own menu). *Or Both Sticks* (the
  default): click both sticks together, within a third of a second. *Hold Y* / *Hold B*: hold it for a moment in
  the game (its own action happens first). *Y*: Y is the menu button (no previous weapon, voice notes or reel on
  it). Each opens the menu, and closes it from any page; *Menu Button Only* turns them off.
- **Useful extra commands to bind:** `+teleport` (with *Teleport* on), `vr_flashlight_toggle`, `+vr_note` (record a
  voice note from any key).
- **Desktop keys** (flat-screen play and testing): `k`/`l` grab with the left/right hand, `o`/`i` flick-reload, `m`
  records a voice note (flat-screen play: `r` reloads, `n` changes ammo), and the mouse buttons fire the two hands.
- The default bindings are in `quakevr\vr_bindings.cfg`. They are applied once, on top of any config you had
  before. *Options > Reset Controls and Every Setting* applies them again.

## The console

Open it with `~` on the desktop keyboard (the desktop window needs focus). Type a variable's name to see its value
and default, and `name value` to set it. Ironwail's tab completion lists the `vr_` variables. Settings are saved
when you quit.

## Important settings by topic

Defaults marked "shipped" are Quake VR's tuned values (from `vr_defaults.cfg`), which differ from the engine's
built-in ones.

### Comfort and movement

| Variable | Default | |
|---|---|---|
| `vr_snap_turn` | 0 | degrees per snap turn; 0 is smooth turning |
| `vr_turn_speed` | 3.25 | smooth turning speed |
| `vr_enable_joystick_turn` | 1 | 0 turns only in real life |
| `vr_movement_mode` | 1 | move towards: 1 the head, 0 the moving stick's hand, 2 the left hand, 3 the right hand, 4 the torso |
| `vr_deadzone` | 10 | stick deadzone, percent |
| `cl_alwaysrun`, `cl_forwardspeed`, `cl_movespeedkey` | | run by default, walk speed, run multiplier |
| `vr_teleport_enabled`, `vr_teleport_range` | 0, 400 | teleport: 1 bind `+teleport`; 2 Smooth + Teleport (the turning stick's forward aims) |
| `vr_roomscale_move_mult` | 1 | room-scale movement ratio |
| `vr_roomscale_jump` | 1 | jump for real |
| `vr_lean_radius` | 12 | how far (units) your head can lean before the body follows |
| `vr_swim` | 1 | swimming with arm strokes |

### Body and calibration

| Variable | Default | |
|---|---|---|
| `vr_height_calibration` | 1.646 | your height in metres (*Set Height Now*) |
| `vr_world_scale` | 1.2 (shipped) | size of the world around you |
| `vr_floor_offset` | -21 | floor height |
| `vr_stick_swap` | 0 | 1: the right stick moves and the left turns (*Swap Stick Functions*, on Body and Display; *Handedness* on Body and Display sets it too) |
| `vr_gadget_arm` | 0 | the wrist gadget's arm: 0 left, 1 right |
| `vr_flashlight_side` | 0 | the hip the torch hangs on: 0 left, 1 right |
| `vr_body_mode` | 3 (shipped) | 0 off, 2 torso and arms, 3 full body |
| `vr_body_build` | 1 | 0 lean, 1 athletic, 2 brawny, 3 feminine (Player Appearance > Body Shape) |
| `vr_body_bracers` | 0 | the forearms' leather bracers and the wrist gadget's straps; 0 bare forearms, the skin running on into the hands (Options > Player Appearance: Bracers; with the jointed hand) |
| `vr_skin_tone` | 0 | the skin of the hands and arms darker (-1) or lighter (+1); 0 as painted (Options > Player Appearance) |
| `vr_gloves` | 0 | leather gloves on the jointed hands: 0 none, 1 fingerless (fingertips bare, in the skin tone), 2 full; with bare forearms a cuff over the wrist (Options > Player Appearance) |
| `vr_glove_hue`, `vr_glove_saturation`, `vr_glove_lightness` | 25, 0.45, 0.2 | the gloves' colour (hue in degrees; saturation and lightness 0..1); the hand's own shading kept |
| `vr_body_torso_back`, `vr_body_legs_back` | 0.07, 0.3 (shipped) | body placement, metres behind your head |
| `vr_bodycal_upper_arm`, `_forearm`, `_shoulders_back/_up/_out`, `_shoulder_rise`, `_swing` | 0 | Body Calibration's measurements (cm, metres, degrees; 0 lengths: not calibrated) |
| `vr_body_tweak_upper_arm`, `_forearm`, `_shoulders_back/_up/_out`, `_shoulder_rise`, `_swing` | 0 | your tweaks on top of them, the same units (uncalibrated: on the default body) |
| `vr_flashlight` | 1 | the flashlight: 0 off, 1 Immersive (on the belt), 2 Always on Head (worn at the temple on `vr_flashlight_side`'s side; the trigger at it switches it; on when chosen and at a fresh start) |

### Weapons, throwing and melee

| Variable | Default | |
|---|---|---|
| `vr_gunangle`, `vr_gunyaw` | 39.5, 4 | main hand's weapon pitch and yaw to the controller |
| `vr_offhandpitch`, `vr_offhandyaw` | 40.25, -4 | the same for the off hand |
| `vr_weapon_grip_mode` | 0 | 1 sticky grip |
| `vr_2h_mode` | 2 | two-handed: 0 off, 1 basic, 2 virtual stock |
| `vr_2h_handoff` | 1 | two-handed hand-off |
| `vr_holster_weapons_draw_hip`, `_upper`, `_shoulder` | 1, 1, 0 | each pair's holstered guns drawn (0: hidden, still taken and put away there) |
| `vr_reload_mode` | 3 | reloading: 0 none, 1 all holsters, 2 hip holsters, 3 immersive (flat screen: 0 off, else on) |
| `vr_crosshair` | 0 | 0 off, 1 dot, 2 laser, 3 soft laser |
| `vr_weapon_throw_velocity_mult` | 1 | throw speed |
| `vr_throw_gravity` | 9.81 | thrown things' gravity; 0 is Quake's |
| `vr_throw_assist` | 1 | throw aim assist |
| `vr_forcegrab_mode` | 1 | force grab |
| `vr_forcegrab_button` | 0 | the force grab's button: 0 trigger, 1 grip (keep it held to catch, or grip again) |
| `vr_forcegrab_aim` | 0 | what aims it: 0 the fingers' direction, 1 the open palm's |
| `vr_forcegrab_leniency` | 1 | its aim's width and its reach together: 0.5 (11 degrees, 5 m) to 2 (44 degrees, 20 m); 1 is 22 degrees, 10 m (on a flat screen 15 degrees, 7.5 m) |
| `vr_melee_speed`, `vr_melee_wrist_speed` | 3, 1.1 | how fast (m/s) the striking hand (a weapon's swing 1.25x, a stab 0.75x) and its wrist must move for a blow |
| `vr_parry`, `vr_bash`, `vr_headbutt`, `vr_deflect` | 1 | parry, bash, headbutt, batting projectiles |
| `vr_posestudio_reach` | 2.5 | the Pose Studio: the armed humanoid nearest within this many metres is the one edited |
| `vr_agrunt_poses` | "" | the Pose Studio's pose keys changed from the shipped ones (kept between sessions; Reset Pose, Undo, Cancel there) |
| `vr_posestudio_live_loop`, `vr_posestudio_live_speed` | 0, 1 | the Pose Studio's Live mode: the loop played (0 all, 1 aim and fire, 2 reload, 3 run, 4 strikes, 5 pickup) and its speed (0.1..1); the panel's Loop and Speed set them |
| `vr_posestudio_live_follow` | 1 | Live, paused: a dragged part follows your hand at that frame (the key moves by the drag over its share there); 0: the key moves by the drag |
| `vr_posestudio_live_walk` | 1 | Live, paused: the sticks walk and turn, scrubbing while a grip is held on nothing (or a hand is at the panel); 0: the sticks scrub |
| `vr_posestudio_panel` | (empty) | The panel where you put it with its top bar (grip "Move"), from your head; Recentre empties it |
| `vr_posestudio_panel_folded` | 0 | The panel folded to its top bar (Fold / Unfold) |
| `vr_agarms_pole_key` | 10 | An elbow set in the Pose Studio weighed this much against the wrist's comfort and the arm's limits (4 before) |
| `vr_posestudio_live_warm` | 0.4 | Live, paused: seconds of the tape played again before the frame with your edit (so the arms' easing sees it as in a fight) |

**Setting armed humanoids' grips by hand (the Pose Studio).** Advanced Settings > Combat > Armed Grunts > Grip Editor > Drag
Mode (or the Debug menu's Pose Studio, or `vr_posestudio`). The armed
grunts and enforcers hold still. Walk up to one: its weapon gets a blue wire box, its hands orange ones, its elbows
violet ones, its chest a faint green one (a white dot is where each of your controllers takes things: your drawn hand
stays outside its body). Put a controller in a box (it turns yellow, a tick) and hold the grip: the box turns green and
follows your controller, moved and turned. Let go: it stays there, in the pose shown on the panel.

- **Grab: Everything / Weapons / Limbs** (the panel, or either stick's click): what a grip takes; the others dim. In
  Everything a hand or an elbow inside a weapon's box is taken before the weapon.
- **Pick the pose first**, on the panel's top rows: **< Pose / Pose >** steps through the poses its weapon has (Idle /
  Carry or Port Arms, Aim / Ready / Guard, Run, Pickup, and each strike: Jab, Cross, Hook, Uppercut for the fists;
  Overhead, Diagonal, Horizontal, Backhand for a melee weapon; Saw Thrust; Dual Strike with two). The monster shows it,
  held. A strike has three keys: **< Key / Key >** steps its wind-up, blow and follow-through; **Play** plays the
  whole strike in place (no blow dealt) to see it move.
- The **weapon**: move and turn it: that is where it is in this pose (the hand follows it). **Weapon: Grip** on the panel
  instead turns it in its hand (the hand stays still; let go: back on the pose, the hand holding it the new way).
- A **hand on a weapon**: move and turn the hand on it: where along the handle and how the fist closes round it. The
  left hand on a two-handed weapon's front grip sets that grip. A **fist or a free hand**: where it is in this pose.
- An **elbow**: pull it the way it should point (the arm bends that way as far as its wrist allows).
- The **chest**: push or pull it to lean the body, carry it round or twist your wrist to turn it (about its waist; the
  arms ride it).

The panel to your left (touch a button, pull the trigger): the pose rows above, **Reset Pose** (this pose's keys back
to the shipped ones), **Every Weapon / This Weapon** (a grip change for every weapon that kind holds, or for this weapon
only), **Reset Grips**, **Copy > Enforcer / Copy > Grunt** (this kind's poses and grips laid on the other kind, scaled
to its body), **Undo** (also B/Y), **Frozen** (off: watch them move live; poses are edited held), **Cancel** (everything
back as it was on entering) and **Done** (also the menu button: the changed grips and pose keys printed as code for the
shipped defaults, and written to `quakevr/proposed_defaults/agrunt_poses_<time>.txt`). Your changes are kept in
`vr_agrunt_grips` and `vr_agrunt_poses` meanwhile (`vr_agrunt_pose_dump` prints the keys).

**Live: fixing what glitches in a fight.** A pose can look right held still and go wrong as the monster moves. Walk up to
one and press **Live: Off** (the bottom row) to turn it on: that monster now fights in place (the others stay frozen;
you are made god and notarget while it plays): its own AI aims and fires at a target circling round it, reloads, runs on
the spot, strikes up close, takes a little pain and picks its weapon up after it is knocked out. **Loop** picks what it
plays (All, Aim+Fire, Reload, Run, Strikes, Pickup); **Speed** slows the game (1x, 0.5x, 0.25x, 0.1x). The panel's top
rows become the tape's, and a readout sits over the panel: what plays, the pose key that weighs most at that moment
(and its share), and the glitch finder's measures with a bar each (green fine, red a glitch): **pen** (an arm inside
the body), **flip** (the elbow swinging round in a frame), **reach** (a hand short of its grip), **grip2** (the off
hand off its second grip), **jump** (a hand or elbow jerking).

1. Let it play a few seconds (the last ~10 s are kept), then **Pause**: the game stops on that frame.
2. Paused, the sticks still walk and turn (walk up close to pose it). Scrub: hold a grip on nothing (or keep a hand at
   the panel) and push either stick left or right (further: faster), or **< 0.5 s / 0.5 s >** and **< Frame / Frame >**.
   Every frame is the one that was played, exactly. The panel's top bar: grip **Move** to put the panel anywhere (it is
   kept there), **Recentre**, **Fold**. A part held back by a limit turns orange and the reason is named over it.
3. Or press **Next Glitch**: it jumps to the worst moment on the tape (again: the next worst), and says what went
   wrong and which key to drag.
4. Grip the weapon, a fist, an elbow or the chest and move it as at a frozen pose: the key named in the readout is the
   one changed, and the frame is played again with it at once (a key that weighs half there moves twice as far, so the
   part follows your hand at this frame). A hand on a weapon still sets its grip.
5. **Play** goes on from where it was paused, with your change; **Live: On** back to frozen poses. Undo, Cancel and
   Done work as before.

### Damage and gore

| Variable | Default | |
|---|---|---|
| `vr_damage_to_enemies`, `vr_damage_to_player`, `vr_damage_self` | 1 | damage multipliers |
| `vr_positional_damage` | 1 | headshots, arm and leg shots |
| `vr_push` | 0.6 (shipped) | all knockback |
| `vr_gore` | 2 | 0 Quake VR's blood only, 1 more, 2 over the top |
| `vr_decals`, `vr_decal_max`, `vr_decal_life` | 1, 768, 240 (shipped) | blood and scorch marks |

### HUD and menus

| Variable | Default | |
|---|---|---|
| `vr_hud_mode` | 1 | 1 wrist gadget, 0 status bar on a hand |
| `vr_sbar_mode` | 1 | status bar on 1 the off hand, 0 the main hand |
| `vr_player_hue` | 100 (shipped) | the hue of your effects: gadget screen, force grab, teleport arc, crosshair, laser |
| `vr_menu_distance`, `vr_menu_scale` | 100, 0.18 (shipped) | menu placement |
| `vr_menu_spacing`, `vr_menu_height` | 2, 1.6 (shipped) | the headset menus' row spacing and height, over Quake's |
| `vr_mirror` | 1 | desktop window: 0 off, 1 left eye, 2 both eyes |

### Graphics

| Variable | Default | |
|---|---|---|
| `vr_graphics_preset` | (not saved) | applies 0 Off (Quake), 1 Low, 2 Medium, 3 High, 4 Ultra, 5 My Settings, 6 Standalone, then goes back to -1 |
| `vr_graphics_preset_save` | (command) | *Save as My Settings* |
| `vr_graphics_preset_status` | (command) | prints which preset the settings match, and when Custom the settings that differ from the nearest |
| `vr_standalone_preset` | (command) | Standalone at a level: 0 Quest 3/3S 72 Hz, 1 Quest 3/3S 90 Hz, 2 Quest 2/Pro 72 Hz. `mine` sets back what it changed (`vr_quest_preset` is its old name) |
| `vr_blood_near`, `vr_blood_near_mult` | 0, 1 | blood made nearer the eyes than this many units makes fewer particles, down to the multiplier at the eye (Standalone's close-up gore cap; 0: off) |
| `vr_relit_maps` | 1 | use the relit maps when present (next map) |
| `vr_bloom` | 0.08 (shipped) | bloom strength |
| `vr_light_contrast` | 2.5 (shipped) | how dark the shade is |
| `vr_normalmaps`, `vr_parallax`, `vr_detail`, `vr_deluxemap` | 1 | bump maps, parallax, detail textures, real light directions |
| `vr_texture_smooth` | 1 | smooth filtering: 1 replacement textures, 2 all textures, 0 as `gl_texturemode` |
| `vr_tonemap`, `vr_exposure`, `vr_grade` | 1 | tone mapping, exposure, colour grade |
| `vr_gamma`, `vr_contrast` | 1 | the headset's own gamma and contrast (the desktop's `gamma`/`contrast` only affect the window) |
| `vid_fsaa` | 4 | anti-aliasing samples (0, 2, 4, 8) |
| `r_wateralpha` | | water transparency (needs water-vised maps) |
| `vr_water_waves` and the other `vr_water_*` | | waves, refraction, caustics, splashes, ripples |
| `vr_water_foam` | 1 | every liquid's shoreline foam (0 off .. 2) |
| `vr_water_foam_*`, `vr_lava_foam_*`, `vr_slime_foam_*` | | each liquid's foam: `_on`, `_opacity`, `_frequency`, `_strength`, `_breathe` (how much the band grows and shrinks), `_breathe_speed`, `_breathe_irregularity` (how unevenly along the shore), `_red`/`_green`/`_blue`, and the foam particles along the shore `_particles`, `_particle_life`, `_particle_opacity`, `_particle_size`. Water 0.5 / 1.75 / 1.75 (opacity, frequency, strength); lava a strong yellow-orange crust; slime a green scum |

### Headset

| Variable | Default | |
|---|---|---|
| `vr_enabled` | 1 (from `quakevr.cfg`) | VR on or off |
| `vr_xr_runtime` | 4 | 4 Auto (the runtime whose app is running: Virtual Desktop's Streamer, SteamVR, Meta's OVRServer; else the system's active one), 0 system default, 1 Virtual Desktop (VDXR), 2 SteamVR, 3 the manifest in `vr_xr_runtime_json`; `vr_xr_runtime_explain` prints Auto's choice |
| `vr_xr_runtime_fallback` | 1 | Auto: when the chosen runtime fails to start, 1 try the other installed ones before playing flat, 2 an idle SteamVR too (trying it starts SteamVR), 0 flat at once |
| `vr_render_scale` | 1 | eye resolution multiplier |
| `vr_upscale` | 1 | below render scale 1: 0 bilinear, 1 FSR 1, 2 NIS |
| `vr_upscale_sharpness` | 0.5 | the upscaler's sharpening, 0 to 1 |
| `vr_upscale_radius` | 40 | the upscaler only within this many degrees of the lens centre, bilinear beyond (0: everywhere) |
| `vr_upscale_sharpen_native` | 0 | at render scale 1: FSR's sharpening (RCAS) alone |
| `vr_foveated` | 0 | foveated rendering: 0 off, 1 conservative (full rate within 45 degrees, 2x2 to 60, 4x4 beyond), 2 balanced (35, 50), 3 aggressive (25, 40) |
| `vr_foveated_inner`, `vr_foveated_outer` | 0 | your own angles instead of the preset's (degrees; 0: the preset's) |
| `vr_foveated_debug` | 0 | shows the shading rates (yellow 2x2, red 4x4) and the upscaler's circle (cyan) in the eyes and mirror |
| `vr_visibility_mask` | 1 | hide lens corners |

## Config files, shipped defaults and resetting

Running with `-game quakevr` executes these, in order, from `quakevr\quake.rc`:

1. **`default.cfg`**: Ironwail's default bindings, then `vr_bindings.cfg` (controller bindings), then
   `vr_defaults.cfg` (Quake VR's tuned settings), and a few display defaults (anti-aliasing 4x, gamma, contrast).
   *Options > Reset Controls and Every Setting* runs this file.
2. **`ironwail.cfg`**: your saved settings. It's written when you quit, and it wins over the defaults.
3. **`quakevr.cfg`**: settings Quake VR's game code needs (gameplay fixes, item scale, opaque lava) and
   `vr_enabled 1`. It runs after your config, so these win.
4. **`autoexec.cfg`**: yours, if you create one, in `quakevr`. Put your personal overrides here: it runs last.

**Other games' configs:** at the start, `autoexec.cfg` (and, with no saved `ironwail.cfg`, the legacy `config.cfg`)
run only from Quake VR's own folder (`quakevr`). One found only elsewhere (`id1` next to a GOG or Steam Quake, a
re-release folder, another base folder) belongs to another source port, and its gamepad bindings would turn the
controllers into a gamepad's: it is skipped, and the console names it once. `vr_foreign_configs 1` (Debug > Logging
> *Other Ports' Startup Configs*; `-foreignconfigs` on the command line) runs them from any folder, as before 1.0.1.
`exec <file>` typed or bound runs a file from any folder; `exec autoexec.cfg` follows the start's rule.

**Shipped defaults:** each line of `vr_defaults.cfg` is `vr_default <variable> <value>`. This sets the variable and
makes the value its default, so resets and presets go back to it. `vr_savedefaults` rewrites the file from the
current settings that differ from the built-in defaults. Personal settings are left out: your height, the runtime,
the microphone and the per-weapon offsets.

**Proposing your settings as defaults (developers):** *Debug > Save My Settings as Defaults*, `vr_propose_defaults`,
or the menu's corner button *Save Default* (shown at Menu Detail: Developer only; press it twice within 3 seconds; it
then says *Saved N*) writes every setting that differs from its shipped default to
`quakevr/proposed_defaults/<date>_<time>.cfg`, for review. Nothing changes in the game. One line a setting,
`name "value" // default "old", <menu row>, archived|not archived`, grouped by menu page, then the weapon slots
(`vr_wofs_*`), the held object slots (`vr_prop_*`) and the settings not in the menus (by name prefix). Rows that look
personal (calibration, comfort, height, handedness, the hands' angles, the body, the menus' own state) end in
`personal?`, debug aids (debug, test, show, dump, profile, trace, mock) in `debug?`: the reviewer filters those and
promotes the rest to the shipped defaults (`vr_cvars.inc`, `quakevr/data/weapons.txt`, `quakevr/data/props.txt`, `vr_defaults.cfg`).

**When defaults change in an update:** a setting still at its old default moves to the new one, once. A setting you
changed yourself is left alone.

**Resetting:**

- Everything: *Options > Reset Controls and Every Setting*, or quit and delete `quakevr\ironwail.cfg`.
- One variable: `reset <name>` (back to its shipped default).
- One weapon's offsets: *Reset This Weapon* on the Weapon Offsets page.
- The swimming settings: *Reset Swimming to Defaults* on the Swimming page.

## Diagnostic commands

| Command | What it does |
|---|---|
| `vr_status` | Runtime, tracking, eye resolution, hand angles, hotspots, grab and two-handed state |
| `vr_restart` | Restarts the VR session (after starting the runtime or putting the headset on) |
| `vr_dumpview` | The drawn hands, weapons and finger curls |
| `vr_profile 1` / `2`, `vr_profile_dump` | Per-frame CPU and GPU timings to `quakevr\profile\` (2: also on the wrist) |
| `vr_memstats` | GPU and game memory, live graphics objects, average frame time. `vr_memstats_log` writes a row a minute. |
| `vr_water_foam_info` | The shoreline foam particles: the map's shore segments, those near you, the last frame's spawned, how many the rates ask to be alive (capped at 600), their cost |
| `vr_shadow_stats 1` | Shadow lights, faces and cost each second |
| `vr_shadow_layered 0` / `1`, `vr_shadow_layered_check 20` | Shadow casters drawn a face at a time / once per light (default); both ways compared in one frame |
| `vr_light_test`, `vr_particle_test <0..11>`, `vr_gore_test` | Spawn a light, a particle effect or gore in front of you |
| `vr_body_debug 2` / `3` | A copy of your body's pose in front of you (facing you, or from the side) |
| `vr_show_hip_holsters 1` (and `_upper_`, `_shoulder_`, `vr_show_virtual_stock`) | Show the holsters and the virtual stock |
| `vr_note_devices` | List microphones for voice notes |
| `vr_debug_throw 1` | Print each throw's measurement |
| `vr_ragdoll_act <name>` | An active-ragdoll behaviour (a death by zone, a stumble, a crawl, a lost limb, a swim, a ledge hang, a stagger, a get-up, ...) on the nearest supported monster, and whether it began; no name: the list (Debug > Tests > Ragdoll Behaviours) |
| `vr_menu_press <page> > <button>` | A menu button pressed from the console (tests) |
| `developer 1` | More messages: force grab pulls and catches, throws |

For the rest, the developer notes in [vr-port/](vr-port/) describe each system and its variables:
[PLAYTEST.md](vr-port/PLAYTEST.md) (the playtest guide), [LIGHTING.md](vr-port/LIGHTING.md),
[archive/GRAPHICS.md](vr-port/archive/GRAPHICS.md), [THROWING.md](vr-port/THROWING.md), [IK.md](vr-port/IK.md), and the
`ROUND*.md` notes.
