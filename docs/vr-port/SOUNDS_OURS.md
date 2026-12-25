# Sounds made or found by us

Every sound in `quakevr/sound/` that is not an id Software / expansion original: synthesised by a script in
`Misc/quakevr/`, derived from a recording, or downloaded (all CC0; details and cut times in CREDITS.md). Made for
Vittorio to audit and suggest better replacements. The sources of the downloaded ones are not in the repository (each
script's header has the link); rerun a script to regenerate its files. All synthesised files are 22050 Hz mono 16-bit;
the cut recordings are 22050 Hz, or 44100 Hz where the clicks are bright (autopump, reload_shell_in, reload_ssg).

Columns: files (variants collapsed as `name1..n`), length (min-max seconds, sample rate if not 22050), how made, what
it is for, where used (`file:function`; QC `world.qc` precaches, engine `.cpp`; cvar if one controls it). Usage was
found by grepping `Quake/` for each path, and for the engine's material tables (`vr_physsound.cpp`), so a
sound played by a constructed name may list only its table.


## Weapons

| Files | Category | Length | How made | For | Used (file:function) | Cvar |
|---|---|---|---|---|---|---|
| `vr/glass_hit1.wav` .. `glass_hit3.wav` | impacts | 0.23-0.40 s, 44100 Hz | downloaded (CC0, Freesound: a hard glass impact, a small crack, glass shards on a floor; CREDITS.md "Glass sounds"), cut by `Misc/quakevr/make_glass_sounds.py` | a shot lamp's glass hit (three takes) | vr_shootlights_client.cpp:glassSound | `vr_shootlights_hit_volume` |
| `vr/glass_break1.wav` .. `glass_break3.wav` | impacts | 1.20-1.31 s, 44100 Hz | downloaded (CC0, Freesound: a light bulb dropped on concrete, a fluorescent tube breaking, a fluorescent tube dropped), same script | a lamp breaking (three takes) | vr_shootlights_client.cpp:glassSound | `vr_shootlights_break_volume` |
| `vr/dyn_blast.wav` | explosions | 1.10 s | synthesised by `Misc/quakevr/make_dynamite_sounds.py` | single stick blast | vr_debris.cpp | |
| `vr/dyn_heavy.wav` | explosions | 1.75 s | same generator | bundle blast | vr_debris.cpp | |
| `vr/widowmaker_shot.wav` | enemyfire / guns (yours) | 0.62 s | hand-edited by the author (2026-10-19) from `make_adweapon_sounds.py`'s output: do not regenerate | Arcane Dimensions Widowmaker Gatling shot (auto shotgun punch, bolt clacks) | vr_ad_bridge.qc:AD_WorldSpawn; vr_ad_bridge.qc:AD_FireWidowmaker |  |
| `vr/nailpistol_shot.wav` | enemyfire / guns (yours) | 0.32 s | synthesised: `Misc/quakevr/make_nailpistol_sounds.py` (noise crack, falling-sine thump, two slide clacks; fixed seed) | the nail pistol's shot, played over id's `weapons/spike2.wav` pitched to 135% | vr_nailpistol.qc:VR_NailPistol_Precache; vr_nailpistol.qc:W_FireNailPistol | `vr_nailpistol_volume` |
| `vr/xbow_bolt_in.wav` | handling | 0.45 s | hand-edited by the author (2026-10-19) from `make_adweapon_sounds.py`'s output: do not regenerate | AD crossbow's next bolt morphing into its groove | vr_adcrossbow.cpp:file scope | `vr_adgun_crossbow_bolt_sound` |
| `vr/burst1.wav`, `vr/burst2.wav`, `vr/burst3.wav` | enemyfire / guns (yours) | 0.12-0.14 s | downloaded: itch.io, Snake's Authentic Gun Sounds (SnakeF8, https://f8studios.itch.io/snakes-authentic-gun-sounds: "All sounds can be used commercially, and credit is not needed"; the author calls it public domain), `Isolated/7.62x39/WAV/762x39 Single Isolated WAV.wav`, cut by `make_burst_alt_sounds.py` (its "dry" set: the shot's first 0.12 s, three speeds) | the burst rifle's rounds (a grunt's and yours), with the gunfire layers (vr_gunsfx.cpp shots: thump, tick, room tail) | vr_enemyguns.qc:VR_EnemyGuns_Precache; vr_enemyguns.qc:VR_BurstSound |  |
| `vr/headshot.wav` | impacts | 0.42 s | synthesised: `Misc/quakevr/make_sounds.py` | headshot confirmation tick | weapons.qc:PositionalHeadshotFeedback; world.qc:worldspawn | `vr_headshot_sound` |
| `vr/shell_tink1.wav`, `vr/shell_tink2.wav`, `vr/shell_tink3.wav` | handling | 0.22-0.24 s, 44100 Hz | downloaded: Freesound 147261 *Shotgun shell ejection.aif* (JohnDelayniKIng), CC0, three single impacts cut by `Misc/quakevr/make_foley_sounds.py` (2026-12-06) | a spent shotgun shell landing (one impact per bounce) | vr_reload.qc:VR_Reload_Precache; vr_reload.qc:VR_Reload_Impact; vr_shells.cpp:file scope |  |
| `vr/shell_plip1.wav`, `vr/shell_plip2.wav`, `vr/shell_plip3.wav` | handling | 0.20 s | derived: `Misc/quakevr/make_sounds.py` pitches up the recorded plip1/plip3/plip4 (Freesound, see Water) | a spent shell dropping into water | vr_shells.cpp:file scope |  |
| `vr/autopump_back.wav`, `vr/autopump_home.wav` | handling | 0.10-0.14 s @44k | downloaded: OpenGameArt, zer0_sol, Shotgun Reload Sound effects, CC0, `Rack.mp3`, cut by `make_autopump_sounds.py` | shotgun auto-pump's two clacks | vr_autopump.cpp:file scope | `vr_autopump_sound` |
| `vr/blade_hot.wav`, `vr/blade_quench.wav`, `vr/blade_sizzle.wav` | handling | 0.50-1.40 s | synthesised: `make_hotblade_sounds.py` (noise bursts, inharmonic partials; blade_hot a semitone down, 2026-12-06) | incandescent blades: heating in a flame, glowing red-hot, quenched in water | vr_hotblade.qc:VR_HotBlade_HandTick; weapons.qc:W_Precache; vr_hotblade.qc:VR_HotBlade_Lying |  |
| `vr/burn_loop.wav`, `vr/burn_catch.wav` | ambient | loop, whoosh | synthesised: `Misc/quakevr/make_burn_sounds.py` (filtered noise and crackles, fixed seed; the loop has a cue point) | grass, hanging moss and cobwebs burning: the crackle at the fire's front, the whoosh of a lot catching at once | vr_burnfx.cpp:prepare | `vr_burnfx_sound` |
| `vr/magholster_draw.wav`, `vr/magholster_zip.wav` | handling | 0.30-0.42 s | synthesised: `make_magholster_sounds.py` (numpy) | magnetic holsters: weapon flying home / drawn on its chain | vr_magholster.qc:VR_MagHolster_DrawSound; weapons.qc:W_Precache; vr_magholster.qc:VR_MagHolster_Launch | `vr_magholster_zip_volume`, `vr_magholster_draw_volume` |
| `vr/flashlight_attach.wav`, `vr/flashlight_detach.wav`, `vr/flashlight_off.wav`, `vr/flashlight_on.wav` | handling | 0.16-0.37 s, 44100 Hz | downloaded: Kenney *RPG Audio* (`metalClick`; the attach is the detach reversed, 2026-12-07) and Kenney *Interface Sounds* (`switch_002`, a push-button's press and release: the on a semitone up, the off a semitone down, 2026-12-07), CC0, cut by `Misc/quakevr/make_foley_sounds.py` | weapon-mounted flashlight: its clamp latched onto a gun, and unlatched off; its button switched on and off | vr_magholster.qc:VR_MagHolster_Press; vr_flashlight.cpp:clipOn; vr_flashlight.cpp:clipOff; vr_flashlight.cpp:toggle |  |
| `vr/flashlight_flip.wav`, `vr/flashlight_grab.wav` | handling | 0.08-0.10 s | synthesised: `make_flashlight.py` (the flip a swoosh alone, 2026-12-06) | weapon-mounted flashlight: flipped in hand, grabbed | vr_magholster.qc:VR_MagHolster_Press; weapons.qc:W_Precache; vr_flashlight.cpp:clipOn; vr_flashlight.cpp:clipOnHead; vr_flashlight.cpp:clipOffHead; vr_flashlight.cpp:clipOff; vr_flashlight.cpp:flip (+3 more) |  |
| `vr/saw_cut.wav` ... `vr/saw_start.wav` (7) | impacts | 0.80-6.45 s | downloaded: BigSoundBank, Joseph Sardin, CC0, 0982 Chainsaw (Starting) and 0707 Chainsaw #2, cut by `make_chainsaw_sounds.py` (loops crossfaded, cue points) | the ogres' chainsaw: pull, start, idle, run, cut, stall | vr_chainsaw.qc:VR_Chainsaw_Precache; vr_chainsaw.qc:VR_Chainsaw_Frame; vr_chainsaw.qc:VR_Saw_PropRuns; vr_chainsaw.cpp:file scope; vr_chainsaw.qc:VR_Saw_PropThink; vr_chainsaw.qc:VR_Chainsaw_StartAll |  |
| `vr/drill/start.wav`, `vr/drill/stop.wav`, `vr/drill/bind.wav`, `vr/drill/flesh.wav` | enemyfire / guns (yours) | 1.00-5.81 s | downloaded: Freesound CC0 previews (CREDITS.md "Drill sounds"): 453260 kyles (the cord and catch), 637387 kyles (a cut-off saw's motor: the start's tail, the spin down, the bog), 870687 CHallSmith (the bind's knock), 185579 lonemonk (a chainsaw in a log, muffled: flesh); cut, layered, levelled by `make_drill_recorded.py` (the bind's thump synthesised; flesh a loop with a cue point); `vr/drill/flesh_motor.wav` (`run.wav` slowed to 0.86 with `flesh.wav` under it, the same script) | the drill (drillsound): the cord's start, out of fuel, bound in a tough foe, the bit in a body (`flesh_motor`: a monster's, which has no motor of its own beside it) | vr_chainsaw.cpp:VR_Saw_Frame; vr_chainsaw.cpp:VR_Saw_PropRuns; vr_chainsaw.cpp:file scope | vr_drill_sound_old (1: the synthesised `vr/drill_*.wav`) |
| `vr/drill/grind_metal.wav` ... `vr/drill/run.wav` (5) | impacts | 3.61-6.05 s | downloaded: Freesound CC0 previews (CREDITS.md "Drill sounds"): 637387 kyles (idle, run: slowed to 0.85, weight under 150 Hz), 870687 CHallSmith + 339147 Beethovenboy (stone), 512992 be_a_hero_not_a_patriot + 501172 shelbyshark (metal), 501175 shelbyshark + 185579 lonemonk (wood); loops crossfaded with cue points by `make_drill_recorded.py` | the drill's motor (idle, flat out) and its bit's grind on a wall by material, crossfaded and pitched by the spin and load on the client (`idle.wav` also a dropped running drill) | vr_drillsound.cpp:file scope; vr_chainsaw.cpp:VR_Saw_PropRuns | vr_drillsnd_* (tunables), vr_drill_sound_old |
| `vr/grapple_reel.wav`, `vr/grapple_taut.wav`, `vr/grapple_unreel.wav` | body | 0.25-0.35 s | synthesised: `Misc/quakevr/make_sounds.py` | grappling hook reel winding, rope snapping taut, unreel | vr_grapple.qc:VR_Grapple_ReelFeel; weapons.qc:W_Precache; vr_grapple.qc:VR_Grapple_Taut; vr_grapple.qc:VR_Grapple_HoldTwo; vr_grapple.qc:VR_Grapple_Unwind |  |
| `vr/rope_creak1.wav` ... `vr/rope_strain3.wav` (6) | body | 0.46-0.82 s | derived: `Misc/quakevr/make_rope_sounds.py` from recordings already here: the thread pops of `pack_rip.wav` slowed and laid out as slips, `scrape_wood1..3` under them, `reload_empty.wav`'s thump in the strains | a climbable rope taking a player's weight: light, heavy | vr_physsound.cpp:ropeStrain | `vr_physsound_strain` |
| `vr/torch_hit.wav` ... `vr/torch_pull.wav` (4) | handling | 0.40-0.80 s | synthesised: `Misc/quakevr/make_sounds.py` | wall torches (pulled from holder, going out, catching fire, burning blow); also the toolgun | vr_toolgun.qc:VR_Toolgun_Precache; vr_walltorch.qc:VR_WallTorch_KnockOff; vr_walltorch.qc:VR_WallTorch_Melee; vr_walltorch.qc:VR_WallTorch_Setup; vr_ad_bridge.qc:AD_WorldSpawn; vr_burning.qc:VR_Burn_Ignite; vr_walltorch.qc:VR_WallTorch_Relight (+2 more) |  |
| `vr/nail_sizzle1.wav`, `vr/nail_sizzle2.wav` | impacts | 0.13 s | synthesised: `Misc/quakevr/make_sounds.py` | a nail turning into a lava nail in a torch flame | vr_burning.qc:VR_Burn_NailToLava; vr_walltorch.qc:VR_WallTorch_Setup | `vr_burn_nail_sound` |
| `vr/necksnap.wav` | impacts | 0.64 s | hand-edited by the author (2026-10-19) from `make_necksnap_sound.py`'s output: do not regenerate | neck snap bone crack | vr_foegrab_throw.qc:VR_FoeGrab_HeadLeft; vr_foegrab_throw.qc:VR_FoeGrab_Crack; world.qc:worldspawn |  |
| `vr/crowbar_hit1.wav` ... `vr/crowbar_wall2.wav` (5) | impacts | 0.38-0.95 s | synthesised: `Misc/quakevr/make_sounds.py` | the crowbar landing on a body / on a wall | vr_crowbar.qc:VR_Crowbar_Precache; vr_crowbar.qc:W_CrowbarMelee |  |
| `vr/reload_ssg_close.wav`, `vr/reload_ssg_eject.wav`, `vr/reload_ssg_open.wav` | handling | 0.16-0.42 s @22k/44k | downloaded: OpenGameArt, zer0_sol, Shotgun Reload Sound effects, CC0 (`Rack.mp3`, `Shell in Chamber.mp3`), cut by `make_reload_ssg_sounds.py`; reload_ssg_eject: no generator or record found | immersive reloading: super shotgun break-open, close, eject | vr_reload.qc:VR_Reload_Precache; vr_reload.qc:VR_Reload_SsgClose; vr_reload.qc:VR_Reload_SsgBreak |  |
| `vr/reload_shell_in.wav`, `vr/reload_shell_in_2.wav`, `vr/reload_shell_in_3.wav` | handling | 0.18-0.23 s @44k | downloaded: OpenGameArt, zer0_sol, Shotgun Reload Sound effects, CC0 (`First Shell.mp3`, `Subsequent Shells.mp3`, `5 Shell Reload.mp3`), cut by `make_reload_shell_sounds.py` | immersive reloading: shell pushed into the shotgun | vr_reload.qc:VR_Reload_Precache; vr_reload.qc:VR_Reload_ShellInSound |  |
| `vr/reload_empty.wav`, `vr/reload_full.wav`, `vr/reload_mag_in.wav` | handling | 0.25-0.30 s (mag_in 44100 Hz) | downloaded: Kenney *RPG Audio* (`dropLeather`; `bookPlace2`, low-passed) and Freesound 171209 *Magazine Insert* (brianhanson2nd), CC0, cut by `Misc/quakevr/make_foley_sounds.py` (2026-12-06; mag_in since 2026-12-07 with the old synthesised insert's body under it) | immersive reloading: pouch found empty, tube full, magazine seated | vr_reload.cpp:VR_Reload_Take; vr_reload.cpp:VR_Reload_LoadInto; vr_revolver.cpp; vr_attach.cpp; vr_flatreload.cpp |  |
| `vr/reload_blocked.wav` ... `vr/reload_pouch.wav` (6) | handling | 0.09-0.27 s | synthesised: `Misc/quakevr/make_sounds.py` (the pouch softer and two semitones down, 2026-12-06) | immersive reloading: shell from/to pouch, full-gun gate click, magazine released | vr_reload.qc:VR_Reload_Precache; vr_reload.qc:VR_Reload_LoadInto; vr_reload.qc:VR_Reload_HeldFrame; vr_reload.qc:VR_Reload_PropRound; vr_reload.qc:VR_Reload_Take; vr_reload.qc:VR_Reload_PouchFrame; vr_reload.qc:VR_Reload_IntoProp (+4 more) |  |
| `vr/pack_full.wav` | items | 0.30 s | synthesised: `Misc/quakevr/make_sounds.py` | a box put away into a full pack | vr_carry.qc:VR_Carry_FullCue; vr_reload.qc:VR_Reload_Precache |  |
| `vr/grenade_fuse.wav` ... `vr/grenade_tick.wav` (4) | handling | 0.08-0.70 s | synthesised: `Misc/quakevr/make_sounds.py` | hand grenades: lit fuse, ticks (2.5 semitones down, 2026-12-06), from pouch, pin pulled | vr_grenade.qc:VR_Grenade_Caught; vr_grenade.qc:VR_HandGrenade_Arm; world.qc:worldspawn; vr_grenade.qc:VR_HandGrenade_Take; vr_grenade.qc:VR_HandGrenade_LetGo; vr_grenade.qc:VR_Grenade_Cue |  |
| `vr/nailpistol_rack.wav` | handling | 0.22 s @44k | derived: `Misc/quakevr/make_nailpistol_sounds.py` (the recorded `autopump_back.wav` / `autopump_home.wav` click and slam over a synthesised rack's slam; loud and sharp) | the nail pistol's slide running home when a magazine with rounds goes into the empty gun | vr_nailpistol.cpp:VR_NailPistol_Precache; vr_nailpistol.cpp:VR_NailPistol_HandFrame |  |
| `vr/widowmaker_motor.wav` | enemyfire / guns (yours) | 1.00 s | synthesised: `Misc/quakevr/make_adweapon_sounds.py` (electric hum and harmonics, a gear whine, the barrels' rattle, brush hiss; a seamless loop with a cue point) | the Arcane Dimensions Widowmaker's barrels spinning up: looped, faster and louder as they spin | vr_adweapons.cpp:motorFrame (motorSoundName) | `vr_ad_widowmaker_motor` |
| `vr/revspin_catch.wav`, `vr/revspin_whoosh.wav` | handling | 0.12-0.16 s | synthesised: `Misc/quakevr/make_revspin_sounds.py` (an airy whoosh; the grip slapping the palm with a metallic tick of the frame; uses `make_flashlight.py`'s click) | the heavy revolver spinning round the trigger finger: a whoosh each turn (louder when faster), the catch when the grip is caught | vr_revspin.cpp:turnsPassed; vr_revspin.cpp:trigger |  |
| `vr/lance_charge.wav` | enemyfire / guns (yours) | 1.00 s | synthesised: `Misc/quakevr/make_lance_sounds.py` (a low buzzing body, glassy high partials, a fine crackle of sparks; a loop with a cue point; seeded, nothing from Dwell's files) | Dwell's Crystal Lance charging while the trigger is held: pitch and volume rise with the charge, faded out on release | vr_lancecharge.cpp:hum (humName); vr_lancecharge.cpp:prepare | `vr_dw_lance_charge` (the charge time) |

## Melee

| Files | Category | Length | How made | For | Used (file:function) | Cvar |
|---|---|---|---|---|---|---|
| `vr/bash.wav` ... `vr/shove.wav` (4) | impacts | 0.55-0.80 s | synthesised: `Misc/quakevr/make_sounds.py` | shove, weapon bash, parry-bash, parry ring (a semitone down, 2026-12-06) | vr_melee.qc:VR_Bash; world.qc:worldspawn; combat.qc:VR_Parry; vr_enemyshove.qc:VR_EnemyShove_Hit | `vr_bash_sound` |
| `vr/counter.wav`, `vr/counter_open.wav` | impacts | 0.60-0.70 s | synthesised: `Misc/quakevr/make_sounds.py` | counter-attack window opening / counter landing | vr_melee.qc:VR_Counter_Open; vr_melee.qc:VR_Counter_Use; world.qc:worldspawn | `vr_counter_sound` |
| `vr/pommel1.wav`, `vr/pommel2.wav`, `vr/pommel3.wav` | impacts | 0.30 s | synthesised: `Misc/quakevr/make_sounds.py` | pommel, hilt or gun-butt knock | vr_melee.qc:VR_Melee_KindName; vr_melee.qc:VR_Melee_HitSound; world.qc:worldspawn; vr_carry.qc:VR_Carry_Start |  |
| `vr/slap1.wav`, `vr/slap2.wav`, `vr/slap3.wav` | impacts | 0.28 s | synthesised: `Misc/quakevr/make_sounds.py` | open-hand slap landing | vr_melee.qc:VR_Melee_HitSound; world.qc:worldspawn | `vr_melee_slap` |
| `vr/slap_whoosh1.wav`, `vr/slap_whoosh2.wav` | handling | 0.26 s | synthesised: `Misc/quakevr/make_sounds.py` | open-hand slap swing swish | vr_melee.qc:VR_Swish_Sample; vr_melee.qc:VR_Swish_Frame; world.qc:worldspawn |  |
| `vr/dummy_windup.wav` | handling | 0.45 s | synthesised: `Misc/quakevr/make_sounds.py` | training dummy winding up a blow | vr_dummy.qc:VR_DamageNumber; vr_dummy.qc:VR_Dummy_WindUp; vr_dummy.qc:vr_dummy | `vr_dummy_attacks` |
| `vr/disarm_clang.wav`, `vr/disarm_sting.wav` | impacts | 0.50-0.90 s | downloaded: StarNinjas "20 Sword Sound Effects" (OpenGameArt, CC0, `sword_clash.1.ogg`) and Kenney "Interface Sounds" (CC0, `error_003.ogg`), cut by `make_disarm_sounds.py` (needs ffmpeg; picked by the numbers: instant attack, longest ring) | your weapon knocked out of your hand: the clang of metal struck away, the alert sting over it (credited in CREDITS.md, "Player disarm sounds") | vr_playerdisarm.cpp:VR_PD_DisarmSound |  |

## Gadgets and UI

| Files | Category | Length | How made | For | Used (file:function) | Cvar |
|---|---|---|---|---|---|---|
| `vr/gadget_click_off.wav`, `vr/gadget_click_on.wav` | interface | 0.09 s | synthesised: `make_gadget_sounds.py` (via `make_flashlight.py`'s click, higher) | wrist gadget's side button (gear lights) | `vr_cvars.inc` cvar defaults; played by vr_gearlights.cpp | `vr_gear_lights_sound_on`, `vr_gear_lights_sound_off` |
| `vr/gadget_tap.wav`, `vr/gadget_tap_on.wav` | interface | 0.04-0.11 s | synthesised: `Misc/quakevr/make_sounds.py` | wrist gadget screen tap registering; bullet-time tap | vr_gadget.cpp:tapFeedback | `vr_bullettime_tap_sound` |
| `vr/visor_boot.wav` | interface | 1.05 s | synthesised: `Misc/quakevr/make_sounds.py` | flatscreen visor HUD booting (a hum rising, a whine charging, crackle, blips) | vr_visor.cpp:bootSound | `vr_flat_visor_boot_seq`, `vr_flat_visor_boot_volume` |
| `vr/sync_beep.wav` | interface | 0.25 s | synthesised: `Misc/quakevr/make_sounds.py` (1 kHz tone) | highlight log sync mark | vr_highlights.cpp:syncMark |  |
| `vr/worldui_adjust.wav`, `vr/worldui_deny.wav`, `vr/worldui_move.wav`, `vr/worldui_select.wav` | interface | 0.02-0.18 s | synthesised: `Misc/quakevr/make_worldui_sounds.py` (a terminal tick; a two-tone beep up; a key click with a blip; a low square buzz, two pulses) | the maps' world UI panels (`func_vr_worldui`): pointed at, pressed, value stepped or toggled, refused; they replace the menu's `misc/menu1..3.wav` and `doors/basetry.wav` while a world panel is the menu in use | vr_menuui.cpp:VR_MenuLocalSound (the swap table) |  |

## Physics and debris

| Files | Category | Length | How made | For | Used (file:function) | Cvar |
|---|---|---|---|---|---|---|
| `vr/phys/flesh_h1.wav` ... `vr/phys/wood_m4.wav` (38) | impacts | 0.08-0.47 s | downloaded: Kenney Impact Sounds 1.0 (kenney.nl/assets/impact-sounds, CC0), cut/levelled by `make_physics_sounds.py` | prop impacts by material (wood/metal/soft/flesh) and weight (l/m/h) | vr_physsound.cpp:file scope; vr_crates.qc:VR_Hit_Armoured; vr_crates.qc:VR_Blunt_HitLayer; world.qc:worldspawn; vr_crates.qc:VR_Crates_Precache; vr_crates.qc:VR_Metal_Sound; vr_crates.qc:VR_Crate_Pain |  |
| `vr/phys/scrape_metal1.wav` ... `vr/phys/scrape_wood4.wav` (12) | physics | 0.50 s | downloaded: Freesound CC0 previews: 481861 craigsmith (wood), 690010 matth3wc04 + 844755 MeanRaccoon (metal), 545562 rsellick (stone); windows picked by `make_physics_sounds.py` | props sliding with friction (0.5 s grains crossfaded) | vr_physsound.cpp:file scope |  |
| `vr/phys/scrape_soft1.wav` ... `vr/phys/scrape_soft4.wav` (4) | physics | 0.50 s | derived: the wood scrape grains low-passed at 700 Hz, quieter (`make_physics_sounds.py`) | a sack or body dragged | vr_physsound.cpp:file scope |  |
| `vr/step_thud1.wav` ... `vr/step_thud5.wav` (5) | body | 0.50 s | downloaded: Freesound, CC0, HQ preview (original needs a login), cut by `make_recorded_steps.py`: 542858 thebestmaker (freesound.org/people/thebestmaker/sounds/542858/) over 721601 DasWaff (freesound.org/people/DasWaff/sounds/721601/) | a great bare foot: ogres, fiends, shamblers | vr_footsteps.cpp:soleFiles | `vr_footstep_volume`, `vr_footstep_heavy_volume` |
| `vr/step_bare1.wav` ... `vr/step_bare5.wav` (5) | body | 0.24 s | synthesised: `Misc/quakevr/make_footstep_sounds.py` (a wet bare foot: flesh slap, soft low thud, small squelch; five takes; 3 semitones down, 2026-12-06 to -18) | enemy footsteps: zombies, gremlins | vr_footsteps.cpp:kinds | `vr_footstep_*` |
| `vr/step_boot1.wav` ... `vr/step_boot5.wav` (5) | body | 0.20 s | synthesised: `Misc/quakevr/make_footstep_sounds.py` (a leather and rubber boot on stone: soft low heel, gritty scuff, no ring; five takes) | enemy footsteps: grunts, enforcers; also the player's foot planted (climbing, wall jump) | vr_footsteps.cpp:kinds; vr_physsound.cpp:plantSet | `vr_footstep_*` |
| `vr/step_metal1.wav` ... `vr/step_metal5.wav` (5) | body | 0.30 s | synthesised: `Misc/quakevr/make_footstep_sounds.py` (an armoured boot: the boot's knock, heavier, a plate's clink and rattle; five takes; 3 semitones down, 2026-12-06 to -18) | enemy footsteps: knights | vr_footsteps.cpp:kinds | `vr_footstep_*` |
| `vr/wallkick1.wav` ... `vr/wallkick4.wav` (4) | body | 0.16 s | synthesised: `Misc/quakevr/make_wallkick_sounds.py` (a boot's sole on a hard wall: a falling 150-80 Hz thump, a dull knock, a faint gritty tick; four variants; his words 2026-12-04) | the wall jump's kick off a wall; the kick on a wall, a door, any brush | vr_physsound.cpp:wallKickSet | |
| `vr/slide_loop.wav`, `vr/slide_start.wav` | body | 0.42-1.20 s | synthesised: `Misc/quakevr/make_slide_sounds.py` (a body's soft thump and scuff; a gritty scrape of cloth and leather on stone, a loop with a cue point) | flat-screen play's slide: the drop into it, then the scrape following the slide's speed in volume and pitch | vr_slidesound.cpp:file scope (startName, loopName) |  |
| `vr/pack_rip.wav` | items | 0.62 s | downloaded: Freesound, CC0, HQ preview (original needs a login), cut by `make_recorded_steps.py`: 591527 Rudmer_Rotteveel (freesound.org/people/Rudmer_Rotteveel/sounds/591527/) | a worn backpack coming off | vr_wornpack.qc:VR_WP_Off | `vr_worn_backpack_volume` |
| `vr/blade_flesh_in.wav`, `vr/blade_flesh_out.wav` | impacts | 0.50 s | his `bladeflesh.wav`, made mono; `_out` is it reversed |
| `vr/bladeflesh.wav` | impacts | 0.50 s @48k | his own recording (kept as the source; made mono and reversed into `blade_flesh_in` / `blade_flesh_out`, above); not played by the game itself | the source of the blade-in-flesh sounds | (none: `blade_flesh_in/out` are used, see above) |  |
| `vr/armor_crack.wav` | impacts | 0.42 s | downloaded: Freesound, CC0, HQ preview (original needs a login), cut by `make_recorded_steps.py --crack`: 51263 RutgerMuller (freesound.org/people/RutgerMuller/sounds/51263/) | an armed humanoid's armour plate breaking | vr_agarmor.qc:VR_AgArmor_Break | none |
| `vr/phys/grab_metal1.wav` ... `vr/phys/grab_wood3.wav` (9) | physics | 0.14-0.25 s | downloaded: Kenney Impact Sounds (impactSoft_medium + impactWood_light / impactMetal_light / footstep_concrete), CC0, mixed by `make_physics_sounds.py` | a climbing hand taking a hold | vr_carry.qc:VR_Carry_GrabSound; weapons.qc:wpnthrow_touch; world.qc:worldspawn; vr_physsound.cpp:file scope; vr_twohand.cpp:applyHand; vr_twohand.cpp:gripFeedback |  |
| `vr/brick1.wav` ... `vr/rock3.wav` (6) | impacts | 0.28-0.32 s | synthesised: `Misc/quakevr/make_sounds.py` | rock thud / brick clack (debris landing, thrown, struck) | vr_debris.qc:VR_Debris_Precache; vr_debris.qc:VR_Debris_Sound; vr_physsound.cpp:file scope |  |
| `vr/crate_hit1.wav`, `vr/crate_hit2.wav`, `vr/crate_hit3.wav` | impacts | 0.40 s | derived: `make_crate_sounds.py` (Kenney wood knocks pitched down + synthesised crack and thump, soft-clipped) | a blow on a wooden crate that holds | vr_crates.qc:VR_Crates_Precache; vr_crates.qc:VR_Crate_Pain |  |
| `vr/crate_break1.wav`, `vr/crate_break2.wav`, `vr/crate_break3.wav` | impacts | 1.20 s | derived: `make_crate_sounds.py` (Kenney wood knocks pitched down + synthesised splinters, boards clattering down, soft-clipped) | wooden crate breaking | vr_crates.qc:VR_Crates_Precache; vr_crates.qc:VR_Crate_Break; vr_tutorial.qc:func_vr_target_die |  |
| `vr/crate_dust1.wav`, `vr/crate_dust2.wav` | impacts | 0.45 s | derived: `make_crate_sounds.py` (Kenney knock pitched up + synthesised dust hiss) | crate piece bursting into dust | vr_crates.qc:VR_Crates_Precache; vr_crates.qc:VR_CratePiece_Burst; vr_crates.qc:VR_CratePiece_BurnAway |  |

## Grass

| Files | Category | Length | How made | For | Used (file:function) | Cvar |
|---|---|---|---|---|---|---|
| `vr/grass/rustle1.wav` ... `vr/grass/rustle5.wav` (5) | body | 0.30-0.40 s | synthesised: `Misc/quakevr/make_grass_sounds.py` (band-passed hiss swelling and dying, with many tiny high ticks; loudest 50 ms -20 dBFS) | something moving through grass: you, a hand, a monster, a prop or body | vr_grasssound.cpp:moved | vr_grass_sound, vr_grass_sound_* |
| `vr/grass/crush1.wav` ... `vr/grass/crush4.wav` (4) | body | 0.27-0.33 s | synthesised: `make_grass_sounds.py` (a short dense crunch, a few stalk snaps, a soft low pat; -17 dBFS) | something landing on grass, you lying down on it | vr_grasssound.cpp:landed | vr_grass_sound, vr_grass_sound_crush |
| `vr/amb/flies.wav` | ambient | 1.6 s | synthesised: `Misc/quakevr/make_amb_sounds.py` (five buzzing wing-beat tones 170-235 Hz wandering in pitch and swelling, a faint wing hiss; -24 dBFS; re-triggered end to end) | the flies round a corpse or gib, the two nearest swarms | vr_amb_flies.cpp:update | vr_amb_flies, vr_amb_flies_volume |

## Ambient drips

| Files | Category | Length | How made | For | Used (file:function) | Cvar |
|---|---|---|---|---|---|---|
| `vr/ambient/plink1.wav` ... `vr/ambient/plink4.wav` (4) | ambient | 0.37-0.42 s | synthesised: `Misc/quakevr/make_drip_sounds.py` (a tiny click, then a damped sine rising 0.9-1.9 kHz: the trapped bubble's ring; a short damp room tail; -18 dBFS) | an ambient drop falling into water or slime | vr_amb_fx.cpp:land | vr_amb_drips, vr_amb_drip_volume |
| `vr/ambient/tap1.wav` ... `vr/ambient/tap3.wav` (3) | ambient | 0.24-0.25 s | synthesised: `make_drip_sounds.py` (a band-passed noise tick over a low soft thump, a short damp tail; -22 dBFS) | an ambient drop hitting stone | vr_amb_fx.cpp:land | vr_amb_drips, vr_amb_drip_volume |

## Rain

| Files | Category | Length | How made | For | Used (file:function) | Cvar |
|---|---|---|---|---|---|---|
| `vr/weather/rain_light_bed.wav` | weather | 18 s loop, 44100 Hz | downloaded (CC0, Freesound; CREDITS.md "Rain sounds"), cut by `Misc/quakevr/make_rain_sounds.py` | the rain all round under an open sky | vr_rainsound.cpp | `vr_rain_volume`, the map's `sound` |
| `vr/weather/rain_roof_wood.wav`, `vr/weather/rain_roof_stone.wav` | weather | 16 s loops | same | the patter overhead under a roof | vr_rainsound.cpp | the same |
| `vr/weather/rain_on_stone.wav`, `vr/weather/rain_on_foliage.wav`, `vr/weather/rain_on_water.wav` | weather | 16-18 s loops, 44100 Hz | same | the rain on what is near | vr_rainsound.cpp | the same |
| `vr/weather/drop1.wav`, `vr/weather/drop2.wav`, `vr/weather/drop3.wav`, `vr/weather/drop4.wav` | weather | 0.22-0.45 s, 44100 Hz | same | single drops: stone, wood, water, deeper water | vr_rainsound.cpp | the same, and the map's `drops` |
| `vr/weather/wind_bed.wav`, `vr/weather/wind_gust.wav` | weather | 14 and 12 s loops, 44100 Hz | synthesised: `Misc/quakevr/make_wind_sounds.py` (a stand-in for recordings) | the quiet wind between gusts; a gust, as loud as it blows | vr_windsound.cpp | `vr_wind_volume`, the map's `windsound` |
| `vr/weather/thunder_near1.wav`, `vr/weather/thunder_near2.wav`, `vr/weather/thunder_near3.wav`, `vr/weather/thunder_near4.wav` | weather | 6.5 s, 44100 Hz | synthesised: `Misc/quakevr/make_thunder_sounds.py` (no recording) | a strike close by: a tearing crack, then a heavy roll (four takes) | vr_thundersound.cpp | the map's `thunder` |
| `vr/weather/thunder_mid1.wav`, `vr/weather/thunder_mid2.wav`, `vr/weather/thunder_mid3.wav`, `vr/weather/thunder_mid4.wav` | weather | 8.0 s, 22050 Hz | synthesised: `Misc/quakevr/make_thunder_sounds.py` (no recording) | one a few km off: rolling claps (four takes) | vr_thundersound.cpp | the map's `thunder` |
| `vr/weather/thunder_far1.wav`, `vr/weather/thunder_far2.wav`, `vr/weather/thunder_far3.wav`, `vr/weather/thunder_far4.wav` | weather | 11.0 s, 11025 Hz | synthesised: `Misc/quakevr/make_thunder_sounds.py` (no recording) | a far one: a long low rumble (four takes) | vr_thundersound.cpp | the map's `thunder` |

Loaded only on a map whose weather has rain.

## Gore

| Files | Category | Length | How made | For | Used (file:function) | Cvar |
|---|---|---|---|---|---|---|
| `vr/squish1.wav` ... `vr/squish_s4.wav` (8) | body | 0.26-0.42 s | synthesised: `Misc/quakevr/make_sounds.py` | gib landing / sticking (squish_s = small gibs, 3 semitones down, 2026-12-06 to -18) | vr_smallgibs.qc:VR_SmallGib_Precache; vr_smallgibs.qc:VR_Gib_SquishSound; vr_physsound.cpp:file scope |  |
| `vr/gore/spurt1..3.wav` | impacts | 0.36 s | downloaded: Freesound, CC0, cut by `make_gore_sounds.py` (times in CREDITS.md): 654101 FlaxGod, 563315 magnuswaker, 800865 TyrantTim | a stump's spurt, one per pulse of its fountain | vr_goresound.cpp:kinds; vr_decap.qc:VR_Decap_FountainThink | `vr_gore_sound` |
| `vr/gore/pour1..2.wav` | impacts | 0.60 s | downloaded: Freesound, CC0, cut by `make_gore_sounds.py` (times in CREDITS.md): 518474 phonoflora (faded in and out 80 ms: grains played back to back) | a blood stream splattering on the floor | vr_goresound.cpp:pourFrame; vr_bloodstream.cpp:frame | `vr_gore_sound` |
| `vr/gore/choke1..2.wav` | impacts | 1.01-1.08 s | downloaded: Freesound, CC0, cut by `make_gore_sounds.py` (times in CREDITS.md): 482836 craigsmith; 545723 Bronxio with 826999 JadeW40 (a gargle and a weak cough, pitched down) | a beheaded or face-smashed monster's choke (instead of its cry) | vr_goresound.cpp:playNow; vr_decap.qc:VR_GoreSnd_Choke | `vr_gore_sound` |
| `vr/gore/tear1..2.wav` | impacts | 0.41-0.45 s | downloaded: Freesound, CC0, cut by `make_gore_sounds.py` (times in CREDITS.md): 411683 neilsher, 814734 MalikArsYasakani, 574752 ericnorcross81; 697398 CJspellsfish, 762893 FelixL-H (a rip layered with a crack) | a limb or head cut off: wet rip, then a bone crack | vr_decap.qc:VR_GoreSnd_Tear; vr_limbs.qc:VR_Limb_Cut | `vr_gore_sound` |
| `vr/gore/squelch1..3.wav` | impacts | 0.21-0.28 s | downloaded: Freesound, CC0, cut by `make_gore_sounds.py` (times in CREDITS.md): 684877 ominouswhoosh, 840618 MrGungus; OpenGameArt, CC0: Independent.nu *8 wet squish, slurp impacts* | a hand taking a gib or a dead body | vr_goresound.cpp:handFrame; vr_box3d_ragparts.cpp:ragdollGrab | `vr_gore_sound` |
| `vr/gore/step1..3.wav` | body | 0.23-0.24 s | downloaded: Freesound, CC0, cut by `make_gore_sounds.py` (times in CREDITS.md): 531571 patchytherat | your wet steps after a pool of blood | vr_goresound.cpp:stepFrame | `vr_gore_sound` |
| `vr/gore/slap1..3.wav` | impacts | 0.18-0.23 s | downloaded: Freesound, CC0, cut by `make_gore_sounds.py` (times in CREDITS.md): 540077 magnuswaker, 223967 dav0r; OpenGameArt, CC0: Independent.nu *8 wet squish, slurp impacts* | a gib slapping into a wall or a ceiling | vr_goresound.cpp:gibHit; vr_gore.cpp:gibImpact | `vr_gore_sound` |
| `vr/gore/splash1..3.wav` | impacts | 0.28-0.34 s | downloaded: Freesound, CC0, cut by `make_gore_sounds.py` (times in CREDITS.md): 531571 patchytherat; OpenGameArt, CC0: Independent.nu *8 wet squish, slurp impacts* | your foot stepping into a pool of blood | vr_goresound.cpp:stepFrame | `vr_gore_sound`, `vr_gore_sound_vol_splash` |
| `vr/gore/drip1..3.wav` | impacts | 0.09-0.14 s | downloaded: Freesound, CC0, cut by `make_gore_sounds.py` (times in CREDITS.md): 518474 phonoflora (the wrung cloth's last drips on the paving) | a drop of blood hitting the floor: yours, a ceiling's, a stuck gib's | vr_goresound.cpp:drip; vr_bodyblood.cpp:land; vr_gore.cpp:frame | `vr_gore_sound`, `vr_gore_sound_vol_drip`, `vr_gore_sound_drips` |

### Gore sounds: what each should be (vr_goresound.cpp; archive/ROUND22.md, "Gore sounds: recordings")

Cut from CC0 recordings by `Misc/quakevr/make_gore_sounds.py` (its `CUTS` table; sources in its header and CREDITS.md,
"Gore sounds"). To replace one, overwrite the file (22050 or 44100 Hz mono, 16 bit, no silence before the onset) or add
names in `vr_goresound.cpp`'s `kinds` table (up to 3 variants a kind; its last column is the length used only when no
sound device loads it). Keep the pour grains about 0.6 s with short fades (they are played back to back, crossing by
80 ms) and the variants of a kind about level (`make_gore_sounds.py`'s `LEVEL_DB`). The synthetic stand-ins they
replaced are still made by `make_gore_placeholders.py` (`ph_*.wav`, not shipped: a fallback to compare with).

- `spurt`: one pulse of blood forced out of a wound: a short low gush with a bubbly tail, 0.2-0.4 s.
- `pour`: a thin stream splattering on stone: a dense patter of drops, no clear start or end.
- `choke`: a wet choke or gargle, throat full of blood, 0.8-1.2 s, ending in a weak cough; a monster's throat, not a
  man's (pitched down).
- `tear`: a wet rip then a sharp bone crack, 0.4-0.6 s (the crack 0.15-0.25 s in).
- `squelch`: a hand closing on something soft and wet, 0.2-0.3 s.
- `step`: a footstep in a shallow puddle of something thick, 0.2-0.3 s, quieter than a normal step.
- `slap`: a wet lump hitting a wall, 0.15-0.25 s.
- `drip`: one drop of liquid hitting stone: a small soft tick, 0.08-0.15 s, quiet (heard for every drop).

## Water

| Files | Category | Length | How made | For | Used (file:function) | Cvar |
|---|---|---|---|---|---|---|
| `vr/splash_big1.wav`, `vr/splash_big2.wav`, `vr/splash_big3.wav` | body | 1.79-1.86 s | downloaded: Freesound, CC0, cut by hand (times in CREDITS.md): 585744 Nox_Sound | big splash | world.qc:worldspawn; vr_physics.cpp:VR_ClientRoomscaleMove |  |
| `vr/splash_big4.wav` | body | 1.82 s | downloaded: Freesound, CC0, cut by hand (times in CREDITS.md): 434978 felix.blume | big splash | world.qc:worldspawn; vr_physics.cpp:VR_ClientRoomscaleMove |  |
| `vr/splash_small1.wav`, `vr/splash_small3.wav` | body | 0.77-0.83 s | downloaded: Freesound, CC0, cut by hand (times in CREDITS.md): 390391 N-RAZM | small splash | world.qc:worldspawn; vr_physics.cpp:VR_ClientRoomscaleMove |  |
| `vr/splash_small2.wav` | body | 1.00 s | downloaded: Freesound, CC0, cut by hand (times in CREDITS.md): 212143 qubodup (from 195877 blaukreuz) | small splash | world.qc:worldspawn; vr_physics.cpp:VR_ClientRoomscaleMove |  |
| `vr/splash_small4.wav` | body | 1.05 s | downloaded: Freesound, CC0, cut by hand (times in CREDITS.md): 390006 morganveilleux | small splash | world.qc:worldspawn; vr_physics.cpp:VR_ClientRoomscaleMove |  |
| `vr/splash_out1.wav` | body | 1.12 s | downloaded: Freesound, CC0, cut by hand (times in CREDITS.md): 389987 morganveilleux | hand pulled out of water fast | world.qc:worldspawn; vr_physics.cpp:VR_ClientRoomscaleMove |  |
| `vr/plip1.wav`, `vr/plip2.wav` | ambient | 0.33 s | downloaded: Freesound, CC0, cut by hand (times in CREDITS.md): 50623 vibe_crc | shot / nail / grenade into water | world.qc:worldspawn; vr_physics.cpp:VR_ClientRoomscaleMove |  |
| `vr/plip3.wav` | ambient | 0.34 s | downloaded: Freesound, CC0, cut by hand (times in CREDITS.md): 420227 14FPanska_Nemec_Petr | into water | world.qc:worldspawn; vr_physics.cpp:VR_ClientRoomscaleMove |  |
| `vr/plip4.wav` | ambient | 0.36 s | downloaded: Freesound, CC0, cut by hand (times in CREDITS.md): 272392 danhelbling | into water | world.qc:worldspawn; vr_physics.cpp:VR_ClientRoomscaleMove |  |
| `vr/slosh1.wav` ... `vr/slosh4.wav` (4) | body | 0.59-0.68 s | downloaded: Freesound, CC0, cut by hand (times in CREDITS.md): 342932 ryansitz | wading | world.qc:worldspawn; vr_physics.cpp:VR_ClientRoomscaleMove |  |
| `vr/stroke1.wav` ... `vr/stroke4.wav` (4) | body | 0.79-0.93 s | downloaded: Freesound, CC0, cut by hand (times in CREDITS.md): 390006 morganveilleux | swimming strokes | world.qc:worldspawn; vr_physics.cpp:VR_ClientRoomscaleMove |  |
| `vr/swim_hard1.wav` ... `vr/swim_soft3.wav` (6) | body | 0.62-0.75 s | derived: `Misc/quakevr/make_sounds.py` (`swim_stroke`) from the recorded slosh1..3, slowed/muffled/bubbles | a hand's stroke under water | world.qc:worldspawn; vr_physics.cpp:VR_ClientRoomscaleMove |  |
| `vr/swim_top1.wav`, `vr/swim_top2.wav`, `vr/swim_top3.wav` | body | 0.70 s | derived: `Misc/quakevr/make_sounds.py` (`swim_stroke`, kind "top") from the recorded stroke1..3, slowed, their hiss low-passed, on a stroke's swell | a hand's stroke at the surface, under a brisk one's stroke1..4 | vr_physics_water.cpp:strokeFeedback; vr_flatswim.cpp:strokeSound | `vr_swim_sound_floor`, `vr_flat_swim_sound` |

## Not ours or unknown origin (outside `sound/vr/`)

These came with the initial import of the game folder; no generator, credits entry or later change in git: came with the initial import of `quakevr/` (2026-09-24). Names match id1 / Hipnotic / Rogue sound paths (probably game assets or overrides of them, not ours): verify. None is made by a script; none is credited. Listed for completeness, with their uses, so the ones that are really ours can be marked.

| File | Category | Length | Used (file:function) |
|---|---|---|---|
| `fisthit.wav` | impacts | 0.52 s | client.qc:VR_Headbutt_Hit; combat.qc:VR_Corpse_Struck; combat.qc:VR_Parry; vr_carry.qc:VR_Prop_Flung; vr_carry.qc:VR_Gib_Blow (+11) |
| `forcegrab.wav` | handling | 0.86 s | builtins.qc:physicsblast; vr_walltorch.qc:VR_WallTorch_ForceGrabbable; vr_wpnforcegrab.qc:VR_Forcegrab_IsEligible; vr_wpnforcegrab.qc:VR_Forcegrab_Launch; world.qc:worldspawn (+2) |
| `gunclick.wav` | handling | 0.07 s | vr_chainsaw.qc:VR_Chainsaw_Frame; vr_enemyguns.qc:VR_EnemyGun_Attack; vr_reload.qc:VR_Reload_Precache; weapons.qc:W_CheckNoAmmo; world.qc:worldspawn |
| `hipweap/laserg.wav` | enemyfire / guns (yours) | 0.86 s | weapons.qc:HIP_LaunchLaser; weapons.qc:W_Precache |
| `hipweap/laserric.wav` | impacts | 0.30 s | weapons.qc:HIP_LaserTouch; weapons.qc:W_Precache |
| `hipweap/mjolhit.wav` | impacts | 3.06 s | hip_items.qc:trap_tesla_think; hip_items.qc:trap_tesla_coil; vr_mg3_weapons.qc:VR_MG3_Weapons_Precache; weapons.qc:HIP_SpawnMjolnirBase; weapons.qc:W_Precache |
| `hipweap/mjolslap.wav` | impacts | 0.25 s | vr_mg3_weapons.qc:VR_MG3_Weapons_Precache; vr_mg3_weapons.qc:W_SuperAxeMelee; weapons.qc:HIP_SpawnMjolnirBase; weapons.qc:W_Precache |
| `hipweap/mjoltink.wav` | impacts | 0.27 s | vr_mg3_weapons.qc:VR_MG3_Weapons_Precache; vr_mg3_weapons.qc:W_SuperAxeMelee; weapons.qc:HIP_FireMjolnir; weapons.qc:W_Precache |
| `hipweap/proxbomb.wav` | explosions | 0.75 s | weapons.qc:W_Precache; weapons.qc:W_FireProximityGrenade |
| `hipweap/proxwarn.wav` | world | 0.19 s | weapons.qc:W_Precache; weapons.qc:ProximityBomb |
| `misc/flys.wav` | ambient | 7.00 s | player.qc:HeadThink; vr_carry.qc:VR_Gib_Die; world.qc:worldspawn |
| `misc/foot1.wav` | body | 0.21 s | hip_decoy.qc:decoy_walk1; player.qc:player_run; world.qc:worldspawn |
| `misc/foot2.wav` | body | 0.15 s | hip_decoy.qc:decoy_walk1; player.qc:player_run; world.qc:worldspawn |
| `misc/foot3.wav` | body | 0.17 s | hip_decoy.qc:decoy_walk1; player.qc:player_run; world.qc:worldspawn |
| `misc/foot4.wav` | body | 0.15 s | hip_decoy.qc:decoy_walk1; player.qc:player_run; world.qc:worldspawn |
| `misc/foot5.wav` | body | 0.27 s | hip_decoy.qc:decoy_walk1; player.qc:player_run; world.qc:worldspawn |
| `misc/foot6.wav` | body | 0.25 s | hip_decoy.qc:decoy_walk1; player.qc:player_run; world.qc:worldspawn |
| `misc/foot7.wav` | body | 0.17 s | hip_decoy.qc:decoy_walk1; player.qc:player_run; world.qc:worldspawn |
| `misc/longexpl.wav` | explosions | 3.84 s | hip_expl.qc:exploder_fire; hip_expl.qc:func_exploder; hip_expl.qc:func_multi_exploder; hip_mon_arma.qc:armagon_body_explode2; world.qc:worldspawn |
| `misc/quake.wav` | world | 3.09 s | hip_quake.qc:earthquake_postthink; hip_quake.qc:func_earthquake; rogue_earthq.qc:earthquake_rumble; rogue_earthq.qc:earthquake; rogue_earthq.qc:earthquake_touch (+3) |
| `misc/quakeend.wav` | world | 0.73 s | hip_quake.qc:earthquake_postthink; hip_quake.qc:func_earthquake; vr_mg_triggers.qc:trigger_screenshake |
| `misc/shortexp.wav` | explosions | 2.49 s | hip_expl.qc:exploder_fire; hip_expl.qc:func_exploder; hip_expl.qc:multi_exploder_fire; hip_expl.qc:func_multi_exploder; world.qc:worldspawn |
| `misc/spike.wav` | world | 0.31 s | misc.qc:spikeshooter_use; misc.qc:trap_spikeshooter |
| `misc/tesla.wav` | world | 2.03 s | hip_items.qc:trap_tesla_think; hip_items.qc:trap_tesla_coil |
| `misc/weton.wav` | items | 1.42 s | hip_items.qc:item_artifact_wetsuit |
| `misc/wetsuit.wav` | items | 4.46 s | client.qc:doWetsuit; hip_items.qc:item_artifact_wetsuit |
| `pendulum/hit.wav` | world | 0.54 s | rogue_pendulum.qc:pend_touch; rogue_pendulum.qc:pendulum; vr_grapple.qc:VR_Grapple_ServiceAnchor; weapons.qc:W_Precache |
| `pendulum/swing.wav` | world | 1.16 s | rogue_pendulum.qc:pend_swing4; rogue_pendulum.qc:pend_swing17; rogue_pendulum.qc:pendulum |
| `reload1.wav` | handling | 0.42 s | weapons.qc:RReloadWeapon; weapons.qc:RUnloadWeapon; world.qc:worldspawn |
| `weapons/guncock.wav` | enemyfire / guns (yours) | 1.33 s, 11025 Hz | Vittorio's shotgun override (8a855f627c), weapons.cpp and vr_gunsfx.cpp pump layer. |
| `weapons/chain1.wav` | enemyfire / guns (yours) | 0.52 s | vr_grapple.qc:VR_Grapple_Retract; vr_grapple.qc:W_FireGrapple; weapons.qc:W_Precache |
| `weapons/holster0.wav` | handling | 0.54 s | weapons.qc:W_Precache; weapons.qc:VRHandOffWeapon; weapons.qc:VRTakeCarriedWeapon; weapons.qc:VRDrawHolsterWeapon |
| `weapons/holster1.wav` | handling | 0.38 s | vr_magholster.qc:VR_MagHolster_Arrive; weapons.qc:W_Precache; weapons.qc:RPutWeaponInHolster |

## Unused-sound audit (2026-10)

`vr/phys/flesh_h3.wav` and `flesh_h4.wav` were removed (never loaded; the generator now makes two flesh_h takes).
Eight files were byte-identical copies of the base game's (id1 rerelease pak12 / Hipnotic pak0) and nothing of ours played them, so they were removed too: `misc/bell`, `misc/click`, `misc/clang`, `misc/deepthud`, `misc/drawbrig`, `misc/rockthud`, `hipweap/mjoltap`, `hipweap/mjolwam`. The game loads them from the user's id1 / Hipnotic paks as before.
