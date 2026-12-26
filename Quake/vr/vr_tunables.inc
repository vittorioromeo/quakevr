// vr_tunables.inc -- Quake VR's tuning constants: QVR_TUNABLE(name, default) (vr_cvars.hpp, "Tuning constants").
// Numbers tuned once that no player sets: no menu row of their own, not in the config. Read as name.value, name.string
// (or by name from the QC). Tuned live in a development build (tune <name> <value>, Debug > Tunables, tunables.cfg;
// vr_tunables.cpp), constexpr in a release (QVR_RELEASE). Each has its Tunables page row in vr_tunables_rows.inc (same
// order; the build checks). Misc/quakevr/tune_promote.py writes a tunables.cfg's values here as the new defaults. A
// player setting is a QVR_CVAR in vr_cvars.inc; to make one of these a setting again, move its line back there and give
// it a menu row. The list per page and why: archive/ROUND23.md, "Settings tiers".

// Weapons > Other
// A table, laid out by hand: not clang-formatted, to the end of the file (docs/vr-port/CODE_STYLE.md, "Formatting and clang-tidy").
// clang-format off
QVR_TUNABLE(vr_2h_spread_reduction, "0.5")
QVR_TUNABLE(vr_2h_cup_stock, "1")
QVR_TUNABLE(vr_weaponstudio_fly_speed, "120") // units a second: the Weapon Studio's camera flown out of his eyes while its window is open (W A S D, Q E; Shift 3x; its orbit and wheel reuse vr_rigstudio_orbit_speed and vr_rigstudio_zoom_speed)
QVR_TUNABLE(vr_rigqol_small_u, "1") // units: the Rig Studio's Problems: a hand out of reach or in the body by less is cosmetic (hidden unless shown), from this small (rigauto2)
QVR_TUNABLE(vr_rigqol_big_u, "2") // units: ... and from this a big problem (reach, the body, the barrel through the head)
QVR_TUNABLE(vr_rigqol_small_deg, "8") // degrees: ... a wrist at its limit or the aim off by less is cosmetic, from this small
QVR_TUNABLE(vr_rigqol_big_deg, "15") // degrees: ... and from this big
QVR_TUNABLE(vr_rigqol_big_grip, "4") // units: ... the off hand slid along its gun off its second grip this far is big (less: small)
QVR_TUNABLE(vr_rigqol_far_grip, "5.5") // units: a pose key's Left Grip Place longer than this is far off: marked beside its field with a Reset, and named as the cause when the off hand lets go or is out of reach (rigsolve: his enforcer's Sprayer Run had 26)
QVR_TUNABLE(vr_rigqol_far_turn, "100") // degrees: ... its Left Grip Turn past this
QVR_TUNABLE(vr_rigqol_far_place, "30") // units: ... a hand's Place (Right, Left) longer than this is marked too (no arm is that long)
QVR_TUNABLE(vr_rigqol_fix_most_u, "24") // units: Auto-Fix gives up on a key (put back, "needs hand work") that would move a part further than this
QVR_TUNABLE(vr_rigqol_fix_most_deg, "40") // degrees: ... or turn a part further than this

// Carrying and Throwing > Other
QVR_TUNABLE(vr_throw_peak_span, "0.017")
QVR_TUNABLE(vr_throw_ang_threshold, "6")
QVR_TUNABLE(vr_throw_ang_factor, "0.7")
QVR_TUNABLE(vr_angvel_local_pitch, "-57.5")
QVR_TUNABLE(vr_throw_release_drop, "0.3")
QVR_TUNABLE(vr_throw_release_floor, "0.35")
QVR_TUNABLE(vr_throw_release_speed, "1.5")
QVR_TUNABLE(vr_throw_gain_lo, "1.5")
QVR_TUNABLE(vr_throw_gain_hi, "6")
QVR_TUNABLE(vr_throw_weight_influence, "0.25")
QVR_TUNABLE(vr_throw_assist_full, "4")
QVR_TUNABLE(vr_throw_assist_range, "1200")
QVR_TUNABLE(vr_throw_assist_speed, "0.15")
QVR_TUNABLE(vr_box3d_substeps, "4") // Box3D's sub-steps a server frame (1..8)
QVR_TUNABLE(vr_box3d_player_push, "1") // the players' bodies push props (a capsule each, one way)
QVR_TUNABLE(vr_box3d_hand_push_speed, "3") // m/s, the most a hand shoves a solid prop at (the rest of its move it passes into it, eased out)
QVR_TUNABLE(vr_box3d_player_push_speed, "2.5") // m/s, the most a player's body shoves a prop at (the rest of its move it passes into it, eased out)
QVR_TUNABLE(vr_box3d_giveway_after, "0.35") // doorgrab4: seconds a player's walk is held up by a broken door's solid pieces (stopped at one, getting on slower than vr_box3d_giveway_speed) before his body passes them and they are pushed out of him: a pile in a doorway never keeps him out (0: never, they hold him as a crate does)
QVR_TUNABLE(vr_box3d_giveway_speed, "0.6") // ... m/s: slower than this at a piece he is held up (a piece he shoves along at a walk is not one he is held by)
QVR_TUNABLE(vr_box3d_giveway_pass, "0.75") // ... seconds his body then passes the pieces
QVR_TUNABLE(vr_box3d_touch_speed, "16") // box3dpre: units/s, a prop's hit box along its flight (touchNearby) only from this speed up: slower, it cannot slip past anything in a tick and Box3D's own contacts report its touches (under 1: from 1)
QVR_TUNABLE(vr_box3d_float_rest, "768") // box3dpre: units; a prop floating calm for 3 s farther than this from every player stops bobbing and may fall asleep (it wakes when touched, when a player comes within it or when the water changes); nearer, it floats and bobs (0: never rests)

// Sound > Other
QVR_TUNABLE(vr_snd_hrtf_sofa, "") // an HRTF of your own: a .sofa file in the game folder (empty: Steam Audio's)
QVR_TUNABLE(vr_snd_limiter_release, "0.15") // s, the limiter's gain back up after a peak (0.02-1)
QVR_TUNABLE(vr_snd_flat_hands, "1") // flat-screen play: your weapons' and hands' sounds from the posed hand (its muzzle), as a spatial voice in the room's reverb, as in VR (flatownsound, 2026-12-21; 0: Quake's middle of the head as before)
QVR_TUNABLE(vr_snd_flat_hands_level, "0") // dB, those sounds' level in flat-screen play against VR's (flatownsound, 2026-12-21: 0, as VR; the near ear is as loud as before, the far one shadowed, and more only drives the limiter: +2 came out 1.7 dB quieter)
QVR_TUNABLE(vr_snd_spatial_level, "-4.1") // dB, the spatial voices' level, direct and reverb (gunbalance, 2026-12-21: -4.1 takes vr_snd_hrtf_gain 2's boost over Quake's panning back out of the world, so your own gun keeps the mix's headroom; 0 as before)
QVR_TUNABLE(vr_gunsfx_level, "-4.5") // dB, a shot with its gunfire layers (the shot, its thump, action and tail; yours and the monsters'): -4.5 as loud at its loudest as Quake's bare shot (gunbalance, 2026-12-21; 0 as before)

// Motion Recorder > Other
QVR_TUNABLE(vr_obs_host, "127.0.0.1") // obs-websocket's address (OBS on another PC: its address)

// Combat > Other
QVR_TUNABLE(vr_bullettime_fx_tint, "0.85 0.95 1.15") // ... the colour it multiplies by (red green blue)

// Headset > Other
QVR_TUNABLE(vr_xr_res_warn, "1.3")
QVR_TUNABLE(vr_xr_res_warn_mpx, "6")
QVR_TUNABLE(vr_xr_steamvr_cold, "30") // seconds a SteamVR the game started itself is given to find a headset
QVR_TUNABLE(vr_xr_steamvr_cold_headset, "60") // ... once its compositor runs (it found one, and starts it)
QVR_TUNABLE(vr_startmode_seconds, "15") // the start's question (VR or flat screen): seconds without an answer before VR starts

// Graphics > Other
QVR_TUNABLE(vr_upscale_radius, "40") // ... only within this many degrees of the lens centre, bilinear beyond (0: the whole image)
QVR_TUNABLE(vr_upscale_sharpen_native, "0") // at vr_render_scale 1: FSR's RCAS sharpening alone (with vr_upscale 1 or 2 and some sharpness)
QVR_TUNABLE(vr_foveated_inner, "0") // ... full-rate shading within this many degrees of the lens centre (0: the preset's: 45, 35, 25)
QVR_TUNABLE(vr_foveated_outer, "0") // ... 2x2 up to this many degrees, 4x4 beyond (0: the preset's: 60, 50, 40)
QVR_TUNABLE(vr_shadow_precision, "1") // texels per unit of a light's radius, close by
QVR_TUNABLE(vr_extmaps_green, "0") // ... their normal maps' green: 0 turned to ours where their heights (alpha) say it runs the other way (Quetoo's does), 1 as it is, 2 turned (next map)

// HUD and Menus > Doom on the Wrist Gadget
QVR_TUNABLE(vr_touch_depth, "4") // ... or this far through it
QVR_TUNABLE(vr_touch_hover, "4") // in front within this: hovering (the widget under it lights up, a cursor shows)
QVR_TUNABLE(vr_touch_margin, "0.5") // a touch counts this far past the screen's edges (on the edge)
QVR_TUNABLE(vr_touch_debounce, "0.06") // s: a new touch no sooner after the last ended
QVR_TUNABLE(vr_doom_args, "") // more of Doom's command line (-file my.wad, -skill 4, -warp 1 1, -fast)
QVR_TUNABLE(vr_doom_attenuation, "2") // how fast they fade with distance (Quake's: 1 normal, 3 a small source; 0 everywhere)
QVR_TUNABLE(vr_doom_focus_angle, "25") // degrees off the view's middle the screen may be and count as looked at
QVR_TUNABLE(vr_doom_panel_distance, "0.6") // m: how far in front it is placed

// Motion Recorder > Other
QVR_TUNABLE(vr_note_replay, "1") // with vr_notes on: the last seconds kept (poses, buttons, the player, nearby entities) and saved beside each note as a motion take (vr_notectx.cpp, vr_motion.cpp)
QVR_TUNABLE(vr_note_replay_seconds, "30") // how many seconds that instant replay keeps (and the console lines and frame times saved with a note)

// Weapons > Other
QVR_TUNABLE(vr_heavy_auto_from, "10") // kg: a weapon without its own Heft (-1) lighter than this is light (0)
QVR_TUNABLE(vr_heavy_auto_full, "20") // kg: and this heavy the heaviest (1)

// Body > Other
QVR_TUNABLE(vr_ghost_hands_solid, "1") // 1 each ghost hand is one solid translucent object (its nearest surface only), 0 every face blended
QVR_TUNABLE(vr_seated_crouch_ease, "0.2") // ... seconds it eases over
QVR_TUNABLE(vr_crouch_toggle_cancel, "0.3") // crouchtut: standing, metres your real eyes go under your standing height (vr_height_calibration) that let the crouch toggle go: you crouched for real

// World > Other
QVR_TUNABLE(vr_debris_area_size, "384") // units: the side of an area
QVR_TUNABLE(vr_debris_exclude, "vrfiringrange vrclimb vrexample") // maps with none (names, spaces between)
QVR_TUNABLE(vr_debris_edicts_left, "2048") // entities left free for the game at least (max_edicts less the map's): fewer pieces if needed
QVR_TUNABLE(vr_crates_exclude, "vrfiringrange vrclimb vrexample vrcalibration") // maps with none (names, spaces between)

// Body > Other
QVR_TUNABLE(vr_bodytrack_fade, "0.25") // seconds a region's tracking eases in or out (lost, low confidence, switched)

// Graphics > Other
QVR_TUNABLE(vr_water_splash_speed, "150") // units/s a thing (not a player) must move at to splash entering or leaving water
QVR_TUNABLE(vr_shadow_head, "1") // your shadow (vr_shadow_self) has your head, which the eyes never see (not for a light at the head: the head-mounted flashlight)

// Gore > Other
QVR_TUNABLE(vr_decal_melee_prop_speed, "7") // ... a prop (crate, rock, brick, weapon) dents the level hitting it this fast or faster (m/s: a hard throw; 0: never)
QVR_TUNABLE(vr_gore_streams_pools, "4") // most pools one stream spreads (a new one each time it moves on)
QVR_TUNABLE(vr_teeth_speed, "3") // m/s they fly out at (along the blow, scattering)
QVR_TUNABLE(vr_teeth_mass, "0.05") // kg each
QVR_TUNABLE(vr_smallgibs_brains_jiggle_speed, "0.8") // m/s: a change of their speed faster than this between two frames kicks it (less: wobblier)

// Weapons > Other
QVR_TUNABLE(vr_weapon_relief, "1") // weapons made from other models as they load (AD's #vr, #gun, #melee; our rifle's #adv variants): 1 their relief made from the skin like our baked weapons' (vr_skinrelief.cpp, drawn as authored), 0 the plain made map; on their next load (a restart)

// Graphics > Other
QVR_TUNABLE(vr_parallax_depth_distance, "0") // round 22: how far ahead (view depth, units) the depth write reaches; beyond, the surfaces' flat depth (0, the default: as far as the parallax, vr_parallax_distance, the same picture)
QVR_TUNABLE(vr_detail_fine, "1") // ... a second, finer grain within half that distance (one more texture read there)
QVR_TUNABLE(vr_taa_blend, "0.1") // the current frame's weight in the history (lower: smoother, more ghosting)
QVR_TUNABLE(vr_taa_clip, "1") // the history's variance clip, in standard deviations of the 3x3 (lower: less ghosting, more flicker)
QVR_TUNABLE(vr_taa_reactive, "0.6") // the current frame's weight on translucency, particles and liquids (no motion vectors)
QVR_TUNABLE(vr_water_geo_cell, "16") // ... the grid's cell in units (smaller: smoother, more triangles; remade on change)

// Weapons > Other
QVR_TUNABLE(vr_flaregun_cooldown, "0.3") // s at least from a shot to the next (each a new pull)
QVR_TUNABLE(vr_flaregun_volume, "1") // its shot's volume (0..4)
QVR_TUNABLE(vr_nailpistol_volume, "1") // its shot's volume (0..4)
QVR_TUNABLE(vr_nailpistol_smoke, "1") // light smoke out of its side vents with each shot (vr_gunfx.cpp; 0 none, up to 3x; longer after a quick string)
QVR_TUNABLE(vr_revolver_volume, "1") // its shot's volume (0..4)
QVR_TUNABLE(vr_revolver_smoke, "1") // a wisp of smoke from its muzzle after a shot (0 none)

// Combat > Other
QVR_TUNABLE(vr_agarms_shoulder, "0.5") // a long gun aimed is raised from its rest pose's hold (0: as it held its own rifle, its wrists as made) to its shoulder (1: the butt in its pocket, at its cheek) by this
QVR_TUNABLE(vr_agarms_clavicle, "0.6") // the shoulder joint carried by a clavicle that takes this share of the arm's lift above level and of its reach forward and across (the shoulder shrugs and comes forward; its top turns with it); 0 none (before)
QVR_TUNABLE(vr_agarms_clavicle_most, "25") // ... the clavicle turns at most this much up and this much forward (degrees)
QVR_TUNABLE(vr_agarms_shoulder_cone, "105") // the upper arm within this many degrees of the middle of its range (forward, out and a little down from the shoulder)
QVR_TUNABLE(vr_agarms_shoulder_twist, "80") // ... and twisted about itself at most this many degrees either way from its rest pose's
QVR_TUNABLE(vr_agarms_relax, "1.15") // every armed humanoid's arms: every joint's range widened by this factor (the shoulder's cone and twist, the clavicle's, the wrist's most); 1 as made (archive/ROUND26.md "dazzle6")
QVR_TUNABLE(vr_agarms_stretch_base, "0.15") // a base IK stretch every arm solve may use on top of its kind and class's (and the dazzle's): its arm lengthened up to this share to reach a goal out of reach (0.05: five per cent; on each client, nothing sent)
QVR_TUNABLE(vr_agarms_soft, "0.15") // the share of a joint limit's pull off its goal left out (the shoulder's range turning the hand away, the wrist's most turning it back): 0 as before, 1 the hand on its goal whatever its limits (only its elbow's choice keeps them)
QVR_TUNABLE(vr_agarms_elbow_rate, "720") // an elbow swings round its reach line at most this fast (degrees a second; the way round outside the body: no flips); 0 anywhere at once
QVR_TUNABLE(vr_agarms_skin_retry_weight, "3") // the natural solve's skin retry of an arm whose upper arm's skin is still in the torso weighs its inner skin's depth this many times the body's weight when it chooses the elbow again (more: the skin kept out, the elbow pushed further from its pole; 10 skinretry's: the crossbow knight's aiming elbow raised; ROUND26.md "skinretry2")
QVR_TUNABLE(vr_agarms_skin_retry_pole, "20") // the skin retry: ... and its elbow's pole weighed this many times more in that retry (more: the elbow stays near its pole, the hand turned out of the torso instead)
QVR_TUNABLE(vr_agarms_skin_retry_ease, "2") // the skin retry: ... both eased in over this many units of the upper arm's skin in the torso past its slack (0 at once: the elbow may jump as the retry starts)
QVR_TUNABLE(vr_agarms_skin_retry_time, "0.5") // the skin retry: ... and over this many seconds in and out (a pose that puts the upper arm's skin in the torso at once, or takes it out, still eases the retry; 0 at once)
QVR_TUNABLE(vr_agrunt_second_reach, "1") // 1 a long gun carried or aimed is brought in towards the off shoulder until its second grip is within the off arm's reach (as a chainsaw's front handle is: the laser cannon's); 0 where its rest pose's rifle is (before: the off hand slid back to the main handle or let go)
QVR_TUNABLE(vr_agrunt_atk_stand, "1") // armed humanoids whose own aiming frames crouch and lean back (the enforcer's: a rifle at the hip) stand as they aim and fire, their posed arms holding the weapon; 0 their aiming frames (before: the enforcer's belly pushed forward, its legs bent)
QVR_TUNABLE(vr_posestudio_reach, "2.5") // the Pose Studio (Grip Editor > Drag Mode): the armed humanoid nearest within this many metres of your head is the one shown and edited

// Combat > Arcane Dimensions' Guns
QVR_TUNABLE(vr_adgun_tank_y, "0") // ... right

// Carrying and Throwing > Other
QVR_TUNABLE(vr_carry_two_hands_detach, "3") // with it: cm past the drift a hand may be off its grip before it lets go (its fist off the prop: pulled away, not sliding on it); both off: it drops (vr_carry2h.cpp detached)
QVR_TUNABLE(vr_held_fit_gaps, "") // ... and per model, added: "name=cm ...", a name matching the end of the model's (e.g. "backpack.mdl=0.5 b_bh25.bsp=-0.3")

// Combat > Other
QVR_TUNABLE(vr_hit_stagger_throw_ref, "60") // kg m/s: a thrown prop's or weapon's momentum (mass x speed into it) that makes impact 1 (a 6 kg crate at 10 m/s)
QVR_TUNABLE(vr_hit_stagger_melee_ref, "30") // a melee blow's damage (its zone's multiplier in) that makes impact 1
QVR_TUNABLE(vr_hit_stagger_damage, "1") // impact plus this x the hit's damage as a share of its full health
QVR_TUNABLE(vr_hit_stagger_push, "1") // its push, times a shove's (impact 1: a two-hand shove's; 0.5 .. 1.25)

// Carrying and Throwing > Other
QVR_TUNABLE(vr_ragimpact_body, "0.1") // share of the rest of the body's mass behind the struck part (0: the part alone)
QVR_TUNABLE(vr_ragimpact_whip, "2") // a part's speed counts up to this times its whole body's (a limb whipping on a throw is no blow), unless a hand holds it
QVR_TUNABLE(vr_ragimpact_held_mass, "20") // kg of your arm behind a part your hand holds (a head held and slammed: the hand drives it)
QVR_TUNABLE(vr_ragimpact_time, "2") // s: a body (alive or dead) you hold, or let go of (threw) this long ago, takes impacts (0: only while held)
QVR_TUNABLE(vr_ragimpact_crush_mass, "50") // kg of you counted behind your feet

// Gore > Other
QVR_TUNABLE(vr_limbs_joint_friction, "0.12") // N m per kg of the part past it: how much a cut-off limb's elbows and knees resist bending (0: they swing freely)
QVR_TUNABLE(vr_limbs_ball_damping, "25") // 1/s: how fast the turning of a cut-off limb's ball joints (an ankle, a wrist) dies away (0: a hanging foot goes round without end)
QVR_TUNABLE(vr_limbs_hinge_damping, "8") // 1/s: the same for its hinges (an elbow, a knee)
QVR_TUNABLE(vr_limbs_hang_damping, "3") // 1/s: how fast the turning of what hangs from a held or skewered limb dies away (its joints; 0: only the small gibs damping)
QVR_TUNABLE(vr_decap_pop_projectile, "0.5") // any other projectile's kill at the head or a limb (a nail, a spike, AD's crossbow bolt, a lump of flesh; every game's: QC VR_Proj_Begin) pops it at this chance, as a laser bolt's (0: never; explosives pop by their blast, vr_limbs_blast_chance)

// Combat > Other
QVR_TUNABLE(vr_melee_carried_blade_stab, "0.75") // share of the fist's blow a blade carried in the hand (the loose bayonet) deals as a VR stab by its tip (its slash stays the fist's blow; flat play's blows untouched): about half the dagger's same stab, as its throw is
QVR_TUNABLE(vr_melee_wall_volume, "0.9") // a fist's or a gun's blow on a wall, a door or a loose prop: how loud its material sounds (0: the old slap and clink)
QVR_TUNABLE(vr_parry_muzzle_angle, "45") // degrees: a weapon whose far end (a gun's muzzle, a blade's tip) points within this of the attacker doesn't parry

// Carrying and Throwing > Other
QVR_TUNABLE(vr_forcegrab_miss_speed, "0.2") // share of its speed a missed object keeps
QVR_TUNABLE(vr_forcegrab_settle, "0.2") // s: a pulled object's tumble settles back to how it lay over its flight's last this long (0: caught as the spin left it)
QVR_TUNABLE(vr_forcegrabbable_ammo_boxes, "1")
QVR_TUNABLE(vr_forcegrabbable_health_boxes, "1")
QVR_TUNABLE(vr_forcegrabbable_return_time_deathmatch, "4")
QVR_TUNABLE(vr_forcegrabbable_return_time_singleplayer, "0")

// Weapons > Fingers and Collisions
QVR_TUNABLE(vr_finger_blending_speed, "50")

// Weapons > Reloading
QVR_TUNABLE(vr_spinreload_pitch_speed, "1100")
QVR_TUNABLE(vr_spinreload_x_angular_threshold, "6.5")

// Movement > Other
QVR_TUNABLE(vr_player_stepsize, "18.0")
QVR_TUNABLE(vr_teleport_snap, "56") // teleport2: an aimed spot the player can't stand on (a wall, a steep slope, no room) snaps to the nearest one he can (his box fits, a floor under it, swept to from the aimed spot) this many units across from it at most, towards him first (vr_teleport.cpp resolve); 0: no snapping (red)
QVR_TUNABLE(vr_teleport_snap_drop, "96") // ... and this many units down from it at most (aiming at a wall: the floor at its foot)

// Weapons > Fingers and Collisions
QVR_TUNABLE(vr_fingers_and_base_x, "1.925")
QVR_TUNABLE(vr_fingers_and_base_y, "-2.825")
QVR_TUNABLE(vr_fingers_and_base_z, "-2.075")
QVR_TUNABLE(vr_fingers_and_base_offhand_x, "0.0")
QVR_TUNABLE(vr_fingers_and_base_offhand_y, "0.0")
QVR_TUNABLE(vr_fingers_and_base_offhand_z, "0.0")
QVR_TUNABLE(vr_fingers_x, "-5.05")
QVR_TUNABLE(vr_fingers_y, "-0.1")
QVR_TUNABLE(vr_fingers_z, "-0.1875")
QVR_TUNABLE(vr_finger_thumb_x, "-0.3625")
QVR_TUNABLE(vr_finger_thumb_y, "3.2625")
QVR_TUNABLE(vr_finger_thumb_z, "-1.9375")
QVR_TUNABLE(vr_finger_index_x, "-0.325")
QVR_TUNABLE(vr_finger_index_y, "0.6125")
QVR_TUNABLE(vr_finger_index_z, "-1.825")
QVR_TUNABLE(vr_finger_middle_x, "-0.3625")
QVR_TUNABLE(vr_finger_middle_y, "0.5125")
QVR_TUNABLE(vr_finger_middle_z, "-0.3125")
QVR_TUNABLE(vr_finger_ring_x, "-0.3625")
QVR_TUNABLE(vr_finger_ring_y, "0.7")
QVR_TUNABLE(vr_finger_ring_z, "0.65")
QVR_TUNABLE(vr_finger_pinky_x, "-0.325")
QVR_TUNABLE(vr_finger_pinky_y, "1.15")
QVR_TUNABLE(vr_finger_pinky_z, "1.6375")
QVR_TUNABLE(vr_finger_base_x, "0.0")
QVR_TUNABLE(vr_finger_base_y, "0.0")
QVR_TUNABLE(vr_finger_base_z, "0.0")

// Play > Other
QVR_TUNABLE(vr_maps_fetch, "1") // the index is fetched at start-up (0: never; a cached copy is still read). -nomapindex turns it off for one run

// World > Carved World's Explosions (vr_blastcarve.cpp, vr_rubble.cpp)
QVR_TUNABLE(vr_geomod_blast_radius_min, "16") // an explosion's crater: never smaller than this radius (units; smaller blasts: none)
QVR_TUNABLE(vr_geomod_blast_radius_max, "72") // ... nor bigger than this
QVR_TUNABLE(vr_geomod_grip, "0.45") // slopegrip: the steepest slope a player stands on and walks up in a hole he blasted, its normal's height (0.45: 63 degrees; Quake's, and the map's own slopes always: 0.7, 45 degrees; 0: the same in a hole)
QVR_TUNABLE(vr_geomod_blast_reserve, "160") // ... carved only with this many brush slots free (vr_brush_budget_mb): a crater's 20-80 pieces never meet a full map half made
QVR_TUNABLE(vr_geomod_blast_ms, "1") // a crater's brushes made at most this many milliseconds a frame (hidden until all are made, then shown at once)
QVR_TUNABLE(vr_geomod_protect_across, "24") // geomodprotect2: a protected door's, button's or gate's zone reaches this far through its wall (along it: vr_geomod_protect_radius), so a wall facing it across a room stays breakable
QVR_TUNABLE(vr_geomod_rubble_life, "5") // rubble lies this many seconds, then fades out over one
QVR_TUNABLE(vr_geomod_rubble_max, "96") // ... the most chunks at once (the oldest go first)
QVR_TUNABLE(vr_geomod_rubble_sound, "0.5") // a crater's chunks land heard as what they are made of, this loud (0: silent)
QVR_TUNABLE(vr_geomod_island_max, "32768") // carveislands: a carved piece left hanging in the air (touching nothing that stands) goes with the cut that made it so, up to this volume (units cubed: 32768 a block of 32; bigger ones are left; 0: none goes)
QVR_TUNABLE(vr_geomod_island_small, "64") // ... one under this volume just goes; a bigger one falls as rubble chunks of its pieces' size and texture
QVR_TUNABLE(vr_geomod_door_damage, "160") // blast damage to break a 64x64 door panel, summed at its nearest point. Scales by the square root of relative area (0.85x to 1.25x). At 160, two direct rockets break it
QVR_TUNABLE(vr_geomod_door_frame, "0.5") // ... or falls out once this share of its frame (the world solid beside its sides and over its top) is carved away
QVR_TUNABLE(vr_geomod_lights, "1") // geomodlights: blasting away a light fixture (a world surface with a light texture, or an ericw "_surface" light's) switches its lights off, the room round it relit darker (vr_lightfixtures.cpp; 0: lights never go out)
QVR_TUNABLE(vr_geomod_lights_reach, "64") // ... a light entity belongs to the light-textured surfaces it faces within this many units (at load)
QVR_TUNABLE(vr_geomod_lights_broken, "0.5") // ... it goes out once this share of its fixtures' faces is blasted away
QVR_TUNABLE(vr_geomod_door_throw, "240") // ... a blast throws it at this speed (units/s) at its threshold (0.5x to 2x by how far over it the blast was)
QVR_TUNABLE(vr_geomod_door_spin, "2") // ... and turns it over at this many radians a second
QVR_TUNABLE(vr_geomod_door_size_max, "320") // ... doors bigger than this (units, any side) stay on (a moving wall, a lift)
QVR_TUNABLE(vr_geomod_door_bits_min, "6") // geomoddoors2: a door's leaf breaks into this many pieces at least as it comes off (Voronoi cells of its own solid: vr_geomoddoors_frac.hpp)
QVR_TUNABLE(vr_geomod_door_bits_max, "8") // ... and this many at most
QVR_TUNABLE(vr_geomod_door_rebreak_min, "3") // ... a piece hit hard again breaks into this many at least
QVR_TUNABLE(vr_geomod_door_rebreak_max, "4") // ... and this many at most
QVR_TUNABLE(vr_geomod_door_levels, "3") // ... breaks in all a door's line of pieces takes (its first, then its pieces' and theirs)
QVR_TUNABLE(vr_geomod_door_bit_damage, "40") // ... blast damage at a piece's nearest point that breaks it again (times its size over 24 units, 0.5x to 2x)
QVR_TUNABLE(vr_geomod_door_bit_small, "12") // ... a piece smaller than this (units: the cube root of its volume) is light: picked up, force grabbed and thrown as a crate's board, never in a player's way (at it or bigger: solid, handled as a crate)
QVR_TUNABLE(vr_geomod_door_bit_fade, "4") // ... seconds a door's rubble lies before it fades (over a second) and goes
QVR_TUNABLE(vr_geomod_door_bit_rubble, "5") // ... a piece smaller than this (the same measure) is rubble: seen only, meeting only the level, fading away (too small to see in a hand)
QVR_TUNABLE(vr_geomod_door_hollow, "0.25") // doorgrab2: a door is a panel, not a solid block: its pieces (and a whole leaf) weigh this share of a wooden crate of their volume (0.25: the biggest first piece of e1m1's metal door is the big crate's 65 kg, was 270)
QVR_TUNABLE(vr_geomod_door_bit_kg_max, "100") // ... and no piece weighs more than this many kg (times Door Debris Weight): a giant gate's piece can still be dragged (0: no ceiling)
QVR_TUNABLE(vr_geomod_door_bits_light, "12") // ... light pieces that may lie about a map at once: past it the smallest no player is near, has had in a hand or just let go of fade (each is an entity, a Box3D body and its own draws)

// Graphics > Other
QVR_TUNABLE(vr_brush_budget_mb, "0") // how many megabytes a map's brushes may use at once (their slots in the brush buffers and the lightmap, grown as they come; 0: the platform's, 256 on a PC, 96 on the Quest; geomodcap)
QVR_TUNABLE(vr_brush_slots_start, "256") // ... how many slots a map's load makes for them (then doubled as needed, the lightmaps and brush buffers made again: a hitch)
QVR_TUNABLE(vr_brush_slots_start_carving, "1024") // ... the same with the destructible world on (vr_geomod): a run of blasts fills 256 in seconds, and each growth is a 55-110 ms frame on a Quest 3 (perfnight_quest)
QVR_TUNABLE(vr_brush_bake_ms, "3") // ... how many milliseconds a frame the bake takes at most (each of its workers, on the job pool)
QVR_TUNABLE(vr_brush_bake_workers, "2") // ... how many brushes it bakes at once (each on a worker of the job pool; geomodperf2)
QVR_TUNABLE(vr_brush_upload_ms, "1") // ... how many milliseconds a frame the slots of brushes not shown yet (a crater's) are written at most (one at least; geomodquest)
QVR_TUNABLE(vr_brush_sync_ms, "0.3") // ... how many milliseconds the main thread gives the light's slices on the job pool to stop before it leaves its change for the next frame (a slice's worker not scheduled by the OS; 0: one look; carvefast5)
QVR_TUNABLE(vr_brush_luxel, "16") // ... luxels this many texture units apart (Quake's 16; doubled for a brush whose faces don't fit its lightmap rectangle)
QVR_TUNABLE(vr_brush_bake_fill, "1") // ... the map's light the lights don't explain (bounce, sky, glowing textures: the world's under the face less theirs) added, times this
QVR_TUNABLE(vr_brush_bake_reach, "512") // ... a brush made, changed or removed: the brushes within this many units of it baked again (its shadows on them)
QVR_TUNABLE(vr_skyhole_gain, "3") // skylight: a roof holed to the sky throws a soft light into the room (one light a hole, at its middle under the roof, by the square of the way): its strength, 1 = what the sky's dome and the sun patch's bounce give through a hole of that area (a few units: what light.exe would give), more = brighter than right, as the eye sees a skylit room; 0: none
QVR_TUNABLE(vr_skyhole_cap, "0.75") // ... never over this share of what the open yard gets from the sky (1: as bright as the yard's shade)
QVR_TUNABLE(vr_skyhole_reach, "512") // ... nothing from this many units on (faded out towards it)
QVR_TUNABLE(vr_skyhole_bounce, "0.75") // ... the share of the sun's light ("_sunlight") in it: its patch on the floor thrown back into the room
QVR_TUNABLE(vr_skyhole_merge, "128") // ... holes whose middles are nearer than this share one light
QVR_TUNABLE(vr_skyhole_max, "4") // ... at most this many lights a map (the widest holes; up to 6)
QVR_TUNABLE(vr_skyhole_step, "1.5") // ... its strength follows the open area in steps, each this many times the last (1: every change): a rocket that widens the hole a little leaves the light as it is
QVR_TUNABLE(vr_skyhole_least, "2") // ... it ends where it would add under this many lightmap units (its reach from its strength, never over the reach above; 0: the reach above always)
QVR_TUNABLE(vr_skyhole_default, "0") // ... the sky's light in a map that has no "_sunlight"/"_sunlight2" (id's maps), light units; 0: no hole light there
QVR_TUNABLE(vr_brush_bake_world_faces, "4") // geomodrelight: the world's surfaces round a carve relit this many to a job (on the job pool, nearest the crater first)
QVR_TUNABLE(vr_brush_bake_world_jobs, "16") // ... up to this many jobs a bake worker (vr_brush_bake_workers) a frame, all within vr_brush_bake_ms
QVR_TUNABLE(vr_brush_bake_world_fade, "0.2") // ... a relit surface's new light faded in over this many seconds (0: at once)
QVR_TUNABLE(vr_brush_bake_world_steps, "8") // ... in this many steps (each an upload of its lightmap rectangle)
QVR_TUNABLE(vr_brush_bake_world_step_light, "4") // ... a step for every this many lightmap units the surface's light changes by, up to the steps above (a change this small is shown at once: one upload)
QVR_TUNABLE(vr_brush_bake_world_uploads, "48") // ... at most this many surfaces' rectangles uploaded a frame (the rest the next frame)
QVR_TUNABLE(vr_brush_bedrock_shade, "0.6") // ... a carved world's bedrock (the void behind the outer walls, vr_geomod.cpp) baked this dark (its rock texture dark already): a carve into an outer wall ends on it
QVR_TUNABLE(vr_geomod_bedrock_texture, "") // ... its faces' texture: one of the map's own so named (empty, or the map has none: the built-in dark rock, vr_geomod_rock.cpp); read at each carve
QVR_TUNABLE(vr_geomod_insides_force, "") // ... every wall's inside this one (metal wood stone brick concrete dirt rock, or a map texture's name; empty: the rules, quakevr/data/geomod_insides.txt); read at each map's load: a test aid (insidesgrunge's contact sheets)
// World > Carve Look
QVR_TUNABLE(vr_geomod_look_dirt_bright, "0.75") // ... carvetex, the dirt inside (soil: what the ground's material shows): its colours times this (1: as made); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_dirt_contrast, "1.25") // ... carvetex, the dirt inside (soil: what the ground's material shows): its colours spread about its mean by this (1: as made; 0: flat); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_dirt_sat, "0.9") // ... carvetex, the dirt inside (soil: what the ground's material shows): its colours' saturation times this (1: as made; 0: grey); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_dirt_relief, "3.5") // ... carvetex, the dirt inside (soil: what the ground's material shows): its bumps' strength and its parallax depth times this (1: the world's: vr_normalmap_strength, vr_parallax_depth); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_dirt_scale, "1.15") // ... carvetex, the dirt inside (soil: what the ground's material shows): its size on the faces (1: a texel a unit, its 128 repeat every 128 units; 0.5: half as big); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_brick_bright, "1") // ... carvetex, the brick inside: its colours times this (1: as made); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_brick_contrast, "1.15") // ... carvetex, the brick inside: its colours spread about its mean by this (1: as made; 0: flat); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_brick_sat, "1") // ... carvetex, the brick inside: its colours' saturation times this (1: as made; 0: grey); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_brick_relief, "2") // ... carvetex, the brick inside: its bumps' strength and its parallax depth times this (1: the world's: vr_normalmap_strength, vr_parallax_depth); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_brick_scale, "0.5") // ... carvetex, the brick inside: its size on the faces (1: a texel a unit, its 128 repeat every 128 units; 0.5: half as big); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_concrete_bright, "0.65") // ... carvetex, the concrete inside (also what an unknown material shows): its colours times this (1: as made); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_concrete_contrast, "1.25") // ... carvetex, the concrete inside (also what an unknown material shows): its colours spread about its mean by this (1: as made; 0: flat); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_concrete_sat, "1") // ... carvetex, the concrete inside (also what an unknown material shows): its colours' saturation times this (1: as made; 0: grey); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_concrete_relief, "2.75") // ... carvetex, the concrete inside (also what an unknown material shows): its bumps' strength and its parallax depth times this (1: the world's: vr_normalmap_strength, vr_parallax_depth); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_concrete_scale, "0.5") // ... carvetex, the concrete inside (also what an unknown material shows): its size on the faces (1: a texel a unit, its 128 repeat every 128 units; 0.5: half as big); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_stone_bright, "0.8") // ... carvetex, the stone inside: its colours times this (1: as made); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_stone_contrast, "1.25") // ... carvetex, the stone inside: its colours spread about its mean by this (1: as made; 0: flat); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_stone_sat, "0.9") // ... carvetex, the stone inside: its colours' saturation times this (1: as made; 0: grey); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_stone_relief, "4") // ... carvetex, the stone inside: its bumps' strength and its parallax depth times this (1: the world's: vr_normalmap_strength, vr_parallax_depth); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_stone_scale, "0.5") // ... carvetex, the stone inside: its size on the faces (1: a texel a unit, its 128 repeat every 128 units; 0.5: half as big); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_metal_bright, "0.75") // ... carvetex, the metal inside: its colours times this (1: as made); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_metal_contrast, "1.1") // ... carvetex, the metal inside: its colours spread about its mean by this (1: as made; 0: flat); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_metal_sat, "0.75") // ... carvetex, the metal inside: its colours' saturation times this (1: as made; 0: grey); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_metal_relief, "2.5") // ... carvetex, the metal inside: its bumps' strength and its parallax depth times this (1: the world's: vr_normalmap_strength, vr_parallax_depth); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_metal_scale, "0.5") // ... carvetex, the metal inside: its size on the faces (1: a texel a unit, its 128 repeat every 128 units; 0.5: half as big); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_wood_bright, "0.5") // ... carvetex, the wood inside: its colours times this (1: as made); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_wood_contrast, "1.25") // ... carvetex, the wood inside: its colours spread about its mean by this (1: as made; 0: flat); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_wood_sat, "0.85") // ... carvetex, the wood inside: its colours' saturation times this (1: as made; 0: grey); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_wood_relief, "2.5") // ... carvetex, the wood inside: its bumps' strength and its parallax depth times this (1: the world's: vr_normalmap_strength, vr_parallax_depth); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_wood_scale, "0.75") // ... carvetex, the wood inside: its size on the faces (1: a texel a unit, its 128 repeat every 128 units; 0.5: half as big); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_rock_bright, "0.4") // ... carvetex, the bedrock's rock (also what a rock material shows): its colours times this (1: as made); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_rock_contrast, "1.25") // ... carvetex, the bedrock's rock (also what a rock material shows): its colours spread about its mean by this (1: as made; 0: flat); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_rock_sat, "1") // ... carvetex, the bedrock's rock (also what a rock material shows): its colours' saturation times this (1: as made; 0: grey); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_rock_relief, "3") // ... carvetex, the bedrock's rock (also what a rock material shows): its bumps' strength and its parallax depth times this (1: the world's: vr_normalmap_strength, vr_parallax_depth); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)
QVR_TUNABLE(vr_geomod_look_rock_scale, "0.5") // ... carvetex, the bedrock's rock (also what a rock material shows): its size on the faces (1: a texel a unit, its 128 repeat every 128 units; 0.5: half as big); live (the world shader's call: vr_geomod_rock.cpp VR_GeomodCallLook)

// Body > Body
QVR_TUNABLE(vr_death_view_turn_speed, "30") // ... at most this fast (degrees a second)
QVR_TUNABLE(vr_death_view_smooth, "0.25") // immersive death view: seconds the view takes to follow the head (smoothed; 0 at once)
QVR_TUNABLE(vr_death_view_fade, "0.2") // immersive death view: the view fades in from black over this long as it goes into the head and back on respawning (0 none)
QVR_TUNABLE(vr_death_view_menu_time, "0.3") // immersive death view: seconds the view takes out to Third Person's place as a menu or the console opens, and back into the head as it closes (eased; 0 at once)
QVR_TUNABLE(vr_death_ragdoll_push, "1") // your ragdoll body takes the killing blow's push times this (1 as Quake throws the player, 0 none: only the motion you had), at most 400 units/s (QC vr_deathdoll.qc)
QVR_TUNABLE(vr_holster_leg_follow, "0.4") // hip holsters ride the legs' animation (full body): 0 fixed on the body, 1 all the way with the thighs
QVR_TUNABLE(vr_quad_glow, "2") // the glow's strength (0 none .. 2)
QVR_TUNABLE(vr_quad_glow_light, "2") // the blue light the hands and body cast on the world (0 none .. 2)
QVR_TUNABLE(vr_pent_glow, "2")
QVR_TUNABLE(vr_pent_glow_light, "2")
QVR_TUNABLE(vr_suit_glow, "1")
QVR_TUNABLE(vr_suit_glow_light, "1")
QVR_TUNABLE(vr_torso_head, "1") // its weights: the head's yaw now,
QVR_TUNABLE(vr_torso_head_history, "1") // ... where the head faced lately (a glance turns the torso less),
QVR_TUNABLE(vr_torso_hands, "2.5") // ... both hands' midpoint, when both are in front,
QVR_TUNABLE(vr_torso_one_hand, "0.3") // ... one hand alone in front (the other behind the back or hanging down)
QVR_TUNABLE(vr_torso_hands_down, "2") // ... and both hands hanging by the sides (square to the line between them)
QVR_TUNABLE(vr_torso_head_lag, "0.3") // seconds "lately" spans (the eased head's time constant)
QVR_TUNABLE(vr_torso_side_angle, "45") // a hand further off to the torso's side than this (degrees from the chest) counts less, none 35 degrees on
QVR_TUNABLE(vr_torso_deadzone, "8") // degrees the estimate must be off before the torso turns (then it turns all the way)
QVR_TUNABLE(vr_torso_speed, "12") // how quickly it turns then (1/s; 0: at once)
QVR_TUNABLE(vr_gear_anchor_deadzone, "45") // Equipment Anchor Headset (vr_gear_anchor 1): degrees the head must turn from the holsters' yaw before they follow (then all the way; a glance less than this leaves them be)
QVR_TUNABLE(vr_gear_anchor_speed, "4") // how quickly they follow then (1/s; 0: at once)
QVR_TUNABLE(vr_gear_swim_upright_share, "1") // (swimpouch, vr_gear_swim_upright) the share of the swimming tilt the holsters and pouches ignore (0 .. 1; 1: they stay on the real upright belt, 0: they ride the tilted drawn trunk)
QVR_TUNABLE(vr_gear_swim_upright_in, "0.25") // seconds the gear takes to come upright as the swimming tilt starts (0: at once; the tilt itself takes vr_body_swim_tilt_time)
QVR_TUNABLE(vr_gear_swim_upright_out, "0.25") // seconds it takes to go back onto the drawn trunk once another pose (a mantle, lying down, a slide) takes the tilt over (0: at once)
QVR_TUNABLE(vr_gear_swim_upright_legs, "1") // the share of the swimming legs' kick left out of the hip holsters' and the pouch's leg follow while upright (0 .. 1; 1: the real belt does not kick)
QVR_TUNABLE(vr_torso_neck_max, "70") // degrees the head turns from the torso at most: past it the torso turns with the head at once
QVR_TUNABLE(vr_arm_catchup_time, "0.1") // ladderpose (his note 2026-12-07: "smooth any jump over a small period of time"): a drawn elbow that would jump round its arm (past the wrist's own move) catches up with the solved one over about this many seconds instead of in a frame (vr_avatar.cpp catchUpElbow; vr_body_elbow_catchup 0 turns it off); 0: no catch-up
QVR_TUNABLE(vr_arm_free_speed, "3.75") // ladderpose: metres a second a drawn elbow may move round its arm (past the wrist's own move) with no catch-up at all: normal motion stays as solved (vr_avatar.cpp catchUpElbow)
QVR_TUNABLE(vr_arm_ladder_elbow, "1") // ladderpose: a hand on a ladder's rung poses its elbow below and a little outside the hand, by the rails, as a climber's (this share, 0..1, of the elbow's pole; the wrist's swing eased off as much): yours, flat and VR (vr_avatar.cpp solveArm)
QVR_TUNABLE(vr_body_arm_soft, "0.05") // polewall (his flat note 2026-11-24: the elbow snapped in a flat pole slide): the drawn arms reach softly: over the last share of the arm's length (0..0.5) the elbow eases straight and the bones lengthen a little to keep the wrist, so the elbow never swings round fast as the arm comes straight (vr_avatar.cpp solveArm); 0: the old hard reach
QVR_TUNABLE(vr_bodytrack_torso, "1") // the torso's share: its lean (the spine's tilt), the chest's twist, the hips' facing, and the lean detection (0 .. 1)
QVR_TUNABLE(vr_bodytrack_arm_fit_stretch, "1.5") // how far that fit may lengthen the collarbone and the arm's bones (and 1 / it shorten them) to put the shoulder and the elbow on the tracked ones (1 .. 3; was 1.25)
QVR_TUNABLE(vr_bodytrack_legs, "1") // the legs' share: the feet and knees towards the generated legs (Quest 3 guesses them) (0 .. 1; climbing and swimming feet keep theirs)
QVR_TUNABLE(vr_bodytrack_confidence, "0.5") // below this confidence (0 .. 1) the tracking eases out to the guesses (vr_bodytrack_stats' "gate" line: when it did)
QVR_TUNABLE(vr_bodytrack_smooth, "0.04") // seconds the tracked joints are smoothed over (0: raw)

// Body > Body - Crouched Pose
QVR_TUNABLE(vr_hip_holster_crouch_z, "0")
QVR_TUNABLE(vr_hip_holster_crouch_pitch, "0")
QVR_TUNABLE(vr_hip_holster_crouch_yaw, "0")
QVR_TUNABLE(vr_upper_holster_crouch_x, "0")
QVR_TUNABLE(vr_upper_holster_crouch_y, "0")
QVR_TUNABLE(vr_upper_holster_crouch_z, "0")
QVR_TUNABLE(vr_upper_holster_crouch_pitch, "0")
QVR_TUNABLE(vr_upper_holster_crouch_yaw, "0")
QVR_TUNABLE(vr_upper_holster_crouch_roll, "0")
QVR_TUNABLE(vr_shoulder_holster_crouch_x, "0")
QVR_TUNABLE(vr_shoulder_holster_crouch_y, "0")
QVR_TUNABLE(vr_shoulder_holster_crouch_z, "0")
QVR_TUNABLE(vr_shoulder_holster_crouch_pitch, "0")
QVR_TUNABLE(vr_shoulder_holster_crouch_yaw, "0")
QVR_TUNABLE(vr_shoulder_holster_crouch_roll, "0")
QVR_TUNABLE(vr_ammo_pouch_crouch_y, "0")
QVR_TUNABLE(vr_ammo_pouch_crouch_yaw, "0")
QVR_TUNABLE(vr_ammo_pouch_crouch_roll, "0")

// Flashlight > Flashlight
QVR_TUNABLE(vr_flashlight_brightness, "1")
QVR_TUNABLE(vr_flashlight_range, "1000") // units the beam reaches
QVR_TUNABLE(vr_flashlight_beam, "0.5") // how strong its soft cone of light in the air is, 0..1 (0: none)
QVR_TUNABLE(vr_flashlight_beam_others, "1.5") // flashbeam: the other players' torches' beams, times vr_flashlight_beam (0..2; at most full strength)
QVR_TUNABLE(vr_flashlight_flick_max_move, "1.5") // m/s: the hand moving faster than this (a swing, a punch) never flicks
QVR_TUNABLE(vr_flashlight_flick_cooldown, "0.4") // real seconds after a flick before the next counts (the wrist coming back is not a second flick)
QVR_TUNABLE(vr_flashlight_hand_forward, "-0.05") // metres the torch sits forward in the fist (negative: back),
QVR_TUNABLE(vr_flashlight_hand_up, "-0.04") // and up (negative: down; round 21: on top of the fitted grip)
QVR_TUNABLE(vr_flashlight_saturation, "0.4") // its saturation (0: white, 1: full colour): the light, the visible beam and the lens

// Flashlight > Flashlight - Low Grip
QVR_TUNABLE(vr_flashlight_low_x, "-1")
QVR_TUNABLE(vr_flashlight_low_y, "-1.5")
QVR_TUNABLE(vr_flashlight_low_z, "-1.5")
QVR_TUNABLE(vr_flashlight_low_pitch, "-55")
QVR_TUNABLE(vr_flashlight_low_yaw, "0")
QVR_TUNABLE(vr_flashlight_low_roll, "0")

// Flashlight > Flashlight - On a Gun or Head
QVR_TUNABLE(vr_flashlight_gun_forward, "0") // metres the torch clipped on a gun (B/Y) sits further forward (its lens: 1 cm behind the muzzle),
QVR_TUNABLE(vr_flashlight_gun_up, "0") // up (from under the gun, or beside it: fitted per gun),
QVR_TUNABLE(vr_flashlight_gun_out, "0") // and out (away from the body)
QVR_TUNABLE(vr_flashlight_head_forward, "0") // round 21: metres the torch clipped on the head (B/Y) sits further forward (its lens: level with the eyes),
QVR_TUNABLE(vr_flashlight_head_up, "0") // up (3.5 cm over the eyes),
QVR_TUNABLE(vr_flashlight_head_out, "0") // and out (8.5 cm to the side)
QVR_TUNABLE(vr_flashlight_gun_zone_forward, "0")
QVR_TUNABLE(vr_flashlight_gun_zone_up, "0")
QVR_TUNABLE(vr_flashlight_gun_zone_out, "0")
QVR_TUNABLE(vr_flashlight_gun_zone_radius, "0.12")

// Flashlight > Flashlight - Overhead Grip
QVR_TUNABLE(vr_flashlight_high_x, "-1.5")
QVR_TUNABLE(vr_flashlight_high_y, "-1")
QVR_TUNABLE(vr_flashlight_high_z, "-2.5")
QVR_TUNABLE(vr_flashlight_high_pitch, "0")
QVR_TUNABLE(vr_flashlight_high_yaw, "0")
QVR_TUNABLE(vr_flashlight_high_roll, "0")

// World > World
QVR_TUNABLE(vr_liquid_fall_cushion, "48") // units of water, slime or lava over where a monster lands (standing or knocked down) that take all of its fall damage; shallower takes that share of its speed; 0: liquid takes none
QVR_TUNABLE(vr_enemy_drops_chance_mult, "1.0")
QVR_TUNABLE(vr_ammobox_drops_chance_mult, "1.0")
QVR_TUNABLE(vr_item_float_height, "26") // units above the floor the map's weapons, armour, powerups and keys float at (0: on the floor); next map

// Carrying and Throwing > Carrying
QVR_TUNABLE(vr_box3d_hand_hold_mass, "20") // kg, the heaviest prop an open hand or a weapon holds up (heavier: it slips through, pushed still); 0: no limit
QVR_TUNABLE(vr_box3d_throw_grace_speed, "0.75") // m/s, the throw (the hand's throw speed, or its spin at the thing's reach) from which vr_box3d_throw_grace applies: a slower release (opening the hand held still) keeps meeting the hand, so it rests on the palm
QVR_TUNABLE(vr_box3d_hand_mass, "3") // kg, what an empty hand pushes with (and each hand holding a prop, with its own mass): a prop keeps hand / (hand + its mass) of the kinematic push (vr_box3d.cpp pushShare); 0: no limit
QVR_TUNABLE(vr_box3d_press_max, "50") // with it: cm the hand is held back at most; pressed deeper, it goes into that prop by the rest (still not pushing it)
QVR_TUNABLE(vr_box3d_push_force, "200") // N, the most an arm shoves a prop with once it has hit it (a hand's body pushing on: vr_box3d.cpp limitPushes); 0: no limit
QVR_TUNABLE(vr_box3d_weapon_arm_mass, "1") // kg, the arm behind a held weapon: it pushes with this and its own Mass (Weapon Weights: the shotgun 3 kg, 4 in all; the rocket launcher 9; vr_box3d.cpp reachMass); this and vr_box3d_hand_mass 0: no limit
QVR_TUNABLE(vr_physsound_impact, "1") // props hitting the level, doors and each other: volume (0 off)
QVR_TUNABLE(vr_physsound_min_speed, "1.5") // m/s, the slowest hit that knocks (a 4 cm drop; quietly)
QVR_TUNABLE(vr_physsound_full_speed, "10") // m/s, a hit this hard or harder at full volume (a 1 m drop: 7.8)
QVR_TUNABLE(vr_physsound_interval, "0.12") // s, a prop knocks at most this often (a harder hit, twice as loud, sooner)
QVR_TUNABLE(vr_physsound_bodies, "1") // ragdolls and pushable corpses hitting the level, props and each other (flesh): volume (0 off, up to 2)
QVR_TUNABLE(vr_physsound_living, "1") // a living monster down as a ragdoll (knocked down, thrown, falling) knocking as a corpse does: volume, times Bodies' (0 off, up to 2)
QVR_TUNABLE(vr_physsound_body_min_speed, "2") // m/s, the slowest hit of a body's that knocks (a settling pile's twitches are slower)
QVR_TUNABLE(vr_physsound_scrape, "0.8") // props sliding with friction (dragged, shoved, skidding): volume (0 off)
QVR_TUNABLE(vr_physsound_scrape_min, "0.3") // m/s, the slowest slide that scrapes
QVR_TUNABLE(vr_physsound_scrape_full, "3") // m/s, a slide this fast or faster at full volume
QVR_TUNABLE(vr_physsound_strain, "0.4") // a climbable rope's creak as it takes a player's weight (a grab, a swing's low point): volume (0 off)
QVR_TUNABLE(vr_physsound_strain_catch, "400") // units/s, the fall a rope catches at full strain (a drop of 100 units)
QVR_TUNABLE(vr_physsound_strain_from, "0.1") // of the player's weight, the least a swing's low point adds that creaks (a sway: none)
QVR_TUNABLE(vr_physsound_strain_full, "0.9") // of the player's weight, a swing's low point adding this much at full strain
QVR_TUNABLE(vr_swim_sound_min, "0.5") // m/s, the slowest swimming stroke of a headset's hand that is heard
QVR_TUNABLE(vr_swim_sound_floor, "0.45") // the slowest stroke's volume (a fast one's 0.9), times vr_water_sounds
QVR_TUNABLE(vr_held_collide_max, "5") // with it: cm, the most each hand is drawn moved back (pressed further, they overlap by the rest)
QVR_TUNABLE(vr_held_collide_wall_max, "40") // with it: cm, the most it and the hand are drawn held back (pushed further, it goes in by the rest; the server drops it 32 units past)
QVR_TUNABLE(vr_held_fit_gap, "-4.5") // with it: cm between the curled fingers and what they hold (negative: sunk in)
QVR_TUNABLE(vr_grip_fit_finger_depth, "0.4") // with it: cm the fingers and thumb may press into the prop (contact)
QVR_TUNABLE(vr_grip_fit_palm_depth, "0.2") // with it: cm the palm, the back of the hand and the wrist may press into it
QVR_TUNABLE(vr_grip_fit_reach, "0.75") // with it: the most it is moved, in hand lengths (the least overlap within that if it can't clear)
QVR_TUNABLE(vr_grip_seat_reach, "6") // with it: cm a thing may be brought to the palm (or out of it) as it is taken, so that what is drawn of it touches (0: only moved out of the hand)
QVR_TUNABLE(vr_grip_seat_turn, "30") // with it: degrees it may be turned as it is taken, so that a sloping side lies flat on the palm (0: never turned)
QVR_TUNABLE(vr_carry_grab_bias, "0") // cm: a hand takes a box, gib, backpack or armour if its fist (the palm and the curled fingers) is within this of the thing's drawn surface (negative: pressed that far into it; vr_held.cpp grabTouch)
QVR_TUNABLE(vr_weapon_catch_window, "0.25") // s (the game's): a weapon in the air is caught by a grip closed up to this long before it reaches the fist (0.125 for one lying about), and the hand that tossed it may close again at once: it catches it once it comes back down (not within 0.05 s of letting go); 0: as a weapon lying about (QC wpnthrow_midair_catch)
QVR_TUNABLE(vr_carry_two_hands_reach, "2") // with it: cm past Grab Distance Bias the other hand may be off the surface of what one hand holds and still take it (the hand that let go of it grips it again where it is: a fitted prop sits about 1 cm off the fist test; vr_carry2h.cpp reaches)
QVR_TUNABLE(vr_carry_two_hands_drift, "8") // with it: cm each hand may be off its grip (hands pulled apart or pushed together) before vr_carry_two_hands_detach counts; the drawn hands stay on their grips (0: on the controllers)
QVR_TUNABLE(vr_armor_scale, "0.5") // with it: the armour's size (1: Quake's, a metre tall; next map)
QVR_TUNABLE(vr_carry_nudge, "1") // how hard hands and guns push them
QVR_TUNABLE(vr_pickup_float_grace_time, "0.4") // with it: how long (seconds from the hand reaching it) before a hand still pushing into it knocks it loose
QVR_TUNABLE(vr_pickup_float_grace_swat, "2") // with it: a hand faster than this (m/s) knocks it at once (a swat)
QVR_TUNABLE(vr_carry_throw_mult, "1") // how fast they leave the hand
QVR_TUNABLE(vr_carry_throw_damage, "8") // damage of a box thrown hard (at about 6 m/s; more the faster)
QVR_TUNABLE(vr_throw_heavy_from, "8") // kg: props heavier than this hurt more thrown (0: off; weapons never)
QVR_TUNABLE(vr_throw_heavy_exp, "1") // the curve's exponent (1: in proportion to the mass)
QVR_TUNABLE(vr_throw_heavy_max, "5") // the most it multiplies by
QVR_TUNABLE(vr_gun_wall_max, "40") // cm, the most a held weapon and its hand are held out of the level (pushed further, they go in by the rest; the weapon keeps resting where it was held)
QVR_TUNABLE(vr_hand_collide, "5") // cm a free hand and what the other hand holds (its weapon, or the prop it holds alone) are each drawn moved back at most as the hand meets its surface (vr_hand_collide_props_margin off it), by half how deep it would be, as a prop held there and that thing (vr_held_collide_max); pressed further, the hand sinks in by the rest (0: it always passes through)
QVR_TUNABLE(vr_hand_collide_props_margin, "1") // cm off the surface of the prop or the weapon the other hand holds the free hand's palm and knuckles stop (0..2: the drawn skin about at it)

// Carrying and Throwing > Crates
QVR_TUNABLE(vr_crates_chance, "0.06") // the chance a spot by a wall (one every 24 units along it) gets a crate, before the limits
QVR_TUNABLE(vr_crates_corner, "4") // times the chance in a corner (a wall beside the spot along the wall)
QVR_TUNABLE(vr_crates_max, "24") // most crates in a map (a stack counts two)
QVR_TUNABLE(vr_crates_spacing, "224") // units between crate spots
QVR_TUNABLE(vr_crates_stack, "0.25") // the chance a crate has another on top (turned and off centre a little)
QVR_TUNABLE(vr_crates_large, "0.4") // the share of large crates (the rest small)
QVR_TUNABLE(vr_crates_barrels, "0.1") // the roll for a barrel (a barrel fits more often: 0.1 comes out at about 13% of the crates and barrels; 0.15 at 19%; the author 2026-10-11: fewer barrels); was: the share of barrels (upright; a stack's top too, on a crate or a barrel: crates and barrels mixed; the NOTES.md note 2026-10-07 23:01:54)
QVR_TUNABLE(vr_crates_barrel_lying, "0.15") // the share of barrels standing alone that lie on their side along the wall
QVR_TUNABLE(vr_crates_clearance, "72") // units of open floor kept in front of a crate (a passage stays passable)
QVR_TUNABLE(vr_crates_margin, "56") // units from any other entity (doors, lifts and teleporters more, the start most)
QVR_TUNABLE(vr_crates_seed, "0") // mixed with the map's name: another layout (the same each load)
QVR_TUNABLE(vr_crate_impact, "16") // m/s: a crate hitting something this hard breaks (less: damaged from 70% of it); 0: never
QVR_TUNABLE(vr_crate_piece_impact, "8") // m/s: a crate's piece thrown into something this hard bursts (from half, damaged); 0: never
QVR_TUNABLE(vr_carry_grab_ease, "0.12") // seconds for a prop to settle into one hand or both wrists to settle on their grips (0 for instant)
QVR_TUNABLE(vr_carry_slam_height, "10") // cm: the hands' middle at least this far over the eyes is over the head
QVR_TUNABLE(vr_carry_slam_speed, "3") // m/s: the hands swung down at least this fast (mostly downwards) break it on what they meet
QVR_TUNABLE(vr_carry_slam_window, "1") // s after it was last over the head a swing down still counts
QVR_TUNABLE(vr_carry_slam_damage, "2") // what it is swung onto takes this times a punch with it in hand (times its speed over the least, at most twice)
QVR_TUNABLE(vr_crate_slam_throw_damage, "0.55") // let go of from over the head, its first hard landing takes this share of its full health (0.55: two such throws break it)
QVR_TUNABLE(vr_crate_slam_throw_speed, "3") // m/s: ... a landing at least this fast
QVR_TUNABLE(vr_crate_hit_volume, "2.5") // a crate knocked (hit, not broken): its crack of wood times this (1: as before, 2026-11-02; up to 4, over full: SND_LOUD)
QVR_TUNABLE(vr_crate_break_volume, "2") // a crate breaking: its sound times this (1: as before; up to 4)
QVR_TUNABLE(vr_crate_pieces, "12") // pieces a small crate breaks into (a large one more, by its size)
QVR_TUNABLE(vr_crate_piece_max, "48") // most pieces lying about at once (the oldest turn to dust)
QVR_TUNABLE(vr_crate_piece_time, "60") // s a piece lies about before it fades away (0: for ever)
QVR_TUNABLE(vr_crate_ammo, "0.35") // the chance a crate holds a small box of ammo for a weapon you have (or the shotgun)
QVR_TUNABLE(vr_crate_health_box, "0.2") // the chance a crate holds a small health box
QVR_TUNABLE(vr_crate_item_pop, "3.5") // how hard what a crate held pops out when it breaks (m/s: up, and a little outwards)
QVR_TUNABLE(vr_crate_crowbar, "0.1") // the chance a crate placed about the map (the top of a stack) has a crowbar lying on it (next map)
QVR_TUNABLE(vr_crate_crowbar_max, "4") // most crowbars on crates in a map
QVR_TUNABLE(vr_crate_flaregun, "0.1") // the chance a top placed about the map (a crate's or an upright barrel's) has a loaded flare gun lying on it, rolled apart from the crowbars (next map)
QVR_TUNABLE(vr_crate_flaregun_max, "2") // most flare guns on crates in a map

// Carrying and Throwing > Force Grab
QVR_TUNABLE(vr_forcegrab_outline, "1") // the glow round what a hand's force grab points at (strength, 0 off)
QVR_TUNABLE(vr_forcegrab_fx_along, "1") // units: the effect's start moved from the palm's middle towards the fingers (negative: towards the wrist)
QVR_TUNABLE(vr_forcegrab_fx_out, "0.6") // units: and out of the palm's surface, on its side (negative: into the hand)
QVR_TUNABLE(vr_forcegrab_distance, "260") // units objects can be pulled from (forcegrab3, 2026-12-17: was 200),
QVR_TUNABLE(vr_forcegrab_cone, "22") // degrees off where the hand points (forcegrab3: was 15; a sighted point at arm's length is ~28 off the arm's line)
QVR_TUNABLE(vr_forcegrab_lenient_least, "0.5") // the least and
QVR_TUNABLE(vr_forcegrab_lenient_most, "2") // the most of a player's vr_forcegrab_leniency the server takes (the two above times it; the menu's slider ends there too)
QVR_TUNABLE(vr_forcegrab_flat_distance, "200") // flat-screen play's force grab (it aims by the view): units objects can be pulled from (forcegrab3 kept flat play's at the old 200)
QVR_TUNABLE(vr_forcegrab_flat_cone, "15") // and degrees off the view's middle (kept at the old 15)
QVR_TUNABLE(vr_forcegrab_flick_speed, "1.0") // m/s back or up the hand flicks to pull,
QVR_TUNABLE(vr_forcegrab_flick_turn, "250") // or degrees/s the fingers swing that way
QVR_TUNABLE(vr_forcegrab_time, "0.35") // seconds of flight, plus
QVR_TUNABLE(vr_forcegrab_speed, "1000") // a second per this many units
QVR_TUNABLE(vr_forcegrab_arc, "0.2") // height of the arc, of the distance
QVR_TUNABLE(vr_forcegrab_catch_radius, "14") // units from the hand it can be caught,
QVR_TUNABLE(vr_forcegrab_catch_early, "0.35") // the grip pressed at most this early,
QVR_TUNABLE(vr_forcegrab_catch_blend, "0.15") // seconds a caught weapon takes to ease from how it flew into the hand (0 at once; visual only)

// Carrying and Throwing > Gibs and Corpses
QVR_TUNABLE(vr_gib_throw_damage, "4") // and of a gib or head
QVR_TUNABLE(vr_gib_health, "12") // the damage that destroys a gib (a head takes half as much again)
QVR_TUNABLE(vr_gib_overkill_melee, "0.5") // the share of a hand's blow's overkill (damage past its health) that counts towards gibbing a monster; Quad's all of it (QC combat.qc VR_Gib_Overkill; 1 before his note 2026-11-02)
QVR_TUNABLE(vr_gib_overkill_prop, "0.1") // and of a thrown, flung or fallen prop's (a limb or head it hit still pops; 1 before his note 2026-11-02)
QVR_TUNABLE(vr_gib_overkill_blade, "0") // and of a blade thrown blade first (point or edge in: it kills whole, the blade left in the body; 1 before his note 2026-11-12), and of a thrown sword or dagger any way (his note 2026-11-15)
QVR_TUNABLE(vr_throw_kill_push, "0.5") // times vr_kill_push for a kill by a thrown blade (an axe, sword or dagger: weapons.txt embed; VR and flat throws): how far its body is thrown (QC combat.qc VR_KillPush_Mult; 1 before his note 2026-11-23: "they fly too far")
QVR_TUNABLE(vr_gib_splat_speed, "250") // units/s a thrown gib or head must hit a wall or a monster at to burst
QVR_TUNABLE(vr_gib_splat_throw, "7") // m/s of the throwing hand from which a thrown gib or head bursts on a wall instead of sticking, however heavy; 0 off
QVR_TUNABLE(vr_gib_burst_speed, "5") // m/s: a hand's or weapon's hit on a gib, or one held and smashed into something, this fast (relative) bursts it; from half as fast it wears it (and bounces off the hand)
QVR_TUNABLE(vr_gib_burst_head, "1.3") // times vr_gib_burst_speed for a head
QVR_TUNABLE(vr_gib_burst_small, "0.7") // times vr_gib_burst_speed for a small gib or brain chunk
QVR_TUNABLE(vr_gib_bounce, "0.4") // how much a gib a hand hits short of bursting bounces off it (restitution: 0 dead, 1 elastic)
QVR_TUNABLE(vr_corpse_health_mult, "2") // times every monster's corpse health (vr_corpse_health_<monster>): the damage that gibs a corpse or a ragdoll
QVR_TUNABLE(vr_corpse_collide_mass, "150") // kg: a pushable corpse's mass (heavier: harder to push; a player walking into one shoves it under about 60)
QVR_TUNABLE(vr_corpse_collide_friction, "1") // a pushable corpse's friction (with the floor's: 0.6)

// Carrying and Throwing > Gibs and Corpses - Corpse Damage and Health
QVR_TUNABLE(vr_corpse_health_grunt, "80") // the damage that gibs a grunt's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_enforcer, "80") // the damage that gibs a enforcer's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_dog, "80") // the damage that gibs a dog's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_fiend, "180") // the damage that gibs a fiend's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_ogre, "140") // the damage that gibs a ogre's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_knight, "80") // the damage that gibs a knight's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_hellknight, "160") // the damage that gibs a hellknight's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_vore, "220") // the damage that gibs a vore's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_shambler, "280") // the damage that gibs a shambler's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_scrag, "80") // the damage that gibs a scrag's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_fish, "80") // the damage that gibs a fish's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_zombie, "60") // the damage that gibs a beheaded zombie's corpse (its ragdoll; times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_mummy, "120") // the damage that gibs a beheaded mummy's corpse (Rogue; its ragdoll; times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_gremlin, "100") // the damage that gibs a gremlin's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_scourge, "180") // the damage that gibs a scourge's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_health_eel, "80") // the damage that gibs a eel's corpse or ragdoll (times vr_corpse_health_mult)
QVR_TUNABLE(vr_corpse_dmg_shots, "1") // times the damage corpses and ragdolls take from shotguns and the grunts' guns
QVR_TUNABLE(vr_corpse_dmg_nails, "1") // times the damage corpses and ragdolls take from nails, an enforcer's laser, knights' and scrags' spikes
QVR_TUNABLE(vr_corpse_dmg_explosions, "1") // times the damage corpses and ragdolls take from rockets, grenades, plasma and their blasts
QVR_TUNABLE(vr_corpse_dmg_lightning, "1") // times the damage corpses and ragdolls take from the lightning gun, Mjolnir, a discharge
QVR_TUNABLE(vr_corpse_dmg_blunt, "1") // times the damage corpses and ragdolls take from a crowbar, a gun or Mjolnir swung, a pommel
QVR_TUNABLE(vr_corpse_dmg_fists, "1") // times the damage corpses and ragdolls take from an empty fist
QVR_TUNABLE(vr_corpse_dmg_blades, "1") // times the damage corpses and ragdolls take from the axe's and a sword's edge or point, swung or thrown; a stuck axe bleeding it
QVR_TUNABLE(vr_corpse_dmg_chainsaw, "1") // times the damage corpses and ragdolls take from the chainsaw
QVR_TUNABLE(vr_corpse_dmg_props, "0.25") // times the damage corpses and ragdolls take from thrown or flung boxes, gibs, heads and weapons, deflected shots, a prop in the fist (0.25: one crate or barrel thrown does not burst a body, his note 2026-11-02; 1 before)
QVR_TUNABLE(vr_corpse_dmg_fire, "1") // times the damage corpses and ragdolls take from burning (vr_burn_corpse_damage first)
QVR_TUNABLE(vr_corpse_dmg_bash, "1") // times the damage corpses and ragdolls take from bashes, shoves and headbutts
QVR_TUNABLE(vr_corpse_dmg_other, "1") // times the damage corpses and ragdolls take from anything else: monsters' blows, kicks, crushers

// Carrying and Throwing > Gibs and Corpses - Ragdolls
QVR_TUNABLE(vr_corpse_placed_wake, "160") // units: a placed corpse a player comes this near becomes a ragdoll (vr_corpse_placed); one that got none (no room) sleeps again past 1.5 times this, to try once more// Knockdowns (QC vr_knockdown.qc; vr_box3d.cpp "Knockdowns"; Combat > Knockdowns): a shove can knock a monster with a
QVR_TUNABLE(vr_ragdoll_float_water, "1.05") // a ragdoll's (or corpse's) lift in water at full depth, times its weight: above 1 it floats, below it sinks (the torso floats more than the limbs, an armoured knight less); 0: none
QVR_TUNABLE(vr_ragdoll_float_slime, "1.15") // ... in slime
QVR_TUNABLE(vr_ragdoll_float_lava, "1.4") // ... in lava (it floats on it, burning: QC vr_burn_lava_bodies)
QVR_TUNABLE(vr_ragdoll_drag_water, "1.5") // 1/s: how fast water damps a ragdoll's motion and spin (twice that at 60 units/s, more the faster: a fall into it is braked, a sink is slow); 0: none
QVR_TUNABLE(vr_ragdoll_drag_slime, "3") // ... slime's
QVR_TUNABLE(vr_ragdoll_drag_lava, "5") // ... lava's
QVR_TUNABLE(vr_ragdoll_grab, "1") // take a ragdoll's limb: 0 never, 1 by hand (an old config's 2: the same)
QVR_TUNABLE(vr_ragdoll_grab_force, "4000") // N: the most a hand pulls a held limb with (3000: a grunt lifted by his chest sags a unit; 1500: about 18)
QVR_TUNABLE(vr_ragdoll_grab_fit, "1") // a taken limb's surface brought onto the palm (as a carried prop's: vr_held_surface_fit); 0: held where the hand's middle was
QVR_TUNABLE(vr_ragdoll_hand_stick, "80") // cm: the most the hand holding a limb is drawn off its controller to stay on the limb (it lags and sags; further it slips off: vr_foegrab_slip_far), as far as its arm reaches; 0: on the controller
QVR_TUNABLE(vr_ragdoll_hand_turn, "70") // degrees: and the most it is drawn turned off it, with the limb twisting in the hand (the hand turns about its fingers on the limb)
QVR_TUNABLE(vr_ragdoll_hand_rest, "6") // cm: the hand drawn on a held limb slid at most this along the way to its mesh, for its palm to rest on it (not off it, not sunk in it; a tug's on the weapon too); 0: as the hold has it
QVR_TUNABLE(vr_ragdoll_throw, "1") // times the hand's throw a limb let go of keeps (0: only what the pull gave it)
QVR_TUNABLE(vr_ragdoll_blood, "1") // a ragdoll's limbs flung fast leave blood trails and drops (as gibs do: vr_gib_blood_trail)
QVR_TUNABLE(vr_agrunt_pose_lod, "1") // armed humanoids: one no player can see (farther than vr_agrunt_pose_lod_near from each, and outside each one's view or out of his PVS) and doing nothing its pose times (no attack, cast, shove, aim or guard, no weapon taken up) is posed on the server once every vr_agrunt_pose_lod_frames frames, its weapons carried along between, posed the first frame it is seen (QC VR_AGP_Lod); 0 every frame
QVR_TUNABLE(vr_agrunt_pose_lod_frames, "8") // ... server frames: posed once in this many (2: every other, as before 1.1.1; an alert one's or a chainsaw's at most 2: its engine's sound is in its pose); 0 or 1 every frame, no LOD
QVR_TUNABLE(vr_agrunt_pose_lod_near, "384") // ... units: always posed within this of a player's eyes
QVR_TUNABLE(vr_agrunt_pose_lod_cone, "80") // ... degrees: in a player's view within this of where he looks (a headset's widest corner ~60-65 and a margin); unseenfar
QVR_TUNABLE(vr_agrunt_think_lod_frames, "4") // (aglod) a far, unseen, quiet armed humanoid's whole weapon think (the shot, throw and strike scans, the parry frame, the pose) runs once in this many server frames, its weapons carried along between, every frame again the frame anything changes (QC VR_AG_ThinkLod) (alert ones too: the pose's own LOD poses those every other frame); 0 or 1 every frame
QVR_TUNABLE(vr_worn_backpack_lod_near, "1500") // a worn backpack farther than this from every player and outside each one's view (vr_agrunt_pose_lod_cone) is not placed on its wearer that frame (placed again as it comes near or into view); 0 always placed
QVR_TUNABLE(vr_ragdoll_per_frame, "4") // the most new ragdolls made in one server frame (0.7 ms each: a rocket into a crowd, a mass kill); the rest wait for the next frames, oldest death first, playing their death frames meanwhile; knockdowns at once; 0: no limit
QVR_TUNABLE(vr_ragdoll_sleep_skip, "1") // a ragdoll asleep and unchanged is not written again each step (box3d writeRagdoll: only its message time moves on); 0 written every step (the A/B and determinism check)
QVR_TUNABLE(vr_hitmodel_skin_keep, "1") // the precise hits keep a ragdoll's and an armed humanoid's skinned body (and its hierarchy's bounds) while unchanged, not made or copied again for each trace (the same vertices bit for bit); 0 as before (the A/B check)
QVR_TUNABLE(vr_ragdoll_smooth, "1") // drawn between the server's last two steps, as props are (smooth at a headset's 90 Hz over the server's 72); 0 the latest step (judders)
QVR_TUNABLE(vr_ragdoll_held_local, "1") // a held limb's ragdoll follows your hand at the frame rate, as a held prop does (the server's step lags it); 0 the server's pose only
QVR_TUNABLE(vr_ragdoll_active_headshot, "0.05") // the strength a headshot or a beheading leaves (an almost pure collapse)
QVR_TUNABLE(vr_ragdoll_active_env_brace, "1") // falling onto a floor, a wall or a crate within reach: his arms go out to it and take the landing, giving
QVR_TUNABLE(vr_ragdoll_active_env_lean, "1") // dying with a wall behind or beside him: a hand braced on it, he slumps down it (a crate: braced, not held)
QVR_TUNABLE(vr_ragdoll_active_env_slide, "0.6") // body weights a wall he leans on (env_lean) holds his body up at most, fading: he slides down it slowly, not dropping (0: off)
QVR_TUNABLE(vr_ragdoll_active_env_ledge, "1") // falling past a ledge's lip near a hand: he grabs it and hangs a moment before dropping
QVR_TUNABLE(vr_ragdoll_active_env_grip, "1.2") // body weights a hand holding a ledge takes at most (a lean's: a third of it; a heavy monster less); past it he slips off
QVR_TUNABLE(vr_ragdoll_active_env_hang, "1.8") // s: about how long he hangs from a ledge (each 0.45 to 1.65 times it)
QVR_TUNABLE(vr_ragdoll_active_env_arms, "1") // times the strength of his arms reaching for what is round him (a catch, a lean, a ledge's hold, a brace; 0..2)
QVR_TUNABLE(vr_ragdoll_mass, "80") // kg: a ragdoll's whole mass (its parts by their volume); each class has its own by default (vr_ragdoll_<class>_mass), this is for a class set to -1
QVR_TUNABLE(vr_ragdoll_friction, "0.8") // a ragdoll's friction (with the floor's: 0.6)
QVR_TUNABLE(vr_ragdoll_joint_friction, "1.5") // N m: the joints' friction (a motor holding each still up to this torque); 0 limp
QVR_TUNABLE(vr_ragdoll_damping, "0.4") // its parts' angular damping (1/s): less flailing
QVR_TUNABLE(vr_ragdoll_blast, "2") // times the throw a blast gives a prop of a ragdoll's mass (explosions throw ragdolls)
QVR_TUNABLE(vr_ragdoll_joint_stiffness, "0") // Hz: a spring in each joint pulling it back towards how he stood (0 none; 1-3 a body with some tone left)
QVR_TUNABLE(vr_ragdoll_limits, "1") // the joints' limits (cone, twist, the knees' and elbows' range) times this (0.25 stiff .. 1.5 loose)
QVR_TUNABLE(vr_ragdoll_active_strength, "1") // times the joints' strength (0 limp .. 3)
QVR_TUNABLE(vr_ragdoll_active_hertz, "10") // Hz: a joint's spring towards its pose at full strength (at most 20)
QVR_TUNABLE(vr_ragdoll_active_damping, "1") // its damping (1: critical)
QVR_TUNABLE(vr_ragdoll_active_torque, "2") // a joint's motor at full strength: at most this many times the weight of what hangs on it times its lever (a blow or a hand overpowers it)
QVR_TUNABLE(vr_ragdoll_active_fade, "1") // times how long the strength lasts (his death animation's length: the legs give first, then the torso, the arms, the head)
QVR_TUNABLE(vr_ragdoll_active_pin, "0.6") // body weights: his pelvis pulled along his death animation's at first (its throw back or forward kept), at most this force; 0 none
QVR_TUNABLE(vr_ragdoll_active_pin_time, "0.3") // s: and that pull fading out over this
QVR_TUNABLE(vr_ragdoll_active_stumble, "90") // units/s: dying on the move at least this fast, he stumbles on (carried a moment, a leg stepping ahead); 0 never
QVR_TUNABLE(vr_ragdoll_active_crawl_force, "1.3") // body weights: his arms' pull along the floor at most
QVR_TUNABLE(vr_ragdoll_active_dismember_time, "3") // s: how long he writhes holding the stump once down
QVR_TUNABLE(vr_ragdoll_active_writhe, "1") // times how far his torso and legs stir as he writhes (0 still .. 3)
QVR_TUNABLE(vr_ragdoll_active_balance_time, "1.2") // s: on one leg, how long he tries to keep his balance at most
QVR_TUNABLE(vr_ragdoll_active_balance_lean, "15") // degrees: and he falls once leaning this far from how he stood
QVR_TUNABLE(vr_ragdoll_active_paddle, "4.5") // s: in water he paddles about this long (each 0.8 to 1.2 times it), weakening from a third of it on
QVR_TUNABLE(vr_ragdoll_active_flail, "1.5") // s: in lava he flails about this long (slime: 1.4 times it; each 0.8 to 1.2 times it)
QVR_TUNABLE(vr_ragdoll_active_stagger_lean, "30") // degrees: its middle leaning over its feet past this for 0.36 s (or twice it at once), the stagger falls whatever its balance
QVR_TUNABLE(vr_ragdoll_active_stagger_push, "2") // m/s: a fresh two-hand shove's push on its top (its pelvis carried by its pin, its feet none)
QVR_TUNABLE(vr_ragdoll_active_stagger_pin, "2") // body weights: its pelvis's pin at most, steady (times 0.2 .. 1 by its balance: the knockdown's chance against the roll; its muscles' hold on its weight and its upright too)
QVR_TUNABLE(vr_ragdoll_active_stagger_blend, "0.2") // s: recovered, its ragdoll blended into the animated monster over this
QVR_TUNABLE(vr_ragdoll_active_stagger_settle, "1") // m/s: its backpedal near done (its pin's carry 90% over), slower than this, steady and not mid-step: it has recovered (0.4, from 0.2 s past its carry, before: it froze a moment at its end)
QVR_TUNABLE(vr_ragdoll_active_stagger_settle_time, "0.35") // s: still up this long past its carry, it has recovered however it moves (1.2 before)
QVR_TUNABLE(vr_ragdoll_active_stagger_drop, "20") // units: the floor under its pelvis this much lower than where it stood (stepped off a ledge, the top of stairs) a moment: it falls, sure-footed or not (no backpedalling on air); 0: never
QVR_TUNABLE(vr_knockdown_ledge_backpedal, "1") // a shove over a ledge makes one that can stagger backpedal on its feet to the edge and fall over it (VR_Knockdown_LedgeBackpedal); 0: launched whole past the edge (vr_knockdown_shove_ledge_*), as those that can't stagger are
QVR_TUNABLE(vr_knockdown_ledge_backpedal_speed, "0.4") // its first speed, times the shove's own speed (vr_push's, a running shove's, its weight's)
QVR_TUNABLE(vr_knockdown_ledge_backpedal_least, "70") // u/s: its first speed at least
QVR_TUNABLE(vr_knockdown_ledge_backpedal_most, "300") // u/s: its first speed at most (its legs keep up to about this)
QVR_TUNABLE(vr_knockdown_ledge_backpedal_push, "0.35") // the shove's push on its top, times this (more: it leans back further and sags)
QVR_TUNABLE(vr_knockdown_ledge_backpedal_hertz, "10") // its pelvis's pin, its stiffness (a stagger's 5): less sits it down on a long way back
QVR_TUNABLE(vr_knockdown_ledge_backpedal_tip, "100") // u/s: gone over the lip, carried on at the speed it has, at least this
QVR_TUNABLE(vr_knockdown_ledge_backpedal_past, "32") // units: ... this far on or until it has dropped
QVR_TUNABLE(vr_knockdown_ledge_backpedal_vary, "0.2") // its first speed and how far it goes, each times 1 plus or minus up to this, by chance
QVR_TUNABLE(vr_knockdown_ledge_backpedal_carry, "2") // how far it goes at least, times the way to past the edge (its speed slows evenly to none over it: more goes over the edge faster), times up to the vary's more
QVR_TUNABLE(vr_knockdown_restagger_push, "1") // stagger2: a shove or kick on one already staggering adds this many times a fresh blow's carry to what was left of the first's (its stagger begun again along both); its fall's push (toppled) times this too
QVR_TUNABLE(vr_knockdown_restagger_topple, "2.5") // stagger2: ... it goes over at once at its knockdown chance times this (at most 1; the stamina's cut too); else it staggers on, the less steady
QVR_TUNABLE(vr_ragbody_margin, "2") // units: a staggering, falling or rising enemy's body (vr_ragbody.hpp) stops your walk this far from its torso, hips, head and legs as they stand
QVR_TUNABLE(vr_ragbody_up, "0.36") // ... with its hips and chest at least this share of their standing height over its feet it stops you as it stands (the lowest stagger measured, a knight's, 0.32 to 0.42)
QVR_TUNABLE(vr_ragbody_down, "0.26") // ... less and less from there to this share, where you walk over it (the highest lying one 0.24)
QVR_TUNABLE(vr_ragbody_push, "80") // ... walking on into one that staggers walks it back this fast at full stick (units/s; 0: it holds you up)
QVR_TUNABLE(vr_knockdown_ledge_backpedal_balance, "0.7") // its balance, from this to 1 by chance (its torso's tone: how it flails going back; under about this it sags too far to keep going)
QVR_TUNABLE(vr_knockdown_ledge_topple, "56") // units: a shove with a ledge this near ahead of its middle topples it over at once (the old launch); further, up to vr_knockdown_ledge_backpedal_reach, it backpedals (his note, 2026-11-05)
QVR_TUNABLE(vr_knockdown_ledge_backpedal_reach, "92") // units: ... with a ledge further than this ahead of its middle, the shove is an ordinary one (no ledge)
QVR_TUNABLE(vr_knockdown_ledge_backpedal_yaw, "6") // degrees: its way off the shove's, up to this either way, by chance
QVR_TUNABLE(vr_ragdoll_active_getup_pin, "2.5") // body weights: its pelvis's pin to the get-up's at most
QVR_TUNABLE(vr_ragdoll_active_getup_blend, "0.2") // s: risen, its ragdoll blended into the animated monster over this
QVR_TUNABLE(vr_ragdoll_active_getup_pace, "0.8") // its get-up's frames' speed, times the get-up's own (vr_knockdown_getup_speed)
QVR_TUNABLE(vr_ragdoll_active_stagger_steps, "6") // a shoved monster's backpedal: at most this many steps back (1..10); one whose balance the shove beat (the knockdown's roll under its chance) gives way after 3 or 4 of them
QVR_TUNABLE(vr_hit_react_strength, "1") // times the kicks' size (0..3)
QVR_TUNABLE(vr_hit_react_time, "1") // times how long a kick lasts (its peak at ~74 ms, gone by ~0.5 s; 0.25..4)

// Carrying and Throwing > Rocks and Bricks
QVR_TUNABLE(vr_debris_chance, "0.1") // the chance a spot at a wall's foot gets a piece (or a few), every 16 units along it, before the limits
QVR_TUNABLE(vr_debris_dark, "0.3") // times the chance where the floor is dark (its lightmap under 8; full chance from 40 up)
QVR_TUNABLE(vr_debris_corner, "2.5") // times the chance in a corner (a wall beside the spot along the wall)
QVR_TUNABLE(vr_debris_cluster, "3") // most pieces together at one spot (1: always alone)
QVR_TUNABLE(vr_debris_max, "160") // most pieces in a map
QVR_TUNABLE(vr_debris_area_max, "8") // most pieces in an area (vr_debris_area_size units square)
QVR_TUNABLE(vr_debris_spacing, "56") // units between spots (the pieces of one spot lie together)
QVR_TUNABLE(vr_debris_size, "0.15") // a piece's size varies this much either way (bricks 40% of it: they are made to a size)
QVR_TUNABLE(vr_debris_seed, "0") // mixed with the map's name: another layout (the same each load)

// Carrying and Throwing > Throwing and Physics
QVR_TUNABLE(vr_throw_window, "0.12")
QVR_TUNABLE(vr_throw_lever_arm, "0.1") // metres from the palm to the held object's centre
QVR_TUNABLE(vr_throw_dir_lookback, "0.04") // seconds before the peak the direction is averaged over
QVR_TUNABLE(vr_throw_slowmo_max_speed, "15") // m/s: the most the stroke's gain (vr_throw_slowmo_stroke_time) raises a slow-motion throw to (never under its real speed); 0: no cap
QVR_TUNABLE(vr_throw_pitch, "0") // degrees every throw's direction is tilted up (negative: down), its speed kept
QVR_TUNABLE(vr_throw_gravity, "9.81") // m/s^2 on thrown weapons, bounces included (0: sv_gravity)
QVR_TUNABLE(vr_throw_gain_max, "1.5")
QVR_TUNABLE(vr_throw_max_speed, "28") // m/s: the most any throw leaves the hand at (a light thing's)
QVR_TUNABLE(vr_throw_mass_light, "1.5") // kg: up to this heavy, the whole vr_throw_max_speed (the author's 1.5 since 2026-10-02: the axe, 2 kg, a little less)
QVR_TUNABLE(vr_throw_mass_exp, "0.9") // how fast the limit falls with mass beyond it (the author's 0.9, 2026-10-02)
QVR_TUNABLE(vr_throw_mass_knee, "0.7") // 0..1: below this share of the limit a throw is untouched
QVR_TUNABLE(vr_throw_2h_strength, "2") // two hands: as if the thing weighed 1 / this (1: no help)
QVR_TUNABLE(vr_throw_2h_heave, "250") // J: two hands throw a heavy thing at up to sqrt(2 x this / its mass) m/s when that is more than the mass limit (40 kg: 3.5 m/s, 80 kg: 2.5); 0: the mass limit alone (before 2026-10-22: 2.7, 1.4)
QVR_TUNABLE(vr_throw_flick_mass, "2.5") // kg: up to this heavy, a wrist flick's whole speed
QVR_TUNABLE(vr_throw_spin_mass_exp, "1")
QVR_TUNABLE(vr_throw_hitbox, "6") // half-size (units) of a thrown weapon's box against monsters
QVR_TUNABLE(vr_throw_hit_min_speed, "200") // units/s a thrown thing must go at to hurt what it touches (slower: the throw is over)
QVR_TUNABLE(vr_button_weapon_reach, "6") // cm round the weapon's line (its thickness and some slack) within which it touches a button
QVR_TUNABLE(vr_button_prop, "1") // 1: so does a held prop touching it (a health or ammo box, a crate, a rock, a gib): its shape as the hand holds it
QVR_TUNABLE(vr_button_prop_reach, "6") // cm round the held prop's shape within which it touches a button (a held body stops 4 cm short of a wall's)
QVR_TUNABLE(vr_button_throw_speed, "150") // units/s it must hit the button at, at least
QVR_TUNABLE(vr_throw_hit_top, "15") // m/s
QVR_TUNABLE(vr_throw_hit_ramp, "0.5") // share of the hit speed the damage eases in over
QVR_TUNABLE(vr_throw_hit_ramp_floor, "0.6") // share of the damage at the hit speed
QVR_TUNABLE(vr_throw_2h_nomelee, "0.3")
QVR_TUNABLE(vr_throw_2h_melee_immune, "0.35")
QVR_TUNABLE(vr_gib_letgo_spare, "0.2")
QVR_TUNABLE(vr_gib_burst_on_thrower, "0") // a thrown gib turned by its thrower's body or hands (no wall ahead) bursts as on a wall (0: kept, the same notes)
QVR_TUNABLE(vr_axestick_speed, "2.5") // m/s the blade's edge must go at into what it meets (relative to it)
QVR_TUNABLE(vr_axestick_angle, "45") // degrees at most the blade may go in out of its own plane (its side first, a flat throw: more)
QVR_TUNABLE(vr_axestick_incidence, "65") // degrees at most between the way the blade goes in and straight into the surface (a glancing blow: more)
QVR_TUNABLE(vr_axestick_leniency, "1") // 0..2: how much of the blade behind its edge cuts when it goes in first (vr_axestick.cpp): 0 the edge and its corners; 1 45% of its width; 2 80%; also met a little ahead, a little more glancing
QVR_TUNABLE(vr_axestick_depth, "5") // cm the edge goes in at twice the least speed (half as deep at it; at most 60% of the blade)
QVR_TUNABLE(vr_axestick_bleed, "5") // health a second a monster an axe is stuck in loses (0: none), the thrower's damage
QVR_TUNABLE(vr_axestick_tug, "0.3") // seconds a force grab tugs a stuck axe before it comes free
QVR_TUNABLE(vr_axestick_metal, "1") // 1: thrown axes stick in the explosive boxes too (the author, 2026-10-06: props in general); 0: they bounce off them (metal drums)
QVR_TUNABLE(vr_throw_assist, "1")
QVR_TUNABLE(vr_throw_assist_cone, "15")
QVR_TUNABLE(vr_throw_assist_strength, "0.35")
QVR_TUNABLE(vr_throw_restitution, "0.25")
QVR_TUNABLE(vr_throw_friction, "0.5")
QVR_TUNABLE(vr_throw_spin_max, "20") // rad/s
QVR_TUNABLE(vr_throw_spin_align, "8")
QVR_TUNABLE(vr_throw_point_align, "1") // a thrown sword or dagger settling point first (vr_box3d_step.cpp pointAlign): its spring's strength; 0 off
QVR_TUNABLE(vr_throw_point_time, "0.5") // s: how long after the throw it may
QVR_TUNABLE(vr_throw_point_angle, "180") // degrees: its point at most this far off its flight as it leaves the hand (180: any)
QVR_TUNABLE(vr_throw_point_spin, "3") // turns/s across the blade as it leaves the hand: the whole help up to half this, none from it
QVR_TUNABLE(vr_throw_point_damp, "1") // its damping of the tumble across the blade (1: critical, no overshoot)
// The dagger's own (his note 2026-11-16): a blade more lenient than the swords (weapons.txt throw_point above 1: the
// dagger) takes the five above times these (1: as now, the swords' times its throw_point)
QVR_TUNABLE(vr_throw_point_dagger_align, "0.35") // his tuning (tunables.cfg 2026-11-16): gentler than the swords'
QVR_TUNABLE(vr_throw_point_dagger_time, "1")
QVR_TUNABLE(vr_throw_point_dagger_angle, "1")
QVR_TUNABLE(vr_throw_point_dagger_spin, "1")
QVR_TUNABLE(vr_throw_point_dagger_damp, "1")
// A throw from the reverse grip (QVR_WPNFLAG_REVGRIP: an overhead throw, the point out of the little finger's side; revthrow,
// his words 2026-11-26: "even the smallest amount of wrist snap during the throw causes the spear to spin ... much more
// lenient"): its leniency L (0: as an upright throw). The release's tumble across the blade cut by L (at most all of it), the
// settling spring (1 + 2L) times as stiff, steadying tumbles up to (1 + 3L) times Point-First Settling: Tumble, full help
// from Point-First Settling's slowest speed. Upright throws: unchanged.
QVR_TUNABLE(vr_throw_point_rev_pole, "0.8") // a pole weapon's (the spear, the Crystal Lance): strong, it flies point first almost at once
QVR_TUNABLE(vr_throw_point_rev_blade, "0.3") // a sword's or dagger's: a little
QVR_TUNABLE(vr_shot_push_pellet, "6") // N s, each shotgun and double shotgun pellet's push (monsters' too)
QVR_TUNABLE(vr_shot_push_nail, "12") // N s, a nail's (the nailgun's, scrags', knights', enforcers' lasers)
QVR_TUNABLE(vr_shot_push_supernail, "24") // N s, a super nailgun nail's
QVR_TUNABLE(vr_shot_push_lightning, "6") // N s, each bolt of the lightning gun's beam (10 a second; a shambler's by its damage)
QVR_TUNABLE(vr_shot_push_solid, "3.5") // times a shot's push above on a solid prop (a crate, a barrel, an explosive box): under it the floor's friction holds them still
QVR_TUNABLE(vr_shot_push_solid_speed, "4") // m/s, the most shots make the point they hit on a solid prop go: a blast's pellets add up, never launch it
QVR_TUNABLE(vr_shot_push_speed, "10") // m/s, the most a shot makes what it hits go (light things: a gib, a small gun)
QVR_TUNABLE(vr_throw_self_grace, "0.35") // s after you throw or let go of a thing before it can hurt you (thrown up, falling back on you; 0: at once)
QVR_TUNABLE(vr_throw_grab_press, "0.7")
QVR_TUNABLE(vr_throw_2h_window, "0.2")

// Carrying and Throwing > Wall Torches
QVR_TUNABLE(vr_walltorch_reach, "15") // cm from a torch's stick (its axis, butt to flame) to the hand's point or its fist's middle within which a hand's grip takes it off its wall though the fist isn't on it (0: only the fist on it)
QVR_TUNABLE(vr_walltorch_hits, "5") // blows a torch lands before its fire starts dying, even held (0: blows never use it up)
QVR_TUNABLE(vr_walltorch_damage, "12") // a torch's blow: its base damage, times the blow's strength (a gun's is 12, the axe's 20)
QVR_TUNABLE(vr_walltorch_flame, "1") // a taken torch's flame's size (1: the wall torch's)

// Weapons > Aiming
QVR_TUNABLE(vr_2h_sticky, "1") // 2H grip stickiness: times the let-go distance and angle, always (vr_2h_sticky_fast*: more while swinging)
QVR_TUNABLE(vr_weight_spring_stiffness, "1") // Spring: times the arm's and wrist's stiffness (2: 41% quicker)
QVR_TUNABLE(vr_weight_spring_damping, "1") // Spring: the damping ratio (1 critical: settles without swinging back; less: overshoots)
QVR_TUNABLE(vr_weight_spring_strength, "1") // Spring: times the arm's force and the wrist's torque (0: unlimited)
QVR_TUNABLE(vr_weight_spring_sag, "1") // Spring: times the droop of heavy things under gravity (more at arm's length)
QVR_TUNABLE(vr_weight_spring_inertia, "1") // Spring: times the swing a moving hand gives what it holds (its centre of mass trailing)
QVR_TUNABLE(vr_weight_spring_2h, "4") // Spring: times the stiffness and strength with a two-handed grip
QVR_TUNABLE(vr_weight_spring_roll, "2.5") // Spring: times the inertia about the forward axis (a roll of the wrist: 2, 41% slower)
QVR_TUNABLE(vr_weight_spring_snap, "60") // Spring: cm (or 3 times as many degrees; past 165 always) off the hand beyond which it is put back in it at once
QVR_TUNABLE(vr_weight_stamina_from, "0.5") // the stamina left (0..1) below which it starts
QVR_TUNABLE(vr_weight_stamina_max, "2.5") // times the weight with none left
QVR_TUNABLE(vr_weight_stamina_curve, "2") // the curve's exponent from the threshold to none (1 straight; 2 gentle at first)
QVR_TUNABLE(vr_weight_stamina_add, "15") // kg added to what a hand holds with none left (on the same curve; with the times above)
QVR_TUNABLE(vr_weight_stamina_empty, "15") // kg an empty hand weighs with none left (on the same curve): it follows its controller as if it held that (0: an empty hand never lags; not a hand on a hold or steadying a weapon)

// Weapons > Fingers and Collisions
QVR_TUNABLE(vr_hand_fit_palm, "5") // with it: cm the drawn hand may move off the controller to sit flush on what it holds (0: stays on the controller)
QVR_TUNABLE(vr_hand_fit_palm_weapon, "3") // the same on a weapon (its own grip, a foregrip, a blade): cm (the weapon is placed in the hand by its settings)
QVR_TUNABLE(vr_hand_fit_palm_turn, "20") // and degrees it may turn to face the surface it holds (0: not at all)
QVR_TUNABLE(vr_hand_fit_overlap, "0.3") // round 21, second pass: cm the fingers and palm may sink into what they hold (snug, no gap); third pass: things only (a weapon, its hotspots: their own overlap sliders)
QVR_TUNABLE(vr_hand_fit_overlap_hands, "0.6") // and cm a hand cupping the other (a two-handed pistol grip) may sink into it
QVR_TUNABLE(vr_hand_walls, "1") // round 21, second pass: the jointed hand's fingers bend (curl) where they would go into walls and floors
QVR_TUNABLE(vr_model_collide_hands, "1") // and so do empty hands (fists)
QVR_TUNABLE(vr_model_collide_max, "20") // cm a weapon or hand is held out of a model; deeper, less and less, and none at twice as deep (it lets go and passes through)
QVR_TUNABLE(vr_hand_fit_blend, "0.12") // seconds the fingers, thumb and palm take to move to a new grasp (0: at once)
QVR_TUNABLE(vr_hand_fit_resolve, "0.3") // cm (and that many times 2 degrees) what the hand holds may move in it before the grasp is solved again (0: every frame)

// Weapons > Hip Holsters
QVR_TUNABLE(vr_hip_holster_pitch, "0")
QVR_TUNABLE(vr_hip_holster_yaw, "40")
QVR_TUNABLE(vr_hip_holster_roll, "0")
QVR_TUNABLE(vr_grenade_pouch_pitch, "0") // degrees: its top away from the back (the holsters' axes)
QVR_TUNABLE(vr_grenade_pouch_yaw, "0")
QVR_TUNABLE(vr_grenade_pouch_roll, "0")

// Weapons > Holster Zones
QVR_TUNABLE(vr_holster_zone_scale, "0.95") // every zone's size, times
QVR_TUNABLE(vr_holster_zone_hysteresis, "0.15") // the zone a hand is at keeps it this much (a share of its size) further out, and wins until another is this much deeper

// Weapons > Hotspots
QVR_TUNABLE(vr_virtual_stock_thresh, "10")
QVR_TUNABLE(vr_shoulder_offset_x, "-1")
QVR_TUNABLE(vr_shoulder_offset_y, "1.75")
QVR_TUNABLE(vr_shoulder_offset_z, "16.0")
QVR_TUNABLE(vr_upper_holster_pitch, "40")
QVR_TUNABLE(vr_upper_holster_yaw, "20")
QVR_TUNABLE(vr_upper_holster_roll, "-60")
QVR_TUNABLE(vr_shoulder_holster_pitch, "0")
QVR_TUNABLE(vr_shoulder_holster_yaw, "0")
QVR_TUNABLE(vr_shoulder_holster_roll, "0")

// Weapons > Immersion
QVR_TUNABLE(vr_shells_life, "20") // seconds they lie on the floor before fading out
QVR_TUNABLE(vr_shells_sound, "1") // volume of their tink as they land (0 off)
QVR_TUNABLE(vr_shells_face_clear, "0.3") // metres to the side of (or ahead of) the head, level, by its highest point that let a casing thrown off past the face rise higher than 15 cm under the eyes (100: never, the old)
QVR_TUNABLE(vr_shells_ssg_speed, "2.4") // the super shotgun's spent shells out of its broken-open chambers: metres a second (on the gun's own velocity)
QVR_TUNABLE(vr_shells_ssg_back, "1") // their way out, in the gun's frame (turned with the barrels as drawn): back along the barrels
QVR_TUNABLE(vr_shells_ssg_up, "0.5") // up
QVR_TUNABLE(vr_shells_ssg_out, "0.3") // outward, away from the body's middle (the left hand's mirrored); each chamber's also a little to its own side
QVR_TUNABLE(vr_shells_ssg_spread, "0.15") // random spread, a share of their speed
QVR_TUNABLE(vr_shells_ssg_spin, "12") // their tumble, radians a second (and a little random)
QVR_TUNABLE(vr_shells_rv_speed, "1.3") // the revolver's spent shells out of its swung-out cylinder's chambers: metres a second (on the gun's own velocity; a VR push adds the hand's)
QVR_TUNABLE(vr_shells_rv_back, "1") // their way out, in the gun's frame: back along the cylinder's axis (the ejector's)
QVR_TUNABLE(vr_shells_rv_up, "0") // the gun's up (the swung-out cylinder hangs down and out: up is towards the frame)
QVR_TUNABLE(vr_shells_rv_out, "0.4") // out, away from the frame: the side the swung-out cylinder hangs out on (his words 2026-11-11: "away from the cylinder")
QVR_TUNABLE(vr_shells_rv_stroke, "0.06") // metres the shells go straight out of the back of their chambers (the ejector's stroke) before the face's rule turns them past it (vr_shells_face_deflect); 0: turned at once, the old
QVR_TUNABLE(vr_shells_rv_spread, "0.12") // random spread, a share of their speed
QVR_TUNABLE(vr_shells_rv_spin, "8") // their tumble, radians a second (and a little random)
QVR_TUNABLE(vr_holster_haptic_time, "0.25") // seconds of the buzz as a hand reaches a holster (vr_holster_haptics 2: once)
QVR_TUNABLE(vr_weapon_throw_velocity_mult, "1.0")
QVR_TUNABLE(vr_weapon_draw_blend, "0.3") // seconds a gun drawn from a holster takes to ease from its holstered pose into the hand (0 at once; visual only)
QVR_TUNABLE(vr_weapon_holster_blend, "0.3") // seconds a gun put in a holster takes to ease from the hand into its holstered pose (0 at once)
QVR_TUNABLE(vr_weapon_pass_blend, "0.1") // seconds a gun passed to the other, empty hand takes to ease from the old hand's hold into the new hand's, following that hand (0 at once; visual only)

// Weapons > Incandescent Blades
QVR_TUNABLE(vr_hotblade_heat_time, "2") // s the blade must stay in a flame to become incandescent (out of it, the build-up falls off as fast)
QVR_TUNABLE(vr_hotblade_damage, "10") // base damage added to every blow of an incandescent weapon (times the blow's strength, as its own base)
QVR_TUNABLE(vr_hotblade_light_radius, "72") // its reach in units at full glow
QVR_TUNABLE(vr_hotblade_ember_rate, "12") // puffs of embers a second at full glow (fewer as it fades: times the glow squared)
QVR_TUNABLE(vr_hotblade_trail_linger, "0.5") // s they linger in the air
QVR_TUNABLE(vr_hotblade_trail_speed, "1.5") // m/s the blade's tip must move for a trail (slower: none)
QVR_TUNABLE(vr_hotblade_hue, "18") // the glow's hue in degrees (0 red, 18 orange-red, 30 orange, 55 yellow)
QVR_TUNABLE(vr_hotblade_sound, "1") // volume of the sizzle in a flame, the ring as it turns incandescent and the quench's hiss (0: off)

// Weapons > Lightning Gun in Water
QVR_TUNABLE(vr_lg_water_self_damage, "40") // the shock's damage to you
QVR_TUNABLE(vr_lg_water_damage, "60") // its damage to what else is in the water, at its middle (the muzzle)
QVR_TUNABLE(vr_lg_water_radius, "300") // how far through the water it (and the electrified water) reaches, units
QVR_TUNABLE(vr_lg_water_falloff, "1") // how it fades out to the radius: the power of the share of the radius left (1 evenly, 2 sooner, 0 not at all)
QVR_TUNABLE(vr_lg_water_tick_damage, "10") // each bolt into water from the open: damage at the point it goes in (fading out the same way)
QVR_TUNABLE(vr_lightning_burn_size, "20") // the lasting burn where lightning strikes a surface: units across (0 none)
QVR_TUNABLE(vr_lightning_burn_gap, "0.25") // at most one burn this often, seconds (a held beam: a bolt every 0.1 s)
QVR_TUNABLE(vr_lightning_burn_stack, "3") // burns on one spot among the last 24; more only as the beam moves on
QVR_TUNABLE(vr_lg_water_arcs, "1") // electrified water's arcs: their width (0 none, the light stays)
QVR_TUNABLE(vr_shock_self_flat_arcs, "3") // struck by lightning, on a flat screen: how many more arcs on your hands and forearms, x (a flat view shows one hand and little arm; a headset's number is left alone)
QVR_TUNABLE(vr_shock_self_flat_hand, "0.14") // on a flat screen: how far the arcs on a hand reach on from its drawn wrist, metres (the free hand is drawn away from where it is tracked)
QVR_TUNABLE(vr_lg_water_flash, "1") // the shock's blue flash over the view and arcs in front of the eyes (0 none .. 1)

// Weapons > Reloading
QVR_TUNABLE(vr_ammo_pouch_counter_x, "2.25")
QVR_TUNABLE(vr_ammo_pouch_counter_y, "0")
QVR_TUNABLE(vr_ammo_pouch_counter_z, "2")
QVR_TUNABLE(vr_ammo_pouch_counter_pitch, "0")
QVR_TUNABLE(vr_ammo_pouch_counter_yaw, "0")
QVR_TUNABLE(vr_ammo_pouch_counter_roll, "0")
QVR_TUNABLE(vr_ammo_pouch_counter_scale, "0.6")
QVR_TUNABLE(vr_ammo_pouch_wobble, "1")
QVR_TUNABLE(vr_ammo_pouch_wobble_freq, "2") // springiness: how fast they sway, Hz (0.2..8)
QVR_TUNABLE(vr_ammo_pouch_wobble_settle, "0.5") // how long a swing takes to die down to 5%, s (0.1..10) (his 0.5, 1.3 before vr_cfg_version 202)
QVR_TUNABLE(vr_ammo_pouch_wobble_intensity, "0.8") // how hard a move swings them (0..5; Wobble caps how far) (his 0.8, 1 before vr_cfg_version 202)
QVR_TUNABLE(vr_reload_haptics, "1") // times the reload's vibrations (taking, putting back, loading, the empty pouch); 0 none
QVR_TUNABLE(vr_reload_volume, "1") // times the reload's sounds; 0 none
QVR_TUNABLE(vr_reload_loose_max, "24") // rounds lying about at most (dropped, thrown): the oldest not in a hand goes for a new one
QVR_TUNABLE(vr_reload_grab_slack, "3") // cm from a round lying about within which a gripping fist takes it (they are small and lie flat)
QVR_TUNABLE(vr_reload_loose_time, "90") // seconds a round lies about before it fades away (0: never)
QVR_TUNABLE(vr_reload_contact_angle, "35")
QVR_TUNABLE(vr_reload_pouch_contact, "4")
QVR_TUNABLE(vr_reload_pouch_angle, "35")
QVR_TUNABLE(vr_reload_pouch_clearance, "4")
QVR_TUNABLE(vr_reload_pouch_mag_contact, "7")
QVR_TUNABLE(vr_reload_pouch_mag_angle, "50")
QVR_TUNABLE(vr_reload_insert_turn_time, "0.03") // seconds (time constant) a shell sliding into a gun turns to lie as the receiver takes it (vr_collectfx.cpp); 0 keeps the turn it was let go of with

// Weapons > Reloading - Cell Cords
QVR_TUNABLE(vr_cellcord_laser_x, "0") // the cord's place on the laser cannon off its bottom, the model's units: forward
QVR_TUNABLE(vr_cellcord_laser_y, "0") // left
QVR_TUNABLE(vr_cellcord_laser_z, "0") // up
QVR_TUNABLE(vr_cellcord_hammer_x, "0") // the same on Mjolnir (off the end of its handle)
QVR_TUNABLE(vr_cellcord_hammer_y, "0")
QVR_TUNABLE(vr_cellcord_hammer_z, "0")
QVR_TUNABLE(vr_cellcord_superaxe_x, "0") // the same on the Super Axe (off the end of its handle)
QVR_TUNABLE(vr_cellcord_superaxe_y, "0")
QVR_TUNABLE(vr_cellcord_superaxe_z, "0")
QVR_TUNABLE(vr_cellcord_lance_x, "0") // the same on Dwell's Crystal Lance (off the butt of its pole)
QVR_TUNABLE(vr_cellcord_lance_y, "0")
QVR_TUNABLE(vr_cellcord_lance_z, "0")

// Weapons > Reloading - Heavy Revolver
QVR_TUNABLE(vr_revolver_close_flick_time, "0.25") // the same for the flick shut
QVR_TUNABLE(vr_revolver_flick_sustain, "0.3") // a flick goes on while the roll stays above this share of its speed (both flicks)
QVR_TUNABLE(vr_revolver_close_push_speed, "0.8") // m/s that push must reach (the hands' relative speed, along the cylinder's way home)
QVR_TUNABLE(vr_revolver_flick_hand_weight, "150") // the flicks' force: degrees a second of roll each m/s of the hand's own motion the same way adds (0: the roll alone)
QVR_TUNABLE(vr_revolver_flick_hand_cap, "1") // and that help at most, times the roll itself (so the hand alone, with no roll, is no force)
QVR_TUNABLE(vr_revolver_flick_wrist_lever, "0.1") // the swing guard (vr_revolver_open_flick_arm_share): metres from the wrist's axis to the controller (its roll in metres; the turn's part of the hand's speed)
QVR_TUNABLE(vr_revolver_flick_motion_time, "0.2") // and the moment it weighs the wrist's and the arm's motion over (s: older motion fades)
QVR_TUNABLE(vr_revolver_eject_travel, "0.05") // out, the hand's motion the way the chambers open, accumulated, must come to this (m), having reached vr_revolver_eject_speed
QVR_TUNABLE(vr_revolver_eject_window, "0.2") // seconds that motion fades over (what it accumulates over)
QVR_TUNABLE(vr_revolver_eject_cone, "60") // a frame further off that way than this adds nothing, resets nothing (degrees)
QVR_TUNABLE(vr_revolver_eject_turn, "600") // and one with the hand turning faster than this (degrees a second: a flick of the wrist adds nothing; 0: any)
QVR_TUNABLE(vr_revolver_spin_mult, "1") // how fast a swipe spins it, times
QVR_TUNABLE(vr_revolver_spin_friction, "760") // degrees a second, each second, a spin slows by (it stops on a chamber)
QVR_TUNABLE(vr_revolver_lineup_turn_time, "0.25") // flat-screen play: seconds the closed cylinder takes to turn half a turn as it lines its live rounds up behind the hammer (a shorter turn takes its share; 0: at once)
QVR_TUNABLE(vr_revolver_spin_max, "900") // degrees a second at most
QVR_TUNABLE(vr_revolver_hand_reach, "0.25") // units from the swung-out cylinder's middle (beyond its radius) the other hand spins it or pushes it home within

// Weapons > Revolver Spin (revspin: the heavy revolver spun round the trigger finger by a wrist flick, vr_revspin.cpp)
QVR_TUNABLE(vr_revolver_twirl, "1") // 1: a sharp wrist flick up or down about the heavy revolver's pitch spins it round the trigger finger; 0: never
QVR_TUNABLE(vr_revolver_twirl_flick_speed, "1275") // degrees a second the wrist must turn about the gun's pitch axis to flick it
QVR_TUNABLE(vr_revolver_twirl_flick_cone, "45") // degrees: a turn refused further than this off the gun's pitch axis is named a roll or a wave, nearer a lateral flick (the limit is vr_revolver_twirl_flick_lateral(_up), gemrev2 2.2)
QVR_TUNABLE(vr_revolver_twirl_still_speed, "0.55") // m/s: the hand moving faster than this (the wrist's own turn at the controller taken out) never flicks it
QVR_TUNABLE(vr_revolver_twirl_wrist_lever, "0.125") // metres from the wrist's axis to the controller: its turn's share of the controller's speed
QVR_TUNABLE(vr_revolver_twirl_recoil_lockout, "0.4") // real seconds after a shot before a flick counts (the kick is not a flick)
QVR_TUNABLE(vr_revolver_twirl_return_time, "0.35") // real seconds after a flick in which one the other way is the wrist coming back (not a brake)
QVR_TUNABLE(vr_revolver_twirl_flick_add, "1080") // degrees a second each flick adds (the first starts it at this), or takes off the other way
QVR_TUNABLE(vr_revolver_twirl_max_speed, "1860") // degrees a second at most
QVR_TUNABLE(vr_revolver_twirl_friction, "720") // degrees a second, each second, a spin slows by
QVR_TUNABLE(vr_revolver_twirl_settle_speed, "660") // degrees a second under which its last turn eases it home, pointing forward
QVR_TUNABLE(vr_revolver_twirl_settle_min, "120") // degrees: that last turn at least this long (else one more turn)
QVR_TUNABLE(vr_revolver_twirl_catch_time, "0.12") // seconds the trigger's catch takes to bring it home, at most
QVR_TUNABLE(vr_revolver_twirl_pivot_x, "0.5") // the pivot (the trigger guard) in the gun's frame: units forward of the model's origin (the drawn index fingertip: 1.55 -0.59 -1.15, vr_revolver_twirl_test)
QVR_TUNABLE(vr_revolver_twirl_pivot_y, "0") // units left
QVR_TUNABLE(vr_revolver_twirl_pivot_z, "-1.1") // units up
QVR_TUNABLE(vr_revolver_twirl_tick_haptic, "0.2") // the tick in the hand each turn (0..1)
QVR_TUNABLE(vr_revolver_twirl_catch_haptic, "0.7") // the buzz of the catch (0..1)
QVR_TUNABLE(vr_revolver_twirl_volume, "0.6") // the whoosh a turn and the catch's click (0: silent)
QVR_TUNABLE(vr_revolver_twirl_hand_open, "1") // revfingers: how far the fingers (all but the index, the pivot) ease open off the grip while it spins (0: they stay curled; 1: to the relaxed curl)
QVR_TUNABLE(vr_revolver_twirl_hand_relaxed, "1.5") // the open fingers' curl, each joint (0 flat .. 4 a fist)
QVR_TUNABLE(vr_revolver_twirl_hand_blend, "0.12") // seconds the fingers take to open as it starts spinning, and to close back on the grip as it comes home (ending as it arrives)
// revspin2 (his notes vrtesthall 2026-12-05 16-35 .. 16-49)
QVR_TUNABLE(vr_revolver_twirl_index_bend, "1.1") // the index's curl while it spins, each joint (bent a little: inside the trigger guard, the pivot), eased in and out as the hand opens
QVR_TUNABLE(vr_revolver_twirl_finger_ik, "1") // 1: the other fingers and the thumb move out of the spinning gun's way (the closest curl to the open pose that clears it); 0: the open pose alone
QVR_TUNABLE(vr_revolver_twirl_finger_ik_strength, "0.6") // how much of that move is drawn (0: the open pose .. 1: all of it)
QVR_TUNABLE(vr_revolver_twirl_stop_speed, "720") // degrees a second under which a slowing spin ends early: straight home, upright (0: never; then the settle speed's slow last turn)
QVR_TUNABLE(vr_revolver_twirl_return_speed, "1080") // degrees a second, on average, of that early return home
QVR_TUNABLE(vr_revolver_twirl_flick_lateral, "25") // degrees: the wrist's turn must be within this of the gun's pitch axis sideways (its yaw and roll together): a lateral flick, the cylinder's close, never spins it
QVR_TUNABLE(vr_revolver_twirl_close_lockout, "0.5") // real seconds after the cylinder shuts before a flick counts (the close flick's own wrist coming back)
QVR_TUNABLE(vr_revolver_twirl_flick_speed_up, "800") // revflick: degrees a second an up flick (barrel up) must turn at: the wrist bends up about half as far as down, so up flicks are slower
QVR_TUNABLE(vr_revolver_twirl_flick_lateral_up, "45") // revflick: an up flick's sideways part at most (degrees): the wrist's up flick rolls the forearm too (his recorded flicks: 15-40)
QVR_TUNABLE(vr_revolver_twirl_pistols, "1") // 1: the nail pistol and the flare gun spin as well (their own pivots); 0: the heavy revolver only
QVR_TUNABLE(vr_revolver_twirl_npistol_pivot_x, "0.5") // the nail pistol's pivot in its frame (its trigger guard): units forward of the model's origin
QVR_TUNABLE(vr_revolver_twirl_npistol_pivot_y, "0") // units left
QVR_TUNABLE(vr_revolver_twirl_npistol_pivot_z, "-1.2") // units up
QVR_TUNABLE(vr_revolver_twirl_flaregun_pivot_x, "0.4") // the flare gun's pivot in its frame (its trigger guard): units forward of the model's origin
QVR_TUNABLE(vr_revolver_twirl_flaregun_pivot_y, "0") // units left
QVR_TUNABLE(vr_revolver_twirl_flaregun_pivot_z, "-1.3") // units up

// Weapons > Reloading - Launchers
QVR_TUNABLE(vr_reload_front_hold_yaw, "0")
QVR_TUNABLE(vr_reload_front_hold_roll, "0")
QVR_TUNABLE(vr_grenade_scale, "0.78")
QVR_TUNABLE(vr_rocket_scale, "0.65")

// Weapons > Reloading - Nailgun
QVR_TUNABLE(vr_reload_pull_speed, "2") // m/s a hand holding a gun's magazine (a two-handed grip) must pull it out of its well at (along it) to take it out; or,
QVR_TUNABLE(vr_reload_pull_snap, "225") // its wrist turning against the gun's hand at this many degrees/s or more; or the hands this much further apart:
QVR_TUNABLE(vr_reload_pull_apart, "10") // units further apart than as it took hold (any one of the three; a gentle pull only holds it)

// Weapons > Reloading - Shotgun
QVR_TUNABLE(vr_ad_widowmaker_shot_volume, "3")

// Weapons > Reloading - Super Shotgun
QVR_TUNABLE(vr_reload_ssg_flick_rest, "180") // degrees a second under which the wrist holding it counts as still: a flick swings the barrel towards its up then (at most 3/4 of the flick's speed; the classic flick reload: 86). The gun hand still moving after a load no longer delays the flick shut (the author's note of 2026-10-08)
QVR_TUNABLE(vr_reload_ssg_lift_speed, "250") // degrees a second it must be moving at
QVR_TUNABLE(vr_reload_ssg_hit_reach, "6") // units from the front 40% of its barrels a hit lands within (a fist, the nearest point of a held prop's box, the other gun's line)
QVR_TUNABLE(vr_reload_ssg_hit_open_speed, "3") // m/s a hit from above must come at to break it open (the hands' relative speed)
QVR_TUNABLE(vr_reload_ssg_hit_open_angle, "40") // degrees off straight down (the gun's own down, as held) it may come from
QVR_TUNABLE(vr_reload_ssg_hit_close_speed, "2.5") // m/s a hit from below must come at to snap it shut
QVR_TUNABLE(vr_reload_ssg_hit_close_angle, "35") // degrees off straight up (the gun's own up) it may come from
QVR_TUNABLE(vr_reload_pouch_sshot_contact, "10")
QVR_TUNABLE(vr_reload_pouch_sshot_angle, "180")

// Weapons > Reloading - Thunderbolt
QVR_TUNABLE(vr_reload_battery_smoke_alpha, "0.45") // each wisp's opacity as it leaves the cell (0..1)

// Weapons > Reloading - Widowmaker
QVR_TUNABLE(vr_ad_widowmaker_tube, "16") // the shells its tube holds
QVR_TUNABLE(vr_ad_widowmaker_handful, "2") // the shells the pouch gives a hand for it (all go in at once, as many as fit; his 2)
QVR_TUNABLE(vr_ad_widowmaker_spin, "1")
QVR_TUNABLE(vr_ad_widowmaker_spinup, "0.75") // (also the wait before the first shot: the barrels must reach firing speed; QC AD_WidowmakerSpinFrame)
QVR_TUNABLE(vr_ad_widowmaker_spindown, "0.9")

// Weapons > Super Nailgun (his note 2026-11-23: it fires at once, so its barrels come up to speed at once; the coast down
// is the Widowmaker's Spin Down)
QVR_TUNABLE(vr_sng_spinup, "0.12") // s its barrels take to reach full speed with the trigger held (vr_adweapons.cpp advance)
QVR_TUNABLE(vr_sng_motor, "0.7") // its motor whirr's volume, a share of the Widowmaker's Motor Volume (vr_ad_widowmaker_motor)

// Weapons > Reloading - Plasma Gun
QVR_TUNABLE(vr_ad_plasmagun_cell, "16") // the cells its cell holds (the thunderbolt's holds 36; his 16, 2026-10-31; QC VR_ClipSizeOf)

// Weapons > Weapon Effects
QVR_TUNABLE(vr_autopump_travel, "2.5") // how far back the fore-end goes, in the gun model's units (0-3.2; about 3.8 cm each, drawn)
QVR_TUNABLE(vr_muzzle_flash_enemy_size, "1") // their flashes' size (times a third of their gun's length)
QVR_TUNABLE(vr_tracer_speed, "150") // m/s they fly (times a weapon's Tracer Speed)
QVR_TUNABLE(vr_tracer_length, "1.5") // m long
QVR_TUNABLE(vr_tracer_width, "1.2") // cm thick
QVR_TUNABLE(vr_tracer_chance, "0.3") // the chance a pellet (or a round) shows one, 0..1 (times a weapon's)
QVR_TUNABLE(vr_tracer_r, "1") // their colour (a weapon may have its own), 0..1
QVR_TUNABLE(vr_tracer_g, "0.8")
QVR_TUNABLE(vr_tracer_b, "0.45")
QVR_TUNABLE(vr_tracer_brightness, "1") // times the colour (they add light onto the scene)
QVR_TUNABLE(vr_gunfx_intensity, "1") // how many of them, all (0.25-3; fewer at high fire rates anyway)
QVR_TUNABLE(vr_gunfx_turbulence, "1") // how much the gunfire smoke swirls as it spreads (0 none: straight drift; 0-3)
QVR_TUNABLE(vr_gunfx_shell_trail, "1.6") // every spent casing's smoke trail, times (0 none; 1 the old faint one)
QVR_TUNABLE(vr_gunfx_heat_light_radius, "48") // a glowing barrel's light's reach in units at full heat (vr_hotblade.cpp)
QVR_TUNABLE(vr_gunfx_wisp_pixels, "1.5") // the thinnest they are drawn, in pixels (fainter instead: no shimmer far off; 0.5-8)
QVR_TUNABLE(vr_gunfx_wisp_near, "5") // cm from the eye within which the smoke wisps fade out (from a third of it; 0.5-30; 18 until 2026-11-08: a gun at your mouth hid its smoke)
QVR_TUNABLE(vr_smoke_blow_threshold, "0.015") // blowing on smoke: the microphone's level (RMS, 0..1) that counts as a blow
QVR_TUNABLE(vr_smoke_blow_hold, "0.06") // ... seconds above it before it does
QVR_TUNABLE(vr_smoke_blow_reach, "0.375") // ... metres from your mouth the smoke feels it (fading from half of this)
QVR_TUNABLE(vr_smoke_blow_push, "20") // ... metres a second squared it pushes the smoke the way you face, at twice the threshold (half at the threshold)
QVR_TUNABLE(vr_smoke_blow_fade, "2") // ... extra seconds the smoke ages each second, likewise

// Weapons > Weapon Offsets - Flashlight
QVR_TUNABLE(vr_flashlight_mount_preview, "0") // Weapon Offsets > Flashlight: the torch's place on the page's weapon drawn while the page is shown

// Weapons > Weapon Offsets - Hand and Grip
QVR_TUNABLE(vr_show_controller_x, "0")
QVR_TUNABLE(vr_show_controller_y, "0")
QVR_TUNABLE(vr_show_controller_z, "0")
QVR_TUNABLE(vr_show_controller_pitch, "0")
QVR_TUNABLE(vr_show_controller_yaw, "0")
QVR_TUNABLE(vr_show_controller_roll, "0")
QVR_TUNABLE(vr_show_controller_off_y, "0")
QVR_TUNABLE(vr_show_controller_off_z, "0")
QVR_TUNABLE(vr_show_controller_off_pitch, "0")
QVR_TUNABLE(vr_show_controller_off_yaw, "0")

// Weapons > Weapon Offsets - Muzzle and Sights
QVR_TUNABLE(vr_sight_align_captures, "4")

// Weapons > Weapon Weights
QVR_TUNABLE(vr_weight_drop_2h, "1.5") // times the speed with the other hand on it too
QVR_TUNABLE(vr_weight_drop_window, "0.06") // seconds the turn is measured over
QVR_TUNABLE(vr_heavy, "1") // 0: none of it (every weapon as light)
QVR_TUNABLE(vr_heavy_struggle, "1") // one-handed struggle: 0 off, 1 full (times the Heft)
QVR_TUNABLE(vr_heavy_struggle_stiffness, "0.25") // the wrist's stiffness on it at Heft 1 in one hand, times (lower: lags further, slower back)
QVR_TUNABLE(vr_heavy_struggle_damping, "0.5") // its damping at Heft 1 in one hand, times (lower: springier, overshoots)
QVR_TUNABLE(vr_heavy_droop, "1") // 1: heavy weapons droop held in one hand
QVR_TUNABLE(vr_heavy_droop_deg, "9") // degrees the barrel (head) sags at Heft 1 in one hand (times the weapon's Droop x)
QVR_TUNABLE(vr_heavy_recoil, "1") // 1: heavy weapons fired in one hand kick up (the aim with them)
QVR_TUNABLE(vr_heavy_recoil_kick, "100") // deg/s the muzzle is flung up a shot at Heft 1 in one hand (times the weapon's Heavy Recoil x)
QVR_TUNABLE(vr_heavy_recoil_recovery, "0.5") // the wrist's stiffness on it just after a shot at Heft 1 in one hand, times (slower back)
QVR_TUNABLE(vr_heavy_recoil_time, "0.4") // s the slower recovery fades over
QVR_TUNABLE(vr_heavy_melee_2h, "0.45") // two-handed: the speeds a blow needs at Heft 1, times (a deliberate arc is required instead)
QVR_TUNABLE(vr_heavy_swing_arc, "0.3") // m: the far end's smooth arc a slow two-handed blow needs (steady way, no reversal)
QVR_TUNABLE(vr_heavy_swing_time, "0.12") // s: and how long it must have been under way
QVR_TUNABLE(vr_heavy_swing_strength, "1.3") // the strength of a deliberate two-handed arc at Heft 1 (a blow of strength 1 is a normal one; more with a longer arc)

// Weapons > Weight and Damage
QVR_TUNABLE(vr_weight_damage_exp, "0.375") // the curve's exponent (0: mass changes no damage; 1: in proportion)
QVR_TUNABLE(vr_weight_damage_heavy, "8") // kg: heavier things deal more damage
QVR_TUNABLE(vr_weight_damage_light, "1.5") // kg: lighter things deal less damage
QVR_TUNABLE(vr_weight_damage_min, "0.5") // the least multiplier
QVR_TUNABLE(vr_weight_damage_max, "2.5") // the most multiplier
QVR_TUNABLE(vr_weight_lenient, "0.515") // the exponent (0: off)
QVR_TUNABLE(vr_weight_lenient_from, "5") // kg: lighter things (the fists, the axe, swords, the shotguns, the nailgun) keep the thresholds
QVR_TUNABLE(vr_weight_lenient_min, "0.25") // the least factor

// Combat > Arcane Dimensions' Guns
QVR_TUNABLE(vr_adgun_tank_x, "-9") // ... the tank's middle carried by the chest (body anchor units: forward, as the holsters' offsets)
QVR_TUNABLE(vr_adgun_tank_z, "8") // ... up (times vr_height_calibration)
QVR_TUNABLE(vr_adgun_tank_mass, "3") // ... the tank's mass, kg (a gun dragging it, it dragging the gun)
QVR_TUNABLE(vr_adgun_tank_health, "15") // ... the tank's health (a grunt's): shot, blasted or struck enough it bursts (QC VR_FuelTank_Burst), its gun spent for good; 0: it never bursts (his 15, 30 before vr_cfg_version 202)
QVR_TUNABLE(vr_adgun_tank_burst_radius, "160") // ... its burst's reach at a full tank, units (40% of it near empty; an empty tank only breaks with a puff of smoke)
QVR_TUNABLE(vr_adgun_tank_burst_damage, "30") // ... its burst's blast at its middle at a full tank (as the fuel left; the poison sprayer's half; weaker at the edge)
QVR_TUNABLE(vr_adgun_tank_burst_burn, "6") // ... the flamethrower's: seconds what it reaches burns at a full tank (40% near empty)
QVR_TUNABLE(vr_adgun_tank_burst_poison, "8") // ... the poison sprayer's: the poison it leaves, damage a second at a full tank (40% near empty; weaker at the edge)
QVR_TUNABLE(vr_adgun_tank_burst_poisontime, "6") // ... and for how many seconds at a full tank (40% near empty)
QVR_TUNABLE(vr_adgun_tank_field_time, "6") // ... the field a burst leaves (flames on the ground, a poison cloud: QC VR_TankField_*): seconds at a full tank (40% near empty); 0 none
QVR_TUNABLE(vr_adgun_tank_field_radius, "96") // ... its reach at a full tank, units (40% near empty)
QVR_TUNABLE(vr_adgun_tank_field_damage, "1") // ... its damage times this: the cloud's poison a second (the burst's), the flames' own burning damage a second on the living (vr_burn_damage's) as well as setting them on fire
QVR_TUNABLE(vr_adgun_tank_field_spread, "0.4") // ... seconds it takes to spread from the tank out to its full reach (its look and its damage's reach together); 0 at once
QVR_TUNABLE(vr_adgun_tank_field_flames, "1") // ... the fire field's flames: how many tongues of fire rising off the ground, times this (the poison cloud's green wisps too); 0 none
QVR_TUNABLE(vr_adgun_tank_field_models, "10") // ... the fire field's 3D flames (id's large torch flame, progs/flame2.mdl) at a full tank (40% near empty): thrown out from the tank to random spots in it, fading out over its life; 0 none
QVR_TUNABLE(vr_adgun_tank_field_smoke, "1") // ... the fire field's dark smoke rising off it, times this; 0 none
QVR_TUNABLE(vr_adgun_tank_field_cloud, "1") // ... the poison field's cloud: how many puffs of green smoke over it, times this; 0 none
QVR_TUNABLE(vr_adgun_tank_pickup_time, "0.25") // ... a tank lying about flying to your back as you take its gun, seconds (vr_adtank.cpp); 0 at once
QVR_TUNABLE(vr_adgun_hosecut_speed, "3") // ... the blade's least speed where it meets the hose, m/s (a cut, not a touch)
QVR_TUNABLE(vr_adgun_rocket_ammo, "4") // the rocket soldier's dropped launcher (Quake VR's rockets: vr_dmg_rocket): the rockets it holds (its own: never refilled; the author's 4, 5 before vr_cfg_version 187)
QVR_TUNABLE(vr_adgun_rocket_refire, "1") // ... seconds from a shot to the next
QVR_TUNABLE(vr_adgun_grenade_ammo, "6") // the grenade soldier's dropped launcher (Quake VR's grenades: vr_dmg_grenade): the grenades it holds
QVR_TUNABLE(vr_adgun_grenade_refire, "0.8") // ... seconds from a shot to the next
QVR_TUNABLE(vr_adgun_plasma_damage, "18") // the plasma soldier's dropped rifle: a plasma bolt's hit (AD's monsters' bolts: 15 and up to 5)
QVR_TUNABLE(vr_adgun_plasma_splash, "15") // ... its small blast (0: none; AD's: 20)
QVR_TUNABLE(vr_adgun_plasma_speed, "1080") // Plasma rifle bolt speed. The soldier fires at 720 u/s and the separate player Plasma Gun at 900 u/s.
QVR_TUNABLE(vr_adgun_plasma_ammo, "20") // ... the bolts it holds
QVR_TUNABLE(vr_adgun_plasma_refire, "0.35") // ... seconds from a bolt to the next
QVR_TUNABLE(vr_adgun_defender_damage, "4") // the defender's dropped shotgun: a pellet's damage (AD's: 4)
QVR_TUNABLE(vr_adgun_defender_pellets, "10") // ... the pellets of a shot (AD's defender's: 10)
QVR_TUNABLE(vr_adgun_defender_spread, "0.18") // ... how wide they spread (across; half as much up and down: AD's 0.18 by 0.1)
QVR_TUNABLE(vr_adgun_defender_ammo, "8") // ... the shots it holds
QVR_TUNABLE(vr_adgun_defender_refire, "0.9") // ... seconds from a shot to the next
QVR_TUNABLE(vr_adgun_centurion_damage, "18") // the centurion's (and the eliminator's) dropped plasma gun: a bolt's hit
QVR_TUNABLE(vr_adgun_centurion_splash, "15") // ... its small blast (0: none)
QVR_TUNABLE(vr_adgun_centurion_speed, "1080") // Bolt speed of the dropped Centurion rifle. The Centurion and Eliminator fire at 720 u/s.
QVR_TUNABLE(vr_adgun_centurion_ammo, "30") // ... the bolts it holds
QVR_TUNABLE(vr_adgun_centurion_refire, "0.25") // ... seconds from a bolt to the next
QVR_TUNABLE(vr_adgun_pyro_damage, "4.5") // the pyro's dropped flamethrower: a flame's damage to what it touches (each flame once; AD's: 4; his 4.5, 3 before vr_cfg_version 180)
QVR_TUNABLE(vr_adgun_pyro_burn, "3") // ... seconds what a flame touches burns on (Quake VR's burning: Combat > Burning's Burn Damage a second; 0: none; not under water)
QVR_TUNABLE(vr_adgun_pyro_speed, "600") // ... its flames' speed
QVR_TUNABLE(vr_adgun_pyro_range, "300") // ... how far its flames reach, units (at most about 0.39 times their speed: they slow and die in 0.7 s, as AD's)
QVR_TUNABLE(vr_adgun_pyro_fuel, "100") // ... its fuel: the flames it holds
QVR_TUNABLE(vr_adgun_pyro_rate, "0.1") // ... seconds between its flames, the trigger held
QVR_TUNABLE(vr_adgun_fumigator_damage, "3") // the fumigator's dropped poison sprayer: a puff's damage to what it touches (each puff once; AD's: 2)
QVR_TUNABLE(vr_adgun_fumigator_speed, "500") // ... its puffs' speed
QVR_TUNABLE(vr_adgun_fumigator_range, "260") // ... how far its puffs reach, units (at most about 0.39 times their speed)
QVR_TUNABLE(vr_adgun_fumigator_fuel, "100") // ... its fuel: the puffs it holds
QVR_TUNABLE(vr_adgun_fumigator_rate, "0.1") // ... seconds between its puffs, the trigger held
QVR_TUNABLE(vr_adgun_crossbow_damage, "30") // the crossbow knight's dropped crossbow: a bolt's damage (AD's bolt: 15; positional: a head more)
QVR_TUNABLE(vr_adgun_crossbow_speed, "1449.6") // Bolt speed of the dropped crossbow. The knight fires at 966 u/s on normal skill.
QVR_TUNABLE(vr_adgun_crossbow_ammo, "10") // ... the bolts it holds as it drops (its own: never refilled)
QVR_TUNABLE(vr_adgun_crossbow_refire, "1") // ... seconds from a shot to the next (the knight reloads in 2)
QVR_TUNABLE(vr_admelee_sword_damage, "1.25") // ... their swords' damage, times the knight's sword's (vr_sword_damage_mult; the hell knight's: 1.25)
QVR_TUNABLE(vr_admelee_heavy_damage, "1.6") // ... the hammer's and the mace's, times the knight's sword's, held in both hands (their weight: Weapon Weights, slots 45-46)
QVR_TUNABLE(vr_admelee_heavy_1h, "0.5") // ... held in one hand: their damage's share (heavy: one hand swings them slowly and weakly)
QVR_TUNABLE(vr_ad_healthvial_scale, "2.5") // AD support: AD's health vials and gems drawn this many times bigger (QC vr_ad_items.qc item_healthvial; as objects times vr_forcegrabbable_box_scale: 0.5 of AD's model; author's note 2026-10-22: far too small)
QVR_TUNABLE(vr_admelee_heavy_stamina, "1.5") // ... their blows' stamina, times a weapon's (vr_strike_stamina_cost, _2h; QC vr_melee.qc VR_Stamina_Strike; author's note 2026-10-22)
QVR_TUNABLE(vr_admelee_heavy_speed, "0.8") // ... held in either hand, you move at this times the most speed (sv_maxspeed; QC .vr_heavy_move, sv_user.c SV_AirMove)
QVR_TUNABLE(vr_adgun_stream_alpha, "0.25") // AD support: AD's flame and poison sprites' opacity (the pyros' and fumigators' streams, theirs and the player's; 1: AD's) (his 0.25, 0.5 before vr_cfg_version 182)
QVR_TUNABLE(vr_adgun_stream_fire, "2") // AD support: our torches' fire tongues (green: poison) carried with each of AD's flames, every tenth of a second; a poisoned body's green puffs (0: AD's alone, its motes)
QVR_TUNABLE(vr_adgun_fx_rate, "1.5") // AD support: how often our tongues are made along each flame (1..4): each time's spread back along its way, a denser stream without gaps (each time as many as Our Fire With Them) (his 1.5, 1 before vr_cfg_version 182)
QVR_TUNABLE(vr_adgun_fx_embers, "1") // AD support: embers thrown off the flamethrowers' fire and wisps of dark smoke from it, this many times (0..3; 0 none)
QVR_TUNABLE(vr_adgun_fx_mist, "1") // AD support: a faint green mist lingering where the poison sprayers' poison went, this many times (0..3; 0 none)

// Combat > Armed Grunts
QVR_TUNABLE(vr_agrunt_reload_time, "1.5") // seconds a reload takes
QVR_TUNABLE(vr_agrunt_reload_ssg, "0.85") // the double-barrelled shotgun's reload: this share of vr_agrunt_reload_time (his voice note 2026-11-01 18:11: 15% faster)
QVR_TUNABLE(vr_agrunt_disarm_damage, "10") // a blow's least damage there to disarm it
QVR_TUNABLE(vr_agrunt_disarm_swing, "4.5") // m/s a blow (your hand or what it holds) landing on its held weapon must reach to knock it out
QVR_TUNABLE(vr_agrunt_disarm_stagger, "0.4") // s a disarm (a blow, a shot, a throw) staggers it on its feet (0 none)
QVR_TUNABLE(vr_agrunt_disarm_throw, "20") // kg m/s a thrown weapon, prop or gib landing on its held weapon must carry (mass x speed) to knock it out
QVR_TUNABLE(vr_agrunt_down_swing, "3.2") // m/s: lying with its weapon in its hand, a deliberate blow this fast knocks it away (with vr_agrunt_disarm_deliberate; else 0.8)
QVR_TUNABLE(vr_agrunt_strike_beat, "0.4") // a deliberate strike on its weapon or hand into its raised parry: the chance it beats the parry and disarms it (times the two below)
QVR_TUNABLE(vr_agrunt_strike_precise, "4") // units: a strike that met its weapon this near its grip or its hand and forearm is a precise one
QVR_TUNABLE(vr_agrunt_strike_precise_mult, "2") // ... its chance against a raised parry times this
QVR_TUNABLE(vr_agrunt_strike_raised, "0.5") // the share of its parry pose that counts as raised (under it, or not yet up, a deliberate strike disarms it)
QVR_TUNABLE(vr_agrunt_tug_hurt, "0.35") // a grab takes the weapon at once from a grunt down to this share of its health (or staggered, down, stunned)
QVR_TUNABLE(vr_agrunt_tug_hold_max, "6") // s the tug lasts at most: then it wrenches its weapon free (0: no limit)
QVR_TUNABLE(vr_agrunt_tug_ik_stretch, "1.2") // the tug: its arms' IK stretch (vr_agrunt_ik_stretch's) times this while a tug is on, eased in and out with it (its arm reaches for the weapon held in your hand; 1: none)
QVR_TUNABLE(vr_agrunt_grab_slack, "0") // cm: your fist takes its weapon within this of the weapon's drawn surface (vr_physics.cpp handOn; never by its box, nor on its arm or chest)
QVR_TUNABLE(vr_agrunt_grab_sweep, "2") // frames (0..2): your fist is also measured against its weapon's places this many frames back and midway (the weapon as drawn lags the server's; a swung blade moves 5-20 cm a frame)
QVR_TUNABLE(vr_agrunt_fall_impact_speed, "3") // m/s: the impact rule (vr_agrunt_fall_keep_impact) counts only a body that has kept up this speed ...
QVR_TUNABLE(vr_agrunt_fall_impact_time, "0.1") // s: ... for this long (a shove's or your body's one-frame spike never does) ...
QVR_TUNABLE(vr_agrunt_fall_impact_window, "0.085") // s: ... and loses vr_agrunt_fall_keep_impact over this long, on a surface it flew into (a limp body takes about 6 frames at 72 Hz: measured 6.5, 3.8, 4.9, 3.5, 3.9, 2.4, 1.4 m/s on a landing, archive/ROUND23.md)
QVR_TUNABLE(vr_agrunt_fall_impact_held, "0.6") // your hands' bang: your swing must drive the body at this share of vr_agrunt_fall_keep_impact or faster as your hand reaches a surface, having kept up this share of vr_agrunt_fall_impact_speed (your grip drives it at about 5 m/s at most)
QVR_TUNABLE(vr_agrunt_fall_impact_reach, "8") // units: your hands' bang: the swinging hand holding it this near a surface ahead (your hand stops at the wall, the body softly at your hand)
QVR_TUNABLE(vr_agrunt_rag_grab_weapon, "8") // cm: on a living (active) ragdoll your fist this near its weapon's drawn surface takes the weapon, not the limb beside it (the grab query: vr_physics.cpp armedAllowance, box3d grabRagdoll)
QVR_TUNABLE(vr_agrunt_wrist, "3") // cm: how far up an armed humanoid's forearm from its hand a punch, a blow, a shot, a kick or a grab still counts as on the hand (or its weapon beside it); further up it is the forearm: nothing to disarm
QVR_TUNABLE(vr_agrunt_rag_limb_grab, "1") // a grab on a living ragdoll's weapon hand is a grab on its weapon (a tug); 0: the limb is held, as any
QVR_TUNABLE(vr_agrunt_tug_pull_force, "270") // N (was 200: a still hold peaked at 211): the physical tug's pull that counts: only above it does its grip give (its force x time, the time below)
QVR_TUNABLE(vr_agrunt_tug_snap, "2.5") // a yank this many times the break force tears it out at once, before that time (0: never)
QVR_TUNABLE(vr_agrunt_tug_hurt_ease, "0.4") // how much its wounds weaken its grip (0: not at all; 1: in proportion to its health lost)
QVR_TUNABLE(vr_agrunt_tug_won_stumble, "0.1") // s it stumbles as its weapon is torn away before it stands (as an active ragdoll; then its AI)
QVR_TUNABLE(vr_agrunt_tug_measure, "2") // the physical tug's pull: 0 the hold's joint force, 1 its stretch (your controller from the held point) x vr_agrunt_tug_stiffness, 2 the larger
QVR_TUNABLE(vr_agrunt_tug_stiffness, "1500") // N/m: the stretch's pull (18 cm: 270 N, the least pull that counts)
QVR_TUNABLE(vr_agrunt_tug_two_hand_mult, "0.6") // both hands on its weapon: the second hand's pull counts times this (1: summed; 0.6: two hands win in about 0.6-0.7x one hand's time, test 92)
QVR_TUNABLE(vr_agrunt_tug_two_hand_ease, "0.75") // ... and every threshold of the tug times this (the old tug: its time)
QVR_TUNABLE(vr_agrunt_tug_strike_swing, "0.6") // in a tug, the other fist's strike needs this share of vr_agrunt_disarm_swing (4.5 m/s: 2.7)
QVR_TUNABLE(vr_agrunt_shotdisarm_weapon_w, "1") // a hit on the weapon counts its damage times this
QVR_TUNABLE(vr_agrunt_shotdisarm_hand_w, "1") // a hit on the hand or forearm counts its damage times this (the grunt is hurt as usual)
QVR_TUNABLE(vr_agrunt_shotdisarm_near, "0") // units beyond the volumes a shot still counts, at half (0: on it only)
QVR_TUNABLE(vr_agrunt_shotdisarm_damage, "16") // the damage adding up to a roll (each crossing rolls once, then starts over)
QVR_TUNABLE(vr_agrunt_shotdisarm_window, "0.5") // s the damage adds up over (from the first hit; then it starts over)
QVR_TUNABLE(vr_agrunt_shotdisarm_cooldown, "0.3") // s after a failed roll before hits add up again
QVR_TUNABLE(vr_agrunt_shotdisarm_w_pellet, "1") // the shotguns' pellets count times this
QVR_TUNABLE(vr_agrunt_shotdisarm_w_nail, "1") // the nailguns' nails
QVR_TUNABLE(vr_agrunt_shotdisarm_w_lightning, "0.3") // the lightning gun's bolts (30 a tenth of a second: a roll every 0.4 s held on it)
QVR_TUNABLE(vr_agrunt_shotdisarm_w_blast, "1") // a rocket's or grenade's direct hit on it (its flight through the weapon or hand)
QVR_TUNABLE(vr_agrunt_shotdisarm_w_splash, "0") // an explosion's damage to the grunt (0: splash never counts)
QVR_TUNABLE(vr_agrunt_w_nailpistol, "1") // the nail pistol (one in each hand when it pairs)
QVR_TUNABLE(vr_agrunt_w_revolver, "0.25") // the heavy revolver (rare)
QVR_TUNABLE(vr_agrunt_strike_hips, "0.3") // ... the share of the torso's twist the hips take (the legs stay planted; client)
QVR_TUNABLE(vr_agrunt_strike_head, "0.5") // ... the share of the torso's turn the head takes back (its eyes kept on its target; client)
QVR_TUNABLE(vr_agrunt_feet_step, "0.4") // seconds a step of a grunt standing to fire takes while its body goes on (a bigger one's longer, by its leg; shorter as its body goes faster than its legs reach): its feet stay where they stand on the floor until then; 0: they slide along with its body, as its frames have them (client; agpose, agfeet4)
QVR_TUNABLE(vr_agrunt_feet_far, "1200") // ... of those within this distance of your eyes (units)
QVR_TUNABLE(vr_agrunt_head_look_most, "75") // an armed humanoid's head kept on its enemy, level, while it aims, fires, strikes or sees it: turned from its chest by at most this many degrees, up and down 0.7 of it; 0: as its frames have it (client; agpose)

// Combat > Armed Grunts - Bayonet Thrust (thrusttune: the thrust's timing and step; its look is its Bayonet Thrust pose
// keys per kind in the Rig Studio, QC vr_armedgrunt_pose.qc VR_AGP_ThrustPose)
QVR_TUNABLE(vr_agrunt_thrust_draw_t, "0.32") // s its gun is drawn back (the tell: a parry's time; into the Draw Back key)
QVR_TUNABLE(vr_agrunt_thrust_drive_t, "0.12") // s it is driven out at its target (into the Extension key)
QVR_TUNABLE(vr_agrunt_thrust_hold_t, "0.08") // s held out (into the Follow-through key)
QVR_TUNABLE(vr_agrunt_thrust_back_t, "0.3") // s back to its aim
QVR_TUNABLE(vr_agrunt_thrust_hit, "0.6") // the share of the drive at which its blow lands
QVR_TUNABLE(vr_agrunt_thrust_step_draw, "0.5") // units it steps in each tenth of a second while drawing back
QVR_TUNABLE(vr_agrunt_thrust_step_drive, "5") // ... and while driving out (its lunge)
QVR_TUNABLE(vr_agrunt_thrust_keep, "34") // units (its middle to its target's, flat) its step stops at

// Combat > Armed Grunts - Readable Swings (meleetell, meleeonly: vr_meleetell.cpp; the armed humanoids' only swing)
QVR_TUNABLE(vr_agrunt_tell_mul_windup, "0.4") // every armed swing's wind-up motion (into its chamber) times this (0.25..4; on top of the per-class times)
QVR_TUNABLE(vr_agrunt_tell_mul_hold, "0.9") // ... its wind-up hold (the pause at the chamber)
QVR_TUNABLE(vr_agrunt_tell_mul_strike, "0.75") // ... its strike, from the chamber to the blow (the blow lands at its end)
QVR_TUNABLE(vr_agrunt_tell_mul_follow, "0.75") // ... its follow-through, from the blow to the strike's end
QVR_TUNABLE(vr_agrunt_tell_mul_recover, "0.9") // ... its recovery, back to its guard
QVR_TUNABLE(vr_agrunt_tell_windup_sword, "0.42") // s a sword's wind-up moves into its chamber (on its swing's side)
QVR_TUNABLE(vr_agrunt_tell_windup_axe, "0.48") // s ... an axe's
QVR_TUNABLE(vr_agrunt_tell_windup_hammer, "0.5") // s ... a hammer's or mace's
QVR_TUNABLE(vr_agrunt_tell_hold_sword, "0.14") // s a sword's held still in its chamber before the strike
QVR_TUNABLE(vr_agrunt_tell_hold_axe, "0.16") // s ... an axe's
QVR_TUNABLE(vr_agrunt_tell_hold_hammer, "0.18") // s ... a hammer's
QVR_TUNABLE(vr_agrunt_tell_strike_sword, "0.2") // s a sword's strike at least (longer when the tip cap needs it)
QVR_TUNABLE(vr_agrunt_tell_strike_axe, "0.22") // s ... an axe's
QVR_TUNABLE(vr_agrunt_tell_strike_hammer, "0.24") // s ... a hammer's
QVR_TUNABLE(vr_agrunt_tell_tipcap_sword, "28") // m/s a sword's blade tip at most in the strike (estimated from its keys; 0 no cap)
QVR_TUNABLE(vr_agrunt_tell_tipcap_axe, "24") // m/s ... an axe's
QVR_TUNABLE(vr_agrunt_tell_tipcap_hammer, "24") // m/s ... a hammer's
QVR_TUNABLE(vr_agrunt_tell_tipcap_est, "1.3") // the cap's estimate from the keys times this (the torso's turn and the model's fit it leaves out; measured with Log Armed Swings)
QVR_TUNABLE(vr_agrunt_tell_reach_sword, "34") // units from the hand to a sword's tip (the cap's estimate)
QVR_TUNABLE(vr_agrunt_tell_reach_axe, "24") // units ... an axe's head
QVR_TUNABLE(vr_agrunt_tell_reach_hammer, "44") // units ... a hammer's head
QVR_TUNABLE(vr_agrunt_tell_chamber, "3") // units the chamber (the wind-up key) is drawn further back (x1.15 for the heavy ones)
QVR_TUNABLE(vr_agrunt_tell_twist, "1.3") // the wind-up's torso twist times this (its shoulders turned to the chamber's side)
QVR_TUNABLE(vr_agrunt_tell_stance_yaw, "16") // degrees its torso turns sideways near its enemy (its weapon's shoulder back)
QVR_TUNABLE(vr_agrunt_tell_stance_near, "120") // units: the full stance within this of its enemy
QVR_TUNABLE(vr_agrunt_tell_stance_far, "300") // units: no stance beyond this
QVR_TUNABLE(vr_agrunt_tell_plant, "1") // 1: its feet planted (no step, its stand frame held) from the end of the wind-up's motion to the end of the strike
QVR_TUNABLE(vr_agrunt_tell_step, "5") // units it steps in over the wind-up's motion (one short committed step; before: about 1 a tenth of a second all the wind-up and 3 in the strike)

// Combat > Armed Grunts - Melee by Difficulty (meleeskill: vr_meleetell.cpp; every armed humanoid's melee, armed or not)
QVR_TUNABLE(vr_agrunt_tell_skill_easy, "1.15") // on Easy: every armed humanoid's melee attack's wind-up and the pause before its strike times this
QVR_TUNABLE(vr_agrunt_tell_skill_recover_easy, "1.15") // ... its recovery, back to its guard
QVR_TUNABLE(vr_agrunt_tell_skill_normal, "1") // on Normal: every armed humanoid's melee attack's wind-up and the pause before its strike times this (1: as tuned)
QVR_TUNABLE(vr_agrunt_tell_skill_recover_normal, "1") // ... its recovery, back to its guard
QVR_TUNABLE(vr_agrunt_tell_skill_hard, "0.85") // on Hard: every armed humanoid's melee attack's wind-up and the pause before its strike times this
QVR_TUNABLE(vr_agrunt_tell_skill_recover_hard, "0.85") // ... its recovery, back to its guard
QVR_TUNABLE(vr_agrunt_tell_skill_nightmare, "0.7") // on Nightmare: every armed humanoid's melee attack's wind-up and the pause before its strike times this (quicker: a shorter tell)
QVR_TUNABLE(vr_agrunt_tell_skill_recover_nightmare, "0.7") // ... its recovery, back to its guard

// Combat > Armed Grunts - Unarmed Attacks (meleeunarmed: vr_meleetell.cpp; a humanoid's punches and its shove)
QVR_TUNABLE(vr_unarmed_tell_mul_windup, "2.35") // every punch's and shove's wind-up times this (0.25..4; on top of the act's own times)
QVR_TUNABLE(vr_unarmed_tell_mul_strike, "1") // ... a punch's strike to its blow, the shove's push (it lands at the push's end)
QVR_TUNABLE(vr_unarmed_tell_mul_follow, "1.15") // ... a punch's follow-through (its blow to the strike's end), the shove's arms held out after it
QVR_TUNABLE(vr_unarmed_tell_mul_recover, "1.15") // ... the way back to its guard (a punch), to its stance (the shove)

// Combat > Armed Grunts - AI Behaviour
QVR_TUNABLE(vr_agrunt_parry_damage, "0.25") // share of a parried blow's damage it still takes
QVR_TUNABLE(vr_agrunt_parry_wear, "0.25") // a tough one (its group's Disarm Resistance over 1: the armed ogres), its blows parried by you: the first has this share of the usual chance (vr_agrunt_parry_disarm) to take its weapon, each further one as much more: 0.25: 4 to 5 well timed parries on average, seldom one or two
QVR_TUNABLE(vr_agrunt_parry_cost, "1") // stamina a parry spends (of vr_agrunt_parry_count)
QVR_TUNABLE(vr_agrunt_parry_count, "2") // its stamina: the parry that spends it all knocks its weapon out of its hand (2: the second parry in a row)
QVR_TUNABLE(vr_agrunt_parry_recover, "0.35") // stamina it recovers a second
QVR_TUNABLE(vr_agrunt_seek_timeout, "6") // s it keeps going for a weapon it doesn't reach (no nearer for 2.5 s: sooner) before giving it up
QVR_TUNABLE(vr_agrunt_seek_shun, "20") // s it leaves a weapon it gave up on before trying it again
QVR_TUNABLE(vr_agrunt_second_range, "192") // units: with Pick Up a Second, out of a fight it goes for a second weapon only this near (its own lost one: vr_agrunt_rearm_range)
QVR_TUNABLE(vr_agrunt_second_time, "3.5") // s: ... and only if the trip (walk and reaching down) is estimated at no more than this, and it gives up on it past this
QVR_TUNABLE(vr_agrunt_second_combat_range, "64") // units: with a target in sight it goes for a second weapon only this near (and only one in the target's sight, so it keeps shooting)
QVR_TUNABLE(vr_agrunt_second_combat_time, "1") // s: ... and only if the trip is estimated at no more than this (its downtime not firing); it gives up on it past this
QVR_TUNABLE(vr_agrunt_friendly_giveup, "2.5") // s: held so long for friends in the way (sidestepping), it fires anyway (0: never gives up)
QVR_TUNABLE(vr_agrunt_saw_start, "44") // units (its middle to yours): an armed humanoid with a chainsaw thrusts it only this near (it closes in first; 62 a swing's, before)
QVR_TUNABLE(vr_enemy_melee_ag_reach, "16") // units: an armed humanoid's blow reaches its weapon's real reach (shoulder, arm, weapon length, your body's front) plus this (its lean and step in; never less than 62); the melee arc decides the rest (vr_armedgrunt.qc VR_AG_BlowBase)
QVR_TUNABLE(vr_agrunt_melee_dmg_fist, "14") // an armed humanoid's punch's damage (before vr_agrunt_damage_scale; all its blows were 20: the six weapons' mean is 20)
QVR_TUNABLE(vr_agrunt_melee_dmg_axe, "22") // ... its axe's, crowbar's, great axe's blow
QVR_TUNABLE(vr_agrunt_melee_dmg_sword, "22") // ... its sword's (times vr_sword_damage_mult, as before)
QVR_TUNABLE(vr_agrunt_melee_dmg_hammer, "26") // ... its hammer's (Mjolnir as a hammer)
QVR_TUNABLE(vr_agrunt_melee_dmg_chainsaw, "18") // ... its chainsaw's swing
QVR_TUNABLE(vr_agrunt_disarm_kick_tough, "0.1") // ogretough: a kick fast enough on the weapon of one whose group's Disarm Resistance is over 1 (the armed ogres): its chance to knock it away, times a fist's as fast (1: as a fist's; a jumping kick took an ogre's hammer 7 times in 10, its haft before its body)
QVR_TUNABLE(vr_agrunt_disarm_haft_tough, "0.8") // hammerpunch: a fist's or a held weapon's strike on such a one's long-handled weapon (a hammer, a mace, an axe, in both hands): its chance to knock it away, times that on a saw or a gun (1: the same; a hard punch then took the hammer 75 times in 100, a saw 60: the haft lies in a fist's way more often)
QVR_TUNABLE(vr_agrunt_saw_dmg_ogre, "76") // ... all a whole stroke of the ogre's one-handed chainsaw or drill takes from you if it stays in you (thrust, swing, smash alike; 76 at the scale's 0.5 is 38: id's ogre's chainsaw attack, 36 to 42 of the six or seven bites it takes)
QVR_TUNABLE(vr_agrunt_melee_dmg_gunbutt, "18") // ... a gun's butt
QVR_TUNABLE(vr_agrunt_melee_dmg_bayonet, "24") // ... a bayonet's thrust (agbayonet: a gun with a bayonet on it, up close)
QVR_TUNABLE(vr_agrunt_aim_exposed_hold, "0.5") // seconds it keeps aiming at the part it picked while that part stays reachable (then the best reachable one again: the chest first)
QVR_TUNABLE(vr_agrunt_range_scale, "1") // armed humanoids' fighting distances (vr_agrunt_range) times this
QVR_TUNABLE(vr_agrunt_stand_grunt, "1") // stand your ground: an armed grunt with a gun keeps its fighting distances divided by this (its least, its best, its back-off; never inside its own blast), and goes for you up close from a little further (vr_agrunt_stand_rush); 1: as before
QVR_TUNABLE(vr_agrunt_stand_enforcer, "1") // ... an armed enforcer
QVR_TUNABLE(vr_agrunt_stand_knight, "1.25") // ... an armed knight
QVR_TUNABLE(vr_agrunt_stand_dknight, "1.5") // ... an armed death knight
QVR_TUNABLE(vr_agrunt_stand_dguard, "1.25") // ... an armed death guard
QVR_TUNABLE(vr_agrunt_stand_dcrossbow, "1") // ... an armed crossbow knight
QVR_TUNABLE(vr_agrunt_stand_ogre, "2") // ... an armed ogre
QVR_TUNABLE(vr_agrunt_splash_share, "0.06") // an armed humanoid fires its launcher at you nearer than out of its own blast, as long as that costs it at most this share of the health it has left, times its stand your ground (an ogre's 2: 0.12, a fresh one from 144 units); never nearer than 100 units; 0: only from outside it, as before
QVR_TUNABLE(vr_agrunt_patience, "1.5") // s an armed humanoid with a gun, ready to attack and you too near for it, puts up with that before it goes for you up close (its blade drawn, or its step in to a shove or a blow with the gun); 0: never
QVR_TUNABLE(vr_agrunt_patience_rush, "3") // s it keeps at it then before it thinks of its gun again
QVR_TUNABLE(vr_agrunt_patience_giveup, "32") // units further off than the nearest it has come in that charge, and out of its gun's own blast, you must get for it to give the charge up and fire at once
QVR_TUNABLE(vr_agrunt_away_speed, "2.2") // an armed humanoid with a launcher whose shove has pushed you off: how fast it makes for its gun's distance, times its run (VR_AG_GetAway)
QVR_TUNABLE(vr_agrunt_away_turn, "72") // ... more than this many units short of it: it turns round and runs; less: backwards, its gun on you
QVR_TUNABLE(vr_agrunt_away_patience, "2.5") // ... seconds without getting any further from you (hemmed in, or you keep up with it) before it comes at you
QVR_TUNABLE(vr_agrunt_stand_rush, "0.25") // how much further it goes for you up close (its blade drawn for its gun, its step in to a shove) per 1 of its stand your ground above 1: 0.25, an ogre's 2 a quarter further; 0: never
QVR_TUNABLE(vr_agrunt_range_walkfire, "50") // units/s: with vr_agrunt_range, an armed humanoid walks while it fires (on, back or round you, by its fighting distance); 0: it stands to fire, as before
QVR_TUNABLE(vr_agrunt_friendly_care, "1") // 0..1: how careful an armed humanoid is not to shoot or strike its friends: the chance it holds fire (and sidesteps) when a monster not its enemy is in its line of fire (0: never, the old way)
QVR_TUNABLE(vr_ogre_friendly_care, "1") // 0..1: how careful an ogre is not to lob or fire into a friend: the chance it holds and sidesteps with one on its shot's way (0: never, the old way; vr_ogre_friends.qc)
QVR_TUNABLE(vr_ogre_friendly_giveup, "2.5") // s: held so long for friends in the way (sidestepping), an ogre fires anyway (0: never gives up)
QVR_TUNABLE(vr_ogre_friendly_step, "0.5") // s: an ogre's sidestep for a clear shot, this to twice this
QVR_TUNABLE(vr_ogre_friendly_spread, "4") // degrees: the lines checked either side of an ogre's shot for friends

// Combat > Armed Grunts - Preventive Parry
QVR_TUNABLE(vr_agrunt_preparry_range, "64") // units (its middle to yours, level): you this near, it may raise its guard (times the category's range)
QVR_TUNABLE(vr_agrunt_preparry_chance, "0.5") // the chance a check raises its guard (by skill as the parry's; by what you hold: odds)
QVR_TUNABLE(vr_agrunt_preparry_interval, "0.5") // s between its checks (you near, its guard down)
QVR_TUNABLE(vr_agrunt_preparry_delay_min, "0.1") // s from a won check to its guard up: the least (times the category's delay, by skill as the parry's reaction)
QVR_TUNABLE(vr_agrunt_preparry_delay_max, "0.35") // ... the most (random between)
QVR_TUNABLE(vr_agrunt_preparry_guard_min, "0.8") // s its guard stays up: the least (times the category's guard)
QVR_TUNABLE(vr_agrunt_preparry_guard_max, "1.6") // ... the most (random between)
QVR_TUNABLE(vr_agrunt_preparry_recover_min, "0.6") // s after its guard drops it can't parry at all (the opening): the least
QVR_TUNABLE(vr_agrunt_preparry_recover_max, "1.2") // ... the most (random between)
QVR_TUNABLE(vr_agrunt_preparry_shove, "1") // 1: its shove cooling down (or off) lets it guard preventively
QVR_TUNABLE(vr_agrunt_preparry_melee, "1") // 1: a melee weapon in its hand lets it guard preventively (its shove ready or not)
QVR_TUNABLE(vr_agrunt_guard_holdfire, "1") // 1: its guard up (or rising) it holds its attack

// Combat > Armed Grunts - Wind-up Parry
QVR_TUNABLE(vr_agrunt_windup_range, "110") // units (its middle to yours, level): your raise read this near (times the category's range)
QVR_TUNABLE(vr_agrunt_windup_high, "0.2") // m: your hand this far over your shoulders (20 cm under your eyes) is raised overhead (times the category's wind-up)
QVR_TUNABLE(vr_agrunt_windup_side, "0.4") // m: your hand this far out to your side (across the way to it) is cocked to the side (times the category's wind-up)
QVR_TUNABLE(vr_agrunt_windup_ahead, "0.15") // m: ... and no further ahead of your head than this (not reaching out)
QVR_TUNABLE(vr_agrunt_windup_back, "0.15") // m: your hand this far behind your head is drawn back (times the category's wind-up)
QVR_TUNABLE(vr_agrunt_windup_low, "0.6") // m: a hand further under your eyes than this is at rest (never cocked to the side or drawn back)
QVR_TUNABLE(vr_agrunt_windup_read, "0.08") // s your raise must be held before it reads it (times the category's wind-up)
QVR_TUNABLE(vr_agrunt_windup_chance, "0.6") // the chance a raise read raises its guard (one roll per raise; by skill; by what you hold: odds)
QVR_TUNABLE(vr_agrunt_windup_delay_min, "0.08") // s from the read to its guard up: the least (times the category's delay, by skill)
QVR_TUNABLE(vr_agrunt_windup_delay_max, "0.3") // ... the most (random between)
QVR_TUNABLE(vr_agrunt_windup_guard_min, "0.6") // s its guard stays up: the least (times the category's guard)
QVR_TUNABLE(vr_agrunt_windup_guard_max, "1.2") // ... the most (random between)
QVR_TUNABLE(vr_agrunt_windup_recover_min, "0.5") // s after its guard drops it can't parry at all (the opening): the least
QVR_TUNABLE(vr_agrunt_windup_recover_max, "1.0") // ... the most (random between)
QVR_TUNABLE(vr_agrunt_windup_rearm, "1") // 1: a raise held is read once (lower it to be read again: bait it, wait it out, strike); 0 read again after each recovery

// Combat > Armed Grunts - Reactive Parry
QVR_TUNABLE(vr_agrunt_parry_react_rand, "0") // s: the reactive parry's reaction (vr_agrunt_parry_react) plus a random 0 to this

// Combat > Armed Grunts - Parry by What You Hold
QVR_TUNABLE(vr_agrunt_pcat_melee_chance, "1.5") // you holding a melee weapon: its parries' chances times this, as odds: 1 - (1 - c)^m (never and always kept)
QVR_TUNABLE(vr_agrunt_pcat_melee_delay, "0.7") // you holding a melee weapon: its parries' delays (the reactive parry's reaction too) times this
QVR_TUNABLE(vr_agrunt_pcat_melee_guard, "1.25") // you holding a melee weapon: its guard's time times this
QVR_TUNABLE(vr_agrunt_pcat_melee_range, "1.25") // you holding a melee weapon: the preventive and wind-up ranges times this
QVR_TUNABLE(vr_agrunt_pcat_melee_windup, "0.85") // you holding a melee weapon: the wind-up's thresholds (height, side, back, read time) times this: above 1 a plainer raise
QVR_TUNABLE(vr_agrunt_pcat_melee_pre, "1") // you holding a melee weapon: the preventive parry's chance besides (odds): under 1 it waits for your wind-up
QVR_TUNABLE(vr_agrunt_pcat_gun_chance, "0.6") // you holding a gun: its parries' chances times this, as odds: 1 - (1 - c)^m (never and always kept)
QVR_TUNABLE(vr_agrunt_pcat_gun_delay, "1.5") // you holding a gun: its parries' delays (the reactive parry's reaction too) times this
QVR_TUNABLE(vr_agrunt_pcat_gun_guard, "0.8") // you holding a gun: its guard's time times this
QVR_TUNABLE(vr_agrunt_pcat_gun_range, "0.85") // you holding a gun: the preventive and wind-up ranges times this
QVR_TUNABLE(vr_agrunt_pcat_gun_windup, "1.3") // you holding a gun: the wind-up's thresholds (height, side, back, read time) times this: above 1 a plainer raise
QVR_TUNABLE(vr_agrunt_pcat_gun_pre, "0.25") // you holding a gun: the preventive parry's chance besides (odds): under 1 it waits for your wind-up
QVR_TUNABLE(vr_agrunt_pcat_prop_chance, "0.75") // you holding a prop: its parries' chances times this, as odds: 1 - (1 - c)^m (never and always kept)
QVR_TUNABLE(vr_agrunt_pcat_prop_delay, "1.3") // you holding a prop: its parries' delays (the reactive parry's reaction too) times this
QVR_TUNABLE(vr_agrunt_pcat_prop_guard, "0.9") // you holding a prop: its guard's time times this
QVR_TUNABLE(vr_agrunt_pcat_prop_range, "0.9") // you holding a prop: the preventive and wind-up ranges times this
QVR_TUNABLE(vr_agrunt_pcat_prop_windup, "1.15") // you holding a prop: the wind-up's thresholds (height, side, back, read time) times this: above 1 a plainer raise
QVR_TUNABLE(vr_agrunt_pcat_prop_pre, "0.5") // you holding a prop: the preventive parry's chance besides (odds): under 1 it waits for your wind-up
QVR_TUNABLE(vr_agrunt_pcat_fist_chance, "0.9") // you holding fists: its parries' chances times this, as odds: 1 - (1 - c)^m (never and always kept)
QVR_TUNABLE(vr_agrunt_pcat_fist_delay, "1.15") // you holding fists: its parries' delays (the reactive parry's reaction too) times this
QVR_TUNABLE(vr_agrunt_pcat_fist_guard, "1") // you holding fists: its guard's time times this
QVR_TUNABLE(vr_agrunt_pcat_fist_range, "0.9") // you holding fists: the preventive and wind-up ranges times this
QVR_TUNABLE(vr_agrunt_pcat_fist_windup, "1.1") // you holding fists: the wind-up's thresholds (height, side, back, read time) times this: above 1 a plainer raise
QVR_TUNABLE(vr_agrunt_pcat_fist_pre, "0.6") // you holding fists: the preventive parry's chance besides (odds): under 1 it waits for your wind-up

// Combat > Armed Grunts - Blade Contact
QVR_TUNABLE(vr_agrunt_blade_hand_zone, "6") // units: a blow on a melee weapon met further than this from its hand and forearm is on its blade (sparks, the clang, no disarm, no damage); nearer, the hand's disarm rules
QVR_TUNABLE(vr_agrunt_blade_least, "1.5") // m/s: a blow on its blade slower than this is no contact
QVR_TUNABLE(vr_agrunt_blade_stagger_speed, "6") // m/s: a blow on its blade this fast staggers it, its weapon arm knocked along the blow (0: never)
QVR_TUNABLE(vr_agrunt_blade_stagger_time, "0.5") // s that stagger lasts
QVR_TUNABLE(vr_agrunt_blade_arm, "0.5") // the knock on its weapon arm: the hit reaction's share of its health per 10 m/s of the blow (0: none)
QVR_TUNABLE(vr_agrunt_blade_fx, "1") // the contact's sparks and sound times this (0: none)

// Combat > Directional Parry (QC vr_dirparry.qc)
QVR_TUNABLE(vr_dirparry_partial, "0") // under the threshold, the blow cut by this x score / threshold (0: off, the full blow)
QVR_TUNABLE(vr_dirparry_opening, "0.5") // s: its flinch when the parry balance gave no stagger (its swing stopped: the opening)
QVR_TUNABLE(vr_dirparry_angle, "40") // Directional Parry: degrees your weapon may be off square to its blade and its way and still count fully
QVR_TUNABLE(vr_dirparry_angle_zero, "90") // ... degrees off where the angle's marks reach none (from full at vr_dirparry_angle, falling evenly)
QVR_TUNABLE(vr_dirparry_contact, "6") // ... units: its blade's line and your weapon's within this meet (full marks)
QVR_TUNABLE(vr_dirparry_falloff, "2") // ... the meeting's marks fall to none at this times the contact distance
QVR_TUNABLE(vr_dirparry_threshold, "0.75") // ... the score (angle x meeting, 0..1) that parries
QVR_TUNABLE(vr_dirparry_window, "0.1") // ... s: at its blow, its blade's way followed on this long (where it would meet your weapon in the rest of the swing)
QVR_TUNABLE(vr_dirparry_through_armed, "0") // ... share of a parried blow that still hurts you: an armed humanoid's
QVR_TUNABLE(vr_dirparry_through_monster, "0") // ... a monster's own
QVR_TUNABLE(vr_dirparry_timed_window, "0.3") // ... s: well timed: your weapon became a valid parry (moved into its way, or turned to the angle) at most this long before the contact
QVR_TUNABLE(vr_dirparry_offtime, "0.2") // ... an early or late parry's share of its stagger, flinch, push, counter window and disarm chance (still parried, nothing through)
QVR_TUNABLE(vr_dirparry_offtime_fade, "0.15") // ... s: early: the share falls smoothly from full to vr_dirparry_offtime over this much earlier than the timing window
QVR_TUNABLE(vr_dirparry_late_grace, "0.02") // ... s: a held blow met this long after its own moment still counts as on time
QVR_TUNABLE(vr_dirparry_late_fade, "0.06") // ... s: late: the share falls smoothly to vr_dirparry_offtime over this much later than the grace
QVR_TUNABLE(vr_dirparry_stroke, "0.45") // ... s: a monster's own blow (its line read from its frames): its blow held back at most this long for its blade to get to your weapon

// Combat > Armed Humanoid Replacements
QVR_TUNABLE(vr_agrunt_repl_skill0, "0.5") // the chances above times this on Easy
QVR_TUNABLE(vr_agrunt_repl_skill1, "1") // ... on Normal
QVR_TUNABLE(vr_agrunt_repl_skill2, "1.5") // ... on Hard
QVR_TUNABLE(vr_agrunt_repl_skill3, "2") // ... on Nightmare

// Combat > Batting and Catching
QVR_TUNABLE(vr_bash_deflect_radius, "24") // units around the guard (the weapon, the hands) a bash bats projectiles back within (vr_deflect)
QVR_TUNABLE(vr_deflect_radius, "14") // units around the weapon's line (or fist) a projectile is batted within
QVR_TUNABLE(vr_deflect_wrist, "2") // m/s the hand itself (meleewristspeed: its turn taken out) must move at to bat (vr_deflect_swing)
QVR_TUNABLE(vr_deflect_run, "0.2") // m a batting swing must have come from (meleerun; vr_deflect_swing)
QVR_TUNABLE(vr_deflect_bounce, "0.6") // a batted projectile's restitution off the weapon (0 dead .. 1 elastic): a little livelier than a ball off a bat
QVR_TUNABLE(vr_deflect_aim_assist, "0.5") // 0..1: a batted or bashed projectile going very near a monster (its thrower most) bends that share towards it
QVR_TUNABLE(vr_grenade_held_fuse, "2.5") // s a caught grenade's fuse is set to (never shortened) as a hand takes it
QVR_TUNABLE(vr_grenade_catch_radius, "15") // cm round the palm an empty hand, not striking, catches a grenade in flight in (grip held or closing; QC vr_grenade.qc)
QVR_TUNABLE(vr_grenade_catch_window, "0.15") // s an open palm holds a grenade that flies into it for the grip to close on it (else it drops from the hand)
QVR_TUNABLE(vr_grenade_shoot_pad, "2") // units a grenade's shot box reaches beyond its model's half size (0: the model's box as it is)
QVR_TUNABLE(vr_grenade_melee_speed, "20") // m/s a punch, a gun's swing, a pommel or a butt must go at to set a grenade off (slower: it bats it)
QVR_TUNABLE(vr_grenade_melee_speed_weapon, "34") // m/s for a blade's or a head's blow (a sword, the axe, the crowbar, a club, a stopped chainsaw: swung faster); a running chainsaw always sets it off
QVR_TUNABLE(vr_grenade_melee_damage, "10") // and the least damage the blow must deal (0: the speed alone)
QVR_TUNABLE(vr_grenade_fuse, "2.5") // s from arming any grenade to its going off: the launcher's, the ogre's, a hand grenade's pin (id's 2.5)

// Combat > Bullet Time
QVR_TUNABLE(vr_bullettime_min, "0.25") // the least meter it starts with (0.01 .. 1)
QVR_TUNABLE(vr_bullettime_fx_desat, "0.7") // ... how much of the colour it takes out (0 .. 1)
QVR_TUNABLE(vr_bullettime_fx_vignette, "0.5") // ... how dark the view's edges (0 .. 1)
QVR_TUNABLE(vr_bullettime_tap_double_window, "0.8") // seconds: a double tap's second tap must come this soon after its first (the volume lifted off the screen between them)
QVR_TUNABLE(vr_bullettime_tap_min_gap, "0.05") // seconds: a double tap's second tap no sooner than this after its first (sooner: a new first tap; an arm wiggled or flicked fast is no double tap)
QVR_TUNABLE(vr_bullettime_tap_double_speed, "0.2") // m/s: a double tap's least speed into the screen, per tap (instead of vr_bullettime_tap_speed)
QVR_TUNABLE(vr_bullettime_tap_speed, "0.5") // m/s: the least speed into the screen (the hands' speed towards each other along its normal: both may move)
QVR_TUNABLE(vr_bullettime_tap_angle, "80") // degrees: how far off straight into the screen the strike may come (a swing across it comes from the side)
QVR_TUNABLE(vr_bullettime_tap_margin, "0.5") // cm round the screen's edges where the strike may land too
QVR_TUNABLE(vr_bullettime_tap_depth, "5") // cm over the screen's face at which the striking volume (the drawn hand's surface, the gun's butt) is on it
QVR_TUNABLE(vr_bullettime_tap_width, "0.95") // the tap zone's width as a share of the screen's (before vr_bullettime_tap_margin) ...
QVR_TUNABLE(vr_bullettime_tap_height, "0.85") // ... and its height
QVR_TUNABLE(vr_bullettime_tap_x, "0") // cm: the tap zone moved along the screen's right ...
QVR_TUNABLE(vr_bullettime_tap_y, "0") // ... its up ...
QVR_TUNABLE(vr_bullettime_tap_z, "-3.5") // ... and out of it (its face: vr_bullettime_tap_depth is measured from there)
QVR_TUNABLE(vr_bullettime_tap_butt_depth, "6") // cm: how far from the gun's rearmost end its butt reaches (the drawn points within it strike)
QVR_TUNABLE(vr_bullettime_tap_stop, "1") // the impact: the speed into the screen must fall to this much of its peak on the screen (a hand passing by doesn't tap); 1: on arrival
QVR_TUNABLE(vr_bullettime_tap_window, "0.5") // seconds after the peak speed the impact may come
QVR_TUNABLE(vr_bullettime_haptic, "1") // the tick in both hands when a tap counts (0 off .. 2)
QVR_TUNABLE(vr_bullettime_tap_glitch, "1") // ... and the gadget's screen glitching for a moment (bands torn sideways, the colours split, static): how hard (0: none .. 2; a double tap's first a little less)
QVR_TUNABLE(vr_bullettime_tap_glitch_time, "0.12") // ... for this many real seconds (the tap that starts or stops it a quarter longer)
QVR_TUNABLE(vr_bullettime_sound_off_max, "1") // real seconds the "off" sound plays at most, then fades out over 0.25 s (it is cut as bullet time starts again; 0: the whole sound)
QVR_TUNABLE(vr_bullettime_trails_strength, "1.25") // how far they bend the view (0 .. 3; 1: up to about the trail's half width)
QVR_TUNABLE(vr_bullettime_trails_life, "2") // real seconds a trail's every point lasts, fading
QVR_TUNABLE(vr_bullettime_trails_length, "15") // metres: the longest a trail is behind its projectile
QVR_TUNABLE(vr_bullettime_trails_width, "8") // cm wide (a bullet's and a nail's; rockets and grenades twice, enemies' balls 1.5 times)
QVR_TUNABLE(vr_bullettime_trails_fade, "1") // real seconds they fade out over after bullet time ends
QVR_TUNABLE(vr_bullettime_sound_on, "items/inv1.wav") // its sounds (empty: none)
QVR_TUNABLE(vr_bullettime_sound_off, "items/inv2.wav")
QVR_TUNABLE(vr_bullettime_sound_denied, "misc/menu2.wav") // pressed with the meter too low or cooling down

// Combat > Burning
QVR_TUNABLE(vr_walltorch_lean, "1") // how far a swung torch's flame leans and trails behind its motion, times the default (0: always straight up)
QVR_TUNABLE(vr_walltorch_flatten, "1") // how much a fast-swung torch's flame flattens and stretches back, times the default (0: never)
QVR_TUNABLE(vr_walltorch_flame_follow, "1") // a taken torch's flame drawn on its stick's head as the stick is finally drawn (a hand's bob, sway and turn's lag; flatfix 2026-12-01); 0 where the game put the stick (before: it lagged behind the drawn torch)
QVR_TUNABLE(vr_walltorch_hand_motion, "3") // strength of hand motion relative to locomotion in the flame's lean/stretch
QVR_TUNABLE(vr_walltorch_motion_smooth, "0.08") // seconds of flame velocity smoothing
QVR_TUNABLE(vr_walltorch_inv_size, "0.15") // fully inverted flame height; clamp 0.05..0.3 keeps it short and visible
QVR_TUNABLE(vr_walltorch_inv_light, "1.3") // a torch held upside down: its light's brightness, times the upright one's
QVR_TUNABLE(vr_walltorch_smoke, "1") // smoke off every lit torch (on its wall, held, lying), times the default (3 puffs a second; 0: none)
QVR_TUNABLE(vr_walltorch_smoke_alpha, "0.45") // how opaque a torch's smoke is (0..1)
QVR_TUNABLE(vr_walltorch_inv_smoke, "2.5") // a torch held upside down smokes this much more
QVR_TUNABLE(vr_burn_damage, "4") // damage a second a fire does, however many flames or hits (0: nothing alive is set on fire)
QVR_TUNABLE(vr_burn_time, "3") // s a monster burns from the last hit that lit it
QVR_TUNABLE(vr_burn_flames, "4") // flames a fire spreads to over the body on its own (1: just the first)
QVR_TUNABLE(vr_burn_flames_max, "12") // most flames on one body: more hits add one each up to this (the damage stays one fire's; 7 before config 89)
QVR_TUNABLE(vr_burn_spread, "0.5") // s between flames spreading
QVR_TUNABLE(vr_burn_flame_size, "0.8") // the first flame's scale (id's small flame, progs/flame2.mdl)
QVR_TUNABLE(vr_burn_flame_small, "0.7") // the other flames' size, times the first's (each a little more or less)
QVR_TUNABLE(vr_burn_flame_tilt, "12") // degrees the other flames lean, at most (upright: 0)
QVR_TUNABLE(vr_burn_corpse_time, "8") // s a corpse burns
QVR_TUNABLE(vr_burn_corpse_damage, "0") // a burning corpse's damage, times a monster's (it gibs at its corpse health; 0: it just burns)
QVR_TUNABLE(vr_burn_lava_player, "3") // s: lava sets you on fire, and you burn on this long after getting out (in it only its own damage; not with the pentagram or the biosuit); 0: not
QVR_TUNABLE(vr_burn_crate_time, "10") // s a crate burns before it breaks (vr_burn_crate_break) or goes out
QVR_TUNABLE(vr_burn_crate_spread, "3") // s a burning crate takes to set the crates touching it on fire (0: fire doesn't spread)
QVR_TUNABLE(vr_burn_crate_gap, "2") // units apart two crates still count as touching
QVR_TUNABLE(vr_burn_crate_flames, "6") // flames a crate's fire spreads to (Most Flames caps it)
QVR_TUNABLE(vr_burn_crate_flame_size, "1.25") // a crate's flames' size, times a body's
QVR_TUNABLE(vr_burn_piece_time, "5") // s a piece burns before it burns away (charred from half of it)
QVR_TUNABLE(vr_burn_piece_gap, "8") // units apart a burning piece and a piece or a crate catch from each other
QVR_TUNABLE(vr_burn_piece_flames, "3") // flames a piece's fire spreads to (Most Flames caps it)
QVR_TUNABLE(vr_burn_piece_flame_size, "0.7") // a piece's flames' size, times a body's
QVR_TUNABLE(vr_burn_nail_reach, "10") // units from a torch's flame a nail must pass to catch fire
QVR_TUNABLE(vr_burn_sound, "0.6") // the volume of the crackle a burning body, crate or piece makes (ambience/fire1.wav looped, heard near; QC vr_burning.qc VR_Burn_Crackle; 0 none)
QVR_TUNABLE(vr_burn_sound_max, "4") // at most this many burning things crackle at once (the rest burn silent till one goes out)
QVR_TUNABLE(vr_burn_self_haptic, "1") // the warnings' strength (the hand buzzing as the flame stays on you; 0: none)
QVR_TUNABLE(vr_burn_drop_time, "1") // s the flame of a torch held upside down must stay on its hand before it is dropped
QVR_TUNABLE(vr_smoulder_burn_time, "4") // s a burnt body smokes on after its flames go out, thinning (it smokes while they burn)

// Combat > Chainsaw Engine
QVR_TUNABLE(vr_chainsaw_smoke, "12") // puffs of exhaust smoke a second (0: none)
QVR_TUNABLE(vr_chainsaw_smoke_alpha, "0.6") // each puff's opacity as it leaves the exhaust (0..1), fading out over 2 s
QVR_TUNABLE(vr_chainsaw_shake, "2.5") // mm the hand holding it shakes, held in one hand (and 0.2 degrees a mm); its chain running 1.6x
QVR_TUNABLE(vr_chainsaw_shake_2h, "1.25") // mm, held in both hands (the other steadying it)
QVR_TUNABLE(vr_chainsaw_shake_ground, "0.85") // m/s of the kicks (20 a second) that rock and walk it about as it lies running (0: none)
QVR_TUNABLE(vr_chainsaw_pull_shake, "3") // mm the chainsaw's hand shakes at the pull (as Shake: 0.2 degrees a mm), dying out (0: none)
QVR_TUNABLE(vr_chainsaw_pull_shake_time, "0.35") // seconds it shakes for
QVR_TUNABLE(vr_chainsaw_pull_smoke, "12") // puffs of exhaust smoke at the pull (as Smoke's; 0: none)
QVR_TUNABLE(vr_chainsaw_pull_sparks, "24") // tiny sparks out of the exhaust at the pull (0: none)
QVR_TUNABLE(vr_chainsaw_cord_hint, "1") // 0: never; 1: until you first pull a cord (remembered by the game, its saves and levels); 2: always

// Combat > Damage and Knockback
QVR_TUNABLE(vr_hit_tolerance_guns, "2") // units the model is grown by for shots and projectiles (nails, rockets, grenades, lasers...)
QVR_TUNABLE(vr_hit_tolerance_grapple, "2") // for the grappling hook
QVR_TUNABLE(vr_hit_melee_scale, "1") // Combat > Hit Detection > Melee Hitbox Size: the melee probe (vr_hit_tolerance_melee) times this, 0.25..4. Not the striking points' own 3 units, not the broad-phase box.
QVR_TUNABLE(vr_hit_tolerance_thrown, "2") // for thrown things (on top of their hit box, vr_throw_hitbox: 6)
QVR_TUNABLE(vr_pain_haptics, "1") // strength of the buzz a hit gives each controller (more the harder and the nearer its side; 0: none)

// Combat > Death Sergeant's Flail
QVR_TUNABLE(vr_flail_mass, "3") // ... its spiked head's mass, kg (its swing's weight; its blows' damage goes by it; 2 before vr_cfg_version 194)
QVR_TUNABLE(vr_flail_damage, "3") // ... its head's blow: this times its mass (kg) times its speed into what it hits beyond vr_flail_min_speed (m/s)
QVR_TUNABLE(vr_flail_min_speed, "3") // ... its head hitting slower than this (m/s) deals nothing (a lazy wave), only knocks
QVR_TUNABLE(vr_flail_max_damage, "100") // ... a blow's damage at most (150 before vr_cfg_version 194) (his 100, 120 before vr_cfg_version 202)
QVR_TUNABLE(vr_flail_min_damage, "10") // ... and at least, a blow faster than vr_flail_min_speed (the author's note vrfiringrange_2026-10-23_17-33-56)
QVR_TUNABLE(vr_flail_max_speed, "12") // ... its head never faster than this, m/s (vr_box3d_flail.cpp; was a fixed 40: whirled up without end) (his 12, 16 before vr_cfg_version 202)
QVR_TUNABLE(vr_flail_drag, "0.6") // ... the air slowing its head (Box3D's linear damping, a second's share; its spin 1 + 4x it; was 0.05): whirling it takes work
QVR_TUNABLE(vr_flail_2h, "1.3") // ... held in both hands (the other on its handle): its blows this many times harder
QVR_TUNABLE(vr_flail_rattle, "0.7") // ... its chain's rattle (AD's gibs/gibchain.wav) as its head swings fast and strikes: its volume (0 none)
QVR_TUNABLE(vr_flail_inertia, "0.2") // ... its head carried along by the player's own movement (the stick's walk and turn, a teleport, a push, a lift: vr_box3d_flail.cpp carryWithPlayer): this share of his body's speeding up and slowing down still swings it (0 none, 1 all: a hard stop flings it on)

// Combat > Enemy Melee
QVR_TUNABLE(vr_enemy_melee_arc_angle, "65") // Combat > Enemy Melee > Arc Angle: the arc's half-angle (degrees each side of the monster's facing) for a grunt-sized monster (24 units wide: a knight, a death knight, a rottweiler)
QVR_TUNABLE(vr_enemy_melee_arc_wide, "20") // Combat > Enemy Melee > Wide Swings: degrees more each side for sweeping blows (an ogre's chainsaw sweep, a shambler's or minotaur's claw)
QVR_TUNABLE(vr_enemy_melee_arc_size, "0.1") // Combat > Enemy Melee > Arc Growth with Size: share more Arc Angle per grunt width more of the monster's width (an ogre 40 units: 65 x 1.067 = 69 deg; a shambler 64: 76 deg); 0: the same for all (fight.qc VR_MeleeArc_Angle)
QVR_TUNABLE(vr_enemy_melee_reach_size, "0.1") // Combat > Enemy Melee > Reach Growth with Size: share more reach (Quake's own: 60 a knight's sword, 100 an ogre's chainsaw) per grunt width more (an ogre: 107, a shambler 117); 0: Quake's for all (fight.qc VR_MeleeReach)
QVR_TUNABLE(vr_enemy_melee_turn, "6") // Combat > Enemy Melee > Swing Turn: degrees a frame (10 a second) a monster turns after you while swinging (its own speed if lower; 0: its own speed)
QVR_TUNABLE(vr_enemy_melee_kind_shove, "0.923") // Combat > Enemy Melee > Shove Cone: a shove's cone as a share of the melee arc (grunts, enforcers, vores; 0.923: its old 60 deg at the default 65 arc; fight.qc VR_MeleeArc_ShoveAngle)
QVR_TUNABLE(vr_enemy_aim_angle, "20") // Combat > Enemy Melee > Aim Cone: degrees each side of its facing a shot may bend toward you (hitscan and fast shots; lobbed and slow ones times vr_enemy_aim_wide)
QVR_TUNABLE(vr_enemy_aim_fire, "40") // Combat > Enemy Melee > Fire Cone: degrees each side of its facing you must be inside for it to shoot at once (else it waits, turning; times the kind's multiplier too)
QVR_TUNABLE(vr_enemy_aim_delay, "0.3") // Combat > Enemy Melee > Max Delay: seconds a shot waits at most with you outside its fire cone (turning after you meanwhile), then fires clamped; 0: no wait

// Body > Player Footsteps (vr_playersteps.cpp)
QVR_TUNABLE(vr_footstep_player_volume, "0.85") // all the steps on the drawn feet, times this
QVR_TUNABLE(vr_footstep_player_walk_vol, "0.075") // a step's volume at the walking speed or slower
QVR_TUNABLE(vr_footstep_player_run_vol, "0.35") // ... at the running speed or faster
QVR_TUNABLE(vr_footstep_player_walk_speed, "60") // units/s: a step this slow or slower has the walking volume
QVR_TUNABLE(vr_footstep_player_run_speed, "320") // units/s: this fast or faster the running volume
QVR_TUNABLE(vr_footstep_player_curve, "1.4") // how the volume rises from walk to run: 1 evenly, higher staying quiet longer
QVR_TUNABLE(vr_footstep_player_adjust_vol, "0.15") // the body's small adjustments (standing steps, slow room moves), this volume (0: silent)
QVR_TUNABLE(vr_footstep_player_adjust_gap, "0.6") // s: at most one adjustment's sound in this long
QVR_TUNABLE(vr_footstep_player_room_speed, "60") // units/s: the walk's steps with the stick still (moving in the room) slower than this are adjustments
QVR_TUNABLE(vr_footstep_crawl_vol, "0.3") // crawl2: lying down and moving, no steps: a soft slide on each limb's push, this volume (0: silent)
QVR_TUNABLE(vr_footstep_crawl_phase, "30") // ... this far into the push (degrees of the crawl's cycle after a leg is drawn up / a hand reaches)

// Combat > Enemy Footsteps (vr_footsteps.cpp)
QVR_TUNABLE(vr_footstep_volume, "1") // all of them, times this (0: none)
QVR_TUNABLE(vr_footstep_walk_speed, "30") // units/s: a pace this slow or slower is a walk's volume and carry
QVR_TUNABLE(vr_footstep_run_speed, "150") // units/s: this fast or faster a run's
QVR_TUNABLE(vr_footstep_walk_vol, "0.25") // a walking step's volume (times its kind's weight)
QVR_TUNABLE(vr_footstep_run_vol, "0.6") // a running step's volume
QVR_TUNABLE(vr_footstep_walk_atten, "1.6") // how fast a walking step dies with distance (Quake's ATTN_NORM is 1)
QVR_TUNABLE(vr_footstep_run_atten, "1") // a running step's
QVR_TUNABLE(vr_footstep_min_speed, "6") // units/s: slower is no step (a shift of weight on the spot)
QVR_TUNABLE(vr_footstep_heavy_volume, "1") // the heavy feet (ogres, fiends, shamblers), times this as well
QVR_TUNABLE(vr_footstep_heavy_speed, "1.25") // their playback rate, times this: pitch and length together (on each kind's own pitch and the jitter)
QVR_TUNABLE(vr_footstep_heavy_carry, "0.6") // their distance counted times this: heard from further, over nearer boots
QVR_TUNABLE(vr_footstep_nearest, "6") // only the nearest this many of those moving are heard (0-16)
QVR_TUNABLE(vr_footstep_range, "1000") // units from a player: farther isn't heard or counted
QVR_TUNABLE(vr_footstep_rate, "14") // steps a second at most, all together
QVR_TUNABLE(vr_footstep_log, "0") // 1: a console line a step (the pace, volume, its error against the drawn contact)

// Combat > Enemy Shoves
QVR_TUNABLE(vr_enemy_shove_parry_reduction, "0.75") // share of a shove's push a parry takes off (0: none, 1: all; was vr_enemy_shove_parried, the share left)
QVR_TUNABLE(vr_enemy_shove_enforcer_damage, "1.5") // an enforcer's shove's damage, times vr_enemy_shove_damage
QVR_TUNABLE(vr_enemy_shove_enforcer_distance, "1.5") // an enforcer's shove's push, times vr_enemy_shove_distance
QVR_TUNABLE(vr_enemy_shove_vore_damage, "2") // a vore's shove's damage, times vr_enemy_shove_damage
QVR_TUNABLE(vr_enemy_shove_vore_distance, "2") // a vore's shove's push, times vr_enemy_shove_distance (harder than anyone's)
QVR_TUNABLE(vr_agrunt_shove_close, "24") // a gun-holding armed humanoid, you this many units beyond its shove's reach (vr_enemy_shove_range) or nearer: it steps in and shoves (its shove ready) instead of backing off; 0 it always backs off (as before; QC vr_armedgrunt.qc VR_AG_ShoveCloseIn)
QVR_TUNABLE(vr_agrunt_armor_crack_volume, "2.5") // an armour plate's crack as it breaks (vr_agarmor.qc; 0..4, over 1 louder than full)
QVR_TUNABLE(vr_agarmor_player_helmet_thick, "0.25") // the player's helmet's thickness (units; helmetFitted, fitted round his drawn head; the armed humanoids' helmets keep vr_agarmor_helmet_thick). Thinner than theirs, his ask (helmfit2): it only moves the outside, the inside stays vr_agarmor_helmet_gap off the head
QVR_TUNABLE(vr_agrunt_armor_crack_attn, "0.5") // and how fast it fades with distance (1: as other sounds; 0: everywhere)

// Combat > Enemy Weapons
QVR_TUNABLE(vr_chainsaw_fuel_use, "5") // fuel (percent of a tank) a second the chain uses, the trigger held
QVR_TUNABLE(vr_chainsaw_idle_fuel_use, "0.5") // and the engine idling
QVR_TUNABLE(vr_chainsaw_overlap, "6") // cm the running chain's bar may sink into a monster's model (vr_modelcollide.cpp)
QVR_TUNABLE(vr_chainsaw_start_chance, "0.5") // the chance a good pull of the cord starts the engine
QVR_TUNABLE(vr_chainsaw_fail_pulls_min, "1") // the first good pulls of a start that always fail: at least this many,
QVR_TUNABLE(vr_chainsaw_fail_pulls_max, "2") // up to this many (drawn at random each start); then Start Chance
QVR_TUNABLE(vr_chainsaw_pull_distance, "30") // cm the cord must be pulled out for a pull (vr_chainsaw.cpp)
QVR_TUNABLE(vr_chainsaw_pull_speed, "1.2") // m/s the hand must pull it at, there
QVR_TUNABLE(vr_chainsaw_drop_fuel_min, "40") // an ogre's dropped chainsaw has this much fuel (percent of a tank) or more, up to a full tank
QVR_TUNABLE(vr_enemy_weapon_drop_max, "48") // most single-use enemy weapons lying about (grunts' burst rifles, enforcers' laser rifles, ogres' chainsaws): past it the oldest fades away (not one in a hand, pulled or in flight); 0: no limit
QVR_TUNABLE(vr_chainsaw_drop_run, "3") // seconds a running chainsaw dropped or thrown runs on (QC VR_Saw_PropRuns); taken back meanwhile, still running. 0: it stops at once
QVR_TUNABLE(vr_gruntgun_ammo, "30") // the rounds a grunt's dropped burst rifle holds (its own: never refilled; a multiple of 3)
QVR_TUNABLE(vr_grunt_burst_damage, "5") // a grunt's burst: each round's damage to what it hits (id's shotgun: 4 pellets of 4)
QVR_TUNABLE(vr_enfrifle_speed, "2484") // Speed of a dropped Enforcer rifle's lasers in units per second.
QVR_TUNABLE(vr_enforcer_laser_speed, "828") // Speed of Enforcer lasers in units per second. Also applies to armed humanoids and the morph.
QVR_TUNABLE(vr_adknight_bolt_scale, "1.38") // Multiplies the Arcane Dimensions crossbow knight's skill-based bolt speed (700 u/s on normal).
QVR_TUNABLE(vr_enfrifle_ammo, "20") // the shots an enforcer's dropped rifle holds (its own: never refilled)
QVR_TUNABLE(vr_enemygun_spent_volume, "0.5") // the volume of the corpses' crackle (misc/power.wav) as it starts (0: silent)

// Combat > Holding Enemies
QVR_TUNABLE(vr_foegrab_drag_speed, "300") // units/s: at most this fast
QVR_TUNABLE(vr_foegrab_strength_small, "0.85") // one hand's hold on a small enemy (grunt, enforcer, zombie, knight, mummy...)
QVR_TUNABLE(vr_foegrab_strength_medium, "0.25") // on a big one (fiend, ogre)
QVR_TUNABLE(vr_foegrab_strength_large, "0.04") // on a huge one (shambler, vore and bigger)
QVR_TUNABLE(vr_foegrab_mass_light, "100") // kg (a grunt 80, an enforcer 100, a fiend or an ogre 250, a shambler 600)
QVR_TUNABLE(vr_foegrab_mass_heavy, "650") // kg
QVR_TUNABLE(vr_foegrab_shove_resist, "0.9") // share of the shove's push the hold takes off (times the hold)
QVR_TUNABLE(vr_foegrab_throw_twist, "130") // degrees/s: the hands' turn of the enemy (over, about a level axis through its middle) that throws
QVR_TUNABLE(vr_foegrab_throw_speed, "3") // m/s: and the hands' mean speed then, at least
QVR_TUNABLE(vr_foegrab_throw_hurt, "0.4") // the "when hurt" enemies are thrown below this share of their full health, never above
QVR_TUNABLE(vr_foegrab_throw_mass_always, "140") // kg, by mass: this light or lighter always (a mummy 140)
QVR_TUNABLE(vr_foegrab_throw_mass_hurt, "300") // kg: this light or lighter only when hurt; heavier never (a vore, an overlord never)
QVR_TUNABLE(vr_foegrab_throw_push, "220") // units/s: the thrown enemy's launch along the throw (times vr_knockdown_push)
QVR_TUNABLE(vr_foegrab_throw_lift, "120") // units/s: and up
QVR_TUNABLE(vr_foegrab_throw_topple, "180") // degrees/s: the thrown ragdoll turned over about its feet towards the throw, a sweep (push and lift shared by height); 0: pushed whole, as a shove's
QVR_TUNABLE(vr_foegrab_throw_grunt, "0.75") // volume (0..1) of the player's grunt as his two-hand throw throws an enemy down (which: _grunt_sound); 0 off
QVR_TUNABLE(vr_foegrab_throw_feet_speed, "20") // units/s: its feet swept back against the throw as it topples (the turn faster, about a pivot raised to match: it spins in place); 0: its feet held still 0.5 s
QVR_TUNABLE(vr_foegrab_throw_spin, "0.5") // share of the hands' twist of it about the vertical it spins on with (at most 720 degrees/s)
QVR_TUNABLE(vr_foegrab_throw_hold_strength, "0.3") // the most each hand pulls the thrown ragdoll's limb with, a share of its weight (two at 0.3: they drag it, lowered to it, but never hold it up)
QVR_TUNABLE(vr_foegrab_throw_hold_hertz, "4") // Hz: how quickly the held limb follows the hand (its spring's rate, critically damped)
QVR_TUNABLE(vr_foegrab_lift_strength, "1.2") // the most each hand holds the lifted ragdoll with, a share of its weight (two at 1.2 carry it, flailing, a hand on a forearm: 0.75 let an enforcer sag to the floor)
QVR_TUNABLE(vr_foegrab_lift_up, "160") // units/s: it leaves the floor this fast up as it is lifted
QVR_TUNABLE(vr_foegrab_free_push, "0.15") // metres: breaking free it pushes you back this far, a smooth slide, less than a shove (0: not at all)
QVR_TUNABLE(vr_foegrab_leggrab_heavy, "100") // kg: a humanoid heavier than this needs a faster pull and lift, times the cube root of its mass over this (a grunt 80, an enforcer 100, a death knight 150); 0: all alike
QVR_TUNABLE(vr_foegrab_legpull_speed, "1.2") // m/s: the hands' mean speed towards you (level) that pulls its legs out
QVR_TUNABLE(vr_foegrab_legpull_distance, "8") // cm: and how far they have come towards you in that pull
QVR_TUNABLE(vr_foegrab_legpull_topple, "200") // deg/s: pulled out, its body turns over about its feet away from you this fast (its top's speed)
QVR_TUNABLE(vr_foegrab_legpull_feet, "60") // units/s: its feet slide towards you this fast as it topples
QVR_TUNABLE(vr_foegrab_legpull_drag_strength, "1.5") // pulled down and lying, the most the hands still holding its legs drag it with in all, a share of its weight shared by them (one hand alone drags it too): Pull Hold Strength's soft hold firms up to this over the half second after its fall (two hands at 0.1 or 0.3 each, it lay still, its weight on the floor holding it more than their pull; by both legs 1 in all drags it, by one about 1.5; run from it and the holds still let go)
QVR_TUNABLE(vr_foegrab_legpull_hold_strength, "0.1") // pulled down, the most each hand still holding its legs pulls them with, a share of its weight (softer than a throw's hold, vr_foegrab_throw_hold_strength: held hard, its shins pinned, it pivoted on them and fell the wrong way; Hold On After a Throw off: let go)
QVR_TUNABLE(vr_foegrab_leglift_speed, "1") // m/s: the hands' mean speed up (within 45 degrees of straight up) that lifts it by the legs (you within Lift Reach)
QVR_TUNABLE(vr_foegrab_leglift_topple, "220") // deg/s: lifted by the legs, its body swings over head down this fast (away from you)
QVR_TUNABLE(vr_foegrab_necksnap_volume, "1") // the crack's volume (0 silent; up to 2: the layers in your hands louder too)
QVR_TUNABLE(vr_foegrab_necksnap_strength, "1.25") // the most each hand holds the limp body with afterwards, a share of its weight (above 0.5 two hands carry it)
QVR_TUNABLE(vr_foegrab_necksnap_hertz, "24") // Hz: how stiffly its head follows the hands afterwards (the hold's spring: the light head bears the body's weight, it sags less the stiffer)
QVR_TUNABLE(vr_foegrab_necksnap_cone, "120") // degrees: a snapped neck's swing limit (a living neck's: the rig's, 45 for the grunt; past about 120 the head sinks into its chest, which it never meets)
QVR_TUNABLE(vr_foegrab_necksnap_twist, "140") // degrees: a snapped neck's twist limit either way (a living neck's: 50 for the grunt)
QVR_TUNABLE(vr_foegrab_necksnap_friction, "0.1") // a snapped neck's joint friction, a share of the body's (no spring: nothing holds the head up)
QVR_TUNABLE(vr_foegrab_necksnap_tough, "0.25") // a tough one's (its monster group's Neck Snap Kills off: the Mini Bosses) neck holds: the twist deals this share of its full health (QC VR_FoeGrab_NeckSnap)
QVR_TUNABLE(vr_foegrab_rip_yank, "3.5") // m/s, real: one hand's yank tears the limb it holds off (vr_foegrab_rip), away from its joint, averaged over vr_foegrab_rip_time (a judo throw's pull 3)
QVR_TUNABLE(vr_foegrab_rip_apart, "1.6") // m/s, real: with the other hand on another part of it, how fast the two hands must part, averaged over vr_foegrab_rip_time
QVR_TUNABLE(vr_foegrab_rip_time, "0.12") // s, real: the pull that tears a limb off is measured over this long, not one frame
QVR_TUNABLE(vr_foegrab_rip_stretch, "4") // cm: and the hand (two hands: both together) must be this far off the limb it holds: the limb taut, its body not just coming along
QVR_TUNABLE(vr_foegrab_raggrab_hold, "1.2") // a limb grab's (vr_foegrab_ragdoll): the most each hand holds it with, a share of its weight, divided by its group's Limb Grab Weight (two at 1.2 lift a grunt)
QVR_TUNABLE(vr_foegrab_raggrab_hertz, "16") // Hz: how quickly the held limb follows the hand (its spring's rate; 8 let a two-hand lift sag 14 units under the hands)
QVR_TUNABLE(vr_foegrab_raggrab_pin, "0.35") // held by a limb, standing: what holds its pelvis up and in place (its stagger's pin), this share of its own, times 0.5 + its group's Balance (at most all): a yank overpowers it
QVR_TUNABLE(vr_foegrab_raggrab_lean, "0.7") // held by a limb, standing, it goes over leaning this share of a stagger's limit (vr_ragdoll_active_stagger_lean), times 0.4 + its group's Balance (at most all)
QVR_TUNABLE(vr_foegrab_raggrab_give, "0.1") // how readily its feet follow your pull while held (its stance's give: its mass over this N for each m/s), divided by its group's Weight
QVR_TUNABLE(vr_foegrab_raggrab_weak, "1") // m/s: let go of moving slower than this (times its group's Recover), it recovers at once
QVR_TUNABLE(vr_foegrab_raggrab_topple, "2.5") // m/s: let go of moving faster than this (times its group's Recover), it goes over; between, a shove's stagger
QVR_TUNABLE(vr_foegrab_raggrab_quick, "0.25") // s: let go of gently, back into its animation this soon
QVR_TUNABLE(vr_foegrab_raggrab_push, "0.5") // let go of moving, its stagger's push per m/s (a fresh two-hand shove's 1), divided by its group's Weight
QVR_TUNABLE(vr_foegrab_raggrab_free, "4") // s: held by a limb (standing or down) it breaks free after this, times its group's Break Free
QVR_TUNABLE(vr_foegrab_raggrab_yank, "0.25") // m: the hand that holds a standing one's leg gone this far from where it took it, times its group's Limb Grab Weight as it is now (hurt and in pain: less; at least 0.6, at most 6), takes it off its feet
QVR_TUNABLE(vr_foegrab_raggrab_firm, "2.2") // held by a limb, standing: a group heavier than this Limb Grab Weight (as it is now: hurt and in pain it is lighter) stands firm against the hand: its footing stiffer, a held leg not lifted off the floor (a death knight's 2.2: it and lighter ones as before)
QVR_TUNABLE(vr_foegrab_raggrab_firm_gain, "6") // how much stiffer: 1 + this times the excess weight squared (a healthy mini boss, 3.5: 11 times; an ogre, 2.6: twice)
QVR_TUNABLE(vr_foegrab_slip_lean, "0.6") // a limb grab slipped out of the hands (vr_foegrab_slip): leaning past this share of a stagger's limit (vr_ragdoll_active_stagger_lean), times 0.4 + its group's Balance (at most all), it goes over; under it, it recovers and fights on
QVR_TUNABLE(vr_foegrab_shove_tell, "1.25") // a held enemy's shove-off (vr_foegrab_shoveoff): its wind-up, the tell, is the Shove pose's times this (0.18 s by the unarmed and difficulty multipliers)
QVR_TUNABLE(vr_foegrab_shove_body, "1") // its whole body with the shove, times this: drawn back, coiled and leaning away through the wind-up, set there, then thrown in and leaning in with the push (0: its arms and its keys' torso only, as before foeshove5)
QVR_TUNABLE(vr_foegrab_shove_push, "0.5") // m: its push lands: every hand holding it loses it and each holder slides back this far (the body, never the view's turn)
QVR_TUNABLE(vr_foegrab_shove_lean, "1.3") // too steep to push from: leaning past this many times the lean it goes over at (an armed kind reads near 1 standing held) its wind-up waits until it stands straighter
QVR_TUNABLE(vr_foegrab_shove_yank, "1.8") // m/s: a hard yank that staggers it: the HAND holding it moving this fast (its speed evened over a tenth of a second: a tremble or a to-and-fro is none), times its group's Recover: no shove, a wind-up is called off, its time starts again
QVR_TUNABLE(vr_foegrab_raggrab_reach, "0.3") // held by a limb, its steps go after its body's sway this share of what a free body's would (the hand takes its momentum; at 1 a grunt in a still hand stepped after every sway and walked itself over in 2.5 s)
QVR_TUNABLE(vr_foegrab_raggrab_pulled, "0.3") // m: the hand gone this far from where it took the limb has led it off its place: from then its steps go after its own sway in full again (a pulled grunt walks itself over within about 2 s, as it always did)
QVR_TUNABLE(vr_foegrab_raggrab_pull, "0.25") // m: a firm pull takes a standing held one off its feet at once: the hand gone this far on in one go (level or down) at vr_foegrab_raggrab_pull_speed or faster, times its kind's footing as it is now (its group's Limb Grab Weight times 0.4 + its Balance: a grunt's 1, an enforcer's 1.2, a knight's 1.9, an ogre's 3.5); 0: never
QVR_TUNABLE(vr_foegrab_raggrab_pull_speed, "1.2") // m/s: ...and the hand at least this fast all that way (its speed evened over a tenth of a second), times the same footing: a still, trembling or struggling hand and a slow lead are no pull

// Combat > Holding Enemies - Struggle
QVR_TUNABLE(vr_struggle_pry, "1") // a hold its free hands reach (its head, an arm): they grab at the holding hand and tug (0..2)
QVR_TUNABLE(vr_struggle_crunch, "1") // lifted by the legs: it bends up at the waist, reaching for you (0..2)
QVR_TUNABLE(vr_struggle_claw, "1") // held by the legs on the floor: it turns belly down and claws ahead (0..2)
QVR_TUNABLE(vr_struggle_brace, "1") // dragged by an arm or the head: its legs stiffen, heels dug in (0..2)
QVR_TUNABLE(vr_struggle_grip_guard, "6") // units: a held point this far from the hand (the hold lagging) eases the struggle, to a quarter at 2.5 times it (0: never)
QVR_TUNABLE(vr_struggle_voice, "1") // its own pain, grunt, sight and idle sounds while it struggles: their volume (0..2; 0 silent), quieter as it weakens
QVR_TUNABLE(vr_struggle_voice_gap, "1.8") // s: about this between its cries at full effort (longer as it tires)

// Combat > Knockdowns
QVR_TUNABLE(vr_knockdown_damage, "2") // staggerbal 5: 3 before (his playtest: "too much trouble recovering"); the chance times 1 + this times the share of its health it has lost
QVR_TUNABLE(vr_knockdown_bash, "1") // and this for a weapon's bash (0: only open-palm shoves)
QVR_TUNABLE(vr_knockdown_stamina, "1") // how much low stamina cuts the chance: times 1 - this x the share spent (0: no effect)
QVR_TUNABLE(vr_knockdown_surprise_angle, "70") // degrees: a shove's way within this of where the monster faces is one from behind (0: only an unaware one is surprised)
QVR_TUNABLE(vr_hit_stagger_chance, "1") // every hit's chance times this (testing: 100, every hit past the least impact)
QVR_TUNABLE(vr_hit_stagger_min, "0.5") // impact (1: the reference throw or blow) under this never unbalances; from it to 1 the chance rises 0 .. 1
QVR_TUNABLE(vr_hit_stagger_head, "1.5") // a melee blow to the head (fist or weapon): impact times this
QVR_TUNABLE(vr_hit_stagger_resist, "0.75") // big monsters resist: the chance times (30 / its full health) ^ this, above 30 health (0: none; shambler 0.1, ogre 0.24)
QVR_TUNABLE(vr_hit_stagger_cooldown, "4") // s after an unbalancing hit before another hit can unbalance it (no stunlock)
QVR_TUNABLE(vr_ragimpact_damage, "0.08") // damage per kg m/s past the least speed (mass behind the part x (its speed - Least Speed))
QVR_TUNABLE(vr_ragimpact_mult, "1.25") // a ragdoll's (knocked down or dead) strike on a wall, the floor or a prop: its damage and its head's or limb's wear (pops) times this (not a landing's crush)
QVR_TUNABLE(vr_ragimpact_min_speed, "2.5") // m/s: slower strikes do nothing
QVR_TUNABLE(vr_ragimpact_held_speed, "1") // m/s: a part your hand holds counts from this speed (the hand slows as it drives a body: 2-4 m/s slams)
QVR_TUNABLE(vr_ragimpact_dent, "2") // a strike dealing this much damage or more dents and wounds the part where it struck, as a blunt melee blow does (a head slammed into a wall: its face dented); 0: never
QVR_TUNABLE(vr_ragimpact_drag_speed, "1.2") // m/s: a body a hand holds strikes nothing unless a hand holding it swung this fast (its own move, not your walk) within 0.4 s: dragged along by the stick it bumps the floor and walls unhurt; a slam hurts (0: every strike counts, as before)
QVR_TUNABLE(vr_ragimpact_head, "1.5") // a strike on the head deals this much more
QVR_TUNABLE(vr_ragimpact_piece_hp, "0.65") // a head's or limb's own health, times its corpse health (vr_corpse_health_<monster>): worn past it, it pops
QVR_TUNABLE(vr_ragimpact_curve, "1.5") // damage vs speed past the least: 1 linear, 2 quadratic, 0.5 square root (pivots at vr_ragimpact_curve_ref: every curve deals the same there)
QVR_TUNABLE(vr_ragimpact_curve_ref, "4") // m/s past the least speed where every curve deals the same (slower: a steeper curve less, faster: more)
QVR_TUNABLE(vr_ragimpact_max, "40") // most damage one strike (or a landing's crush) deals, after the head's and limbs' multipliers (0: no cap)
QVR_TUNABLE(vr_ragimpact_limb, "1") // a strike on an arm or a leg deals this much more (the torso 1, the head vr_ragimpact_head)
QVR_TUNABLE(vr_ragsmash_min_speed, "0") // m/s: a strike sounds and bleeds (vr_ragsmash) only this fast or faster, besides hurting (the impacts' own threshold); 0: every strike that hurts
QVR_TUNABLE(vr_ragsmash_full_speed, "4") // m/s past the impacts' least speed: a strike this hard sounds full and deepest and bleeds its most (softer ones less, from a quarter)
QVR_TUNABLE(vr_ragsmash_volume, "1.35") // the smash sound's volume, times (0: silent; blood still; over full volume past 1: his note 2026-11-01, 30-40% louder)
QVR_TUNABLE(vr_ragsmash_decal_size, "1") // the smash blood's size, times (1: 18..40 units across by the strike, then the gore's size; 0: none)
QVR_TUNABLE(vr_ragsmash_cooldown, "0.25") // s: one body sounds and bleeds at most this often (a body sliding or bouncing along a wall: no machine gun)
QVR_TUNABLE(vr_ragimpact_wear, "1") // a head's or limb's wear from a strike: its damage times this (higher: pops sooner; 0: impacts never pop pieces)
QVR_TUNABLE(vr_ragimpact_crush, "1.5") // landing on a living monster (standing, staggering or down as a ragdoll) from a height crushes the part under your feet, times this (0: off)
QVR_TUNABLE(vr_ragimpact_crush_wear, "0.5") // share of a head's or limb's own health a landing at the least speed wears (a jump from the same level: ~0.55, the second pops it), rising to all of it at vr_ragimpact_crush_pop (0: landings wear nothing)
QVR_TUNABLE(vr_ragimpact_crush_pop, "380") // units/s: a landing this fast pops the head or limb under your feet at once (a drop of about 2 heights onto a body lying down: ~90 units to it)
QVR_TUNABLE(vr_ragimpact_crush_big, "200") // kg: a monster heavier (ogre, fiend, vore, shambler) is only hurt by landings: its head and limbs never worn (0: none counts as big)
QVR_TUNABLE(vr_ragimpact_crush_big_max, "0.25") // most of a big one's full health one landing takes (0: no cap)
QVR_TUNABLE(vr_ragimpact_stomp_speed, "400") // units/s: the least landing speed that knocks a standing one down (about a 115-unit drop)
QVR_TUNABLE(vr_ragimpact_stomp_heavy, "120") // kg: a monster heavier needs a faster landing, the least speed times the cube root of its mass over this (ogre, fiend, vore 250 kg: ~180-unit drop; shambler 600: ~315); 0: all alike
QVR_TUNABLE(vr_ragimpact_stomp_bounce, "200") // units/s up: you bounce off the one you knocked down (0: you drop through as it falls)
QVR_TUNABLE(vr_knockdown_search, "48") // how far (units) from the body it looks for room to stand
QVR_TUNABLE(vr_knockdown_water_search, "256") // ... a knockdown swimming in water, slime or lava: how far it looks for a floor where its head is out to paddle to (shallows, the bank: box3d livingSwim); it gets up within vr_knockdown_search of where it floats
QVR_TUNABLE(vr_knockdown_water_climb, "48") // ... getting up in a liquid: how far (units) over its pelvis the floor it gets up onto may be (higher: carried down there, it swims up first or gets up where it floats)
QVR_TUNABLE(vr_knockdown_water_giveup, "3") // ... none found for this long (s) after its time to get up: it gets up where it floats, a walking monster again (and sinks); 0: never
QVR_TUNABLE(vr_legsweep_min_length, "35") // cm: the least length of a staff-like thing (its drawn shape along its long axis: vr_legsweep_table; the nailgun 47, a brick 20)
QVR_TUNABLE(vr_legsweep_min_slender, "2") // the least slenderness of a staff-like thing: its length over its typical cross-section (a weapon: the median of its drawn slices, so a gun is measured by its barrel, not its grip; a prop: its box. A crate about 1, a brick 2, the lightning gun 2.6)
QVR_TUNABLE(vr_legsweep_speed, "3.25") // m/s: the least level speed of the part that meets the legs, swung (its move in your own frame: walking or turning with it held still is none), held over its stroke (0.08 s) (a heavier humanoid needs more: vr_legsweep_heavy)
QVR_TUNABLE(vr_legsweep_heavy, "100") // kg: a humanoid heavier than this needs a faster sweep, the least speed times the cube root of its mass over this; 0: all alike
QVR_TUNABLE(vr_legsweep_damage, "5") // the damage a sweep deals once it is down
QVR_TUNABLE(vr_legsweep_topple, "200") // deg/s: how fast its body turns over about its feet, against the sweep (its top's speed)
QVR_TUNABLE(vr_legsweep_feet, "0.5") // its feet slide along the sweep at this share of the sweep's speed
QVR_TUNABLE(vr_legsweep_align, "45") // degrees: a sweep within this of its own facing's axes (forward, back, its sides) falls straight along that axis (from its side: forward or backward, as the swing goes); 0: as swept
QVR_TUNABLE(vr_legsweep_legs, "0.5") // s: swept (or its legs pulled) to fall backward, its legs stay straight this long (its knees do not fold under it, its feet stay where they slid); 0: they give at once
QVR_TUNABLE(vr_knockdown_ledge_drop, "16") // how high (units) a drop must be to count as a ledge (stairs and steps do not)
QVR_TUNABLE(vr_knockdown_ledge_reach, "0.5") // how far ahead a ledge is looked for: times the shove's reckoned travel (the hop and the slide; 1: as far as it goes)
QVR_TUNABLE(vr_knockdown_ledge_margin, "24") // units past that travel (times vr_knockdown_ledge_reach) where a ledge still counts
QVR_TUNABLE(vr_knockdown_wiggle_pause, "0.5") // pause between bursts, seconds; 0 continuous (the default since config 89; 1 before)
QVR_TUNABLE(vr_knockdown_stir, "1") // concussed stirring of a living knockdown lying limp (2026-11-13): now and then a slow head turn, a hand's twitch, an arm or a leg drawn in (vr_box3d_ragdoll.cpp stirPick), each turn times this (0..10; 0 off)
QVR_TUNABLE(vr_knockdown_stir_rate, "12") // how often it stirs: its pauses over this (0.1..12)
QVR_TUNABLE(vr_knockdown_stir_deg, "40") // degrees a move turns its joint at its most (each 0.6..1 of it; a leg 0.7, a hand 0.8 of that), times vr_knockdown_stir (2026-11-13: one 12..32 deg move came at most in a knockdown before)
QVR_TUNABLE(vr_knockdown_stir_time, "0.65") // seconds a move takes, out and back (each 0.7..1.3 of it)
QVR_TUNABLE(vr_knockdown_stir_pause, "0.3") // seconds a joint's moves pause between (each 0.5..1.5 of it), over vr_knockdown_stir_rate
QVR_TUNABLE(vr_knockdown_stir_joints, "2") // joints moving at once (1..4), each its own moves and pauses
QVR_TUNABLE(vr_knockdown_stir_head, "1") // how likely a move is its head's (a weight; 0: never)
QVR_TUNABLE(vr_knockdown_stir_arms, "1") // its arms' and hands' (a weight; 0: never)
QVR_TUNABLE(vr_knockdown_stir_legs, "0.6") // its legs' (a weight; 0: never)
QVR_TUNABLE(vr_knockdown_gun_self_weight, "2") // a living ragdoll's held weapon box off the level (vr_knockdown_gun_level under 2) while its own body pushes on it (a fall onto it, lying on it): weighs this many times vr_knockdown_gun_weight, its wrist welded, held 0.1 s after the last push (0..10; 0: weightless with a free wrist, as before; agrunt 258)
QVR_TUNABLE(vr_knockdown_stir_force, "1") // the moves' drive: its stiffness and how much of a limb's weight it lifts, times this (0..10; under 1 a limb on the floor may lag its turn)

// Combat > Melee
QVR_TUNABLE(vr_quad_melee_damage, "1.1")
QVR_TUNABLE(vr_quad_melee_range, "1")
QVR_TUNABLE(vr_headbutt_damage, "24") // damage at that speed (up to three times it, faster)
QVR_TUNABLE(vr_melee_swish_min, "0.3") // share of the blow's landing speed from which a swing is heard (slower: silent)
QVR_TUNABLE(vr_melee_swish_sub, "0.35") // volume of the loudest swing short of a blow (just under its landing speed; a blow is 1 and more)
QVR_TUNABLE(vr_melee_swish_full, "1.75") // share of the landing speed at which a blow's whoosh is loudest (vr_melee_swish_gain; the author's punches land at 1.4-1.6, his overhead cuts 1.9-2.7)
QVR_TUNABLE(vr_melee_swish_gain, "2") // volume of the fastest blows' whoosh (1: full volume, as a blow's was; up to 4), a little higher too

// Combat > Monster Health
QVR_TUNABLE(vr_monster_health_from, "150") // no cut up to this health (grunts, knights, enforcers, zombies...)
QVR_TUNABLE(vr_monster_health_hp1, "200") // the curve's first point: an ogre's health ...
QVR_TUNABLE(vr_monster_health_cut1, "10") // ... cut this many percent
QVR_TUNABLE(vr_monster_health_hp2, "600") // a shambler's ...
QVR_TUNABLE(vr_monster_health_cut2, "15")
QVR_TUNABLE(vr_monster_health_hp3, "1000") // and from here on ...
QVR_TUNABLE(vr_monster_health_cut3, "20")
QVR_TUNABLE(vr_monster_health_max, "20") // the most the curve cuts (percent)

// Combat > Parry and Bash
QVR_TUNABLE(vr_parry_stagger_frames, "3") // frames of its pain animation a parried monster steps through (0.1 s each), then rocks back and forth over the last two (1..4; 1: its first pain frame held)
QVR_TUNABLE(vr_parry_stagger_sway, "3") // degrees a parried monster's body sways (roll, pitch 0.6 of it) while it is staggered (0..15; 0 none)
QVR_TUNABLE(vr_parry_angle, "40") // degrees the weapon may be off level (tilted up or down) and still parry (the parry stance)
QVR_TUNABLE(vr_parry_reach, "1.5") // metres in front of you a held weapon still parries
QVR_TUNABLE(vr_parry_unarmed_reduction, "0.45") // share of a blow taken off by crossed arms
QVR_TUNABLE(vr_shove_speed, "3.5") // m/s open palms (facing ahead, the arm extending) must be pushed forward to shove
QVR_TUNABLE(vr_bash_damage, "5") // a bash's damage (small: it knocks back and staggers)
QVR_TUNABLE(vr_bash_push, "0.9") // how far a shove or a bash throws what it hits (its push: 520 u/s and a 140 hop, times Knockback; then the hands below)
QVR_TUNABLE(vr_shove_run_carry, "1") // a shove or a bash while you run (40 u/s or more along it): this share of your speed along it carried into it on top of its push (times its group's Shove Push over its weight, at most all of it; not by Knockback): farther and faster, its stagger's travel limit as far as its slide; 0: standing's push alone
QVR_TUNABLE(vr_parry_cooldown, "0.4") // s: a monster's blow parried within this long of its last parried blow is still parried (its damage cut, both pushed apart) but plays no sound or sparks, opens no new counter window and costs no stamina (one parry for a burst of quick hits: the ogre's chainsaw, a knight's swing; 0: every blow a full parry)
QVR_TUNABLE(vr_parry_tool_hand, "0.4") // a parry's strength: bare hands (the arms crossed)
QVR_TUNABLE(vr_parry_tool_weapon, "1") // ... any weapon (a light one: Heft 0)
QVR_TUNABLE(vr_parry_tool_heavy, "1.3") // ... the heaviest weapon (Heft 1; between: by its Heft)
QVR_TUNABLE(vr_parry_grip_2h, "1.5") // ... times this held in two hands (the arms crossed too); one hand 1
QVR_TUNABLE(vr_parry_timed, "1.3") // ... times this well timed: the guard raised at most vr_parry_timed_window s before the blow
QVR_TUNABLE(vr_parry_timed_window, "0.3") // s: the best part of the parry's window, from raising the guard (the parry pose, facing ahead) on
QVR_TUNABLE(vr_parry_block_below, "0.5") // strength over poise under this: blocked only (no stagger, the attack goes on)
QVR_TUNABLE(vr_parry_flinch, "0.3") // s: a flinch (strength over poise from vr_parry_block_below to 1): its pain pose, no ragdoll
QVR_TUNABLE(vr_parry_repeat, "0.7") // each stagger of the same monster within vr_parry_repeat_window s of its last: times this once more (a heavy group, poise over 1: to the power of its poise)
QVR_TUNABLE(vr_parry_repeat_window, "5") // s: ... within this of its last stagger (0: never shorter)
QVR_TUNABLE(vr_counter_window, "1") // s after a parry a counter may land
QVR_TUNABLE(vr_counter_damage, "1.75") // a counter's damage (and a bash's knockback) multiplier (shipped 1.2 before config 89)
QVR_TUNABLE(vr_counter_haptic, "1") // strength of the soft pulses in the hands while the window is open (0: off)
QVR_TUNABLE(vr_dummy_attack_period, "2.5") // s from one of the dummy's blows to the next (its wind-up included)
QVR_TUNABLE(vr_dummy_attack_jitter, "0.4") // s the period varies by at random, either way
QVR_TUNABLE(vr_dummy_attack_reach, "80") // units (origin to origin) within which it strikes; beyond, it waits (a knight's: 60)
QVR_TUNABLE(vr_dummy_attack_damage, "10") // a blow's damage, before a parry (as a monster's blow: armour, god mode and the parry apply)
QVR_TUNABLE(vr_dummy_attack_windup, "0.6") // s of wind-up (the tell: a sound, the rifle raised, a glow) before each blow

// Combat > Ragdoll Triggers
QVR_TUNABLE(vr_kdtrig_cooldown, "4") // s after it gets up before a ragdoll trigger takes it again

// Combat > Ragdoll Triggers - Explosions
QVR_TUNABLE(vr_kdtrig_blast, "0.6") // Explosions: the chance (A nearby explosion (a rocket, a grenade, a barrel, any blast that leaves it alive) throws it down away from the blast's centre (Least Damage: the damage it took, already less with distance).)
QVR_TUNABLE(vr_kdtrig_blast_min, "15") // ... the least damage
QVR_TUNABLE(vr_kdtrig_blast_push, "1.25") // ... its push over (two hands' shove 1)
QVR_TUNABLE(vr_kdtrig_blast_range, "200") // ... units from the blast's centre: none past it, half the chance at it
QVR_TUNABLE(vr_kdtrig_weight, "80") // kg: a monster of resistance 1's weight (a grunt's); each its resistance times this
QVR_TUNABLE(vr_kdtrig_weight_topple, "1.5") // up to this times the thrower's weight it can be toppled (a similar or lighter class)
QVR_TUNABLE(vr_kdtrig_weight_stagger, "3") // up to this times it only staggers (an ogre at a grunt); heavier: nothing
QVR_TUNABLE(vr_kdtrig_bump_stagger, "0.6") // s: the stagger of a heavier one (a parry's, as a ragdoll where it can), pushed back with the strike

// Combat > Ragdoll Triggers - Ledges
QVR_TUNABLE(vr_kdtrig_look, "40") // units past its hull the ground behind it (along the hit) is looked at for stairs and ledges
QVR_TUNABLE(vr_kdtrig_ledge, "0.7") // Ledges: the chance (Struck with a drop of Least Drop or more right behind it (along the hit, room for its body to drop), it is pushed off.)
QVR_TUNABLE(vr_kdtrig_ledge_min, "12") // ... the least damage
QVR_TUNABLE(vr_kdtrig_ledge_push, "1") // ... its push over (two hands' shove 1)
QVR_TUNABLE(vr_kdtrig_ledge_drop, "48") // ... units: a ledge's least drop (less: a step)

// Combat > Ragdoll Triggers - Shotgun Range
QVR_TUNABLE(vr_kdtrig_shotgun, "0.35") // Shotgun Range: the chance (A shotgun or super shotgun blast of yours from close by knocks it over.)
QVR_TUNABLE(vr_kdtrig_shotgun_push, "1") // ... its push over (two hands' shove 1)
QVR_TUNABLE(vr_kdtrig_shotgun_range, "160") // ... units: blasts this close
QVR_TUNABLE(vr_kdtrig_shotgun_pellets, "8") // ... pellets landing for the full chance (a shotgun's 6, a super shotgun's 14; under half of them none)

// Combat > Ragdoll Triggers - Shoulder Charges
QVR_TUNABLE(vr_kdtrig_tackle_push, "1.3") // ... its push over and back (two hands' shove 1; the knock times it) (his 1.3, 1.25 before vr_cfg_version 184)
QVR_TUNABLE(vr_kdtrig_tackle_speed, "0.75") // ... your ground speed for it, a share of the most (sv_maxspeed; reached within 0.25 s before)
QVR_TUNABLE(vr_kdtrig_tackle_weight, "80") // ... kg: your weight for the weight classes
QVR_TUNABLE(vr_kdtrig_tackle_turn, "60") // ... deg: your hands' middle at least this far round from the run as you meet it (seen from your head: side-on, the torso turned; not held) (60, 50 before vr_cfg_version 189)
QVR_TUNABLE(vr_kdtrig_tackle_low, "0.5") // ... units: both hands at least this far below your head (by the body: a bit above the chest counts) (0.5, 5 before vr_cfg_version 189)
QVR_TUNABLE(vr_kdtrig_tackle_reach, "20") // ... units: both hands within this of your head's line (level: close to the body), neither reaching ahead past 0.3 of it
QVR_TUNABLE(vr_kdtrig_tackle_hold, "0.15") // ... s the pose is held running before it counts
QVR_TUNABLE(vr_kdtrig_tackle_stand, "0.75") // ... your head's height at least this share of your standing (calibrated) height: standing tall, not crouched or half crouched (0 any) (his 0.75, 0.8 before vr_cfg_version 191)
QVR_TUNABLE(vr_kdtrig_tackle_head, "5") // ... deg: your head tipped down at least this much (tucked, as the author charges) (5, 7.5 before vr_cfg_version 189)
QVR_TUNABLE(vr_kdtrig_tackle_face, "60") // ... deg: running within this of the way you look (not a sidestep)
QVR_TUNABLE(vr_kdtrig_tackle_leniency, "0.4") // ... 0..1: the pose's thresholds together (0.5 as set; 1 half as strict: least ones halved, most ones and the speed's shortfall doubled; 0 1.5 times as strict) (his 0.4, 0.2 before vr_cfg_version 191, 0.85 before 184)
QVR_TUNABLE(vr_kdtrig_tackle_knock, "148") // ... units a monster of your weight is knocked back, then toppled (a lighter one up to 1.5 times; a heavier class staggers back 0.6 of it) (his 148, 152 before vr_cfg_version 184)
QVR_TUNABLE(vr_kdtrig_tackle_bump, "120") // ... units/s you bounce back off it (his 120, 100 before vr_cfg_version 184)
QVR_TUNABLE(vr_kdtrig_tackle_stamina, "35") // ... stamina a charge that connects costs (0: none; one that misses costs nothing)
QVR_TUNABLE(vr_kdtrig_tackle_contact, "0") // ... units: it connects with your body this near the monster's as the two meet (the engine's narrowed, inset boxes: QC bodygap; 0 touching; plus this frame's run), not before (his 0, 2 before vr_cfg_version 184)
QVR_TUNABLE(vr_kdtrig_tackle_cooldown, "1.5") // ... s before you charge again

// Combat > Ragdoll Triggers - Slopes
QVR_TUNABLE(vr_kdtrig_slope, "0.4") // Slopes: the chance (Standing on a steep slope, hit down it, it topples down the slope.)
QVR_TUNABLE(vr_kdtrig_slope_min, "15") // ... the least damage
QVR_TUNABLE(vr_kdtrig_slope_push, "1") // ... its push over (two hands' shove 1)
QVR_TUNABLE(vr_kdtrig_slope_angle, "18") // ... deg: the slope's least steepness

// Combat > Ragdoll Triggers - Stairs
QVR_TUNABLE(vr_kdtrig_stairs, "0.5") // Stairs: the chance (Struck at the top of steps going down behind it (two or more, the first right behind its feet), it falls down them.)
QVR_TUNABLE(vr_kdtrig_stairs_min, "15") // ... the least damage
QVR_TUNABLE(vr_kdtrig_stairs_push, "1") // ... its push over (two hands' shove 1)

// Combat > Ragdoll Triggers - Strong Blows
QVR_TUNABLE(vr_kdtrig_blow, "0.25") // Strong Blows: the chance (A strong melee blow or a prop you fling knocks it over (up to twice the chance at twice Least Damage: a hard punch is about 30).)
QVR_TUNABLE(vr_kdtrig_blow_min, "30") // ... the least damage
QVR_TUNABLE(vr_kdtrig_blow_push, "1") // ... its push over (two hands' shove 1)
QVR_TUNABLE(vr_kdtrig_blow_blade, "0.4") // ... a blade's edge (axes, swords, the chainsaw): its chance times this; blunt blows (fists, a gun's butt, a hammer, a mace, a pommel, the crowbar, props) 1

// Combat > Ragdoll Triggers - Thrown Bodies
QVR_TUNABLE(vr_kdtrig_thrown, "1") // Thrown Bodies: the chance (A body you throw or swing into a monster knocks it over by weight and momentum.)
QVR_TUNABLE(vr_kdtrig_thrown_push, "2") // ... its push over and back (two hands' shove 1), more with the strike
QVR_TUNABLE(vr_kdtrig_thrown_speed, "160") // ... units/s a body of the monster's own weight topples it at (its momentum over the monster's weight at this: 1); a quarter of it the least that counts
QVR_TUNABLE(vr_kdtrig_thrown_least, "0.05") // ... a weaker strike (that momentum share) does nothing; from it to 1 the topple's chance grows to its full (else a stagger back)
QVR_TUNABLE(vr_kdtrig_thrown_window, "1.5") // ... s after a hand lets go it counts as thrown (held and swung: while a hand swings)
QVR_TUNABLE(vr_ragknock_min_speed, "60") // ... units/s: the meeting parts slower into it (relative to it) only brush it
QVR_TUNABLE(vr_ragknock_body, "0.6") // ... the share of the rest of the body's mass behind its pelvis or chest meeting it
QVR_TUNABLE(vr_ragknock_limb, "0.15") // ... and behind limbs alone meeting it (an arm, a leg: loose joints carry little)
QVR_TUNABLE(vr_ragknock_wait, "0.15") // ... s: one strike a meeting, its hardest within this long of their meeting (a hand or a foot first, the trunk behind); sooner when all of the body is in it or it strikes no longer
QVR_TUNABLE(vr_ragknock_driven, "1.75") // ... a body a stagger's backpedal drives (shoved into it): all of its mass behind the parts, its strike times this
QVR_TUNABLE(vr_ragknock_stagger, "0.35") // ... a strike under this (Thrown Bodies' strike: 1 a body of its weight at Speed) does nothing; from it a stagger
QVR_TUNABLE(vr_ragknock_down, "0.9") // ... from this a toppleable one may go down: half the chance here, growing to its full at Sure (else a stagger)
QVR_TUNABLE(vr_ragknock_sure, "1.5") // ... from this the full chance
QVR_TUNABLE(vr_ragknock_air, "0.6") // ... a monster off the ground: its weight times this for the strike (easier)
QVR_TUNABLE(vr_ragknock_low, "1.6") // ... a low, wide stance (its box's height under Low Ratio times its width: an ogre, a dog, a spider): its weight times this (harder)
QVR_TUNABLE(vr_ragknock_low_ratio, "1.45") // ... height over width under which a stance is low (a grunt 1.75, an ogre 1.38)

// Combat > Ragdoll Triggers - Wounded
QVR_TUNABLE(vr_kdtrig_wounded, "0.25") // Wounded: the chance (Badly hurt, any hit may knock it down.)
QVR_TUNABLE(vr_kdtrig_wounded_min, "5") // ... the least damage
QVR_TUNABLE(vr_kdtrig_wounded_push, "1") // ... its push over (two hands' shove 1)
QVR_TUNABLE(vr_kdtrig_wounded_health, "0.3") // ... its health under this share of its full health

// Combat > Stamina
QVR_TUNABLE(vr_stamina_speed_min, "0.5") // times the most speed with no stamina left (1: no slower)
QVR_TUNABLE(vr_climb_stamina_rate, "5") // with it: stamina a second hanging from one hand
QVR_TUNABLE(vr_climb_stamina_rate_2h, "2") // and from both hands (the two together: less than one hand, the arms share the weight)
QVR_TUNABLE(vr_fatigue_shake_from, "0.4") // the stamina left (0..1) below which they start to shake, more the less is left
QVR_TUNABLE(vr_fatigue_shake_speed, "1") // times the tremor's quickness (5 to 13 Hz)
QVR_TUNABLE(vr_parry_stamina_max, "100") // stamina when rested
QVR_TUNABLE(vr_parry_stamina_cost, "20") // stamina a parry with a weapon in one hand costs
QVR_TUNABLE(vr_parry_stamina_cost_2h, "10") // and with a weapon held in two hands
QVR_TUNABLE(vr_parry_stamina_delay, "2") // s after the last parry before stamina comes back
QVR_TUNABLE(vr_parry_stamina_regen, "25") // stamina a second it then comes back at
QVR_TUNABLE(vr_parry_stamina_warn, "1") // the warning when one more one-handed parry would knock the weapon away, and on the knock: volume of the gasp and strength of the buzz in the hand (0: off)
QVR_TUNABLE(vr_strike_stamina_punch, "6") // stamina a punch costs
QVR_TUNABLE(vr_strike_stamina_cost, "8") // a blow with a weapon held in one hand (a sword, an axe, Mjolnir, a gun; its pommel or butt too)
QVR_TUNABLE(vr_strike_stamina_cost_2h, "12") // and with a weapon held in two hands
QVR_TUNABLE(vr_shove_stamina_cost, "15") // stamina a one-handed shove or bash costs
QVR_TUNABLE(vr_shove_stamina_cost_2h, "20") // and a two-handed one
QVR_TUNABLE(vr_stamina_exhausted_damage, "0.5") // a blow's, a shove's or a bash's damage with no stamina left for it (1: no penalty); with part of its cost left, in between
QVR_TUNABLE(vr_stamina_exhausted_push, "0.5") // a shove's or a bash's knockback and stagger with no stamina left for it (1: no penalty); with part of its cost left, in between

// Combat > Stealth AI
QVR_TUNABLE(vr_stealth_meter_time, "0.5") // s the meter takes to fill: in full light, near, in front, walking
QVR_TUNABLE(vr_stealth_meter_decay, "0.15") // share of the meter lost a second while not seen
QVR_TUNABLE(vr_stealth_glimpse, "0.3") // the meter's share at which the monster turns to look (Alert)
QVR_TUNABLE(vr_stealth_light_dark, "16") // light (128: Quake's full light) at or below which you are not seen
QVR_TUNABLE(vr_stealth_light_bright, "64") // light at or over which you are seen as fast as can be
QVR_TUNABLE(vr_stealth_crouch, "0.4") // the meter's rate in a full crouch (a share)
QVR_TUNABLE(vr_stealth_still, "0.5") // the meter's rate while you stand still (walking 1, running 2)
QVR_TUNABLE(vr_stealth_sight_range, "1500") // units at which a monster no longer makes you out (full rate within 128)
QVR_TUNABLE(vr_stealth_peripheral, "0.3") // the meter's rate out of a monster's front cone (behind it: none)
QVR_TUNABLE(vr_stealth_noise_run, "400") // units your running is heard at (in the open)
QVR_TUNABLE(vr_stealth_noise_props, "1500") // units a prop's loudest knock is heard at (a quieter one: by its volume)
QVR_TUNABLE(vr_stealth_noise_melee, "1") // times a blow's reach (by its strength and the weapon's weight)
QVR_TUNABLE(vr_stealth_noise_wall, "0.6") // a noise's reach kept round a corner (in sight of the place, not in line)
QVR_TUNABLE(vr_stealth_noise_solid, "0.15") // and through solid walls (out of sight of the place)
QVR_TUNABLE(vr_stealth_noise_absorb, "0.6") // and past a prop (a crate) in the way
QVR_TUNABLE(vr_stealth_turn, "0.6") // an Alert monster's turn speed (times its own)
QVR_TUNABLE(vr_stealth_search_time, "5") // s an Alert monster searches the spot before it goes back to its post
QVR_TUNABLE(vr_stealth_sensitive, "1.5") // its meter's rate for a while after (times)
QVR_TUNABLE(vr_stealth_sensitive_time, "30") // s it stays that wary
QVR_TUNABLE(vr_stealth_graze, "72") // units: a shot passing this near a monster alerts it, from any distance (0: off)
QVR_TUNABLE(vr_stealth_torch, "500") // units: a held or thrown torch alerts monsters that see it this near (0: off)
QVR_TUNABLE(vr_stealth_corpses, "700") // units: corpses and gibs seen this near alert monsters (0: off)

// Combat > Survival Arena
QVR_TUNABLE(vr_arena_cards_distance, "34") // the perk cards' panel (vr_arenacards.cpp): how far in front of the head (units; 34 about 1.3 m)
QVR_TUNABLE(vr_arena_cards_width, "32") // ... and how wide (units; its height five eighths of it)
QVR_TUNABLE(vr_arena_coop_foes, "0.6") // co-op, split screen: this much of one player's foes more for each further player (their budget, the wave's most and the most alive)
QVR_TUNABLE(vr_arena_coop_supplies, "0.6") // ... and this much of one player's supplies after a wave
QVR_TUNABLE(vr_arena_ogre_saw, "0.85") // this share of the waves' ogres hold a chainsaw or a drill beside their weapon (vr_arena_ogre.cpp; one of a two-handed weapon holds that alone)
QVR_TUNABLE(vr_arena_ogre_drill, "0.3") // ... and of those this share the drill

// Combat > Weapon Damage
QVR_TUNABLE(vr_throw_2h_damage, "1.25") // a weapon or prop thrown with both hands: its hit damage times this (QC VR_Thrown_Damage; NOTES.md vrfiringrange_2026-10-09_15-44-39: they hurt no more than one-handed ones)
QVR_TUNABLE(vr_dmg_super_shotgun, "4") // the double-barrelled shotgun: a pellet's (14 a shot)
QVR_TUNABLE(vr_dmg_nailpistol, "12") // the nail pistol (QC vr_nailpistol.qc): a nail's (a grunt, 30: two headshots at x1.5, three in the body; a monster's nail pistol 9)
QVR_TUNABLE(vr_dmg_flaregun, "10") // the flare gun (QC vr_flaregun.qc): a flare's hit (low: its fire does the rest; a monster's flare 6)
QVR_TUNABLE(vr_flaregun_speed, "1300") // a flare's speed, units a second, plus the hand's
QVR_TUNABLE(vr_flaregun_gravity, "0.3") // its gravity in flight (1 a grenade's): its arc
QVR_TUNABLE(vr_flare_air_pitch, "35") // degrees up at least a shot leaves for its flare to drift down from the top of its climb (lower: it flies on until it hits)
QVR_TUNABLE(vr_flare_lights, "4") // most flares lit at once (the nearest; air flares first), 0..16
QVR_TUNABLE(vr_flare_light, "1") // their lights' size and brightness (0: none)
QVR_TUNABLE(vr_flare_sparks, "1") // their sparks and smoke (0: none)
QVR_TUNABLE(vr_nailpistol_mag, "12") // the rounds its magazine holds (a nail each)
QVR_TUNABLE(vr_nailpistol_slide_cycle, "0.14") // s back and home after a shot (a third back, the rest home; a re-rack closes in the home part)
QVR_TUNABLE(vr_nailpistol_mag_travel, "5.25") // model units its magazine slides up the grip, seating and ejecting (5.25: from the grip's bottom, its load point, to home)
QVR_TUNABLE(vr_nailpistol_mag_seat_time, "0.12") // s its magazine is drawn sliding home up the grip once seated (0: at once; drawn only: loaded at once); keep it under vr_nailpistol_slide_delay, so that it is home before the rack
QVR_TUNABLE(vr_nailpistol_mag_eject_time, "0.14") // s its magazine slides out of the grip on the eject button before it drops (0: drops at once; out of the gun's count at once)
QVR_TUNABLE(vr_nailpistol_mag_eject_speed, "120") // u/s it then pops on out of the grip, along the grip's line
QVR_TUNABLE(vr_nailpistol_mag_eject_hand, "0.6") // and the share of the holding hand's velocity it takes with it (never more than 0.45 of the pop: mostly outward)
QVR_TUNABLE(vr_reload_mag_seat_time, "0.07") // s the other magazine guns' magazine is drawn sliding the last bit home once seated (0: at once; drawn only: loaded at once)
QVR_TUNABLE(vr_reload_mag_seat_travel, "1.5") // and how far, model units along the well's line
QVR_TUNABLE(vr_nailpistol_slide_delay, "0.175") // s from a magazine seated to its slide racking closed (0: at once); it cannot fire before
QVR_TUNABLE(vr_dmg_revolver, "28") // the heavy revolver (QC vr_revolver.qc): a slug's (a grunt, 30: one in the head at x1.5, two in the body, or one when its roll reaches 30; vr_revolver_heavy_mult in a big body; his 28 of 2026-10-27, was 26)
QVR_TUNABLE(vr_revolver_dmg_random, "0.15") // up to this share more damage at random, each slug (at damage 28 a grunt's body shot reaches its 30 about half the time)
QVR_TUNABLE(vr_revolver_heavy_health, "150") // the full health from which a monster's body is big (vr_revolver_heavy_mult)
QVR_TUNABLE(vr_revolver_cock_time, "0.10") // s from the pull to the shot: the hammer cocks and the cylinder turns a chamber, then the hammer falls (0: at once)
QVR_TUNABLE(vr_revolver_spread, "0.15") // degrees its slugs stray at most from its aim
QVR_TUNABLE(vr_dmg_lightning, "30") // the lightning gun: a bolt's (10 a second)
QVR_TUNABLE(vr_dmg_proximity, "95") // Scourge of Armagon's proximity gun: a mine's blast
QVR_TUNABLE(vr_dmg_mjolnir_lightning, "80") // Mjolnir's lightning: its first strike (its later ones 3/8 of it)
QVR_TUNABLE(vr_dmg_super_lava_nail, "30") // and the super nailgun's (to a player 3/5)
QVR_TUNABLE(vr_dmg_multi_grenade, "90") // its multi-grenade: each of its 5 bomblets' blast
QVR_TUNABLE(vr_dmg_multi_rocket, "60") // its multi-rocket: a rocket's direct hit (and up to a quarter more); its blast 1.25 times it
QVR_TUNABLE(vr_dmg_plasma, "80") // its plasma gun: a ball's direct hit (and up to a quarter more); its blast 7/8, its arcs 5/8
QVR_TUNABLE(vr_dmg_fist, "10") // a punch's base damage
QVR_TUNABLE(vr_dmg_axe, "20") // the axe's blow
QVR_TUNABLE(vr_dw_lance_thrust, "1.5") // Dwell's Crystal Lance held as a lance: a thrust (a stab) landing with its crystal head, times its blow's damage (QC dw_items.qc DW_LanceMelee)
QVR_TUNABLE(vr_dw_lance_poke, "0.4")   // ... a stab landing on its shaft short of the head: a poke, times its blow's damage
QVR_TUNABLE(vr_dw_lance_head, "0.55")  // ... where its head starts: the share of the line from the hand to the tip
QVR_TUNABLE(vr_dw_lance_charge, "1")   // ... its shot charged: s the trigger is held before it fires as it is let go (QC dw_items.qc DW_LanceChargeFrame; 0: fires on the pull)
QVR_TUNABLE(vr_dw_lance_charge_fade, "0.25") // ... a charge let go short: s its sparks, light and hum fade out over (vr_lancecharge.cpp)
QVR_TUNABLE(vr_dw_lance_bolt, "0.35")  // ... s its fired bolt lingers (vr_lancecharge.cpp beamLife; Quake's beam 0.2)
QVR_TUNABLE(vr_dw_lance_push, "8")     // ... its beam's push on the props and ragdolls it hits or goes through, times a bolt's for its 150 damage (QC dw_fire_lance, lance3)
QVR_TUNABLE(vr_dw_lance_hit_sparks, "24") // ... sparks thrown back off where its beam stops (a wall, a prop, a body; 0 none)
QVR_TUNABLE(vr_dw_lance_hit_smoke, "6") // ... puffs of smoke there (0 none; its lasting burn on a surface is the lightning gun's)
QVR_TUNABLE(vr_dw_lance_embed_length, "5") // ... held as a lance, a stab by its head's pointed top stays in: units of it that count as its blade (the swords' depth shares of it: shallow; vr_axestick.cpp)
QVR_TUNABLE(vr_dw_lance_embed_tip, "15") // ... % of its blow line from the tip that may strike first for a stab to stay in (QC VR_Embed_Blow)
QVR_TUNABLE(vr_dw_lance_embed_speed, "0") // ... m/s the hand must drive it at for a stab to stay in (0: vr_embed_stab_speed's)
QVR_TUNABLE(vr_dw_lance_shake_charge, "0.08") // ... its tremble in the hand while charging at full charge, in its kicks (drawn: vr_weaponfx.cpp recoilOffset; 0 none)
QVR_TUNABLE(vr_dw_lance_shake_fire, "0.3") // ... its shake as the charged shot fires, in its kicks, on top of the shot's kick (0 none)
QVR_TUNABLE(vr_dw_lance_shake_time, "0.35") // ... s that shake dies away over
QVR_TUNABLE(vr_dw_lance_haptic_charge, "0.15") // ... the controller's buzz while charging at full charge, 0..1 (0 none; vr_lancecharge.cpp)
QVR_TUNABLE(vr_dw_lance_haptic_fire, "0.9") // ... its buzz as the charged shot fires, 0..1, over vr_dw_lance_shake_time (0 none)
QVR_TUNABLE(vr_pole_grip_turn, "1")    // a pole weapon's other hand (the Crystal Lance's; any FREE_POLE grip, VR): the share of its own turn about the pole drawn (vr_twohand.cpp freeHand; 0: its turn fixed as it took hold)
QVR_TUNABLE(vr_dmg_gun_bash, "12") // a gun swung as a club
QVR_TUNABLE(vr_dmg_chainsaw_swing, "26") // an ogre's chainsaw swung (its running chain: vr_chainsaw_damage)
QVR_TUNABLE(vr_dmg_mjolnir, "25") // Mjolnir's blow
QVR_TUNABLE(vr_dmg_superaxe, "40") // Dawn of the Machine's Super Axe: a blow (QC vr_mg3_weapons.qc; zombies x3, a kill x2)
QVR_TUNABLE(vr_superaxe_burst_window, "1.5") // s: a second Super Axe blow on the same monster within it fires the lightning burst (MG3's 0.5)
QVR_TUNABLE(vr_dmg_ad_shadowaxe, "35") // the Shadow Axe's blow (AD's 35, the axe's 20), before its speed and weight
QVR_TUNABLE(vr_dmg_ad_widowmaker, "5") // the Widowmaker's pellet
QVR_TUNABLE(vr_ad_widowmaker_shot_pellets, "8") // its pellets a shot (a shell; AD's 21 were three shells' worth)
QVR_TUNABLE(vr_ad_widowmaker_refire, "0.35") // s between its shots, the trigger held (the super shotgun's 0.7)
QVR_TUNABLE(vr_dmg_ad_plasmagun, "45") // the Plasma Gun's bolt: its hit (AD's 45; a map's worldspawn plasmagun_dmg wins)
QVR_TUNABLE(vr_dmg_ad_plasmagun_splash, "20") // ... its blast (AD's 20; 0 none)
QVR_TUNABLE(vr_ad_plasmagun_speed, "900") // ... its speed (AD's 900)
QVR_TUNABLE(vr_ad_plasma_push, "70") // a plasma bolt's blast (the Plasma Gun's, the plasma monsters'; QC VR_ADGun_BlastPush) throws props and ragdolls as a blast of this much damage (Rogue's plasma 70, a rocket's 120; its own splash, 20, when more): its 20 threw them within 60 units only, weakly
QVR_TUNABLE(vr_chainsaw_damage, "120") // an ogre's chainsaw (QC vr_chainsaw.qc): damage a second its running chain deals what its bar is in
QVR_TUNABLE(vr_enfrifle_damage, "16") // an enforcer's laser rifle: each laser's damage (the enforcer's: 15)
QVR_TUNABLE(vr_weapon_throw_damage_mult, "0.4") // a thrown weapon's hit damage times this (VR_Thrown_Damage; props, boxes and gibs: vr_prop_throw_damage_mult); 1 before 2026-10-02
QVR_TUNABLE(vr_prop_throw_damage_mult, "0.4") // a thrown prop's, box's or gib's hit damage times this (VR_Thrown_Damage; sysprefs, part B Thrown 10: was vr_weapon_throw_damage_mult's, the same default)

// Graphics > Liquids - Shoreline Foam
QVR_TUNABLE(vr_water_foam_frequency, "1.75") // ... how finely its edge and flecks are broken up (0.25..4: more, smaller patches)
QVR_TUNABLE(vr_water_foam_strength, "1.75") // ... how far it reaches out from the shore (0.25..3, times its width)
QVR_TUNABLE(vr_water_foam_breathe, "0.45") // ... breathing: how much the band grows and shrinks over time, unevenly along the shore (0 off .. 1, a share of its width)
QVR_TUNABLE(vr_water_foam_breathe_speed, "2") // ... how fast it breathes (0.1..4; 1: a breath in about 4 seconds)
QVR_TUNABLE(vr_water_foam_breathe_irregularity, "0.6") // ... how unevenly along the shore (0: all of it together .. 1: each stretch on its own)
QVR_TUNABLE(vr_water_foam_red, "0.85") // ... its colour, red (0..2; over 1 glows)
QVR_TUNABLE(vr_water_foam_green, "0.9") // ... green
QVR_TUNABLE(vr_water_foam_blue, "0.92") // ... blue
QVR_TUNABLE(vr_water_foam_particle_life, "0.5") // ... how long each lasts, seconds (0.2..4) (0.4 before 2026-10-30, 0.8 before vr_cfg_version 202)
QVR_TUNABLE(vr_water_foam_particle_opacity, "0.5") // ... how opaque (0..1)
QVR_TUNABLE(vr_water_foam_particle_size, "1.25") // ... how big (0.25..4, times about 3 units across growing to 9)
QVR_TUNABLE(vr_water_foam_particle_shore, "-1") // ... where they are born: units out from the shore's line (-4..16; 0 on it, straddling it, a little either side) (his -1, 0 before vr_cfg_version 202)
QVR_TUNABLE(vr_water_foam_edge, "4") // ... the wavy edge: the liquid's edge at the shore drawn back in slow, drifting curves, the foam following them, so it is not one straight cut: how far, units (0 off .. 12)
QVR_TUNABLE(vr_lava_foam_frequency, "1.25")
QVR_TUNABLE(vr_lava_foam_strength, "2.5")
QVR_TUNABLE(vr_lava_foam_breathe, "0.65")
QVR_TUNABLE(vr_lava_foam_breathe_speed, "2.7")
QVR_TUNABLE(vr_lava_foam_breathe_irregularity, "0.7")
QVR_TUNABLE(vr_lava_foam_red, "1.5")
QVR_TUNABLE(vr_lava_foam_green, "1.1")
QVR_TUNABLE(vr_lava_foam_blue, "0.3")
QVR_TUNABLE(vr_lava_foam_particle_life, "1")
QVR_TUNABLE(vr_lava_foam_particle_opacity, "0.55")
QVR_TUNABLE(vr_lava_foam_particle_size, "3.05")
QVR_TUNABLE(vr_lava_foam_particle_shore, "0")
QVR_TUNABLE(vr_lava_foam_edge, "3")
QVR_TUNABLE(vr_slime_foam_frequency, "1.6")
QVR_TUNABLE(vr_slime_foam_strength, "1.9")
QVR_TUNABLE(vr_slime_foam_breathe, "0.7")
QVR_TUNABLE(vr_slime_foam_breathe_speed, "3.4")
QVR_TUNABLE(vr_slime_foam_breathe_irregularity, "0.6")
QVR_TUNABLE(vr_slime_foam_red, "0.38")
QVR_TUNABLE(vr_slime_foam_green, "0.56")
QVR_TUNABLE(vr_slime_foam_blue, "0.16")
QVR_TUNABLE(vr_slime_foam_particle_life, "1")
QVR_TUNABLE(vr_slime_foam_particle_opacity, "0.45")
QVR_TUNABLE(vr_slime_foam_particle_size, "1")
QVR_TUNABLE(vr_slime_foam_particle_shore, "0")
QVR_TUNABLE(vr_slime_foam_edge, "3")

// Gore > Small Gibs
QVR_TUNABLE(vr_smallgibs_min_damage, "10") // a hit's damage (a shotgun blast's pellets summed) under which none come
QVR_TUNABLE(vr_smallgibs_full_damage, "35") // the damage from which one always comes (the chance rises from 0 at the least)
QVR_TUNABLE(vr_smallgibs_curve, "1.7") // the chance's rise from the least damage to the sure one: to this power (1 straight; more: rarer for light hits)
QVR_TUNABLE(vr_smallgibs_damage_per_gib, "30") // one gib more for each this much damage (with a random part)
QVR_TUNABLE(vr_smallgibs_per_hit, "6") // most small gibs from one hit
QVR_TUNABLE(vr_smallgibs_shots, "1") // the chance times this: the shotguns, a grunt's gun
QVR_TUNABLE(vr_smallgibs_nails, "0.4") // nails, lasers
QVR_TUNABLE(vr_smallgibs_blades, "1.7") // a blade's edge or point: the axe, a sword, swung or thrown
QVR_TUNABLE(vr_smallgibs_blunt, "0.3") // punches, a pommel or hilt, a gun or the crowbar swung, Mjolnir, bashes, headbutts
QVR_TUNABLE(vr_smallgibs_props, "1.2") // a rock, brick or other thing thrown or swung in the fist
QVR_TUNABLE(vr_smallgibs_explosions, "1") // rockets, grenades, every blast
QVR_TUNABLE(vr_smallgibs_other, "0.5") // lightning, monsters' blows, the rest
QVR_TUNABLE(vr_smallgibs_saw_interval, "0.1") // s: the chainsaw tears one out of what it cuts at most this often (always: monster or corpse)
QVR_TUNABLE(vr_smallgibs_gibbing, "12") // small gibs with a monster's (or corpse's) gibs when it is gibbed
QVR_TUNABLE(vr_smallgibs_burst, "4") // small gibs a large gib bursts into (a head half as many again)
QVR_TUNABLE(vr_smallgibs_speed, "3") // m/s they fly out from the hit (randomized by a third)
QVR_TUNABLE(vr_smallgibs_up, "7") // m/s up (randomized by a third; Quake falls three times as fast as the world)
QVR_TUNABLE(vr_smallgibs_speed_melee, "1") // Speed times this: a hand's blow: a blade, a punch, a pommel, a thing in the fist; a bash, a headbutt
QVR_TUNABLE(vr_smallgibs_up_melee, "1") // Up times this
QVR_TUNABLE(vr_smallgibs_speed_saw, "1") // Speed times this: the chainsaw's chain or swing
QVR_TUNABLE(vr_smallgibs_up_saw, "1") // Up times this
QVR_TUNABLE(vr_smallgibs_speed_guns, "1") // Speed times this: shotguns, nails, lasers, lightning, a grunt's gun
QVR_TUNABLE(vr_smallgibs_up_guns, "1") // Up times this
QVR_TUNABLE(vr_smallgibs_speed_explosions, "1") // Speed times this: rockets, grenades, every blast
QVR_TUNABLE(vr_smallgibs_up_explosions, "1") // Up times this
QVR_TUNABLE(vr_smallgibs_speed_thrown, "1") // Speed times this: a thrown weapon, rock, brick or gib; a projectile batted back
QVR_TUNABLE(vr_smallgibs_up_thrown, "1") // Up times this
QVR_TUNABLE(vr_smallgibs_speed_other, "1") // Speed times this: monsters' blows, the rest
QVR_TUNABLE(vr_smallgibs_up_other, "1") // Up times this
QVR_TUNABLE(vr_smallgibs_speed_gibbing, "1") // Speed times this: a living monster gibbed (with its gibs' flight at 0.6)
QVR_TUNABLE(vr_smallgibs_up_gibbing, "0.7") // Up times this
QVR_TUNABLE(vr_smallgibs_speed_corpse, "1") // Speed times this: a corpse gibbed (with its gibs' flight at 0.6)
QVR_TUNABLE(vr_smallgibs_up_corpse, "0.7") // Up times this
QVR_TUNABLE(vr_smallgibs_speed_burst, "1") // Speed times this: a large gib or head burst
QVR_TUNABLE(vr_smallgibs_up_burst, "1") // Up times this
QVR_TUNABLE(vr_smallgibs_size_min, "0.65") // their size: from this times a rock's
QVR_TUNABLE(vr_smallgibs_size_max, "1.15") // to this
QVR_TUNABLE(vr_smallgibs_mass, "0.3") // kg each (light: thrown, they hurt little)
QVR_TUNABLE(vr_smallgibs_blow_grace, "0.3") // s after it is made a small gib isn't struck, nudged or pushed by a hand, a weapon or a held thing (the blow that tore it out batted it away)
QVR_TUNABLE(vr_smallgibs_stomp_speed, "200") // ... landing at least this fast (units/s down: a jump from the same level lands at about 270, a step down under 100)
QVR_TUNABLE(vr_smallgibs_brains_burst, "16") // brain chunks from a head gib destroyed
QVR_TUNABLE(vr_smallgibs_brains_pop, "16") // brain chunks from a head pop (a headshot that bursts the head)
QVR_TUNABLE(vr_smallgibs_brains_size, "0.8") // their size: times the small gibs' (vr_smallgibs_size_min/max)
QVR_TUNABLE(vr_smallgibs_brains_mass, "0.15") // kg each (lighter than a small gib of meat)
QVR_TUNABLE(vr_smallgibs_brains_speed, "1.8") // m/s brain chunks fly out of a head burst (their own Speed: vr_smallgibs_speed is the meat gibs'; times vr_smallgibs_speed_burst)
QVR_TUNABLE(vr_smallgibs_brains_up, "8.2") // m/s up (their own Up; times vr_smallgibs_up_burst)
QVR_TUNABLE(vr_smallgibs_brains_gloss, "1") // their wet sheen (0 none .. 2), always on: a gloss without the wet coat's darkening, a warm rim (vr_wounds.cpp VR_AliasWetCoat)
QVR_TUNABLE(vr_smallgibs_brains_jiggle, "1") // they wobble when knocked (a landing, a bounce, a jerk): drawn squashed along the knock and bulged across, a damped spring (vr_brainjiggle.cpp); the kick times this, 0 off

// Debug > Ragdoll Tool - Joint Groups
QVR_TUNABLE(vr_ragdoll_limits_legs, "1") // the legs' joints' limits times this too (with vr_ragdoll_limits; the next ragdoll made)
QVR_TUNABLE(vr_ragdoll_limits_torso, "1") // ... the torso's (the spine, a tail)
QVR_TUNABLE(vr_ragdoll_limits_arms, "1") // ... the arms'
QVR_TUNABLE(vr_ragdoll_limits_head, "1") // ... the neck's and jaw's
QVR_TUNABLE(vr_ragdoll_active_hertz_legs, "1") // times vr_ragdoll_active_hertz for the legs' joints
QVR_TUNABLE(vr_ragdoll_active_hertz_torso, "1") // ... the torso's (the spine, a tail)
QVR_TUNABLE(vr_ragdoll_active_hertz_arms, "1") // ... the arms'
QVR_TUNABLE(vr_ragdoll_active_hertz_head, "1") // ... the neck's and jaw's
QVR_TUNABLE(vr_ragdoll_active_damping_legs, "1") // times vr_ragdoll_active_damping for the legs' joints
QVR_TUNABLE(vr_ragdoll_active_damping_torso, "1") // ... the torso's
QVR_TUNABLE(vr_ragdoll_active_damping_arms, "1") // ... the arms'
QVR_TUNABLE(vr_ragdoll_active_damping_head, "1") // ... the neck's and jaw's
QVR_TUNABLE(vr_ragdoll_active_torque_legs, "1") // times vr_ragdoll_active_torque (a motor's most force) for the legs' joints
QVR_TUNABLE(vr_ragdoll_active_torque_torso, "1") // ... the torso's
QVR_TUNABLE(vr_ragdoll_active_torque_arms, "1") // ... the arms'
QVR_TUNABLE(vr_ragdoll_active_torque_head, "1") // ... the neck's and jaw's

// Movement > Grappling Hook
QVR_TUNABLE(vr_grapple_rope_spacing, "4") // units between the simulated rope's points (finer: truer round edges, more work; a long rope's are farther apart: 96 points at most)
QVR_TUNABLE(vr_grapple_rope_iterations, "32") // passes a frame holding its pieces to their length (more: stiffer, truer, more work)
QVR_TUNABLE(vr_grapple_rope_radius, "4") // the simulated rope's thickness (units, half of it): how far from what it lies on
QVR_TUNABLE(vr_grapple_rope_tail, "6") // units (times the hook's size) the drawn rope goes straight out of the hook's back before it bends (its last pieces point into the hook); 0: none
QVR_TUNABLE(vr_grapple_rope_depth, "2") // units inside the grappling gun's muzzle the rope is drawn from (in a hand, and a gun lying about)
QVR_TUNABLE(vr_grapple_loose_slack, "8") // units of slack the rope gets when the hook comes off (a loose hook lying there is not dragged by a step)
QVR_TUNABLE(vr_grapple_unreel_slack, "256") // units of slack the unreel (A/X) pays out beyond the load's distance when nothing pulls on the rope (you or the load on the ground): the rope comes off the drum and lies there; hanging, the load takes it out as ever. 4: the old unreel (nothing seen on the ground)
QVR_TUNABLE(vr_grapple_reel_home, "5") // units from the rope's end at the muzzle the loose hook's tail is reeled to before it goes back in (it was 9)
QVR_TUNABLE(vr_grapple_load_drag, "1") // a second: how much of its speed a load on the rope loses to the air (its swing relative to you; a gun hanging on its own: all of it), so a swing dies down
QVR_TUNABLE(vr_grapple_hang_drag, "1") // a second: how much of its speed what hangs on a rope with no one holding it loses (a gun left hanging from a ceiling: it stops swinging in a couple of seconds)
QVR_TUNABLE(vr_grapple_load_max_speed, "500") // units/s: the fastest a load on the rope moves relative to you (no rope of death); 0: no limit
QVR_TUNABLE(vr_grapple_move_share, "0.7") // the share of your walking (the thumbstick) a load hanging on the rope takes (the loose hook, a hooked prop): it trails a little rather than lagging far behind and snapping forward; 0: none
QVR_TUNABLE(vr_grapple_front_button_x, "6") // its place: from the back button along the gun (model units; +x towards the muzzle)
QVR_TUNABLE(vr_grapple_front_button_y, "0")
QVR_TUNABLE(vr_grapple_front_button_z, "0")
QVR_TUNABLE(vr_grapple_hook_scale, "0.6") // the size of the hook the grappling gun fires (its model; 1: Rogue's, too big for the gun), on the next shot
QVR_TUNABLE(vr_grapple_prop_light, "8") // kg up to which props come in at that speed; heavier, slower in proportion (40 kg: a fifth)
QVR_TUNABLE(vr_grapple_prop_anchor, "100") // kg from which a prop does not come: the reel pulls you to it
QVR_TUNABLE(vr_grapple_small_mass, "120") // kg (QC VR_Grapple_MonsterMass) up to which a monster is small: pulled fast, staggered
QVR_TUNABLE(vr_grapple_huge_mass, "400") // kg from which a monster is huge: the reel pulls you to it (in between: medium)
QVR_TUNABLE(vr_grapple_tow_light, "10") // kg up to which a hooked prop dragged along on a taut rope doesn't slow you; heavier, you drag it slower in proportion (40 kg, an explosive box: a quarter as fast)
QVR_TUNABLE(vr_grapple_max_length, "1500") // units: the longest the rope is (the hook flies no farther; the unreel pays out no more)
QVR_TUNABLE(vr_grapple_quick_speed, "1800") // units/s the quick release (the button on the gun) brings the hook back at, with vr_grapple_quick_time 0 (and the fastest it goes with it: a long rope takes longer)
QVR_TUNABLE(vr_grapple_reel_speed, "300") // units/s the reel pulls you in (to walls, huge monsters, props too heavy to move)
QVR_TUNABLE(vr_grapple_min_length, "40") // the shortest the reel takes the rope (units)
QVR_TUNABLE(vr_grapple_unreel_speed, "300") // units/s the hand's A/X pays the rope out at (lets you down, lets a load go farther); 0: no unreel
QVR_TUNABLE(vr_grapple_prop_speed, "300") // units/s a light prop comes in at (weapons, pickups, keys)
QVR_TUNABLE(vr_grapple_tow_speed, "320") // units/s you can drag a light prop at on a taut rope (walking away from it); heavier, slower (vr_grapple_tow_light); 0: no limit (it comes at your speed)
QVR_TUNABLE(vr_grapple_small_speed, "400") // units/s a small monster is reeled in at
QVR_TUNABLE(vr_grapple_medium_speed, "160") // and a medium one

// HUD and Menus > Other
QVR_TUNABLE(vr_gear_lights_sound_on, "vr/gadget_click_on.wav") // the button's clicks (empty: none)
QVR_TUNABLE(vr_gear_lights_sound_off, "vr/gadget_click_off.wav")
QVR_TUNABLE(vr_menu_grab_reach, "3") // a held menu panel: the hand's move towards or away from it counts this many times (1: as the hand moves)
QVR_TUNABLE(vr_menu_grab_dist_min, "30") // cm: nearest a held menu panel can be pulled to the head
QVR_TUNABLE(vr_menu_grab_dist_max, "600") // cm: farthest it can be pushed (a panel taken farther stays that far at most)
QVR_TUNABLE(vr_menu_grab_deadzone, "4") // cm a hand moves with a grip held on the panel's face before it takes hold of the panel (vr_menu_grab 2)
QVR_TUNABLE(vr_menu_column_width, "640") // menulayout3: the VR menu style's content column's width (menu pixels; the Play Custom Map list's ballpark): every page's contents within it, the corner's widgets beside it
QVR_TUNABLE(vr_menu_column_fill, "0.22") // its background's opacity (very subtle; 0: no fill)
QVR_TUNABLE(vr_menu_column_border, "0.35") // its border's opacity (0: no border)
QVR_TUNABLE(vr_menu_column_gap, "8") // the corner's widgets at least this clear of it (menu pixels)
QVR_TUNABLE(vr_menu_smooth_scroll_speed, "24") // menulayout4: smooth scrolling (vr_menu_smooth_scroll): how fast the rows catch up with the scroll (per second; 24: most of the way in about 0.1 s)
QVR_TUNABLE(vr_menu_continue_scale, "0.8") // menulayout4: the main menu's Continue card (its save) at this size (1: as menulayout3 drew it, touching Load Autosave below)
QVR_TUNABLE(vr_menu_bindpanel_max_width, "228") // the bindings reminder's box at most this wide (menu pixels; both columns)
QVR_TUNABLE(vr_menu_bindpanel_max_height, "320") // and this tall (true pixels)
QVR_TUNABLE(vr_menu_kofi_glow, "0.55") // the Support on Ko-fi button's pulsing glow at its strongest (0: none)
QVR_TUNABLE(vr_menu_kofi_pulse, "2.4") // seconds a pulse of that glow takes
QVR_TUNABLE(vr_menu_kofi_scale, "1.2") // its letters over the version box's

// Combat > Armed Grunts - Worn Backpacks
QVR_TUNABLE(vr_worn_backpack_lift_hold, "0.04") // worn backpacks: the pull kept past vr_worn_backpack_lift_force this long (s) lifts its wearer (a yank, not a jolt)
QVR_TUNABLE(vr_worn_backpack_lift_stiffness, "150") // worn backpacks: N a unit of the held point's lag behind the hand (the stretch's share of the pull)

// Debug > Tests
QVR_TUNABLE(vr_climb_prop_pull, "40") // kg: the most weight a hand on a light prop pulls it with (the player's, vr_box3d_player_mass, shared by the holding hands, towards the body; a body over the hold presses it down)
QVR_TUNABLE(vr_climb_prop_tilt, "10") // degrees: a held prop's top turned this far from how it lay when taken lets the hand go (it tipped over)
QVR_TUNABLE(vr_climb_2h_release_time, "0.15") // (climbhands, his flat note 2026-12-03) a hand on a weapon held in both hands that takes a rope, pole, chain, ladder or ledge: seconds it takes off the weapon's grip onto the hold, and back onto the grip after letting go (flat and VR, display only; 0.03..1)
QVR_TUNABLE(vr_climb_prop_slip, "6") // units: a light prop's hold moved this far from where it was taken lets the hand go (pulled off its stack, slid away)
QVR_TUNABLE(vr_climb_prop_letgo_speed, "200") // units/s: a held prop's hold whose speed changes this much in a frame lets the hand go (knocked away: a blast, a hit)
QVR_TUNABLE(vr_climb_rung_max, "5") // (tutorial) units: the thickest rung a hand is drawn gripping round (vr_climb_rung_grip; both ways across; the tutorial's 3.5; 0 none)
QVR_TUNABLE(vr_climb_rung_round, "0.06") // (tutorial) a rung is round when its front, a sixth of its thickness under its top and over its bottom, is this share of its thickness further in than at its middle (a cylinder's 0.14, an octagon's 0.14; a square bar 0)
QVR_TUNABLE(vr_climb_rung_tilt, "60") // (tutorial) degrees: a hand gripping a rung, its palm's middle turned from under the rung (0, a level pole's) towards the climber (90); 60: the palm in front and under it, the fingers over its top to its back edge (vr_rung_grip_test: 45 left them on top, 70 and over left nothing under it)
QVR_TUNABLE(vr_hull_build_mb, "1024") // the memory the world's compiled hulls' builds at a load may hold at once (MB, estimated: 16 KB a brush of the world's a tree; vrstart: about 330 MB a tree, three at once): a build past it waits for one to end (one always runs); 0: no limit (vrstart's seven at once: about 1 GB more working set, 5-10% quicker)

// Debug > Profiling and Memory
QVR_TUNABLE(vr_heap_load_hold, "60000") // ms a map load keeps the memory it frees for its own later allocations (the heap's purge delay while it loads, vr_crtheap.c), all given back at its first frame drawn: 0 off (purged as vr_heap_purge_delay says; vrstart's hull build 1.7x slower)
QVR_TUNABLE(vr_image_cache_mb, "512") // decoded image files (a texture pack's world textures, material maps, skies, skins) kept across map loads, up to this many MB (vr_imgcache.cpp: keyed by the file itself; the least recently used go first; vr_image_cache_info); 0: none kept, each load decodes them again

// Debug > Reports
QVR_TUNABLE(vr_anim_smooth_rig_error, "1.5") // ... a bone whose fit to a frame is off by more than this (rms, units) isn't swung between it and its neighbours; a vertex off its bone by more swings less (none at twice it)
QVR_TUNABLE(vr_anim_smooth_rebuild_error, "0.5") // ... a vertex off its bone's fits by more than this (rms over the frames, units) is rebuilt less (not at twice it); a model with too few vertices rebuilt draws as before
QVR_TUNABLE(vr_anim_smooth_rebuild_blend, "1") // ... a vertex its own bone fits badly (round a joint, the ogre's skin) rebuilt from two bones blended (its own and its parent or a child, the weight fitted to the frames) when that fits it much better; 0: one bone each (ROUND26 "ogredequant")
QVR_TUNABLE(vr_hitmodel_points_subset, "1") // (questopt) the armour's and worn packs' anchor points (hitmodel::drawnVertexPoints) work out just their vertices of the drawn body (animsmooth::serverPoints on them: the same values), not the whole body's shape each frame; 0: the whole shape, as before (the A/B)
QVR_TUNABLE(vr_qc_scan_share, "1") // (questopt2) QuakeC scans reuse an answer that settles a second one (exact): the armed humanoids' throw scan skipped when the shot scan's first look found nothing moving round the weapon; the lean sight's seven body points from one shape (playerbodypoint 16+); 0: each worked out, as before (the A/B)
QVR_TUNABLE(vr_hitmodel_drawn, "1") // shots, blows and the server's armour queries (pieceHit, pieceAt, posedAnchors, the debris' start) meet a monster's body as the renderer draws it (the smooth spline, the limbs' swing, the skeleton rebuild: animsmooth::serverPoints from the server's own lerp); 0: the frames' stored bytes, Quake's blend (before ROUND26 "drawnhits")
QVR_TUNABLE(vr_armour_on_drawn, "1") // the beasts' armour (pieces, leather) placed on the body as the shader draws it (the smooth spline, the limbs' swing, the skeleton rebuild: vr_animsmooth.cpp's drawnPoints, the renderer's own rows); 0: on the frames' stored bytes, Quake's blend (before ROUND26 "armourrebuild")

// Gore > Blood Streams
QVR_TUNABLE(vr_gore_streams_chance, "0.6") // the chance a shot or a nail (each pellet) opens one
QVR_TUNABLE(vr_gore_streams_melee_blunt, "0.6") // the chance your blunt blow opens one (the crowbar, a punch, a pommel, a gun)
QVR_TUNABLE(vr_gore_streams_per_body, "4") // most on one body (a new one takes the weakest's place)
QVR_TUNABLE(vr_gore_streams_max, "24") // most in all (0-64)
QVR_TUNABLE(vr_gore_streams_time, "7") // seconds one pours, about (weakening all along)
QVR_TUNABLE(vr_gore_streams_speed, "50") // units/s it leaves the wound at, at its strongest
QVR_TUNABLE(vr_gore_streams_spread, "35") // degrees: each stream's way out turned at random up to this far from the wound's (one shotgun blast's streams diverge)
QVR_TUNABLE(vr_gore_streams_speed_var, "0.5") // each stream's force times a random 1 +- this (0: all alike)
QVR_TUNABLE(vr_gore_streams_wobble, "15") // degrees: each stream's way out wanders this far as it pours (slow noise; 0: steady)
QVR_TUNABLE(vr_gore_streams_wobble_rate, "0.7") // how fast it wanders (about this many swings a second)
QVR_TUNABLE(vr_gore_streams_thickness_var, "0.85") // how much its thickness varies as it pours (and so along it): 0 steady, 1 from a trickle to double
QVR_TUNABLE(vr_gore_streams_thickness_rate, "1.3") // how fast its thickness changes (about this many swells a second)
QVR_TUNABLE(vr_gore_streams_spurt_rate, "70") // drops a second at its strongest (fewer as it weakens)
QVR_TUNABLE(vr_gore_streams_spurt_cone, "15") // degrees round its way out they spurt in
QVR_TUNABLE(vr_gore_streams_spurt_speed, "1.35") // their speed, times the stream's
QVR_TUNABLE(vr_gore_streams_spurt_life, "0.4") // seconds they live (fading all along), about
QVR_TUNABLE(vr_gore_streams_spurt_outliers, "0.12") // the share of them that live longer,
QVR_TUNABLE(vr_gore_streams_spurt_outlier_life, "1.15") // this many seconds, about
QVR_TUNABLE(vr_gore_streams_spurt_size, "0.525") // units across, about (1 unit: 3.8 cm)
QVR_TUNABLE(vr_gore_streams_splash_size, "1.25") // their size, times the spurts'
QVR_TUNABLE(vr_gore_streams_smooth, "0.25") // seconds the body's motion at the wound, and its way out, are smoothed over: the animation's jumps don't fling it into ribbons (0: none)
QVR_TUNABLE(vr_gore_streams_inherit, "0.35") // the share of the body's (smoothed) motion it and its spurts take (0.7 before; 1 as a real one)
QVR_TUNABLE(vr_gore_streams_break, "4") // a piece of it stretched to this many times its length as poured breaks off (fading from half that), and it is cut where the wound jumps (0: never)

// Gore > Bloody Footprints and Handprints
QVR_TUNABLE(vr_footprint_count, "16") // ... this many after it (1..32) (his 16, 8 before vr_cfg_version 184)
QVR_TUNABLE(vr_footprint_size, "1.6") // ... times your foot's size (0.5..2)
QVR_TUNABLE(vr_handprint_count, "8") // ... at most this many from a hand soaked full, fainter as its blood is used up (1..32) (his 8, 6 before vr_cfg_version 185)
QVR_TUNABLE(vr_handprint_size, "1.6") // ... times your hand's size (0.5..2)

// Gore > Sticking
QVR_TUNABLE(vr_gore_stick, "8") // gibs flung into a ceiling or a wall may stick there about this many seconds, then fall (0 never)
QVR_TUNABLE(vr_gore_stick_speed, "20") // units/s a gib must strike a wall or a ceiling at to stick (flung or thrown)

// Combat > Burning - Fire Particles
QVR_TUNABLE(vr_fire_particles_count, "8") // exact particles in each emission burst
QVR_TUNABLE(vr_fire_particles_frequency, "10") // bursts per second per flame model
QVR_TUNABLE(vr_fire_particles_origin, "0.2") // emission height along flame: 0 base, 1 tip
QVR_TUNABLE(vr_fire_particles_speed_min, "0.1") // horizontal outward speed, m/s
QVR_TUNABLE(vr_fire_particles_speed_max, "0.4")
QVR_TUNABLE(vr_fire_particles_up_min, "0.3") // upward speed in world axes, regardless of torch tilt
QVR_TUNABLE(vr_fire_particles_up_max, "0.9")
QVR_TUNABLE(vr_fire_particles_life_min, "0.25")
QVR_TUNABLE(vr_fire_particles_life_max, "0.65")
QVR_TUNABLE(vr_fire_particles_size, "2.5")
QVR_TUNABLE(vr_fire_particles_alpha, "1")
QVR_TUNABLE(vr_fire_particles_range, "1216")

// Graphics > Loot Beams
QVR_TUNABLE(vr_lootbeam_mag_min, "0.25") // a magazine's beam only fuller than this share of its rounds (0..1; 0: any not empty)
QVR_TUNABLE(vr_lootbeam_opacity, "0.15") // its brightness (0..1)
QVR_TUNABLE(vr_lootbeam_length, "1.5") // metres it rises from the thing's middle
QVR_TUNABLE(vr_lootbeam_thickness, "0.03") // metres across its bright core (its soft glow three times that)
QVR_TUNABLE(vr_lootbeam_saturation, "0.75") // its colours' saturation (0 white)
QVR_TUNABLE(vr_lootbeam_fade_in, "0.5") // seconds it takes to fade in once the thing has rested vr_lootbeam_settle seconds
QVR_TUNABLE(vr_lootbeam_settle, "0.3") // seconds a thing must lie still (within a few units) before its beam shows
QVR_TUNABLE(vr_lootbeam_near, "0.5") // metres (across the floor) from your head within which it fades out, not in your face as you pick it up (0: never)
QVR_TUNABLE(vr_lootbeam_far, "12") // metres beyond which it fades out (over the last quarter; 0: never)
QVR_TUNABLE(vr_lootbeam_hue_weapons, "40") // each category's hue (degrees): weapons gold
QVR_TUNABLE(vr_lootbeam_hue_weapons_empty, "0") // a reloadable weapon lying with its magazine empty (or out; reloading on): red, so it is known as needing ammo before it is grabbed (his note 2026-10-29); below 0: the weapons' hue
QVR_TUNABLE(vr_lootbeam_hue_mags, "190") // ... magazines cyan
QVR_TUNABLE(vr_lootbeam_hue_ammo, "55") // ... ammo yellow
QVR_TUNABLE(vr_lootbeam_hue_health, "0") // ... health red
QVR_TUNABLE(vr_lootbeam_hue_armor, "120") // ... armour green
QVR_TUNABLE(vr_lootbeam_hue_powerups, "285") // ... power-ups violet
QVR_TUNABLE(vr_lootbeam_hue_keys, "225") // ... keys and runes blue
QVR_TUNABLE(vr_lootbeam_hue_backpacks, "25") // ... backpacks orange
QVR_TUNABLE(vr_lootbeam_hue_toolgun, "305") // a dropped toolgun's (a weapon, but its own): magenta, found among many weapons (his note vrfiringrange_2026-10-23_21-18-02)
QVR_TUNABLE(vr_lootbeam_toolgun_length, "2") // a dropped toolgun's beam this many times vr_lootbeam_length

// Gore > Gore
QVR_TUNABLE(vr_gore_sound_vol_spurt, "0.75") // a stump's spurts
QVR_TUNABLE(vr_gore_sound_vol_pour, "0.75") // blood streams splattering on the floor
QVR_TUNABLE(vr_gore_sound_vol_tear, "0.75") // limbs and heads torn off
QVR_TUNABLE(vr_gore_sound_vol_squelch, "0.75") // a hand taking a gib or a dead body
QVR_TUNABLE(vr_gore_sound_vol_splash, "0.75") // your foot splashing into a pool of blood
QVR_TUNABLE(vr_gore_sound_vol_step, "0.75") // your wet steps after a pool
QVR_TUNABLE(vr_gore_sound_vol_slap, "0.75") // gibs slapping into walls
QVR_TUNABLE(vr_gore_sound_vol_choke, "0.75") // the chokes (vr_gore_sound_choke 1)
QVR_TUNABLE(vr_gore_sound_vol_drip, "0.35") // drops of blood hitting the floor: yours (vr_body_blood), the ceilings' and stuck gibs' (vr_gore_drips) (his 0.35, 1 before vr_cfg_version 182)

// Graphics > Models and Effects > Light Grid (vr_ambient.cpp, "The light grid")
QVR_TUNABLE(vr_model_light_grid_intensity, "1") // the probes' light on models and what's drawn beside them, times this
QVR_TUNABLE(vr_model_light_grid_cell, "32") // the probes' spacing, in world units (16..256; a change builds the map's grid again; a huge map's doubles until it fits)
QVR_TUNABLE(vr_model_light_grid_near, "64") // each surface's say over a probe is over its distance + this: less, the nearest surfaces count more (a change builds the map's grid again)
QVR_TUNABLE(vr_model_light_grid_relight_reach, "256") // modellight: a world surface relit in the game (a crater, a light out) has the light probes within this many units in front of it gathered again, so models follow the walls (0: none)
QVR_TUNABLE(vr_model_light_grid_mix, "0.5") // 0: only the map's lights' directional shading on models, 0.5: half of it under the light around them, 1: only the light around them
QVR_TUNABLE(vr_model_light_lava, "1") // how much lava lights models and what's drawn beside them, in its colour (0: none)
QVR_TUNABLE(vr_model_light_lava_range, "512") // ... out to this far, fading (up to 768)
QVR_TUNABLE(vr_model_light_slime, "0.35") // ... slime
QVR_TUNABLE(vr_model_light_slime_range, "384")
QVR_TUNABLE(vr_model_light_teleport, "0.35") // ... teleporters
QVR_TUNABLE(vr_model_light_teleport_range, "256")

// Flatscreen > Held Weapon
QVR_TUNABLE(vr_flat_gun_ahead, "16.5") // the held weapon, hipfire, at a level look: how far in front of the shoulder the arm hangs from it sits (-30..30 units; 14 off the old anchor)
QVR_TUNABLE(vr_flat_gun_down, "2") // the held weapon, hipfire, at a level look: how far below that shoulder it sits (-30..30; positive is lower; 12 off the old anchor, which stood 12 higher)
QVR_TUNABLE(vr_flat_gun_out, "1") // the held weapon, hipfire, at a level look: how far out at the holding hand's own side of that shoulder it sits (-30..30; 4 off the old anchor; negative brings it across)
QVR_TUNABLE(vr_flat_gun_out_down, "-4") // Gun Out looking straight down (-30..30): from vr_flat_gun_out at a level look along a smooth curve, the gun in towards the middle
QVR_TUNABLE(vr_flat_gun_out_up, "-4") // Gun Out looking straight up (-30..30), the same
QVR_TUNABLE(vr_flat_gun_out_crouch, "-2") // Gun Out at a level look crouched (-30..30), by how deep the crouch is; looking up or down goes from it to their own
QVR_TUNABLE(vr_flat_gun_down_crouch, "-5") // Gun Down crouched (-30..30; positive is lower): vr_flat_gun_down's place while crouched, blended in by how deep the crouch is, as vr_flat_gun_out_crouch is
QVR_TUNABLE(vr_flat_gun_ahead_crouch, "16.5") // Gun Forward crouched (-30..30): vr_flat_gun_ahead's place while crouched, blended in the same way
QVR_TUNABLE(vr_flat_gun_out_prone, "1") // Gun Out lying down (vr_flat_key_prone), at a level look, by how far down he is; looking down or up goes from it to vr_flat_gun_out_prone_down / _up (-30..30)
QVR_TUNABLE(vr_flat_gun_down_prone, "6") // Gun Down lying down, at a level look, taking over from the standing or crouched one by how far down he is (-30..30; positive is lower)
QVR_TUNABLE(vr_flat_gun_ahead_prone, "16.5") // Gun Forward lying down, at a level look, the same way (-30..30)
QVR_TUNABLE(vr_flat_gun_out_prone_down, "-4") // Gun Out lying down, looking straight down (-30..30): from vr_flat_gun_out_prone along the same smooth curve as vr_flat_gun_out_down
QVR_TUNABLE(vr_flat_gun_out_prone_up, "-4") // Gun Out lying down, looking straight up (-30..30)
QVR_TUNABLE(vr_flat_gun_down_prone_down, "2") // Gun Down lying down, looking straight down (-30..30; positive is lower)
QVR_TUNABLE(vr_flat_gun_down_prone_up, "2") // Gun Down lying down, looking straight up (-30..30; positive is lower)
QVR_TUNABLE(vr_flat_gun_ahead_prone_down, "16.5") // Gun Forward lying down, looking straight down (-30..30)
QVR_TUNABLE(vr_flat_gun_ahead_prone_up, "16.5") // Gun Forward lying down, looking straight up (-30..30)
// Lying down with a gun in each hand (no stance lifts them as it lifts one gun), on top of the prone pose above, by how far
// down he is, each hand its own: units forward, out at its own side and up (-30..30), and the drawn gun's turn in degrees
// (-45..45: pitch muzzle up, yaw muzzle out, roll its top out; drawn only, the shots keep the crosshair). Until 2026-11-09
// none: the guns hung a hand's width over the floor, their grips in it at a level look, tilted up and stopped.
QVR_TUNABLE(vr_flat_dual_prone_main_fwd, "-2") // the main hand's gun, dual wielding lying down: further forward (units)
QVR_TUNABLE(vr_flat_dual_prone_main_out, "0") // ... out at its side (units; negative: in)
QVR_TUNABLE(vr_flat_dual_prone_main_up, "8") // ... up (units)
QVR_TUNABLE(vr_flat_dual_prone_main_pitch, "0") // ... the drawn gun's muzzle turned up (degrees)
QVR_TUNABLE(vr_flat_dual_prone_main_yaw, "0") // ... turned out (degrees)
QVR_TUNABLE(vr_flat_dual_prone_main_roll, "0") // ... its top canted out (degrees)
QVR_TUNABLE(vr_flat_dual_prone_off_fwd, "-2") // the off hand's gun, the same
QVR_TUNABLE(vr_flat_dual_prone_off_out, "0")
QVR_TUNABLE(vr_flat_dual_prone_off_up, "8")
QVR_TUNABLE(vr_flat_dual_prone_off_pitch, "0")
QVR_TUNABLE(vr_flat_dual_prone_off_yaw, "0")
QVR_TUNABLE(vr_flat_dual_prone_off_roll, "0")
QVR_TUNABLE(vr_flat_toolgun_fwd, "0") // the toolgun in the main hand, flatscreen: drawn units forward (drawn only: the tool's ray stays the view's)
QVR_TUNABLE(vr_flat_toolgun_right, "0") // the toolgun in the main hand, flatscreen: drawn units out to the right (drawn only: the tool's ray stays the view's)
QVR_TUNABLE(vr_flat_toolgun_up, "0") // the toolgun in the main hand, flatscreen: drawn units up (drawn only: the tool's ray stays the view's)
QVR_TUNABLE(vr_flat_toolgun_pitch, "0") // the toolgun in the main hand, flatscreen: drawn degrees, muzzle up (drawn only: the tool's ray stays the view's)
QVR_TUNABLE(vr_flat_toolgun_yaw, "0") // the toolgun in the main hand, flatscreen: drawn degrees, muzzle to the right (drawn only: the tool's ray stays the view's)
QVR_TUNABLE(vr_flat_toolgun_roll, "0") // the toolgun in the main hand, flatscreen: drawn degrees, top to the right (drawn only: the tool's ray stays the view's)
QVR_TUNABLE(vr_flat_gun_collide, "1") // a held weapon goes back along the way into the body until it is out of the walls (0: it goes through)
QVR_TUNABLE(vr_flat_gun_near, "24") // the held weapon, hipfire: how far the drawn view may stand from his own head before the hands stop being kept on the drawn view and stay on the body (8..60 units; 24: the mode's camNear). The view at his eyes counts 0, a full crouch counts vr_flat_crouch_drop; the camera's own nudges (vr_flat_cam_fwd / _up / _side) are put back before the measure, so moving the eye does not read as "the view is somewhere else" and the gun keeps following it
QVR_TUNABLE(vr_flat_reach, "1") // times how far the hands sit from the head (0.25..3): the whole viewmodel's size
QVR_TUNABLE(vr_flat_pose_pitch, "65") // how far the hands follow the view up and down, in degrees (0..90; 90: the full look, as before)
QVR_TUNABLE(vr_flat_arm_hold, "1") // how far a drawn hand may sit from its arm's shoulder, times what the arm can hold it at (0..2; 0: no limit, the hands as placed)

// Flatscreen > Reload
QVR_TUNABLE(vr_flat_attach_reach_time, "0.25") // the flat-screen Attach key (vr_flatattach.cpp): seconds the free hand takes to the gun's mount (the impulse goes as it gets there); 0: at once, no trip
QVR_TUNABLE(vr_flat_attach_slide_time, "0.2") // and seconds the blade slides along the barrel, into its mount (on) or out of it in the hand (off)
QVR_TUNABLE(vr_flat_attach_return_time, "0.25") // and seconds the hand takes back to its pose
QVR_TUNABLE(vr_flat_attach_slide, "8") // and units the blade slides along the barrel
QVR_TUNABLE(vr_flat_reload_down, "0.3") // the flat-screen reload (vr_flatreload.cpp): seconds the gun's hand takes to the nearest hip holster (the rounds go in as it gets there)
QVR_TUNABLE(vr_flat_reload_hold, "0.2") // seconds it stays there
QVR_TUNABLE(vr_flat_reload_up, "0.3") // seconds it takes back to its pose (it fires again after it)
QVR_TUNABLE(vr_flat_reload_angle, "90") // degrees the gun turns muzzle-down at the holster (0..150)
QVR_TUNABLE(vr_flat_ssg_break_delay, "0.15") // vr_flat_ssg_break: seconds after the shot that empties it the super shotgun breaks open, its shells thrown out (his words 2026-11-10: "a tiny customizable delay")
QVR_TUNABLE(vr_flat_ssg_eject_delay, "0.05") // and seconds after it is drawn fully open (its barrels down, vr_reload_ssg_open_angle; its open pose eased in, vr_flat_ssg_open_in_time) its spent shells leave (his words 2026-11-10: "so that they eject when the SSG is fully open and the rotation has been completed")
QVR_TUNABLE(vr_flat_mag_eject_delay, "0.1") // vr_flat_mag_eject: seconds after the last round a magazine gun drops its empty magazine
QVR_TUNABLE(vr_flat_mag_eject_speed, "40") // and its push out of the well (units a second, on the hand's velocity; VR's eject button's 40)
QVR_TUNABLE(vr_flat_revolver_open_delay, "0.15") // vr_flat_revolver_eject: seconds after the shot that empties it the revolver's cylinder swings out, its spent shells thrown out (his words 2026-11-10)
QVR_TUNABLE(vr_flat_revolver_eject_delay, "0.1") // and seconds after its cylinder is fully out (the drawn swing, 0.14 s) its spent shells leave (his note 2026-11-10: not as it opens)
QVR_TUNABLE(vr_flat_reload_close_delay, "0.1") // seconds after the rounds go in at the hip the super shotgun snaps shut and the revolver's cylinder swings home (within the trip)
QVR_TUNABLE(vr_flat_ssg_open_pitch, "-60") // flat-screen play: the super shotgun broken open (fired empty, until the reload shuts it): the held gun's pose, degrees its muzzle tips down (negative: up) (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_ssg_open_yaw, "12") // flat-screen play: the super shotgun broken open (fired empty, until the reload shuts it): the held gun's pose, degrees it turns inward, towards the body's middle (the left hand's mirrored) (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_ssg_open_roll, "-15") // flat-screen play: the super shotgun broken open (fired empty, until the reload shuts it): the held gun's pose, degrees it rolls, its top inward (the left hand's mirrored) (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_ssg_open_fwd, "0") // flat-screen play: the super shotgun broken open (fired empty, until the reload shuts it): the held gun's pose, units it moves forward along the body's way (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_ssg_open_up, "-4") // flat-screen play: the super shotgun broken open (fired empty, until the reload shuts it): the held gun's pose, units it moves up (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_ssg_open_out, "0") // flat-screen play: the super shotgun broken open (fired empty, until the reload shuts it): the held gun's pose, units it moves outward, away from the body's middle (the left hand's mirrored) (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_ssg_open_in_time, "0.2") // flat-screen play: the super shotgun broken open (fired empty, until the reload shuts it): the held gun's pose, seconds it takes into that pose (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_ssg_open_out_time, "0.2") // flat-screen play: the super shotgun broken open (fired empty, until the reload shuts it): the held gun's pose, seconds it takes back out of it, once shut (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_rv_open_pitch, "-35") // flat-screen play: the revolver's cylinder swung out (fired empty, or the reload's): the held gun's pose, degrees its muzzle tips down (negative: up) (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_rv_open_yaw, "0") // flat-screen play: the revolver's cylinder swung out (fired empty, or the reload's): the held gun's pose, degrees it turns inward, towards the body's middle (the left hand's mirrored) (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_rv_open_roll, "-30") // flat-screen play: the revolver's cylinder swung out (fired empty, or the reload's): the held gun's pose, degrees it rolls, its top inward (the left hand's mirrored) (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_rv_open_fwd, "0") // flat-screen play: the revolver's cylinder swung out (fired empty, or the reload's): the held gun's pose, units it moves forward along the body's way (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_rv_open_up, "-2") // flat-screen play: the revolver's cylinder swung out (fired empty, or the reload's): the held gun's pose, units it moves up (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_rv_open_out, "1") // flat-screen play: the revolver's cylinder swung out (fired empty, or the reload's): the held gun's pose, units it moves outward, away from the body's middle (the left hand's mirrored) (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_rv_open_in_time, "0.2") // flat-screen play: the revolver's cylinder swung out (fired empty, or the reload's): the held gun's pose, seconds it takes into that pose (his words 2026-11-10; vr_flatreload.cpp)
QVR_TUNABLE(vr_flat_rv_open_out_time, "0.2") // flat-screen play: the revolver's cylinder swung out (fired empty, or the reload's): the held gun's pose, seconds it takes back out of it, once shut (his words 2026-11-10; vr_flatreload.cpp)
// Flatscreen > Procedural Reload (vr_flat_proc_reload; vr_flatprocreload.cpp, QC vr_flatreload.qc; flatprocreload 2026-11-28).
// Its keyframes' times and poses (the vr_flat_prl_*_time, tilt, gun, pouch, port, arc, approach, ease tunables before
// reloadsys, 2026-11-28): quakevr/data/reloads.txt (vr_reloadsys.hpp), edited by the Reload Studio.
QVR_TUNABLE(vr_flat_prl_failsafe, "0.6") // seconds after the round reaches the port without going in (a wall, a blocked hand) before the reload is cancelled (its round back in the pouch)
QVR_TUNABLE(vr_flat_prl_giveup, "1.5") // the server's failsafe (QC): seconds with nothing taken or loaded before it cancels the reload
// reloadcancel (his words 2026-12-10: "ensure that cancellation works immediately with the fire button, but that the weapon
// doesn't actually fire until it's in the right position/orientation"): a shot that cancels a procedural reload, or is
// fired while its end plays, is held back while the reload still tilts the gun (vr_flatprocreload.cpp sendFire).
QVR_TUNABLE(vr_flat_prl_shot_deg, "2") // the shot goes once the reload's turn of the gun off its own pose is within this many degrees
QVR_TUNABLE(vr_flat_prl_shot_units, "1") // and its move off its own place within this many units
QVR_TUNABLE(vr_flat_prl_shot_wait, "0.25") // the longest a shot waits (s): then the gun is put back in its own pose at once and the shot goes along its own aim
QVR_TUNABLE(vr_flat_prl_shot_rush, "2") // how many times faster the reload's end plays while a shot waits for it
QVR_TUNABLE(vr_flat_dual_reload_down, "0.25") // dualreload (vr_flat_dual_reload): seconds a hand takes down to a holster to put its gun in or draw it (the gun goes in or comes out as it gets there; / vr_reload_speed)
QVR_TUNABLE(vr_flat_dual_reload_up, "0.25") // and back to its pose (/ vr_reload_speed)
QVR_TUNABLE(vr_flat_dual_reload_pause, "0.1") // seconds after a gun's reload before the hands go to the holsters (its end keys play out; / vr_reload_speed)
QVR_TUNABLE(vr_reload_speed, "1") // reloadstudio2 (his ask 2026-11-28): every procedural reload played this much faster (x its gun's own speed in reloads.txt; 0.5..3); never slows movement
QVR_TUNABLE(vr_flat_ammo_pouch_x, "-1") // flat-screen play's ammo pouch (shown with vr_flat_proc_reload): units it sits forward of the headset's place
QVR_TUNABLE(vr_flat_ammo_pouch_y, "0") // and to the right
QVR_TUNABLE(vr_flat_ammo_pouch_z, "0") // and up
QVR_TUNABLE(vr_flat_ammo_pouch_pitch, "0") // and degrees it turns on the headset's turn (pitch)
QVR_TUNABLE(vr_flat_ammo_pouch_yaw, "0") // (yaw)
QVR_TUNABLE(vr_flat_ammo_pouch_roll, "0") // (roll)
QVR_TUNABLE(vr_flat_ammo_pouch_scale, "0.9") // and its size (instead of vr_ammo_pouch_scale)

// Flatscreen > Force Grab (vr_flatfgrab.cpp; his note 2026-11-10)
QVR_TUNABLE(vr_flat_fg_pose, "1") // E's hand turns its palm to the object and opens before the grab (0: the grab at once, no pose)
QVR_TUNABLE(vr_flat_fg_turn_time, "0.12") // seconds the palm takes to turn out and the fingers to open, before the grab starts
QVR_TUNABLE(vr_flat_fg_detach_time, "0.15") // seconds more for a hand on a held gun's two-handed grip to let go of it first
QVR_TUNABLE(vr_flat_fg_release_time, "0.2") // seconds the hand takes back to its own pose once the object is caught or missed
QVR_TUNABLE(vr_flat_fg_fwd, "0.8") // the grabbing hand: in front of its shoulder, a share of the arm's reach
QVR_TUNABLE(vr_flat_fg_out, "0.15") // out at its own side, a share of the arm's reach (away from a held gun)
QVR_TUNABLE(vr_flat_fg_down, "-0.05") // below its shoulder, a share of the arm's reach (negative: above; on the screen's edge at 0.3 out, 0.1 down)
QVR_TUNABLE(vr_flat_fg_palm_aim, "1") // how much the palm turns to the object (0: straight ahead along the view)
QVR_TUNABLE(vr_flat_fg_finger_tilt, "20") // degrees the fingers lean out from straight up, about the palm's normal

// Flatscreen > Held Props (vr_flatfgrab.cpp, vr_held.cpp; his note 2026-11-10)
QVR_TUNABLE(vr_flat_carry_pose, "2") // a prop held in one hand: 2 in the fist, in the guard (strikes with V / its fire button); 1 held up in front; 0 the empty hand's pose, hung or the guard
QVR_TUNABLE(vr_flat_carry_time, "0.2") // seconds into and out of that pose
QVR_TUNABLE(vr_flat_carry_fwd, "0.55") // the hand: in front of its shoulder, a share of the arm's reach
QVR_TUNABLE(vr_flat_carry_out, "0.15") // out at its own side, a share of the arm's reach
QVR_TUNABLE(vr_flat_carry_down, "0.35") // below its shoulder, a share of the arm's reach
QVR_TUNABLE(vr_flat_carry_pitch, "10") // degrees its fingers point down from the view's pitch
QVR_TUNABLE(vr_flat_carry_yaw, "10") // degrees it turns in towards the middle (mirrored for the left hand)
QVR_TUNABLE(vr_flat_carry_roll, "45") // degrees it rolls its palm up (mirrored for the left hand)
QVR_TUNABLE(vr_flat_prop_melee, "1") // a prop held in the fist strikes with the overhead swing (as a weapon); 0: the fist's punch
QVR_TUNABLE(vr_flat_prop_v, "1") // V strikes with the hand holding a prop (the main hand's first); 0: V is always the main hand's
QVR_TUNABLE(vr_flat_pinch_up, "4.5") // cm up the fist, towards the thumb, a flat player holds what is too small to be seen in it (a chunk of brain, a tooth)
QVR_TUNABLE(vr_flat_bulk_least, "30") // a gib or a head at least this long (cm, its box's corner to corner) is held one way, by its shape, however it lay; a limb always
QVR_TUNABLE(vr_flat_bulk_share, "20") // percent of the screen a thing held in one hand may cover (its outline's): one that covers more, or any of the screen's middle third, is held low and out
QVR_TUNABLE(vr_flat_bulk_fwd, "0.5") // that hand's wanted place: in front of its shoulder, a share of the arm's reach (moved from there as far as the thing's size needs)
QVR_TUNABLE(vr_flat_bulk_out, "0.3") // out at its own side
QVR_TUNABLE(vr_flat_bulk_down, "0.4") // below its shoulder
QVR_TUNABLE(vr_flat_bulk_pitch, "70") // degrees its knuckles point down from the view (90: what stands up out of the fist points straight ahead)
QVR_TUNABLE(vr_flat_bulk_yaw, "25") // degrees it is turned out to its own side (mirrored for the left hand)
QVR_TUNABLE(vr_flat_torch_upright, "1") // a torch held in one hand is turned flame up (the hand turns with it); 0: as the grip took it
// A lit torch in one hand, a nail weapon in the other (nailgun, super nailgun, nail pistol): the torch held with its flame at
// the muzzle, so the nails go through it and come out lava nails (vr_flatfgrab.cpp torchNailPose; his words 2026-12-01)
QVR_TUNABLE(vr_flat_torchnail, "1") // 1: the torch to the muzzle; 0: off
QVR_TUNABLE(vr_flat_torchnail_time, "0.25") // seconds into and out of that pose
QVR_TUNABLE(vr_flat_torchnail_fwd, "20") // units: the flame's point (the game's: the head and 8 up) ahead of the muzzle along the shot
QVR_TUNABLE(vr_flat_torchnail_out, "-3") // units: ... out to the torch's side
QVR_TUNABLE(vr_flat_torchnail_up, "0") // units: ... above the shot's line
QVR_TUNABLE(vr_flat_torchnail_tilt, "45") // degrees the stick leans from the gun's up in towards the gun
QVR_TUNABLE(vr_flat_torchnail_lean, "20") // degrees the stick leans forward along the shot
QVR_TUNABLE(vr_flat_wuipoint, "1") // 1: at a world menu panel (func_vr_worldui) with both hands empty, the main hand points at its cursor and the off hand rests at his side; 0 off
QVR_TUNABLE(vr_flat_wuipoint_time, "0.25") // seconds into and out of that pose
QVR_TUNABLE(vr_flat_wuipoint_fwd, "0.7") // the pointing hand: in front of its shoulder, a share of the arm's reach
QVR_TUNABLE(vr_flat_wuipoint_out, "-0.1") // ... out at its own side, a share of the arm's reach
QVR_TUNABLE(vr_flat_wuipoint_down, "0") // ... below its shoulder, a share of the arm's reach
QVR_TUNABLE(vr_flat_wuipoint_yaw, "0") // degrees its finger aims to the right of the cursor (mirrored for the left hand)
QVR_TUNABLE(vr_flat_wuipoint_pitch, "0") // degrees its finger aims below the cursor
QVR_TUNABLE(vr_flat_wuipoint_roll, "30") // degrees it rolls about its finger from palm down, the palm turning in
QVR_TUNABLE(vr_flat_wuipoint_click_time, "0.2") // seconds of the click's poke (out and back) at each press of attack
QVR_TUNABLE(vr_flat_wuipoint_click_reach, "6") // units the poke reaches towards the cursor (the screen's middle)
QVR_TUNABLE(vr_flat_wuipoint_click_hold, "0.12") // seconds the poke stays at full reach after the attack button is released (the hand stays out while it is held)
QVR_TUNABLE(vr_flat_wuipoint_click_fwd, "0") // units the poked hand moves forward (along the view) at full poke, on top of its reach
QVR_TUNABLE(vr_flat_wuipoint_click_right, "-1") // units the poked hand moves right at full poke
QVR_TUNABLE(vr_flat_wuipoint_click_up, "0") // units the poked hand moves up at full poke
QVR_TUNABLE(vr_flat_wuipoint_click_pitch, "0") // degrees the poked hand pitches at full poke
QVR_TUNABLE(vr_flat_wuipoint_click_yaw, "0") // degrees the poked hand yaws at full poke
QVR_TUNABLE(vr_flat_wuipoint_click_roll, "-25") // degrees the poked hand rolls at full poke
QVR_TUNABLE(vr_flat_wuitext_glow, "0.4") // world menu panels: share of the screen text glow and panel glow kept (1: as the other CRT boards)
QVR_TUNABLE(vr_flat_wuitext_sharp, "3") // world menu panels: texture levels sharper than the other boards read (0: as them; the text's edges)
QVR_TUNABLE(vr_flat_wuitext_title, "1.25") // world menu panels: a section header row's size (a section inside a page), times the row text's
QVR_TUNABLE(vr_flat_wuitext_head, "1.75") // world menu panels: the page's name over the rows ("Turning and Looking"): its size, times the row text's; drawn centred on the rows
QVR_TUNABLE(vr_flat_wuitext_head_above, "4") // world menu panels: the page name's space above it, menu pixels
QVR_TUNABLE(vr_flat_wuitext_head_below, "8") // world menu panels: the page name's space between it and the first row, menu pixels
QVR_TUNABLE(vr_flat_wuipoint_rest_fwd, "0.05") // the resting hand: in front of its shoulder, a share of the arm's reach
QVR_TUNABLE(vr_flat_wuipoint_rest_out, "0.25") // ... out at its own side, a share of the arm's reach
QVR_TUNABLE(vr_flat_wuipoint_rest_down, "0.85") // ... below its shoulder, a share of the arm's reach
QVR_TUNABLE(vr_flat_wuipoint_rest_pitch, "70") // degrees its fingers point down from level
QVR_TUNABLE(vr_flat_wuipoint_rest_yaw, "0") // degrees it turns in towards the middle (mirrored for the right hand)
QVR_TUNABLE(vr_flat_wuipoint_rest_roll, "0") // degrees it rolls its palm in towards the body (mirrored for the right hand)
QVR_TUNABLE(vr_flat_wuipoint_off, "1") // 1: the main hand busy, the off hand points at a world menu panel (flathandpress); 0: the main hand only
QVR_TUNABLE(vr_flat_wuipoint_2h, "1") // 1: a weapon held in both hands, its grip's hand lets go of it and points (flathandpress); 0 not
// Flatscreen > Button Press (vr_flatpress.cpp; flathandpress, his words 2026-12-05: "when the player has one free hand or is
// holding a single weapon with two hands and they're looking at a button and near it, the free hand or off hand will
// automatically (smoothly and quickly) point towards the button with an open palm and goes forward a bit so that as the
// player moves towards the button the hand will physically press it"). The hand: vr_flathand.cpp's pick.
QVR_TUNABLE(vr_flat_press, "1") // 1: a free hand reaches for a wall button looked at nearby, open palm to it, and presses it as you walk in; 0 off
QVR_TUNABLE(vr_flat_press_dist, "56") // units: from the eye to the button's nearest point, at most
QVR_TUNABLE(vr_flat_press_cone, "30") // degrees off the view's middle the button's middle may be
QVR_TUNABLE(vr_flat_press_keep_dist, "16") // units more the reach keeps a button it has (hysteresis)
QVR_TUNABLE(vr_flat_press_keep_cone, "12") // degrees more the reach keeps a button it has (hysteresis)
QVR_TUNABLE(vr_flat_press_in_time, "0.15") // seconds the hand takes out to the button
QVR_TUNABLE(vr_flat_press_out_time, "0.25") // seconds it takes back
QVR_TUNABLE(vr_flat_press_reach, "0.9") // the hand out from its shoulder towards the button at most, a share of the arm's reach
QVR_TUNABLE(vr_flat_press_push, "2") // units the hand may go past the button's face (so that it touches it)
QVR_TUNABLE(vr_flat_press_fwd, "2.5") // units the hand's place moves forward (along the view) off the pose
QVR_TUNABLE(vr_flat_press_right, "1") // units it moves to its own side
QVR_TUNABLE(vr_flat_press_up, "-1.5") // units it moves up
QVR_TUNABLE(vr_flat_press_pitch, "15") // degrees the fingers tip forward towards the button from straight up
QVR_TUNABLE(vr_flat_press_yaw, "10") // degrees the palm turns out off facing the button (mirrored for the left hand)
QVR_TUNABLE(vr_flat_press_roll, "15") // degrees the fingers lean out about the palm's normal (mirrored for the left hand)
QVR_TUNABLE(vr_flat_press_open, "1") // how open the hand is, 0..1 (1: the fingers straight)
QVR_TUNABLE(vr_flat_press_thumb, "1") // pressthumb: how open its thumb is with it, 0..1 (0: curled in, flat play's closed thumb)
QVR_TUNABLE(vr_flat_press_thumb_out, "0") // ... degrees more the thumb is spread out from the index finger, at its base, in the palm's plane (0: straight, his pick)
QVR_TUNABLE(vr_flat_press_off, "1") // 1: the main hand busy, the off hand presses; 0: the main hand only
QVR_TUNABLE(vr_flat_press_2h, "1") // 1: a weapon held in both hands, its grip's hand lets go of it and presses; 0 not
QVR_TUNABLE(vr_flat_press_hand_only, "1") // 1: a button a hand reaches for is pressed by the hand alone (the body's touch waits); 0: the body's touch too
QVR_TUNABLE(vr_flat_press_center, "1") // 1: the palm aimed at the button face's middle (an automatic correction under the offsets); 0: at the face's point nearest the shoulder
QVR_TUNABLE(vr_flat_press_center_max, "16") // units the automatic correction moves the palm along the face (left/right/up/down) at most
QVR_TUNABLE(vr_flat_press_cross, "4") // units the reaching hand may go past the body's middle (the arm's IK kept sane), at most
QVR_TUNABLE(vr_flat_press_switch_margin, "6") // degrees nearer the view's middle another button must be to take the hand from the one it has (hysteresis)
QVR_TUNABLE(vr_flat_press_switch_time, "0.15") // seconds the hand takes from one button to the next
QVR_TUNABLE(vr_flat_press_switch_wide, "1") // 1: while the hand is out, another button within the keep cone (cone + keep cone) takes it over; 0: only within the cone
QVR_TUNABLE(vr_flat_press_grace, "0.25") // seconds a reached-for button keeps the hand out after it stops being looked at (the crosshair between two buttons); 0: none
QVR_TUNABLE(vr_flat_press_depth, "0.6") // share of the arm's reach the hand keeps into the button's face when out of reach and off to the side; below it the arm turns towards the button (0: the old way, the hand can fold back to the chest)
QVR_TUNABLE(vr_flat_press_glide, "0.08") // seconds the hand's place takes to follow its target (critically damped); 0: no smoothing
QVR_TUNABLE(vr_flat_regrip_wait, "0.1") // seconds at most a hand's pose (button, panel, force grab, throw guide, swim) waits on its way out while a two-handed grip takes the hand back under it (it then goes straight to the grip); 0: no wait; below 0: the old way (out to the side first, then the grip)
// Flatscreen > Front Kick (vr_flatkick.cpp, the game's VR_FlatKick in vr_melee_bash.cpp; flatkick, his words 2026-12-01:
// "Make every aspect of the feature customizable/tunable, including timing for the various parts of the animation and
// the effect on the camera and other limbs"). The parts' times and curves, the leg, the trunk, the hands, the view, the
// game's numbers (times the two-handed shove's) and the torso aim.
// flatkick2 (his words 2026-12-01, words_1201h: "two separate motions that are chained one after the other ... knee gets
// raised up to the torso, and then I extend the leg and kick"): the chamber and the extension each have their own time,
// curve and body share (the trunk, the hands, the view), handed over by vr_flat_kick_handoff; the leg may stretch.
QVR_TUNABLE(vr_flat_kick_chamber_time, "0.2") // Seconds the kicking knee takes up into the chamber (the knee to the chest, the foot under it).
QVR_TUNABLE(vr_flat_kick_extend_time, "0.08") // Seconds the leg takes out to the target; the game's kick lands at its end.
QVR_TUNABLE(vr_flat_kick_handoff, "0.2") // The hand-off: the extension starts this share of the chamber's time before the chamber ends (0: one after the other).
QVR_TUNABLE(vr_flat_kick_hold_time, "0.1") // Seconds the leg stays out.
QVR_TUNABLE(vr_flat_kick_retract_time, "0.1") // Seconds the leg takes back into the chamber.
QVR_TUNABLE(vr_flat_kick_recover_time, "0.14") // Seconds the foot takes back down to the floor (the body and the view settle with it).
QVR_TUNABLE(vr_flat_kick_anim_speed, "1") // Every part of the kick played this many times faster.
QVR_TUNABLE(vr_flat_kick_chamber_ease, "2") // The chamber's ease out (1 linear; higher: faster at first).
QVR_TUNABLE(vr_flat_kick_extend_ease, "3") // The extension's ease out (1 linear; higher: snappier).
QVR_TUNABLE(vr_flat_kick_retract_ease, "2") // The retraction's ease in and out (1 linear).
QVR_TUNABLE(vr_flat_kick_recover_ease, "2") // The recovery's ease in and out (1 linear).
QVR_TUNABLE(vr_flat_kick_cooldown, "0.7") // Base seconds between kicks (at least the animation). Desktop scales 0.70 s to 0.85 s.
QVR_TUNABLE(vr_flat_kick_leg, "1") // Which leg kicks: 1 the right, 0 the left.
QVR_TUNABLE(vr_flat_kick_body_chamber_ease, "2") // The trunk's, the hands' and the view's ease into the chamber (1 linear; higher: faster at first).
QVR_TUNABLE(vr_flat_kick_body_extend_ease, "3") // The trunk's, the hands' and the view's ease into the extension (1 linear; higher: snappier).
QVR_TUNABLE(vr_flat_kick_chamber_knee, "60") // Degrees the thigh rises over level at the chamber's peak (the knee up to the chest).
QVR_TUNABLE(vr_flat_kick_chamber_fold, "145") // Degrees the knee folds the shin back off the thigh's line in the chamber (the foot under the knee).
QVR_TUNABLE(vr_flat_kick_reach, "1.5") // The leg out: this share of its length from the hip to the foot (over 1: the leg stretches, up to Max Stretch).
QVR_TUNABLE(vr_flat_kick_stretch, "1.5") // The kicking leg's thigh and shin lengthen up to this many times their length to reach the target (1: none).
QVR_TUNABLE(vr_flat_kick_height, "0.8") // With nothing to aim at (a client of another server): the foot this share of the leg's length over the hip.
QVR_TUNABLE(vr_flat_kick_aim_up, "6") // Units the drawn foot goes over the torso height it aims at (his words: "almost hit the middle of the screen").
QVR_TUNABLE(vr_flat_kick_foot_out, "1") // Units the kicking foot is out to its side (negative: across).
QVR_TUNABLE(vr_flat_kick_toes_up, "0.85") // The kicking foot's toes up off the shin (0 pointed along it, 1 straight up: the sole to the target).
QVR_TUNABLE(vr_flat_kick_lean_chamber, "6") // Degrees the trunk leans back at the chamber's peak (his words: "slightly tilt my torso back").
QVR_TUNABLE(vr_flat_kick_lean, "18") // Degrees the trunk leans back at full extension (his words: "even further").
QVR_TUNABLE(vr_flat_kick_hands_down_chamber, "1") // Units both hands go down at the chamber's peak.
QVR_TUNABLE(vr_flat_kick_hands_back_chamber, "3") // Units both hands go back at the chamber's peak (his words: "pull my hands backwards a little bit").
QVR_TUNABLE(vr_flat_kick_hands_down, "8") // Units both hands go down at full extension (his words: "pull my hands down even further").
QVR_TUNABLE(vr_flat_kick_hands_back, "5") // Units both hands go back at full extension.
QVR_TUNABLE(vr_flat_kick_hands_apart, "1.5") // Units each hand goes out to its side at the kick's height.
QVR_TUNABLE(vr_flat_kick_cam_follow, "1") // How much of the body's motion the view follows (0 none).
QVR_TUNABLE(vr_flat_kick_cam_chamber_pitch, "-1") // Degrees the view tips at the chamber's peak (negative: up): the chamber's small move.
QVR_TUNABLE(vr_flat_kick_cam_chamber_back, "1") // Units the eye goes back at the chamber's peak.
QVR_TUNABLE(vr_flat_kick_cam_chamber_down, "0.5") // Units the eye goes down at the chamber's peak.
QVR_TUNABLE(vr_flat_kick_cam_pitch, "-1.5") // Degrees the view tips at full extension (negative: up, with the lean back).
QVR_TUNABLE(vr_flat_kick_cam_roll, "2") // Degrees the view rolls toward the kicking leg's side at full extension.
QVR_TUNABLE(vr_flat_kick_cam_back, "3") // Units the eye goes back at full extension.
QVR_TUNABLE(vr_flat_kick_cam_down, "3") // Units the eye goes down at full extension (the lean back lowers the head).
QVR_TUNABLE(vr_flat_kick_cam_impact_pitch, "-2.5") // The impact's jolt: degrees the view tips as the foot lands (negative: up), then settles.
QVR_TUNABLE(vr_flat_kick_cam_impact_back, "2") // The impact's jolt: units the eye goes back as the foot lands, then settles.
QVR_TUNABLE(vr_flat_kick_cam_settle, "0.22") // Seconds the impact's jolt takes to settle.
QVR_TUNABLE(vr_flat_kick_stamina, "1.5") // Times the base two-hand stamina cost.
QVR_TUNABLE(vr_flat_kick_push, "1.5") // Times base two-hand push.
QVR_TUNABLE(vr_flat_kick_knockdown, "1.75") // Times the base knockdown chance. On a flat screen times vr_flat_kick_scale_knockdown too (together 2).
QVR_TUNABLE(vr_flat_kick_damage, "2") // Times base damage. On a flat screen times vr_flat_kick_scale_damage too (together 2.5).
QVR_TUNABLE(vr_flat_kick_scale_damage, "1.25") // A flat-screen player's kick: its damage times this more (a headset's kick shares the numbers above).
QVR_TUNABLE(vr_flat_kick_scale_knockdown, "1.1428572") // And its knockdown chance (with vr_flat_kick_knockdown 1.75: 2).
QVR_TUNABLE(vr_flat_shove_scale_stamina, "0.5") // A flat-screen player's shove: its stamina, times the headset's shove's.
QVR_TUNABLE(vr_flat_shove_scale_push, "1.1") // And its push (times Shove Push too).
QVR_TUNABLE(vr_flat_shove_scale_damage, "0.5") // And its damage (times Shove Damage too); a light monster's pause after it is shorter with it.
QVR_TUNABLE(vr_flat_shove_scale_knockdown, "0.5") // And its knockdown chance.
QVR_TUNABLE(vr_flat_kick_quad_damage, "1.5") // With Quad Damage on: the kick's (and the stomp's) damage times this on top of quad's own (his words: 1.5x).
QVR_TUNABLE(vr_flat_kick_quad_push, "1.5") // With Quad Damage on: how hard the kick throws what it reaches back, times this (his words: 1.5x).
QVR_TUNABLE(vr_flat_kick_sweep_reach, "1.3") // How far the kick reaches, times the headset shove's (the flat shove's is Shove Reach).
QVR_TUNABLE(vr_flat_kick_sweep_width, "1.15") // How wide the kick's sweep is round its line, times the headset shove's.
QVR_TUNABLE(vr_flat_kick_sweep_side, "4") // Units the kick's sweep is moved toward the kicking leg (kickaim2: where the drawn foot lands; 0: his middle).
QVR_TUNABLE(vr_flat_kick_aim_cone, "25") // The torso aim's cone: what is within this many degrees of the look (level) is aimed at.
QVR_TUNABLE(vr_flat_kick_aim_range, "0") // The torso aim's range in units (to the target's box); 0: the sweep's reach plus Aim: Margin (kickaim2).
QVR_TUNABLE(vr_flat_kick_aim_margin, "4") // With Aim: Range 0: units past the sweep's reach the torso aim still locks on.
QVR_TUNABLE(vr_flat_kick_aim_torso, "0.6") // The height the kick goes for: this share of the target's box up from its bottom (kickaim2: 0.6 is a grunt's and an ogre's mid torso, a dog's back; 0.65 went over a dog).
QVR_TUNABLE(vr_flat_kick_aim_own, "0.55") // Nothing there to aim at: the height the kick goes for, this share of his own box up from its bottom.
QVR_TUNABLE(vr_flat_kick_tilt_share, "0.4") // The camera's share of the kick's way (kickaim): its pitch off level times this tilts the kick down or up, each capped (0: always level).
QVR_TUNABLE(vr_flat_kick_tilt_down, "20") // Degrees: the most the camera tilts the kick down (looking down at a body on the floor).
QVR_TUNABLE(vr_flat_kick_tilt_up, "60") // Degrees: the most the camera tilts the kick up (mpgame: 60, the kick following the look up to Aim: Highest).
QVR_TUNABLE(vr_flat_kick_tilt_up_share, "1") // mpgame (his MP notes 2026-12-07: "look up = kick higher"): the camera's share of the kick's way up (Camera Share stays the down one): 1, the foot's line from the hip turned up as far as the camera looks up.
QVR_TUNABLE(vr_flat_kick_aim_max, "50") // mpgame: units over his feet the kick goes for at most (a grunt's head: the kick looking up stops there; flat and VR, the server's aim).
QVR_TUNABLE(vr_flat_kick_tilt_yaw, "8") // Degrees: the most the camera turns the kick to a side off its front (the flat kick's front is the view's own: none there).
QVR_TUNABLE(vr_flat_kick_ragdoll_speed, "1.25") // The kick's stagger on an active ragdoll this many times faster (and farther) than a shove's of the same push.
QVR_TUNABLE(vr_flat_kick_foot_radius, "2") // Units: the kicking foot stops this far short of a wall or a prop it meets (its contact is a melee hit there).
QVR_TUNABLE(vr_flat_kick_strike_speed, "7") // M/s: the kicking foot's speed on an armed enemy's weapon, read as a punch's (kickmelee; a jumping kick's times vr_flat_kick_jump_push).
QVR_TUNABLE(vr_flat_kick_disarm_exact, "1") // kickdisarm2: 1 the kick disarms only when its foot meets the weapon's own shape (vr_flat_kick_disarm_margin) off the enemy's torso (vr_flat_kick_disarm_torso); 0 the punch's broader strike test (the weapon or its gun hand, padded).
QVR_TUNABLE(vr_flat_kick_disarm_margin, "2") // kickdisarm2: units: the kicking foot (a ball of vr_flat_kick_foot_radius) disarms only this close to the weapon's own shape (vr_flat_kick_disarm_exact).
QVR_TUNABLE(vr_flat_kick_disarm_torso, "8") // kickdisarm2: units: the kicking foot's centre meeting the weapon under this far sideways from the enemy's middle (and under vr_flat_kick_disarm_front in front of it) is on its torso: a gun held against its chest is pressed into it, a body hit.
QVR_TUNABLE(vr_flat_kick_disarm_spot, "1") // kickdisarm3: 1 the kick also disarms when its spot (Show Front Kick Spot's marker, where the blow lands) is on the weapon as he sees it: the line from his eyes to the spot within vr_flat_kick_disarm_margin of the weapon's own shape (the torso zone not asked: the blow lands on the gun); 0 only the foot's drawn path.
QVR_TUNABLE(vr_flat_kick_disarm_front, "22") // kickdisarm2: units: ... and under this far in front of its middle (a held gun's barrel sticking out farther is knocked away).
QVR_TUNABLE(vr_flat_blow_prop_speed, "267") // Units a second: a kick or a flat shove meets a loose prop at this speed times the blow's push (the kick's x1.5; 267: 160 before vr_flat_shove_push went 1 -> 0.6, the props' push kept).
QVR_TUNABLE(vr_flat_blow_prop_mass, "40") // Kg behind a kick or a flat shove on a prop: a prop that much heavier takes that much less of the blow's speed (0: all of it).
QVR_TUNABLE(vr_flat_blow_prop_least, "40") // Units a second: vr_flat_kick_hit_test's least speed for a kicked or shoved prop (a crate, a barrel).
QVR_TUNABLE(vr_flat_blow_miss_stamina, "0.2") // A kick or a flat shove that meets nothing (no enemy, prop or wall) costs this share of its stamina.
// kickmomentum (his words 2026-12-01, words_1201flat4 item 1: "add a cvar/tunable for the momentum transfer to ragdolls
// when I kick/shove them, and make it 0.35x of what it is now by default"): standing still the push is unchanged.
QVR_TUNABLE(vr_flat_blow_momentum, "0.35") // A kick or a flat shove while you run at an enemy: this share of the running carry (vr_shove_run_carry: your speed along the blow) goes into its launch, stagger and knockdown (1: as before kickmomentum; 0: none, a standing blow's push only).
QVR_TUNABLE(vr_flat_blow_tired_at, "0.3") // Below this share of the stamina bar the kick and the flat shove play slower (Tired Speed .. Exhausted Speed).
QVR_TUNABLE(vr_flat_blow_tired_fast, "0.8") // The kick's and the flat shove's animation speed just below Tired Below.
QVR_TUNABLE(vr_flat_blow_tired_slow, "0.5") // The kick's and the flat shove's animation speed with no stamina left.
// jumpkick (his words 2026-12-01, words_1201n item 4: "Add postion/rotation tweaks for the target and foot for jumping kicks
// specifically, I want to rotate the heel a bit inwards. Also add damage/push/stamina multipliers for jumping kick, make them
// all 1.2x to begin with"): a kick pressed in the air. Its leg keeps to the body (not the jump's legs); these on top.
QVR_TUNABLE(vr_flat_kick_jump_target_fwd, "0") // Jumping kick: units the target (full extension) moves forward.
QVR_TUNABLE(vr_flat_kick_jump_target_out, "0") // Jumping kick: units the target moves out to the kicking leg's side (negative: across).
QVR_TUNABLE(vr_flat_kick_jump_target_up, "-10") // Jumping kick: units the target moves up.
QVR_TUNABLE(vr_flat_kick_jump_target_yaw, "0") // Jumping kick: degrees the leg's line to the target turns in (towards the other leg) about the hip.
QVR_TUNABLE(vr_flat_kick_jump_target_pitch, "0") // Jumping kick: degrees the leg's line to the target tips up about the hip.
QVR_TUNABLE(vr_flat_kick_jump_foot_fwd, "0") // Jumping kick: units the kicking foot moves forward through the whole kick.
QVR_TUNABLE(vr_flat_kick_jump_foot_out, "0") // Jumping kick: units the kicking foot moves out to its side through the whole kick.
QVR_TUNABLE(vr_flat_kick_jump_foot_up, "0") // Jumping kick: units the kicking foot moves up through the whole kick.
QVR_TUNABLE(vr_flat_kick_jump_foot_yaw, "0") // Jumping kick: degrees the kicking foot turns about the up axis, the sole towards the other leg.
QVR_TUNABLE(vr_flat_kick_jump_foot_pitch, "0") // Jumping kick: degrees the kicking foot tips its toes forward (towards the target).
QVR_TUNABLE(vr_flat_kick_jump_foot_roll, "-50") // Jumping kick: degrees the kicking foot turns about the shin, the heel in (towards the other leg); the sole stays level with the shin.
QVR_TUNABLE(vr_flat_kick_jump_stamina, "1.2") // Jumping kick: its stamina, times the ground kick's.
QVR_TUNABLE(vr_flat_kick_jump_push, "1.2") // Jumping kick: its push, times the ground kick's.
QVR_TUNABLE(vr_flat_kick_jump_damage, "1.2") // Jumping kick: its damage, times the ground kick's.
QVR_TUNABLE(vr_flat_kick_jump_hold, "1") // Jumping kick: 1 the leg stays out through the air until it meets something (the blow then) or just before landing; 0 a ground kick's timing.
QVR_TUNABLE(vr_flat_kick_jump_hold_max, "2") // Jumping kick: seconds the leg stays out in the air at most (a long fall).
QVR_TUNABLE(vr_flat_kick_jump_retract_height, "12") // Jumping kick: units over the ground (traced under his feet, falling) where the held leg starts back (it takes vr_flat_kick_retract_time to come in).
QVR_TUNABLE(vr_flat_kick_stomp_pitch, "45") // Stomp (kickstomp): the camera's pitch (degrees down) from which the kick key stomps instead of kicking (on the ground; 90: never).
QVR_TUNABLE(vr_flat_kick_stomp_ahead, "8") // Stomp: units ahead of the player's middle where the foot comes down.
QVR_TUNABLE(vr_flat_kick_stomp_radius, "1") // Stomp: units around that spot a knocked-down enemy or a corpse must lie within to be stomped.
QVR_TUNABLE(vr_flat_kick_stomp_damage, "1.5") // Stomp: its damage, times a punch's (Melee: Fist Damage times the melee multiplier and quad's).
QVR_TUNABLE(vr_flat_kick_stomp_stamina, "0.4") // Stomp: its stamina, times the front kick's (a miss pays Blows: Miss Stamina of it).
QVR_TUNABLE(vr_flat_kick_stomp_foot_up, "3") // Stomp: units the drawn foot comes down over the floor or the body stomped.
QVR_TUNABLE(vr_flat_kick_stomp_body, "0.3") // Stomp: the share of the kick's trunk lean and view move (back, down, roll) a stomp makes.
QVR_TUNABLE(vr_flat_kick_stomp_raise_time, "0.18") // Stomp (stomp2): Seconds the stomping knee takes up (the raise; the stomp's first part).
QVR_TUNABLE(vr_flat_kick_stomp_raise_ease, "2") // Stomp (stomp2): The raise's ease out (1 linear; higher: the knee snaps up faster at first).
QVR_TUNABLE(vr_flat_kick_stomp_knee, "70") // Stomp (stomp2): Degrees the thigh rises over level at the raise's top (the knee up).
QVR_TUNABLE(vr_flat_kick_stomp_fold, "140") // Stomp (stomp2): Degrees the knee folds the shin back off the thigh's line at the raise's top (thigh angle minus this is the shin's: 90 under it hangs the foot straight down).
QVR_TUNABLE(vr_flat_kick_stomp_raise_fwd, "0") // Stomp (stomp2): Units the raised foot (and the knee with it) sits forward of where Knee Height and Knee Fold put it.
QVR_TUNABLE(vr_flat_kick_stomp_hold_time, "0.02") // Stomp (stomp2): Seconds the knee holds at the top before the foot comes down (the split-second hold).
QVR_TUNABLE(vr_flat_kick_stomp_time, "0.08") // Stomp (stomp2): Seconds the foot takes from the top down onto the target; the game's stomp lands at its end (the contact frame).
QVR_TUNABLE(vr_flat_kick_stomp_accel, "2.5") // Stomp (stomp2): The stomp's ease in (1 linear; higher: slow off the top, fastest at the contact: a forceful landing).
QVR_TUNABLE(vr_flat_kick_stomp_overshoot, "1.5") // Stomp (stomp2): Units the foot drives on past the target at the contact before it settles back (0: none).
QVR_TUNABLE(vr_flat_kick_stomp_settle, "0.12") // Stomp (stomp2): Seconds the foot stays planted on the target after the contact (the overshoot settles over it).
QVR_TUNABLE(vr_flat_kick_stomp_recover_time, "0.2") // Stomp (stomp2): Seconds the foot takes from the target back to standing.
QVR_TUNABLE(vr_flat_kick_stomp_foot_fwd, "0") // Stomp (stomp2): Units the drawn foot's target sits forward of the stomp's spot (Ahead; the game's aim is unchanged).
QVR_TUNABLE(vr_flat_kick_stomp_foot_side, "0") // Stomp (stomp2): Units the drawn foot's target sits out to the stomping leg's side (negative: in, under the body).
QVR_TUNABLE(vr_flat_kick_stomp_top_pitch, "25") // Stomp (stomp2): Degrees the foot's toes point down at the raise's top (0: the sole level).
QVR_TUNABLE(vr_flat_kick_stomp_top_yaw, "0") // Stomp (stomp2): Degrees the foot's toes turn out (away from the body) at the raise's top.
QVR_TUNABLE(vr_flat_kick_stomp_top_roll, "0") // Stomp (stomp2): Degrees the foot rolls its outer edge up at the raise's top.
QVR_TUNABLE(vr_flat_kick_stomp_land_pitch, "5") // Stomp (stomp2): Degrees the foot's toes point down at the contact (0: the sole flat on the ground; negative: heel first).
QVR_TUNABLE(vr_flat_kick_stomp_land_yaw, "-25") // Stomp (stomp2): Degrees the foot's toes turn out (away from the body) at the contact.
QVR_TUNABLE(vr_flat_kick_stomp_land_roll, "0") // Stomp (stomp2): Degrees the foot rolls its outer edge up at the contact (0: the sole flat).
QVR_TUNABLE(vr_flat_kick_stomp_recover_ease, "2") // Stomp (stomp3): The recovery's curve back to standing, the leg, the hands, the lean and the view together: eased in and out by this power (1 linear).
QVR_TUNABLE(vr_flat_kick_stomp_twist, "8") // Stomp (stomp3): Degrees the torso twists to the left through the stomp (with the raise, held, eased back with the recovery).
QVR_TUNABLE(vr_flat_kick_stomp_swoosh_up, "0.2") // Stomp (stomp3): The swoosh's volume as the knee comes up (0: none).
QVR_TUNABLE(vr_flat_kick_stomp_swoosh_down, "0.8") // Stomp (stomp3): The swoosh's volume as the foot comes down (0: none).
QVR_TUNABLE(vr_flat_kick_stomp_sound_volume, "1") // Stomp (stomp3): The stomp's impact sound's volume: what it lands on (flesh on a body, a prop's material, the floor's texture: wood, metal, stone).
QVR_TUNABLE(vr_flat_kick_stomp_push_depth, "6") // Stomp (stomp3): Units the foot follows a body down past its top after the contact (pushing it in, held to the recovery); on the floor the Overshoot's bounce.
QVR_TUNABLE(vr_flat_kick_stomp_push_down, "180") // Stomp (stomp3): Units a second the stomped ragdoll or prop is pushed down where the foot lands.
QVR_TUNABLE(vr_flat_kick_stomp_push_along, "60") // Stomp (stomp3): Units a second the stomped ragdoll or prop is pushed along the stomp (forward, level).
QVR_TUNABLE(vr_flat_kick_stomp_limb_damage, "3.5") // Stomp (stomp3): Times the stomp's damage on a dead ragdoll's poppable limb or head (pops them sooner).
QVR_TUNABLE(vr_flat_kick_stomp_aim_share, "0.6") // Stomp (stomp3): The share of the way from Ahead to where the crosshair meets the floor the stomp's target moves (0: always Ahead).
QVR_TUNABLE(vr_flat_kick_stomp_gun_up_raise, "10") // Stomp (stomphold): Units the held weapons (both hands) rise through the knee's raise and hold, so the knee clears them.
QVR_TUNABLE(vr_flat_kick_stomp_gun_fwd_raise, "-4") // Stomp (stomphold): Units the held weapons go forward through the raise and hold.
QVR_TUNABLE(vr_flat_kick_stomp_gun_side_raise, "4") // Stomp (stomphold): Units the held weapons go to the right through the raise and hold (- to the left).
QVR_TUNABLE(vr_flat_kick_stomp_gun_pitch_raise, "30") // Stomp (stomphold): Degrees the held weapons tilt muzzle up through the raise and hold.
QVR_TUNABLE(vr_flat_kick_stomp_gun_yaw_raise, "0") // Stomp (stomphold): Degrees the held weapons turn to the left through the raise and hold.
QVR_TUNABLE(vr_flat_kick_stomp_gun_roll_raise, "0") // Stomp (stomphold): Degrees the held weapons roll clockwise (seen from behind) through the raise and hold.
QVR_TUNABLE(vr_flat_kick_stomp_gun_up_stamp, "4") // Stomp (stomphold): Units the held weapons sit up as the foot stamps down and settles (eased back to none with the recovery).
QVR_TUNABLE(vr_flat_kick_stomp_gun_fwd_stamp, "-4") // Stomp (stomphold): Units the held weapons sit forward as the foot stamps down and settles.
QVR_TUNABLE(vr_flat_kick_stomp_gun_side_stamp, "2") // Stomp (stomphold): Units the held weapons sit to the right as the foot stamps down and settles (- to the left).
QVR_TUNABLE(vr_flat_kick_stomp_gun_pitch_stamp, "15") // Stomp (stomphold): Degrees the held weapons tilt muzzle up as the foot stamps down and settles.
QVR_TUNABLE(vr_flat_kick_stomp_gun_yaw_stamp, "0") // Stomp (stomphold): Degrees the held weapons turn to the left as the foot stamps down and settles.
QVR_TUNABLE(vr_flat_kick_stomp_gun_roll_stamp, "0") // Stomp (stomphold): Degrees the held weapons roll clockwise (seen from behind) as the foot stamps down and settles.

// Flatscreen > Hand Swap (vr_flatswap.cpp; vr_flat_swap_anim)
QVR_TUNABLE(vr_flat_swap_in, "0.15") // seconds the hands take to meet (the swap is sent as they do)
QVR_TUNABLE(vr_flat_swap_out, "0.2") // seconds they take back to their poses once swapped
QVR_TUNABLE(vr_flat_swap_gap, "3") // units apart they meet (a weapon in both hands: the free hand this far off the holding one)
QVR_TUNABLE(vr_flat_swap_down, "2") // units below the middle of the two hands they meet (-16..16)
QVR_TUNABLE(vr_flat_swap_2h_release_time, "0.1") // a weapon held in both hands: seconds the free hand takes off the grip to the empty hand's guard
QVR_TUNABLE(vr_flat_swap_2h_pass_time, "0.1") // then the seconds the weapon takes across to it (the swap happens as it gets there)
QVR_TUNABLE(vr_flat_swap_2h_attach_time, "0.1") // then the seconds the hands take to their places: the weapon to its hold, the other hand onto its grip
QVR_TUNABLE(vr_flat_swap_look, "1") // 1: a long gun's free hand drawn on its hotspot (the shotguns, the nailguns, AD's guns: no real grip ahead of the trigger hand) lets go and takes it again at the pace the rocket launcher's real grip does (flatsight's gripEase) through the hand swap; 0: it stayed on through the release and came back at the slow look pace after (before 2026-11-12)
QVR_TUNABLE(vr_flat_swap_2h_all, "1") // 1: every weapon held alone with the other hand empty (on its grip or beside it) takes the release, pass and attach; 0: only a gun whose two-hand grip the free hand holds (before 2026-11-11: the rocket launcher's kind)
// Flatscreen > Leg Sweep (vr_flatlegsweep.cpp; sweepkick, his words 2026-12-01: "Kicking while crouched should perform a
// new move, a leg sweep kick ... Like the front kick, make every aspect of this feature fully customizable"). Crouched,
// the kick key sweeps: the leg out in front near the floor (out), swept level across (sweep), held, brought back (back);
// the other leg, the trunk, the hands and the view move with it. The game's side (the server's) sweeps the same arc on
// the same clock: what its foot meets is knocked down as the headset's leg sweep does, by its size's tier.
QVR_TUNABLE(vr_flat_legsweep_enable, "1") // 1: crouched, the kick key sweeps; 0: it does nothing while crouched (before sweepkick).
QVR_TUNABLE(vr_flat_legsweep_out_time, "0.1") // Seconds the leg takes out to the arc's start near the floor.
QVR_TUNABLE(vr_flat_legsweep_sweep_time, "0.16") // Seconds the foot takes across the arc (what it meets on the way is swept).
QVR_TUNABLE(vr_flat_legsweep_hold_time, "0.05") // Seconds the leg stays out at the arc's end.
QVR_TUNABLE(vr_flat_legsweep_back_time, "0.2") // Seconds the leg takes back under the body.
QVR_TUNABLE(vr_flat_legsweep_anim_speed, "1") // Every part of the sweep played this many times faster (the game's sweep too).
QVR_TUNABLE(vr_flat_legsweep_out_ease, "3") // The leg's ease out to the arc (1 linear; higher: snappier).
QVR_TUNABLE(vr_flat_legsweep_sweep_ease, "1.6") // The sweep's ease in and out across the arc (1 linear; higher: slower at its ends, faster through the middle).
QVR_TUNABLE(vr_flat_legsweep_back_ease, "2") // The leg's ease in and out back under the body (1 linear).
QVR_TUNABLE(vr_flat_legsweep_body_ease, "2") // The trunk's, the hands', the other leg's and the view's ease into the sweep (1 linear).
QVR_TUNABLE(vr_flat_legsweep_cooldown, "0.9") // Seconds from one sweep's start before the key sweeps again (at least the whole sweep).
QVR_TUNABLE(vr_flat_legsweep_leg, "1") // Which leg sweeps: 1 the right (from the right across to the left), 0 the left.
QVR_TUNABLE(vr_flat_legsweep_arc_start, "30") // Degrees out to the sweeping leg's own side the arc starts at (0 straight ahead).
QVR_TUNABLE(vr_flat_legsweep_arc_end, "60") // Degrees across to the other side the arc ends at.
QVR_TUNABLE(vr_flat_legsweep_reach, "1.5") // The leg out: this share of its length from the hip to the foot (over 1: the leg stretches, up to Max Stretch).
QVR_TUNABLE(vr_flat_legsweep_stretch, "1.5") // The sweeping leg's thigh and shin lengthen up to this many times their length to reach (1: none).
QVR_TUNABLE(vr_flat_legsweep_height, "3") // Units the sweeping foot is over the floor.
QVR_TUNABLE(vr_flat_legsweep_knee_up, "0.7") // The sweeping knee faces up this much (1 straight up, 0 out along the leg's way).
QVR_TUNABLE(vr_flat_legsweep_toes_up, "0.5") // The sweeping foot's toes up off the leg's line (0 pointed along it, 1 straight up).
QVR_TUNABLE(vr_flat_legsweep_support_back, "4") // Units the other foot slides back under the body (it takes the weight).
QVR_TUNABLE(vr_flat_legsweep_support_out, "3") // Units the other foot goes out to its own side.
QVR_TUNABLE(vr_flat_legsweep_lean, "12") // Degrees the trunk leans forward over the sweep (negative: back).
QVR_TUNABLE(vr_flat_legsweep_twist, "0.3") // The trunk turns with the foot: this share of its angle (negative: against it).
QVR_TUNABLE(vr_flat_legsweep_hands_down, "6") // Units both hands go down (towards the floor, for balance).
QVR_TUNABLE(vr_flat_legsweep_hands_fwd, "3") // Units both hands go forward.
QVR_TUNABLE(vr_flat_legsweep_hands_swing, "5") // Units both hands swing to the side away from the foot (the counter-move), at the arc's ends.
QVR_TUNABLE(vr_flat_legsweep_cam_follow, "0.25") // How much of the body's motion the view follows (0 none).
QVR_TUNABLE(vr_flat_legsweep_cam_pitch, "10") // Degrees the view tips down with the lean (negative: up).
QVR_TUNABLE(vr_flat_legsweep_cam_down, "3") // Units the eye goes down with the lean.
QVR_TUNABLE(vr_flat_legsweep_cam_yaw, "0.25") // The view turns with the foot: this share of its angle (negative: against it).
QVR_TUNABLE(vr_flat_legsweep_cam_roll, "5") // Degrees the view rolls towards the way the foot sweeps, through the middle of the sweep.
QVR_TUNABLE(vr_flat_legsweep_damage, "2") // The damage the sweep deals what its foot meets (his words: "minimal damage").
QVR_TUNABLE(vr_flat_legsweep_stamina, "1.5") // The sweep's stamina, times the front kick's (his words: "cost more stamina than a normal kick").
QVR_TUNABLE(vr_flat_legsweep_swoosh_volume, "1") // The swoosh every sweep makes, hit or miss (the shove's sound; 0 none).
QVR_TUNABLE(vr_flat_legsweep_chance, "1") // A normal humanoid's chance to be swept down (the headset's leg sweep: always).
QVR_TUNABLE(vr_flat_legsweep_big_mass, "120") // Kg: a humanoid heavier than this is a big one (death knights 150, ogres 250; grunts 80, enforcers 100).
QVR_TUNABLE(vr_flat_legsweep_big_chance, "0.35") // A big one's chance to be swept down, times the normal chance.
QVR_TUNABLE(vr_flat_legsweep_big_strength, "0.6") // A big one swept down: its topple and its feet's slide times this.
QVR_TUNABLE(vr_flat_legsweep_max_mass, "400") // Kg: nothing heavier is swept at all (the shambler 600); nor what has no humanoid legs.
QVR_TUNABLE(vr_flat_legsweep_hit_radius, "30") // The game's sweep: units from his middle to the foot (what the drawn foot reaches).
QVR_TUNABLE(vr_flat_legsweep_hit_width, "8") // The game's sweep: units round the leg that meet a leg (the foot's and the shin's thickness).
QVR_TUNABLE(vr_flat_legsweep_hit_height, "6") // The game's sweep: units over his feet the leg sweeps at.
QVR_TUNABLE(vr_flat_legsweep_topple, "1") // How fast a swept one turns over, times the headset leg sweep's (Leg Sweep: Topple).
QVR_TUNABLE(vr_flat_legsweep_feet, "1") // How fast a swept one's feet slide along the sweep, times the headset leg sweep's.

// Flatscreen > Visor Boot (vr_visor.cpp; vr_flat_visor_boot_seq; visorboot 2026-11-28). Then the sweep: vr_flat_visor_boot.
QVR_TUNABLE(vr_flat_visor_boot_dark, "0.3") // seconds with no panels at all as the boot starts (its sound starting)
QVR_TUNABLE(vr_flat_visor_boot_fade, "0.5") // then the seconds the panels take to fade in, glitching
QVR_TUNABLE(vr_flat_visor_boot_glitch, "2") // the fade's glitch: flicker, tearing and colour fringes (0 none .. 2)
QVR_TUNABLE(vr_flat_visor_boot_volume, "0.6") // the boot's power-up sound (vr/visor_boot.wav; 0: silent)

// Flatscreen > Quick Grenade (vr_flatgrenade.cpp, QC vr_flatgrenade.qc; vr_flat_key_grenade). Places off the hand's
// shoulder as shares of the arm's reach: forward, out at the hand's own side, down (or up); angles Quake's (pitch down +).
QVR_TUNABLE(vr_flat_grenade_fetch_time, "0.3") // seconds the hand takes back to the pouch (the grenade is taken as it gets there)
QVR_TUNABLE(vr_flat_grenade_up_time, "0.3") // seconds it takes back into view with the grenade
QVR_TUNABLE(vr_flat_grenade_fetch_fwd, "-0.2") // the pouch trip's place: in front of the shoulder (negative: behind), level with the body
QVR_TUNABLE(vr_flat_grenade_fetch_out, "0.25") // out at its side
QVR_TUNABLE(vr_flat_grenade_fetch_down, "0.9") // below the shoulder
QVR_TUNABLE(vr_flat_grenade_fetch_pitch, "70") // the hand's pitch there (fingers down)
QVR_TUNABLE(vr_flat_grenade_hold_fwd, "0.75") // the held grenade's place: forward along the look
QVR_TUNABLE(vr_flat_grenade_hold_out, "0.1") // out at its side
QVR_TUNABLE(vr_flat_grenade_hold_down, "-0.2") // below the shoulder (negative: above; in view at the screen's lower corner)
QVR_TUNABLE(vr_flat_grenade_hold_pitch, "-20") // its pitch against the look's
QVR_TUNABLE(vr_flat_grenade_wind_full, "1.5") // seconds of wind-up for the hardest throw (0.1..5)
QVR_TUNABLE(vr_flat_grenade_speed_min, "350") // the throw's speed let go at once (units/s)
QVR_TUNABLE(vr_flat_grenade_speed_max, "900") // and wound up fully (units/s)
QVR_TUNABLE(vr_flat_grenade_tap_reach, "0.4") // a tap's grenade comes down at this share of the distance its speed alone would throw it (1: all of it); the share grows evenly to 1 at the full wind-up, whose throw it leaves alone (0.05..1)
QVR_TUNABLE(vr_flat_grenade_throw_up, "6") // degrees above the crosshair the throw leaves at (-30..60)
QVR_TUNABLE(vr_flat_grenade_throw_pitch, "5") // degrees more upward on top of vr_flat_grenade_throw_up, for a higher arc (-30..60; the two add, the launch at most 80 above the crosshair)
QVR_TUNABLE(vr_flat_grenade_speed_scale, "0.75") // the throw's speed (speed_min .. speed_max by the wind-up) times this (0.1..3)

// Flatscreen > Throw (vr_flatgrenade.cpp, QC vr_flatgrenade.qc "The throw key"; vr_flat_key_throw). The throw's
// drawn motion, shared by the throw key and the quick grenade (places off the hand's shoulder as shares of the arm's
// reach), and the throw key's throw.
QVR_TUNABLE(vr_flat_throw_wind_time, "0.2") // seconds the hand takes back into the wind-up (the throw key held, the quick grenade's fire button held)
QVR_TUNABLE(vr_flat_throw_wind_fwd, "0.4") // the wind-up: in front of the shoulder along the look (negative: behind; in view at the screen's upper corner, his ask 2026-11-23)
QVR_TUNABLE(vr_flat_throw_wind_out, "0.25") // out at its side
QVR_TUNABLE(vr_flat_throw_wind_up, "0.6") // above the shoulder
QVR_TUNABLE(vr_flat_throw_wind_pitch, "-40") // the hand's pitch there against the look's (negative: tipped back)
QVR_TUNABLE(vr_flat_throw_wind_yaw, "0") // its yaw against the look's (positive: the fingers turned out to its side)
QVR_TUNABLE(vr_flat_throw_wind_roll, "0") // its roll (mirrored for the left hand)
// The wind-up of a weapon held with its grip flipped (QVR_WPNFLAG_REVGRIP; flatthrow2, his words 2026-11-26: "the about to throw
// pose for an Inverted grip needs tuning"): over the wind-up above, by the flip's drawn share; 0 all: the pose as it was.
QVR_TUNABLE(vr_flat_throw_rev_fwd, "0") // the hand (and its weapon) this far further ahead along the look (units; negative back)
QVR_TUNABLE(vr_flat_throw_rev_out, "0") // and out at its own side (units; negative in)
QVR_TUNABLE(vr_flat_throw_rev_up, "0") // and up (units; negative down)
QVR_TUNABLE(vr_flat_throw_rev_pitch, "40") // turned about the fist: the weapon's far end up (degrees; negative down)
QVR_TUNABLE(vr_flat_throw_rev_yaw, "0") // and out to its own side (degrees; negative in; mirrored for the left hand)
QVR_TUNABLE(vr_flat_throw_rev_roll, "0") // and rolled (degrees; mirrored for the left hand)
QVR_TUNABLE(vr_flat_throw_guide, "1") // 1: the other hand, if free, guides the throw (forward, its palm away, fingers open) while the throwing hand winds up
QVR_TUNABLE(vr_flat_throw_guide_fwd, "0.6") // the guiding hand's place: forward along the look, a share of the arm's reach
QVR_TUNABLE(vr_flat_throw_guide_out, "0") // out at its side (negative: towards the middle)
QVR_TUNABLE(vr_flat_throw_guide_up, "0.3") // above its shoulder
QVR_TUNABLE(vr_flat_throw_guide_pitch, "55") // its fingers raised from the look (degrees): the palm turns from down to away from him as they rise
QVR_TUNABLE(vr_flat_throw_guide_yaw, "15") // its fingers turned in towards the middle (degrees)
QVR_TUNABLE(vr_flat_throw_guide_roll, "0") // the palm turned about the fingers (degrees; positive: out)
QVR_TUNABLE(vr_flat_throw_guide_open, "1") // how open its fingers are (0 as they were, 1 wide open)
QVR_TUNABLE(vr_flat_throw_charge_back, "0.5") // fully charged, the wind-up this much further back (a share of the reach; the charge: vr_flat_throw_charge_time, the grenade's vr_flat_grenade_wind_full)
QVR_TUNABLE(vr_flat_throw_follow_time, "0.12") // seconds of the throw's follow-through (the arm out along the look)
QVR_TUNABLE(vr_flat_throw_release_time, "0.025") // seconds the hand carries the thing on into the follow-through after the key (or fire button) is let go, before it lets go of it there, at the hand (0: let go of at once, at the wind-up; 0..0.5)
QVR_TUNABLE(vr_flat_throw_release_arc, "0.1") // the follow-through's arc: the hand this much higher (a share of the reach) halfway from the wind-up to the follow-through (0: a straight line; -0.5..0.5)
QVR_TUNABLE(vr_flat_throw_follow_fwd, "0.9") // the follow-through's place: forward along the look
QVR_TUNABLE(vr_flat_throw_follow_out, "0.05") // out at its side
QVR_TUNABLE(vr_flat_throw_follow_down, "0.25") // below the shoulder
QVR_TUNABLE(vr_flat_throw_follow_pitch, "25") // its pitch against the look's
QVR_TUNABLE(vr_flat_throw_back_time, "0.3") // seconds the hand takes from the follow-through back to its pose (an empty hand's rest, a weapon's grip)
QVR_TUNABLE(vr_flat_throw_tap_time, "0.18") // seconds: a press shorter than this is a quick tap (drops what the hand holds or lets go of an embedded blade); held at least this long winds up and throws (0..0.6)
QVR_TUNABLE(vr_flat_throw_drop_speed, "1.2") // hand speed (m/s) of a quick tap-drop: a very short gentle drop/toss in front of the player (0 drops straight down)
QVR_TUNABLE(vr_flat_throw_charge_time, "1") // seconds held past tap time for the hardest throw (0.05..5)
QVR_TUNABLE(vr_flat_throw_speed_min, "8") // the hand's speed (m/s) at the start of a held throw (the headset's throw rules make the rest: weight, gain, assist)
QVR_TUNABLE(vr_flat_throw_speed_max, "16") // the hand's speed (m/s) fully charged
QVR_TUNABLE(vr_flat_dynamite_tap_reach, "0.25") // dynamite's, as vr_flat_grenade_tap_reach: a stick or a bundle tapped away (0.05..1)
QVR_TUNABLE(vr_flat_throw_tap_nearest, "48") // units from the thrower: a grenade's or dynamite's tap is never shortened to come down nearer than this (aimed down at the feet)
QVR_TUNABLE(vr_flat_throw_up, "4") // degrees above the crosshair the throw leaves at (-30..60)
QVR_TUNABLE(vr_flat_throw_spin, "8") // the throw's spin end over end (rad/s, as a wrist's flick; limited by the thing's mass and vr_throw_spin_max)
QVR_TUNABLE(vr_flat_throw_spin_time, "1") // 1: a thrown blade's spin timed so that its edge or point leads where its arc meets something (bladespinto)
QVR_TUNABLE(vr_flat_throw_release_pitch, "-30") // the hand's pitch against the throw as it lets go (negative: tipped back; a thrown weapon's angles)

// Flatscreen > Grab (vr_flatgrenade.cpp, QC vr_flatgrab.qc; vr_flat_key_pull, default H). Uses every available
// empty hand to grab and manipulate physics props, crates, ragdolls and gibs in front of the player.
QVR_TUNABLE(vr_flat_grab_reach, "0.7") // m: how far Grab reaches props, crates, ragdolls and gibs, level from the eyes and up (an arm, 0.65 m, past the body box's 0.6 m half width; down to the floor at your feet). Was 100 units (3.8 m)
QVR_TUNABLE(vr_flat_grab_catch_window, "0.1") // s: after an H press, a live grenade in flight (an ogre's) coming within vr_flat_grab_catch_reach is caught by a free hand; flat play never catches one otherwise (his words 2026-11-26; 0.05..1)
QVR_TUNABLE(vr_flat_grab_catch_reach, "0.3") // m: how near the body (the line from its middle to the eyes) a grenade's path passes to be caught in H's window (0.3..3)
QVR_TUNABLE(vr_flat_grab_drag_mass, "15") // kg: solid door pieces and props this heavy or heavier (crates, barrels, explosive boxes) are dragged by their surface, the hands on them as on a ragdoll; lighter ones (bricks, rocks, ammo and health boxes, gibs) go in the hand as a force grab's
QVR_TUNABLE(vr_flat_grab_drag_force, "4000") // N: the most each hand dragging a big prop pulls it with, level (vr_ragdoll_grab_force's: it keeps up with a run; a 40 kg crate weighs some 1000 N in Quake's gravity)
QVR_TUNABLE(vr_flat_grab_drag_lift, "0.2") // times its weight: the most each hand dragging a big prop lifts it (both: 0.4, under the half that tips a box up: it slides along, its near side lighter)
QVR_TUNABLE(vr_flat_grab_drag_hertz, "4") // Hz: the spring pulling a dragged prop's held point to the hand (higher: stiffer)
QVR_TUNABLE(vr_flat_grab_drag_letgo, "1.2") // m: a dragged prop's held point this far off the hand (caught on something, too heavy) is let go of
QVR_TUNABLE(vr_flat_grab_push, "1") // 1: a dragged prop or a ragdoll held is kept as far ahead of the body as when it was taken, so walking into it pushes it through the hands and backing away drags it (your body doesn't shove it); 0: it is pulled in to the hands
QVR_TUNABLE(vr_flat_grab_repose, "1") // 1: a hand laid on what it holds with Grab finds a better place on it as the thing moves and turns (palm away from you, wrist natural), eased there; 0: kept where it took hold, turned with the thing (flatgrabhands)
QVR_TUNABLE(vr_flat_grab_repose_time, "0.25") // s: how often a laid hand weighs a better place on what it holds (0: only when the thing turns, vr_flat_grab_repose_angle)
QVR_TUNABLE(vr_flat_grab_repose_angle, "15") // degrees the held thing turns (seen from you) that make a laid hand weigh a better place at once (0: only every vr_flat_grab_repose_time)
QVR_TUNABLE(vr_flat_grab_repose_ease, "0.2") // s: a laid hand's move to a better place on what it holds, eased in and out
QVR_TUNABLE(vr_flat_grab_push_force, "8000") // N: the force each hand's hold on a pushed or dragged prop or ragdoll would need (its mass's share by how far and how fast it lags the hands) above which, for a moment, the hands let go: too heavy for that speed
QVR_TUNABLE(vr_flat_grab_push_mass, "54") // kg: the most of a pushed prop's or ragdoll's mass each hand pushes at a walk's pace (200 u/s; twice as much at half the pace): its share times your pace into it over a walk's above this, for a moment, and the hands let go: too heavy for that pace (54: a crate pushes at any pace and a dead grunt at a run, 48; a dead ogre at its slowed walk, 60, is let go of)
QVR_TUNABLE(vr_flat_grab_push_angle, "60") // degrees: a pushed or dragged prop's or ragdoll's held point this far round from where the arm reaches (seen from the eyes, level) is let go of: too steep
QVR_TUNABLE(vr_flat_grab_cone, "28") // degrees: angular cone around the crosshair when picking a target to grab (5..60)
QVR_TUNABLE(vr_flat_grab_carry_dist, "30") // units ahead of the hands where a grabbed two-handed prop/crate sits (clamped clear of walls and body)
QVR_TUNABLE(vr_flat_grab_reach_time, "0.18") // seconds the hand(s) take to reach what they grab (0.02..0.6)
QVR_TUNABLE(vr_flat_grab_reach_lean, "0.6") // m: how far past the arm the body leans to put the hand on a thing at the feet (0..1)
QVR_TUNABLE(vr_flat_grab_back_time, "0.18") // seconds the hand(s) take to ease back when releasing or missing (0.02..0.6)
QVR_TUNABLE(vr_flat_grab_reach_fwd, "0.85") // reach-out pose: forward along the look, a share of the arm's reach
QVR_TUNABLE(vr_flat_grab_reach_out, "0.1") // reach-out pose: out at its side (negative: inward)
QVR_TUNABLE(vr_flat_grab_reach_down, "-0.2") // reach-out pose: below its shoulder
QVR_TUNABLE(vr_flat_grab_hold_fwd, "0.65") // hold pose (a ragdoll or a big prop dragged, a 2H crate): the hands forward along the look, a share of the arm's reach (what they hold comes there)
QVR_TUNABLE(vr_flat_grab_hold_out, "0.08") // hold pose: out at its side
QVR_TUNABLE(vr_flat_grab_hold_down, "0") // hold pose: below its shoulder (negative: above it)
QVR_TUNABLE(vr_flat_grab_ragdoll_throw, "0.85") // multiplier on flatscreen ragdoll throw speed (on top of vr_ragdoll_throw)

// Flatscreen > Free Hands
QVR_TUNABLE(vr_flat_empty_fwd, "7.5") // an empty hand: how far in front of its shoulder it hangs (-30..30; 5 off the old anchor)
QVR_TUNABLE(vr_flat_empty_down, "1") // an empty hand: how far below its shoulder it hangs (-30..30; positive is lower; 13 off the old anchor)
QVR_TUNABLE(vr_flat_empty_out, "4") // an empty hand: how far out at its own side it hangs (-30..30; 7 off the old anchor)
QVR_TUNABLE(vr_flat_empty_hand_pose, "2") // an empty hand at rest: 0 relaxed, the arm down the body; 1 fists up, a guard; 2 the guard with both hands empty, relaxed while the other holds a weapon; -1 as before (Empty Hand Forward/Down/Out, fingers down)
QVR_TUNABLE(vr_flat_relaxed_fwd, "0.2") // the relaxed empty hand: how far in front of its shoulder, a share of the arm's reach (-1..1)
QVR_TUNABLE(vr_flat_relaxed_down, "0.96") // and how far below it (-1..1; positive is lower)
QVR_TUNABLE(vr_flat_relaxed_out, "0.16") // and how far out at its own side (-1..1)
QVR_TUNABLE(vr_flat_relaxed_pitch, "80") // and its fingers this far below level (degrees, -90..90)
QVR_TUNABLE(vr_flat_relaxed_roll, "0") // and rolled this far, its palm turned in towards the body (degrees, -180..180; mirrored for the left hand)
QVR_TUNABLE(vr_flat_guard_fwd, "0.5") // the guard's fist: how far in front of its shoulder, a share of the arm's reach (-1..1)
QVR_TUNABLE(vr_flat_guard_down, "-0.08") // and how far below it (-1..1; positive is lower: negative raises it to the chin)
QVR_TUNABLE(vr_flat_guard_out, "-0.04") // and how far out at its own side (-1..1; negative brings it in before the face; -0.12 until his notes 2026-11-08: the fists too close together)
QVR_TUNABLE(vr_flat_guard_pitch, "-30") // and its knuckles this far below level (degrees, -90..90; negative points them up)
QVR_TUNABLE(vr_flat_guard_roll, "0") // and rolled this far, turned in (degrees, -180..180; mirrored for the left hand)
QVR_TUNABLE(vr_flat_empty_take_time, "0.1") // a weapon taken into a hand at rest: seconds it comes up from the relaxed or guard pose to its own (0: at once, as before)
QVR_TUNABLE(vr_flat_arm_swing, "12") // tpbody: a relaxed empty hand's arm swings with the walk, opposite its own leg: degrees forward and back about its shoulder at a walk (-45..45; 0: still)
QVR_TUNABLE(vr_flat_arm_swing_run, "24") // and at a full run (degrees, -45..45)
QVR_TUNABLE(vr_flat_arm_swing_phase, "0") // and its timing: degrees of the gait's cycle after exactly opposite the legs (-180..180)
QVR_TUNABLE(vr_flat_arm_swing_bend, "0.08") // and the elbow's bend at the front of the swing: the hand this share of its distance nearer the shoulder (0..0.3)
QVR_TUNABLE(vr_flat_crawl, "2") // tpbody: lying down and moving, the legs crawl (each drawn up in turn) and the relaxed hands with them: 0 never, 1 flat-screen players' bodies, 2 every body (a headset's too: its legs only, its arms stay the controllers'; crawlvrlegs: the default, his words 2026-12-01 "while crawling in VR the legs also use the same animation as the flatscreen")
QVR_TUNABLE(vr_flat_crawl_stride, "3") // the crawl: metres of ground a full stroke (both sides) covers: its pace (0.1..6; crawl2: he was at the old cap 2)
QVR_TUNABLE(vr_flat_crawl_reach, "1") // lying down, a relaxed hand crawls while he moves: how far ahead of its shoulder it reaches, a share of the arm (-0.5..1)
QVR_TUNABLE(vr_flat_crawl_pull, "0.35") // and how far ahead it pulls back to along the floor (-0.5..1; lying still, both hands midway)
QVR_TUNABLE(vr_flat_crawl_out, "0.15") // and how far out at its own side (-0.5..1, a share of the arm)
QVR_TUNABLE(vr_flat_crawl_down, "0.25") // and how far below its shoulder, on the floor (-0.5..1, a share of the arm)
QVR_TUNABLE(vr_flat_crawl_lift, "0.12") // and how high it lifts reaching forward (0..0.5, a share of the arm)
QVR_TUNABLE(vr_flat_crawl_gun_share, "0.4") // crawlarm: a hand holding a weapon in one hand moves with this share of its side's crawl stroke, its aim kept (0..1)
QVR_TUNABLE(vr_flat_crawl_pitch, "10") // and its fingers this far below level (degrees, -90..90)
QVR_TUNABLE(vr_flat_crawl_roll, "-60") // and rolled this far (degrees, -180..180; mirrored for the left hand)
QVR_TUNABLE(vr_flat_crawl_knee, "0.35") // the crawl: how far a drawn-up leg's foot comes towards its hip, a share of the leg (0..0.7)
QVR_TUNABLE(vr_flat_crawl_knee_out, "0.2") // and its foot out to its side (0..0.5; the knee bends less, about where it was)
QVR_TUNABLE(vr_flat_crawl_knee_width, "0.5") // crawl2: the drawn-up knee out to its side, a share of how far its bend takes it (0.2..1; 1 the old wide crawl)
QVR_TUNABLE(vr_flat_gait_trunk, "1") // tpbody: the trunk moves with the walk (the hips turn, the chest turns back, it sways and bobs): 0 still, 1 flat-screen players' bodies, 2 every body (a headset's too)
QVR_TUNABLE(vr_flat_gait_hip_yaw, "4") // the walk: degrees the hips turn each step, the leg ahead's hip forward (0..30)
QVR_TUNABLE(vr_flat_gait_chest_yaw, "3.5") // the walk: degrees the chest turns back the other way, the other shoulder forward (0..30)
QVR_TUNABLE(vr_flat_gait_sway, "1.5") // the walk: degrees the trunk sways over the standing foot, about the neck (0..15)
QVR_TUNABLE(vr_flat_gait_bob, "0.01") // the walk: metres the trunk bobs, lowest as a foot lands (0..0.1)
QVR_TUNABLE(vr_flat_gait_run, "1.3") // the trunk's walk motion times this at a full run (0..3)
QVR_TUNABLE(vr_flat_support_fwd, "8.5") // the free hand beside the other hand's gun: how far in front of its shoulder it rests (-30..30; 6 off the old anchor)
QVR_TUNABLE(vr_flat_support_down, "3") // the same free hand: how far below its shoulder (-30..30; positive is lower; 15 off the old anchor)
QVR_TUNABLE(vr_flat_stance, "1") // a long gun with a two-handed hotspot (Weapon Offsets): the torso turns, the free hand's shoulder forward, and the free hand is drawn on that hotspot with its pose, as a look: no grip, two-handed aim, recoil or weight (vr_flatsight.cpp stanceAndLook; 0: the hand hangs, the torso faces the view)
QVR_TUNABLE(vr_flat_stance_turn, "15") // how far the torso turns for it (degrees, 0..45); the view doesn't turn
QVR_TUNABLE(vr_flat_stance_back, "4") // the gun's hand in the stance: this much nearer the shoulder than Gun Forward (units, times the reach)
QVR_TUNABLE(vr_flat_stance_in, "2") // and this much nearer the middle of the chest than Gun Out
QVR_TUNABLE(vr_flat_stance_up, "4") // and this much higher than Gun Down
QVR_TUNABLE(vr_flat_stance_pistol, "1") // a pistol (a gun with a two-handed hotspot, its muzzle under 9.5 from the hand) held with the other hand free: held in both hands too, in its own stance below (0: one hand, the other hangs)
QVR_TUNABLE(vr_flat_sight_learn, "1") // a gun with no known sights (the AD Widowmaker, Plasma Gun, soldiers' rifles): a sight line learnt from its mesh, so the flat stance holds it in both hands and the ironsight works (0: those stay one-handed, no ironsight)
QVR_TUNABLE(vr_flat_saw_autostart, "1") // flatscreen: the chainsaw's engine starts by itself with fuel in it, no ripcord (QC vr_chainsaw.qc; 0: the cord as in VR)
QVR_TUNABLE(vr_flat_melee_two_hand, "1") // flatscreen: a melee weapon with a grip ahead of the hand (the chainsaw's front handle) is held there by the free hand too, even off to its side (0: only grips in line with the hand)
QVR_TUNABLE(vr_flat_punch_aim, "0.7") // flatscreen: how much a punch's fist is thrown at what the crosshair is on (0: straight ahead from its side, kept near its own height, as before; 1: at it)
QVR_TUNABLE(vr_flat_shove_aim, "1") // flatscreen: how much the shove's hand pushes towards what the crosshair is on (0: ahead and a little in, as before)
QVR_TUNABLE(vr_flat_punch_aim_dist, "96") // the point on the crosshair's ray the punch and the shove go for: this far from the eye (units, 8..96)
QVR_TUNABLE(vr_flat_shove_both_apart, "8") // both hands pushing: their places this far apart across the view at full push (units, 0..24)
QVR_TUNABLE(vr_flat_shove_width, "1.15") // the shove's sweep is this much wider round its line than the headset's (its pad; with Shove Reach 1.15 his notes' 15% more lenient)
QVR_TUNABLE(vr_flat_shove_smooth, "0.08") // flatscreen: the shoving hand's place smoothed, 95% of the way in this time (seconds; 0: off): its push moved it 25 units in a frame
QVR_TUNABLE(vr_flat_shove_anim_speed, "1") // the shove plays this much faster than its times (Shove Windup / Push / Hold / Recovery Time; 0.25..4); it lands as the hand reaches out, and the cooldown is at least its time
QVR_TUNABLE(vr_flat_shove_main_fwd, "0") // the main hand at full push: this much further forward (units)
QVR_TUNABLE(vr_flat_shove_main_out, "0") // and out at its own side (units; negative: in towards the middle)
QVR_TUNABLE(vr_flat_shove_main_up, "0") // and up (units)
QVR_TUNABLE(vr_flat_shove_off_fwd, "0") // the off hand at full push: this much further forward (units)
QVR_TUNABLE(vr_flat_shove_off_out, "0") // and out at its own side (units; negative: in towards the middle)
QVR_TUNABLE(vr_flat_shove_off_up, "0") // and up (units)
QVR_TUNABLE(vr_flat_pistol_turn, "10") // the pistol's stance: how far the torso turns (degrees, 0..45)
QVR_TUNABLE(vr_flat_pistol_back, "2") // the pistol's hand: this much nearer the shoulder than Gun Forward (units, times the reach)
QVR_TUNABLE(vr_flat_pistol_in, "2") // and this much nearer the middle of the chest than Gun Out: both hands in front of him
QVR_TUNABLE(vr_flat_pistol_up, "4") // and this much higher than Gun Down
QVR_TUNABLE(vr_flat_ads_turn, "15") // the ironsight in a two-handed stance: the torso turns this much further (degrees, 0..30), the free hand's shoulder forward to the gun
QVR_TUNABLE(vr_flat_ads_lean, "10") // and the chest leans this far forward into the gun (degrees, 0..30); the head and the eye stay
QVR_TUNABLE(vr_flat_seen_ads, "1") // seen from outside (others, the third-person camera): a flat player's drawn eyes at his eye, on his sights behind the rear sight, the cheek on the stock (0: off, the body drawn as his eye view poses it)
QVR_TUNABLE(vr_flat_seen_cheek_roll, "14") // ... the head tilted this far onto the stock (degrees, 0..30)
QVR_TUNABLE(vr_flat_seen_cheek_side, "1.2") // ... its middle this far off the sight line away from the gun, the aiming eye over the line (units, 0..4)
QVR_TUNABLE(vr_flat_seen_elbows, "1") // ... the arms solved to the gun: the elbows down under it and out at their sides, never up across the face (0..1: its share)
QVR_TUNABLE(vr_flat_seen_chest, "0.4") // ... the chest pitched by this share of the look, the shoulders with the gun (0..1)
QVR_TUNABLE(vr_flat_up_elbow, "1") // looking up with the free hand on a gun's hotspot, its elbow goes down under the gun and out instead of up in front of the eye: this share of it (0..1) from 15 deg up, all by 60
QVR_TUNABLE(vr_flat_up_elbow_out, "0.5") // and that elbow's way out at its own side, per its way down (0..2; 0: straight under the gun)
QVR_TUNABLE(vr_flat_wall_arm_keep, "9") // a wall pushes a hipfire gun back towards its shoulder until the hand is this far from it (0..20 units; less: further back)
QVR_TUNABLE(vr_flat_wall_fold, "5") // in the wall state (a hipfire gun pushed back or tilted at a wall) the arm may fold further, to this far from the shoulder (0..20 units; more than vr_flat_wall_arm_keep: no further), the stock to the chest; less: the gun comes nearer the eyes, more: it tilts more
QVR_TUNABLE(vr_flat_wall_margin, "4") // a hipfire gun, and the hand on it, counts as clear of a wall only this far off it: the push back and the tilt start this much sooner (0..24 units; 0: only once in it)
QVR_TUNABLE(vr_flat_mantle_hand_spread, "14") // flatscreen mantle: the hands on the ledge this far apart along its lip (units, 0..32: about his shoulders' width)
QVR_TUNABLE(vr_flat_mantle_duration, "0.45") // mantleanim (his flat note 2026-12-01: "a tad slower"): seconds the flatscreen mantle's way up and over takes (0.2..1; the headset's stays 0.3, as it was here)
QVR_TUNABLE(vr_flat_mantle_push_share, "0.5") // mantleanim: the share of a flatscreen mantle's time (0..0.9) its push up takes: the shoulders from its top to an arm's length over it, the elbows down and the push on the palms (vr_climb.cpp startMantle); the pull up to it and the roll over quicker. 0: even, as before
QVR_TUNABLE(vr_flat_mantle_arms, "2") // mantleanim: the flatscreen mantle's arms: the forearms laid on the ledge, the elbows on its top, then a push up on the palms (vr_climb.cpp mantlePlant): 1 the empty hands', a weapon kept in its pose; 2 a hand holding a weapon too, seen where your body is drawn (third person, or vr_flat_mantle_fp); 3 that one always; 0 the empty hands gripping the lip, as before
QVR_TUNABLE(vr_flat_mantle_elbow_rise, "0.3") // mantleanim: the elbows go down on the ledge once the shoulders are this share of the upper arm over its top (0..1; 0 at once level with it)
QVR_TUNABLE(vr_flat_mantle_elbow_in, "1.5") // mantleanim: units the elbows lie at least in from the ledge's lip (0..12)
QVR_TUNABLE(vr_flat_mantle_arm_stretch, "1.04") // mantleanim: the most the arms' IK stretches while the hands are on the ledge (1..1.5; vr_body_arm_stretch elsewhere): past it the hands push off
QVR_TUNABLE(vr_flat_mantle_lean, "24") // mantleanim: in third person the drawn body leans in over the ledge by up to this (units, 0..32): the shoulders near its lip as it rises (the box's middle is 16 off its face), going over with the body (display only)
QVR_TUNABLE(vr_flat_mantle_pitch, "30") // mantleanim: and its trunk forward by this (degrees, 0..60) about the neck, the chest over the top, the hips back off the face
QVR_TUNABLE(vr_flat_mantle_release, "1.04") // mantleanim: the planted hands push off once the shoulder is this share of the arm's full length from the wrist (0.7..1.2; 1.04: straightened to vr_flat_mantle_arm_stretch)
QVR_TUNABLE(vr_flat_mantle_elbow_ease, "0.08") // mantle3: on a flat mantle (the hand on the ledge or easing off it) each elbow's swivel about its shoulder-to-wrist line follows the solved one eased by this time constant (seconds; 0 off: as solved)
QVR_TUNABLE(vr_flat_mantle_catch, "0.15") // mantle4: seconds a flatscreen mantle's body waits where it caught the ledge before it rises (the hands reaching up onto it, the arms almost straight; 0..0.4): all of it for a top a forearm or more over the shoulders, less for a lower one, none for one under them (vr_climb.cpp flatMantle). 0: off
QVR_TUNABLE(vr_flat_mantle_rise_ease, "0.35") // mantle4: then the share of the rest of its time (0..0.9) the body takes to come up to speed from still: it rises gradually as the arms fold (pmove::mantleStep). 0: at once, as before
QVR_TUNABLE(vr_flat_mantle_release_rise, "1") // mantle4: the hands on the ledge let go once the shoulders are this many upper arms over its top (0..2; 1: the torso at the ledge, the upper arms upright over the elbows), the arms easing back to their own pose (vr_climb.cpp mantlePlant; vr_flat_mantle_release lets go first if it comes first). 0: off
QVR_TUNABLE(vr_flat_mantle_hand_back, "3") // mantlehands: the hands on the ledge sit this many units back toward its edge (0..8; flat and third person; 0: as before)
QVR_TUNABLE(vr_flat_mantle_release_time, "0.2") // mantle4: seconds the hands take to ease back to their own pose from the ledge (0.05..0.6; 0.12 before)
QVR_TUNABLE(vr_flat_mantle_elbow_rate, "360") // mantle3: and turns at most this fast (degrees a second): no flip in a frame
QVR_TUNABLE(vr_flat_ladder_speed, "100") // flatscreen ledge ladder (vr_flat_ladder): how fast he climbs up or down it (units/s, 20..400)
QVR_TUNABLE(vr_flat_ladder_look_down, "35") // flatscreen ledge ladder: looking down further than this (degrees, 0..90), forward climbs down
QVR_TUNABLE(vr_flat_ladder_push, "120") // flatscreen ledge ladder: jump pushes off it at this speed away from it (units/s, 0..600; and half that up)
QVR_TUNABLE(vr_flat_ladder_water, "1") // ropemove (his flat note 2026-12-03: a ladder out of water was hard to take): flatscreen ledge ladders in water: 1 taken wading or swimming at the surface (the eyes over the water) and through a water jump out (taking it ends the jump); 2 under water too; 0 only out of the water (before ropemove: waterlevel 2 never took one) (vr_climb.cpp flatLadderWater)
QVR_TUNABLE(vr_flat_rope_look, "25") // flatscreen ropes (vr_flat_rope): walking into a rope takes it looking no further down than this (degrees, 5..80); with vr_flat_rope_keys 1, looking up (down) further than this, forward climbs up (down) the rope, within it the move keys pump its swing
QVR_TUNABLE(vr_flat_rope_keys, "0") // flatscreen ropes and poles (ropes9, his note 2026-11-23): 0 looking up or down past vr_flat_rope_climb_pitch forward climbs up and back down, nearer level forward / back pump the swing along the view, the strafe keys always pump, a pole is only climbed; 1 as before ropes8a: looking up or down past vr_flat_rope_look forward climbs up or down, nearer level the move keys pump; 2 as ropes8a: forward always climbs up and back down, whatever the pitch, the strafe keys pump
QVR_TUNABLE(vr_flat_rope_climb_pitch, "30") // flatscreen ropes (vr_flat_rope_keys 0, ropes9): looking up or down further than this (degrees, 5..85) forward / back climb the rope; nearer level they pump its swing (eased over 5 degrees each side)
QVR_TUNABLE(vr_flat_rope_retake, "0.3") // flatscreen ropes and poles (ropes11, his note 2026-11-23: grab the same pole again after jumping off it): the rope or pole let go of (a jump, a drop) is not taken again for this long (seconds, 0..2: so the jump itself is not taken back), nor (ropes13, his note 2026-11-23: jumping off was hard) before he has been out of its reach or on the ground once since; after both, met in the air or walked into, it is taken as any other (ropes10 had kept it until he stood on the ground)
QVR_TUNABLE(vr_flat_rope_slide_speed, "200") // flatscreen ropes and poles (ropes13, his note 2026-11-23): holding crouch on an upright (or slanted) one slides down it this fast (units/s, 20..800; the climb is vr_flat_ladder_speed), the hands sliding with him, its material's scrape playing
QVR_TUNABLE(vr_flat_rope_hand_gap, "16") // flatscreen ropes, poles and chains (ropeclimb3, his flat note 2026-12-01: "one being significantly above or below"): on an upright one the two hands hold it this far apart along it, hanging still and hand over hand climbing (each new hold this far past the other: one stroke; ropeclimb3c: the grip points' spacing, laid along it from the first hold, the left hand on every other one, the right on those between, a level one's too; units, 8..32; was vr_flat_rope_climb_step 12, his yaw/pitch/roll tunables retired with it)
QVR_TUNABLE(vr_flat_rope_climb_speed, "70") // flatscreen ropes, poles and chains (ropeclimb3b, his flat note 2026-12-01: "look good and natural"): climbing an upright one hand over hand, units a second up or down (20..400; was vr_flat_ladder_speed's 100: with a stroke of vr_flat_rope_hand_gap the hands changed every 0.12-0.14 s, too fast to read; a gap of 16: every 0.16 s; 64: every 0.25 s, calmer, but a chain climbed that slowly no longer clinks, vr_physsound_chain_speed 60)
QVR_TUNABLE(vr_flat_rope_reach_time, "0.1") // flatscreen ropes, poles and chains (ropeclimb3): climbing hand over hand, the moving hand reaches its next hold in this long, arcing off the rope (seconds, 0.03..0.3; was 0.08, not tunable)
QVR_TUNABLE(vr_flat_rope_wrist_slant, "50") // flatscreen ropes, poles and chains (ropeclimb3, his flat note 2026-12-01: "the wrist angle is almost 90 degrees"): a gripping hand's knuckles follow its forearm's rise up to this much, the rope slanting through the fist (degrees, 0..60; the hand already faces along the forearm round the rope: vr_climb.cpp ropeArmOut)
QVR_TUNABLE(vr_flat_rope_wrist_yaw, "80") // flatscreen ropes, poles and chains (ropeclimb3; was vr_flat_rope_hand_yaw, his 30 then 0 left the knuckles forward, the wrist bent ~90): a hand gripping an upright one sits turned round it this far towards its own shoulder's side, the palm on that side and the knuckles across, in line with the forearm coming in from the side (degrees, 0..90)
QVR_TUNABLE(vr_flat_rope_palm_turn, "-15") // flatscreen ropes, poles and chains (ropeclimb3c, his words 2026-12-01: "the palms are not facing the sides ... more bent towards the torso", "like 45 degrees"): a gripping hand turned this much further round an upright one past vr_flat_rope_wrist_yaw, the palm facing partly towards his torso, the fingertips diagonally round the rope (degrees, -45..60; 0: the palms facing each other, clapping)
QVR_TUNABLE(vr_flat_rope_wrist_pitch, "10") // flatscreen ropes, poles and chains (ropeclimb3c, his words 2026-12-01: "my hands are a little bit pitched upwards"): a gripping hand's knuckles pitched this much more towards the ceiling (below 0: the floor) than its forearm's rise (vr_flat_rope_wrist_slant; degrees, -30..30)
QVR_TUNABLE(vr_flat_rope_elbow_wide, "4") // flatscreen ropes, poles and chains (ropeclimb3c): vr_rope_elbow_wide's flat-screen own (that one stays VR's): how wide the elbows flare out on one (0..10; as VR's 4: 6 and 9 hardly moved the pole's elbows out with the palms turned to the torso)
QVR_TUNABLE(vr_flat_rope_bar_palm_down, "35") // flatscreen level ropes and poles (monkey traverse) faced along (ropeclimb3d, his review 2026-12-01: "the wrists should have a natural angle by pointing the palms of the hands not directly level with the horizon, but a bit towards the floor (make customizable)"): each gripping hand turned round the bar this much, its palm tipped from level towards the floor, the knuckles over the top, the fist out to its own side (degrees, 0..60; 0: the palms level, facing each other; facing across it, the shuffle's overhand grip is untouched)
QVR_TUNABLE(vr_flat_rope_bar_elbow_wide, "0.5") // flatscreen level ropes and poles (monkey traverse) faced along (ropeclimb3d, his review 2026-12-01: "the wrists have very sharp angles"): how wide the elbows flare out hanging from one (0..10; vr_flat_rope_elbow_wide's for a bar: low, the elbows hang under the hands and the forearms come up into the palm-down fists, the wrists straight; the upright rope's 4 left the forearms level, the wrists bent ~60)
QVR_TUNABLE(vr_flat_rope_bar_lead_fwd, "2") // flatscreen level ropes and poles (monkey traverse) faced along (barshoulders, his flat note 2026-12-01: "the arms/shoulder can sometimes go far beyond the player's head ... slightly in front of the head when going forward"): going along it the way he faces, the trailing hand's hold stays at least this far in front of the head (units, -8..16; the hand over hand changes as the head comes this near it; was the body passing the leading hand, both hands up to 15 behind the head)
QVR_TUNABLE(vr_flat_rope_bar_lead_back, "0") // flatscreen level ropes and poles (monkey traverse) faced along (barshoulders, his flat note 2026-12-01: "at maximum at the same plane with the head when going backwards"): going along it backwards (facing the other way), the hands stay at least this far in front of the head (units, -8..16; 0: level at most; the reaching hand's new hold is placed so it gets there as it lands, the body going on meanwhile)
QVR_TUNABLE(vr_flat_rope_wrist_roll, "0") // flatscreen ropes, poles and chains (ropeclimb3): the gripping hand rolled this much about its knuckles' way (the forearm's twist), > 0 the thumb's side out to its own side (degrees, -45..45; was vr_flat_rope_hand_roll -15)
QVR_TUNABLE(vr_flat_rope_slide_hands_in, "10") // flatscreen ropes and poles (climbfix, his note 2026-11-25: the hand came off the wrist in a quick slide): while sliding the locked hands come this much lower on the rope or pole, nearer the shoulders the crouch lowers (units, 0..24, eased in), and on as far as keeps each wrist on its arm (vr_climb.cpp, the slide lock)
QVR_TUNABLE(vr_flat_ladder_reach, "16") // flatscreen ledge ladder: how far ahead of his box's front its rungs are looked for (units, 4..48)
QVR_TUNABLE(vr_flat_swing_wind_strikes, "0") // 1: the overhead swing's windup (the raise) may land a blow on what it passes (it knocked a near knight out of the strike's way); 0: only from its top on
QVR_TUNABLE(vr_flat_punch_wall_margin, "-0.5") // a punch, a shove or a weapon's swing stops this far short of a wall (-12..12 units; negative: this far into it, so the blow still meets it: at 1 short the fist's wall blow never landed)
QVR_TUNABLE(vr_flat_wall_tilt, "85") // what that push back can't clear, the drawn muzzle tilts up out of, at most this far and never past straight up (0..85 degrees; 0: off). Drawn only: the shots still go through the crosshair
QVR_TUNABLE(vr_flat_wall_tilt_fixed, "0") // the tilt's pitch: 0 the least that clears the wall (at most vr_flat_wall_tilt); 1 always all of vr_flat_wall_tilt once the wall is met
QVR_TUNABLE(vr_flat_wall_tilt_yaw, "0") // and the tilted gun also turns this far across the body, muzzle inwards (-60..60 degrees; the left hand mirrored)
QVR_TUNABLE(vr_flat_wall_tilt_roll, "0") // and cants this far, its top inwards (-90..90 degrees; the left hand mirrored)
QVR_TUNABLE(vr_flat_wall_tilt_sighted, "0") // sighted, this share of that tilt (0..1; 0: the sights stay on the ray and the gun's end goes into the wall as before; none looking down past 50)
QVR_TUNABLE(vr_flat_wall_tilt_time, "0.2") // the tilted pose eases in, and back out off the wall, over this many seconds (0..1.5; 0: at once)
QVR_TUNABLE(vr_flat_wall_tilt_pivot, "0") // what it tilts round: 0 the hand, 1 its shoulder (the arm swings the gun up and back, the hand keeps its reach; it also brings the gun up into the face)
QVR_TUNABLE(vr_flat_wall_tilt_drop, "12") // sighted, the tilted gun also comes this far down off the eye (0..20 units; all of it by 45 degrees of tilt)
QVR_TUNABLE(vr_flat_wall_raise, "0.4") // in the wall state (hipfire), a weapon whose muzzle stands lower comes up until it is this share of the view's height up from its bottom edge (0..1; 0: off), up to 12 units and never into a ceiling: a pistol turned up stood below the view
QVR_TUNABLE(vr_flat_wall_elbow, "1") // a long gun pushed back by a wall: its own hand's elbow goes out at its side, the forearm across the chest, not into it (0..1)
QVR_TUNABLE(vr_flat_wall_shoulder_keep, "0.5") // a weapon pulled back from a wall: its hands curve out and down round their shoulders, never nearer than this share of the arm's reach (0..0.8; 0: straight back, through the shoulder)
QVR_TUNABLE(vr_flat_wall_slide, "1") // a hipfire weapon meeting a wall at a slant lies flat along it (turned level out of it, out along its normal) instead of going back and tilting up (0..1; 0: off)
QVR_TUNABLE(vr_flat_wall_slide_from, "15") // all along the wall up to this angle between the gun and the wall (degrees)
QVR_TUNABLE(vr_flat_wall_slide_to, "40") // and none from this angle (head-on: back and up); one smooth curve between (degrees)
QVR_TUNABLE(vr_flat_wall_slide_time, "0.12") // the slide's share and turn ease over about this many seconds (0..1; 0: at once)
QVR_TUNABLE(vr_flat_wall_block_ads, "1") // no ironsight while the gun is tilted up at a wall: the aim key waits until it comes down (0: the ironsight as ever)
QVR_TUNABLE(vr_flat_prone_floor, "1") // lying down, a gun that would go into the floor (looking down) lies flush on it instead: turned up out of it as at a wall (vr_flat_wall_tilt's turn, its fire block and its ironsight block, vr_flat_wall_block_ads); 0 off, its end in the floor
QVR_TUNABLE(vr_flat_prone_floor_margin, "1") // the flush gun keeps this far off the floor (0..6 units)
QVR_TUNABLE(vr_flat_prone_eye, "14") // lying down, his eyes this many units over his feet (6..vr_prone_eye less 2; until 2026-11-08 vr_prone_eye less 4, the same 14): the view, and the gun's poses with it (lower, a gun looking down cannot clear the floor)
QVR_TUNABLE(vr_flat_prone_neck_drop, "4.5") // lying down, the drawn trunk hangs from this many units further under the eye (0..10; the head is not drawn): the body turns until its hips rest on the floor, so the chest lies lower, almost on it (his note 2026-11-08: the torso too high; 0 before)
QVR_TUNABLE(vr_flat_prone_jump_stands, "1") // flatscreen play, lying down: the jump key stands him up (the prone key's get-up: to a crouch or standing where it fits, as that key) and does not jump; a held jump does not jump on after it, only a fresh press does; 0 the jump key does what it does lying (the server's jump)
QVR_TUNABLE(vr_flat_flashlight_hide, "1") // flatscreen play: the torch's model is not drawn (its light still is)
QVR_TUNABLE(vr_flat_flashlight_bob, "0.02") // flatscreen play: the torch worn at the eyes keeps this share of its bob against the view (0..1; 1 as before 2026-12-01: it stood still on the walk while the view bobbed past it; 0 locked to the view: its bob, step easing, roll and kick)
QVR_TUNABLE(vr_flat_support_out, "3") // the same free hand: how far out at its own side (-30..30; 6 off the old anchor)
QVR_TUNABLE(vr_flat_shove_wind_back, "8") // the windup: the hands drawn this far back (units)
QVR_TUNABLE(vr_flat_shove_wind_up, "2") // and this far up (units)
QVR_TUNABLE(vr_flat_shove_aim_up, "0") // the push goes for this far above the crosshair's point (units; his notes 2026-11-10: higher, like the fist)
QVR_TUNABLE(vr_flat_shove_palm, "1") // how far the shoving hands turn to palms at the target, fingers up (0: kept as they were)
QVR_TUNABLE(vr_flat_shove_palm_up, "80") // the shoving hand's fingers this far above level (degrees)
QVR_TUNABLE(vr_flat_shove_palm_turn, "90") // and turned this far about the fingers so the palm faces the target (degrees; negative the other way)
QVR_TUNABLE(vr_flat_shove_both_armed, "1") // a weapon in each hand: both hands shove, weapons held, palms out (the armed humanoids' shove; 0: the off hand alone)
QVR_TUNABLE(vr_flat_shove_both_always, "1") // 1: every shove is the two-handed one, whatever the hands hold
QVR_TUNABLE(vr_flat_shove_swish, "0.35") // the shove's whoosh: the fist's swish at this volume (0: none; QC VR_FlatShove)
QVR_TUNABLE(vr_flat_shove_swish_pitch, "8") // and this many percent higher (a lighter sound)
QVR_TUNABLE(vr_flat_punch_both, "0") // 1: both hands may punch at once (as before 2026-11-10); 0: a hand punches only once the other's punch draws back
QVR_TUNABLE(vr_flat_punch_cam_pitch, "1.5") // a punch tips the view this far down into it at its reach (degrees; the view only, the aim stays)
QVR_TUNABLE(vr_flat_punch_cam_roll, "1.5") // and rolls it this far toward the punching hand's side (degrees; negative the other way)
QVR_TUNABLE(vr_flat_punch_torso_twist, "30") // and turns the chest this far, the punching shoulder forward (degrees)
QVR_TUNABLE(vr_flat_punch_torso_lean, "4") // and leans the chest this far forward (degrees)
QVR_TUNABLE(vr_flat_swing_wind, "0.26") // the overhead swing: seconds the windup takes, the hand up over the head, the weapon turned up
QVR_TUNABLE(vr_flat_swing_top, "0.06") // seconds held at the top
QVR_TUNABLE(vr_flat_swing_strike, "0.075") // seconds the strike takes, down to the crosshair
QVR_TUNABLE(vr_flat_swing_dwell, "0.08") // seconds held at its end
QVR_TUNABLE(vr_flat_swing_back, "0.25") // seconds back to the rest
QVR_TUNABLE(vr_flat_swing_raise_up, "8") // the top of the windup: the hand this far above the eye (units)
QVR_TUNABLE(vr_flat_swing_raise_fwd, "0") // and this far ahead of it (units)
QVR_TUNABLE(vr_flat_swing_raise_out, "6") // and this far out at its own side (units)
QVR_TUNABLE(vr_flat_swing_raise_pitch, "90") // the weapon turned up this far at the top (degrees from the aim; until 2026-11-10 vr_flat_swing_wind_pitch)
QVR_TUNABLE(vr_flat_swing_raise_yaw, "0") // and turned this far out to its own side (degrees; negative inwards)
QVR_TUNABLE(vr_flat_swing_raise_roll, "10") // and rolled this far, its top out to its own side (degrees; negative inwards)
QVR_TUNABLE(vr_flat_swing_end_pitch, "50") // and down this far at the strike's end (degrees below the aim)
QVR_TUNABLE(vr_flat_swing_end_pitch_melee, "90") // a melee weapon (its haft stands up the hand, not along the aim) follows through to this far down over the hold after the strike, its head below the hand (degrees; the blow is the strike at vr_flat_swing_end_pitch)
QVR_TUNABLE(vr_flat_swing_end_down, "8") // the strike ends with the hand this far under the crosshair's line (units)
QVR_TUNABLE(vr_flat_swing_end_fwd, "0") // and this far further ahead (units; negative short of it; the arm's reach still holds)
QVR_TUNABLE(vr_flat_swing_end_out, "0") // and this far out at its own side (units; negative inwards)
QVR_TUNABLE(vr_flat_swing_end_yaw, "-10") // the weapon turned this far out to its own side at the strike's end (degrees; negative inwards)
QVR_TUNABLE(vr_flat_swing_end_roll, "-10") // and rolled this far, its top out to its own side (degrees; negative inwards)
QVR_TUNABLE(vr_flat_swing_end_yaw_melee, "0") // a melee weapon's follow-through turns on this much further out over the hold after the strike (degrees; as vr_flat_swing_end_pitch_melee)
QVR_TUNABLE(vr_flat_swing_end_roll_melee, "0") // and rolls on this much further (degrees)
QVR_TUNABLE(vr_flat_melee_hold_yaw, "0") // flatscreen: a melee weapon (axe, sword, crowbar...) held is always turned this far out to its own side (degrees; negative inwards; the swing turns from it)
QVR_TUNABLE(vr_flat_melee_hold_roll, "10") // and rolled this far, its top out to its own side (degrees; negative inwards)
QVR_TUNABLE(vr_flat_swing_cam_up, "3.5") // the view tips up this far with the windup (degrees; the view only, the aim stays)
QVR_TUNABLE(vr_flat_swing_cam_down, "2.5") // and down this far with the strike (degrees)
QVR_TUNABLE(vr_flat_swing_torso_up, "3") // the chest leans back this far with the windup (degrees)
QVR_TUNABLE(vr_flat_swing_torso_down, "6") // and forward this far with the strike (degrees)
QVR_TUNABLE(vr_flat_melee_grip_below, "4") // flatparry3 (his flat note 2026-11-26: the judicator's sword held in two hands had the free hand on its blade): a weapon held as a sword whose grip lies above the holding hand, or less than this under it, is taken this far below the holding hand along the weapon (units, a fist; the knight's sword's grip is 4.5 under: unchanged; 0 off: the grip where it is)
// V with an empty hand: an overhand blow (flatmelee4, his words 2026-11-25), the fist raised over the shoulder and down onto
// the crosshair, by the overhead swing's path (vr_flatplay.cpp overheadSwing) with its own numbers; the fire button's
// straight punch unchanged. The view's and the chest's tips are the swing's (vr_flat_swing_cam_* / _torso_*).
QVR_TUNABLE(vr_flat_overhand, "1") // 1: V with an empty hand is the overhand blow; 0: the straight punch, as the fire button's (before 2026-11-25)
QVR_TUNABLE(vr_flat_overhand_wind, "0.2") // seconds of its windup, the fist up over the shoulder
QVR_TUNABLE(vr_flat_overhand_top, "0.05") // seconds held at the top
QVR_TUNABLE(vr_flat_overhand_strike, "0.09") // seconds of the strike down onto the crosshair (the blow)
QVR_TUNABLE(vr_flat_overhand_dwell, "0.08") // seconds held at its end
QVR_TUNABLE(vr_flat_overhand_back, "0.22") // seconds back to the rest
QVR_TUNABLE(vr_flat_overhand_raise_up, "8") // the top: the fist this far above the eye (units)
QVR_TUNABLE(vr_flat_overhand_raise_fwd, "-2") // and this far ahead of it (units; negative behind)
QVR_TUNABLE(vr_flat_overhand_raise_out, "9") // and this far out at its own side (units)
QVR_TUNABLE(vr_flat_overhand_raise_pitch, "50") // the fist turned up this far at the top (degrees from the aim)
QVR_TUNABLE(vr_flat_overhand_raise_yaw, "0") // and out to its own side (degrees; negative inwards)
QVR_TUNABLE(vr_flat_overhand_raise_roll, "20") // and rolled, its top out (degrees; negative inwards)
QVR_TUNABLE(vr_flat_overhand_end_pitch, "30") // the fist turned down this far at the strike's end (degrees below the aim)
QVR_TUNABLE(vr_flat_overhand_end_down, "6") // the strike ends with the fist this far under the crosshair's line (units)
QVR_TUNABLE(vr_flat_overhand_end_fwd, "0") // and this far further ahead (units; the arm's reach still holds)
QVR_TUNABLE(vr_flat_overhand_end_out, "0") // and this far out at its own side (units; negative inwards)
QVR_TUNABLE(vr_flat_overhand_end_yaw, "0") // the fist turned out at the strike's end (degrees; negative inwards)
QVR_TUNABLE(vr_flat_overhand_end_roll, "0") // and rolled (degrees)
// Both hands empty (vr_flat_overhand_both, flatmelee6, his words 2026-11-26): V's two-handed overhead blow, both fists by the
// overhand's path, mirrored and in sync; one hit, the main fist's, for both (the off fist's motion strikes nothing).
QVR_TUNABLE(vr_flat_overhand_2h_damage, "2") // the two-fisted blow's damage, times one fist's overhand blow at the same speed (2: the two fists' sum; QC VRMeleeDmg)
QVR_TUNABLE(vr_flat_overhand_2h_push, "1") // and its push (vr_melee_push), times the push its damage gives (1: the two fists' sum, as its damage; QC T_Damage_VRMelee)
QVR_TUNABLE(vr_flat_overhand_2h_raise_out, "-3") // the top: each fist this much further out at its own side than the one-fist blow's (units; negative: in, the fists together over the head)
QVR_TUNABLE(vr_flat_overhand_2h_end_out, "1.5") // the strike's end: each fist this far out at its own side of the one-fist blow's end (units; the fists land side by side, not in one another)
QVR_TUNABLE(vr_flat_parry_fwd, "14") // the guard: the hand this far ahead of the eye (units)
QVR_TUNABLE(vr_flat_parry_up, "-2") // and this far above it (units; negative below)
QVR_TUNABLE(vr_flat_parry_out, "4") // and this far out at its own side (units; negative inwards)
QVR_TUNABLE(vr_flat_parry_pitch, "5") // the weapon's tip this far up off level (degrees; negative down)
QVR_TUNABLE(vr_flat_parry_yaw, "0") // and this far forward of straight across the view (degrees; negative back towards you; past 45 it points at what it parries and no longer does)
QVR_TUNABLE(vr_flat_parry_roll, "-5") // and the weapon rolled this far about its own line (degrees; its edge from forward towards up)
QVR_TUNABLE(vr_flat_parry_in_time, "0.05") // seconds into the guard from the hold (0: at once)
QVR_TUNABLE(vr_flat_parry_out_time, "0.1") // seconds back to the hold when the button is let go (0: at once)
QVR_TUNABLE(vr_flat_parry_unflip_time, "0.1") // flatparry2 (with vr_flat_parry_rev 0, flatparry3): a flipped (inverted) grip turns back to the normal grip over this long as the guard is raised, and flips again over as long once the guard is down (vr_view_weapon.cpp gripFlipStep; 0: at once; negative: the guard keeps the flipped grip)
QVR_TUNABLE(vr_flat_parry_rev, "1") // flatparry3 (his flat note 2026-11-26: "we do actually need reverse grip parry poses"): 1 a flipped (inverted) grip's guard keeps the grip flipped and takes the reverse-grip guard below (vr_flat_parry_rev_*: the fist at its own side, the blade out of its little finger's side across the view, a hammer-fist guard); 0 the guard draws the grip upright for the normal guard (vr_flat_parry_unflip_time)
QVR_TUNABLE(vr_flat_parry_rev_fwd, "13") // the reverse-grip guard: the hand this far ahead of the eye (units)
QVR_TUNABLE(vr_flat_parry_rev_up, "1") // and this far above it (units; negative below)
QVR_TUNABLE(vr_flat_parry_rev_out, "6") // and this far out at its own side (units; negative inwards)
QVR_TUNABLE(vr_flat_parry_rev_pitch, "5") // the weapon's tip this far up off level (degrees; negative down)
QVR_TUNABLE(vr_flat_parry_rev_yaw, "0") // and this far forward of straight across the view (degrees; negative back towards you)
QVR_TUNABLE(vr_flat_parry_rev_roll, "-60") // and the weapon rolled this far about its own line (degrees; mirrored for the left hand)
QVR_TUNABLE(vr_flat_parry_rev_in_time, "0.2") // seconds into the reverse-grip guard from the raised flipped hold (longer than the upright guard's vr_flat_parry_in_time: a bigger turn; 0 at once)
QVR_TUNABLE(vr_flat_parry_rev_out_time, "0.2") // seconds back to the flipped hold when the button is let go (0: at once)
QVR_TUNABLE(vr_flat_parry_shaft_at, "0.8") // flatparry2: in the guard, a sword-mode melee weapon with no Blade hotspot of its own (the ogres' hammer and mace, the fury's sword; a Blade hotspot at share 0 counts as none) has the free hand on its shaft or blade this share of the way from the hand to the tip/head, as a Blade hotspot there would (then held within vr_flat_parry_shaft_reach); 0: none, the hand stays
QVR_TUNABLE(vr_flat_parry_shaft_reach, "22") // flatparry2: vr_flat_parry_blade_reach for that shaft point: the free hand at most this far from the holding hand (units; longer than the blade's 14 so a hammer's or mace's hand sits near the head; 0 no limit)
QVR_TUNABLE(vr_flat_parry_cone, "120") // flatscreen: in the guard, any melee blow from within this many degrees of where you look (all of the cone, centred on the view) is parried, whatever its way (QC VR_Parry_FlatGuard; the headset keeps the directional parry); 0: the headset's rules
// Flatscreen > Fists: Jabs and Guard (flatfists, his words 2026-11-27: "When both hands are empty, LMB should alternate
// between left and right jabs, RMB should parry (use the crossed arms pose, provide cvars/tunables to tweak it)"): both hands
// empty (no weapon, nothing held); vr_flatplay.cpp pollKeys, fistGuardPose; QC VR_Parry_FlatFists.
QVR_TUNABLE(vr_flat_jab_alternate, "1") // flatscreen, both hands empty: the left button's jab is thrown by each hand in turn, the right first (held: one after another, vr_flat_jab_repeat); 0 the left button the right hand's punch, the right button the left's (before 2026-11-27)
QVR_TUNABLE(vr_flat_jab_repeat, "0.4") // the left button held: seconds from one jab's start to the next one's (at least until the last one draws back: one hand at a time, vr_flat_punch_both)
QVR_TUNABLE(vr_flat_fist_guard, "1") // flatscreen, both hands empty: the right button held crosses the forearms before the face in a guard that parries melee blows from the front (QC VR_Parry_FlatFists); 0 the right button the left hand's punch (before 2026-11-27)
QVR_TUNABLE(vr_flat_fist_guard_fwd, "9") // the guard: each fist this far ahead of the eye (units)
QVR_TUNABLE(vr_flat_fist_guard_up, "3") // and this far above it (units; negative below)
QVR_TUNABLE(vr_flat_fist_guard_cross, "4") // and this far past the middle onto the other side (units: the forearms crossed in an X; negative: each on its own side)
QVR_TUNABLE(vr_flat_fist_guard_stagger, "1.5") // the right fist this much further ahead than the left (units: the forearms on one another, not in one another)
QVR_TUNABLE(vr_flat_fist_guard_pitch, "45") // each fist turned up off the level look (degrees: the forearms rising to the fists)
QVR_TUNABLE(vr_flat_fist_guard_yaw, "45") // and in, across the body (degrees; negative out)
QVR_TUNABLE(vr_flat_fist_guard_roll, "0") // and rolled, its top out to its own side (degrees; negative in)
QVR_TUNABLE(vr_flat_fist_guard_in_time, "0.1") // seconds into the guard (0: at once)
QVR_TUNABLE(vr_flat_fist_guard_out_time, "0.12") // seconds back to the rest when the button is let go (0: at once)
QVR_TUNABLE(vr_flat_fist_guard_cone, "120") // in the guard, a melee blow from within this many degrees of where you look (the whole cone, centred on the view) is parried by the crossed arms, whatever its way; 0: the headset's crossed arms only (QC VR_Parry_ArmsCrossed)
QVR_TUNABLE(vr_flat_fist_guard_reduction, "0.45") // the share of a blow the guard takes off (0.45: the headset's crossed arms, vr_parry_unarmed_reduction; 1 all of it); less damage, less of its knockback
QVR_TUNABLE(vr_flat_fist_guard_push, "1") // the parry's push back on you, times the crossed arms' own (vr_parry_push_player; 0 none)

// Flatscreen > Guard Bash and Blade Grip (his notes 2026-11-23: the fire button in the guard bashes, as the headset's bash;
// a sword's free hand takes its blade near the tip in the guard; vr_flatplay.cpp startBash, bashPose, bladePin; QC VR_FlatBash)
QVR_TUNABLE(vr_flat_bash_wind_time, "0.15") // the bash: seconds the guard is drawn back first
QVR_TUNABLE(vr_flat_bash_push_time, "0.07") // seconds the push out takes (0.02..0.5)
QVR_TUNABLE(vr_flat_bash_hold_time, "0.06") // seconds held out; the bash lands at its end (the smoothed hand all the way out)
QVR_TUNABLE(vr_flat_bash_recover_time, "0.2") // seconds back to the guard (0.05..1)
QVR_TUNABLE(vr_flat_bash_anim_speed, "1") // the bash's parts all played this many times faster (0.25..4)
QVR_TUNABLE(vr_flat_bash_reach, "12") // the guard pushed this far out ahead at the push's end (units; the arm's reach still holds)
QVR_TUNABLE(vr_flat_bash_wind_back, "8") // and drawn this far back in the windup (units)
QVR_TUNABLE(vr_flat_bash_cooldown, "0.5") // seconds from one bash (or shove) to the next (at least the whole bash; the game's own bash cooldown holds too)
QVR_TUNABLE(vr_flat_parry_blade, "1") // flatscreen: in the guard with a weapon held as a sword (a Blade hotspot: swords, the crowbar), the free hand takes the blade near its tip at that hotspot, and lets go as the guard ends (0: it stays where it was)
QVR_TUNABLE(vr_flat_parry_blade_in_time, "0.12") // seconds the free hand takes to reach the blade (0: at once)
QVR_TUNABLE(vr_flat_parry_blade_out_time, "0.15") // seconds back to where it was once it lets go (0: at once)
QVR_TUNABLE(vr_flat_parry_blade_palm, "1") // the free hand on the blade palm down, over it (0: turned the least from how it was: palm up under it)
QVR_TUNABLE(vr_flat_parry_blade_reach, "14") // the free hand on the blade at most this far from the holding hand (units, about shoulder width: the crowbar's hotspot; a long blade's hotspot is brought in; 0 no limit)

// Flatscreen > Two-Handed Melee Stance (his notes 2026-11-12: a melee weapon with a two-handed grip is always held in both
// hands while the other hand is empty; vr_flatplay.cpp twoHandPose, vr_flatsight.cpp carries the free hand onto the grip)
QVR_TUNABLE(vr_flat_melee_2h, "1") // flatscreen: a melee weapon swung by a handle (axe, swords, crowbar, Mjolnir, super axe; not the 1H dagger) is held in both hands, the free hand on its grip, while the other hand is empty (0: one hand)
QVR_TUNABLE(vr_flat_melee_2h_time, "0.25") // seconds from the one-handed hold into the two-handed stance and back (0: at once)
QVR_TUNABLE(vr_flat_melee_2h_fwd, "-2") // the two-handed stance: the weapon's hand this far further ahead than in the one-handed hold (units)
QVR_TUNABLE(vr_flat_melee_2h_up, "2") // and this far higher (units; negative lower)
QVR_TUNABLE(vr_flat_melee_2h_out, "-2") // and this far further out at its own side (units; negative in towards the middle)
QVR_TUNABLE(vr_flat_melee_2h_pitch, "-10") // and turned up this far over the hold (degrees; negative: the weapon's top leans forward)
QVR_TUNABLE(vr_flat_melee_2h_yaw, "0") // and this far out to its own side (degrees; negative inwards)
QVR_TUNABLE(vr_flat_melee_2h_roll, "0") // and rolled this far, its top out to its own side (degrees; negative: the top leans in across the body)
// The spear pose (lancespear: a pole weapon, its own Other Hand Anywhere 3, the Crystal Lance): the holding hand over the
// gun's hold (its pole already along the crosshair's way: its Shot Pitch), the other hand on the pole ahead of it.
QVR_TUNABLE(vr_flat_pole_fwd, "-10") // the spear pose: the holding hand this far further ahead than a gun's hold (units)
QVR_TUNABLE(vr_flat_pole_up, "-8.5") // and this far higher (units; negative lower)
QVR_TUNABLE(vr_flat_pole_out, "3") // and this far further out at its own side (units; negative in towards the middle)
QVR_TUNABLE(vr_flat_pole_roll, "0") // and rolled this far about its pole (degrees)
QVR_TUNABLE(vr_flat_pole_off_along, "8") // the other hand on the pole this far ahead of the holding hand (units; negative behind it)
QVR_TUNABLE(vr_flat_pole_off_roll, "0") // and rolled this far about its own forward, along the pole, about its palm (degrees; mirrored for the off hand; drawn only)
// (flatmelee2, his notes 2026-11-23: each hand's place and turn, where they lie along the shaft.)
QVR_TUNABLE(vr_flat_pole_pitch, "8") // the spear turned about the holding fist, its tip up (degrees; drawn only: the beam keeps to the crosshair)
QVR_TUNABLE(vr_flat_pole_yaw, "5") // and its tip in towards the middle (degrees; negative out; drawn only)
QVR_TUNABLE(vr_flat_pole_along, "-2.5") // the holding hand this far up the pole towards its tip (units; negative towards the butt: the pole slid through the fist)
QVR_TUNABLE(vr_flat_pole_off_up, "0") // the other hand this far up off the pole (units; negative down)
QVR_TUNABLE(vr_flat_pole_off_out, "0") // and this far out to its own side (units; negative in)
QVR_TUNABLE(vr_flat_pole_off_pitch, "-40") // the other hand on the pole pitched up this far in its own frame, about its palm (degrees; drawn only)
QVR_TUNABLE(vr_flat_pole_off_yaw, "34") // and yawed left this far (degrees; mirrored for the off hand; drawn only)
QVR_TUNABLE(vr_flat_pole_hand_pitch, "30") // the holding hand alone pitched up this far on the pole, the spear unturned (degrees; drawn only)
QVR_TUNABLE(vr_flat_pole_hand_yaw, "0") // and yawed left this far (degrees; mirrored for the off hand; drawn only)
QVR_TUNABLE(vr_flat_pole_hand_roll, "0") // and rolled this far about its own forward (degrees; mirrored for the off hand; drawn only)
QVR_TUNABLE(vr_flat_pole_hand_fwd, "1") // the holding hand alone moved this far forward in its own frame, the spear unmoved (units; drawn only; lance4)
QVR_TUNABLE(vr_flat_pole_hand_up, "0") // and up (units; negative down; drawn only)
QVR_TUNABLE(vr_flat_pole_hand_out, "-0.25") // and out to its own side (units; negative in; mirrored for the off hand; drawn only)
// (polepose, his flat notes 2026-11-25: every pole weapon's tip line on what the crosshair is on; the Lance's right button parries.)
QVR_TUNABLE(vr_flat_pole_aim_point, "1") // a pole weapon's line from its tip goes through what the crosshair is on, held and thrust (0: along the crosshair's way, beside it)
QVR_TUNABLE(vr_flat_pole_aim_near, "64") // but never nearer than this along the crosshair's ray (units)
QVR_TUNABLE(vr_flat_pole_rmb_parry, "1") // the right mouse button with a pole gun (the Crystal Lance) raises the spear's parry guard (0: its ironsight)
// The spear thrust (flatmelee2, his notes 2026-11-23): V with a pole weapon; vr_flatplay.cpp thrustPose.
QVR_TUNABLE(vr_flat_thrust, "2") // flatscreen: V thrusts as a spear: 1 a pole weapon (the Crystal Lance), 2 a stabbing blade too (a sword, a dagger); 0 V swings them (a pole weapon overhead, a blade as its fire button does)
QVR_TUNABLE(vr_flat_thrust_wind_time, "0.16") // seconds of its windup, drawn back along the pole
QVR_TUNABLE(vr_flat_thrust_wind_back, "16") // units drawn back along the pole
QVR_TUNABLE(vr_flat_thrust_wind_up, "1") // and up (units; negative down)
QVR_TUNABLE(vr_flat_thrust_wind_pitch, "6") // the tip turned up (degrees; negative down)
QVR_TUNABLE(vr_flat_thrust_wind_yaw, "0") // and in towards the middle (degrees; negative out)
QVR_TUNABLE(vr_flat_thrust_hold_time, "0.05") // seconds held drawn back
QVR_TUNABLE(vr_flat_thrust_strike_time, "0.1") // seconds of the thrust out (the blow)
QVR_TUNABLE(vr_flat_thrust_reach, "16") // its end this far ahead of the spear pose along the pole (units; within the arm's reach)
QVR_TUNABLE(vr_flat_thrust_up, "0") // and up (units; negative down)
QVR_TUNABLE(vr_flat_thrust_pitch, "-3") // the tip turned up at its end (degrees; negative down)
QVR_TUNABLE(vr_flat_thrust_yaw, "0") // and in towards the middle (degrees; negative out)
QVR_TUNABLE(vr_flat_thrust_dwell_time, "0.08") // seconds held out
QVR_TUNABLE(vr_flat_thrust_back_time, "0.25") // seconds back to the spear pose
QVR_TUNABLE(vr_flat_thrust_off_slide, "2") // thrust out, the other hand rides with the pole, sliding back along it this far at the full reach (units; 0 carried all the way, the thrust's reach: stays put)
QVR_TUNABLE(vr_flat_thrust_2h_drive, "1") // a gun held in two hands thrust with its bayonet (V): this share of the free arm's reach no longer pulls it back while it goes out, both hands drive it forward (0: the free arm's reach holds it back, as before)
QVR_TUNABLE(vr_flat_thrust_arm_stretch, "1.35") // the arms' IK may stretch to this (times their length; vr_body_arm_stretch when not thrusting) as the thrust goes out, so the other hand keeps on the pole
// The one-handed thrust (flatthrust, his decision 2026-11-24): V with a blade stuck in by its point (weapons.txt embed 1).
QVR_TUNABLE(vr_flat_thrust_1h_reach, "14") // a one-handed blade's thrust ends this far out along the blade (units; within the arm's reach)
// (bayonet4, his flat note vrtesthall_2026-12-03_23-40-45: blade blows on an enemy right beside him "just go through")
QVR_TUNABLE(vr_flat_melee_lunge, "16") // flatscreen: a blade's blow (a melee weapon's or a loose blade's swing, a one-handed thrust) leans on past the arm's reach to what the crosshair is on, up to this far (units; 0: the arm's reach only)
QVR_TUNABLE(vr_flat_melee_bite, "6") // and goes this far into it (units)
QVR_TUNABLE(vr_flat_melee_prop_lunge, "24") // flatscreen: a loose blade's swing (the bayonet taken off, held by its handle) leans this far past the arm's reach instead (its point stands up off the fist: it comes down on him later in the swing; units)
QVR_TUNABLE(vr_flat_melee_prop_bite, "12") // and goes this far into it (units)
// (thrustpose, his flat note 2026-12-04: "the elbow gets a little bit too close to the center and obscures the camera ... The
// target should be the same, it's just that the current path that the hand takes is a bit too centered.") A one-handed
// thrust's path (a bayonet gun, a sword, a dagger; the loose bayonet has its own set below), not its target: eased in and
// out, 0 at the rest and at the strike's end, most at the windup's hold; the elbow's swivel held from the windup through
// the strike.
QVR_TUNABLE(vr_flat_thrust_1h_path_out, "0") // the hand's path bowed this far out to its own side on the way (units; negative in)
QVR_TUNABLE(vr_flat_thrust_1h_path_up, "0") // and this far up (units; negative down)
QVR_TUNABLE(vr_flat_thrust_1h_path_pitch, "0") // the blade's point turned up on the way (degrees; negative down)
QVR_TUNABLE(vr_flat_thrust_1h_path_yaw, "0") // and in towards the middle (degrees; negative out)
QVR_TUNABLE(vr_flat_thrust_1h_elbow_out, "0") // the elbow swung out about the shoulder-to-wrist line through the thrust (degrees; negative in)
// (thrustpose2, his words 2026-12-04: "Add another set of cvars specifically for the loose bayonet".) The same five for the
// loose bayonet carried in the fist alone (the bayonet off the gun), used instead of the 1h set for its thrust.
QVR_TUNABLE(vr_flat_thrust_loose_path_out, "8") // the hand's path bowed this far out to its own side on the way (units; negative in)
QVR_TUNABLE(vr_flat_thrust_loose_path_up, "-8") // and this far up (units; negative down)
QVR_TUNABLE(vr_flat_thrust_loose_path_pitch, "0") // the blade's point turned up on the way (degrees; negative down)
QVR_TUNABLE(vr_flat_thrust_loose_path_yaw, "45") // and in towards the middle (degrees; negative out)
QVR_TUNABLE(vr_flat_thrust_loose_elbow_out, "8") // the elbow swung out about the shoulder-to-wrist line through the thrust (degrees; negative in)
// (flatmelee4, his words 2026-11-25: "the windup should go further back"; its own offsets, turn and times, not the pole's.)
QVR_TUNABLE(vr_flat_thrust_1h_wind_back, "16") // its windup draws the fist this far back along the blade (units; 8 until 2026-11-25)
QVR_TUNABLE(vr_flat_thrust_1h_wind_up, "3") // and up (units; negative down; 2 until 2026-11-25)
QVR_TUNABLE(vr_flat_thrust_1h_wind_out, "0") // and out to its own side (units; negative in)
QVR_TUNABLE(vr_flat_thrust_1h_wind_pitch, "8") // the blade's point turned up at the windup's end (degrees; negative down)
QVR_TUNABLE(vr_flat_thrust_1h_wind_yaw, "0") // and in towards the middle (degrees; negative out)
QVR_TUNABLE(vr_flat_thrust_1h_wind_roll, "0") // and rolled about the blade, its top out to its own side (degrees)
QVR_TUNABLE(vr_flat_thrust_1h_up, "0") // the thrust's end this far up (units; negative down)
QVR_TUNABLE(vr_flat_thrust_1h_pitch, "-3") // the point turned up at its end (degrees; negative down)
QVR_TUNABLE(vr_flat_thrust_1h_yaw, "0") // and in towards the middle (degrees; negative out)
QVR_TUNABLE(vr_flat_thrust_1h_wind_time, "0.2") // seconds of the windup (0.16, the pole's, until 2026-11-25)
QVR_TUNABLE(vr_flat_thrust_1h_hold_time, "0.05") // seconds held drawn back
QVR_TUNABLE(vr_flat_thrust_1h_strike_time, "0.1") // seconds of the thrust out (the blow)
QVR_TUNABLE(vr_flat_thrust_1h_dwell_time, "0.08") // seconds held out
QVR_TUNABLE(vr_flat_thrust_1h_back_time, "0.25") // seconds back to the hold (the recover)
QVR_TUNABLE(vr_flat_thrust_1h_in, "3") // the fist comes this far in towards the middle as the blade turns onto the crosshair (units; negative out)
QVR_TUNABLE(vr_flat_thrust_1h_near, "48") // the blade points at what the crosshair is on, but never nearer than this along its ray (units)
// A weapon held with its grip flipped (QVR_WPNFLAG_REVGRIP), per family (flatmelee4, his words 2026-11-25: "held a bit overhead
// and strike a bit downwards"): the hand moved by the flip's drawn share (fwd / up / out: the view's), the weapon turned about
// the fist (pitch / yaw / roll; drawn only: the shot and the blow keep to the game's hand), the thrust (V) aimed `down` under the
// crosshair's line. Until 2026-11-25 vr_flat_revgrip_pitch (blades), vr_flat_thrust_1h_rev_down 40 and _rev_up 6.
QVR_TUNABLE(vr_flat_revgrip_sword_fwd, "-10") // a sword held flipped: the hand this far further ahead (units; negative back over the head)
QVR_TUNABLE(vr_flat_revgrip_sword_up, "14") // and up (units; negative down)
QVR_TUNABLE(vr_flat_revgrip_sword_out, "0") // and out to its own side (units; negative in)
QVR_TUNABLE(vr_flat_revgrip_sword_pitch, "85") // turned about the fist, its point forward and slightly down (degrees)
QVR_TUNABLE(vr_flat_revgrip_sword_yaw, "0") // and turned in towards the middle (degrees)
QVR_TUNABLE(vr_flat_revgrip_sword_roll, "0") // and rolled, its top out (degrees)
QVR_TUNABLE(vr_flat_revgrip_sword_down, "5") // its thrust stabs this far further under the line to the crosshair target (degrees)
QVR_TUNABLE(vr_flat_revgrip_dagger_fwd, "-10") // a dagger held flipped: the same
QVR_TUNABLE(vr_flat_revgrip_dagger_up, "14")
QVR_TUNABLE(vr_flat_revgrip_dagger_out, "0")
QVR_TUNABLE(vr_flat_revgrip_dagger_pitch, "85")
QVR_TUNABLE(vr_flat_revgrip_dagger_yaw, "0")
QVR_TUNABLE(vr_flat_revgrip_dagger_roll, "0")
QVR_TUNABLE(vr_flat_revgrip_dagger_down, "5")
QVR_TUNABLE(vr_flat_revgrip_pole_fwd, "-8") // a pole weapon held flipped (the spear, the Crystal Lance): raised overhead, pointing slightly down
QVR_TUNABLE(vr_flat_revgrip_pole_up, "19")
QVR_TUNABLE(vr_flat_revgrip_pole_out, "-2")
QVR_TUNABLE(vr_flat_revgrip_pole_pitch, "180") // (its head forward and slightly down; drawn only so the Lance's beam keeps to the crosshair)
QVR_TUNABLE(vr_flat_revgrip_pole_yaw, "0")
QVR_TUNABLE(vr_flat_revgrip_pole_roll, "0")
QVR_TUNABLE(vr_flat_revgrip_pole_down, "0")
QVR_TUNABLE(vr_flat_revgrip_pole_off_along, "9") // (polepose) the other hand on a flipped pole this far ahead of the holding hand along it (units; vr_flat_pole_off_along upright)
QVR_TUNABLE(vr_flat_revgrip_pole_off_up, "0") // flatparry3 (his flat note 2026-11-26): the other hand on a flipped pole this far up off it (units; negative down; vr_flat_pole_off_up upright; by the flip's share, in every flipped state: held, guarding, thrust)
QVR_TUNABLE(vr_flat_revgrip_pole_off_out, "0") // and this far out to its own side (units; negative in; vr_flat_pole_off_out upright)
QVR_TUNABLE(vr_flat_revgrip_pole_off_pitch, "40") // and pitched up this far in its own frame, about its palm (degrees; vr_flat_pole_off_pitch upright; drawn only)
QVR_TUNABLE(vr_flat_revgrip_pole_off_yaw, "34") // and yawed left this far (degrees; mirrored for the off hand; vr_flat_pole_off_yaw upright; drawn only)
QVR_TUNABLE(vr_flat_revgrip_pole_off_roll, "0") // and rolled this far about its own forward, along the pole (degrees; mirrored for the off hand; vr_flat_pole_off_roll upright; drawn only)
// Flipped-grip attacks (flatmelee5): overhead/icepick swing (LMB with flipped dagger or sword) and downward thrust (V, or LMB with flipped spear/Lance).
QVR_TUNABLE(vr_flat_revgrip_swing_wind, "0.16") // seconds of its windup from the raised flipped pose
QVR_TUNABLE(vr_flat_revgrip_swing_top, "0.04") // seconds held at the top
QVR_TUNABLE(vr_flat_revgrip_swing_strike, "0.085") // seconds of the downward/forward strike onto the crosshair target (the blow)
QVR_TUNABLE(vr_flat_revgrip_swing_dwell, "0.08") // seconds held at its end
QVR_TUNABLE(vr_flat_revgrip_swing_back, "0.22") // seconds back to the raised flipped pose
QVR_TUNABLE(vr_flat_revgrip_swing_raise_up, "14") // the windup's top: hand this far above the eye (units)
QVR_TUNABLE(vr_flat_revgrip_swing_raise_fwd, "-8") // and ahead of it (units; negative behind)
QVR_TUNABLE(vr_flat_revgrip_swing_raise_out, "6") // and out at its own side (units)
QVR_TUNABLE(vr_flat_revgrip_swing_raise_pitch, "20") // wrist turned up this far from the flipped pose at the top (degrees)
QVR_TUNABLE(vr_flat_revgrip_swing_raise_yaw, "0") // and out to its own side (degrees; negative inwards)
QVR_TUNABLE(vr_flat_revgrip_swing_raise_roll, "0") // and rolled, its top out (degrees; negative inwards)
QVR_TUNABLE(vr_flat_revgrip_swing_end_pitch, "45") // wrist turned down this far from the flipped pose at the strike's end (degrees)
QVR_TUNABLE(vr_flat_revgrip_swing_end_down, "-6") // strike ends with the hand this far under the crosshair target (units)
QVR_TUNABLE(vr_flat_revgrip_swing_end_fwd, "0") // and this far further ahead towards/through the target (units; arm reach holds)
QVR_TUNABLE(vr_flat_revgrip_swing_end_out, "0") // and out at its own side (units; negative inwards)
QVR_TUNABLE(vr_flat_revgrip_swing_end_yaw, "-5") // turned out at the strike's end (degrees; negative inwards)
QVR_TUNABLE(vr_flat_revgrip_swing_end_roll, "0") // and rolled (degrees)
QVR_TUNABLE(vr_flat_revgrip_thrust_wind_back, "8") // flipped-grip thrust: windup draws back along the line this far (units)
QVR_TUNABLE(vr_flat_revgrip_thrust_wind_up, "4") // and lifts up (units; negative down)
QVR_TUNABLE(vr_flat_revgrip_thrust_wind_pitch, "10") // tip turned up at windup (degrees; negative down)
QVR_TUNABLE(vr_flat_revgrip_thrust_reach, "26") // flipped-grip thrust: drives forward along the line towards target this far (units; arm reach holds)
QVR_TUNABLE(vr_flat_revgrip_thrust_up, "4") // and up/down at thrust end (units; negative down)
QVR_TUNABLE(vr_flat_revgrip_thrust_pitch, "-10") // tip turned up/down at thrust end (degrees; negative down)
QVR_TUNABLE(vr_flat_embed_pull, "12") // flatscreen: a blade stuck in a body, its hand's fire button pulls the hand back this far along the blade (units; QC vr_embedhold.qc VR_Embed_FlatHand)
QVR_TUNABLE(vr_flat_embed_pull_time, "0.2") // seconds of that pull back (and of the hand's way back onto the grip)
QVR_TUNABLE(vr_flat_embed_pull_hold, "0.25") // seconds held pulled back, the blade following it out by the hold's rules
QVR_TUNABLE(vr_flat_embed_fire_tap, "0.3") // embedfire: flatscreen, a stuck weapon that fires there (the Crystal Lance): its fire button is its trigger; a tap (let go within this many seconds, nothing fired) pulls as above (QC vr_embedhold.qc VR_Embed_FlatPull)
QVR_TUNABLE(vr_flat_embed_arm, "1") // flatscreen: a hand on a stuck blade stays on its arm: standing still nothing lets go and the blade stays in; as its holder steps off it (walking away) the arm draws a pointed blade back out of a light body or lets go of a heavy one; a stab goes no deeper than the arm follows (QC VR_Embed_FlatArm; 0: only H lets go)
QVR_TUNABLE(vr_flat_embed_arm_slip, "10") // flatscreen: cm a hand on a stuck blade may slip off its handle, drawn on its arm, before it lets go or pulls the blade out while going off it (standing still the arm holds however far; vr_flat_embed_arm)
QVR_TUNABLE(vr_flat_embed_other_hand, "30") // flatscreen: a free, empty other hand takes a two-handed blade stuck by the hand too (or held by one hand later) when its grip or shaft is within the other arm's reach from the shoulder (60 cm) plus this many cm (QC VR_Embed_FlatOtherCanJoin; 0: never)
QVR_TUNABLE(vr_flat_melee_2h_parry_fwd, "0") // the parry's guard held in two hands: the hand this far further ahead than the one-handed guard (units)
QVR_TUNABLE(vr_flat_melee_2h_parry_up, "0") // and this far higher (units; negative lower)
QVR_TUNABLE(vr_flat_melee_2h_parry_out, "2") // and this far further out at its own side (units; negative inwards)
QVR_TUNABLE(vr_flat_melee_2h_parry_pitch, "0") // and turned up this far over the one-handed guard (degrees; negative down)
QVR_TUNABLE(vr_flat_melee_2h_parry_yaw, "0") // and this far out to its own side (degrees; negative inwards)
QVR_TUNABLE(vr_flat_melee_2h_parry_roll, "0") // and rolled this far, its top out to its own side (degrees; negative inwards)

// Flatscreen > Model FOV
QVR_TUNABLE(vr_flat_model_fov_near, "18") // the model FOV in full up to this far from the eye (units): past the elbows (16.5) and a hipfire muzzle (17.5), short of the hips (22)
QVR_TUNABLE(vr_flat_model_fov_far, "35") // and none past this far (units): the knees (35), so the shins and feet (47) stay on the floor

// Flatscreen > Ironsight
QVR_TUNABLE(vr_flat_ads_relief, "4") // the ironsight: how far from the eye the rear sight stands, along the sight line (3..30 units; the sights stay on the ray at any value), as it is at fov vr_flat_aim_fov_ref with no model fov: another fov or vr_flat_model_fov scales it so the sight picture keeps its size (flatsight::reliefScale). vr_flatsight.cpp solves the hand from the weapon's sight line
QVR_TUNABLE(vr_flat_ads_wall_keep, "8") // the ironsight: a wall or the floor pushes the rear sight no nearer the eye than this (3..30 units); past it the gun's end enters the surface and is hidden there, and no gun looms
QVR_TUNABLE(vr_flat_ads_screen_x, "0") // the ironsight: the whole sight picture moved right on the screen, percent of its height (-25..25; 0: the centre). The crosshair and the shots go with it
QVR_TUNABLE(vr_flat_ads_screen_y, "0") // the same, up (negative: down)
QVR_TUNABLE(vr_flat_ads_near, "24") // vr_flat_gun_near with the ironsight on, eased to it over the same seconds (8..60; 24: the same distance, so the ironsight changes nothing about it by default)
QVR_TUNABLE(vr_flat_aim_fov, "45") // the flatscreen ironsight (vr_flat_aim, the right mouse button with one weapon held and the other hand empty; vr_flatsight.cpp): how many degrees the field of view narrows while it is on, at fov vr_flat_aim_fov_ref (0..75; 0: the view stays wide); at any other fov the same magnification (tangents), so a fov change keeps the zoom. The look's speed keeps its measure (in_sdl.c IN_FovScale) and the HUD is unchanged
QVR_TUNABLE(vr_flat_aim_fov_ref, "95") // the fov vr_flat_aim_fov's degrees and vr_flat_ads_relief's units are counted at (60..130; 95: his; at fov 90 vr_flat_aim_fov 12/30/45 take 11.9/29.5/43.7 off)
QVR_TUNABLE(vr_flat_aim_time, "0.15") // the same ironsight: how long its whole travel takes, in seconds -- onto the crosshair, and back off it (0.05..1.00; 0: at once). The field of view is narrowed by vr_flat_aim_fov's degrees times how far that travel has gone, so the view closes and opens with the weapon instead of at the press
QVR_TUNABLE(vr_flat_zoom_up, "0") // the zoom-only aim's move of the gun (vr_flat_zoom_centre): raised this far towards the middle of the screen (units in the view's frame, -8..8; negative: lowered), eased in with it
QVR_TUNABLE(vr_flat_zoom_fwd, "0") // and pushed out this far along the view (units, -8..8; negative: drawn in)
QVR_TUNABLE(vr_flat_zoom_time, "-1") // how long that move takes, in seconds, onto the middle and back (0..1; 0 at once; -1: vr_flat_aim_time, the zoom's own travel, so it moves as the view narrows)
QVR_TUNABLE(vr_flat_aim_point, "1") // 1: a gun points from its muzzle at what the ray through the screen's centre hits, every frame, hipfire and ironsight (the shot goes through the crosshair at any range); 0: along the view, beside the crosshair by the muzzle's distance off the ray

// Flatscreen > Eye
QVR_TUNABLE(vr_flat_eye_pivot, "1") // 1: the flatscreen look's pitch turns the eye about a point in his neck, as a head does (a look down carries it forward, clear of his chest; a level look's eye is where it always was); 0: the eye turns about itself
QVR_TUNABLE(vr_flat_eye_fwd, "1") // the eye off that point, forward at a level look (0..8 units)
QVR_TUNABLE(vr_flat_eye_up, "4") // the same, up (0..8 units)
QVR_TUNABLE(vr_flat_eye_lean, "12") // the chest's share of a look carries the head with it, about a point in the spine this far under the neck (0..30 units; with vr_flat_body_pose)
QVR_TUNABLE(vr_flat_eye_pitched_body, "30") // the body pitched forward this many degrees (swimming, lying down) or more, a look up no longer carries the eye back nor leans the chest (0..90; 0: always does)
QVR_TUNABLE(vr_flat_cam_fwd, "0") // how far the flatscreen eye is nudged forward, in the view's frame (-20..20 units; + is forward, towards what he looks at)
QVR_TUNABLE(vr_flat_cam_up, "0") // the same, up (-20..20; + is higher; the crouch's own drop (vr_flat_crouch_drop) is added to it, not replaced by it)
QVR_TUNABLE(vr_flat_cam_side, "0") // the same, sideways (-20..20; + is the view's own right, which is his left when he looks at it on the screen)

// Flatscreen > Body Pose
QVR_TUNABLE(vr_flat_body_pose, "1") // 1: the hands stand on the body: on the shoulders the arms hang from, the chest takes a share of the look, the crouch lowers the shoulders, with limits (0: the view-fixed pose before it)
QVR_TUNABLE(vr_flat_chest_down, "0") // the chest's share of a look down (0..1): 0.3 of 85 degrees bends it 25
QVR_TUNABLE(vr_flat_chest_up, "0.2") // the chest's share of a look up (0..1)
QVR_TUNABLE(vr_flat_arm_down, "0.7") // the arm's share of a look down, about its shoulder (0..1.5)
QVR_TUNABLE(vr_flat_arm_up, "0.85") // the arm's share of a look up, about its shoulder (0..1.5): lifts the hand over the shoulder
QVR_TUNABLE(vr_flat_arm_out_down, "3") // a look straight down carries the hand this far out at its own side, past the chest (-10..10 units)
QVR_TUNABLE(vr_flat_arm_out_up, "2.5") // and a look straight up, this far (-10..10 units)
QVR_TUNABLE(vr_flat_stance_fade, "0.9") // how much of the stance's pull towards the shoulder a look up or down takes off (0..1)
QVR_TUNABLE(vr_flat_stance_fade_crouch, "0.6") // and how much a full crouch takes off (0..1)
QVR_TUNABLE(vr_flat_crouch_shoulder_down, "3") // the crouch: his shoulders this much further under the eye than a standing body's (-10..10 units)
QVR_TUNABLE(vr_flat_crouch_gun_out, "2") // the crouch: a held weapon's hand this much further out at its side, the stock off the chest the crouch leans forward (-10..10 units)
QVR_TUNABLE(vr_flat_crouch_gun_fwd, "-2") // the crouch: a held weapon this much further forward, as deep as the crouch (-10..10 units; 0 = as before)
QVR_TUNABLE(vr_flat_crouch_gun_up, "-6") // the crouch: a held weapon this much higher, as deep as the crouch (-10..10 units; 0 = as before)
QVR_TUNABLE(vr_flat_crouch_shoulder_fwd, "2") // the crouch: his shoulders this much further forward under the eye (-10..10 units)
QVR_TUNABLE(vr_flat_clear_chest, "4") // a hand keeps this far ahead of its shoulder when it is below the shoulder: clear of the chest (0..15 units, eased in over the next 3)
QVR_TUNABLE(vr_flat_clear_eye, "3.5") // a hand keeps this far from the eye (0..15 units, eased in over the next 2)
QVR_TUNABLE(vr_flat_clear_stock, "1") // the held weapon's rear (its stock) keeps this far out of the torso, the gun pushed forward along the view (0..6 units, eased in over the next 1.5)
QVR_TUNABLE(vr_flat_keep_arm, "0.92") // a hand keeps within this share of what its arm reaches, eased in over the last 0.1 (0.3..1)
QVR_TUNABLE(vr_flat_keep_grip, "0.87") // a long gun's hand keeps its hotspot within this share of the free arm's reach, eased in over the last 0.1 (0.3..1.5)
QVR_TUNABLE(vr_flat_screen_angle, "55") // a hand keeps within this angle off the middle of the view (20..85 degrees): on the screen
QVR_TUNABLE(vr_flat_screen_angle_stance, "75") // the same, for a long gun's hand in the stance: by his cheek, the gun comes up out of the corner
QVR_TUNABLE(vr_flat_gun_view_fwd, "0") // on top of all that, a held weapon's hand moved along the view (-10..10 units): fixed to the view at any look
QVR_TUNABLE(vr_flat_gun_view_right, "0") // the same, to the view's right
QVR_TUNABLE(vr_flat_gun_view_up, "0") // the same, the view's up

// Flatscreen > Crouch
QVR_TUNABLE(vr_flat_crouch_time, "0.25") // Left Ctrl / +flatcrouch: the seconds it takes to ease down to a full crouch, and back up (0.05..2)
QVR_TUNABLE(vr_flat_crouch_smooth, "1") // the crouch's ease: 1 starts and ends gently (smoothstep: the view, the body, the arms and the weapon all follow it), 0 at an even speed
QVR_TUNABLE(vr_flat_crouch_drop, "18") // Left Ctrl / +flatcrouch: how far the crouch puts his head and eyes down (0..40 units, about 0.65 m); the crouched boxes (vr_crouch_height, vr_crouch_step) and the body follow
QVR_TUNABLE(vr_flat_slide_min, "220") // the slide (vr_flat_slide): the least speed along the floor (units/s) a crouch starts a slide at; slower, it is a plain crouch (a walk is 200, a run 320)
QVR_TUNABLE(vr_flat_slide_boost, "80") // the slide: units/s added to his speed as it starts (never past vr_flat_slide_max)
QVR_TUNABLE(vr_flat_slide_friction, "180") // the slide: units/s it loses each second on flat ground (a run's 380 slides about a second, 190 units)
QVR_TUNABLE(vr_flat_slide_slope, "900") // the slide: units/s gained each second down a slope, times the slope's sine (a 20 degree slope: 308, more than the friction: faster); up a slope the same is lost
QVR_TUNABLE(vr_flat_slide_max, "560") // the slide: the most speed along the floor it reaches downhill (units/s)
QVR_TUNABLE(vr_flat_slide_end, "130") // the slide: under this speed (units/s) it ends in a crouch
QVR_TUNABLE(vr_flat_slide_cooldown, "0.5") // the slide: seconds after one ends before a crouch starts the next
QVR_TUNABLE(vr_flat_slide_steer, "45") // the slide: degrees a second the move keys turn it (0: straight on)
QVR_TUNABLE(vr_flat_slide_drop, "6") // the slide: how much further than the crouch his eyes go down (units, 0..14)
QVR_TUNABLE(vr_flat_slide_body_angle, "80") // the slide: the trunk leant back at most this many degrees from upright (vr_avatar_pitch.cpp): it leans back until the hips sit vr_flat_slide_hip_floor over the floor, the legs out in front along it (45 until his 80, 2026-11-08: then the lean itself, which floated the body)
QVR_TUNABLE(vr_flat_slide_hip_floor, "4.5") // the slide: units the hips (the pelvis joint) sit over the floor, the buttocks on it: the trunk leans back about the neck until they are there (0..12)
QVR_TUNABLE(vr_flat_slide_turn_smooth, "0.15") // the slide: seconds the hips and legs take to follow a change of the slide's way or of the view (95%; 0: at once, the old steps)
QVR_TUNABLE(vr_flat_gun_ahead_slide, "0") // the held weapon in a slide: moved this far forward of its pose (units, -30..30), by the slide's share; vr_flat_gun_down_slide, vr_flat_gun_out_slide the same down and out
QVR_TUNABLE(vr_flat_gun_down_slide, "0") // the held weapon in a slide: moved this far down (units, -30..30; positive is lower)
QVR_TUNABLE(vr_flat_gun_out_slide, "0") // the held weapon in a slide: moved this far out at the holding hand's side (units, -30..30)
QVR_TUNABLE(vr_flat_slide_gun_roll, "0") // the held weapon in a slide: rolled this far about its bore, its top out to its hand's side (degrees, -45..45), by the slide's share; its shots stay on the crosshair
QVR_TUNABLE(vr_flat_slide_arms_turn, "1") // the slide: the arms and guns tilted with the shoulders of the leant-back trunk (sideways, with the view off the slide's way), this share of it (0..1; 0: as crouched)
QVR_TUNABLE(vr_flat_slide_arms_lean, "0.1") // the slide: ... and this share of the chest's lean back (0..1; more: the guns rise to the face)
QVR_TUNABLE(vr_flat_slide_arms_move, "0.4") // the slide: ... and this share of the shoulders' own move, from the crouched body's place to the leant-back one's (0..1)
QVR_TUNABLE(vr_flat_slide_one_up, "0") // the slide, without a weapon in each hand: a hand at most this far above its place in a slide straight ahead, in the view (units, 0..10)
QVR_TUNABLE(vr_flat_slide_one_down, "0") // ... and below it
QVR_TUNABLE(vr_flat_slide_one_in, "0.5") // ... and nearer the view's middle
QVR_TUNABLE(vr_flat_slide_one_out, "0.5") // ... and further out to its hand's side
QVR_TUNABLE(vr_flat_slide_one_near, "0") // ... and nearer the eye
QVR_TUNABLE(vr_flat_slide_two_up, "3.25") // the slide, a weapon in each hand: the higher one at most this far above its place in a slide straight ahead, in the view; both move down together (units, 0..20)
QVR_TUNABLE(vr_flat_slide_two_in, "1") // ... nearer the view's middle; both move to its side
QVR_TUNABLE(vr_flat_slide_two_near, "0.5") // ... and nearer the eye; both move ahead
QVR_TUNABLE(vr_flat_slide_gun_tilt, "0.5") // the slide: the held weapon rolled about its bore by this share of the shoulders' tilt (0..1); its shots stay on the crosshair
QVR_TUNABLE(vr_flat_slide_neck_back, "7") // the slide: how far behind the eye the leant-back trunk hangs from (units, 0..20): the chest under the view, the legs in front seen past it
QVR_TUNABLE(vr_flat_slide_body_time, "0.2") // the slide: seconds the body and the view take into the slide pose and out of it
QVR_TUNABLE(vr_flat_slide_leg_reach, "0.993") // the slide: the legs out in front reach this share of their length from hip to foot, the foot on the floor (0.85..1; 1: dead straight, less bends the knees up)
QVR_TUNABLE(vr_flat_slide_turn_time, "0.12") // the slide: seconds the two-handed stance's turn of the torso takes to go (and come back after): sliding, the trunk faces the view or the slide's way
QVR_TUNABLE(vr_flat_slide_legs, "1") // the slide: the hips and legs point the slide's way, the chest turned back to the view (at most vr_flat_slide_legs_twist); 0: the whole body faces the view
QVR_TUNABLE(vr_flat_slide_legs_twist, "70") // the slide: the most degrees the hips and legs turn off the view to the slide's way (0..90)
QVR_TUNABLE(vr_flat_slide_back_start, "90") // the slide: its way this many degrees off the view or more, the legs start coming back to the view (0..180)
QVR_TUNABLE(vr_flat_slide_back_full, "120") // the slide: its way this many degrees off the view or more (back, diagonally back), the legs stay out in front of the view (vr_flat_slide_back_start..180)
QVR_TUNABLE(vr_flat_slide_bob, "0") // the slide: this share of the walk's bob stays (the view's, the hands', the body's; 0..1); 0: none, the feet stay on the floor
QVR_TUNABLE(vr_flat_slide_sound, "0.6") // the slide: the scrape's volume (0..1): a scuff as it starts, a scrape that follows the speed and fades as it slows; 0 silent
QVR_TUNABLE(vr_flat_slide_stamina, "15") // the slide: stamina it costs (0..100; the parry stamina's pool, the visor's STAM), in vr_flat_slide_stamina_parts parts; with less than one part left a crouch at speed is no slide; 0 free
QVR_TUNABLE(vr_flat_slide_stamina_parts, "3") // the slide: its stamina is taken in this many equal parts (1..6), the first as it starts, the rest vr_flat_slide_stamina_step s apart; a part not yet due when it ends isn't charged
QVR_TUNABLE(vr_flat_slide_stamina_step, "0.2") // the slide: seconds between its stamina's parts (0..1; 0: all as it starts)
QVR_TUNABLE(vr_flat_slide_charge, "1") // the slide: sliding into a monster at vr_flat_slide_charge_speed or faster knocks it as a shoulder charge does (QC VR_KdTrig_SlideCharge: the Shoulder Charges' knock by weight and their chance); 0 off
QVR_TUNABLE(vr_flat_slide_charge_speed, "250") // the slide's charge: the least speed (units/s) it knocks a monster at (100..600); the knock grows with the speed over it
QVR_TUNABLE(vr_flat_slide_charge_stamina, "0") // the slide's charge: stamina one that connects costs on top of the slide's (0..100; the shoulder charge's own is vr_kdtrig_tackle_stamina)
QVR_TUNABLE(vr_flat_slide_prop_push, "1") // the slide: a prop slid into is pushed on at this share of the slide's speed (0..2), shared by his weight and its own (vr_box3d_player_mass); 0: the walk's shove
QVR_TUNABLE(vr_flat_slide_prop_side, "20") // the slide: degrees off the slide's way a prop slid into goes, to the side it is off his line (0..60)
QVR_TUNABLE(vr_flat_slide_foot_roll, "20") // the slide's pose: degrees both feet roll to the right about the slide's way (-60..60; negative: to the left)
QVR_TUNABLE(vr_flat_slide_knee_bend, "0.25") // the slide's pose: one leg's foot drawn in this share of the leg's length, its knee bent up (0..0.6; 0: both legs out alike)
QVR_TUNABLE(vr_flat_slide_knee_leg, "0") // the slide's pose: which leg's knee is bent up (0 the left, 1 the right)
QVR_TUNABLE(vr_flat_lean_angle, "20") // the lean (Q / E, vr_flat_lean): degrees the view and the held weapon roll at a full lean (0..35)
QVR_TUNABLE(vr_flat_lean_dist, "20") // the lean: how far the eye moves sideways at a full lean (units, 0..30); the body tilts from the hips to follow it
QVR_TUNABLE(vr_flat_lean_pivot, "30") // the lean: the eye's distance from the point it swings round (units): it goes down as it goes out, sqrt(pivot^2 - dist^2) short of the pivot
QVR_TUNABLE(vr_flat_lean_arms, "1") // the lean: how much of the upper body's turn the arms and guns take (0..1): 1 the eye, the arms and the guns move as one rigid body; 0 the arms only move with the eye, unturned
QVR_TUNABLE(vr_flat_lean_arms_pivot, "0") // the lean: how far under the eye the upper body turns from (units, 0..120): its turn is the eye's sideways move's angle there, asin(move / pivot); 0 the view's lean roll (vr_flat_lean_angle), so the guns keep their place on the screen; vr_flat_lean_pivot's 30 turns them with the eye's own arc (32 degrees at a full lean)
QVR_TUNABLE(vr_flat_lean_gun_roll, "1") // the lean: the held guns' roll, a share of the view's lean roll (vr_flat_lean_angle; 0..1): 1 they tilt with the screen, 0 they stay level in the world
QVR_TUNABLE(vr_flat_lean_time, "0.18") // the lean: seconds into a full lean and back
QVR_TUNABLE(vr_flat_lean_speed, "0.6") // the lean: his move keys' speed at a full lean, a share of their own (0.2..1)
QVR_TUNABLE(vr_flat_lean_margin, "6") // the lean: units the eye and the weapon keep off a wall at its side (the lean stops shorter)
QVR_TUNABLE(vr_flat_lean_prone_angle, "8") // the lean lying down: degrees the view and the held weapon roll at a full lean, the lying body rolling with them in place (0..35)
QVR_TUNABLE(vr_flat_lean_prone_dist, "3") // the lean lying down: how far the eye moves sideways at a full lean (units, 0..30)
QVR_TUNABLE(vr_flat_lean_crouch_angle, "14") // the lean crouched: degrees the view and the held weapon roll at a full lean in a full crouch (0..35; upright keeps vr_flat_lean_angle)
QVR_TUNABLE(vr_flat_lean_crouch_dist, "12") // the lean crouched (crouchlean, his note 2026-11-30: the crouched lean far too extreme): how far the eye moves sideways at a full lean in a full crouch (units, 0..30; blended in by how far down the crouch is: upright keeps vr_flat_lean_dist)
QVR_TUNABLE(vr_body_crouch_lean_most, "30") // the drawn body crouched (every body: flat, headset, another player's): the most the trunk tilts sideways into a lean in a full crouch (degrees, 5..90; less crouched, more, upright no limit: the short crouched trunk turned all of a lean's reach and lay flat; the hips take the rest)
QVR_TUNABLE(vr_flat_lean_hit, "1") // the lean: shots and missiles hit the leant upper body (two boxes from the hips to the head), out of his box; his box against the world stays as it was. 0: his box only

// Flatscreen > Looks
QVR_TUNABLE(vr_flat_sway, "1") // the drawn hands' sway as he starts, stops, jumps and lands (0..3): a lag that settles; 0 none
QVR_TUNABLE(vr_flat_bob, "1") // the drawn hands' bob on a walk, with his speed, and the breathing at rest (0..3); 0 none
QVR_TUNABLE(vr_flat_body_bob, "1") // the drawn body and hands ride this share of the view's own move (the walk's bob, a step's easing) together (0..1; 1: all, locked to the view; less: they move on the screen as one); sighted, all
QVR_TUNABLE(vr_flat_ads_sway, "0.15") // the ironsight keeps this share of the hands' sway (0..1; 0: none, the sights exact while moving)
QVR_TUNABLE(vr_flat_ads_sway_side, "0.3") // aiming (ironsight or a zoom gun alike, eased with the aim's travel), the hands' sideways and fore-aft sway and the turn lag's yaw keep this share (0..1; 1: as hipfire); on an ironsight on top of vr_flat_ads_sway
QVR_TUNABLE(vr_flat_ads_sway_up, "0.3") // and their up and down sway and the turn lag's pitch (0..1)
QVR_TUNABLE(vr_flat_ads_bob, "0.05") // and this share of the walk's bob (0..1); no breathing sighted, so at rest the sights stay exact
QVR_TUNABLE(vr_flat_bob_fwd, "1") // the drawn body, arms and gun bob forward and back on a walk, in step with it, along the view's forward, pitch included (0..3; 1: 0.6 units each way at a run); 0 none. Separate from vr_flat_bob
QVR_TUNABLE(vr_flat_ads_bob_fwd, "0.15") // sighted, this share of it (0..1)
QVR_TUNABLE(vr_flat_bob_look_down, "0.25") // flatfeel: looking straight down, this share of Quake's view bob (cl_bob) stays, less of it the further down (sin^2 of the pitch: the share that moves the eye towards the feet); level unchanged (0..1; 1: as Quake)
QVR_TUNABLE(vr_flat_holster_bob_h, "0.75") // the hip holsters and the ammo pouch keep this share of the legs' move across (walking: their sway with the thighs, vr_holster_leg_follow / vr_ammo_pouch_leg_follow) and of their stillness in the world as the view bobs (0: they ride the drawn body on the bob, body::drawnGearRide) (0..1; 1: all, as before; 0: none, still on the screen)
QVR_TUNABLE(vr_flat_holster_bob_v, "0.15") // and this share of it up and down (0..1)
QVR_TUNABLE(vr_flat_holster_on_thigh, "1") // flatholsterleg: the hip holsters and their guns fixed on the thighs as posed (crouching, crouch walking, running: they turn with them; the hips' crouched shift/turn and bob sliders give way): 1 on them, 0 as with a headset (body::flatHolsterOnThigh)
QVR_TUNABLE(vr_flat_chest_bob_h, "0.75") // the chest holsters keep this share of their stillness in the world across as the view bobs (0: they ride the drawn body on the bob, body::drawnGearRide, still on the screen) (0..1; 1: all, as before)
QVR_TUNABLE(vr_flat_chest_bob_v, "0.15") // and this share of it up and down (0..1)
QVR_TUNABLE(vr_flat_ads_recoil, "0.1") // aiming down the sights, a shot's drawn recoil (back, rise, turn) is kept at this share (0..1; 1: as hipfire)
QVR_TUNABLE(vr_flat_turnlag, "2") // the drawn hands trail a turn and catch up (-10..10, at most vr_flat_turnlag_cap degrees each): "weapon inertia"; 0 the hands locked to the view; negative they lead the turn instead (GoldenEye's "turn with the camera")
QVR_TUNABLE(vr_flat_turnlag_speed, "1") // how fast they catch up (0.1..5, times a critically damped spring's 18/s)
QVR_TUNABLE(vr_flat_turnlag_cap, "10") // the most the turn's lag shows, times |vr_flat_turnlag| (0..30 degrees, softly)

// Flatscreen > Hit Feedback (vr_flathit.cpp; FLATPLAY.md, "Hit feedback")
QVR_TUNABLE(vr_flat_ads_hitreact, "0.2") // aiming down the sights, a hit's knock of the drawn arms and weapon (vr_painknock.cpp) is kept at this share (0..1; 1: as hipfire)
QVR_TUNABLE(vr_flat_hitpunch, "2") // a hit's punch of the view and the aim, degrees for a 20-point hit (more or less with the damage, 0.25x..2x; 0..20; 0 none)
QVR_TUNABLE(vr_flat_hitpunch_max, "6") // the most the punches add up to (0..45 degrees)
QVR_TUNABLE(vr_flat_hitpunch_pitch, "1") // its tip of the view along the blow: up from ahead, down from behind or above (-3..3; negative the other way)
QVR_TUNABLE(vr_flat_hitpunch_yaw, "1") // its turn along the blow: a hit from the right turns him left (-3..3; negative: toward the attacker)
QVR_TUNABLE(vr_flat_hitpunch_attack, "0.05") // seconds the punch takes to arrive (0..0.5)
QVR_TUNABLE(vr_flat_hitpunch_time, "0.3") // seconds it takes to ease back, the aim back where it was (0.01..3)
QVR_TUNABLE(vr_flat_hitpunch_ads, "0.5") // aiming down the sights, the punch is kept at this share (0..1)
QVR_TUNABLE(vr_flat_hitdir, "0.8") // the marks round the crosshair toward where a hit came from: their opacity (0..1; 0 none)
QVR_TUNABLE(vr_flat_hitdir_time, "1.5") // seconds a mark takes to fade out (0.05..5)
QVR_TUNABLE(vr_flat_hitdir_radius, "0.15") // how far from the crosshair a mark stands, a share of the screen's height (0.02..0.5)
QVR_TUNABLE(vr_flat_hitdir_width, "0.012") // a mark's thickness, a share of the screen's height (0.002..0.1)
QVR_TUNABLE(vr_flat_hitdir_arc, "40") // a mark's length round the crosshair (5..180 degrees)
QVR_TUNABLE(vr_flat_blood_health_size, "0.5") // low on health, how far in the screen's blood reaches (0..1; vr_blood_health_size in a headset)
QVR_TUNABLE(vr_flat_blood_health_opacity, "0.35") // and its strongest opacity at a beat (0..0.8; vr_blood_health_intensity in a headset)
QVR_TUNABLE(vr_flat_cutoff_fling_mult, "1.25") // flat screen: a cut-off head's or limb's fling (vr_decap_head_speed's share of the blade, vr_decap_head_lift) times this (his note 2026-11-10)

// Flatscreen > Swimming (vr_flatswim.cpp; FLATPLAY.md, "Swimming"; his words 2026-11-23)
QVR_TUNABLE(vr_flat_swim, "1") // flat-screen play under water: the hands swim, their strokes by the way he moves (0: the hands as on land)
QVR_TUNABLE(vr_flat_swim_one_hand, "1") // swimming, a two-handed grip or stance lets go so the free hand can swim; it comes back on leaving the water
QVR_TUNABLE(vr_flat_swim_rate, "0.9") // strokes a second at vr_flat_swim_full_speed (0..4; slower moves slower, down to the treading's)
QVR_TUNABLE(vr_flat_swim_tread_rate, "0.5") // treading water still, its sweeps a second (0..4)
QVR_TUNABLE(vr_flat_swim_size, "1") // the strokes' size, times their own (0..2; slower moves a little smaller)
QVR_TUNABLE(vr_flat_swim_tread_size, "0.6") // treading water's sweeps' size (0..2)
QVR_TUNABLE(vr_flat_swim_fwd, "0.2") // the strokes moved ahead as a whole, a share of the arm's reach (-0.5..0.5: into sight)
QVR_TUNABLE(vr_flat_swim_up, "0.18") // and up (-0.5..0.5)
QVR_TUNABLE(vr_flat_swim_full_speed, "200") // units a second at which the strokes are at their full rate and size (Quake swims at 224)
QVR_TUNABLE(vr_flat_swim_pitch, "0.5") // the strokes' frame tips with this share of the look's pitch, at most 45 degrees (0..1: looking down they stay in sight)
QVR_TUNABLE(vr_flat_swim_gun_share, "0.3") // a hand holding a weapon or a prop moves with this share of the stroke's motion, its aim kept (0..1)
QVR_TUNABLE(vr_flat_swim_enter_time, "0.4") // seconds the hands take into the strokes in the water, and back out of them leaving it
QVR_TUNABLE(vr_flat_swim_takeover_time, "0.12") // seconds a hand's stroke takes to give way to a shot, a punch, a swing, a reload, a grab, the sight
QVR_TUNABLE(vr_flat_swim_return_time, "0.4") // seconds it takes to come back after
QVR_TUNABLE(vr_flat_swim_fire_hold, "0.5") // seconds after the trigger is let go before the hand's stroke comes back
QVR_TUNABLE(vr_flat_swim_turn_time, "0.35") // seconds the stroke takes to change with the way he moves and his speed
QVR_TUNABLE(vr_flat_swim_cup, "0.15") // a swimming free hand's fingers' curl: open, together, the palm cupped (0 flat open .. 1 a fist)
QVR_TUNABLE(vr_flat_swim_sound, "0.5") // each stroke's water sound at its power's start (a whoosh under water, a stroke at the surface): its volume (0: none)
QVR_TUNABLE(vr_flat_swim_bubbles, "1") // the bubbles off the hands through each stroke's power under water: how many (1 as made, 0: none)

// Combat > Embedded Blades: held stabs and swung axes (Quake/game/vr_embedhold.cpp; archive/ROUND23.md, "Embedded blades, stage 2")
// Embedded Blades: Thrown
QVR_TUNABLE(vr_embed_sword_speed, "2.5") // m/s a thrown sword's tip must go at into what it meets
QVR_TUNABLE(vr_embed_sword_tip, "12") // % of the way from the hand to the tip that counts as its point when it goes in first
QVR_TUNABLE(vr_embed_sword_angle, "35") // degrees at most between the way the tip goes and the blade's line (more: side on, it bounces)
QVR_TUNABLE(vr_embed_sword_incidence, "65") // degrees at most between the way the tip goes and straight into the surface
QVR_TUNABLE(vr_embed_pole_incidence, "70") // a thrown pole weapon (the spear) in a body: degrees at most off straight in (the lesser of the surface's and the body's middle's)
QVR_TUNABLE(vr_embed_sword_wall, "0.4") // times that depth in walls, doors and props
QVR_TUNABLE(vr_embed_sag_stiffness, "170") // 1/s^2: how hard a wall holds a stuck sword's blade up (its gravity's pull 1.5 g / length: less, it sags further)
QVR_TUNABLE(vr_embed_sag_damping, "5") // 1/s: how fast its swing dies
QVR_TUNABLE(vr_embed_sag_most, "18") // degrees at most it sags
// Embedded Blades: Stab
QVR_TUNABLE(vr_embed_stab_speed, "2.5") // m/s the hand must drive a held sword or pointed blade at (a stab's own need is 2.4)
QVR_TUNABLE(vr_embed_stab_angle, "90") // degrees at most between the way its tip goes and the blade's line
QVR_TUNABLE(vr_embed_stab_tip, "100") // % of the blade from its tip that may be what strikes first
QVR_TUNABLE(vr_embed_stab_along, "0.7") // meleedisarm (vr_embed_keepblade 1): least share of the tip's speed along the blade for a tip blow to be a stab (VR_MELEE_STAB_ALONG's 0.4 when off)
QVR_TUNABLE(vr_embed_stab_thrust, "0.6") // meleedisarm: least share of the tip's speed that the hand (the grip) drives along the blade for a stab: a thrust drives both, a slash swings the tip round the hand; 0 no check
QVR_TUNABLE(vr_embed_sword_depth_min, "30") // % of the blade in at the least speed
QVR_TUNABLE(vr_embed_sword_depth_max, "80") // % of the blade in at vr_embed_sword_depth_speed
QVR_TUNABLE(vr_embed_sword_depth_speed, "7") // m/s
QVR_TUNABLE(vr_embed_bayonet_depth, "1.25") // a gun's bayonet: times its blade the depth shares above take (bayonet2: 1.25, 37-100% of it by speed; 1: as a sword's, the old depth)
QVR_TUNABLE(vr_embed_attdagger_depth, "1") // a dagger put on a gun as its bayonet (daggerattach): the same (its blade ~7 units to the bayonet's ~5: 1 goes about as deep)
QVR_TUNABLE(vr_embed_fire_push, "0.1") // a gun stuck in a body and fired into it: times the shove and kill throw (vr_hit_push, vr_kill_push) its shot gives that body (bayonet2: the shove took it off the hand)
QVR_TUNABLE(vr_embed_fire_letgo, "8") // cm more a hand on a stuck weapon that just fired where it is may be off it before it lets go (the arm's reach and the hand's: the shot's flinch carries the wound; bayonet2)
QVR_TUNABLE(vr_embed_fire_hold_time, "1") // s after such a shot that margin lasts
QVR_TUNABLE(vr_embed_throw_kill_depth, "80") // % of a thrown point's blade in when its throw kills (never less than it went in; QC vr_axestick.qc VR_AxeStick_Stuck)
QVR_TUNABLE(vr_embed_enter_time, "0.12") // s a stab takes to go on to its depth (by its speed) once it has struck
QVR_TUNABLE(vr_embed_skewer_most, "3") // gibs a stab may skewer on a blade at once (0: none, a stab bursts them as any blow; Quake/game/vr_skewer.cpp)
QVR_TUNABLE(vr_embed_skewer_depth, "8") // units from the tip to the middle of the first gib on it
QVR_TUNABLE(vr_embed_skewer_gap, "7") // units along the blade between gibs on it
QVR_TUNABLE(vr_embed_skewer_throw_burst, "7") // m/s a thrown blade's gib must be going at to burst on what it meets itself (its fall not counted)
QVR_TUNABLE(vr_embed_skewer_swing_burst, "3") // m/s a swing must be going at to burst the gib where it hits something
QVR_TUNABLE(vr_embed_skewer_swing_reach, "6") // units past a gib's own width along the blade a swing's contact still bursts it
QVR_TUNABLE(vr_embed_skewer_thick, "1.5") // units: how thick the blade's line is for what a stab skewers (only what it truly goes through)
QVR_TUNABLE(vr_embed_skewer_tug_speed, "4") // m/s the other hand must yank a gib off the blade's line to tear it off (0: never)
QVR_TUNABLE(vr_embed_skewer_tug_stretch, "30") // cm the other hand must pull away from the blade's line to tear it off (0: never)
QVR_TUNABLE(vr_embed_skewer_mass_gib, "1.2") // kg a gib of a middling size weighs on a blade (a torso's piece)
QVR_TUNABLE(vr_embed_skewer_mass_limb, "0.6") // kg a limb of a middling size does (by size, not its share of the body: a soldier's leg was 12 kg)
QVR_TUNABLE(vr_embed_skewer_mass_head, "1.5") // kg a head does
QVR_TUNABLE(vr_embed_cuton, "1") // a head or limb a held blade's swing cuts off stays on it at the cut (QC VR_Skewer_CutOn): 0 never, 1 an edge's (the axes), 2 a point's too (the swords)
QVR_TUNABLE(vr_embed_cuton_fling, "6") // m/s: a part on the edge flies off at a sharp stop (to half within 0.25 s) from at least this fast: a hard swing, a hard shake (0: never; was 2.5, too easy: his note 2026-11-08)
QVR_TUNABLE(vr_embed_cuton_depth, "0.6") // share of a cut-off part's radius the edge sits in it, its middle ahead of the edge the way the swing went (0: its cut end on the edge, beside the blade; his note 2026-11-08)
// Embedded Blades: Axe
QVR_TUNABLE(vr_embed_swing_speed, "1") // m/s the hand must drive a swung axe at
QVR_TUNABLE(vr_embed_swing_angle, "90") // degrees at most the blow goes off the blade's plane
QVR_TUNABLE(vr_embed_axe_depth, "12") // cm an axe's edge goes in at twice its least speed, vr_embed on (half at it; at most 60% of the blade)
QVR_TUNABLE(vr_embed_hold_axe_stick, "2") // cm before an axe moves
QVR_TUNABLE(vr_embed_hold_axe_rate, "70") // cm/s an axe slides at most
QVR_TUNABLE(vr_embed_stagger_axe_speed, "9") // m/s a swung axe does
QVR_TUNABLE(vr_embed_stagger_axe, "0.75") // s an axe's does (times the body's Skewer, by how deep)
QVR_TUNABLE(vr_embed_hold_axe_tug, "20") // cm the hand pulls on past its depth to tug an axe out of the wound (his 2026-11-05: "I like that I have to pull out that much")
QVR_TUNABLE(vr_embed_hold_axe_tug_speed, "0.8") // m/s the hand's pull out must average over vr_embed_hold_axe_tug_time as it gets there: slower, the hand comes off and the axe stays (0: any)
QVR_TUNABLE(vr_embed_hold_axe_tug_time, "0.15") // s that average is over (not the last frame alone)
QVR_TUNABLE(vr_embed_tug_shake, "2.5") // degrees the axe (and the hand on it) shakes at most as the tug nears its distance (0: none)
QVR_TUNABLE(vr_embed_tug_shake_from, "0.4") // share of the tug distance from which it starts to shake
QVR_TUNABLE(vr_embed_lean_axe, "6") // degrees an axe held in a body turns with the hand on its handle, any way (0: rigid)
QVR_TUNABLE(vr_embed_move_axe_lift, "1.5") // times the body's weight an axe in it lifts at least (Skewer 1)
QVR_TUNABLE(vr_embed_move_axe_force, "600") // N an axe does
// Embedded Blades: Hold
QVR_TUNABLE(vr_embed_hold_follow, "15") // 1/s: how fast the blade follows the hand past the stick
QVR_TUNABLE(vr_embed_hold_sword_stick, "2") // cm the hand moves along the axis before a sword moves, barely in
QVR_TUNABLE(vr_embed_hold_sword_stick_deep, "8") // ... in as far as it goes
QVR_TUNABLE(vr_embed_hold_sword_rate, "100") // cm/s a sword slides at most, barely in
QVR_TUNABLE(vr_embed_hold_sword_rate_deep, "35") // ... in as far as it goes
QVR_TUNABLE(vr_embed_hold_sword_most, "100") // % of the blade it goes in at most
QVR_TUNABLE(vr_embed_hold_corpse, "0.5") // times the stick in a dead body (the rate divided by it)
QVR_TUNABLE(vr_embed_hold_corpse_tug_sword, "0.8") // m/s a pull out of a dead body must average (over vr_embed_hold_axe_tug_time) for a sword to come out 1:1 with the arm; slower, the body comes along (his 2026-11-05, "like the axe"; 0: always 1:1)
QVR_TUNABLE(vr_embed_hold_corpse_tug_axe, "0.8") // ... an axe (its tug distance still to go)
QVR_TUNABLE(vr_embed_hold_corpse_slip, "20") // cm past the stick a slower pull's hand may get ahead of a dead body that won't come along before it slips off (the blade stays in)
QVR_TUNABLE(vr_embed_slide_sound_cm, "3") // cm a blade slides, in or out, between two flesh sounds (0: none)
QVR_TUNABLE(vr_embed_slide_sound_vol, "0.35") // their volume
QVR_TUNABLE(vr_embed_slide_blood, "10") // how much blood spurts out of the wound at each of those steps, going in or out (0: none)
QVR_TUNABLE(vr_embed_wound_stream, "1") // how hard the blood stream (vr_bloodstream.cpp) of a wound with a blade in a living body pours, unending until the blade is out (0: none)
QVR_TUNABLE(vr_embed_hold_break, "45") // cm the hand may go off the axis before the blade comes free
QVR_TUNABLE(vr_embed_hold_yank, "6") // m/s across the axis it must also go at in a ragdoll: else it moves the body
QVR_TUNABLE(vr_embed_touch, "1.8") // cm the blade as drawn may be off the drawn model and still go in (vr_model_collide holds it 1 off; held stabs measured 0.7-1.5: 1.2 failed some 1 in 12)
QVR_TUNABLE(vr_embed_touch_wait, "0.12") // s after a blow that landed short the blade may still come to touch and stay in
QVR_TUNABLE(vr_embed_hold_reach, "90.5") // cm the hand may have gone further from where the blade went in before it comes free (a limb moved away)
QVR_TUNABLE(vr_embed_hold_reach_corpse, "4") // times that in a dead body (it falls away from the hand, the hold goes on)
QVR_TUNABLE(vr_embed_hold_reach_down, "1.5") // times the hold's reach for a body knocked down (it falls away from the hand)
QVR_TUNABLE(vr_embed_hold_slide_damage, "0") // damage per 10 cm slid deeper
QVR_TUNABLE(vr_embed_limb_follow, "6") // 1/s: how fast a blade in an arm or a leg takes the limb's turn (0: rigid)
QVR_TUNABLE(vr_embed_torso_follow, "25") // 1/s: how fast a blade in the torso, the pelvis or the head takes its turn (0: rigid)
// Embedded Blades: Moving the Body
QVR_TUNABLE(vr_embed_stagger_sword_speed, "5") // m/s a held stab goes at to stagger the body
QVR_TUNABLE(vr_embed_stagger_sword, "2.5") // s a sword's stagger lasts, in as deep as a stab goes, on a body of Skewer 1
QVR_TUNABLE(vr_embed_stagger_amount, "1") // how far a stab throws a body off balance, times its Skewer, by how deep
QVR_TUNABLE(vr_embed_stagger_twohand, "1.5") // times its time and its amount with both hands on the blade
QVR_TUNABLE(vr_embed_stagger_topple, "0.55") // the amount from which it may fall (under it, it stands on sure footed)
QVR_TUNABLE(vr_embed_stagger_shallow, "0.5") // times that barely in
QVR_TUNABLE(vr_embed_stagger_push, "0.3") // the stagger's push along the blow (a shove of two hands: 1)
QVR_TUNABLE(vr_embed_fall_collapse, "1") // fallstick (4): a fall's stab (by momentum) that sticks without killing knocks him straight down under your weight, falling away from the hilt (0: he staggers as from a hand stab)
QVR_TUNABLE(vr_embed_fall_collapse_speed, "8") // m/s of the blow's momentum from which it does
QVR_TUNABLE(vr_embed_fall_collapse_push, "0.6") // the fall's push at that speed (a shove of two hands: 1); more with the momentum, at most twice
QVR_TUNABLE(vr_embed_fall_collapse_away, "1") // 1: he falls away from the hilt (it stays above him); 0: along the blow
QVR_TUNABLE(vr_embed_fall_collapse_time, "1.5") // s he goes down for, a hand's hold on the blade putting no force on him (his fall is the push's)
QVR_TUNABLE(vr_embed_blade_collide, "2") // a blade stuck in a ragdoll meets the level with the part it is in (the body lies on it, never pushes it through the floor): 2 only while he goes down under a fall's stab (vr_embed_fall_collapse_time), 1 always (any knocked-down or dead body), 0 never
QVR_TUNABLE(vr_embed_light_hold, "0.5") // the least Skewer (groups.txt) of a standing body for walking away to drag it
QVR_TUNABLE(vr_embed_move_twohand, "2.5") // times that force with both hands on the blade
QVR_TUNABLE(vr_melee_body_speed, "1") // of your body's speed towards what you hit, how much a melee blow's or a punch's speed gets for hitting and sticking
QVR_TUNABLE(vr_melee_body_damage, "0.25") // ... and for its damage
QVR_TUNABLE(vr_melee_body_min_part, "0.5") // a blade's blow that lands only for your body's speed counts on this outer share of the blade (0 any part)
QVR_TUNABLE(vr_melee_momentum_floor, "360") // u/s: a held blade carried at least this fast relative to what it meets (a rocket jump, a rope's swing, a fall, a leaping monster; a run is 320) strikes as a swing of that speed: whole damage, beheads and cuts limbs; slower, the body speed above only hits and sticks (0: never)
QVR_TUNABLE(vr_embed_move_sword_force, "400") // N a sword barely in moves a body with at most, one hand, Skewer 1
QVR_TUNABLE(vr_embed_move_sword_force_deep, "1500") // ... in as far as it goes
QVR_TUNABLE(vr_embed_move_give, "0.4") // 1/s: how readily a staggering body's stance gives way (its mass over this: N for each m/s it is moved at)
QVR_TUNABLE(vr_embed_move_hertz, "24") // Hz: the stiffness of the hand's spring on the body (a limb grab's 8)
QVR_TUNABLE(vr_embed_move_handle_hertz, "120") // Hz: held by the handle, how stiffly the handle keeps to the hand and the body to the hand's turn, before the hold's force (Blade Hold Strength's; its most torque: that force at the blade's length)
QVR_TUNABLE(vr_embed_move_match, "0.2") // s: a blade in a ragdoll held with the hand off its handle: how long the handle takes to come to the hand (0: at once)
QVR_TUNABLE(vr_embed_move_turn, "1") // share of the hand's turn since it took hold that the wound's place (from the hand) turns with: 1 the blade's whole length swings with the wrist, a body on it lifted overhead with the sword pointing up goes up with it; 0 as before 2026-11-10 (kept level: it stayed out in front)
QVR_TUNABLE(vr_embed_drag_slack, "4") // cm further from the wound than the hand held it before walking away drags a standing body
QVR_TUNABLE(vr_embed_tether_speed, "0.35") // times your walking speed while a blade ties you to a body
QVR_TUNABLE(vr_embed_brake, "25") // 1/s: running into a stab you hold, your speed along the blade into the body falls to Brake: Speed this fast (0: never; his note 2026-11-08)
QVR_TUNABLE(vr_embed_brake_speed, "0.5") // m/s along the blade into the body you keep at most while braked
QVR_TUNABLE(vr_embed_props, "1") // 1: held stabs and swings stay in wooden crates and barrels as in bodies (his notes 2026-11-08; QC vr_embedhold.qc VR_Embed_PropHost)
QVR_TUNABLE(vr_embed_prop_force, "700") // N a blade held in a crate or barrel pulls it with at most along the floor, one hand (Moving: Two Hands with both; Blade Hold Strength): a small crate (40 kg) weighs some 830 N
QVR_TUNABLE(vr_embed_prop_lift, "0.5") // times its weight that pull lifts at most, one hand (two: Moving: Two Hands' times): dragged and tipped, not hoisted on one blade
QVR_TUNABLE(vr_embed_prop_stick, "2") // times how hard a blade in a crate slides, of in a body (and its slide's speed over it)
QVR_TUNABLE(vr_embed_move_sword_lift, "1") // times the body's weight a sword barely in lifts (Skewer 1; Moving: Sword's Force on top of it)
QVR_TUNABLE(vr_embed_move_sword_lift_deep, "2.5") // ... in as far as it goes: a grunt held up over your head
QVR_TUNABLE(vr_embed_lean_sword, "3") // degrees a sword held in a body turns with the hand on its handle, any way (0: rigid)
QVR_TUNABLE(vr_embed_free_ease, "0.25") // s the hand and the blade take from where it was in the body to the hand's own place once it comes out
QVR_TUNABLE(vr_embed_ragdoll_smooth_time, "0.04") // s: a held blade stuck in a body (a ragdoll's jitters most) drawn smoothed, its place and turn eased towards the body's this fast; the hands on it drawn on the smoothed blade (view::embedSmoothStep; 0: off)
QVR_TUNABLE(vr_embed_ragdoll_smooth_max_pos, "2") // cm the smoothed blade may lag its place in the body at most (vr_embed_ragdoll_smooth_time)
QVR_TUNABLE(vr_embed_ragdoll_smooth_max_deg, "6") // degrees the smoothed blade may lag its turn in the body at most (vr_embed_ragdoll_smooth_time)
QVR_TUNABLE(vr_embed_arm_stretch, "1.3") // how far the arm may stretch to a hand held on a blade in a body (vr_body_arm_stretch elsewhere; eased back)
QVR_TUNABLE(vr_embed_arm_stretch_ease, "0.2") // s it takes to come in and to go back to normal
QVR_TUNABLE(vr_embed_arm_letgo, "1") // cm past that stretch the drawn hand may be off its arm before the hand lets go of the blade
QVR_TUNABLE(vr_embed_followthrough_time, "1.25") // meleedisarm (vr_embed_keepblade 1): s after a blade sticks in which that let-go (the follow-through, the body staggering off) brings it out into the hand rather than leaving it in the body; 0 never
QVR_TUNABLE(vr_embed_handle_free, "1") // 1: a handle stuck in the body's model is turned out of it about the wound (checked 4 times a second), so a hand can take it
QVR_TUNABLE(vr_embed_tether_far, "10") // cm further from a dead body's wound than the hand held it, for that body to count: dragging it
QVR_TUNABLE(vr_drips_rate, "3") // water drops a second off a soaked thing out of its liquid (a monster's size; times the wetness on vr_drips_curve)
QVR_TUNABLE(vr_drips_curve, "2") // the rate's curve over the wetness (1 .. 0 as it dries in vr_wounds_wet_time): rate * wetness^this (1 linear; more: tapering off sooner)
QVR_TUNABLE(vr_drips_dry_motion, "1") // moving dries faster: times (1 + this * speed / 400 u/s, at most 1.5 more)
QVR_TUNABLE(vr_drips_size, "0.3") // a water drop's size (a particle's scale)
QVR_TUNABLE(vr_drips_color, "0.62 0.74 0.88") // a water drop's colour (lit as the place is, a little brighter)
QVR_TUNABLE(vr_drips_slime_color, "0.32 0.55 0.1") // a slime drop's
QVR_TUNABLE(vr_drips_alpha, "0.6") // a water or slime drop's opacity
QVR_TUNABLE(vr_drips_splash, "1") // 1: a water drop landing splashes a few tiny specks (no mark is left)
QVR_TUNABLE(vr_drips_volume, "0.3") // a water drop landing: its soft drip's volume (0 silent)
QVR_TUNABLE(vr_drips_sound_gap, "0.2") // real seconds at least between two water drips heard
QVR_TUNABLE(vr_drips_rain, "0.6") // how wet a light rain (rain 1) gets what it falls on (1: as a swim does; 0: not at all)
QVR_TUNABLE(vr_drips_rain_time, "8") // ... seconds until it is
QVR_TUNABLE(vr_drips_rain_dry, "8") // ... seconds to dry from there under a roof
QVR_TUNABLE(vr_gore_wash_rain, "4") // a light rain (rain 1) takes this many times as long as water (vr_gore_wash_time) to wash the blood off you and your gear; a thin rain longer, a downpour less
QVR_TUNABLE(vr_drips_max, "8") // drops a frame at most from everything wet and wounded (round robin: many wet monsters share)
QVR_TUNABLE(vr_drips_view, "0.4") // your own body, hands and weapons drip this share of the rate (none close under the eyes)
QVR_TUNABLE(vr_drips_fling, "1") // a wet weapon or hand swung fast throws drops off: how many (0 none)
QVR_TUNABLE(vr_drips_blood_rate, "3") // blood drops a second off a wounded living monster at its last breath (vr_gore_wound_drips; less the less hurt: vr_drips_blood_min)
QVR_TUNABLE(vr_drips_blood_min, "0.3") // ... a barely wounded one drips this share of that rate (the rest grows with the health it lost); it never stops while wounded
QVR_TUNABLE(vr_drips_blood_health, "1") // ... it drips while its health is under this share of its full health (1: any wound)
QVR_TUNABLE(vr_drips_blood_size, "1.25") // ... its drops' size, times the gore's drip's
QVR_TUNABLE(vr_drips_blood_ragdoll, "20") // ... seconds its corpse or ragdoll drips on after it dies (tapering; a hit on it starts again; 0 none)
QVR_TUNABLE(vr_drips_blood_hit, "1") // ... a hit adds this many times its damage / 20 for a couple of seconds
QVR_TUNABLE(vr_player_gore_stream_chance, "0.5") // your own gore (vr_player_gore_streams): the chance a shot, a nail or a blade on you opens a stream
QVR_TUNABLE(vr_player_gore_stream_time, "0.6") // ... how long it pours, times an enemy's (vr_gore_streams_time)
QVR_TUNABLE(vr_player_gore_stream_max, "3") // ... streams on you at once (the weakest makes way)
QVR_TUNABLE(vr_player_gore_drip_rate, "0.6") // ... your wounds' drips (vr_player_gore_drips), times an enemy's rate (vr_drips_blood_rate; your arms' own drips too: vr_body_blood)
QVR_TUNABLE(vr_player_gore_splash_amount, "1") // ... drops a hit splashes out of the wound, times 6 (vr_player_gore_splash)
QVR_TUNABLE(vr_player_gore_eye_clear, "0") // ... metres: no stream pours, no drop splashes or drips this close to the eyes, nor from over them (0, his 2026-11-10: none kept back, a hand at the face bleeds there too; it was 0.35)
QVR_TUNABLE(vr_drips_blood_marks, "0.25") // ... the chance a drop leaves a mark on the floor
QVR_TUNABLE(vr_nav_cell, "4") // the navmesh's voxel width (units): smaller follows the map more closely and builds slower
QVR_TUNABLE(vr_nav_cell_height, "2") // the navmesh's voxel height (units)
QVR_TUNABLE(vr_nav_tile, "64") // the navmesh's tiles, in voxels a side (built in parallel on the pool)
QVR_TUNABLE(vr_nav_climb, "18") // the highest step a monster walks up on the navmesh (Quake's movestep: 18)
QVR_TUNABLE(vr_nav_slope, "45.57") // the steepest floor a monster walks on the navmesh (degrees; Quake's floor rule, normal z 0.7: 45.57)
QVR_TUNABLE(vr_nav_radius_step, "4") // monsters' widths grouped into navmesh classes: half widths rounded up to this many units (each class its own navmesh)
QVR_TUNABLE(vr_nav_repath, "0.6") // a chasing monster finds its path again at most this often (seconds; staggered between monsters)
QVR_TUNABLE(vr_nav_repath_move, "64") // ... or when its foe moved this far from where the path led (units)
QVR_TUNABLE(vr_nav_unreach_backoff_max, "2.4") // (navshare) while a chaser's foe stays unreachable (same foe polygon, doors and lifts unchanged) each repath waits twice as long as the last, up to this (seconds; vr_nav_repath is the plain wait); ended at once (back on the plain wait) by a door or lift changing, being hurt, losing sight of the foe; the foe moving vr_nav_repath_move repaths as before; 0 off
QVR_TUNABLE(vr_nav_follow_stop, "64") // vr_nav_follow (vr_navfollow.cpp): the follower stands this far short of the player it follows (units along the path)
QVR_TUNABLE(vr_nav_follow_idle, "1") // vr_nav_follow: after his own move, look or jump, the follower walks on once he gave none this long (seconds)
QVR_TUNABLE(vr_nav_follow_repath, "0.25") // vr_nav_follow: the server finds the follower's path again this often (seconds)
QVR_TUNABLE(vr_bot_navmesh_range, "1200") // vr_bot_navmesh: a player a bot saw is chased along the navmesh within this distance (units); also how far a bot with no waypoint near looks for goals
QVR_TUNABLE(vr_bot_navmesh_memory, "5") // vr_bot_navmesh: a player a bot saw is chased along the navmesh this long after it last saw him (seconds)
QVR_TUNABLE(vr_bot_navmesh_detour, "1.5") // vr_bot_navmesh: a goal's waypoint route this many times longer than the navmesh's path (and 128 units more) is walked by the navmesh
QVR_TUNABLE(vr_nav_corner_reached, "8") // a path corner this close (units, flat) counts as reached: the monster heads for the next
QVR_TUNABLE(vr_nav_water_cost, "2") // the paths' cost of a unit of floor under water (1 a dry floor's)
QVR_TUNABLE(vr_nav_slime_cost, "20") // ... under slime
QVR_TUNABLE(vr_nav_lava_cost, "60") // ... under lava
QVR_TUNABLE(vr_nav_movers, "0.25") // how often the floor under doors, lifts and trains is checked (seconds): blocked while one stands in the way
QVR_TUNABLE(vr_nav_clearance, "1.41") // the navmesh kept this many times a monster's half width off walls and ledges (1.41: a square box's corner at any angle; 1: its side)
QVR_TUNABLE(vr_nav_narrow, "0.5") // the navmesh's narrow band: floor this many times a monster's half width off walls and ledges (under the clearance) is kept too, at a higher cost, so a gap a little wider than the box (the arena towers' stair tops) still joins the mesh; 0: none (NAVMESH.md 13)
QVR_TUNABLE(vr_nav_narrow_cost, "3") // the paths' cost of a unit of the narrow band's floor (1 the mesh's): a path keeps to the clearance where there is room
QVR_TUNABLE(vr_nav_level, "64") // an armed humanoid whose foe stands more than this higher or lower (units, feet to feet) follows its navmesh path there instead of keeping its fighting distance, strafing or holding its standoff (0: never)
QVR_TUNABLE(vr_nav_sidestep, "35") // a navmesh step toward the path's corner blocked (a prop, another monster): tried this many degrees to either side before Quake's chase takes over (0: not tried)
QVR_TUNABLE(vr_nav_drop, "1") // 1: the navmesh has drop links (off a ledge to the floor below, found at its build): a walker takes one when it is clearly shorter, walking off the ledge and falling (the one place Quake's never-step-off-a-ledge rule is relaxed); 0: none
QVR_TUNABLE(vr_nav_drop_max, "150") // the highest drop a walker of Quake's short height (56) takes (units; 150: the most a monster falls unhurt, the plain number in Quake/game/combat.cpp: a dog's 25 health died of a missed 256 drop)
QVR_TUNABLE(vr_nav_drop_max_big, "256") // ... a tall walker's (ogre, shambler, vore: height 88)
QVR_TUNABLE(vr_nav_drop_cost, "3") // a drop link's cost per unit of its length, a floor's being 1: a long drop is taken only when it is clearly shorter than walking round
QVR_TUNABLE(vr_nav_drop_push, "100") // a walker stepping off a ledge on a drop link is pushed on at this speed (units/s), so it lands clear of the wall below
QVR_TUNABLE(vr_nav_drop_time, "3") // a walker that has not gone over the ledge this long after reaching a drop link gives it up (seconds); its links are left alone for vr_nav_link_retry
QVR_TUNABLE(vr_nav_lifts, "1") // 1: the navmesh has lift links (func_plat bottom to top and back, a func_train from one stop to the next): a walker waits for the lift, rides it and steps off at the other end; 0: none
QVR_TUNABLE(vr_nav_lift_cost, "2") // a lift link's cost per unit of its length, a floor's being 1
QVR_TUNABLE(vr_shaft, "1") // 1: monsters keep out of a raised lift's shaft (the space a func_plat, or a door or train moving straight up and down, sweeps below it) unless their enemy or goal is in it, walk out of one when that reason ends, wait beside it for the lift, and a monster that blocks a lift walks out (NAVMESH.md 24); 0: Quake's (a monster under a raised lift sends it back up)
QVR_TUNABLE(vr_shaft_margin, "16") // ... units round a lift's footprint that count as its shaft (a monster's box within this of its edge is in it)
QVR_TUNABLE(vr_shaft_lift_wait, "6") // ... a lift about to come down (a func_plat at rest) waits while a monster stands under it, sent out of the shaft, at most this long (seconds), and one it still meets is sent back without hurting it; 0: Quake's (it comes down, hurts the monster by 1 and goes back)
QVR_TUNABLE(vr_shaft_cost, "20") // ... a raised lift's shaft floor's navmesh cost per unit (a floor's being 1): paths go round it, or in only when their goal is there or a lift link starts there
QVR_TUNABLE(vr_nav_lift_wait, "10") // a walker waiting this long for a lift to come to its level gives up (seconds); its links are left alone for vr_nav_link_retry
QVR_TUNABLE(vr_nav_teleports, "1") // 1: the navmesh has teleporter links (each trigger_teleport a monster may use, from inside it to its destination, one way): a walker chasing a foe on the far side walks into the teleporter; links of a trigger that is shut (waiting to be fired) are closed till it opens; 0: none
QVR_TUNABLE(vr_nav_tele_cost, "0.05") // a teleporter link's cost per unit of its length (entry to destination), a floor's being 1
QVR_TUNABLE(vr_nav_tele_time, "4") // a walker not through a teleporter this long after reaching its link gives it up (seconds); its links are left alone for vr_nav_link_retry
QVR_TUNABLE(vr_nav_trail, "1") // 1: a monster that lost you walks the navmesh path along your trail (where it saw you last, where you were heading), then searches about where the trail ended till it gives up, never heading for where you are now unseen; 0: as before (Quake's own chase at the trail's spots, then on at you by the navmesh)
QVR_TUNABLE(vr_nav_trail_search, "160") // ... the spots it searches at the trail's end lie up to this far from it (units; cut short by walls; 0: it waits there)
QVR_TUNABLE(vr_nav_trail_carry, "3") // ... past the spot where it saw you last it carries on this many seconds along your way (your last seen speed for that long, sliding along the walls it meets: the corridor or door you went toward), then searches about where it got to (0: the old straight guess, vr_stealth_chase_predict)
QVR_TUNABLE(vr_nav_alert, "1") // 1: an Alert monster walks to what it heard or saw, about it while it scouts, and back to its post by the navmesh (Quake's own walk where there is none); 0: Quake's own walk
QVR_TUNABLE(vr_stealth_scout_time, "8") // s an Alert monster that heard a noise scouts about it (walking to spots up to vr_nav_trail_search off, a look about at each) before it goes back to its post; 0: it stands looking about there (vr_stealth_search_time)
QVR_TUNABLE(vr_stealth_hunt_clue, "256") // units: a noise this near you heard by a monster hunting you out of sight (on your trail) puts its trail at the noise (a heard clue, never you); 0: hunters don't listen
QVR_TUNABLE(vr_nav_link_retry, "5") // a walker that gave up a drop or lift link plans without links this long (seconds)
QVR_TUNABLE(vr_nav_plat_monsters, "1") // 1: a monster stepping on a lift's (func_plat's) trigger calls it as a player does (vr_nav 1; players unchanged); 0: Quake's, players only
QVR_TUNABLE(vr_nav_lift_rest, "2") // seconds a lift (func_plat) that came down rests at its bottom before a monster on it can send it up again, so one that rode it down steps off (his VR note e1m1_2026-11-30_17-11-03); players unchanged; 0: at once (as before)
QVR_TUNABLE(vr_nav_separation, "1") // walkers on the navmesh steer away from other walkers close by (their boxes within vr_nav_separation_range): this much of a turn per unit of closeness, so a pack spreads rather than files through doors and up stairs (0: none; never turned back on its path)
QVR_TUNABLE(vr_nav_separation_range, "24") // ... how far apart (units, between their boxes) another walker still pushes
QVR_TUNABLE(vr_nav_smooth, "1") // a walker this close to a path corner (units) already turns toward the corner after it, rounding the turn (0: corner to corner)
QVR_TUNABLE(vr_nav_slots, "8") // melee walkers (no missile attack) farther than vr_nav_slot_engage from their foe head for one of this many places on a ring round him, each its own, so they come at him from several sides (0: all at his feet)
QVR_TUNABLE(vr_nav_slot_radius, "80") // ... the ring's radius (units)
QVR_TUNABLE(vr_nav_slot_engage, "120") // ... nearer than this (units) a melee walker goes straight at him (Quake's chase and melee range)
QVR_TUNABLE(vr_nav_props, "1") // 1: loose solid props at rest (crates, barrels, explosive boxes) big and heavy enough to block a walker are holes in the navmesh: paths go round them; only their tiles are rebuilt, on the pool; 0: none
QVR_TUNABLE(vr_nav_prop_size, "20") // ... a prop blocks only if its footprint is at least this wide across its narrower side (units); one under a step high never does
QVR_TUNABLE(vr_nav_prop_mass, "10") // ... and at least this heavy (kg): a lighter one is pushed aside
QVR_TUNABLE(vr_nav_prop_rest, "1") // ... after resting this long (seconds): a prop in motion or in a hand is left out
QVR_TUNABLE(vr_nav_prop_move, "6") // ... a marked prop moved this far (units) or turned 10 degrees from where it was marked loses its mark (marked again once it rests)
QVR_TUNABLE(vr_nav_melee_level, "24") // a walker in melee range of a foe whose feet are more than this higher or lower (units) doesn't swing or bite at him when a whole navmesh path leads there: it walks the path (0: Quake's, in range is in range)
QVR_TUNABLE(vr_nav_test_kinds, "0") // test: vr_arena_test 41 runs only these kinds of walker (bits: 1 armed grunt, 2 enforcer, 4 knight, 8 ogre, 16 dog; 0 all)
QVR_TUNABLE(vr_nav_slide, "1") // 1: a walker on the navmesh whose step toward its path's next corner meets a wall (traced a step up: not a stair's riser) steps along the wall instead (Quake's walkmove doesn't slide); 0: straight at the corner
QVR_TUNABLE(vr_nav_stuck_log, "0") // debug: a walker chasing on the navmesh that stood still this long (seconds) is logged once (navstuck|...: its steer, the step's way, its corners); 0 off
QVR_TUNABLE(vr_nav_prop_batch, "0.5") // ... a class's tiles changed by props are rebuilt together at most this often (seconds)
QVR_TUNABLE(vr_nav_job_frames, "3") // determinism: a props' tile batch built on the pool goes into the mesh on exactly this server frame after its start (waited for if not done by then; never sooner); 0: as soon as it is done (the frame then depends on the CPU's load)
QVR_TUNABLE(vr_nav_job_frames_first, "45") // ... a size class's first props' batch (the map's props at its start: all its tiles' rebuilds at once, up to 0.5 s of the pool on ad_tears) lands on this frame instead (at least vr_nav_job_frames)
QVR_TUNABLE(vr_nav_job_frames_tile, "1") // ... a later batch lands this many frames later still for each of its tiles (a blast's thrown props: 11-17 tiles, 9 ms each on the Quest's pool; geomodquest4)
QVR_TUNABLE(vr_nav_job_frames_carve, "6") // ... a batch rebuilding tiles a carve reached (geomodnav: 16-20 ms a tile on the Quest's pool, busy after a blast) lands this many frames later still (geomodquest4)
QVR_TUNABLE(vr_nav_job_frames_carve_tile, "2") // ... and this many more per carved tile in it
QVR_TUNABLE(vr_nav_build_frames, "18") // determinism: a size class's navmesh built on the pool (vr_nav_async: in play or at the load) or read from the disk cache is taken on exactly this server frame after its start (waited for if not done by then; never sooner); 0: as soon as it is done
QVR_TUNABLE(vr_nav_build_frames_tris, "10000") // ... plus one frame per this many of the map's navmesh triangles (a pure function of the map: deterministic; ad_tears' 1.15 M: 133 frames, E1M1 ~19); 0: vr_nav_build_frames alone
QVR_TUNABLE(vr_nav_build_share, "0.25") // the part of the thread pool's workers a size class's navmesh built in play takes (a monster of a new size comes): on all of them the main thread and the GL driver's lost their cores (frames of 17-48 ms, fightstutter); one that falls behind its landing frame gets them all; 1: all from the start (a load's always; the Quest's, whose workers run below the main thread)
QVR_TUNABLE(vr_revgrip, "1") // 1: a sword or dagger (Weapon Offsets' Reverse Grip on) is taken blade down when its blade points to the little finger's side, and its eject button flips the grip (archive/ROUND25.md "revgrip"; QC VR_RevGrip_*); 0: always the normal grip
QVR_TUNABLE(vr_revgrip_flip_time, "0.18") // ... s: the eject button's flip of the grip turns the blade half round over this long (vr_view_weapon.cpp gripFlip; 0: at once)
QVR_TUNABLE(vr_revgrip_forcegrab, "0") // ... 0: a force grab's catch takes a sword or dagger upright (his note 2026-11-13); 1: as any grab, by its blade's way in the hand (the flip grip, archive/ROUND25.md "flipgrip")
QVR_TUNABLE(vr_revgrip_volume, "0.7") // ... the flip's sound's volume (0..1: the hand closing on a handle, vr/phys/grab_metal*.wav; 0 silent)
QVR_TUNABLE(vr_world_texarrays, "1") // the bound path (no bindless textures: the Quest) draws the world's textures from arrays, a draw a set of textures alike (vr_worldarrays.cpp; QUEST_OPTIMISATIONS.md C2f): 0 off (a draw a texture), 1 under the ES profile (-glescompat, Android), 2 on any bound path
QVR_TUNABLE(vr_eye_subimage, "1") // the eyes drawn smaller than the runtime's images (vr_render_scale, dynamic resolution) and resampled bilinearly (vr_upscale 0): the post-process writes into a part of the image and the compositor scales it, no resample pass (vr_stereo.cpp; QUEST_OPTIMISATIONS.md C2g): 0 off, 1 under the ES profile (-glescompat, Android), 2 always
QVR_TUNABLE(vr_eye_rect_place, "0") // ... an eye drawn straight into a part of its image (the Quest's foveation): where the part sits, 0 the image's lower left corner, 1 its middle, 2 its upper right; between, in between (vr_stereo.cpp). qeye on the Quest 3 at High: the middle 1-2.8 ms slower at 0.65-0.9 (the runtime's full bins then straddle the bin grid's middle lines: 4 full bins an eye at 0.65, not 2), so 0
QVR_TUNABLE(vr_dither_in_scene, "1") // ... an eye drawn straight into its image (the Quest's foveation): the scene's shaders add vr_dither's noise themselves (QvrScreenDither), so the in-tile pass (tonemap::drawInTile) runs only for the grade, bullet time's look or the comfort vignette (qeye: 0.15-0.5 ms on the Quest 3); 0: the in-tile pass dithers
QVR_TUNABLE(vr_eye_targets_split, "0") // the right eye drawn into its own scene targets, not the left's (vr_stereo.cpp; QUEST_OPTIMISATIONS.md 6o): a tiler's driver then never waits for (or copies) the left eye's targets still read by its post-process when the right eye clears them (no gain measured on the Quest 3: the ~10 ms it was made for was the avatar, so off): -1 under the ES profile (-glescompat, Android), 0 off, 1 on; not with single-pass stereo or TAA (their own targets); one more set of eye targets in memory
QVR_TUNABLE(vr_gl_invalidate, "-1") // a tiler's stores and loads cut (glInvalidateFramebuffer; vr_stereo.cpp; QUEST_OPTIMISATIONS.md 6o): the eye's depth and stencil dropped after its scene (never written out to memory), the eye image's old colours before its post-process (never read in): -1 under the ES profile (-glescompat, Android), 0 off, 1 on
QVR_TUNABLE(vr_gl_alias_opaque, "-1") // opaque models (not translucent, not holey, not morphing) drawn with a form of the models' program without discard (glprogs.alias_opaque; r_alias.c; QUEST_OPTIMISATIONS.md 6p): Adreno then rejects their hidden pixels before shading them (with a discard anywhere in the program it shades them all: the body inside the eye cost 10 ms). -1 under the ES profile (its programs made there only), 0 off, 1 on where made
QVR_TUNABLE(vr_gl_world_lite, "2") // the ES profile's lite world programs (vr_glsafe.cpp VR_GLESWorldLite; QUEST_OPTIMISATIONS.md 6n, 6p): what the settings turn off compiled out of the world's shader: 0 nothing (the whole shader, as the PC's), 1 parallax and carved decals (C4g), 2 also normal maps, dynamic AO, caustics, retro lighting and detail textures (C4i; retro textures never: Adreno then read the world's textures at their smallest mip, C4j, QUEST_OPTIMISATIONS.md 6q). The PC's own shaders never
QVR_TUNABLE(vr_gl_alias_lite, "1") // the ES profile's models' programs without the code of what the settings turn off for every model: parallax mapping (vr_parallax or vr_normalmaps 0) and, with vr_gl_world_lite 2, retro lighting (vr_retrolight 0) (gl_shaders.c GL_AliasLiteDefines; QUEST_OPTIMISATIONS.md 6q). The PC's own shaders never.
QVR_TUNABLE(vr_gles_define, "") // the ES profile's shader probes in a session (C4m, QUEST_OPTIMISATIONS.md 6t): "A,B,..." adds "#define A 1" (and B ...) to every ES shader (at launch: +vr_gles_define A,B), and a change makes the shaders again: a probe's A/B in one launch (a Quest 3's launches differ by up to 3 ms). Empty: none. The PC's own shaders never take it
QVR_TUNABLE(vr_gl_lights_lite, "0") // off: on the Quest 3 it cost 0.6 ms of a fight's GPU, not the -5 its parts' separate launches promised (C4m, QUEST_OPTIMISATIONS.md 6t: measured in one launch). 1: with vr_gl_world_lite 2, the dynamic lights' loops (world, and models with vr_gl_alias_lite) without the code the settings leave unused: map lights' shadows (vr_shadow_maplights 0), DarkPlaces' falloff (vr_dlight_falloff 0), the shadow filter's other kernels (vr_shadow_filter; retro lighting off), portal lights (vr_portals 0); and a spot's and a point light's shadow read by one filter's code (vr_glsafe.cpp VR_GLESWorldLite; QUEST_OPTIMISATIONS.md 6s). The PC's own shaders never.
QVR_TUNABLE(vr_gl_lights_plain, "1") // 1: under the ES profile (the Quest), with vr_gl_world_lite 2, when every light is plain (vr_shadow_dlights 0, vr_shadow_maplights 0, no portal lights; either falloff) the world's lights' loop without their code: a big light (an explosion) cost the Quest 3 ~3.5 ms of world shading with it compiled in, ~0.3 without (C4p, QUEST_OPTIMISATIONS.md 6w); the models' loop too (C4q, 6x). The PC's own shaders never.
QVR_TUNABLE(vr_gl_mediump, "1") // qworld (QUEST_OPTIMISATIONS.md "Medium precision"): 1: under the ES profile (the Quest), the world's and the models' colours and light terms (texture colours, the lightmap's, the light sums, fullbrights, the sheen) at medium precision (GLSL mediump: Adreno's 16-bit registers and ALU); positions, texture coordinates and depth stay highp. A change makes the shaders again. The PC's own shaders never.
QVR_TUNABLE(vr_gl_world_unlit, "2") // 2 (C4v, QUEST_OPTIMISATIONS.md 6zb): as 1, and where lights do reach the world, only the surfaces a light's sphere touches drawn with the loop (the GPU's cull sends them to commands of their own; the brush entities lit if a light touches one, unlit if none): e1m2's torches no longer put every wall on the loop. 1: under the ES profile (the Quest), a view in which no light reaches the world's surfaces (each light's sphere tested against the world's BSP and the brush entities; any shadowed or portal light counts as reaching) draws the world with its programs without the lights' loop (glprogs.world_unlit): the Quest 3 paid ~4 ms of the world's shading at 0.9 for the loop merely compiled in, run or not (C4t, QUEST_OPTIMISATIONS.md 6z). The picture the same. 0: never. The PC's own shaders never.
QVR_TUNABLE(vr_gl_pc_forms, "0") // pcopt (QUEST_OPTIMISATIONS.md "PC results"): the ES profile's program forms the PC's own GLSL takes too, bits: 1 the models' plain, gore and skin forms (vr_gl_alias_plain/gore/skin), 2 the plain lights' loop while no light is shadowed (vr_gl_lights_plain, vr_gl_world_lite 2), 4 the unlit world and its split by surface (vr_gl_world_unlit; the split from the next map load), 8 the lite world (vr_gl_world_lite: what the settings turn off compiled out). A change makes the shaders again. The ES profile takes them all whatever this says
QVR_TUNABLE(vr_gl_alias_plain, "-1") // the models' plain form (glprogs.alias_plain; r_alias.c, vr_render.cpp VR_AliasPlainNeeds; QUEST_OPTIMISATIONS.md 6r): an opaque batch none of whose instances has skin tone, gloves, nails, glows, wounds, dents, stumps, a normal map, a morph or rim light/reflections drawn by a program without their code (Adreno pays for an untaken branch's registers). -1 under the ES profile (made there only), 0 off, 1 on, 2 every opaque batch (a probe: the picture wrong where a feature shows)
QVR_TUNABLE(vr_gl_alias_plain_mask, "255") // the features the models' plain form compiles out (gl_shaders.c GL_AliasPlainDefinesV, the bits of vr_render.cpp VR_AliasPlainNeeds): 1 skin tone/gloves/nails, 2 glows, 4 wounds, 8 dents, 16 stumps, 32 normal map, 64 morph, 128 rim light/reflections; probes only (no instance asks for them: the picture wrong): 256 dynamic occlusion, 512 dynamic lights. Changing it rebuilds the shaders
QVR_TUNABLE(vr_gl_alias_gore, "1") // C4x (QUEST_OPTIMISATIONS.md 6zd): with the plain form on, an opaque batch whose instances need only wounds (or the wet coat) and dents among the plain form's features drawn by its gore form (glprogs.alias_gore: the plain form keeping those; r_alias.c, vr_render.cpp VR_AliasGoreUse), not the whole shader: bloodied monsters, their gear and your hands in a fight (e1m1's live fight -0.7 ms on the Quest 3). 0: the whole shader for them, as before
QVR_TUNABLE(vr_gl_alias_body, "0") // your body's dynamic lights with the plain form on (the Quest): 0 per pixel, as everything else; 2 (C5f, QUEST_OPTIMISATIONS.md 6zq; C5h, 6zs) added flat to its light on the CPU, Quake's way, the light loop skipped for its batch (BatchDlightsFlat; r_alias.c R_AliasLightFinishBody, vr_lighting.cpp VR_DlightFlatLit), only with no dynamic occlusion and no shadowed lights. (1, lit at its vertices, 6zp: measured slower on the Quest 3, gone)
QVR_TUNABLE(vr_gl_alias_skin, "1") // C4y (QUEST_OPTIMISATIONS.md 6ze): with the plain form on, an opaque batch the gore form can't draw whose instances need only skin tone (gloves, nails) besides wounds and dents drawn by its skin form (glprogs.alias_skin: the plain form keeping those; r_alias.c, vr_render.cpp VR_AliasSkinUse): your body. 0: the whole shader for it, as before
QVR_TUNABLE(vr_gl_alias_nofb, "1") // qtune (shaderreview finding 5): the plain, gore and skin forms' variant without the fullbright texture's read, for a batch none of whose skins has fullbrights (r_alias.c ALIASVAR_NOFB; each model pixel read the 1x1 black texture: QVR_PROBE_ANOFB -1.05 ms on the Quest 3, C5h); the same picture. 0: every batch reads it, as before
QVR_TUNABLE(vr_gl_alias_flat, "1") // qtune (shaderreview finding 2): with Quake's lights (vr_gl_quake_dlights or vr_gl_alias_body 2), gibs, heads and limbs get their dynamic lights added flat on the CPU as your body does (vr_render.cpp VR_AliasGoreFlat), and a batch whose instances are all flat-lit is drawn by the plain, gore or skin form's variant with the lights' loop compiled out (ALIASVAR_FLAT; the loop compiled out of every model: -3.2 ms, C5h). 0: the gore lit per pixel, the body's loop skipped at run time, as before
QVR_TUNABLE(vr_gl_alias_vlight, "0") // C4y (QUEST_OPTIMISATIONS.md 6ze), a probe: the models' plain, gore and skin forms lit at their vertices (vr_glsl_alias.h QVR_ALIAS_VS_VLIGHT: the own light's ambient cube, occlusion and the dynamic lights, no sheen from them), as Quake lit its models, not per pixel; only with every light plain and no dynamic occlusion (the Quest preset; retro lighting keeps its levels, not its blocks). Measured on the Quest 3: no gain (e1m1's frozen live fight, every solid model plain: 8.37 ms either way), so 0: per pixel
QVR_TUNABLE(vr_menu_render_scale, "-1") // while a menu is open, the eyes drawn at least at this render scale (vr_dynres.cpp menuFloor; QUEST_OPTIMISATIONS.md 6p): its panel, drawn into the eyes, as sharp as the headset shows it; dynamic resolution waits meanwhile. 0 no floor; -1 none with vr_menu_native (else 1 under the ES profile, the Quest)
QVR_TUNABLE(vr_menu_native, "1") // questvis: while a menu is open the eyes' world, drawn at its own scale (vr_render_scale, dynamic resolution), is resampled to the eye image's full size and the menu and all the UI over the eyes drawn at that size (vr_stereo.cpp): the menu always as sharp as at scale 1, the world never dearer. 0: the UI shares the world's drawn part (vr_eye_subimage), vr_menu_render_scale -1 then floors the scale at 1 on the Quest
QVR_TUNABLE(vr_gl_foveation, "0") // fixed foveated rendering of the eyes' scene on the Quest (GL_QCOM_texture_foveated on our own scene targets; vr_stereo.cpp foveateEye; QUEST_OPTIMISATIONS.md 6o): the tiles away from each eye's centre drawn at a lower resolution: 0 off, 1 low, 2 medium, 3 high; nothing without the extension (the PC). Experimental: no effect measured on the Quest 3 yet (ovrgpuprofiler shows the bins unscaled)
QVR_TUNABLE(vr_revgrip_pivot, "1") // ... 1: the blade turns half round about the fist's own middle on its handle (abreast of the drawn hand's palm; archive/ROUND25.md "flipgrip2"); 0: about the handle's middle (before)
QVR_TUNABLE(vr_revgrip_pivot_shift, "0.35") // ... units: that pivot this far from the palm's middle along the handle towards the blade (the fist's middle: the drawn hand's, the same for every weapon; his dagger's Reversed Z 1.1, 2026-11-15)
QVR_TUNABLE(vr_revgrip_2h_gate, "1") // ... 1: a sword or dagger held in two hands flips (its eject button, the flat FLIP GRIP) only with the other hand on its two-handed grip hotspot (the handle), not anywhere on it or on its blade (his note 2026-11-15; archive/ROUND25.md "flipgate"); 0: always (before)
QVR_TUNABLE(vr_revgrip_blocked_pulse, "0.25") // ... a refused flip's pulse in the pressing hand (0..1; 0 none)
QVR_TUNABLE(vr_revgrip_2h_mirror, "1") // ... held reversed, the other hand on its grip hotspot: 1 holds it as it did upright, turned as the holding hand (knuckles out), its place mirrored along the handle (above the hand, blade down; archive/ROUND25.md "flipgrip2"); 0: turned half round with the blade (before)
QVR_TUNABLE(vr_rope_thumb_wrap, "2.5") // ropes13 (his flat note 2026-11-23: the thumb wrapped round a pole looked unnatural, too thick): a rope, chain or pole this thick or thinner (units across) has the gripping thumbs wrapped round it the other way from the fingers (ropes12); a thicker one (a pole, 3) as vr_rope_thumb_thick says (ropes14: the normal grip); 0: never wrapped
QVR_TUNABLE(vr_rope_hand_yaw, "60") // ropewrist (his note 2026-12-01: "the hands always point exactly forward, but they should actually be rotated a bit depending on what side of the rope/pole/chain they sit"): a hand gripping an upright climbable rope, pole or chain is drawn turned round it this far (degrees, 0..90) towards its own shoulder's side, its knuckles across towards the other side (the wrist straighter): VR (flat-screen play's vr_flat_rope_hand_yaw; vr_climb.cpp ropeSideOut; rope_climb_test.sh's wrists 30 degrees bent, were 75)
QVR_TUNABLE(vr_rope_hand_pitch, "10") // ropes10 (his flat note 2026-11-23): a hand gripping a climbable rope or pole is drawn with its knuckles pitched up this far off square to the rope (degrees, 0..45; the turn towards the world's up, so a monkey traverse's overhand knuckles, already up, are unchanged): VR, flat and other players' copies (vr_climb.cpp ropeTurn)
QVR_TUNABLE(vr_rope_hand_roll, "-15") // ropeclimb2 (his flat note 2026-12-01: "a roll variable so that the wrist is more relaxed"): a hand gripping an upright climbable rope, pole or chain is drawn rolled this far about its fist's front (the forearm's twist), the thumb's side tipped out to the hand's own side (degrees, -60..60; < 0 in): VR (flat-screen play's vr_flat_rope_hand_roll; vr_climb.cpp ropePitch)
QVR_TUNABLE(vr_rope_jump_push, "220") // ropemove (his flat note 2026-12-03: "Jumping off ropes should give a bit more momentum to the player towards the faced direction"): a jump off a climbable rope or chain sends him the view's way, level, at least this fast (its swing at the hands topped up to it: a swing back cancelled, a faster one that way kept) (units/s, 0..600; with vr_rope_jump up; a pole's push: vr_pole_jump_push, away from it) (vr_climb.cpp fallFlung)
QVR_TUNABLE(vr_rope_elbow_wide, "4") // climbfix (his flat note 2026-11-25: elbows came in climbing a rope or pole): how far out to the sides the rope's elbow pose points against its little down and back (0..10; 1 ropes10's): wider keeps the elbows out at the sides even with a hand pulled in to the rope by the chest (vr_avatar.cpp solveArm)
QVR_TUNABLE(vr_rope_elbow_out, "1") // ropes10 (his flat note 2026-11-23): on a climbable rope or pole the arms' elbows are posed out to the sides and a little down and back (this share, 0..1, of the elbow's pole; the wrist's swing in eased off as much), not swung in across the face: yours (flat and VR) and other players' copies (vr_avatar.cpp solveArm, ropeHang)
QVR_TUNABLE(vr_rope_letgo_pass, "0.4") // ropes14 (his VR note 2026-11-23): seconds after letting go of a climbable rope or pole (a drop or a jump; VR and flat) it doesn't meet him: a pole's boxes let him through, his body doesn't push a rope aside (0..3; climb::ropeLetGoPass, the clients' prediction alike)
QVR_TUNABLE(vr_rope_leg_smooth, "0.25") // ropes14 (his VR note 2026-11-23: the legs' IK changed too abruptly): seconds (about; an exponential approach, a third of it the time constant) the feet round a climbed rope or pole take to follow it to their new place (0: at once; vr_avatar_climb.cpp)
QVR_TUNABLE(vr_rope_grip_keep, "1") // ropes14 (his VR notes 2026-11-23): VR only: 1 a hand on a level rope or pole keeps the grip it took (overhand or underhand, as the controller was turned as it gripped) until it lets go; 0 chosen from the view's way each frame (as flatscreen play does; vr_climb.cpp drawnHand)
QVR_TUNABLE(vr_rope_support_rise, "0.3") // ropes14 (his VR note 2026-11-23): metres the eyes are over a level rope or pole the hands hold before the wrists turn over it (the palms on top, the fingers under it: holding himself up on it); back under it 0.05 lower (vr_climb.cpp drawnHand)
QVR_TUNABLE(vr_rope_support_time, "0.15") // ropes14: seconds the wrists take to turn over a level rope or pole and back (0: at once)
QVR_TUNABLE(vr_rope_support_turn, "180") // ropes14: degrees the hand turns round the rope's axis over it (180: the palm's middle straight over the axis), by the side the body is on
QVR_TUNABLE(vr_rope_thumb_thick, "0") // ropes14 (his VR note 2026-11-23: the thumb along a thick pole looked unnatural): the thumbs round a rope or pole thicker than vr_rope_thumb_wrap: 0 the normal grip (the grasp's own wrap), 1 resting along its side (ropes13), 2 wrapped round it the other way from the fingers (ropes12)
QVR_TUNABLE(vr_rope_thumb_from, "2") // ropes14: the gripping thumbs' tweaks below (vr_rope_thumb_curl ...) take effect from this thickness (units: none on a thinner one) ...
QVR_TUNABLE(vr_rope_thumb_to, "3") // ... fully from this thickness (a pole is 3), eased between
QVR_TUNABLE(vr_rope_thumb_curl, "0") // ropes14: curl frames (-4..4) added to a gripping thumb's joints (negative: opened)
QVR_TUNABLE(vr_rope_thumb_opposition, "0") // ropes14: degrees a gripping thumb is turned more across the palm (opposition) at its base
QVR_TUNABLE(vr_rope_thumb_swing, "0") // ropes14: degrees a gripping thumb is swung in the palm's plane (positive towards the little finger, negative up and away)
QVR_TUNABLE(vr_rope_thumb_lift, "0") // ropes14: degrees a gripping thumb is lifted off the palm (over the bar's near side)
QVR_TUNABLE(vr_rope_thumb_shift_x, "0") // ropes14: hand-rig units a gripping thumb's base is moved (x: along the hand's long axis)
QVR_TUNABLE(vr_rope_thumb_shift_y, "0") // ropes14: ... (y: along the palm's normal)
QVR_TUNABLE(vr_rope_thumb_shift_z, "0") // ropes14: ... (z: across the palm)
QVR_TUNABLE(vr_rope_braid, "1") // ropetex: the climbing and toolgun ropes drawn braided (helical strands with relief, gfx::drawTube pattern 3); 0: the plain cable as before
QVR_TUNABLE(vr_rope_braid_strands, "3") // ropetex: strands laid round a braided rope (2 .. 8)
QVR_TUNABLE(vr_rope_pole_blue, "0.5") // ropevr2: a metal pole's blue tint, a share of the blue-steel look before (1: as before, 0: grey steel of the same brightness)
QVR_TUNABLE(vr_rope_braid_lay, "3.2") // ropetex: the strands' lay: a full turn round the rope every this many rope thicknesses (smaller: twisted tighter)
QVR_TUNABLE(vr_rope_braid_relief, "1.5") // ropetex: the strands' relief (0 flat, 1 round strands: the grooves between them as deep as a strand is wide)
QVR_TUNABLE(vr_rope_braid_parallax, "1") // ropetex: 1 the strands' relief also shifts with the view (parallax: the grooves sink in), desktop GL only (the Quest: the bump alone); 0 off
QVR_TUNABLE(vr_rope_braid_colour, "0.5") // ropetex: the strands' colour variation (each strand its own shade, fibres, dirt along it): 0 one colour, 1 strong
QVR_TUNABLE(vr_rope_top_band, "25") // chaincap: degrees of a climber's swing under its over-the-top cap (a few units under the rope's top) over which his rise is slowed smoothly to nothing; 0: the hard stop at the cap (ropecut3)
QVR_TUNABLE(vr_rope_top_soft, "1") // chaincap: the cap band's softness: his rise keeps speed ~ (room left)^(1/soft) (1: in proportion; lower: slowed sooner, lower in the band; over 2 the last of it is abrupt)

// Combat > Other
QVR_TUNABLE(vr_hit_player_fatten, "0") // units added to the radius of every part of a player's drawn body that shots and missiles meet (vr_hit_player_shape; single player too: a monster's shots meet his body, not the 24-wide box): 0 the exact body
QVR_TUNABLE(vr_monster_lean, "1") // 1: a monster sees and shoots at the parts of a player's drawn body showing (head, shoulders, hands, torso: leaning out from cover), not only his eyes' point (QC vr_leanaim.qc); 0: as before
QVR_TUNABLE(vr_monster_lean_spread, "0.2") // a monster's extra spread (Quake's spread units, about radians) at a player whose eyes' point is hidden but whose body shows (leaning out): half of it with all his body's points showing, all of it with one (leaning from cover takes fewer hits than standing in the open)
QVR_TUNABLE(vr_monster_lean_react, "0.4") // seconds before a monster sees (and shoots at) a player newly leaning out from cover

// Flatscreen > Crosshair (flatxhair, his flat notes 2026-11-26 items 9 and 10)
QVR_TUNABLE(vr_flat_xhair_throw_aim, "1") // (flatxhair2) 1: a hand winding up a throw (the throw key; the quick grenade, by the key or its fire button) has its visor crosshair on where letting go would land it (the release's own launch and arc, QC VR_FlatThrow_Aim), not on its shot or its blow
QVR_TUNABLE(vr_flat_xhair_thrust_path, "1") // 1: a melee weapon's visor crosshair is on where its blow's tip goes (its swing or thrust, either grip: the strike's way), not on its shot line
QVR_TUNABLE(vr_flat_xhair_melee_kick, "10") // a melee blow's feedback: the visor crosshair's lines pushed out this many pixels (at 1080 p) as its strike begins, for a weapon of vr_flat_xhair_melee_mass (under vr_flat_xhair_kick_max with the guns' recoil)
QVR_TUNABLE(vr_flat_xhair_melee_mass, "3") // the weapon weight (kg) the kick is for: a heavier one more, by the square root of its weight's share (0.5 .. 2 times)
QVR_TUNABLE(vr_flat_xhair_melee_fist, "0.5") // a bare fist's (or a prop's) blow: this share of the kick
QVR_TUNABLE(vr_flat_xhair_melee_decay, "0.15") // and back in over this (seconds: its time constant; 63% of the way back)
QVR_TUNABLE(vr_agrunt_dazzle, "1") // armed humanoids blinded by a flashlight pointed straight at their face (VR, flat-screen, coop: each player's lamp as his client lit it; QC vr_armedgrunt_dazzle.qc): a dazzle that builds and fades, the off hand raised before the eyes, worse shots; 0 off
QVR_TUNABLE(vr_agrunt_dazzle_cone, "11") // ... degrees off the beam's axis at its eyes it still counts (full within 0.4 of this, none past it)
QVR_TUNABLE(vr_agrunt_dazzle_near, "144") // ... units: full strength this near the lens
QVR_TUNABLE(vr_agrunt_dazzle_range, "464") // ... units: none this far (or past the lamp's own reach), falling off from vr_agrunt_dazzle_near
QVR_TUNABLE(vr_agrunt_dazzle_dark, "0.5") // ... darker places count more: up to this much more in the dark (none where the light on its face is 160 or more)
QVR_TUNABLE(vr_agrunt_dazzle_build, "0.5") // ... seconds a full beam on its eyes takes to dazzle it fully
QVR_TUNABLE(vr_agrunt_dazzle_fade, "1.5") // ... seconds a full dazzle takes to fade once the beam is off its eyes
QVR_TUNABLE(vr_agrunt_dazzle_threshold, "0.35") // ... the dazzle its hand starts coming up at (fully up at full dazzle)
QVR_TUNABLE(vr_agrunt_dazzle_spread, "2.2") // ... its shots' aim error and spread times 1 + this at full dazzle (a two-handed gun held in one hand behind the hand also loses the two-hand spread reduction)
QVR_TUNABLE(vr_agrunt_dazzle_pose, "1") // ... the shielding hand's share at full (0: no pose, the worse aim only)

// Flatscreen > Gamepad (padflat 2026-11-28; FLATPLAY.md "A gamepad"). The menus' cursor on the left stick (vr_menuui.cpp
// menupad: the d-pad keeps stepping the rows, A clicks while it shows; the mouse or a key hides it), and the right stick
// on the holster menu's cursor and the weapon wheel's slots (vr_flatplay.cpp VR_FlatStickCursor).
QVR_TUNABLE(vr_pad_cursor, "1") // a gamepad's left stick moves a cursor in the menus (0: it steps the rows as the d-pad does)
QVR_TUNABLE(vr_pad_cursor_speed, "0.9") // ... its speed at full tilt: window heights a second
QVR_TUNABLE(vr_pad_cursor_accel, "1.5") // ... held at full tilt it speeds up to 1 + this times that over vr_pad_cursor_accel_time
QVR_TUNABLE(vr_pad_cursor_accel_time, "0.6") // ... seconds
QVR_TUNABLE(vr_pad_cursor_curve, "2") // ... the tilt's response: speed times tilt to this power (past the dead zone; 1 linear)
QVR_TUNABLE(vr_pad_cursor_deadzone, "0.2") // ... the stick's dead zone (its tilt, 0 .. 1)
QVR_TUNABLE(vr_pad_holster_cursor_speed, "1.1") // flat play: the right stick on the holster menu's cursor: window heights a second at full tilt
QVR_TUNABLE(vr_pad_wheel_deadzone, "0.5") // flat play: the right stick points at a weapon wheel slot past this tilt (back in the middle the last slot stays)
QVR_TUNABLE(vr_agrunt_dazzle_face_fwd, "8") // ... where the shielding hand's grip goes from its eyes (its kind's own: its rig's head), in the grunt's units (times its arm's length against the grunt's): forward,
QVR_TUNABLE(vr_agrunt_dazzle_face_left, "0.5") // ... to its left,
QVR_TUNABLE(vr_agrunt_dazzle_face_up, "-0.5") // ... and up (the grunt: 11 0.5 21.5 from its origin, as before)
QVR_TUNABLE(vr_agrunt_dazzle_bend, "0.9") // ... that grip within this share of its arm's reach from its shoulder (drawn towards it: a bent arm, its forearm across its face, never held out straight)
QVR_TUNABLE(vr_agrunt_dazzle_elbow, "1") // ... its elbow's way: 0 the arm's usual (down and back), 1 out to its side (its forearm across its eyes)
QVR_TUNABLE(vr_agrunt_dazzle_dual, "1") // ... holding two weapons: 1 it shields with its left one's hand (the weapon still held, pointing up and away; not fired while raised); 0 both weapons stay up
QVR_TUNABLE(vr_agrunt_dazzle_upright, "1") // ... only while its body is upright (his words 2026-12-01; ROUND26.md "dazzleup"): its hand eases down while its head is low in its animation (a crouch, a fall, getting up) or it is knocked down, and back up once it stands; 0 in every pose (before)
QVR_TUNABLE(vr_agrunt_dazzle_upright_lo, "0.7") // ... none at or below this head height (its head over its feet, a share of standing),
QVR_TUNABLE(vr_agrunt_dazzle_upright_hi, "0.85") // ... all of it from this one up (smoothly between)

// Armed Humanoids > Elite (QC vr_attrs.qc; ROUND26.md, "elite"): an elite's factors on the armed humanoids' knobs, its
// gains, who gets one, its dye's pulse (the engine's vr_humlook.cpp; its colour: humlook.txt's "elite" rows)
QVR_TUNABLE(vr_elite_firerate, "3") // an elite's fire rate times this (its pause after an attack divided by it)
QVR_TUNABLE(vr_elite_reaction, "0.25") // ... its reaction time on first seeing you times this
QVR_TUNABLE(vr_elite_accuracy, "3") // ... its accuracy times this (its aim error and spread divided by it)
QVR_TUNABLE(vr_elite_aggression, "1.5") // ... its aggressiveness times this (attacks more readily, presses closer)
QVR_TUNABLE(vr_elite_speed, "1.25") // ... its steps times this (walking, running, strafing)
QVR_TUNABLE(vr_elite_melee, "1.35") // ... its swings and punches this much quicker (wind-up, strike, recovery)
QVR_TUNABLE(vr_elite_pain, "0.35") // ... the share of its pains it takes (the rest shrugged off: no flinch)
QVR_TUNABLE(vr_elite_aimlag, "0") // ... its aim's lag behind a moving target times this (0: where you are now)
QVR_TUNABLE(vr_elite_turn, "1.5") // ... its turning speed times this
QVR_TUNABLE(vr_elite_health, "1.5") // ... its health times this
QVR_TUNABLE(vr_elite_recover, "1.75") // ... it recovers from a stagger this much sooner (a ragdoll's stagger paced: as far in its time, carried less; a parry's or a hit's stagger shorter)
QVR_TUNABLE(vr_elite_getup, "1.75") // ... it gets up from a knockdown this much sooner (its time down divided, its get-up's rise quicker)
QVR_TUNABLE(vr_elite_steady, "1.75") // ... this much harder to make an active ragdoll (every knockdown chance and a thrown body's strike divided by it)
QVR_TUNABLE(vr_elite_reload, "1.5") // ... it reloads its gun this much quicker (its reload time divided by it: the animation, the clip's refill and the sounds in step; every armed kind and gun)
QVR_TUNABLE(vr_elite_spawn_chance, "0.15") // with Elites in Hard and Nightmare (vr_elite_spawn): each armed humanoid the map spawns an elite with this chance
QVR_TUNABLE(vr_elite_arena_wave, "4") // the Survival Arena's waves from this one on may send elites (0: never)
QVR_TUNABLE(vr_elite_arena_chance, "0.2") // ... each armed humanoid in them an elite with this chance
QVR_TUNABLE(vr_elite_pulse, "0.5") // the elite dye's pulse: its dark gold glows this far towards bright gold and back, brighter by as much (0: steady)
QVR_TUNABLE(vr_elite_pulse_hz, "3") // ... this many times a second
// Armed ones firing as ragdolls (vr_agrunt_ragfire, a prototype; QC vr_armedgrunt_ragfire.qc; docs/vr-port/RAGFIRE.md).
QVR_TUNABLE(vr_agrunt_ragfire_guns, "2") // which guns fire while down: 0 the light one-handed ones (shotgun, nailgun, nail pistol, revolver, the grunt's and enforcer's), 1 every ranged gun but the launchers, 2 every ranged gun (ragfire2 night: his "super shotgun, super nailgun, thunderbolt never fired"); never a melee weapon
QVR_TUNABLE(vr_agrunt_ragfire_first, "0.5") // s: its first shot after its knockdown at the soonest: this, plus up to as much again at random (ragfire2 night; was one standing pause, 1-2 s)
QVR_TUNABLE(vr_agrunt_ragfire_reload, "1") // x: an empty gun reloads lying in its standing reload time times this (ragfire2 night: the super shotgun's and launchers' one or two rounds); 0 never while down
QVR_TUNABLE(vr_agrunt_ragfire_cone, "35") // degrees: it fires only while its gun points within this of its target (from the muzzle)
QVR_TUNABLE(vr_agrunt_ragfire_steer, "12") // degrees (ragfire3: 20 -> 12: the drawn gun is aimed better, test 248 its median at the shots 13.5 -> 7-9 deg): its shot turned from the gun's drawn line towards its target by at most this (the gun itself is aimed by its arm and wrist: vr_agrunt_ragfire_wrist)
QVR_TUNABLE(vr_agrunt_ragfire_corr, "1") // ragfirespring: per s: its aim's correction (the drawn gun's steady miss taken back by aiming past) learns this fast, only while its gun is near its target and still (it was 3, always: it wound up while its arm swung round and drove it past); 0: none
QVR_TUNABLE(vr_agrunt_ragfire_rate, "1") // x: its gun fires at its standing rate (the weapon's own: shots, bursts, pauses) times this while it lies (ragrate; 0.75: a bit slower than standing)
QVR_TUNABLE(vr_agrunt_ragfire_error, "5") // degrees: each shot's aim off at random by up to this, on top of its gun's spread
QVR_TUNABLE(vr_agrunt_ragfire_aim, "0.8") // its gun arm's reach towards its target (0..1, the active ragdoll's arm strength; 0: no reach, it fires only when its gun happens to point near)
QVR_TUNABLE(vr_agrunt_ragfire_held, "1") // 1: it fires held in your hands too (grab its gun to take it); 0 not while held
QVR_TUNABLE(vr_agrunt_ragfire_wrist, "1") // 1: its gun hand's wrist turns the gun onto its target too, at the arm's strength (ragfire2; the rigs with a hand bone); 0 the arm's reach alone (before)
QVR_TUNABLE(vr_agrunt_ragfire_torso, "0.7") // its torso's strength turning it towards its target while it aims lying (0..1; ragfire3: on its back a crunch, its chest off the floor; on its side a twist; on its front an arch); 0 none
QVR_TUNABLE(vr_agrunt_ragfire_lift, "40") // degrees: ... its torso bends or twists towards its target by at most this (shared over its spine's bones; their ranges clamp it)
QVR_TUNABLE(vr_raggoals_gun_time, "0.5") // s: the gun goal's time (its hand and line on their min-jerk path to you)
QVR_TUNABLE(vr_raggoals_gun_clear_up, "0.7") // its barrel lying through its own hips as it aims: its hand led up off them by this share of its arm's way to you, until it is clear
QVR_TUNABLE(vr_raggoals_gun_clear_side, "0.7") // ... and out to its gun's side by this
QVR_TUNABLE(vr_raggoals_gun_clear_most, "2.5") // ... and up to this many times both while the barrel stays in them
QVR_TUNABLE(vr_raggoals_gun_solid_weight, "2") // gunclear: ... and weighs this many times vr_knockdown_gun_weight while its body pushes it (weightless, the push hardly moved its arm)
QVR_TUNABLE(vr_raggoals_gun_plan, "20") // gunclear: a downed gunner's arm planned round its own body (vr_ragclear.cpp): this many fresh poses of it looked at a frame, beside those about the one kept; 0 its arm straight at you, as before
QVR_TUNABLE(vr_raggoals_gun_plan_follow, "2.5") // gunclear: Hz: its arm led to the pose planned as a critically damped spring this fast
QVR_TUNABLE(vr_raggoals_gun_plan_swing, "0.2") // the cost of each radian its gun arm has to swing to a pose
QVR_TUNABLE(vr_raggoals_gun_plan_via, "1") // 0..1: its arm held back by its own body this much, a way round is looked for (2: never)
QVR_TUNABLE(vr_raggoals_gun_plan_turn, "130") // gunclear: deg: no pose of its arm points its gun at you clear of its body: its whole body swivels on the floor up to this far, and rolls, to where one does; 0 it doesn't
QVR_TUNABLE(vr_raggoals_gun_lift, "0") // m: the gun goal's hand this far above its shoulder's line to you (his "a bit above shoulder length"; ragfire3: 0.15 -> 0: the lift tilts the arm, and so the gun, up past what the wrist takes back; test 248 gun aim median/90% 23/87 -> 10/53 deg)
QVR_TUNABLE(vr_raggoals_torso_time, "0.8") // s: the torso goal's time
QVR_TUNABLE(vr_raggoals_torso_angle, "50") // degrees: the torso goal's most bend and twist towards you (lying; its joints' ranges clamp it)
QVR_TUNABLE(vr_raggoals_head_time, "0.1") // s: the head goal's time (continuous: it follows you)
QVR_TUNABLE(vr_raggoals_gravity, "0.85") // 0..1: the torso's and head's goals' share of the weight below each of their joints they carry (times its strength; capped at the joint's motor cap)
QVR_TUNABLE(vr_raggoals_drive, "2.5") // the aim's goals' springs' rate and motor caps times this (ragfire2's aimed arm's 2)
QVR_TUNABLE(vr_raggoals_gun_gravity, "1") // 0..1: the gun goal's share of the weight below its joints carried (delirium's oppose_gravity; vr_raggoals_gravity is the torso's and head's). ragfirespring: 0.35 -> 1, with Downed Aim Damping: the arm no longer sags and springs back (test 264: overshoot 15 -> 3 deg); carried before that damping, it overshot
QVR_TUNABLE(vr_raggoals_gun_motor, "0.3") // 0..1: the gun goal's joints' motors driven along its path and towards their targets at this share; 0 they brake (speed 0, the springs alone pull: the old drives' arm). The torso's and head's are driven fully
QVR_TUNABLE(vr_raggoals_gun_damping, "1.2") // ragfirespring: the gun goal's joints' damping ratio as the arm feels it (1 critical: no overshoot), the weight below each joint counted (Box3D's springs damp by their two bodies alone: the arm swung past its aim and bounced); 0: the joints' own, as before
QVR_TUNABLE(vr_raggoals_gun_follow, "1.2") // ragfirespring: Hz: the gun goal's target follows the way to its target as a critically damped spring this fast (you moving or jumping round it eased, no yank); 0: as it is, as before
QVR_TUNABLE(vr_raggoals_torso_motor, "1") // ragfirespring: 0..1: the aim's torso goal's joints' motors driven along its path at this share; 0 they brake (its springs alone lift and turn it). Measured: 0 steadies the chest most (before the felt damping it rocked at about 1.5 Hz under the arm), but it lifts less and its face aims worse on its back (test 237: 50 deg off, its check 45); with Downed Aim Damping, 1 (as before) is nearly as steady (test 264)
QVR_TUNABLE(vr_raggoals_roll, "2.85") // rad/s: lying, aiming at you on its off-hand side, it rolls onto its side to face you (its gun arm on top) at most this fast (ragfire2 night, vr_ragactive.cpp aimRoll); 0 never
QVR_TUNABLE(vr_raggoals_roll_gain, "3") // per s: ... its roll speed this times the angle left (rad), up to vr_raggoals_roll
QVR_TUNABLE(vr_raggoals_pivot, "2.85") // rad/s: lying with you at its head or feet, it swivels on the floor to put you out to its side at most this fast (ragfire4, vr_ragactive.cpp aimPivot); 0 never
QVR_TUNABLE(vr_raggoals_gun_cone, "10") // degrees: the gun goal's arm kept this far inside its shoulder's cone (ragfire2 night: asked past it the arm fought the limit, short and shaking; its wrist and the shot's turn take the rest)
QVR_TUNABLE(vr_raggoals_overlap, "0") // test aid (test 239): 1 adds overlapping goals (a lower-priority head goal looking away, an equal-priority torso goal turned away); they must not drive
QVR_TUNABLE(vr_agrunt_ragfire_head, "0.8") // its neck's and head's strength turning to look at its target while it aims lying (0..1, within their ranges; ragfire3); 0 none
QVR_TUNABLE(vr_elite_glow, "0.45") // the elite marker: a soft gold glow round an elite's outline and on its armour, unlit (seen in the dark); its strength (0: none). It pulses with the dye (vr_elite_pulse)
QVR_TUNABLE(vr_elite_trim, "1") // an elite's armour plates drawn with a gold trim round their edges (make_agarmor.py's elite skins; the faces keep the tier's colour). 0: the tier's own trim
QVR_TUNABLE(vr_elite_glow_fill, "0.1") // ... and this share of it over the whole body facing you, not its armour's plates (0: the outline alone)
QVR_TUNABLE(vr_elite_glow_on, "1") // the elite marker on (0: off, its strength kept)
QVR_TUNABLE(vr_elite_glow_r, "1") // ... its colour: red,
QVR_TUNABLE(vr_elite_glow_g, "0.72") // ... green,
QVR_TUNABLE(vr_elite_glow_b, "0.25") // ... blue (gold)
QVR_TUNABLE(vr_elite_glow_width, "0.25") // ... its rim's width: 1 as made (fresnel squared), wider over 1, a thinner outline under (0.25 .. 4)
QVR_TUNABLE(vr_elite_glow_light_adapt, "0.8") // ... weaker in the dark: 0 as strong in any light, 1 fully by the light the elite is lit with (the light the model is drawn in, its dynamic lights too)
QVR_TUNABLE(vr_elite_glow_light_ref, "0.5") // ... the light (1: a lightmap's full 128) from which the marker is at full strength; darker, weaker by its share
QVR_TUNABLE(vr_elite_glow_light_floor, "0.2") // ... but never under this share of its strength (still read in the dark)
QVR_TUNABLE(vr_elite_death_fade, "1.5") // a dead elite's marker glow and dye pulse ease out over this many seconds, then stay off (its dye and gold trim stay; 0: off at once)
// HUD and Menus > Player Markers
QVR_TUNABLE(vr_coop_markers_size, "1") // the player markers' size (vr_coop_markers): their text and arrows times this
QVR_TUNABLE(vr_coop_markers_vr_cone, "28") // in a headset: degrees off the head's forward a player counts as in view; the edge arrows stand this far out
QVR_TUNABLE(vr_coop_markers_vr_dist, "2.5") // in a headset: a marker drawn at most this many metres away (over the scene, never in a wall: farther players' nearer, as large on screen)
QVR_TUNABLE(vr_coop_markers_sendhz, "10") // the server: the other players' places sent each client this many times a second (QVR_SVC_PLAYERPOS; never in deathmatch)
// Body > Lying Down Roll (vr_prone_roll, vr_proneroll.cpp; ROUND26.md, "proneroll")
QVR_TUNABLE(vr_prone_roll_time, "0.35") // lying down in a headset: seconds the body's roll takes to follow the head and hands at full confidence (63%; slower as it is less sure)
QVR_TUNABLE(vr_prone_roll_hyst, "12") // degrees: the side (belly, a side, the back: 45 off each) and the pouch switch this far past their line, so neither flickers
QVR_TUNABLE(vr_prone_roll_pouch, "55") // degrees off belly down from which the ammo pouch can be reached lying down (belly down it is under the belly)
QVR_TUNABLE(vr_prone_roll_hands, "0.5") // how much the hands count in reading the roll (the arms reach out of the belly's side), against the head's 2
QVR_TUNABLE(vr_prone_roll_min_sure, "0.2") // under this confidence (0 .. 1) the roll holds where it is
QVR_TUNABLE(vr_prone_roll_yaw, "1") // share of the body's length read from the head that turns the drawn body lying down (on a side or the back the face looks across it)
// Body > Lying on the Back (lieback, vr_hull.cpp proneBackRiseEye; ROUND26.md, "lieback")
QVR_TUNABLE(vr_prone_back_rise_eye, "26") // lying on the back in a headset: your eyes rise this many units over your feet before you get up (a raised head and shoulders, looking at your legs, still lies; about sitting up straight; never under vr_prone_eye's rise; 0: off, the usual rise)
QVR_TUNABLE(vr_prone_back_pitch, "55") // degrees: lying down, your head looking up past this (at the ceiling) says you lie on your back
QVR_TUNABLE(vr_prone_back_clear_pitch, "70") // degrees: lying down, your head looking down past this (your face to the floor: rolled onto the belly) says you no longer lie on your back
QVR_TUNABLE(vr_prone_back_settle, "0.5") // seconds lying down before the back's higher rise holds
// (liedown2, vr_avatar_pitch.cpp updateBodyPitch; ROUND26.md, "liedown2")
QVR_TUNABLE(vr_prone_back_hip_floor, "3.5") // units the hips (the pelvis joint) rest over the floor lying on the back in a headset: the trunk lies flat or rises from them as a sit-up (vr_prone_hip_floor's, belly down)
QVR_TUNABLE(vr_prone_back_neck, "0.15") // metres (the body's) of neck and upper back that bend lying on the back in a headset: a head nodded to the chest lifts the trunk less (liedown3)
// The arm-swing sprint (vr_armrun, vr_armrun.cpp): its speeds, ramps and what counts as swinging the arms as in running.
// His values (armsprint3: his tunables.cfg of 2026-12-03, note vrtesthall_2026-12-03_00-50-25 "feels better now. I tweaked
// some values"); vr_armrun_leniency scales the thresholds (minspeed .. grace) all at once.
QVR_TUNABLE(vr_armrun_base, "0.3") // the moving stick's top speed without swinging: 0 the walk, 1 the run, between them in between
QVR_TUNABLE(vr_armrun_sprint, "1") // the top speed swinging (the sprint): 0 the walk, 1 the run (cl_forwardspeed times cl_movespeedkey, at most sv_maxspeed)
QVR_TUNABLE(vr_armrun_rampup, "0.3") // seconds from the base speed to the sprint once the swinging is seen
QVR_TUNABLE(vr_armrun_rampdown, "0.6") // seconds from the sprint back to the base speed once it stops
QVR_TUNABLE(vr_armrun_minspeed, "0.25") // a pump's least top speed (m/s, the hands against each other along the swing's line, a hand's share) to count
QVR_TUNABLE(vr_armrun_minamp, "0.55") // a pump's least travel along the swing's line (m) to count
QVR_TUNABLE(vr_armrun_minhz, "0.3") // the slowest swinging that counts (whole swings, there and back, a second)
QVR_TUNABLE(vr_armrun_maxhz, "8") // the fastest
QVR_TUNABLE(vr_armrun_alt, "0.55") // how much in turn the hands must move (0..1: the opposite motion's share of both hands' motion; 1 exactly in turn, 0.5 one hand alone, 0 together)
QVR_TUNABLE(vr_armrun_axis, "0.35") // the least share of a pump's motion along the swing's line (forward-back, up-down or slanted between; not circling or across)
QVR_TUNABLE(vr_armrun_swings, "1") // the pumps (half swings of both hands in turn) in a row before it counts as running
QVR_TUNABLE(vr_armrun_grace, "0.6") // seconds after the last good pump that the swinging still counts, never less than the slowest pump's (half a swing at vr_armrun_minhz); then it eases back
// aihear (his VR notes 2026-11-30: enemies not reacting to gunfire in their room, nor to allies seen hit or alerted; STEALTH.md).
QVR_TUNABLE(vr_stealth_ambush_hear, "600") // units: a shot of yours in line with a monster placed in ambush (the same room, clear air) and within this turns it to look (Alert at you: it turns, never leaves its post, and wakes only on seeing you, Quake's ambush); within 120 (Quake's near range) and in sight it wakes at once, as in Quake. Round a corner or farther: deaf. 0: ambushers deaf to every noise
// hearing (his words 2026-12-03, words_1203flat item 4: gunfire at e1m1's bridge alerted most of the map; STEALTH.md "Noise")
QVR_TUNABLE(vr_stealth_noise_corners, "1") // a noise heard round a corner travels the way round it: blocked from a monster's ear but in line with a place in clear air that sees the ear, its reach is times vr_stealth_noise_wall along that way; no such way: times vr_stealth_noise_rooms (0: as before, any blocked line in the map's sight lists heard at vr_stealth_noise_wall)
QVR_TUNABLE(vr_stealth_noise_rooms, "0.3") // a noise's reach times this to a monster neither in line nor round one corner but in the map's sight lists (two corners or more: the rooms beyond); walls the lists say are solid stay vr_stealth_noise_solid
QVR_TUNABLE(vr_stealth_share_hops, "1") // how far the news of you passes on: a monster that saw, heard or was hurt by you tells its allies nearby (1 hop), who tell no one more until they see you themselves; 2: one ally more; 0: no limit (each one told tells the next, as before)
QVR_TUNABLE(vr_stealth_share_fight, "1") // an Idle or Alert monster that sees an ally fighting you (Hostile at a player: hit, shooting, chasing) within vr_stealth_share_view, in front of it and in line, joins it (Hostile at you), not only at the moment the ally turned; ambushers excepted (0: only that moment)
// Movement > Wall Jumps (vr_walljump; his ask 2026-12-01, words_1201flat3 item 1; vr_walljump.hpp)
QVR_TUNABLE(vr_walljump_window, "0.2") // seconds: a jump pressed in the air and a wall met at most this far apart, either way (pressed just before he reaches it, or just after he left it)
QVR_TUNABLE(vr_walljump_reach, "10") // units: a wall this near his box (along his way, the stick's, or back at the wall just met) counts as met
QVR_TUNABLE(vr_walljump_cooldown, "0.3") // seconds after a wall jump before the next can go
QVR_TUNABLE(vr_walljump_max, "3") // wall jumps in one airtime at most (the ground gives them back)
QVR_TUNABLE(vr_walljump_same_wall, "30") // degrees: a wall facing within this of the last one jumped off is the same wall, and gives no second jump that airtime (0: no such rule)
QVR_TUNABLE(vr_walljump_restitution, "0.8") // the bounce: his way into the wall turned out times this (1: the angle out is the angle in, a mirror's; less: out flatter along the wall)
QVR_TUNABLE(vr_walljump_keep, "0.9") // the share of his speed along the floor the wall jump keeps
QVR_TUNABLE(vr_walljump_min_speed, "125") // units/s along the floor after a wall jump at least (a jump off a wall from a standstill)
QVR_TUNABLE(vr_walljump_max_speed, "400") // units/s along the floor after a wall jump at most
QVR_TUNABLE(vr_walljump_bank, "1") // the bounce's weight in the way out (the stick's and the view's are added to it)
QVR_TUNABLE(vr_walljump_wish, "0.35") // the stick's way's weight in the way out
QVR_TUNABLE(vr_walljump_look, "0.1") // the camera yaw's weight in the way out (a very little)
QVR_TUNABLE(vr_walljump_min_out, "0.35") // the way out's share off the wall at least (0: may run along it, 1: straight out)
QVR_TUNABLE(vr_walljump_out_speed, "150") // units/s straight off the wall a wall jump gives at least (walljump3, his words 2026-12-02: "jumping upright into a wall without horizontal momentum should still push the player away from it"; 0: no such rule)
QVR_TUNABLE(vr_walljump_ledge, "16") // units: a wall counts only where it rises at least this far over his box's top; a lower one is a ledge to climb, not a wall to jump off (walljump3: no wall jump as he mantles or climbs out of water; 0: any wall)
QVR_TUNABLE(vr_walljump_grace, "0.5") // seconds: no wall jump this soon after swimming, a water jump out, a mantle or a hold (a ledge, a ladder, a rope) (walljump3)
QVR_TUNABLE(vr_walljump_up, "280") // units/s up a wall jump gives (or what he rises at already, if faster); a jump off the ground is 270
QVR_TUNABLE(vr_walljump_stamina, "15") // stamina a wall jump costs (the melee's pool; a one-handed shove's 15); short of it, no wall jump
QVR_TUNABLE(vr_walljump_grunt, "1") // the jump's grunt again, this loud (0: none)
QVR_TUNABLE(vr_walljump_volume, "0.8") // the foot's knock on the wall (by what it is made of), this loud (0: none)
QVR_TUNABLE(vr_walljump_leg_time, "0.4") // seconds: the drawn foot's kick off the wall, out to it and back
QVR_TUNABLE(vr_walljump_leg_out, "0.1") // the share of that time the foot takes out to the wall (the rest: back down); walljumpdust: 0.3 -> 0.1, the foot meets the wall while he is still by it (0.12 s out, he had flown 20-30 units off it)
QVR_TUNABLE(vr_walljump_leg_height, "0.45") // where the foot meets the wall: this share of the leg's length under the hip
QVR_TUNABLE(vr_walljump_leg_reach, "0.95") // the leg's reach to the wall at most, a share of its length (the foot stops short of a farther wall)
QVR_TUNABLE(vr_walljump_leg_stretch, "1.35") // walljumpdust: a wall past that reach, the kicking leg's thigh and shin lengthen up to this many times to plant the foot on it (a kick pressed just after leaving the wall); 1: none
QVR_TUNABLE(vr_walljump_leg_gap, "1.5") // units: the kicking foot's sole stays this far off the wall (a line from the hip to the wall: the foot plants on it, never through it; walljump3)
QVR_TUNABLE(vr_walljump_entities, "1") // 1: wall jumps also off big solid entities: live players and monsters, solid poles, props past the two below (sysprefs2, part A Loco 11); 0: off the world and brush models only
QVR_TUNABLE(vr_walljump_prop_mass, "15") // kg: a prop (a crate, a barrel) this heavy at least is a wall to jump off (vr_walljump_entities; vr_flat_grab_drag_mass's 15: the dragged kind)
QVR_TUNABLE(vr_walljump_prop_size, "24") // units: ... and its box at least this high and this wide each way
QVR_TUNABLE(vr_walljump_prop_ledge, "8") // units: a prop counts as a wall where its top is at least this far over his feet (impacts, his words 2026-12-04: "I don't seem to be able to wall jump off of crates at all"; the world's Wall Over Head rule made every crate a ledge); 128: only one far taller than him
QVR_TUNABLE(vr_walljump_enemy_shove, "1") // a wall jump off a live monster shoves it as a one-handed shove does, times this (impacts, his words: "slightly pushed back or slightly staggered ... the same effect as a one-handed shove"); 0: none
QVR_TUNABLE(vr_walljump_enemy_react, "1") // wallreact (his words 2026-12-04: "You should always have a reaction on the enemy ... some wall jumps of enemies absolutely do nothing"): 1: every wall jump off a live monster gets a reaction (its pain animation, else a steady stagger, else a short shove back) and finds the monster by his box when the line at his waist passes over it; 0: the shove alone, the waist line only (before)
QVR_TUNABLE(vr_walljump_prop_push, "1") // wallreact (his words: "Wall jumping of props like crates should also impart some force on the crates ... a few wall jumps should result in them toppling"): a wall jump off a prop pushes it at the foot's point along the kick, times this (his weight against its: a heavy one barely moves); 0: none (before)
QVR_TUNABLE(vr_walljump_dust_count, "8") // walljumpdust (his words 2026-12-04: "a small puff of dust when walljumping ... where the foot hits the wall"): the puff's motes (the host's: it sends them); 0: none
QVR_TUNABLE(vr_walljump_dust_size, "1") // the puff's motes' size and how far round the foot they start, times this
QVR_TUNABLE(vr_walljump_dust_speed, "28") // units/s: the puff's drift out of the wall (along its facing), slowing and settling
QVR_TUNABLE(vr_walljump_dust_life, "0.7") // s: the puff's motes last about this long, fading
QVR_TUNABLE(vr_agrunt_ragfire_overlap, "1") // units: lying and aiming, its gun may go this deep into its own body's surface (never its middle line): more ways to point at you; 0 none at all
QVR_TUNABLE(vr_agrunt_ragfire_graze, "3") // x: ... its shot may graze its own body this many times as deep as that
QVR_TUNABLE(vr_agrunt_ragfire_time, "1.12") // x: an armed humanoid with a revolver or a nail pistol stays down this much longer than the knockdown's own time (groundshots: its second shot); 1 as others
QVR_TUNABLE(vr_agrunt_ragfire_pistol, "1.15") // x: ... and one with a revolver or a nail pistol fires this much faster lying, its first shot as much sooner; 1 as other guns
QVR_TUNABLE(vr_agrunt_ragfire_downmax, "12") // s: an armed humanoid down this long (since it fell) stops firing and gets up, its get-up forced whatever kept it down (its knockdown think lost; ghostgun); a hand holding it excepted; 0 no limit
QVR_TUNABLE(vr_grass_bend, "1") // grass (vr_grass.cpp): how far a thing in the grass bends the blades round it (radians of bend at its middle, before vr_grass_bend_max)
QVR_TUNABLE(vr_grass_bend_max, "150") // degrees any part of a blade turns at most (pushed, it leans from the root and curves on up); 88 and more: it can lie on the floor, never into it
QVR_TUNABLE(vr_grass_bend_player, "8") // units: the bend round your own feet (full inside half of it)
QVR_TUNABLE(vr_grass_bend_monster, "1.25") // monsters, other players and items lying in the grass: their bend's reach, times their size's (8 units past their box, 14..44)
QVR_TUNABLE(vr_grass_bend_prop, "1.25") // physics props, corpses and ragdoll limbs: their bend's reach, times their size's
QVR_TUNABLE(vr_grass_bend_projectile, "20") // units: a rocket, grenade, nail or other shot low over the grass bends this far round it
QVR_TUNABLE(vr_grass_recover, "1.2") // s: the grass something walked through takes to stand up again (its wake)
QVR_TUNABLE(vr_grass_spring, "0.1") // springiness standing up again after a wake or a blast: the overshoot's share (0: eases back, 1: wobbles past upright)
QVR_TUNABLE(vr_grass_bend_root, "0.75") // the push's share at a blade's root: it leans over from the ground, the rest curving on up to the tip (0: only the tip droops)
QVR_TUNABLE(vr_grass_crush, "75") // degrees from upright a blade lies under something on it (you, a monster, a crate, a body), splayed out of its tuft (0: no crush; at most 88)
QVR_TUNABLE(vr_grass_crush_radius, "1") // what a body crushes under it, times its half width (you: 16 units), with a falloff at its edge
QVR_TUNABLE(vr_grass_foot, "5") // units: the crush under each foot of a walker (you, monsters: two feet, a dog four; times its size over a player's, and vr_grass_crush_radius)
QVR_TUNABLE(vr_grass_body, "0") // units: crouched or lying, your body's crush on the grass: circles this big under you, a row of them back from your head lying flat (times vr_grass_crush_radius)
QVR_TUNABLE(vr_grass_slide_width, "28") // grassslide (his words 2026-12-07: "make player slides crush grass"): units: sliding (flatscreen play's slide, a headset's vr_slide), the band your body crushes along the slide's way, across (times vr_grass_crush_radius); 0: the crouched body's crush as before
QVR_TUNABLE(vr_grass_slide_length, "48") // units: the body's length on the grass along the slide (legs ahead, the trunk behind: 0.6 of it ahead of your feet, 0.4 behind)
QVR_TUNABLE(vr_grass_slide_crush, "1") // the slide's crush, 0..1 (1: as flat as under a foot)
QVR_TUNABLE(vr_grass_slide_recover, "3") // seconds the slide's trail takes to spring back once you are past (vr_grass_recover is a foot's: 1.2): the path stays flattened behind you
QVR_TUNABLE(vr_grass_hand_radius, "4") // grasshands (his words 2026-12-05: "it should be possible to disturb the blades of grass with your hands"): units: an empty hand's bend round it in the grass (full inside half of it); 0: hands bend nothing
QVR_TUNABLE(vr_grass_hand_held, "1") // what a hand holds (a weapon, a prop, a torch): its bend round its length, times its thickness (plus 2 units); 0: only the hand
QVR_TUNABLE(vr_grass_hand_push, "1") // a hand's (and what it holds) push on the blades, times a body's (weaker toward the tips: a hand near the top of the blades only brushes them)
QVR_TUNABLE(vr_grass_hand_crush, "0.5") // 0..1: a hand (or what it holds) pressed down to the floor crushes the blades under it this much (none from halfway up the shortest blade)
QVR_TUNABLE(vr_grass_hand_wake, "1") // s: the blades a moving hand went through take this long to stand up again (its wake)
QVR_TUNABLE(vr_grass_blast, "0.4") // a blast's push on the grass, times its own (rockets, grenades: its strength)
QVR_TUNABLE(vr_grass_blast_radius, "1") // a blast's ring of flattened grass, times its own radius
QVR_TUNABLE(vr_grass_blast_time, "0.2") // s: the grass springs back in this time after a blast passes
QVR_TUNABLE(vr_grass_gust, "1") // the wind's gusts' speed, times (vr_grass_wind: their strength)
QVR_TUNABLE(vr_grass_blade_width, "4.75") // units: a blade's width at its widest (each 0.75..1.25 times; pointed tip)
QVR_TUNABLE(vr_grass_blade_min, "8") // units: the shortest tuft's height (vr_grass_height scales both)
QVR_TUNABLE(vr_grass_blade_max, "24") // units: the tallest tuft's height (most are short; each blade 0.6..1 of its tuft's)
QVR_TUNABLE(vr_grass_lean, "1.35") // how far the blades splay out of their tuft and droop, times
QVR_TUNABLE(vr_grass_clump, "7") // blades a tuft has on average (0.6..1.4 times; kelp under half)
QVR_TUNABLE(vr_grass_spacing, "12") // units between tufts on average at vr_grass_density 1 (density: tufts per area)
QVR_TUNABLE(vr_grass_thin_start, "450") // units: past this from the eye the grass thins out blade by blade (each shrinks into the ground on its own, the same ones every time) and the blades left are wider, up to Grass Distance
QVR_TUNABLE(vr_grass_thin_power, "1.5") // how fast it thins past vr_grass_thin_start: the share of the blades left is (start / distance) to this power (0: never)
QVR_TUNABLE(vr_grass_thin_wide, "2.5") // the far blades widened up to this many times, to cover the ground as the near ones do (1: as wide as near)
QVR_TUNABLE(vr_grass_bare, "0.2") // bare patches between the tufts: the share of the floor left bare (0: tufts everywhere)
QVR_TUNABLE(vr_grass_desat, "0") // colour: the blades' colour washed out toward grey by this share (after the floor's own colour is mixed in)
QVR_TUNABLE(vr_grass_bright, "1") // colour: the blades' brightness, times (lit by the floor's lightmap and dynamic lights)
QVR_TUNABLE(vr_grass_tip, "1.5") // colour: a blade's tip this bright, times its middle's
QVR_TUNABLE(vr_grass_root, "0.2") // colour: a blade's root this bright, times its middle's (dark roots)
QVR_TUNABLE(vr_grass_floor_mix, "0.75") // colour: the floor's own colour under the tuft mixed in by this share (the rest: the olive, khaki and straw palette)
QVR_TUNABLE(vr_grass_mottle, "0.3") // texture: each texel's brightness varies by this much (the blocky dithered look)
QVR_TUNABLE(vr_grass_speckle, "0.1") // texture: the share of texels that are dark specks
QVR_TUNABLE(vr_grass_grout_density, "0.005") // grout weeds (grassgrout): the share of a tiled floor's grout-line texels a weed roots on (per unit of line; Grout Weeds Normal, before clusters and bare runs)
QVR_TUNABLE(vr_grass_grout_height, "20") // units: the tallest grout weed's height (each 0.45..1 of it; vr_grass_height scales it too)
QVR_TUNABLE(vr_grass_grout_width, "1.3") // units: a grout weed's blade width at its widest (thinner than turf's)
QVR_TUNABLE(vr_grass_grout_band, "0.275") // the height band counted as grout: 0 the deepest .. 1 the surface (the relief's lowest band, or lines that much darker than across them)
QVR_TUNABLE(vr_grass_grout_cross, "3") // weeds near where grout lines cross, times (more at the corners of tiles)
QVR_TUNABLE(vr_grass_grout_auto, "0.55") // a texture's grout grid score (0..1: long straight lines both ways) from which it grows grout weeds unmarked (above 1: only marked ones)
QVR_TUNABLE(vr_grass_cover, "1") // grassunder: the room a blade needs over it, times its height: one whose line up that far meets the world's geometry or a static brush model's (a hut's floor, a bridge) is not grown (0: grass under them, as before)
QVR_TUNABLE(vr_grass_cover_lean, "0.25") // grassunder: that line's top this far out the way the blade splays, times its height (a blade that would poke through a wall beside it is not grown)
QVR_TUNABLE(vr_grass_texel, "0.4") // units: a blade texture's texel (bigger: chunkier pixels; 0 smooth)
QVR_TUNABLE(vr_grass_burn_blast, "72") // units: the circle of grass a rocket's or grenade's explosion burns (smaller the higher over the floor it was; 0 none)
QVR_TUNABLE(vr_grass_burn_flame, "14") // units: the circle a flame on the floor burns (a burning body's, a fireball's; times its size; 0 none)
QVR_TUNABLE(vr_grass_burn_spread, "130") // units a second: how fast the fire's front crosses a burnt circle of grass from its middle, each cell catching as it comes (0: all of it at once); burnall: also from strand to strand of the hanging moss and, at 0.45 of it, across a cobweb (vr_burnfx.hpp fireSpeed, WEB_SPEED)
QVR_TUNABLE(vr_grass_burn_time, "3.2") // seconds a cell of grass is alight once the front reaches it: its blades catch and burn down each at its own moment in the first half, their embers die in the rest; burnall: a strand of hanging moss the same, a cobweb's thread 0.2 of it (vr_burnfx.hpp fireTime, WEB_TIME)
QVR_TUNABLE(vr_grass_burn_lava, "24") // units: grass this near a lava pool's edge is burnt (0 none)
QVR_TUNABLE(vr_grass_burn_height, "0.4") // a fully burnt blade's height, times its own
QVR_TUNABLE(vr_grass_burn_dark, "1") // how scorched and charred burnt grass looks (0: its own colour)
QVR_TUNABLE(vr_grass_burn_lean, "50") // degrees: burnt grass pressed down this much more
QVR_TUNABLE(vr_grass_burn_still, "0.85") // the share of the wind and bending burnt grass loses (1: none moves it)
QVR_TUNABLE(vr_grass_burn_regrow, "0") // s: burnt grass grows back fully in this time (0: never; lava edges never)
QVR_TUNABLE(vr_grass_shadow_radius, "160") // units: the grass within this of a light casts its shadow (vr_grass_shadows: the flashlight, or every shadowed dynamic light)
QVR_TUNABLE(vr_grass_shadow_fraction, "1") // the share of those blades that cast it (1: all; 0.5: every second one; cheaper)
QVR_TUNABLE(vr_grass_shadow_lights, "4") // grassshade2: Grass Shadows All lights: the most lights besides the flashlight a frame whose shadows get the grass, the nearest you (0: the flashlight only)
QVR_TUNABLE(vr_grass_contact, "0.5") // grassshade: contact shading, the floor and the blades' bases darkened where grass is dense (0: off; 1: full; a cheap fake beside vr_grass_shadows)
QVR_TUNABLE(vr_grass_cut, "1") // grasscut (his words 2026-12-05: "Cutting the moss is really cool ... Could we do something similar for grass"; vr_grasscut.cpp): a held blade swept fast through grass cuts the blades it crosses (1 on)
QVR_TUNABLE(vr_grass_cut_speed, "80") // units/s: a blade moving slower than this bends the grass; faster, it cuts it
QVR_TUNABLE(vr_grass_cut_min, "3") // units: the shortest stub a cut leaves over the floor (a blade swept along the floor)
QVR_TUNABLE(vr_grass_cut_clippings, "48") // the most cut clippings falling or lying at once (0: none fall)
QVR_TUNABLE(vr_grass_cut_clip_life, "5") // s: a clipping lies on the floor this long, then shrinks away
QVR_TUNABLE(vr_grass_cut_regrow, "0") // s: cut grass grows back to its height in this time (0: never)
QVR_TUNABLE(vr_grass_cut_flat, "1") // flat screen: a blade's swing (axe, knife...) cuts the grass under its path in front of you (0: only where the blade goes through the blades)
QVR_TUNABLE(vr_grass_cut_flat_height, "5") // units: the flat screen swing's cut, its stub's height over the floor (where the blade passes over the grass)
QVR_TUNABLE(vr_grass_cut_shot, "1") // cutburn: the share of the grass cells a shot's path goes through low enough that it nicks (cut to the path's height; 0: shots cut no grass)
QVR_TUNABLE(vr_grass_cut_sound, "0.6") // a cut's soft swish, times (0: silent; times the grass sounds' volume)
QVR_TUNABLE(vr_grass_sound_volume, "1") // grasssound (his words 2026-12-05: "subtle sounds when crushing grass and moving through it"; vr_grasssound.cpp): every grass sound, times this (vr_grass_sound 0: none)
QVR_TUNABLE(vr_grass_sound_player, "1") // your feet and body moving through grass rustle (0: not)
QVR_TUNABLE(vr_grass_sound_hands, "1") // your hands brushing through the blades rustle (0: not)
QVR_TUNABLE(vr_grass_sound_others, "1") // monsters, other players, props and bodies moving through grass rustle (0: not)
QVR_TUNABLE(vr_grass_sound_crush, "1") // something landing on grass, or you lying down on it: a soft crush (0: none)
QVR_TUNABLE(vr_grass_sound_walk_vol, "0.05") // a rustle's volume at the walking speed or slower (times how much grass is there)
QVR_TUNABLE(vr_grass_sound_run_vol, "0.18") // ... at the running speed or faster (your steps at a run: about 0.3)
QVR_TUNABLE(vr_grass_sound_walk_speed, "60") // units/s: this slow or slower, the walking volume
QVR_TUNABLE(vr_grass_sound_run_speed, "320") // units/s: this fast or faster, the running volume
QVR_TUNABLE(vr_grass_sound_min_speed, "30") // units/s: anything slower through the grass is silent (standing, shifting your weight)
QVR_TUNABLE(vr_grass_sound_stride, "44") // units moved through grass for one rustle (a step's length; a big monster's, times its size)
QVR_TUNABLE(vr_grass_sound_gap, "0.15") // s: one thing rustles at most this often
QVR_TUNABLE(vr_grass_sound_max, "4") // at most this many grass sounds at once (the nearest kept)
QVR_TUNABLE(vr_grass_sound_hand_vol, "0.18") // a hand's rustle at its full speed (times how much grass is there)
QVR_TUNABLE(vr_grass_sound_hand_speed, "10") // units/s: a hand slower than this through the blades is silent; at four times this, full
QVR_TUNABLE(vr_grass_sound_hand_stride, "10") // units a hand moves through the blades for one rustle
QVR_TUNABLE(vr_grass_sound_slow_time, "0.1") // s: a thing's speed through the grass is followed over this long before it is held against its slowest speed (grassflake: one frame reading slow, a hand's speed between two poses on an uneven frame, started the stride again and dropped the rustle); 0: each frame's own reading
QVR_TUNABLE(vr_grass_sound_crush_vol, "0.3") // a crush's volume at its full speed, for a body's weight (a gib's less, a crate's about this)
QVR_TUNABLE(vr_grass_sound_crush_speed, "120") // units/s: a fall slower than this onto the grass is silent; at four times this, full
QVR_TUNABLE(vr_grass_sound_lie_height, "22") // units: your eyes this low over your feet on grass is lying down on it (one crush; again after you rise past it)
// Ambient life: embers, steam, drips (ambfx, vr_amb_fx.cpp; the rows: Options > Display and Graphics > Ambient)
QVR_TUNABLE(vr_amb_ember_lava, "1") // embers off lava tops (1 on)
QVR_TUNABLE(vr_amb_ember_flames, "1") // embers off the torches' and braziers' flame models (1 on)
QVR_TUNABLE(vr_amb_ember_bodies, "1") // embers off burning bodies (vr_smoulder's fires; 1 on)
QVR_TUNABLE(vr_amb_ember_rate, "2.5") // embers a second from each lava source at Medium
QVR_TUNABLE(vr_amb_ember_spacing, "80") // units between lava ember sources (their grid; read at the map's load)
QVR_TUNABLE(vr_amb_ember_flame_rate, "1.5") // embers a second off a flame at Medium
QVR_TUNABLE(vr_amb_ember_body_rate, "5") // embers a second off a burning body at Medium
QVR_TUNABLE(vr_amb_ember_life, "2.2") // seconds an ember glows on average (it cools: dims and shrinks)
QVR_TUNABLE(vr_amb_ember_size, "1.4") // an ember's size (particle scale)
QVR_TUNABLE(vr_amb_ember_rise, "36") // units/s an ember rises at (its buoyancy)
QVR_TUNABLE(vr_amb_ember_bright, "1") // an ember's glow at its hottest (0..1)
QVR_TUNABLE(vr_amb_ember_hue, "0.4") // 0 deep red .. 1 yellow-white
QVR_TUNABLE(vr_amb_ember_flicker, "1") // embers flicker and twinkle as they rise (1 on; in the particles' shader)
QVR_TUNABLE(vr_amb_ember_flicker_rate, "3") // the flicker's speed: its slowest wave's cycles a second
QVR_TUNABLE(vr_amb_ember_flicker_depth, "0.6") // how far the flicker swings: 0 none .. 1 from dark to ~3x as bright
QVR_TUNABLE(vr_amb_ember_distance, "1400") // units: embers are made within this of you at High (Low 0.6x, Medium 0.8x)
QVR_TUNABLE(vr_amb_steam_grates, "1") // steam out of grate and vent floors (1 on)
QVR_TUNABLE(vr_amb_steam_slime, "1") // steam wisping off slime (1 on)
QVR_TUNABLE(vr_amb_steam_rate, "5") // puffs a second from a venting grate at Medium
QVR_TUNABLE(vr_amb_steam_on, "2.5") // seconds a grate vents for (on average)
QVR_TUNABLE(vr_amb_steam_off, "7") // seconds a grate is quiet between bursts (on average)
QVR_TUNABLE(vr_amb_steam_spacing, "112") // units between grate steam sources (their grid; read at the map's load)
QVR_TUNABLE(vr_amb_steam_keep, "0.35") // the share of grate grid points that vent (read at the map's load)
QVR_TUNABLE(vr_amb_steam_slime_rate, "0.6") // wisps a second off each slime source at Medium
QVR_TUNABLE(vr_amb_steam_slime_spacing, "176") // units between slime steam sources (read at the map's load)
QVR_TUNABLE(vr_amb_steam_alpha, "0.3") // a puff's opacity at its thickest
QVR_TUNABLE(vr_amb_steam_size, "5") // a puff's size as it leaves (particle scale)
QVR_TUNABLE(vr_amb_steam_grow, "5") // how fast a puff spreads (scale a second)
QVR_TUNABLE(vr_amb_steam_life, "3") // seconds a puff lasts on average
QVR_TUNABLE(vr_amb_steam_rise, "16") // units/s a puff rises at
QVR_TUNABLE(vr_amb_steam_distance, "1100") // units: steam is made within this of you at High (Low 0.6x, Medium 0.8x)
QVR_TUNABLE(vr_amb_drip_damp, "1") // drips off damp ceilings (rock, swamp, cave, moss... textures; 1 on)
QVR_TUNABLE(vr_amb_drip_water, "1") // drips off other ceilings over water or slime (1 on)
QVR_TUNABLE(vr_amb_drip_interval, "6") // seconds between a source's drops on average at Medium
QVR_TUNABLE(vr_amb_drip_spacing, "96") // units between drip sources (their grid; read at the map's load)
QVR_TUNABLE(vr_amb_drip_over_water, "0.4") // the share of non-damp ceiling points over a liquid that drip (read at the map's load)
QVR_TUNABLE(vr_amb_drip_max_fall, "768") // units: a ceiling higher than this over the floor doesn't drip (read at the map's load)
QVR_TUNABLE(vr_amb_drip_size, "0.6") // a drop's size (particle scale)
QVR_TUNABLE(vr_amb_drip_ripple, "0.35") // a drop into water: its ripple's strength (0 none)
QVR_TUNABLE(vr_amb_drip_distance, "900") // units: drops fall within this of you at High (Low 0.6x, Medium 0.8x)
QVR_TUNABLE(vr_amb_drip_volume, "0.3") // a drop's drip sound's volume (0 silent)
QVR_TUNABLE(vr_amb_drip_sound_gap, "0.35") // seconds between two drip sounds at least
QVR_TUNABLE(vr_amb_drip_sound_distance, "500") // units: drops landing farther than this are not heard
QVR_TUNABLE(vr_amb_wind, "8") // units/s: the air's drift carrying embers and steam (the grass wind's direction, slow gusts)
QVR_TUNABLE(vr_amb_budget, "64") // an effect's particles made a frame at most
QVR_TUNABLE(vr_amb_webs_density, "0.5") // cobwebs (ambwebs, vr_amb_webs.cpp): how many of the dark corners, door frames and beam gaps found get a web, times (the Low/Medium/High row scales it too)
QVR_TUNABLE(vr_amb_webs_size, "1") // cobwebs: their size, times (a corner web about 20..44 units along each wall)
QVR_TUNABLE(vr_amb_webs_texels, "3") // cobwebs (cobwebres): texture pixels a unit, whatever a web's size (a size's own web drawn, not one stretched: the world's textures 1)
QVR_TUNABLE(vr_amb_webs_alpha, "0.55") // cobwebs: how opaque a web's strands are (they stay faint: dusty grey threads)
QVR_TUNABLE(vr_amb_webs_bright, "1.1") // cobwebs: the strands' grey (times the light on them: dim in the dark, catching your torch)
QVR_TUNABLE(vr_amb_webs_dark, "0.55") // cobwebs: the brightest a spot's baked light may be (1: Quake's normal full light) for a web on a clean metal or tech wall; old stone, wood and brick take up to twice it
QVR_TUNABLE(vr_amb_webs_distance, "1100") // units: webs drawn this far (faded over the last fifth)
QVR_TUNABLE(vr_amb_webs_spacing, "72") // units: the least distance between two webs
QVR_TUNABLE(vr_amb_webs_corners, "1") // cobwebs in corners where two walls meet a ceiling (0 off)
QVR_TUNABLE(vr_amb_webs_doors, "1") // cobwebs in the upper corners of door frames and openings (0 off)
QVR_TUNABLE(vr_amb_webs_beams, "1") // cobwebs hung between close beams (or a narrow gap under a ceiling) (0 off)
QVR_TUNABLE(vr_amb_webs_sway, "1") // cobwebs: their slow drift in the air, times (0 still)
QVR_TUNABLE(vr_amb_webs_tear, "1") // cobwebs: you, monsters and shots passing through tear them (0: nothing tears them)
QVR_TUNABLE(vr_amb_webs_hole, "0.45") // cobwebs: the hole a pass tears, as a share of the web's size (plus the passer's size)
QVR_TUNABLE(vr_amb_webs_flutter, "2.5") // s: torn pieces flutter this long, then hang still
QVR_TUNABLE(vr_amb_webs_burn, "120") // units: an explosion burns the webs this near it; flames (a burning body, a torch, a fireball) burn those within a third of it
QVR_TUNABLE(vr_amb_webs_cut, "1") // cobwebs (webcut): a held blade swung through a web cuts the threads it crosses (0: blades press and tear as hands do)
QVR_TUNABLE(vr_amb_webs_cut_speed, "50") // u/s: a blade moving faster than this cuts a web's threads (slower: it presses as a hand does)
QVR_TUNABLE(vr_amb_webs_cut_slack, "1") // cobwebs: how far cut threads droop and a web cut through its middle falls open, times
QVR_TUNABLE(vr_amb_webs_cut_pieces, "3") // cobwebs: loose pieces of silk a cut sheds (0 none; 48 falling at most)
QVR_TUNABLE(vr_amb_webs_cut_life, "4") // s: a loose piece drifts down, lies, and has faded by this
QVR_TUNABLE(vr_amb_webs_body_tear, "1") // cobwebs: you, your hands and slow monsters pushing through a web stretch it, then its threads snap (0: they pass through)
QVR_TUNABLE(vr_amb_webs_body_stretch, "8") // units: how far a web gives under a push before its threads snap (more: tougher webs)
QVR_TUNABLE(vr_amb_flies_delay, "16") // flies (ambwebs, vr_amb_flies.cpp): s a corpse or gib lies still before its flies come
QVR_TUNABLE(vr_amb_flies_count, "0.8") // flies: a swarm's flies, times (Low 5, Medium 8, High 12 on a corpse; a gib half)
QVR_TUNABLE(vr_amb_flies_swarms, "1") // flies: the most swarms at once (the nearest you), times (Low 4, Medium 8, High 16)
QVR_TUNABLE(vr_amb_flies_size, "0.3") // units: a fly's size (a dark speck)
QVR_TUNABLE(vr_amb_flies_radius, "14") // units: how far round the body its flies buzz (a gib's smaller)
QVR_TUNABLE(vr_amb_flies_height, "12") // units: the flies buzz this far above the body's top (a ragdoll's bones, a gib's box: ambfix3), landing on it now and then
QVR_TUNABLE(vr_amb_flies_speed, "0.6") // flies: how fast they buzz about, times
QVR_TUNABLE(vr_amb_flies_scatter, "52") // units: something moving this near a swarm's body (you, your hands, a monster, a shot), or the body hit, scatters its flies
QVR_TUNABLE(vr_amb_flies_settle, "6") // s: scattered flies come back and settle again after this
QVR_TUNABLE(vr_amb_flies_near, "4") // units: flies never come nearer your eyes than this (they veer off)
QVR_TUNABLE(vr_amb_flies_distance, "900") // units: swarms this far are drawn (and heard nearer)
QVR_TUNABLE(vr_amb_flies_volume, "0.22") // flies: their buzz's volume (0 silent)
QVR_TUNABLE(vr_amb_flies_gibs, "1") // flies come to gibs and heads too (0: corpses only)
QVR_TUNABLE(vr_amb_shafts_bright, "0.3") // light shafts (vr_amb_shafts.cpp): every shaft and glow times this
QVR_TUNABLE(vr_amb_shafts_sky, "1") // 1: shafts under the sky's openings (skylights, windows)
QVR_TUNABLE(vr_amb_shafts_static, "1") // 1: glows round torches and flames, cones under the map's spot lights (Medium and High)
QVR_TUNABLE(vr_amb_shafts_lava, "1") // 1: a glowing haze over lava (Medium and High)
QVR_TUNABLE(vr_amb_shafts_lamps, "0") // 1: glows round the map's plain bright light entities too (unseen lamps: off as shipped)
QVR_TUNABLE(vr_amb_shafts_dlights, "1") // 1: glows round dynamic lights: shots, flashes, explosions (High only)
QVR_TUNABLE(vr_amb_shafts_sky_bright, "0.12") // a sky shaft's strength
QVR_TUNABLE(vr_amb_shafts_slant, "0.3") // how far the sky's shafts lean from straight down (the sun's tilt: 0 straight down), when the map names no sun
QVR_TUNABLE(vr_amb_shafts_yaw, "30") // degrees: the way the sky's shafts lean (the sun's yaw), when the map names no sun
QVR_TUNABLE(vr_amb_shafts_sun_auto, "1") // 1: on a map that names no sun, the sun's yaw (Sky: Sun Yaw first, every 15 degrees) that shines through the most sky
QVR_TUNABLE(vr_amb_shafts_noise, "1") // 0..1: drifting dust in the shafts (0 smooth)
QVR_TUNABLE(vr_amb_shafts_scroll, "10") // units/s: how fast the dust in the shafts drifts
QVR_TUNABLE(vr_amb_shafts_soft, "24") // units: a shaft fades out this close in front of what it meets (no hard line)
QVR_TUNABLE(vr_amb_shafts_halo, "1") // a glow's size times this
QVR_TUNABLE(vr_amb_shafts_halo_bright, "0.16") // a torch's or flame's glow strength (a dynamic light's, a lamp's: this too)
QVR_TUNABLE(vr_amb_shafts_spot_bright, "0.12") // a spot light's cone strength
QVR_TUNABLE(vr_amb_shafts_lava_bright, "0.1") // the haze over lava's strength
QVR_TUNABLE(vr_amb_shafts_distance, "1") // the distance shafts are drawn to (the level's) times this
QVR_TUNABLE(vr_amb_shafts_dither, "1") // 0..1: a fine dither on the shafts against banding in dark rooms
QVR_TUNABLE(vr_amb_shafts_sun_size, "1.5") // degrees: the sun's angular radius: how much a sky shaft widens below its opening (soft edges)
QVR_TUNABLE(vr_amb_shafts_vol_cell, "8") // units: the sun volume's cell across (1.5x along the sun); larger on big maps (at most 256x256x160)
QVR_TUNABLE(vr_amb_shafts_open_radius, "256") // units: round each lit point, how far the open-sky test looks (a courtyard: most of it lit)
QVR_TUNABLE(vr_amb_shafts_open_fade, "0.04") // 0..1: what is left of the light where the sky is wide open (1: courtyards as bright as shafts)
QVR_TUNABLE(vr_amb_shafts_steps, "32") // the sun volume's samples a pixel (4..64)
QVR_TUNABLE(vr_amb_shafts_clip, "1") // (questdefaults, his call 2026-12-07) 1: the sun volume's march only over the box of its lit cells, at the same spacing (rays missing it skipped, fewer samples for a shorter span); 0: its samples over the whole volume, as before (the A/B)
QVR_TUNABLE(vr_amb_shafts_spot_anchor, "24") // a spot light's cone is only made when solid world lies within this many units of the light (its origin on or next to a surface, a lamp or a ceiling); 0: every spot light gets its cone (e1m5's nail traps have lights placed in mid-air)
QVR_TUNABLE(vr_amb_motes_density, "1") // dust motes (vr_amb_motes.cpp): how many in each lit volume, times this
QVR_TUNABLE(vr_amb_motes_size, "0.1") // units: a mote's half size (ash twice this); on screen whole pixels, at most vr_amb_motes_pixels
QVR_TUNABLE(vr_amb_motes_pixels, "3") // pixels: the most a mote is across on screen (a square, as Quake's particles; ash about twice)
QVR_TUNABLE(vr_amb_motes_bright, "0.35") // how brightly the motes catch the light
QVR_TUNABLE(vr_amb_motes_speed, "1.65") // how fast they drift (with the grass's wind, Grass Wind)
QVR_TUNABLE(vr_amb_motes_twinkle, "1") // 0..1: how much a mote glints as it turns (slowly)
QVR_TUNABLE(vr_amb_motes_flashlight, "1") // 1: dust motes in your torch's beam
QVR_TUNABLE(vr_amb_motes_ash, "1") // 1: grey ash flakes near torches, flames, lava and after explosions
QVR_TUNABLE(vr_amb_motes_ash_share, "0.45") // 0..1: of the motes near fire, this share is ash
QVR_TUNABLE(vr_amb_motes_ash_life, "14") // seconds: ash hangs this long where an explosion was
QVR_TUNABLE(vr_amb_motes_distance, "700") // units: no motes farther than this from you
QVR_TUNABLE(vr_rain_density, "1") // rain (vr_rain.cpp): how many drops, times this (a map's own amount: data/weather.txt; the Quest draws half)
QVR_TUNABLE(vr_rain_length, "11") // units: a drop's streak at a map's length 1
QVR_TUNABLE(vr_rain_size, "0.12") // units: a drop's half width at a map's size 1; on screen whole pixels
QVR_TUNABLE(vr_rain_pixels, "3") // pixels: the most a drop is across on screen
QVR_TUNABLE(vr_rain_bright, "0.9") // how brightly a drop catches the light where it is
QVR_TUNABLE(vr_rain_dark, "0.015") // the light a drop keeps in the dark (0: none)
QVR_TUNABLE(vr_rain_alpha, "0.55") // 0..1: how solid a drop is
QVR_TUNABLE(vr_rain_wet_sheen, "10") // how much wet ground's sheen grows at flat angles
QVR_TUNABLE(vr_rain_wet_lobe, "0.5") // the breadth of its highlights: their lobe, times the dry one's
QVR_TUNABLE(vr_rain_wet_dark, "0.8") // 0..1: how much darker stone and wood get wet
QVR_TUNABLE(vr_rain_wet_lights, "1.5") // how strongly the map's lights (fires, lanterns, the moon) lie on wet ground
QVR_TUNABLE(vr_rain_wet_streak, "0.45") // how long their streaks are, towards the eye (a slope)
QVR_TUNABLE(vr_rain_wet_breadth, "0.1") // ... and how broad
QVR_TUNABLE(vr_rain_wet_count, "14") // the most lights mirrored at once (to 16: QVR_WET_LIGHTS)
QVR_TUNABLE(vr_rain_ripples, "8") // real ripples a second on a liquid round you at rain 1 (0: only the drawn rings)
QVR_TUNABLE(vr_rain_ripple_strength, "0.8") // ... how hard (a shot is 4)
QVR_TUNABLE(vr_rain_boughs, "0.3") // of the rain, what comes through one cut-out bough of a tree (1: the boughs shelter nothing)
QVR_TUNABLE(vr_rain_inside, "5") // seen from under a roof: the rain outside, this many times as plain
QVR_TUNABLE(vr_rain_near, "18") // units: no drops nearer the eye than this (fading in over 2.5 times it)
QVR_TUNABLE(vr_rain_gust, "14") // units: how far a map's gusts (gust 1) push the drops aside
QVR_TUNABLE(vr_rain_splash, "1") // how many splashes and rings, times this
QVR_TUNABLE(vr_rain_cell, "8") // units: a cell of the rain's height map, where it is sheltered (larger on big maps); from the next map
QVR_TUNABLE(vr_rain_budget, "0.25") // ms a frame: the height map's cells worked out again after a carve or a door
QVR_TUNABLE(vr_rain_volume, "0.5") // how loud the rain is at a map's sound 1
QVR_TUNABLE(vr_rain_open_radius, "420") // units: how far round you the sky's openings are heard through
QVR_TUNABLE(vr_wind_front, "900") // units/s: how fast a gust of a map's wind (vr_wind.cpp; data/weather.txt) comes over the field
QVR_TUNABLE(vr_wind_grass, "2.4") // radians: how far the strongest gust bends the grass over
QVR_TUNABLE(vr_wind_moss, "1.6") // how far out it blows the hanging moss (a share of its length)
QVR_TUNABLE(vr_wind_trees, "1.1") // how far it swings a tree's boughs (a share of their length)
QVR_TUNABLE(vr_wind_trees_calm, "0.02") // ... and how far they nod in a map's steady wind
QVR_TUNABLE(vr_wind_flames, "0.8") // how far the strongest gust bends a flame under the open sky (vr_flamewobble.cpp: sideways units a unit up)
QVR_TUNABLE(vr_wind_flames_calm, "0.03") // ... and a map's steady wind 1
QVR_TUNABLE(vr_wind_rain, "1.5") // units: how much further across a drop goes for each unit down in it
QVR_TUNABLE(vr_wind_dust, "45") // units/s: how fast it carries dust, embers and steam
QVR_TUNABLE(vr_wind_volume, "0.5") // how loud the wind is at a map's windsound 1
QVR_TUNABLE(vr_storm_light, "1.8") // how much light a near strike throws on what lies open, at a map's lightning 1 (0.5: Quake's full light)
QVR_TUNABLE(vr_storm_sky, "1.5") // ... and how much it lights up the sky
QVR_TUNABLE(vr_thunder_volume, "1") // how loud the thunder is at a map's thunder 1
QVR_TUNABLE(vr_moss_density, "1") // hanging moss (vr_amb_moss.cpp): strands, times the level's (Low 0.5, Medium 1, High 1.6)
QVR_TUNABLE(vr_moss_length, "1") // its strands' length, times the level's (Low 0.75, Medium 1, High 1.25)
QVR_TUNABLE(vr_moss_distance, "1") // its draw distance, times the level's (Low 500, Medium 800, High 1200 units)
QVR_TUNABLE(vr_moss_spacing, "14") // units between clumps along a lip at density 1 (before the clumps left out)
QVR_TUNABLE(vr_moss_edge, "28") // units in from a lip the clumps grow (most near it)
QVR_TUNABLE(vr_moss_inner, "0.05") // clumps across a ceiling away from its lips, a share of a lip's
QVR_TUNABLE(vr_moss_roots, "1") // roots' share, times the texture's (dirt and rock mostly roots, brick and stone mostly moss)
QVR_TUNABLE(vr_moss_width, "0.9") // units: a strand's half width at its root
QVR_TUNABLE(vr_moss_green, "0.6") // 0..1: moss coloured toward a dark moss green (0: the face's own colour)
QVR_TUNABLE(vr_moss_bright, "1") // brightness, times
QVR_TUNABLE(vr_moss_texel, "1.5") // units: its texels' size (Quake's chunky look; 0 smooth)
QVR_TUNABLE(vr_moss_sway, "1") // the wind's sway, times the grass's wind (Grass Wind)
QVR_TUNABLE(vr_moss_push, "1") // how far bodies push it aside, times
QVR_TUNABLE(vr_moss_push_you, "16") // units: your body's push round it (monsters: their size's)
QVR_TUNABLE(vr_moss_push_hand, "1") // your hands' and what they hold: times the grass's hand radius (vr_grass_hand_radius)
QVR_TUNABLE(vr_moss_cut, "1") // 1: a blade swung through a strand cuts it (the piece falls)
QVR_TUNABLE(vr_moss_cut_speed, "80") // units/s: a blade moving slower than this pushes the strands, faster cuts them
QVR_TUNABLE(vr_moss_burn, "1") // 1: explosions and flames burn the strands near them (the burn stays)
QVR_TUNABLE(vr_moss_burn_blast, "110") // units: an explosion burns the strands this near it
QVR_TUNABLE(vr_moss_burn_flame, "28") // units: a flame (burning bodies and crates, torches, fireballs) burns the strands this near its top
QVR_TUNABLE(vr_tree_touch, "1") // the trees' boughs (the hub's pines) pushed, cut and burnt as the grass is (vr_treeboughs.cpp); 0: they only sway
QVR_TUNABLE(vr_tree_spring, "2.2") // swings a second: how quickly a pushed bough springs back (a long one slower)
QVR_TUNABLE(vr_tree_damping, "0.2") // how soon its swinging dies (1: none, straight back)
QVR_TUNABLE(vr_tree_blast, "1") // how hard blasts and shots near a tree shake its boughs (times; 0: not)
QVR_TUNABLE(vr_tree_burn, "1") // flames and blasts set the needles alight (a fire stays on its tree)
QVR_TUNABLE(vr_tree_burn_blast, "70") // units: an explosion sets the needles this near it alight
QVR_TUNABLE(vr_tree_burn_flame, "14") // units: a flame sets the needles this near its tip alight (times its size)
QVR_TUNABLE(vr_tree_burn_spread, "30") // units a second: how fast the fire goes along a bough (the grass's: vr_grass_burn_spread)
QVR_TUNABLE(vr_tree_burn_light, "0.45") // a burning tree lights what is round it: how brightly, times (0: it casts no light; 1 washed the grass and rocks near it out, 0.45 is under the hub's braziers on the ground close by)
QVR_TUNABLE(vr_tree_burn_light_reach, "620") // units: how far that light reaches with the fire at its height
QVR_TUNABLE(vr_tree_burn_light_shadows, "1") // how many burning trees' lights cast shadows: the nearest (the others reach 0.6 as far, or they'd shine through walls)
QVR_TUNABLE(vr_tree_burn_lights, "3") // how many burning trees cast light at once, two lights each: the nearest, fading over (0..4)
QVR_TUNABLE(vr_tree_burn_smoke, "3") // a burning tree's smoke and embers, times the grass's (1: as the grass's, thin and unlit)
QVR_TUNABLE(vr_tree_burn_time, "4.5") // seconds a patch of needles is alight
QVR_TUNABLE(vr_moss_fire_far, "1") // a burning strand seen from far off: its whole length alight (as the fire before burnall), times; nearer than vr_moss_fire_far_start only the fire's line, glowing edges and embers (0: those at any distance)
QVR_TUNABLE(vr_moss_fire_far_start, "60") // units from the eye: where the far look begins to come in
QVR_TUNABLE(vr_moss_fire_far_full, "120") // ... and where it is all in
QVR_TUNABLE(vr_moss_budget, "1") // ms a frame the strands may take to grow round you as you move (the chunks nearest you at once)
QVR_TUNABLE(vr_moss_chunk_max, "6000") // strands a 256-unit chunk holds at most
QVR_TUNABLE(vr_burnfx_sound, "0.6") // burning grass, moss and cobwebs (vr_burnfx.cpp): their crackle and whoosh at a full fire, 0..1 (0 silent)
QVR_TUNABLE(vr_burnfx_full, "15") // how much must burn for a full fire: burnt grass cells (8 units square; a moss strand half of one, a web ten); less: louder small fires
QVR_TUNABLE(vr_burnfx_embers, "1") // their embers, times (0 none)

// Graphics > Recording - Spectator Camera (specthird, his note vrtesthall_2026-12-05_02-56-57)
QVR_TUNABLE(vr_spectator_third_probe, "8") // units: third person: the spectator camera keeps this far off walls (its sweep's ball)
QVR_TUNABLE(vr_spectator_third_ease_out, "0.4") // s: third person: after a wall pulled it in, it eases back out over this (in is at once)
QVR_TUNABLE(vr_spectator_third_pitch_follow, "0.5") // third person: how much of your head's pitch it follows (0 level .. 1)
QVR_TUNABLE(vr_spectator_third_tilt, "8") // degrees: third person: it looks down this much besides
QVR_TUNABLE(vr_spectator_preview_width, "250") // menu pixels: the menus' spectator preview at most this wide (smaller where the menu leaves less room)
QVR_TUNABLE(vr_spectator_preview_x, "0") // menu pixels: the preview moved right of its place (beside the bindings reminder)
QVR_TUNABLE(vr_spectator_preview_y, "0") // true pixels: the preview raised off the panel's bottom
QVR_TUNABLE(vr_spectator_preview_buttons, "1") // 1: the quick buttons above the preview (Third Person, FOV, HUD, Clean)
// clothhue2: a player's clothes in his colour, a hue shift (vr_humlook.cpp humHue; ROUND26.md "clothhue2"): on top of it
QVR_TUNABLE(vr_clothes_saturation, "0.4") // x: the clothes' saturation after the shift times this (1: as the shift makes it; every player, team colours too)
QVR_TUNABLE(vr_clothes_lightness, "1.25") // x: the clothes' lightness after the shift times this (1: as the shift makes it)
QVR_TUNABLE(vr_clothes_sat_floor, "0.4") // the texel's saturation lifted to mix(this, 1, its own) before the shift: even the vest's darkest browns read the hue (0: as painted)
// shoulderjoin: the vest's fabric over each shoulder, joining the arm to the torso (vr_shoulderjoin.cpp; ROUND26.md "shoulderjoin")
QVR_TUNABLE(vr_body_shoulderjoin_size, "1") // x: its girth round the shoulder's ball and where it leaves the torso (1: the ball's own)
QVR_TUNABLE(vr_body_shoulderjoin_soft, "1") // x: how softly it bends from the torso to the arm (its curve's tangents, of its length; 0 a straight cut)
QVR_TUNABLE(vr_body_shoulderjoin_reach, "0.1") // metres down the upper arm it ends (its hem just past)
QVR_TUNABLE(vr_body_shoulderjoin_rise, "0.015") // metres its dome's end is up the arm above the shoulder joint (the arm's rest direction)
QVR_TUNABLE(vr_body_shoulderjoin_inset, "0") // metres its dome is moved in towards the neck
QVR_TUNABLE(vr_body_shoulderjoin_follow, "0.4") // how much of the arm's turn its dome over the shoulder takes (0 none: it stays with the chest)
QVR_TUNABLE(vr_body_shoulderjoin_standoff, "0.008") // metres it stands off the arm's skin where it ends
// bodylean: the body's motion while moving (vr_avatar_motion.cpp, vr_body_motion; ROUND26.md "bodylean")
QVR_TUNABLE(vr_body_motion_lean, "6") // degrees the body leans the way it moves at a full run (forward running, to the side strafing)
QVR_TUNABLE(vr_body_motion_curve, "13") // degrees at most it leans into a curve (towards the turn's centre, from the speed times the turn)
QVR_TUNABLE(vr_body_motion_accel, "8") // degrees at most it leans into speeding up (back braking: half of it)
QVR_TUNABLE(vr_body_motion_most, "16") // degrees the whole lean is held to
QVR_TUNABLE(vr_body_motion_spring, "9") // the lean's spring: its stiffness (radians a second; higher follows faster)
QVR_TUNABLE(vr_body_motion_hip_sway, "0.025") // metres the hips shift over the standing foot
QVR_TUNABLE(vr_body_motion_hip_roll, "5") // degrees the hips roll with the stride (the swinging leg's side drops)
QVR_TUNABLE(vr_body_motion_bob, "0.015") // metres the hips drop as a foot lands, rising back as the legs pass
QVR_TUNABLE(vr_body_motion_look_down, "0.25") // flatfeel: the flat-screen body seen from its own eyes looking straight down: this share of the trunk's sideways sway with the stride stays (the hips' shift, the trunk's sway; sin^2 of the pitch, level all of it; third person all of it) (0..1)
QVR_TUNABLE(vr_body_motion_knee, "0.04") // the legs' bend through the stride: how much longer than straight they reach at a full run (a share)
// legs: the walk and run cycle (vr_avatar_legs.cpp "The walk and run cycle"; ROUND26.md "legs")
QVR_TUNABLE(vr_body_gait, "1") // 1 the walk and run cycle with the feet planted where they land, swung in an arc and rolled heel to toe; 0 the old cycle (the feet sliding back under the body)
QVR_TUNABLE(vr_body_gait_reach, "1.6") // leg lengths the body travels over a planted foot at most (forwards; sideways, backwards and crouched less): kept within physical leg reach so steps stay smooth without mid-stance pops
QVR_TUNABLE(vr_body_gait_drop, "0.07") // a share of the leg the hips sink at most running, so the planted leg reaches the stance's ends with the knee bent (as a runner's)
QVR_TUNABLE(vr_body_gait_cadence, "1") // steps a second, times a person's at the speed (walking about 2, running 2.6 to 3.2: legs3; more are taken when the reach needs them)
QVR_TUNABLE(vr_body_gait_duty_walk, "0.6") // the share of a foot's cycle it stands on the ground walking (a person's: 0.6)
QVR_TUNABLE(vr_body_gait_duty_run, "0.32") // ... running (a person's: about 0.35 jogging, 0.22 sprinting; it falls with the speed)
QVR_TUNABLE(vr_body_gait_run_speed, "2.2") // metres a second of the body where the walk turns into a run (blended over a third either side)
QVR_TUNABLE(vr_body_gait_knee_walk, "62") // degrees the swinging knee bends at most walking (a person's 60-65), while the foot is behind the hip
QVR_TUNABLE(vr_body_gait_knee_run, "100") // ... running (a person's 90-110 jogging; a little more with the speed): the shin folding back under the thigh, the heel kicking up behind
QVR_TUNABLE(vr_body_gait_hip_turn, "25") // degrees the legs turn at most towards a diagonal's way (the stride follows them); straight sideways they step square
QVR_TUNABLE(vr_body_gait_heel, "15") // degrees the toes are up as the heel strikes walking (running a third of it: a midfoot landing)
QVR_TUNABLE(vr_body_gait_toe, "25") // degrees the heel is up as the toes push off
QVR_TUNABLE(vr_flat_body_quake_bob, "0") // flatbob: the drawn body rides Quake's walk bob of the view and the forward bob too (0..1; 0: posed off the eye without them, the feet planted and the hips with the gait, the camera and the hands keeping them; 1: the old ride, the hips 6.4 units up and down a step at a run)
QVR_TUNABLE(vr_magholster_kick_still, "0.6") // crouchtut: m/s; a press of the stick bound to vr_kick binds at a holster only from a hand holding a weapon and moving slower than this (else it kicks)
QVR_TUNABLE(vr_magholster_float_still, "0.15") // issue87: metres a bound weapon in a liquid may bob or drift and still count as lying still (its float settled: VR_MagHolster_Resting); the bob of a floating gun stays well under it
QVR_TUNABLE(vr_magholster_float_still_time, "0.5") // issue87: seconds it must stay within that of where it last moved before it counts as resting (then vr_magholster_land_time more before a return)
QVR_TUNABLE(vr_flat_hdr_emissive, "0") // flathdr: HDR output's emissive boost: the brightest of the scene (lamps, fullbrights past the knee, flashes, explosions) brightened by up to this share (0: none, the SDR picture's colours; 0.5 washed lit textures out: ROUND28 "flathdr2"; the HUD and menus never)
QVR_TUNABLE(vr_flat_hdr_gamma, "2.2") // flathdr: HDR output's decoding of Quake's gamma-encoded colours into linear light (the SDR screen's own gamma)
QVR_TUNABLE(vr_flat_hdr_whiten, "0") // flathdr: HDR output: the brightest turned whiter as they near the screen's peak, up to this share of the way to white, on top of the tone curve's own whitening past the peak (the SDR curve's) (0: none; 0.5 washed lit textures out: ROUND28 "flathdr2")
QVR_TUNABLE(vr_drill_damage, "160") // drillgun: Damage a second the drill's spinning bit deals what it grinds (the chainsaw's chain: vr_chainsaw_damage 120).
QVR_TUNABLE(vr_drill_push, "220") // drillgun: Units a second of speed a second the spinning bit shoves what it grinds along its axis.
QVR_TUNABLE(vr_drill_bind_health, "200") // drillgun: A foe of this much full health or more binds the bit a moment (the shambler, the fiend; 0: every foe).
QVR_TUNABLE(vr_drill_bind_time, "0.35") // drillgun: Seconds the bit stalls bound in a tough foe (no damage, a jolt, the motor straining).
QVR_TUNABLE(vr_drill_reach, "2") // drillgun: Units past the bit's tip a wall is ground (the tip pressed on it).
QVR_TUNABLE(vr_drill_bore_radius, "18") // drill6: The round hole's radius, units: a sphere carved round the bit's tip as it bores (vr_geomod on).
QVR_TUNABLE(vr_drill_bore_interval, "0.25") // drill6: Seconds at least between two of a bit's carves.
QVR_TUNABLE(vr_drill_bore_move, "2") // drill6: Units the bit's tip must move from its last carve before it carves again (held still: no carve).
QVR_TUNABLE(vr_drill_hold_dirt, "0.3") // drillburn: Seconds the bit is held on a spot of dirt before it gives (times Drilling Time).
QVR_TUNABLE(vr_drill_hold_wood, "0.4") // drillburn: Seconds the bit is held on a spot of wood before it gives.
QVR_TUNABLE(vr_drill_hold_stone, "0.5") // drillburn: Seconds the bit is held on a spot of stone, brick or rock before it gives.
QVR_TUNABLE(vr_drill_hold_metal, "0.8") // drillburn: Seconds the bit is held on a spot of metal before it gives.
QVR_TUNABLE(vr_drill_hold_tolerance, "3") // drillburn: Units the bit may wander on the wall and keep its progress (a shaking hand); past it the spot starts over.
QVR_TUNABLE(vr_drill_pit_size, "1") // drilldecal: The drill's pit's mark across, over the hole's mouth (twice the bore's radius): whole (1), it is as wide as the hole that takes its place (drillfloor: 0.7 before, a step of 20 to 36 units as the hole came).
QVR_TUNABLE(vr_drill_pit_depth, "6") // drilldecal: The pit's depth in units just before the wall gives (a blast's crater: 4).
QVR_TUNABLE(vr_drill_pit_from, "0.25") // drilldecal: The part of its size and depth the pit has as the bit first bites.
QVR_TUNABLE(vr_drill_pit_spin, "0.6") // drilldecal: Turns a second of the pit's ragged edge while the bit is held on it.
QVR_TUNABLE(vr_drill_hold_fx_from, "0.3") // drillburn: The grinding effects' amount (debris, sparks, shake, buzz) as the bit first bites a spot that will give, times the usual.
QVR_TUNABLE(vr_drill_hold_fx_to, "1.4") // drillburn: ... just before the spot gives.
QVR_TUNABLE(vr_drill_penetrate, "1") // drill6: The spinning bit goes into walls (the walls' hold ignores it; the housing and the hand are still held out). 0: held out of walls as any weapon.
QVR_TUNABLE(vr_drill_spin_rate, "1440") // drillfeel: Degrees a second the spiral bit turns flat out (drawn at most 60 a frame).
QVR_TUNABLE(vr_drill_spin_load, "0.5") // drillfeel: The share of that speed a wall pushed into hard takes off it (as the motor bogs down).
QVR_TUNABLE(vr_drill_bore_shake, "1.6") // drillgun: The drill's shake in the hands times this while its bit grinds a wall.
QVR_TUNABLE(vr_drill_debris, "5") // drillfx: Small chunks of the wall a second flung off the bit while it grinds pushed in hard (none off metal).
QVR_TUNABLE(vr_drill_fx_sparks_metal, "80") // drillfx: Sparks a second off a metal wall the bit grinds, pushed in hard (bright, many).
QVR_TUNABLE(vr_drill_fx_sparks_stone, "16") // drillfx: Sparks a second off stone, brick and rock (fewer, orange). Wood and dirt throw none.
QVR_TUNABLE(vr_drill_fx_dust, "30") // drillfx: Dust puffs a second out of where the bit bites, in the wall's colours (metal: little).
QVR_TUNABLE(vr_drill_fx_chips, "36") // drillfx: Chips a second flung off the bit's turn, in the wall's colours (wood: more; metal: bright swarf).
QVR_TUNABLE(vr_drill_fx_smoke, "5") // drillfx: Puffs of smoke a second that linger round the hole (metal: hot grey, wood: dark, stone: its dust).
QVR_TUNABLE(vr_drill_fx_smoke_life, "2.5") // drillfx: Seconds a smoke puff lingers.
QVR_TUNABLE(vr_drill_fx_glow, "1") // drillfx: The glow where the bit bites, times (its size and brightness; 0 none).
QVR_TUNABLE(vr_drill_fx_burst, "1") // drillfx: Each carve of the hole bursts out dust, chips and chunks (hiding the hole's appearing), times (0 none).
QVR_TUNABLE(vr_drill_fx_metal, "1.3") // drillfx: How hard a metal wall grinds: its dust, chips, shake and buzz times this.
QVR_TUNABLE(vr_drill_fx_stone, "1") // drillfx: ... stone, brick and rock (and walls of no known material).
QVR_TUNABLE(vr_drill_fx_wood, "0.7") // drillfx: ... wood.
QVR_TUNABLE(vr_drill_fx_dirt, "0.55") // drillfx: ... dirt and natural ground.
QVR_TUNABLE(vr_drill_fx_press_depth, "6") // drillfx: Units the bit's tip is past the face it met for the full effects (pushed hard).
QVR_TUNABLE(vr_drill_fx_press_min, "0.35") // drillfx: The effects' share with the bit only touching the wall (none of it pushed in).
QVR_TUNABLE(vr_drill_fx_press_flat, "0.75") // drillfx: Flat play: the push at least this (the gun is held where it aims, not pushed).
QVR_TUNABLE(vr_drill_fx_cap, "500") // drillfx: The most particles a second all the drills make together (a carve's burst may borrow a little ahead).
QVR_TUNABLE(vr_drill_fx_force, "-1") // drillfx: Test aid: every wall ground as this material (-1 its own; 0 metal, 1 stone, 2 wood, 3 dirt).
QVR_TUNABLE(vr_drill_shake_mm, "20") // drillfx: mm the drill shakes in the hand while it grinds a wall pushed in hard (on its engine's shake; by the material and the push).
QVR_TUNABLE(vr_drill_shake_hz, "23") // drillfx: The grinding shake's main frequency (two faster ones ride on it).
QVR_TUNABLE(vr_drill_shake_turn, "0.25") // drillfx: Degrees the drill turns as it shakes, a mm of the shake.
QVR_TUNABLE(vr_drill_shake_wobble, "0.4") // drillfx: A slow grinding wobble's share of the shake (the bit biting unevenly, 5-8 Hz).
QVR_TUNABLE(vr_drill_shake_in, "0.12") // drillfx: Seconds the grinding shake (and buzz) takes to come up as the bit meets the wall.
QVR_TUNABLE(vr_drill_shake_out, "0.3") // drillfx: Seconds it takes to die away once the bit leaves the wall.
QVR_TUNABLE(vr_drill_shake_2h, "0.65") // drillfx: The grinding shake held in both hands, times (the bar steadying it).
QVR_TUNABLE(vr_drill_shake_flat_deg, "0.3") // drillfx: Flat play: degrees the view shakes while your drill grinds hard (Drill View Shake on; never in a headset).
QVR_TUNABLE(vr_drill_haptic, "0.5") // drillfx: The controller holding the drill buzzes this strong while it grinds hard.
QVR_TUNABLE(vr_drill_haptic_bar, "0.85") // drillfx: The other hand's, on the handlebar (the stronger).
QVR_TUNABLE(vr_drill_haptic_hz, "110") // drillfx: The buzz's frequency on stone (metal higher, wood and dirt lower).
QVR_TUNABLE(vr_drill_heat_time, "2") // drillfx: Seconds of grinding stone pushed in hard that take the bit to full heat (it glows as a hot barrel, cools once it stops: Weapon Effects' Cool-Down Time).
QVR_TUNABLE(vr_drill_heat_metal, "2.5") // drillfx: Grinding metal heats the bit this many times faster.
QVR_TUNABLE(vr_drill_heat_soft, "0.5") // drillfx: ... wood and dirt this many times.
QVR_TUNABLE(vr_drill_flat_penetrate, "0.8") // drillflat: Flat play: this share of the drill (its hand to its tip) goes into walls while its bit spins (the bit at least; the hand stays out).
QVR_TUNABLE(vr_drill_flat_turn, "20") // drillflat: Flat play: the drill turns at most this many degrees off the crosshair's ray to put its bit's line on what the crosshair is on (past it the hand moves across instead).
QVR_TUNABLE(vr_drill_flat_push, "14") // drillflat: Flat play: units at most the drill is pushed out along its bit's line, its tip onto what the crosshair is on, while its trigger runs the bit (as far as its arm reaches).
QVR_TUNABLE(vr_drill_flat_arm, "1.46") // drillfeel: Flat play: neither hand goes farther from its shoulder than this many times its arm's length for the drill (the wrist stands nearer: 1.46 stretches an arm 1.22 times at most, as the other two-handed weapons): past it the drill gives way, not the arm.
QVR_TUNABLE(vr_drill_flat_lean, "30") // drillfeel: Flat play: the torso turns this many degrees more into the drill while its bit spins (on top of a long gun's stance turn), the other shoulder forward.
QVR_TUNABLE(vr_drill_flat_back, "16") // drillflat: Flat play: units at most the drill comes back along its bit's line at a wall (it never tilts up; what is left of it goes in).
QVR_TUNABLE(vr_drillsnd_volume, "1") // drillsound: The drill's motor and the bit's grind on a wall (the client's layers): their volume.
QVR_TUNABLE(vr_drillsnd_motor, "0.9") // drillsound: The motor's loudness (its idle and flat-out loops).
QVR_TUNABLE(vr_drillsnd_grind, "1") // drillsound: The bit's grind on a wall's loudness (stone, metal, wood layers).
QVR_TUNABLE(vr_drillsnd_duck, "0.25") // drillsound: The motor this much quieter while the bit grinds a wall (the grind on top).
QVR_TUNABLE(vr_drillsnd_idle_top, "1.35") // drillsound: The idle loop's rate as the bit spins up to full (it fades out into the flat-out loop).
QVR_TUNABLE(vr_drillsnd_run_low, "0.7") // drillsound: The flat-out loop's rate as it fades in from the idle (1 at full spin).
QVR_TUNABLE(vr_drillsnd_strain_pitch, "0.3") // drillburn: How far the grind's rate rises as the spot is about to give (its rate times 1 plus this at the end).
QVR_TUNABLE(vr_drillsnd_strain_bog, "0.15") // drillburn: How far the motor bogs down more as the spot is about to give.
QVR_TUNABLE(vr_drillsnd_bog, "0.18") // drillsound: How far the motor bogs down at full load: its rate times 1 minus this (pushing the bit hard into a wall).
QVR_TUNABLE(vr_drillsnd_load_depth, "6") // drillsound: Units the bit's tip is pushed past the wall's face for full load.
QVR_TUNABLE(vr_drillsnd_load_speed, "24") // drillsound: Units a second the bit advances into a wall for full load (pushing it on as it bores).
QVR_TUNABLE(vr_drillsnd_spinup, "0.35") // drillsound: Seconds the bit takes to spin up to full (the trigger held).
QVR_TUNABLE(vr_drillsnd_spindown, "0.8") // drillsound: Seconds it takes to spin back down to the idle (the trigger let go).
QVR_TUNABLE(vr_drillsnd_attack, "0.06") // drillsound: Seconds the grind takes to come in as the bit meets a wall (and to cross to another material).
QVR_TUNABLE(vr_drillsnd_release, "0.3") // drillsound: Seconds the grind takes to die away once the bit leaves the wall.
QVR_TUNABLE(vr_drillsnd_start_delay, "5.2") // drillsound: Seconds after the motor starts before the idle loop takes over from the start's sound (at once once the trigger runs the bit).
QVR_TUNABLE(vr_drillsnd_attn, "0.8") // drillsound: Another player's drill: its sounds' attenuation (Quake's 1 normal; less: heard farther).
// Promote Humanoids (runpreset2, his words 2026-12-11: "the chance of promotion should depend on the difficulty level"):
// a map's humanoid's chance to step up one rung (grunt -> enforcer -> knight -> death knight), each step its own roll,
// by the run's setting (rare, common, extreme) and the skill (easy .. nightmare). Quake/game/vr_run_promote.cpp.
QVR_TUNABLE(vr_promote_rare_easy, "0.04")
QVR_TUNABLE(vr_promote_rare_normal, "0.06")
QVR_TUNABLE(vr_promote_rare_hard, "0.09")
QVR_TUNABLE(vr_promote_rare_nightmare, "0.12")
QVR_TUNABLE(vr_promote_common_easy, "0.12")
QVR_TUNABLE(vr_promote_common_normal, "0.18")
QVR_TUNABLE(vr_promote_common_hard, "0.25")
QVR_TUNABLE(vr_promote_common_nightmare, "0.32")
QVR_TUNABLE(vr_promote_extreme_easy, "0.35")
QVR_TUNABLE(vr_promote_extreme_normal, "0.45")
QVR_TUNABLE(vr_promote_extreme_hard, "0.55")
QVR_TUNABLE(vr_promote_extreme_nightmare, "0.65")

// Movement > Climbing: Momentum and Push (climbmomentum, a player's note 2026-12-11: "pulling yourself up doesn't
// transfer momentum"; "stick weapon-filled hands out over a ledge and launch up"; vr_climb_momentum, vr_climb_push)
QVR_TUNABLE(vr_climbfling_window, "0.15") // seconds: letting go of a ledge keeps the body's fastest pull up within this long before (its peak: a pull slowing as the hands open still flings at its speed)
QVR_TUNABLE(vr_climbfling_scale, "1") // that pull's share kept sideways and down (1: the body's own speed)
QVR_TUNABLE(vr_climbfling_up, "2") // and its share kept up (a sling: more than the body speed; 2 of a 4 m/s pull flings about 210 units/s, 27 units up)
QVR_TUNABLE(vr_climbfling_max_up, "300") // units/s: the fling up at most (a jump's 270; the old fling's 150)
QVR_TUNABLE(vr_climbfling_max, "360") // units/s: the fling at most, all ways (the old fling's 200)
QVR_TUNABLE(vr_climbpush_speed, "0.5") // m/s: a hand (or its weapon) coming down at least this fast onto a ledge's top pushes on it (slower: resting on it does nothing); times Strictness
QVR_TUNABLE(vr_climbpush_speed_max, "3") // m/s: and at most this fast (faster is a strike or a throw, not a push); over Strictness; 0: no limit
QVR_TUNABLE(vr_climbpush_down, "0.75") // the share of the hand's speed that must go straight down (1: only straight down; a swing across a top is none); what is left of 1 over Strictness
QVR_TUNABLE(vr_climbpush_palm, "50") // degrees: an empty hand's palm off straight down at most; over Strictness
QVR_TUNABLE(vr_climbpush_weapon, "50") // degrees: a weapon's line off level at most (not pointed up or stabbed down); over Strictness
QVR_TUNABLE(vr_climbpush_over, "1") // units: the controller at least this far in over the top from where a grip would hold the lip; times Strictness
QVR_TUNABLE(vr_climbpush_depth, "16") // units: the top goes at least this far in from its lip (a real ledge: no rung, no bar, no thin trim)
QVR_TUNABLE(vr_climbpush_low, "36") // units: a top pushed on is at most this far under the eyes (the waist's height; lower, the arms can't lift him)
QVR_TUNABLE(vr_climbpush_high, "2") // units: and at most this far over them (higher: no push down, only a grip)
QVR_TUNABLE(vr_climbpush_reach, "6") // units: a weapon's hand finds the top this much further than a grip does (the weapon holds the hand over it by its own shape; an empty hand never further than a grip); over Strictness
QVR_TUNABLE(vr_climbpush_lift, "3") // units: the hand (the controller) risen this far over the top it pushes on lets go of it
QVR_TUNABLE(vr_climbrest_in, "0") // units: a headset's hand resting on a ledge's top (an armed hand's push hold, the mantle after) is drawn at most this far in from the lip while the shoulder is under the top (vr_climb.cpp restPlace)
QVR_TUNABLE(vr_climbrest_lift, "1.5") // units: and at least this far over the top there (the fist round the weapon's grip)
QVR_TUNABLE(vr_climbpush_items, "3") // what a pushing hand may hold: 1 nothing, 2 a weapon, 4 anything else (a carried thing, a force grab), added up
QVR_TUNABLE(vr_climb_water_leniency, "8") // cm: in water a grab reaches this much further than in mid-air (Grab Leniency and its mid-air share: 7 cm; a swimmer cannot step up to the bank: a hand pulled down up to 5 units short of a pool's lip takes it)
QVR_TUNABLE(vr_climb_water_min_height, "18") // units: afloat in water, a ledge's top need only be this high over the feet to be taken (a bank level with the water is 27 to 34 over a swimmer's feet; on land: vr_climb_min_height, 30)
QVR_TUNABLE(vr_climb_water_grab_time, "1.5") // s: afloat in water, a grip pressed at no hold keeps looking for one this long while it stays pressed (a hand pulled down to a pool's edge takes it as it comes; in the air: vr_climb_air_grab_time)
QVR_TUNABLE(vr_climbpush_water_high, "20") // units: in water (waist deep or more) the top may be this much further over the eyes (a pool's edge over a swimmer's head)

// Additional chest holster placement in flat play.
QVR_TUNABLE(vr_flat_chest_holster_x, "-4.75")
QVR_TUNABLE(vr_flat_chest_holster_y, "1.75")
QVR_TUNABLE(vr_flat_chest_holster_z, "0")
QVR_TUNABLE(vr_flat_chest_holster_pitch, "-23")
QVR_TUNABLE(vr_flat_chest_holster_yaw, "39")
QVR_TUNABLE(vr_flat_chest_holster_roll, "20")
QVR_TUNABLE(vr_shootlights_health, "20") // ... a lamp's health (damage), times its texture's Light Health (Texture Tweaks): a shotgun blast's pellets on it twice
QVR_TUNABLE(vr_shootlights_splash, "1") // ... a blast's damage on a lamp (its line clear), times
QVR_TUNABLE(vr_shootlights_blast_reach, "0.4") // ... a blast reaches lamps this share of its radius (a rocket: 64 of 160 units; its damage fades to none there: it breaks them to 53)
QVR_TUNABLE(vr_shootlights_reach, "96") // ... a light entity's lamps: those on the surfaces it faces within this many units (at the map's first break)
QVR_TUNABLE(vr_shootlights_own, "1.3") // ... the nearest of them and those within this many times its distance (+8): it goes out once they are all broken
QVR_TUNABLE(vr_shootlights_dark, "0.04") // ... a broken lamp's glowing texels drawn this bright (times what was drawn there: the glow is HDR, 0.18 still read pale)
QVR_TUNABLE(vr_shootlights_missile, "10") // ... a missile meeting a lamp (nails, bolts, plasma, any game's): this damage
QVR_TUNABLE(vr_shootlights_flicker, "0.4") // ... a hit lamp flickers this many seconds
QVR_TUNABLE(vr_shootlights_melee, "1") // ... a melee blow on a lamp (a fist, a blade, a club, a gun's butt): its damage, times
QVR_TUNABLE(vr_shootlights_prop_speed, "4") // ... a thrown or knocked prop (a crate, a gun, a barrel) striking a lamp at this many m/s or faster hits it
QVR_TUNABLE(vr_shootlights_prop, "5") // ... its damage on the lamp: this many a m/s of the strike
QVR_TUNABLE(vr_shootlights_glass, "2") // ... the glass thrown off a hit or a break: this many times the shards it was (shootlights2)
QVR_TUNABLE(vr_shootlights_glass_size, "1.7") // ... the shards this many times as big
QVR_TUNABLE(vr_shootlights_hit_volume, "1") // ... a hit's glass clink: its volume (0-1)
QVR_TUNABLE(vr_shootlights_break_volume, "1") // ... a break's smash: its volume (0-1)
QVR_TUNABLE(vr_shootlights_loose, "32") // ... a lamp with nothing solid behind it (a fixture's drawn shell): broken by what goes through it and stops within this many units behind it -- a nail, a thrown thing, a blow (a bullet: anywhere on its way)
QVR_TUNABLE(vr_shootlights_near, "8") // ... a hit on a light texture between its lamps (no lamp texel there) breaks the nearest lamp on that face within this many texels (0: only a hit on a lamp)
QVR_TUNABLE(vr_shootlights_screen_sparks, "14") // ... a computer screen (screens.txt) breaking: its electric sparks
QVR_TUNABLE(vr_shootlights_screen_reach, "40") // ... the light entities this near in front of a screen go out with it (a lamp: vr_shootlights_reach; a room's light is seldom its screens')
QVR_TUNABLE(vr_shootlights_attenuation, "0.6") // ... the glass sounds' attenuation (Quake's: 1 normal, 0.5 heard twice as far)
QVR_TUNABLE(vr_gate_transition, "1") // from one level to the next (vr_gatetransition.cpp): through the hub's portal where it leads grows over the view, stays over the load and dissolves into the map; any other way out, the portal's rim over a fade to black (0: the load's own screen)
QVR_TUNABLE(vr_gate_transition_in, "0.45") // ... s until the view is covered: the load begins then
QVR_TUNABLE(vr_gate_transition_out, "0.55") // ... s it takes to dissolve into the map
QVR_TUNABLE(vr_tips_keep_angle, "22") // a tip's floating screen stays within this many degrees of where you look: walked past or looked away from, it comes along at the view's edge (tuttips)
QVR_TUNABLE(vr_tips_line_angle, "50") // ... its cable is drawn, and the screen sits by what it is about, while that is within this many degrees of the view and in sight
QVR_TUNABLE(vr_tips_read_time, "3") // ... seconds a tip must have been up to count as seen: cut short before (another tip, a level left), it shows again
QVR_TUNABLE(vr_tips_flat_size, "1.2") // ... on a flat screen it is still in the view, at the top: its letters' size (1: 1.7% of the window's height a character, capitals as tall as a board's read from across its room: 13 pixels at 1080; 1.2: 16)
QVR_TUNABLE(vr_tips_flat_width, "0.62") // ... the most of the view's width it takes there, its letters smaller to fit
QVR_TUNABLE(vr_tips_flat_bottom, "0.42") // ... how far down the view it may reach (the crosshair at 0.5), its letters smaller to fit
QVR_TUNABLE(vr_tips_flat_gap, "1.5") // ... seconds after one before the next there (a fired one at once)
QVR_TUNABLE(vr_soundmix_guns, "4.5") // the Sound Mixer: your shots and their extra layers (thump, tail, mechanism), dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_enemyfire, "3") // the Sound Mixer: monsters' and grunts' shots, spells and swings, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_explosions, "3") // the Sound Mixer: rockets, grenades, barrels, monsters blowing up, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_impacts, "0") // the Sound Mixer: hits, gibs, gore, bullet and nail impacts, breakage, glass, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_monsters, "0") // the Sound Mixer: monsters' sight, pain, death and idle sounds, their steps and wings, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_body, "-1") // the Sound Mixer: your footsteps, jumps, landing, pain, breathing, swimming, climbing, the rope, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_handling, "-1") // the Sound Mixer: reloads, cocking, holsters, grabbing, throwing, swings, casings, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_items, "-1") // the Sound Mixer: pickups, powerups, keys, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_world, "-1.5") // the Sound Mixer: doors, plats, buttons, teleporters, triggers, traps, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_ambient, "-3.5") // the Sound Mixer: a map's ambients: water, lava, wind, fire, hums, drips, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_weather, "-1") // the Sound Mixer: rain, thunder and the weather's wind, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_physics, "-1") // the Sound Mixer: props knocking, scraping and being grabbed, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_interface, "-2") // the Sound Mixer: menu, notices, secrets, the gadget, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_voice, "1") // the Sound Mixer: the other players' voices, dB (0: as made; docs/vr-port/SOUND_MIX.md)
QVR_TUNABLE(vr_soundmix_doom, "0") // the Sound Mixer: Doom on the wrist, dB (0: as made; docs/vr-port/SOUND_MIX.md)

// Gore > Dynamic Blood - Flow
QVR_TUNABLE(vr_gore_flow_flat_interval, "0.62") // seconds between flow steps on flat ground
QVR_TUNABLE(vr_gore_flow_slope_interval, "0.19") // seconds between flow steps on slanted surfaces
QVR_TUNABLE(vr_gore_flow_wall_interval, "0.14") // seconds between flow steps on vertical walls
QVR_TUNABLE(vr_gore_flow_flat_drain, "0.145") // blood volume drained per step on flat ground (higher: shorter pool)
QVR_TUNABLE(vr_gore_flow_slope_drain, "0.022") // blood volume drained per step on slanted surfaces
QVR_TUNABLE(vr_gore_flow_wall_drain, "0.015") // blood volume drained per step on vertical walls
QVR_TUNABLE(vr_gore_flow_width, "1.0") // width multiplier for primary and branched blood flows
QVR_TUNABLE(vr_gore_flow_volume, "1.0") // starting blood volume multiplier for corpse pools and wall runs
QVR_TUNABLE(vr_gore_flow_wobble, "1.0") // organic meandering twistiness multiplier for flowing rivulets
QVR_TUNABLE(vr_gore_flow_thin_tail, "0.42") // remaining volume fraction below which flow switches to thin tail rivulets
QVR_TUNABLE(vr_gore_flow_max_depth, "3") // max recursive branch depth (0: no branches, 3: primary -> medium -> thin -> fine)
QVR_TUNABLE(vr_gore_flow_ledge_branches, "2") // max extra side rivulets spawned when blood spills over a 90-degree ledge

// Gore > Dynamic Blood - Smearing
QVR_TUNABLE(vr_gore_smear_step, "4.5") // travel distance in world units between smear stamps
QVR_TUNABLE(vr_gore_smear_overlap, "1.95") // length overlap multiplier between consecutive smear stamps
QVR_TUNABLE(vr_gore_smear_width, "1.0") // width multiplier for corpse, gib, prop, and foot blood smears
QVR_TUNABLE(vr_gore_smear_drain, "0.025") // blood charge lost per smear step when dragging a bloody body
QVR_TUNABLE(vr_gore_smear_drops, "0.30") // probability of satellite blood droplets beside each smear stamp

// Gore > Dynamic Blood - Spurts and Gib Trails
QVR_TUNABLE(vr_gore_splat_grow, "0.18") // seconds for blood splats and drops to splash-grow from 10% to 100%
QVR_TUNABLE(vr_gore_splat_trail_dots, "3") // max connecting floor droplets/streaks from hit origin to landing splat (0: off)
QVR_TUNABLE(vr_gore_gib_ribbon, "1") // flying gib blood-waterfall ribbon trails (0: off, 1: on)
QVR_TUNABLE(vr_gore_gib_ribbon_width, "1.0") // thickness multiplier for flying gib blood ribbons
QVR_TUNABLE(vr_gore_gib_ribbon_life, "0.44") // average lifetime in seconds of flying gib ribbon segments
QVR_TUNABLE(vr_gore_gib_ribbon_stain_gap, "0.065") // seconds between world geometry stains under a flying gib (0: off)

// Gore > Dynamic Blood - Impact Mist Haze
QVR_TUNABLE(vr_gore_mist_haze_life, "1.0") // lifetime multiplier for lingering impact mist haze clouds
QVR_TUNABLE(vr_gore_mist_haze_size, "1.0") // puff size multiplier for lingering impact mist haze clouds
QVR_TUNABLE(vr_gore_mist_haze_drops, "1.0") // count multiplier for suspended micro-aerosol droplets in impact mist
QVR_TUNABLE(vr_gore_mist_blast_size, "1.25") // a blast's and a gibbing's mist: its size, times the rest's
QVR_TUNABLE(vr_gore_mist_blast_life, "1.25") // ... how long it lingers, times the rest's

// Gore > Direct Hits and Sawn Corpses
QVR_TUNABLE(vr_gore_direct_dents, "1.25") // a rocket or a grenade going off on a body: its crater's width and depth, times a blast's
QVR_TUNABLE(vr_gore_direct_limbs, "0.75") // ... the chance its kill pops limbs off (the nearest surely) rather than gib the body whole
QVR_TUNABLE(vr_gore_saw_gib_time, "2") // seconds the chainsaw or the drill held in a corpse gibs it whole; a limb coming off starts it again (0: never)
