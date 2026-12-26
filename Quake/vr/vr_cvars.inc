// vr_cvars.inc -- every Quake VR cvar: QVR_CVAR(name, default, flags).
// A setting of the game's balance or of the player's choices says its kind in multiplayer in its flags (vr_cvars.hpp):
// QVR_RULE (the host's value governs every player), QVR_PREF (each player's own, judged by the server:
// vr_clientprefs.cpp's list) or QVR_OWN (the player's own, never sent). Every archived setting on a rule page of the
// menu needs one (vr_serverrules.cpp warns at the first multiplayer game about one without). Names carried over from
// the QSS-based Quake VR engine; defaults are the values the Quake VR releases shipped in id1/config.cfg.

// Gameplay rule changes (opt-in, enabled by quakevr/quakevr.cfg)
// A table, laid out by hand: not clang-formatted, to the end of the file (docs/vr-port/CODE_STYLE.md, "Formatting and clang-tidy").
// clang-format off
QVR_CVAR(vr_gameplayfix_droptofloor, "0", CVAR_NONE)  // corner traces instead of a box sweep
QVR_CVAR(vr_gameplayfix_touchsolids, "0", CVAR_NONE)  // .touch fires for solids, not just triggers
QVR_CVAR(vr_gameplayfix_missilesize, "0", CVAR_NONE)  // missile-vs-monster box extent (0: vanilla 15)
QVR_CVAR(vr_hull_width, "16", CVAR_ARCHIVE | QVR_RULE)            // the player's width against the map and brush models (8-32; 0: Quake's hull 1). vr_hull.cpp, docs/vr-port/HULLS.md
QVR_CVAR(vr_hull_ent_width, "-1", CVAR_ARCHIVE | QVR_RULE)        // the player's width against monsters, players and solid boxes (8-32; 0: Quake's 32; -1: vr_hull_width's)
QVR_CVAR(vr_hull_edge_probe, "1", CVAR_ARCHIVE | QVR_RULE)       // Quake's "over a ledge" friction test (double friction) looks down from your box's leading edge (half its width ahead; Quake: 16), and a point inside a step has floor under it; 0: Quake's (under a stairs' clip ramp that point was inside the steps: walking up slowed to a crawl, a jump there went nowhere)
QVR_CVAR(vr_hull_brushmodels, "1", CVAR_ARCHIVE | QVR_RULE)       // the narrow width against brush models too (doors, lifts, func_walls, external .bsp models), not only the world
QVR_CVAR(vr_hull_holes, "1", CVAR_ARCHIVE | QVR_RULE)       // gaps Quake's 32 box never fit (grates, bars, pillar rows, a lift's edge) closed by invisible blockers for the narrower boxes (yours, narrow monsters'), found at map load (vr_hull_holes.cpp, HULLS.md "Holes"); 0: open, as the compiled widths leave them. Takes effect at the next map load
QVR_CVAR(vr_hull_holes_max, "32", CVAR_ARCHIVE | QVR_RULE)  // vr_hull_holes: gaps narrower than this along x or y are closed (32: Quake's box; wider ones only where hull 1 shows Quake's box can't reach them; between the world and a brush model at most 32). Next map load (vr_hull_holes_rebuild)
QVR_CVAR(vr_hull_holes_min, "8", CVAR_ARCHIVE | QVR_RULE)   // vr_hull_holes: gaps narrower than this are left open (8: the narrowest compiled box gets into none of them)
QVR_CVAR(vr_hull_holes_wide, "48", CVAR_ARCHIVE | QVR_RULE) // vr_hull_holes: the world's gaps from vr_hull_holes_max up to this over a fall, closed only where hull 1 shows Quake's box can't stand reaching them (its shape: a crossbar below, a narrowing); 0 off
QVR_CVAR(vr_hull_holes_diag, "1", CVAR_ARCHIVE | QVR_RULE)  // vr_hull_holes: gaps across slanted bars, rotated grates and round holes too (along the diagonals, under 45.25 = 32 x 1.414), kept only where hull 1 shows Quake's box can't reach them
QVR_CVAR(vr_hull_holes_models, "1", CVAR_ARCHIVE | QVR_RULE) // vr_hull_holes: gaps between two brush models too (two func_walls, a door and a lift's travel), in the world's tree
QVR_CVAR(vr_hull_holes_vert, "1", CVAR_ARCHIVE | QVR_RULE)  // vr_hull_holes: the world's gaps seen from above over a fall (bars at two heights, a louvred grate), kept only where hull 1 shows Quake's box can't stand reaching them
QVR_CVAR(vr_hull_holes_cells, "64", CVAR_ARCHIVE | QVR_RULE) // vr_hull_holes: the most tests a pair of slanted faces gets (cut into cells; past it, the rest is left open)
QVR_CVAR(vr_hull_holes_cell, "2", CVAR_ARCHIVE | QVR_RULE)  // vr_hull_holes: the smallest cell a slanted face's area is cut into (units)
QVR_CVAR(vr_hull_holes_reach, "2", CVAR_ARCHIVE | QVR_RULE) // vr_hull_holes: a blocker that Quake's box (hull 1) can reach into by more than this is left out (units; hull 1 is rounded by a unit or so)
QVR_CVAR(vr_hull_holes_show, "0", CVAR_NONE)           // the gap blockers drawn round the view (vr_hull_holes.cpp): the world's cyan, the world's against a brush model yellow, a brush model's own magenta (moving with it), left out as Quake's box reaches them red; their counts in front of you
QVR_CVAR(vr_hull_holes_show_range, "1024", CVAR_NONE)  // vr_hull_holes_show: blockers this far from the view are drawn (units)
QVR_CVAR(vr_hull_cache, "1", CVAR_ARCHIVE)            // the world's compiled hulls kept on disk (cache/hulls, vr_hull.cpp: trees that took 250 ms or more; vrstart cold 10 s to under 1): 0 compiled at every load; 2 read, then compiled anyway and compared (vr_hull_stats)
QVR_CVAR(vr_hull_async, "1", CVAR_NONE)               // a monster's box size first met in play (no tree from the load: AD's delayed spawns, the test spawner) compiled on the pool while it moves with Quake's hull, not in the frame (ad_tears' 40x88: a 1.3-1.9 s hitch); 0: compiled at its first move, the frame waiting (vr_hull.cpp, "Trees compiled in play")
QVR_CVAR(vr_hull_defer, "1", CVAR_NONE)               // a map load waits for the player's hull trees (standing, crouched, lying: no wait in play) but not the monsters', compiled after it on the pool (a monster moves with Quake's hull meanwhile, seamless); 0: every tree waited for by the load (vr_hull.cpp, loadprof2, hullwait)
QVR_CVAR(vr_load_panel, "1", CVAR_ARCHIVE)            // a map load past its first second shows the loading panel, in the headset and the window, flat and VR (vr_shaderload.cpp; at a start the VR session started early for it), not the runtime's dots: the stage it is in, in words, over a bar (its count: entities, model lighting, models, sounds; else the stages done; flatloadbar), and a wait for its world's collision what is being built (vr_hull.cpp settle: vrstart's first load after it changed, ~45 s on a Quest 3); 0: nothing shown
QVR_CVAR(vr_load_panel_shot, "0", CVAR_NONE)          // test aid: the loading panel's image saved as screenshots/load_panel.png the first time a collision wait's progress reaches this share (0.5: half way), then back to 0 (hullwait); while set, every map load's panel shows from its start and is saved once a counted stage reaches it, as screenshots/load_panel_<entities|lightgrid|models|sounds>.png (flatloadbar; vr_shaderload.cpp)
QVR_CVAR(vr_hull_keep, "1", CVAR_ARCHIVE)             // maps whose brushes and compiled hulls are kept in memory for a load of the same map again (a death's reload, restart, a changelevel back; 0: off)
QVR_CVAR(vr_body_monster_inset, "4", CVAR_ARCHIVE | QVR_RULE)     // units (0-12) each level side of the player's box and a monster's comes in where the two bodies meet (both ways; twice as close face to face): the map, monsters against monsters, shots and melee keep their boxes (vr_bodycontact.cpp)
QVR_CVAR(vr_enemy_melee_arc, "1", CVAR_ARCHIVE | QVR_RULE)        // a monster's melee blow lands on you only inside the arc ahead of it on its hit frame, it starts a melee attack only facing you (else it turns first), and while swinging it turns at most vr_enemy_melee_turn a frame; 0: Quake's reach-only blows (and no growth with size) (fight.qc VR_MeleeArc_Hits; archive/ROUND22.md "Melee arc", "Enemy Melee menu")
QVR_CVAR(vr_enemy_melee_kind, "1", CVAR_ARCHIVE | QVR_RULE)       // each kind's own arc and reach multipliers (fight.qc VR_MeleeArc_Kind: a knight's arc 0.85, every other 1); 0: size alone
QVR_CVAR(vr_enemy_melee_arc_show, "0", CVAR_NONE)      // each melee monster after you within 600 units draws its arc (its sweeping blows' too once seen) and reach on the floor, red with you inside, green outside, orange inside a sweeping blow's only; 2: also printed once a second (meleearc: show) (fight.qc VR_MeleeArc_ShowFrame, vr_bodycontact.cpp meleeArcDraw)
QVR_CVAR(vr_enemy_melee_arc_debug, "0", CVAR_NONE)      // each monster blow's angle off its facing, its arc and reach, and whether it landed, printed (meleearc:)
QVR_CVAR(vr_test_aimcone, "0", CVAR_NONE)               // the aim cone test (vr_aimcone_test.qc; Debug > Tests > Holding Enemies): distance * 1000 + degrees (300060: 300 units, 60 deg; degrees alone: 300 units): the nearest monster set that far from you, after you, its ranged attack started, and you held that many degrees off its facing (to its right) until the attack ends; then one "aimcone: result" line (shots, waits, bends, hits)
QVR_CVAR(vr_test_humlook_dye, "-1", CVAR_NONE)          // (tests: vr_attrs_test.qc 234) set by vr_humlook_dyetest (vr_humlook.cpp): its failed checks (-1 not run)
QVR_CVAR(vr_test_humlook_scheme, "-1", CVAR_NONE)       // (tests: vr_humscheme_test.cpp 276) set by vr_humlook_schemetest (vr_humlook.cpp): its failed checks (-1 not run)
QVR_CVAR(vr_test_humlook_glow, "-1", CVAR_NONE)        // (tests: vr_attrs_test.qc 234) set by vr_humlook_glowtest (vr_humlook.cpp): its failed checks (-1 not run)
QVR_CVAR(vr_test_humlook_glow_share, "-1", CVAR_NONE)   // (tests: 234) ... and the drawn elites' marker strength by their light, the mean share (vr_elite_glow_light_adapt; -1 none drawn)
QVR_CVAR(vr_test_meleearc, "0", CVAR_NONE)           // the melee arc test (vr_meleearc_test.qc; Debug > Tests > Holding Enemies): the nearest monster set 56 units from you and after you: 1 facing you, 2 facing away, 3 facing you and you step aside when it swings; 4 s, then a "meleearc:" summary
QVR_CVAR(vr_enemy_aim_cone, "1", CVAR_ARCHIVE | QVR_RULE)          // a monster's ranged shot (a grunt's, an ogre's grenade, a scrag's spit; not homing ones, not bosses) leaves along its facing bent toward you at most its aim cone (pitch free), and with you outside its fire cone it waits (turning) up to vr_enemy_aim_delay first; 0: Quake's shots, straight at you whatever its facing (vr_aimcone.qc; archive/ROUND22.md "Ranged aim cone")
QVR_CVAR(vr_enemy_aim_narrow, "1", CVAR_ARCHIVE | QVR_RULE)         // the aim and fire cones' multiplier for hitscan and fast shots (grunts, enforcers, gremlins, scourges, the expansions' gunners)
QVR_CVAR(vr_enemy_aim_wide, "2", CVAR_ARCHIVE | QVR_RULE)           // the aim and fire cones' multiplier for lobbed and slow shots (an ogre's grenade, a scrag's spit, a death knight's magic, a zombie's flesh)
QVR_CVAR(vr_enemy_aim_show, "0", CVAR_NONE)              // each ranged monster after you within 1000 units draws its aim cone (red with you inside: its shot hits) and fire cone (orange: it fires, bent; green outside: it waits) at its middle; 2: also printed once a second (aimcone: show) (vr_aimcone.qc VR_AimCone_ShowFrame, vr_bodycontact.cpp aimConeDraw)
QVR_CVAR(vr_enemy_aim_debug, "0", CVAR_NONE)             // each monster shot's angle off its facing, its cones, and whether it waited or was bent, printed (aimcone:)
QVR_CVAR(vr_enemy_melee_space, "16", CVAR_ARCHIVE | QVR_RULE)      // units (0-48) a monster attacking you in melee (its charge, its blow) is kept from your head (level, to its box), pushed back smoothly; 0: off (vr_bodycontact.cpp; vr_enemy_melee_space_status)
QVR_CVAR(vr_hull_hit_width, "24", CVAR_ARCHIVE | QVR_RULE)        // the player's width that shots, missiles and splash traces hit (not bodies moving: vr_hull_ent_width) (8-32; 0: Quake's 32)
QVR_CVAR(vr_hull_hit_head, "1", CVAR_ARCHIVE | QVR_RULE)          // ... and their box reaches only to the top of his head (the headset's, 5 units over it): crouched behind cover, shots over it miss; monsters' bullets aim no higher than 70% of it; 0: Quake's height, standing or not
QVR_CVAR(vr_hit_player_shape, "1", CVAR_ARCHIVE | QVR_RULE)       // shots, missiles and thrown things meet the other players' bodies as drawn (head, torso, arms, legs: vr_playerhit.cpp), not their boxes; positional damage by the part met (0: the box)
QVR_CVAR(vr_crouch_sight, "1", CVAR_ARCHIVE | QVR_RULE)          // ... crouched (a crouched box), monsters' sight looks for you at your real eyes (QC ai.qc VR_SightOfs; AD's monsters too: vr_ad_player.qc), not a standing player's: hidden behind low cover; 0: Quake's eye height always
QVR_CVAR(vr_crouch_height, "36", CVAR_ARCHIVE | QVR_RULE)         // ... the lowest crouched box's height in units (24 to Quake's 56 less 4): your eyes under it, that box
QVR_CVAR(vr_crouch_step, "8", CVAR_ARCHIVE | QVR_RULE)            // ... then a box every this many units taller up to 52 (36, 44, 52: your eyes under one, that one; over all, standing); 0: that one crouched height alone
QVR_CVAR(vr_crouch_speed, "1", CVAR_ARCHIVE | QVR_RULE)           // crouched (your eyes under the tallest crouched box, vr_crouch_height/_step: 52; fully 8 units lower), the stick's most speed is vr_crouch_speed_scale of it (a headset's real crouch: every speed the stick asks, walking too: armsprint3), and always under the stealth AI's footsteps (vr_stealth_run_speed, 90% of it); eased in and out (vr_hull.cpp VR_CrouchSpeedMax); jumps, falls, knockback, movers untouched
QVR_CVAR(vr_crouch_speed_scale, "0.5", CVAR_ARCHIVE | QVR_RULE)  // ... times the most speed (sv_maxspeed after stamina and carrying) crouched (0.2-1); a headset's real crouch: times the stick's asked speed too (the walk, the arm-swing sprint's base and top), so crouching always slows
QVR_CVAR(vr_prone, "1", CVAR_ARCHIVE | QVR_RULE)                  // lying down: your eyes under vr_prone_eye over your feet (a headset: lie down for real; flat-screen: vr_flat_key_prone / vr_prone_toggle), your box is vr_prone_height, you crawl at vr_prone_speed_scale, no jumping, the body lies flat behind your head (vr_hull.cpp, vr_avatar_pitch.cpp; ROUND24 "Lying down and crawling"); 0: never
QVR_CVAR(vr_prone_eye, "18", CVAR_ARCHIVE | QVR_RULE)             // ... lying down when your eyes are under this many units over your feet (8 to the tallest crouched height less 4, 48 at the defaults; until 2026-11-08 the lowest crouched height less 2, and 18; then his 22 until crouchpose, 2026-12-01: a deep crouch (his replay: eyes 21..25) went in and out of lying down, the ammo pouch under the floor and the feet thrown back; 18 is about 0.5 m, between a deep crouch and lying on the floor, 6..15); up again once they are vr_prone_rise_margin over this or the box's top (the higher) and the lowest crouched box fits
QVR_CVAR(vr_prone_rise_margin, "2", CVAR_ARCHIVE | QVR_RULE)     // ... units your eyes rise over vr_prone_eye (or the lying box's top, the higher) before you get up (2 to 16): a wider gap keeps a high Lying Down Below from flickering
QVR_CVAR(vr_prone_height, "16", CVAR_ARCHIVE | QVR_RULE)          // ... your box's height lying down, in units: its own box (12 to the lowest crouched height less 4; until 2026-11-08 24, the crouch's lowest)
QVR_CVAR(vr_prone_speed_scale, "0.3", CVAR_ARCHIVE | QVR_RULE)    // ... the stick's most speed lying down, times your top speed (0.1-1), eased in and out like the crouch's
QVR_CVAR(vr_prone_crawl, "1", CVAR_ARCHIVE | QVR_RULE)            // ... VR: crawl with the arms: a hand planted on the floor (or coming down to it) and pulled back towards you drags you the other way (pulled back: forward; pushed ahead: back; sideways: sideways; vr_physics_water.cpp VR_AfterCrawlMove; ROUND24 "Crawling with the arms"); tracked hand motion only (vr_handsource_gate), not a weapon's hand whose trigger fires, an empty hand in the pose vr_prone_crawl_hand says; 0: the stick alone
QVR_CVAR(vr_prone_crawl_hand, "1", CVAR_ARCHIVE | QVR_RULE)       // ... an empty hand pulls: 1 closed (its grip or trigger held: a fist; his note 2026-11-08), 2 open, 0 either; a hand holding a weapon or a thing always does
QVR_CVAR(vr_prone_stick_scale, "0.25", CVAR_ARCHIVE | QVR_OWN)   // ... VR, lying down with vr_prone_crawl on: the stick's crawl speed times this (on top of vr_prone_speed_scale; 0 none, 1 all; like vr_swim_stick_speed): the arms do most of it
QVR_CVAR(vr_prone_crawl_gain, "1.25", CVAR_ARCHIVE | QVR_RULE)    // ... how far a pull drags you, times the hand's own travel (1: as a hand gripping the floor, exactly; 2.5 until 2026-11-08: his 1.25)
QVR_CVAR(vr_prone_crawl_min_speed, "0.3", CVAR_ARCHIVE | QVR_RULE) // ... m/s a hand must move along the floor to pull (slower: resting, aiming)
QVR_CVAR(vr_prone_crawl_plant_height, "1", CVAR_ARCHIVE | QVR_RULE) // ... units over your feet under which a hand's lowest point (its knuckles or fingers) is on the floor and can start a pull (coming down to it, 1.5 more); a pull goes on under 1.5 over this (0 .. 12; until 2026-11-08 10 from the controller, its height and twice it: configVersion 223 resets it)
QVR_CVAR(vr_prone_crawl_friction, "3", CVAR_ARCHIVE | QVR_RULE)   // ... how quickly the crawl's momentum dies between pulls (per second: 3 glides about a third of a second)
QVR_CVAR(vr_prone_crawl_max_speed, "120", CVAR_ARCHIVE | QVR_RULE) // ... units/second the arms' crawl can reach
QVR_CVAR(vr_prone_crawl_haptic, "0.3", CVAR_ARCHIVE | QVR_OWN)   // ... a short pulse in the hand as it plants for a pull, this strong (0 none); its palm's slap on the floor too (vr_physsound_grab)
QVR_CVAR(vr_prone_crawl_debug, "0", CVAR_NONE)         // ... 1: print each pull (hand, how far it went, the speed it gave) and each hand's lowest point over the feet as it plants (its pose: empty or holding, open or closed); 2: every frame each hand's lowest point; 3: and the gates (speed, synthesized, pose, ground, the move's bits)
QVR_CVAR(vr_prone_body_angle, "90", CVAR_ARCHIVE)      // ... the most degrees the body turns forward about the neck lying down (0 .. 100): it turns until the hips rest vr_prone_hip_floor over the floor (90: flat behind the head)
QVR_CVAR(vr_prone_body_time, "0.6", CVAR_ARCHIVE)      // ... seconds lying down and getting up take (the body's turn; flat-screen, the view's drop too) (0.1 .. 3)
QVR_CVAR(vr_prone_hip_floor, "3.5", CVAR_ARCHIVE)      // ... units the hips (the pelvis joint) rest over the floor lying down: the body turns about the neck until they are there, the chest propped on the elbows when the eyes are higher (0 .. 10; at most vr_prone_body_angle)
QVR_CVAR(vr_prone_leg_reach, "0.997", CVAR_ARCHIVE)    // ... lying down, the legs reach this share of their length from the hip to the feet on the floor behind (0.85 .. 1; 1: dead straight)
QVR_CVAR(vr_prone_foot_lift, "2.5", CVAR_ARCHIVE)      // ... lying down, the ankles this many units over the floor, the shins and feet resting on it rather than sunk into it (0 .. 6; 0 until 2026-11-08, his note: the feet and lower legs overlapped the floor)
QVR_CVAR(vr_prone_elbow_out, "1", CVAR_ARCHIVE)        // ... lying down, the elbows flare out to the sides and down to the floor instead of where the turned chest's own pole takes them (up past the head aiming down the sights: his note 2026-11-08), this share (0 .. 1)
QVR_CVAR(vr_prone_roll, "1", CVAR_ARCHIVE)             // ... lying down in a headset, the body's roll read from the head and hands (belly, a side, the back: vr_proneroll.cpp): the drawn body rolls, the ammo pouch is out of reach belly down only (0: belly down always, the pouch never blocked)
QVR_CVAR(vr_lowceil, "1", CVAR_ARCHIVE | QVR_RULE)                // VR, lying down or crouched: getting up for real where the ceiling over your box leaves no room (a vent, a low tunnel) keeps your box as it is and holds you where you are (no stick, crawl, room-scale step or teleport; your hands touch nothing over your box), the view dark and blurred while your eyes are past the ceiling, a message says to get back down; back down, it clears (his notes 2026-11-10). 0: off (the box still kept)
QVR_CVAR(vr_lowceil_margin, "2", CVAR_ARCHIVE | QVR_RULE)         // ... units under the ceiling your eyes may come before it holds you (0-16)
QVR_CVAR(vr_lowceil_hysteresis, "3", CVAR_ARCHIVE | QVR_RULE)     // ... units further under that your eyes go back before it lets you go (0-16; in the 20-high vent: held from 18, free under 15)
QVR_CVAR(vr_lowceil_fade, "0.2", CVAR_ARCHIVE | QVR_RULE)         // ... seconds the view takes to darken and to clear again (0-2; 0: at once)
QVR_CVAR(vr_lowceil_dark, "0.95", CVAR_ARCHIVE | QVR_RULE)        // ... how dark the view goes (0-1): nearly black, the room past the ceiling barely seen
QVR_CVAR(vr_lowceil_blur, "1", CVAR_ARCHIVE | QVR_RULE)           // ... how blurred (0-4; 0 none)
QVR_CVAR(vr_lowceil_message, "1", CVAR_ARCHIVE | QVR_RULE)        // ... the message in front of your eyes ("Lie back down", "Crouch back down"); 0 none
QVR_CVAR(vr_flat_key_crouch, "c CTRL BBUTTON", CVAR_ARCHIVE) // flat-screen: the crouch (and the slide, running) while held: C and Left Ctrl (his words 2026-11-25; Left Ctrl alone before), up to two bind names with a space between (every vr_flat_key_* takes two: flatplay::keySlots); "" none. Their binds do not run in flat play (CTRL +attack, c +movedown) unless vr_flat_crouch_fire
QVR_CVAR(vr_flat_key_prone, "x ABUTTON_ALT", CVAR_ARCHIVE)        // flat-screen: the key that lies down and gets up again (a toggle: vr_prone_toggle), by its bind name; "" none
QVR_CVAR(vr_mhull, "1", CVAR_ARCHIVE | QVR_RULE)                // monsters move against walls with the widths below (compiled hulls, vr_hull.cpp; HULLS.md "Monsters"); 0: Quake's hulls 1 and 2
QVR_CVAR(vr_mhull_ents, "1", CVAR_ARCHIVE | QVR_RULE)              // ... and a width narrower than a monster's own box meets other bodies (the player, monsters, solid boxes) too, both ways
QVR_CVAR(vr_mhull_ledges, "1", CVAR_ARCHIVE | QVR_RULE)            // ... and SV_CheckBottom's ledge test takes the narrow box's corners (0: Quake's box's)
// Per class (vr_mhull_<monster>): quakevr/data/monsters.txt's hull (vr_monsterdata.inc).
QVR_CVAR(vr_gameplayfix_tossfall, "0", CVAR_NONE)     // resting items and weapons fall when their support goes
QVR_CVAR(vr_pickup_scale, "1", CVAR_NONE)             // weapons (classic models: vr_pickup_prop_models 0), armour, powerups and keys drawn smaller, on the floor
QVR_CVAR(vr_pickup_prop_models, "1", CVAR_ARCHIVE | QVR_RULE)   // the map's weapons drawn as the weapons you hold and drop (their v_ models at their size, not vr_pickup_scale, spinning about their middle), 0 the classic g_ models; next map
QVR_CVAR(vr_unstick, "1", CVAR_ARCHIVE)             // a player found inside the map or a door, button or lift is moved to the nearest free spot (vr_unstick.cpp); 0: Quake's small nudge only
QVR_CVAR(vr_closequarters, "1", CVAR_ARCHIVE | QVR_RULE)                  // close-quarters slowdown (vr_closequarters.cpp): walking straight at a live enemy near it is gradually slowed; strafing past it keeps (nearly) full speed
QVR_CVAR(vr_closequarters_live, "1", CVAR_ARCHIVE)             // only fully live enemies count: not one in ragdoll or active ragdoll form (knocked down, staggering, held, rising)
QVR_CVAR(vr_closequarters_start, "1", CVAR_ARCHIVE)          // metres from your centre to the nearest live enemy's box (horizontally) where it starts
QVR_CVAR(vr_closequarters_end, "0", CVAR_ARCHIVE)             // metres: at this and nearer it is full (your body touches a grunt at about 0.6)
QVR_CVAR(vr_closequarters_min, "0.8", CVAR_ARCHIVE)             // the part of your move straight at it times this at End Radius (1: none)
QVR_CVAR(vr_closequarters_strafe, "0.85", CVAR_ARCHIVE)         // the sideways part of your move times this at End Radius (1: none)
QVR_CVAR(vr_closequarters_angle, "45", CVAR_ARCHIVE)            // degrees off straight at it still counted fully as towards it
QVR_CVAR(vr_closequarters_angle_falloff, "75", CVAR_ARCHIVE)    // degrees off it past which a move counts as not towards it at all (between: less and less)
QVR_CVAR(vr_closequarters_brake, "1", CVAR_ARCHIVE)             // your own momentum towards it braked too (on the ground, not shoved or knocked back): its part towards it eased down to the slowed move's
QVR_CVAR(vr_closequarters_braking, "60", CVAR_ARCHIVE)          // m/s^2: how fast that brake sheds it at End Radius straight at it (less further out and further off it)
QVR_CVAR(vr_slope_walk, "1", CVAR_ARCHIVE | QVR_RULE)          // standing on a walkable slope, gravity only presses you into it (none of it pulls you downhill): with the stick pushed a little you walk up slopes and stairs' ramps from a standstill (Quake: under about a quarter stick you never got going); flat floors unchanged; 0: Quake's
QVR_CVAR(vr_unstick_monsters, "1", CVAR_ARCHIVE)     // a monster (any live walking body) inside the map or a door, lift or wall, not moving, for vr_unstick_monsters_time is moved to the nearest free spot (vr_unstick.cpp; developer 1 prints each); 0: it stays stuck
QVR_CVAR(vr_unstick_monsters_time, "1", CVAR_ARCHIVE) // ... seconds inside before it is moved
QVR_CVAR(vr_debug_walkmove, "0", CVAR_NONE)       // each of the first player's walk moves printed (SV_WalkMove: its slide, the step up's, the planes met, the velocity), for a "can't walk up there" report

// Precise hit detection (vr_hitmodel.cpp; ROUND21 "Precise hit detection (models, not boxes)"): shots, missiles, the
// grappling hook, melee blows and thrown things meet a monster's model as drawn (grown by the tolerance), not Quake's box.
QVR_CVAR(vr_hit_tolerance_melee, "2", CVAR_ARCHIVE | QVR_RULE)   // for melee blows and shoves (on top of the striking points' own thickness, 3 units)
QVR_CVAR(vr_debug_sound_log, "0", CVAR_NONE)          // each sound the server starts printed ("sndlog: t <time> ent <n> <classname> chan <c> <sample> vol <v>", dropped ones and why: vr_server.cpp VR_SoundLog); 2: not the players'
QVR_CVAR(vr_debug_headvel, "0", CVAR_NONE)             // a test lunge: the head's velocity forced to this many m/s along where it looks (a VR headbutt without a headset lunge)
QVR_CVAR(vr_debug_hits, "0", CVAR_NONE)             // each precise hit drawn (the model as drawn then, the triangle hit, the point on the model) and printed; 2: also the shots through a box that missed the model
QVR_CVAR(vr_debug_melee_blades, "0", CVAR_NONE)       // each hand's blow line (the hand to the tip; white idle, yellow fast enough to strike, red a blow just landed), the lines its sweep tested over the last frames and the blade's swept surface fading out, a hammer's or mace's head box, a red dot and the damage where a blow landed (QC VR_Melee_Show, vr_meleeshow.cpp); nothing sent or drawn when 0
QVR_CVAR(vr_hitmodel_cachestress, "0", CVAR_NONE) // each hit model's data dropped from the model cache once the next is loaded (the eviction a small cache makes); the meshes must come out the same (hash)

// Throwing (vr_throw.cpp, docs/vr-port/THROWING.md): the controller's own speed at its peak, in the
// window before the moment of release (vr_throw_window), smoothed over vr_throw_peak_span seconds either
// side; the wrist's spin adds to it only above vr_throw_ang_threshold rad/s, by vr_throw_ang_factor. All
// in seconds of the samples taken as a signal in time: the same throw at any frame rate (2026-10-06).
// A throw's spin (and a wrist flick's speed through the lever arm), 1: from the controller's turn between tracking samples
// (vr_hands.cpp poseSpin); 0: the runtime's angular velocity, which OpenXR gives in the tracking space but
// VirtualDesktopXR 1.0.10 gives in the controller's own frame (takes of 2026-09-29: 0.97 against the turn in the
// controller's frame, 0.3-0.5 in the tracking space): a flick facing anywhere but the play space's front then spun
// the throw about another axis (an upright axe flicked end over end left the hand cartwheeling sideways). vr_angvel_frame
// now puts the runtime's in the tracking space too (both agree on any runtime; the turn leads the runtime's by about 2 samples).
QVR_CVAR(vr_throw_slowmo_stroke_time, "0.09", CVAR_ARCHIVE | QVR_RULE) // real seconds: in slow motion (bullet time, not Sandevistan), a throw's speed and spin are its controller's in the player's real time times a gain its stroke's tempo (its path up to the release over its peak speed) tells (archive/ROUND22.md, "Bullet-time throws: the stroke's tempo"): this is a full arm stroke's (0.5 m) at real speed, shorter strokes' less (0.6 of it for none); a stroke whose tempo is longer than its path's was made that many times slower, its speed raised as much, up to 1/timescale. Lower: slowed throws reach full strength sooner, real-speed ones are raised a little more
QVR_CVAR(vr_throw_slowmo_real_strength, "0", CVAR_ARCHIVE | QVR_RULE) // 1: in slow motion, every throw as strong as the same motion at full speed (the controller's real speed and spin): never raised by the stroke's gain, a throw made slowly with the world goes as slowly as it was made; 0: raised by the stroke's tempo (vr_throw_slowmo_stroke_time)
QVR_CVAR(vr_throw_spin_from_pose, "1", CVAR_ARCHIVE | QVR_RULE)
// The frame of the controllers' angular velocity from the runtime (vr_angvel.cpp; archive/ROUND21.md, "The runtime's angular
// velocity frame"): -1 auto (the runtime's name, then its samples: VirtualDesktopXR 1.0.10 gives the controller's own
// frame), 0 the tracking space as OpenXR says (as before 2026-10-01), 1 the controller's frame, 2 none: from the
// controller's turn between samples. Every consumer (melee's hand velocity, the hand calibration, flick reload, throws)
// gets it in the tracking space.
QVR_CVAR(vr_angvel_frame, "-1", CVAR_ARCHIVE | QVR_RULE)
// The controller's frame (vr_angvel_frame 1): the grip pose turned this many degrees about its x axis (fitted on the
// author's VirtualDesktopXR takes, Quest Touch).
// Prints each hand's angular velocity fix while it turns faster than 4 rad/s: the frame in use, the detection's
// evidence, the runtime's vector and the fixed one against the pose's turn (cosines), the hand's speed before and after.
QVR_CVAR(vr_debug_angvel, "0", CVAR_NONE)
QVR_CVAR(vr_debug_throw, "0", CVAR_NONE)           // print each throw's estimate (2: and its timing)
QVR_CVAR(vr_debug_embed, "0", CVAR_NONE)          // Embedded Blades on screen: why each blade did or did not stick or came out, and each blade drawn (axestick::debugDraw)
QVR_CVAR(vr_debug_axestick, "0", CVAR_NONE)       // print each thrown axe's blade meeting something: stuck (how deep, at what angles) or why not
QVR_CVAR(vr_debug_missiles, "0", CVAR_NONE)        // print each missile's hit (rockets, nails, grenades...): what it met, where, the surface's normal; a solid prop met: its drawn box as it stands
QVR_CVAR(vr_debug_shots, "0", CVAR_NONE)           // print each hitscan shot: where it starts, its direction, what its pellets hit; each prop a shot pushes
QVR_CVAR(vr_debug_damage_numbers, "0", CVAR_NONE)  // every hit on anything that takes damage: its number floating where it struck, and a line in the console (as the training dummy's)
// Release: the runtime's grip button lets go late. With vr_throw_release 1 the analog grip lets
// go once it drops vr_throw_release_drop below its peak while the hand moves faster than
// vr_throw_release_speed m/s (a throw), or below vr_throw_release_floor anyway; it grabs again
// above vr_throw_grab_press. Controllers without an analog grip keep the button.
QVR_CVAR(vr_throw_release, "1", CVAR_ARCHIVE | QVR_RULE)
// Gameplay scaling (QC): speeds up to vr_throw_gain_lo m/s leave the hand as they are (drops,
// passes), rising smoothly to vr_throw_gain_max times at vr_throw_gain_hi; a weapon's weight
// slows it by vr_throw_weight_influence of its old multiplier.
// Throws by weight (weight::throwVelocity; archive/ROUND21.md, "Throws by weight"): a thing's release speed is limited by its mass,
// as a human's: up to vr_throw_mass_light kg (a grenade, the axe) at most vr_throw_max_speed m/s, heavier things less, as
// (light / mass)^vr_throw_mass_exp (0.5: the same energy; 1: the same impulse). The limit is soft: the speed rises as the
// hand's up to vr_throw_mass_knee of it, then eases towards it. A wrist flick (the part of the throw the hand's turn
// about the wrist gives, vr_throw_wrist_dist metres behind the controller's point) keeps all of its speed up to
// vr_throw_flick_mass kg, (flick mass / mass) of it beyond. Two hands throw as if the thing weighed
// 1 / vr_throw_2h_strength as much (a heavy thing farther, the light ones no faster). Always on (its switch,
// vr_throw_mass_model, retired 2026-10-16).
QVR_CVAR(vr_throw_wrist_dist, "0.07", CVAR_ARCHIVE | QVR_RULE)   // metres from the wrist to the controller's point (the flick's lever)
// The spin a throw gives (the hand's turn; a prop held in both, its own), limited by mass as its speed is (weight::throwSpin):
// up to vr_throw_flick_mass kg the whole vr_throw_spin_max, heavier things (flick mass / mass)^this of it (two hands: as if
// vr_throw_2h_strength times lighter), soft from vr_throw_mass_knee. 1: a wrist's torque turning its inertia (the explosive
// box, 40 kg, 1.3 rad/s one-handed, 2.5 two); 0: off.
// Wall buttons (QC buttons.qc; archive/ROUND21.md, "Wall buttons: weapons and thrown things press them"): a hand presses one, and
QVR_CVAR(vr_button_throw, "1", CVAR_ARCHIVE | QVR_RULE)           // 1: a thing thrown at a button (a weapon, a rock, a box, a gib) presses it; shot buttons are shot, as in Quake
QVR_CVAR(vr_debug_wallbuttons, "0", CVAR_NONE)         // print each wall button pressed: what pressed it and how (hand, weapon, thrown thing and its speed, stepped on); 2: also each held weapon's line every frame; needs developer
// Throws' hits by weight (weight::throwHitSpeed, throwDamage; archive/ROUND21.md, "Heavy throws' hits, spin and two-handed
// throws"): the hit speed above and the damage's speed scale (a thrown weapon's base at 700/120 m/s, in proportion) are
// times its heavy leniency (vr_weight_lenient*) and, for a thing too heavy to be thrown vr_throw_hit_top m/s one-handed
// (throws by weight), its top speed over that (at least vr_weight_lenient_min): a hard throw of a heavy thing hurts
// as a hard throw of a light one. Just over the hit speed, the damage eases in: vr_throw_hit_ramp_floor of it at the hit
// speed, all of it vr_throw_hit_ramp (a share of the hit speed) above. 0 and 0: as before 2026-10-02 (heavy leniency
// only, the whole damage at once).
// Two-handed throws (NOTES.md vrfiringrange_2026-10-02_00-54-03: a gib thrown with both hands burst on one's follow-through
// punch): neither hand strikes for vr_throw_2h_nomelee s after a two-handed throw (the hand let go first from just before,
// within vr_throw_2h_window), and what was thrown can't be struck by the thrower's hands for
// vr_throw_2h_melee_immune s. 0: off.
// One throw for props and weapons (QC vr_carry.qc, "One throw"; archive/ROUND22.md, "One throw for props and weapons"). Seconds
// between the two hands letting go (a prop's grips, a weapon's foregrip) that still make a two-handed throw (was
// vr_carry_two_hands_window 0.1 for props, plus 0.05 on the server; 0.3 hard-coded for weapons).
// Share of your own velocity a thing you throw or let go of (a prop, a weapon) takes with it (was vr_carry_throw_inherit 1
// for props, all of it for weapons; 0: none).
QVR_CVAR(vr_throw_inherit, "0.9", CVAR_ARCHIVE | QVR_RULE)
// A gib let go of by one hand: the other hand's touch doesn't burst it for vr_gib_letgo_spare s (NOTES.md
// vrfiringrange_2026-10-02_15-38-26: the other hand alongside the throw; the hand that let go: 0.4 s). 0: off.
// Thrown axes stick (vr_axestick.cpp, Quake/game/vr_axestick.cpp): one whose blade goes into something first, fast enough and
// square enough, sticks in it (the level, a door, a prop, a monster: it rides with it); a hand or a force grab pulls it out.
QVR_CVAR(vr_axestick, "1", CVAR_ARCHIVE | QVR_RULE)             // on
// Embedded blades (vr_axestick.cpp, Quake/game/vr_axestick.cpp; archive/ROUND23.md, "Embedded blades"; Combat > Embedded Blades): off
// restores thrown axes as they were and nothing else sticks.
QVR_CVAR(vr_embed, "1", CVAR_ARCHIVE | QVR_RULE)                // on (his decision 2026-11-08); 0: axes alone
QVR_CVAR(vr_attach_snap_radius, "5", CVAR_ARCHIVE | QVR_RULE)  // weapon attachments (QC vr_attach.qc): how near (units) an attachment's mount comes to a gun's mount in the other hand to snap on
QVR_CVAR(vr_attach_snap_angle, "50", CVAR_ARCHIVE | QVR_RULE)  // and within how many degrees of the gun's way it must point
QVR_CVAR(vr_attach_pull_radius, "6", CVAR_ARCHIVE | QVR_RULE)  // how near (units) the empty hand grips an attachment on the other hand's gun to pull it off
QVR_CVAR(vr_attach_pull_button, "1", CVAR_ARCHIVE | QVR_RULE)  // 1: pulled off by that hand's B/Y with its grip held (a grip there alone is the gun's two-handed grip); 0: by the grip alone
QVR_CVAR(vr_attach_mount_show, "1", CVAR_ARCHIVE)               // bayomounts: the bayonet's mount drawn on every weapon a bayonet fits (progs/bayonet_mount.mdl at its att1 mount, Weapon Offsets mnt_*): 1 always; 2 not while an attachment is on it; 0 never
QVR_CVAR(vr_attach_mount_dist, "1500", CVAR_ARCHIVE)            // bayomounts: lying and carried guns' mounts drawn within this many units of the view (the nearest 32)
// mountoffs (his 2026-11-28): every weapon's bayonet and dagger placed from its gun's mount (Weapon Offsets mnt_*) by these,
// then by the gun's own att1_*/att2_* (vr_attach.cpp mount): in the mount's units (the bayonet's) and axes (forward along
// its blade, left, up), turned pitch up, yaw left, roll about the blade (degrees), scaled (Weapon Offsets > Attachments)
QVR_CVAR(vr_attach_bayonet_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_bayonet_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_bayonet_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_bayonet_pitch, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_bayonet_yaw, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_bayonet_roll, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_bayonet_scale, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_dagger_x, "-1", CVAR_ARCHIVE)        // (the dagger's grip behind and under the bayonet's socket: his mount, 2026-11-30; -2.79 / 0.339 / -1.47 before)
QVR_CVAR(vr_attach_dagger_y, "0.48", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_dagger_z, "-0.7", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_dagger_pitch, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_dagger_yaw, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_dagger_roll, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_dagger_scale, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_attach_daggers, "1", CVAR_ARCHIVE | QVR_RULE)      // Daggers as Bayonets (daggerattach; his 2026-11-27, on for testing): 1 the dagger in a hand goes on the other hand's shotgun or super shotgun as its bayonet (brought to the mount; flat: the Attach key); 0 not (one already on still comes off)
QVR_CVAR(vr_attach_probe, "0", CVAR_NONE)              // 1: the client writes the main hand's drawn attachment tip into vr_attach_probe_x/y/z every frame (the tests: QC vr_attach_test.qc)
QVR_CVAR(vr_attach_probe_drawn, "0", CVAR_NONE)         // with vr_attach_probe 1: 1 while the main hand's gun has an attachment drawn
QVR_CVAR(vr_attach_probe_x, "0", CVAR_NONE)             // its tip in the world (x)
QVR_CVAR(vr_attach_probe_y, "0", CVAR_NONE)             // (y)
QVR_CVAR(vr_attach_probe_z, "0", CVAR_NONE)             // (z)
QVR_CVAR(vr_embed_fire, "1", CVAR_ARCHIVE | QVR_RULE)           // embedfire (his VR note 2026-11-26 20:24): a weapon stuck in a body that you hold fires there when weapons.txt embed_fire says it can (the Crystal Lance; QC vr_propfire.qc); 0 never
// Blade Hold Strength (his 2026-11-08): how hard a hand on a blade stuck in a body moves it, all at once: times every Moving:
// force and lift (QC VR_Embed_Spring), the stance's give, and the spring's stiffness (its Hz by the square root: its N per
// m times this).
QVR_CVAR(vr_embed_hold_strength, "1", CVAR_ARCHIVE | QVR_RULE)
// meleedisarm (a player's feedback 2026-12-11, MELEE_AUDIT_1211.md part 2): 1 a blow by the tip is a stab only with the tip
// moving along the blade and the hand driving it (vr_embed_stab_along, vr_embed_stab_thrust), so a slash never lodges; a
// blade stuck by a blow that the arm pulls past its reach within vr_embed_followthrough_time comes back to the hand. 0 as before.
QVR_CVAR(vr_embed_keepblade, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_embed_test, "0", CVAR_NONE)              // 1 the embedded blades' test (Quake/game/vr_embed_test.cpp; 2, 3, 4 its scenes)
// Aim assist (QC; on, the author's values, NOTES.md vrfiringrange_2026-09-30_11-25-52): bends a throw by up to vr_throw_assist_strength onto a monster or
// breakable within vr_throw_assist_cone degrees of it (fully within vr_throw_assist_full), in
// range and in sight, on a ballistic arc, allowing vr_throw_assist_speed more speed.
// Thrown weapons and backpacks as rigid bodies (Box3D, vr_box3d.cpp): bounciness and friction of
// their contacts, their spin at most, and how fast the air slows it.
QVR_CVAR(vr_throw_spin_drag, "0.3", CVAR_ARCHIVE | QVR_RULE)  // per second, in the air
// A throw's spin in the air turned towards end over end about its steadiest axis (vr_box3d.cpp's spinAlign): per second,
// times how long the thing is ((1 - least / most inertia)^2) and its Weapon Weights' or Held Object Weights' Spin
// Alignment; 0 off. Until it first touches anything.

// Version of quakevr/vr_bindings.cfg last applied (vr_checkbindings).
QVR_CVAR(vr_bindings_version, "0", CVAR_ARCHIVE)
// Version of the flat-screen gamepad defaults last filled into a config (flatplay::fillPadDefaults, padflat).
QVR_CVAR(vr_flat_pad_defaults_version, "0", CVAR_ARCHIVE)
// 1.0.1: after the start-up configs (vr_startgame, after autoexec.cfg), the controller keys checked: a controller with no
// key bound to a grab (another config's gamepad bindings: Ironwail's own have the left trigger jump, the grips cycle
// weapons, A nothing) gets vr_bindings.cfg again, said in the console and qvr_openxr.txt. 0: never.
QVR_CVAR(vr_bindings_guard, "1", CVAR_ARCHIVE)
// 1.0.1: the start-up's autoexec.cfg and legacy config.cfg run only from Quake VR's own game folder (com_gamedir, the
// install's quakevr); one found only elsewhere on the search path (id1, a re-release folder, another base dir: another
// source port's) is skipped, said once in the console (Cmd_Exec_f). 1: from any search path, as before.
QVR_CVAR(vr_foreign_configs, "0", CVAR_ARCHIVE)

// Mock backend: swing the main hand in an overhand arc with this period, in seconds (0: still).
QVR_CVAR(vr_mock_swing, "0", CVAR_NONE)
// Mock backend: 1 moves the off hand with the swing too, rigidly (as it was from the main hand): both hands on one weapon.
QVR_CVAR(vr_mock_swing_both, "0", CVAR_NONE)
// Mock backend: both hands pump forward and back as in running with this period, in seconds (0: still; vr_armrun_test),
// vr_mock_armpump_amp metres either side of their rest, in turn (vr_mock_armpump_sync 1: together, as two hands on a gun
// bobbing), with exact velocities. vr_mock_armpump_tilt tilts the pump's line up from forward-back by that many degrees
// (90: up and down, as fists pumped by the chest); vr_mock_armpump_one 1 pumps the main hand alone.
QVR_CVAR(vr_mock_armpump, "0", CVAR_NONE)
QVR_CVAR(vr_mock_armpump_amp, "0.2", CVAR_NONE)
QVR_CVAR(vr_mock_armpump_sync, "0", CVAR_NONE)
QVR_CVAR(vr_mock_armpump_tilt, "0", CVAR_NONE)
QVR_CVAR(vr_mock_armpump_one, "0", CVAR_NONE)
// Mock backend: 1 reports the grip's (the palm's) velocity too, as the OpenXR backend does for a Touch controller
// (throws then go with the palm, as in the headset); 0 (the default): the raw pose's only.
QVR_CVAR(vr_mock_grip_velocity, "0", CVAR_NONE)
// Mock backend: 1 reports the hands' angular velocity in the controller's own frame (vr_angvel_local_pitch), and the
// legacy pose's velocity made with it, as VirtualDesktopXR 1.0.10 with the OpenXR backend's toLegacyPose does; its
// runtime name then says VirtualDesktopXR (vr_angvel_frame -1); 0 (the default): in the tracking space, as OpenXR says.
QVR_CVAR(vr_mock_angvel_local, "0", CVAR_NONE)
// Mock backend: 1 reports the hands' angular velocity from their turns (vr_mock_hand, vr_mock_hand_turn), as a runtime
// would; 0 (the default): none (only vr_mock_play's motions carry it).
QVR_CVAR(vr_mock_turn_velocity, "0", CVAR_NONE)
QVR_CVAR(vr_mock_hand_to_absolute, "0", CVAR_NONE)    // 1: vr_mock_hand_to puts the hand at its point from the play space's place (a hand following a moving thing each frame: vr_agrunt_test 67), not by a step from the hand's last place
QVR_CVAR(vr_mock_hand_glide, "0", CVAR_NONE)         // s: vr_mock_hand_to glides the hand there over this long, reporting the glide's velocity (0: a jump in one frame)
QVR_CVAR(vr_mock_hand_lift, "0", CVAR_NONE)           // m: the main mock hand raised this much (tracking up; QC tests set it: an armed monster's weapon at its own height)
QVR_CVAR(vr_mock_hand_pull, "0", CVAR_NONE)           // m: the main mock hand drawn back this much (tracking +z; QC tests set it: a tug's pull)
QVR_CVAR(vr_mock_hand_pull_off, "0", CVAR_NONE)       // m: ... the off mock hand (two hands in a tug: vr_agrunt_test 92)
// Test runs: 1 makes every host frame 1/72 s of game time with a server frame (vr_motion_play.cpp hostFrameTime), so a
// scripted run (vr_mock_play, "wait") logs the same numbers every time, whatever the machine's pace.
QVR_CVAR(vr_fixed_frames, "0", CVAR_NONE)
// 1: in VR a frame's game time is the time between the headset's predicted display times, not the wall clock's between
// two frames' starts (vr_main.cpp VR_HostFrameTime): the world moves past you in even steps, as the head's pose is
// already for its display time. His run at a steady 308 u/s moved 2.1..3.2 units a frame on the wall clock (2026-11-02,
// frames 5.9..11 ms on a steady 8.33 ms display). 0: the wall clock. vr_fixed_frames_jitter: its frames' jitter is the
// wall clock's, so this takes it away too; a test of the jitter sets 0.
QVR_CVAR(vr_display_clock, "1", CVAR_NONE)
// Test runs with vr_fixed_frames 1: the host frames a second of game time (72: a server tick with each; 90: a headset's
// frame rate, the server's ticks on its own 72 Hz clock between them, as in the headset (host_fixedtick): the drawn
// motion's smoothness tests, vr_drawn_motion_test, host_tickstats).
QVR_CVAR(vr_fixed_frames_rate, "72", CVAR_NONE)
// Test runs with vr_fixed_frames 1: each frame's time off by up to this fraction of a frame (0.02: a headset's +-2%), the
// frames' times jittered around the rate (no drift); the server ticks on its own clock (host_tickstats).
QVR_CVAR(vr_fixed_frames_jitter, "0", CVAR_NONE)
// Test runs with vr_fixed_frames 1: every this many frames one is dropped (the frame before it twice as long: a headset
// that can't keep up; 0 none).
QVR_CVAR(vr_fixed_frames_stutter, "0", CVAR_NONE)
// vr_motion_eval's rate, jitter and stutter when its command line gives none (0: the takes' own frames): the recorded
// takes replayed at another headset's frame rate (eval.sh EVAL_PRE; the melee's frame-rate independence, archive/ROUND22.md).
QVR_CVAR(vr_motion_eval_rate, "0", CVAR_NONE)
QVR_CVAR(vr_motion_eval_jitter, "0", CVAR_NONE)
QVR_CVAR(vr_motion_eval_stutter, "0", CVAR_NONE)
// Test runs: 1 runs the mock headset's frames as fast as the machine makes them while the game's clock doesn't follow the
// wall clock (vr_fixed_frames 1, a motion take played back not in watch mode): no frame cap, no vsync (VR_Unpaced). The
// same frames and the same numbers as at the frame cap's pace, in less time. Other runs keep their real-time pace.
QVR_CVAR(vr_mock_fast, "0", CVAR_NONE)
QVR_CVAR(vr_log_flush_frames, "0", CVAR_NONE)       // the console log (-condebug qconsole.log) written out every frame that printed (the kit's run.ps1 -QuitOn sets 1: it sees a verdict line at once, not up to a second later); 0: a second after its last write

// Rigid-body physics: Box3D (docs/vr-port/archive/ROUND21.md, "Box3D physics"; vr_box3d.cpp: props also collide with each
// other, so they stack and pile).
QVR_CVAR(vr_box3d_threads, "1", CVAR_ARCHIVE)        // Box3D's step shared between the game's thread pool and the main thread (vr_box3d.cpp stepWorkers); 0: the main thread alone (archive/ROUND21.md, "Physics threads benchmarked": 25-70% less step time from 150 awake bodies)
QVR_CVAR(vr_box3d_new_props_ms, "2", CVAR_NONE)      // a burst's new prop bodies (gibs, debris) made while the frame's entity sync has taken less than this many ms (the first always), the rest the next frames (Quake moves them meanwhile); 0 all at once, as before (questspikes2: up to 8 ms of the Quest's frame)
// questspikes3 (his "the framerate dips when gore/particles are created"): gore and debris props (vr_box3d_hands.cpp
// isGibProp: small gibs, Quake's gibs and heads, cut limbs, explosion chunks) in a burst. vr_box3d_gib_bullets 0: never
// bullets (continuous collision against the other props when fast; the world still stops them);
// vr_box3d_gib_sleep (m/s, 0 Box3D's own): asleep under this speed; vr_box3d_gibs_awake_max (0 off):
// past this many awake, the slowest under vr_box3d_gibs_awake_speed (m/s) settle: damped, asleep under it (no
// preset sets them: no gain measured, ROUND26). vr_physics_steptime prints the most awake and the settled.
QVR_CVAR(vr_box3d_gib_bullets, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_box3d_gib_sleep, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_box3d_gibs_awake_max, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_box3d_gibs_awake_speed, "1", CVAR_NONE)
QVR_CVAR(vr_box3d_threads_bodies, "300", CVAR_ARCHIVE) // with it: only while at least this many bodies are awake (fewer: the main thread alone, which is faster then; 0: always; 2026-10-20 whole-frame benches: 150 cost play_gore_fight 0.08 ms and its p99 spikes, 300 the fastest in props_500/ragdolls_32, gore_blast within the noise; archive/ROUND22.md, "play_gore_fight's cost")
QVR_CVAR(vr_box3d_workers, "4", CVAR_ARCHIVE)        // with it: at most this many threads step Box3D, the main thread one of them (0: as many as the pool has, up to 32; measured: 4 as fast as 8 up to ~500 awake, leaving cores to the render thread)
QVR_CVAR(vr_box3d_mesh_ghosts, "1", CVAR_NONE)     // 1: Box3D's ghost collision handling on the world mesh (upstream's since #212); 0 off: ragdoll climbs held ledges' lips better, but a crawling ogre jittered on the floor (ROUND25.md "box3dup"). Debug menu
QVR_CVAR(vr_box3d_hand_push, "1", CVAR_ARCHIVE)      // the players' hands push solid props (an explosive box) as bodies: a sphere at each fist, one way (vr_box3d.cpp syncHands)
QVR_CVAR(vr_box3d_hand_props, "1", CVAR_ARCHIVE | QVR_RULE)     // the players' empty hands are bodies (the open hand, or the fist) at full speed: they push loose props (not solid ones, not grenades) and hold them up (vr_box3d.cpp syncReach)
QVR_CVAR(vr_box3d_weapon_push, "1", CVAR_ARCHIVE | QVR_RULE)    // the players' held weapons are bodies (the drawn model's hull) at full speed: they push loose props (grenades too: batted) and hold them up
QVR_CVAR(vr_box3d_throw_grace, "0.2", CVAR_ARCHIVE | QVR_RULE) // s, how long a thrown thing (a weapon, a prop) passes through its thrower's hands' bodies (the open hand, the fist, the held weapon, the fists' spheres): it leaves the hand without a knock; 0: off (vr_box3d.cpp noteThrows)
QVR_CVAR(vr_box3d_throw_grace_body, "1", CVAR_ARCHIVE | QVR_RULE) // during vr_box3d_throw_grace, the thrown thing also passes through its thrower's body (the player's capsule: vr_box3d_player_push)
QVR_CVAR(vr_box3d_press_back, "1", CVAR_ARCHIVE | QVR_RULE)   // a hand, its weapon or what it carries pressed into a prop that has nowhere to go (the floor, a wall, a braced stack behind it) is held back on its surface, drawn there too, instead of pushing the prop into the level (vr_box3d_hands.cpp notePress)
QVR_CVAR(vr_shot_push, "1", CVAR_ARCHIVE | QVR_RULE)            // shots push the loose props they hit (QC VR_ShotPush): times every weapon's push below; 0: off
QVR_CVAR(vr_box3d_player_radius, "15", CVAR_ARCHIVE | QVR_RULE) // cm, that capsule's radius
QVR_CVAR(vr_box3d_monster_push_speed, "3", CVAR_ARCHIVE | QVR_RULE) // m/s, the same for a monster's body (its steps jump 8-30 units a frame: kicked at that, a crate broke and hurt it); 0: unlimited
QVR_CVAR(vr_box3d_player_stand, "1", CVAR_ARCHIVE | QVR_RULE)   // players stand on solid props (explosive boxes): ground to walk and jump from, carried as it moves, the body not shoving what it stands on (vr_box3d.cpp, "Standing on props")
QVR_CVAR(vr_box3d_player_slope, "30", CVAR_ARCHIVE | QVR_RULE)  // degrees, the steepest face of a solid prop that is ground to a player (vr_box3d_player_stand); steeper, he slides off it as off a slope too steep to walk (Quake's own limit, about 45.6: he stood on it, creeping down at a few units a second)
QVR_CVAR(vr_box3d_player_mass, "80", CVAR_ARCHIVE | QVR_RULE)   // kg, the weight a player standing on a prop presses it down with (a box in water sinks); 0: none
QVR_CVAR(vr_box3d_player_jump_push, "0.25", CVAR_ARCHIVE | QVR_RULE) // the share of a jump's push (the player's mass times its speed) the prop jumped from takes, as a force over 0.15 s; 0: none
QVR_CVAR(vr_box3d_player_shove, "0.6", CVAR_ARCHIVE | QVR_RULE) // a player walking into a solid prop's side shoves it with at most this share of his weight (vr_box3d_player_mass), towards his speed shared by their masses (at most vr_box3d_player_push_speed); 0: it stops him like a wall
QVR_CVAR(vr_box3d_walk_nudge, "1", CVAR_ARCHIVE | QVR_RULE) // a player walking through a ragdoll (one that does not block him) gently nudges the limbs his legs overlap along his pace (at most 0.6 m/s, 3 m/s^2 beyond the floor's friction: a few units per pass; his walk is unchanged); 0: walking leaves them alone
QVR_CVAR(vr_box3d_player_shape, "1", CVAR_ARCHIVE | QVR_RULE) // a player's box meets a solid prop's drawn box as it is turned (not the upright box round it), as a round column his width (the same distance from every side and from a wall); 0: Quake's box against its box
QVR_CVAR(vr_box3d_shot_shape, "1", CVAR_ARCHIVE | QVR_RULE) // shots and missiles (rockets, nails, grenades, lasers, Vore pods, gibs; the guns' and the grappling hook's traces) meet a solid prop's drawn box as it is turned, not the upright box round it: a turned box's empty corners let them by; and flying missiles meet a dropped pickup lying loose (a backpack) at its drawn box as it lies, not the pickup box 15 units wider each way; 0: its box (the hook still meets its shape)
QVR_CVAR(vr_box3d_player_unstick, "1", CVAR_ARCHIVE | QVR_RULE) // a solid prop overlapping a player's box (toppled onto him) doesn't block his moves, and is pushed out of his body
QVR_CVAR(vr_box3d_player_hold, "1", CVAR_ARCHIVE | QVR_RULE) // ... but a player inside one only moves out of it, never deeper, and one with his feet a little into its top (landed on it, or it rocked up into him) is put back on top; and one he threw (its .owner) still meets his traces; 0: every move let through (he fell through a toppled box), his own thrown box passed
QVR_CVAR(vr_box3d_gun_pieces, "12", CVAR_NONE)      // the guns' bodies (held, and lying as props) in at most this many convex pieces that follow the drawn gun (vr_convex.cpp: the shotgun's shell port, the wells, the gaps between parts left open); 0 or 1: one hull round each
QVR_CVAR(vr_gun_pieces_cache, "1", CVAR_NONE)     // the guns' convex pieces kept on disk (cache/gunpieces, vr_box3d.cpp gunPieces: 10-85 ms a gun, the first time one is dropped, picked up or holstered in a session; the same pieces read back); 0 cut every session; 2 read, then cut anyway and compared (vr_gun_pieces_cache_stats)
QVR_CVAR(vr_box3d_mesh_keep_maps, "2", CVAR_NONE)  // the world meshes of this many maps played before kept beside this map's (vr_box3d.cpp MeshCache: a return to the hub not made again, 47-50 ms; each kept by all it was made of, compared whole); 0: only this map's
QVR_CVAR(vr_box3d_level_chunk, "512", CVAR_NONE) // geomodbox3d (geomodperf4: 512, was 1024: half the remake per carve, ROUND28): the level's Box3D shape in chunks of this many units a side (vr_box3d_carve.cpp chunksOf: a carve makes again only the chunks its boxes meet); 0: one shape, the whole level, made again whole at each carve (a debug A/B aid; vr_geomod 0, no carving: always whole). The world is made again when it changes
QVR_CVAR(vr_debug_box3d, "0", CVAR_NONE)             // 1: bodies made, woken and put to sleep; 2: every awake body every frame
// Physics sounds (vr_physsound.cpp; archive/ROUND21.md, "Physics sounds"): props knocking and scraping, a climbing hand's grab.
QVR_CVAR(vr_physsound, "2", CVAR_ARCHIVE | QVR_OWN)             // all of them: their volume (0 off; up to 2: over 1 the client multiplies them, vr_audio.cpp)
QVR_CVAR(vr_physsound_grab, "0.7", CVAR_ARCHIVE | QVR_OWN)      // a climbing hand taking a hold (by the hold's texture: wood, metal, stone): volume (0 off)
QVR_CVAR(vr_physsound_chain, "0.4", CVAR_ARCHIVE | QVR_OWN)     // a climbable chain (vr_chain, a rope with style 1): a hand's metal grip on it and its links' clink when swung or climbed: volume (0 off; ropes keep vr_physsound_grab's slap)
QVR_CVAR(vr_physsound_chain_speed, "60", CVAR_ARCHIVE | QVR_OWN) // ... its links clink only while its fastest moves at least this fast (units/s)
QVR_CVAR(vr_physsound_chain_knock, "30", CVAR_ARCHIVE | QVR_OWN) // ... and its links knock against each other at least this hard (units/s against their neighbours: pushed, shot, taken, climbed; a swing, a still hang: none): quieter and rarer near it, louder and every 0.25 s at four times it (ropes8b)
QVR_CVAR(vr_debug_glstate, "0", CVAR_NONE)            // 1 each texture bind the engine's cache skipped while GL had another texture there ("texcache: stale bind", gl_texmgr.c: a texture deleted around GL_DeleteNativeTexture), a clip rectangle left on at a frame's end ("glstate:"), and particles, tubes or bent meshes drawn from an earlier frame's upload (GL_Upload's space reused: garbage; "glstate: ... earlier frame's upload")
QVR_CVAR(vr_mp_watch, "0", CVAR_NONE)                // 1: this client prints when it sees each player's entity, when one starts moving from rest and every 32 units of its travel, wall-clock stamped (the multiplayer harness; vr_mptest.cpp); a server: the harness's test commands from its clients taken (vr_lagcomp_shot, vr_lagcomp_punch: vr_lagcomp.cpp), else refused
QVR_CVAR(vr_net_avatar_keyframe, "8", CVAR_NONE)    // hosting: a player's avatar (QVR_SVC_AVATAR: head, hands and weapons as drawn) unchanged since it was last sent goes again only every this many frames (what a lost one or a player just come into sight waits at most); 1: every frame
QVR_CVAR(vr_net_avatarcal_interval, "0.25", CVAR_NONE) // s: this client's avatar calibration (height, arm length, handedness, gloves, body: vr_mpavatar.hpp) goes up when it changes, at most this often (a slider dragged: its last value); multiplayer only
QVR_CVAR(vr_mp_avatar_lerp, "1", CVAR_NONE)        // the other players' heads, hands and weapons interpolated between the server's messages, in step with their entities (vr_mpavatar.cpp; MP_PLAN B7, B7b: the interpolation buffer's time with vr_net_interp); 0: each message's as it came
QVR_CVAR(vr_mp_avatar_smooth, "0.015", CVAR_NONE)  // s: with vr_mp_avatar_lerp, the other players' heads, hands and weapons (their places from their bodies) follow the lerped ones with this time constant (mpsmooth: the eighths they come in kinked at every message, rough at 90 frames a second); 0: the lerped ones
QVR_CVAR(vr_net_snapshots, "1", CVAR_NONE)         // hosting: a remote client's player state, entities and the others' avatars go as a snapshot delta-coded against the one he acknowledged (QVR_SVC_SNAPSHOT, vr_netsnap.cpp; MP_PLAN B7b: an idle player nearly free); 0: NetQuake's whole datagram each frame
QVR_CVAR(vr_net_interp, "1", CVAR_NONE)            // a remote server's client: the other entities drawn a delay behind the newest message from a history of messages, the delay adaptive to their gaps (vr_netsnap.cpp; MP_PLAN B7b: no jump under loss); 0: NetQuake's lerp between the last two
QVR_CVAR(vr_net_predict, "1", CVAR_NONE)           // a remote server's client: his own walk predicted (the server's state after the newest move it ran, his later moves replayed from it by vr_pmove.cpp, the code the server runs them with; MP_PLAN B8): his move shows at once; 0: the server's state as it comes (a round trip late)
QVR_CVAR(vr_net_lagcomp, "1", CVAR_NONE)           // hosting: a remote client's shots judged against the players and monsters where he saw them (vr_lagcomp.cpp; MP_PLAN B8b); 0: where the server has them now
QVR_CVAR(vr_net_lagcomp_most, "0.5", CVAR_NONE)    // hosting: the furthest back (seconds, at most 1) a remote client's view puts the others for his shots (vr_net_lagcomp)
QVR_CVAR(vr_net_permove, "1", CVAR_NONE)           // hosting: a remote client's walk run move by move, each for his own frame's time (vr_predict.cpp; MP_PLAN B8: what his prediction replays); 0: once a server frame with his newest move, as NetQuake
QVR_CVAR(vr_net_movebuffer, "2", CVAR_NONE)        // hosting: a remote client's moves kept as they come and run one a server tick, in order (vr_netmove.cpp; MP_PLAN B19): a bunched pair is spread over two ticks, so a lift meets each move where his replay met it; N: at most N moves left waiting after a tick's (more run with it: at most N ticks later, ~0.7 on a jittery link); 0: run as they come
QVR_CVAR(vr_net_movebuffer_max, "10", CVAR_NONE)    // hosting (B20): the move buffer's depth follows each client's jitter, from vr_net_movebuffer up to this many moves (the spread of his moves' lateness over the last 2 s: a jittery link's moves still run one a tick); at or under vr_net_movebuffer: a fixed depth
QVR_CVAR(vr_net_permove_skip, "0", CVAR_NONE)      // debug, hosting: these of a remote client's moves left to QuakeC once a frame, as before their phases (bit 1: the hands' climb out of the water, B8j part 3; 2: the grapple's rope, B8j part 4): to check a test sees them unpredicted
QVR_CVAR(vr_bot_parry_chance, "-1", CVAR_NONE)     // a bot's chance (percent) to raise its melee weapon's guard against a blow it sees coming (MP bots phase 1: frikbot/bot_fight.qc bot_parry_frame); -1: by its skill (25, 50, 75, 90 for skills 0-3), its reaction's delay by its skill too (0.3, 0.2, 0.12, 0.06 s)
QVR_CVAR(vr_bot_aim_error, "1", CVAR_NONE)         // bots' aim error and tracking lag, times their skill's (his voice notes 2026-11-21: "super precise ... toned down"; frikbot/bot_fight.qc bot_aim_point: 6, 4, 2.5, 1.2 degrees and 0.12, 0.08, 0.05, 0.02 s behind a moving target for skills 0-3); 0: aimed dead on (as before)
QVR_CVAR(vr_bot_reaction, "1", CVAR_NONE)          // bots' reaction time before they fire at an enemy just seen, times their skill's (bot_fire_ready: 0.8, 0.55, 0.35, 0.2 s for skills 0-3) and its pauses between bursts of fire (0.7, 0.5, 0.3, 0.15 s); 0: at once, no pauses (as before)
QVR_CVAR(vr_bot_swing_windup, "0.3", CVAR_NONE)    // seconds a bot's melee swing is held raised before it comes down, beyond a player's swing, at skill 0 (his voice note 2026-11-21: "not very telegraphed"); skills 1-3 three quarters, half, a quarter of it (bot_windup); 0: a player's swing
QVR_CVAR(vr_bot_navmesh, "0", CVAR_ARCHIVE)       // 1: bots walk the navmesh (the follower, NAVMESH.md 23) to a player they saw within vr_bot_navmesh_range, to a goal their waypoints have no route to, or when the waypoint route is much longer; FrikBot's waypoints otherwise and always in water (QC frikbot/bot_nav.qc); 0: FrikBot's waypoints only (as before)
QVR_CVAR(vr_bot_dual_wield, "1", CVAR_NONE)       // bots hold a second weapon that pairs with their main one (the players' and armed humanoids' rule, QC VR_AG_Pairs) in their off hand and fire both (MP bots phase 1); 0: their off hand only punches and grabs (MP B11 part 4)
QVR_CVAR(vr_pmove_bots, "1", CVAR_NONE)            // bots (FrikBot) walk through vr_pmove.cpp's moves as players do, their stick (QC .movevect) as a move each frame (MP_PLAN B11 part 3, part 3: one movement code); 0, the fallback: FrikBot's own copy of Quake's physics in QuakeC (bot_phys.qc)
QVR_CVAR(vr_pmove_trace, "0", CVAR_NONE)           // debug, tests: 1 each server frame prints the players' walk state after their physics ("pmtrace: ..."), to compare two runs frame by frame (B11b)
QVR_CVAR(vr_mp_avatar_draw, "1", CVAR_NONE)        // the other players' hands and held weapons drawn where their clients drew them (vr_mpavatar.cpp; multiplayer); 0: not drawn
QVR_CVAR(vr_mp_body, "1", CVAR_NONE)               // the other players' bodies drawn under their heads and hands, posed by vr_avatar.cpp from their avatars, sized and dressed by their calibrations (vr_mpavatar.cpp; multiplayer); 0: their player models
QVR_CVAR(vr_net_snapposes, "1", CVAR_NONE)        // hosting with vr_net_cullposes: a remote client's armed humanoids' poses in sight go in his snapshot, delta-coded against the ones he acknowledged (vr_server.cpp VR_SnapEnd; MP_PLAN B12); 0: whole after the broadcast, as before
QVR_CVAR(vr_net_cullbroadcast, "1", CVAR_NONE)  // hosting: a remote player gets the broadcast's particles, temp entities, effects and sounds only of what he can see (his PVS) or hear (within the falloff at half vr_snd_falloff); the rest, not known, all. 0: all of it to everyone, as before (vr_server.cpp VR_WriteBroadcast; MP_PLAN B13b)
QVR_CVAR(vr_net_rate, "80000", CVAR_ARCHIVE | QVR_PREF)    // on a remote server: the most it sends this client a second, B/s (a per-player preference up to it; 0: no cap; B13b default 80000: a datagram each of 72 server frames, 16 players on dm3 ~24 KB/s, a small game ~40 KB/s; a gib storm past it waits; a host sending 15 players at most ~10 Mbit/s). Under it his snapshot's changed records go by priority (nearest, ahead, other players first; each one's wait adds to it), the rest wait (vr_netsnap.cpp; MP_PLAN B12)
QVR_CVAR(vr_net_rate_max, "80000", CVAR_ARCHIVE | QVR_OWN) // hosting: the most this server sends any remote client a second, B/s, whatever his vr_net_rate (his 0, "no cap": this); 0: no ceiling of the server's (review 2026-11-18 finding 12: a client's 0 had the server send him all it could, ~100 KB/s each). netsnap::clientRate (vr_netsnap.cpp), the voice relay's share of it
QVR_CVAR(vr_net_sendhz, "72", CVAR_NONE)         // hosting: a remote player's datagrams a second (his snapshot, the broadcast's events held between; vr_netsnap.cpp, MP_PLAN B13c). 72 (or more): one each server frame, as before; 36: every other frame, about half the bytes, his game draws the others a frame later
QVR_CVAR(vr_net_test_hold, "0", CVAR_NONE)      // debug, tests (hosting): the other players' updates (entities and avatars) to a remote client wait this many snapshots in each one more, as his rate's waits do (the base's record kept): the lag compensation's rewind at the places he was sent, tested (vr_lagcomp.cpp; MP_PLAN B13c). 0: off
QVR_CVAR(vr_net_test_version, "0", CVAR_NONE)  // debug, tests: 0 this game's Quake VR network version in its connect requests; N another (mp_test.py mp_version: the server refuses it, saying why). Was -mpnetversion
QVR_CVAR(vr_net_test_lookup_delay, "0", CVAR_NONE) // debug, tests: each server-name lookup (vr_netlookup.cpp) waits this many seconds on its worker first: a slow resolver (mp_test.py lookup). Was -netlookupdelay
QVR_CVAR(vr_net_test_lookup_fail, "0", CVAR_NONE)  // debug, tests: 1 each server-name lookup fails (mp_test.py lookup: the retries' backoff). Was -netlookupfail
QVR_CVAR(vr_mp_test_campaign_missing, "", CVAR_NONE) // debug, tests: a campaign's folder (quoth, ...) taken as missing here: a server running it refuses this client, saying what is missing (mp_test.py). Was -campaignmissing
QVR_CVAR(vr_mp_mapcheck, "1", CVAR_ARCHIVE)        // joining a server: its map's .bsp compared with yours (a hash of the file's bytes, vr_mapcheck.cpp): 1 a different one refuses the join, saying so; 0 only a warning. Its permanent entities' file is compared too, only ever a warning (the server spawns them and sends them as entities)
QVR_CVAR(vr_mp_test_mapcheck_alter, "0", CVAR_NONE) // debug, tests: 1 this game's map files hashed as a modified copy's (the .bsp's last byte changed) in the map check (mp_test.py mapcheck)
QVR_CVAR(vr_net_cosmetic_bytes, "128", CVAR_NONE) // hosting: a remote client's datagram carries at most this many bytes of cosmetic fragments' updates (vr_smallgib, vr_explosion_debris: nothing touches them), the nearest and longest waiting first; the others wait and his client draws them between the places it has (vr_netsnap.cpp; MP_PLAN B12c: a gib storm's cost). 0: no budget of their own
QVR_CVAR(vr_net_ragdolls, "1", CVAR_NONE)       // hosting: the ragdolls' parts (dead and active ones, knocked down, a dead player's body) in each remote client's snapshot, PVS-culled and delta-coded, drawn by his client as the server has them (vr_netragdoll.cpp; MP_PLAN "Ragdolls and physics bodies in multiplayer", ragsync). 0: none sent, his client draws their death animations as before
QVR_CVAR(vr_net_ragdoll_bytes, "400", CVAR_NONE) // hosting: a remote client's snapshot carries at most this many bytes of moving ragdolls' parts (a grunt's about 270), the nearest, those ahead and the longest waiting first; the others wait and his client draws them between the poses it has (settled ones cost nothing). 0: no budget of their own
QVR_CVAR(vr_net_cosmetic_fill, "352", CVAR_NONE) // hosting: the cosmetic fragments take only what the snapshot's other updates leave under this many bytes (at least a quarter of vr_net_cosmetic_bytes): a heavy fight's own updates leave a gib storm less, a remote client's link in combat under ~35 KB/s (vr_netsnap.cpp; MP_PLAN B18: mp_armed's 36.6 KB/s, a grunt gibbed in the window). 0: no such limit
QVR_CVAR(vr_net_voice_bytes, "8000", CVAR_NONE)  // hosting: each client's voice chat budget, B/s (the others' voices relayed to him, each frame twice when it allows: NetQuake drops a datagram overtaken by a newer one; at most half his vr_net_rate; the oldest first, frames waiting over 0.3 s dropped: vr_voicerelay.cpp, MP_PLAN B10v). 0: no voice relayed
QVR_CVAR(vr_voicechat, "1", CVAR_ARCHIVE)         // multiplayer: voice chat (your microphone sent while you talk, the others heard at their heads: vr_voicechat.cpp, MP_PLAN B10v); 0 neither. Single player: nothing
QVR_CVAR(vr_voicechat_mode, "0", CVAR_ARCHIVE)    // voice chat: 0 push-to-talk (+vr_voicechat, or the off hand's upper button at the mouth with Voice Notes off), 1 voice activation (sent while RNNoise hears a voice, vr_voicechat_vad)
QVR_CVAR(vr_voicechat_vad, "0.6", CVAR_ARCHIVE)   // voice activation's threshold: RNNoise's voice probability (0..1); noise suppression off: the level, 0 at -50 dBFS .. 1 at -20 dBFS
QVR_CVAR(vr_voicechat_denoise, "1", CVAR_ARCHIVE) // voice chat: your microphone's noise suppressed (RNNoise) before it is sent
QVR_CVAR(vr_voicechat_bitrate, "24000", CVAR_ARCHIVE) // voice chat: Opus's bitrate, bit/s (8000-64000; full band from 20000 up)
QVR_CVAR(vr_voicechat_mic_gain, "1", CVAR_ARCHIVE) // voice chat: your microphone's gain (0-4)
QVR_CVAR(vr_voicechat_agc, "1", CVAR_ARCHIVE)     // voice chat: Automatic Gain, your voice brought to about -18 dBFS (a quiet microphone up to 24 dB louder, a loud one up to 12 dB quieter; held while you are silent) after Microphone Gain; 0 off (voicemic2)
QVR_CVAR(vr_voicechat_volume, "1", CVAR_ARCHIVE)  // voice chat: the others' voices' volume (0-2; each player's own: vr_voicechat_player_volume, vr_voicechat_mute)
QVR_CVAR(vr_voicechat_attenuation, "0.5", CVAR_ARCHIVE) // voice chat: how fast a voice fades with distance (Quake's attenuation: 1 a gunshot's, silent at 1000 units; 0.5 at 2000)
QVR_CVAR(vr_voicechat_radio, "0", CVAR_ARCHIVE)   // voice chat: 1 every voice at full volume wherever its player is (a radio); 0 at his head, fading with distance
QVR_CVAR(vr_voicechat_indicator, "1", CVAR_ARCHIVE) // voice chat: ((o)) over a talking player's head, TALKING low in your view while you send
QVR_CVAR(vr_coop_markers, "1", CVAR_ARCHIVE | QVR_OWN) // the other players' markers (vr_coopmarkers.cpp): in co-op (never in deathmatch) a marker in his colour over each other player in view, his name and distance; an arrow at the view's edge toward one out of view
QVR_CVAR(vr_coop_flatseat, "0", CVAR_NONE) // Local Co-op: Flat-Screen Player (mixedseats; SPLITSCREEN.md, "Mixed VR + flat seats"): 1 in a headset hosting a local coop or deathmatch game (maxplayers 2 or more): a second player joins on the desktop window, playing flat with the keyboard, the mouse and the controllers, while you play in the headset with its controllers; 0 he leaves. Not saved (opt-in, phase 1)
QVR_CVAR(vr_coop_flatseat_audio, "", CVAR_ARCHIVE | QVR_OWN) // Desk Player Audio Output (mixedseats phase 4, vr_deskaudio.hpp): "" Default (system): the flat-screen player's listener shares the headset's output (the default device), mixed in at vr_coop_flatseat_audio_level; another output device's name (vr_coop_flatseat_audio_devices lists them): his own mix, from his view alone, on that device
QVR_CVAR(vr_coop_flatseat_audio_level, "0.5", CVAR_ARCHIVE | QVR_OWN) // Desk Player Volume, shared: the flat-screen player's listener's share in the one output (0 not heard; 1 as loud as yours); what you already hear is not added again
QVR_CVAR(vr_menu_desk_audio, "0", CVAR_NONE)      // Sound page's Desk Player Audio Output: the output device's index in its list (0 Default (system)); a menu wrapper for vr_coop_flatseat_audio, never saved
QVR_CVAR(vr_coop_markers_hidden, "1", CVAR_ARCHIVE | QVR_OWN) // ... a player in the view's field but behind a wall: 1 his marker dimmed where he is; 0 an arrow at the edge, as one out of view
QVR_CVAR(vr_coop_markers_vr_size, "0.7", CVAR_ARCHIVE | QVR_OWN) // headset multiplier on the player markers' text, icons and arrows
QVR_CVAR(vr_coop_markers_icons, "1", CVAR_ARCHIVE | QVR_OWN) // nameicons: 1 each marker's name with a small icon of his control scheme (a headset, keyboard and mouse, a gamepad: vr_playerscheme.cpp); 0 none
QVR_CVAR(vr_coop_markers_scheme, "0", CVAR_NONE) // nameicons, Debug: the control scheme this game's players say they use (their marker's icon on every screen): 0 the real one; 1 headset, 2 keyboard and mouse, 3 gamepad
QVR_CVAR(vr_voicechat_test_tone, "0", CVAR_NONE)  // test: a tone of this many Hz in place of the microphone (0: the microphone; the multiplayer harness's mp_voice; -1: twelve tones 100 Hz-16 kHz at once, the frequency response's, voicemic2)
QVR_CVAR(vr_voicechat_test_level, "0.25", CVAR_NONE) // test: vr_voicechat_test_tone's amplitude (0..1; 0 silence)
QVR_CVAR(vr_voicechat_mic_test, "0", CVAR_NONE)   // Voice Chat page's Test Microphone (voicemic): 1 the microphone open, its level metered and played back to you; off when that page is not shown, never saved
QVR_CVAR(vr_menu_mic_device, "0", CVAR_NONE)      // Voice Chat page's Microphone (voicemic): the capture device's index in its list (0 Default (system)); a menu wrapper for vr_note_device, never saved
QVR_CVAR(vr_net_cullposes, "1", CVAR_NONE)        // 1: a remote client gets the armed humanoids' poses (QVR_SVC_ARMPOSE) only of those in its sight (its PVS), after the broadcast; 0: every pose to every client in the broadcast (before: ~1.2 KB of each datagram). The loopback client gets them all either way (vr_server.cpp ScopedRoom)
QVR_CVAR(vr_mp_download, "1", CVAR_ARCHIVE)        // joining a server whose map is a Map Library package this game lacks: 1 installs it through the map installer (this game's own index, its mirrors and checks; the server names only its sha256), then joins again; 0 says what to install and stays out (vr_mpdownload.cpp)
QVR_CVAR(vr_mp_rejoin_keep, "1", CVAR_ARCHIVE)     // (B15) hosting a coop game: a player who leaves (quits, crashes, loses his link) and joins again by the same name gets back what he had (weapons, ammo, health, armour: as a level change carries them, without its floors of 25 shells and half health) in his old slot, until the game ends; 0: back as a new player (vr_coopsave.cpp)
QVR_CVAR(vr_mp_guest_admin, "0", CVAR_ARCHIVE)     // (B28) hosting: 1 lets guests (every player but a listen host's own) kick players, pause the game and clean the scene (vr_scene_clean) as NetQuake let any coop player; 0 refuses them, each told so (vr_server.cpp VR_GuestMay). Deathmatch refuses kicks either way; the server's console may always
QVR_CVAR(vr_sv_status, "60", CVAR_NONE)            // (B17) a dedicated server's console: every this many seconds (real time), and when a player comes or goes, a line with its map, mode, players and their pings, its uptime; 0 never (vr_svstatus.cpp; vr_sv_status_now prints it at once)
QVR_CVAR(vr_mp_client_timeout, "30", CVAR_ARCHIVE) // (B16) joined to a remote server: seconds of silence from it (game time and wall clock both) before this client gives up on it and goes back to the server browser with the reason; while joining (its level loading) three times as long; after 3 s the net HUD and the view say it is not responding. 0: net_messagetimeout's alone (300 s) (vr_nethud.cpp)
QVR_CVAR(vr_mp_rendezvous, "vittorioromeo.com:26100", CVAR_ARCHIVE) // (B23) the room service ("host[:port]", port 26100 if none; "": none): a host gets a room code from it (vr_mp_room), a player joins with "connect @CODE" or the Join a Game page's Room Code; it only introduces the two (UDP hole punching), the game goes directly (net_dgrm.c; the service: Misc/rendezvous/)
QVR_CVAR(vr_mp_clientkey, "", CVAR_ARCHIVE) // (B25) this game's own key, sent in each connect request (made up at the first one when empty, kept in the config): a server takes a player from the same address by the same name as him back from a crash (his silent old connection closed at once) only when the key is his old connection's too; another game there by that name (the default "player") no longer closes his (net_dgrm.c)
QVR_CVAR(vr_mp_room, "1", CVAR_ARCHIVE) // (B23) hosting a multiplayer game (a listen server of 2 or more players, a dedicated server): 1 registers it with the room service (vr_mp_rendezvous) for a room code (New Game page, "vr_mp_roomcode"); 0 none (join by IP address only; nothing sent to the service)
QVR_CVAR(vr_mp_favourites, "", CVAR_ARCHIVE)     // (B13) the server browser's favourite servers: addresses ("host" or "host:port") separated by ';', at most 16; the browser asks each by its address besides the LAN's broadcast (vr_serverbrowser.cpp)
QVR_CVAR(vr_mp_recent, "", CVAR_ARCHIVE)          // (B13) the servers joined last, newest first (at most 8; ';' between them): the server browser lists and asks them as its favourites (vr_serverbrowser.cpp)
QVR_CVAR(vr_net_hud, "0", CVAR_ARCHIVE)           // (B13) the net HUD while joined to a remote server, at the top right: 1 the ping, the loss and the prediction's corrections; 2 also the bytes each way and the reliable resends (vr_nethud.cpp)
QVR_CVAR(vr_mp_watch_dist, "2", CVAR_NONE)           // vr_mp_watch: units from where a player stood still that count as moving off
QVR_CVAR(vr_mp_test_noaction, "0", CVAR_NONE)       // test (mpbodysync's red check; Debug > Reports > Network: Body Actions Unsent): 1 this client's moves send no body action (his kick, stomp, leg sweep, wall kick: bodyaction::State): the other players' copies of him stand still through them; 0 sent
QVR_CVAR(vr_mp_test_cheat, "0", CVAR_NONE)        // test (a remote server's client, the harness's mp_guard): this client's moves lie, to see the server hold them (vr_moveguard.hpp): bits 1 its main hand, muzzle and loading port 2000 units ahead, 2 its hands' and throws' speeds 500 m/s, 4 a room-scale walk of 20000 units a second, 8 its view a second behind and its newest message two before; 0 honest
QVR_CVAR(vr_mp_guard_debug, "0", CVAR_NONE)        // debug (a server): 1 prints each value of a client's move the move guard holds (vr_moveguard.cpp), by name, its size and its bound ("mp_guard_held:" lines); a share under 1 also each value over that share of its bound ("mp_guard_near:")
QVR_CVAR(vr_mp_lockstep, "0", CVAR_NONE)             // test (a server, the multiplayer harness's reproducible runs, MP_PLAN B14b): N: the world steps only with N clients in, each step one move of each by number, never by arrival (vr_fixed_frames 1, sv_random_seed); 0 off
QVR_CVAR(vr_mp_lockstep_until, "0", CVAR_NONE)       // test: vr_mp_lockstep's world held after this step (prints "mp_lockstep: held"); 0 no limit
QVR_CVAR(vr_mp_lockstep_ahead, "0", CVAR_NONE)       // test (a client of a vr_mp_lockstep server): at most this many moves ahead of the server's acknowledgement (its frames wait, no time passing); 0 off
QVR_CVAR(vr_mp_lockstep_movelog, "0", CVAR_NONE)     // test (a vr_mp_lockstep server): 1 prints each move it runs, every value as sent ("mp_movelog:" lines, by the move's number from the first): two runs' moves compared
QVR_CVAR(vr_debug_net, "0", CVAR_NONE)               // 1:each frame the unreliable broadcast (sv.datagram) was full: what QuakeC lost, what a client was not sent; 2: also each second the most sent (vr_server.cpp, VR_BroadcastDest)
QVR_CVAR(vr_debug_physsound, "0", CVAR_NONE)          // 1: each impact, scrape and grab played; 2: also the hits skipped and each scrape grain
// Spatial audio (vr_audio.cpp, Steam Audio; archive/ROUND21.md, "Spatial audio (Steam Audio)"). Without phonon.dll: Quake's panning.
QVR_CVAR(vr_snd_spatial, "2", CVAR_ARCHIVE)           // (default 2 since 2026-11-30, his call: flat too) 0 Quake's mixer as it was; 1 the features below in VR; 2 also on the desktop (headphones)
QVR_CVAR(vr_snd_hrtf, "1", CVAR_ARCHIVE)              // binaural (HRTF) from the head's pose; 0: Quake's left/right panning
QVR_CVAR(vr_snd_hrtf_interp, "1", CVAR_ARCHIVE)       // the HRTF between its measured directions: 1 bilinear (smooth), 0 nearest (cheaper)
QVR_CVAR(vr_snd_hrtf_gain, "2", CVAR_ARCHIVE)       // the binaural voices' volume against Quake's panned channels (1.25: as loud as its panning, all round; 1.5 the author's)
QVR_CVAR(vr_snd_fullband, "1", CVAR_ARCHIVE)        // Quake's 11 kHz lowpass (sndspeed 11025) kept off: 1 the binaural voices (their HRTF's highs: ahead/behind, up/down), 2 every sound; each read from a band-limited copy of its sound (not Quake's held samples, whose images would be hiss); 0 on everything, as Quake
// how many of the loudest channels are rendered so (1-64); the rest are panned as ever. questvox (his approval
// 2026-12-07, deepquest P11): 24 on the Quest standalone (and its Standalone preset), 32 on a PC: the mix's cost is the
// voices playing (~155 us of a core per voice per 1000 samples there; 32 voices at its 2048-sample paints ~10 ms).
// The quietest go first (selectVoices: Quake's loudness, the volume by distance), panned as ever.
#ifdef __ANDROID__
#define QVR_SND_VOICES_DEFAULT "24"
#else
#define QVR_SND_VOICES_DEFAULT "32"
#endif
QVR_CVAR(vr_snd_voices, QVR_SND_VOICES_DEFAULT, CVAR_ARCHIVE)
#undef QVR_SND_VOICES_DEFAULT
QVR_CVAR(vr_snd_voice_starts, "0", CVAR_NONE)  // (deepquest3/4) new spatial voices started a paint (a frame's mix); a burst over it (a crowd waking) is started over the next paints in order, none held more than two (0: all at once, as before); not saved (a cvar, not a tunable, so a release build can still change it)
QVR_CVAR(vr_snd_limiter, "1", CVAR_ARCHIVE)          // the mix's look-ahead peak limiter (loud sounds piling up, such as boxes blowing up together, brought down smoothly, not clipped: no crackle), and the effects allowed the 6 dB Quake kept for the music; 0: Quake's hard clip of the effects
QVR_CVAR(vr_snd_limiter_ceiling, "-1", CVAR_ARCHIVE) // dB of the output's full scale, the limiter's ceiling (-12-0; Quake clipped the effects at -6)
QVR_CVAR(vr_snd_frame, "256", CVAR_ARCHIVE)           // samples a voice renders at a time (256, 512, 1024): larger is cheaper, direction changes coarser
QVR_CVAR(vr_snd_occlusion, "0.8", CVAR_ARCHIVE)       // walls and doors between a sound and the head make it quieter and duller: strength (0 off, 1 full)
QVR_CVAR(vr_snd_occlusion_samples, "8", CVAR_ARCHIVE) // rays per sound: 1 on or off; more: partly hidden (a sphere's points)
QVR_CVAR(vr_snd_occlusion_radius, "0.5", CVAR_ARCHIVE) // m, the sphere a sound comes from (partial occlusion)
QVR_CVAR(vr_snd_air, "1", CVAR_ARCHIVE)               // far sounds lose their highs in the air
QVR_CVAR(vr_snd_falloff, "0.75", CVAR_ARCHIVE)        // Quake's distance falloff, scaled (1 Quake's; 0.75 the author's, a bit further; 0.5: sounds carry twice as far; 0 none): every sound, spatial or not
QVR_CVAR(vr_snd_reverb, "0.5", CVAR_ARCHIVE)          // the room's reverb, simulated from the map where the head is: wet mix (0 off)
QVR_CVAR(vr_snd_reverb_own, "0.25", CVAR_ARCHIVE)     // your own gun's and hands' sounds (from the hand) in the room's reverb: a share of any other sound's (1 the same; 0.25: a shot's crack over the room's wash, not buried in it, as with a gun in your hand; ROUND26.md "muffled")
QVR_CVAR(vr_snd_reverb_quality, "1", CVAR_ARCHIVE)    // 0 parametric (cheapest), 1 convolution (2 s of the simulated response), 2 convolution (3 s, more rays)
QVR_CVAR(vr_snd_reverb_interval, "0.25", CVAR_ARCHIVE) // s between the room's simulations (a pool task)
QVR_CVAR(vr_snd_reverb_duty, "-1", CVAR_NONE)         // the room's simulation (a pool task: ~300 ms a run on the Quest 3 in ad_tears, every vr_snd_reverb_interval: a core always busy) kept to this share of a worker, the next run waiting its last run's time over it; -1: 0.25 on the standalone headset, 0 (no cap) on a PC (questopt6c)
QVR_CVAR(vr_snd_reverb_still, "16", CVAR_NONE)        // units: the listener within this of the last simulation's place counts as standing still, and the room's simulation then runs every vr_snd_reverb_still_time (its response is in the world's frame: turning needs none); 0 off (questopt6c)
QVR_CVAR(vr_snd_reverb_still_time, "2", CVAR_NONE)    // s between the room's simulations while the listener stands still (vr_snd_reverb_still; questopt6c)
QVR_CVAR(vr_snd_reverb_half, "1", CVAR_NONE)          // the room's reverb simulated and convolved at half the mix's rate (22 kHz), its input and output resampled: about half its cost, the same sound, as it is low-passed to 5.5 kHz afterwards anyway (Quake's 11 kHz sound: sndspeed 11025); 0 at the full rate (questopt6-2)
QVR_CVAR(vr_snd_pitch_jitter, "10", CVAR_ARCHIVE)     // percent: the most frequent sounds (blows, swings, squishes, knocks, casings, footsteps) each played up to this much higher or lower at random (0 off)
// Punchier gunfire (vr_gunsfx.cpp; archive/ROUND23.md, "Punchier gunfire"; Sound > Gunfire).
QVR_CVAR(vr_gunsfx, "1", CVAR_ARCHIVE)               // the gunfire's extras below (0: every gun as before)
QVR_CVAR(vr_gunsfx_layers, "1", CVAR_ARCHIVE)        // a shot's close mechanical layer and low thump: volume (0 none)
QVR_CVAR(vr_gunsfx_tail, "1", CVAR_ARCHIVE)          // a shot's tail sized to the room (short indoors, long with an echo outdoors): volume (0 none)
QVR_CVAR(vr_gunsfx_vary, "4", CVAR_ARCHIVE)          // percent: each shot (and its layers) up to this much higher or lower, and half as much louder or quieter (0 off)
QVR_CVAR(vr_gunsfx_impacts, "1", CVAR_ARCHIVE)       // a bullet's or a nail's hit on a wall sounds of its surface (stone, dirt, metal, wood), at the surface: volume (0 none)
QVR_CVAR(vr_gunsfx_dryfire, "1", CVAR_ARCHIVE)      // an empty gun's dry click: its volume and a small tick in the hand (0 silent)
QVR_CVAR(vr_gunsfx_action, "1", CVAR_ARCHIVE)        // a gun's actions (breaking open, closing, a magazine in or out) heard from the action, not the muzzle
QVR_CVAR(vr_debug_gunsfx, "0", CVAR_NONE)                   // console lines for each shot's layers, tail and room, each punch and dry click
QVR_CVAR(vr_snd_hit_layer, "1", CVAR_ARCHIVE)        // the volume of a blunt blow's second layer, of what it hit (flesh, armour, wood, a wall; QC vr_crates.qc VR_Blunt_HitLayer; 0 none)
QVR_CVAR(vr_snd_hands, "1", CVAR_ARCHIVE)             // your weapons' and hands' sounds (QC CHAN_HAND: a parry, a reload, a holster) from the hand, not the middle of the head
QVR_CVAR(vr_snd_follow, "1", CVAR_ARCHIVE)            // sounds follow their thing as it moves (a rocket, a monster, a door)
QVR_CVAR(vr_snd_doppler, "1", CVAR_ARCHIVE)           // the pitch of things coming and going: scale (0 off, 1 physical)
QVR_CVAR(vr_snd_nearfield, "1.2", CVAR_ARCHIVE)         // a sound within a metre of the head: the nearer ear louder, the farther shadowed: strength (0 off)
QVR_CVAR(vr_debug_snd, "0", CVAR_NONE)                // 1: the voices and the simulations' times each second; 2: also each voice

// Desktop mirror of the headset view: 0 off, 1 on (vr_window_view says what it shows; 2, both eyes once, is on).
QVR_CVAR(vr_mirror, "1", CVAR_ARCHIVE)
// Recording (vr_window.cpp; archive/ROUND21.md, "Recording: smoothed mirror and spectator camera"): what the window shows
// (vr_mirror 0 still turns it off; window::ViewSetting). 0 the left eye as it is; 1 the left eye's smoothed mirror:
// its image turned to a steadied head orientation and cropped to the window; 2 the spectator camera: the scene
// rendered a third time for the window, from the head, steadied, with its own field of view; 3 both eyes as they are,
// side by side; 4 the right eye as it is; 5 the right eye's smoothed mirror.
QVR_CVAR(vr_window_view, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_window_smooth, "0.5", CVAR_ARCHIVE)      // seconds: the steadied orientation's lag (0 none .. 0.5); both modes
QVR_CVAR(vr_window_level, "0.5", CVAR_ARCHIVE)          // 0 .. 1: how much of the head's roll is taken out (1: the horizon level); both modes
QVR_CVAR(vr_window_zoom, "1.2", CVAR_ARCHIVE)         // smoothed mirror: 1 the widest crop of the eye's image .. 2 (the margin the steadying turns in)
QVR_CVAR(vr_spectator_fov, "130", CVAR_ARCHIVE)        // spectator camera: horizontal field of view, degrees (40 .. 160; the slider 60 .. 150)
QVR_CVAR(vr_spectator_scale, "1", CVAR_ARCHIVE)    // spectator camera: its resolution, times the window's (0.25 .. 2)
QVR_CVAR(vr_spectator_rate, "60", CVAR_ARCHIVE)        // spectator camera: drawn every frame (1), every 2nd or 3rd (2, 3), or at most this many times a second (more than 3); the window shows the last between
QVR_CVAR(vr_spectator_skip_hidden, "1", CVAR_ARCHIVE)  // spectator camera: 1 not drawn while the desktop window is minimized or hidden (nothing to see; drawn again the frame it shows; the menus' preview keeps it drawn while a menu shows it); 0 always drawn
QVR_CVAR(vr_spectator_bullettime_fx, "1", CVAR_ARCHIVE) // 1: bullet time's colour, tint and darkened edges in the spectator camera; 0: its normal look (headset unchanged)
QVR_CVAR(vr_spectator_preview, "1", CVAR_ARCHIVE)      // spectator camera: a small preview of its image in the headset's menus while it is on (bottom left, above its switch; vr_menuui.cpp)
QVR_CVAR(vr_spectator_aa, "1", CVAR_ARCHIVE)           // spectator camera: 1 the window's MSAA (vid_fsaa), as the eyes; 0 none
QVR_CVAR(vr_spectator_pos_smooth, "0.05", CVAR_ARCHIVE) // spectator camera: seconds, the steadied position's lag (0 none .. 0.3)
// Third person (specthird, his note vrtesthall_2026-12-05_02-56-57): the spectator camera behind and over the shoulder
// of your body while the headset stays first person (vr_window.cpp, placeThird). Off: from your head, as before.
QVR_CVAR(vr_spectator_third, "0", CVAR_ARCHIVE)          // 1: the spectator camera in third person; 0: from your head
QVR_CVAR(vr_spectator_third_dist, "72", CVAR_ARCHIVE)    // third person: units behind your head (16 .. 300)
QVR_CVAR(vr_spectator_third_height, "10", CVAR_ARCHIVE)  // third person: units above your head (-48 .. 128)
QVR_CVAR(vr_spectator_third_side, "16", CVAR_ARCHIVE)    // third person: units to your right (negative: the left shoulder; -64 .. 64)
QVR_CVAR(vr_spectator_third_smooth, "0.1", CVAR_ARCHIVE) // third person: seconds, how far it lags your moves and turns in the world (0 none .. 1); a teleport jumps
QVR_CVAR(vr_spectator_third_fov, "100", CVAR_ARCHIVE)    // third person: horizontal field of view, degrees (40 .. 160; 0: the spectator camera's)
// RenderDoc capture (vr_renderdoc.cpp): the corner's Capture Frame button (Menu Detail: Developer, RenderDoc attached) and vr_renderdoc_capture.
QVR_CVAR(vr_renderdoc_delay, "0", CVAR_NONE)        // seconds from the button's press to the capture (0, 1, 3): time to close the menu or get into position
QVR_CVAR(vr_renderdoc_frames, "1", CVAR_NONE)       // frames a capture holds (the button's; vr_renderdoc_capture takes its own)
QVR_CVAR(vr_renderdoc_hide_menu, "1", CVAR_NONE)    // 1: the menu is closed for the captured frame (and reopened after); 0: the capture shows it
// OBS's recording from the menus (vr_obs.cpp): its obs-websocket v5 server (OBS 28+: Tools > WebSocket Server Settings).
QVR_CVAR(vr_obs, "1", CVAR_ARCHIVE)                    // 1: while a menu is open, look for OBS and show its recording's row above the spectator camera's switch (a press starts or stops it); 0: never
QVR_CVAR(vr_obs_port, "4455", CVAR_ARCHIVE)            // obs-websocket's port (OBS's default 4455)
QVR_CVAR(vr_obs_password, "", CVAR_ARCHIVE)            // obs-websocket's password (OBS: Show Connect Info), if its authentication is on. Kept in the config in plain text; never printed
QVR_CVAR(vr_obs_process_check, "1", CVAR_NONE)         // 1: on this PC, connect only while OBS's process runs (obs64.exe), and say when its WebSocket server is off; 0: always try; 2 (test aid): act as if OBS were running
QVR_CVAR(vr_obs_spectator_tip, "1", CVAR_ARCHIVE)      // 1: once a session, entering a level in the headset with OBS running on this PC and the window not the Spectator Camera, a wrist tip suggests it (flashobs); 0: never
QVR_CVAR(vr_obs_mock, "0", CVAR_NONE)                  // 1 (tests): no OBS; requests answered by a mock that prints each and makes dummy recording files in vr_obs_mock_dir
QVR_CVAR(vr_obs_mock_dir, "", CVAR_NONE)               // the mock's recording folder ("": <game dir>/obsmock)
// Clean recording (Graphics > Recording, his note 2026-11-16): while OBS records (obs::recording(); the mock's too), what
// is left out of the picture, in the headset too (obs::hides).
QVR_CVAR(vr_obsrec_ghost_hands, "1", CVAR_ARCHIVE)     // 1: no Ghost Hands while OBS records
QVR_CVAR(vr_obsrec_debug, "1", CVAR_ARCHIVE)           // 1: no debug markers while OBS records (the weapons' hotspot marks, the profiler's panel)
QVR_CVAR(vr_obsrec_messages, "1", CVAR_ARCHIVE)        // 1: Recording Mode while OBS records (no tips, wrist messages or head-locked text: qvr::recordingClean)
QVR_CVAR(vr_obsrec_as_if, "0", CVAR_NONE)              // test aid (Debug > OBS): act as if OBS were recording (the clean recording's options apply)
// Takes and clips for trailers (vr_takes.cpp; TRAILER.md, "Takes and clips"): OBS's recordings as named, rated takes.
QVR_CVAR(vr_takes, "1", CVAR_ARCHIVE)                  // 1: each OBS recording is a take: renamed <date>_<scene>_t<NN>_<rating>, rated keep / maybe / reject; 0: OBS's files left alone
QVR_CVAR(vr_take_scene, "", CVAR_NONE)                 // the scene's name in the takes' names ("": the map's)
QVR_CVAR(vr_takes_replay, "1", CVAR_ARCHIVE)           // 1: OBS's replay buffer kept on while connected (vr_clip saves its last seconds); 0: left as OBS has it
QVR_CVAR(vr_takes_light, "1", CVAR_ARCHIVE)            // 1: a recording light while a take runs and the rating prompt after (headset: only in it, not the mirror; flat: a corner); 0: none
QVR_CVAR(vr_takes_light_flat, "0", CVAR_ARCHIVE)       // flat screen: 1: the light and prompt as a top-right corner line (OBS records it); 0: none (needs vr_takes_light 1; the headset light is unaffected)
QVR_CVAR(vr_takes_light_size, "1", CVAR_ARCHIVE)       // the light's and the prompt's size (times the default)
QVR_CVAR(vr_takes_light_right, "-0.33", CVAR_ARCHIVE)  // headset: where the light is, right of the view's middle (share of the distance)
QVR_CVAR(vr_takes_light_up, "0.27", CVAR_ARCHIVE)      // headset: and up
QVR_CVAR(vr_takes_light_dist, "1.2", CVAR_ARCHIVE)     // headset: and how far (metres)
QVR_CVAR(vr_takes_prompt_time, "10", CVAR_ARCHIVE)     // seconds the rating prompt shows after a take or a clip (0: never)
QVR_CVAR(vr_takes_gadget, "1", CVAR_ARCHIVE)           // 1: the wrist gadget's screen shows the takes' touch buttons while a take session is open (vr_takes_session); 0: never
QVR_CVAR(vr_takes_chord, "1", CVAR_ARCHIVE)            // in/out marks by controller during a take: 1 both thumbsticks clicked (in, then out); 2 off-hand stick click while the off grip is held; 0 off
QVR_CVAR(vr_takes_clip_seconds, "30", CVAR_ARCHIVE)    // a clip's length on the timeline when OBS does not say (its Replay Buffer's Maximum Replay Time)
QVR_CVAR(vr_takes_retake_delay, "0.5", CVAR_ARCHIVE)  // seconds after a retake's snapshot is loaded before its take starts (the view settled)
QVR_CVAR(vr_takes_connect_wait, "5", CVAR_ARCHIVE)    // seconds an action waits for OBS's connection (a take asked for before it is connected)
QVR_CVAR(vr_takes_keys, "0", CVAR_ARCHIVE)             // the recording keys' version set (1: F7 take, F8 clip, Home in, PgUp out, keypad 1/2/3 keep/maybe/reject; 2: Y vr_highlight_mark): each set once where unbound
// Slow motion (vr_timescale.cpp; archive/ROUND21.md, "Slow motion"): the whole simulation slowed (the server, the client's time,
// VR's own simulations on vr_gametime); the headset's view in real time; the hands follow their controllers slowed.
QVR_CVAR(vr_timescale, "1", CVAR_NONE)                 // the game's time per real second (0.05 .. 4; 1 normal); single player. Not saved: a game never starts slowed
QVR_CVAR(vr_slowmo_scale, "0.25", CVAR_ARCHIVE)        // the time scale vr_slowmo toggles to (bindable: bind x vr_slowmo)
QVR_CVAR(vr_timescale_ramp, "0.3", CVAR_ARCHIVE)       // real seconds the time scale takes to go all the way from 1 to 0 (or back), linearly (0: at once)
QVR_CVAR(vr_timescale_sound, "1", CVAR_ARCHIVE)        // 1: sounds play slowed and lower with the time scale (resampled); 0: at their normal speed and pitch
QVR_CVAR(vr_timescale_wav, "0", CVAR_ARCHIVE)          // 1: while Log Highlights runs, the game's sound also mixed a second time at normal speed in the game's time (no music; what you hear is unchanged) to highlights/<log>_gametime.wav (24-bit), a new file at each sync mark
QVR_CVAR(vr_timescale_hand_speed, "8", CVAR_ARCHIVE)   // m/s of the game's time: the most a hand moves in slow motion (a real-speed swing is no supersonic blow); 0: no limit
QVR_CVAR(vr_timescale_hand_spin, "20", CVAR_ARCHIVE)   // rad/s of the game's time: the most a hand turns in slow motion; 0: no limit
QVR_CVAR(vr_timescale_turn_realtime, "1", CVAR_ARCHIVE) // 1: the smooth turn at its real-time speed in slow motion (footage sped up shows it faster); 0: slowed with the world
QVR_CVAR(vr_timescale_move_realtime, "0", CVAR_ARCHIVE) // 1: the player's own movement (the stick, jumps, falls) and its weapons' timing in real time in slow motion; 0: slowed with the world
QVR_CVAR(vr_sandevistan, "0", CVAR_ARCHIVE)            // 1: in any slow motion the player runs in its own time (moves, turns, hands, weapons' timing, its missiles: vr_sandevistan_missiles), only the world slowed
QVR_CVAR(vr_sandevistan_missiles, "1", CVAR_ARCHIVE | QVR_RULE)   // in Sandevistan, the player's missiles (rockets, grenades, nails, thrown weapons, the hook) fly and think in its time too; 0: they join the slowed world
// Bullet time (vr_bullettime.cpp; archive/ROUND21.md, "Slow motion: bullet time and Sandevistan"): a hard tap on the gadget's screen slows the
// world for as long as the meter lasts.
QVR_CVAR(vr_bullettime_enabled, "1", CVAR_ARCHIVE | QVR_RULE)     // 1: a hard tap on the gadget's screen (vr_bullettime_tap) and vr_bullettime start and stop it; 0: off
QVR_CVAR(vr_bullettime_scale, "0.3", CVAR_ARCHIVE | QVR_RULE)     // the world's time scale while it runs (0.05 .. 1)
QVR_CVAR(vr_bullettime_duration, "15", CVAR_ARCHIVE | QVR_RULE)    // real seconds a full meter lasts (his 15, 20 before vr_cfg_version 202)
QVR_CVAR(vr_bullettime_meter_mode, "1", CVAR_ARCHIVE | QVR_RULE) // QVR round 22: how the meter fills: 1 earned (by the damage you deal living monsters, never over time: vr_bullettime_earn_*); 0 over time (vr_bullettime_recharge, 1.0's)
QVR_CVAR(vr_bullettime_earn_damage, "350", CVAR_ARCHIVE | QVR_RULE) // earned: the damage (health taken from living monsters, no overkill) that fills it from empty on Normal (times vr_bullettime_earn_skill<n> on the others); 350: about twelve grunts (30 health each)
QVR_CVAR(vr_bullettime_earn_active, "0.2", CVAR_ARCHIVE | QVR_RULE) // earned: damage dealt while it runs fills it at this share (0: not at all .. 1: fully; low: no endless slow motion)
QVR_CVAR(vr_bullettime_earn_skill0, "0.75", CVAR_ARCHIVE | QVR_RULE) // earned: Easy (skill 0): times vr_bullettime_earn_damage the damage that fills it (less: faster)
QVR_CVAR(vr_bullettime_earn_skill1, "1", CVAR_ARCHIVE | QVR_RULE)    // earned: Normal (skill 1): likewise (the baseline)
QVR_CVAR(vr_bullettime_earn_skill2, "1.2", CVAR_ARCHIVE | QVR_RULE)  // earned: Hard (skill 2): likewise
QVR_CVAR(vr_bullettime_earn_skill3, "1.5", CVAR_ARCHIVE | QVR_RULE)  // earned: Nightmare (skill 3): likewise
QVR_CVAR(vr_bullettime_recharge, "20", CVAR_ARCHIVE | QVR_RULE)   // over time (vr_bullettime_meter_mode 0): real seconds the meter takes to fill from empty (after the cooldown)
QVR_CVAR(vr_bullettime_cooldown, "2", CVAR_ARCHIVE | QVR_RULE)    // real seconds after it ends before it can start again (over time, the meter waits too)
QVR_CVAR(vr_bullettime_sandevistan, "0", CVAR_ARCHIVE | QVR_RULE) // 1: while it runs, the player runs in its own time (as vr_sandevistan)
QVR_CVAR(vr_bullettime_fx, "1", CVAR_ARCHIVE | QVR_RULE)          // its look's strength (0 off .. 1; spectator: vr_spectator_bullettime_fx); never for the recording's vr_timescale
QVR_CVAR(vr_bullettime_trigger, "0", CVAR_ARCHIVE | QVR_RULE)    // what starts and stops it: 0 the gadget (a hard tap on its screen: vr_bullettime_tap); 1 the left stick's press; 2 the right stick's press (that stick press then does only this in the game, never its bound key; the screen tap does nothing)
// The screen tap: a hard, deliberate strike on the gadget's screen by the other hand (its own middle) or the butt of the
// gun it holds, straight into the screen, that stops there. A swing across it, a soft touch or a hand passing by don't.
QVR_CVAR(vr_bullettime_tap, "1", CVAR_ARCHIVE | QVR_RULE)        // 1: a hard tap on the gadget's screen starts and stops it; 0: not
QVR_CVAR(vr_bullettime_tap_gesture, "1", CVAR_ARCHIVE | QVR_RULE) // the screen tap's gesture: 0 a single tap; 1 a double tap (two taps within vr_bullettime_tap_double_window, each at vr_bullettime_tap_double_speed or more)
QVR_CVAR(vr_bullettime_tap_blow_quiet, "0.5", CVAR_ARCHIVE | QVR_RULE) // QVR round 22: real seconds after a melee blow of the player's lands, or he shoves or bashes (either hand), in which screen taps don't count (a double tap's first waiting is dropped): a melee's thick turned slow motion on by accident; 0: off
QVR_CVAR(vr_bullettime_tap_both_held, "1", CVAR_ARCHIVE | QVR_RULE) // QVR round 22: 1: screen taps don't count while both hands hold an enemy or a ragdoll (foegrab, a ragdoll hold: a scuffle knocked the gadget; his note); 0: they do
QVR_CVAR(vr_bullettime_tap_calm_speed, "2.5", CVAR_ARCHIVE | QVR_RULE) // QVR round 22: m/s (real): screen taps don't count within 0.3 s of the gadget's hand going faster than this, or the tapping hand across the screen (its motion into and out of it is the tap's own; the play space's: walking aside); blows and shoves need 3 or more; 0: off
QVR_CVAR(vr_bullettime_tap_butt, "1", CVAR_ARCHIVE | QVR_RULE)   // 1: the butt of the gun the other hand holds taps too (its rearmost end); 0: only the hand
QVR_CVAR(vr_bullettime_tap_holding, "1", CVAR_ARCHIVE | QVR_RULE) // 1: the tapping hand may hold something (the hand or the gun's butt taps); 0: only an empty hand
QVR_CVAR(vr_bullettime_trigger_cooldown, "0.5", CVAR_ARCHIVE | QVR_RULE) // real seconds after a tap or stick press before the next counts (no double triggers)
QVR_CVAR(vr_bullettime_tap_sound, "0.4", CVAR_ARCHIVE | QVR_OWN) // QVR round 21: the gadget's click as a screen tap registers, from its screen (a double tap's first: vr/gadget_tap.wav; the tap that starts or stops it: vr/gadget_tap_on.wav): its volume (0: none .. 1)
// Bullet time's distortion trails (vr_bttrails.cpp; archive/ROUND21.md, "Bullet time's distortion trails"): F.E.A.R.'s wake
// behind bullets and projectiles, the view behind it bent as through a glass rod, fading along its length.
QVR_CVAR(vr_bullettime_trails, "1", CVAR_ARCHIVE | QVR_RULE)          // 1: in bullet time (and fading out over vr_bullettime_trails_fade after); 2: always (to look at them); 0: off
QVR_CVAR(vr_bullettime_trails_hitscan, "1", CVAR_ARCHIVE | QVR_RULE)  // 1: behind your hitscan shots (the shotguns' pellets, the rifles' bullets; tracer drawn or not)
QVR_CVAR(vr_bullettime_trails_nails, "1", CVAR_ARCHIVE | QVR_RULE)    // 1: behind nails (yours, traps')
QVR_CVAR(vr_bullettime_trails_explosives, "1", CVAR_ARCHIVE | QVR_RULE) // 1: behind rockets and flying grenades (an ogre's too)
QVR_CVAR(vr_bullettime_trails_enemy, "1", CVAR_ARCHIVE | QVR_RULE)    // 1: behind monsters' shots (lasers, spit, flames, vore balls, thrown flesh, grunts' bullets)
QVR_CVAR(vr_debug_bullettime, "0", CVAR_NONE)          // 1: prints it starting, stopping and refused, each tap, and each hit that refills the meter (earned); 2: also the screen tap's striking point and speeds every frame near the screen
// The flat HUD (the status bar, hudstyle) over the window's view while in VR: over the mirror (Left Eye, Smoothed
// Mirror) and over the spectator camera (off: the headset's view, the wrist gadget its HUD, for recording).
QVR_CVAR(vr_window_hud_mirror, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_window_hud_spectator, "0", CVAR_ARCHIVE)
// The head-locked text (centre prints, notify lines: pickups, messages) out of the window's view, for recording; the
// headset still shows it. The spectator camera's (on: trailers) and the mirror's (Left Eye, Smoothed Mirror; off).
QVR_CVAR(vr_spectator_hide_hud_text, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_mirror_hide_hud_text, "1", CVAR_ARCHIVE)
// Recording mode: no tips (vr_tips.cpp), no messages on the wrist gadget (its log and hologram: vr_gadget.cpp) and no
// head-locked text (centre prints, notify lines: vr_stereo.cpp), in the headset too: clean takes. The player's switch (Graphics > Recording), and the map's (QC sets it at every map
// load: 1 in the trailer scene, info_vr_trailer; 0 elsewhere). Either one turns it on: qvr::recordingClean().
QVR_CVAR(vr_recording_clean, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_recording_clean_map, "0", CVAR_NONE)
// Highlight markers for trailers (vr_highlights.cpp; docs/vr-port/TRAILER.md): the game's cool moments logged in real
// time from a sync mark to <game dir>/highlights/ (CSV as they happen; JSON and Resolve's marker EDL as the log stops).
QVR_CVAR(vr_highlights, "0", CVAR_NONE)               // 1: logging (set: a new log and its sync mark; cleared: its JSON and EDL written). Not saved
QVR_CVAR(vr_highlights_auto, "0", CVAR_ARCHIVE)       // 1: the log starts and stops with OBS's recording (one log a recording, its sync mark half a second in); OBS's connection is kept open for it (vr_obs)
QVR_CVAR(vr_highlights_flash, "0.2", CVAR_ARCHIVE)    // the sync mark's white flash over the desktop window (never the headset): real seconds (0: none)
QVR_CVAR(vr_highlights_beep, "1", CVAR_ARCHIVE)       // the sync mark's beep (vr/sync_beep.wav, 1 kHz): its volume (0: none)
QVR_CVAR(vr_highlights_fps, "60", CVAR_ARCHIVE)       // the marker EDL's frame rate: the recording's (OBS's) and the Resolve timeline's
QVR_CVAR(vr_highlights_min_score, "2", CVAR_ARCHIVE)  // the least score a moment needs to be a marker in the EDL (the CSV and JSON keep every one)
QVR_CVAR(vr_highlights_multikill, "3", CVAR_ARCHIVE)  // game seconds at most between two kills of one multi-kill
QVR_CVAR(vr_debug_highlights, "0", CVAR_NONE)         // 1: each highlight printed as it is logged

// Near clipping plane in the headset and in flatscreen play, in units (the plain desktop's is up to 4; a unit is 3 cm at World Scale 1.25):
// 0.02 .. 4 with the eyes' float depth (vr_depth_float), 1 .. 4 without (a 24-bit depth's precision far away).
QVR_CVAR(vr_nearclip, "0.1", CVAR_ARCHIVE)
// What you hold (weapons, hands) right at the eyes: 0 cut by the near plane like the rest, 1 never cut (depth clamp:
// parts nearer than the plane are drawn at it), 2 also both sides of it while an eye is inside its bounds (the
// inside of a gun pushed into your face blocks the view instead of showing through).
QVR_CVAR(vr_nearclip_held, "2", CVAR_ARCHIVE)
// The eyes' depth buffer: 1 32-bit float (with reversed Z, precise at any distance with a small near plane), 0 24-bit
// fixed point as the window's. Applies when the eyes' framebuffers are next made (vr_restart).
QVR_CVAR(vr_depth_float, "1", CVAR_ARCHIVE)
// GL safe mode (vr_glsafe.cpp; read before the window opens, so a change applies at the next start): 1 the optional GL
// features off (persistent mapped buffers, bindless, multi-bind, clip control, layered shadow casters, debug output,
// MSAA, the 8192 shadow atlas), each logged; also "-glsafe", and automatic after a start that crashed before its first
// map (Debug > Profiling and Memory; vr_glsafe_status, vr_glsafe_retry).
QVR_CVAR(vr_glsafe, "0", CVAR_ARCHIVE)
// GL vendor workarounds at start-up: 1 on AMD/ATI bindless textures off (as -nobindless: 1.0.0 crashed in AMD's driver
// at start-up on an RX 7900 XTX, and started with it), 0 every feature the driver offers.
QVR_CVAR(vr_gl_workarounds, "1", CVAR_ARCHIVE)
// The start-up trace (vr_startlog.cpp): 1 each step of the start-up and the first map's load in the console (logcat on
// Android) as it begins and ends, with a "still in" line every 2 s while one runs past 2 s; 0 quiet (quakevr/startup.log
// is still written). Read from the config once it ran: the lines before it always print.
QVR_CVAR(vr_startup_log, "1", CVAR_ARCHIVE)

// What a start without -vrmode or -flatscreenmode plays (vr_startmode.hpp): 0 asks, 1 VR, 2 flat screen. The question's
// Remember My Choice sets it.
QVR_CVAR(vr_start_in, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_start_remember, "0", CVAR_NONE) // the question's Remember My Choice, while it is asked
// Tests: 1 (as +vr_startmode_test 1) the question and VR Didn't Start in a test run too; 2 and the wait for SteamVR
// stopped at once, as by Escape.
QVR_CVAR(vr_startmode_test, "0", CVAR_NONE)

// The OpenXR runtime (vr_xr_runtime.hpp; an XR_RUNTIME_JSON the game was started with wins): 4 Auto, the one whose app is
// running (Virtual Desktop's Streamer: VDXR, or SteamVR when VD's own setting says so; SteamVR; Meta's OVRServer), else the system's active one; 0 the system's
// active one; 1 Virtual Desktop (VDXR); 2 SteamVR; 3 the manifest in vr_xr_runtime_json.
QVR_CVAR(vr_xr_runtime, "4", CVAR_ARCHIVE)
QVR_CVAR(vr_xr_last_runtime, "", CVAR_ARCHIVE)        // the manifest VR last started with: Auto's first when nothing runs
QVR_CVAR(vr_xr_runtime_json, "", CVAR_ARCHIVE)        // with vr_xr_runtime 3: the runtime's manifest (.json)
// Auto: when the chosen runtime fails to start (no headset, not running), try the other installed ones in turn before
// playing flat (1; an idle SteamVR, not the system's active runtime, only with 2: loading it starts SteamVR), or play
// flat at once (0).
QVR_CVAR(vr_xr_runtime_fallback, "1", CVAR_ARCHIVE)
// Seconds SteamVR is asked again for the headset while it says there is none yet (xrGetSystem's
// XR_ERROR_FORM_FACTOR_UNAVAILABLE: SteamVR just started, by the game or a moment before, hasn't found it through
// Virtual Desktop's or the Link's driver yet) before it counts as failed (and Auto tries the next runtime); 0 at once.
// (One the game starts itself is given longer: vr_xr_steamvr_cold, with a panel and a way to stop.)
QVR_CVAR(vr_xr_steamvr_wait, "5", CVAR_ARCHIVE)
// 1: the graphics DLLs a runtime loaded (d3d11.dll...) stay loaded when it unloads (vr_xr_runtime.hpp,
// keepGraphicsModules: NVIDIA's OpenGL driver crashed the game reading VDXR's d3d11.dll once unloaded); 0 they go
// with it (the old way, for the tests).
QVR_CVAR(vr_xr_keep_graphics_dlls, "1", CVAR_NONE)
// 1: a crash inside the OpenXR runtime while the game creates its swapchains, enumerates their images or stops it (an
// access violation: VDXR 1.1.0's null read in xrEnumerateSwapchainImages, 1.0.1) is caught: logged, that start fails
// (Auto tries the next runtime, else flat) instead of the game; 0 the game crashes with its report (for a debugger).
QVR_CVAR(vr_xr_guard, "1", CVAR_NONE)
// 1: diagnostics mode from the next start (as -diagnostics, from the window's creation): a debug GL context and its
// messages, the OpenXR loader's and debug messenger's output, the console, the crash report and the runtimes' logs in
// <game folder>/diagnostics/<date>_<time> (vr_diagnostics.cpp). Slower: for a bug report only.
QVR_CVAR(vr_diagnostics, "0", CVAR_ARCHIVE)
// The OpenXR debug messages, every run (in the run's logs/<date>_<time>/openxr_debug.log, rate-limited: vr_runlogs.cpp;
// verbose ones in diagnostics mode only): 1 the XR_EXT_debug_utils messenger once the instance is made; 2 also chained to
// its creation (the loader's messages while it is made); 0 none.
QVR_CVAR(vr_diagnostics_xr, "1", CVAR_NONE)
// 1: XR_LOADER_DEBUG=all before VR starts (vr_xr_runtime.hpp, loaderDebug): every OpenXR loader message (which runtime it
// reads, the library it loads, why it fails) in qvr_openxr.txt on Linux (its stdout and stderr caught), in diagnostics
// mode's debug_output.log on Windows. The loader reads it once: from the next game start if VR already started.
QVR_CVAR(vr_xr_debug, "0", CVAR_ARCHIVE)
// Diagnostics mode's OpenXR core validation layer (Khronos', shipped in quakevr/xr_layers): 1 every OpenXR call checked
// against the specification, the findings in openxr_validation.log; 0 not loaded (from the next VR start). Never loaded
// outside diagnostics mode.
QVR_CVAR(vr_diagnostics_xr_validation, "1", CVAR_NONE)
// 1: the next eye swapchain is requested with no GL context current (once; the game makes it current again first,
// logged: the test of that check, Misc/quakevr/xr_runtime_test.sh part 7).
QVR_CVAR(vr_xr_test_drop_context, "0", CVAR_NONE)
// The implicit OpenXR API layers installed (overlays, toolkits, capture tools: between the game and the runtime, listed in
// qvr_openxr.txt): 1 the loader loads them as usual; 0 each one is turned off by its manifest's disable_environment
// variable, from the next VR start (a workaround when one breaks the runtime: VDXR crashed in 1.0.0).
QVR_CVAR(vr_xr_api_layers, "1", CVAR_ARCHIVE)
// 1: the implicit OpenXR API layers known not to work with this game (it renders with OpenGL; vr_xr_runtime.cpp,
// incompatibleLayers: OBS's OpenXR mirror, Direct3D only, crashed VDXR in 1.0.1) turned off by their manifest's
// disable_environment variable at each VR start, each one said in the console and qvr_openxr.txt; 0 allowed.
QVR_CVAR(vr_xr_skip_incompatible_layers, "1", CVAR_ARCHIVE)
// While the runtime's own menu has the focus (the session VISIBLE, not FOCUSED: SteamVR's dashboard, Virtual Desktop's
// or Meta's menu): 1 the eyes are not rendered, the last frame is shown again (world-locked: the runtime reprojects
// it; the GPU left to the runtime's menu); 0 they are rendered as usual.
QVR_CVAR(vr_xr_unfocused, "1", CVAR_ARCHIVE)
// Android (the Quest) while VR runs: 0 the app's window gets no flat image and no present (the system never shows it:
// the headset's frames only); 1 drawn and presented as on the PC (the flat-panel APK). No effect on the PC.
QVR_CVAR(vr_android_window, "0", CVAR_NONE)
// While the runtime's own menu has the focus (as vr_xr_unfocused): 1 a single player game paused as the game's own
// menu pauses it (the world and its time stand still; the sounds faded to vr_xr_unfocused_volume, the music paused),
// resumed as the focus comes back; 0 it runs on (multiplayer always does: the server isn't paused for one player).
QVR_CVAR(vr_xr_unfocused_pause, "1", CVAR_ARCHIVE)
// The game's volume while vr_xr_unfocused_pause holds it (0 silent .. 1 unchanged), faded over a tenth of a second.
QVR_CVAR(vr_xr_unfocused_volume, "0", CVAR_ARCHIVE)
// The headset taken off, where the runtime has a sensor for it (XR_EXT_user_presence: the Steam Frame, SteamVR, the
// Quest's runtime; from PR #75, by Kasper Olesen): 1 it counts as the runtime's menu does (vr_xr_unfocused's held frame,
// vr_xr_unfocused_pause's pause) and the controllers' buttons are ignored until it is back on; 0 ignored, the game plays
// on. Automated runs ignore it too, whatever this says (nobody wears the headset): vr_debug_head_pose 1 (GPU tests on an
// unworn headset), the launch flag -unattended (the Quest's unmanned perf runs), a timedemo, vr_fixed_frames 1.
QVR_CVAR(vr_xr_user_presence, "1", CVAR_ARCHIVE)
// The runtime asking the game to exit (OpenXR's session EXITING: the player quit it from SteamVR's dashboard, Virtual
// Desktop's or Meta's menu): 1 the game quits as the console's quit does (the config saved); 0 it plays on flat (1.0.0's
// way; vr_restart starts VR again). The headset or runtime lost (LOSS_PENDING) always plays on flat.
QVR_CVAR(vr_xr_exit_quits, "1", CVAR_ARCHIVE)
// Debug: 1 the game acts as if the runtime's menu had the focus (vr_xr_unfocused_pause's pause, on any backend: the
// mock's too); 0 only the runtime says.
QVR_CVAR(vr_debug_runtime_menu, "0", CVAR_NONE)
// Debug: 1 the game acts as if its desktop window had lost the keyboard's focus (another program's window in front):
// the menus' warning, the window's reduced frame rate (vr_window_unfocused_rate), VR's and the flat screen's; 0 the window says.
QVR_CVAR(vr_debug_window_unfocused, "0", CVAR_NONE)
// Debug: 1 the game acts as if its desktop window were minimized (nothing of it visible: the spectator camera skipped,
// vr_spectator_skip_hidden); 0 the window says. For tests and benchmarks in a hidden test run (vr_debug_window
// minimize|hide|show does it for real).
QVR_CVAR(vr_debug_window_hidden, "0", CVAR_NONE)
// Debug: each VR frame's end waits this many ms inside the timed end call (OpenXR's xrEndFrame, the mock's), as a runtime
// holding the frames would (vr_xr_stall.cpp's held-frames lines: the test of them); 0 never.
QVR_CVAR(vr_debug_frame_stall_ms, "0", CVAR_NONE)
// The desktop window's frame rate while another program's window has the focus. 0 automatic: in VR as when focused
// (vr_mirror_hz), unless the GPU driver caps a background window's presents (NVIDIA's Background Application Max Frame
// Rate), whose wait held the headset's frames to that rate (10 fps, then Virtual Desktop stopped the session): found in
// a few frames, the presents then a little rarer than the cap (vr_mirrorcap.cpp); on a flat screen 16 ms of sleep a
// frame (CL_IdleWindow). 1 as when focused, whatever the driver does (vr_mirror_hz; host_maxfps). 2 always reduced: in
// VR 4 presents a second (vr_main.cpp mirrorUnfocusedHz), on a flat screen as 0. (0 was always reduced until 2026-12-18:
// the value kept for the new default, so a config that has it gets the automatic rule.)
QVR_CVAR(vr_window_unfocused_rate, "0", CVAR_ARCHIVE)
// While VR runs and the desktop window has the focus: -1 the mirror presented at most once each refresh of the window's
// display (a monitor slower than the headset: every 2nd headset frame or so), 0 every frame, more than 0 at most this
// many times a second. A present the display paces (the driver forcing vsync, G-SYNC's or the compositor's flip of the
// focused window) waits for the monitor once presents outrun it, and held the headset to the monitor's rate (60 Hz:
// stutter while focused, smooth minimized; GitHub issue #79). Presents spaced a refresh apart never wait.
QVR_CVAR(vr_mirror_hz, "-1", CVAR_ARCHIVE)
// Debug: N (Hz) while VR runs the desktop window's presents wait as on a monitor of that refresh with the GPU driver
// forcing vsync (a flip queue of one: a present while the last waits for its refresh waits too), and vr_mirror_hz -1
// counts that monitor's refresh; 0 off. For testing vr_mirror_hz on any monitor (a real-time test run).
// (The interval itself can't act it out: a driver forcing vsync keeps 1 whatever the game sets, 0 to 4.)
QVR_CVAR(vr_debug_mirror_vsync, "0", CVAR_NONE)
// Debug: N (Hz) while VR runs and the desktop window is unfocused its presents wait as under a GPU driver's cap on
// background windows (the next one let through 1/N s after the last), the test of vr_mirrorcap.cpp; -N the wait in the
// next frame's end call instead (the driver working on its own thread); 0 off.
QVR_CVAR(vr_debug_mirror_bgcap, "0", CVAR_NONE)
// The eye images' size, times the runtime's recommended (each side; SteamVR's includes its own resolution setting, 150%
// of the panel's area on Auto), at the next VR start: smaller images cost less to render, copy (SteamVR's OpenGL path
// copies each into its own textures) and keep in video memory. 0.5 .. 1.
QVR_CVAR(vr_xr_eye_scale, "1", CVAR_ARCHIVE)
// The Quest's runtime (Android; the PC's runtimes never get these extensions; vr_backend_openxr_quest.cpp), applied
// while the session runs, again when changed; 0 leaves the runtime's own. vr_xr_refresh_rate: the display's refresh
// rate in Hz (XR_FB_display_refresh_rate; the nearest one offered, e.g. 72, 90, 120). vr_xr_cpu_level and
// vr_xr_gpu_level (XR_EXT_performance_settings): 1 power savings, 2 sustained low, 3 sustained high, 4 boost.
// vr_xr_foveation (XR_FB_foveation): the eye images' fixed foveation, 1 low, 2 medium, 3 high, 4 high (top): Meta's
// HighTop, more of the top reduced (questfovmusic; refused: high shifted down) (dynamic: off).
QVR_CVAR(vr_xr_refresh_rate, "0", CVAR_ARCHIVE)
// vr_quest_check (each Android start, after the saved config; vr_gfxpresets.cpp): 1 the settings that break the Quest's
// frames (MSAA, bloom) set back, each said in the log; 0 only said.
QVR_CVAR(vr_quest_guard, "1", CVAR_ARCHIVE)
// questcrash (vr_gfxpresets.cpp): a graphics preset, Standalone or My Settings picked in VR whose frames then stay under
// this rate (the median of 8, after a second's grace) is put back as before the pick; 0: never.
QVR_CVAR(vr_preset_revert_fps, "5", CVAR_ARCHIVE)
QVR_CVAR(vr_xr_cpu_level, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_xr_gpu_level, "0", CVAR_ARCHIVE)
// audit_questcpu: the Quest's thread roles (XR_KHR_android_thread_settings; vr_backend_openxr_quest.cpp): 1 the main
// thread as the renderer's main thread and the pool's workers as application workers, 2 the main thread as the
// application's main thread instead, 3 the main thread alone (renderer); 0 none. A role given stays until a restart.
// Off: on his Quest 3 (2026-12-06) the runtime took the main thread's role but refused every worker's, nothing in the
// threads' scheduling changed (vr_threads_info, ps) and the frame's CPU was no lower (review/perf_1207/audit_questcpu.md).
QVR_CVAR(vr_xr_thread_hints, "0", CVAR_NONE)
// Application SpaceWarp (vr_spacewarp.cpp; the Quest's XR_FB_space_warp): 1 hands the runtime each eye's motion vectors
// and depth, and it shows a made-up frame between the game's (the game at half the display's rate). The eyes go
// through the post-process path then (the motion target needs the scene's own targets). Off by default (first beta).
QVR_CVAR(vr_xr_spacewarp, "0", CVAR_ARCHIVE)
// spacewarp3 (vr_dynres.cpp budgetMs): with SpaceWarp on, the share of its doubled frame period dynamic resolution
// plans the eyes' GPU time for (times vr_dynres_target; 0.5-1). The rest is the runtime's (its made-up frames on the same
// GPU) and headroom: given the whole period the scale rose to fill it and any heavy frame missed (a 55 ms hitch).
QVR_CVAR(vr_spacewarp_budget, "0.6", CVAR_ARCHIVE)
// FOV reduction (questvis; vr_backend_openxr_frame.cpp, vr_main.cpp scaledEyeSize): the rendered field of view shrunk by
// this many percent of each edge's tangent (0..30), the eyes drawn with as many fewer pixels a side (the same sharpness);
// the compositor shows black beyond. Any OpenXR headset; 0 off.
QVR_CVAR(vr_fov_reduce, "0", CVAR_ARCHIVE)
// vr_spacewarp_test (tests, Debug > Profiling): 1 makes SpaceWarp's motion vectors and depth every frame into the
// game's own images without a runtime that has it (the PC, the mock headset).
QVR_CVAR(vr_spacewarp_test, "0", CVAR_NONE)
// spacewarp3 (debug, Debug > Profiling): SpaceWarp's parts left out to find a fault worn or with the runtime's own
// overlay (debug.oculus.MVOverlay): bits 1 no motion at all (depth only), 2 no models' own motion (the camera's alone),
// 4 the play space's delta identity, 8 every frame marked skipped, 16 the runtime's images read back for
// vr_spacewarp_check (a stall each frame); 0 as made (the default).
QVR_CVAR(vr_spacewarp_debug, "0", CVAR_NONE)
// spacewarp3 (debug, tests on an unworn headset): the main stick's turn pushed this far (-1..1, right positive) as if
// held, every frame in the game (smooth or snap turning as set); 0 off.
QVR_CVAR(vr_debug_stick_turn, "0", CVAR_NONE)
QVR_CVAR(vr_xr_foveation, "0", CVAR_ARCHIVE)
// qfov: the eye images drawn straight into (their scene with it) whenever vr_xr_foveation is on (vr_stereo.cpp); 1 lets
// the runtime lower the level while the GPU has room (XR_FOVEATION_DYNAMIC_LEVEL_ENABLED_FB), vr_xr_foveation the most.
QVR_CVAR(vr_xr_foveation_dynamic, "0", CVAR_ARCHIVE)
// questfovmusic: the foveation pattern's vertical shift in degrees (XrFoveationLevelProfileCreateInfoFB's verticalOffset,
// -30..30; the runtime's sign convention is unspecified: Quest 3 at 0.9, -15 was 3.5 ms slower on the hub, +30 1.5 ms
// faster in the gib fight), with any level over 0; a change takes new swapchains.
QVR_CVAR(vr_xr_foveation_offset, "0", CVAR_ARCHIVE)
// C4q (QUEST_OPTIMISATIONS.md 6x; a probe): the eye swapchains' foveation create flags, read when they are made: 1 scaled bins
// (XR_SWAPCHAIN_CREATE_FOVEATION_SCALED_BIN_BIT_FB), 0 none (Meta's GLES sample's: the runtime's choice).
QVR_CVAR(vr_xr_foveation_flags, "1", CVAR_NONE)
// C4q (6x; a probe): bits narrowing the foveated images' crash in xrEndFrame: 1 late acquire and the image's invalidate
// allowed with them (off with vr_xr_foveation since C4p; on the Quest with plain images too since questcrash2), 2 the eye
// image released before it is detached
// from the engine's framebuffer (the order before C4q), 4 the eyes' path read from vr_xr_foveation itself, not from the
// images' level (before qfovcrash: Off after High mid-game crashed in xrEndFrame).
QVR_CVAR(vr_xr_foveation_probe, "0", CVAR_NONE)
// The headset panel's pixels per eye, "WxH", for the menu's status box (the runtime's resolution and the eyes' as a
// share of it, and its warning); "" looked up by the headset's name (Quest 2, 3, 3S, Pro, Index, Vive, Reverb G2,
// Pico 4...: SteamVR names none, Virtual Desktop and Meta do).
QVR_CVAR(vr_xr_panel, "", CVAR_ARCHIVE)
// The status box warns that the eyes are rendered too large (and says what lowers them) over this many times the
// panel's pixels (vr_xr_panel; 0 never) or, the panel unknown, over vr_xr_res_warn_mpx million pixels an eye (0 never).
// Debug > Profiling and Memory > Second Eye's Model Set-up: 1 each animated model's eye-independent set-up (its lerp, transform,
// light at its origin, instance data; r_alias.c R_AliasEyeSlot) made in the first eye's scene and reused by the
// second's; 0 made again for each eye.
QVR_CVAR(vr_alias_eye_cache, "1", CVAR_NONE)
// Debug > Profiling and Memory > Shadow Caster Set-up Shared: 1 each animated shadow caster's whole instance (pose, matrix,
// zero blend, swing rows) made once for the frame's shadow lights and copied into the others' batches, its depth draws
// with no textures bound (no fragment shader reads them), and the first eye's scene taking the shadow pass's lerp and
// matrices for the same models (r_alias.c R_AliasTransformShared); 0 as before (only the lerp and the matrix shared by the
// lights). The same images either way.
QVR_CVAR(vr_shadow_setup_share, "1", CVAR_NONE)
// Debug > Profiling and Memory > Cull Posed Models: 1 the IK-posed models (your body, its mirror image, the jointed hands,
// the ragdolls) culled out of each eye's view and each shadow face by their bones' box (r_alias.c R_AliasPosedBox); 0 drawn
// into every view and face, as before.
QVR_CVAR(vr_alias_cull_posed, "1", CVAR_NONE)
// Graphics > Models "Near Models First" (questspikes4): the world's opaque models within this many units of the eye
// (their bounds) drawn before the world too, armour shells before their wearers (vr_render.cpp VR_AliasPlayerFirst);
// the same picture. 0: after the world, as before. Standalone sets it (the Quest's up-close GPU).
QVR_CVAR(vr_alias_near_first, "0", CVAR_ARCHIVE)
// Debug > Profiling and Memory > Body Pre-pass: (C5c, QUEST_OPTIMISATIONS.md 6zn) 1 your body (and its mirror image) drawn into
// the depth first, then shaded once a pixel, as before; 0 shaded as drawn: its skinning run once a view, not twice (the
// Quest preset's choice when it measures faster: a tiler's own hidden surface removal does the pre-pass's work).
QVR_CVAR(vr_alias_prepass_body, "1", CVAR_NONE)
// Debug > Profiling and Memory > Pose the Head: (C5d, QUEST_OPTIMISATIONS.md 6zo) for GPU tests on an unworn headset, OpenXR only:
// 1 the rendered head set level at vr_debug_head_pitch degrees (down positive) and vr_debug_head_height high, its yaw kept, the eyes
// with it (the layers still carry the runtime's poses); vr_debug_hands_front 1 also puts both hands in front of it at
// the waist (a worn view's forearms). 0 as tracked.
QVR_CVAR(vr_debug_head_pose, "0", CVAR_NONE)
QVR_CVAR(vr_debug_head_pitch, "0", CVAR_NONE)
QVR_CVAR(vr_debug_head_height, "1.65", CVAR_NONE) // questspikes4: the posed head's height (m; 1.1 a crouch or a seat: the up-close scene's eyes at a grunt's chest)
QVR_CVAR(vr_debug_hands_front, "0", CVAR_NONE)
// Debug > Profiling and Memory > Keep Light Casters: 1 each dynamic light's world shadow casters kept between frames
// while it stays inside the sphere they were collected for (a moving light's collected 24 units wider; vr_lighting.cpp
// collectWorldCached); 0 collected again for each light each frame. The same images either way.
QVR_CVAR(vr_shadow_caster_cache, "1", CVAR_NONE)
// Debug > Profiling and Memory > Single-Pass Stereo: 1 the opaque world, brush models and the alias models other than
// the view entities drawn once for both eyes (GL_OVR_multiview2, vr_stereo_single.cpp, docs/vr-port/STEREO.md), the
// rest per eye from a copy of its layer; 0 every pass per eye. Two passes all the same without
// the extension, or with MSAA without GL_EXT_multiview_texture_multisample.
QVR_CVAR(vr_stereo_single, "0", CVAR_ARCHIVE)
// Debug > Profiling and Memory > Single-Pass Stereo's Passes: what the multiview pass draws (the rest per eye), bits:
// 1 the opaque world and brush models, 2 the alias models (not the view entities); 3 both. +8 (kept for the A/B,
// reason: the pass's frustum culling is a suspect in the unresolved left-eye silhouettes; both eyes' PVS still).
// (bit 4, questopt6d's per-layer clears, retired 2026-12-09 with its A/B concluded)
QVR_CVAR(vr_stereo_single_passes, "3", CVAR_NONE)
// Debug > Profiling and Memory > Foveation Bits Log (fovcheck, perf_1207/singlepass.md s8): 1 reads each eye image's
// GL_QCOM_texture_foveated bits every time it is about to be drawn (vr_stereo.cpp probeFoveation): a console line when an
// image's bits change, and once a second every image's frames drawn and how many unfoveated (bits 0). 0 (default) off.
// (kept 2026-12-09: the Quest 3's runtime foveation verifier -- foveation stays an active area on this hardware, the
// depth-fov experiment having failed on its driver)
QVR_CVAR(vr_xr_foveation_bits_log, "0", CVAR_NONE)
QVR_CVAR(vr_stereo_single_ran, "0", CVAR_ROM) // (read-only: 1 when the last frame's eyes were single-pass; tests wait on it: stereo_single_es_test.sh)
// 1: a line a second in qvr_openxr.txt while VR runs: the frames (rendered, the last one shown again, without layers),
// the display periods missed, and each OpenXR call's time (average and worst), the session's state; 0 none.
QVR_CVAR(vr_xr_log_timing, "0", CVAR_NONE) // (1 before vr_cfg_version 202)
// Debug > Profiling: the perf recorder (vr_perfrec.hpp): 1 writes every frame's times and events to a CSV (on Android the
// app's internal files/perf/, else <game>/profile/perf/) until set back to 0 (a new file each time); not saved.
// Debug > Profiling > World Models Pre-pass: 1 the world's models (monsters, items) drawn into the depth first, then
// shaded once a pixel (as before); 0 shaded as drawn: a draw a batch less (the A/B; from agent/quest).
QVR_CVAR(vr_alias_prepass_world, "1", CVAR_ARCHIVE) // saved (C5j): the Quest preset sets 0, kept across starts
// qlrz, a probe: 0 GL_SAMPLE_SHADING never enabled (Ironwail enables it throughout; its rate is vid_fsaamode's).
QVR_CVAR(vr_gl_sample_shading, "1", CVAR_NONE)
// Debug > Profiling > LRZ Probe (qlrz): is the tiler's early depth rejection (Adreno's LRZ) alive at a point of the
// eye's scene? n > 0: at point n (1 after the clear, 2 after the lenses' hidden area, 3 after the opaque world and
// models, 4 after the sky, 5 at the scene's end) two opaque quads over the middle quarter of the eye, a near one
// (magenta) then one behind it (green): every pixel of the second is one LRZ can kill (ovrgpuprofiler -t, "LRZ Pixels
// Killed"). n < 0: at point -n one quad far behind the scene (hidden: the picture kept): killed where the scene's own
// draws wrote LRZ. 0 off.
QVR_CVAR(vr_debug_lrz_probe, "0", CVAR_NONE)
// questperf2: bisecting what ends the Quest's LRZ in the opaque entity pass. The opaque pass's alias batches (not the
// shadow maps', the translucent ones or the outlines) are numbered from 0 in each eye's scene: only those from
// vr_debug_alias_first, vr_debug_alias_count of them (-1: all) are drawn (their set-up still runs);
// vr_debug_lrz_probe 8 draws the probe's quad pair right after batch vr_debug_alias_probe_at. 6 and 7 are the points
// after your own models drawn first and after the world and brush models. vr_debug_alias_lrz (bits) changes the opaque
// batches' state: 2 no clip distance, 4 shaded by the depth-only program, 8 none of the extra buffers and textures
// bound, 16 no depth pre-pass, 32 no motion-vector draw buffers.
QVR_CVAR(vr_debug_alias_first, "0", CVAR_NONE)
QVR_CVAR(vr_debug_alias_count, "-1", CVAR_NONE)
QVR_CVAR(vr_debug_alias_probe_at, "0", CVAR_NONE)
QVR_CVAR(vr_debug_alias_lrz, "0", CVAR_NONE)
QVR_CVAR(vr_debug_hide_models, "", CVAR_NONE)   // alias models whose name holds any of these comma-separated parts are not drawn in the eyes (vr_render.cpp VR_AliasDebugHidden; questperf)
QVR_CVAR(vr_gl_passes, "0", CVAR_NONE)            // 1: the next frame's draw framebuffer binds and alias batches listed in the console (vr_profile.cpp; back to 0 after)
QVR_CVAR(vr_perf_record, "0", CVAR_NONE)
// Tests of the choice without the real runtimes (docs/vr-port/TESTING.md, "OpenXR runtime choice"): vr_xr_test 1 reads
// the installed runtimes (manifests, comma-separated), the active one and the running processes from these instead of
// the registry and the system (and never loads the real active runtime). vr_xr_test_fail: runtimes (parts of their
// manifests' paths or labels, comma-separated; * all) that fail at once, as if they had no headset (also without
// vr_xr_test: a real runtime's failure, to see the fallback).
QVR_CVAR(vr_xr_test, "0", CVAR_NONE)
QVR_CVAR(vr_xr_test_runtimes, "", CVAR_NONE)
QVR_CVAR(vr_xr_test_active, "", CVAR_NONE)
QVR_CVAR(vr_xr_test_processes, "", CVAR_NONE)
QVR_CVAR(vr_xr_test_fail, "", CVAR_NONE)
// With vr_xr_test 1: the implicit API layers' manifests (comma-separated paths) read instead of the registry's.
QVR_CVAR(vr_xr_test_layers, "", CVAR_NONE)
// Virtual Desktop's own OpenXR runtime setting as Auto reads it (with or without vr_xr_test): "" the Streamer's
// %ProgramData%\Virtual Desktop\StreamerSettings.json (none with vr_xr_test 1); a number, VD's: -1 unknown, 0 Automatic,
// 1 SteamVR, 2 VDXR; or another StreamerSettings.json to read.
QVR_CVAR(vr_xr_test_vd_runtime, "", CVAR_NONE)
// Eye image size: the runtime's recommended size (SteamVR's supersampling included) times this,
// per side (0.5 .. 1.5; pixels go with its square), within the runtime's largest.
QVR_CVAR(vr_render_scale, "1", CVAR_ARCHIVE)
// Dynamic resolution (vr_dynres.cpp, round 22): the eyes' scale lowered while their GPU time is over the budget, raised
// back slowly; with headroom it stays at the ceiling (Render Scale: as without it).
QVR_CVAR(vr_dynres, "1", CVAR_ARCHIVE)            // 0 off, 1 on with a headset, 2 the mock headset too (tests)
QVR_CVAR(vr_dynres_target, "0.85", CVAR_ARCHIVE)  // ... the budget: this share of the headset's display period (0.3-1) for the eyes' GPU time
QVR_CVAR(vr_dynres_min, "0.6", CVAR_ARCHIVE)      // ... the lowest scale it goes to
QVR_CVAR(vr_dynres_min_fight, "0", CVAR_ARCHIVE)  // ... below vr_dynres_min, the lowest in a fight: only once the eyes stayed over the budget at vr_dynres_min for vr_dynres_fight_frames; shut again once risen back to vr_dynres_min (0: none; Standalone 72 Hz: 0.55)
// questdefaults (his call 2026-12-07 on deepquest P8): per-map values on the Quest standalone (0: none, a PC's), worked
// out each frame from the map played, never written into vr_dynres_min / vr_render_scale (vr_dynres.cpp MapRule).
#ifdef __ANDROID__
#define QVR_DYNRES_MIN_HUB_DEFAULT "0.55"
#define QVR_RENDER_SCALE_AD_MAX_DEFAULT "0.9"
#else
#define QVR_DYNRES_MIN_HUB_DEFAULT "0"
#define QVR_RENDER_SCALE_AD_MAX_DEFAULT "0"
#endif
QVR_CVAR(vr_dynres_min_hub, QVR_DYNRES_MIN_HUB_DEFAULT, CVAR_ARCHIVE)           // ... in the hub (vrstart): the lowest scale, when below vr_dynres_min (its vista is the Quest's heaviest view; 0: vr_dynres_min there too)
QVR_CVAR(vr_render_scale_ad_max, QVR_RENDER_SCALE_AD_MAX_DEFAULT, CVAR_ARCHIVE) // in Arcane Dimensions' maps: Render Scale at most this (they are CPU-bound on the Quest; 0: no cap)
// ... the values a preset last wrote into vr_dynres_min / vr_render_scale (presetcore::setByPreset; "" none yet; "mine"
// after Restore My Settings: the player's own, presetcore::setAsPlayers): the
// rules above apply only while the setting holds that (or, never written, its default), never to the player's own value
QVR_CVAR(vr_dynres_min_preset, "", CVAR_ARCHIVE)
QVR_CVAR(vr_render_scale_preset, "", CVAR_ARCHIVE)
#undef QVR_DYNRES_MIN_HUB_DEFAULT
#undef QVR_RENDER_SCALE_AD_MAX_DEFAULT
QVR_CVAR(vr_dynres_fight_frames, "36", CVAR_ARCHIVE) // ... frames over the budget at vr_dynres_min before vr_dynres_min_fight opens (each frame under takes 4 back)
QVR_CVAR(vr_dynres_max, "-1", CVAR_ARCHIVE)       // ... the highest (its ceiling); below 0: vr_render_scale
QVR_CVAR(vr_dynres_log, "0", CVAR_NONE)           // ... 1: a console line at each change (Debug > Profiling); 2: also the scale and the eyes' GPU time twice a second
QVR_CVAR(vr_dynres_test_load, "0", CVAR_NONE)     // ... an artificial GPU cost in each eye, units of work a pixel (Debug > Profiling; 0 none; negative: that load for one frame, a spike)
// Leave out the pixels the lenses never show (the runtime's hidden area, XR_KHR_visibility_mask):
// filled black and at the near plane before the scene, so the scene's shaders skip them.
QVR_CVAR(vr_visibility_mask, "1", CVAR_ARCHIVE)
// Mock backend: a round hidden area (the corners outside a circle), to test vr_visibility_mask.
QVR_CVAR(vr_mock_hidden_area, "0", CVAR_NONE)
// Mock backend: its eye images' size (square, 256..4096; read when the images are made, before the first frame in VR).
QVR_CVAR(vr_mock_eye_size, "1024", CVAR_NONE)
// Mock backend: its eye images' height when not square (a headset's: VD's Ultra on a Quest 3 is 2688 x 2784; 0: square,
// vr_mock_eye_size; read when the images are made). The GPU benchmark's (BENCHMARKS.md, "GPU benchmark").
QVR_CVAR(vr_mock_eye_height, "0", CVAR_NONE)
// Mock backend: the layers of its eye images whatever the backend's rule says (0: the rule: one image of two layers on a
// tiler and with vr_stereo_single, else an image an eye; 1: an image an eye; 2: one of two layers). To test every way.
QVR_CVAR(vr_mock_eye_layers, "0", CVAR_NONE)
// Mock backend: the display's refresh it reports, Hz (a runtime's predicted display period: dynamic resolution's budget,
// the FPS gadget's; 0: none, as before: dynres then assumes 90 Hz).
QVR_CVAR(vr_mock_refresh, "0", CVAR_NONE)
// Mock backend: 1 its frames come at vr_mock_refresh, as xrWaitFrame paces a headset's (a late frame waits for the next
// refresh); 0 as fast as they can. For real-time tests of the pacing (run.sh -RealTime).
QVR_CVAR(vr_mock_pace, "0", CVAR_NONE)
// Mock backend: a shaky head (recording tests): small quick turns of this many degrees (pitch, yaw and roll, sums of
// sines at 5 to 13 Hz) over a slow turn of vr_mock_shake_turn degrees a second (from when it starts), both from the head's vr_mock_look.
QVR_CVAR(vr_mock_shake, "0", CVAR_NONE)
QVR_CVAR(vr_mock_shake_turn, "0", CVAR_NONE)
// Upscaling and foveated rendering (round 20; vr_upscale.cpp, vr_foveated.cpp, ROUND20.md (removed 2026-10-06; git history)).
QVR_CVAR(vr_upscale, "1", CVAR_ARCHIVE)                // below vr_render_scale 1, the upscale to the headset's size: 0 bilinear, 1 AMD FSR 1 (EASU + RCAS), 2 NVIDIA Image Scaling, 3 nearest (pixelated)
QVR_CVAR(vr_upscale_sharpness, "0.5", CVAR_ARCHIVE)    // ... its sharpening, 0 none .. 1 most (FSR: RCAS 2 stops below its most at 0.1, its most at 1; NIS: its slider)
QVR_CVAR(vr_foveated, "3", CVAR_ARCHIVE)               // fixed foveated rendering (NVIDIA variable-rate shading): 0 off, 1 conservative, 2 balanced, 3 aggressive
QVR_CVAR(vr_foveated_debug, "0", CVAR_NONE)            // show the shading rates (yellow 2x2, red 4x4) and vr_upscale_radius (cyan) in the eyes and the mirror; on the Quest the foveation's zones (vr_gl_foveation's exactly, else vr_xr_foveation's modelled: yellow half, red a quarter of the pixels); 2: vr_xr_foveation's modelled zones on any headset (questrender)
// Eye-tracked foveation (archive/ROUND25.md, "Quest Pro"): the full-rate region follows the eyes' gaze, not the lens centre
// (XR_EXT_eye_gaze_interaction: Quest Pro via Virtual Desktop with eye tracking forwarded, Varjo, Vive Pro Eye...).
// 1 (the default since his ask, 2026-11-21: "if we detect that eye tracking is available, we use it; if we don't, we
// just foveate in the centre"): the extension asked for at VR start when the runtime offers it; the gaze used while
// tracked, the lens centre otherwise (no tracker, a blink), frame by frame, nothing to restart. 0: never asked for (no
// tracker started, no permission asked); set back to 1, it is used from the next VR start (the menu line says so).
QVR_CVAR(vr_foveated_gaze, "1", CVAR_ARCHIVE)
// Mock backend: a gaze "right up" in degrees from the head's forward ("": no eye tracking), for vr_foveated_gaze.
QVR_CVAR(vr_mock_gaze, "", CVAR_NONE)
// Mock backend: 1 it has an eye tracker (EyeTracking::Ready, vr_mock_gaze its gaze); 0 the runtime offers none
// (NotOffered, no gaze): the foveation's fallback to the lens centre, switched live (vr_foveated_gaze_test).
QVR_CVAR(vr_mock_eye_tracking, "1", CVAR_NONE)
// Mock backend: the left eye's field of view "left right up down" in degrees out from its forward (the right eye's
// mirrored: its left is the left eye's right), as a headset's runtime reports them; "" the mock's own (45.8 each way,
// both eyes alike). "quest3": the Quest 3's (54 43 47 51 for the left eye: each eye sees more on its own side, the
// part the other eye does not). For single-pass stereo's parity where only one eye sees (stereo_single_es_test).
QVR_CVAR(vr_mock_fov, "", CVAR_NONE)

QVR_CVAR(vr_enabled, "0", CVAR_NONE)
// No main hand setting (archive/ROUND21.md, "Handedness: separate options"): the hands are the physical ones, and each thing
// that has a side has its own setting: vr_stick_swap (which stick moves), vr_gadget_arm, vr_flashlight_side.
QVR_CVAR(vr_stick_swap, "0", CVAR_ARCHIVE | QVR_OWN) // 0: the left stick moves (and, Move Towards: Hand, the left hand steers), the right turns; 1: the other way round (hands::moveHand)
QVR_CVAR(vr_button_swap, "0", CVAR_ARCHIVE) // 1: the controllers' face buttons and stick clicks swapped as keys (A<->X, B<->Y, RTHUMB<->LTHUMB: whatever is bound to A acts from X), for left-handed play with the sticks swapped (jump off the moving hand); key names shown mirrored. Per-hand gestures stay on their hand (vr_input.cpp swappedKeys)
QVR_CVAR(vr_fakevr_handroll, "0", CVAR_NONE)
QVR_CVAR(vr_crosshair, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_crosshair_depth, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_crosshair_size, "1", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_crosshair_alpha, "0.85", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_crosshair_hue, "-1", CVAR_ARCHIVE | QVR_OWN)        // its colour: hue (degrees; 0 red; -1 vr_player_hue)
QVR_CVAR(vr_deadzone, "10", CVAR_ARCHIVE)
// The moving stick (vr_input.cpp moveStick, VR_AdjustMove; archive/ROUND22.md "Thumbstick locomotion response"): its push's
// length (not each axis) past vr_deadzone (% inner) up to the last vr_deadzone_outer % of its travel (full) rescaled
// onto 0..1, the direction kept; then that to the power vr_move_curve (1 linear; more: finer slow speeds) times the
// top speed, cl_forwardspeed (times cl_movespeedkey running) but never past sv_maxspeed, so the whole travel counts.
// The outer 20 %: a thumb held hard forward reads 0.7..1.0 as it slips (his take of 2026-11-01: a run's speed dipped
// with it, "a hitch"); from 0.8 on is full, as the old response's top fifth was (running asked 400 against 320).
QVR_CVAR(vr_deadzone_outer, "20", CVAR_ARCHIVE)
QVR_CVAR(vr_move_curve, "1.6", CVAR_ARCHIVE)
// Degrees off straight ahead, back or a side within which the moving stick's direction is exactly that way, the rest
// of each quadrant spread over what is left (moveSnap; 0 off). A thumb "straight" reads a few degrees to 15 off (his
// runs of 2026-11-02: x 0.13 at y 0.88, 8 degrees): the response of 2026-10-25 walks that angle, the per-axis deadzone
// before it took it away.
QVR_CVAR(vr_move_snap, "15", CVAR_ARCHIVE)
// Seconds a full push is held as the thumb slips off it, then falling to the push in a moment (moveHold; 0 off). His
// thumb held hard forward dips to 0.55..0.75 for a tenth of a second, about three times a second (2026-11-02, up to 28%
// slower each time, 309 to 223 u/s: the hitch); a push let go (under a quarter of the travel) stops at once.
QVR_CVAR(vr_move_hold, "0.4", CVAR_ARCHIVE)
// 1: walking (cl_alwaysrun 0, the speed button up), the stick walks up to vr_move_autorun_threshold of its push (the
// rescaled length, before the curve) and pushed past it eases into running in a moment; back under it, into walking.
QVR_CVAR(vr_move_autorun, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_move_autorun_threshold, "0.9", CVAR_ARCHIVE)
// Arm-swing sprint (vr_armrun.cpp; his ask, 2026-11-30): 1, in a headset, the moving stick's top speed is a middle one
// between the walk and the run (vr_armrun_base), and swinging the arms as in running (the two hands in turn, at any
// height: forward and back at the sides, pumping by the chest) eases it up to a sprint (vr_armrun_sprint) while the swinging goes on, back down after. It replaces the Default
// Speed, the speed button and Walk Into Run while on. 0 (the default): off.
QVR_CVAR(vr_armrun, "0", CVAR_ARCHIVE)
// The arm-swing sprint's leniency (armsprint3, his note vrtesthall_2026-12-03_00-50-25: "a general leniency multiplier
// ... a single value that sort of makes it all around more lenient or less lenient"): every threshold of what counts as
// swinging the arms (Debug > Tunables, Locomotion > Arm-Swing Sprint) scaled by it: the least pump speed and travel and
// the swing line's share divided by it, the slowest swing slower and the fastest faster, the alternation's margin over
// one hand alone narrower, the pumps to start fewer and the grace longer (vr_armrun.cpp Limits). 1: the tunables as
// they are; 2 twice as lenient; 0.5 half (0.25..4).
QVR_CVAR(vr_armrun_leniency, "1", CVAR_ARCHIVE)
// 1: firing a gun (a shot or a stream weapon's flame, QC VR_WeaponFired: not a trigger press that fires nothing, a grab
// or a melee swing) stops the arm-swing sprint, as before 2026-12-03 but on real shots only (his note
// vrtesthall_2026-12-03_00-54-25). 0 (the default): firing never stops it.
QVR_CVAR(vr_armrun_firestop, "0", CVAR_ARCHIVE)
// 1: the arm-swing sprint's detector state floating ahead of the eyes (Debug > Reports; vr_armrun_report prints it).
QVR_CVAR(vr_debug_armrun, "0", CVAR_NONE)
// 1: the speed button (+speed: the off hand's stick click as shipped, LTHUMB; Shift) toggles instead of being held: a
// press switches to the other speed (cl_alwaysrun's other), the next press back (vr_input.cpp sprintToggle). The
// switch ends by itself, back to the Default Speed, when you stop after moving with it: nothing asks to move across the
// ground (the stick in its deadzone, no move key; swimming straight up or down, crouching on the spot count as
// stopped) for sprintToggleIdleSeconds (0.3 s: a stick flicked through its deadzone keeps it; a press while standing
// waits for you to move); when you die or the intermission comes; at a new map; when a menu opens over the game (as
// the held buttons let go); when this is set to 0. 0 (the default): held, as Quake's.
// (A player's ask, 2026-11-19: click the stick to sprint rather than hold it.)
QVR_CVAR(vr_sprint_toggle, "0", CVAR_ARCHIVE)
// Seconds after a stick click lets go during which a new press is the switch bouncing, not a click (vr_input.cpp
// debounceStickClicks): his Quest controllers' takes (NOTES.md vrfiringrange_2026-11-21_00-23-29) show a let go
// followed 11-44 ms later by a press of 11-33 ms, read as a second click (the sprint toggle switched twice); his real
// clicks are 100 ms long or more, 367 ms apart at the least. Both sticks, every use of the click. 0: off.
QVR_CVAR(vr_stick_click_debounce, "0.08", CVAR_ARCHIVE)
// 1: the other speed by double-tapping the moving stick (vr_input.cpp doubleTapStep; a tester's idea, 2026-11-18): a quick push
// (half its travel or more past the deadzone, let go within vr_move_doubletap_window seconds), let go (under a quarter of
// its travel), and a push the same way (within 45 degrees) within the window again: the Default Speed's other (cl_alwaysrun 0:
// running; 1: walking; his ask, 2026-11-21) until the stick is let go (or as the sprint toggle ends: death, the
// intermission, a new map, a menu), whatever the speed button says. The VR stick's only (not keys, not a gamepad).
// 0 (the default): off.
QVR_CVAR(vr_move_doubletap, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_move_doubletap_window, "0.3", CVAR_ARCHIVE) // seconds: the first push's most, and the gap's
// The least speed (units a second) a push just past the deadzone asks on the ground (vr_input.cpp moveMinSpeed): -1
// a little over what Quake's ground friction lets you hold (44: asked less, you stand), 0 none (from 0).
QVR_CVAR(vr_move_min_speed, "-1", CVAR_ARCHIVE)
QVR_CVAR(vr_debug_stick, "0", CVAR_NONE) // Debug: twice a second, the moving stick's push, the speed asked and moved (vr_input.cpp stickDebug)
// Ways to the menu besides the controller's menu button, which some controllers and runtimes never pass to the game
// (Pico controllers under SteamVR: player report, archive/ROUND22.md "Menu on any controller"). Each is a press of the menu
// button (vr_input.cpp: it opens the menu, and closes it from any page). 0: the menu button only; 1: also both stick
// clicks together; 2: those, or Y (the off hand's upper button) held 0.8 s; 3: those, or B (the main hand's) held 0.8 s;
// 4: those, or Y pressed (Y then never reaches the game: no previous weapon, voice notes or hook reel on it).
QVR_CVAR(vr_menu_button, "1", CVAR_ARCHIVE)
// 1: the vendors' controller profiles (Pico, HTC Vive Cosmos and Focus 3, HP Reverb G2, Samsung Odyssey, Steam Frame) asked of the
// runtime when it offers their extensions, each with its menu button; 0: only the core profiles (Touch, Index, Vive
// wands, WMR, simple). Read when the VR session starts.
QVR_CVAR(vr_xr_vendor_profiles, "1", CVAR_ARCHIVE)
// Controller rotation offsets, the released values: tuned for OpenVR's raw controller pose, which
// the OpenXR backend reproduces from the grip pose (Touch, Quest and Index controllers), so that
// they and the weapon offsets line up as in the old engine.
QVR_CVAR(vr_gunangle, "70", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_gunmodelscale, "0.7", CVAR_ARCHIVE)
QVR_CVAR(vr_gunmodely, "1.3", CVAR_ARCHIVE)
QVR_CVAR(vr_crosshairy, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_world_scale, "1.2", CVAR_ARCHIVE)        // how big you are in the world (higher: the world looks smaller); 1.2 normal (vr_cfg_version 115 moves configs at 1.25)
QVR_CVAR(vr_floor_offset, "-22", CVAR_ARCHIVE)
QVR_CVAR(vr_snap_turn, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_enable_joystick_turn, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_turn_speed, "3.25", CVAR_ARCHIVE)
QVR_CVAR(vr_movement_mode, "1", CVAR_ARCHIVE)          // the stick moves you where: 1 the head looks; 0 the moving stick's hand points (hands::moveHand), 2 the left hand, 3 the right hand, 4 the torso faces (hands::State::bodyYaw) (Options' Move Towards)
QVR_CVAR(vr_hud_scale, "0.05", CVAR_ARCHIVE)
QVR_CVAR(vr_menu_scale, "0.25", CVAR_ARCHIVE)
QVR_CVAR(vr_melee_speed, "3.2", CVAR_ARCHIVE | QVR_RULE)          // m/s the striking hand must reach (relative to the head) to hit: a punch, a pommel strike; a weapon's swing 1.25x, a stab 0.75x; twice this is a strength-1 blow (QC vr_melee.qc)
QVR_CVAR(vr_melee_punch_mult, "1.25", CVAR_ARCHIVE | QVR_RULE)   // damage of every punch (a fist's base damage times this)
QVR_CVAR(vr_melee_slap, "1", CVAR_ARCHIVE | QVR_RULE)          // 1: an open hand swung across (not pushed out: that is a shove) slaps (QC vr_melee.qc VR_Melee_Slaps); 0: an open hand never strikes
QVR_CVAR(vr_melee_slap_mult, "0.5", CVAR_ARCHIVE | QVR_RULE)    // a slap's damage, times a punch's (no head pops, cut limbs, small gibs or blood)
// Swing sounds by speed (QC vr_melee.qc VR_Swish): a fist's, open hand's or melee weapon's whoosh for any motion that moves
// air, its volume by its speed as a share of the speed its blow would land at (the melee model's own, per hand and blow).
QVR_CVAR(vr_melee_swish, "1", CVAR_ARCHIVE | QVR_RULE)          // 1: swings short of a blow whoosh softly, fast blows louder than full; 0: only a blow whooshes, at full volume (as before)
QVR_CVAR(vr_melee_wrist_speed, "1.1", CVAR_ARCHIVE | QVR_RULE)   // m/s the hand itself (its wrist: the hand's turn taken out) must have moved on average over the last 0.12 s to hit (a punch twice this): a wiggle flicks the tip fast but barely moves the wrist (QC vr_melee.qc)
QVR_CVAR(vr_melee_pommel_wait, "0.05", CVAR_ARCHIVE | QVR_RULE)  // s a pommel's (a handle's end's, a gun butt's) touch waits for the blade or head to reach the same thing, so a cut from close by is a cut; only pommel strikes wait (QC vr_melee.qc)
// Melee phasing (Combat > Melee; vr_modelcollide.cpp; archive/ROUND21.md, "Melee phasing"): while a hand swings fast its fist and
// what it holds pass through the monsters' drawn models instead of being drawn stopped at their surface (Hands Stop at
// Models, vr_model_collide); the walls and the things lying about still stop them. Drawn only, as that stop is: the blow
// is the tracked hand's either way (QC vr_melee.qc), so the weapon is drawn where the blow is tested.
QVR_CVAR(vr_melee_phase_speed, "4", CVAR_ARCHIVE | QVR_RULE) // m/s the hand (its grip, relative to the play space) goes at from which it passes through (the author's 4; 2.25: the least speed of any blow, a stab's: 0.75 x vr_melee_speed 3)
QVR_CVAR(vr_melee_phase_time, "0.2", CVAR_ARCHIVE | QVR_RULE)  // s it still passes through after it slowed below that (the follow-through); then it is eased back out of the model over about 0.2 s, not snapped
// The empty hand's blow line (QC vr_melee.qc VR_Melee_Line, a fist's; archive/ROUND22.md "The fist's blow line"): its two ends in
// the hand's frame (units along its forward, right, up from the tracked hand), what strikes between them (the layout's
// fist and knuckles); the near end behind it a quarter of the line back. Gloved, bare and ghost hands alike. Edited in VR
// by Weapon Offsets > Edit Blade Shape with the hand empty; vr_blade_dump fist prints them. The defaults are the author's
// (his config of 2026-10-24, config 198; Misc/quakevr/blade_defaults.py); the code's before: the hand to 4 units ahead
// of it, width 1.
QVR_CVAR(vr_melee_fist_from_x, "-0.34", CVAR_ARCHIVE)  // the line's first end (the fist): forward
QVR_CVAR(vr_melee_fist_from_y, "0.5039", CVAR_ARCHIVE) // right (the off hand's mirrored: vr_melee_fist_mirror)
QVR_CVAR(vr_melee_fist_from_z, "-1.0026", CVAR_ARCHIVE) // up
QVR_CVAR(vr_melee_fist_to_x, "-0.4123", CVAR_ARCHIVE)  // the line's other end (the knuckles): forward
QVR_CVAR(vr_melee_fist_to_y, "0.7656", CVAR_ARCHIVE)   // right (mirrored for the off hand)
QVR_CVAR(vr_melee_fist_to_z, "-4.2209", CVAR_ARCHIVE)  // up
QVR_CVAR(vr_melee_fist_width, "0.291", CVAR_ARCHIVE)   // times the swept points' radius (QC VR_MELEE_RADIUS x vr_melee_range_multiplier)
QVR_CVAR(vr_melee_fist_mirror, "1", CVAR_ARCHIVE) // 1: the off hand's line is the main hand's mirrored (its right offsets negated); 0: as they are
QVR_CVAR(vr_melee_sweep_test, "0", CVAR_NONE) // Debug > Tests: the QC's swept-blade test (vr_melee.qc VR_Melee_SweepTest): scripted sweeps past a target dummy ("meleesweep:" lines, PASS or FAIL); 2 the main hand's blade dumped, 3 its edited shape, 4 the empty hand's fist line (vr_melee_fist_*: "fistline:"), 6 one swing, many hits (the sword_multi scene: "meleemulti:"), 7 every bladed weapon's drawn Blade Start the one start ("bladeone:")
QVR_CVAR(vr_melee_wall_hold, "0.2", CVAR_ARCHIVE | QVR_RULE)  // s a weapon (a fist holding a prop) that went into a wall or the floor hard enough may land its blow there while it stays at it: the hand held off the wall slows, so a blow judged a frame or two after it met the wall (at the speed it came in at) still counts (QC vr_melee.qc VR_Melee_WallHeld); 0: only in the frame it crosses the surface, and never steeply down onto the floor (as before round 22)
// Strikes let past the level (archive/ROUND22.md, "Swords past the floor"): a hand swinging at least vr_melee_world_pass_speed,
// the far part of what it holds near a monster, a corpse or a ragdoll (within vr_melee_world_pass_reach), has that part
// let into the walls and the floor: only the share vr_melee_world_pass_length of it (from the hand) is held out of them,
// so a blade chopping at a body lying on the floor reaches it instead of being pushed back up; for vr_melee_world_pass_time
// after it slowed, then eased back out. Without such a target nearby the weapon meets the level as before (a wall blow).
QVR_CVAR(vr_melee_world_pass_length, "0.35", CVAR_ARCHIVE | QVR_RULE) // the share of the weapon's length (from the hand) still held out of the level during such a strike (0: only the hand; 1: all of it, as without)
QVR_CVAR(vr_melee_world_pass_speed, "2.5", CVAR_ARCHIVE | QVR_RULE) // m/s the hand (its grip) swings at from which (a blow's least speed is about 2.25)
QVR_CVAR(vr_melee_world_pass_time, "0.25", CVAR_ARCHIVE | QVR_RULE) // s it stays let in after the hand slowed (the cut's follow-through), then eased back out over 0.15 s
QVR_CVAR(vr_melee_world_pass_reach, "12", CVAR_ARCHIVE | QVR_RULE) // units: how near the weapon's far part (as it is and a frame ahead) the body must be
// One swing, many things (archive/ROUND22.md, "One swing hits everything its edge passes through"; QC VR_Melee_Multi): a swing of
// a weapon (not a bare fist) strikes each thing its striking part passes through once, each its own blow, and the wall
// or the floor once as well, in any order: a blow on the floor no longer spends the swing for a body beyond it.
QVR_CVAR(vr_melee_multi_max, "4", CVAR_ARCHIVE | QVR_RULE)      // things (not the world) one swing strikes at most (1..6)
QVR_CVAR(vr_melee_phase_hold, "1", CVAR_ARCHIVE | QVR_RULE)     // 1: also a gun and a prop held in one hand (swung as clubs); 0: only fists and the melee weapons (the axe, Mjolnir, the swords, the crowbar, the chainsaw)
QVR_CVAR(vr_melee_butt_run, "0.45", CVAR_ARCHIVE | QVR_RULE)   // m a gun's grip must have come towards a butt strike within 0.3 s (a gun wiggled spins in place, its butt fast: 0.34 at most; the author's butt strikes 0.54-0.73; 0.2: as every blow)
QVR_CVAR(vr_gunyaw, "0", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_gun_z_offset, "-1", CVAR_ARCHIVE)
QVR_CVAR(vr_sbar_mode, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_hud_mode, "1", CVAR_ARCHIVE)              // 0 the status bar on a hand (vr_sbar_mode), 1 the wrist gadget
QVR_CVAR(vr_death_view, "2", CVAR_ARCHIVE | QVR_PREF)           // dying (not gibbed), your body a ragdoll (vr_deathview.cpp, QC vr_deathdoll.qc): 0 off (as before: no body), 1 third person (the view stays where your eyes were, the body there to look at), 2 immersive (the view in the body's head)
QVR_CVAR(vr_death_view_vomit, "0", CVAR_ARCHIVE)     // Vomit Mode (the author's note vrfiringrange_2026-10-23_01-18-00, a player's request): dead, the view is the ragdoll's head itself, its place and its exact turn (pitch, yaw and roll), no smoothing, your own head's turns ignored; over vr_death_view 1 or 2 (0: no body) and every Immersive setting (still out to Third Person's place for a menu)
QVR_CVAR(vr_death_view_turn, "0", CVAR_ARCHIVE)     // immersive death view: the view turns with the body's head (its yaw only, smoothed; never pitch or roll); 0 only its place follows
QVR_CVAR(vr_dead_hide_gear, "1", CVAR_ARCHIVE)        // dead: the holstered guns, the ammo pouch, the grenade pouch and the wrist gadget hidden (the flashlight always is), the HUD the status bar on a hand (as vr_hud_mode 0), till you respawn or load a save (body::gearHiddenForDeath)
QVR_CVAR(vr_gadget_arm, "0", CVAR_ARCHIVE | QVR_OWN)            // the wrist gadget's arm: 0 the left, 1 the right (hands::gadgetHand)
QVR_CVAR(vr_gadget_scale, "1.3", CVAR_ARCHIVE)          // its size
QVR_CVAR(vr_gadget_x, "-2.5", CVAR_ARCHIVE)              // cm it moves along the forearm (towards the fingers on the left arm),
QVR_CVAR(vr_gadget_y, "-5", CVAR_ARCHIVE)              // across it (the screen's up),
QVR_CVAR(vr_gadget_z, "-1.25", CVAR_ARCHIVE)              // and out of it
QVR_CVAR(vr_gadget_pitch, "45", CVAR_ARCHIVE)          // degrees it turns about the screen's right,
QVR_CVAR(vr_gadget_yaw, "0", CVAR_ARCHIVE)            // its up,
QVR_CVAR(vr_gadget_roll, "0", CVAR_ARCHIVE)           // and out of the screen (180: the text runs the other way)
QVR_CVAR(vr_gadget_tint_hue, "0", CVAR_ARCHIVE)      // the casing's tint: hue (degrees),
QVR_CVAR(vr_gadget_tint, "0", CVAR_ARCHIVE)           // and strength (0: its own olive drab)
QVR_CVAR(vr_gadget_screen_hue, "-1", CVAR_ARCHIVE | QVR_OWN)    // the screen's colour (and the ammo screens', the wrist log's): hue (degrees; 128 green, 40 amber, 200 blue; -1 vr_player_hue),
QVR_CVAR(vr_gadget_screen_brightness, "1.25", CVAR_ARCHIVE) // its text and lines' brightness,
QVR_CVAR(vr_gadget_screen_background, "1.5", CVAR_ARCHIVE) // and its background's
QVR_CVAR(vr_gadget_screen_text_white, "0.85", CVAR_ARCHIVE) // how white the screen's text and numbers are (0: the screen's colour, as its lines; 1 white); warnings red either way
QVR_CVAR(vr_gadget_test_state, "0", CVAR_NONE)        // the screen shows made-up readings, for tests (Debug > Tests): 1 low (health, ammo, stamina), 2 exhausted with a counter's window open, 3 hanging, 4 maps being relit, 5 every key, powerup and sigil, 6 Arcane Dimensions' row (its artifacts, a timer, custom keys, debuffs)
QVR_CVAR(vr_gadget_show_level, "1", CVAR_ARCHIVE)     // the level's name, kills and secrets on the screen
QVR_CVAR(vr_gadget_stamina, "1", CVAR_ARCHIVE)        // the screen's top row shows stamina (with parry, shove or strike stamina on: vr_parry_stamina, vr_shove_stamina, vr_strike_stamina) and flashes COUNTER while a counter's window is open (vr_meleehud.cpp)
QVR_CVAR(vr_gadget_light, "0.5", CVAR_ARCHIVE)          // the screen casts a light in its colour the way it faces: strength (0 off)
// Gear lights (vr_gearlights.cpp; archive/ROUND21.md, "The gadget's side button: gear lights"): the inner button on the wrist
// gadget's lower edge, pressed by the other hand's fingertip (or vr_gear_lights_toggle), clicks and turns the light of
// the player's own gear down, for stealth: the gadget's and the guns' screens' lights (which the stealth AI's light on
// the player counts) and glows, and their faces dimmer. The flashlight keeps its own switch.
QVR_CVAR(vr_gear_lights, "1", CVAR_ARCHIVE)           // 1: the gear's lights on; 0: dimmed (the side button toggles it; kept)
QVR_CVAR(vr_gear_lights_dim, "0.05", CVAR_ARCHIVE)    // dimmed: the screens' cast lights and glows at this share (0: none)
QVR_CVAR(vr_gear_lights_screen_dim, "0.35", CVAR_ARCHIVE) // dimmed: the screens' faces (text, hologram) at this share of their brightness, readable up close
QVR_CVAR(vr_gadget_button, "1", CVAR_ARCHIVE)         // 1: the gadget's side button toggles the gear lights (vr_gear_lights); 0: not
QVR_CVAR(vr_gadget_button_size, "1.25", CVAR_ARCHIVE)    // cm: the button's hit volume's radius (round its middle; only from its side of the screen's edge)
QVR_CVAR(vr_gadget_button_x, "0", CVAR_ARCHIVE)       // cm: the hit volume moved along the screen's right ...
QVR_CVAR(vr_gadget_button_y, "0.5", CVAR_ARCHIVE)       // ... its up (negative: further out past its lower edge) ...
QVR_CVAR(vr_gadget_button_z, "0", CVAR_ARCHIVE)       // ... and out of it
QVR_CVAR(vr_gadget_button_pitch, "0", CVAR_ARCHIVE)   // degrees: the button's face (the side it is pressed from) tilted out of the screen (negative: towards your arm) ...
QVR_CVAR(vr_gadget_button_yaw, "0", CVAR_ARCHIVE)     // ... and along the screen's width (positive: to its right)
QVR_CVAR(vr_gadget_button_reach, "4", CVAR_ARCHIVE)   // cm: the fingertip, ahead of the hand's place (without the drawn fingertip: vr_gadget_fingertip_drawn 0, or no jointed hand drawn)
QVR_CVAR(vr_gadget_fingertip_drawn, "1", CVAR_ARCHIVE) // 1: the fingertip that presses the button is the drawn hand's index fingertip (as it is posed); 0: vr_gadget_button_reach ahead of the hand's place
QVR_CVAR(vr_gadget_fingertip_x, "0", CVAR_ARCHIVE)    // cm: that fingertip moved along the hand's forward ...
QVR_CVAR(vr_gadget_fingertip_y, "0", CVAR_ARCHIVE)    // ... outward (away from the other hand: the right hand's right, the left hand's left) ...
QVR_CVAR(vr_gadget_fingertip_z, "0", CVAR_ARCHIVE)    // ... and up
QVR_CVAR(vr_gadget_fingertip_pitch, "0", CVAR_ARCHIVE) // degrees: the fingertip turned round the hand's place (before the move above): down (negative: up) ...
QVR_CVAR(vr_gadget_fingertip_yaw, "0", CVAR_ARCHIVE)  // ... inward (towards the other hand; negative: outward) ...
QVR_CVAR(vr_gadget_fingertip_roll, "0", CVAR_ARCHIVE) // ... and rolled about the hand's forward (positive: its top outward)
QVR_CVAR(vr_gadget_button_cooldown, "0.2", CVAR_ARCHIVE) // real seconds after a press before the next counts (no double toggles)
// QVR round 24 (vr_gadgetlock.cpp; his note 2026-11-06): the gadget locked while both hands hold one thing.
QVR_CVAR(vr_gadget_lock_grace, "0.2", CVAR_ARCHIVE)   // real seconds the lock stays on after the second hand lets go (letting go never taps)
QVR_CVAR(vr_debug_gadget_button, "0", CVAR_NONE)      // 1 its hit volume drawn (green ready, yellow pressed, red cooling down), the fingertip (the drawn index fingertip white, joined to the tuned one) and its presses printed; 2 also the screen tap's zone and the tapping hand's striking volume (the drawn hand's surface, the gun's butt; white: on the zone); 3 also prints each frame how far the zone is from the drawn gadget (and how far off the old frame-start test was)
// The touchscreen (vr_touch.cpp): the other hand's index fingertip on the gadget's screen (or a floating panel) while an
// app takes it (Doom); distances in cm from the screen's face (docs/vr-port/DOOM.md, "The touchscreen").
QVR_CVAR(vr_touch_press, "0.5", CVAR_ARCHIVE)          // a touch begins with the fingertip this near the face (or through it), having come from in front
QVR_CVAR(vr_touch_release, "1.2", CVAR_ARCHIVE)        // ... and ends this far off it (above vr_touch_press: no flicker)
QVR_CVAR(vr_touch_hard, "1.5", CVAR_ARCHIVE)           // pressed this far through the face: a hard press (Doom: fire while steering)
QVR_CVAR(vr_touch_haptic, "0.3", CVAR_ARCHIVE)         // the touching hand's buzz as a touch begins (0 none, 1 strong)
QVR_CVAR(vr_debug_touch, "0", CVAR_NONE)               // Debug: 1 touches' starts and ends printed, 2 every frame's fingertip against the screen
// Doom on the wrist gadget (vr_doom.cpp, docs/vr-port/DOOM.md): qvr_doom.dll, loaded when first opened (vr_doom).
QVR_CVAR(vr_doom_wad, "", CVAR_ARCHIVE)                // the IWAD (a path, or a file name vr_doom_wads lists); empty: your own DOOM/DOOM II when found (Steam, GOG, quakevr/doom/wads), else Freedoom
QVR_CVAR(vr_doom_wad_dir, "", CVAR_ARCHIVE)            // another folder searched for IWADs (besides quakevr/doom/wads and the stores)
QVR_CVAR(vr_doom_controls, "1", CVAR_ARCHIVE)          // 0 touch only (the sticks and buttons stay Quake's); 1 the touchscreen and, while Doom has the focus, the gadget hand's stick and buttons; 2 those only (no touch controls)
QVR_CVAR(vr_doom_overlay, "0", CVAR_ARCHIVE)           // the touch controls drawn: 0 while the fingertip is near (always with touch only), 1 always, 2 never
QVR_CVAR(vr_doom_hard_fire, "1", CVAR_ARCHIVE)         // a hard press (vr_touch_hard) on the move stick or the picture fires
QVR_CVAR(vr_doom_always_run, "1", CVAR_ARCHIVE)        // Doom's always run (the touch bar's RUN)
QVR_CVAR(vr_doom_volume, "0.5", CVAR_ARCHIVE)          // Doom's sounds (from the gadget) against the game's
QVR_CVAR(vr_doom_focus_look, "0.5", CVAR_ARCHIVE)      // s the screen must be looked at (raised, facing you, within vr_doom_focus_angle) for Doom to take the controls (0: only a touch gives it)
QVR_CVAR(vr_doom_light_presses, "6", CVAR_ARCHIVE)   // presses of the gadget's side button (the gear lights) that open Doom on the gadget, each within vr_doom_light_gap of the last (0: off); one press then closes it
QVR_CVAR(vr_doom_light_gap, "0.4", CVAR_ARCHIVE)      // s the longest gap between those presses
QVR_CVAR(vr_doom_focus_grace, "0.5", CVAR_ARCHIVE)     // s out of view before the controls go back to Quake
QVR_CVAR(vr_doom_pause_unfocused, "0", CVAR_ARCHIVE)   // 1: Doom pauses whenever it hasn't the focus; 0: it keeps running (Quake's pause pauses it always)
QVR_CVAR(vr_doom_aspect, "1", CVAR_ARCHIVE)            // 1: the picture 4:3, as Doom was shown (bars at the sides); 0: stretched over the screen
QVR_CVAR(vr_doom_crt, "2", CVAR_ARCHIVE)               // the CRT look on Doom's picture, times vr_gadget_crt's (0: a clean picture)
QVR_CVAR(vr_doom_panel, "0", CVAR_ARCHIVE)             // 1: Doom on a big floating panel in front of you (placed when turned on, moving with you; touch it too) instead of the gadget
QVR_CVAR(vr_doom_panel_size, "0.5", CVAR_ARCHIVE)      // m: the panel's width
QVR_CVAR(vr_debug_doom, "0", CVAR_NONE)                // Debug: 1 Doom's text, focus changes and menu taps printed, 2 every key sent
QVR_CVAR(vr_gadget_crt, "1.5", CVAR_ARCHIVE)            // the screen looks like a small CRT (scanlines, a flicker, faint static, now and then a glitch): strength (0 off, up to 2)
QVR_CVAR(vr_player_hue, "100", CVAR_ARCHIVE | QVR_OWN)          // the player's colour (vr_hue.hpp): the hue (degrees; 128 green, 40 amber, 200 blue) of the gadget's and weapons' screens, the sights, the force grab, the teleport arc, the crosshair, the menu laser (each: -1 follows it),
QVR_CVAR(vr_player_saturation, "1", CVAR_ARCHIVE | QVR_OWN)     // and how saturated they are (1 as made, 0 white, up to 2)
QVR_CVAR(vr_player_lightness, "0.5", CVAR_ARCHIVE | QVR_OWN)    // and how light (0.5 as made, 0 black, 1 white; fxhsl: hue::shade); all three sent to the other players (vr_playercolour.hpp)
QVR_CVAR(vr_player_clothes_colour, "1", CVAR_ARCHIVE | QVR_OWN) // clothhue: 1 his body's clothes (shirt and trousers) dyed his colour, as every player sees him (sent with it); 0 the colour map's row as before
QVR_CVAR(vr_sight_hue, "-1", CVAR_ARCHIVE | QVR_OWN)            // the glowing iron sights of the shotgun and double shotgun (vr_sights.cpp): hue (degrees; 30 their own orange, 0 red, 120 green, 240 blue; -1 vr_player_hue),
QVR_CVAR(vr_sight_saturation, "0.65", CVAR_ARCHIVE | QVR_OWN)      // and saturation (1 their own, 0 white, up to 2)
QVR_CVAR(vr_sight_front_hue_shift, "90", CVAR_ARCHIVE | QVR_OWN) // the front post's hue turned this far (degrees) from the rear notches' (shotgun, double shotgun, lightning gun, nail pistol), to tell them apart; 0 the same colour
QVR_CVAR(vr_notify_wrist, "1", CVAR_ARCHIVE)          // the console's messages (notify lines) with the gadget: 0 in front of the head, 1 in a log floating over the gadget, 2 both
QVR_CVAR(vr_notify_wrist_time, "8", CVAR_ARCHIVE)     // seconds a message stays in that log (0: con_notifytime's)
QVR_CVAR(vr_notify_wrist_height, "5", CVAR_ARCHIVE)   // cm the log's bottom floats over the gadget as seen (and always over the hologram)
QVR_CVAR(vr_notify_wrist_alpha, "0.7", CVAR_ARCHIVE)  // how bright the log is (its lines are the engine's: dimmer than the game's messages)
QVR_CVAR(vr_hud_console_log, "0", CVAR_ARCHIVE)       // QVR round 21: the notify lines (the gadget's log, in view, the flat screen's top) also show the console's log (the engine's own lines: warnings, settings changed, command output): 0 only the game's messages (the server's prints: pickups, deaths, chat; the console itself keeps everything), 1 both
QVR_CVAR(vr_messages_hologram, "1", CVAR_ARCHIVE)     // the game's messages (centre prints: a key needed, a secret found, the map's text; the server's prints: pickups, deaths, chat) as a hologram the wrist gadget projects over its screen while it faces you (else the centre prints show in view as before); the engine's lines stay in the log
QVR_CVAR(vr_messages_hologram_time, "5", CVAR_ARCHIVE) // seconds a message stays in it
QVR_CVAR(vr_messages_hologram_size, "1", CVAR_ARCHIVE) // its text's size (1: about 8 mm characters)
QVR_CVAR(vr_messages_hologram_height, "10", CVAR_ARCHIVE) // cm its bottom floats over the gadget as seen
QVR_CVAR(vr_messages_hologram_effect, "1", CVAR_ARCHIVE) // the hologram look: the beam from the screen, scanlines, flicker, glitches, the projection as it appears (0 plain glowing text, up to 2)
QVR_CVAR(vr_center_panel_scale, "1.12", CVAR_ARCHIVE)  // (2 before his note vrtutorial_2026-11-22_15-30-43: "25 to 35% smaller"; 1.4 before e1m1_2026-11-23_23-15-34: "another 20% smaller"; the HUD's Screens page, Messages: Centre Message Size) the centre panel's size (vr_center_panel) as a multiple of the HUD's own text size (1: the flat screen's 8 pixel characters at the menu's scale: small at the menu's distance; 0.25 .. 8)
QVR_CVAR(vr_center_panel, "1", CVAR_ARCHIVE)         // 1: the game's centre prints in front of the head (not on the wrist's hologram) and the maps' view messages as the flat screen's: the flat visor's own centre popup (its glass face, cut corners, glowing bevelled frame, font, wrapping, scanlines, pop in and fade: visor::renderHeadsetCenter); 0: as before (Quake's own centre print on the 2D canvas, the view messages as 3D text)
QVR_CVAR(vr_view_text_smooth,"0.12", CVAR_ARCHIVE)     // the messages in front of you (the maps' view messages: VR Calibration's boards' texts, its steps, Body Calibration's poses; and the centre prints on the head's panel) follow your head's turn smoothed: seconds to catch up most of the way (0 at once; the author's note vrstart_2026-10-23_01-23-46)
QVR_CVAR(vr_messages_hologram_only, "1", CVAR_ARCHIVE) // QVR round 21: 1: the game's messages never show in front of you; they wait in the hologram until you look at the gadget, and a new one (not a pickup) chimes from the gadget and buzzes its hand while it is out of view
QVR_CVAR(vr_loading_notice, "1", CVAR_ARCHIVE)        // (off in 1.0.0, config 122: its campaign-switch crash, fixed in 1.0.1: archive/ROUND22.md, "The Loading... crash, root cause") "Loading..." in front of you before a level change (changelevel, a map transition, map, load, restart: vr_loading.cpp): the load waits until two headset frames showed it, as the runtime keeps showing the last frame while the game loads; 0 off, 1 in the headset, 2 the mock headset too (tests)
QVR_CVAR(vr_loading_hold, "0", CVAR_NONE)            // seconds the notice stays before the load starts (0: two frames), to look at it
QVR_CVAR(vr_tips, "1", CVAR_ARCHIVE)                  // tips for new players (vr_tips.cpp), each shown once, the first time you come near what it is about and can see it: 0 off, 1 a CRT screen floating by it (as the maps' text boards) with a cable to it, 2 in the wrist gadget's hologram (it waits to be seen, chiming from the gadget; the panel when there is no hologram)
QVR_CVAR(vr_tips_distance, "175", CVAR_ARCHIVE)       // (150 before vr_cfg_version 120) how near (units, 32 a metre or so) you must come to what a tip is about
QVR_CVAR(vr_tips_line_of_sight, "1", CVAR_ARCHIVE)    // 1: only when nothing hides it from your eyes (the world's walls)
QVR_CVAR(vr_tips_view_angle, "35", CVAR_ARCHIVE)      // degrees from where you look it must be within (0: anywhere)
QVR_CVAR(vr_tips_delay, "0.35", CVAR_ARCHIVE)         // (0.5 before vr_cfg_version 120) seconds it must stay near and seen before the tip shows
QVR_CVAR(vr_tips_time, "6", CVAR_ARCHIVE)             // (10 before 2026-12-22) seconds a tip shows (the hologram's: once seen)
QVR_CVAR(vr_tips_facing, "0", CVAR_ARCHIVE)           // the floating screen: 0 turned towards your eyes and level, 1 square to your view (flat in front of you, tilting with your head)
QVR_CVAR(vr_tips_size, "1", CVAR_ARCHIVE)             // the floating panel's text size (1: about 1.5 degrees a character)
QVR_CVAR(vr_sbar_offset_x, "-12", CVAR_ARCHIVE)
QVR_CVAR(vr_sbar_offset_y, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_sbar_offset_z, "-3", CVAR_ARCHIVE)
QVR_CVAR(vr_sbar_offset_pitch, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_sbar_offset_yaw, "1.6", CVAR_ARCHIVE)
QVR_CVAR(vr_sbar_offset_roll, "-0.3", CVAR_ARCHIVE)
QVR_CVAR(vr_height_calibration, "1.646099", CVAR_ARCHIVE)
QVR_CVAR(vr_menu_distance, "150", CVAR_ARCHIVE)
QVR_CVAR(vr_intermission_panel_scale, "2", CVAR_ARCHIVE) // vrmenu3: the end of a level's stats and an episode's end text in the headset, this many times the HUD panel's size (his note e1m2_2026-12-02_17-21-55: "twice as big in VR")
QVR_CVAR(vr_menu_bindpanel_headset, "1", CVAR_ARCHIVE) // vrmenu3: the headset's menus' bindings reminder (the VR controllers' bound buttons) with Setup Bindings, bottom left (vr_menuui.cpp drawBindPanel)
// The floating keyboard (vr_vkeyboard.cpp): shown with the menus (0 never); on a flat screen 0 never, 1 with a gamepad as the
// last input, 2 always (Search, Console, Map Library); its place from the menu panel's bottom middle (cm right, up,
// towards you: its top edge), its width (a share of the panel's), its tilt back (degrees). Dragged and resized with the laser.
QVR_CVAR(vr_keyboard, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_keyboard_flat, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_keyboard_flat_size, "0.6", CVAR_ARCHIVE) // its width on a flat screen, a share of the window's
QVR_CVAR(vr_keyboard_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_keyboard_y, "-4", CVAR_ARCHIVE)
QVR_CVAR(vr_keyboard_z, "18", CVAR_ARCHIVE)
QVR_CVAR(vr_keyboard_size, "0.4", CVAR_ARCHIVE)
QVR_CVAR(vr_keyboard_tilt, "35", CVAR_ARCHIVE)
QVR_CVAR(vr_keyboard_min, "0", CVAR_ARCHIVE)    // minimized: only its title bar shows (the toggle at the bar's right end; kbmin)
QVR_CVAR(vr_keyboard_flat_x, "0", CVAR_ARCHIVE) // flat: dragged from its place at the window's foot (shares of the width,
QVR_CVAR(vr_keyboard_flat_y, "0", CVAR_ARCHIVE) // the height; its bar dragged with the mouse or the pad's cursor)
QVR_CVAR(vr_menu_status, "1", CVAR_ARCHIVE)            // a status box in the menus' top right corner (vr_menuui.cpp): VR / mock / flat, the runtime, the resolution rendered, the target rate, fps, CPU/GPU ms, RAM/VRAM
QVR_CVAR(vr_menu_version, "1", CVAR_ARCHIVE)           // the version box (with the Support on Ko-fi link) in the menus' bottom right corner (vr_menubrand.cpp): "Quake VR: UNLEASHED - v0.9", "by Vittorio Romeo"
QVR_CVAR(vr_menu_link_dryrun, "0", CVAR_NONE)       // the menus' links (the version box's "Support on Ko-fi", the update notice, the highlights panel's FULL PATCH NOTES: menuui::openLink) print the address instead of opening the browser (tests; the kit's hidden runs, QVR_TEST_HIDDEN, never open it either); 2: and fail, as with no browser
// The update notice (vr_update.cpp): the release feed's latest.json read at start-up (at most once an hour: a cached
// answer in <base>/cache/update_check.txt otherwise), and "Update available: Quake VR: UNLEASHED X.Y.Z" over the
// version box when it names a newer version than the game's. vr_update_status says what it found.
QVR_CVAR(vr_update_check, "1", CVAR_ARCHIVE)           // the start-up check for a newer release (0: never asked for, and no notice). Never in the kit's test runs (QVR_TEST_BACKGROUND): vr_update_check_now asks
QVR_CVAR(vr_update_url, "", CVAR_NONE)                 // test aid: the feed(s) read instead of GitHub's latest release's latest.json (one URL, or several separated by ';' or spaces, in order: qvr-setup serve's http://127.0.0.1:<port>/latest.json)
QVR_CVAR(vr_update_test_version, "", CVAR_NONE)        // test aid: this version stands in for the feed's ("9.9.9": the notice shows; "0.0.1": it does not), checked or not
// Discord Rich Presence (vr_discord.cpp; docs/vr-port/DISCORD.md): the campaign, map, mode, VR or flat screen and the
// time on the map on the player's Discord profile, through the Discord client's local IPC pipe. vr_discord_status.
QVR_CVAR(vr_discord, "1", CVAR_ARCHIVE)                // 1 (the default: opt-out, his call 2026-11-20): show what you play on your Discord profile (only with the Discord app running on this PC; nothing tried on the Quest); 0: never (the activity cleared)
QVR_CVAR(vr_discord_appid, "1573451913868087457", CVAR_ARCHIVE)           // the Discord application's id (developer portal: the game's name Discord shows); empty: nothing sent
QVR_CVAR(vr_discord_image, "", CVAR_ARCHIVE)           // the application's Rich Presence art asset key shown as the large image (empty: none)
QVR_CVAR(vr_menu_fine_step, "0.1", CVAR_ARCHIVE)      // a slider's step while the fine-adjust modifier is held (a grip in the headset, Shift on a flat screen): this much of its own (0.01 to 1)
QVR_CVAR(vr_menu_grab, "2", CVAR_ARCHIVE)             // moving the menu panel with a grip (vr_menuui.cpp PanelGrab): 0 never; 1 with the laser on its frame (lit there); 2 also on its face once the hand moves vr_menu_grab_deadzone with the grip held (not after a stick push or with the trigger held: the fine modifier then)
QVR_CVAR(vr_menu_panel_remember, "1", CVAR_ARCHIVE)   // the menu panels after the first (New Panel; MULTI_MENU.md): 1 each opens again where it was last this session (its place from the first panel's); 0 always beside the first
QVR_CVAR(vr_menu_section_gap, "0.75", CVAR_ARCHIVE)   // the VR pages' space above each section's header (and under the page's title), in rows (0 to 2: 0 none)
// Menu Look (vr_menu_pages.inc pageMenuLook; archive/ROUND25.md, "Menu look"): the menus' visual hierarchy, each part tweakable.
QVR_CVAR(vr_menu_main_gap, "1.6", CVAR_ARCHIVE)        // the main menu's gap between its groups, over Quake's 10 pixels (0 to 3: 0 none; less where the canvas is short)
QVR_CVAR(vr_menu_main_collapsed, "0", CVAR_ARCHIVE)    // mainmenusect: the main menu's sections folded away, a bit each (1 Resume Playing, 2 First Steps, 4 Singleplayer, 8 Multiplayer, 16 Settings & Custom Content; 0: all open). Its headers' click or Enter set it
QVR_CVAR(vr_menu_header_scale, "1.25", CVAR_ARCHIVE)   // the VR pages' section headers' letters over a row's (1 to 2)
QVR_CVAR(vr_menu_minor_scale, "0.75", CVAR_ARCHIVE)    // the Advanced footer section's letters and rows over the others' (0.5 to 1: 1 as the rest)
QVR_CVAR(vr_menu_minor_alpha, "0.65", CVAR_ARCHIVE)    // and how opaque they are (0.2 to 1)
QVR_CVAR(vr_menu_fold_time, "0.15", CVAR_ARCHIVE)      // a fold's slide and fade, seconds (0 to 0.5: 0 at once)
QVR_CVAR(vr_menu_filter_panel, "1", CVAR_ARCHIVE)      // the settings pages' filter panel right of the scrollbar, where the canvas has room (vr_menu_filter.inc; 0: none)
QVR_CVAR(vr_menu_other_mode, "1", CVAR_ARCHIVE)        // the other mode's rows (VR only on a flat screen, flat only in the headset): 0 greyed out, 1 hidden (the filter panel's Grey/Hide; menuvis3, his item 3 2026-11-30: hidden by default)
QVR_CVAR(vr_menu_folded, "", CVAR_ARCHIVE)             // the folded sections, "page title|section header" separated by ';' (written as they fold; a row reached by path, search or menu_vr unfolds its section)
QVR_CVAR(vr_menu_wheel_scroll, "0.25", CVAR_ARCHIVE)  // the mouse wheel on a menu with a scroll bar: a notch scrolls this part of the rows shown (0 to 1; 0: it moves the selection a row, as before)
QVR_CVAR(vr_menu_smooth_scroll, "1", CVAR_ARCHIVE)    // menulayout4 (his item 12): the settings pages' rows slide quickly to where a scroll puts them (wheel, stick, keys, the bar dragged; vr_menu_smooth_scroll_speed); 0: at once, as before
QVR_CVAR(vr_menu_big_hl_alpha, "0.14", CVAR_ARCHIVE)  // that soft bar's opacity at its middle (0.02 to 0.5; 0.14 the small rows' bar's, about 0.31 before 2026-11-13)
QVR_CVAR(vr_menu_toolbar_groups, "6", CVAR_ARCHIVE)    // the corner's buttons in groups (game, saves, menus, settings, levels, tools, developer): this many pixels between groups (0 to 12: 0 evenly spaced)
// The breadcrumb trail's chips (menunav4, his item 8: "a bit chunkier in VR for easier pressing"): the room round a
// crumb's name, menu pixels (0 to 10): above and below it this much, at its ends one more (the chip and its hit area).
QVR_CVAR(vr_menu_crumb_pad, "3", CVAR_ARCHIVE)         // a flat screen's (3: as before)
QVR_CVAR(vr_menu_crumb_pad_vr, "6", CVAR_ARCHIVE)      // the headset's (6: twice the flat screen's, for the laser)
// Select Campaign's groups (Item::Lead, Sub, Note; archive/ROUND25.md, "campvis"): each campaign its title, its Continue under it.
QVR_CVAR(vr_menu_group_scale, "1.25", CVAR_ARCHIVE)    // a group's title row's letters over a row's (1 to 2: a campaign's title)
QVR_CVAR(vr_menu_group_gap, "6", CVAR_ARCHIVE)         // the space above each group, pixels (0 to 16)
QVR_CVAR(vr_menu_group_indent, "16", CVAR_ARCHIVE)     // a group's secondary rows (Continue) indented this far under its title, pixels (0 to 40)
QVR_CVAR(vr_menu_flash_time, "1.5", CVAR_ARCHIVE)      // a Search result's row flashes this long once its page opens on it, seconds (0 to 5: 0 never)
QVR_CVAR(vr_menu_flash_strength, "0.6", CVAR_ARCHIVE)  // and how strong the flash's glowing bar is (0.1 to 1)
QVR_CVAR(vr_runsetup_big, "1.5", CVAR_ARCHIVE)         // Run Setup's Difficulty row and Start button letters over a row's (1 to 2)
QVR_CVAR(vr_menu_icon_size, "24", CVAR_ARCHIVE)        // an icon picker's pictures, menu pixels across (16 to 48; Run Setup's Difficulty a quarter bigger)
QVR_CVAR(vr_menu_icon_dim, "0.55", CVAR_ARCHIVE)       // an icon picker's choices not picked: greyed and faded by this much (0 as the picked one .. 0.9)
QVR_CVAR(vr_menu_icon_gap, "16", CVAR_ARCHIVE)         // an icon picker's gap between its cards, menu pixels (0 to 24, at most 16 used: every picker's cards spaced alike, four across the row's 320; 16 puts them 80 apart, 4 the old 68)
QVR_CVAR(vr_menu_icon_name_pitch, "6", CVAR_ARCHIVE)   // an icon picker's two-line names: their lines' pitch, menu pixels (4 to 10; the old 7)
QVR_CVAR(vr_menu_flat_scale, "0.954", CVAR_ARCHIVE)      // that panel's size, a share of the window's (0.4 to 1): the zoom buttons (- and +) step it by 1.1
QVR_CVAR(vr_menu_flat_x, "0.5", CVAR_ARCHIVE)          // that panel's middle across the window (0 its left edge, 1 its right)
QVR_CVAR(vr_menu_flat_y, "0.499", CVAR_ARCHIVE)          // and down it (0 its top, 1 its bottom)
QVR_CVAR(vr_menu_laser_hue, "-1", CVAR_ARCHIVE | QVR_OWN)        // that laser's colour: hue (degrees; 35 amber; -1 vr_player_hue)
QVR_CVAR(vr_menu_recolor_strength, "1", CVAR_ARCHIVE)  // with it, how far towards the hue (0 to 1)
QVR_CVAR(vr_menu_recolor_hue, "0", CVAR_ARCHIVE | QVR_OWN)       // with it, the hue they turn to (degrees; 0 red, the banner's; 345 crimson, 20 red-orange; -1 vr_player_hue)
QVR_CVAR(vr_menu_recolor_saturation, "3", CVAR_ARCHIVE)    // with it, their colourfulness times this (as far as the hue's colours go; 0.5 to 3; their lightness always kept)
QVR_CVAR(vr_menu_bigfont, "1", CVAR_ARCHIVE)         // hidden (no menu row since 2026-11-11; console only): the main menu's rows as text in Quake's own lettering, the other menus' pictures of rows restyled (vr_bigfont.cpp; 0: Quake's pictures as they are, VR Calibration above the main menu's in the console's letters)
// The console font restyled (vr_fontstyle.cpp), one set for each kind of text; each change rebuilds that one at once.
// Classic, no outline, shadow opacity 0: Quake's own texture, as before. Shipped: the author's look (2026-11-02).
// The menus and the 2D canvas (Menu > Fonts):
QVR_CVAR(vr_font_upscale, "1", CVAR_ARCHIVE) // 0 Classic (nearest, as Quake); 1 nearest 4x sampled smooth (even strokes); 2 Scale4x (rounded diagonals, no new colours); 3 4xBR (smooth slopes, blended edges); 1-3 linear and mipmapped
QVR_CVAR(vr_font_outline, "1", CVAR_ARCHIVE) // the letters' outline: its thickness in font pixels (an 8 x 8 glyph's; 0 to 2; 0 off); never the box, slider or textured pieces
QVR_CVAR(vr_font_outline_r, "0", CVAR_ARCHIVE) // its colour: red, 0 to 1
QVR_CVAR(vr_font_outline_g, "0", CVAR_ARCHIVE) // green
QVR_CVAR(vr_font_outline_b, "0", CVAR_ARCHIVE) // blue
QVR_CVAR(vr_font_shadow_opacity, "0", CVAR_ARCHIVE) // the letters' drop shadow (cast by the letter and its outline): its opacity, 0 to 1 (0 off)
QVR_CVAR(vr_font_shadow_grow, "0", CVAR_ARCHIVE) // its size: the shape grown by this many font pixels (0 to 2; 0 the letter's own)
QVR_CVAR(vr_font_shadow_spread, "0", CVAR_ARCHIVE) // its softness: the blur's radius in font pixels (0 to 2; 0 a hard copy)
QVR_CVAR(vr_font_shadow_x, "-2", CVAR_ARCHIVE) // its offset right, in font pixels (-2 to 2)
QVR_CVAR(vr_font_shadow_y, "-2", CVAR_ARCHIVE) // its offset down, in font pixels (-2 to 2)
QVR_CVAR(vr_font_shadow_r, "0", CVAR_ARCHIVE) // its colour: red, 0 to 1
QVR_CVAR(vr_font_shadow_g, "0", CVAR_ARCHIVE) // green
QVR_CVAR(vr_font_shadow_b, "0", CVAR_ARCHIVE) // blue
// The wrist gadget's screen, hologram and log:
QVR_CVAR(vr_font_gadget_upscale, "1", CVAR_ARCHIVE) // 0 Classic (nearest, as Quake); 1 nearest 4x sampled smooth (even strokes); 2 Scale4x (rounded diagonals, no new colours); 3 4xBR (smooth slopes, blended edges); 1-3 linear and mipmapped
QVR_CVAR(vr_font_gadget_outline, "0.75", CVAR_ARCHIVE) // the letters' outline: its thickness in font pixels (an 8 x 8 glyph's; 0 to 2; 0 off); never the box, slider or textured pieces
QVR_CVAR(vr_font_gadget_outline_r, "0", CVAR_ARCHIVE) // its colour: red, 0 to 1
QVR_CVAR(vr_font_gadget_outline_g, "0", CVAR_ARCHIVE) // green
QVR_CVAR(vr_font_gadget_outline_b, "0", CVAR_ARCHIVE) // blue
QVR_CVAR(vr_font_gadget_shadow_opacity, "0", CVAR_ARCHIVE) // the letters' drop shadow (cast by the letter and its outline): its opacity, 0 to 1 (0 off)
QVR_CVAR(vr_font_gadget_shadow_grow, "0", CVAR_ARCHIVE) // its size: the shape grown by this many font pixels (0 to 2; 0 the letter's own)
QVR_CVAR(vr_font_gadget_shadow_spread, "0", CVAR_ARCHIVE) // its softness: the blur's radius in font pixels (0 to 2; 0 a hard copy)
QVR_CVAR(vr_font_gadget_shadow_x, "-2", CVAR_ARCHIVE) // its offset right, in font pixels (-2 to 2)
QVR_CVAR(vr_font_gadget_shadow_y, "-2", CVAR_ARCHIVE) // its offset down, in font pixels (-2 to 2)
QVR_CVAR(vr_font_gadget_shadow_r, "0", CVAR_ARCHIVE) // its colour: red, 0 to 1
QVR_CVAR(vr_font_gadget_shadow_g, "0", CVAR_ARCHIVE) // green
QVR_CVAR(vr_font_gadget_shadow_b, "0", CVAR_ARCHIVE) // blue
// The weapons' ammo screens:
QVR_CVAR(vr_font_ammo_upscale, "0", CVAR_ARCHIVE) // 0 Classic (nearest, as Quake); 1 nearest 4x sampled smooth (even strokes); 2 Scale4x (rounded diagonals, no new colours); 3 4xBR (smooth slopes, blended edges); 1-3 linear and mipmapped
QVR_CVAR(vr_font_ammo_outline, "0.5", CVAR_ARCHIVE) // the letters' outline: its thickness in font pixels (an 8 x 8 glyph's; 0 to 2; 0 off); never the box, slider or textured pieces
QVR_CVAR(vr_font_ammo_outline_r, "0", CVAR_ARCHIVE) // its colour: red, 0 to 1
QVR_CVAR(vr_font_ammo_outline_g, "0", CVAR_ARCHIVE) // green
QVR_CVAR(vr_font_ammo_outline_b, "0", CVAR_ARCHIVE) // blue
QVR_CVAR(vr_font_ammo_shadow_opacity, "0", CVAR_ARCHIVE) // the letters' drop shadow (cast by the letter and its outline): its opacity, 0 to 1 (0 off)
QVR_CVAR(vr_font_ammo_shadow_grow, "0", CVAR_ARCHIVE) // its size: the shape grown by this many font pixels (0 to 2; 0 the letter's own)
QVR_CVAR(vr_font_ammo_shadow_spread, "0", CVAR_ARCHIVE) // its softness: the blur's radius in font pixels (0 to 2; 0 a hard copy)
QVR_CVAR(vr_font_ammo_shadow_x, "-2", CVAR_ARCHIVE) // its offset right, in font pixels (-2 to 2)
QVR_CVAR(vr_font_ammo_shadow_y, "-2", CVAR_ARCHIVE) // its offset down, in font pixels (-2 to 2)
QVR_CVAR(vr_font_ammo_shadow_r, "0", CVAR_ARCHIVE) // its colour: red, 0 to 1
QVR_CVAR(vr_font_ammo_shadow_g, "0", CVAR_ARCHIVE) // green
QVR_CVAR(vr_font_ammo_shadow_b, "0", CVAR_ARCHIVE) // blue
// The world's texts: map boards, floating texts, tips, tools' hints:
QVR_CVAR(vr_font_world_upscale, "0", CVAR_ARCHIVE) // 0 Classic (nearest, as Quake); 1 nearest 4x sampled smooth (even strokes); 2 Scale4x (rounded diagonals, no new colours); 3 4xBR (smooth slopes, blended edges); 1-3 linear and mipmapped
QVR_CVAR(vr_font_world_outline, "0.75", CVAR_ARCHIVE) // the letters' outline: its thickness in font pixels (an 8 x 8 glyph's; 0 to 2; 0 off); never the box, slider or textured pieces
QVR_CVAR(vr_font_world_outline_r, "0", CVAR_ARCHIVE) // its colour: red, 0 to 1
QVR_CVAR(vr_font_world_outline_g, "0", CVAR_ARCHIVE) // green
QVR_CVAR(vr_font_world_outline_b, "0", CVAR_ARCHIVE) // blue
QVR_CVAR(vr_font_world_shadow_opacity, "0", CVAR_ARCHIVE) // the letters' drop shadow (cast by the letter and its outline): its opacity, 0 to 1 (0 off)
QVR_CVAR(vr_font_world_shadow_grow, "0", CVAR_ARCHIVE) // its size: the shape grown by this many font pixels (0 to 2; 0 the letter's own)
QVR_CVAR(vr_font_world_shadow_spread, "0", CVAR_ARCHIVE) // its softness: the blur's radius in font pixels (0 to 2; 0 a hard copy)
QVR_CVAR(vr_font_world_shadow_x, "-2", CVAR_ARCHIVE) // its offset right, in font pixels (-2 to 2)
QVR_CVAR(vr_font_world_shadow_y, "-2", CVAR_ARCHIVE) // its offset down, in font pixels (-2 to 2)
QVR_CVAR(vr_font_world_shadow_r, "0", CVAR_ARCHIVE) // its colour: red, 0 to 1
QVR_CVAR(vr_font_world_shadow_g, "0", CVAR_ARCHIVE) // green
QVR_CVAR(vr_font_world_shadow_b, "0", CVAR_ARCHIVE) // blue
QVR_CVAR(vr_menu_spacing, "2", CVAR_ARCHIVE)         // with it, the rows' spacing over Quake's (1 to 2)
QVR_CVAR(vr_menu_height, "1.6", CVAR_ARCHIVE)         // with it, the menus' height over Quake's 200 pixels (1 to 2): the VR pages and Ironwail's lists show more rows (1.35: about 35 degrees up and down at the shipped distance, scale and spacing)
QVR_CVAR(vr_menu_resolution, "1.5", CVAR_ARCHIVE)      // the headset's 2D canvas (menus, HUD text): this many of its pixels to each of the eye image's pixels across the menu panel, mipmapped (vr_panel.cpp; 0: the window's size, smooth-filtered, as before; 1 to 3)
QVR_CVAR(vr_menu_sharpen, "1", CVAR_ARCHIVE)         // with vr_menu_resolution: the canvas sampled sharper in the eyes (a negative mipmap bias, 0 to 1: 1 a level sharper, some shimmer on small text as the head moves)
QVR_CVAR(vr_menu_remember, "1", CVAR_ARCHIVE)         // opening the menu after "Back to game" (the panel's top-left button, or holding the menu button) returns to the page it closed on
QVR_CVAR(vr_menu_dropdown, "4", CVAR_ARCHIVE)          // a VR page's choice row with this many choices or more opens a list of them on a click or Enter / A (vr_menu.cpp; left and right still step; 0: never, a click steps)
QVR_CVAR(vr_menu_help_wpm, "200", CVAR_ARCHIVE)        // the VR pages' help under the list: a help longer than its box shows a part at a time, each kept as long as reading its words takes at this many words a minute (vr_menu.cpp drawHelp; 60 to 600)
// The body's mirror image while a VR page tweaks something worn on it (vr_bodyclone.cpp; archive/ROUND22.md, "A clone of the body
// while tweaking"; Debug > Views).
QVR_CVAR(vr_menu_body_clone, "1", CVAR_NONE)          // 1: shown while such a page or row is; 2: on every VR page (tests); 0: never
QVR_CVAR(vr_menu_body_clone_distance, "1.4", CVAR_ARCHIVE) // metres from your eyes to the image's (0.5 to 5)
QVR_CVAR(vr_menu_body_clone_side, "0", CVAR_ARCHIVE)     // where, beside the menu panel: 0 the side away from the main hand, 1 left, 2 right, 3 straight ahead (behind the panel)
QVR_CVAR(vr_tutorial_started, "0", CVAR_ARCHIVE)      // 1: the tutorial (vrtutorial) has been started once (its worldspawn sets it, QC vr_tutorial.qc): VR starts in the hub; 0 (a new install): vr_startgame and the first calibration's way out go to the tutorial (vr_main.cpp startGameCommands, QC changelevel_touch); configs from before vr_cfg_version 103 have it 1
// The trailer scene (maps/vrtrailer; QC vr_trailer.qc): Debug > Tests > Trailer Scene.
QVR_CVAR(vr_trailer_reset, "0", CVAR_NONE)            // 1: the scene as at its start (the grunt, the Super Axe on its pedestal, the player at the start); QC sets it back to 0
QVR_CVAR(vr_trailer_log, "0", CVAR_NONE)              // 1: the grunt's state (enemy, frame, think, stealth, oblivious), the axe's and the player's places, four times a second
QVR_CVAR(vr_tutorial_goto, "0", CVAR_NONE)            // in vrtutorial, a change to N (1..15) puts you at lesson N's checkpoint (QC vr_tutorial.qc VR_Tutorial_Frame)
QVR_CVAR(vr_installer_applied, "", CVAR_ARCHIVE)      // the stamp of installer_settings.cfg (Setup's settings page) last run: it runs once (vr_installer_settings in quake.rc; vr_cvars.cpp)
QVR_CVAR(vr_setup_pending, "0", CVAR_ARCHIVE)        // 1: VR Calibration starts the next time the headset is on and no game runs (set at a first start, no saved config: vr_migrate_config new; cleared as it starts; vr_setup.cpp)
QVR_CVAR(vr_comfort_preset, "0", CVAR_NONE)          // Locomotion's Comfort (vr_menu.cpp presets; not saved: the settings it sets are): 1 Comfortable, 2 Moderate, 3 Full Freedom; 0 Custom (shown when the settings match none)
QVR_CVAR(vr_handedness, "0", CVAR_NONE)              // Body and Display's Handedness (likewise): 1 right-handed, 2 left-handed (vr_stick_swap, vr_gadget_arm, vr_flashlight_side together); 0 Custom
// Options' own rows over other settings (vr_menu.cpp, "Wrappers"): not saved (the settings they set are), shown as
// those settings are now. Turning: 0 smooth, 1 snap (vr_snap_turn 0, or its angle). Move Towards: 1 the head, 2 the left
// hand, 3 the right hand, 4 the torso (vr_movement_mode; its 0, the moving stick's hand, shown as that hand). Hands: one mirrored hand
// calibration for both hands, from the shipped one (0): centimetres forward, inward (towards the other hand) and up, degrees
// of pitch (up), yaw (inward) and roll (vr_handcal_x/y/z/roll with vr_handcal_off_mirror 1, vr_gunangle/vr_gunyaw and
// vr_offhandpitch/vr_offhandyaw, each its default plus this; the off hand's yaw the other way).
QVR_CVAR(vr_menu_turning, "0", CVAR_NONE)
QVR_CVAR(vr_menu_flat_crosshair, "0", CVAR_NONE)  // Options > HUD's Crosshair on the flat screen (optfix): 0 Visor (vr_flat_xhair 1), 1 Classic (vr_flat_xhair 0, crosshair 1), 2 Off (both 0); a menu wrapper, never saved
QVR_CVAR(vr_menu_coop_markers, "1", CVAR_NONE)    // Options > HUD's Player Markers (menuopts): 0 Off (vr_coop_markers 0), 1 Dimmed Markers (vr_coop_markers 1, vr_coop_markers_hidden 1), 2 Edge Arrow (1, 0); a menu wrapper, never saved
QVR_CVAR(vr_menu_move_towards, "1", CVAR_NONE)
QVR_CVAR(vr_menu_hands_x, "0", CVAR_NONE)
QVR_CVAR(vr_menu_hands_y, "0", CVAR_NONE)
QVR_CVAR(vr_menu_hands_z, "0", CVAR_NONE)
QVR_CVAR(vr_menu_hands_pitch, "0", CVAR_NONE)
QVR_CVAR(vr_menu_hands_yaw, "0", CVAR_NONE)
QVR_CVAR(vr_menu_hands_roll, "0", CVAR_NONE)
// Options > Holster Calibration: each pair of holsters (hips: vr_hip_offset_*; chest: vr_upper_holster_offset_*; back,
// over the shoulders: vr_shoulder_holster_offset_*) moved from the shipped place, both of the pair alike (the left one's
// mirrored, as the offsets' Y always is): units forward, inward (towards the body's middle: the offset's Y less) and up.
// Options > Bullet Time > Activation (over vr_bullettime_enabled, _trigger, _tap and _button): 0 the wrist gadget (its
// tap and its button), 1 the left stick's press, 2 the right stick's; shown only while a config has them: 3 off, 4 the
// gadget's tap alone, 5 its button alone, 6 the gadget with neither.
QVR_CVAR(vr_menu_bullettime, "0", CVAR_NONE)
// Options > Playing > Item Collection > Item Pickup Mode (over vr_carry and vr_carry_autocollect): 0 Immersive (boxes
// carried by hand, put away at a holster: vr_carry 1, autocollect 0), 1 Auto-Collect (a box gripped or force-grabbed taken
// at once: vr_carry 1, autocollect 1, or 2 as Backpacks Too last had it), 2 Vanilla (walking into it takes it: vr_carry 0).
QVR_CVAR(vr_menu_pickup_mode, "0", CVAR_NONE)
QVR_CVAR(vr_menu_holster_hip_x, "0", CVAR_NONE)
QVR_CVAR(vr_menu_holster_hip_y, "0", CVAR_NONE)
QVR_CVAR(vr_menu_holster_hip_z, "0", CVAR_NONE)
QVR_CVAR(vr_menu_holster_chest_x, "0", CVAR_NONE)
QVR_CVAR(vr_menu_holster_chest_y, "0", CVAR_NONE)
QVR_CVAR(vr_menu_holster_chest_z, "0", CVAR_NONE)
QVR_CVAR(vr_menu_holster_back_x, "0", CVAR_NONE)
QVR_CVAR(vr_menu_holster_back_y, "0", CVAR_NONE)
QVR_CVAR(vr_menu_holster_back_z, "0", CVAR_NONE)
// And the ammo pouch (vr_ammo_pouch_x/y/z, standing; a tester's ask, 2026-11-18: only Holster Setup moved it there):
// units forward, to the right and up from its shipped place, as Holster Setup's drag moves the same settings.
QVR_CVAR(vr_menu_holster_pouch_x, "0", CVAR_NONE)
QVR_CVAR(vr_menu_holster_pouch_y, "0", CVAR_NONE)
QVR_CVAR(vr_menu_holster_pouch_z, "0", CVAR_NONE)
// Comfort vignette (vr_input.cpp comfortVignette, the eyes' post-process): the view's edges darkened while the sticks move
// or turn you (not your own steps in the room, nor a teleport): 0 off, 1 moving and turning, 2 moving only, 3 turning only;
// how dark (0 .. 1: at 1 a narrow tunnel).
// Independent cosmetic blood feedback; legacy screen tints and view kicks stay intact.
QVR_CVAR(vr_blood_hit, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_blood_hit_duration, "0.4", CVAR_ARCHIVE)
QVR_CVAR(vr_blood_hit_intensity, "0.4", CVAR_ARCHIVE)
QVR_CVAR(vr_blood_hit_size, "0.6", CVAR_ARCHIVE)
QVR_CVAR(vr_blood_hit_bias, "0.9", CVAR_ARCHIVE)
QVR_CVAR(vr_blood_health, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_blood_health_threshold, "35", CVAR_ARCHIVE)
QVR_CVAR(vr_blood_health_intensity, "0.3", CVAR_ARCHIVE)
QVR_CVAR(vr_blood_health_size, "0.75", CVAR_ARCHIVE)
QVR_CVAR(vr_blood_health_duration, "0.25", CVAR_ARCHIVE)
QVR_CVAR(vr_blood_health_rate, "0.75", CVAR_ARCHIVE)
QVR_CVAR(vr_blood_health_rate_scale, "2", CVAR_ARCHIVE)
QVR_CVAR(vr_blood_health_curve, "1", CVAR_ARCHIVE)

QVR_CVAR(vr_comfort_vignette, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_comfort_vignette_strength, "0.5", CVAR_ARCHIVE)
// Comfort fade (vr_comfortfade.cpp): seconds the view takes to come back from black when the game moves you at once (a
// scripted teleport: Dawn of the Machine's boss arenas); 0 off.
QVR_CVAR(vr_comfort_teleport_fade, "0.6", CVAR_ARCHIVE)
// Flicker comfort (vr_lightstyle.cpp; his beta4 note 2026-10-26 on ad_crucial's lamps, "very disorienting"): in VR, the
// share of each animated lightstyle's swing around its average taken out (0: as authored; 0.5 half the swing; 1 steady
// at the average, as r_flatlightstyles 1), and its steps always blended (no abrupt jumps); the 10 Hz pattern kept.
// Switched lights (one-letter styles) are untouched. Desktop play: as authored.
QVR_CVAR(vr_lightstyle_comfort, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_menu_level, "0", CVAR_ARCHIVE)             // Menu Detail (vr_menu.cpp MenuLevel): 0 Standard (what every player sets), 1 Advanced (every gameplay, display and graphics setting), 2 Developer (tuning, recording, debug and tests too)
QVR_CVAR(vr_menu_positions, "", CVAR_ARCHIVE)          // where each VR menu page was left, for the next start (vr_menu.cpp, written with the config): "title|section|row|index|line;..."
QVR_CVAR(vr_checklist_hide_ticked, "1", CVAR_ARCHIVE)   // Checklist page (the menu's corner button): ticked items left out
QVR_CVAR(vr_scenario_hint_time, "12", CVAR_ARCHIVE)    // a checklist test scene's hint (vr_scenario.cpp): seconds it floats ahead after Test (vr_scenario hint: again)
QVR_CVAR(vr_melee_dmg_multiplier, "1.1", CVAR_ARCHIVE | QVR_RULE)
// Hard damage caps per melee blow (QC combat.qc VR_Melee_CapDamage; archive/ROUND22.md): the blow's strength from speed times its
// zone's multiplier is kept within these multiples of the weapon's own base damage, before vr_melee_dmg_multiplier and
// the punch multiplier.
QVR_CVAR(vr_melee_dmg_min, "0.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_melee_dmg_max, "2.25", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_melee_range_multiplier, "1.0", CVAR_ARCHIVE | QVR_RULE)
// Quad Damage on melee, on top of the x4 every damage gets while Quad lasts (T_Damage): extra damage and extra reach.
// Quake VR v0.0.3 had x2.75 damage (11x in all) and 1.35/1.10 reach; 1 = melee is like any other weapon under Quad.
// The lightning gun in water (QC weapons.qc VR_LGWater_*; vr_shock.cpp draws it). Fired with the body waist deep, or the
// hand or muzzle in a liquid, it shocks you and both hands drop what they hold; the shock spreads through the water to
// what is in it. Fired from the open into water, each bolt electrifies the water round where it goes in. Off: Quake's
// discharge (every cell at once, round you).
QVR_CVAR(vr_lg_water, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_body_interactions, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_notes, "0", CVAR_ARCHIVE)                  // voice notes: off hand at the mouth, hold Y to talk; flat screen: hold M (+voicenote) (vr_voicenotes.cpp); off in a new install (a playtesting tool: a saved config keeps its own, no migration)
QVR_CVAR(vr_note_keys, "0", CVAR_ARCHIVE)              // the keyboard's voice note key (M: +voicenote) bound once where unbound (vr_voicenotes.cpp defaultKey); 1 once done
QVR_CVAR(vr_test_note_tone, "0", CVAR_NONE)            // test: a voice note records a tone of this many Hz in place of the microphone, one game frame of it a frame (0: the microphone; vr_note_test)
QVR_CVAR(vr_test_note_silent, "0", CVAR_NONE)          // test: with vr_test_note_tone, the test source gives only zero samples (a silent microphone; vr_note_test silent)
QVR_CVAR(vr_note_device, "", CVAR_ARCHIVE) // (default empty = Default (system), his call 2026-11-30) the microphone: part of its name (none such, or empty: the default; vr_note_devices lists them)
// The motion recorder (vr_motion.cpp, docs/vr-port/MOTIONS.md): takes of the player's motions for tuning the melee.
QVR_CVAR(vr_motion_armed, "0", CVAR_NONE)          // 1: the record button (vr_motion_button) starts and ends takes of the chosen category
QVR_CVAR(vr_motion_category, "0", CVAR_ARCHIVE)    // the category recorded, named by the result expected (an index: Options > Advanced > Motion Recorder)
QVR_CVAR(vr_motion_detail, "0", CVAR_ARCHIVE)      // and its optional detail (an index into the category's; 0: none)
QVR_CVAR(vr_motion_note, "", CVAR_NONE)            // a free note written into each take's header (the "other" label's description)
QVR_CVAR(vr_motion_button, "0", CVAR_ARCHIVE)      // the record button: 0 the off stick click, 1 the main's, 2 A, 3 B, 4 X, 5 Y, 6 off grip, 7 main grip, 8 hold B + main trigger, 9 hold Y + off trigger (vr_motion.cpp recbutton::binding)
QVR_CVAR(vr_motion_preroll, "0.5", CVAR_ARCHIVE)   // seconds kept before the button (phase "pre": the lead-in, for the melee's trackers)
QVR_CVAR(vr_motion_tail, "0.3", CVAR_ARCHIVE)      // seconds recorded after the button is let go (phase "tail": late events)
// Reviewing the takes (vr_motion_review.cpp, MOTIONS.md "Reviewing failing takes"): Options > Advanced > Review Takes.
QVR_CVAR(vr_motion_review_show, "0", CVAR_ARCHIVE)      // the takes listed: 0 to review (failing or suspect, not reviewed), 1 failing, 2 suspect, 3 not evaluated, 4 reviewed, 5 all, 6 discarded
QVR_CVAR(vr_motion_review_category, "-1", CVAR_ARCHIVE) // and of which category (-1 all; else vr_motion_category's index)
QVR_CVAR(vr_motion_review_speed, "0.5", CVAR_ARCHIVE)   // the ghost replay's pace (1: as recorded)
QVR_CVAR(vr_motion_relabel_category, "0", CVAR_NONE)    // Relabel: the category (vr_motion_category's index) and detail a take is given
QVR_CVAR(vr_motion_relabel_detail, "0", CVAR_NONE)
// The animation recorder (vr_animrec.cpp, docs/vr-port/ANIMATIONS.md; Debug > Animation Recorder): motions recorded in
// the headset for the flat-screen hands, quakevr/anims/<name>.anim.
QVR_CVAR(vr_ar_armed, "0", CVAR_NONE)          // 1: the record button (vr_ar_button) starts and ends recordings
QVR_CVAR(vr_ar_button, "0", CVAR_ARCHIVE)      // the record button: vr_motion_button's choices (vr_recbutton.hpp; 0: the off stick click)
QVR_CVAR(vr_ar_countdown, "3", CVAR_ARCHIVE)   // seconds counted down (beeps and buzzes) before a recording starts
QVR_CVAR(vr_ar_name, "", CVAR_NONE)            // the next recording's name ("": its weapons and the date)
QVR_CVAR(vr_ar_maxtime, "60", CVAR_ARCHIVE)    // seconds: a recording ends by itself after so long
// Smoothing (vr_ar_smooth; Misc/quakevr/anim_smooth.py the same): the jitter filter's time constant (s, forwards and
// backwards: no lag), and how far the spline through the keys kept may stray from the filtered motion (m, degrees, finger
// curls 0..1).
QVR_CVAR(vr_ar_smooth_tau, "0.02", CVAR_ARCHIVE)
QVR_CVAR(vr_ar_smooth_pos, "0.004", CVAR_ARCHIVE)
QVR_CVAR(vr_ar_smooth_ang, "1.5", CVAR_ARCHIVE)
QVR_CVAR(vr_ar_smooth_curl, "0.04", CVAR_ARCHIVE)
// The preview (vr_ar_play): on the flat-screen hands, a ghost in the headset.
QVR_CVAR(vr_ar_play_frame, "0", CVAR_ARCHIVE)    // 0: the hands placed on the body (its yaw; a look up or down leaves them); 1: on the head
QVR_CVAR(vr_ar_play_mirror, "0", CVAR_ARCHIVE)   // 1: mirrored left to right (each hand plays the other's part)
QVR_CVAR(vr_ar_play_x, "0", CVAR_ARCHIVE)        // cm: the whole motion moved forward,
QVR_CVAR(vr_ar_play_y, "0", CVAR_ARCHIVE)        // left,
QVR_CVAR(vr_ar_play_z, "0", CVAR_ARCHIVE)        // up (in the frame it is placed in)
QVR_CVAR(vr_ar_play_pitch, "0", CVAR_ARCHIVE)    // degrees: the whole motion turned about the frame's origin
QVR_CVAR(vr_ar_play_yaw, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_ar_play_roll, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_ar_play_scale, "1", CVAR_ARCHIVE)    // its size (the hands' places from the frame's origin)
QVR_CVAR(vr_ar_play_speed, "1", CVAR_ARCHIVE)    // its pace (1: as recorded)
QVR_CVAR(vr_ar_play_loop, "1", CVAR_ARCHIVE)     // 1: again and again (blended out and in each time); 0: once
QVR_CVAR(vr_ar_play_blend, "0.25", CVAR_ARCHIVE) // seconds blended in from the game's own pose at the start, and out at the end
QVR_CVAR(vr_ar_play_smoothed, "1", CVAR_ARCHIVE) // 1: a recording's smoothed file when it has one (<name>.smooth.anim)
QVR_CVAR(vr_memstats_log_gpu, "0", CVAR_NONE)  // 1: the memory log's GPU columns (clocks, slowdowns, each program's GPU use: a sampling thread) always; 0: only while profiling (vr_profile, vr_profile_overlay, vr_profile_csv)
QVR_CVAR(vr_heap_thread_tidy, "1000", CVAR_ARCHIVE)  // ms: a job worker tidies its own heap pages after a job at most this often, and once when it has had no job this long (mi_collect, vr_crtheap.h): the pages that frees on other threads emptied go back (an idle worker kept them: ~140-290 MB after a map load). 0: never (B22)
QVR_CVAR(vr_heap_purge_delay, "0", CVAR_ARCHIVE)  // ms mimalloc (the heap, vr_crtheap.c) keeps freed memory before giving it back to the system: 0 at once (the smallest working set), 1000 mimalloc's own default (loads ~15% quicker, 0.3-1 GB more held after them), -1 never. MIMALLOC_PURGE_DELAY sets the start-up value
QVR_CVAR(vr_memstats_log, "0", CVAR_NONE)      // seconds between rows of quakevr/profile/memstats_<date>.csv (and one after each map load; 0: off) (60 before vr_cfg_version 202)
QVR_CVAR(vr_memstats_glscan, "1", CVAR_NONE)       // the memory log's GL object count at each map load (vr_main.cpp countGlForLog): 1 the names glGen* hands out (no object, by the GL spec) not asked about (the same count, 5 ms), 0 every name asked up to 4096 past the last object (13 ms), 2 both, compared (printed)
QVR_CVAR(vr_texture_prefetch, "1", CVAR_ARCHIVE)   // a map load decodes its textures' replacement images (their glows, the external pack's maps) on worker threads ahead of Mod_LoadTextures' uploads, which take them in order (vr_imgprefetch.cpp; the same pixels; vr_image_prefetch_info); 0: decoded on the main thread at each upload, as before
// 1 on the Quest (e1m1's first load, ROUND26 "questcheck": the CPU's levels 120 -> 32-46 ms, mips made and uploaded
// 229-232 -> 147-159 ms), 0 on a PC (the levels' 0.6 ms saved cost 1.3 ms more in their uploads, ROUND26 "skinmips").
#ifdef __ANDROID__
#define QVR_TEX_MIPS_JOBS_DEFAULT "1"
#else
#define QVR_TEX_MIPS_JOBS_DEFAULT "0"
#endif
QVR_CVAR(vr_tex_mips_jobs, QVR_TEX_MIPS_JOBS_DEFAULT, CVAR_NONE)      // 1: a texture's CPU mip levels (the skins') made by bands of rows on the job threads, the uploads in order on the main thread (vr_texmips.cpp; the same bytes); 0: in place on the main thread, as before
#undef QVR_TEX_MIPS_JOBS_DEFAULT
QVR_CVAR(vr_keep_item_boxes, "1", CVAR_NONE) // every map keeps the item boxes' brush models (maps/b_*.bsp, the toolgun's: QC VR_Toolgun_Precache) and their textures from the last, while each file their load looked for is found the same (vr_modelkeep.cpp; vr_model_keep_info); 0: loaded again with each map (~70 ms a load)
QVR_CVAR(vr_campaign_keep_models, "1", CVAR_ARCHIVE) // a campaign switch (id1 to a mission pack and back) keeps the alias models whose files are the same in its game folders (vr_modelkeep.cpp: each file its load looked for found the same again; vr_model_keep_info); 0: every model loaded again
QVR_CVAR(vr_gadget_fps, "0", CVAR_ARCHIVE)         // QVR round 21: an FPS counter floating just under the wrist gadget: 1 basic (frames a second, the CPU's and the GPU's milliseconds a frame: the memory log's busy_ms and gpu_eyes_ms, over half a second), 2 detailed (now, a quarter second's average, the last 5 s's least and most, frames that missed a refresh, 3 s graphs against the budget)
QVR_CVAR(vr_lean_radius, "8", CVAR_ARCHIVE)          // units the head may lean from the middle of the player's box before the body follows (0: always above it)
QVR_CVAR(vr_lean_recenter, "0.5", CVAR_ARCHIVE)       // metres/second the body slides back under the head where it can (0: never; with vr_lean_detect, faster when further off, and not while leaning)
QVR_CVAR(vr_lean_detect, "1", CVAR_ARCHIVE)          // tells a lean (the head lower and tilted towards it, the hands left by the hips) from walking in the room: while leaning the body stays where it stands (0: off, the body always slides back under the head; above 1, more readily a lean, up to 2)
QVR_CVAR(vr_lean_turn, "2", CVAR_ARCHIVE)            // a stick turn while leaning keeps the lean where it is on your real body (the play space turns round the head, so the body under it must swing round too): 1 round the body (the lean turns with you, the head swings round the hips), 2 smooth turns round the head (the body swings round it, where its box fits; else round the body) and snap turns round the body
QVR_CVAR(vr_roomscale_jump, "1", CVAR_ARCHIVE)          // jumping in the room jumps in the game: the head rising faster than
QVR_CVAR(vr_roomscale_jump_threshold, "0.8", CVAR_ARCHIVE) // this (m/s) above the standing height
QVR_CVAR(vr_roomscale_move_mult, "1.0", CVAR_ARCHIVE)
QVR_CVAR(vr_teleport_enabled, "0", CVAR_ARCHIVE | QVR_PREF) // 0 off; 1 Bound Button (+teleport held: the off hand aims); 2 Smooth + Teleport (vr_teleport.cpp: the moving stick walks, the turning stick's push forward aims with its hand, +teleport too; from the ground only, arriving still)
QVR_CVAR(vr_teleport_range, "400", CVAR_ARCHIVE | QVR_RULE) // units a teleport reaches at most (the server holds each player to it: VR_ClientTeleport)
QVR_CVAR(vr_teleport_hue, "-1", CVAR_ARCHIVE | QVR_OWN)         // the aiming arc's colour where it can land: hue (degrees; 220 blue; -1 vr_player_hue; red where it can't)
QVR_CVAR(vr_2h_mode, "2", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_2h_angle_threshold, "0.65", CVAR_ARCHIVE)
QVR_CVAR(vr_show_virtual_stock, "0", CVAR_NONE)
QVR_CVAR(vr_2h_virtual_stock_factor, "0.5", CVAR_ARCHIVE)
// A Cup hotspot (a two-handed pistol grip: held wherever the hands point) takes the virtual stock too (his notes
// 2026-10-19, the Widowmaker's two handles): the holding hand at the shoulder aims from the shoulder through the other
// hand (vr_twohand.cpp applyHotspots). 0: a cup never aims.
// Sticky two-handed grips (archive/ROUND21.md, "Heavy weapons: wrenched out, sticky grips, heavy melee"; vr_twohand.cpp): once
// the helping hand holds a weapon's hotspot, how far off it it may go (20 units plus the hotspot's own Stickiness), the
// angle it may turn the aim off (vr_2h_angle_threshold) and how far past the muzzle it may go, before it lets go, are
// times vr_2h_sticky, and times 1 + vr_2h_sticky_fast more while the hands move fast (a swing: the faster hand's speed
// from vr_2h_sticky_fast_from to vr_2h_sticky_fast_full m/s), fading over vr_2h_sticky_fast_hold seconds once they slow.
QVR_CVAR(vr_2h_sticky_fast, "3.5", CVAR_ARCHIVE)       // and up to this many times more while swinging (0: never)
QVR_CVAR(vr_2h_sticky_fast_from, "1.5", CVAR_ARCHIVE)  // m/s: the faster hand's speed it starts from
QVR_CVAR(vr_2h_sticky_fast_full, "4", CVAR_ARCHIVE)    // m/s: all of it from this speed
QVR_CVAR(vr_2h_sticky_fast_hold, "0.6", CVAR_ARCHIVE)  // seconds it fades over once the hands slow
QVR_CVAR(vr_debug_2h_grip, "0", CVAR_NONE)             // 1: prints a helping hand taking a weapon's grip, and why it let go (and the stickiness then); 2: and where the grip is, four times a second
// What a projectile you fire keeps of your motion (QC weapons.qc vrProjectileVelocity; archive/ROUND24.md, "Projectiles keep less
// of your motion"), by kind: the share of your own velocity, and of the firing hand's swing (_hand: 1 the hand's own
// speed; a tracked controller's only, never the flat-screen hands' synthesized motion). Was 0.8 of your velocity and
// 110 u/s per m/s of the hand for every kind, scaled down a little by kind: a strafe threw nails off the aim (2026-11-08).
// The player's velocity is split by the projectile's aim: _along (the part along the aim direction) and _across (the
// part across it, a strafe) have their own shares.
// Fast: nails, super and lava nails, the nail pistol, lasers, plasma, crossbow bolts, the grappling hook: a little (at
// 1000 u/s any share is an angle: the strafe's 0.05 is 0.9 degrees at 320 u/s).
QVR_CVAR(vr_proj_inherit_fast_along, "0.1", CVAR_ARCHIVE)
QVR_CVAR(vr_proj_inherit_fast_across, "0.05", CVAR_ARCHIVE)
QVR_CVAR(vr_proj_inherit_fast_hand, "0", CVAR_ARCHIVE)
// Rockets and multi rockets: slower, so more.
QVR_CVAR(vr_proj_inherit_rocket_along, "0.2", CVAR_ARCHIVE)
QVR_CVAR(vr_proj_inherit_rocket_across, "0.2", CVAR_ARCHIVE)
QVR_CVAR(vr_proj_inherit_rocket_hand, "0", CVAR_ARCHIVE)
// Lobbed: grenades, multi and proximity grenades, flares: half your velocity (a grenade lobbed running lands ahead), and
// the flick as before (the grenade's 66 u/s per m/s of the hand, at world scale 1).
QVR_CVAR(vr_proj_inherit_lobbed_along, "0.5", CVAR_ARCHIVE)
QVR_CVAR(vr_proj_inherit_lobbed_across, "0.5", CVAR_ARCHIVE)
QVR_CVAR(vr_proj_inherit_lobbed_hand, "2.5", CVAR_ARCHIVE)
// Sprays: the flamethrower's stream (short range: it keeps up with you as before).
QVR_CVAR(vr_proj_inherit_spray_along, "0.6", CVAR_ARCHIVE)
QVR_CVAR(vr_proj_inherit_spray_across, "0.6", CVAR_ARCHIVE)
QVR_CVAR(vr_proj_inherit_spray_hand, "2", CVAR_ARCHIVE)
// Weight (vr_weight.cpp; archive/ROUND21.md, "Weight: spring model, stamina, held object offsets; explosive boxes" and "Spring
// only; Weapon Weights and Held Object Weights; weight and damage"): what a hand holds (a weapon, a carried prop, the
// flashlight) follows it through a damped spring, by its mass, balance and length. The Spring is the only model.
QVR_CVAR(vr_weight_stamina, "1", CVAR_ARCHIVE | QVR_RULE)           // tired, things weigh more: below vr_weight_stamina_from of the stamina (Parry Stamina) the weight grows
QVR_CVAR(vr_stamina_speed, "1", CVAR_ARCHIVE | QVR_RULE)           // tired, you run slower: the most walking speed (sv_maxspeed) drops on the weight's curve (vr_weight_stamina_from, _curve)
// Weight and damage (round 21, "Spring only; Weapon Weights and Held Object Weights; weight and damage"): a melee blow's
// and a throw's damage times (mass / vr_weight_damage_heavy)^vr_weight_damage_exp for things heavier than it,
// (mass / vr_weight_damage_light)^exp for lighter ones, 1 between (every weapon), within vr_weight_damage_min..max; the
// empty hand (no mass) 1. Set both masses to one to have a single reference.
// Heavy leniency: things heavier than vr_weight_lenient_from kg strike and hit when thrown at lower speeds: every speed
// threshold of a melee strike and of a throw's hit times (from / mass)^vr_weight_lenient, at least vr_weight_lenient_min.
// Round 21, "Heavy weapons: wrenched out, sticky grips, heavy melee" (config 59): from 5 kg (was 10) and 0.5 (was 0.75),
// so heavy weapons strike slower: the rocket launcher (8 kg) at 0.79 of the speeds, the laser cannon and the chainsaw
// (15 kg) at 0.58, a 25 kg box 0.45 (0.50 before).
// Wrenched out (experimental; archive/ROUND21.md, "Heavy weapons: wrenched out, sticky grips, heavy melee"; vr_weight.cpp): a
// weapon at least vr_weight_drop_from kg (its own mass) falls out of the hand when the controller turns faster than
// vr_weight_drop_speed degrees a second (over vr_weight_drop_window s: a snap or a twist of the wrist) times
// (from / mass)^vr_weight_drop_curve, times vr_weight_drop_2h held in both hands. The controller's own turn as tracked:
// the stick's turning, walking and the drawn weapon's lag don't count.
QVR_CVAR(vr_weight_drop, "1", CVAR_ARCHIVE)            // 1: on
QVR_CVAR(vr_weight_drop_from, "10", CVAR_ARCHIVE)      // kg: lighter weapons never fall (the laser cannon and the chainsaw weigh 15)
QVR_CVAR(vr_weight_drop_speed, "1900", CVAR_ARCHIVE)   // degrees a second a weapon of vr_weight_drop_from kg may turn at
QVR_CVAR(vr_weight_drop_curve, "1", CVAR_ARCHIVE)      // heavier, times (from / mass)^this (1: 15 kg, 2/3 of it: 1267)
QVR_CVAR(vr_weight_drop_velocity, "0.4", CVAR_ARCHIVE) // times a throw's velocity and spin, wrenched out (the grip lost: no throw)
// Heavy handling (archive/ROUND22.md, "Heavy weapons: struggle, droop, recoil, two-handed swings"; vr_weight.cpp, QC vr_melee.qc;
// Weapon Weights > Heavy Handling): each weapon's weight class, its Heft (0 light .. 1 the laser cannon; Weapon Weights,
// w_heft; -1 from its mass), times how much of it is held in one hand (none with the other hand on it), makes it lag an
// abrupt wrist snap springily (the wrist's stiffness and damping on it lowered), droop (its barrel or head sags, the aim
// with it) and kick up when it fires (a turn of the spring, recovered slowly); two-handed, its slower deliberate swings
// strike: the speeds a blow needs lowered, a smooth sustained arc required instead, the strength from the arc and the weight.
QVR_CVAR(vr_ghost_hands, "0", CVAR_ARCHIVE)                // Ghost Hands: each hand also drawn translucent at its real controller (the drawn one held off it: heavy weapons, a two-handed grip, walls): 0 off, 1 hands, 2 hands and forearms
QVR_CVAR(vr_ghost_hands_which, "0", CVAR_ARCHIVE)          // 0 both hands, 1 the off hand only
QVR_CVAR(vr_ghost_hands_alpha, "0.35", CVAR_ARCHIVE)       // their opacity (0..1)
QVR_CVAR(vr_ghost_hands_lightness, "1.6", CVAR_ARCHIVE)    // times the light on them (brighter: stands out from the drawn hand)
QVR_CVAR(vr_ghost_hands_tint, "0.6", CVAR_ARCHIVE)         // 0 the hand's own colours .. 1 a cold blue
QVR_CVAR(vr_ghost_hands_fade_from, "9", CVAR_ARCHIVE)      // cm: no ghost while the drawn hand is within this of the real one (its grip and a point 15 cm ahead of it)
QVR_CVAR(vr_ghost_hands_fade_range, "7", CVAR_ARCHIVE)     // cm: and it fades in over this much further
QVR_CVAR(vr_ghost_hands_ignore_recoil, "1", CVAR_ARCHIVE)  // 1: the programmatic recoil's kick of the drawn hand (vr_weaponfx.cpp) doesn't count as held off (no ghost from a shot); 0: it does
QVR_CVAR(vr_ghost_hands_ignore_bodies, "1", CVAR_ARCHIVE)  // 1: no ghost for a hand holding a body (an enemy alive: the foe grab, the judo; a ragdoll, alive or dead: its limb or body); 0: those show it too
QVR_CVAR(vr_ghost_hands_ignore_embed, "1", CVAR_ARCHIVE)   // 1: no ghost for a hand holding a blade stuck in a body (drawn on it); 0: it shows
QVR_CVAR(vr_embed_probe, "", CVAR_NONE)               // vr_embed_test 24: "reset" starts the engine's numbers below (then "on"); empty: none kept
QVR_CVAR(vr_embed_probe_step, "0", CVAR_NONE)          // cm the most the drawn hand's offset from its controller changed in a frame coming off a blade
QVR_CVAR(vr_embed_probe_spot, "-1", CVAR_NONE)         // cm a helping hand on a blade is drawn from its grip hotspot's point (last frame)
QVR_CVAR(vr_embed_probe_ghost, "0", CVAR_NONE)         // the most ghost opacity drawn for a hand on a blade
QVR_CVAR(vr_embed_probe_gib, "-1", CVAR_NONE)          // cm the most a hand holding a skewered gib was drawn from where it took hold of it
QVR_CVAR(vr_embed_probe_gibctl, "-1", CVAR_NONE)       // cm the most its controller was from there
QVR_CVAR(vr_embed_probe_on, "0", CVAR_NONE)            // frames a hand was drawn on a blade
QVR_CVAR(vr_embed_probe_grip, "-1", CVAR_NONE)         // cm the most the drawn hand was from where it holds the drawn weapon, easing off a blade
QVR_CVAR(vr_embed_probe_wstep, "0", CVAR_NONE)         // cm the most the drawn weapon's offset from its controller changed in a frame, off a blade (the blade's before)
QVR_CVAR(vr_embed_probe_eased, "0", CVAR_NONE)         // frames a weapon was drawn easing off a blade
QVR_CVAR(vr_embed_probe_hoff, "-1", CVAR_NONE)         // vr_embed_test 33: cm the most a hand on a blade's handle was drawn from its place on that weapon held in it
QVR_CVAR(vr_embed_probe_hturn, "-1", CVAR_NONE)        // and degrees the most it was turned from it
QVR_CVAR(vr_embed_probe_pdist, "-1", CVAR_NONE)        // cm the most a hand on a pole weapon's shaft (spear, Crystal Lance) had its grip channel off the drawn shaft line (flatembed3)
QVR_CVAR(vr_embed_probe_pturn, "-1", CVAR_NONE)        // degrees the most its grip channel was turned off the shaft
QVR_CVAR(vr_embed_probe_pon, "0", CVAR_NONE)           // frames a hand was drawn on a pole weapon's shaft
QVR_CVAR(vr_embed_probe_pmet, "-1", CVAR_NONE)         // the fewest of its four fingers closed on the pole those frames (flatgrip3)
QVR_CVAR(vr_embed_probe_palong, "0", CVAR_NONE)       // vrspear: cm along the shaft (from its middle, towards the tip) the hand on a pole weapon's shaft had its grip channel, the last frame
QVR_CVAR(vr_embed_probe_pslide, "-1", CVAR_NONE)      // vrspear: cm the most minus the least of that since the reset (how far it slid along the pole)
QVR_CVAR(vr_embed_probe_shots, "0", CVAR_NONE)        // 1: vr_embed_test 71 takes a screenshot of each pole state it measures (flatgrip3)
QVR_CVAR(vr_embed_probe_jraw, "0", CVAR_NONE)          // a held stuck blade's jitter in the body, the mean of its frame-to-frame change of velocity (units) and of turn rate (degrees) summed (flatembed3)
QVR_CVAR(vr_embed_probe_jdrawn, "0", CVAR_NONE)        // ... and as drawn, smoothed (vr_embed_ragdoll_smooth_time)
QVR_CVAR(vr_embed_probe_jlag, "-1", CVAR_NONE)         // cm the most the drawn blade trailed its place in the body
QVR_CVAR(vr_embed_probe_jon, "0", CVAR_NONE)           // frames measured
QVR_CVAR(vr_embed_probe_hctl, "-1", CVAR_NONE)         // degrees the most a hand wholly on a blade's handle was drawn turned from its controller (the flip grip: either grip, archive/ROUND25.md "flipgrip")
QVR_CVAR(vr_embed_probe_gibsnap, "-1", CVAR_NONE)      // vr_embed_test 34: cm the last hand that took hold of a skewered gib was moved to be drawn on its surface, as it did
QVR_CVAR(vr_embed_probe_skew, "-1", CVAR_NONE)         // vr_embed_test 29 (set -1 to start): cm the most a gib on a blade in the hand was drawn off its place on the drawn blade
QVR_CVAR(vr_embed_probe_skewn, "0", CVAR_NONE)         // and the frames it was measured in
QVR_CVAR(vr_embed_probe_skewj, "0", CVAR_NONE)         // and cm the most its place in the server's hand moved from one frame to the next (a jitter: 0 riding the blade)
QVR_CVAR(vr_ghost_hands_ignore_climb, "1", CVAR_ARCHIVE)   // 1: no ghost while climbing (either hand on a hold: the drawn hands stay on the ledge as you move); 0: those show it too
QVR_CVAR(vr_ghost_hands_test_offset, "0", CVAR_NONE)       // test aid (Debug): cm the ghost is moved sideways, so it shows apart from the drawn hand
QVR_CVAR(vr_heavy_damping_min,"0.8", CVAR_ARCHIVE)        // the least damping ratio of a weapon with a Heft (the struggle's and its own Spring Damping's no lower; 1 critical)
QVR_CVAR(vr_debug_stamina_hold, "0", CVAR_NONE)          // tests: 1 keeps the game's stamina where it is, or where vr_stamina_set put it (a local game; vr_fatigue.cpp)
QVR_CVAR(vr_debug_fatigue, "0", CVAR_NONE)               // 1: the tired arms' shake printed four times a second; 2: and each frame the aim, the muzzle and the drawn weapon ("fatigueaim")
QVR_CVAR(vr_debug_scene_digest, "0", CVAR_NONE)         // tests: 1 prints a line for each seat's view as it is set up: its entities, lines, lights and the shared particles, counted and hashed ("scenedigest": the same run before and after a change must print the same)
QVR_CVAR(vr_debug_pain, "0", CVAR_NONE)                  // 1: each hit ("painhit": damage, side, knock, buzz) and the hands' knock each frame ("painknock", cm along the body); 2: also where each hand and its weapon are drawn and the eye ("painview")
QVR_CVAR(vr_debug_weight, "0", CVAR_NONE)                // 1: each hand's target and drawn pose, a line a frame in weight_trace.txt; 2: and printed
QVR_CVAR(vr_props_version, "50", CVAR_ARCHIVE)           // the held object settings' changes the config has taken (vr_props.cpp)
// Explosive boxes (misc_explobox, misc_explobox2) as physics props.
QVR_CVAR(vr_explobox_physics, "1", CVAR_ARCHIVE | QVR_RULE)         // 1: pushed, tipped, carried by hand (never force grabbed); 0: fixed in place (id's)
QVR_CVAR(vr_explobox_impact, "14", CVAR_ARCHIVE | QVR_RULE)         // m/s: a box hitting something this hard is damaged, more the harder (0: never): dropped from 85 units or more (Quake's gravity); tipped over, its top lands at 11
// Toolgun dynamite. Server rules, applied to new sticks when they spawn.
QVR_CVAR(vr_dynamite_world, "1", CVAR_ARCHIVE | QVR_RULE) // campaign supplies and generated crate contents, next map
QVR_CVAR(vr_dynamite_chance, "1", CVAR_ARCHIVE | QVR_RULE) // times the usual chance of each, in the crates and barrels (one in eight) and lying about (0: none; over 1 more a map too), next map
QVR_CVAR(vr_dynamite_fuse, "4", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_dynamite_bundle_fuse, "6", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_dynamite_damage, "150", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_dynamite_bundle_damage, "240", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_dynamite_carve, "1.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_dynamite_bundle_carve, "2.5", CVAR_ARCHIVE | QVR_RULE)

// Rocks and bricks lying about the maps (vr_debris.cpp, QC vr_debris.qc): placed at map load, at the foot of walls.
QVR_CVAR(vr_debris, "1", CVAR_ARCHIVE | QVR_RULE)                   // 1: rocks and bricks where the textures say (next map; single player); 0: none
QVR_CVAR(vr_debris_rocks, "1", CVAR_ARCHIVE | QVR_RULE)             // rocks (natural floors, rock and stone walls)
QVR_CVAR(vr_debris_bricks, "1", CVAR_ARCHIVE | QVR_RULE)            // bricks (brick walls)
QVR_CVAR(vr_debris_mp_max, "-1", CVAR_ARCHIVE | QVR_RULE)           // most pieces in a multiplayer map (server entities, to pick up and throw: each in sight costs every remote client's datagram); -1: as in single player (vr_debris_max), 0: none
QVR_CVAR(vr_debug_debris, "0", CVAR_NONE)                // 1: a line per map (pieces, spots, time, the layout's hash); 2: and each piece; 3: and each spot rejected, why
// Wooden crates (vr_crates.cpp, QC vr_crates.qc; archive/ROUND21.md, "Wooden crates"): placed at map load by walls and in
// corners, heavy physics props that break into light pieces, sometimes holding ammo or health; they hide you from monsters.
QVR_CVAR(vr_crates, "1", CVAR_ARCHIVE | QVR_RULE)                   // 1: crates placed about the maps (next map; single player); 0: none
QVR_CVAR(vr_crate_health, "75", CVAR_ARCHIVE | QVR_RULE)            // a small crate's health (a large one's by its size: 1.6 times); 0: can't be broken
// The props' impact rule (QC vr_carry.qc VR_Prop_Impact; archive/ROUND22.md "Prop impacts"): a hand's or weapon's hit on a prop that
// breaks (a crate, a barrel, an explosive box, AD's and the expansions' breakables), or one held and smashed into something,
// at its break speed or faster breaks it; from half of it, it is damaged by (2 x speed / break speed - 1) of its full health.
QVR_CVAR(vr_prop_break_speed, "18", CVAR_ARCHIVE | QVR_RULE)        // m/s: a small crate's break speed (75 health); others' by the square root of their health over 75 (0.5x .. 2.5x) times their material's
QVR_CVAR(vr_prop_blow_wear, "0.25", CVAR_ARCHIVE | QVR_RULE)        // a hand's blow (or a prop held and smashed) from this much of the break speed wears a prop: (i - w) / (1 - w) of its health (0.5: 2i - 1, the thrown and dropped props' rule)
QVR_CVAR(vr_prop_break_wood, "1", CVAR_ARCHIVE | QVR_RULE)          // times vr_prop_break_speed for wood (crates, barrels, AD's wooden breakables)
QVR_CVAR(vr_prop_break_glass, "0.5", CVAR_ARCHIVE | QVR_RULE)       // times vr_prop_break_speed for glass and pottery (AD's windows, vases)
QVR_CVAR(vr_prop_break_stone, "0.75", CVAR_ARCHIVE | QVR_RULE)      // times vr_prop_break_speed for rock and brick (AD's, Scourge of Armagon's walls with rubble)
QVR_CVAR(vr_prop_break_metal, "1", CVAR_ARCHIVE | QVR_RULE)         // times vr_prop_break_speed for AD's metal breakables (3-4 full axe blows on a 200-health one)
QVR_CVAR(vr_prop_break_explosive, "1.8", CVAR_ARCHIVE | QVR_RULE)   // times vr_prop_break_speed for an explosive box (it blows up: 20 health, so 16.7 m/s)
QVR_CVAR(vr_prop_break_piece, "4", CVAR_ARCHIVE | QVR_RULE)         // m/s: a crate's piece's break speed (a hand's hit, held and smashed)
// Overhead slams (QC vr_crates.qc VR_Crate_SlamFrame; NOTES.md vrfiringrange_2026-10-07_23-08-07): a crate or barrel held
// in both hands over the head, swung down onto something, breaks at once; let go of from there, its first landing hurts it.
QVR_CVAR(vr_carry_slam, "1", CVAR_ARCHIVE | QVR_RULE)             // 1: on; 0: off
QVR_CVAR(vr_crate_sight, "1", CVAR_ARCHIVE | QVR_RULE)              // 1: crates and explosive boxes lying about hide you from monsters (not one you carry)
QVR_CVAR(vr_crate_shield, "2", CVAR_ARCHIVE | QVR_RULE)             // a crate you hold stops monsters' bullets (it takes them); 2: explosive boxes too; 2: an explosive box too (it blows up); 0: they pass through what you hold
QVR_CVAR(vr_debug_crates, "0", CVAR_NONE)                // 1: a line per map (crates, spots, rejections, the layout's hash); 2: each crate and its clearance; 3: each spot rejected
QVR_CVAR(vr_debug_deadanim, "0", CVAR_NONE)              // prints (developer 1) each dead monster whose think is its AI's animation again or whose frame changes 3 s after its death (QC vr_deadanim.qc)
// Wall torches taken off their walls (QC vr_walltorch.qc, vr_walltorch.cpp; archive/ROUND21.md, "Wall torches you can take").
QVR_CVAR(vr_walltorch, "1", CVAR_ARCHIVE | QVR_RULE)                // 1: id's wall torches can be pulled out (by hand or force grab) and held as a burning club; 0: fixed, as id's (next map)
QVR_CVAR(vr_walltorch_grab_time, "0.6", CVAR_ARCHIVE | QVR_RULE)    // s: a grip pressed with the hand empty keeps reaching for a torch on its wall while it stays held, this long after the press, the hand slower than a punch (a fist closed on the way takes the torch as it gets there); 0: only the press there (0.2 s, as a box)
QVR_CVAR(vr_walltorch_forcegrab, "1", CVAR_ARCHIVE | QVR_RULE)      // 1: torches are force grabbed off their walls, and lying about
QVR_CVAR(vr_walltorch_die_time, "6", CVAR_ARCHIVE | QVR_RULE)       // s a dying torch's fire takes to go out (dropped, thrown, or out of blows); held, it never dies otherwise
QVR_CVAR(vr_walltorch_relight, "1", CVAR_ARCHIVE | QVR_RULE)        // 1: a dying or burnt-out torch held in a burning torch's flame, the map's flames (light_flame_*) or lava lights again
QVR_CVAR(vr_walltorch_shot, "1", CVAR_ARCHIVE | QVR_RULE)           // 1: a wall torch takes damage so that what you shoot meets it: a hitscan shot, a nail, a rocket, a grenade, a laser or a thing thrown into it hard knocks it off its wall (it falls lit; melee blows and your hand take it as before). 0: shots go through it, as id's (next map)
QVR_CVAR(vr_walltorch_shadows, "1", CVAR_ARCHIVE | QVR_RULE)        // 1: a taken torch's light casts shadows (one of vr_shadow_dlights' slots), whatever vr_torch_light_shadows says
// Crucified zombies torn off their walls (Quake/game/vr_crucified.cpp; ROUND26.md, "Crucified zombies fall off their walls").
QVR_CVAR(vr_crucified_tear, "1", CVAR_ARCHIVE | QVR_RULE)           // 1: id's crucified zombies (start's, e2m6's, e4m3's) take damage: enough of it (vr_crucified_tear_damage), or a prop hitting one hard (vr_crucified_tear_impulse), tears one off its wall: it falls as a ragdoll and gets up an active zombie. 0: they ignore everything, as id's (next map)
QVR_CVAR(vr_crucified_tear_damage, "15", CVAR_ARCHIVE | QVR_RULE)   // damage that tears a crucified zombie off its wall, summed over its hits (a shotgun blast 30, a nail 9, an axe blow 20); one hit of its whole health (60) gibs it there
QVR_CVAR(vr_crucified_tear_impulse, "30", CVAR_ARCHIVE | QVR_RULE)  // kg m/s: a prop's momentum (its mass times its speed into the zombie) that tears a crucified zombie off its wall (a 20 kg crate at 1.5 m/s, a 3 kg gun at 10 m/s); 0: props never do
// A torch's flame (vr_walltorch.cpp; archive/ROUND21.md, "Torch flames: upright from the head's top, swings, smoke, burning you"; Combat > Burning > Torch Flame).
QVR_CVAR(vr_walltorch_drips, "5", CVAR_ARCHIVE | QVR_RULE)          // burning drips a second falling off a torch held upside down (0: none)
QVR_CVAR(vr_walltorch_debug, "0", CVAR_NONE)             // 1: each taken lit torch's flame in the console twice a second, 2 every frame (wtflame: how far upside down, its foot, speed, flattening, what of you it touches)
// Burning (QC vr_burning.qc; archive/ROUND21.md, "Burning"; Combat > Burning): a lit torch's blow, a thrown lit torch, a lava nail.
QVR_CVAR(vr_burn_corpses, "1", CVAR_ARCHIVE | QVR_RULE)             // 1: corpses catch fire too (Gibs and Corpses' corpses), and a monster dying burning burns on
QVR_CVAR(vr_burn_touch, "1", CVAR_ARCHIVE | QVR_RULE)               // 1: lit torch touch ignites monsters/corpses; mapper flames touching your body use the same burn
QVR_CVAR(vr_burn_lava_nails, "1", CVAR_ARCHIVE | QVR_RULE)          // 1: your lava nails (the nailguns' lava ammo) set what they hit on fire
QVR_CVAR(vr_burn_crates, "1", CVAR_ARCHIVE | QVR_RULE)              // 1: wooden crates catch fire (a torch's blow or touch, a lava nail, a burning crate touching them)
QVR_CVAR(vr_burn_lava, "1", CVAR_ARCHIVE | QVR_RULE)                // 1: wooden crates, barrels and their pieces catch fire in lava (and burn on in it); 0: not
QVR_CVAR(vr_burn_lava_bodies, "1", CVAR_ARCHIVE | QVR_RULE)         // 1: ragdolls, knocked-down monsters and corpses in lava catch fire (and burn on in it); 0: not
QVR_CVAR(vr_burn_lava_gib, "4", CVAR_ARCHIVE | QVR_RULE)            // s: a ragdoll, knocked-down monster or corpse this long in lava is burnt through: it bursts into gibs (0: never)
QVR_CVAR(vr_burn_crate_break, "1", CVAR_ARCHIVE | QVR_RULE)         // 1: a crate breaks when it has burnt its time (0: its fire goes out)
QVR_CVAR(vr_burn_crate_char, "1", CVAR_ARCHIVE | QVR_RULE)          // 1: a crate burnt through breaks into charred pieces that don't burn (0: plain pieces, which do)
QVR_CVAR(vr_burn_pieces, "1", CVAR_ARCHIVE | QVR_RULE)              // 1: a broken crate's pieces catch fire as crates do (a torch, a lava nail, burning wood near them)
QVR_CVAR(vr_burn_nail_convert, "1", CVAR_ARCHIVE | QVR_RULE)        // 1: a nail passing through a fire (a lit torch held, thrown, lying or on its wall; the map's flames, braziers and candles; the toolgun's; a lava ball) becomes a lava nail
QVR_CVAR(vr_burn_nail_burning, "1", CVAR_ARCHIVE | QVR_RULE)        // 1: a burning monster's, corpse's or crate's flames do too
QVR_CVAR(vr_burn_nail_sound, "0.5", CVAR_ARCHIVE | QVR_OWN)        // the volume of the short fizz a nail makes catching fire in a torch's flame (0: none)
QVR_CVAR(vr_burn_map_monsters, "1", CVAR_ARCHIVE | QVR_RULE)      // 1: monsters awake, ragdolls and corpses touching the map's flames (flames, braziers, wall torches, the toolgun's) catch fire, as you do (QC vr_burning.qc VR_Burn_MapBodiesFrame)
QVR_CVAR(vr_burn_water_douse, "1", CVAR_ARCHIVE | QVR_RULE)       // 1: water and slime put fire out: a flamethrower's flame meeting the surface goes out in a puff of steam, a lava nail going in becomes a plain nail (QC vr_burning.qc)
QVR_CVAR(vr_burn_self, "1", CVAR_ARCHIVE | QVR_RULE)                // 1 (the default since config 89; 0 before): your held torch burns you after vr_burn_self_time; mapper flames use the same hand/arm warnings and delay
QVR_CVAR(vr_burn_self_time, "0.6", CVAR_ARCHIVE | QVR_RULE)         // s a held torch's flame must stay on you before you catch fire (haptic warnings till then)
QVR_CVAR(vr_burn_drop, "1", CVAR_ARCHIVE | QVR_RULE)                // 1 (the default since config 89; 0 before): a torch held upside down whose flame stays on the hand holding it for vr_burn_drop_time is dropped (a burn on the hand)
QVR_CVAR(vr_burn_flesh_catch, "0.25", CVAR_ARCHIVE)     // fire spreads from anything burning to the flammable things it touches (QC VR_Burn_CrateCatch, each half second): wood always, flesh (bodies, the player too) by this chance
QVR_CVAR(vr_burn_blast, "0.5", CVAR_ARCHIVE)            // explosions set flammable things on fire within this share of their radius (QC VR_Burn_Blast; 0 off)
QVR_CVAR(vr_burn_blast_flesh, "0", CVAR_ARCHIVE)        // ... a body's chance to catch from a blast (0: only wood; a rocket is not a flamethrower)
QVR_CVAR(vr_monsters_press_buttons, "0", CVAR_ARCHIVE)  // floor buttons pressed by living monsters stepping on them and by heavy objects landing on them (QC VR_Button_PressedBy; 0: the player only, as id's maps expect)
QVR_CVAR(vr_monsters_press_buttons_mass, "20", CVAR_ARCHIVE) // ... kg: the least weight of an object that presses one
QVR_CVAR(vr_systems_test, "0", CVAR_NONE)              // the shared systems' tests and dumps (QC vr_systems_test.qc: 1 every entity's material answers; Debug > Systems Tests)
QVR_CVAR(vr_burn_test, "0", CVAR_NONE)                 // the QC sets the nearest monster or corpse on fire: 1 as a torch's blow, 2 a lava nail, 3 a touch; 4 prints how it burns (and how far its flames sit off its surface); 5 loads lava nails in the main hand's nailgun; 6 shoots a nail through the nearest lit torch's flame; 13 sets you on fire (a hit at your chest), 14 prints how far your flames sit off your body (Debug)
QVR_CVAR(vr_offhandpitch, "40.25", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_offhandyaw, "-4", CVAR_ARCHIVE | QVR_PREF)
// Hand calibration (Hand/Gun Calibration > Hand Calibration; hands::calibration): each hand's place on its controller,
// so that the drawn hand sits where the real one does. Centimetres along the controller's grip axes (x along the handle,
// y left, z up: Show Controller's red, green, blue) and a roll (degrees, right side down) about where the hand points,
// through the grip; the pitch and yaw are vr_gunangle/vr_gunyaw (vr_offhandpitch/vr_offhandyaw). The off hand's own, or
// with vr_handcal_off_mirror the main hand's mirrored (y, yaw and roll the other way). 0: the hand as before.
QVR_CVAR(vr_handcal_x, "-4", CVAR_ARCHIVE)
QVR_CVAR(vr_handcal_y, "0.58", CVAR_ARCHIVE)
QVR_CVAR(vr_handcal_z, "-2.5", CVAR_ARCHIVE)
QVR_CVAR(vr_handcal_roll, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_handcal_off_mirror, "1", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_handcal_off_x, "-0.88", CVAR_ARCHIVE)
QVR_CVAR(vr_handcal_off_y, "-1.15", CVAR_ARCHIVE)
QVR_CVAR(vr_handcal_off_z, "3.20", CVAR_ARCHIVE)
QVR_CVAR(vr_handcal_off_roll, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_show_hip_holsters, "0", CVAR_NONE)
QVR_CVAR(vr_hip_offset_x, "-3.5", CVAR_ARCHIVE)
QVR_CVAR(vr_hip_offset_y, "11.5", CVAR_ARCHIVE)
QVR_CVAR(vr_hip_offset_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_hip_holster_thresh, "6.5", CVAR_ARCHIVE)
QVR_CVAR(vr_show_shoulder_holsters, "0", CVAR_NONE)
QVR_CVAR(vr_shoulder_holster_offset_x, "-0.5", CVAR_ARCHIVE)
QVR_CVAR(vr_shoulder_holster_offset_y, "2.25", CVAR_ARCHIVE)
QVR_CVAR(vr_shoulder_holster_offset_z, "-0.25", CVAR_ARCHIVE)
QVR_CVAR(vr_shoulder_holster_thresh, "7.5", CVAR_ARCHIVE)
QVR_CVAR(vr_show_upper_holsters, "0", CVAR_NONE)
QVR_CVAR(vr_upper_holster_offset_x, "-4.25", CVAR_ARCHIVE)
QVR_CVAR(vr_upper_holster_offset_y, "7.5", CVAR_ARCHIVE)
QVR_CVAR(vr_upper_holster_offset_z, "7", CVAR_ARCHIVE)
QVR_CVAR(vr_upper_holster_thresh, "5.9", CVAR_ARCHIVE)
// Each pair's holstered guns drawn (1) or not (0; vr_view.cpp setupHolsters): not drawn anywhere (the eyes, the desktop
// window, the body clone), their screens, buttons, magazines and lava glow with them; still taken and put away there as
// ever (the reach, the haptics, the sounds). The shoulder pair (on the back, the highest) hidden by default: in the way
// of the view (the author, 2026-10-11; vr_cfg_version 127). The Weapon Offsets preview and a posing session still show.
QVR_CVAR(vr_holster_weapons_draw_hip, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_weapons_draw_upper, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_weapons_draw_shoulder, "0", CVAR_ARCHIVE)
// Each pair of holsters turned (the Hotspots menu), degrees, with the gun in it, about the holster's position (where
// the hand reaches for it), in the body's frame there (vr_view.cpp turnHolster), mirrored for the left one as the
// offsets' Y is: pitch tips its top away from the body, yaw turns its face outwards, roll tips its top outwards (a
// hanging gun's muzzle in). 0 0 0: as before.
// The grenade pouch (vr_handgrenade; docs/vr-port/archive/ROUND21.md, "Hand grenades from the back pouch"): on the belt at the
// small of the back. X forward (negative: back), units: with the body drawn, the default (-7) is on the back and X moves
// it from there (forward, it goes round the hips); Y to the right; Z up (times the height calibration, as the holsters').
QVR_CVAR(vr_show_grenade_pouch, "0", CVAR_NONE)
QVR_CVAR(vr_grenade_pouch_x, "-7", CVAR_ARCHIVE)
QVR_CVAR(vr_grenade_pouch_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_grenade_pouch_z, "3", CVAR_ARCHIVE)
QVR_CVAR(vr_grenade_pouch_thresh, "5.5", CVAR_ARCHIVE)  // units a hand must be within to be at it
// The holsters' and pouches' zones (vr_holsterzones.hpp; archive/ROUND22.md, "Holster zones: boxes where they are drawn"): 1 an
// oriented box at each as drawn, a gun's grip and body tested, a gun never taken by a pouch; 0 the old spheres round each
// reach point, the hand alone (any hand at the ammo pouch's sphere got it, a gun let go there fell). The box's half
// sizes are the reach (the Threshold sliders, vr_*_thresh) times _depth (out of the body), _width (along it), _height
// (up), times vr_holster_zone_scale, stretched to take in both the holster as drawn (its model's origin, the loops; the
// pouches' back) and its reach point; _x/_y/_z move it from midway between them (units, in the body's frame: forward,
// outwards mirrored for the left ones (the pouches: right), up). Immersion > Holster Zones.
QVR_CVAR(vr_holster_zones, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zones_show, "0", CVAR_NONE)          // 1: every zone as a wireframe (grey idle, blue a gun in it, yellow a candidate, green where a hand is: holding a gun, where it goes)
QVR_CVAR(vr_holster_zone_hand_point, "1", CVAR_ARCHIVE)  // 1: a hand holding a gun is tested at its palm as drawn too, beside the gun's grip and body (the holsters only; the pouches take an empty hand alone)
QVR_CVAR(vr_holster_zone_hip_x, "-0.9", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_hip_y, "-2.75", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_hip_z, "-2.35", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_hip_depth, "0.05", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_hip_width, "0.5", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_hip_height, "0.7", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_upper_x, "-2.35", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_upper_y, "0.75", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_upper_z, "1.4", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_upper_depth, "0.3", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_upper_width, "0.4", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_upper_height, "0.6", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_shoulder_x, "-2.75", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_shoulder_y, "2.05", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_shoulder_z, "-2.3", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_shoulder_depth, "0.5", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_shoulder_width, "0.5", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_shoulder_height, "0.55", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_ammo_x, "0.2", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_ammo_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_ammo_z, "2.2", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_ammo_depth, "0.2", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_ammo_width, "0.75", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_ammo_height, "0.8", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_grenade_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_grenade_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_grenade_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_grenade_depth, "0.85", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_grenade_width, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_grenade_height, "1", CVAR_ARCHIVE)
// A hand carrying a thing to put away (an ammo box, a health box, a backpack: STAT_QVR_CARRYITEM, QC VR_Carry_IsCollectable)
// has each kind's zone this much larger about its middle (2026-10-17: "I drop a lot of items I want to collect"); not
// a gun, a key, a grenade or anything else held. The ammo pouch's is for an ammo box (it takes those; anything else
// let go of there goes into the pack too). 1: as a gun's.
QVR_CVAR(vr_holster_zone_item_hip, "1.75", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_item_upper, "1.75", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_item_shoulder, "2.5", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_item_ammo, "1.5", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_zone_item_grenade, "1.5", CVAR_ARCHIVE)
// 1: the zones view also draws each zone's box as for a hand carrying an item (vr_holster_zone_item_*), in magenta, on
// the body and on its clone (2026-10-18: "so I can see how big the collision box for items is"). Shown on its own too.
QVR_CVAR(vr_holster_zones_show_items, "0", CVAR_NONE)
// 1: that kind's zones are dragged by hand (2026-10-18: "turn the switch on, then drag the zone into the right place"):
// a grip inside one of its wireframes takes hold of it, the hand's moves in the body's frame move it (its
// vr_holster_zone_<kind>_x/y/z: forward, outwards, up; mirrored for the left ones, as the sliders); the other hand
// gripping it too resizes it (its depth, width and height together, by the hands' spread). The grip never reaches the
// game there (no gun drawn or put away). Not saved: off again on the next start.
QVR_CVAR(vr_holster_zone_hip_drag, "0", CVAR_NONE)
QVR_CVAR(vr_holster_zone_upper_drag, "0", CVAR_NONE)
QVR_CVAR(vr_holster_zone_shoulder_drag, "0", CVAR_NONE)
QVR_CVAR(vr_holster_zone_ammo_drag, "0", CVAR_NONE)
QVR_CVAR(vr_holster_zone_grenade_drag, "0", CVAR_NONE)
// An empty hand reaching for a holstered gun: a sphere of this radius (units) round its grip as drawn is that holster's
// zone too (2026-10-17: "some weapons' handles pop out of the shoulder, and grabbing the holstered weapon by the handle
// fails"). 0: the box alone.
QVR_CVAR(vr_holster_zone_handle_radius, "3", CVAR_ARCHIVE)
// Holster Setup (vr_holstersetup.cpp; archive/ROUND22.md, "Holster Setup: drag and drop"; Options > Holsters): 1 a holster
// dragged there moves its pair mirrored (into the pair's offsets, vr_hip_offset_* and so on, or the seated ones while
// seated); 0 it alone (its trim below). Remembered between sessions.
QVR_CVAR(vr_holstersetup_symmetry, "1", CVAR_ARCHIVE)
// One holster's own move on top of its pair's offsets (Holster Setup with Symmetry off): units forward, outwards (the
// offsets' Y: away from the body's middle) and up, added to the pair's offsets before they are placed (both standing
// and seated). 0: as its pair.
QVR_CVAR(vr_holster_trim_lshoulder_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_lshoulder_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_lshoulder_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_rshoulder_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_rshoulder_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_rshoulder_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_lhip_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_lhip_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_lhip_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_rhip_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_rhip_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_rhip_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_lupper_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_lupper_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_lupper_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_rupper_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_rupper_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_trim_rupper_z, "0", CVAR_ARCHIVE)
// Each holster's and pouch's size (Holster Setup's pinch, or a stick while holding it): its zone's box and its model
// (the holster sleeve, the pouch) this many times as large. 1: as set elsewhere.
QVR_CVAR(vr_holster_size_lshoulder, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_size_rshoulder, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_size_lhip, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_size_rhip, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_size_lupper, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_size_rupper, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_size_ammopouch, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_holster_size_grenadepouch, "1", CVAR_ARCHIVE)
// A hand grenade's turn in the hand as it is taken from the pouch (vr_grip.cpp serverFromPouch): on top of its grip
// (Held Object Offsets), about its middle, in the hand's frame (pitch up, yaw left, roll right; mirrored for the left hand).
QVR_CVAR(vr_grenade_pouch_hold_pitch, "90", CVAR_ARCHIVE)
QVR_CVAR(vr_grenade_pouch_hold_yaw, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_grenade_pouch_hold_roll, "0", CVAR_ARCHIVE)
// The player's body (vr_avatar.cpp): 0 none, 2 torso and arms, 3 torso, arms and legs: the skinned
// progs/vrbody model, posed by IK from the head and hands (1, the old floating torso, is now 2).
QVR_CVAR(vr_body_mode, "3", CVAR_ARCHIVE)           // 3 shipped (vr_defaults.cfg too): the full body, legs and all
QVR_CVAR(vr_body_build, "1", CVAR_ARCHIVE)            // 0 lean, 1 athletic, 2 brawny, 3 feminine (progs/vrbody_lean, vrbody, vrbody_brawny, vrbody_fem)
QVR_CVAR(vr_body_ranger_head, "1", CVAR_ARCHIVE)      // the body's head: 1 the Quake ranger's, from your progs/player.mdl (vr_rangerhead.cpp), 0 the placeholder; at the next start
QVR_CVAR(vr_body_ranger_head_model, "1", CVAR_ARCHIVE) // which ranger head: 1 Quake VR's detailed one (its progs/player.mdl, the corpses'), 0 Quake's (id1's); 1 falls back to 0 when not found; at the next start
// The ranger's head on the body, placed live (vr_rangerhead.cpp; Advanced Settings > Body > Ranger Head): cm on the model and degrees,
// about the bottom of his head (pitch nods down, yaw turns left, roll tilts right), his size, and the neck sunk into him.
QVR_CVAR(vr_body_head_forward, "0", CVAR_ARCHIVE)     // cm forward (-10 to 10)
QVR_CVAR(vr_body_head_side, "0", CVAR_ARCHIVE)           // cm to the right (-10 to 10)
QVR_CVAR(vr_body_head_up, "0", CVAR_ARCHIVE)          // cm up (-10 to 10)
QVR_CVAR(vr_body_head_pitch, "0", CVAR_ARCHIVE)       // degrees, chin down (-45 to 45)
QVR_CVAR(vr_body_head_yaw, "0", CVAR_ARCHIVE)         // degrees, turned left (-45 to 45)
QVR_CVAR(vr_body_head_roll, "0", CVAR_ARCHIVE)        // degrees, tilted right (-45 to 45)
QVR_CVAR(vr_body_head_size, "1.25", CVAR_ARCHIVE)     // times the first version's size (0.5 to 2)
QVR_CVAR(vr_body_head_sink, "9", CVAR_ARCHIVE)      // cm the head is lowered over the neck, the neck's top with it (0 to 12)
QVR_CVAR(vr_skin_tone, "0", CVAR_ARCHIVE) // skin-only shader: -1 dark, 0 authored skin, +1 light
QVR_CVAR(vr_gloves, "0", CVAR_ARCHIVE)                // gloves on the jointed hands: 0 none, 1 fingerless (the fingertips bare), 2 full; with bare forearms a cuff over the wrist (make_skin_masks.py's G, B)
QVR_CVAR(vr_glove_hue, "25", CVAR_ARCHIVE)            // their leather's colour: hue in degrees (0 red, 25 brown, 120 green, 240 blue),
QVR_CVAR(vr_glove_saturation, "0.45", CVAR_ARCHIVE)   // saturation (0 grey .. 1),
QVR_CVAR(vr_glove_lightness, "0.2", CVAR_ARCHIVE)     // and lightness (0 black, 0.5 the full colour, 1 white); the hand's own shading kept
QVR_CVAR(vr_glove_thickness, "2.25", CVAR_ARCHIVE)       // their leather's thickness in mm (0..4): a shell over the hand (vr_handrig.cpp gloveShells) pushed out by it, its edge a wall down to the skin; 0 painted on the skin only
QVR_CVAR(vr_glove_paint, "1", CVAR_ARCHIVE)         // their painted leather (progs/hand_rig_0N_00_glove*.png, make_glove_paint.py; docs/vr-port/GLOVES.md): worn knuckles, creases, stitches; 0 the plain leather
QVR_CVAR(vr_glove_retro, "1", CVAR_ARCHIVE)          // Quake's look for the gloves' leather (vr_glsl_alias.h LeatherSteps): its texels as blocks (the skin's grid, ~1.3 a mm), each on a palette ramp's 16 colour steps in the chosen hue, dithered per texel; 0 smooth (finer detail, a pebbled grain up close)
QVR_CVAR(vr_glove_relief, "1.25", CVAR_ARCHIVE)        // the painted leather's relief (a normal map made from _glove_height as it loads): stitches, seams, creases, grain in the light; 0 flat, 1 as the bracers', up to 2
QVR_CVAR(vr_nails, "0", CVAR_ARCHIVE)                 // painted nails on the jointed hands (progs/hand_rig_0N_00_nails.png, make_nail_mask.py; docs/vr-port/GLOVES.md): full gloves cover them, fingerless ones show them
QVR_CVAR(vr_nail_hue, "355", CVAR_ARCHIVE)            // the polish's colour: hue in degrees (0 red, 330 pink, 270 violet, 210 blue),
QVR_CVAR(vr_nail_saturation, "0.85", CVAR_ARCHIVE)    // saturation (0 grey .. 1),
QVR_CVAR(vr_nail_lightness, "0.32", CVAR_ARCHIVE)     // and lightness (0 black, 0.5 the full colour, 1 white); not tinted by vr_skin_tone, the hand's own shading kept
QVR_CVAR(vr_nail_gloss, "0.6", CVAR_ARCHIVE)          // the polish's gloss (0 matte .. 1 a glassy top coat): a sharp highlight and the room mirrored in it
QVR_CVAR(vr_hand_shape, "0", CVAR_ARCHIVE)            // the jointed hands' shape: 0 standard, 1 feminine (progs/hand_rig_f.md5mesh, make_hand_feminine.py: slimmer, the same joints and skins); live
QVR_CVAR(vr_voice, "0", CVAR_ARCHIVE)                 // the player's own voice (pain, death, jump, gasps, drowning, burning: vr_voice.cpp voiceSounds): 0 masculine (Quake's recordings), 1 feminine (the same recordings pitched up and their formants raised as they load); live (those sounds loaded again)
QVR_CVAR(vr_voice_pitch, "4.5", CVAR_ARCHIVE)         // vr_voice 1: the voice's pitch raised by this many semitones (TD-PSOLA: the duration kept), 0..8
QVR_CVAR(vr_voice_formant, "17", CVAR_ARCHIVE)        // vr_voice 1: its formants (the vocal tract's resonances) raised by this many percent (so it isn't a chipmunk's), 0..30
QVR_CVAR(vr_voice_voicing, "0.4", CVAR_ARCHIVE)       // vr_voice 1: how rough a stretch of a voice sound may be and still be pitched up (YIN's threshold, 0.05..0.9: higher pitches more of the screams' growl; the rest only has its formants raised)
QVR_CVAR(vr_body_bracers, "0", CVAR_ARCHIVE)         // the leather bracers on the forearms; 0: bare forearms (gadget straps fitted to the skin) (progs/vrbody*_bare, fitted round the jointed hand)
QVR_CVAR(vr_body_walk, "1", CVAR_ARCHIVE)             // legs (vr_body_mode 3) walk as the player moves
QVR_CVAR(vr_body_legs_cam, "0", CVAR_NONE)            // (debug, flat-screen) a camera following the body, looking at its legs: 1 from its right, 2 its front, 3 its left, 4 behind; 0 off (legs3; vr_legs_test shots)
QVR_CVAR(vr_body_step_rate, "3.6", CVAR_ARCHIVE)      // steps a second at a full run (320 units/s), 0.5 .. 10; below it a share of that (vr_body_step_run); never more than the speed over the stride
QVR_CVAR(vr_body_stride, "1.25", CVAR_ARCHIVE)           // the walk's stride, times this (0.3 .. 2): longer, the planted foot slides less, and the fewer steps it takes when walking slowly
QVR_CVAR(vr_body_step_width, "0", CVAR_ARCHIVE)       // metres each foot walks further out than it stands, the hips' width apart (-0.08 .. 0.25)
QVR_CVAR(vr_body_step_run, "1", CVAR_ARCHIVE)         // below a full run, how the steps fall off: 1 as a person's cadence does (the bloody footprints' steps), 0 vr_body_step_rate rules everywhere (70% at the slowest, all of it at a run); 0 .. 1
QVR_CVAR(vr_body_wade, "1", CVAR_ARCHIVE)             // wading, the legs walk heavier: shorter, higher, slower steps (0 as on land, up to 2)
QVR_CVAR(vr_body_swim_kick, "1", CVAR_ARCHIVE)        // swimming, how wide the legs kick (0: they only trail behind; up to 2)
QVR_CVAR(vr_body_swim_kick_rate, "1.5", CVAR_ARCHIVE) // and how many more kicks a second at full stick (0.7 treading water)
QVR_CVAR(vr_body_swim_tilt, "1", CVAR_ARCHIVE)        // fully under water (waterlevel 3) and off the bottom, the body tilts forward about the neck, the legs trailing (vr_avatar_pitch.cpp); 0: upright
QVR_CVAR(vr_body_swim_tilt_angle, "45", CVAR_ARCHIVE) // degrees it tilts (0 .. 80)
QVR_CVAR(vr_body_swim_tilt_time, "0.8", CVAR_ARCHIVE) // seconds the tilt takes to come and to go (0.1 .. 3)
QVR_CVAR(vr_body_swim_tilt_ledge, "64", CVAR_ARCHIVE) // units from a ledge you can climb out of the water at where it starts straightening (upright within a third of it; 0: never)
QVR_CVAR(vr_body_turn_step, "40", CVAR_ARCHIVE)       // degrees the body turns over its planted feet before they step round
QVR_CVAR(vr_body_climb_feet, "1", CVAR_ARCHIVE)       // climbing (a hand on a hold), the feet find footholds (ledges, rungs, the wall) and step between them; 0: they hang
QVR_CVAR(vr_body_climb_feet_reach, "1", CVAR_ARCHIVE) // how far below the hips they look for one, times the default (0.5 .. 1.2)
QVR_CVAR(vr_body_climb_feet_speed, "1", CVAR_ARCHIVE) // how fast a foot steps to a new hold, times the default (a 0.35 s step; 0.3 .. 3)
QVR_CVAR(vr_body_climb_feet_props, "1", CVAR_ARCHIVE) // the footholds also on the physics props' shapes (a climbed crate's top and faces); 0: the level's only
QVR_CVAR(vr_body_state, "1", CVAR_ARCHIVE)            // the body shows the armour worn and, bloodier, the damage taken
QVR_CVAR(vr_body_powerups, "1", CVAR_ARCHIVE)         // and the powerups: quad damage's glow or arcs, pentagram glow, ring translucency, biosuit tint
// Quad Damage on you (vr_view.cpp quadGlow): 0 Quake's electric arcs over the hands and forearms (the look of being
// struck by lightning too), 1 a soft pulsing blue glow round the hands, arms and body and blue light from them, 2 both.
QVR_CVAR(vr_quad_look, "2", CVAR_ARCHIVE)
// The pentagram's red glow and the biosuit's green one on you (vr_view.cpp powerupGlow), like Quad's (0 none: the old
// body tint instead .. 2), and the light they cast; with more than one power-up, the glows take turns.
QVR_CVAR(vr_body_blood, "1.25", CVAR_ARCHIVE)            // the wounded arms and hands drip blood (vr_body_state's wounds; above 1, more drops)
QVR_CVAR(vr_wounds, "1", CVAR_ARCHIVE)                // blood painted on models where they are hit (vr_wounds.cpp)
QVR_CVAR(vr_wounds_burns, "1", CVAR_ARCHIVE)          // burns and char painted on models (explosions, fire, lightning, lava, slime), embers while fresh
QVR_CVAR(vr_wounds_wet, "1", CVAR_ARCHIVE)            // models wet up to where water or slime came, drying (and dripping) in vr_wounds_wet_time
QVR_CVAR(vr_wounds_wet_coat, "1.25", CVAR_ARCHIVE)       // ... the wet look's strength (0 none .. 2): a uniform coat, darker and glossy, on what is wet (your weapons too), fading as it dries
QVR_CVAR(vr_wounds_wet_time, "15", CVAR_ARCHIVE)      // ... seconds a soaked model takes to dry: the coat full for the first quarter, then fading out
QVR_CVAR(vr_wounds_pool, "128", CVAR_ARCHIVE)          // how many models keep their wounds at once (256 KB each; the least seen give theirs up)
QVR_CVAR(vr_wounds_body_res, "1024", CVAR_ARCHIVE) // body-only minimum wound detail; tall arm atlas: 1024 gives 256x1024 (~hand density), 0 opts out
QVR_CVAR(vr_wounds_own_res, "0", CVAR_ARCHIVE)     // your own body's and hands' wound masks: texels on a side, smooth (512, 1024, 2048: 5, 20, 80 MB: per side, and the blood not yours); 0 in the pool, chunky as the monsters'
QVR_CVAR(vr_wounds_bump_burns, "3", CVAR_ARCHIVE)     // ... the relief of their burns and char (crusted, cracked), times the default (0 flat)
QVR_CVAR(vr_wounds_bump_blood, "1.5", CVAR_ARCHIVE)     // ... and of their bleeding wounds (sunk into the skin), times the default (0 flat)
QVR_CVAR(vr_wounds_blood_alpha, "0.8", CVAR_ARCHIVE)   // how opaque painted blood is over the skins (0..1)
QVR_CVAR(vr_wounds_debug, "0", CVAR_NONE)           // 1: print each wound painted; -1: your body's and hands' masks painted and cooled all in one frame (a test's control)
QVR_CVAR(vr_drips, "1", CVAR_ARCHIVE)                // water (and slime) dripping off what was in it once out: you, your hands and weapons, monsters, corpses, gibs, props (vr_drips.cpp; vr_drips_* tuning)
QVR_CVAR(vr_drips_debug, "0", CVAR_NONE)            // 1: print each wet thing coming out of its liquid and drying; 2: each drop too
// Debug > Profiling and Memory > Wound Painting Budget: the wounds' events painted at most this many ms of a frame (a
// burst's: 400 at once, 10 ms), the rest kept for the next frames in their body's frame of reference (vr_wounds.cpp
// paintQueue; dropped with their body) and all painted within vr_wounds_budget_wait seconds; 0 all in their frame, as before.
QVR_CVAR(vr_wounds_budget, "1", CVAR_NONE)
QVR_CVAR(vr_wounds_budget_wait, "0.15", CVAR_NONE)   // ... the longest an event waits (s; questspikes2: 0.04 -> 0.15, a crowd gibbed painted over ~11 frames, not 3: the Quest's worst paint frame 10.5 -> 3.3 ms): what is left then is shared out over the frames left
QVR_CVAR(vr_wounds_splash_budget, "1", CVAR_NONE)   // the splashes of blood onto what lies near (wounds.cpp splashFrame) painted at most this many ms of a frame (after the first), the rest the next frames (each kept alive up to 0.5 s more); 0 all in their frame, as before (questspikes2: a crowd gibbed, 13-17 ms of the Quest's frame)
// Flesh dents (vr_dents.cpp; archive/ROUND22.md, "Flesh dents"): hits push monsters' and corpses' surfaces in, raw flesh inside.
QVR_CVAR(vr_gore_dents, "1", CVAR_ARCHIVE)            // bullets, pellets, nails, blades and blasts dent the bodies they hit
QVR_CVAR(vr_gore_dents_depth, "2.5", CVAR_ARCHIVE)    // how deep the dents push in, times their own (0 flat: the raw flesh only; his config of 2026-10-20, 3 before)
QVR_CVAR(vr_gore_dents_size, "1.25", CVAR_ARCHIVE)       // how wide the dents are, times their own (and as much deeper)
QVR_CVAR(vr_gore_dents_max, "12", CVAR_ARCHIVE)        // dents a body keeps (1..16): past it, the oldest merges into its neighbour
// Gore: bloody hands and washing (vr_wounds.cpp; archive/ROUND21.md, "Gore: bloody hands, washing, dying bodies, blood mist").
QVR_CVAR(vr_gore_hands, "1", CVAR_ARCHIVE)            // grabbing a gib or a head bloodies the hand holding it: how much (0 none)
QVR_CVAR(vr_gore_wash, "1", CVAR_ARCHIVE)             // water washes the blood off your body and hands, where they are under it
QVR_CVAR(vr_gore_wash_time, "1.5", CVAR_ARCHIVE)      // seconds under water to wash the blood off fully
QVR_CVAR(vr_gore_reopen, "1", CVAR_ARCHIVE)           // hurt, your wounds re-open after a wash (healed ones don't; a gib's blood doesn't come back)
QVR_CVAR(vr_gore_reopen_delay, "4", CVAR_ARCHIVE)     // seconds out of the water, clean, before they re-open
QVR_CVAR(vr_gore_reopen_time, "1.5", CVAR_ARCHIVE)    // seconds over which they re-open, one after another (0: all at once)
QVR_CVAR(vr_gore_reopen_fade, "10", CVAR_ARCHIVE)     // seconds each re-opened wound takes to bleed back to its full blood (0: at once)
// Gore: blood on you and your gear (vr_wounds.cpp; archive/ROUND21.md, "Blood on you, your weapons and props").
QVR_CVAR(vr_gore_spatter, "1", CVAR_ARCHIVE)          // blood thrown from hits near you onto your hands, arms, body and what you hold: how much (0 none)
QVR_CVAR(vr_gore_spatter_melee, "1", CVAR_ARCHIVE)    // ... from your blows (fists, blades, props, guns as clubs): times
QVR_CVAR(vr_gore_spatter_saw, "2", CVAR_ARCHIVE)      // ... from a chainsaw's cuts: times
QVR_CVAR(vr_gore_spatter_shots, "1", CVAR_ARCHIVE)    // ... from shots hitting close to you: times
QVR_CVAR(vr_gore_spatter_range, "64", CVAR_ARCHIVE)   // ... a shot's hit this close to your hands or eyes at most (units)
QVR_CVAR(vr_gore_spatter_gibs, "1", CVAR_ARCHIVE)     // gibs flying into you bloody you where they strike: how much (0 none)
QVR_CVAR(vr_gore_gear, "1", CVAR_ARCHIVE)             // the weapons and props you hold take blood: kept dropped and taken again, until water washes it
QVR_CVAR(vr_gore_clean_skins, "1", CVAR_ARCHIVE)      // weapons whose skins have blood painted in (the axe, the swords, the chainsaw) start clean (vr_cleanskins.cpp)
QVR_CVAR(vr_skin_edge_fill, "1", CVAR_ARCHIVE)        // models' skins: a texel a triangle's skin coordinates touch only at an edge takes its inside neighbour's colour (no black slivers of the skin's background with a nearest gl_texturemode; vr_skinedge.cpp)
QVR_CVAR(vr_gore_gear_holstered, "1", CVAR_ARCHIVE)   // ... your holstered weapons too, near enough to the blood (as your body and hands are)
QVR_CVAR(vr_gore_gear_nearby, "1", CVAR_ARCHIVE)      // weapons and props lying about take blood from hits, gibbings and bursts near them: how much (0 none)
QVR_CVAR(vr_gore_gear_drops, "1", CVAR_ARCHIVE)       // what a gibbed monster drops (its gun, its backpack) comes out soaked: how much (0 as anything lying near)
QVR_CVAR(vr_gore_spread, "1", CVAR_ARCHIVE)           // blood over your arms (a little your body and legs) when hurt, holding gibs, as wounds re-open: how much (0 none)
// Gore: blood mist (vr_particles.cpp): large, faint clouds wherever something bleeds (every blood particle effect).
QVR_CVAR(vr_gore_mist, "1", CVAR_ARCHIVE)             // how many clouds a bleed makes (0 none)
QVR_CVAR(vr_gore_mist_size, "1", CVAR_ARCHIVE)        // how big they are (1: about 1.5 m across as they fade)
QVR_CVAR(vr_gore_mist_alpha, "0.06", CVAR_ARCHIVE)    // how opaque they start (0..1)
QVR_CVAR(vr_gore_mist_life, "2.5", CVAR_ARCHIVE)      // seconds they take to fade
QVR_CVAR(vr_gore_mist_grow, "1", CVAR_ARCHIVE)        // how fast they spread as they fade
QVR_CVAR(vr_gore_mist_speed, "1", CVAR_ARCHIVE)       // how fast they drift along the blow and apart
QVR_CVAR(vr_gore_mist_rise, "-2", CVAR_ARCHIVE)       // units/s they rise (negative: sink)
QVR_CVAR(vr_gore_mist_dark, "0.4", CVAR_ARCHIVE)      // how dark their red is (0 bright, 1 nearly black)
QVR_CVAR(vr_gore_mist_near, "0", CVAR_ARCHIVE)        // none made closer to the eyes than this many units (0, the default since 2026-11-10: always made, his note "I would like them to always spawn"; 40 was 1.5 m: no mist from a blow in arm's reach). Drawn near the eyes: vr_particle_near_fade, _near_cull
// Revamped dynamic gore: blood flow propagation, ledge wrapping, branching rivulets, smearing, glossy wet blood sheen, and lingering impact mist haze.
// Off by default on Quest standalone (#ifdef __ANDROID__) so Quest keeps the lightweight legacy gore behavior.
#ifdef __ANDROID__
QVR_CVAR(vr_gore_mist_haze, "0", CVAR_ARCHIVE)        // lingering close-range blood mist haze on explosions, shotgun blasts and gibbing (0 off, 1 default on PC)
QVR_CVAR(vr_gore_flow, "0", CVAR_ARCHIVE)             // dynamic blood pooling, gravity flow down slopes/walls, ledge-wrapping and branching rivulets (vr_bloodflow.cpp)
QVR_CVAR(vr_gore_smear, "0", CVAR_ARCHIVE)            // smearing/dragging blood trails from corpses, gibs, bloody props, feet and sliding hands
QVR_CVAR(vr_gore_relief, "0", CVAR_ARCHIVE)           // blood fills the grooves of the textures' relief first, thin on what stands out, and creeps along them (0 off..2; BloodRelief, vr_bloodflow.cpp)
QVR_CVAR(vr_gore_sheen, "0", CVAR_ARCHIVE)            // wet/glossy specular sheen on blood decals in the world shader
#else
QVR_CVAR(vr_gore_mist_haze, "1", CVAR_ARCHIVE)        // lingering close-range blood mist haze on explosions, shotgun blasts and gibbing (0 off, 1 default on PC)
QVR_CVAR(vr_gore_flow, "1", CVAR_ARCHIVE)             // dynamic blood pooling, gravity flow down slopes/walls, ledge-wrapping and branching rivulets (vr_bloodflow.cpp)
QVR_CVAR(vr_gore_smear, "1", CVAR_ARCHIVE)            // smearing/dragging blood trails from corpses, gibs, bloody props, feet and sliding hands
QVR_CVAR(vr_gore_relief, "1", CVAR_ARCHIVE)           // blood fills the grooves of the textures' relief first, thin on what stands out, and creeps along them (0 off..2; BloodRelief, vr_bloodflow.cpp)
QVR_CVAR(vr_gore_sheen, "1", CVAR_ARCHIVE)            // wet/glossy specular sheen on blood decals in the world shader
#endif
QVR_CVAR(vr_gore_flow_max, "96", CVAR_ARCHIVE)        // max active crawling blood flow fronts (16..256)
QVR_CVAR(vr_gore_flow_branch, "1", CVAR_ARCHIVE)      // branching rate multiplier for blood rivulets flowing down walls and slopes (0..2)
QVR_CVAR(vr_gore_sheen_max, "0.78", CVAR_ARCHIVE)     // fresh wet blood specular sheen intensity (0..2)
QVR_CVAR(vr_gore_sheen_min, "0.28", CVAR_ARCHIVE)     // permanent mild wet sheen on dried/settled blood decals (0..2)
QVR_CVAR(vr_gore_sheen_dry, "45", CVAR_ARCHIVE)       // seconds for fresh live blood sheen to settle from max to min
QVR_CVAR(vr_corpse_dying, "1", CVAR_ARCHIVE)          // a monster dying takes a corpse's damage during its death animation (QC combat.qc: gibbed by it, never killed again)
QVR_CVAR(vr_gear_swim_upright, "1", CVAR_ARCHIVE)     // (swimpouch) swimming (vr_body_swim_tilt), the holsters and pouches stay where your real upright belt and chest are instead of riding the tilted drawn trunk (avatar::gearSwimUntilt; tuned by vr_gear_swim_upright_*); 0: they ride the drawn body, as before
QVR_CVAR(vr_body_anchors, "1", CVAR_ARCHIVE)         // holsters, virtual stock and hand collisions follow the body's lean and crouch
QVR_CVAR(vr_gear_anchor, "0", CVAR_ARCHIVE | QVR_OWN) // Equipment Anchor (GitHub #85): 0 Body, the holsters and pouches ride the drawn body; 1 Headset, they keep their place from the headset (its position and yaw past vr_gear_anchor_deadzone; pitch and roll left out), as in Pavlov (VR only; body::holsterPositions)
QVR_CVAR(vr_debug_climb_feet, "0", CVAR_NONE)         // 1 print each foothold the climbing feet find (climbfoot), 2 also each frame's feet (climbfeet), 3 draw them
QVR_CVAR(vr_body_debug, "0", CVAR_NONE)              // 1 draw the skeleton; 2, 3 also show the body in front of you, facing you or from its left
QVR_CVAR(vr_body_eye_forward, "0.08", CVAR_ARCHIVE)   // metres from the top of the neck to the eyes, forward and up
QVR_CVAR(vr_body_eye_up, "0.08", CVAR_ARCHIVE)
QVR_CVAR(vr_body_crouch_tilt, "20", CVAR_ARCHIVE)    // degrees the back tilts forward in a full crouch
// The crouched pose (vr_avatar.cpp solveTorso, solveArm; vr_body.cpp; archive/ROUND21.md, "Crouched pose"; the author's note
// vrfiringrange_2026-10-09_17-51-39: crouched, the torso hid the ammo pouch and the holsters, his own sits further back,
// the shoulders back): offsets the body takes on top of the standing ones, all of them at a full crouch (the pelvis at
// squatting height), blended by how deep the crouch is: the share is _strength times the depth to the power _curve
// (1: half a crouch, half of them; 2: little until deep; 0.5: most of them early). The holsters and the ammo pouch ride
// the torso and the pelvis as they move, and have their own crouched adjustments on top (vr_*_holster_crouch_*,
// vr_ammo_pouch_crouch_*). 0 everywhere: as before.
QVR_CVAR(vr_body_crouch_pose_strength, "1", CVAR_ARCHIVE) // times the crouched pose's offsets (0: none, 1: as set)
QVR_CVAR(vr_body_crouch_pose_curve, "1", CVAR_ARCHIVE)    // the depth's power (1 linear: half a crouch, half)
QVR_CVAR(vr_body_crouch_preview, "-1", CVAR_NONE)         // Debug: 0..1 the crouch depth the blend takes, standing or not (the pose itself as it is); -1 off
QVR_CVAR(vr_body_crouch_torso_back, "0.2", CVAR_ARCHIVE) // metres the trunk (pelvis, spine, chest: the holsters on it) sits further back (negative: forward),
QVR_CVAR(vr_body_crouch_torso_up, "0", CVAR_ARCHIVE)      // up,
QVR_CVAR(vr_body_crouch_torso_right, "0", CVAR_ARCHIVE)   // and to the right
QVR_CVAR(vr_body_crouch_torso_pitch, "0", CVAR_ARCHIVE)   // degrees the spine and chest lean further forward (negative: back), about the base of the spine,
QVR_CVAR(vr_body_crouch_torso_yaw, "0", CVAR_ARCHIVE)     // turn to the left,
QVR_CVAR(vr_body_crouch_torso_roll, "0", CVAR_ARCHIVE)    // and tip their top to the right
QVR_CVAR(vr_body_crouch_pelvis_back, "0", CVAR_ARCHIVE)   // metres the pelvis alone sits further back (the hips pushed back), on top of the trunk's,
QVR_CVAR(vr_body_crouch_pelvis_up, "0", CVAR_ARCHIVE)     // up,
QVR_CVAR(vr_body_crouch_pelvis_pitch, "0", CVAR_ARCHIVE)  // and degrees it tips forward (negative: back)
QVR_CVAR(vr_body_crouch_shoulders_back, "0.03", CVAR_ARCHIVE) // metres the shoulder joints sit further back (negative: forward),
QVR_CVAR(vr_body_crouch_shoulders_up, "0", CVAR_ARCHIVE)  // up,
QVR_CVAR(vr_body_crouch_shoulders_out, "0.02", CVAR_ARCHIVE) // and out,
QVR_CVAR(vr_body_crouch_shoulders_swing, "0", CVAR_ARCHIVE) // and degrees the collarbones swing back (negative: forward) about the base of the neck,
QVR_CVAR(vr_body_crouch_shoulders_shrug, "0", CVAR_ARCHIVE) // and up (negative: down)
QVR_CVAR(vr_body_crouch_elbow_out, "0", CVAR_ARCHIVE)     // more where the elbows point out (vr_body_elbow_out's units),
QVR_CVAR(vr_body_crouch_elbow_back, "0", CVAR_ARCHIVE)    // and back (vr_body_elbow_back's)
QVR_CVAR(vr_body_crouch_eye_forward, "0", CVAR_ARCHIVE)   // metres more from the top of the neck to the eyes, forward (vr_body_eye_forward's: the neck further back),
QVR_CVAR(vr_body_crouch_eye_up, "0", CVAR_ARCHIVE)        // and up (vr_body_eye_up's: the neck lower)
// Each pair of holsters (and the ammo pouch) crouched: units forward, outwards (the pouch: to the right) and up, in the
// body's facing, and degrees as their Hotspots turn (vr_*_holster_pitch/yaw/roll), all at a full crouch, blended as the
// crouched pose is (vr_body_crouch_pose_*), on top of where the body carries them.
QVR_CVAR(vr_hip_holster_crouch_x, "6", CVAR_ARCHIVE)
QVR_CVAR(vr_hip_holster_crouch_y, "3", CVAR_ARCHIVE)
QVR_CVAR(vr_hip_holster_crouch_roll, "40", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_crouch_x, "2", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_crouch_z, "7", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_crouch_pitch, "29", CVAR_ARCHIVE)
QVR_CVAR(vr_body_torso_back, "0.07", CVAR_ARCHIVE)       // metres the torso sits further behind the neck (negative: in front)
// Which way the torso faces (vr_torso.cpp; archive/ROUND21.md, "Torso direction"): guessed from the head and the hands.
// Body tracking (vr_bodytrack.cpp: XR_FB_body_tracking + XR_META_body_tracking_full_body, Quest 3 through Virtual Desktop)
QVR_CVAR(vr_bodytrack_slime, "0", CVAR_ARCHIVE) // SlimeVR VMC legs on PC: 0 off, 1 calves, 2 thighs and calves
QVR_CVAR(vr_bodytrack_slime_port, "39539", CVAR_ARCHIVE) // loopback UDP input, match SlimeVR VMC output
QVR_CVAR(vr_bodytrack_slime_weight, "1", CVAR_ARCHIVE) // standing pose weight
QVR_CVAR(vr_bodytrack_slime_torso, "0", CVAR_ARCHIVE) // enable only with physical hip and chest sensors
QVR_CVAR(vr_bodytrack_slime_feet, "1", CVAR_ARCHIVE) // foot orientation from VMC
QVR_CVAR(vr_bodytrack_slime_walk, "0", CVAR_ARCHIVE) // tracking retained while walking
QVR_CVAR(vr_bodytrack_slime_smooth, "0.035", CVAR_ARCHIVE) // pose smoothing in seconds
QVR_CVAR(vr_bodytrack_slime_sweep, "0.21", CVAR_ARCHIVE) // low strike ceiling, metres
QVR_CVAR(vr_bodytrack_slime_contacts, "1", CVAR_ARCHIVE) // both tracked soles interact with physics objects
QVR_CVAR(vr_bodytrack_slime_kicks, "0", CVAR_ARCHIVE) // physical attacks from tracked legs
QVR_CVAR(vr_bodytrack_slime_maxspeed, "4", CVAR_ARCHIVE) // speed for maximum kick strength (m/s)
QVR_CVAR(vr_bodytrack_slime_speed, "1.4", CVAR_ARCHIVE) // minimum estimated foot speed in metres per second
QVR_CVAR(vr_bodytrack_slime_stretch, "0.10", CVAR_ARCHIVE) // extra horizontal reach at full leg extension
QVR_CVAR(vr_bodytrack_slime_range, "0.27", CVAR_ARCHIVE) // minimum reach from rest in metres
QVR_CVAR(vr_bodytrack_slime_debug, "0", CVAR_NONE) // log recognized kicks
QVR_CVAR(vr_bodytrack, "1", CVAR_ARCHIVE)             // the runtime's tracked body blended into the guessed one where the headset offers it (0: off, the guesses alone)
QVR_CVAR(vr_bodytrack_arms, "1", CVAR_ARCHIVE)        // the arms' share: the elbows swing to the tracked ones' side (the hands stay on the controllers) (0 .. 1)
QVR_CVAR(vr_bodytrack_arm_fit, "0.25", CVAR_ARCHIVE)     // with it, how far the elbow goes onto the tracked elbow itself, not only to its side: the shoulder turned towards the tracked one, the arm's bones lengthened or shortened to put the elbow there (0: the swivel only, as before; 0 .. 1)
QVR_CVAR(vr_bodytrack_legs_walk, "1", CVAR_ARCHIVE)   // walking, running or in the air the gait drives the legs over the tracked ones (by the walk's amount); standing still the tracked legs show (0: tracked legs always)
QVR_CVAR(vr_bodytrack_auto_restart, "2", CVAR_ARCHIVE) // the first seconds of joints after the tracker starts look broken (the head away from the headset, the feet off the floor, all at one point, never active): it restarts itself (vr_bodytrack_restart), at most this many times a game (0: never)
QVR_CVAR(vr_bodytrack_synth_broken, "0", CVAR_NONE)   // the mock's synthetic body starts broken (its skeleton 0.5 m down) until this many restarts (vr_bodytrack_restart_test)
QVR_CVAR(vr_bodytrack_debug, "0", CVAR_NONE)          // Debug: the tracked skeleton drawn (1 on the body, 2 beside it: 60 cm to the right)
QVR_CVAR(vr_bodytrack_debug_bones, "0", CVAR_NONE)    // which bones vr_bodytrack_debug draws: 0 the tracked (cyan, magenta), 1 our IK's untracked (orange: the avatar ignores the tracking meanwhile), 2 both overlapped, 3 the avatar's bones as posed with the tracking (yellow) over the tracked
QVR_CVAR(vr_bodytrack_synth, "0", CVAR_NONE)          // the mock headset's synthetic tracked body (vr_bodytrack_synth_*): 1 it moves the head as it leans; 2 hung under the head as it is (a played take's: lying down), the head left; 0 none
QVR_CVAR(vr_bodytrack_synth_pitch, "0", CVAR_NONE)    // degrees the synthetic spine tilts forward about the hips
QVR_CVAR(vr_bodytrack_synth_roll, "0", CVAR_NONE)     // degrees it tilts to the right
QVR_CVAR(vr_bodytrack_synth_twist, "0", CVAR_NONE)    // degrees the chest turns left of the hips (the head with it)
QVR_CVAR(vr_bodytrack_synth_crouch, "0", CVAR_NONE)   // metres the hips go down (knees bent)
QVR_CVAR(vr_bodytrack_synth_neck, "0", CVAR_NONE)     // degrees the neck bends forward (the head forward and down, the spine upright)
QVR_CVAR(vr_bodytrack_synth_elbows, "0", CVAR_NONE)   // how far the elbows wing out (0 hanging under the arm, 1 out to the sides)
QVR_CVAR(vr_bodytrack_synth_elbows_up, "0", CVAR_NONE) // and how far they are raised: added to their bend's direction as up (1: up as far as out; negative: down)
QVR_CVAR(vr_bodytrack_synth_hands, "0", CVAR_NONE)    // its hands' joints (the wrists) valid: 0 none, as Virtual Desktop sends with controllers (the forearms' twist joints by the wrists are)
QVR_CVAR(vr_bodytrack_synth_tracked, "0", CVAR_NONE)  // its body's joints flagged tracked (seen): 0 the head only, as Virtual Desktop flags them (the rest valid)
QVR_CVAR(vr_bodytrack_replay, "", CVAR_NONE)          // the mock replays this vr_bodytrack_dump CSV (in the game folder) frame by frame, looping: the head, the controllers and the tracked joints as recorded ("" none)
QVR_CVAR(vr_bodytrack_synth_shoulder_forward, "0.04", CVAR_NONE) // metres its shoulders sit ahead of where its chest puts them
QVR_CVAR(vr_bodytrack_synth_knees, "0", CVAR_NONE)    // degrees the knees turn out (the generated legs)
QVR_CVAR(vr_bodytrack_synth_confidence, "1", CVAR_NONE) // the confidence it reports
QVR_CVAR(vr_bodytrack_synth_active, "1", CVAR_NONE)   // isActive (0: tracking lost)
QVR_CVAR(vr_bodytrack_synth_shoulders, "1.1", CVAR_NONE) // its shoulders' width, times the usual (22% of the eye height; 1.1: Meta's skeleton is not the avatar's)
QVR_CVAR(vr_bodytrack_synth_upper_arm, "1.1", CVAR_NONE) // its upper arms' length, times the usual (17.5% of the eye height)
QVR_CVAR(vr_bodytrack_synth_forearm, "1.1", CVAR_NONE)  // its forearms' length, times the usual (16% of the eye height)
QVR_CVAR(vr_bodytrack_synth_wrist, "8", CVAR_NONE)    // cm its wrists are behind vr_bodytrack_synth_wrist_from's point, along the controller (the controller-to-wrist offset)
QVR_CVAR(vr_bodytrack_synth_wrist_from, "1", CVAR_NONE) // where its wrists are measured from: 1 the controller's grip (where Meta puts them), 0 the avatar's last posed wrists (with _wrist 0, _shoulders, _upper_arm and _forearm 1 and _shoulder_forward 0: a self-check)
QVR_CVAR(vr_body_legs_back, "0.3", CVAR_ARCHIVE)        // metres the feet stand behind the head (negative: in front)
// Body and Equipment (Options; archive/ROUND22.md, "Body and Equipment"). Leg fit: the legs (hip to ankle) lengthened or
// shortened so that, standing at the height the headset sees you stand at (learnt as Leaning Detection learns it), the
// feet reach the floor with the knees straight: a Height (vr_height_calibration) off from your eyes' real height no
// longer leaves the feet hanging in the air or the knees bent (0: the legs as the body's proportions make them, as
// before). Gear fit: the holsters and the pouches placed for the body's size (its eye height and the world's scale) and
// its floor (vr_floor_offset), as they sit on a 1.55 m-eyed body at world scale 1.2 (0: placed from the player's origin
// in Quake's units, as before: low on a tall body). Belt height: metres the belt's gear (the hip holsters, the ammo
// pouch, the grenade pouch, the torch on the belt) sits higher (negative: lower).
QVR_CVAR(vr_body_leg_fit, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_body_gear_fit, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_body_belt_up, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_player_plates, "1", CVAR_ARCHIVE | QVR_PREF)       // the armour you wear drawn as plates on your body, shed as it wears down and put back by pickups (a look alone: damage as ever; QC vr_playerplates.qc, vr_view_body.cpp); 0 off
QVR_CVAR(vr_player_plates_morph_time, "0.6", CVAR_ARCHIVE) // a plate gained comes in over this many seconds, as a gun's other ammo's model does (vr_weapon_morph_time's dissolve; 0 at once)
QVR_CVAR(vr_pp_test, "0", CVAR_NONE)                  // the player's plates' test (Quake/game/vr_playerplates_test.cpp): 1 counts, hits, morphs, damage, helmet; 2 and 3 a save and a level change kept; 5-7 full, half and torso only, for the eyes
QVR_CVAR(vr_body_pauldrons, "1", CVAR_ARCHIVE)        // pauldrons on the body's shoulders, after the Quake ranger's
QVR_CVAR(vr_body_motion, "1", CVAR_ARCHIVE)           // bodylean: the body leans into its movement and curves and its hips move with the stride (vr_avatar_motion.cpp; every body you see; the view never moves); 0 off
QVR_CVAR(vr_body_motion_vr, "0.5", CVAR_ARCHIVE)      // vrbody: Body Lean and Sway in VR: the share of the body's motion (vr_body_motion: the lean, the curve, speeding up and braking, the hips' sway, roll and bob, the walk's trunk turn) a body hung from a headset takes, 0 .. 1; each player's own, sent with his calibration (every copy of his body and the hit shape on it)
QVR_CVAR(vr_body_holster_sway, "0.25", CVAR_ARCHIVE)  // vrbody: Holsters and Pouches Follow the Sway: the share of that (already reduced) motion a headset player's holster and pouch spots move with, 0 .. 1 (the rest stays with the still body under the head; his spots travel as he has them)
QVR_CVAR(vr_body_head_strafe_roll, "1", CVAR_ARCHIVE) // terrainik5: coherent head roll tilt matching strafe/curve camera roll (0 off .. 2)
QVR_CVAR(vr_body_shoulders, "1", CVAR_ARCHIVE)        // the vest's fabric over each shoulder joining the arm to the torso (vr_shoulderjoin.cpp; every body you see); 0 off
QVR_CVAR(vr_body_pauldron_style, "1", CVAR_ARCHIVE)   // 0 the ranger's brown leather, 1 the colour of the armour worn (leather without), 2 steel
QVR_CVAR(vr_body_pauldron_size, "1", CVAR_ARCHIVE)    // their size (scaled with the build too)
QVR_CVAR(vr_body_pauldron_follow, "0.35", CVAR_ARCHIVE) // how much the cap turns with the upper arm (0: with the shoulder; the lames follow the arm)
QVR_CVAR(vr_body_pauldron_forward, "0", CVAR_ARCHIVE) // metres they sit further forward,
QVR_CVAR(vr_body_pauldron_up, "0", CVAR_ARCHIVE)      // up,
QVR_CVAR(vr_body_pauldron_out, "0.005", CVAR_ARCHIVE)     // and out
// Belt lighter. Side -1 follows the opposite hip from the flashlight.
QVR_CVAR(vr_lighter, "1", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_scale, "1.25", CVAR_ARCHIVE | QVR_OWN) // multiples of authored size, in sixteenths
QVR_CVAR(vr_lighter_flame_scale, "1.5", CVAR_ARCHIVE | QVR_OWN) // visual scale only, independent of the case and gameplay reach
QVR_CVAR(vr_lighter_side, "-1", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_forward, "0.0025", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_out, "-0.015", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_up, "0.1275", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_tilt, "-11.5", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_yaw, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_roll, "8.5", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_armor_forward, "0.03", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_grab_range, "1", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_cord, "1", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_hand_x, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_hand_y, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_hand_z, "0.65", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_hand_pitch, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_hand_yaw, "-18", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_hand_roll, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_fingers, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_overlap, "0.45", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_curl_thumb, "0.4", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_curl_index, "0.52", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_curl_middle, "0.78", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_curl_ring, "0.8", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_curl_pinky, "0.93", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_thumb_across, "1", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_bias_thumb, "-0.54", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_bias_index, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_bias_middle, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_bias_ring, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_bias_pinky, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_thumb_x, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_thumb_y, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_thumb_z, "0", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_flick, "1", CVAR_ARCHIVE | QVR_OWN)
QVR_CVAR(vr_lighter_flick_speed, "800", CVAR_ARCHIVE | QVR_OWN)

// The flashlight (vr_flashlight.cpp): stored hanging on the belt, on the left or right hip (vr_flashlight_side) (round 21; on the chest before); trigger at it switches it (a deliberate press: an open, still hand), an empty hand's grip takes it as any holster's would (round 26, "flashgrab": at once, moving or not, or a closed hand arriving; its place, turn and grab zone set in Holster Setup); held near the other hand's gun, B/Y clips it on; held at the head, B/Y clips it on there.
QVR_CVAR(vr_flashlight, "1", CVAR_ARCHIVE)            // 0: no flashlight; 1 Immersive (on the belt: taken, clipped on a gun or the head); 2 Always on Head (patch 1.0.1: worn at the temple on vr_flashlight_side's side, never on the belt; the trigger at it switches it; on when chosen and at a fresh start)
QVR_CVAR(vr_flashlight_shadows, "1", CVAR_ARCHIVE)    // its spot light casts shadows (takes one of vr_shadow_dlights: one tile, not six faces)
QVR_CVAR(vr_flashlight_cord, "1", CVAR_ARCHIVE)      // the retracting cord from the belt clip to the torch while it is off the belt: 0 none, 1 a rusty low-poly iron chain (chunky faceted links, Quake's look; vr_coil.cpp), 2 coiled like an old telephone's
QVR_CVAR(vr_flashlight_beams, "2", CVAR_ARCHIVE) // flashbeam (his item 13): the visible beams, soft cones of light in the air: 0 none, 1 your torch's only, 2 every lit torch's (the other players' too: network play, splitscreen seats)
QVR_CVAR(vr_flashlight_beam_quality, "1", CVAR_ARCHIVE) // how closely the visible beam finds the walls that cut it: 0 low, 1 medium, 2 high (traces a frame, vr_flashlight.cpp)
QVR_CVAR(vr_flashlight_tilt, "-8", CVAR_ARCHIVE)       // degrees the stored lamp (hanging on the belt, lens down) leans its lens out from the body (-90..90),
QVR_CVAR(vr_flashlight_yaw, "0", CVAR_ARCHIVE)         // turns about the upright (the switch round towards its side; mirrored with vr_flashlight_side),
QVR_CVAR(vr_flashlight_roll, "-1.5", CVAR_ARCHIVE)        // and leans its lens out sideways, away from your middle (mirrored likewise; Holster Setup turns all three)
QVR_CVAR(vr_flashlight_forward, "0.0075", CVAR_ARCHIVE)    // metres the belt clip sits further forward,
QVR_CVAR(vr_flashlight_up, "0.2375", CVAR_ARCHIVE)         // up,
QVR_CVAR(vr_flashlight_out, "-0.045", CVAR_ARCHIVE)        // and out (towards its side)
QVR_CVAR(vr_flashlight_armor_forward, "0.03", CVAR_ARCHIVE) // (his, 2026-11-16) metres more forward on the belt while the armour's plates show on your body (they can pass through the torch); 0 off
QVR_CVAR(vr_flashlight_side, "0", CVAR_ARCHIVE | QVR_OWN)       // the hip it hangs on: 0 the left, 1 the right (the place and turn above mirrored)
QVR_CVAR(vr_flashlight_grab_range, "0.65", CVAR_ARCHIVE) // times how far from the torch a hand reaches it (lit, taken; 9 cm from its axis at 1), 0.25..4
QVR_CVAR(vr_flashlight_head_range, "1.5", CVAR_ARCHIVE) // times the head's zone's radius (vr_flashlight_head_zone_radius: clipping it on, taking it off), 0.25..4
QVR_CVAR(vr_flashlight_gun_range, "1", CVAR_ARCHIVE)  // times the gun's zone's radius (vr_flashlight_gun_zone_radius: clipping it on with B/Y or on letting go), 0.25..4
QVR_CVAR(vr_flashlight_auto_head, "1", CVAR_ARCHIVE)  // 1: the held torch let go in the head's zone clips on the head (no B/Y)
QVR_CVAR(vr_flashlight_auto_gun, "1", CVAR_ARCHIVE)   // 1: the held torch let go in the other hand's gun's zone clips on the gun (no B/Y)
// The wrist flick (voice note vrfiringrange 17:28): the torch held in a hand (away from a gun or the head) turns over
// to the other grip, as B/Y does, on a sharp flick of the wrist up or down (vr_flashlight.cpp, flickFlip).
QVR_CVAR(vr_flashlight_flick, "1", CVAR_ARCHIVE)           // 1: a sharp flick of the wrist up or down turns the held torch over (low / overhead grip); 0: B/Y only
QVR_CVAR(vr_flashlight_flick_speed, "750", CVAR_ARCHIVE)   // degrees a second the wrist must turn up or down (about the hand's right) to count (higher: only sharper flicks)
QVR_CVAR(vr_flashlight_flick_debug, "0", CVAR_NONE)        // 1: prints each flick taken or refused (and why); 2: also the held hand's wrist speed every frame
QVR_CVAR(vr_flashlight_clip_time, "0.15", CVAR_ARCHIVE) // seconds the drawn torch eases from where it was onto a gun or the head as it clips on (on at once; 0: jumps), 0..1
// Round 21: the torch's place in the hand, per grip (low: the beam out of the thumb's side; high: overhead, out of the
// little finger's), on top of vr_flashlight_hand_forward/_up: cm forward, towards the palm and up in the hand, degrees
// of pitch, yaw (towards the palm) and roll about the grip's middle; the off hand mirrored.
QVR_CVAR(vr_flashlight_hue, "40", CVAR_ARCHIVE)        // round 21: the beam's hue (degrees; -1: the player's), with
// Round 21, the author's tuning notes: each grip's fingers on the torch, as a weapon's (Weapon Offsets > Fingers on the
// Weapon). _fingers 0 Automatic (they wrap the torch, sinking _overlap into it: 0..1 of a centimetre), 1 Manual (each
// finger at its _curl_*, 0 open to 1 a fist, and the thumb across the palm by _thumb_across, 0..1; no fitting); either
// way the finger tweaks _bias_* (a share of a full curl, negative more open) and the thumb's place _thumb_x/y/z (the
// hand's units, as a weapon's Thumb X/Y/Z). The manual curls default to the automatic grasp's at a full grip (its
// joints' mean stop, the thumb's turn; vr_debug_grasp 2 in the mock, the palm unfitted).
QVR_CVAR(vr_flashlight_low_fingers, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_overlap, "0.6", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_curl_thumb, "0.4", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_curl_index, "0.52", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_curl_middle, "0.78", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_curl_ring, "0.8", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_curl_pinky, "0.93", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_thumb_across, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_bias_thumb, "-0.02", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_bias_index, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_bias_middle, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_bias_ring, "-0.02", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_bias_pinky, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_thumb_x, "0.6", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_thumb_y, "0.15", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_low_thumb_z, "-0.25", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_fingers, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_overlap, "0.3", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_curl_thumb, "0.97", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_curl_index, "0.72", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_curl_middle, "0.6", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_curl_ring, "0.49", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_curl_pinky, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_thumb_across, "0.73", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_bias_thumb, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_bias_index, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_bias_middle, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_bias_ring, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_bias_pinky, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_thumb_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_thumb_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_high_thumb_z, "0", CVAR_ARCHIVE)
// Round 21, the author's tuning notes: the reach zones. The head's: where a held torch's middle clips it on the head (B/Y)
// and a hand takes it off: balls at each temple (3.5 cm over the eyes, 8.5 out, 3 back) and the forehead (7 cm ahead, 6
// up), moved forward, up and out (away from the head: to the side at the temples, ahead at the forehead) by these metres,
// _radius across. Up defaults to 4 cm higher than the first zone (the author: it felt too low). Apart from the
// torch's own place on the head (vr_flashlight_head_forward/_up/_out). The gun's: where a held torch's middle clips it on
// the other hand's gun (B/Y, or let go): a ball round the middle of the torch as it would sit on that gun (its mount:
// vr_flashlight_gun_* and the weapon's own vr_wofs_torch_*; round 21, 2026-10-02: a capsule along the whole gun before),
// moved along the gun, up and out (away from the body) by these metres, _radius across (times vr_flashlight_gun_range).
QVR_CVAR(vr_flashlight_head_zone_forward, "0.07", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_head_zone_up, "0.15", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_head_zone_out, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flashlight_head_zone_radius, "0.125", CVAR_ARCHIVE)
QVR_CVAR(vr_show_flashlight_zones, "0", CVAR_NONE)     // draws those zones (green where the torch or a hand is in one) and the held torch's middle
// Spent shell casings (vr_shells.cpp): the shotgun throws one out as it cycles, the super shotgun two as it is reloaded.
QVR_CVAR(vr_shells, "1", CVAR_ARCHIVE)                // 0: none
// The shotgun's auto pump (vr_autopump.cpp; archive/ROUND21.md, "Shotgun auto pump"): after each shot its fore-end is driven back
// along its guide rods and forward again, and the spent shell leaves as it reaches the back (always: vr_autopump 0, the
// fore-end still and the shell 0.22 s after the shot, retired in round 23).
QVR_CVAR(vr_autopump_time, "0.3", CVAR_ARCHIVE)       // seconds of game time the stroke takes, back and forward (0.1-0.48: done before the shotgun can fire again)
QVR_CVAR(vr_autopump_delay, "0.25", CVAR_ARCHIVE)     // seconds of game time from the shot to the stroke's start (0-0.38: delay and stroke done before the shotgun can fire again)
QVR_CVAR(vr_autopump_sound, "0.5", CVAR_ARCHIVE)      // volume of its two clacks, the slide going back and slamming home (0 off)
QVR_CVAR(vr_autopump_haptics, "1", CVAR_ARCHIVE)      // strength of the light ticks in the hand at the back and home (0 off)
QVR_CVAR(vr_autopump_hold, "-1", CVAR_NONE)           // test: 0..1 holds every shotgun's fore-end at that point of the stroke (0.35-0.45 the back; -1 off)
// Weapon clash (QC vr_ownclash.qc; archive/ROUND23.md, "Weapon clash"): your two held weapons meeting fast enough spark and
// sound by what they are made of (blade on blade sparks and tinks, gun on gun a dull knock). Weapons > Weapon Effects.
QVR_CVAR(vr_clash_melee, "1", CVAR_ARCHIVE)           // your melee weapons clash (swords, axes, the crowbar, a carried club)
QVR_CVAR(vr_clash_ranged, "1", CVAR_ARCHIVE)          // your guns clash (a pair clashes when both of its weapons do)
QVR_CVAR(vr_clash_speed, "1.5", CVAR_ARCHIVE)         // m/s: the least speed the two weapons close on each other at to clash
QVR_CVAR(vr_clash_sparks, "1", CVAR_ARCHIVE)          // the sparks' amount times this (0 none; their own amount by the speed and the materials)
QVR_CVAR(vr_clash_volume, "1", CVAR_ARCHIVE)          // the clash's sound's volume times this (0 none; its own by the speed and the materials)
QVR_CVAR(vr_clash_haptics, "1", CVAR_ARCHIVE)         // the light buzz in both hands times this (0 none)
QVR_CVAR(vr_clash_cooldown, "0.2", CVAR_ARCHIVE)      // seconds after a clash before the pair can clash again
QVR_CVAR(vr_clash_test, "0", CVAR_NONE)               // the QC's tests (Debug > Tests > Weapon Clash; vr_ownclash_test.qc): 1 the rule's cases on laid-out swings, 2 two swords in the mock hands swung together slowly then fast
// Weapon effects (vr_weaponfx.cpp; archive/ROUND21.md, "Weapon effects: recoil, muzzle flash, tracers"): each weapon's own
// settings are Weapon Offsets > Effects (vr_wofs_fx_*: which weapons kick and flash, their tracers' multipliers).
QVR_CVAR(vr_weapon_recoil, "1", CVAR_ARCHIVE | QVR_RULE)          // 0: no programmatic recoil
QVR_CVAR(vr_recoil_amount, "1", CVAR_ARCHIVE)         // every weapon's recoil (its own Kick Back cm and Muzzle Rise degrees) times this (looks only: the aim stays; the old vr_recoil_kick and vr_recoil_rise are in each weapon's own since vr_wofs_version 74)
// A shot of a weapon held in both hands (weaponfx::twoHandRecoil): its recoil's kick back, muzzle rise (and sideways
// turn), return time and haptic punch each times its slider here, times the weapon's own (vr_wofs_fx_2h_kick_NN, ...);
// 1: as one-handed. Until 2026-10-31 one slider for all four (vr_recoil_two_hand, vr_wofs_fx_recoil_2h_NN): an old
// config's value goes to all four (VR_RetiredCvar, weapons::retiredTwoHandLine).
QVR_CVAR(vr_recoil_2h_kick, "0.4", CVAR_ARCHIVE)   // his values of 2026-10-31 (all four were 0.6)
QVR_CVAR(vr_recoil_2h_rise, "0.2", CVAR_ARCHIVE)
QVR_CVAR(vr_recoil_2h_time, "0.725", CVAR_ARCHIVE)
QVR_CVAR(vr_recoil_2h_haptic, "0.7", CVAR_ARCHIVE)
QVR_CVAR(vr_debug_draw_blend, "0", CVAR_NONE)         // debug: 1 each frame of a hand's weapon blend printed (vr_drawblend.cpp; Debug > Tests)
QVR_CVAR(vr_debug_weapon_frame, "-1", CVAR_NONE)       // debug: the held weapons drawn at this frame of their models, whatever the game steps (-1: as it steps them; Debug > Weapons)
QVR_CVAR(vr_debug_screen_where, "0", CVAR_NONE)       // debug: set to 1, the main hand's ammo screen prints where it is on its model once (centre, right, up, a font pixel, in model units: make_screen_housing_<gun>.py; Debug > Reports > Ammo Screen on Model)
QVR_CVAR(vr_debug_screen_cam, "0", CVAR_NONE)         // debug: set to N, the fly camera goes square in front of the main hand's ammo screen glass, N of its font pixels away, once (flatscreen play; shots of every gun's screen; Debug > Reports > Look at Ammo Screen)
QVR_CVAR(vr_debug_screen_offhand, "0", CVAR_NONE)     // debug: 1: vr_debug_screen_where and vr_debug_screen_cam act on the off hand's ammo screen instead of the main hand's (a gun in the left hand: drawn mirrored; Debug > Reports > Off Hand's Ammo Screen)
QVR_CVAR(vr_blender_path, "", CVAR_ARCHIVE)            // vr_edit_in_blender's Blender (its blender.exe); empty: the newest in Program Files/Blender Foundation (vr_blender.cpp)
QVR_CVAR(vr_blender_link, "1", CVAR_NONE)             // developer: 1 the Blender add-on's Show in Game heard: quakevr/blender_request.txt read every half second, only `show <model>` and `reload <model>` run (vr_blender.cpp; Debug > Tests)
QVR_CVAR(vr_model_watch, "1", CVAR_NONE)               // developer: 1 the loaded models' files watched on disk, a changed one read again as vr_model_reload reads it (vr_modelwatch.cpp; Blender's export on save; Debug > Tests)
QVR_CVAR(vr_muzzle_flash, "1", CVAR_ARCHIVE)           // 0: no programmatic muzzle flashes (the models' own stay)
QVR_CVAR(vr_muzzle_flash_enemies, "1", CVAR_ARCHIVE)   // the grunts' and enforcers' guns flash at their muzzles as they fire
QVR_CVAR(vr_muzzle_smoke_enemies, "1", CVAR_ARCHIVE)   // puffs of gun smoke out of an enforcer's rifle's and a grunt's gun's muzzle as they fire (as your guns'; 0 none; NOTES.md vrfiringrange_2026-10-02_01-21-23, grunts _15-52-01)
QVR_CVAR(vr_tracers, "1", CVAR_ARCHIVE)                // bullet tracers for hitscan shots (the shotguns, the burst rifle; a weapon's Tracers may differ)
QVR_CVAR(vr_tracers_enemies, "1", CVAR_ARCHIVE)        // the monsters' hitscan shots (the grunts') too
// Gunfire particles (vr_gunfx.cpp; archive/ROUND23.md, "Punchier gunfire"): per shot, by the weapon's id, yours, the armed
// grunts' and the grunts' and enforcers' guns alike.
QVR_CVAR(vr_gunfx, "1", CVAR_ARCHIVE)                  // 0: none of them (the effects below)
QVR_CVAR(vr_gunfx_sparks, "1", CVAR_ARCHIVE)           // a cone of sparks out of the muzzle (the energy guns: electric arcs)
// The muzzle's sparks and frontal smoke cone, times (1: as tuned; each weapon's own Weapon Offsets > Effects multipliers on top)
QVR_CVAR(vr_gunfx_spark_amount, "1", CVAR_ARCHIVE)     // how many sparks a shot (0-4)
QVR_CVAR(vr_gunfx_spark_size, "0.25", CVAR_ARCHIVE)       // how big (0.25-4)
QVR_CVAR(vr_gunfx_spark_speed, "0.75", CVAR_ARCHIVE)      // how fast they fly (0.25-4: how far)
QVR_CVAR(vr_gunfx_smoke, "1", CVAR_ARCHIVE)            // a cone of smoke billowing forward out of the muzzle with the flash, the flash's glow in it (never the energy guns'); the nail pistol's vents
QVR_CVAR(vr_gunfx_smoke_amount, "0.375", CVAR_ARCHIVE)     // the muzzle cone's puffs a shot (0-4: its thickness)
QVR_CVAR(vr_gunfx_smoke_size, "1.25", CVAR_ARCHIVE)       // its puffs' size and growth (0.25-4)
QVR_CVAR(vr_gunfx_smoke_speed, "1.25", CVAR_ARCHIVE)      // how fast it billows out (0.25-4: the cone's reach)
QVR_CVAR(vr_gunfx_smoke_direction, "1", CVAR_ARCHIVE)  // 1: the forward cone; 0: every way out of the muzzle (0-1)
QVR_CVAR(vr_gunfx_smoke_alpha, "0.6", CVAR_ARCHIVE)      // its opacity at the start (0-3)
QVR_CVAR(vr_gunfx_port, "1", CVAR_ARCHIVE)             // a small quick puff out of a shotgun's ejection port (the super shotgun's open breech)
QVR_CVAR(vr_gunfx_backblast, "1", CVAR_ARCHIVE)        // a rocket launcher's backblast smoke behind it, and dust off the floor under it
QVR_CVAR(vr_gunfx_heat, "1", CVAR_ARCHIVE)             // barrels hot after sustained fire (every gun's, not the flamethrowers' or melee): wisps of smoke off the muzzle, a red-hot glow
// Barrel heat (vr_gunfx.cpp heatShot / heatCool / heatGlow; each weapon's fx_gfx_heat / fx_gfx_cool multipliers):
QVR_CVAR(vr_gunfx_heat_time, "0.75", CVAR_ARCHIVE)        // Heat-Up Time: seconds of sustained fire (at the gun's own rate) to full heat (a single shot: at most 0.35 of it; 0.1-10)
QVR_CVAR(vr_gunfx_cool_time, "3.25", CVAR_ARCHIVE)        // Cool-Down Time: seconds a barrel at full heat takes to cool once you stop (0.1-20)
QVR_CVAR(vr_gunfx_heat_glow, "3", CVAR_ARCHIVE)        // Glow Strength: the hot barrel's metal's glow (vr_hotblade.cpp), times (0 none; 0-3)
QVR_CVAR(vr_gunfx_heat_light, "0.3", CVAR_ARCHIVE)       // Heat Light Strength: the light a glowing barrel casts, following its glow (0 none; 0-3)
// Muzzle wisps (vr_muzzlewisps.cpp): thin soft lines of smoke trailing off your guns' barrels after you stop firing.
QVR_CVAR(vr_gunfx_wisps, "1", CVAR_ARCHIVE)            // 0: none
QVR_CVAR(vr_gunfx_wisp_delay, "0.45", CVAR_ARCHIVE)    // seconds after the last shot they start (0-3)
QVR_CVAR(vr_gunfx_wisp_time, "6", CVAR_ARCHIVE)        // seconds a barrel keeps smoking after that, full (fewer shots: down to 0.4 of it; 0-30)
QVR_CVAR(vr_gunfx_wisp_fade, "3", CVAR_ARCHIVE)      // seconds the smoke let go lasts, rising and fading (0.2-4: the trail's length)
QVR_CVAR(vr_gunfx_wisp_width, "1.5", CVAR_ARCHIVE)     // cm thick at the muzzle (0.05-20)
QVR_CVAR(vr_gunfx_wisp_spread, "3", CVAR_ARCHIVE)      // times thicker (and fainter) when it fades (1-10)
QVR_CVAR(vr_gunfx_wisp_amount, "1", CVAR_ARCHIVE)      // their opacity, times (0-4)
QVR_CVAR(vr_gunfx_wisp_opacity, "1", CVAR_ARCHIVE)     // the most opaque they get (0.02-1: a cap on Wisp Amount's opacity)
QVR_CVAR(vr_gunfx_wisp_rise, "90", CVAR_ARCHIVE)       // cm a second the smoke rises (0-200; vr_gunfx_turbulence curls it)
QVR_CVAR(vr_smoke_blow, "1", CVAR_ARCHIVE)            // 1: blow into the microphone with a smoking muzzle at your mouth: the wisp goes forward and fades faster (the microphone opens only with smoke near your mouth; on by default since 2026-11-13, his call)
QVR_CVAR(vr_gunfx_impacts, "1", CVAR_ARCHIVE)          // bullets' and nails' wall hits by the surface's material (vr_impacts.cpp): dust off stone, sparks off metal, chips off wood
QVR_CVAR(vr_gunfx_ozone, "1", CVAR_ARCHIVE)            // a faint bluish ozone haze where the thunderbolt's beam plays on a surface
QVR_CVAR(vr_gunfx_enemies, "1", CVAR_ARCHIVE)          // the monsters' guns too (the grunts', the enforcers', the armed grunts')
QVR_CVAR(vr_drill_fx, "1", CVAR_ARCHIVE)               // drillfx: the drill grinding a wall: sparks, dust, chips, chunks, smoke and its glow; a carve's burst; its harder shake, the controllers' buzz and the bit heating (vr_drillfx.cpp)
QVR_CVAR(vr_burnfx_glow, "1", CVAR_ARCHIVE)            // drillburn: burning grass and moss alight: how bright the fire glows on the blades and strands as it takes them (0: none, the grass burnt at once)
QVR_CVAR(vr_burnfx_smoke, "2", CVAR_ARCHIVE)           // drillburn: burning grass, moss and cobwebs: how much smoke, times (0 none)
QVR_CVAR(vr_burnfx_smoke_size, "1.6", CVAR_ARCHIVE)    // drillburn: ... how big each puff is, times
QVR_CVAR(vr_drill_pit, "1", CVAR_ARCHIVE)              // drilldecal: the wall wears where the drill's bit is held: a jagged pit that grows and turns until the wall gives (a carved mark: vr_decal_carve); 0: none
QVR_CVAR(vr_drill_hold_time, "1", CVAR_ARCHIVE)        // drillburn: times how long the drill's bit is held on a spot before the wall gives (dirt 0.3 s, wood 0.4, stone 0.5, metal 0.8: vr_drill_hold_*); 0: at once
QVR_CVAR(vr_drill_shake_flat, "1", CVAR_ARCHIVE)       // drillfx: flat play: the view shakes a little while your drill grinds a wall (vr_drill_shake_flat_deg; never in a headset)
QVR_CVAR(vr_debug_gunfx, "0", CVAR_NONE)               // 1: each shot's gunfire particles ("gunfx shot ...", "gunfx port ...") and your barrels' heat ("gunfx heat ..."); 2: also each frame the super shotgun is broken open, its muzzle turned with the barrels ("gunfx ssg open ...")
QVR_CVAR(vr_debug_mic_level, "0", CVAR_NONE)          // 1: the microphone open, its live level floating low in the view against vr_smoke_blow_threshold
QVR_CVAR(vr_test_mic_level, "-1", CVAR_NONE)          // 0 or more: taken for the microphone's level (no microphone opened); below 0: the real one
QVR_CVAR(vr_debug_impacts, "0", CVAR_NONE)             // 1: every particle2 message and QC sound the server sends ("impfx p2 ...", "impfx snd ...": the impact table's output, vr_impacts.cpp)
QVR_CVAR(vr_impact_qc_test, "0", CVAR_NONE)            // the QC runs every hit ladder on every material once (vr_impacts_test.qc; Debug > Tests)
QVR_CVAR(vr_debug_weaponfx, "0", CVAR_NONE)            // 1: each shot's effects ("weaponfx fired/tracer"); 2: and the recoil each frame ("weaponfx recoil"); 3: as 1, and the eyes' view of the next grunt's flash (vr_eyeshot, once); 4: as 1, and the main hand's gun as drawn each frame ("recoiltrack": its body, the recoil)
QVR_CVAR(vr_body_arm_length, "1", CVAR_ARCHIVE)      // arm length, relative to the proportions of vr_height_calibration
QVR_CVAR(vr_body_arm_stretch, "1.5", CVAR_ARCHIVE)    // how far arms may stretch to reach the hands (1: not at all)
// The arms and shoulders (vr_bodycal.hpp, "The arms' settings"): what Body Calibration measured (vr_bodycal_*), and
// the player's tweaks on top (vr_body_tweak_*, the same units, 0: as measured). Uncalibrated, the tweaks go on the
// default body: the model's arms times vr_body_arm_length, its shoulders 0.04 m in front of the chest, rising 25 and
// swinging 20 degrees. Measured: real cm from the shoulder joint to the elbow and from the elbow to the drawn hand's
// wrist (0: not measured). Both set, the arms are calibrated: the shoulders rise from lower down (continuously, as a
// real one does), they reach towards a hand before the arm stretches (vr_body_arm_stretch only makes up what their
// reach can't), and their place (metres from the model's: back, up, out), rise and swing (degrees) are the measured.
QVR_CVAR(vr_bodycal_upper_arm, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_bodycal_forearm, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_bodycal_shoulders_back, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_bodycal_shoulders_up, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_bodycal_shoulders_out, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_bodycal_shoulder_rise, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_bodycal_shoulder_swing, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_body_tweak_upper_arm, "0", CVAR_ARCHIVE)      // cm longer (negative: shorter)
QVR_CVAR(vr_body_tweak_forearm, "0", CVAR_ARCHIVE)        // cm longer
QVR_CVAR(vr_body_tweak_shoulders_back, "0", CVAR_ARCHIVE) // metres further back (negative: forward),
QVR_CVAR(vr_body_tweak_shoulders_up, "0", CVAR_ARCHIVE)   // higher,
QVR_CVAR(vr_body_tweak_shoulders_out, "0", CVAR_ARCHIVE)  // further out (negative: in)
QVR_CVAR(vr_body_tweak_shoulder_rise, "0", CVAR_ARCHIVE)  // degrees more the shoulders rise reaching up,
QVR_CVAR(vr_body_tweak_shoulder_swing, "0", CVAR_ARCHIVE) // and swing forward reaching far forward
// Round 21's settings before the split (absolute: Apply wrote the measurements over them). Not saved: a config's are
// moved to the ones above (bodycal::migrate), and so is one set in the console.
QVR_CVAR(vr_body_upper_arm, "", CVAR_NONE)
QVR_CVAR(vr_body_forearm, "", CVAR_NONE)
QVR_CVAR(vr_body_shoulders_back, "", CVAR_NONE)
QVR_CVAR(vr_body_shoulders_up, "", CVAR_NONE)
QVR_CVAR(vr_body_shoulders_out, "", CVAR_NONE)
QVR_CVAR(vr_body_shoulder_up, "", CVAR_NONE)
QVR_CVAR(vr_body_shoulder_forward, "", CVAR_NONE)
// Seated play (vr_seated.hpp; docs/vr-port/SEATED.md): on with Position: Seated (vr_bodycal_seated, VR Calibration's and
// Body Calibration's first row). The game stands you up: the head, the hands and the tracked body raised by your
// standing eye height (vr_height_calibration) less your seated one, so the body stands on the floor with its legs
// planted (body tracking's legs left out) and the holsters and pouches take their seated layout (vr_*_seated_*).
QVR_CVAR(vr_seated_height, "0", CVAR_ARCHIVE)        // metres: your eyes' height sitting (VR Calibration's seated height step; Set Seated Height Now); 0: not measured, 0.74 of the standing height
QVR_CVAR(vr_seated_stand, "1", CVAR_ARCHIVE)         // seated, the game stands you up (the lift above); 0: your eyes as low in the game as they are
QVR_CVAR(vr_seated_reach, "1", CVAR_ARCHIVE)         // seated, a hand reaching low goes further down, to the game's floor (from a chair, the real floor is too far): under vr_seated_reach_start the lift fades out, gone at vr_seated_reach_floor
QVR_CVAR(vr_seated_reach_start, "0.55", CVAR_ARCHIVE) // ... real metres over your floor the hand starts going down faster (under the seat's edge: the thighs and the hip holsters stay as they are)
QVR_CVAR(vr_seated_reach_floor, "0.1", CVAR_ARCHIVE)  // ... real metres over your floor the hand is as low in the game as it is in the room (the floor in reach)
QVR_CVAR(vr_seated_crouch_depth, "0.5", CVAR_ARCHIVE) // metres vr_crouch_toggle lowers you, seated or standing (eased in and out)
QVR_CVAR(vr_stick_up, "0", CVAR_ARCHIVE)  // vrkick2: the turning stick pushed straight up from the middle, on foot out of the water (its +moveup does nothing there; swimming or flying it is +moveup as ever): 0 nothing, 1 the kick (flicked; the kick is the right stick's click by default, bind RTHUMB vr_kick). (Its 2, the main hand's reload held, the default before, is gone with the VR reload buttons: noreloadbtn; bindings version 5 makes a config's 2 0.)
QVR_CVAR(vr_crouch_button, "1", CVAR_ARCHIVE)  // crouchtut: what runs vr_crouch_toggle, seated or standing: 0 nothing; 1 the turning stick pulled straight down, on foot out of the water and not running fast enough to slide (vr_slide: then it slides; swimming or flying it is +movedown as ever); 2 the left stick's press, 3 the right stick's (the press then does only that and, if bullet time is not on the same stick, never its bound key). Was vr_seated_crouch_button (0 off, 1 left, 2 right: an old config's 1 and 2 become 2 and 3, VR_RetiredCvar)
// The seated layout: each pair of holsters and the ammo pouch moved by these seated (units forward, outwards (the pouch:
// to the right), up, in the body's facing; degrees as their Hotspots turn), on top of the standing (and crouched)
// layout. The grenade pouch's X moves it round the hips as its own X does (from the small of the back, against the
// chair, to the side).
QVR_CVAR(vr_hip_holster_seated_x, "6", CVAR_ARCHIVE)   // onto the thighs, off the chair's sides
QVR_CVAR(vr_hip_holster_seated_y, "1.25", CVAR_ARCHIVE) // (the author's, 2026-10-23: a little out; was -3, in)
QVR_CVAR(vr_hip_holster_seated_z, "3", CVAR_ARCHIVE)
QVR_CVAR(vr_hip_holster_seated_pitch, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_hip_holster_seated_yaw, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_hip_holster_seated_roll, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_upper_holster_seated_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_upper_holster_seated_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_upper_holster_seated_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_upper_holster_seated_pitch, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_upper_holster_seated_yaw, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_upper_holster_seated_roll, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_shoulder_holster_seated_x, "3", CVAR_ARCHIVE) // over the shoulders, off the chair's back
QVR_CVAR(vr_shoulder_holster_seated_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_shoulder_holster_seated_z, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_shoulder_holster_seated_pitch, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_shoulder_holster_seated_yaw, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_shoulder_holster_seated_roll, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_seated_x, "2", CVAR_ARCHIVE)    // up off the lap
QVR_CVAR(vr_ammo_pouch_seated_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_seated_z, "3", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_seated_pitch, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_seated_yaw, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_seated_roll, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_grenade_pouch_seated_x, "6", CVAR_ARCHIVE)  // round the hips from the back (against the chair) to the side
QVR_CVAR(vr_grenade_pouch_seated_y, "-5", CVAR_ARCHIVE) // (to the left: negative)
QVR_CVAR(vr_grenade_pouch_seated_z, "3", CVAR_ARCHIVE)
// Body Calibration's page: taken seated (the height left as it is); the body shown in front with the result (0 not, 1
// facing you, 2 from its left); the settings from before the last Apply ("name value;...", for Undo).
QVR_CVAR(vr_bodycal_seated, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_bodycal_preview, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_bodycal_undo, "", CVAR_ARCHIVE)
// Body Calibration with body tracking (vr_bodycal.cpp, "Body tracking's measurements"): where tracking data comes in
// during the poses, the tracked shoulders' width and the arm bones' lengths are blended into the measurements by
// vr_bodycal_track_weight (0: ours alone, 1: the tracking's; the headset may scale its skeleton to your height, so not
// all of it), the torso, the legs and the controller-to-wrist offset shown beside them.
QVR_CVAR(vr_bodycal_track, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_bodycal_track_weight, "0.5", CVAR_ARCHIVE)
// VR Calibration (vr_setup.hpp), tests: a motion take of raw tracking played (vr_motion_play ... watch noplace) from the
// body step's first frame, the synthetic person doing the poses (TESTING.md, "Body calibration"). Not saved.
QVR_CVAR(vr_setup_test_take, "", CVAR_NONE)
// VR Calibration, tests: 1 prints each step as it starts and, at the summary, the stickman's frames since it first showed
// (hidden ones each printed as they happen; the menu's not counted); 2: every frame. Not saved.
QVR_CVAR(vr_setup_debug, "0", CVAR_NONE)
// Tests: the next confirmation dialog (the menus' M_Confirm: VR Calibration, VR Tutorial, VR Hub, New Game, Reset, Quit
// in the headset; SCR_ModalMessage's) answered by itself half a second after it shows: 1 yes (the action's button, A),
// 0 no (Cancel, B); -1 not (the player answers). Set back to -1 once used (VR_TestModalAnswer).
QVR_CVAR(vr_test_modal_answer, "-1", CVAR_NONE)
QVR_CVAR(vr_body_shoulder_reach, "0.08", CVAR_ARCHIVE) // metres the shoulders may reach out towards a hand past the arm
QVR_CVAR(vr_body_forearm_twist, "0.5", CVAR_ARCHIVE)  // share of the wrist's roll the middle of the forearm follows (none at the elbow, all at the wrist)
QVR_CVAR(vr_body_wrist_limits, "1", CVAR_ARCHIVE)   // the elbow swings round to keep the wrist within a real one's bend and roll, times this (0: never)
QVR_CVAR(vr_body_elbow_lift, "8", CVAR_ARCHIVE)    // that swing keeps the elbow out of the torso, from crossing the chest and from rising over the shoulder across it, times this (0: free)
QVR_CVAR(vr_body_elbow_out, "0.35", CVAR_ARCHIVE)     // elbow direction: down, plus this much outwards,
QVR_CVAR(vr_body_elbow_back, "0.35", CVAR_ARCHIVE)    // this much backwards,
QVR_CVAR(vr_body_elbow_hand, "0.5", CVAR_ARCHIVE)     // and this much away from the back of the hand
// A folded arm (the hand at the face or the chest: aiming down the sights, an axe raised by the face) keeps its elbow
// tucked, down and back by the ribs (behind the chest if the arm folds that far), instead of swinging it out or across
// to ease the wrist: this much (0: as before, 1: fully); the tucked elbow's direction, down plus this much backwards;
// fully tucked with the wrist within the first fraction of the arm's length from the shoulder, not at all past the
// second (vr_avatar.cpp, solveArm).
QVR_CVAR(vr_body_elbow_tuck, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_body_elbow_tuck_back, "0.8", CVAR_ARCHIVE)
QVR_CVAR(vr_body_elbow_tuck_near, "0.6", CVAR_ARCHIVE)
QVR_CVAR(vr_body_elbow_tuck_far, "0.9", CVAR_ARCHIVE)
// (ladderelbow) A test switch: 1 (as shipped) a drawn arm whose shoulder-to-wrist line comes near its elbow's pole (a hand
// going up onto a ladder's rung over the shoulder) keeps its bend's way, turning it at most so fast, instead of swinging
// the elbow round (vr_avatar.cpp, keepBend); 0: as before. Not saved (Debug menu: Elbow Keeps Its Bend).
QVR_CVAR(vr_body_elbow_keep, "1", CVAR_NONE)
// (ladderpose) A test switch: 1 (as shipped) a drawn elbow that would jump round its arm in a frame catches up over
// vr_arm_catchup_time (vr_avatar.cpp, catchUpElbow); 0: as solved. Not saved (Debug menu: Elbow Catches Up).
QVR_CVAR(vr_body_elbow_catchup, "1", CVAR_NONE)
QVR_CVAR(vr_holster_haptics, "2", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_model_lighting, "1", CVAR_ARCHIVE)        // models shaded from the map's lights (0: Quake's fixed direction; 0..1 blends)
QVR_CVAR(vr_model_light_grid_show, "0", CVAR_NONE)     // debug: Show Light Probes: the probes round you as crosses coloured by their light, and the eight the model looked at reads (vr_ambient.cpp, gridShow)
QVR_CVAR(vr_model_light_grid, "1", CVAR_ARCHIVE)      // hidden (no menu row since 2026-11-11; console only, a perf escape): models lit by the baked light from every side (probes over the map: vr_ambient.cpp, "The light grid"; 0: Quake's, the floor under them, and rays of their own for the sides)
QVR_CVAR(vr_model_ambient_dir, "1", CVAR_ARCHIVE)     // models lit by the baked light around them, brighter on the side facing lit walls (vr_ambient.cpp; 0: one brightness all round)
QVR_CVAR(vr_model_ambient_contrast, "1.5", CVAR_ARCHIVE) // how much the sides differ (0: not at all, 1: as the surroundings do)
QVR_CVAR(vr_rim_light, "0.5", CVAR_ARCHIVE)           // a faint light round models' edges, in the light around them, so they stand out from dark backgrounds (vr_envmap.cpp; 0 off .. 1)
QVR_CVAR(vr_rig_plain, "0", CVAR_ARCHIVE)             // your own body, hands, held guns and gear without normal maps, reflections and rim light: the cheap model shader draws them (vr_render.cpp; Standalone 1)
// questspikes3 (his "looking at an enemy or model up close does not tank the framerate"): 1 the world's opaque models
// (monsters, their gear, corpses, gibs, pickups: not your own rig) drawn by the lean form (glprogs.alias_lean;
// vr_render.cpp VR_AliasLeanUse): the skin, its recolour, the painted wounds, fullbrights and glows, the elite marker;
// its own light and ambient cube per pixel, the dynamic lights added flat with Quake's lights (else the plain loop);
// no normal maps, dynamic occlusion, sheen, rim light, reflections or dents' colour (their push stays). A batch with
// skin tone, a stump or a morph keeps its usual form. 2 (a probe): lit at the vertices (QVR_APLAIN_VLIGHT). Needs the
// plain forms (the ES profile; the PC's with vr_gl_pc_forms 1). No preset sets it yet (ROUND26 "questspikes3").
QVR_CVAR(vr_models_lean, "0", CVAR_ARCHIVE)
// questspikes5: the lean form's dynamic lights (your head torch on a monster): 0 per pixel by the plain form's loop (the
// spot's cone and the angle as the plain form lights them: the same picture), 1 added flat on the CPU with Quake's lights
// (questspikes3's: cheaper, but the torch's spot lit the whole model, much brighter).
QVR_CVAR(vr_models_lean_flat, "0", CVAR_ARCHIVE)
// questspikes6: the monsters' armour (the plates, the joints' leather, the beasts' pieces) with its dynamic lights (your
// head torch) added flat on the CPU with Quake's lights, as gibs are (vr_gl_alias_flat): its batches drawn without the
// per-pixel lights' loop (vr_render.cpp goreFlat). Only with Quake's lights and no dynamic occlusion or shadowed lights.
// Not in Standalone: -1.2 / -2.5 / -0.8 ms on the Quest 3 up close, the plates flatter and brighter (ROUND26 questspikes6).
QVR_CVAR(vr_agarmor_flat_lights, "0", CVAR_ARCHIVE)
// questspikes5 (debug, Debug > Profiling and Memory): what the armour costs, by kind, in the opaque pass (a mask): 1 the
// armed humanoids' plates ("<model>#armor") not drawn, 2 the joints' leather ("#bridge") not drawn, 4 the beasts' pieces
// (vrbarmor_*) not drawn, 8 every armour batch drawn by the depth-only program, 16 every other model's batch drawn by it,
// 32 the joints' leather culled as the plates are (one-sided: its laps may show holes), 64 every armour batch drawn a
// second time with all its pixels failing the depth test (its geometry's cost again, nothing shaded).
QVR_CVAR(vr_debug_armour, "0", CVAR_NONE)
QVR_CVAR(vr_weapon_reflections, "1", CVAR_ARCHIVE)    // your weapons' metal reflects the room round you (a small cube map of the world, vr_envmap.cpp; 0 off)
QVR_CVAR(vr_weapon_reflections_strength, "1", CVAR_ARCHIVE)   // how strongly (0..2)
QVR_CVAR(vr_relit_maps, "1", CVAR_ARCHIVE)           // maps re-lit by Misc/quakevr/relight_maps.py, when present (next map)
// Relighting in the game (vr_relight.cpp; Graphics > Relighting): ericw-tools' light on the map you are in, the result in
// <game folder>/relit_custom/, then the map reloaded where you are. The defaults are relight_maps.py's look.
QVR_CVAR(vr_relight_use, "1", CVAR_ARCHIVE)          // maps relit in the game (relit_custom/) over relight_maps.py's (next map; 0: not used)
QVR_CVAR(vr_relight_tool, "", CVAR_ARCHIVE)          // ericw-tools' light.exe ("": the one shipped in quakevr/tools/ericw-tools, ERICW_LIGHT, PATH)
QVR_CVAR(vr_relight_tool_dir, "", CVAR_NONE)         // testing: the folder vr_relight_get_tool downloads ericw-tools into and the only one light.exe is looked for in ("": quakevr/tools/ericw-tools in the user's base dir, then the usual lookup)
QVR_CVAR(vr_relight_tool_url, "", CVAR_NONE)         // testing: where vr_relight_get_tool downloads from, mirrors separated by spaces tried in order ("": the pinned one, Quake VR's support-files release (its ericw-tools fork); any other must serve the same file, its sha256 is checked)
QVR_CVAR(vr_relight_strength, "1.2", CVAR_ARCHIVE)   // all light from textures (lamps, glowing panels, lava), times relight_textures.cfg's strengths (1.2: the author's, 2026-10-06; relight_maps.py's default too)
QVR_CVAR(vr_relight_lamps, "1", CVAR_ARCHIVE)        // ... the lamps and light panels' (fixtures), times that
QVR_CVAR(vr_relight_glows, "1", CVAR_ARCHIVE)        // ... glowing buttons, panels, runes and teleporters', times that
QVR_CVAR(vr_relight_liquids, "0.5", CVAR_ARCHIVE)      // ... lava's and slime's, times that
QVR_CVAR(vr_relight_maplights, "0.6", CVAR_ARCHIVE)    // the map's own lights (as far, this much brighter)
QVR_CVAR(vr_relight_sunlight, "0", CVAR_ARCHIVE)     // the map's sunlight and sky light (maps that have them)
QVR_CVAR(vr_relight_bounce, "1.2", CVAR_ARCHIVE)       // bounced light (light -bounce -bouncescale; 0 none)
QVR_CVAR(vr_relight_ao, "0.5", CVAR_ARCHIVE)         // ambient occlusion in corners (light -dirt -dirtscale; 0 none)
QVR_CVAR(vr_relight_minlight, "64", CVAR_ARCHIVE)     // Ambient Light Level: light added everywhere (on top of the worldspawn's own minlight, not darkened by the AO; 0 the map's own)
QVR_CVAR(vr_relight_quality, "1", CVAR_ARCHIVE)      // shadows' edges: 1 smooth (-extra4, relight_maps.py's), 0 fast (-extra)
QVR_CVAR(vr_relight_bounceextra, "2", CVAR_NONE)     // bounced light traced from N x N of -extra4's 4 x 4 samples per luxel (light -bounceextra, Quake VR's ericw-tools fork: about twice as fast, nearly the same look; given only with bounced light and to a light that knows it; 0: every sample, as stock ericw-tools)
QVR_CVAR(vr_relight_seethrough, "1", CVAR_ARCHIVE)   // id's maps relit with see-through water, slime and teleporters: VisPatch's water-vised visibility put in (vr_relight_vis.cpp; needs its data files, quakevr/tools/vispatch; 0: the map's own, liquids opaque)
QVR_CVAR(vr_relight_vispatch_dir, "", CVAR_NONE)     // testing: the only folder the VisPatch data (id1.vis, hipnotic.vis, rogue.vis) is looked for in ("": tools/vispatch in each game folder, then QUAKEVR_VISPATCH)
QVR_CVAR(vr_relight_reload, "1", CVAR_ARCHIVE)       // a relit map in play reloaded where you are (a save and load; the map restarted where the game can't save; 0: from its next start)
// Many maps at once (vr_relight_batch; Graphics > Relighting, Many Maps).
QVR_CVAR(vr_relight_batch_set, "1", CVAR_ARCHIVE)     // the maps Relight These Maps takes: 0 the map in play, 1 its episode, 2 its game, 3 the Map Library's, 4 every map
QVR_CVAR(vr_relight_batch_episode, "0", CVAR_ARCHIVE) // the episode: 0 the map in play's, 1..4 id's E1..E4 (5: dopa's E5)
QVR_CVAR(vr_relight_batch_game, "0", CVAR_ARCHIVE)    // the game: 0 the map in play's, 1 id1, 2 hipnotic, 3 rogue, 4 dopa, 5 mg1, 6 mg3
QVR_CVAR(vr_relight_batch_force, "0", CVAR_ARCHIVE)   // 1: maps relit with the same settings already (their .relight's hash) relit again; 0 skipped
QVR_CVAR(vr_relight_batch_reload, "0", CVAR_ARCHIVE)  // the map in play, relit in a batch, reloaded: 0 as soon as it is done, 1 at the batch's end
QVR_CVAR(vr_relight_parallel, "0", CVAR_ARCHIVE)      // maps lit side by side (light's threads shared out; 0: 2 from 8 cores, else 1; at most 8)
QVR_CVAR(vr_relight_indicator, "1", CVAR_ARCHIVE)     // while a relighting runs, a line on the wrist gadget (or the flat screen's corner): maps done, percentage, time left
QVR_CVAR(vr_particles, "1", CVAR_ARCHIVE)             // Quake VR's textured particles for the QC's effects (0: Quake's own)
// Rising particles over low-poly fire models (static fires, burning bodies, taken torches).
QVR_CVAR(vr_fire_particles, "1", CVAR_ARCHIVE | QVR_RULE)
// Flames stirred by a hand passing them fast (vr_flamewobble.cpp; Combat > Burning > Fire Particles > Flames in the Air):
// they lean the hand's way, swing back a little and settle; the fire and smoke particles near it are carried along.
QVR_CVAR(vr_flame_wobble, "1", CVAR_ARCHIVE | QVR_RULE)          // 1: on
QVR_CVAR(vr_flame_wobble_strength, "2.5", CVAR_ARCHIVE | QVR_RULE) // how far they lean (0..4; 0 none; his 2.5, 1 before vr_cfg_version 161)
QVR_CVAR(vr_flame_wobble_speed, "1", CVAR_ARCHIVE | QVR_RULE)    // m/s a hand must move at to stir them (slower, nothing)
QVR_CVAR(vr_debug_flame_wobble, "0", CVAR_NONE)       // 1: print each push (the flame, the hand, how near, how fast); 2: also every swinging flame's lean every frame

// Explosion chunks (vr_explosiondebris.cpp): the server's Box3D props (count, speeds, sizes, lives, bounce, max: the
// server's settings), their trail and glow the client's; harmless, bounded.
QVR_CVAR(vr_explosion_particles, "1", CVAR_ARCHIVE) // large fireball sprites per blast, exact count (0..16)
QVR_CVAR(vr_explosion_debris, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_explosion_debris_count, "16", CVAR_ARCHIVE)
QVR_CVAR(vr_explosion_debris_speed_min, "4", CVAR_ARCHIVE) // m/s
QVR_CVAR(vr_explosion_debris_speed_max, "14", CVAR_ARCHIVE)
QVR_CVAR(vr_explosion_debris_up, "2", CVAR_ARCHIVE) // upward bias of the launch direction, 0..2
QVR_CVAR(vr_explosion_debris_size_min, "1.4", CVAR_ARCHIVE) // diameter in Quake units at world scale 1
QVR_CVAR(vr_explosion_debris_size_max, "3.2", CVAR_ARCHIVE)
QVR_CVAR(vr_explosion_debris_life_min, "2", CVAR_ARCHIVE)
QVR_CVAR(vr_explosion_debris_life_max, "4", CVAR_ARCHIVE)
QVR_CVAR(vr_explosion_debris_bounce, "0.45", CVAR_ARCHIVE) // normal speed retained on bounce, 0..1
QVR_CVAR(vr_explosion_debris_max, "96", CVAR_ARCHIVE) // oldest retired first, hard cap 256
QVR_CVAR(vr_explosion_debris_mp_max, "24", CVAR_ARCHIVE) // most at once in multiplayer (server entities: each in sight costs every remote client's datagram about 26 bytes a frame while it lives); -1: as in single player (vr_explosion_debris_max), 0: none
QVR_CVAR(vr_explosion_debris_trail, "1", CVAR_ARCHIVE) // trail density, 0 off
QVR_CVAR(vr_explosion_debris_lights, "8", CVAR_ARCHIVE) // nearest glowing chunks, cap 16 of the shared dlights
// The destructible world, experimental (geomodflag, 2026-12-10; Advanced Settings > World > Destructible World;
// docs/vr-port/DEFORMATION.md): 1 (default): explosions carve the map's walls, floors and ceilings and the destructible chunks
// (the rows below), the map's brushes classified on the job pool at its start, the carve commands work; 0:
// as 1.1 -- no carve, no classification, no carve traffic to remote clients, the carve commands refuse. A saved game's
// craters are restored either way (its pieces are in the save; the world as it was saved).
// 2: Unrestricted (geomodprotect2, 2026-12-11; named Extreme until volname): as 1, and no reinforced core anywhere
// (vr_geomod_protect ignored), doors that need a key and secret doors blown off as the others (vr_geomod.hpp
// extreme). A rule: a remote client replays the host's carves with the host's mode (his own value kept and put back
// as he leaves).
QVR_CVAR(vr_geomod, "1", CVAR_ARCHIVE | QVR_RULE)
// questbugs, Debug: the carved world's groups (a cell's pieces as one entity) left out of the draws, bits, to measure
// what they cost (VR_GroupDrawSkip): 1 the depth pre-pass, 2 those whose box meets no leaf the view's PVS holds, 4 every
// other one, 8 the shading pass; 16 the world's texture arrays off (vr_world_texarrays 0 on a release build); 32 (ES
// profile) the groups in the depth pre-pass as before questbugs (they are left out of it there)
QVR_CVAR(vr_debug_group_draw, "0", CVAR_NONE)
// The carved world's explosions (vr_blastcarve.cpp; DEFORMATION.md "Path 3 stage C"), under vr_geomod: every
// T_RadiusDamage blast next to a wall, floor or ceiling of the map's own (or the destructible chunks) carves a rough
// crater there, its radius from the blast's damage; never in a wall with sky in it, nor on doors, lifts or other brush
// models. 0: none.
QVR_CVAR(vr_geomod_explosions, "1", CVAR_ARCHIVE | QVR_RULE)
// shootlights (vr_shootlights.cpp): the lamps of light-emitting textures (their glowing parts) shot out by bullets,
// nails, blasts, melee blows and thrown props: glass, the lamp dark, its light dimmed by its share and the room
// relit. Advanced Settings > World ("Shootable Lights"). 0: never.
QVR_CVAR(vr_shootlights, "1", CVAR_ARCHIVE | QVR_RULE)
// The craters' size: their radius (a rocket's 120 damage: 40 units) times this.
QVR_CVAR(vr_geomod_explosion_scale, "1", CVAR_ARCHIVE | QVR_RULE)
// How broken a crater's edge is: 0 a smooth faceted bowl, 1 rough rock (its facets pushed in and out, a few cut deeper).
QVR_CVAR(vr_geomod_roughness, "0.6", CVAR_ARCHIVE | QVR_RULE)
// Rubble thrown out of a crater (vr_rubble.cpp): chunks with the carved wall's own texture that bounce, settle and
// fade, and a puff of dust. 0: none.
QVR_CVAR(vr_geomod_rubble, "1", CVAR_ARCHIVE | QVR_OWN)
// How much rubble: the chunks a crater throws (about a third of its radius) times this.
QVR_CVAR(vr_geomod_rubble_amount, "1", CVAR_ARCHIVE | QVR_OWN)
// geomoddoors (vr_geomoddoors.cpp), under vr_geomod: an unlocked door (no key, not a secret door) hit hard enough by a
// blast, or whose frame was mostly carved away, comes off its hinges as a physics body; its targets fire as if opened.
// 0: doors are never blown off. (vr_geomod 2, Unrestricted: keyed and secret doors too.)
QVR_CVAR(vr_geomod_doors, "1", CVAR_ARCHIVE | QVR_RULE)
// doorgrab (vr_geomoddoors.hpp): how heavy a broken door's pieces are, times this. At 1 a wooden piece the size of
// a small crate weighs what the crate does (40 kg), a piece by its volume, metal 2x and stone 2.5x of wood. Live:
// the pieces lying about weigh by it at once (Box3D's bodies made again). The host's (a rule).
QVR_CVAR(vr_geomod_door_weight, "1", CVAR_ARCHIVE | QVR_RULE)
// geomodinsides (vr_geomod.hpp, "The walls' insides"): a crater's own faces show the wall's inside by its material --
// torn steel plates, splintered timber, broken stone or brick, concrete aggregate (quakevr/data/geomod_insides.txt).
// 0: they take the wall's own texture, as before.
QVR_CVAR(vr_geomod_insides, "1", CVAR_ARCHIVE | QVR_RULE) // (rules: a remote client replays the host's carves)
// textweaks (vr_textweaks.hpp): each map texture's brightness, contrast, saturation and relief strength, in this file
// under quakevr/ (the Texture Tweaks window, vr_texstudio; tests use their own).
QVR_CVAR(vr_textweaks_file, "data/texture_tweaks.txt", CVAR_NONE)
// texmarksmat (vr_geomodtex.hpp): each texture's destruction marks -- its material and its crater size, resistance,
// rubble and door weight multipliers -- in this file under quakevr/ (the Texture Tweaks window, vr_texstudio; tests use their own).
QVR_CVAR(vr_geomod_tex_file, "data/geomod_textures.txt", CVAR_NONE)
// Protected progression (geomodprotect; vr_geomod.hpp "Protected progression"): around key doors, secret doors, lifts'
// and trains' ways, buttons and the episode/boss gates (each box grown by the radius), the map's walls carve only to the
// depth under their own surface; past it a reinforced steel core no blast cuts. 0 (or vr_geomod 2, Unrestricted): every
// wall carves as anywhere else. (geomodprotect2: a door's, button's or gate's zone reaches only
// vr_geomod_protect_across through its own wall: the radius runs along it, its frame.)
QVR_CVAR(vr_geomod_protect, "1", CVAR_ARCHIVE | QVR_RULE) // (rules: a remote client replays the host's carves with the host's zones)
QVR_CVAR(vr_geomod_protect_radius, "80", CVAR_ARCHIVE | QVR_RULE) // units round each element's box (a metre is ~40)
QVR_CVAR(vr_geomod_protect_depth, "12", CVAR_ARCHIVE | QVR_RULE)  // the surface layer a blast can strip there, in units
// geomodkinds (vr_blastkinds.hpp; World > Destructible World > Explosion Strength): each kind of explosion's crater
// radius times this (on top of Crater Size; the radius from the blast's damage: a rocket's 120, 40 units). 0: that
// kind carves nothing. The ogre's and the vore's 40-damage blasts start at 1.5 so they carve at all (16 units the least).
QVR_CVAR(vr_blastkind_rocket, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastkind_grenade, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastkind_plasma, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastkind_enemy_rocket, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastkind_ogre_grenade, "2.75", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastkind_vore, "1.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastkind_barrel, "2.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastkind_ad_rocket, "1", CVAR_ARCHIVE | QVR_RULE) // AD support
QVR_CVAR(vr_blastkind_ad_grenade, "1", CVAR_ARCHIVE | QVR_RULE) // AD support
QVR_CVAR(vr_blastkind_ad_plasma, "3", CVAR_ARCHIVE | QVR_RULE) // AD support
QVR_CVAR(vr_blastkind_ad_other, "1", CVAR_ARCHIVE | QVR_RULE) // AD support
QVR_CVAR(vr_blastkind_other, "1", CVAR_ARCHIVE | QVR_RULE)
// geomodkinds (World > Destructible World > Materials): the wall's material, read off its texture's name
// (vr_blastkinds.cpp materialPatterns), times the crater's radius: metal walls give less, dirt more. A texture no
// pattern names: 1x. 0 (vr_blastmat): every wall alike.
QVR_CVAR(vr_blastmat, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastmat_metal, "0.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastmat_stone, "0.8", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastmat_brick, "0.9", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastmat_rock, "0.7", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastmat_wood, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_blastmat_dirt, "1.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_rig_lights_world, "1", CVAR_ARCHIVE) // (C4v, QUEST_OPTIMISATIONS.md 6zb; a cvar: the Quest preset sets it) 1: the rig's small lights (the guns' screen lights, the wrist gadget's two) light the walls as well as the hands and gear. 0 (the Quest preset's choice; his look call, so 1 there for now): they light the player's own models only, the world's shader skipping them (under the ES profile's plain lights' loop: vr_gl_lights_plain, QVR_LITE_RIGNOWORLD) and the world's unlit test ignoring them (vr_gl_world_unlit). No effect elsewhere (the PC's shaders).
// Debug > Profiling and Memory > Fast Lit Textures' Walk (Quest): (questperf) 1: R_WorldLitTextures' answer kept and
// given again while the view's PVS and the lights' spheres are the same (the second eye; lights that stay put), else
// worked out from a grid of the leaves round each light (the same answer: the hub 0.87 -> 0.08 ms CPU on the PC);
// 0 every leaf walked for each view, as C4w (the A/B).
QVR_CVAR(vr_gl_world_lit_reuse, "1", CVAR_NONE)
// Debug > Profiling and Memory > Dynamic Lights in the Lightmap (Quest): (C5b, QUEST_OPTIMISATIONS.md 6zm) 1: under the ES
// profile the dynamic lights are added into the lightmap's texels on the CPU once a frame (Quake's own way, the
// lightmap's 16-unit grid) and the world is drawn without the lights' loop; 0 (default): the loop, per pixel. The
// models and particles take the lights per pixel either way. No effect on the PC's shaders (no unlit world form).
QVR_CVAR(vr_gl_world_dlmap, "0", CVAR_ARCHIVE) // saved (C5j): the Quest preset sets 1, kept across starts
// Debug > Profiling and Memory > Quake-Style Dynamic Lights (Quest): (C5g, QUEST_OPTIMISATIONS.md 6zr) 1: under the ES profile
// both of Quake's ways at once: the world's dynamic lights summed into a light texture once a frame (as
// vr_gl_world_dlmap 1) and your body's added to its light on the CPU (as vr_gl_alias_body 2), each light as the
// per-pixel loop gives it; 0 (default): as those two say (qvr::dlightmap::quakeLights). No effect on the PC's shaders.
QVR_CVAR(vr_gl_quake_dlights, "0", CVAR_ARCHIVE)
// Debug > Profiling and Memory > Coalesce Lightmap Uploads (Quest): (dlcoalesce) with the batched uploads, the frame's
// rectangles joined further, any two of them (not only neighbours) while the joined one adds at most this many texels
// nobody wrote (what one glTexSubImage2D call would cost in texels); the texels sent are the atlas copy's, so the
// picture is the same. 0 (default): the rectangles as questopt5-7 left them. Off: on the Quest the uploads' time grows
// with the texels, not only the calls (1024/4096/16384 vs 0: hub, ad_sepulcher, fight48 no faster, frame CPU no
// lighter; ROUND26 "dlcoalesce"), and on the PC every call is cheap already. Kept for an A/B on a release build.
QVR_CVAR(vr_gl_world_dlmap_coalesce, "0", CVAR_NONE)
// questdefaults (his call 2026-12-07: "flickering at 36hz is acceptable"): with Dynamic Lights in the Lightmap, built
// at most this many times a second (the steps of vr_torch_flicker_rate's clock), the light held between while the same
// number of lights shine (one lit or gone: built at once). 0: every frame. 36 on the Quest standalone (the hub's torches
// and the hands' small lights made it build every frame: 0.65-0.8 ms), none on a PC (no lightmap lights there).
#ifdef __ANDROID__
#define QVR_GL_WORLD_DLMAP_RATE_DEFAULT "36"
#else
#define QVR_GL_WORLD_DLMAP_RATE_DEFAULT "0"
#endif
QVR_CVAR(vr_gl_world_dlmap_rate, QVR_GL_WORLD_DLMAP_RATE_DEFAULT, CVAR_ARCHIVE)
#undef QVR_GL_WORLD_DLMAP_RATE_DEFAULT
QVR_CVAR(vr_gl_world_dlmap_reach, "1", CVAR_NONE) // (questopt) a surface's lights whose sphere misses its texels' box are left out of its sums (they add nothing: exact); 0 every light collectWorld paired with it summed, as before
QVR_CVAR(vr_explosion_debris_light_radius, "48", CVAR_ARCHIVE) // units at world scale 1

QVR_CVAR(vr_particle_mult, "1", CVAR_ARCHIVE)         // how many of them
QVR_CVAR(vr_particle_seed, "0", CVAR_NONE)            // tests: the particles' random numbers restarted from this seed at each map (0: random)
QVR_CVAR(vr_particle_light, "1", CVAR_ARCHIVE)        // lit particles: blood, smoke, dust, chips and water take the place's light (the lightmap and dynamic lights: dark in the dark, lit by your flashlight); fire, sparks, glows and explosions stay bright (0: all as bright as their colours)
QVR_CVAR(vr_soft_particles, "1", CVAR_ARCHIVE)        // soft particles: smoke, fire, blood and explosion sprites fade out where they meet walls and floors instead of cutting hard lines (0 off)
QVR_CVAR(vr_soft_particles_scale, "1", CVAR_ARCHIVE)  // how close to the scene they fade, times each kind's own distance (sparks 1.5 units, smoke and fire half their size, at most 32)
QVR_CVAR(vr_particle_halfres, "1", CVAR_ARCHIVE)      // with many large particles in view (smoke, fire and blood near you, over a screen and a half of them), all of them drawn at half resolution and blended in: a quarter of their cost on the GPU, a little softer (0: always at full resolution)
QVR_CVAR(vr_particle_halfres_pixels, "0", CVAR_NONE)  // tests: only those this many pixels or more from middle to edge at half resolution, the others over them at full (0: all of them, in their order)
QVR_CVAR(vr_particle_halfres_upsample, "1", CVAR_ARCHIVE) // particles at half resolution are always blended in by the scene's depth (each pixel takes the half-size texels at its own distance: no gaps or halos round edges in front of smoke; filtered only with an MSAA scene); 2: the pixels that took texels by distance shown in green (Debug)
QVR_CVAR(vr_particle_halfres_force, "0", CVAR_NONE) // tests: particles at half resolution (when allowed: vr_particle_halfres, vr_particle_retro_halfres) in every frame with some in view, however few (0: from a view and a half of them)
QVR_CVAR(vr_particle_threads, "1", CVAR_NONE) // the particles' motion and records split between the game's threads from 12288 particles (vr_particles.cpp splitNow; the same results); 0: the main thread alone
QVR_CVAR(vr_particle_trim, "0", CVAR_ARCHIVE) // opt-in conservative transparent-margin geometry; 0: full quads
QVR_CVAR(vr_particle_near_fade, "0", CVAR_ARCHIVE) // cm from the eye at which particles start fading out (to nothing at vr_particle_near_cull; 0: no fade)
QVR_CVAR(vr_particle_near_cull, "0", CVAR_ARCHIVE) // cm: particles nearer the eye than this are not drawn (0: all drawn)
QVR_CVAR(vr_blood_tally, "0", CVAR_COUNTER)        // diagnostics (written by the game): blood particles made so far, every emitter's (impact blood, mist, trails, the gore's drips, specks, droplets), written once a frame; vr_flatblood_test reads it
QVR_CVAR(vr_blood_tally_drawn, "0", CVAR_COUNTER)  // diagnostics (written by the game): of those, the ones made where the view draws them (ahead of the eye past vr_nearclip, not inside vr_particle_near_cull)
QVR_CVAR(vr_particle_max_screen, "0.15", CVAR_ARCHIVE) // the largest a particle is drawn, as a fraction of the view's height across: a larger one shrunk round its centre (0: no cap)
QVR_CVAR(vr_debug_particle_waste, "0", CVAR_NONE) // debug: count the particles' shaded fragments that show nothing (vr_particle_waste_report); slows the draw
QVR_CVAR(vr_debug_particle_waste_alpha, "0.02", CVAR_NONE) // debug: a fragment fainter than this (its largest premultiplied channel) counts as nearly transparent
QVR_CVAR(vr_debug_particle_waste_big, "0.05", CVAR_NONE) // debug: a particle whose quad covers this fraction of the view or more is counted as big
QVR_CVAR(vr_particle_saturate, "1", CVAR_ARCHIVE) // particles composited in reverse order ("under") into a target of their own, the pixels already opaque skipped by the earlier ones, then blended over the scene: the same image, less fill (0: each blended into the scene in turn)
QVR_CVAR(vr_particle_saturate_batches, "8", CVAR_NONE) // tests: front-to-back batches (opaque pixels marked between them)
QVR_CVAR(vr_particle_saturate_cover, "10", CVAR_NONE) // tests: from how many views of particles (their squares clipped to the screen, not what the scene hides) they are composited in reverse order (0: always)
QVR_CVAR(vr_particle_saturate_growth, "1", CVAR_NONE) // tests: each batch this many times the one before (1: all the same size)
QVR_CVAR(vr_particle_saturate_opacity, "0.999", CVAR_NONE) // tests: a pixel this opaque skips the particles behind it (1: none skipped)
QVR_CVAR(vr_particle_retro_halfres, "1", CVAR_ARCHIVE) // half resolution for heavy retro particles (blended in by depth: vr_particle_halfres_upsample); softer edges; 0: always full size
QVR_CVAR(vr_particle_retro_min_blocks, "6", CVAR_ARCHIVE) // retro particles (vr_retro_particles): at least this many blocks across a particle's texture, whatever its size in the world (0: the world-unit grid alone: a drop smaller than a block is one flat square, big near the eye)
QVR_CVAR(vr_particle_retro_halfres_pixels, "0", CVAR_ARCHIVE) // minimum projected half-size for the retro half-resolution pass; smaller particles stay crisp but draw over the larger ones (0: all, in their order)
QVR_CVAR(vr_blob_shadows, "2", CVAR_ARCHIVE)          // blob shadows (dark discs under things): 0 off, 1 always, 2 only without real shadows
QVR_CVAR(vr_player_shadows, "3", CVAR_ARCHIVE)
QVR_CVAR(vr_entity_shadows, "1", CVAR_ARCHIVE)        // blob shadows under monsters and items
// Dynamic ambient occlusion (vr_ao.cpp): what moves darkens the baked light round it.
QVR_CVAR(vr_ao_dynamic, "1.5", CVAR_ARCHIVE)            // ellipsoids round monsters, items, gibs and your body: strength (0 off .. 2)
QVR_CVAR(vr_ao_jobs, "1", CVAR_NONE)                    // the frame's occluder candidates gathered on the job threads (each visible model's shape; the hooks that write as they go, your body, armour, reacting, brains, flames, on the main thread after; the same occluders, vr_ao_hash); 0 all on the main thread (before)
QVR_CVAR(vr_alias_jobs, "0", CVAR_NONE)                 // aliaspool: parts of the alias models' set-up (light direction, light grid reading; aliaspool2: the transform, its frame and move lerps and matrix) run ahead on the job threads, taken where the same (vr_alias_rows_hash equal); 2 also worked out on the main thread and compared; 0 all on the main thread (before)
QVR_CVAR(vr_ao_dynamic_range, "4", CVAR_ARCHIVE)    // how far their darkening reaches, in their radii (1.25 .. 5)
QVR_CVAR(vr_ao_brush, "1", CVAR_ARCHIVE)              // boxes round doors, lifts, platforms and the item boxes: strength (0 off .. 2)
QVR_CVAR(vr_ao_models, "1.5", CVAR_ARCHIVE)             // models' own occlusion, baked per vertex as they load (armpits, under guns): strength (0 off .. 2)
QVR_CVAR(vr_ao_cache, "1", CVAR_NONE)                 // models' own occlusion bakes kept on disk (cache/ao: the same bytes; a second session's loads bake nothing); 0 baked every time; 2 baked and compared with the file (vr_ao_cache_info)
QVR_CVAR(vr_water_splash, "1", CVAR_ARCHIVE)          // splashes (drops, foam, rings) where shots, things, you and your hands hit water, slime and lava: 0 off .. 2 more
QVR_CVAR(vr_water_splash_size, "1", CVAR_ARCHIVE)     // ... how big their drops, spray, foam and rings are (times)
QVR_CVAR(vr_water_splash_ring_speed, "1", CVAR_ARCHIVE) // ... how fast their rings spread, times the ripples' speed (1: riding the ripples' crest)
QVR_CVAR(vr_water_splash_ring_size, "1", CVAR_ARCHIVE) // ... how big the rings start and how long they last (0: none)
QVR_CVAR(vr_water_sounds, "1", CVAR_ARCHIVE)          // volume of the water sounds: splashes, shots into water, wading, swimming strokes, hands slapping (0 off)
// Real-time shadows and per-pixel dynamic lights (vr_lighting.cpp, docs/vr-port/LIGHTING.md).
QVR_CVAR(vr_graphics_preset, "-1", CVAR_NONE)          // set 0 off .. 4 ultra to apply a preset to the settings below
QVR_CVAR(vr_gameplay_preset, "-1", CVAR_NONE)          // set 0 Classic, 1 Light, 2 Unleashed (the defaults), 3 My Settings to apply the Gameplay preset (vr_gameplaypresets.cpp; docs/vr-port/GAMEPLAY_PRESET.md); back to -1 after
QVR_CVAR(vr_classic_quake, "0", CVAR_NONE)             // 1: Classic Quake (Graphics Off, Gore Minimal, Gameplay Classic); 0: the three presets' My Settings back; shows 1 while the settings match it (vr_gameplaypresets.cpp)
QVR_CVAR(vr_shadow_dlights, "8", CVAR_ARCHIVE)         // dynamic lights (explosions, rockets) casting shadows, the most important first (0 off)
QVR_CVAR(vr_shadow_dlight_size, "1024", CVAR_ARCHIVE)   // their largest face size, texels (smaller farther away)
QVR_CVAR(vr_shadow_muzzleflash, "1", CVAR_ARCHIVE)     // your own muzzle flashes cast shadows too (brief, and costly)
QVR_CVAR(vr_shadow_maplights, "4", CVAR_ARCHIVE)       // map lights near you casting the shadows of monsters and you (0 off)
QVR_CVAR(vr_shadow_maplight_size, "1024", CVAR_ARCHIVE) // their face size, texels
QVR_CVAR(vr_shadow_maplight_strength, "0.9", CVAR_ARCHIVE) // how much of their light those shadows take away
QVR_CVAR(vr_shadow_maplight_models, "1", CVAR_ARCHIVE)     // ... also on models (crates, monsters, items: their own light; 0 the world only)
QVR_CVAR(vr_shadow_self, "2", CVAR_ARCHIVE)            // your shadow from map lights and dynamic lights (the flashlight): 0 none, 1 your body, 2 body, hands, guns
QVR_CVAR(vr_shadow_filter, "3", CVAR_ARCHIVE)          // shadow edge softening: 0 hard (1 tap), 1 (4 taps), 2 (9), 3 (16)
QVR_CVAR(vr_shadow_bias, "1", CVAR_ARCHIVE)            // shadow acne vs. light leaking under objects
QVR_CVAR(vr_shadow_distance, "3072", CVAR_ARCHIVE)     // lights farther than this from you cast no shadows
QVR_CVAR(vr_shadow_atlas, "8192", CVAR_ARCHIVE)        // shadow map atlas size (2048, 4096, 8192): 8192 holds 8 lights' full-size (1024) tiles
QVR_CVAR(vr_shadow_atlas_grow, "1", CVAR_ARCHIVE)   // the shadow atlases start small (64 MB, one row of map light slots) and grow as the map's lights need them, until the next map; 0: their full size at once (352 MB at the defaults)
QVR_CVAR(vr_shadow_stats, "0", CVAR_NONE)            // print what is shadowed and the GPU time, once a second; 2: also each frame, every shadowed light and its shadow's strength
QVR_CVAR(vr_shadow_layered, "1", CVAR_NONE)            // shadow casters drawn once per light into all the faces they reach (needs GL_ARB_shader_viewport_layer_array or the AMD/NV one, else 0), 0 once per face (Debug > Profiling; vr_shadow_layered_check)
// Retro lighting (vr_retrolight.cpp, vr_retrolight.h; Graphics > Retro Lighting; archive/ROUND21.md "Retro lighting"): Quake's coarse light, fixed to the surfaces (no swimming in VR)
QVR_CVAR(vr_retrolight, "1", CVAR_ARCHIVE)                  // the switch for all of it
QVR_CVAR(vr_retrolight_spacing, "1", CVAR_ARCHIVE)          // the light levels' spacing: 0 even in light (Quake's colormap: the shade crushed to black at few levels), 1 even in brightness
QVR_CVAR(vr_retrolight_edge_soft, "1", CVAR_ARCHIVE)        // the blocks' edges (lightmap, dynamic lights, shadows), pixels wide (0: nearest, crawls)
QVR_CVAR(vr_retrolight_world, "1", CVAR_ARCHIVE)            // the world and brush models
QVR_CVAR(vr_retrolight_world_steps, "16", CVAR_ARCHIVE)     // the baked light's levels a unit of the lightmap (0 smooth; 64: Quake's software renderer's)
QVR_CVAR(vr_retrolight_world_soft, "0", CVAR_ARCHIVE)       // the levels' edges blurred over this share of a level (0 hard, anti-aliased; 1 smooth steps)
QVR_CVAR(vr_retrolight_world_dither, "0.5", CVAR_ARCHIVE)     // an ordered dither between the levels, fixed to the texels (0 none, 1 full)
QVR_CVAR(vr_retrolight_world_dither_size, "1", CVAR_ARCHIVE) // its cells, in Quake texels (1, 2, 4)
QVR_CVAR(vr_retrolight_world_lightmap, "1", CVAR_ARCHIVE)   // the lightmap read on its blocky grid
QVR_CVAR(vr_retrolight_world_luxel, "1", CVAR_ARCHIVE)     // ... its blocks, in Quake texels (16: a luxel, GL nearest's blocks; 1: each texel lit, as the software renderer)
QVR_CVAR(vr_retrolight_world_dyn_steps, "16", CVAR_ARCHIVE)  // dynamic lights' levels a unit (0 smooth)
QVR_CVAR(vr_retrolight_world_dyn_block, "1", CVAR_ARCHIVE)  // dynamic lights found on a grid of blocks this many texels (0: per pixel; 1, 2, 4, 8, 16)
QVR_CVAR(vr_retrolight_models, "1", CVAR_ARCHIVE)           // models (monsters, items, weapons, your body)
QVR_CVAR(vr_retrolight_model_steps, "16", CVAR_ARCHIVE)     // their own light's levels (as the world's: a unit, the lightmap's)
QVR_CVAR(vr_retrolight_model_soft, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_retrolight_model_dither, "0.25", CVAR_ARCHIVE)
QVR_CVAR(vr_retrolight_model_dither_size, "1", CVAR_ARCHIVE) // skin texels
QVR_CVAR(vr_retrolight_model_dyn_steps, "8", CVAR_ARCHIVE)
QVR_CVAR(vr_retrolight_model_dyn_block, "0", CVAR_ARCHIVE)  // skin texels (0: per pixel)
QVR_CVAR(vr_retrolight_shadow_filter, "1", CVAR_ARCHIVE)    // shadows' edges: 0 as Graphics > Shadows, 1 hard (one tap), 2 blocky (the shadow map's texels)
QVR_CVAR(vr_retrolight_shadow_steps, "0", CVAR_ARCHIVE)     // shadows' darkness in levels (0 smooth, 1 lit or not, 2..)
QVR_CVAR(vr_retrolight_shadow_block, "0.5", CVAR_ARCHIVE)     // shadows looked up on a grid of blocks this many texels (0: per pixel; 0.25, 0.5, 1, 2, 4, 8, 16)
QVR_CVAR(vr_retrolight_shadow_soft, "0", CVAR_ARCHIVE)      // their levels' edges blurred over this share of a level
QVR_CVAR(vr_profile, "0", CVAR_NONE)                   // profiler (vr_profile.cpp): 1 time the frame's scopes, CPU and GPU, into <gamedir>/profile/; 2 also show the panel over the wrist
QVR_CVAR(vr_gl_markers, "0", CVAR_NONE)               // GL debug groups for frame debuggers (RenderDoc, Nsight): each GPU profile scope (eye L/R, depth prepass, world, shadow maps, post, 2D, xr submit ...) and the engine's own groups (GL_BeginGroup); 1 on, 2 only with a debugger or frame debugger in the process, 0 off (-glmarkers and -gldebug: on). Latched each frame (1 before 2026-10-25)
QVR_CVAR(vr_gl_sync_count, "0", CVAR_NONE)            // N: every N seconds the GL calls that make the CPU wait for the GPU, per frame, printed (glFinish, fence waits, query results, pixel reads, synchronised maps, link status reads; vr_glsafe.cpp; vr_gl_sync_report for tests); 0 off
QVR_CVAR(vr_profile_interval, "5", CVAR_NONE)          // seconds between its reports (0: only on vr_profile_dump)
QVR_CVAR(vr_profile_overlay, "0", CVAR_NONE)           // the profiler's panel (vr_profile_systems.cpp): each system's ms a frame with a bar; 1 over the wrist gadget's hand, 2 floating in front
QVR_CVAR(vr_profile_gpu, "4", CVAR_NONE)               // the profiler's GPU times: its GPU scopes' timer queries on one frame in this many (each stalls the GPU a little: 1 every frame, 4 a quarter of the cost; 0 none, the CPU's times alone)
QVR_CVAR(vr_profile_detail, "1", CVAR_NONE)            // 2: the profiler also times every trace (SV_Move) and every QuakeC builtin call apart (dearer); 3: and each model's render steps (r_alias.c); 4: and each alias batch's flush steps (set-up, uploads and binds, draws)
QVR_CVAR(vr_profile_glcalls, "0", CVAR_NONE)         // 1: the profiler also times the main thread's GL calls by kind (draws, binds, uploads, uniforms, state...) inside each scope, reported as GLT lines (glquake.h VR_GLCT; qeyeprof); off: a load and a branch a call
QVR_CVAR(vr_draw_merge, "3", CVAR_NONE)              // drawcalls (Quest A/B; same pixels): bit 1 the 3D screens' parts drawn as one draw where no own motion is written (vr_text3d.cpp drawByScreen); bit 2 the 2D quads grouped by texture where they do not overlap (gl_draw.c Draw_Flush)
QVR_CVAR(vr_profile_csv, "0", CVAR_NONE)               // 1: the profiler writes a row a second, a column per system, to <gamedir>/profile/systems_<date>_<time>.csv
QVR_CVAR(vr_profile_slow_ms, "250", CVAR_NONE)         // the profiler leaves frames longer than this (ms) out of its averages (a load, a hitch); raise it on a device whose every frame is slower (the Quest's first boots)
QVR_CVAR(vr_profile_hitch, "1.5", CVAR_NONE)           // while the profiler collects, frames over this many budgets (refresh periods) are logged with their breakdown (console, profile/hitches_*.csv); 0 off
QVR_CVAR(vr_bench_profiler, "0", CVAR_NONE)          // an external CPU profiler (VTune with -start-paused) collects only: 1 inside benchmark windows (vr_bench_begin, from its first recorded frame to its end); 2 inside map loads (the command to the first frame drawn); 0 as it was started. vr_profiler_collect 0|1 by hand
QVR_CVAR(vr_dlight_models, "1", CVAR_ARCHIVE)          // dynamic lights light models per pixel, by angle and shadowed (0: Quake's flat)
QVR_CVAR(vr_dlight_angle, "1", CVAR_ARCHIVE)           // dynamic lights fall off with the angle they reach surfaces at (0: Quake's)
QVR_CVAR(vr_dlight_uncapped, "1", CVAR_ARCHIVE)        // dynamic lights add fully to bright walls (Quake caps them)
QVR_CVAR(vr_light_contrast, "2.5", CVAR_ARCHIVE)         // lightmap contrast about Quake's full light: shade darker, lamps as bright (1: Quake's)
QVR_CVAR(vr_light_cap, "1.75", CVAR_ARCHIVE)                // a ceiling for the baked light (relit maps too), in Quake's full light (1: Quake's full, 2: its brightest; 0 off): world and models alike, live (qvr::lighting::lightCap)
QVR_CVAR(vr_light_cap_soft, "0.5", CVAR_ARCHIVE)         // how softly the ceiling is reached: 0 a hard clamp, 1 a roll-off that starts at nothing (the light above the knee eased into the cap)
QVR_CVAR(vr_ambient_light, "0.1", CVAR_ARCHIVE)          // the room's own fill light: the baked light's floor, as a share of Quake's full light (0 none; the same curve as vr_light_contrast, which still shapes the shade: qvr::lighting::lightCurve)
QVR_CVAR(vr_decals, "1", CVAR_ARCHIVE)                 // blood and scorch marks on the world
QVR_CVAR(vr_decal_max, "512", CVAR_ARCHIVE)            // how many are kept (the oldest go first; each pixel of the world walks its cell's: PERF_DECISIONS 15)
QVR_CVAR(vr_decal_bucket_max, "128", CVAR_ARCHIVE)    // how many marks one 32-unit spot of the world lists (1-255; past it the oldest of a pile go whole: each pixel walks its spot's list, PERF_DECISIONS 15; 128 the author's, 2026-10-20: 24 lost marks mid-fight)
QVR_CVAR(vr_decal_life, "240", CVAR_ARCHIVE)           // seconds a mark stays (fading over the last five)
QVR_CVAR(vr_decal_carve, "1", CVAR_ARCHIVE)          // bullet and nail holes and blast craters carved into the surface (parallax occlusion in the world's shader against a crater's height; 0: flat)
QVR_CVAR(vr_decal_carve_depth, "0.75", CVAR_ARCHIVE)    // ... how deep, times each kind's own (0.25-4)
QVR_CVAR(vr_decal_carve_size, "1", CVAR_ARCHIVE)     // ... how wide the holes and craters made from now on are, times each kind's own (0.5-2)
QVR_CVAR(vr_decal_carve_rim, "1.25", CVAR_ARCHIVE)      // ... how high their raised rim is, times each kind's own (0 none)
QVR_CVAR(vr_decal_carve_steps, "8", CVAR_ARCHIVE)   // ... the most steps a pixel's ray takes into one (4-64; fewer where it spans few pixels)
QVR_CVAR(vr_decal_carve_fade, "1024", CVAR_ARCHIVE)  // ... units from the eye past which they are flat (flattening from half as far)
QVR_CVAR(vr_decal_carve_max, "128", CVAR_ARCHIVE)    // ... how many of the newest stay carved, live (the older are baked flat into the permanent layer)
QVR_CVAR(vr_decal_carve_style, "-1", CVAR_ARCHIVE)   // ... how they are carved: 0 smooth, 1 retro (blocky: the wall's texel blocks, the depth in steps), 2 faceted (low-poly: 8 flat sides, 3 rings); -1: retro on retro textures' blocks, else smooth
QVR_CVAR(vr_decal_melee, "1", CVAR_ARCHIVE)          // melee blows on walls and floors carve their own marks (vr_decal_carve on): blunt ones (the crowbar, a gun's butt or barrel, a pommel, Mjolnir, a club, a fist holding a prop, a prop hitting hard) round dents, blades (a sword's, an axe's, the chainsaw's bar) grooves along the swing; both scaled by the blow's damage (0: the old shallow pits)
QVR_CVAR(vr_decal_melee_blunt_depth, "1", CVAR_ARCHIVE) // ... a blunt dent's depth, times its own (0.25-4; shallower than a pellet's pit)
QVR_CVAR(vr_decal_melee_blunt_size, "1", CVAR_ARCHIVE)  // ... and width (0.5-2)
QVR_CVAR(vr_decal_melee_slash_depth, "1", CVAR_ARCHIVE) // ... a blade's groove's depth, times its own (0.25-4)
QVR_CVAR(vr_decal_melee_slash_length, "1", CVAR_ARCHIVE) // ... its length (0.5-2)
QVR_CVAR(vr_decal_melee_slash_width, "1", CVAR_ARCHIVE)  // ... and width (0.5-2)
QVR_CVAR(vr_decal_entities, "1", CVAR_ARCHIVE)       // marks (shots, blows, blood) on brush entities of their own files (the firing range's targets: its spawn buttons and panels), and on the map's doors and lifts where the permanent layer is not laid out: live, moving with them, the newest 128 (flat: no carved relief)
QVR_CVAR(vr_permdecal_density, "0.5", CVAR_ARCHIVE)  // the baked layer's units a texel (0.25-8; read at a map's load; 1: a little softer than the live marks, 2: blurred)
QVR_CVAR(vr_permdecal_show, "0", CVAR_NONE)           // debug: the baked layer's pages drawn unlit and green, the marks on them (vr_permdecals.cpp)
QVR_CVAR(vr_permdecal_atlas, "4096", CVAR_ARCHIVE)   // the baked layer's atlas, texels a side of each of its layers (1024-8192; 4096: 16384 pages of 30 x 30 texels a layer, 85 MB with its mips; made again, what was baked baked again, when changed)
QVR_CVAR(vr_permdecal_atlas_max, "512", CVAR_ARCHIVE) // the baked layer's atlas grows a layer at a time when full, up to this many MB (at 4096: 85 a layer, 6 layers, 98304 pages: 70% of all of e1m1's faces' at 0.5 units a texel); full at that, the page baked least recently gives its slot up (its marks lost)
QVR_CVAR(vr_permdecal_table_ring, "1", CVAR_NONE)  // the baked layer's page table written to a ring of 3 buffers, the frame's changes as one range into the one the GPU no longer reads (1), or changed in place in the one it reads (0, as before: the Quest's driver waited on it in big fights); the same look
QVR_CVAR(vr_permdecal_bake_max, "1024", CVAR_NONE)   // pages (30 x 30 texels each) the settled marks bake into a frame at most; the rest stay live for the next frames (marks pushed out of the live ring and those on doors bake at once)
QVR_CVAR(vr_gib_blood, "1", CVAR_ARCHIVE)              // gibs and heads bleed: Quake VR's blood trail, drops on the floor, splats where they hit (0: Quake's trail)
QVR_CVAR(vr_gib_blood_trail, "1.5", CVAR_ARCHIVE)        // how dense their trail of blood and drops is (0 none)
QVR_CVAR(vr_gore, "2", CVAR_ARCHIVE | QVR_RULE)                   // gore (vr_gore.cpp): 0 Quake VR's blood only, 1 more, 2 over the top (sprays on walls, pools under corpses, gibs stuck to ceilings dripping)
// Gib speed by what gibbed it (player.qc VelocityForDamage, combat.qc VR_GibSpeedScale): every gibbing, monsters' and corpses'.
QVR_CVAR(vr_gib_speed_melee, "0.15", CVAR_ARCHIVE)   // a melee blow (a swing, a bash, a shove, a headbutt, a stomp)
QVR_CVAR(vr_gib_speed_light, "0.25", CVAR_ARCHIVE)   // a thrown thing, the shotguns, nails, a stuck axe's bleeding
QVR_CVAR(vr_gib_speed_heavy, "1", CVAR_ARCHIVE)      // explosions, rockets, grenades, lightning, everything else (Quake's)
QVR_CVAR(vr_gore_spray, "1", CVAR_ARCHIVE)             // how many splats a hit or a gibbing sprays onto the walls, floor and ceiling round it (0 none)
QVR_CVAR(vr_gore_preset, "0", CVAR_NONE)               // the Gore preset shown (vr_gorepresets.cpp; not saved: the settings are): 1 Full (the defaults), 2 Minimal, 3 Off; 0 Custom (shown when the settings match none)
QVR_CVAR(vr_blood_amount, "0.65", CVAR_ARCHIVE)        // how much blood a hit or a cut throws (the blood particles' count, times this; 0: none at all, Quake's dots too) (1 before 2026-12-22)
QVR_CVAR(vr_blood_speed, "1", CVAR_ARCHIVE)            // how fast the blood particles fly, times their own
QVR_CVAR(vr_blood_size, "1", CVAR_ARCHIVE)             // how big the blood particles are, times their own (not the mist's: vr_gore_mist_size)
QVR_CVAR(vr_blood_near, "0", CVAR_ARCHIVE)             // units: blood (a hit's, a gib's trail) made nearer the eyes than this makes fewer particles, down to vr_blood_near_mult at the eye (0 off; the Standalone preset's close-up gore cap: the GPU's fill near the eyes)
QVR_CVAR(vr_blood_near_mult, "1", CVAR_ARCHIVE)        // ... how many at the eye, times the usual (rising to all of them at vr_blood_near)
QVR_CVAR(vr_gore_decal_dark, "1", CVAR_ARCHIVE)        // how much the gore's blood marks darken as they spread and dry, times their own (1: as it was; 0: they keep their red)
QVR_CVAR(vr_gore_size, "1", CVAR_ARCHIVE)              // how big the gore's splats, pools and runs are
QVR_CVAR(vr_gore_pools, "1", CVAR_ARCHIVE)             // pools of blood spreading under corpses and gibs: their size (0 none)
QVR_CVAR(vr_gore_strands, "1", CVAR_ARCHIVE)           // sticky strands drawn out of a gib pulled off a wall or a ceiling, or lifted out of a wet pool (vr_gorestrands.cpp): how many (0 none)
QVR_CVAR(vr_gore_drips, "1", CVAR_ARCHIVE)             // blood dripping from splats on the ceiling and from hanging gibs: how long and how much (0 none)
QVR_CVAR(vr_gore_wound_drips, "1", CVAR_ARCHIVE)       // wounded monsters drip blood from where they were hit all the while they are hurt, more the more hurt; their corpses a while (vr_drips.cpp; vr_drips_blood_*; none with vr_gore 0)
// Your own gore as the enemies' (archive/ROUND24.md, "Player gore parity"; experimental): your body, arms and hands bleed from where
// you are hit (the wound events' points on them as drawn). None with vr_gore 0; none close to the eyes (vr_player_gore_eye_clear).
QVR_CVAR(vr_player_gore, "1", CVAR_ARCHIVE)            // on (each its own below too)
QVR_CVAR(vr_player_gore_streams, "1", CVAR_ARCHIVE)    // ... a shot, a nail or a blade may open a blood stream from the wound (vr_gore_streams' look; vr_player_gore_stream_*)
QVR_CVAR(vr_player_gore_drips, "1", CVAR_ARCHIVE)      // ... your wounds drip blood from where you were hit while you are hurt, as a wounded enemy's (vr_player_gore_drip_rate)
QVR_CVAR(vr_player_gore_splash, "1", CVAR_ARCHIVE)     // ... a hit splashes drops of blood out of the wound (vr_player_gore_splash_amount)
// Gore sounds (vr_goresound.cpp; archive/ROUND22.md, "Gore sounds"): stump spurts, streams splattering, chokes, tears, squelches,
// wet steps, gibs slapping walls (sound/vr/gore/*.wav, make_gore_sounds.py). Silent with vr_gore 0.
QVR_CVAR(vr_gore_sound, "1", CVAR_ARCHIVE)             // Gore Volume: their volume (0 none; up to 2), times each kind's (the tuning constants vr_gore_sound_vol_<kind>)
QVR_CVAR(vr_gore_sound_debug, "0", CVAR_NONE)          // 1: each gore sound played or dropped (capped, rate-limited, too far, off), and why; each file loaded and its length (at a map load)
QVR_CVAR(vr_gore_sound_choke, "0", CVAR_ARCHIVE)       // a beheaded or face-smashed monster's wet choke instead of its cry (0: never, its cries never muted)
QVR_CVAR(vr_gore_sound_drips, "0.65", CVAR_ARCHIVE)          // the share of the blood drops heard (1: every drop; 0 none) (his 0.65, 1 before vr_cfg_version 182)
// Bloody footprints and handprints (vr_bloodprints.cpp; archive/ROUND22.md, "Bloody footprints and handprints"): decals as the
// blood's, permanent as theirs (vr_decals 0: none).
QVR_CVAR(vr_footprints, "1", CVAR_ARCHIVE)             // stepping in a pool of blood or on a bloody body leaves bloody footprints
QVR_CVAR(vr_footprint_fade, "1", CVAR_ARCHIVE)         // ... fading this much from the first to the last (0: all as strong; 1: the last faint)
QVR_CVAR(vr_footprint_rate, "1", CVAR_ARCHIVE)         // ... times as many: a print a step's length walked (a person's at your speed: 0.7 m walking, up to 2.2 m at a run), over this (0.25..4)
QVR_CVAR(vr_handprints, "1", CVAR_ARCHIVE)             // a very bloody hand (a gib held, a bloody blow) touching a wall or a ledge leaves a bloody handprint
QVR_CVAR(vr_handprint_props, "1", CVAR_ARCHIVE)        // ... on props too (crates, barrels, boxes, things lying about): its blood painted on it
QVR_CVAR(vr_handprint_gear, "1", CVAR_ARCHIVE)         // ... and on what a bloody hand holds (its weapon, a prop it carries) where it grips it, building up as you hold it; the weapon's stays with it
QVR_CVAR(vr_bloodprints_debug, "0", CVAR_NONE)         // 1: each footprint and handprint (where, its foot's or hand's ankle/wrist and way), each pool or body that bloodied your feet; 2: also each bloody hand's palm test every 30 frames
// Blood streaming out of bullet holes (vr_bloodstream.cpp; archive/ROUND22.md, "More gore"): a thin stream pouring from a shot's
// or a nail's wound on a monster or a corpse, pulsing, weakening, painting where it lands.
QVR_CVAR(vr_gore_streams, "1", CVAR_ARCHIVE)            // on
QVR_CVAR(vr_gore_streams_melee_blade, "1", CVAR_ARCHIVE) // the chance your blade's blow opens one (the axe, the sword, the chainsaw)
QVR_CVAR(vr_gore_streams_thrown_blade, "1", CVAR_ARCHIVE) // the chance a blade you threw (an axe, a sword) opens one where it strikes
QVR_CVAR(vr_gore_streams_width, "1", CVAR_ARCHIVE)   // units across, at its strongest (1 unit: 3.8 cm)
QVR_CVAR(vr_gore_streams_pool, "1", CVAR_ARCHIVE)       // the pools it spreads where it lands: their size (0: no marks)
QVR_CVAR(vr_gore_streams_spurts, "1", CVAR_ARCHIVE)      // small drops spurting from the wound in a cone as it pours
QVR_CVAR(vr_gore_streams_splash, "1", CVAR_ARCHIVE)      // drops splashing away where it lands (the world, a prop, a monster): how many (0 none; 1 about 45 a second at its strongest)
// Back-splatter (vr_gore.cpp): thin long streaks thrown onto what is behind a monster hit, along the shot's line.
QVR_CVAR(vr_gore_backsplatter, "1", CVAR_ARCHIVE)       // how many (0 none)
QVR_CVAR(vr_gore_backsplatter_reach, "1", CVAR_ARCHIVE) // how far they fly (times the hit's own: a shotgun's close, big hits far)
// Teeth (QC vr_smallgibs.qc): a hard punch or blunt blow to a humanoid's face knocks out tooth gibs (small gibs).
QVR_CVAR(vr_teeth, "1", CVAR_ARCHIVE)                   // on
QVR_CVAR(vr_teeth_per_hit, "4", CVAR_ARCHIVE)           // most from one blow (the hardest)
QVR_CVAR(vr_teeth_per_enemy, "8", CVAR_ARCHIVE)        // most one enemy loses
QVR_CVAR(vr_teeth_hardness, "0.3", CVAR_ARCHIVE)        // a blow's least hardness to knock any out (0..1: Decapitation's blunt hardness, speed and damage)
QVR_CVAR(vr_teeth_blunt, "1", CVAR_ARCHIVE)             // blunt things in the hand (a gun's butt, a crowbar, a club, a pommel) too, not only fists
QVR_CVAR(vr_teeth_size, "3", CVAR_ARCHIVE)              // cm long
// Scourge of Armagon's flies round a severed head (player.qc HeadThink: one in ten buzz, looping). Off: the author found
// them pointless as they are (NOTES.md vrfiringrange_2026-10-02_01-29-37); BACKLOG.md, "Flies on corpses and gibs".
QVR_CVAR(vr_head_flies, "0", CVAR_ARCHIVE)
// Small gibs (QC vr_smallgibs.qc; archive/ROUND21.md, "Small gibs"): chunks of meat torn out by hits, the gibs' models scaled
// down to a rock's size or half of it; carried, thrown, bleeding as the gibs do, gone after a while (not while held).
QVR_CVAR(vr_smallgibs, "1", CVAR_ARCHIVE)                  // hits on monsters tear small gibs out of them
QVR_CVAR(vr_smallgibs_player, "1", CVAR_ARCHIVE)           // and hits on you
// Speed and Up times these, by what tore them out (QC VR_SmallGib_Situation):
QVR_CVAR(vr_smallgibs_pass_inside, "1", CVAR_ARCHIVE)      // made inside a monster, a player or a hand's or weapon's body (the melee and chainsaw ones), they pass through it until clear (0: Box3D pushes them out, at 2 to 3 m/s)
QVR_CVAR(vr_smallgibs_grace, "0.3", CVAR_ARCHIVE)         // s they pass through the body they came from
QVR_CVAR(vr_smallgibs_blow_burst, "1", CVAR_ARCHIVE)    // in that time a blow (the blade that tore it out too) still bursts it, with vr_smallgibs_destroy; never batted or pushed (0: blows pass it)
QVR_CVAR(vr_smallgibs_count_mult, "1", CVAR_ARCHIVE)      // how many a hit, a gibbing and a burst tear out, times this (after each monster's own counts, VR_SmallGib_Times; the fraction a chance: 0.6 of one gib is one 60% of the time); the Standalone preset's 0.6 (his call, questspikes2; qcidiom1)
QVR_CVAR(vr_smallgibs_max, "64", CVAR_ARCHIVE)             // most lying about at once: the oldest go first (not one in a hand)
QVR_CVAR(vr_smallgibs_time, "20", CVAR_ARCHIVE)            // s one lies about before it fades away (held, and until it lands again, it waits)
QVR_CVAR(vr_smallgibs_destroy, "1", CVAR_ARCHIVE)          // they can be shot or struck to a mist (off: shots and blows pass them)
QVR_CVAR(vr_smallgibs_stomp, "1", CVAR_ARCHIVE)            // landing on them (a jump, a drop, a stomp) pops the meat and brain chunks under your feet (QC VR_SmallGib_Stomp)
QVR_CVAR(vr_smallgibs_brains, "1", CVAR_ARCHIVE)           // a head burst (a head gib destroyed, a head pop) throws brain chunks too (small gibs of brain matter: make_brains.py)
// Per enemy (vr_smallgibs_mult_<monster>, vr_smallgibs_brains_mult_<monster>): quakevr/data/monsters.txt's smallgibs,
// smallgibs_brains (vr_monsterdata.inc; archive/ROUND23.md, "Monsters as data").
QVR_CVAR(vr_gore_stick_thrown, "1", CVAR_ARCHIVE)        // a gib or head thrown into a wall or a ceiling (slower than vr_gib_splat_speed) sticks there: the chance (0 never)
QVR_CVAR(vr_dropcap_test, "0", CVAR_NONE)                  // the QC tests the cap on dropped enemy weapons: 1 grunts spawned and killed one by one (vr_dropcap_test_n, 0: 60) (vr_dropcap_test.qc; Debug > Tests)
QVR_CVAR(vr_dropcap_test_n, "0", CVAR_NONE)
QVR_CVAR(vr_prop_impact_test, "0", CVAR_NONE)              // the QC runs the props' impact rule test n (vr_propimpact_test.qc; Debug > Gore Tests): 1 every kind tapped, hit, struck hard, smashed held, thrown; propimpact: lines; 4 a fuel tank and a crate as heavy thrown at a grunt and an ogre (fueltankhit: lines)
QVR_CVAR(vr_footstep_test, "0", CVAR_NONE)               // 1: each biped in turn walks, then runs, by the player; the steps' report (QC vr_footstep_test.qc; vr_footsteps.cpp), `footstep_test: N passed, M failed`
QVR_CVAR(vr_v1116_test, "0", CVAR_NONE)                 // his 11-16 notes (vr_v1116_test.qc; Debug > Tests > Looping Sounds / Wet Check): 1 a chainsaw knight's loops stopped on each transition; 2 e1m1's bridge grunts never wet
QVR_CVAR(vr_selfshot_test, "0", CVAR_NONE)               // shooting yourself (vr_selfshot_test.qc; Debug > Tests > Shoot Yourself): 1 aimed at your palm, forearm, thigh; 2 ordinary firing never hits you
QVR_CVAR(vr_grenfuse_test, "0", CVAR_NONE)             // one fuse for every grenade and the launched ones' countdown (vr_grenfuse_test.qc; Debug > Tests > Grenade Fuses)
QVR_CVAR(vr_projinherit_test, "0", CVAR_NONE)           // what projectiles keep of your motion (vr_projinherit_test.qc; Debug > Tests > Projectiles Keep Your Motion): 1 mock headset: strafe and hand swing; 2 flat-screen (-flatscreenmode): a fast turn adds nothing
QVR_CVAR(vr_sphit_test, "0", CVAR_NONE)                  // the QC fires a grid of aimed bullets from a grunt 280 units ahead of the player and prints how many hit him (vr_crouch_test.qc; the body-shape hit, vr_hit_player_shape/_fatten)
QVR_CVAR(vr_crouch_test, "0", CVAR_NONE)                // the QC fires n bullets from a grunt put 280 units ahead of the player at him (vr_crouch_test.qc; Debug > Tests > Crouch Shots): crouchtest: crouched, eyes, aim height, damage
QVR_CVAR(vr_flatkeys_test, "0", CVAR_NONE)               // -flatscreenmode only: the QC reports what the flatscreen keys left behind (vr_flatkeys_test.qc; Debug > Tests > Flat Keys): flatkeys: line; 1 the crouch, the hands, the flashlight's switch; 2 sends the drop (impulse 47) and reports whether the main hand is empty
QVR_CVAR(vr_flatitems_test, "0", CVAR_NONE)              // -flatscreenmode only: pickups held and walked over, through the real paths (vr_flatitems_test.qc; Debug > Tests > Flat Items)
QVR_CVAR(vr_flatgate_test, "0", CVAR_NONE)               // -flatscreenmode only: a walk through a teleporter on vrteleporters: the view goes on as it was (vr_flatgate_test.qc; Debug > Tests > Flat Gate)
QVR_CVAR(vr_flatblood_test, "0", CVAR_NONE)              // 1: blood at point blank: a grunt and a corpse shot at 60, 30, 12, 4 units with three guns, the blood made and drawn; 2 crouched over a corpse, the shotgun down into it from 20 to 3 units; 3 the same with a screenshot of each (vr_flatblood_test.qc; Debug > Tests > Blood at Point Blank); ends "flatblood: N passed, M failed"
QVR_CVAR(vr_flatmove_test, "0", CVAR_NONE)               // -flatscreenmode only: 1 top speed, 2 a swim, 3 out of the water, 9 ledges (vr_flatmove_test.qc; Debug > Tests > Flat Move)
QVR_CVAR(vr_smallgibs_test, "0", CVAR_NONE)                // the QC runs small gib test n on the nearest monster or corpse (vr_smallgibs_test.qc; Debug)
QVR_CVAR(vr_gibprops_test, "0", CVAR_NONE)                 // the QC's gib prop test n (vr_gibprops_test.qc; Debug > Gore Tests): 1 gib the nearest monster, 2 kill it whole, 3 gib the nearest corpse, 4 its head Box3D's and grabbed, 5 held and let go, 6 shot: burst
QVR_CVAR(vr_smallgibs_trace, "0", CVAR_NONE)             // tests: 1 prints each small gib's first 2.5 s (sgibtrace: lines): where made, its speed, every jump in it, what hands, weapons and held things touch, nudge or strike it, how far it lay
QVR_CVAR(vr_smallgibs_test_n, "0", CVAR_NONE)              // its tests: how many of each (0: 200)
QVR_CVAR(vr_smallgibs_test_dmg, "0", CVAR_NONE)            // a blow's damage (0: 35)
QVR_CVAR(vr_smallgibs_test_dummy, "0", CVAR_NONE)          // 1: its tests' target is the nearest training dummy (to compare its gore with a grunt's)
QVR_CVAR(vr_smallgibs_test_crowd, "0", CVAR_NONE)          // test 14: grunts (0: 24)
QVR_CVAR(vr_smallgibs_test_blasts, "0", CVAR_NONE)         // test 14: blasts in the one frame (0: 1)
QVR_CVAR(vr_smallgibs_test_hand, "0", CVAR_NONE)           // test 13: the melee and chainsaw ones at the main hand, put in the body (the mock)
QVR_CVAR(vr_smallgibs_test_dist, "0", CVAR_NONE)           // test 15: units from the wall ahead (0: 64)
QVR_CVAR(vr_body_blood_amount, "1.25", CVAR_ARCHIVE)      // how big the drops from your wounds are, and how much they splash
QVR_CVAR(vr_body_blood_marks, "1", CVAR_ARCHIVE)       // the chance a drop from your wounds marks the floor (0..1)
QVR_CVAR(vr_body_blood_mark_size, "1.5", CVAR_ARCHIVE)   // how big those marks are
QVR_CVAR(vr_body_blood_floor, "1", CVAR_ARCHIVE)       // while wounded, blood drips round your feet (from the body), marking the floor: how often (0 none)
QVR_CVAR(vr_bloom, "0.08", CVAR_ARCHIVE)                // glow around bright things (lamps, glowing panels, flashes): its strength (0 off)
QVR_CVAR(vr_bloom_threshold, "0.9", CVAR_ARCHIVE)      // how bright a thing must be to glow (0..1)
QVR_CVAR(vr_bloom_radius, "1", CVAR_ARCHIVE)           // how wide the glow spreads
QVR_CVAR(vr_flash_scale, "1.65", CVAR_ARCHIVE)            // muzzle flashes' light: size over the falloff's own (Quake's or DarkPlaces')
QVR_CVAR(vr_explosion_light_scale, "1.5", CVAR_ARCHIVE)  // explosions' and rockets' light: size over the falloff's own
QVR_CVAR(vr_colored_lights, "1", CVAR_ARCHIVE)         // muzzle flashes, rockets and explosions coloured (warm; the lightning gun blue)
QVR_CVAR(vr_projectile_lights, "1", CVAR_ARCHIVE)      // glowing projectiles light up the room (hell knight flames, scrag spit, vore balls, lasers; and where they hit): size (0 off)
QVR_CVAR(vr_lavanail_lights, "8", CVAR_ARCHIVE)       // lava nails light up the room (sized by vr_projectile_lights): how many at once, the nearest (0 none)
QVR_CVAR(vr_lavagun_light, "1", CVAR_ARCHIVE)          // the lava nailguns (their lava ammo) glow from their barrels: a small flickering lava light, its brightness (0 off)
QVR_CVAR(vr_lavagun_light_radius, "72", CVAR_ARCHIVE)  // how far that light reaches
QVR_CVAR(vr_lavagun_light_flicker, "0.35", CVAR_ARCHIVE) // how much it flickers (0 steady, 1 a lot)
QVR_CVAR(vr_lavagun_light_idle, "0.4", CVAR_ARCHIVE)   // the same guns in holsters or lying on the floor, dimmer: their brightness over a held one's (0 none)
QVR_CVAR(vr_beam_lights, "6", CVAR_ARCHIVE)          // the lightning (gun, shambler, Chthon) lights the room along its beam: how many lights per beam, unshadowed (0 off)
QVR_CVAR(vr_flame_lights, "4", CVAR_ARCHIVE)         // the flamethrowers' streams (AD's pyro gun, pyro monsters) light the room: their flames gathered into at most this many smoothed, flickering lights, all streams together, unshadowed (0 off; vr_emissive.cpp)
QVR_CVAR(vr_flame_light_scale, "2.5", CVAR_ARCHIVE)    // those lights' reach, over their own (0 off)
// Quad Damage's electric arcs (vr_shock.cpp) crackling along the lightning's beams (gun, shambler, Chthon) round Quake's
// bolt models (NOTES.md vrfiringrange_2026-10-02_01-11-17).
QVR_CVAR(vr_beam_arcs, "1", CVAR_ARCHIVE)            // how many: 1 about one every 24 units of beam (0 off)
QVR_CVAR(vr_beam_arcs_spread, "6", CVAR_ARCHIVE)     // how far they reach from the beam, units (each 0.8..2.4 of it long)
QVR_CVAR(vr_beam_arcs_width, "1", CVAR_ARCHIVE)      // their thickness, x Quad's on the arms
// Lightning's lasting shock (vr_shock.cpp, QC vr_shock.qc, vr_box3d.cpp "Shocked ragdolls"): a monster the lightning
// strikes, alive or dead, keeps Quad Damage's arcs crawling over it a while (on through its death), its ragdoll convulses
// once dead as long as they do, and a killing bolt chars it all over.
QVR_CVAR(vr_shock_death, "1", CVAR_ARCHIVE)          // the lasting shock on the monsters and bodies the lightning strikes (0: only the arcs of each hit)
QVR_CVAR(vr_shock_living, "1", CVAR_ARCHIVE)         // 1: the lasting arcs on the living monsters it strikes too (on through their death); 0: only on the bodies it kills or strikes dead (every hit keeps its own short arcs)
QVR_CVAR(vr_shock_death_time, "3", CVAR_ARCHIVE)     // how long it lasts after the last bolt, s (up to 63)
QVR_CVAR(vr_shock_living_time, "0.5", CVAR_ARCHIVE) // a living monster's lasting shock lasts this much of vr_shock_death_time (its death: the rest of the whole from the last bolt)
QVR_CVAR(vr_shock_seizure, "1", CVAR_ARCHIVE)        // how hard a shocked ragdoll's limbs convulse, easing off with the arcs (0 still)
QVR_CVAR(vr_shock_sound, "0.5", CVAR_ARCHIVE)        // the volume of the crackle a shocked body makes as its lasting arcs start (QC vr_shock.qc; 0 none)
QVR_CVAR(vr_shock_burns, "6", CVAR_ARCHIVE)          // burn marks a lightning kill leaves over the body (0 none; each hit chars where it strikes: vr_wounds_burns)
QVR_CVAR(vr_shock_arcs, "1", CVAR_ARCHIVE)           // how many arcs crawl over a shocked body, x (0 none)
// Smouldering bodies (vr_smoulder.cpp; Gore > Lightning Shock, Combat > Burning): thin smoke off the skin of the monsters
// and bodies the lightning strikes, and of burning ones while they burn and a while after (client-side).
QVR_CVAR(vr_smoulder, "1", CVAR_ARCHIVE)             // how much smoke, x (0 none)
QVR_CVAR(vr_smoulder_time, "5.5", CVAR_ARCHIVE)      // s a body smokes after the last lightning bolt into it, thinning (0 none)
QVR_CVAR(vr_smoulder_alpha, "0.6", CVAR_ARCHIVE)     // how opaque a fresh wisp is
// Lightning on you (vr_shock.cpp, KindSelfHit; QC weapons.qc VR_LightningHit, playershock): struck by a shambler's bolt,
// another's lightning gun, a trap's or the water's shock spreading, Quad Damage's arcs crawl over your hands, arms and
// body (the drawn body's torso and legs) a while, kept off the middle of the view, with a soft flicker of blue light.
QVR_CVAR(vr_shock_self_time, "0.8", CVAR_ARCHIVE)    // s they last after a shambler's bolt (10 damage), longer for harder ones (by the square root, 0.5..3x; 0 none)
QVR_CVAR(vr_shock_self_arcs, "1", CVAR_ARCHIVE)      // how many arcs, x
QVR_CVAR(vr_shock_self_light, "0.6", CVAR_ARCHIVE)   // the flicker of blue light round you while they crackle (0 none .. 1)
QVR_CVAR(vr_torch_lights, "8", CVAR_ARCHIVE)         // torches and flames flicker a small warm light onto the room: how many at once, the nearest in view (0 off)
QVR_CVAR(vr_torch_light_scale, "10", CVAR_ARCHIVE)    // their brightness (on top of the baked light)
// questdefaults (his call 2026-12-07, deepquest P3: "flickering at 36hz is acceptable"): the torches' flicker (their
// lights' brightness, reach and sway) changes at most this many times a second, held between (0: every frame); the
// Quest's dynamic lightmap (vr_gl_world_dlmap) built at the same steps (vr_gl_world_dlmap_rate). 36 on the Quest
// standalone; every frame on a PC (its lights are per pixel: no gain).
#ifdef __ANDROID__
#define QVR_TORCH_FLICKER_RATE_DEFAULT "36"
#else
#define QVR_TORCH_FLICKER_RATE_DEFAULT "0"
#endif
QVR_CVAR(vr_torch_flicker_rate, QVR_TORCH_FLICKER_RATE_DEFAULT, CVAR_ARCHIVE)
#undef QVR_TORCH_FLICKER_RATE_DEFAULT
QVR_CVAR(vr_torch_light_shadows, "8", CVAR_ARCHIVE)  // how many of them (the most important: reach over distance, held a while) may cast shadows, taking vr_shadow_dlights' slots (0 none)
QVR_CVAR(vr_weapon_screen_light, "0.3", CVAR_ARCHIVE)    // the weapons' ammo screens cast a small light in their colour the way they face: strength (0 off)
QVR_CVAR(vr_screen_glow, "2", CVAR_ARCHIVE)            // the wrist gadget's and the weapons' screens glow softly round their edges: strength (0 off)
QVR_CVAR(vr_screen_text_glow, "1.2", CVAR_ARCHIVE)       // the text, numbers and icons on those screens glow: whitish cores, a soft halo in the screen's colour (strength, 0 off, up to 3)
QVR_CVAR(vr_weapon_glow, "0.3", CVAR_ARCHIVE)            // your weapons' glowing parts (the shotgun's sights) brighter, so that they glow: strength (0: as Quake)
// The DarkPlaces look (round 10; docs/vr-port/LIGHTING.md).
QVR_CVAR(vr_gamma, "1", CVAR_ARCHIVE)                  // the headset's gamma (the desktop's "gamma" is not used in the eyes; 1 neutral)
QVR_CVAR(vr_contrast, "1", CVAR_ARCHIVE)               // the headset's contrast (the desktop's "contrast" is not used in the eyes; 1 neutral)
QVR_CVAR(vr_dlight_falloff, "1", CVAR_ARCHIVE)         // dynamic lights: 1 DarkPlaces' (smooth falloff, strong coloured lights), 0 Quake's (linear)
QVR_CVAR(vr_specular, "0.2", CVAR_ARCHIVE)           // sheen of dynamic lights on the world and models (Blinn, exponent 32; 0 off)
QVR_CVAR(vr_specular_aa, "1", CVAR_ARCHIVE)            // specular anti-aliasing: the sheen (and the water's glints) widened where bumps are smaller than a pixel, so it doesn't sparkle as the head moves (0 off; 2 stronger)
QVR_CVAR(vr_normalmap_cache, "1", CVAR_NONE)       // the normal maps made from skins kept on disk (cache/normalmaps: the same texels, 0.2 s less in the first load); 0 made every time (vr_diskcache.cpp)
QVR_CVAR(vr_gl_foveation_parts, "1", CVAR_NONE)   // vr_gl_foveation's attachments (the Quest): 1 the eyes' scene colours, 2 their depth/stencil, 4 the OIT targets (the colours always); an incomplete framebuffer turns foveation off (vr_stereo.cpp; QUEST_OPTIMISATIONS.md 6v)
QVR_CVAR(vr_program_cache, "1", CVAR_ARCHIVE)      // the GL programs' binaries kept on disk (cache/programs, vr_diskcache.cpp; read before the window opens: a change applies at the next start): 1 on (the Quest: ~51 s of shader compiles at every start; Intel's PC drivers ~100 s), but on the PC not under -glescompat nor GL safe mode; 2 there too; 0 off; never where the driver has no binary format. vr_program_cache_clear removes the packs
QVR_CVAR(vr_cache_dir, "", CVAR_NONE)              // the derived-data cache's root (vr_diskcache.hpp, docs/vr-port/CACHES.md): empty <base>/cache (shared by every game folder); a folder: that one (tests: an empty folder is a first-ever session)
QVR_CVAR(vr_cache_shipped, "1", CVAR_NONE)         // the shipped cache (quakevr/cache_shipped, made at release time for Quake VR's own maps: their hull trees, navmeshes, light grids; CACHES.md): 1 read where the player's cache has no file; 0 never read (the shipped-cache generator's runs, a first load's timing)
QVR_CVAR(vr_mdl_dequant_cache, "1", CVAR_NONE)     // .mdl dequantisations kept on disk (cache/dequant, vr_mdldequant.cpp: the same offsets and normals read back); 0 computed at every load; 2 computed and compared with the file
QVR_CVAR(vr_model_cache, "1", CVAR_NONE)     // the models' load products kept on disk in packs (cache/skinedges, vr_diskpack.cpp: the same results read back); 0 made at every load; 2 made and compared with the packs' (ROUND26 "diskcache")
QVR_CVAR(vr_ragdoll_rig_cache, "1", CVAR_NONE)     // the monsters' ragdoll rigs kept on disk (cache/rigs, vr_ragdoll.cpp: tens of ms a kind, at every map load); 0 derived every session; 2 derived and compared with the file
QVR_CVAR(vr_cache_warmup, "1", CVAR_ARCHIVE)       // the derived-data cache filled in the background (vr_warmup.cpp): every installed game's models' occlusion bakes and rigs made on one low-priority worker, paused while a map loads or a frame runs late; 0 off (made at their first load instead)
QVR_CVAR(vr_cache_warmup_debug, "0", CVAR_NONE)    // the warm-up: 1 a line per item made (developer); 2 also run it in test runs (QVR_TEST_HIDDEN), which skip it
QVR_CVAR(vr_normalmaps, "1", CVAR_ARCHIVE)             // bumps from normal maps made from the textures, lit by the map's light and dynamic lights (next map)
QVR_CVAR(vr_normalmap_strength, "1.5", CVAR_ARCHIVE)     // how deep those bumps are
QVR_CVAR(vr_normalmap_baked, "1", CVAR_ARCHIVE)        // how much the bumps shade the map's (baked) light, lit from where the light seems to come from (0: only dynamic lights)
QVR_CVAR(vr_deluxemap, "1", CVAR_ARCHIVE)             // the map light's real directions (the relit map's .lux, deluxemaps) for its bumps and sheen (0: guessed from where the lightmap brightens)
QVR_CVAR(vr_normalmap_models, "1.5", CVAR_ARCHIVE)       // how much the bumps shade models' own light, from its direction (times vr_normalmap_baked; held weapons less; 0: only dynamic lights)
QVR_CVAR(vr_normalmap_authored, "1", CVAR_ARCHIVE)     // round 21: how strongly authored normal maps (a model skin's *_norm or *_bump file) bend models' normals: 1 as authored; held weapons and hands too (not halved)
QVR_CVAR(vr_parallax, "1", CVAR_ARCHIVE)               // parallax occlusion mapping on the world: its dark parts sunk in, seen round from the side (needs vr_normalmaps)
QVR_CVAR(vr_parallax_depth, "2.5", CVAR_ARCHIVE)       // how deep, in units, the darkest parts of a texture sink below its brightest
QVR_CVAR(vr_parallax_distance, "1024", CVAR_ARCHIVE)   // how far it reaches, in units (it fades out over the last quarter; 512 before config 89)
QVR_CVAR(vr_parallax_steps, "16", CVAR_ARCHIVE)        // the steps it takes along a ray: half as many looking straight on, up to twice as many at grazing angles (no more than the texels it crosses)
QVR_CVAR(vr_parallax_refine, "4", CVAR_ARCHIVE)        // round 21: steps refining where a ray meets the relief, after the walk (0 none: stairs; 1 the old look; more: smooth relief at grazing angles, no swimming)
QVR_CVAR(vr_parallax_grazing, "90", CVAR_ARCHIVE)      // round 21: the angle off the surface's normal, in degrees, where parallax has faded out at grazing angles (over the 12 before it; 90, the default: no fade; 86 before config 89; the old look 83)
QVR_CVAR(vr_parallax_depth_write, "0", CVAR_ARCHIVE)  // round 21: the carved surfaces' depth is where the view meets the relief (pixel depth offset): models, hands, particles and liquids meet sunken parts where they really are (off, the default since config 192, on in the Ultra preset: 1.3 ms of an AD fight's eye frame, archive/ROUND22.md "Parallax depth write's cost"; on by default from config 89; 0: the flat surface's)
QVR_CVAR(vr_parallax_debug, "0", CVAR_NONE)           // 1: the world drawn as the depth its parallax writes (vr_parallax_depth_write): red how deep below the surface, green how high over it (the world sits at its relief's bottom), dark blue the surface's own (Debug menu)
QVR_CVAR(vr_parallax_items, "1.5", CVAR_ARCHIVE)      // parallax depth of the ammo and health boxes, in their own units (scaled with the box; 0 off)
QVR_CVAR(vr_detail, "0", CVAR_ARCHIVE)                 // (off by default: the author, 2026-10-07) detail textures: a fine grain (stone, metal, wood, grime...) over the world's textures close by (vr_detail.cpp)
QVR_CVAR(vr_detail_strength, "1.5", CVAR_ARCHIVE)        // ... how strongly it shows (times each kind's own, textures/vr/detail.cfg)
QVR_CVAR(vr_detail_distance, "256", CVAR_ARCHIVE)      // ... how far it reaches, in units (full within a third of it; nothing past it, no cost)
QVR_CVAR(vr_parallax_models, "0.25", CVAR_ARCHIVE)       // parallax depth of models whose heights are made from their skins (monsters, pickups, id's weapons without a baked map), in their own units (0 off: on Quake's blocky skins it bends the texels; 0.5 to 0.75 for smooth skins)
QVR_CVAR(vr_parallax_authored, "1.5", CVAR_ARCHIVE)     // round 21: parallax depth of models with authored normal maps carrying heights (our hands, body, gadget, flashlight, weapons: bake_normals.py), times their baked depth (1 as baked, 0 off)
QVR_CVAR(vr_pbr_strength, "2.5", CVAR_ARCHIVE)           // generated components only: normal tilt and height depth, live multiplier 0..8
QVR_CVAR(vr_pbr, "1", CVAR_ARCHIVE)                    // generated normal/height companions addressed by selected diffuse SHA256 (textures/pbr); authored components first, next map
QVR_CVAR(vr_extmaps, "1", CVAR_ARCHIVE)                // external material maps for the world's textures (vr_extmaps.cpp: a pack's <name>_norm, _spec, _luma/_glow and .mat: Quetoo's, shipped) read from vr_extmaps_dir as a map loads (next map; 0 off: none read)
QVR_CVAR(vr_extmaps_dir, "textures_quetoo", CVAR_ARCHIVE) // ... the folder: relative, in the game's folders (quakevr/textures_quetoo/: Quetoo's maps, shipped, CC BY-SA 4.0); or a full path (C:/.../quetoo-data/target/default/textures/quake)
QVR_CVAR(vr_extmaps_normals, "1", CVAR_ARCHIVE)        // ... their normal maps instead of those made from the textures' shading (0: the made ones; at once: both kept)
QVR_CVAR(vr_extmaps_spec, "1", CVAR_ARCHIVE)           // ... their specular maps: the sheen (vr_specular) per texel, its colour, and the .mat's specularity and hardness (0 off: the same sheen everywhere)
QVR_CVAR(vr_extmaps_spec_scale, "8", CVAR_ARCHIVE)     // ... how bright the specular maps make the sheen (Quetoo's average about 0.15: 4 keeps the walls' average about as before)
QVR_CVAR(vr_extmaps_luma, "1", CVAR_ARCHIVE)           // ... their glow maps (_luma, _glow) on textures that glow nowhere (neither a pack's _luma nor Quake's fullbright colours)
QVR_CVAR(vr_extmaps_match, "0.5", CVAR_ARCHIVE)        // ... used only where the pack's own picture (<name>.jpg/png beside them) matches the texture drawn this well (correlation of their detail, 0..1; 0: always): a repainted picture's bumps would not fit (next map)
QVR_CVAR(vr_anim_surface, "1", CVAR_ARCHIVE)         // an animated texture's frames (the wall buttons' +0basebtn/+1basebtn...) drawn with one surface, its first frame's: normal map, parallax heights, specular map and detail; each frame only its own colours and glow (0: each its own: the relief and sheen pulsed with the frames). At once
QVR_CVAR(vr_retro, "1", CVAR_ARCHIVE)                  // retro textures (vr_retro.cpp): high-resolution textures drawn in Quake's chunky look (blocks, its palette); each kind's settings are vr_retro_<kind>_* (World: vr_retro_world*)
QVR_CVAR(vr_model_light_parity, "1", CVAR_ARCHIVE)     // models as bright as the floor under them, on average (0: Quake's brighter models)
QVR_CVAR(vr_viewmodel_minlight, "4", CVAR_ARCHIVE)     // least light on your hands and weapons (Quake's: 24)
QVR_CVAR(vr_texture_smooth, "1", CVAR_ARCHIVE)         // smooth filtering: 1 replacement textures (textures/*.tga), 2 every texture, 0 as gl_texturemode
QVR_CVAR(vr_alpha_coverage, "1", CVAR_ARCHIVE)         // fences and grates (alpha-tested textures) keep their coverage in their mips (no thinning out with distance); with MSAA (vid_fsaa) their edges smoothed by alpha to coverage
QVR_CVAR(vr_bloom_white, "0.76", CVAR_ARCHIVE)          // bloom of white and pale lights, times vr_bloom
QVR_CVAR(vr_bloom_color, "1.25", CVAR_ARCHIVE)          // bloom of coloured lights (red buttons, blue panels), times vr_bloom
QVR_CVAR(vr_bloom_adapt, "4", CVAR_ARCHIVE)           // bloom weakens the more of the view glows (0: never)
// Tone mapping, dither, grading (round 17; vr_tonemap.cpp, ROUND17.md (removed 2026-10-06; git history)).
QVR_CVAR(vr_tonemap, "2", CVAR_ARCHIVE)               // (2: the float scene in 32 bits, R11F_G11F_B10F: -0.33 ms of a PC GPU at 3072 eyes, the same picture; QUEST_OPTIMISATIONS.md "PC results"; 1: RGBA16F) the eyes' scene in floats, its brightest rolled off by a filmic shoulder instead of clipped (lights keep their colour); 0: Quake's clamp
QVR_CVAR(vr_exposure, "1", CVAR_ARCHIVE)              // brightness before the tone curve (with vr_tonemap; 1: as Quake)
QVR_CVAR(vr_dither, "1", CVAR_ARCHIVE)                // the eyes' last dither into 8 bits, against banding: 0 off, 1 fixed on the screen (each eye its own), 2 changing each frame, 3 the same in both eyes
QVR_CVAR(vr_grade, "1", CVAR_ARCHIVE)                 // colour grade (quakevr/gfx/vr/grade_*.png): 0 off, 1 Quake VR (film), 2 cold, 3 warm, 4 by episode
QVR_CVAR(vr_grade_strength, "1", CVAR_ARCHIVE)        // how much of the grade (0..1)
// Flatscreen play's look (vr_flatlook.cpp; archive/ROUND24.md, "Flat-screen look"): the window's 3D view only (not the HUD), never the eyes.
QVR_CVAR(vr_flat_tonemap, "1", CVAR_ARCHIVE)           // hidden (no menu row since 2026-11-11; console only, a weak-GPU escape): flat-screen tone mapping: the window's scene in floats, its brightest rolled off by the eyes' curve (vr_flat_grade_exposure before it) instead of clipped; 0: Quake's clamp
QVR_CVAR(vr_flat_bloom, "0.04", CVAR_ARCHIVE)           // flat-screen: glow around lamps, lava and flashes: strength (vr_bloom's threshold, size and weights; 0 off)
QVR_CVAR(vr_flat_grade, "1", CVAR_ARCHIVE)             // flat-screen colour grade: how much of it (0 off .. 1)
QVR_CVAR(vr_flat_grade_exposure, "1.25", CVAR_ARCHIVE) // ... brightness before the curve (1 unchanged)
QVR_CVAR(vr_flat_grade_contrast, "1.05", CVAR_ARCHIVE) // ... an S curve's slope at mid grey, black and white kept (1 none)
QVR_CVAR(vr_flat_grade_shadows, "0.1", CVAR_ARCHIVE)   // ... the darkest parts: below 0 crushed to black, above 0 lifted (-1 .. 1)
QVR_CVAR(vr_flat_grade_warmth, "0.5", CVAR_ARCHIVE)    // ... warm highlights and cool shadows (split tone; 0 none, below 0 the other way)
QVR_CVAR(vr_flat_grade_saturation, "1.05", CVAR_ARCHIVE) // ... colourfulness (1 unchanged, 0 grey)
QVR_CVAR(vr_flat_vignette, "0.3", CVAR_ARCHIVE | QVR_OWN)        // flat-screen vignette: the corners darkened by this much (0 off; not the headset's comfort vignette)
QVR_CVAR(vr_flat_vignette_size, "0.5", CVAR_ARCHIVE | QVR_OWN)   // ... how far in from the corners it reaches (0.05 .. 1)
QVR_CVAR(vr_flat_taa, "0", CVAR_ARCHIVE)               // flat-screen temporal anti-aliasing: the eyes' TAA (vr_temporal.cpp; vr_taa_sharpen, vr_taa_blend) on the window's view; the window drops its MSAA (vid_fsaa) while on
// The window's render scale (flatscale; vr_upscale.cpp, R_WarpScaleView): its 3D view drawn at this scale a side (0.25 .. 2; above 1 its scene targets are made larger) and brought to the window by vr_flat_upscale; the HUD and menus at the window's size. Replaced Ironwail's r_scale (an old r_scale N: 1/N with Nearest, configVersion 227).
QVR_CVAR(vr_flat_render_scale, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_flat_upscale, "1", CVAR_ARCHIVE)           // ... the upscale (vr_upscale's choices): 0 bilinear, 1 AMD FSR 1, 2 NVIDIA Image Scaling, 3 nearest (pixelated)
QVR_CVAR(vr_flat_upscale_sharpness, "0.5", CVAR_ARCHIVE) // ... its sharpening (FSR, NIS; DLSS: RCAS on its output), 0 none .. 1 most
// NVIDIA Reflex in flat-screen play (vr_reflex.cpp, vr_d3dbridge.cpp; TEMPORAL.md 9a): 0 off, 1 on, 2 on + boost (the GPU's clocks kept up). On: the window presents through a D3D12 flip swapchain (to the session's end; vr_d3dbridge.cpp), NVAPI's sleep mode limits the frames (host_maxfps's interval) and its markers measure the latency (vr_reflex_stats). Not in VR.
QVR_CVAR(vr_flat_reflex, "0", CVAR_ARCHIVE)
// HDR output in flat-screen play (vr_flathdr.cpp; flathdr): 1 Auto (on while Windows HDR is on for the window's screen: the window presents scRGB through the D3D12 bridge's flip swapchain), 0 Off (the SDR present as before). Needs Tone Mapping (vr_flat_tonemap) and an NVIDIA card (the bridge). Compatible with DLSS frame generation.
QVR_CVAR(vr_flat_hdr, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_flat_hdr_paperwhite, "200", CVAR_ARCHIVE)   // ... paper white in nits: the scene's 1.0 and the HUD, menus and console (scRGB 1.0 is 80 nits)
QVR_CVAR(vr_flat_hdr_peak, "0", CVAR_ARCHIVE)           // ... the brightest the picture's shoulder rolls up to, in nits (0: the screen's own peak, from Windows)
QVR_CVAR(vr_flat_hdr_force, "0", CVAR_NONE)             // test knob (Debug > Tools): HDR output as if Windows HDR were on (any screen, the hidden test window too), the peak vr_flat_hdr_peak or 1000 nits
QVR_CVAR(vr_nvidia_force_unavailable, "0", 0)           // tests: NVIDIA Reflex / DLSS unavailable for a forced reason on any machine: 1 not an NVIDIA card, 2 no GL_EXT_memory_object_win32 / semaphore_win32, 3 no nvapi64.dll, 4 NVAPI failing (Reflex), 5 no nvngx_dlss.dll, 6 no DLSS module (DLSS), 7 no nvngx_dlssg.dll, 8 a card without frame generation (Frame Generation) (0 off)
// NVIDIA DLSS in flat-screen play (vr_flat_upscale 4; vr_dlss.cpp, TEMPORAL.md 9a.7): the render size a side while it upscales (it overrides vr_flat_render_scale): 0 DLAA (1, antialiasing only), 1 Quality (0.667), 2 Balanced (0.58), 3 Performance (0.5), 4 Ultra Performance (0.333)
QVR_CVAR(vr_flat_dlss_mode, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_flat_dlss_jitter_sign, "1", 0)               // ... debug: the sign of the jitter handed to DLSS (1 the projection's offset as is, -1 negated)
// NVIDIA DLSS Frame Generation in flat-screen play (vr_dlssfg.cpp, TEMPORAL.md 9b): frames generated between the real ones while Upscaling is DLSS (it needs NVIDIA Reflex, forced on, and an RTX 40-series card or newer): 0 off, 1 2x, 2 3x, 3 4x (3x and 4x where the card can: RTX 50; else 2x). Paused while a menu or the console shows.
QVR_CVAR(vr_flat_dlss_fg, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flat_model_fov, "0", CVAR_ARCHIVE)         // flat-screen model FOV: the player's own models and what leaves them drawn at this field of view, in the same terms as fov (0: off, as the world's; flatplay::modelFov). Looks only. A tuning constant until 2026-11-30 (a tunables.cfg line for it still sets this)
// Temporal anti-aliasing in the eyes (vr_temporal.cpp, docs/vr-port/TEMPORAL.md): motion vectors, jitter, a per-eye history
QVR_CVAR(vr_taa, "0", CVAR_ARCHIVE)                    // 1: temporal anti-aliasing (replaces MSAA in the eyes)
QVR_CVAR(vr_taa_sharpen, "0.3", CVAR_ARCHIVE)          // sharpening after the resolve (0 off; 1 strong)
QVR_CVAR(vr_temporal_debug, "0", CVAR_NONE)            // 1: the motion vectors in the eyes; 2: the reactive mask and rejected history; 3: the reprojection test (vr_temporal_error)
QVR_CVAR(vr_gl_probe_fix, "0", CVAR_NONE)           // the probe's bisection on the world's bound-path draws (tonemap::probeState): 1 clip distances off, 2 culling off (the cache's GL_SetState not told)
QVR_CVAR(vr_gl_probe, "0", CVAR_NONE)               // 1: the next frame's eye framebuffers by numbers (completeness, the share not black at each stage: tonemap::glProbe), then 0; 2/3 also paint blue under the scene / red where nothing drew (glProbeDraw); 4 to 8 the world's data in green by a minimal program (glProbeWorld)
QVR_CVAR(vr_eyeshot, "0", CVAR_NONE)                // 1: save the next frame's eye images to <gamedir>/eyeshots (2: also the float scene, .pfm; 3: with the UI, as the headset shows it)
// Liquids (vr_water.cpp): 0 everywhere is Quake's look.
QVR_CVAR(vr_map_liquid_alpha, "0", CVAR_ARCHIVE)      // a map's own wateralpha, lavaalpha, slimealpha, telealpha (its worldspawn keys) win over r_wateralpha and the others (Ironwail's rule); 0: your settings always
QVR_CVAR(vr_water_waves, "1.5", CVAR_ARCHIVE)           // waves on water, slime and lava (normal-mapped, in the shader: the faces stay flat): strength
QVR_CVAR(vr_water_fresnel, "0.5", CVAR_ARCHIVE)         // water more see-through looking down, reflecting the room at grazing angles
QVR_CVAR(vr_teleporters, "1", CVAR_ARCHIVE)           // the whole see-through teleporter feature (vr_portals.cpp): 0 none of it runs, no gate is built or looked through and nothing goes through one - teleporters are Quake's plain ones exactly as before the feature (vr_portals and vr_portals_walk then do nothing). vr_slipgates until 2026-10-08
QVR_CVAR(vr_portals_debug_hide_own, "0", CVAR_NONE)   // debug: the player's own models (hands, guns, body, holsters, what the hands hold) and their shadows left out of the frame (VR_PortalDebugHideOwn): teleportrender_test.sh's mask of where they are drawn
QVR_CVAR(vr_portals_debug_split, "0", CVAR_NONE)   // debug: each frame, every entity drawn cut by a teleporter (vr_portals.cpp VR_PortalAlias): its place, the gate and how far through; -1 also the main hand's held object every frame, N>0 also entity N every frame; and each tossed or rigid thing's middle and velocity, and why a gate did not take it (VR_PortalToss)
QVR_CVAR(vr_portals_ai_test, "0", CVAR_NONE)          // disposable mock fixture controls (vr_portal_ai_test.qc)
QVR_CVAR(vr_portals_ai, "1", CVAR_ARCHIVE | QVR_RULE)            // monsters see and fire at one-hop player images; melee/navigation stay local
QVR_CVAR(vr_portals_monsters, "1", CVAR_ARCHIVE | QVR_RULE)      // with vr_portals_walk: monsters walk through every teleporter as players do, paired or out at a destination marker (id's maps); 0 (and an opening over a sill too high to step onto, e1m1's, or too low for the monster, archive/ROUND25.md "onewaytele"; and one stuck at the frame, vr_portals_monster_giveup) Quake's teleport, to the destination marker
QVR_CVAR(vr_portals_monster_giveup, "1", CVAR_ARCHIVE) // seconds a monster touching a teleporter's trigger may make no headway into its opening (too big for it, its box on the frame) before Quake's teleport takes it after all; 0: never
QVR_CVAR(vr_portals_unstick, "1", CVAR_NONE)          // debug, the safety net (vr_portals.cpp unstick): a player found in the wall behind a teleporter (his box in solid there, his torso by its plane over its aperture) is got out at once - carried on through the gate if his torso is past its plane and he fits there, else put back in front of it; 0 off (vr_portals_stuck prints the count)
QVR_CVAR(vr_portals_walk, "1", CVAR_ARCHIVE | QVR_RULE)          // ... walking and shooting through them is seamless (kept where you are, how you move and look, as the view through the gate shows; missiles and grenades too): 0 Quake's teleport
QVR_CVAR(vr_portals, "1", CVAR_ARCHIVE)               // teleporters show where they lead, for each visible gate and camera (vr_portals.cpp): how much of it, 0 Quake's shimmer
QVR_CVAR(vr_teleporter_pair_exits, "1", CVAR_ARCHIVE | QVR_RULE) // a gate whose destination stands in front of a gate of its size facing out (a two-way pair) comes out of that gate's face: 0 out at the destination marker, as built (vrteleporters: 48 units out, a gap)
QVR_CVAR(vr_portals_maxviews, "4", CVAR_ARCHIVE) // visible destination scenes per camera, 1..8
QVR_CVAR(vr_portals_recursion, "2", CVAR_ARCHIVE) // views within views: how many more gates deep a gate seen through a gate shows where it leads (0 none: its faces left out, as before; 1..3)
QVR_CVAR(vr_portals_recursion_views, "2", CVAR_ARCHIVE) // ... the gates shown so within a view through a gate, 1..8 (deeper: the nearest and largest alone)
QVR_CVAR(vr_portals_recursion_max, "4", CVAR_ARCHIVE) // ... at most this many views within views for an eye (the gate looked at most first), 0..64
QVR_CVAR(vr_portals_recursion_scale, "2", CVAR_ARCHIVE) // ... each gate deeper drawn at this many times fewer pixels a side (1..4; r_refdef.scale for that view)
QVR_CVAR(vr_teleporter_self_head, "1", CVAR_ARCHIVE) // your body seen through a teleporter has its head (the eyes' own views never draw it): 0 headless there too
QVR_CVAR(vr_teleporter_surface_size, "1", CVAR_ARCHIVE) // entrance shimmer's visual size; collision aperture is unchanged
QVR_CVAR(vr_teleporter_surface_opacity, "0.5", CVAR_ARCHIVE) // entrance shimmer's share over the portal view
QVR_CVAR(vr_teleporter_surface_fade, "0.3", CVAR_ARCHIVE) // ... fading out over the eye's last metres to the gate's plane (gone at the crossing: no step of light), 0 never
QVR_CVAR(vr_water_reflections, "1", CVAR_ARCHIVE)     // water and slime reflect the room round them (a cube map of the world made at the surface near you, vr_envmap.cpp): strength, 0 a plain sheen
QVR_CVAR(vr_water_refraction, "1.5", CVAR_ARCHIVE)      // what is under translucent water bent by the waves (needs r_oit 1; with anti-aliasing the scene is resolved for it first): strength
QVR_CVAR(vr_water_glints, "1.5", CVAR_ARCHIVE)          // light glinting off the waves: strength
QVR_CVAR(vr_water_lava_glow, "1", CVAR_ARCHIVE)       // lava glows (brighter where hot, a slow pulse; blooms): strength
QVR_CVAR(vr_water_caustics, "1", CVAR_ARCHIVE)      // dappled light on what is under water: strength
QVR_CVAR(vr_water_underwater, "1", CVAR_ARCHIVE)      // with your head in a liquid: its fog and tint, a little blur (0: Quake's colour shift)
QVR_CVAR(vr_water_wobble, "1", CVAR_ARCHIVE)          // ... and a slow wobble of the view (0 off, for comfort)
QVR_CVAR(vr_water_geo_waves, "1", CVAR_ARCHIVE)       // real waves: the level liquid surfaces cut into a grid whose vertices rise and fall with long swells
QVR_CVAR(vr_water_geo_amplitude, "8", CVAR_ARCHIVE)   // ... their height in units (water's; lava's more, slime's less)
QVR_CVAR(vr_water_foam, "1", CVAR_ARCHIVE)            // shoreline foam where water meets walls, steps and things standing in it (slime: a scum, lava: a hot rim): 0 off .. 2, every liquid's
// Each liquid's foam (vr_water.cpp foamLook, vr_glsl.h LiquidFoam; archive/ROUND22.md, "Shoreline foam: per liquid, breathing,
// particles"): water's vr_water_foam_*, lava's vr_lava_foam_*, slime's vr_slime_foam_* (teleports have none).
QVR_CVAR(vr_water_foam_on, "1", CVAR_ARCHIVE)         // water's foam: 1 on, 0 off
QVR_CVAR(vr_water_foam_opacity, "0.5", CVAR_ARCHIVE)  // ... how opaque it is (0..1.5, times)
QVR_CVAR(vr_water_foam_particles, "1", CVAR_ARCHIVE)  // ... foam particles along the shore (vr_particles.cpp shoreFoam): how many (0 off .. 4; 1 about 15 a second for each 100 units of shore near you)
QVR_CVAR(vr_lava_foam_on, "1", CVAR_ARCHIVE)          // lava's foam (a molten crust at the rock), as water's above
QVR_CVAR(vr_lava_foam_opacity, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_lava_foam_particles, "1.5", CVAR_ARCHIVE)
QVR_CVAR(vr_slime_foam_on, "1", CVAR_ARCHIVE)         // slime's foam (a green scum), as water's above
QVR_CVAR(vr_slime_foam_opacity, "0.8", CVAR_ARCHIVE)
QVR_CVAR(vr_slime_foam_particles, "1.5", CVAR_ARCHIVE)
QVR_CVAR(vr_water_blood, "1", CVAR_ARCHIVE)           // blood in water and slime: dark red clouds spreading on the surface where something bled into it (vr_water.cpp, LiquidBlood): strength, 0 off .. 2
QVR_CVAR(vr_water_blood_time, "30", CVAR_ARCHIVE)     // ... seconds a cloud takes to fade (2..120)
QVR_CVAR(vr_heat_haze, "1", CVAR_ARCHIVE)             // heat haze (vr_haze.cpp): the air shimmering over lava, round explosions and over flames: 0 off .. 1
QVR_CVAR(vr_heat_haze_half, "0", CVAR_ARCHIVE)        // ... the scene it bends copied at half size (1: a quarter of the cost over lava, half in fire; the image inside the haze a little softer: the graphics presets below High) or full size (0, default: High and Ultra; his notes 2026-10-26); a multisampled scene is always copied full size
QVR_CVAR(vr_water_ripples, "1", CVAR_ARCHIVE)         // ripples: rings of waves spreading from splashes, wading and strokes, in the lighting and (with the real waves' grid) the geometry
QVR_CVAR(vr_water_ripple_amplitude, "16", CVAR_ARCHIVE)   // ... how high they rise in the geometry (with the real waves' grid), units for a hand's slap (a shot's about half, a body's two to three times)
QVR_CVAR(vr_water_ripple_normal, "0.75", CVAR_ARCHIVE)    // ... how steep they look in the lighting, times the geometry's slope (1: as the shape; 0: the shape only)
QVR_CVAR(vr_water_ripple_speed, "32", CVAR_ARCHIVE)   // ... how fast the rings spread, units/s (the crests run through them twice as fast; lava's a third, slime's 0.7)
QVR_CVAR(vr_water_ripple_decay, "2", CVAR_ARCHIVE)    // ... seconds for them to die down to a third
QVR_CVAR(vr_water_ripple_wavelength, "24", CVAR_ARCHIVE) // ... units between crests (in the geometry from 2 grid cells up, fully from 3; the lighting also has ones a third as long)
QVR_CVAR(vr_water_ripple_max, "32", CVAR_ARCHIVE)       // ... how many at once, at most (1..32; a new one takes the weakest's place)
// Grass (vr_grass.cpp): procedural 3D Quake-style grass blades on mossy/grassy floor surfaces (and aquatic kelp underwater),
// instanced on the GPU with baked lightmap shading and real-time bending from wind, entities, props, ragdolls and blasts.
// Off by default on Quest standalone (#ifdef __ANDROID__) to preserve mobile GPU headroom.
#ifdef __ANDROID__
#define QVR_GRASS_DEFAULT "0"
#else
#define QVR_GRASS_DEFAULT "1"
#endif
QVR_CVAR(vr_grass, QVR_GRASS_DEFAULT, CVAR_ARCHIVE)          // 3D grass on grassy/mossy floor surfaces (0 off, 1 on; off by default on Quest standalone)
#undef QVR_GRASS_DEFAULT
// Options > Display and Graphics > Grass (grassmenu, his words 2026-12-04: one row "between Off, Low, Medium, High"): a
// menu wrapper over vr_grass and vr_grass_quality, never saved: 0 Off (vr_grass 0), 1 Low, 2 Medium, 3 High (vr_grass 1,
// vr_grass_quality 0/1/2). Its default is theirs (Off on Quest standalone, Medium elsewhere).
#ifdef __ANDROID__
#define QVR_MENU_GRASS_DEFAULT "0"
#else
#define QVR_MENU_GRASS_DEFAULT "2"
#endif
QVR_CVAR(vr_menu_grass, QVR_MENU_GRASS_DEFAULT, CVAR_NONE)
#undef QVR_MENU_GRASS_DEFAULT
QVR_CVAR(vr_grass_density, "1.5", CVAR_ARCHIVE)                // grass blade density multiplier (0.2..2.5; triggers rebuild when changed)
QVR_CVAR(vr_grass_quality, "1", CVAR_ARCHIVE)                // blade mesh detail: 0 Low (1-seg tri), 1 Medium (2-seg curved), 2 High (3-seg curved)
QVR_CVAR(vr_grass_distance, "2400", CVAR_ARCHIVE)            // how far grass is drawn, Quake units (250..3600; thinner and wider past vr_grass_thin_start, into the ground's colour at the end)
QVR_CVAR(vr_grass_height, "1", CVAR_ARCHIVE)                 // grass blade height multiplier (0.4..2.0)
QVR_CVAR(vr_grass_wind, "1", CVAR_ARCHIVE)                   // ambient wind / underwater current sway strength (0..2.5)
QVR_CVAR(vr_grass_interact, "1", CVAR_ARCHIVE)               // real-time bending from players, enemies, props, ragdolls, shots and explosions (0 off, 1 on)
QVR_CVAR(vr_grass_sound, "1", CVAR_ARCHIVE)                  // grasssound: quiet rustles moving through grass and a soft crush landing or lying on it (0 off; tuning: Debug > Tunables > Sound > Grass)
QVR_CVAR(vr_grass_sound_debug, "0", CVAR_NONE)               // 1: each grass sound (and each one dropped) printed: its source, place, grass, speed, volume
// Ambient (ambshafts, his request 2026-12-05): light shafts and dust motes (vr_amb_shafts.cpp, vr_amb_motes.cpp), Options >
// Display and Graphics > Ambient. 0 Off, 1 Low, 2 Medium, 3 High; Off on Quest standalone (mobile GPU headroom).
#ifdef __ANDROID__
#define QVR_AMB_SHAFTS_DEFAULT "0"
#else
#define QVR_AMB_SHAFTS_DEFAULT "2"
#endif
QVR_CVAR(vr_amb_shafts, QVR_AMB_SHAFTS_DEFAULT, CVAR_ARCHIVE) // light shafts: beams under sky openings, spot lights' cones, glows round torches and over lava (Low: the sky's only; High: also the dynamic lights')
QVR_CVAR(vr_amb_motes, QVR_AMB_SHAFTS_DEFAULT, CVAR_ARCHIVE)  // dust motes drifting in the light (shafts, your torch's beam, round lamps), ash near fire, lava and after explosions
#undef QVR_AMB_SHAFTS_DEFAULT
QVR_CVAR(vr_rain, "1", CVAR_ARCHIVE) // Weather Effects (vr_weather.hpp): 1 Authored + Random (a map's own weather, quakevr/data/weather.txt; a map without any: random weather, data/weather_random.txt), 2 Authored Only, 3 Always Random (the file's ignored), 0 off: none seen or heard (an old config's 0/1: off / the default)
QVR_CVAR(vr_weather_seed, "0", CVAR_NONE | QVR_RULE) // the random weather's seed (vr_weather.hpp): the server's map content seed (vr_srvrandom.hpp mapSeed), set at each map load and sent to its guests, so all in a game see the same; 0: the map's name alone
QVR_CVAR(vr_storm_flashes, "2", CVAR_ARCHIVE) // the flashes of a map's storm (data/weather.txt, vr_lightning.hpp): 2 full, 1 soft (one slow dim swell, no flicker), 0 none; the thunder stays
// cltidy7 (his ask 2026-12-05): Off on Quest standalone (mobile GPU headroom), All Lights elsewhere.
#ifdef __ANDROID__
#define QVR_GRASS_SHADOWS_DEFAULT "0"
#else
#define QVR_GRASS_SHADOWS_DEFAULT "2"
#endif
QVR_CVAR(vr_grass_shadows, QVR_GRASS_SHADOWS_DEFAULT, CVAR_ARCHIVE) // grassshade2: the grass casts shadows: 0 Off, 1 your flashlight's, 2 every shadowed dynamic light's (experimental; Debug > Tunables > Grass: radius, blades, lights; Off on Quest standalone)
#undef QVR_GRASS_SHADOWS_DEFAULT
#ifdef __ANDROID__
#define QVR_GRASS_GROUT_DEFAULT "0"
#else
#define QVR_GRASS_GROUT_DEFAULT "1"
#endif
QVR_CVAR(vr_grass_grout, QVR_GRASS_GROUT_DEFAULT, CVAR_ARCHIVE) // small weeds now and then in tiled and brick floors' grout lines (grassgrout): 0 off, 1 low (shipped on PC; off on Quest standalone), 2 medium, 3 high (with Grass on; Advanced Settings > Graphics > Grass: Grout Weeds)
#undef QVR_GRASS_GROUT_DEFAULT
QVR_CVAR(vr_grass_map_show, "0", CVAR_NONE)              // Debug > Grass: Show the Bend Map: the blades dimmed and tinted by the bend map (red crush, green push, blue springing back)
QVR_CVAR(vr_grass_burn_show, "0", CVAR_NONE)             // Debug > Grass: Show the Burn Map: the blades dimmed, orange where burnt (vr_grassburn.cpp)
QVR_CVAR(vr_grass_grout_show, "0", CVAR_NONE)            // Debug > Grass: Grout Mask: a short magenta stub on every grout-line texel within 160 u of the player (the mask the weeds grow on; rebuilt when set)
QVR_CVAR(vr_grass_marks_file, "grass_textures.txt", CVAR_NONE) // the texture marks file in quakevr/ (Debug > Grass; tests use their own)
// Ambient life (ambwebs, his words 2026-12-05: "highly customizable and toggleable ... highly efficient and performant like
// we did for the grass"): Options > Display and Graphics > Ambient, each 0 Off, 1 Low, 2 Medium, 3 High. Low on the Quest.
#ifdef __ANDROID__
#define QVR_AMB_WEBS_DEFAULT "1"
#define QVR_AMB_FLIES_DEFAULT "1"
#else
#define QVR_AMB_WEBS_DEFAULT "2"
#define QVR_AMB_FLIES_DEFAULT "2"
#endif
QVR_CVAR(vr_amb_webs, QVR_AMB_WEBS_DEFAULT, CVAR_ARCHIVE)   // cobwebs in dark corners, door frames and between close beams; torn passing through, burnt by fire (vr_amb_webs.cpp; tuning: Debug > Tunables > Graphics > Ambient > Cobwebs)
QVR_CVAR(vr_amb_flies, QVR_AMB_FLIES_DEFAULT, CVAR_ARCHIVE) // flies buzzing round corpses and gibs a few seconds after they come to rest; scattered by movement (vr_amb_flies.cpp; tuning: Debug > Tunables > Graphics > Ambient > Flies)
#undef QVR_AMB_WEBS_DEFAULT
#undef QVR_AMB_FLIES_DEFAULT
QVR_CVAR(vr_amb_webs_show, "0", CVAR_NONE)  // Debug > Ambient > Cobwebs: every web drawn bright and opaque (where they are; torn ones red)
QVR_CVAR(vr_amb_flies_show, "0", CVAR_NONE) // Debug > Ambient > Flies: the flies drawn big and red (where the swarms are)
// Hanging moss and roots (ambmoss, vr_amb_moss.cpp): strands under ledges, ceilings, arch lips and beams of rock, brick,
// wood and dirt textures. Options > Display and Graphics > Ambient > Hanging Moss: 0 Off, 1 Low, 2 Medium, 3 High
// (density, length, distance). Low on Quest standalone (#ifdef __ANDROID__; questprof measured e1m3 on the Quest 3 at 0.9: Low
// +0.10 ms GPU, +0.06 CPU; Medium +0.36 GPU, +0.57 CPU).
#ifdef __ANDROID__
#define QVR_MOSS_DEFAULT "1"
#else
#define QVR_MOSS_DEFAULT "2"
#endif
QVR_CVAR(vr_moss, QVR_MOSS_DEFAULT, CVAR_ARCHIVE)            // hanging moss and roots: 0 Off, 1 Low, 2 Medium, 3 High
#undef QVR_MOSS_DEFAULT
QVR_CVAR(vr_moss_show, "0", CVAR_NONE)                       // Debug > Ambient > Moss: strands tinted by kind (moss green, roots orange, falling pieces red)
QVR_CVAR(vr_positional_damage, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_hit_head_priority, "1", CVAR_ARCHIVE | QVR_RULE)      // where the contacted point lies in more than one body zone, the head's zone decides it (0: the limb/leg zones claim it first)
QVR_CVAR(vr_headshot_sound, "1", CVAR_ARCHIVE | QVR_OWN)      // volume of the tick on a headshot (0 off)
QVR_CVAR(vr_climb_min_height, "30", CVAR_ARCHIVE | QVR_RULE)     // units above the feet a ledge must be to take hold of
QVR_CVAR(vr_climb_fling, "1", CVAR_ARCHIVE | QVR_RULE)           // how much letting go flings you with the hands' motion (capped; 0 none)
QVR_CVAR(vr_climb_momentum, "1", CVAR_ARCHIVE | QVR_RULE)        // (climbmomentum, a player's note 2026-12-11) letting go of a ledge mid-pull keeps the body's own pull at its peak (vr_climbfling_*: its window, scale, lift and caps); 0: the old fling (the hands' throw speed, 200 units/s at most, 150 up)
QVR_CVAR(vr_climb_push, "1", CVAR_ARCHIVE | QVR_RULE)            // Automatic Mantling (climbmomentum, vrmantle): a hand or a held weapon pushed down onto a real ledge's top near the chest holds it without the grip (pushing down lifts you, mantles you over; vr_climbpush_*); 0: only a gripping empty hand climbs
QVR_CVAR(vr_climb_push_weapons, "1", CVAR_ARCHIVE | QVR_RULE)    // ... only for a hand holding a weapon (an empty hand grips; his VR note 2026-12-12)
QVR_CVAR(vr_climb_push_water, "0", CVAR_ARCHIVE | QVR_RULE)      // ... only while in water, waist deep or more (both ticked: both must hold)
QVR_CVAR(vr_climb_push_strict, "1", CVAR_ARCHIVE | QVR_RULE)     // ... Strictness: scales every condition of the push together (the speed down, straight down, the palm or weapon angle, over the lip, the reach); lower is easier
QVR_CVAR(vr_climb_blast_letgo, "30", CVAR_ARCHIVE | QVR_RULE)   // a blast this strong (damage) or more knocks you off a hold: you let go and it throws you (0: never); an enemy shove always does
QVR_CVAR(vr_climb_leniency, "2.5", CVAR_ARCHIVE | QVR_RULE)       // cm: how far from a hold a grip still takes it (the nearest one this close; 0: the hand touching it, vr_climb_touch)
QVR_CVAR(vr_climb_ladders, "1", CVAR_ARCHIVE | QVR_RULE)          // AD support: a ladder's volume (Arcane Dimensions' trigger_ladder: QC .vr_climb_ladder) is climbed hand over hand by its real rungs, or anywhere in it with no rung within reach (vr_climb.cpp ladderHold); with this off, AD's own jump-to-climb (vr_ad_player.qc VR_AD_LadderManual)
QVR_CVAR(vr_climb_leniency_air, "4.5", CVAR_ARCHIVE | QVR_RULE)   // cm: and this much further in mid-air (neither on the ground nor holding on: after a jump, falling)
QVR_CVAR(vr_climb_air_grab_time, "0.325", CVAR_ARCHIVE | QVR_RULE) // s: a grip pressed at no hold keeps looking for one this long while it stays pressed, in the air (a ledge jumped at: taken as the hand comes over or down onto it; 0: only at the press)
QVR_CVAR(vr_climb_mantle_grunt, "0.6", CVAR_ARCHIVE | QVR_RULE) // volume (0..1) of the player's grunt as a mantle pulls him up onto a ledge (which: vr_climb_mantle_grunt_sound); 0 off
QVR_CVAR(vr_climb_mantle_grunt_sound, "4", CVAR_ARCHIVE | QVR_OWN) // the mantle's grunt (vr_climb.cpp mantleGrunts): 0 the jump's (player/plyrjmp8.wav), 1 a hard landing's (player/land2.wav), 2 the jump's deeper, 3 a hard landing's deeper (both made from id's as they load), 4 a short pain grunt (player/pain2.wav)
QVR_CVAR(vr_climb_mantle_height, "20", CVAR_ARCHIVE | QVR_RULE) // units: holding a ledge, a mantle starts only once the head (the eyes) is this far above its top (and a hand has pulled down 8 units): lean up and down over a ledge under it without mantling (0..40; 8 before, though at a chest-high lip the pull's 8 units brought the head to 15 first)
QVR_CVAR(vr_climb_mantle_trigger, "0", CVAR_ARCHIVE | QVR_RULE) // what starts a mantle once you are high enough for one (the head vr_climb_mantle_height over the ledge's top, a hand pulled down 8 units): 0 being there (at once), 1 letting go of the ledge there (the last holding hand's grip; let go lower, you drop as ever), 2 a jump pressed there, 3 either (vr_climb.cpp triggeredMantle; flatscreen play's ladder tops and flat mantle keep their own)
QVR_CVAR(vr_climb_mantle_slope, "40", CVAR_ARCHIVE | QVR_RULE)  // degrees: the steepest top a mantle stands you on (vr_climb.cpp findMantleSloped: tried when the level search finds none; 0..60, 0: level tops only; Quake walks up to about 45)
QVR_CVAR(vr_climb_touch, "4.5", CVAR_ARCHIVE | QVR_RULE)        // cm: the hand this close to a ledge's top or the face under its lip touches it (the whole reach at leniency 0)
QVR_CVAR(vr_climb_over_top, "16", CVAR_ARCHIVE | QVR_RULE)      // units: a hand over a ledge's top still holds it this far in from the drop (as far as the top goes)
QVR_CVAR(vr_climb_slide, "1", CVAR_ARCHIVE | QVR_RULE)          // a holding hand the body can't follow along the ledge (past the arm's reach, a wall) slides along it, the drawn hand staying on the controller (0: it stays put, the two drift apart)
QVR_CVAR(vr_climb_overhang_stretch, "16", CVAR_NONE) // units a hanging body's arms may stretch past their reach under an overhang (the box under a floating platform: pushing away takes it out from under; 0: no stretch)
QVR_CVAR(vr_climb_hand_out, "10", CVAR_ARCHIVE | QVR_OWN)      // cm: the drawn hand on its hold moved towards you (off the lip; negative: deeper), display only
QVR_CVAR(vr_climb_hand_up, "-10.5", CVAR_ARCHIVE | QVR_OWN)        // cm: and up (negative: down), display only
QVR_CVAR(vr_climb_hand_side, "7.5", CVAR_ARCHIVE | QVR_OWN)    // cm: and along the edge, outwards (the main hand right, the off hand left), display only
QVR_CVAR(vr_climb_free_hand, "1", CVAR_ARCHIVE | QVR_RULE)      // (climbhands, his flat note 2026-12-03) a rope, pole, chain or ladder is taken only with a hand free: an empty hand, or the off hand on a weapon held in both hands (it lets go of it, vr_climb_2h_release_time); a weapon (or anything) in each hand: no climb, a hint (vr_climb.cpp climbHandFree; 0: either way, the flat hands keep their weapons on it)
QVR_CVAR(vr_climb_hand_turn_blend, "0.15", CVAR_ARCHIVE | QVR_OWN) // a hand on a hold turned as the hold has it (0: facing it, vr_climb_hand_pitch/yaw/roll) or as its controller (1), display only
QVR_CVAR(vr_climb_hand_pitch, "60", CVAR_ARCHIVE | QVR_OWN)    // degrees: the hand on a hold (facing it: at 0 the palm down on the top, the knuckles towards the ledge; 90: the palm against the face under the lip, the knuckles up) tilted knuckles up, display only
QVR_CVAR(vr_climb_hand_yaw, "10", CVAR_ARCHIVE | QVR_OWN)      // degrees: and turned, the knuckles towards the other hand (mirrored), display only
QVR_CVAR(vr_climb_hand_roll, "0", CVAR_ARCHIVE | QVR_OWN)      // degrees: and rolled about the knuckles' way, the thumb's side up (mirrored), display only
QVR_CVAR(vr_climb_rung_grip, "1", CVAR_ARCHIVE | QVR_OWN)      // (tutorial, his VR note 2026-11-26) a hand on a thin round rung (vr_climb_rung_max thick, round: vr_climb.cpp findRung) drawn gripping it, the rung through the fist as a level pole's; 0 on top of it as on a ledge; VR and flat, display only
QVR_CVAR(vr_climb_props, "1", CVAR_ARCHIVE | QVR_RULE)          // the edges of solid physics props (crates, barrels, explosive boxes, their stacks) are holds too, as they lie now (vr_climb.cpp "Holds on props")
QVR_CVAR(vr_climb_prop_mass, "60", CVAR_ARCHIVE)     // kg: a prop at least this heavy (or pinned) holds like the level (the hold follows it, the pull doesn't move it); lighter, the hands' pull goes into it (vr_climb_prop_pull) and it tips or slides (large crate 65, explosive box 80.5; small crate 40, barrel 30)
QVR_CVAR(vr_climb_prop_min_height, "36", CVAR_ARCHIVE | QVR_RULE) // units above the feet a prop's ledge must be to take hold of from the ground (lower: the grip carries the prop instead: a small crate, 32; a large one lying on its side, 40, is a hold); hanging or in the air, vr_climb_min_height as any ledge
QVR_CVAR(vr_climb_prop_leniency, "15", CVAR_ARCHIVE | QVR_RULE) // cm: a prop's ledge (a crate's top edge) is taken this much further than Grab Leniency (a hand near it; elsewhere on the prop the grip picks it up)
QVR_CVAR(vr_climb_mover_crush, "0", CVAR_ARCHIVE)    // a hold on a moving brush (a plat, a train, a door) whose ride carries you into something: 0 the hand lets go (you fall); 1 you hold on and block it, as anything in its way (Quake's crush rules: it hurts you, a door or plat goes back)
QVR_CVAR(vr_debug_ledges, "0", CVAR_NONE)             // the ledge map (vr_ledges.cpp) drawn round you: lips green (on brush models pink), a tick out every 8 units (yellow: the drop starts further out, past a trim or a rung below), the top's depth in (grey); 1: within 512 units, more: that many
QVR_CVAR(vr_climb_stamina, "1", CVAR_ARCHIVE | QVR_RULE)         // hanging from a hold tires you: stamina from the parry/shove/strike pool (vr_parry_stamina_max) drains while a hand holds and your feet are on nothing, none comes back meanwhile, and at none the hands let go (vr_climb.cpp "Climbing stamina")
QVR_CVAR(vr_climb_stamina_slip, "0", CVAR_ARCHIVE | QVR_RULE)    // s: with none left, 0 the hands let go at once; more: they can't pull you up, you sink to straight arms and they slip off after this long
// Tired arms shake (vr_fatigue.cpp; archive/ROUND21.md, "Tired arms: shaking and heavy hands"): looks only, the drawn hands, arms and
// what they hold; the game's hands, the aim and the shots stay steady.
QVR_CVAR(vr_fatigue_shake, "0.6", CVAR_ARCHIVE | QVR_RULE)       // cm the drawn hands shake by at most with no stamina left (0: no moving shake)
QVR_CVAR(vr_fatigue_shake_angle, "1.5", CVAR_ARCHIVE | QVR_RULE) // degrees they turn by at most with none left (0: no turning shake)
QVR_CVAR(vr_fatigue_shake_always, "0", CVAR_ARCHIVE | QVR_RULE)  // 0: only while a hand holds a ledge or a rung; 1: whenever tired
// Hits knock the hands (vr_painknock.cpp; archive/ROUND21.md, "Pain feedback: hits knock the hands"): looks only, both drawn hands
// pushed away from the hit, more the one on its side, and eased back; the aim and the shots stay steady.
QVR_CVAR(vr_pain_knock, "1", CVAR_ARCHIVE | QVR_RULE)             // being hit knocks the drawn hands, arms and what they hold
QVR_CVAR(vr_pain_knock_strength, "0.6", CVAR_ARCHIVE | QVR_RULE)     // cm the hands are pushed for each point of damage (armour's share too), for small hits (0.75 before config 89)
QVR_CVAR(vr_pain_knock_max, "8.5", CVAR_ARCHIVE | QVR_RULE)       // cm harder hits curve towards (a rocket nearly; hits in quick succession add up to no more; 10 before config 89)
QVR_CVAR(vr_pain_knock_time, "0.3", CVAR_ARCHIVE | QVR_RULE)       // s the knock takes: out, held a moment, eased back (0.35 before config 89)
QVR_CVAR(vr_pain_knock_tip, "3", CVAR_ARCHIVE | QVR_RULE)         // degrees the hands (and what they hold) tip up for each cm they are knocked
QVR_CVAR(vr_pain_knock_seen, "1", CVAR_ARCHIVE | QVR_RULE)        // 1: the knock's size is what you see: turned across the line from your eyes to each hand (a hit from ahead lifts them, from the side throws them sideways), its move towards or away from your eyes kept on top; 0: straight away from the hit and up (from ahead nearly all of it towards your eyes, where it barely shows)
QVR_CVAR(vr_climb_debug, "0", CVAR_NONE)              // print holds, releases and mantles (2: and "climbtrace" and "climbreach" lines every frame: the body, the hands, the pull, the holds' reach; 3: the shoulders, estimated and drawn)
QVR_CVAR(vr_climb_debug_drawn, "0", CVAR_NONE)        // 1: a "climbdrawn:" line a hand after each climb: how deep its drawn fist, weapon and forearm were in the level, its largest step, when it was back (vr_climbdrawn.cpp); 2: a line a frame too
QVR_CVAR(vr_swim, "1", CVAR_ARCHIVE | QVR_RULE)                  // VR swimming: the stick slows in water, strokes of the hands move you
QVR_CVAR(vr_swim_shallow_speed, "0.85", CVAR_ARCHIVE | QVR_RULE) // the stick's speed with the feet in water,
QVR_CVAR(vr_swim_wade_speed, "0.6", CVAR_ARCHIVE | QVR_RULE)     // waist deep standing on the bottom,
QVR_CVAR(vr_swim_stick_speed, "0.25", CVAR_ARCHIVE | QVR_OWN)    // and swimming (deeper, or off the bottom)
QVR_CVAR(vr_swim_stroke_assist, "0.5", CVAR_ARCHIVE | QVR_RULE)  // strokes push this much more towards where the stick points (and as much less against it)
QVR_CVAR(vr_water_jump, "0", CVAR_ARCHIVE | QVR_RULE)            // Quake's jump out of water: swimming against an edge with room over it lifts you out (0: climb out with the hands; game client.cpp)
QVR_CVAR(vr_cfg_version, "0", CVAR_ARCHIVE)           // the changed defaults this config has taken (vr_cvars.cpp; 218 and later: a sparse config, written only with the vr_ settings changed from their defaults)
QVR_CVAR(vr_swim_stroke, "10", CVAR_ARCHIVE | QVR_RULE)          // how strongly a hand pushing the water moves you (per second, at a brisk stroke: slower less)
QVR_CVAR(vr_swim_stroke_min, "1", CVAR_ARCHIVE | QVR_RULE)     // metres/second a hand must move to push
QVR_CVAR(vr_swim_palm, "0.8", CVAR_ARCHIVE | QVR_RULE)           // how much it matters that the palm, not the edge, meets the water
QVR_CVAR(vr_swim_max_speed, "400", CVAR_ARCHIVE | QVR_RULE)      // units/second strokes can reach
QVR_CVAR(vr_swim_look, "0.3", CVAR_ARCHIVE | QVR_RULE)           // how much of a stroke's push sideways of where you look is lost (you swim where you look)
QVR_CVAR(vr_swim_recovery, "0.05", CVAR_ARCHIVE | QVR_RULE)       // how much a hand going edge first (the recovery, for the next stroke) pushes
QVR_CVAR(vr_swim_glide, "0.7", CVAR_ARCHIVE | QVR_RULE)          // how much of the water's friction is taken away while swimming, so you glide between strokes
QVR_CVAR(vr_swim_power_threshold, "1.1", CVAR_ARCHIVE | QVR_RULE) // m/s a stroke's peak hand speed must pass to propel at all (intent: a relaxed return does nothing; 0 off)
QVR_CVAR(vr_swim_power_knee, "0.5", CVAR_ARCHIVE | QVR_RULE)     // m/s above the threshold over which a stroke fades in to full power (0: all or nothing)
QVR_CVAR(vr_swim_power_whole, "1", CVAR_ARCHIVE | QVR_RULE)      // 1: a stroke passing the threshold counts whole (its start too); 0: only from the moment it passes
QVR_CVAR(vr_swim_intent_memory, "1.5", CVAR_ARCHIVE | QVR_RULE)  // seconds a hand remembers its last full stroke's direction (0 off)
QVR_CVAR(vr_swim_reverse_damp, "0.85", CVAR_ARCHIVE | QVR_RULE)  // how much a weaker stroke against the remembered one is damped (0..1)
QVR_CVAR(vr_swim_reverse_speed, "1", CVAR_ARCHIVE | QVR_RULE)    // a stroke against the remembered one counts fully from this fraction of its peak speed (1.2: 20% faster); 0.3 less: damped fully
QVR_CVAR(vr_swim_flat_exp, "1.5", CVAR_ARCHIVE | QVR_RULE)         // how sharply the palm's flatness matters (1 linear, 2-3: only a really flat palm pushes fully)
QVR_CVAR(vr_swim_speed_exp, "2", CVAR_ARCHIVE | QVR_RULE)        // push over hand speed: 1 linear, 2 as water's drag (fast strokes outweigh slow ones more), up to 3
QVR_CVAR(vr_swim_palm_dir, "0.8", CVAR_ARCHIVE | QVR_RULE)         // 0: the push goes against the hand's motion; 1: along the palm's facing (sweeping palms-in pushes sideways)
QVR_CVAR(vr_swim_against_palm, "0.25", CVAR_ARCHIVE | QVR_RULE) // how much a stroke counts with the back of the hand leading (moving away from where the palm faces; 1: as a palm stroke)
QVR_CVAR(vr_swim_stroke_pitch, "-10", CVAR_ARCHIVE | QVR_RULE)     // degrees each stroke's push is tilted up (negative: down) in its own vertical plane, last of all (NOTES.md vrstart_2026-10-02_15-17-43)
QVR_CVAR(vr_air_supply, "2.5", CVAR_ARCHIVE | QVR_RULE)        // the breath under water before drowning, times Quake's 12 seconds (1 to 4; biosuit and wetsuit as ever)
QVR_CVAR(vr_swim_debug, "0", CVAR_NONE)               // print each stroke: peak speed, power gate, reverse damping and the push it gave
QVR_CVAR(vr_sword_damage_mult, "1.1", CVAR_ARCHIVE | QVR_RULE)   // a knight's sword: its swing's damage over the axe's
QVR_CVAR(vr_dagger_damage, "0.6", CVAR_ARCHIVE | QVR_RULE)       // the dagger: its blows' damage times the knight's sword's (its stabs', its throws'; an armed grunt's)
QVR_CVAR(vr_crowbar_damage, "20", CVAR_ARCHIVE | QVR_RULE)       // the crowbar (QC vr_crowbar.qc): a blow's base damage (the axe's; a knight's sword's 30; 25 before round 21's Weapon Damage), its hook's x1.2
// Weapon Damage (Options > Combat > Weapon Damage; QC VR_WpnDmg): each weapon's base damage, id's (or the mission
// packs') as shipped. A gun's or a projectile's applies to players' (and bots') shots only: monsters and traps firing the
// same keep id's. Melee: before the blow's speed, the weight's curve and Melee's Damage Multiplier.
QVR_CVAR(vr_dmg_shotgun, "5", CVAR_ARCHIVE | QVR_RULE)          // basic shotgun: 6 pellets per shot, 48 DPS at the default cadence
QVR_CVAR(vr_dmg_nail, "9", CVAR_ARCHIVE | QVR_RULE)             // the nailgun: a nail's
QVR_CVAR(vr_dmg_super_nail, "18", CVAR_ARCHIVE | QVR_RULE)      // the super nailgun: a nail's
// The flare gun (QC vr_flaregun.qc; Combat > Weapon Damage > Flare Gun): disposable, two flares (one a barrel), then
// spent and thrown away. A flare sets what it hits on fire (Quake VR's burning; an explosive box goes off), sticks in a wall
// or the floor burning red, or, fired up into the air, drifts down slowly lighting a wide area.
QVR_CVAR(vr_flare_stick_time, "25", CVAR_ARCHIVE | QVR_OWN)     // s a flare stuck in a wall or lying on the floor burns
QVR_CVAR(vr_flare_air_time, "15", CVAR_ARCHIVE | QVR_RULE)       // s a flare fired into the air burns as it drifts down
QVR_CVAR(vr_flare_air_fall, "20", CVAR_ARCHIVE | QVR_RULE)       // units a second it sinks, drifting (its chute)
QVR_CVAR(vr_flare_burn, "1", CVAR_ARCHIVE | QVR_RULE)            // 1: a flare sets what it hits on fire (monsters, corpses, crates; an explosive box goes off)
// The nail pistol (QC vr_nailpistol.qc; Combat > Weapon Damage > Nail Pistol): one-handed, semi-automatic (a shot a pull
// of the trigger), a magazine in its grip fed from your nails (immersive reloading: ejected, a new one from the pouch,
// slapped in), fast precise nails.
QVR_CVAR(vr_nailpistol_speed, "4765.5", CVAR_ARCHIVE | QVR_RULE)    // its nails' speed, units a second (the nailgun's vr_nail_speed), plus the hand's (3530 x 1.35)
// The nailgun's and the super nailgun's nails (QC launch_spike, launch_lava_spike), the player's and every monster's
// that fires them (armed grunts, Scourges, Gremlins): units a second, plus the hand's. Quake's 1000; Quake VR's 1750
// until round 23 ("15-20%" faster: 2065), 15% more on 2026-11-11 (2375), then 35% more. AD monsters use their own skill-based speeds.
QVR_CVAR(vr_nail_speed, "3206.25", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_nailpistol_cooldown, "0.12", CVAR_ARCHIVE | QVR_RULE) // s at least from a shot to the next (each a new pull)
QVR_CVAR(vr_nailpistol_spread, "0.25", CVAR_ARCHIVE | QVR_RULE)   // degrees its nails stray at most from its aim
QVR_CVAR(vr_nailpistol_mag_pull, "0", CVAR_ARCHIVE | QVR_PREF)   // 1: its magazine pulls off by hand as the other guns' (vr_reload_pull_*); 0: only its eject button lets it out (his note 2026-10-29)
// Its slide (vr_nailslide.cpp): back each shot and home again, locked back while the gun is empty; a magazine with
// rounds put in closes it with a rack (vr/nailpistol_rack.wav). vr_nailpistol_slide_time (held back 0.07 s) retired.
QVR_CVAR(vr_nailpistol_slide_travel, "1.5", CVAR_ARCHIVE | QVR_RULE) // how far it goes back, in the gun's model units (0..3: progs/v_nailpistol.mdl's frame 1 is 3 back)
QVR_CVAR(vr_nailpistol_screen_ride, "1", CVAR_ARCHIVE | QVR_RULE)   // 1: its ammo screen (on the full slide's left wall) rides back and home with the slide; 0: fixed on the gun
// The heavy revolver (QC vr_revolver.qc; Combat > Weapon Damage > Heavy Revolver; Weapons > Reloading > Heavy
// Revolver): one-handed, double action (a pull cocks the hammer, turns the cylinder a chamber and fires), six chambers
// of your shells fired as slugs; immersive reloading: its cylinder swung out (a flick, B/Y), the shells dropped (the
// muzzle up, the ejector), a shell at a time from the pouch into its chambers, swung home (a flick, a push).
QVR_CVAR(vr_revolver_heavy_mult, "1.75", CVAR_ARCHIVE | QVR_RULE) // a slug into a big body (a monster of vr_revolver_heavy_health or more full health: an ogre, a fiend...) deals this many times as much (an ogre: 4-5 in the body)
QVR_CVAR(vr_revolver_cooldown, "0.3", CVAR_ARCHIVE | QVR_RULE) // s at least from a shot to the next (each a new pull: double action)
// His note vrtesthall_2026-11-22_15-59-37: while Haste (Dwell's; or Dissolution's Hell Magic rune) is active, the
// semi-automatic guns (the nail pistol, the heavy revolver, the flare gun) fire again while the trigger is held, each
// shot at its cooldown times Haste's (RuneApplyHell: 0.6, the rune 2/3): the nail pistol about 14 a second, the
// revolver about 5.5 (QC VR_Haste_FullAuto). 0: one shot a pull as ever.
QVR_CVAR(vr_haste_full_auto, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_revolver_open_flick, "1", CVAR_ARCHIVE) // immersive reloading: a flick of the wrist towards the cylinder's side (left in the right hand) swings it out
QVR_CVAR(vr_revolver_open_flick_speed, "400", CVAR_ARCHIVE) // the flick open's force: degrees a second the wrist must roll at, at its fastest
QVR_CVAR(vr_revolver_open_flick_angle, "120", CVAR_ARCHIVE) // and its wrist flick: degrees it must roll that way in one go
QVR_CVAR(vr_revolver_close_flick_speed, "350", CVAR_ARCHIVE) // the flick shut (always on: the wrist rolled the other way, the cylinder swung home): its force, degrees a second
QVR_CVAR(vr_revolver_close_flick_angle, "75", CVAR_ARCHIVE) // and its wrist flick, degrees
// A melee swing is no flick (his note 2026-11-21: "if I'm doing a melee attack, I often open the cylinder"), a flick
// mostly of the wrist is (his note vrfiringrange_2026-11-22_16-11-57: the hand's raw speed refused every real flick,
// whose controller moves 3-6 m/s from the wrist's turn alone). The hand's motion over the last moment is split in two
// (QC VR_Revolver_Flick): the wrist's, its roll at vr_revolver_flick_wrist_lever metres, and the arm's, the hand's
// travel its turn doesn't explain. The flick open is refused when the arm's share of the two is over this (his replays:
// flicks 0.05-0.31, swings 0.53-0.75), for vr_revolver_open_swing_hold seconds after, and after a blow of his landed
// (QC VR_Revolver_SwingGuard). 1: no guard. (vr_revolver_open_swing_speed, the hand's raw speed, retired.)
QVR_CVAR(vr_revolver_open_flick_arm_share, "0.45", CVAR_ARCHIVE)
QVR_CVAR(vr_revolver_open_swing_hold, "0.35", CVAR_ARCHIVE) // seconds
QVR_CVAR(vr_revolver_open_flick_time, "0.25", CVAR_ARCHIVE) // the flick open's time window: its wrist flick must be rolled within this many seconds of the flick's start (0: no limit)
QVR_CVAR(vr_revolver_open_button, "1", CVAR_ARCHIVE) // B/Y (its eject button) swings the cylinder out; out, B/Y pushes the ejector
QVR_CVAR(vr_revolver_close_button, "0", CVAR_ARCHIVE) // out, B/Y swings it home instead (an accessibility option: the shells then leave by the hand's push or the ejector rod alone)
QVR_CVAR(vr_revolver_close_push, "1", CVAR_ARCHIVE) // the other hand pushing the swung-out cylinder up from below swings it home
QVR_CVAR(vr_revolver_eject_speed, "1.2", CVAR_ARCHIVE) // out, the hand's push back along the bore, the way the chambers open, this fast at its fastest (m/s) throws its shells out, spent and live
QVR_CVAR(vr_revolver_eject_impulse, "1.75", CVAR_ARCHIVE) // they go on at the hand's velocity times this
QVR_CVAR(vr_revolver_eject_rod, "1", CVAR_ARCHIVE) // out, the other hand pushing the ejector rod's head back drops them
QVR_CVAR(vr_revolver_eject_rod_reach, "1.1", CVAR_ARCHIVE) // units from the rod's head the other hand pushes it within
QVR_CVAR(vr_revolver_eject_rod_speed, "0.325", CVAR_ARCHIVE) // m/s back along the cylinder that push must reach
QVR_CVAR(vr_revolver_spent_first, "1", CVAR_ARCHIVE) // out, an eject (B/Y, the hand's push, the ejector rod) drops only the spent shells while any are in it; the next drops the live ones too (0: all at once)
QVR_CVAR(vr_revolver_shell_pairs, "1", CVAR_ARCHIVE | QVR_PREF) // the pouch gives it two slugs taped together, both into two empty chambers at once (one, the other kept in the hand, if only one is empty); a single slug when only one is left or it has one place left (0: one at a time)
QVR_CVAR(vr_revolver_spin, "1", CVAR_ARCHIVE) // out, the other hand swiping across the cylinder spins it (the chamber that comes next changes)
QVR_CVAR(vr_revolver_spin_speed, "0.7", CVAR_ARCHIVE) // m/s a swipe must reach across it (configVersion 209: was 0.5, spun by accident while loading)
QVR_CVAR(vr_revolver_twirl_debug, "0", CVAR_NONE) // revspin: 1 prints each wrist flick that spins the heavy revolver, taken or refused (and why), its catch and its stop; 2: also the wrist's pitch speed as it turns
QVR_CVAR(vr_revolver_spin_hold, "0.35", CVAR_ARCHIVE) // seconds after the other hand held anything (a shell; one just gone in) before its swipe spins the cylinder
QVR_CVAR(vr_dmg_grenade, "120", CVAR_ARCHIVE | QVR_RULE)        // a grenade's blast (the launcher's, a hand grenade's, a returned ogre grenade's)
QVR_CVAR(vr_dmg_rocket, "100", CVAR_ARCHIVE | QVR_RULE)         // a rocket's direct hit (and up to a fifth more at random); its blast 1.2 times it
QVR_CVAR(vr_dmg_laser, "20", CVAR_ARCHIVE | QVR_RULE)           // its laser cannon: a bolt's (1 in 10: 25/18 of it; halved on a second hit)
QVR_CVAR(vr_dmg_lava_nail, "15", CVAR_ARCHIVE | QVR_RULE)       // Dissolution of Eternity's lava nails: a nail's to a monster (to a player 3/5)
// AD support: Arcane Dimensions' player weapon upgrades (QC vr_ad_bridge.qc; Weapon Damage > Arcane Dimensions), AD's
// numbers as shipped.
// The Widowmaker as an auto shotgun (his VR notes 2026-10-18; QC AD_FireWidowmaker): a shell a shot from its tube, fired
// while the trigger is held; its tube loaded by hand a handful at a time at the port on its receiver's inner side.
// Its barrels turning as a Gatling's (his notes 2026-10-19; vr_adweapons.cpp spinFrame): up to a barrel a shot (120
// degrees each vr_ad_widowmaker_refire) times this, spun up in _spinup s while the trigger is held or it fires, coasting
// down in about _spindown s after, to a barrel on top. 0: still.
// The barrels' motor (his notes 2026-10-19; vr_adweapons.cpp motorFrame): a looped whine (vr/widowmaker_motor.wav) from
// the hand, its pitch and volume following their spin (this its volume at the top speed; 0 none).
QVR_CVAR(vr_ad_widowmaker_motor, "0.4", CVAR_ARCHIVE)
// The shot's volume (vr/widowmaker_shot.wav played at this, over 1 louder than the file: SND_LOUD, up to 4).
QVR_CVAR(vr_ad_widowmaker_spin_at, "-1", CVAR_NONE) // debug: the barrels drawn turned this many degrees (pictures); -1: as they are
QVR_CVAR(vr_enemy_held_drops, "1", CVAR_ARCHIVE | QVR_RULE)      // 1: a dying monster's own weapon (a grunt's burst rifle, an enforcer's laser rifle, a knight's sword, an ogre's chainsaw, an armed humanoid's, AD's soldiers' and melee monsters') falls to be taken; 0: it falls as scenery nobody can take and fades (vr_enemy_held_drops_linger; Classic: QC VR_EnemyHeld_Scenery)
QVR_CVAR(vr_enemy_held_drops_linger, "4", CVAR_ARCHIVE | QVR_RULE) // vr_enemy_held_drops 0: seconds such a weapon lies before it fades away
QVR_CVAR(vr_enemy_weapon_depleted_loot, "0", CVAR_ARCHIVE | QVR_RULE) // 0: a spent single-use enemy gun lying about (a grunt's burst rifle, an enforcer's laser rifle, AD's soldiers' guns: its clip empty, never refilled; an ogre's chainsaw out of fuel) has no loot beam and the force grab skips it (a hand still takes it); 1: as any weapon (before 2026-10-21)
// A running chainsaw (NOTES.md vrfiringrange_2026-10-01_16-37-54; Combat > Enemy Weapons > Chainsaw Engine): its engine's
// faint exhaust smoke, in a hand and lying running (vr_chainsaw.cpp, QC VR_Saw_PropThink); its shake in the hand (drawn
// only: the aim and its cuts don't move) and lying on the ground (pushed about, physically: Box3D).
// A pull of the cord of a chainsaw not running, with fuel (NOTES.md vrfiringrange_2026-10-01_22-54-54): the engine turns
// over, a feedback. A short shake of the hand holding it, a puff of exhaust smoke and a few sparks (vr_chainsaw.cpp); a
// weak pull (too slow) half as much. With an empty tank, nothing but the sound.
QVR_CVAR(vr_chainsaw_model_handle, "1", CVAR_ARCHIVE | QVR_RULE)    // the cord's handle in the fist is the model's own, the one seated on the saw (v_chainsaw.mdl frame 10; NOTES.md vrfiringrange_2026-10-02_01-42-48); 0: a plain tube
// The cord's hint (Vittorio, 2026-10-19: a player never found that the chainsaw starts by its cord): its handle, seated,
// dangles 1-2 cm about its seat, swung by the hand's motion and swaying a little at rest (vr_chainsaw.cpp).
QVR_CVAR(vr_gruntgun_damage, "7", CVAR_ARCHIVE | QVR_RULE)      // a grunt's dropped burst rifle (QC vr_enemyguns.qc): each round's damage (3 a trigger pull; 7 since 2026-12-20, his call: 6 felt a tad weak). The grunts' own bursts: vr_grunt_burst_damage
QVR_CVAR(vr_grunt_burst, "1", CVAR_ARCHIVE | QVR_RULE)          // 1: grunts fire 3-round bursts of single bullets (QC orig_mon_soldier.qc army_fire); 0: id's shotgun (4 pellets); the burst rifle a grunt drops always bursts in your hands (QC VR_EnemyGun_Attack)
// Armed grunts (QC vr_armedgrunt.qc, archive/ROUND22.md "Armed grunts"): a grunt holding one of your weapons.
QVR_CVAR(vr_agrunt_damage_scale, "0.5", CVAR_ARCHIVE | QVR_RULE)  // its weapon's damage to players times this (a rocket isn't a one-shot)
QVR_CVAR(vr_agrunt_reserve, "2", CVAR_ARCHIVE | QVR_RULE)         // the clips it carries beyond the one in its gun (reloads: a short pause); at 2 each weapon's own count (QC VR_AG_SpareClips: the double-barrelled shotgun 8, the flare gun 4, the super nailgun 3), scaled by this / 2
// Armed humanoid replacements (QC vr_armedrepl.qc; archive/ROUND22.md "Armed humanoid replacements"): a map's grunts and
// enforcers as armed ones. All off by default.
QVR_CVAR(vr_agknight, "1", CVAR_ARCHIVE | QVR_RULE)               // 1: every knight a map spawns is an armed humanoid holding a sword (0 until 2026-11-03; QC vr_armedrepl.qc VR_AKN_Replace; docs/vr-port/ARMED_MONSTERS.md)
QVR_CVAR(vr_agknight_ranged_pickup, "0", CVAR_ARCHIVE | QVR_RULE) // armed knights and death knights taking up ranged weapons lying about: 0 melee ones only, 1 as grunts do; one spawned holding a ranged weapon (the toolgun, a wave, a map's "weapon") takes them up either way (QC vr_armedmon.qc VR_AM_Takes, .vr_ag_born_ranged)
QVR_CVAR(vr_agdknight, "1", CVAR_ARCHIVE | QVR_RULE)              // 1: every death knight (hell knight) a map spawns is an armed humanoid holding his sword, still casting his fireballs (0 until 2026-11-03; QC vr_armedrepl.qc VR_AKN_Replace; docs/vr-port/ARMED_MONSTERS.md)
QVR_CVAR(vr_agcam, "0", CVAR_NONE)          // debug, flat-screen: 1 a camera round the nearest armed humanoid, turning with it (vr_agcam.cpp)
QVR_CVAR(vr_agcam_yaw, "0", CVAR_NONE)      // vr_agcam: from where, degrees: 0 its front, 90 its left, 180 its back, -90 its right
QVR_CVAR(vr_agcam_fixed, "0", CVAR_NONE)    // vr_agcam: 1 vr_agcam_yaw is the world's: it goes with the humanoid, not round as that turns
QVR_CVAR(vr_agcam_film, "0", CVAR_NONE)     // vr_agcam: 1 a screenshot (jpg) of every drawn frame, for a slow-motion clip (vr_fixed_frames_rate 240)
QVR_CVAR(vr_agcam_dist, "110", CVAR_NONE)   // vr_agcam: units from it
QVR_CVAR(vr_agcam_height, "14", CVAR_NONE)  // vr_agcam: units above what it looks at
QVR_CVAR(vr_agcam_look, "8", CVAR_NONE)     // vr_agcam: units over the humanoid's origin it looks at
QVR_CVAR(vr_agcam_ent, "0", CVAR_NONE)      // vr_agcam: the humanoid's entity number (0: the nearest, -n: the nth there is)
QVR_CVAR(vr_agogre, "0", CVAR_ARCHIVE | QVR_RULE)                 // 1: every ogre a map spawns is an armed humanoid, its chainsaw in its right hand and its grenade launcher in its left (vr_armedrepl.cpp VR_AKN_Replace), the add-ons' special ones with their own weapon (vr_ogrevariants.h; docs/vr-port/ARMED_MONSTERS.md)
QVR_CVAR(vr_agdknight_cast_cooldown, "6", CVAR_ARCHIVE | QVR_RULE) // s: an armed death knight holding a gun fires it, and casts his fireball volley (his off hand's palm at you: the Cast pose) when this has passed since his last cast (each his own clock, starting on a random part of it; QC VR_AM_GunCasts). With a blade or his fists he casts by id's chances (VR_AM_SpellTry)
QVR_CVAR(vr_agrunt_repl, "1", CVAR_ARCHIVE | QVR_RULE)            // 1: every grunt and enforcer a map spawns is its armed version holding its own gun (its own damage, rate, aim, loot)
QVR_CVAR(vr_agrunt_repl_common, "0.5", CVAR_ARCHIVE | QVR_RULE)     // 0..1: the chance one holds a shotgun or a nail pistol instead
QVR_CVAR(vr_agrunt_repl_uncommon, "0.25", CVAR_ARCHIVE | QVR_RULE)   // 0..1: ... a nailgun, super nailgun or super shotgun (one a player owns)
QVR_CVAR(vr_agrunt_repl_rare, "0.15", CVAR_ARCHIVE | QVR_RULE)       // 0..1: ... a launcher, the thunderbolt, a melee weapon, a mission pack's gun (owned; from vr_agrunt_repl_rare_map on)
QVR_CVAR(vr_agrunt_repl_rare_map, "4", CVAR_ARCHIVE | QVR_RULE)   // rare weapons only from this map of an episode on (e1m4, hip1m4, ...; 0: any map)
QVR_CVAR(vr_agrunt_repl_dual, "0.1", CVAR_ARCHIVE | QVR_RULE)        // (his, 2026-11-16) 0..1: the chance of a second weapon that pairs (two guns, two blades)
QVR_CVAR(vr_agrunt_repl_gunaxe, "0.15", CVAR_ARCHIVE | QVR_RULE)     // 0..1: the chance of a gun and a melee weapon (axe or dagger, by vr_agrunt_w_axe/_dagger; the gun, the blade up close)
QVR_CVAR(vr_agrunt_repl_id, "1", CVAR_ARCHIVE | QVR_RULE)         // 1: in Quake's own campaigns (id1, Dimension of the Past, the Machine Games' ones) and their custom maps
QVR_CVAR(vr_agrunt_repl_mp, "1", CVAR_ARCHIVE | QVR_RULE)         // 1: in the mission packs (Scourge of Armagon, Dissolution of Eternity)
QVR_CVAR(vr_agrunt_repl_ad, "1", CVAR_ARCHIVE | QVR_RULE)         // 1: in Arcane Dimensions' maps too: its plain grunts, enforcers, knights and death knights replaced (AD's own variants by vr_agrunt_repl_variants; its point knights and ghosts never: QC VR_AGR_ADVariant); 0 until 2026-11-01
QVR_CVAR(vr_agrunt_repl_variants, "1", CVAR_ARCHIVE | QVR_RULE) // 1: Arcane Dimensions' and Quoth's own humanoid variants (rocket, grenade and plasma soldiers, defenders, eliminators, pyros, fumigators, crossbow knights) are armed humanoids holding their gun (QC vr_humrepl.qc VR_HUM_Replace; with vr_agrunt_repl and vr_agrunt_repl_ad; crossbow knights with vr_agknight)
QVR_CVAR(vr_agrunt_repl_dguard, "1", CVAR_ARCHIVE | QVR_RULE) // 1: AD's death guards are armed death guards (its own look and sword; adknights, 2026-11-27)
QVR_CVAR(vr_agrunt_repl_crossbow, "1", CVAR_ARCHIVE | QVR_RULE) // (vrmisc, his note 2026-11-26: off until AD's crossbow knight is a proper armed humanoid, BACKLOG.md section 6) 1: with vr_agrunt_repl_variants, AD's crossbow knights are armed knights holding the crossbow too; 0: they stay AD's (QC vr_humrepl.qc VR_HUM_On)
QVR_CVAR(vr_agrunt_repl_seed, "0", CVAR_ARCHIVE | QVR_RULE)       // shuffles every map's loadouts (the same seed: the same loadouts)
QVR_CVAR(vr_fresh_map_seeds, "1", CVAR_ARCHIVE | QVR_RULE)        // 1: crates and barrels, rocks, armed replacements and their armour rolled from the run's seed (vr_run_seed: a new run, a new layout; a level change, a restart, a loaded save keep the run's), or anew at each map start outside a run; 0: the same every time (the map's name). Off in a test session (vr_backend mock). vr_map_seed_info
QVR_CVAR(vr_map_seed, "0", CVAR_NONE)                  // tests, repro: > 0 every map load's content seed (vr_map_seed_info prints the one in play); -1 a fresh one even in a test session; 0 vr_fresh_map_seeds'
QVR_CVAR(vr_agrunt_dual_chance, "0.1", CVAR_ARCHIVE | QVR_RULE)  // 0..1: one from the pool with a weapon that pairs (a one-handed blade or club, a gun not too big) gets a second in its left hand
QVR_CVAR(vr_agrunt_bayonet_chance_easy, "0.1", CVAR_ARCHIVE | QVR_RULE)   // agbayonet: 0..1, on Easy: an armed humanoid holding one gun a bayonet fits spawns with one on it (it thrusts with it up close; its dropped gun keeps it)
QVR_CVAR(vr_agrunt_bayonet_chance_normal, "0.2", CVAR_ARCHIVE | QVR_RULE) // ... on Normal
QVR_CVAR(vr_agrunt_bayonet_chance_hard, "0.3", CVAR_ARCHIVE | QVR_RULE)   // ... on Hard
QVR_CVAR(vr_agrunt_bayonet_chance_nm, "0.4", CVAR_ARCHIVE | QVR_RULE)     // ... on Nightmare
QVR_CVAR(vr_agrunt_dual_penalty, "1", CVAR_ARCHIVE | QVR_RULE)    // dual-wielded guns' penalties times this (1: yours: no two-hand spread reduction, heavy recoil kicks)
QVR_CVAR(vr_agrunt_dual_pickup, "1", CVAR_ARCHIVE | QVR_RULE)     // 1: one holding a weapon that pairs picks up a second for its left hand
QVR_CVAR(vr_agrunt_aim_error, "3", CVAR_ARCHIVE | QVR_RULE)       // degrees its aim is off at most (each shot, besides the weapon's own spread)
QVR_CVAR(vr_agrunt_disarm, "1", CVAR_ARCHIVE | QVR_RULE)          // 1: a hard hit on its gun hand or arm knocks the weapon out of it
QVR_CVAR(vr_agrunt_disarm_yank, "1", CVAR_ARCHIVE | QVR_RULE)     // 1: your empty hand grabbing its weapon takes it out of its hand
QVR_CVAR(vr_agrunt_disarm_deliberate, "1", CVAR_ARCHIVE | QVR_RULE) // 1: only a deliberate blow knocks its weapon out (a closed fist or something held, swung over more than a frame; never an open hand or a jolted idle hand); 0: any hand that fast
QVR_CVAR(vr_agrunt_tug, "1", CVAR_ARCHIVE | QVR_RULE)        // 1: your empty hand closing on its weapon starts a tug-of-war: it stands as an active ragdoll, your hand holding its weapon in its hand, its arm pulling back (pull to win; 0: the grab takes it at once)
QVR_CVAR(vr_agrunt_tug_break_force, "450", CVAR_ARCHIVE | QVR_RULE) // N: a pull this hard on its weapon (the hold's force) tears it out of its hand at once (a sharp yank)
QVR_CVAR(vr_agrunt_tug_break_impulse, "200", CVAR_ARCHIVE | QVR_RULE) // N s: the pull over time (force x time, above a tenth of the break force) that tears it out (a steady pull)
QVR_CVAR(vr_agrunt_tug_pull_time, "0.35", CVAR_ARCHIVE | QVR_RULE) // (0.5 until his ask 2026-11-01: 20% lower) s you must keep pulling above Tug: Least Pull before its weapon can come out (the physical tug's least time; a tuning constant until his ask for a slider, note 2026-11-01)
QVR_CVAR(vr_agrunt_tug_sway, "1", CVAR_ARCHIVE | QVR_RULE)  // its torso in the tug leaning back and twisting against your pull, rocking with the struggle (0..3; 1: about 11 deg back at its break force; 0 off; vr_ragactive.cpp staggerTugSway)
QVR_CVAR(vr_agrunt_tug_flail, "1", CVAR_ARCHIVE | QVR_RULE) // its free arm in the tug flailing about near the weapon (0..3; 1: about a third of its arm's length; 0 off: it reaches for the weapon; vr_ragactive.cpp staggerArms)
QVR_CVAR(vr_agrunt_tug_strength, "1", CVAR_ARCHIVE | QVR_RULE) // its arms' pull back in the tug (0..3: its reach's strength)
// A deliberate tug (archive/ROUND22.md "Armed monsters: a deliberate tug-of-war"; QC vr_armedgrunt_play.qc VR_AG_TugBreak).
QVR_CVAR(vr_agrunt_tug_hand_gap, "999", CVAR_NONE)      // (the tests' reading: vr_ragdoll_hand_probe in a tug, the main drawn hand to its grab on the weapon as drawn, cm)
QVR_CVAR(vr_agrunt_tug_hand_reach, "999", CVAR_NONE)    // (... and its controller to it, cm)
QVR_CVAR(vr_agrunt_tug_hand_palm, "999", CVAR_NONE)     // (... and the main drawn palm to the drawn weapon's surface, cm; negative: in it)
QVR_CVAR(vr_agrunt_tug_hand_channel, "999", CVAR_NONE)  // (... and the main drawn hand's grip channel to the drawn weapon's surface, cm; negative: in it: vr_ragdoll_hand_rest)
QVR_CVAR(vr_agrunt_tug_hand_index, "-1", CVAR_NONE)    // (... and the main drawn index finger's curl, 0 open .. 4 closed; a held limb's too)
QVR_CVAR(vr_agrunt_weapon_undrawn, "-1", CVAR_NONE)  // (the tests' reading: vr_agrunt_weapon_probe, the armed monsters' held weapons not drawn last frame)
QVR_CVAR(vr_agrunt_grab_gap, "999", CVAR_NONE)         // (the tests' reading: with vr_agrunt_debug, the main fist's last gap to an armed monster's weapon, cm)
QVR_CVAR(vr_agrunt_saw_drop_running, "1", CVAR_ARCHIVE | QVR_RULE) // 1: an armed humanoid that was fighting you with a chainsaw drops it running (dead, disarmed, a tug won), as yours runs on as it lies (vr_chainsaw_drop_run): taken up meanwhile, no cord to pull; one that never saw you drops it off
QVR_CVAR(vr_agrunt_grab_speed, "1.25", CVAR_ARCHIVE | QVR_RULE)     // m/s: a hand moving faster than this (relative to you: a punch, a swipe) doesn't take hold of its weapon (0: any speed)
QVR_CVAR(vr_agrunt_tug_let_go, "85", CVAR_ARCHIVE | QVR_RULE)      // cm: in the physical tug, your hand lets go of its weapon (lost) once its controller is this far from where it holds it (pulled away, or you stepped back) before its grip gives; till then your drawn hand stays on the weapon
QVR_CVAR(vr_agrunt_tug_downed_scale, "0.5", CVAR_ARCHIVE | QVR_RULE) // a staggering or downed one: its weapon still needs a tug, its time this share of a standing one's (0: the grab takes it at once, as before)
QVR_CVAR(vr_agrunt_tug_second_grab, "0", CVAR_ARCHIVE | QVR_RULE)  // your other hand grabbing its weapon in a tug: 0 joins it (both pulls count, it gives sooner), 1 tears it free at once
QVR_CVAR(vr_agrunt_tug_strike, "1", CVAR_ARCHIVE | QVR_RULE)       // 1: in a tug, your other fist striking its weapon (vr_agrunt_tug_strike_swing of the disarm swing) tears it free into your holding hand
QVR_CVAR(vr_agrunt_parry_disarm, "0.3", CVAR_ARCHIVE | QVR_RULE) // the chance your weapon's parry of its melee weapon knocks the weapon out of its hand (a well-timed one 1.5x)
// Armed ones firing as ragdolls (on by default since ragfire3, his words 2026-11-28: QC vr_armedgrunt_ragfire.qc;
// docs/vr-port/RAGFIRE.md).
QVR_CVAR(vr_agrunt_ragfire, "1", CVAR_ARCHIVE | QVR_RULE) // 1: an armed humanoid staggering, knocked down or held as a ragdoll keeps firing a one-handed gun (shotgun, nailgun, nail pistol, revolver, burst rifle, laser rifle) at its target, its gun arm reaching towards it, slower and less accurate; 0 never (before)
// Dying with its gun (deathgun, his words 2026-12-04: QC-side vr_armedgrunt_deathgun.cpp; docs/vr-port/archive/ROUND26.md "deathgun").
QVR_CVAR(vr_agrunt_deathgun, "1", CVAR_ARCHIVE | QVR_RULE)              // 1: an armed humanoid dying an ordinary death keeps its gun in its hand a while, then lets go (sudden deaths drop it at once: an explosion, a headshot or beheading, gibbed, its gun arm cut off); 0 it drops it at once (before)
QVR_CVAR(vr_agrunt_deathgun_hold_min, "0.8", CVAR_ARCHIVE | QVR_RULE)   // s: its gun hand holds on at least this long after death ...
QVR_CVAR(vr_agrunt_deathgun_hold_max, "2.5", CVAR_ARCHIVE | QVR_RULE)   // s: ... and at most this long (random between; it lets go sooner hitting the floor hard)
QVR_CVAR(vr_agrunt_deathgun_shots_chance, "0.35", CVAR_ARCHIVE | QVR_RULE) // the chance a dying one holding a loaded gun squeezes off last shots as it falls (0 never)
QVR_CVAR(vr_agrunt_deathgun_shots_hit, "2.3", CVAR_ARCHIVE | QVR_RULE)  // times that chance (at most 1) for a death by shotgun pellets, nails or lightning: the staggering deaths shoot most of the time (deaths2; 1 as any other)
QVR_CVAR(vr_agrunt_deathgun_shots, "4", CVAR_ARCHIVE | QVR_RULE)        // its last shots: 1 to this many (random)
QVR_CVAR(vr_agrunt_deathgun_wild, "20", CVAR_ARCHIVE | QVR_RULE)        // deg: its first last shot this far off at most, each next one half again wilder; its muzzle follows its falling arm (no aim correction)
// Alternative ammo (altammo, his words 2026-12-04: QC-side vr_armedgrunt_altammo.cpp; docs/vr-port/archive/ROUND26.md "altammo").
QVR_CVAR(vr_agrunt_altammo_chance, "0.04", CVAR_ARCHIVE | QVR_RULE) // the chance on Normal an armed humanoid whose weapon has an alternative ammo (nails: lava nails; rockets: multi rockets; grenades: multi grenades; cells: plasma) spawns loaded with it: x0 on Easy, x2 on Hard, x3 on Nightmare
QVR_CVAR(vr_agrunt_altammo_wave, "0.01", CVAR_ARCHIVE | QVR_RULE)   // ... in the arena instead: this chance a wave (wave 10: ten times it)
QVR_CVAR(vr_agrunt_altammo_max, "0.35", CVAR_ARCHIVE | QVR_RULE)    // ... the chance at most (the skill's or the wave's)
QVR_CVAR(vr_raggoals,"1", CVAR_ARCHIVE) // 1: an aiming ragdoll's gun, torso and head are goals (raggoals, docs/vr-port/RAGDOLL_GOALS.md: the gun at you above its shoulder in vr_raggoals_gun_time, its torso turned vr_raggoals_torso_angle in vr_raggoals_torso_time, its head facing you in vr_raggoals_head_time); 0 ragfire2/3's own drives
// Armed ones parrying melee blows with their weapon (QC vr_armedgrunt_parry.qc; archive/ROUND22.md "Armed grunts parry").
QVR_CVAR(vr_agrunt_parry, "1", CVAR_ARCHIVE | QVR_RULE)          // 1: an armed grunt or enforcer holding a weapon parries a melee blow (yours, a monster's) that meets its weapon first
QVR_CVAR(vr_agrunt_parry_strikes_only, "1", CVAR_ARCHIVE | QVR_RULE) // 1: it raises its parry only for a real strike (a weapon swung at it, a closed fist punching past vr_melee_speed), never for hands near it or reaching; 0: any hand within 30 units
QVR_CVAR(vr_agrunt_parry_react, "0.15", CVAR_ARCHIVE | QVR_RULE) // s from seeing a blow coming to raising its parry (normal skill; easy 1.4x, hard 0.85x, nightmare 0.7x)
QVR_CVAR(vr_agrunt_parry_chance, "0.7", CVAR_ARCHIVE | QVR_RULE) // the chance it sees a blow coming in time (normal skill; easy 0.6x, hard 1.15x, nightmare 1.3x)
QVR_CVAR(vr_agrunt_react_parry, "1", CVAR_ARCHIVE | QVR_RULE) // 1: it raises its parry for a blow it sees coming (the reactive parry: vr_agrunt_parry_chance, _react); 0 only its guard (below) raises it
QVR_CVAR(vr_agrunt_preparry, "1", CVAR_ARCHIVE | QVR_RULE) // 1: you up close and its shove cooling down (or a melee weapon in its hand), it may raise its guard for a while, then drop it (the opening; QC vr_armedgrunt_guard.qc, tunables vr_agrunt_preparry_*)
QVR_CVAR(vr_agrunt_windup_parry, "1", CVAR_ARCHIVE | QVR_RULE) // 1: you raising a weapon (a gun, a prop, a fist) overhead, to your side or drawn back near it, it may raise its guard for a while, then drop it (tunables vr_agrunt_windup_*)
// Shooting its weapon out of its hand (QC vr_armedgrunt_shot.qc; archive/ROUND22.md "Armed grunts: shooting the weapon out").
QVR_CVAR(vr_agrunt_shotdisarm, "1", CVAR_ARCHIVE | QVR_RULE)              // 1: your shots on its weapon or its weapon hand add up; past the threshold, a roll knocks it out
QVR_CVAR(vr_agrunt_shotdisarm_parts, "2", CVAR_ARCHIVE | QVR_RULE)        // what counts: 0 the weapon only, 1 the hand only, 2 either
// The disarm leniency (Armed Grunts > Disarm Leniency): a grab's, then the volumes.
QVR_CVAR(vr_agrunt_grab_leniency, "5", CVAR_ARCHIVE | QVR_RULE)           // cm more than vr_agrunt_grab_slack: your fist closing within this of its weapon's drawn surface takes it (a tug), however it moves (archive/ROUND22.md, "Armed humanoids: grabs, holding on, running chainsaws"; a tunable till 2026-11-01)
// The disarm volumes: the hulls of the triangles drawn (vr_disarmhull.hpp), each grown (or, under 0, shrunk) by these units.
QVR_CVAR(vr_agrunt_vol_shot_weapon, "1", CVAR_ARCHIVE | QVR_RULE)         // a shot on its weapon: its drawn model's hull grown by this
QVR_CVAR(vr_agrunt_vol_shot_hand, "1", CVAR_ARCHIVE | QVR_RULE)           // a shot on the hand holding it: its drawn hand's hull (not its forearm) grown by this
QVR_CVAR(vr_agrunt_vol_strike, "1", CVAR_ARCHIVE | QVR_RULE)              // your blow's sweep striking its weapon or that hand: both hulls grown by this
QVR_CVAR(vr_agrunt_strike_broad, "1", CVAR_NONE)               // debug: that sweep skipped when its points' box is clear of both hulls (the same verdicts, cheaper: ragperf2); 0 always swept; 2 both, each disagreement printed and a count every 256 sweeps
QVR_CVAR(vr_agrunt_vol_blow, "0", CVAR_ARCHIVE | QVR_RULE)                // a body blow this near its weapon or that hand disarms it (was a 10-unit sphere round its grip)
QVR_CVAR(vr_agrunt_shotdisarm_chance, "0.25", CVAR_ARCHIVE | QVR_RULE)    // the roll's chance at the threshold
QVR_CVAR(vr_agrunt_shotdisarm_chance_scale, "0.8", CVAR_ARCHIVE | QVR_RULE) // ... plus this for each threshold past it (24 on 16: +0.4; at most 0.95)
QVR_CVAR(vr_agrunt_shotdisarm_block, "1", CVAR_ARCHIVE | QVR_RULE)        // 1: a pellet or nail whose first hit is the weapon stops there (sparks, a tink; no damage to the holder); 0: on into the body (was vr_agrunt_shotdisarm_absorb, "0")
QVR_CVAR(vr_agrunt_shotdisarm_proj, "1", CVAR_ARCHIVE | QVR_RULE)         // 1: each nail or rocket on (or near) its weapon or hand rolls once: chance by its damage and how near (0: they add up as the shots do)
QVR_CVAR(vr_agrunt_shotdisarm_proj_chance, "0.2", CVAR_ARCHIVE | QVR_RULE) // ... the chance of a hit of vr_agrunt_shotdisarm_proj_ref damage, on it
QVR_CVAR(vr_agrunt_shotdisarm_proj_ref, "9", CVAR_ARCHIVE | QVR_RULE)     // ... the damage that chance is for (a nail's): more damage, more chance
QVR_CVAR(vr_agrunt_shotdisarm_proj_near, "4", CVAR_ARCHIVE | QVR_RULE)    // ... units past the weapon or hand a miss still rolls, its chance down to 0 there
QVR_CVAR(vr_agrunt_shotdisarm_proj_max, "0.8", CVAR_ARCHIVE | QVR_RULE)   // ... the most one projectile's chance (a rocket's direct hit)
QVR_CVAR(vr_player_disarm, "0", CVAR_ARCHIVE | QVR_RULE)                 // 1 (PvE): enemies' shots and blows on your held weapon or its hand jolt it; enough jolts knock it out (vr_playerdisarm.qc, "PvE's own rule"); 0 until he turns it on (his call, 2026-11-16)
QVR_CVAR(vr_player_disarm_pvp, "1", CVAR_ARCHIVE | QVR_RULE)             // 1 (PvP, multiplayer): other players' (bots' too) shots, blows and grabs disarm you by the same rules (vr_playerdisarm.qc, vr_playerdisarm_grab.qc)
QVR_CVAR(vr_mp_weapon_hands, "1", CVAR_ARCHIVE | QVR_RULE)              // mpwpnhands (multiplayer): 1 another player's hands work the gun in yours as yours do (its magazine pulled, knocked out or seated, rounds and shells in, a bayonet on or off; vr_mpwpnhands.h); 0 only your own hands work a held gun (guns lying about stay free for all)
QVR_CVAR(vr_mp_holster_steal, "1", CVAR_ARCHIVE | QVR_RULE)             // mpwpnhands (multiplayer only): 1 another player's empty hand closing at your holster takes the gun in it (it is his, with its state); holstered guns are drawn only, never hit or knocked
QVR_CVAR(vr_player_disarm_sound, "1", CVAR_ARCHIVE | QVR_OWN)          // your weapon knocked out: its sounds' volume (the clang at the weapon for everyone near, vr/disarm_clang.wav; the alert to you alone, vr/disarm_sting.wav; 0 silent; QC VR_PD_Disarm)
QVR_CVAR(vr_player_disarm_chance, "1", CVAR_ARCHIVE | QVR_RULE)          // PvE: the knock-out's chance once the jolts are reached (1 certain; 0 never); PvP: times the armed grunts' chance (at most certain)
QVR_CVAR(vr_player_disarm_jolts, "2", CVAR_ARCHIVE | QVR_RULE)           // PvE: jolts on one hand that knock its weapon out (1: the first does; each one short warns: the hand knocked aside, a buzz, a rattle)
QVR_CVAR(vr_player_disarm_window, "3", CVAR_ARCHIVE | QVR_RULE)          // PvE: s a jolt is kept (from the last one; then the grip recovers)
QVR_CVAR(vr_player_disarm_heavy, "15", CVAR_ARCHIVE | QVR_RULE)          // PvE: a blow of this much damage is heavy: on your weapon 2 jolts (out at once), on your body 1 (lighter body blows: only an armed humanoid's fist)
QVR_CVAR(vr_player_disarm_shot, "12", CVAR_ARCHIVE | QVR_RULE)           // PvE: shots' and projectiles' damage on your weapon or its hand (adding up over vr_agrunt_shotdisarm_window) for each jolt
QVR_CVAR(vr_player_disarm_grab, "1", CVAR_ARCHIVE | QVR_RULE)            // 1 (and vr_player_disarm_pvp):an empty hand closed on another player's held weapon (as drawn, not too fast: vr_agrunt_grab_speed) and pulled away from him hard enough takes it into that hand (QC vr_playerdisarm_grab.qc)
QVR_CVAR(vr_player_disarm_pull, "1.5", CVAR_ARCHIVE | QVR_RULE)     // m/s: ... the pull's least speed away from him (your hand against his)
QVR_CVAR(vr_player_disarm_reach, "8", CVAR_ARCHIVE | QVR_RULE)      // cm: ... the hand at most this far from his weapon's drawn line or a hotspot of it as it closes
QVR_CVAR(vr_player_disarm_slip, "15", CVAR_ARCHIVE | QVR_RULE)      // cm: ... a pull too gentle: the hand slips off once this far from his weapon
QVR_CVAR(vr_dm_gibs_max, "64", CVAR_ARCHIVE)                  // deathmatch: the most loose gibs and heads lying about; past it the oldest go first (not one held, skewered or pulled; small gibs and limbs have their own caps). 0: no cap (QC vr_dmloose.qc; MP_PLAN B13b)
QVR_CVAR(vr_dm_weapons_max, "32", CVAR_ARCHIVE)               // deathmatch: the most dropped and thrown weapons lying about (each also gone after 10 s); past it the oldest go first. 0: no cap (QC vr_dmloose.qc; MP_PLAN B13b)
QVR_CVAR(vr_dm_test, "0", CVAR_NONE)                        // deathmatch's rules' test on a deathmatch server with a human and a bot (QC vr_dmrules_test.qc; Debug > Tests > Deathmatch Rules; mp_test.py dm)
QVR_CVAR(vr_dm_test_who, "0", CVAR_NONE)                    // vr_dm_test 16-18's victim (QC vr_botgrab_test.qc; mp_test.py botgrab): 0 the first bot, 1 the second living human
QVR_CVAR(vr_dm_test_x, "0", CVAR_NONE)                      // vr_dm_test 17-18's grab point (world; the harness's, where a client draws the victim's weapon)
QVR_CVAR(vr_dm_test_y, "0", CVAR_NONE)                      // ... its y
QVR_CVAR(vr_dm_test_z, "0", CVAR_NONE)                      // ... its z
QVR_CVAR(vr_pd_test, "0", CVAR_NONE)                        // the player disarm's test (QC vr_playerdisarm_test.qc; Debug > Tests > Player Disarm): 1 shots at your gun and body, the option off
QVR_CVAR(vr_agrunt_shotdisarm_debug, "0", CVAR_NONE)          // 1: prints each shot's part (weapon/hand/body), the damage adding up, the roll; 2: also shows the hit volumes (sparks)
QVR_CVAR(vr_agrunt_fall_drop, "1", CVAR_ARCHIVE | QVR_RULE)  // 1: knocked down (on the floor, not a stagger) it drops its weapon beside it, and takes it back when it gets up
QVR_CVAR(vr_agrunt_fall_keep, "1", CVAR_ARCHIVE | QVR_RULE)  // 1: a gentle fall (a shove's backpedal to the floor) keeps the weapon in its hand, yours for a grab or a blow while it's down; a violent one drops it (below)
QVR_CVAR(vr_agrunt_fall_keep_impact, "12", CVAR_ARCHIVE | QVR_RULE)   // m/s: down, it lets go only as its body, having kept up speed a moment (vr_agrunt_fall_impact_speed, _time), loses this much on a floor or wall it flew into (over vr_agrunt_fall_impact_window; thrown or banged by your hands too): a small push, a topple or a swing in the air keeps it (0: never)
QVR_CVAR(vr_agrunt_rearm, "1", CVAR_ARCHIVE | QVR_RULE)           // 1: disarmed, it goes for a weapon lying near when it is safe enough
QVR_CVAR(vr_agrunt_rearm_range, "384", CVAR_ARCHIVE | QVR_RULE)   // how far (units) it looks for one
QVR_CVAR(vr_agrunt_test, "0", CVAR_NONE)                       // the QC's armed grunt tests (vr_armedgrunt_test.qc): 1 every weapon, 2 ammo/death/disarm/re-arm, 3 the yank, 4 save/load
QVR_CVAR(vr_agrunt_test_kind, "0", CVAR_NONE)                  // the armed monster the vr_agrunt_test tests spawn (QC vr_armedmon.qc: 0 grunt, 1 enforcer)
QVR_CVAR(vr_agrunt_test_from, "0", CVAR_NONE)                  // the case a vr_agrunt_test that reads it starts at (0 the first; test 237's: to look at one pose)
// Survival Arena (Quake/game/vr_arena.cpp): the wave director's knobs.
QVR_CVAR(vr_arena, "0", CVAR_NONE)                             // 1: its waves run in this map too (an arena map runs them on its own: arenawaves::isArenaMap)
QVR_CVAR(vr_arena_wave_rest, "5", CVAR_ARCHIVE | QVR_RULE)               // s of rest from a wave clear to the next wave's countdown (by the difficulty)
QVR_CVAR(vr_arena_countdown_sound, "1", CVAR_ARCHIVE | QVR_OWN)         // the countdown's beeps' volume (Quake's own menu tick and chime, pitched; 0: silent)
QVR_CVAR(vr_arena_scatter, "1", CVAR_ARCHIVE | QVR_RULE)                 // 1: a wave clear's medkits, armour and shards land at random walkable places all over the map, ledges too (QC vr_arena_supply.qc); 0: on the map's info_arena_item points
QVR_CVAR(vr_arena_nav, "1", CVAR_ARCHIVE | QVR_RULE)                     // 1: a walker whose foe is on another level walks through the map's info_arena_nav stairs (vr_arena_nav.qc); 0: Quake's chase, which finds them by chance. Maps without them: no effect
QVR_CVAR(vr_nav, "1", CVAR_ARCHIVE | QVR_RULE)                           // 1: a walking monster chasing its foe follows a path on the map's navmesh (vr_nav.cpp, docs/vr-port/NAVMESH.md) round corners, up stairs and past obstacles, stepping with Quake's own walkmove; 0: Quake's chase exactly as before
QVR_CVAR(vr_nav_debug, "0", CVAR_NONE)                        // the navmesh drawn round the view (vr_nav.cpp): 1 its polygons (by area: ground teal, water blue, slime green, lava orange, blocked by a door or lift red) and edges; 2 also each monster's path (yellow, its next corner white)
QVR_CVAR(vr_nav_debug_range, "1200", CVAR_NONE)               // vr_nav_debug: polygons this far from the view are drawn (units)
QVR_CVAR(vr_nav_debug_class, "-1", CVAR_NONE)                 // vr_nav_debug: which size class's navmesh is drawn (vr_nav_info lists them); -1 the nearest monster's
QVR_CVAR(vr_nav_cache, "1", CVAR_ARCHIVE)                     // navmeshes kept on disk (cache/navmesh): 0 built at every load, 1 read and written, 2 built anyway and compared
QVR_CVAR(vr_nav_async, "1", CVAR_ARCHIVE | QVR_RULE)                     // a monster size the map's load did not build a navmesh for (a later spawn): 1 built on the pool, the monster on Quake's chase until it is ready; 0 built at once (a hitch)
QVR_CVAR(vr_arena_shards, "2", CVAR_ARCHIVE | QVR_RULE)                // armour shards (+5 each) a wave clear drops on top: 1 to this many at random (0: none)
QVR_CVAR(vr_arena_countdown, "5", CVAR_ARCHIVE | QVR_RULE)               // s of countdown in the middle of the view before each wave ("Wave 7 in 5..."; 0: none)
QVR_CVAR(vr_arena_max_alive, "8", CVAR_ARCHIVE | QVR_RULE)               // the ceiling on a wave's alive pool (foes up at once), by the difficulty
QVR_CVAR(vr_arena_wave_size, "1.8", CVAR_ARCHIVE | QVR_RULE)            // a wave's crowd groups times this (1: the ladder's own counts)
QVR_CVAR(vr_arena_alive_max, "6", CVAR_ARCHIVE | QVR_RULE)               // a wave's alive pool at wave 1: foes up at once; the rest come in as these fall
QVR_CVAR(vr_arena_alive_grow, "4", CVAR_ARCHIVE | QVR_RULE)              // the pool takes one more foe every this many waves (0: never), up to vr_arena_max_alive
QVR_CVAR(vr_arena_burst, "3", CVAR_ARCHIVE | QVR_RULE)                   // a wave opens with this many foes at once, then they trickle in
QVR_CVAR(vr_arena_spawn_gap, "1.5", CVAR_ARCHIVE | QVR_RULE)             // s from a foe's fall (a free slot) to the next one, up to twice this at random, by the difficulty
QVR_CVAR(vr_arena_boss_every, "5", CVAR_ARCHIVE | QVR_RULE)              // a boss wave every this many waves (0: none)
QVR_CVAR(vr_arena_boss_health, "1.2", CVAR_ARCHIVE | QVR_RULE)          // a boss's health times this
QVR_CVAR(vr_arena_medkits_after, "2", CVAR_ARCHIVE | QVR_RULE)           // medkits a wave clear drops (0: none)
QVR_CVAR(vr_arena_armor_every, "4", CVAR_ARCHIVE | QVR_RULE)             // an armour after every this many waves (0: none; the heavier one from wave 12)
QVR_CVAR(vr_arena_score_kill, "100", CVAR_ARCHIVE | QVR_RULE)            // the score of a kill, times the ladder tier it held (a boss: four of those; armoured: a quarter more per armour type)
QVR_CVAR(vr_arena_foe_armor, "1", CVAR_ARCHIVE | QVR_RULE)               // 1: the waves' grunts and enforcers may wear armour plates (the arena's roll, rising with the wave and the skill; replaces vr_agarmor_skill* there)
QVR_CVAR(vr_arena_foe_armor_scale, "1", CVAR_ARCHIVE | QVR_RULE)         // the arena armour's chance times this (1: 10% at its first wave at Normal, 3% more a wave, cap 85%)
QVR_CVAR(vr_arena_foe_armor_from, "4", CVAR_ARCHIVE | QVR_RULE)          // the first wave a foe may wear armour at Normal (moved by the skill as every gate: 7 / 4 / 2 / 2)
// The budget director (vr_arenadirector.cpp, docs/vr-port/ARENA_DIRECTOR.md; its costs: quakevr/data/arena_director.txt).
QVR_CVAR(vr_arena_director, "1", CVAR_ARCHIVE | QVR_RULE)                // 1 (default since 2026-11-11): the budget director's (themes, costs, surges), 0: the classic waves (the ladder)
QVR_CVAR(vr_arena_themes, "1", CVAR_ARCHIVE | QVR_RULE)                  // director 1: 1 a theme rolled per wave, 0 every wave Mixed
QVR_CVAR(vr_arena_theme_banner, "1", CVAR_ARCHIVE | QVR_RULE)            // director 1: 1 the wave's theme named in its countdown
QVR_CVAR(vr_arena_reinforce, "1", CVAR_ARCHIVE | QVR_RULE)               // director 1: 1 a wave holds back budget for surges (groups at once, round you); 0 none
QVR_CVAR(vr_arena_supply_reactive, "1", CVAR_ARCHIVE | QVR_RULE)         // director 1: 1 a clear's supplies lean on how you are doing (hurt: heals; dominating: a power-up)
QVR_CVAR(vr_arena_supply_scale, "1", CVAR_ARCHIVE | QVR_RULE)            // director 1: a clear's supply budget times this
QVR_CVAR(vr_arena_quick_kill, "1", CVAR_ARCHIVE | QVR_RULE)              // director 1: 1 a foe killed soon after it came in pays more (the data file's quick_time, quick_pay)
QVR_CVAR(vr_arena_alive_cap, "20", CVAR_ARCHIVE | QVR_RULE)              // director 1: foes up at once at most, a safety cap for the frame rate (the cadence paces the waves)
QVR_CVAR(vr_arena_director_log, "0", CVAR_NONE)               // director 1: 1 each wave's plan printed (budget, theme, foes, surges)
QVR_CVAR(vr_arena_seed, "0", CVAR_NONE)                       // the waves' rolls: 0 a different ladder every run, else that seed's ladder
QVR_CVAR(vr_arena_waves_dir, "arena_waves", CVAR_NONE)         // the folder of the arena's wave presets, under the game folder (vr_arenawaves.hpp; the tests' keep apart)
QVR_CVAR(vr_arena_waves_as_release, "0", CVAR_NONE)            // 1: a development build keeps the presets as a release does (saves in <folder>_user: the tests'; a release always does)
QVR_CVAR(vr_waveeditor_width, "54", CVAR_ARCHIVE)              // the Arena Wave Editor's panel in the headset: its width (units)
QVR_CVAR(vr_waveeditor_distance, "42", CVAR_ARCHIVE)           // ... how far in front of the head it opens (units)
QVR_CVAR(vr_arena_goto, "0", CVAR_NONE)                       // debug/benchmarks: set to N, the running arena jumps to wave N now (the field cleared, no rest or countdown; back to 0 after)
QVR_CVAR(vr_arena_banners, "1", CVAR_ARCHIVE | QVR_RULE)                  // 1: the arena's boards (info_arena_banner: vr_arena_banners.qc) show the run's numbers; 0: they are off
QVR_CVAR(vr_arena_wrist, "1", CVAR_ARCHIVE | QVR_RULE)                    // 1: in the headset the arena's messages (a wave's start and clear, the countdown, a perk taken, the run's end) show in the wrist gadget's hologram, one at a time, a buzz of its hand when one comes out of view (gadget::arenaMessage; in view when there is no hologram); 0: in the middle of the view. A flat screen: a centre print either way
// Survival Arena's last foes seen through walls (QC VR_ARENA_XrayMark marks them, .vr_xray; vr_arenaxray.cpp draws them)
QVR_CVAR(vr_arena_xray, "1", CVAR_ARCHIVE | QVR_RULE)                    // 1: a wave's last foes glow through walls (an outline in front of everything)
QVR_CVAR(vr_arena_xray_left, "2", CVAR_ARCHIVE | QVR_RULE)               // ... once this many of its foes are left (up, and still to come)
QVR_CVAR(vr_arena_xray_distance, "800", CVAR_ARCHIVE | QVR_RULE)         // ... and only those farther than this from your eyes (units; 0: at any distance)
QVR_CVAR(vr_arena_xray_shown, "0", CVAR_ROM)                  // (read-only: the foes the last view outlined through walls; arena test 16 reads it)
QVR_CVAR(vr_humlook, "1", CVAR_ARCHIVE | QVR_OWN)              // 1: armed humanoids recoloured by the weapon they spawned with (quakevr/humlook.txt; vr_humlook.cpp, ARMED_MONSTERS.md "Recolours by weapon"); each viewer's own (how his game draws them; mpopen: mp_rules)
QVR_CVAR(vr_humlook_known, "0", CVAR_ROM)                    // (read-only: the entities whose recolour the client knows; vr_ad_test 219 reads it)
QVR_CVAR(vr_humlook_file, "humlook.txt", CVAR_NONE)          // debug (vr_humlook.cpp): the recolours' table, in quakevr/ (the tests point it elsewhere)
QVR_CVAR(vr_humlook_masks_file, "humlook_masks.txt", CVAR_NONE) // debug (vr_humlook.cpp): which texels they dye (palette rows, painted texels), in quakevr/
// The Texture Studio (Debug > Tools; vr_humstudio.cpp): the recolours' table and masks edited live
QVR_CVAR(vr_humstudio_kind, "0", CVAR_NONE)       // debug: the row edited: 0 grunt, 1 enforcer, 2 knight, 3 death knight, 4 AD death guard, 5 AD crossbow knight, 6 the player body (its clothes mask; clothhue2)
QVR_CVAR(vr_humstudio_bodyskin, "0", CVAR_NONE)   // debug: the player body's skin lined up and edited (0..3: Quake VR's body skins, progs/vrbody_NN_00; clothhue2)
QVR_CVAR(vr_humstudio_cat, "1", CVAR_NONE)        // debug: ... its weapon category: 1 explosive, 2 energy, 3 flame, 4 poison, 5 shells, 6 nails, 7 melee, 8 its own gun
QVR_CVAR(vr_humstudio_part, "0", CVAR_NONE)       // debug: ... its part: 0 clothes, 1 pack
QVR_CVAR(vr_humstudio_r, "1", CVAR_NONE)          // debug: the row's colour (0..1), its red
QVR_CVAR(vr_humstudio_g, "1", CVAR_NONE)          // debug: ... green
QVR_CVAR(vr_humstudio_b, "1", CVAR_NONE)          // debug: ... blue
QVR_CVAR(vr_humstudio_strength, "0", CVAR_NONE)   // debug: ... how much it dyes (0 none: the row off)
QVR_CVAR(vr_humstudio_light, "1", CVAR_NONE)      // debug: ... the texels' lightness times this
QVR_CVAR(vr_humstudio_tint, "0", CVAR_NONE)       // debug: ... 0 the dye, 1 the texel's own colour times the colour
QVR_CVAR(vr_humstudio_overlay, "0", CVAR_NONE)    // debug: 1: the masks shown on the recoloured (clothes green, pack blue, the rest dark red)
QVR_CVAR(vr_humstudio_paint, "0", CVAR_NONE)      // debug: 1: painting: a trigger (flat: attack) paints where you point on an armed humanoid, a grip erases, B/Y undoes
QVR_CVAR(vr_humstudio_brush, "4", CVAR_NONE)      // debug: the brush's radius on the model's surface (cm; 0: the texel under the ray alone): the texels within it, on whatever triangles carry them
QVR_CVAR(vr_humstudio_class, "1", CVAR_NONE)      // debug: what it paints: 1 clothes, 2 pack, 3 never (left as it is), 0 erase (back to its palette row's)
QVR_CVAR(vr_humstudio_target, "0", CVAR_NONE)     // debug: what the ray paints on: 0 the part picked (clothes: the bodies, the packs passed through; pack: the packs), 1 bodies, 2 packs, 3 either (the nearest)
QVR_CVAR(vr_humstudio_cursor, "1", CVAR_NONE)     // debug: 1 while painting, the texels the brush would change shown yellow (on every model with that skin) and the skin's flat view in the top right
QVR_CVAR(vr_humstudio_nopack, "1", CVAR_NONE)     // debug: 1 the lineup wears no backpacks (vr_humstudio_packstand shows one alone)
QVR_CVAR(vr_humstudio_noarmour, "1", CVAR_NONE)   // debug: 1 the lineup wears no armour plates
QVR_CVAR(vr_humstudio_noweapon, "0", CVAR_NONE)   // debug: 1 the lineup's weapons not drawn (held as before)
QVR_CVAR(vr_humstudio_packstand, "1", CVAR_NONE)  // debug: 1 a backpack on a stand of its own at the lineup's end, to paint
QVR_CVAR(vr_humstudio_turn, "0", CVAR_NONE)       // debug: the lineup turned this many degrees from facing you (a turntable; with Hold Still, vr_agrunt_freeze, they stay so)
// Survival Arena's difficulty (Quake/game/vr_arena.cpp, VR_ARENA_Skill): every 1 above is today's arena at Normal skill, and
// this moves the rest of them by the skill level -- the shape of the armed humanoids' vr_agrunt_ai_skill, its own knob.
QVR_CVAR(vr_arena_skill_impact, "1", CVAR_ARCHIVE | QVR_RULE)           // Difficulty Impact: how much the skill level moves the arena (Easy softer, Hard and Nightmare harder); 0 skill changes nothing about it, Normal always as set
QVR_CVAR(vr_arena_test, "0", CVAR_NONE)                       // the QC's arena tests (vr_arena_test.qc): 1 the plans, 2 the live waves, 3 a boss wave, 4 the places, 5 the difficulty scaling, 6 the long run, 7 the cleanup, 8 no cleanup off the arena (e1m1), 9 the wave flow (alive pool, burst, gaps), 10 the foes' armour, 11 the loot the waves leave behind, 12 the weapon schedule, 13 no overlapping spawns, 14 the rest and countdown (and its beeps), 15 the scattered supplies, 16 the last foes seen through walls, 17 the walls' trim is no step (vrarena)
// Survival Arena's cleanup (Quake/game/vr_arena.cpp, "The cleanup"): what the waves leave lying. Nothing held is ever taken.
QVR_CVAR(vr_arena_corpse_fade, "14", CVAR_ARCHIVE | QVR_RULE)           // s a fallen foe's body lies before it fades out (give or take 3 s; 0: never by time)
QVR_CVAR(vr_arena_corpse_max, "12", CVAR_ARCHIVE | QVR_RULE)            // fallen bodies kept at most: past it the oldest fades first (0: no limit)
QVR_CVAR(vr_arena_item_waves, "2", CVAR_ARCHIVE | QVR_RULE)             // a wave clear's medkits and armour still lying there this many wave clears later are removed (0: never)
QVR_CVAR(vr_arena_gun_max, "24", CVAR_ARCHIVE | QVR_RULE)               // guns the arena's foes dropped lying about at most: past it the oldest fades (0: no limit; twice this with the Spoils perk)
// Survival Arena: the boss wave's perk choice (Quake/game/vr_arena_perks.cpp).
QVR_CVAR(vr_arena_perks, "1", CVAR_ARCHIVE | QVR_RULE)                   // 0: a boss wave's clear offers nothing, 1: it offers the player his choice of the perks, as cards floating in front of him (the arena waits for the pick)
QVR_CVAR(vr_arena_perk_count, "3", CVAR_ARCHIVE | QVR_RULE)             // how many cards a boss wave's clear offers (1 to the pool's 8)
QVR_CVAR(vr_arena_perks_test, "0", CVAR_NONE)                // the QC's arena perk tests (vr_arena_perks_test.qc): 1 the pool and its knobs, 2 the offer, 3 the perks' numbers, 4 a run to its first boss, 5 the card panel (mock laser and trigger)
QVR_CVAR(vr_agrunt_debug, "0", CVAR_NONE)                    // 1: prints its weapon, shots, reloads, disarms and pickups
QVR_CVAR(vr_agrunt_w_fists, "1", CVAR_ARCHIVE | QVR_RULE)         // the pool's weights (0: never): unarmed, its fists
QVR_CVAR(vr_agrunt_w_axe, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_sword, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_dagger, "1", CVAR_ARCHIVE | QVR_RULE)        // ... the dagger (QC VR_AG_CODE_DAGGER)
QVR_CVAR(vr_agrunt_w_crowbar, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_chainsaw, "0.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_shotgun, "3", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_ssg, "2", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_nailgun, "2", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_sng, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_gl, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_rl, "0.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_lg, "0.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_gruntgun, "2", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_enfrifle, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_flaregun, "0.1", CVAR_ARCHIVE | QVR_RULE)      // 0..1: one from the pool with one weapon carries a flare gun too: it fires its two flares first, then throws it away and takes its own
QVR_CVAR(vr_agrunt_w_packs, "1", CVAR_ARCHIVE | QVR_RULE)          // the mission packs' guns while theirs is installed (Mjolnir, laser cannon, proximity gun), each
// Armed grunts, polish (archive/ROUND22.md "Armed grunts: polish"): Arcane Dimensions' weapons in the pool while AD's data is
// loaded (the soldiers' guns each; the upgrades where AD's upgrades play; the swords, hammer and mace each).
QVR_CVAR(vr_agrunt_w_adrocket, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_adgrenade, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_adplasma, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_addefender, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_adcenturion, "0.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_adpyro, "0.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_adfumigator, "0.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_adcrossbow, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_shadowaxe, "0.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_widowmaker, "0.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_plasmagun, "0.5", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_adsword, "0.5", CVAR_ARCHIVE | QVR_RULE)     // each of AD's four swords
QVR_CVAR(vr_agrunt_w_adheavy, "0.5", CVAR_ARCHIVE | QVR_RULE)     // the hunter ogres' hammer and mace, each
// ... the monster swords, rare (the author, 2026-10-23; not the death sergeant's flail: its head on its chain swings
// only in a player's hand): the Phantom Swordsman's (with Rogue's data, AD's or not), the Dark Prince's, the justice
// knight's, the judicator's.
QVR_CVAR(vr_agrunt_w_phantom, "0.15", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_dprince, "0.15", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_justice, "0.15", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_w_judge, "0.1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agrunt_rearm_idle, "1", CVAR_ARCHIVE | QVR_RULE)      // 1: unarmed and out of a fight, it walks to a weapon lying near too (with vr_agrunt_rearm)
QVR_CVAR(vr_agrunt_blast_safe, "1", CVAR_ARCHIVE | QVR_RULE)      // 1: it fires a launcher only when the round's predicted burst (its arc, bounces, a wall ahead) is clear of it; else it backs off or sidesteps
QVR_CVAR(vr_agrunt_range, "1", CVAR_ARCHIVE | QVR_RULE)           // 1: an armed humanoid with a gun keeps its weapon's fighting distance (vr_armedgrunt.qc VR_AG_RangeOf: backs off nearer than its least, strafes about its best, comes on beyond its most; further while you hold a melee weapon or charge); 0: it closes in as before. Melee weapons and fists: vr_agrunt_mspace
QVR_CVAR(vr_agrunt_mspace, "1", CVAR_ARCHIVE | QVR_RULE)          // 1: an armed humanoid with a long melee weapon (a sword) keeps a standoff from its weapon's reach (vr_armedgrunt.qc VR_AG_MeleeStandoff: its arm's reach plus the weapon's length from its grip), swings from there and holds its ground when you step in; fists, the axe, the hammers and the chainsaw close in as before. 0: every melee weapon closes in (before)
QVR_CVAR(vr_agrunt_mspace_reach, "0.8", CVAR_ARCHIVE | QVR_RULE)  // where in its swing's reach (arm plus weapon, beyond your body's front) a melee holder stands: 1 its tip just meeting you, 0.8 a fifth of its reach inside you; less: nearer
QVR_CVAR(vr_agrunt_mspace_min, "40", CVAR_ARCHIVE | QVR_RULE)     // units (its middle to yours): a melee holder whose standoff comes out shorter than this closes in as before (fists, the axe, the hammers)
QVR_CVAR(vr_agrunt_mspace_max, "88", CVAR_ARCHIVE | QVR_RULE)     // units: the furthest standoff a melee holder keeps (a very long blade stands no further)
QVR_CVAR(vr_agrunt_mspace_speed, "1.25", CVAR_ARCHIVE | QVR_RULE) // a melee holder's step coming back to its standoff when you back off, times its run's step
QVR_CVAR(vr_agrunt_aim_exposed, "1", CVAR_ARCHIVE | QVR_RULE)   // 1: an armed humanoid aims at a part of you its muzzle's line reaches (chest, head, belly, shoulders, the head's sides, hips, legs; a rocket the floor at your feet), looked for each 0.1 s, and holds fire while none is (no shots into cover); 0: always your chest, its eyes' line to your head deciding (before). vr_armedgrunt.qc VR_AG_Expose
QVR_CVAR(vr_agrunt_aim_exposed_show, "0", CVAR_NONE)  // 1: each armed humanoid's aim point on you shown each look (sparks: yellow reachable, red none reachable, at its last)
QVR_CVAR(vr_agrunt_ik, "1", CVAR_ARCHIVE | QVR_RULE)              // 1: its arms posed onto the held weapon's grips (client: the main hand on the grip, the other on a second grip or hanging free)
QVR_CVAR(vr_agrunt_ik_tag, "-1", CVAR_NONE)          // 0..1023: the drawn hands' distances to their weapons counted under this tag (QC's sweeps set it: a frame, an attack's phase); vr_agrunt_ik_err prints them; -1 none
QVR_CVAR(vr_agrunt_strike_torso, "1", CVAR_ARCHIVE | QVR_RULE)    // armed monsters' melee strikes (QC vr_armedgrunt_pose.qc VR_AGP_TorsoNow): the torso's twist and lean (wound back, driven through the blow, followed through) times this; 0: arms only (before)
QVR_CVAR(vr_agrunt_strike_shoulder, "1", CVAR_ARCHIVE | QVR_RULE) // ... the striking shoulder's side bend, its hand drawn back by the head and its elbow raised in the wind-up, times this; 0 none
QVR_CVAR(vr_agrunt_strike_demo, "0", CVAR_NONE)        // debug: armed monsters with a melee weapon or fists and no enemy strike the air ahead every 2 s, standing (scene agrunt_strikes); 2, 3, 4: a one-handed chainsaw's thrust, swing or smash alone
QVR_CVAR(vr_agrunt_ik_debug, "0", CVAR_NONE)           // N: prints each armed grunt's hands' distances to the grips as drawn, every Nth frame (agik lines; 2: also why none; 5: reach misses over 4 units; 6: every miss over 0.5, the shoulder range's and the torso clearance's too; 7: also each arm's elbow against its pole every 36 frames, the costs holding it (agarms elbow lines))
QVR_CVAR(vr_agrunt_grips, "", CVAR_ARCHIVE)           // armed monsters' grip offsets changed from the defaults (Armed Grunts > Grip Editor; vr_agrunt_grip_dump prints them as code): "kind weapon hand x y z pitch yaw roll;" each
QVR_CVAR(vr_agrunt_ik_stretch, "", CVAR_ARCHIVE)      // armed humanoids' IK stretch per kind and pose class changed from the shipped (vr_agpose.cpp shippedStretch; the Pose Studio Data window, Combat > Armed Grunts > IK Stretch): "kind class factor" and ";" each (kind 0 grunt 1 enforcer, class agpose::Class); the arms lengthen up to the factor only as far as a hand's goal needs
QVR_CVAR(vr_agrunt_offgrips, "", CVAR_ARCHIVE)        // riggrip: which two-handed hotspot an armed humanoid's off hand holds, where it is not Auto (vr_agoffgrip.hpp: per kind and weapon, a pose's own, a key's grip offset on that hotspot; the Rig Studio's Off-Hand Grip)
QVR_CVAR(vr_agrunt_poses, "", CVAR_ARCHIVE)          // armed humanoids' pose keys changed from the shipped ones (the Pose Studio, vr_agpose.cpp; vr_agrunt_pose_dump prints them as code): "code" then 21 numbers (each part's x y z) and ";" each
QVR_CVAR(vr_agrunt_grip_hand, "0", CVAR_NONE)         // the Grip Editor's hand: 0 the main hand's weapon, 1 the off hand's own weapon (dual), 2 the off hand on a two-handed weapon's second grip
QVR_CVAR(vr_agrunt_grip_scope, "0", CVAR_NONE)        // the Grip Editor's entry: 0 every weapon of the nearest armed monster's kind (its hand's global grip), 1 its weapon's own on top
QVR_CVAR(vr_agrunt_grip_x, "0", CVAR_NONE)           // the Grip Editor's offset (the entry it edits: the nearest armed monster's weapon, vr_agrunt_grip_hand's hand): forward (units)
QVR_CVAR(vr_agrunt_grip_y, "0", CVAR_NONE)            // ... left (units)
QVR_CVAR(vr_agrunt_grip_z, "0", CVAR_NONE)            // ... up (units)
QVR_CVAR(vr_agrunt_grip_pitch, "0", CVAR_NONE)        // ... pitch (degrees)
QVR_CVAR(vr_agrunt_grip_yaw, "0", CVAR_NONE)          // ... yaw (degrees)
QVR_CVAR(vr_agrunt_grip_roll, "0", CVAR_NONE)         // ... roll (degrees)
QVR_CVAR(vr_agrunt_ragweapon_check, "0", CVAR_NONE)  // 1: measure each frame how far an armed humanoid ragdoll's held weapon is drawn from its drawn hand's grip, and how deep its hand and weapon are in its torso (vr_agrunt_ragweapon_err prints and clears; vr_agrunt_test 88)
QVR_CVAR(vr_agarms_second, "0.97", CVAR_NONE)        // the off hand takes a two-handed weapon's second grip only while its wrist is within this share of its arm's length of its shoulder
QVR_CVAR(vr_agarms_wrist_most, "100", CVAR_NONE)      // a wrist bends at most this much (degrees); past it the hand, and its weapon, turn back towards the forearm
QVR_CVAR(vr_agarms_wrist, "80", CVAR_NONE)           // ... and its wrist bends at most this much there (degrees); else it lets go and hangs free
QVR_CVAR(vr_agarms_lod, "1", CVAR_ARCHIVE)          // the arms' IK level of detail: armed humanoids far off solved less often, their last solve carried by the chest between (agarms::lodReuse); 0 every one every frame (before)
QVR_CVAR(vr_agarms_lod_near, "192", CVAR_ARCHIVE)    // ... within this of the view (units): every frame
QVR_CVAR(vr_agarms_lod_far, "2", CVAR_ARCHIVE)       // ... further off in view: solved every this many frames
QVR_CVAR(vr_agarms_lod_unseen, "6", CVAR_ARCHIVE)    // ... further off out of view: every this many frames
QVR_CVAR(vr_agarms_lod_distant, "3", CVAR_ARCHIVE)   // ... in view past vr_agarms_lod_distant_at: every this many frames (at least vr_agarms_lod_far's)
QVR_CVAR(vr_agarms_lod_distant_at, "600", CVAR_ARCHIVE) // ... from this far off (units; 0: no distant tier)
QVR_CVAR(vr_agarms_lod_margin, "20", CVAR_ARCHIVE)   // ... in view: within the eyes' views and this much round them (degrees: a turn of the head never meets a stale arm)
QVR_CVAR(vr_agarms_warm, "0", CVAR_NONE)            // 1 a free hand's or fist's refinement (its hand turned with its forearm, up to 4 solves) started from its forearm's last turn: mostly 1 or 2 solves, but settled fully, where the full search from the goal's turn stops short (the free hands' turns differ, up to ~25 degrees: off until chosen); 0 from the goal's turn each frame (before)
QVR_CVAR(vr_agarms_retarget, "0", CVAR_NONE)        // 1 (off until its off hand is right: adrigs2) a row with arms retargeted to another body's (ArmedRig::armsRef: AD's crossbow knight to the death guard's) has its weapon holds moved so each elbow bends as that body's would on the same key (adrigs2); 0 the key's places as they are (before)
QVR_CVAR(vr_think_spread, "12", CVAR_NONE)          // (questframe) a server frame runs at most this many monsters' thinks (FL_MONSTER) that fall due in it; the rest wait a frame and run at the next frame's time, each at most vr_think_spread_frames frames: a crowd woken together (all thinking on the same frame every 0.1 s: QuakeC's 10 Hz burst) is spread over frames for good. 0: every due think in its frame, as before (a cvar: the Quest's release build fixes tunables)
QVR_CVAR(vr_think_spread_frames, "4", CVAR_NONE)   // (questframe) the most server frames one monster's due think may wait under vr_think_spread (then it runs whatever the count)
QVR_CVAR(vr_agrunt_upper, "1", CVAR_NONE)           // 1 armed humanoids' chests (and heads) held on their hips as they stand (the frames' own chest and shoulder motion in shots, reloads, pains and runs, which the posed arms don't follow, taken out; hit flinches and strikes' turns on top; the frames' in a pickup's crouch); 0 the frames' (before)
QVR_CVAR(vr_agrunt_aim_twist, "0.5", CVAR_NONE)      // ... a gun aimed turns their chest towards its aim by this share of the aim's yaw and pitch off their body's way (at most 25 and 20 degrees; a shot's kick leans it back, a reload turns it towards the off hand); 0 none
QVR_CVAR(vr_agrunt_upper_hips, "0.3", CVAR_NONE)    // ... their chests turned with their hips by this share of the hips' turn (0 upright as they stand, 1 on the hips as they stand)
QVR_CVAR(vr_agrunt_upper_breath, "0.8", CVAR_NONE)   // ... their breathing then: the chest's lean either way (degrees)
QVR_CVAR(vr_agrunt_shot_drawn, "1", CVAR_NONE)      // armed humanoids: 1 (single player only: in multiplayer the AI's line, sysprefs) a gun's shots leave its muzzle as the arms drew it, along its drawn line (a few degrees off the AI's where an arm can't turn its wrist so far; a listen server's own view, up to 30 degrees): what you see is where they go; 0 the AI's line (before)
QVR_CVAR(vr_agglitch_ent, "0", CVAR_NONE)          // the glitch finder (vr_agglitch.cpp, test 46): the armed humanoid it measures (an entity number; QC's sweep sets it); 0 none
QVR_CVAR(vr_agglitch_subject, "", CVAR_NONE)         // ... its subject's label (its kind and weapons: QC's sweep sets it; a change starts a new segment)
QVR_CVAR(vr_agglitch_state, "", CVAR_NONE)           // ... what it is doing now (aim, fire, reload, run, pain, a strike's kind, pickup: QC's sweep sets it)
QVR_CVAR(vr_agglitch_shots, "2", CVAR_NONE)          // ... its worst moments per subject shot as eye images (the left eye from its front, the right from its side; 0 none)
QVR_CVAR(vr_agglitch_metric, "", CVAR_NONE)          // ... its moments (the list, the shots) of these metrics only (names: flip wrong pen reach grip2 toggle gap aim jump shoulder); "" all
QVR_CVAR(vr_agglitch_top, "30", CVAR_NONE)          // ... the worst moments vr_agglitch_report lists
QVR_CVAR(vr_agrunt_take_bend, "28", CVAR_ARCHIVE)      // armed humanoids: degrees the chest bends forward at the waist taking a weapon up from the floor (its lowest frame; vr_aglegs 0: the take frames' crouch); the Rig Studio's Pose Keys > Pickup
QVR_CVAR(vr_agrunt_take_bend_kneel, "45", CVAR_ARCHIVE) // ... on one knee (vr_aglegs 1: its pelvis higher, the rest pose's chest on it)
QVR_CVAR(vr_aglegs, "1", CVAR_NONE)                 // 1: an armed humanoid taking a weapon up from the floor goes down on one knee, its legs posed (IK) and skinned (vr_aglegs.cpp); 0: its take frames' legs (both knees down)
QVR_CVAR(vr_posestudio_live_loop, "0", CVAR_NONE)     // the Pose Studio's Live mode (vr_poselive.hpp): the loop its subject plays (0 all, 1 aim and fire, 2 reload, 3 run, 4 strikes, 5 pickup; the panel's Loop)
QVR_CVAR(vr_posestudio_live_speed, "1", CVAR_NONE)    // ... its speed, 0.1..1 (the panel's Speed: host_timescale while it plays)
QVR_CVAR(vr_posestudio_live_follow, "1", CVAR_NONE)   // ... a key dragged at a paused frame: 1 moved by the drag over its share there (the part follows the hand at that frame); 0 by the drag
QVR_CVAR(vr_posestudio_live_walk, "1", CVAR_NONE)    // ... paused: 1 the sticks walk and turn (the player in real time, the world stopped), scrubbing with a grip held on nothing or a hand at the panel; 0 the sticks scrub (before)
QVR_CVAR(vr_posestudio_panel, "", CVAR_ARCHIVE)       // the Pose Studio's panel where you put it (its handle: grip to move it), from your head's place and yaw: forward left up (metres), pitch yaw roll (degrees); empty: the default place (Recentre)
QVR_CVAR(vr_posestudio_panel_folded, "0", CVAR_ARCHIVE) // ... 1 folded to its handle bar (Fold / Unfold)
QVR_CVAR(vr_agarms_pole_key, "10", CVAR_NONE)          // an elbow's pole set by a Pose Studio key (its share 1) weighed this much against its wrist's comfort and its limits (4 before: it drifted off where it was put)
QVR_CVAR(vr_agarms_chest_most, "6", CVAR_NONE)       // ... the chest turned at most this much (degrees; its pitch two thirds of it) toward a two-handed hold's grips beyond comfortable reach; 0 none
QVR_CVAR(vr_agpose_rigbase, "0", CVAR_NONE)           // armed humanoids (rigauto3, vr_agrigbase.cpp): 1 the base pose's shoulders, arms, rest grips and fit derived from each kind's rig (the grunt's carried to it, shoulder-anchored, a share of each arm's reach, its chest's forward clearance); 0 the rows typed per kind (Debug: Armed Humanoids: Rig-Derived Base Pose)
QVR_CVAR(vr_agpose_rigbase_clear, "1", CVAR_NONE)     // ... the forward clearance: this times how far its chest's front is ahead of the grunt's (from its shoulders)
// Armed humanoids' weapon holds (vr_agholds.inc; Combat > Armed Grunts > Weapon Holds): vr_agrunt_hold_<kind>_<weapon>
// 0 Auto, 1 One-Handed, 2 Two-Handed (vr_agrunt_enforcer_one_hand, retired, is Auto's enforcer pistols in one hand).
// A gun's pose category (QVR_AGGUN): vr_agrunt_posecat_<kind>_<weapon> 0 Auto, 1 Rifle, 2 Pistol, 3 Shoulder Launcher,
// 4 Sprayer, 5 Laser Cannon, 6 Widowmaker.
#define QVR_AGHOLD(key, code, label, grunt, enforcer) \
    QVR_CVAR(vr_agrunt_hold_grunt_##key, "0", CVAR_ARCHIVE | QVR_RULE) \
    QVR_CVAR(vr_agrunt_hold_enforcer_##key, "0", CVAR_ARCHIVE | QVR_RULE)
#define QVR_AGGUN(key, code, label, grunt, enforcer, category) \
    QVR_AGHOLD(key, code, label, grunt, enforcer) \
    QVR_CVAR(vr_agrunt_posecat_grunt_##key, "0", CVAR_ARCHIVE | QVR_RULE) \
    QVR_CVAR(vr_agrunt_posecat_enforcer_##key, "0", CVAR_ARCHIVE | QVR_RULE)
#include "vr_agholds.inc"
#undef QVR_AGGUN
#undef QVR_AGHOLD
QVR_CVAR(vr_posestudio_live_warm,"0.4", CVAR_NONE)   // ... seconds of the tape solved again before a paused frame with an edit laid on (the eases see it as play would)
QVR_CVAR(vr_agrunt_armpose_slots, "0", CVAR_NONE)    // debug/test: the armed humanoids' arm pose slots used (0 all 128; vr_agrunt_armpose_check's test caps them: a drawn one takes an undrawn one's slot)
QVR_CVAR(vr_agrunt_freeze, "0", CVAR_NONE)           // 1: armed monsters hold still in their idle pose, their weapons ready (the Grip Editor; QC vr_armedgrunt.qc), AI held; 0 off
QVR_CVAR(vr_enemygun_spent_smoke, "5", CVAR_ARCHIVE | QVR_RULE)     // seconds a one-use weapon smokes once emptied and at each dry pull (burst rifle, laser rifle, AD soldiers' guns, chainsaw, drill, flare gun; held or dropped; 0: never; VR_OneUse_Spent)
QVR_CVAR(vr_enemygun_spent_crackle, "1", CVAR_ARCHIVE | QVR_RULE) // seconds it crackles all over with lightning's lasting arcs then, as a struck corpse (0: never)
QVR_CVAR(vr_enemygun_spent_shake, "0.3", CVAR_ARCHIVE | QVR_RULE)   // model units the spent gun shakes in the hand while it crackles (and 4 degrees a unit; fading with its arcs; 0: still; vr_shock.cpp gunShake)
QVR_CVAR(vr_enemygun_spent_haptics, "0.35", CVAR_ARCHIVE | QVR_OWN) // and how hard it buzzes in the hand then (0: not at all)
QVR_CVAR(vr_adgun_drops, "1", CVAR_ARCHIVE | QVR_RULE) // AD support: Arcane Dimensions' armed soldiers drop their own guns as they die (QC vr_ad_enemyguns.qc; the plain soldier and enforcer Quake VR's burst rifle and laser rifle); 0: none
QVR_CVAR(vr_adgun_hose, "1", CVAR_ARCHIVE | QVR_RULE) // AD support: holding the pyro's flamethrower or the fumigator's poison sprayer, a small fuel tank on your back and a hose from it to the gun (vr_adtank.cpp); 0: none
QVR_CVAR(vr_adgun_hose_route, "0", CVAR_ARCHIVE | QVR_RULE) // ... the hose's way from the tank to the gun, on the gun's hand's side: 0 through a clip at the hip, 1 over the shoulder
QVR_CVAR(vr_adgun_hose_arms, "1", CVAR_ARCHIVE) // ... kept out of the drawn arms (capsules round the upper arm and forearm, vr_adtank.cpp); 0 through them
QVR_CVAR(vr_adgun_tank_world, "1", CVAR_ARCHIVE | QVR_RULE) // ... lying about (dropped, thrown, a monster's): the gun's tank beside it, a prop held to it by a rope, a hose between them (QC vr_ad_enemyguns.qc "Fuel tanks"; vr_box3d.cpp, vr_adtank.cpp); 0 none
QVR_CVAR(vr_adgun_tank_rope, "0.9", CVAR_ARCHIVE | QVR_RULE) // ... the rope's most from the gun's grip to the tank's middle, metres (its hose drawn as long, and a little more)
QVR_CVAR(vr_adgun_tank_worn, "1", CVAR_ARCHIVE | QVR_RULE) // ... armed monsters holding a flamethrower or poison sprayer wear its tank on their back, hosed to it, shootable (QC vr_adtankworn.qc); 0 none
QVR_CVAR(vr_adgun_tank_worn_side, "7", CVAR_ARCHIVE) // ... that worn tank moved this many units to the wearer's right of its back's middle (beside the worn backpack, the weapon hand's side; 0: in the middle, through the pack)
QVR_CVAR(vr_adgun_tank_worn_back, "0", CVAR_ARCHIVE) // ... and this many units farther out from the back (in: negative)
QVR_CVAR(vr_adgun_tank_worn_enforcer_back, "-10", CVAR_ARCHIVE | QVR_RULE) // the enforcer's worn tank (its own, in place of the two above: enftank): this many units farther out (in: negative), from its closed back, or from its worn pack's back while it wears one
QVR_CVAR(vr_adgun_tank_worn_enforcer_side, "10", CVAR_ARCHIVE | QVR_RULE) // ... this many units to its right (the weapon hand's side)
QVR_CVAR(vr_adgun_tank_worn_enforcer_up, "0", CVAR_ARCHIVE | QVR_RULE) // ... this many units up along its back
QVR_CVAR(vr_adgun_tank_worn_enforcer_pitch, "0", CVAR_ARCHIVE | QVR_RULE) // ... tipped (degrees, its top back: positive)
QVR_CVAR(vr_adgun_tank_worn_enforcer_yaw, "0", CVAR_ARCHIVE | QVR_RULE) // ... turned (degrees)
QVR_CVAR(vr_adgun_tank_worn_enforcer_roll, "0", CVAR_ARCHIVE | QVR_RULE) // ... rolled (degrees)
QVR_CVAR(vr_adgun_tank_worn_ogre_back, "-1", CVAR_ARCHIVE | QVR_RULE) // the armed ogre's worn tank (its own too, ogresaw): this many units farther out from its back (in: negative)
QVR_CVAR(vr_adgun_tank_worn_ogre_side, "10", CVAR_ARCHIVE | QVR_RULE) // ... this many units to its right (the weapon hand's side), beside its pack
QVR_CVAR(vr_adgun_tank_worn_ogre_up, "7", CVAR_ARCHIVE | QVR_RULE) // ... this many units up along its back
QVR_CVAR(vr_adgun_tank_worn_ogre_pitch, "0", CVAR_ARCHIVE | QVR_RULE) // ... tipped (degrees, its top back: positive)
QVR_CVAR(vr_adgun_tank_worn_ogre_yaw, "0", CVAR_ARCHIVE | QVR_RULE) // ... turned (degrees)
QVR_CVAR(vr_adgun_tank_worn_ogre_roll, "0", CVAR_ARCHIVE | QVR_RULE) // ... rolled (degrees)
QVR_CVAR(vr_adgun_hosecut, "1", CVAR_ARCHIVE | QVR_RULE) // ... a blade (a sword's, an axe's, a knife's, the chainsaw's) swung across the hose between a gun and its tank lying about cuts it: the gun spent, the tank a prop of its own (QC vr_ad_enemyguns.qc "Cutting the hose"); 0 never
QVR_CVAR(vr_adgun_hose_holstered, "1", CVAR_ARCHIVE | QVR_RULE) // ... a holstered one's hose to the back tank too (one tank for every fuelled gun carried: the last held one's); 0 none, and no tank for holstered ones alone
QVR_CVAR(vr_adgun_fumigator_poison, "6", CVAR_ARCHIVE | QVR_RULE) // ... the poison it leaves: damage a second (0: none)
QVR_CVAR(vr_adgun_fumigator_poisontime, "4", CVAR_ARCHIVE | QVR_RULE) // ... and for how many seconds (a puff more: from then on, the stronger poison kept)
QVR_CVAR(vr_adgun_crossbow_bolt_sound, "0.35", CVAR_ARCHIVE | QVR_OWN) // ... the next bolt's soft shimmer as it morphs in (vr/xbow_bolt_in.wav: its volume; 0 none)
QVR_CVAR(vr_adgun_crossbow_anim, "1", CVAR_ARCHIVE | QVR_RULE) // ... a bolt in its groove while it is ready (morphing in), fired from there; its string snapping forward and its limbs flexing at a shot, drawn back for the next (vr_adcrossbow.cpp); 0: none
QVR_CVAR(vr_adgun_crossbow_anim_at, "-1", CVAR_NONE) // debug: the crossbows in the hands drawn this many seconds after a shot (a frame strip; loaded); -1: as they are
QVR_CVAR(vr_admelee_drops, "1", CVAR_ARCHIVE | QVR_RULE) // AD support: Arcane Dimensions' melee monsters drop their weapons as they die (QC vr_ad_melee.qc: the death fury its two swords, the death knight, zombie knight and death guard their swords, the hunter ogres their hammer and mace)
QVR_CVAR(vr_flail_chain, "0.6", CVAR_ARCHIVE | QVR_RULE) // AD support: the death sergeant's flail: its chain's length, metres, from the handle's end to the head (vr_box3d_flail.cpp: a rope) (his 0.6, 0.45 before vr_cfg_version 202)
QVR_CVAR(vr_flail_world, "1", CVAR_ARCHIVE | QVR_RULE) // ... lying about (dropped, thrown, a death sergeant's): its head a prop of its own on its chain (QC vr_ad_melee.qc VR_FlailHead_Attach; vr_box3d.cpp's rope, vr_adtank.cpp's drawn chain); 0 the handle alone
QVR_CVAR(vr_flail_debug, "0", CVAR_NONE) // debug: 1 each blow of its head ("flail:" lines, QC's and the engine's hits), 2 its head's state every frame, 3 also the drawn head and handle's end every drawn frame ("flail drawn")
QVR_CVAR(vr_adgun_ad_copies, "2", CVAR_ARCHIVE | QVR_RULE) // AD support: AD's flame and poison sprites drawn this many more times, between each and where it came from (0..3; 0: AD's alone): a fuller stream, drawn only (his 2, 0 before vr_cfg_version 182)
QVR_CVAR(vr_adgun_plasma_fx, "1", CVAR_ARCHIVE | QVR_RULE) // AD support: the plasma bolts (progs/proj_plasma.mdl: the Plasma Gun's, the plasma soldiers' and centurions') crackle with small lightning arcs round them, this many (0..3; 0 none); their blue light: vr_projectile_lights (vr_emissive.cpp, vr_shock.cpp projectileArcs)
QVR_CVAR(vr_adgun_fx_scorch, "1", CVAR_ARCHIVE | QVR_RULE) // AD support: scorch marks where the flamethrowers' fire licks a wall or floor: one where every flame is spent on one (under 1: that share of them; over: a little bigger), and now and then as the stream flies by close (0..3; 0 none). Cheap: baked straight into the permanent layer, never live (vr_decals.cpp MarkOptions::bakeNow; archive/ROUND22.md, "Cheap scorch marks")
QVR_CVAR(vr_adgun_bolt_fx, "1", CVAR_ARCHIVE | QVR_RULE) // AD support: AD's plasma rifles' bolts electric: a faint smoke, arcs and sparks along them, at the muzzle and the hit (0: AD's grenade smoke trail)
QVR_CVAR(vr_debug_chainsaw, "0", CVAR_NONE)           // 1: print the chainsaws' pulls, starts, stalls and cuts; 2: also draw the cord's reach
QVR_CVAR(vr_wofs_version, "0", CVAR_ARCHIVE)          // the weapon settings changes the config has taken (vr_weapons.cpp)
QVR_CVAR(vr_carry_take, "0", CVAR_ARCHIVE | QVR_RULE)            // taking a carried box: 0 let go of it at a holster, 1 the trigger, 2 either
QVR_CVAR(vr_carry_autocollect, "0", CVAR_ARCHIVE | QVR_RULE)     // an ammo or health box taken in a hand (a grip, a force grab's catch) is taken at once, drawn shrinking into the hand (full up: the "full" cue, still held); 2 a backpack too; 0 off
QVR_CVAR(vr_forcegrab_pack_collect, "1", CVAR_ARCHIVE | QVR_RULE) // a backpack a force grab brings into the hand is taken at once, as touching it would (flatscreen play and headset; not with vr_carry_autocollect 0 in a headset); 0 held, to put away
QVR_CVAR(vr_carry_full_cue, "1", CVAR_ARCHIVE | QVR_RULE)        // a box put away at a holster or pouch (or taken at once: vr_carry_autocollect) while you are full up of it: a "full" knock and a haptic tick (it drops there); 0 silent
QVR_CVAR(vr_collect_fx, "1", CVAR_ARCHIVE | QVR_RULE)            // what a hand puts away at a holster or pouch (a box, a key, a power-up, a round, a grenade) is drawn shrinking into it (visual only: vr_collectfx.cpp)
QVR_CVAR(vr_collect_fx_time, "0.25", CVAR_ARCHIVE | QVR_RULE)     // with it: seconds it takes to go in (game time: slowed in bullet time)
QVR_CVAR(vr_collect_fx_size, "0.2", CVAR_ARCHIVE | QVR_RULE)      // with it: its size when it is gone (of its own)
QVR_CVAR(vr_test_collect_chamber_off, "-1", CVAR_NONE) // (tests: vr_revolver_test.qc) set as a shell slid into a heavy revolver's chamber ends: how far its way's end is off the axis of the shell drawn in that chamber (units; 99 not measured)
QVR_CVAR(vr_test_propguns_shots, "0", CVAR_NONE) // (tests: vr_propguns_test.cpp, propguns2) 1: test 88 ends with two screenshots of its guns (the open super shotgun and its mount, the revolver loaded; then shut and emptied)
QVR_CVAR(vr_test_magslide, "0", CVAR_NONE)            // (tests: vr_magslide_test.qc) 1 the main hand's, 2 the off hand's: a magazine's slide measured as drawn each frame, in the gun's frame, into the next:
QVR_CVAR(vr_test_magslide_mode, "0", CVAR_NONE)       // what it does now: 0 nothing, 1 seating, 2 sliding out
QVR_CVAR(vr_test_handblood, "0", CVAR_NONE)           // (tests: vr_wpnany_test.cpp) set by the view: the record id of the main hand's weapon when its blood is drawn on it, 0 none, -1 no weapon drawn there
QVR_CVAR(vr_test_attachblood, "0", CVAR_NONE)         // (tests: vr_wpnany_test.cpp) set by the view: the record id of the weapon whose blood an attachment drawn now shows (a bloody dagger on a gun), 0 none
QVR_CVAR(vr_test_magslide_frames, "0", CVAR_NONE)     // the frames measured, since the slide began
QVR_CVAR(vr_test_magslide_first, "0", CVAR_NONE)      // how far out along the well's line on its first frame (world units)
QVR_CVAR(vr_test_magslide_last, "0", CVAR_NONE)       // on its last
QVR_CVAR(vr_test_magslide_full, "0", CVAR_NONE)       // its full travel (world units)
QVR_CVAR(vr_test_magslide_off, "0", CVAR_NONE)        // the most it was off the well's line (world units)
QVR_CVAR(vr_test_magslide_step, "0", CVAR_NONE)       // the most it moved along the line in a frame (world units)
QVR_CVAR(vr_test_magslide_x, "0", CVAR_NONE)          // the drawn magazine's middle in the world, on its last frame
QVR_CVAR(vr_test_magslide_y, "0", CVAR_NONE)
QVR_CVAR(vr_test_magslide_z, "0", CVAR_NONE)
QVR_CVAR(vr_debug_collect_fx, "0", CVAR_NONE)         // 1: print each thing put away (its model, from where, the holster's hotspot) and when it is gone in; 2: also each frame's size and distance left
QVR_CVAR(vr_carry_local, "1", CVAR_ARCHIVE | QVR_RULE)           // what you carry is drawn in your hand as it moves this frame (0: where the server has it, a frame or a ping behind)
QVR_CVAR(vr_held_surface_fit, "1", CVAR_ARCHIVE | QVR_RULE)      // a gripped box, gib or backpack sits against the palm, pushed out of the fist, instead of sunk into the hand (0: where it was gripped)
QVR_CVAR(vr_held_collide, "1", CVAR_ARCHIVE | QVR_RULE)          // props held one in each hand meet, and a prop and the weapon in the other hand: drawn kept apart, each hand moved back with what it holds (looks only; vr_held.cpp meetFrame)
QVR_CVAR(vr_held_collide_walls, "1", CVAR_ARCHIVE | QVR_RULE)    // a prop held in one hand stops at the walls: drawn held out of them, the hand with it (looks only; vr_held.cpp wallFrame)
QVR_CVAR(vr_held_collide_monsters, "1", CVAR_ARCHIVE | QVR_RULE) // a prop held in one hand stops at the monsters' drawn models, the hand with it, as weapons do (vr_model_collide, vr_model_collide_max; looks only: vr_modelcollide.cpp); never dropped for it
QVR_CVAR(vr_grip_fit, "1", CVAR_ARCHIVE | QVR_OWN)              // once per grab: a prop the drawn hand (palm, back, wrist; fingers as they grip) sinks into is moved out of the hand the least way that leaves it on the surface, and held there (vr_gripfit.cpp; 0: off)
QVR_CVAR(vr_weapon_grab_slack, "0", CVAR_ARCHIVE | QVR_RULE)     // cm: a weapon lying about is taken with the fist up to this much farther off its drawn surface than vr_carry_grab_bias (a gun lying flat on the floor is thinner than the lowest the fist gets over it: 3 cm)
QVR_CVAR(vr_weapon_grab_handle_leniency, "5", CVAR_ARCHIVE | QVR_RULE) // cm: a weapon lying about (resting or barely moving, not in the air) is taken by the fist at its handle (the hand's point within vr_weapon_grab_anywhere_min of it) this much farther off it than vr_weapon_grab_slack allows; not a mid-air catch, not a force grab (its catch takes it as it arrives); 0: as anywhere else on it
QVR_CVAR(vr_weapon_grab_hotspots, "1", CVAR_ARCHIVE | QVR_RULE)  // 1: an empty hand gripping a weapon lying about nearer one of its grip or blade hotspots than its handle (a chainsaw's front handle, a crowbar's bar) carries it by that hotspot, as the two-handed hand-off does, until a hand takes its handle (not a cup hotspot; a force grab always takes the handle); 0: always by its handle
QVR_CVAR(vr_weapon_catch_handle_leniency, "6", CVAR_ARCHIVE | QVR_RULE) // cm: a weapon in the air (tossed, flipped, spinning; not one a force grab pulls) is caught by the fist at its handle (the hand's point within vr_weapon_grab_anywhere_min of it) this much off its drawn surface (archive/ROUND22.md, "Mid-air catches"); 0: only by the fist on it
QVR_CVAR(vr_weapon_grab_anywhere, "1", CVAR_ARCHIVE | QVR_RULE)  // 1: a weapon is held wherever a hand grips it, away from its handle and hotspots (vr_weapon_grab_anywhere_min), as a prop is: taken off the floor there, the other hand on a held one (vr_weapon_anygrip_mode), both hands on a carried one; held off its handle it does not fire (melee and throws work), a hand taking the handle uses it (vr_twohand.cpp, round 21 "Weapons held anywhere"); 0: only by the handle and hotspots
QVR_CVAR(vr_weapon_grab_anywhere_min, "12", CVAR_ARCHIVE | QVR_RULE) // cm: with it, how far from the weapon's handle and its grip and blade hotspots a hand must grip it to hold it there (nearer: the handle or the hotspot, which take priority)
QVR_CVAR(vr_weapon_anygrip_mode, "0", CVAR_ARCHIVE | QVR_OWN)  // the other hand gripping a weapon held by its handle away from its hotspots: 0 steers the aim as a foregrip (two-handed aiming from where it holds it), 1 supports its weight only (the aim stays the holding hand's), 2 a rigid two-handed hold (the weapon follows both hands, as a prop held in both); each weapon may override it (vr_wofs_anygrip_mode_NN: -1 this)
QVR_CVAR(vr_pole_slide, "1", CVAR_ARCHIVE | QVR_OWN)          // a pole weapon held in both hands (the Crystal Lance; POLEWEAPONS.md): the weapon hand slides along the pole too, while its grip is loose and the other hand's closed (vr_twohand.cpp poleShift); 0 only the other hand slides
QVR_CVAR(vr_pole_grip_fixed, "1", CVAR_ARCHIVE | QVR_OWN)    // vrspear (his VR note 2026-11-26 20:09): a pole weapon's other hand (spear, Lance; VR's FREE_POLE grip) stays at the point of the shaft where it took hold, held and stuck in a body (vr_twohand.cpp updateFree); 0 it slides along the shaft with the hand
QVR_CVAR(vr_pole_slide_grip, "0.6", CVAR_ARCHIVE | QVR_OWN)   // ... the analog grip under which a hand's grip is loose (slides), at or over closed (holds); controllers whose grip is only a button never slide the weapon hand
QVR_CVAR(vr_debug_buttons, "0", CVAR_NONE)            // prints each controller button press and release (the hand, the button, its key and binding, and what took it: the posing mode, a voice note, the flashlight...), and the interaction profile the runtime picked for each hand when it changes
QVR_CVAR(vr_debug_hands, "0", CVAR_NONE)              // prints each hand's state when it changes (2: every frame): the grip, what it holds (weapon, carried object, force grab, flashlight), its climbing hold and why a grip takes none, the hotspot (vr_climb.cpp debugHands)
QVR_CVAR(vr_debug_carry, "0", CVAR_NONE)              // draws, for each hand near a carriable thing, the grab test: the box the thing is drawn in, the fist tested (its spheres; the nearest bright) and the nearest point of its surface (green: it touches, in reach); 2: also carry_trace.txt, what is carried and both hands every frame, and each grab test printed; 3: and the fists not near
QVR_CVAR(vr_debug_grab, "0", CVAR_NONE)               // prints each grip the grab query (vr_grab.hpp, Quake/game/vr_grab.cpp) gives a W_Frame take: the kind, the thing, how far
QVR_CVAR(vr_debug_hand_collide, "0", CVAR_NONE)       // prints, each frame a free hand meets the weapon or the prop the other hand holds, how near the real and the drawn hand's palm and knuckles are to its surface (cm, negative in it), how far it and the thing are drawn held back (vr_hand_collide); 2: also each point held and its plane
QVR_CVAR(vr_debug_arm, "0", CVAR_NONE)                // prints each drawn arm's IK once (the shoulder, elbow and wrist in the body's axes, cm; the elbow's swing; the wrist's bend and twist against the forearm), then turns itself off; 2: every frame; 5: each frame each arm's elbow step (units, from the shoulder in yaw axes) and its parts (armstep: the pole's elbow, the wrist, tuck, spread, swivel, out); 6: each new largest elbow step, and past the wrist's (elbowmax)
QVR_CVAR(vr_debug_lean, "0", CVAR_NONE)               // lean_trace.txt (the game directory): the head, the box, the lean, the pelvis and the feet every frame, and the lean's cues (vr_lean_detect)
QVR_CVAR(vr_debug_body_error, "0", CVAR_NONE)         // twice a second, where the game thinks your feet are in the room and which way your body faces there, against where they were at the mark (vr_body_error mark; marked when turned on): standing still in the room, leaning and turning with the stick, both should stay near 0
QVR_CVAR(vr_debug_body_heights, "0", CVAR_NONE)       // twice a second, metres above the body's floor: the eyes (as calibrated, as learnt standing), the pelvis, the knees and ankles and how straight the legs are, the ammo pouch and the hip holsters (and from the pelvis), the grenade pouch, the chest holsters (archive/ROUND22.md, "Body and Equipment")
QVR_CVAR(vr_grapple_test_stuck, "0", CVAR_NONE)       // what hangs on the rope (a loose hook, a hooked prop) stays where it is, as if snagged (tests the rope holding you back)
QVR_CVAR(vr_debug_rope, "0", CVAR_NONE)                // each grappling hook rope's drawn chain (points white, pieces green), the corners it wraps round (red) and its taut path (yellow) (vr_rope.cpp)
QVR_CVAR(vr_debug_hitzones, "0", CVAR_NONE)          // 1 animated positional damage surfaces, 2 legacy decapitation reference zones, 3 both; precise hits off: standing box/ray references
QVR_CVAR(vr_debug_hitzones_xray, "0", CVAR_NONE)     // see animated region surfaces through models and walls
QVR_CVAR(vr_debug_disarm, "0", CVAR_NONE)            // each armed humanoid's (alive or an active ragdoll) held weapon and hand volumes as the disarm, grab, strike, parry and shot-disarm tests use them, your fists and blow lines, the weapon a grip would take now and the one in a tug, and the last disarm-relevant hit (QC vr_disarmviz.qc, vr_disarmviz.cpp); 2: also prints each hit and each hover change (disarmviz:)
QVR_CVAR(vr_debug_physics_shapes, "0", CVAR_NONE)     // Box3D's bodies drawn as wireframes (props awake green, asleep blue, held yellow, doors purple, monsters orange, players cyan, hanging pickups grey; contact points), and the hands' grab probes (as vr_debug_carry)
QVR_CVAR(vr_debug_hand_bones, "0", CVAR_NONE)         // the jointed hands' joints and bones, the grasp's contact spheres (green touching, yellow near, red sunk in) and the palm's fit (where it was, where the grasp put it)
QVR_CVAR(vr_carry_two_hands, "1", CVAR_ARCHIVE | QVR_RULE)       // a box, backpack, gib, head or armour carried in one hand can be gripped by the other too: held in both, it follows both hands (vr_carry2h.cpp)
QVR_CVAR(vr_carry_two_hands_solid, "1", CVAR_ARCHIVE | QVR_RULE)  // with it: what is held in both hands stops at the level's solids (walls, floors, doors) and slides along them, however hard the hands push (vr_carry2h.cpp clear)
QVR_CVAR(vr_forcegrab_fx, "1", CVAR_ARCHIVE | QVR_RULE)          // force grab's beam and energy tendril from the hand, and the pulled object's trail
QVR_CVAR(vr_forcegrab_hue, "-1", CVAR_ARCHIVE | QVR_OWN)        // their colour, the glow's and the sparkles': hue (degrees; 215 blue; -1 vr_player_hue)
QVR_CVAR(vr_forcegrab_saturation, "0.7", CVAR_ARCHIVE | QVR_OWN) // and saturation (1 as made, 0 white, up to 2; times vr_player_saturation while the hue is the player's; 0.7: as the wrist gadget's screen)
QVR_CVAR(vr_grab_gibs, "1", CVAR_ARCHIVE | QVR_RULE)             // gibs and heads: 0 left alone, 1 picked up and thrown by hand, 2 also force-grabbed
QVR_CVAR(vr_carry, "1", CVAR_ARCHIVE | QVR_RULE)                 // ammo and health boxes: grip to carry, trigger to take, nudge with hands and guns (0: touch takes them)
QVR_CVAR(vr_armor_wear, "1", CVAR_ARCHIVE | QVR_RULE)            // armour: 1 a physics object you carry and put on by letting go of it over your torso, 0 touching takes it (the kind: next map)
QVR_CVAR(vr_item_objects, "1", CVAR_ARCHIVE | QVR_RULE)          // the map's keys, runes, the biosuit, the wetsuit, the horn: 1 physics objects once a hand or a force grab takes them (taken at a holster), 0 touching takes them (the kind: next map). The map's weapons are objects in both, a hand or a force grab takes them; with 0 walking over one takes it as well, into a free hand
QVR_CVAR(vr_carry_body_collision, "1", CVAR_ARCHIVE | QVR_RULE) // solid carried crates, barrels and explosive boxes stop at the carrier's torso (one or both hands)
QVR_CVAR(vr_carry_move_mass, "100", CVAR_ARCHIVE | QVR_RULE) // kg of solid carried props which halve stick locomotion speed; 0 disables mass load
QVR_CVAR(vr_carry_move_size, "1", CVAR_ARCHIVE | QVR_RULE) // metres of carried props' longest dimensions without bulk load; twice this halves speed; 0 disables bulk load
QVR_CVAR(vr_carry_move_min, "0.35", CVAR_ARCHIVE | QVR_RULE) // minimum stick locomotion fraction under carry load; 1 disables carry slowdown
QVR_CVAR(vr_carry_drag, "0.25", CVAR_ARCHIVE | QVR_RULE) // a body held in a hand (a ragdoll, an active ragdoll, an enemy held) cuts your walk speed by this times its mass over a grunt's (80 kg: a grunt slows you 25%); 0 none
QVR_CVAR(vr_carry_drag_max, "0.7", CVAR_ARCHIVE | QVR_RULE) // the most the bodies held cut your walk speed (0.7: to 30%)
QVR_CVAR(vr_carry_melee_mult, "1.5", CVAR_ARCHIVE | QVR_RULE)   // punches with a box in hand hurt this much more
// A heavy prop thrown (QC vr_carry.qc VR_Thrown_HeavyMult; NOTES.md vrfiringrange_2026-10-07_23-00-55: a barrel thrown with
// both hands hurt for about 14, a blow with it about 90): its throw's damage times (mass / from)^exp, at most max.
// Flung props (vr_carry.qc VR_Prop_Flung): a prop never thrown (flung on the grapple, batted, knocked flying) that meets a
// monster (or a player) fast enough hurts it: its throw's base damage (vr_carry_throw_damage, vr_gib_throw_damage, a
// weapon's) times its Throw Damage x, vr_prop_impact_mult, its speed into it over vr_prop_impact_min_speed (at most
// vr_prop_impact_speed_max) and (mass / vr_prop_impact_weight_ref)^vr_prop_impact_weight_curve (at most _weight_max).
QVR_CVAR(vr_prop_touch_verify, "0", CVAR_NONE) // run skipped callbacks and verify their entity/global/network state (sample each touch type per frame)
QVR_CVAR(vr_prop_impact_damage, "1", CVAR_ARCHIVE | QVR_RULE)        // on
QVR_CVAR(vr_prop_impact_players, "1", CVAR_ARCHIVE | QVR_RULE)       // 1: players too (never the one who just let go of it), 0: monsters only
QVR_CVAR(vr_gib_spawn_harmless, "0.5", CVAR_ARCHIVE | QVR_RULE)      // s a gib, head or small gib just made can't hurt anyone as a flung prop (gibbing a body you stand on hurt you)
QVR_CVAR(vr_prop_drop_grace, "0.75", CVAR_ARCHIVE | QVR_RULE)         // s a weapon or backpack a monster just dropped can't hurt players (vr_prop_impact_players)
QVR_CVAR(vr_prop_drop_falls_only, "1", CVAR_ARCHIVE | QVR_RULE)     // after it, it hurts a player only falling on him or thrown by a hand (0: as any flung prop)
QVR_CVAR(vr_prop_drop_pass_inside, "1", CVAR_ARCHIVE | QVR_RULE)    // made inside a player or a monster (one killed underfoot), it passes through it until clear (0: Box3D pushes it out, flinging it)
QVR_CVAR(vr_prop_impact_min_mass, "1", CVAR_ARCHIVE | QVR_RULE)      // kg: lighter props never hurt so
QVR_CVAR(vr_prop_impact_min_speed, "8", CVAR_ARCHIVE | QVR_RULE)     // m/s towards what it meets (less for things over 10 kg: heavy leniency)
QVR_CVAR(vr_prop_impact_mult, "1", CVAR_ARCHIVE | QVR_RULE)          // the damage times this
QVR_CVAR(vr_prop_impact_speed_max, "3", CVAR_ARCHIVE | QVR_RULE)     // the most its speed multiplies the damage (speed / least speed)
QVR_CVAR(vr_prop_impact_weight_curve, "0.5", CVAR_ARCHIVE | QVR_RULE) // exponent of mass / reference (0: mass changes nothing; 1: in proportion)
QVR_CVAR(vr_prop_impact_weight_ref, "3", CVAR_ARCHIVE | QVR_RULE)    // kg: the mass that deals the base damage (lighter less, heavier more)
QVR_CVAR(vr_prop_impact_weight_max, "2.5", CVAR_ARCHIVE | QVR_RULE)  // the most mass multiplies the damage
QVR_CVAR(vr_gib_destroy, "1", CVAR_ARCHIVE | QVR_RULE)           // gibs and heads can be destroyed (shot, blown up, struck, thrown hard): they burst in a mist of blood
QVR_CVAR(vr_corpse_gib, "1", CVAR_ARCHIVE | QVR_RULE)            // corpses can be gibbed: shot, blown up or struck enough, they burst into gibs
QVR_CVAR(vr_corpse_gib_overkill, "50", CVAR_ARCHIVE)   // a corpse or ragdoll is fully gibbed by explosions (their damage worn down to its corpse health), or by one other hit dealing this much at once (a point-blank super shotgun on the torso); 0: every hit wears it down to a gib, as before
QVR_CVAR(vr_corpse_gib_hit_min, "35", CVAR_ARCHIVE)    // ... or, its corpse health worn out already, by one other hit of at least this much; lesser hits (a pistol, a punch, a blade, the chainsaw, fire, lightning) never fully gib it, however many (limbs, heads and small gibs as ever)
QVR_CVAR(vr_corpse_nogib, "0", CVAR_ARCHIVE | QVR_RULE)          // never gibbed (testing): 0 off, 1 corpses and ragdolls (and dying bodies) take damage but never burst, 2 also monsters die whole (their death code never gibs them)
QVR_CVAR(vr_corpse_collide, "4", CVAR_ARCHIVE | QVR_RULE)        // corpses in the physics (vr_box3d.cpp): 0 none (things pass through), 1 fixed box, 2 heavy pushable box, 3 fixed shape of its pose, 4 heavy pushable shape of its pose
QVR_CVAR(vr_corpse_collide_props, "1", CVAR_ARCHIVE | QVR_RULE)  // loose props (boxes, weapons, gibs, heads lying or falling) meet corpses
QVR_CVAR(vr_corpse_collide_thrown, "1", CVAR_ARCHIVE | QVR_RULE) // thrown things in flight meet corpses (0: they pass through, their hits still hurt)
QVR_CVAR(vr_corpse_collide_held, "1", CVAR_ARCHIVE | QVR_RULE)   // held things (props, weapons, the hands' bodies) push pushable corpses, and props held in both hands stop at them
QVR_CVAR(vr_corpse_collide_player, "0", CVAR_ARCHIVE | QVR_RULE) // the player meets corpses: 0 walks through, 1 steps over them (a 16 unit step), 2 solid (walk round or jump onto)
QVR_CVAR(vr_corpse_collide_monsters, "0", CVAR_ARCHIVE | QVR_RULE) // monsters step over corpses (16 units) instead of walking through
QVR_CVAR(vr_ragdoll, "1", CVAR_ARCHIVE | QVR_RULE)               // ragdolls (experimental; vr_ragdoll.cpp, vr_box3d.cpp): 0 off, 1 the grunt, knight, ogre, enforcer, death knight, rottweiler and scrag: dying, his body goes limp as jointed bodies his mesh is skinned to
QVR_CVAR(vr_ragdoll_start, "0.3", CVAR_ARCHIVE | QVR_RULE)       // when a dying grunt goes limp: a share of his death animation (0 its first frame he isn't solid in, 1 its last: lying still)
QVR_CVAR(vr_ragdoll_max, "8", CVAR_ARCHIVE | QVR_RULE)           // the most ragdolls at once; one more death retires the oldest body to make room (QC VR_Knockdown_MakeRoom), else it lies as a corpse (Corpse Collision)
QVR_CVAR(vr_corpse_placed, "1", CVAR_ARCHIVE | QVR_RULE)         // a mapper's corpses (misc_corpse: Dimension and Dawn of the Machine; QC vr_mg_corpses.qc) are dead monsters' bodies: shot, gibbed, burnt, and near a player ragdolls a hand takes and cuts (their room under vr_ragdoll_max: one no player is near lies as placed again); 0 scenery (the next map load)
// ragdoll rig down as a ragdoll, alive; after a while it gets up (its own fall-and-rise frames, or its death backwards).
QVR_CVAR(vr_knockdown, "1", CVAR_ARCHIVE | QVR_RULE)                 // the feature: 0 off (shoves stagger as before)
QVR_CVAR(vr_knockdown_chance, "0.6", CVAR_ARCHIVE | QVR_RULE)          // every monster's chance times this (testing: 100, every shove)
// (Each monster group's base chance, vr_knockdown_chance_<group>: quakevr/data/groups.txt, Combat > Monster Groups.)
QVR_CVAR(vr_knockdown_onehand, "0.6", CVAR_ARCHIVE | QVR_RULE)         // the chance times this for a one-handed shove,
QVR_CVAR(vr_knockdown_twohand, "1.75", CVAR_ARCHIVE | QVR_RULE)      // and this for a two-handed one
QVR_CVAR(vr_knockdown_surprise, "1", CVAR_ARCHIVE | QVR_RULE)        // a shove of a monster unaware of you (its enemy not you: asleep, idle, fighting another) or from behind (vr_knockdown_surprise_angle) knocks it down for sure, if its monster group can go down from a shove at all (QC VR_Knockdown_Try); 0: its chance as any
// Hits that unbalance (QC vr_hitstagger.qc; Combat > Knockdowns, "Hits Unbalance"): a strong throw or melee blow may make
// a monster lose its balance as a shove does (the active-ragdoll stagger; others: pushed and a forced pain), by chance.
QVR_CVAR(vr_hit_stagger, "1", CVAR_ARCHIVE | QVR_RULE)               // on (0: only shoves and bashes unbalance)
// Ragdoll triggers (QC vr_kdtrig.qc; Combat > Ragdoll Triggers; archive/ROUND22.md, "The flinch removed; ragdoll triggers"): a hit on a living
// humanoid (a kind with an active stagger) in a predefined situation may knock it down as an active ragdoll, as a
// shove's knockdown (it falls, lies, gets up). Each: on, its chance, its least damage (stronger: likelier, up to half
// again at twice it), its push; a monster's resistance divides the chance and multiplies the least damage. Needs
// Knockdowns.
QVR_CVAR(vr_kdtrig, "1", CVAR_ARCHIVE | QVR_RULE)                    // the ragdoll triggers (stairs, ledges, slopes, shotgun range, wounded, strong blows, explosions); 0: none
QVR_CVAR(vr_kdtrig_ledge_on, "1", CVAR_ARCHIVE | QVR_RULE)                     // Ledges: on
QVR_CVAR(vr_kdtrig_stairs_on, "1", CVAR_ARCHIVE | QVR_RULE)                    // Stairs: on
QVR_CVAR(vr_kdtrig_slope_on, "1", CVAR_ARCHIVE | QVR_RULE)                     // Slopes: on
QVR_CVAR(vr_kdtrig_shotgun_on, "1", CVAR_ARCHIVE | QVR_RULE)                   // Shotgun Range: on
QVR_CVAR(vr_kdtrig_wounded_on, "1", CVAR_ARCHIVE | QVR_RULE)                   // Wounded: on
QVR_CVAR(vr_kdtrig_blow_on, "1", CVAR_ARCHIVE | QVR_RULE)                      // Strong Blows: on
QVR_CVAR(vr_kdtrig_blast_on, "1", CVAR_ARCHIVE | QVR_RULE)                     // Explosions: on
// Thrown Bodies and Shoulder Charges (QC vr_kdtrig.qc VR_KdTrig_BodyHit, VR_KdTrig_Tackle; archive/ROUND22.md, "Thrown bodies
// and tackles", "Shoulder charge"): a monster struck by a thrown body (a corpse or a knocked-down one, a hand's throw or
// swing) or by you running into it with a shoulder leading reacts by weight: its weight (Weight times its group's
// resistance) up to Topple Class times the thrower's (the body's mass; yours, Shoulder Charges' Your Weight) can
// topple, up to Stagger Class times it only staggers back, heavier stands. A thrown body's strike: its momentum over
// the monster's (Weight's at Speed); toppling's chance in full from a strike of 1, less below it to none at Least Strike.
QVR_CVAR(vr_kdtrig_thrown_on, "1", CVAR_ARCHIVE | QVR_RULE)          // Thrown Bodies: on
QVR_CVAR(vr_kdtrig_flung, "1", CVAR_ARCHIVE | QVR_RULE)             // Flung Bodies: a body no hand holds, flung by anything (a blast, a fall), strikes monsters and wall-mounted things by its momentum as a thrown one does (0: only thrown or swung ones)
QVR_CVAR(vr_kdtrig_tackle, "1", CVAR_ARCHIVE | QVR_RULE)             // Shoulder Charges: the chance, 0 off (the training dummy judges them, for the motion takes, also off) (Running at full speed into a monster side-on, a shoulder leading, both hands low and close to the body, knocks it back.)
QVR_CVAR(vr_kdtrig_tackle_runup, "0.5", CVAR_ARCHIVE | QVR_RULE)     // ... s you have run at the least speed before it counts (a run-up: a sprint begun beside the monster doesn't; dips under 0.25 s and jumps keep it; 0 none) (his 0.5, 1.5 before vr_cfg_version 189)
QVR_CVAR(vr_kdtrig_tackle_feel, "1", CVAR_ARCHIVE | QVR_RULE)        // ... its feel: the thud on the body, both controllers' rumble and the monster's pain cry as it goes (0 silent)
QVR_CVAR(vr_kdtrig_tackle_shove, "1", CVAR_ARCHIVE | QVR_RULE)       // ... (impacts, his words 2026-12-04: "sliding into an enemy when they're near a ledge still triggers the old toppling animation ... It should use the same basically code path as the updated shove and kick interactions" / "The same for the shoulder charge in VR") 1: a slide's or a shoulder charge's knock is a shove's: near a ledge over it as a shove sends one (a backpedal, or pushed whole over it turning and flailing), else down as a stagger that loses its balance; 0: the old topple where it stands
QVR_CVAR(vr_kdtrig_resist_size, "0.5", CVAR_ARCHIVE | QVR_RULE)      // monster resistance by size: its hull's volume over a grunt's to this power (an ogre's 5.5 times: 2.3), where its kind has none of its own
// Monster groups (vr_mgroups.inc, vr_mgroups.cpp; Combat > Monster Groups; archive/ROUND22.md, "Monster groups"): each group's
// values for every ragdoll trigger and action are data, no cvars: quakevr/data/groups.txt (archive/ROUND23.md, "Monster groups
// as data"), each reached by its old cvar name (vr_mgrp_<group>_<key>, vr_kdtrig_resist_<group>,
// vr_knockdown_chance_<group>) by the config, the console, the menus and the QC.
// Monster health (vr_mgroups.cpp; Combat > Monster Health; archive/ROUND22.md, "1.1 pacing: shell pairs, big monsters' health"):
// a monster's health cut as it first appears, by its full health on a curve: none up to _from, then straight lines
// through (_hp1, _cut1), (_hp2, _cut2), (_hp3, _cut3) (cuts in percent), _cut3 beyond, never more than _max; then times
// its monster group's _health (vr_mgrp_<group>_health, 1). Not the scripted bosses (Chthon's and Shub's kinds, Dawn of
// the Machine's, Arcane Dimensions' wave bosses). Its health and full health (.max_health) both, once (QC .vr_hpscale).
QVR_CVAR(vr_monster_health, "1", CVAR_ARCHIVE | QVR_RULE)        // 1 on; 0 every monster its own health
QVR_CVAR(vr_monster_health_debug, "0", CVAR_NONE)     // 1: a console line for each monster's health as it is set (mhealth: classname, group, before, after)
QVR_CVAR(vr_kdtrig_debug, "0", CVAR_NONE)                 // 1: a line for each ragdoll trigger that fires (which, its chance and roll, the resistance); 2: also each that held and lost its roll, and why your pose isn't a shoulder charge (each half second running fast)
// Impacts (QC vr_ragimpact.qc, the engine's vr_box3d.cpp noteRagImpacts; Combat > Knockdowns, "Impacts"): a knocked-down,
// thrown or held living ragdoll's part striking a wall or the floor hard takes damage by its speed times the mass behind
// it, worn into its head or limb too (past the piece's health: popped); landing on one from a height crushes the part
// under your feet. Corpses held or just thrown wear their pieces the same way.
QVR_CVAR(vr_ragimpact, "1", CVAR_ARCHIVE | QVR_RULE)                 // on (0: only the fall damage of its landings)
QVR_CVAR(vr_ragsmash, "1", CVAR_ARCHIVE | QVR_RULE)                  // a strike that hurts (an impact above) also sounds (a flesh hit and a thud, louder and deeper the harder) and bloodies the wall or floor struck (the gore's splotch: what bleeds, vr_gore on); held, thrown or dropped, alive or dead (QC VR_RagSmash; tunables vr_ragsmash_*); 0: silent and clean
QVR_CVAR(vr_ragsmash_test, "0", CVAR_NONE)                // the QC test of the smash sound and blood (vr_ragsmash_test.qc; Debug > Tests): 1 a grunt's corpse flung slowly at a wall (nothing), then hard (a sound and blood at the wall), ends on "ragsmash: N passed, M failed"
QVR_CVAR(vr_ragimpact_crush_speed, "180", CVAR_ARCHIVE | QVR_RULE)   // units/s: landing slower than this crushes nothing (a jump from the same level lands at about 270 on the floor, 200 on top of a body lying there: both crush; a stair step: 160; a 100-unit drop: 400)
QVR_CVAR(vr_ragimpact_crush_standing, "1", CVAR_ARCHIVE | QVR_RULE)  // standing monsters are crushed too (their head, a limb or the torso under your feet, by positional damage's zones); 0: only ragdolls
QVR_CVAR(vr_ragimpact_crush_cushion, "1", CVAR_ARCHIVE | QVR_RULE)   // a landing that crushed a monster spares you its fall damage (it broke your fall); 0: Quake's fall damage as ever
QVR_CVAR(vr_ragimpact_stomp, "1", CVAR_ARCHIVE | QVR_RULE)           // landing on a standing monster's top at vr_ragimpact_stomp_speed or faster knocks it down (a shove's knockdown: it gets up), if it lives; 0: never
QVR_CVAR(vr_knockdown_time_min, "1.75", CVAR_ARCHIVE | QVR_RULE)      // seconds it stays down, at least,
QVR_CVAR(vr_knockdown_time_max, "3.5", CVAR_ARCHIVE | QVR_RULE)      // and at most (at random between)
QVR_CVAR(vr_knockdown_hit_time, "1", CVAR_ARCHIVE | QVR_RULE)        // seconds each hit while down (a punch, a shot, a stomp) keeps it down at least after it, past its own timer (never past vr_knockdown_keep_max in all)
QVR_CVAR(vr_knockdown_retry, "0.5", CVAR_ARCHIVE | QVR_RULE)         // seconds between tries to get up where there is no room
QVR_CVAR(vr_knockdown_blend, "0.35", CVAR_ARCHIVE | QVR_RULE)        // seconds the body blends from the ragdoll into the get-up
QVR_CVAR(vr_knockdown_getup_speed, "0.8", CVAR_ARCHIVE | QVR_RULE)     // the get-up's frames' speed (1: Quake's 10 a second)
QVR_CVAR(vr_knockdown_getup_slope, "30", CVAR_ARCHIVE | QVR_RULE)    // degrees: a knocked-down monster lying on a slope up to this steep gets up as on level ground (QC VR_Knockdown_Think)
QVR_CVAR(vr_knockdown_getup_force, "4.5", CVAR_ARCHIVE | QVR_RULE)   // s: its get-up due this long and still down (a steeper slope it slides on, no room): it gets up where it lies, forced (never a ragdoll for ever); 0: never
QVR_CVAR(vr_knockdown_getup_shove, "1", CVAR_ARCHIVE)     // a shove or bash on one getting up after a knockdown always lands: back down as an active ragdoll, its down time begun again; 0: it has no effect then, as before
QVR_CVAR(vr_knockdown_getup_shove_step, "0.8", CVAR_ARCHIVE) // ... a shove weaker than this (one hand 0.7, two 1) on one nearly up (past _late of its get-up) is a balance step instead (it staggers along the shove, back or aside, and may still go over: the more bent over, the likelier); 0: every one down
QVR_CVAR(vr_knockdown_getup_shove_late, "0.6", CVAR_ARCHIVE) // ... nearly up: this far through its get-up (0 its start, 1 standing) for the balance step (its balance the less the earlier and the more bent over)
QVR_CVAR(vr_knockdown_push, "1.3", CVAR_ARCHIVE | QVR_RULE)          // (the author's 1.3, 2026-10-11) the knocked body's launch, times the shove's push
QVR_CVAR(vr_knockdown_gun_collide, "1", CVAR_ARCHIVE | QVR_RULE) // Gun Collides With Owner: a knocked-down or staggering enemy's held weapon meets its own torso, head, legs and upper arms (never the hands and forearms on it), so it can't pass through its body (an armed humanoid's: a box on its hand, vr_box3d_gunbody.cpp; a grunt's or enforcer's own gun: its loose piece); 0: only its torso and head (the loose piece), as before. Taken at the next knockdown
QVR_CVAR(vr_knockdown_gun_weight, "3", CVAR_ARCHIVE | QVR_RULE) // that held weapon's box (vr_knockdown_gun_collide; it also meets the level, a dead hand's too) weighs this many times the hand's part that holds it (3: a 0.6 kg hand's gun 1.8 kg; 1: a rocket launcher still went 2.8 units into the floor landing on it). Weightless (0, before) its contacts with the floor and walls were too soft to hold its far end against the arm and the body's weight: a downed grunt's gun sank 16 units into the floor (corpsegun). Only on a corpse and while the box is near the level (2 units, or where its fastest corner gets in 0.1 s), eased in and out over 0.04 s: a living ragdoll's gun away from the level stays weightless under its arm's drive and a player's tugs. Taken when the box is made
QVR_CVAR(vr_knockdown_gun_weld, "1", CVAR_ARCHIVE | QVR_RULE) // 1: while a ragdoll's hand carries that held weapon's box, its wrist is welded (the hand as drawn, a fit over the hand and the forearm, moves with the box's part: the gun stays in the drawn hand and its contacts with the level push the hand and forearm out), the weld turning with the active drive's wrist. 0: a free wrist; the shape left where the level stopped it while the drawn hand bent away, the gun drawn up to 10 units off it (corpsegun). Taken when the box is made
QVR_CVAR(vr_knockdown_gun_level, "0", CVAR_ARCHIVE | QVR_RULE) // which ragdolls' held weapons (vr_knockdown_gun_collide's box) also meet the level, its doors and lifts, with their mass (vr_knockdown_gun_weight), wrist weld and swept collision: 1 a dead one's (a corpse still holding its gun, deathgun; a knocked-down one that dies with it in its hand from the moment its box is out of the level); 2 a knocked-down living one's too (its gun out of the floor and walls; the stagger's and ragspring's aims, the tugs on its gun and the get-ups were tuned without it); 0 none (default, as before corpsegun: through the level; 1's gun weight on a corpse made vr_agrunt_test 280's corpse grips fail 1-2 of 4 over seeds 1-4, weightless it sinks 16 units)
QVR_CVAR(vr_knockdown_gun_heavy, "1", CVAR_ARCHIVE | QVR_RULE) // when that held weapon's box weighs (vr_knockdown_gun_weight): 1 on a corpse, and on a living ragdoll once the box is pressed into the level (a contact 0.5 units deep) until it leaves it (0.1 s), eased in and out over 0.04 s: a living ragdoll's gun off the level stays weightless under its arm's drive and a player's tugs (as they were tuned). 0: always (corpsegun's first fix; its mass made the two-hand tug, ragspring, an elite's get-up and a parry fail)
QVR_CVAR(vr_knockdown_shove_travel, "0.8", CVAR_ARCHIVE | QVR_RULE)  // how far the shoved-down body goes, times how far the same shove carries a standing one (its pelvis, as it lies; box3d ragdollShove); 0: it falls where it stood
QVR_CVAR(vr_knockdown_shove_topple_angle, "90", CVAR_ARCHIVE | QVR_RULE) // degrees it turns over about its feet along the shove (90: from standing to flat), head and chest first; 0: no turn (it falls as it will)
QVR_CVAR(vr_knockdown_shove_topple_time, "0.6", CVAR_ARCHIVE | QVR_RULE) // s it takes to turn that far (slow to start, fastest past halfway, landing)
QVR_CVAR(vr_knockdown_shove_feet_lag, "0.3", CVAR_ARCHIVE | QVR_RULE) // share of the travel its feet lag behind as it turns (its top as far ahead); 0: all of it goes alike
QVR_CVAR(vr_knockdown_shove_max_spin, "300", CVAR_ARCHIVE | QVR_RULE) // deg/s: it never turns faster than this while the shove drives it (no cartwheels)
QVR_CVAR(vr_legsweep, "1", CVAR_ARCHIVE | QVR_RULE)                // a staff-like thing in a hand (a long gun, a crowbar, a sword's hilt, a plank) swept level and fast through a humanoid's lower legs knocks it down, its feet sliding along the sweep, its body toppling over the other way (vr_legsweep.cpp)
QVR_CVAR(vr_legsweep_debug, "0", CVAR_NONE)            // each leg contact's measure and verdict printed (legsweep:), and a sweep's fall traced for a second (legsweep trace:, legsweep fell:); 2: also each hand's thing every frame (its ends)
QVR_CVAR(vr_knockdown_shove_ledge_topple, "100", CVAR_ARCHIVE | QVR_RULE) // deg/s (times the shove's strength): shoved over a ledge, pushed whole (it goes over) and turned over its feet as it falls this fast, up to vr_knockdown_shove_topple_angle (never faster than vr_knockdown_shove_max_spin); 0: it goes over upright
QVR_CVAR(vr_knockdown_shove_ledge_push, "0.7", CVAR_ARCHIVE | QVR_RULE) // shoved over a ledge, its launch along the shove times this (kept up until it is past the edge: it always goes over); 1: the whole shove's
QVR_CVAR(vr_knockdown_shove_ledge_over, "0.45", CVAR_ARCHIVE | QVR_RULE) // shoved over a ledge, once past the edge its speed along the shove eased down to at most this times the speed it was kept at (0..1): it tips over the lip and drops near the ledge's foot; 1: flies on as it goes (before 2026-10-21)
QVR_CVAR(vr_knockdown_ledge, "1", CVAR_ARCHIVE | QVR_RULE)           // a shove that carries it over a ledge always knocks it down (0: the chance as anywhere)
QVR_CVAR(vr_test_shove_run, "0", CVAR_NONE)               // u/s: vr_knockdown_test 21/22 shove as if you ran into it this fast (vr_shove_run_carry); 0: your own velocity
QVR_CVAR(vr_knockdown_ledge_show, "0", CVAR_NONE)       // debug: Show Ledge Shove Zones: a line from your feet ahead along the floor to the first ledge, red where a monster shoved on topples over it at once, yellow where it backpedals to it (vr_ledgeshow.cpp)
QVR_CVAR(vr_knockdown_debug, "0", CVAR_NONE)             // prints each shove's chance and roll, and the get-ups; 2: and each get-up's drawn motion (ragdoll.cpp watchGetup); 3: and each frame's
QVR_CVAR(vr_momentum_shots, "0", CVAR_NONE)             // fallstick (6): 1: vr_systems_test 95 takes a screenshot at falltough's land, collapse, hold and pull-out

QVR_CVAR(vr_ragdoll_inherit, "1", CVAR_ARCHIVE | QVR_RULE)       // share of the death animation's motion its parts start with (0: still)
QVR_CVAR(vr_debug_ragdoll, "0", CVAR_NONE)            // print each ragdoll made, its pushes and blasts
QVR_CVAR(vr_debug_ragdoll_look, "0", CVAR_NONE)       // each ragdoll drawn in its .mdl's rest pose where the entity stands, to compare its look with the .mdl's: 1 its skinned copy ("#rag"), 2 the .mdl itself (pose 0), 3 neither (hidden); vr_ragdoll_draw_info
QVR_CVAR(vr_debug_ragdoll_gun, "0", CVAR_NONE)      // every 0.25 s, each ragdoll's held weapon (its loose piece) as drawn: how far from the part of it that holds it ("gun:"), beside the rest pose's
QVR_CVAR(vr_debug_ragdoll_wall, "0", CVAR_NONE)     // each knocked-down ragdoll every frame: its drives, its pelvis and head, its contacts with walls and floors (N), awake parts, its origin ("wglue"); 2 each part too
// The ragdoll tool (vr_ragtool.cpp, RAGTOOL.md; `-ragtool` or `vr_ragtool`): its choices, shown on its menu page. Not saved.
QVR_CVAR(vr_ragtool_map, "vrragtriggers", CVAR_NONE)  // the room vr_ragtool loads
QVR_CVAR(vr_ragtool_model, "0", CVAR_NONE)            // the subject: its row in vr_ragtool_models (the toolgun's monsters with a rig)
QVR_CVAR(vr_ragtool_behaviour, "0", CVAR_NONE)        // the behaviour Play sets going: its row in vr_ragtool_behaviours
QVR_CVAR(vr_ragtool_hold, "0", CVAR_NONE)             // the virtual hand's hold: 0 chest, 1 head, 2 arm, 3 leg, 4 pelvis
QVR_CVAR(vr_ragtool_dir, "0", CVAR_NONE)              // degrees: where a shove, a blow or a knockdown comes from (0 his front, 90 his left, 180 his back)
QVR_CVAR(vr_ragtool_loop, "0", CVAR_NONE)             // 1: the behaviour played again (a fresh subject) when it ends
QVR_CVAR(vr_ragtool_length, "5", CVAR_NONE)           // s: how long a behaviour's run is watched (and logged) before it ends or loops
QVR_CVAR(vr_ragtool_speed, "1", CVAR_NONE)            // the time scale while the tool runs (host_timescale; 0.25: slow motion)
QVR_CVAR(vr_ragtool_cam_dist, "75", CVAR_NONE)     // units: the camera's distance from the subject (the mouse wheel)
QVR_CVAR(vr_ragtool_cam_shift, "0.3", CVAR_NONE)      // the subject this share of the distance right of the screen's middle (the panel on the left)
QVR_CVAR(vr_ragtool_show_bones, "1", CVAR_NONE)       // the parts' frames and bones
QVR_CVAR(vr_ragtool_show_limits, "1", CVAR_NONE)      // the joints' limits (cones, arcs)
QVR_CVAR(vr_ragtool_show_targets, "1", CVAR_NONE)     // the motors' targets against the parts (ragactive::debugDraw)
QVR_CVAR(vr_ragtool_show_contacts, "1", CVAR_NONE)    // the parts' contacts
QVR_CVAR(vr_ragtool_show_balance, "1", CVAR_NONE)     // the centre of mass, its point on the floor and the feet's support
QVR_CVAR(vr_ragtool_log, "1", CVAR_NONE)              // 1: each run's summary on the console (ragtool:); 2: and a sample every 0.5 s
// The Rig Studio (vr_rigstudio.cpp, RIGSTUDIO.md; `vr_rigstudio`, flat screen only) and its data (vr_rigdata.cpp: rig
// overrides, override tracks, new sequences read from quakevr/rigs and quakevr/anims at a map load).
QVR_CVAR(vr_rigdata_dir, "", CVAR_NONE)               // the folder under the game's the rig and animation files are read from and written to ("": the game folder itself; the tests' own: rigstudio_test)
QVR_CVAR(vr_rig2_forearm_twist, "0.5", CVAR_NONE)      // the share of an armed grunt's hand's twist about its forearm its forearm takes (the authored forearm a hinge: its skin twisted along it, not all at the wrist; 0: all at the wrist)
QVR_CVAR(vr_agarmor, "0", CVAR_NONE)                  // debug (P0, vr_agarmor.cpp): armour shells on every armed humanoid drawn on its authored rig (P0: the grunt): 0 none, 1 green, 2 yellow, 3 red, 4 one of each by entity number (vr_agarmor_set per entity)
QVR_CVAR(vr_agarmor_wear, "0", CVAR_NONE)            // debug (vr_agarmor.cpp): every armour piece drawn with this wear's damage marks: 0 the server's (each piece at two thirds and a third of its pool), 1 dented, 2 battered and scorched
QVR_CVAR(vr_armour_file, "data/armour.txt", CVAR_NONE) // debug (vr_armourdata.cpp): the armour's hand tweaks' file, in quakevr/ (the tests point it elsewhere)
QVR_CVAR(vr_armour_watch, "1", CVAR_NONE)             // debug (vr_armourdata.cpp): 1 the armour tweaks' file read again when it changes on disk (looked at once a second)
QVR_CVAR(vr_imgui_idcheck, "0", CVAR_NONE)            // debug (vr_imgui.cpp): 1 every ImGui frame's items checked for two with one ID (ImGui's "conflicting ID!"), each named once on the console; 2 also opens every header and tree node (rsdual)
QVR_CVAR(vr_armourstudio_kind, "0", CVAR_NONE)        // debug (vr_armourstudio.cpp): the Armour Studio's kind: 0 grunt, 1 enforcer, 2 knight, 3 death knight, 4 the player (your own body)
QVR_CVAR(vr_armourstudio_tier, "3", CVAR_NONE)        // debug: its subject's armour: 1 green, 2 yellow, 3 red
QVR_CVAR(vr_armourstudio_turn, "0", CVAR_NONE)        // debug: its subject turned this many degrees from facing you
QVR_CVAR(vr_armourstudio_ghost, "0.4", CVAR_NONE)     // debug: its subject's body drawn this opaque (1 as it is)
QVR_CVAR(vr_armourstudio_alone, "0", CVAR_NONE)       // debug: 1 its subject wears the part picked alone (both sides), 0 every piece
QVR_CVAR(vr_armourstudio_autoclose, "1", CVAR_ARCHIVE) // debug: 1 closing its window, or the menu it was used from, closes the studio (the armed humanoids free again); 0 it runs until its Close
QVR_CVAR(vr_armourstudio_part, "0", CVAR_NONE)        // debug: the part edited: 0 cuirass, 1 helmet, 2 pauldron, 3 bracer, 4 thigh, 5 shin, 6..9 their sleeves
QVR_CVAR(vr_armourstudio_side, "0", CVAR_NONE)        // debug: 0 both sides (the right mirrored), 1 the left's own, 2 the right's own
QVR_CVAR(vr_armourstudio_offset_x, "0", CVAR_NONE)    // debug: the part's values as edited (vr_armourdata.hpp Field): units forward
QVR_CVAR(vr_armourstudio_offset_y, "0", CVAR_NONE)    // debug: units left
QVR_CVAR(vr_armourstudio_offset_z, "0", CVAR_NONE)    // debug: units up
QVR_CVAR(vr_armourstudio_pitch, "0", CVAR_NONE)       // debug: degrees about the model's left axis
QVR_CVAR(vr_armourstudio_yaw, "0", CVAR_NONE)         // debug: degrees about its up axis
QVR_CVAR(vr_armourstudio_roll, "0", CVAR_NONE)        // debug: degrees about its forward axis
QVR_CVAR(vr_armourstudio_scale, "1", CVAR_NONE)       // debug: its size round its middle
QVR_CVAR(vr_armourstudio_standoff, "0", CVAR_NONE)    // debug: units further off the skin
QVR_CVAR(vr_armourstudio_start, "0", CVAR_NONE)       // debug: units its first row starts further along it
QVR_CVAR(vr_armourstudio_end, "0", CVAR_NONE)         // debug: units its last row ends further along it
QVR_CVAR(vr_armourstudio_rows, "0", CVAR_NONE)        // debug: its rows of plates (0 the generator's)
QVR_CVAR(vr_armourstudio_taper_start, "1", CVAR_NONE) // debug: the plate rows' size round its line at its first row (1 as made)
QVR_CVAR(vr_armourstudio_taper_end, "1", CVAR_NONE)   // debug: ... at its last row (lerped row by row between)
QVR_CVAR(vr_armourstudio_leather, "1", CVAR_NONE)     // debug: a sleeve part's leather drawn (1) or hidden (0)
QVR_CVAR(vr_armourstudio_folds, "4", CVAR_NONE)       // debug: a joint's leather's bellows folds (0-4; as vr_agarmor_folds: not written)
QVR_CVAR(vr_armourstudio_fold_depth, "0.3", CVAR_NONE) // debug: ... their depth on the inside of a bend (units; as vr_agarmor_fold_depth: not written)
QVR_CVAR(vr_armourstudio_hero, "1", CVAR_NONE)        // debug: the part's hero plates (1, as made: not written) or every plate its own (0)
QVR_CVAR(vr_armourstudio_scale_x, "1", CVAR_NONE)     // debug: its size along the model's forward alone (times the scale; 1 as made)
QVR_CVAR(vr_armourstudio_scale_y, "1", CVAR_NONE)     // debug: ... along its left
QVR_CVAR(vr_armourstudio_scale_z, "1", CVAR_NONE)     // debug: ... along its up
QVR_CVAR(vr_armourstudio_subject_x, "0", CVAR_NONE)   // debug: its subject moved from where it was put: units away from you (not in armour.txt)
QVR_CVAR(vr_armourstudio_subject_y, "0", CVAR_NONE)   // debug: ... units to your left
QVR_CVAR(vr_armourstudio_subject_z, "0", CVAR_NONE)   // debug: ... units up
QVR_CVAR(vr_armourstudio_subject_pitch, "0", CVAR_NONE) // debug: its subject tipped this many degrees (its front down), a look from above or below
QVR_CVAR(vr_armourstudio_subject_roll, "0", CVAR_NONE)  // debug: ... rolled this many degrees onto its side
QVR_CVAR(vr_armourstudio_gizmo, "1", CVAR_ARCHIVE)      // debug: the ImGui window's handle on the part: 0 none, 1 move, 2 rotate, 3 scale (keys Q W E R)
QVR_CVAR(vr_armourstudio_gizmo_size, "80", CVAR_ARCHIVE) // debug: pixels: that handle's size
QVR_CVAR(vr_armourstudio_sag, "0", CVAR_NONE)          // debug: a beast's leather junction's middle dropped (units; 0 as made: not written)
QVR_CVAR(vr_armourstudio_start_offset_x, "0", CVAR_NONE) // debug: a sleeve's end on its own piece moved along the model's forward (units; start_offset)
QVR_CVAR(vr_armourstudio_start_offset_y, "0", CVAR_NONE) // debug: ... along its left
QVR_CVAR(vr_armourstudio_start_offset_z, "0", CVAR_NONE) // debug: ... along its up
QVR_CVAR(vr_armourstudio_end_offset_x, "0", CVAR_NONE)   // debug: a sleeve's end on the piece it joins moved along the model's forward (units; end_offset)
QVR_CVAR(vr_armourstudio_end_offset_y, "0", CVAR_NONE)   // debug: ... along its left
QVR_CVAR(vr_armourstudio_end_offset_z, "0", CVAR_NONE)   // debug: ... along its up
QVR_CVAR(vr_armourstudio_start_radius, "1", CVAR_NONE)   // debug: a sleeve's end ring on its own piece: its size (1 as made; start_radius)
QVR_CVAR(vr_armourstudio_end_radius, "1", CVAR_NONE)     // debug: ... on the piece it joins (end_radius)
QVR_CVAR(vr_armourstudio_start_edge, "0", CVAR_NONE)     // debug: a beast's sleeve's end on its own piece's far edge (1; 0 the edge facing the other: start_edge)
QVR_CVAR(vr_armourstudio_end_edge, "0", CVAR_NONE)       // debug: ... on the joined piece's far edge (end_edge)
QVR_CVAR(vr_armourstudio_twist, "0", CVAR_NONE)          // debug: degrees: a sleeve's joined end ring turned round the line between its ends (twist)
QVR_CVAR(vr_armourstudio_bulge_x, "0", CVAR_NONE)        // debug: a sleeve's middle pushed along the model's forward (units; bulge)
QVR_CVAR(vr_armourstudio_bulge_y, "0", CVAR_NONE)        // debug: ... along its left
QVR_CVAR(vr_armourstudio_bulge_z, "0", CVAR_NONE)        // debug: ... along its up
QVR_CVAR(vr_armourstudio_segments, "0", CVAR_NONE)       // debug: a sleeve's rings less one (1-8; 0 as made: segments)
QVR_CVAR(vr_armourstudio_fill, "0", CVAR_NONE)           // debug: a beast's sleeve closed all round (1; 0 as made: fill)
QVR_CVAR(vr_armourstudio_anim, "0", CVAR_NONE)        // debug: 1 its subject plays one of its model's animations (below), 0 it stands still
QVR_CVAR(vr_armourstudio_anim_group, "0", CVAR_NONE)  // debug: the animation: its model's frames grouped by name (stand, run, pain...), by index
QVR_CVAR(vr_armourstudio_anim_play, "1", CVAR_NONE)   // debug: 1 playing, 0 paused (vr_armourstudio_anim_frame picks the frame)
QVR_CVAR(vr_armourstudio_anim_speed, "1", CVAR_NONE)  // debug: its speed (1: Quake's 10 frames a second)
QVR_CVAR(vr_armourstudio_anim_frame, "0", CVAR_NONE)  // debug: the frame within the animation shown (set while playing; scrub it paused)
QVR_CVAR(vr_agarmor_pieces, "1023", CVAR_NONE)      // vr_agarmor: the pieces worn (a mask): 1 the cuirass, 2 the helmet, 4/8 the pauldrons (left/right), 16/32 the bracers, 64/128 the thighs, 256/512 the shins; 1023 all
// questspikes5: the worn armour's faces hardly seen (vr_agarmor.cpp makeModel): 2 all, 1 the plates' undersides (on the
// skin) left out, 0 their seams (the sides down to the foot between neighbours) too. The shell keeps them (shots, debris).
// Read when the models are made (vr_agarmor_rebuild).
QVR_CVAR(vr_agarmor_worn_faces, "1", CVAR_NONE)
QVR_CVAR(vr_agarmor_thick, "0.6", CVAR_NONE)          // vr_agarmor: a plate's thickness (units; read when the shells are made: vr_agarmor_rebuild)
QVR_CVAR(vr_agarmor_gap, "0.25", CVAR_NONE)           // vr_agarmor: the plates' gap off the body (units; vr_agarmor_rebuild)
QVR_CVAR(vr_agarmor_helmet_gap, "0.15", CVAR_NONE)    // vr_agarmor: the helmet's gap off the head (units; rigid on the head bone, so closer than the body's plates; vr_agarmor_rebuild)
QVR_CVAR(vr_agarmor_helmet_thick, "0.45", CVAR_NONE)  // vr_agarmor: the helmet's thickness (units; vr_agarmor_rebuild)
QVR_CVAR(vr_agarmor_smooth, "6", CVAR_NONE)           // vr_agarmor: the plates' smoothing passes (Taubin; vr_agarmor_rebuild)
QVR_CVAR(vr_agarmor_seed, "0", CVAR_NONE)            // vr_agarmor: the plates' variation (their sizes, tilts, tiles; the same seed, the same armour; vr_agarmor_rebuild)
QVR_CVAR(vr_agarmor_subdiv, "1", CVAR_NONE)           // vr_agarmor: the plates' subdivisions of the body's triangles (0-2; vr_agarmor_rebuild)
QVR_CVAR(vr_agarmor_clean, "1", CVAR_NONE)            // debug (the Debug menu, by Check the Armour's Fit): the armour made clean (each limb's rings on its own limb's skin, the plates' radii and middles smoothed; xbowarmour): 1 on the meshes marked for it (AD's crossbow knight), 0 none (as before), 2 every armed humanoid (a trial; the shells made again when it changes)
QVR_CVAR(vr_agarmor_details, "1", CVAR_NONE)          // vr_agarmor: the plates' painted details by place (1: the chest's panel, the belly's ribs, the cuffs' and shins' vents, the elbows' and knees' raised cops, the emblem; 0 every plate a plain tile by chance; the shells made again when it changes)
QVR_CVAR(vr_agarmor_hero, "1", CVAR_NONE)             // vr_agarmor: hero plates, a row's plates drawn as one big plate (the breastplate, the pauldrons' top row as two, the elbows' and knees' cops; armour.txt's `hero` per part); 0 every plate its own (the shells made again when it changes)
QVR_CVAR(vr_agarmor_emblem, "1", CVAR_NONE)          // vr_agarmor: the rune emblem on an upper arm's outer top plate: 1 the right, 2 the left, 3 both, 0 none (with vr_agarmor_details; the shells made again when it changes)
QVR_CVAR(vr_agarmor_folds, "4", CVAR_NONE)           // vr_agarmor: that leather's bellows folds (0-4; armour.txt's `folds` on a sleeve part over it)
QVR_CVAR(vr_agarmor_fold_depth, "0.3", CVAR_NONE)     // vr_agarmor: how far its folds stand on the inside of a bend, flattening on the outside (units; armour.txt's `fold_depth`)
QVR_CVAR(vr_agarmor_bend, "0", CVAR_NONE)             // debug (the Debug menu, by Check the Armour's Fit): every armoured body drawn on the authored rig in its rest pose with its elbows and knees bent this many degrees (0 off; the leather's look and tests)
QVR_CVAR(vr_agarmor_pose_frame, "-1", CVAR_NONE)      // debug (the Debug menu, by Check the Elbow and Knee Leather): every armoured body drawn on the authored rig held in its animation at this frame (a fraction lerped to the next as the game draws it: vr_agarmor_bridge_check's worst steps seen; over vr_agarmor_bend; -1 off)
QVR_CVAR(vr_agarmor_bridge_trace, "0", CVAR_NONE)     // debug (the Debug menu, by Check the Elbow and Knee Leather): a mask of joints (1 left elbow, 2 right, 4 left knee, 8 right; 15 all): each drawn armoured body's leather there, a console line a frame (its furthest vertex move and its rows', its rings' turn and its rows', the curve's numbers; 0 off)
QVR_CVAR(vr_agarmor_brow_back, "0.12", CVAR_NONE)     // vr_agarmor: the helmet's lower edge at the back of the head, its nape (the head bone's length up from its pivot, below it negative; vr_agarmor_rebuild)
QVR_CVAR(vr_agarmor_rule, "1", CVAR_ARCHIVE | QVR_RULE)          // armour on armed humanoids (vr_agarmor.qc; Combat > Armed Grunts > Armour): 0 the player's rule (a plate saves its type's share of a hit, 30/60/80%, from its pool), 1 a plate stops the whole hit until its pool is gone
QVR_CVAR(vr_agarmor_helmet_head, "1", CVAR_ARCHIVE | QVR_RULE)   // armour: a helmet also halves the headshot multiplier's extra and stops head pops while it is on (0: it only absorbs)
QVR_CVAR(vr_agarmor_block_cuts, "1", CVAR_ARCHIVE | QVR_RULE)    // armour: no limb is cut or popped under an unbroken plate
QVR_CVAR(vr_agarmor_debris_time, "12", CVAR_ARCHIVE | QVR_RULE)  // armour: a broken plate's debris lies about this long (s), then fades out
QVR_CVAR(vr_agarmor_split, "1", CVAR_ARCHIVE | QVR_RULE)         // armour: a plate shot off (an armed humanoid's or yours) falls as two halves, each its own prop with half its mass (the helmet always whole; a gibbing or a cut drops plates whole); 0 one whole piece
QVR_CVAR(vr_agarmor_split_impulse, "50", CVAR_ARCHIVE | QVR_RULE) // armour: a split plate's halves fly apart this fast (units/s each, away from each other, over the plate's own fall)
QVR_CVAR(vr_agarmor_split_cuirass, "1", CVAR_ARCHIVE | QVR_RULE) // armour: the cuirass's split line: 0 across its length (two shorter halves: upper and lower), 1 down its length (two long halves: left and right)
QVR_CVAR(vr_agarmor_split_pauldron, "0", CVAR_ARCHIVE | QVR_RULE) // armour: a pauldron's split line: 0 across its length, 1 down its length
QVR_CVAR(vr_agarmor_split_bracer, "0", CVAR_ARCHIVE | QVR_RULE)  // armour: a bracer's split line: 0 across its length (two shorter rings), 1 down its length (two long halves)
QVR_CVAR(vr_agarmor_split_thigh, "0", CVAR_ARCHIVE | QVR_RULE)   // armour: a thigh plate's split line: 0 across its length, 1 down its length
QVR_CVAR(vr_agarmor_split_shin, "0", CVAR_ARCHIVE | QVR_RULE)    // armour: a shin plate's split line: 0 across its length, 1 down its length
QVR_CVAR(vr_agarmor_impulse, "0.5", CVAR_ARCHIVE | QVR_RULE)     // armour: a shot a plate absorbs still pushes the body (a ragdoll's limb) this much of a bare hit's push (0..1)
QVR_CVAR(vr_agarmor_debug, "0", CVAR_NONE)            // debug (Debug > Show Armour Plates): every armoured body's unbroken plates drawn as the shot test poses them, a colour per plate
QVR_CVAR(vr_worn_backpack_grunt_scale, "0.6", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Grunt: the pack's size on the back (times the backpack model's)
QVR_CVAR(vr_worn_backpack_grunt_x, "1.5", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Grunt: moved forward (into the back; out: negative), units
QVR_CVAR(vr_worn_backpack_grunt_y, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Grunt: moved left, units
QVR_CVAR(vr_worn_backpack_grunt_z, "1.5", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Grunt: moved up, units
QVR_CVAR(vr_worn_backpack_grunt_pitch, "21", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Grunt: tipped (degrees)
QVR_CVAR(vr_worn_backpack_grunt_yaw, "180", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Grunt: turned (degrees)
QVR_CVAR(vr_worn_backpack_grunt_roll, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Grunt: rolled (degrees)
QVR_CVAR(vr_worn_backpack_knight_scale, "0.6", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Knight: the pack's size on the back (times the backpack model's)
QVR_CVAR(vr_worn_backpack_knight_x, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Knight: moved forward (into the back; out: negative), units
QVR_CVAR(vr_worn_backpack_knight_y, "1", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Knight: moved left, units
QVR_CVAR(vr_worn_backpack_knight_z, "-0.5", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Knight: moved up, units
QVR_CVAR(vr_worn_backpack_knight_pitch, "21", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Knight: tipped (degrees)
QVR_CVAR(vr_worn_backpack_knight_yaw, "180", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Knight: turned (degrees)
QVR_CVAR(vr_worn_backpack_knight_roll, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Knight: rolled (degrees)
QVR_CVAR(vr_worn_backpack_dknight_scale, "0.7", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Death Knight: the pack's size on the back (times the backpack model's)
QVR_CVAR(vr_worn_backpack_dknight_x, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Death Knight: moved forward (into the back; out: negative), units
QVR_CVAR(vr_worn_backpack_dknight_y, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Death Knight: moved left, units
QVR_CVAR(vr_worn_backpack_dknight_z, "4", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Death Knight: moved up, units
QVR_CVAR(vr_worn_backpack_dknight_pitch, "21", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Death Knight: tipped (degrees)
QVR_CVAR(vr_worn_backpack_dknight_yaw, "180", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Death Knight: turned (degrees)
QVR_CVAR(vr_worn_backpack_dknight_roll, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Death Knight: rolled (degrees)
QVR_CVAR(vr_worn_backpack_enforcer_scale, "0.7", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Enforcer: its own pack's size (times its model's, as it was cut out of the enforcer's)
QVR_CVAR(vr_worn_backpack_enforcer_x, "2", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Enforcer: moved forward (into the back; out: negative), units
QVR_CVAR(vr_worn_backpack_enforcer_y, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Enforcer: moved left, units
QVR_CVAR(vr_worn_backpack_enforcer_z, "3.25", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Enforcer: moved up, units
QVR_CVAR(vr_worn_backpack_enforcer_pitch, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Enforcer: tipped (degrees)
QVR_CVAR(vr_worn_backpack_enforcer_yaw, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Enforcer: turned (degrees)
QVR_CVAR(vr_worn_backpack_enforcer_roll, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Enforcer: rolled (degrees)
QVR_CVAR(vr_worn_backpack_enforcer_mass, "5", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Enforcer: its pack's weight on a ragdoll's chest (kg)
QVR_CVAR(vr_worn_backpack_ogre_scale, "0.7", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Ogre: the pack's size on the back (times the backpack model's)
QVR_CVAR(vr_worn_backpack_ogre_x, "3", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Ogre: moved forward (into the back; out: negative), units
QVR_CVAR(vr_worn_backpack_ogre_y, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Ogre: moved left, units
QVR_CVAR(vr_worn_backpack_ogre_z, "1", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Ogre: moved up, units
QVR_CVAR(vr_worn_backpack_ogre_pitch, "24", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Ogre: tipped (degrees)
QVR_CVAR(vr_worn_backpack_ogre_yaw, "180", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Ogre: turned (degrees)
QVR_CVAR(vr_worn_backpack_ogre_roll, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Ogre: rolled (degrees)
QVR_CVAR(vr_worn_backpack_ogre_mass, "4", CVAR_ARCHIVE | QVR_RULE) // worn backpacks, Ogre: its pack's weight on a ragdoll's chest (kg)
QVR_CVAR(vr_worn_backpack_mass, "4", CVAR_ARCHIVE | QVR_RULE)    // worn backpacks: its weight on a ragdoll's chest (kg)
QVR_CVAR(vr_worn_backpack_impact, "9", CVAR_ARCHIVE | QVR_RULE)  // worn backpacks: a ragdoll's strike on the level at least this fast (m/s) tears it off
QVR_CVAR(vr_worn_backpack_pool, "25", CVAR_ARCHIVE | QVR_RULE)  // worn backpacks: the damage a living one's pack takes before it tears off (hits on the pack: blows, throws, shots, projectiles; and the share below of blasts and fire anywhere on it; poison never; 0: never by damage)
QVR_CVAR(vr_worn_backpack_pool_blast, "1", CVAR_ARCHIVE | QVR_RULE) // worn backpacks: the share of an explosion's damage to its wearer counted on the pack (0..1)
QVR_CVAR(vr_worn_backpack_pool_fire, "1", CVAR_ARCHIVE | QVR_RULE)  // worn backpacks: the share of fire's damage (the flamethrower, burning) counted on the pack (0..1)
QVR_CVAR(vr_worn_backpack_hit_roll, "0", CVAR_ARCHIVE | QVR_RULE) // worn backpacks: besides its damage, a hit on the pack tears it off with this chance at vr_worn_backpack_hit_ref damage (more: likelier; at most 1; 0 off: the damage alone, vr_worn_backpack_pool)
QVR_CVAR(vr_worn_backpack_hit_ref, "20", CVAR_ARCHIVE | QVR_RULE) // worn backpacks: the damage of a hit whose chance is vr_worn_backpack_hit_roll
QVR_CVAR(vr_worn_backpack_two_hand_mult, "1.5", CVAR_ARCHIVE | QVR_RULE) // worn backpacks: both hands on the pack pull this many times their pulls together (a living one's and a ragdoll's)
QVR_CVAR(vr_worn_backpack_lift_force, "1500", CVAR_ARCHIVE | QVR_RULE) // worn backpacks: N: a pull on the pack this hard (kept up vr_worn_backpack_lift_hold) lifts a living wearer (standing: the hands' stretch off the pack times vr_worn_backpack_lift_stiffness; a ragdoll held by it: its hold's force)
QVR_CVAR(vr_worn_backpack_reserve, "1", CVAR_ARCHIVE | QVR_RULE) // worn backpacks: the share of an armed grunt's spare rounds in its pack (lost with it while alive)
QVR_CVAR(vr_worn_backpack_volume, "0.5", CVAR_ARCHIVE | QVR_RULE)  // worn backpacks: the fabric rip's loudness
QVR_CVAR(vr_worn_backpack_debug, "0", CVAR_NONE)      // worn backpacks: log each pack's state, pulls and rips (developer 1)
QVR_CVAR(vr_rag1108_test, "0", CVAR_NONE)             // the QC test of the 11-08 round's fixes (vr_rag1108_test.qc; Debug > Tests): 1 removal takes an armed one's pack, weapon and tank; 2 the back tanks beside the packs (a screenshot); 3 the gib rule; 4 shoves getting up; each ends on "rag1108<part>: N passed, M failed"
QVR_CVAR(vr_wornpack_test, "0", CVAR_NONE)            // the QC test of worn backpacks (vr_wornpack_test.qc; Debug > Tests): 1 all, ends on "wornpack: N passed, M failed"; 2 the eyeshot's grunts (back on, side on, knocked down); 3 a pull lifts it, ends on "wornpull: N passed, M failed"
QVR_CVAR(vr_agarmor_beasts, "1", CVAR_ARCHIVE | QVR_RULE)        // armour: the rottweilers, ogres, scrags and fiends roll for it too, by the same skill chances (vr_beastarmour.cpp; QC VR_BeastArmour_Spawn)
// Armour: each beast kind's pieces' pools times this (QC VR_AgArmor_PoolScale; ROUND26.md, "armourhits"): an armoured
// beast as much harder to kill than a bare one as the armed humanoids are (vr_agarmor_test 22 measures it)
QVR_CVAR(vr_agarmor_pool_dog, "1", CVAR_ARCHIVE | QVR_RULE)      // the rottweiler's
QVR_CVAR(vr_agarmor_pool_ogre, "1", CVAR_ARCHIVE | QVR_RULE)     // the ogre's
QVR_CVAR(vr_agarmor_pool_scrag, "1", CVAR_ARCHIVE | QVR_RULE)    // the scrag's
QVR_CVAR(vr_agarmor_pool_fiend, "1", CVAR_ARCHIVE | QVR_RULE)    // the fiend's
QVR_CVAR(vr_beastarmour_leather, "1", CVAR_NONE)       // debug: the beasts' leather junctions between their armour's pieces drawn (armour.txt's <part>_sleeve leather "0" turns one off; vr_beastarmour.cpp)
QVR_CVAR(vr_agarmor_skill0, "0", CVAR_ARCHIVE | QVR_RULE)        // armour: the chance an armed grunt spawns armoured on Easy
QVR_CVAR(vr_agarmor_skill0_type, "1", CVAR_ARCHIVE | QVR_RULE)   // armour on Easy: its best type (1 green, 2 yellow, 3 red: rolled up to it)
QVR_CVAR(vr_agarmor_skill0_pieces, "2", CVAR_ARCHIVE | QVR_RULE) // armour on Easy: how many pieces (1 the cuirass, 2 and the helmet, more: the rest picked at random; 10 all)
QVR_CVAR(vr_agarmor_skill1, "0.2", CVAR_ARCHIVE | QVR_RULE)     // armour: the chance on Normal
QVR_CVAR(vr_agarmor_skill1_type, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agarmor_skill1_pieces, "4", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agarmor_skill2, "0.35", CVAR_ARCHIVE | QVR_RULE)     // armour: the chance on Hard
QVR_CVAR(vr_agarmor_skill2_type, "2", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agarmor_skill2_pieces, "6", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agarmor_skill3, "0.6", CVAR_ARCHIVE | QVR_RULE)      // armour: the chance on Nightmare
QVR_CVAR(vr_agarmor_skill3_type, "3", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agarmor_skill3_pieces, "10", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_agarmor_test, "0", CVAR_NONE)             // the QC tests armour on armed humanoids (vr_agarmor_test.qc; Debug > Tests): 1 all; ends on "agarmor test: N passed, M failed"; 2 / 3 grunts / enforcers in full green, yellow, red; 4 grunts in yellow whole, at 2/3, at 1/3 (damage marks); 5 ragdolls, cuts, debris and sparks (vr_agarmor_fx_test.qc), ends on "agarmor fx test: N passed, M failed"
QVR_CVAR(vr_agarmor_brow_front, "0.62", CVAR_NONE)   // vr_agarmor: the helmet bucket's lower edge (its brow: above the eyes, the head bone's length up from its pivot; the cheek guards come down under it; vr_agarmor_rebuild)
QVR_CVAR(vr_rig2_dq, "0", CVAR_NONE)                 // 1: the authored rig skinned with dual quaternions (no candy wrapper at a twist; vr_rig2_check, the Rig Studio's Shaded display); 0: linear blend
QVR_CVAR(vr_rigseq, "1", CVAR_NONE)                  // 1: the files' override tracks and the sequences QC starts drawn on the rigged monsters (vr_rigseq.cpp); 0: never (nothing changes without the files)
QVR_CVAR(vr_rigseq_debug, "0", CVAR_NONE)             // 1: each sequence started, stopped and each event sent to QC printed (rigseq:)
QVR_CVAR(vr_rigstudio_map, "vrtesthall", CVAR_NONE)   // the room vr_rigstudio loads (its subject at the middle of the free floor ahead)
QVR_CVAR(vr_rigstudio_orbit_speed, "0.4", CVAR_ARCHIVE) // degrees a pixel: the camera's orbit and look (the Preferences window)
QVR_CVAR(vr_rigstudio_pan_speed, "1", CVAR_ARCHIVE)   // the pan's speed (1: the point under the mouse follows it)
QVR_CVAR(vr_rigstudio_zoom_speed, "0.12", CVAR_ARCHIVE) // the wheel's zoom a step (a share of the distance)
QVR_CVAR(vr_rigstudio_handle_size, "90", CVAR_ARCHIVE) // pixels: the transform handles' size
QVR_CVAR(vr_rigstudio_theme, "0", CVAR_ARCHIVE)       // the studio's colours: 0 dark, 1 light, 2 classic
QVR_CVAR(vr_rigstudio_fly_speed, "120", CVAR_ARCHIVE) // units a second: the fly camera (W A S D, Q E; Shift 3x; Preferences)
QVR_CVAR(vr_rigstudio_onion, "0", CVAR_ARCHIVE)       // the strike timeline's onion skin: ghosts of the act before and after its time
QVR_CVAR(vr_rigstudio_onion_count, "2", CVAR_ARCHIVE) // ... how many each way (1..6)
QVR_CVAR(vr_rigstudio_onion_step, "0.06", CVAR_ARCHIVE) // ... seconds between them (the act's own time; 0.01..0.5)
QVR_CVAR(vr_rigstudio_onion_mode, "0", CVAR_ARCHIVE)  // ... 0 every onion_step, 1 at the act's phase points (its phases' bounds, its keys)
QVR_CVAR(vr_rigstudio_ikghost, "0", CVAR_ARCHIVE)     // the IK ghost: where the set values put each hand and weapon (1 right, 2 left, 3 both)
QVR_CVAR(vr_agrunt_taunt, "0", CVAR_ARCHIVE | QVR_RULE)          // 1: an armed grunt seeing you for the first time plays its taunt (the Rig Studio sequence quakevr/anims/vrgrunt/taunt.anim.txt) before it comes for you; 0 off
// Armed humanoids' AI (Combat > Armed Grunts > AI Behaviour; QC vr_armedgrunt_ai.qc; archive/ROUND22.md, "Armed humanoids' AI
// behaviour"): each 1 is today's behaviour at Normal skill; the skill's factor (vr_agrunt_ai_skill) on top.
QVR_CVAR(vr_agrunt_ai_skill, "1", CVAR_ARCHIVE | QVR_RULE)       // Difficulty Impact: how much the skill level moves the knobs below (Easy weaker, Hard and Nightmare stronger); 0 skill changes none of them, Normal always as set
QVR_CVAR(vr_agrunt_ai_aggression, "1", CVAR_ARCHIVE | QVR_RULE)  // Aggressiveness: their chance to attack when they can (times this) and their fighting distances (nearer as it rises: 2 / (1 + this)); 1 as before
QVR_CVAR(vr_agrunt_ai_accuracy, "1", CVAR_ARCHIVE | QVR_RULE)    // Accuracy: their aim error and their guns' spread divided by this (2: half); 1 as before
QVR_CVAR(vr_agrunt_ai_reaction, "1", CVAR_ARCHIVE | QVR_RULE)    // Reaction Time: seconds from first seeing you to their first attack (id's 1); Nightmare's none by Difficulty Impact
QVR_CVAR(vr_agrunt_ai_retreat, "1", CVAR_ARCHIVE | QVR_RULE)     // Retreat Readiness: the distance a gun's holder backs off from (times this) and the health share it turns wary below (0.35 times this); 0 never backs off
QVR_CVAR(vr_agrunt_ai_firerate, "1", CVAR_ARCHIVE | QVR_RULE)    // Fire Rate: their pause between attacks divided by this; 1 as before
QVR_CVAR(vr_agtune_test, "0", CVAR_NONE)             // the QC tests of the armed humanoids' tuning (vr_agtune_test.qc; Debug > Tests): 1 fire interval, reload, speed sliders, swing steady, death knight's sweep (vrtesthall); 2 the loaded map's armour share; 3 a death knight with a gun over two minutes: his casts against his gun's attacks (vrtesthall); ends on "agtune: N passed, M failed"
QVR_CVAR(vr_agrunt_speed, "1", CVAR_ARCHIVE | QVR_RULE)          // Movement Speed: every step they take times this (running, closing in, backing off, strafing); 1 as before
QVR_CVAR(vr_agrunt_speed_back, "1", CVAR_ARCHIVE | QVR_RULE)     // Backpedal Speed: the part of a step backwards of their facing times this too (on top of vr_agrunt_speed)
QVR_CVAR(vr_agrunt_speed_strafe, "1", CVAR_ARCHIVE | QVR_RULE)   // Strafe Speed: the part of a step sideways of their facing times this too (on top of vr_agrunt_speed)
QVR_CVAR(vr_elite_spawn, "1", CVAR_ARCHIVE | QVR_RULE)          // Elites in Hard and Nightmare (on since 2026-12-05, his answer): 1 an armed humanoid spawned by the map may be an elite (vr_elite_spawn_chance; QC vr_attrs.qc)
QVR_CVAR(vr_agrunt_rearm_punch, "0", CVAR_ARCHIVE | QVR_RULE)    // units: an unarmed one with you this near fights with its fists rather than going for a weapon lying further than 64 from it; 0 off (as before)
QVR_CVAR(vr_agrunt_strafe_lean, "5", CVAR_ARCHIVE | QVR_RULE)    // degrees: armed humanoids moving sideways tip their pelvis and legs this far toward the way they go (at 80 u/s; scaled by speed, eased), the upper body held aimed; 0 none
QVR_CVAR(vr_agrunt_strafe_turn, "60", CVAR_ARCHIVE | QVR_RULE)   // degrees: armed humanoids moving sideways turn their pelvis and legs this far toward the way they go (at 80 u/s; scaled by sideways speed, eased; backing off: never flipped), the spine turning back so the chest and gun stay aimed; 0 none
QVR_CVAR(vr_ragdoll_collide_each, "1", CVAR_ARCHIVE | QVR_RULE)  // ragdolls meet each other (a pile of them lies on itself); 0 they pass through each other
QVR_CVAR(vr_ragdoll_self_pairs, "1", CVAR_NONE)    // debug (a measurement aid, archive/ROUND25.md "box3dup"): 0 a ragdoll's own parts never meet (no self contacts: the physics changes); 1 as always
QVR_CVAR(vr_ragdoll_grab_reach, "2", CVAR_ARCHIVE | QVR_RULE)    // units: how near a limb's surface the hand must be to take it
QVR_CVAR(vr_decap, "1", CVAR_ARCHIVE)                 // decapitation (QC vr_decap.qc): a killing slash at the head of a monster with a ragdoll cuts its head off (its ragdoll headless, a blood fountain, the head flies)
QVR_CVAR(vr_decap_speed, "3.5", CVAR_ARCHIVE)           // m/s the blade's struck point must move at (across the blade: a slash, not a stab) to behead
QVR_CVAR(vr_decap_slash_angle, "45", CVAR_ARCHIVE)   // degrees: the blade's struck point must move at least this far off its line to behead (nearer it: a stab); was 60
QVR_CVAR(vr_decap_head_size, "1", CVAR_ARCHIVE)      // melee beheading only (a slash, the chainsaw, a corpse's head): the head zone's radius times this (shots and thrown axes keep the head zone); was 1.15 (2026-11-10: judged where the blade meets the flesh, VR_Decap_ZonePoint)
QVR_CVAR(vr_decap_neck, "0", CVAR_ARCHIVE)           // units: and the zone drawn down this far below the head's middle (a capsule: the neck); a ragdoll's neck reach at least this; was 3 (2026-11-10)
QVR_CVAR(vr_decap_pop_body_speed, "0.2", CVAR_ARCHIVE) // a head pop: the headless ragdoll's knock (the shot's, the frame's) times this; its own motion kept
QVR_CVAR(vr_decap_head_speed, "0.5", CVAR_ARCHIVE)    // share of the blade's velocity the cut head flies off with (and its spin from the swing)
QVR_CVAR(vr_decap_head_lift, "120", CVAR_ARCHIVE)     // units/s the cut head is thrown up besides
QVR_CVAR(vr_decap_corpses, "1", CVAR_ARCHIVE)         // a slash to a ragdoll's (or a dying or dead body's) head beheads it, instead of taking its corpse health
QVR_CVAR(vr_decap_zombies, "1", CVAR_ARCHIVE)         // a slash at a zombie's head beheads it: it dies for good (its ragdoll headless), whatever the damage
QVR_CVAR(vr_decap_fountain, "6", CVAR_ARCHIVE)      // s the stump spurts blood for (0: none)
QVR_CVAR(vr_decap_thrown, "1", CVAR_ARCHIVE)          // a thrown axe going in edge first beheads too
QVR_CVAR(vr_decap_chainsaw, "1", CVAR_ARCHIVE)        // the chainsaw beheads too (its running chain at the neck, or a swing)
QVR_CVAR(vr_decap_shotgun, "1", CVAR_ARCHIVE)         // a shotgun blast killing with a headshot pops the head (no head flies: a burst of blood and small gibs), a headless ragdoll
QVR_CVAR(vr_decap_super_shotgun, "1", CVAR_ARCHIVE)   // ... a super shotgun blast
QVR_CVAR(vr_decap_revolver, "1", CVAR_ARCHIVE)        // ... a heavy revolver's slug
QVR_CVAR(vr_decap_lightning, "1", CVAR_ARCHIVE)       // ... a lightning gun bolt at the head that kills
QVR_CVAR(vr_decap_head_share, "0.5", CVAR_ARCHIVE)    // share of a blast's damage on him (after the headshot multiplier) its head pellets must deal to pop the head
// Head pop chance (QC vr_decap.qc, "Head pop chance"; archive/ROUND21.md): a shotgun's or super shotgun's headshot kill pops the head
// always within _always_range, never beyond _never_range (player lengths, 56 units), and between by chance:
// scale x (1 - t)^falloff x ((1 - pellet_weight) + pellet_weight x the share of the blast's pellets at the head), t the
// way from the one range to the other.
QVR_CVAR(vr_decap_pop_always_range, "2", CVAR_ARCHIVE)    // player lengths (56 units): a shotgun's or super shotgun's headshot kill this near always pops
QVR_CVAR(vr_decap_pop_never_range, "12", CVAR_ARCHIVE)    // player lengths: this far or farther it never does (the lightning gun's always: aside)
QVR_CVAR(vr_decap_pop_ssg_scale, "1.25", CVAR_ARCHIVE)    // the super shotgun's chance between the ranges, times this
QVR_CVAR(vr_decap_pop_ssg_falloff, "1", CVAR_ARCHIVE)     // its falloff exponent over the way between them (1: straight; higher: dies away sooner)
QVR_CVAR(vr_decap_pop_sg_scale, "0.75", CVAR_ARCHIVE)     // the shotgun's chance between the ranges, times this
QVR_CVAR(vr_decap_pop_sg_falloff, "1.5", CVAR_ARCHIVE)     // its falloff exponent (stronger than the super shotgun's)
QVR_CVAR(vr_decap_pop_revolver_scale, "1.6", CVAR_ARCHIVE)  // the heavy revolver's slug's chance between the ranges, times this (all of it at the head: high)
QVR_CVAR(vr_decap_pop_revolver_falloff, "0.5", CVAR_ARCHIVE) // its falloff exponent (gentler than the shotguns')
QVR_CVAR(vr_decap_pop_pellet_weight, "0.75", CVAR_ARCHIVE) // how much the share of the blast's pellets at the head weighs (0: none; 1: in proportion)
QVR_CVAR(vr_decap_pop_lightning_always, "1", CVAR_ARCHIVE) // a lightning bolt's headshot kill always pops, at any range (0: the ranges, the super shotgun's falloff, all of it at the head)
QVR_CVAR(vr_decap_pop_thrown, "1", CVAR_ARCHIVE)          // a thrown (or flung) blunt weapon or prop killing with a headshot pops the head
QVR_CVAR(vr_decap_pop_thrown_mass, "4", CVAR_ARCHIVE)     // kg: this heavy or heavier, always
QVR_CVAR(vr_decap_pop_thrown_light_chance, "0.25", CVAR_ARCHIVE) // a lighter one's chance (0: never)
QVR_CVAR(vr_decap_pop_laser, "0.85", CVAR_ARCHIVE) // an enforcer laser bolt's kill (an enemy's, or your enforcer's rifle) at the head or a limb pops it at this chance (0: never)
// Blunt melee head kills (QC vr_decap.qc, "Blunt melee head pops"): chance = the weapon's scale x hardness^curve (at most 1),
// hardness = (1 - damage_weight) x the speed's way from soft to hard + damage_weight x the damage's way from soft to hard.
QVR_CVAR(vr_decap_pop_fist_scale, "0.04", CVAR_ARCHIVE)     // a punch's chance at the hardest hit
QVR_CVAR(vr_decap_pop_gun_scale, "0.04", CVAR_ARCHIVE)      // a gun's butt, barrel or pistol-whip
QVR_CVAR(vr_decap_pop_crowbar_scale, "0.05", CVAR_ARCHIVE)  // the crowbar
QVR_CVAR(vr_decap_pop_pommel_scale, "0.03", CVAR_ARCHIVE)   // a sword's, axe's, chainsaw's or Mjolnir's pommel or handle end
QVR_CVAR(vr_decap_pop_club_scale, "0.25", CVAR_ARCHIVE)     // a carried prop swung as a club (a wall torch)
QVR_CVAR(vr_decap_pop_mjolnir_scale, "1.75", CVAR_ARCHIVE)  // Mjolnir's head (above 1: sure well before the hardest hit)
QVR_CVAR(vr_decap_pop_melee_soft_speed, "3", CVAR_ARCHIVE)  // m/s of the striking part: this slow or slower, no speed in it
QVR_CVAR(vr_decap_pop_melee_hard_speed, "10", CVAR_ARCHIVE) // m/s: this fast or faster, all of it
QVR_CVAR(vr_decap_pop_melee_soft_damage, "10", CVAR_ARCHIVE) // the blow's damage (the headshot multiplier in): this or less, none
QVR_CVAR(vr_decap_pop_melee_hard_damage, "50", CVAR_ARCHIVE) // this or more, all of it
QVR_CVAR(vr_decap_pop_melee_damage_weight, "0.5", CVAR_ARCHIVE) // how much the damage weighs in the hardness (the rest: the speed)
QVR_CVAR(vr_decap_pop_melee_curve, "2", CVAR_ARCHIVE)       // the hardness's exponent (higher: soft blows nearer none)
QVR_CVAR(vr_decap_pop_quad, "1", CVAR_ARCHIVE)              // with Quad Damage, every headshot kill pops the head (any gun, blow or throw; no chance, range nor head share)
QVR_CVAR(vr_decap_pop_roll, "-1", CVAR_NONE)              // tests: the head pop roll's value (0..1; below 0: random)
QVR_CVAR(vr_decap_test, "0", CVAR_NONE)               // the QC runs decapitation test n on the nearest monster or corpse (vr_decap.qc; Debug > Gore Tests)
QVR_CVAR(vr_limbs, "1", CVAR_ARCHIVE) // limb gore: a monster's limbs cut off or popped as its head (vr_limbs.qc; archive/ROUND21.md "Limb gore")
QVR_CVAR(vr_limbs_corpses, "1", CVAR_ARCHIVE) // limb gore on corpses and ragdolls: every limb on its own
QVR_CVAR(vr_ragdoll_crush, "1", CVAR_ARCHIVE) // a ragdoll caught between a closing door (a lift, a train, a crusher) and the level: the limb crushed cut off at the joint nearest (the head too), the trunk or most of the body crushed gibs it whole (vr_box3d_crush.cpp, QC vr_crush.qc; ROUND26.md "doorcrush"); 0: pushed about as before
QVR_CVAR(vr_ragdoll_crush_depth, "2", CVAR_ARCHIVE) // vr_ragdoll_crush: units a part must be squeezed into from both sides at once (the two contacts' depths added) to count as crushed
QVR_CVAR(vr_ragdoll_crush_time, "0.02", CVAR_ARCHIVE) // vr_ragdoll_crush: s the squeeze must hold (a door's edge glancing a part passes)
QVR_CVAR(vr_ragdoll_crush_whole, "0.5", CVAR_ARCHIVE) // vr_ragdoll_crush: this share of a body's mass crushed at once gibs it whole, whatever parts (the pelvis, spine or chest alone always does); 0: only the trunk
QVR_CVAR(vr_crush_test, "0", CVAR_NONE) // the QC test of ragdolls crushed by doors (vr_crush_test.qc; Debug > Gore Tests; map vrcrush): ends on "crushtest: N passed, M failed"
QVR_CVAR(vr_limbs_zombies, "1", CVAR_ARCHIVE) // a zombie (or mummy) losing a limb dies for good (off: their limbs stay on)
QVR_CVAR(vr_limbs_chance_scale, "1", CVAR_ARCHIVE) // every limb cut or pop's chance times this (the head's rules)
QVR_CVAR(vr_decap_chance_scale, "1", CVAR_ARCHIVE) // every beheading or head pop's chance times this (1: as before)
QVR_CVAR(vr_limbs_body_speed, "0.35", CVAR_ARCHIVE) // a living monster's limb cut or popped: its ragdoll keeps this much of the blow's knock
QVR_CVAR(vr_limbs_blast_radius, "96", CVAR_ARCHIVE) // units: limbs this near an explosion may pop
QVR_CVAR(vr_limbs_blast_chance, "0.6", CVAR_ARCHIVE) // a limb's chance to pop at the blast itself (falling to 0 at the radius)
QVR_CVAR(vr_gib_limbs, "1", CVAR_ARCHIVE) // a body gibbed throws its own limbs: 0 no (Quake's gibs), 1 besides Quake's gibs, 2 instead of the meat gibs
QVR_CVAR(vr_limbs_prebuild, "2", CVAR_ARCHIVE) // limb gore: the whole limbs of the map's kinds of monster (those waiting for a trigger too) made as it loads (0: at the first cut, a hitch); 2 (the default since vr_cfg_version 147): also the kinds the firing range's dispensers and dummies (and vr_probe_test_spawn's) can make (the firing range's load +0.22 s with a filled cache; 1 makes those in play, one a frame, ~8 ms each)
QVR_CVAR(vr_limbs_max, "24", CVAR_ARCHIVE) // most limbs lying about: past it, the oldest go (not one in a hand)
QVR_CVAR(vr_gore_trim_max, "0", CVAR_ARCHIVE)  // most settled gibs, heads and limbs (QC vr_dmloose.qc; not deathmatch): past it, those lying vr_gore_trim_age s farthest from you go first, none within vr_gore_trim_near units (0: no cap; Standalone 24)
QVR_CVAR(vr_gore_trim_age, "5", CVAR_ARCHIVE)  // ... seconds one lies about before it may go (after a fight)
QVR_CVAR(vr_gore_trim_near, "160", CVAR_ARCHIVE) // ... none this close to a player goes (units: the look up close kept)
QVR_CVAR(vr_dmgcredit_test, "0", CVAR_NONE) // the QC fires every weapon at a target that takes only one weapon's damage and prints the weapon each is credited with (vr_dmgcredit_test.qc; Debug > Tests)
QVR_CVAR(vr_pickup_test, "0", CVAR_NONE) // the QC runs weapon pickup test n: 1 every weapon pickup in a row ahead with the same weapon dropped, 2 the nearest taken, 3 the next pair shown, 4 every weapon a monster can drop dropped ahead (its convex pieces cut: Setup's preparation), 5 the weapons lying near reported, 6 a floating pickup ahead, watched (the floating grace) (vr_pickup_test.qc; Debug > Tests)
QVR_CVAR(vr_limbs_jointed_max, "24", CVAR_ARCHIVE) // cut-off limbs that bend at their joints at once: past it, the oldest lying about go stiff as they are bent (0: none bends)
QVR_CVAR(vr_limbs_mass_scale, "1", CVAR_ARCHIVE) // a limb (or head) cut off weighs its share of its ragdoll's mass by the kind of limb (an arm 6.3%, a leg 15.5%, the head 7%) times this (at least 0.05)
QVR_CVAR(vr_limbs_end_fountain, "1", CVAR_ARCHIVE) // s the cut end of a limb (or head) cut off spurts blood for as it flies (0: none)
QVR_CVAR(vr_limb_test, "0", CVAR_NONE) // the QC runs limb gore test n on the nearest monster or corpse (vr_limbs.qc; Debug > Gore Tests)
QVR_CVAR(vr_gore_test_crowd, "0", CVAR_NONE) // units: above 0, vr_limb_test and vr_decap_test act on every monster this near you at once (one line: goretest: crowd; the benchmarks' gore scenarios)
QVR_CVAR(vr_test_monsters, "0", CVAR_NONE) // the QC acts on every monster of the map at once, once (vr_monsters_test.qc; Debug > Tests > Whole-Map Monsters; the benchmarks' full-count scenarios): 1 report, 2 wake them all, 3 kill them all, 4 bring in the deferred ones, 5 the hit probe of the nearest monster
QVR_CVAR(vr_dummy_test, "0", CVAR_NONE)               // the QC runs training dummy test n on the nearest training dummy (vr_dummy.qc; Debug > Gore Tests)
QVR_CVAR(vr_burnmark_test, "0", CVAR_NONE)           // the stage of the test of lightning's burns on a wall: 1 a thunderbolt, 2 a shambler's bolts (vr_burnmark_test.qc; Misc/quakevr/burnmark_test.sh)
QVR_CVAR(vr_waterzap_test, "0", CVAR_NONE)           // lightning fired into water from each source, the surface's effect asserted (vr_waterzap_test.qc; map vrfiringrange; Debug > Tools > Test Effects)
QVR_CVAR(vr_shockarcs_test, "0", CVAR_NONE)         // struck by a shambler's bolts from behind, for the arcs on your arms (vr_shockarcs_test.qc; Debug > Tools > Test Effects; the test is Misc/quakevr/sa_shockarcs_test.sh)
QVR_CVAR(vr_shock_hit_test, "0", CVAR_NONE)          // the QC strikes the nearest monster or corpse ahead with a lightning bolt of this much damage (-1: just enough to kill), once (vr_shock.qc; Debug > Gore Tests)
QVR_CVAR(vr_dents_test, "0", CVAR_NONE)              // the QC strikes the nearest monster or corpse as one damage path does (1 a thrown brick, 2 a hand's blow, 3 a pommel strike, 4 a sword by its blade pommel first into a corpse, 5 by its handle, 6 five shotgun pellets: their wounds alone), once; prints the wound it sent (vr_dents_test.qc; Debug > Gore Tests)
QVR_CVAR(vr_decap_poptest_dist, "10", CVAR_NONE)       // vr_decap_test 41..46 (head pop chance): shot from this many player lengths (56 units) off
QVR_CVAR(vr_decap_poptest_n, "200", CVAR_NONE)         // vr_decap_test 45, 46: blasts fired
QVR_CVAR(vr_decap_poptest_wid, "10", CVAR_NONE)        // vr_decap_test 47: the weapon thrown (QC WID_*: 10 the rocket launcher)
QVR_CVAR(vr_decap_poptest_body, "0", CVAR_NONE)        // vr_decap_test 47, 48: thrown at the body instead
// Active ragdolls (experimental; vr_ragactive.cpp, archive/ROUND22.md "Active ragdolls: core and deaths"; Gibs and Corpses > Ragdoll Settings).
QVR_CVAR(vr_ragdoll_active, "1", CVAR_ARCHIVE | QVR_RULE)        // a dying grunt, enforcer, knight, death knight, ogre or zombie (AD's soldiers, knights and zombies too) goes limp from his first frame not solid, his joints driven by his death animation as they weaken (legs first): he stumbles, holds his wound, may crawl; a headshot collapses him; 0: limp at Go Limp At, as before
// Each joint group's own share of the three above (vr_ragactive.cpp's channels: the legs, the torso with the pelvis and a
// tail, the arms, the head and jaw), times them (1: as the global ones). The ragdoll tool's Joint Groups (RAGTOOL.md).
QVR_CVAR(vr_ragdoll_active_wound, "0.7", CVAR_ARCHIVE | QVR_RULE)  // the chance a monster killed by a blow to the body or a limb holds the wound with a free hand
QVR_CVAR(vr_ragdoll_active_crawl, "0.25", CVAR_ARCHIVE | QVR_RULE) // the chance a humanoid lying face down after his death crawls on before going limp
QVR_CVAR(vr_ragdoll_active_crawl_time, "3", CVAR_ARCHIVE | QVR_RULE) // s: how long he crawls
// Procedural deaths (deathproc; vr_ragactive_death.cpp, ROUND26.md "deathproc"): the death animation's chance, the reel's
// force by the killing blow's kind, the airborne flail, the twitches, the fire and poison deaths. The Ragdoll Tool's Death.
QVR_CVAR(vr_ragdoll_active_baked, "0.2", CVAR_ARCHIVE | QVR_RULE) // the chance his baked death animation drives an active death; else (0: always) a procedural one: reeling from the killing blow's way, stumbling, a hand to the wound, his knees giving, toppling the way it drove him
QVR_CVAR(vr_ragdoll_active_proc_push, "2.5", CVAR_ARCHIVE | QVR_RULE) // m/s: a procedural death's topple, his chest's push along the blow at force 1 (a point-blank super shotgun's); his pelvis a third
QVR_CVAR(vr_ragdoll_active_proc_steps, "3", CVAR_ARCHIVE | QVR_RULE) // the most stumbling steps of a procedural death (a light blow's: a nail's); fewer the harder the blow, none at force 1
QVR_CVAR(vr_ragdoll_active_proc_collapse, "1", CVAR_ARCHIVE | QVR_RULE) // times how long his knees take to give after the steps (a light blow's slower, a heavy one's quick)
QVR_CVAR(vr_ragdoll_active_proc_light, "0.3", CVAR_ARCHIVE | QVR_RULE) // a procedural death's force from nails, lightning and other small hits (times their damage over 20)
QVR_CVAR(vr_ragdoll_active_proc_shot, "1", CVAR_ARCHIVE | QVR_RULE) // ... from shotgun pellets (their damage over 50, less with distance: point-blank 64 units, a quarter by 512)
QVR_CVAR(vr_ragdoll_active_proc_blast, "1.2", CVAR_ARCHIVE | QVR_RULE) // ... from explosions (their damage over 80: the blast's falloff is the distance), launched with spin and the airborne flail
QVR_CVAR(vr_ragdoll_active_proc_melee, "0.8", CVAR_ARCHIVE | QVR_RULE) // ... from blunt blows, fists, props and bashes (their damage over 40)
QVR_CVAR(vr_ragdoll_active_proc_blade, "0.4", CVAR_ARCHIVE | QVR_RULE) // ... from blades and the chainsaw (their damage over 40): little push, more stumbling
QVR_CVAR(vr_ragdoll_active_proc_stagger, "1", CVAR_ARCHIVE | QVR_RULE) // 1: a procedural death's steps (and a burning or poisoned one's) are a stagger's balance steps away from the blow, his feet on the floor, then his legs give (deaths2); 0 the old stumble, held up as it steps (it floated)
QVR_CVAR(vr_ragdoll_active_death_flail, "1", CVAR_ARCHIVE | QVR_RULE) // how wildly a dying one's arms flail while he staggers (a burning one's arms and legs: more); 0 none
QVR_CVAR(vr_ragdoll_active_death_air, "1", CVAR_ARCHIVE | QVR_RULE) // a dying body falling from a height or blown up flails its limbs in the air (times vr_ragdoll_active_air_flail); 0 none
QVR_CVAR(vr_ragdoll_active_twitch_chance, "0.7", CVAR_ARCHIVE | QVR_RULE) // the chance a body twitches after it settles (not a headshot's, not a gib)
QVR_CVAR(vr_ragdoll_active_twitch, "3", CVAR_ARCHIVE | QVR_RULE) // how many weakening spasms then (a poisoned body's three more)
QVR_CVAR(vr_ragdoll_active_twitch_strength, "1", CVAR_ARCHIVE | QVR_RULE) // their strength (the first's; each after it weaker)
QVR_CVAR(vr_ragdoll_active_fire_death, "1", CVAR_ARCHIVE | QVR_RULE) // burnt to death (a burn's ticks, a pyro's flame): frantic flailing and patting himself as he staggers, then rolling on the floor; its strength and length (0 none)
QVR_CVAR(vr_ragdoll_active_poison_death, "1", CVAR_ARCHIVE | QVR_RULE) // poisoned to death (the fumigator's poison): doubling over clutching his throat and stomach, convulsing as his knees give; its strength (0 none)
QVR_CVAR(vr_ragdoll_active_crawl_back, "1", CVAR_ARCHIVE | QVR_RULE) // one to crawl lying on his back: 1 no roll onto his front, a dying cockroach's flail (limbs pawing the air, rocking, weakening) then limp; 0 rolls over and crawls
QVR_CVAR(vr_ragdoll_active_dismember, "1", CVAR_ARCHIVE | QVR_RULE) // a dying monster losing a limb reacts: his free hand to the stump and a writhe, on one leg a try at keeping his balance before he falls, with no legs a crawl on his arms; 0: as any death
QVR_CVAR(vr_test_cut, "0", CVAR_NONE)                   // n: a sword's cut at the nearest monster's left arm (1), right arm (2), left leg (3), right leg (4), both legs (5), left forearm (6), left shin (7), head (8): the live one nearest you killed by it, or with n + 10 the dead one nearest you (QC vr_limbs_test.qc VR_TestCut_Frame; the active ragdolls' dismemberment tests)
// The Death Studio's multipliers on a dying humanoid's drive (vr_deathstudio.cpp; vr_ragactive.cpp deathGains, read
// in one place): 1 each, the death as it was.
QVR_CVAR(vr_ragdoll_active_death_intensity, "1", CVAR_ARCHIVE | QVR_RULE) // times every dying muscle's strength (all channels; 0 limp .. 3)
QVR_CVAR(vr_ragdoll_active_death_duration, "1", CVAR_ARCHIVE | QVR_RULE) // times the death's timeline: the muscles' fade, the pelvis pin's, the crawl, the ledge hang, the writhe, the paddle and flail (0.2 .. 5)
QVR_CVAR(vr_ragdoll_active_death_force, "1", CVAR_ARCHIVE | QVR_RULE) // times the death's forces: the blow's throw (his body's motion as his drive begins), the pelvis pin, the crawl's pull (0 .. 4)
QVR_CVAR(vr_ragdoll_active_death_legs, "1", CVAR_ARCHIVE | QVR_RULE) // times the dying legs' strength (with death_intensity)
QVR_CVAR(vr_ragdoll_active_death_torso, "1", CVAR_ARCHIVE | QVR_RULE) // ... the torso's (the spine, the pelvis, a tail)
QVR_CVAR(vr_ragdoll_active_death_arms, "1", CVAR_ARCHIVE | QVR_RULE) // ... the arms'
QVR_CVAR(vr_ragdoll_active_death_head, "1", CVAR_ARCHIVE | QVR_RULE) // ... the neck's and jaw's
QVR_CVAR(vr_ragdoll_active_liquids, "1", CVAR_ARCHIVE | QVR_RULE) // dying in water (drowned, or falling in soon after his death) he paddles and kicks, his head held up, weakening as he drowns; in lava or slime he flails, short and violent; then limp; 0: his death in a liquid as on land
QVR_CVAR(vr_ragdoll_active_debug, "0", CVAR_NONE)      // 1: each driven ragdoll's targets drawn over it (green as strong as the joint is, grey limp), its pelvis pin (yellow) and its hands' and feet's goals (red) (Debug > Logs)
QVR_CVAR(vr_ragdoll_active_trace, "0", CVAR_NONE)       // n: every n-th frame a `ragtrace` line per driven ragdoll (its pelvis, the joints' error from the animation per channel, their strength, its energy; the tests)
QVR_CVAR(vr_ragdoll_active_seed, "0", CVAR_NONE)        // mixed into each death's rolls (wound, crawl): another roll for the same scene (tests)
QVR_CVAR(vr_ragdoll_active_stagger, "1", CVAR_ARCHIVE | QVR_RULE)  // with Knockdowns, a shove makes a grunt, enforcer, knight, death knight, ogre or zombie stagger as a pinned ragdoll (its feet stepping after it): leaning too far it falls (a knockdown), else it recovers and fights on; its fall braced by its arms, a two-hand throw's body slack where held, curling; 0: the knockdown's chance alone, as before
QVR_CVAR(vr_ragdoll_active_stagger_travel, "1.2", CVAR_ARCHIVE | QVR_RULE) // how far its pelvis is carried (its backpedal), times how far the shove slides a standing one (at most 4 m; 0.2 before vr_cfg_version 128)
QVR_CVAR(vr_ragdoll_active_getup, "1", CVAR_ARCHIVE | QVR_RULE)    // a knocked-down grunt, enforcer, knight, death knight, ogre or zombie gets up with its body: pulled into its get-up's first frame, then risen through its get-up, handed back to the animated monster standing; 0: the ragdoll blended into the get-up from the floor, as before
QVR_CVAR(vr_test_kill, "0", CVAR_NONE)                  // n: the live monster nearest you killed by a shot of yours struck on its body (1), head (2), an arm (3), a leg (4), nowhere known (6) (QC combat.qc VR_TestKill_Frame; the active ragdolls' tests)
QVR_CVAR(vr_test_hurt, "0", CVAR_NONE)                  // damage: the live monster nearest you takes it from a shot of yours, its health as it is (QC combat_test.qc VR_TestHurt_Frame; earned bullet time's test)
QVR_CVAR(vr_ragdoll_active_env, "1", CVAR_ARCHIVE | QVR_RULE)       // an active death senses what is round him (walls, floors, ledges, crates) and uses his hands on it (the three below); 0: his death ignores it (archive/ROUND22.md, "Active ragdolls: environment")
QVR_CVAR(vr_ragdoll_active_stagger_lift, "0.3", CVAR_ARCHIVE) // of a leg's length: a backpedal step's foot lifted this high (its knee bending)
QVR_CVAR(vr_ragdoll_active_stagger_crouch, "0.08", CVAR_ARCHIVE) // of its pelvis's height: a backpedalling monster's pelvis let down this far, its knees bent (the backpedal walk)
QVR_CVAR(vr_ragdoll_active_stagger_legs, "1.5", CVAR_ARCHIVE) // a backpedalling monster's planted legs bearing its weight: their strength (from where its hip should be: a sag is pushed back up; 0: the old reach that followed its sag)
QVR_CVAR(vr_ragdoll_active_stagger_stride, "1.3", CVAR_ARCHIVE) // a backpedal step's longest stride, times three quarters of a leg's length from where its hip will be (its steps sized by the shove's carry)
QVR_CVAR(vr_ragdoll_active_stagger_counterlean, "18", CVAR_ARCHIVE) // degrees: a backpedalling monster's torso bent against the shove at its least steady (vr_raggoals 1; 0: none)
QVR_CVAR(vr_ragdoll_active_stagger_head, "0.5", CVAR_ARCHIVE) // a backpedalling monster's head held level, looking ahead: its strength (vr_raggoals 1; 0: none)
QVR_CVAR(vr_ragdoll_active_stagger_regrip, "0.4", CVAR_ARCHIVE) // a backpedalling monster's two-handed gun: its off hand lets go as the stagger flails it (unsteadiness over this + 0.1) and regrips the second grip once it is steadier than this (vr_raggoals 1; 0: its off hand free and wheeling throughout)
QVR_CVAR(vr_ragdoll_active_stagger_width, "0.8", CVAR_ARCHIVE) // staggerbal 5 (his playtest: "they widen their leg spread a bit too much while stepping"): a backpedal step lands its foot this share of its stood stance aside of its hip line (1: as it stood)
QVR_CVAR(vr_ragdoll_active_stagger_widen, "0.15", CVAR_ARCHIVE) // ... and a steady one widens that stance by this much more by its last step (was 0.5)
QVR_CVAR(vr_ragdoll_active_stagger_spread, "1.25", CVAR_ARCHIVE) // stancefix (his VR note: "their legs still get way too far apart [...] doing the splits"): a staggering or dying-stagger humanoid's feet at most this many of its shoulders' widths apart (level): its steps land within that of its planted foot and come under its body; 0: no limit (as before)
QVR_CVAR(vr_ragdoll_active_launch_spin, "1", CVAR_ARCHIVE) // ragflail (his note: "the ragdoll should rotate a bit based on the direction of the impact"): a monster sent flying (shoved or kicked as it gets up, or over a ledge) tumbles: the blow's turn about its centre of mass (its push at its chest), times this, at most 300 deg/s; 0: none
QVR_CVAR(vr_ragdoll_active_air_flail, "1", CVAR_ARCHIVE) // ragflail ("they should flail their arms/legs, especially when falling from heights"): sent flying or airborne, its arms windmill and its legs cycle, at once from a launch and more the longer it is airborne, eased out as it lands; its arms brace only when about to land head or arms first; 0: they brace as before
QVR_CVAR(vr_ragdoll_active_stagger_arms, "1", CVAR_ARCHIVE) // a backpedalling monster's arms flailing for its balance, times this (0: none)
QVR_CVAR(vr_ragdoll_active_drown, "1", CVAR_ARCHIVE | QVR_RULE) // with Knockdowns, the chance a grunt, enforcer, knight, death knight, ogre or zombie standing with its head under water, out of breath, struggles as a ragdoll: knocked down, it paddles frantically for the surface, its head up, towards where it can stand, and gets up there (0..1; needs Swim and Flail in Liquids); 0: it drowns standing, as before
QVR_CVAR(vr_ragdoll_active_pullup, "1", CVAR_ARCHIVE | QVR_RULE) // a knocked-down grunt, enforcer, knight, death knight, ogre or zombie falling past a ledge's lip near a hand grabs it (Grab Ledges on), hangs a moment, then by this chance pulls itself up onto the top (else it drops after its hang, as a dying one); 0: it never grabs
QVR_CVAR(vr_ragdoll_active_hang_kick, "2", CVAR_ARCHIVE) // a living one hanging from a ledge struggles: its legs kick and wiggle back and forth under it (this their size, 0..3; half as much as it pulls itself up); 0: it hangs still
QVR_CVAR(vr_ragdoll_active_hang_kick_hz, "1.4", CVAR_ARCHIVE) // ... their kicks a second
QVR_CVAR(vr_ragdoll_active_hang_kick_random, "0.6", CVAR_ARCHIVE) // ... how much each one's kicks are its own (0: every hanger alike, in step; 1: its pace, beat and wander its own)
QVR_CVAR(vr_ragdoll_active_hang_sway, "1", CVAR_ARCHIVE) // ... and its body sways side to side along the lip (times a few percent of its weight; 0: none)
// ledgebreak (his ask 2026-12-04): a hand holding a ledge's lip (a living hanger's or a dying one's) hit lets go.
QVR_CVAR(vr_ragdoll_active_ledge_hit, "1", CVAR_ARCHIVE | QVR_RULE) // a shot (bullets, pellets, nails), a blow (axe, sword, spear, fist, kick, a swung prop) or your foot (stomping, landing or stepping on it) on a hand holding a ledge knocks it off: one hand left it hangs by that, none and it falls; 0: hits on the hands do nothing (explosions still drop it)
QVR_CVAR(vr_ragdoll_active_ledge_hit_radius, "10", CVAR_ARCHIVE | QVR_RULE) // units: a hit this near a hand holding a ledge (or the outer half of its forearm) is on it
QVR_CVAR(vr_ragdoll_active_ledge_hit_min, "0", CVAR_ARCHIVE | QVR_RULE) // N s: a shot's or a blow's push on the hand at least this to knock it off (0: any hit; a pellet gives about 2.5, a nail 5, an axe swung at 5 m/s about 7)
QVR_CVAR(vr_ragdoll_active_ledge_hit_cooldown, "1.5", CVAR_ARCHIVE | QVR_RULE) // s: a hand knocked off grabs no ledge again for this long (a hanger reaching up with its free hand)
QVR_CVAR(vr_ragdoll_active_ledge_hit_jerk, "1.5", CVAR_ARCHIVE | QVR_RULE) // m/s: a hand knocked off jerks away from the hit this fast (down and out for a stomp)
QVR_CVAR(vr_ragdoll_active_grab, "0.7", CVAR_ARCHIVE | QVR_RULE) // the chance a falling grunt, enforcer, knight, death knight, ogre or zombie (knocked down or dying) grabs at another monster within reach (standing, or its ragdoll) to catch itself: a hand on it a moment, slowing its fall (a ragdoll held dragged along); 0: never
QVR_CVAR(vr_ragdoll_active_guard, "0.7", CVAR_ARCHIVE | QVR_RULE) // the chance a living monster with a rig guards its head when a hand of yours swings at it (fast enough to strike: a sword, an axe, a fist, a bash; never a shot): its arms up before its face for 0.6 s (standing: drawn as a hit reaction, Hit Reactions on Limbs; a ragdoll staggering, down or getting up: its body's arms); its looks alone; 0: never
QVR_CVAR(vr_kdtrig_test, "0", CVAR_NONE)              // a ragdoll trigger test (QC vr_kdtrig.qc: 1 shotgun, 2 super shotgun, 5 blunt blow, 6 blade blow, 7 blast, 8 a two-hand shove, 9 its blow on you (a parry), 10 knocked down at once, 11 its shove on you (a parry) on the live monster nearest you; 12 the ragdoll nearest you flung at the live monster nearest it (vr_kdtrig_test_speed); 13 the live monster nearest you killed (a corpse, 1 more damage than its health); 20 a grunt at vr_kdtrig_test_x _y _z; 21 one 160 units ahead of you; 22 every monster gone; 30 + k: vr_kdtrig_test_n trials of test k on a fresh grunt there; 44: those of a grunt corpse thrown at it at vr_kdtrig_test_speed, its push measured)
QVR_CVAR(vr_kdtrig_test_damage, "0", CVAR_NONE)      // the test hits' damage instead of their own (0: their own)
QVR_CVAR(vr_kdtrig_test_class, "0", CVAR_NONE)       // the test monster: 0 a grunt, 3 a death knight, 4 an ogre, 5 a grunt named monster_boglord (a boss), 6 a knight, 7 an enforcer, 8 a shambler
QVR_CVAR(vr_kdtrig_test_speed, "300", CVAR_NONE)     // units/s: vr_kdtrig_test 12's fling
QVR_CVAR(vr_kdtrig_test_n, "20", CVAR_NONE)           // the trials of vr_kdtrig_test 30 + k
QVR_CVAR(vr_kdtrig_test_health, "0", CVAR_NONE)       // the test grunt's health (0: its own; 0..1: that share of its full health)
QVR_CVAR(vr_kdtrig_test_x, "0", CVAR_NONE)            // where vr_kdtrig_test 20 and the trials put a grunt (units; on the floor under it; all three 0: 64 units ahead of you)
QVR_CVAR(vr_kdtrig_test_y, "0", CVAR_NONE)
QVR_CVAR(vr_kdtrig_test_z, "0", CVAR_NONE)
QVR_CVAR(vr_kdtrig_test_yaw, "0", CVAR_NONE)          // the test hits' way (deg; 0: from the player; 360: yaw 0)
QVR_CVAR(vr_kdtrig_test_dist, "0", CVAR_NONE)         // units: the test shotgun blasts' distance (0: the player's)
QVR_CVAR(vr_kdtrig_test_wait, "0", CVAR_NONE)         // the trials (vr_kdtrig_test 30 + k): seconds after the hit before it is judged (0: 0.2)
QVR_CVAR(vr_kdtrig_test_face, "0", CVAR_NONE)         // the test monster: 0 facing the test hits' source, 1 facing away (hit from behind)
QVR_CVAR(vr_kdtrig_test_aware, "1", CVAR_NONE)        // the test monster: 1 its enemy the player as it is hit, 0 none (unaware)
QVR_CVAR(vr_parry_test_guard, "0", CVAR_NONE)         // tests about what a parry does (a stagger, its pose, the parry balance): a monster's own blow read by the guard, not its line
QVR_CVAR(vr_kdtrig_test_parry, "0", CVAR_NONE)        // tests 9 and 11 (its blow, its shove on you): 0 parried as your pose is; forced (the pose not looked at): 1 bare hands (the arms crossed), 2 the main hand's weapon in one hand, 3 in two hands; + 10 well timed
QVR_CVAR(vr_test_guard, "0", CVAR_NONE)               // 1: the live monster nearest you guards its head as from a swing of yours (QC vr_hitreact.qc; Debug > Tests)
// Struggling in the hands (vr_ragstruggle.cpp, vr_box3d_struggle.cpp; docs/vr-port/STRUGGLE.md; Combat > Holding
// Enemies > Struggle): a living knocked-down humanoid a player's hand holds (lifted, dragged, by its head, legs or arms)
// fights the hold, its behaviours blended by what holds it and where it is.
QVR_CVAR(vr_struggle_strength, "1", CVAR_ARCHIVE | QVR_RULE)       // times every struggling muscle (0..2)
QVR_CVAR(vr_struggle_swat, "1", CVAR_ARCHIVE | QVR_RULE)           // held by the torso or a shoulder: its arms swing at your head and the holding hand (0..2; 0 never)
QVR_CVAR(vr_struggle_flail, "0.5", CVAR_ARCHIVE | QVR_RULE)        // its free legs' kicks and its torso's and head's thrashing (0..2)
QVR_CVAR(vr_struggle_speed, "1", CVAR_ARCHIVE | QVR_RULE)          // times the rate of its moves (0.3..2)
QVR_CVAR(vr_struggle_variation, "0.5", CVAR_ARCHIVE | QVR_RULE)    // how much each enemy's rhythm, favourite arm and aim differ from another's (0..1)
QVR_CVAR(vr_struggle_fatigue, "12", CVAR_ARCHIVE | QVR_RULE)       // s of struggling until it is worn out (0: never tires)
QVR_CVAR(vr_struggle_tired, "0.35", CVAR_ARCHIVE | QVR_RULE)       // its effort left when worn out (0..1)
QVR_CVAR(vr_struggle_bursts, "0.5", CVAR_ARCHIVE | QVR_RULE)       // how much it struggles in bursts (fits of effort, then a lull; 0: steady)
QVR_CVAR(vr_struggle_blend, "0.25", CVAR_ARCHIVE | QVR_RULE)       // s: its behaviours' weights ease to a change in how it is held this fast
QVR_CVAR(vr_struggle_held_share, "0.5", CVAR_ARCHIVE | QVR_RULE)   // the joints above a held part in its limb (the hip of a held shin) keep this share of their strength
QVR_CVAR(vr_struggle_frantic, "1", CVAR_ARCHIVE | QVR_RULE)        // held by the head or the legs (or an arm): its free hands slap at the holding hands, erratic, pulled back and struck in (0..2; 0 the plain pry and grasp)
QVR_CVAR(vr_struggle_squirm, "1", CVAR_ARCHIVE | QVR_RULE)         // held by the head or the legs: its body squirms (more thrashing over Flail; 0..2)
QVR_CVAR(vr_struggle_look, "1", CVAR_ARCHIVE | QVR_RULE)        // its head turns to look at you (belly towards you or held up before you: straight at you; turned away: to the side you are on), within its neck's range, with small quick re-aims; not while you hold its head (0..1: the look's share over the struggle's own head moves; 0 never) (his 1, 0.9 before vr_cfg_version 202)
QVR_CVAR(vr_struggle_look_strength, "0.8", CVAR_ARCHIVE | QVR_RULE) // its neck's strength while it looks at you (0..0.9: its head's muscles at least this, times its effort) (his 0.8, 0.6 before vr_cfg_version 202)
QVR_CVAR(vr_struggle_upright, "1", CVAR_ARCHIVE | QVR_RULE)       // dragged by an arm: it fights to stay up, its legs under it holding it up and its chest righted (0..2; 0 it flops down)
QVR_CVAR(vr_struggle_arm_reach, "150", CVAR_ARCHIVE | QVR_RULE)    // degrees: its shoulders' cone while it struggles, for its hands over its head (the rig's 85 about the hanging arm reach no higher than the shoulder; 0: the rig's)
// (Which classes struggle and how: their monster group's Struggle settings, vr_mgrp_<group>_struggle*, and vr_mgroups.cpp's struggleProfiles; vr_struggle_classes before configVersion 190.)
QVR_CVAR(vr_struggle_debug, "0", CVAR_NONE)             // 1: a panel over each struggling enemy (its behaviours' weights, effort, fatigue, what holds it, the grip's lag); 2: also a `struggle:` line 4 times a second; 3: also its floor sense every 30 frames (`struggle sense:` its pelvis, chest and head over the floor, middle and lowest) (Debug > Tests > Holding Enemies)
QVR_CVAR(vr_struggle_force, "0", CVAR_NONE)             // tests: every living knockdown of a struggling class struggles as if held by the chest where it lies (the cost with many: vr_struggle_status)
// Living hit reactions (vr_hitreact.cpp, Quake/game/vr_hitreact.cpp; archive/ROUND22.md, "Active ragdolls: living hit reactions")
QVR_CVAR(vr_hit_react, "1", CVAR_ARCHIVE | QVR_RULE)             // a living monster struck flinches where it was struck (its AI untouched): 1 its rig's bones kicked round their joints (the head snaps, an arm swings, a leg's knee buckles; a model with no rig tilted whole), 2 every model tilted whole, 0 off. The server's sends the blows and slows the steps (vr_hit_react_slow); each client draws by its own
QVR_CVAR(vr_monster_head_aim, "1", CVAR_ARCHIVE) // stancefix (his VR note: the plain grunt "seem[s] to have his head turned a little bit to the side when he's firing"): a monster whose firing frames look away (Quake's soldier.mdl) turns its head back to its target (its own forward) while it fires, this much of it (0..1; vr_headaim.cpp); 0: the model's own frames
QVR_CVAR(vr_monster_head_aim_debug, "0", CVAR_NONE) // debug: 1 prints each drawn turn of vr_monster_head_aim (its entity, frame, share and the head's yaw from its forward)
QVR_CVAR(vr_hit_react_slow, "1", CVAR_ARCHIVE | QVR_RULE)        // the server: times a struck monster's slow-down (its walking and running steps a moment shorter: a leg hit about half, with a hitch to that side, for 0.5 s; the body a third, 0.3 s); 0 none
QVR_CVAR(vr_hit_react_debug, "0", CVAR_NONE)          // 1: each blow received and the bone it struck printed (`hitreact:`); 2: and a `hittrace` line each frame per reacting monster (its bones' turns, deg; the tests); the server: `hitslow:` lines (its slow-down, its steps)
QVR_CVAR(vr_test_hit, "0", CVAR_NONE)                 // n: the live monster nearest you struck by a shot of yours (vr_test_hit_damage, never a kill) on its body (1), head (2), an arm (3), a leg (4) (QC vr_hitreact.qc; the hit reactions' tests)
QVR_CVAR(vr_test_hit_damage, "8", CVAR_NONE)          // ... the shot's damage (left 1 health at least)
QVR_CVAR(vr_test_hit_watch, "0", CVAR_NONE)           // ... s: the monster struck watched each server frame that long after (`hitwatch:` lines: frame, place, health, enemy, attack state)
QVR_CVAR(vr_test_hit_calm, "0", CVAR_NONE)            // ... 1: the flinch alone (no pain frames, nobody's blow: it doesn't turn on you; screenshots)
QVR_CVAR(vr_test_hit_all, "0", CVAR_NONE)             // ... 1: every live monster struck so at once (the cost tests)
// Per monster class (vr_ragdoll_<monster>_<key>): quakevr/data/monsters.txt's ragdoll_<key> (vr_monsterdata.inc).
QVR_CVAR(vr_parry, "1", CVAR_ARCHIVE | QVR_RULE)                 // parry monsters' melee blows with a weapon held level across in front of you
QVR_CVAR(vr_parry_stagger, "0.8", CVAR_ARCHIVE | QVR_RULE)      // seconds before a parried monster can recover (clamped to 0.1..3; 0.35 before config 89)
QVR_CVAR(vr_parry_ragdoll, "1", CVAR_ARCHIVE | QVR_RULE)        // a parried humanoid (its monster group's Ragdoll Triggers on) staggers back as an active ragdoll for Parry Stagger, never down on level ground (stairs, a ledge, a slope: it may go down); 0: its pain pose's stagger (QC vr_kdtrig.qc VR_Parry_Ragdoll)
QVR_CVAR(vr_parry_reduction, "0.75", CVAR_ARCHIVE | QVR_RULE)    // share of a parried blow's damage taken away
QVR_CVAR(vr_parry_drop_chance, "0", CVAR_ARCHIVE | QVR_RULE)   // chance a one-handed parry knocks the weapon out of your hand (two hands: never); not used with vr_parry_stamina on
QVR_CVAR(vr_parry_unarmed, "1", CVAR_ARCHIVE | QVR_RULE)          // parry unarmed with the arms crossed in an X in front
QVR_CVAR(vr_dirparry_debug, "0", CVAR_NONE)             // debug: Show Directional Parry: each armed humanoid's swing's reading drawn (its blade, its way, your line, the ideal, the numbers), the last strike's held 3 s (vr_dirparryviz.cpp)
QVR_CVAR(vr_agrunt_melee_speed, "1", CVAR_NONE)         // debug (parry practice): armed humanoids' melee swings and punches at this speed (0.1..1: their wind-up, strike, blow and recovery slowed together)
QVR_CVAR(vr_bash, "1", CVAR_ARCHIVE | QVR_RULE)                   // hold a guard (a weapon across, both hands together), then push it forward to bash; or shove with one open palm
QVR_CVAR(vr_bash_speed, "3", CVAR_ARCHIVE | QVR_RULE)             // m/s the parry stance (a weapon across) must be pushed forward to bash (the author's pushes: 3-6 m/s; his held poses settle at up to 1.6)
QVR_CVAR(vr_shove_push_onehand, "0.7", CVAR_ARCHIVE | QVR_RULE)   // ... times this for one hand (a shove or a bash)
QVR_CVAR(vr_shove_push_twohand, "1.12", CVAR_ARCHIVE | QVR_RULE)  // ... and this for two (1.12: x1.25 the distance, which goes by its square; over 1 its stagger's travel limit too)
QVR_CVAR(vr_bash_sound, "0.7", CVAR_ARCHIVE | QVR_OWN)             // volume of the shove, bash, counter bash and parry sounds (0: silent; the old sounds 0 played retired 2026-10-16)
QVR_CVAR(vr_parry_cooldown_attack, "1", CVAR_ARCHIVE | QVR_RULE)  // 1: also a blow of the same melee attack as the monster's last parried blow (begun up to 2 s ago) is a cooldown blow, however long between them (the demon's two claws, the Overlord's double smash: one parry, one stamina cost); 0: only vr_parry_cooldown's time
// Parry balance (QC combat.qc VR_Parry_Strength, VR_Parry_Interrupt; archive/ROUND22.md, "Parry balance"): a parry's strength
// (its tool times its grip times its timing) over the parried monster's group's Parry Poise (vr_mgrp_<group>_poise)
// decides: under vr_parry_block_below blocked (the damage cut, no stagger: its attack goes on), under 1 a flinch (its pain
// pose, vr_parry_flinch s), 1..2 an active-ragdoll stagger (vr_parry_stagger_min .. _max s), over 2 a longer one (up to
// vr_parry_stagger_heavy s at 3) that may go down on stairs, a ledge or a slope.
QVR_CVAR(vr_parry_balance, "1", CVAR_ARCHIVE | QVR_RULE)          // 1: a parry's stagger by its strength over the monster's Parry Poise (above); 0: every parry staggers for vr_parry_stagger
QVR_CVAR(vr_parry_stagger_min, "0.5", CVAR_ARCHIVE | QVR_RULE)    // s: the ragdoll stagger at strength over poise 1 (to vr_parry_stagger_max at 2)
QVR_CVAR(vr_parry_stagger_max, "1.2", CVAR_ARCHIVE | QVR_RULE)    // s: ... at 2
QVR_CVAR(vr_parry_stagger_heavy, "1.5", CVAR_ARCHIVE | QVR_RULE)  // s: ... at 3 and over (over 2 it may go down on stairs, a ledge or a slope)
QVR_CVAR(vr_poise_chances, "1", CVAR_ARCHIVE | QVR_RULE)          // a group with Parry Poise over 1 (Off: as 3): the melee's chances to knock it down (shoves, the ragdoll triggers' melee hits) and to unbalance it divided by its poise to this power (0: not)
QVR_CVAR(vr_bash_deflect_window, "0.3", CVAR_ARCHIVE | QVR_RULE)  // s a bash (or a shove with a weapon in hand) goes on batting after the push
QVR_CVAR(vr_parry_wobble, "0.7", CVAR_ARCHIVE | QVR_RULE)          // how much a parried blow knocks your hand and arm
QVR_CVAR(vr_parry_stamina, "1", CVAR_ARCHIVE | QVR_RULE)          // parries tire you (one pool for both hands): each weapon parry costs stamina, and the one that empties it knocks the weapon out of the hand. On, it replaces vr_parry_drop_chance
QVR_CVAR(vr_strike_stamina, "1", CVAR_ARCHIVE | QVR_RULE)         // blows tire you too: each blow landing on something that takes damage costs stamina from the one pool (vr_parry_stamina_max; shown on the gadget); short of it, it deals less (vr_stamina_exhausted_damage). Rest: vr_parry_stamina_delay after the last parry, shove or blow
QVR_CVAR(vr_shove_stamina, "1", CVAR_ARCHIVE | QVR_RULE)          // shoves and bashes tire you: each one that lands costs stamina from the same pool; short of it, it throws back less (vr_stamina_exhausted_push) and hurts less
QVR_CVAR(vr_counter, "1", CVAR_ARCHIVE | QVR_RULE)                 // counter-attacks: after a parry, your next melee attack (a blow, a bash, a shove) within vr_counter_window hits harder
QVR_CVAR(vr_counter_sound, "0.7", CVAR_ARCHIVE | QVR_OWN)           // volume of the counter's sounds: a blade's shing as the window opens, a heavy strike as a counter lands
QVR_CVAR(vr_counter_glow, "1", CVAR_ARCHIVE | QVR_OWN)            // while the window is open, what your hands hold glows gold round its edges and sheds embers, fading as it closes (vr_meleehud.cpp)
QVR_CVAR(vr_hotblade, "1", CVAR_ARCHIVE)                // incandescent blades (QC vr_hotblade.qc): a melee weapon's blade (axe, sword, crowbar, Super Axe, chainsaw; not Mjolnir) held in a flame or lava glows and burns what it strikes
QVR_CVAR(vr_hotblade_time, "30", CVAR_ARCHIVE)          // s it stays incandescent (held, holstered or dropped alike); a flame again sets it back to full
QVR_CVAR(vr_hotblade_fade, "5", CVAR_ARCHIVE)           // the last s of that over which its glow fades out (0: full to the end)
QVR_CVAR(vr_hotblade_ignite, "1", CVAR_ARCHIVE)         // 1: its blows set living enemies on fire (Combat > Burning)
QVR_CVAR(vr_hotblade_ignite_corpses, "1", CVAR_ARCHIVE) // 1: and corpses (with Corpses Burn on)
QVR_CVAR(vr_hotblade_quench, "1", CVAR_ARCHIVE)         // 1: dipped in water or slime, it cools at once (a hiss, a puff of steam)
QVR_CVAR(vr_hotblade_glow, "1.5", CVAR_ARCHIVE)         // the glow's brightness (0: none; the embers, the light and the trail too; 1 before config 131), on the blade only (vr_hotblade.cpp)
QVR_CVAR(vr_hotblade_light, "1", CVAR_ARCHIVE)          // brightness of the light an incandescent blade casts (following its glow: the build-up, the fade; 0: none)
QVR_CVAR(vr_hotblade_embers, "4", CVAR_ARCHIVE)         // embers each puff off the heated part of the blade (0: none)
QVR_CVAR(vr_hotblade_trail, "1", CVAR_ARCHIVE)          // how many fire and spark particles a swung incandescent blade leaves in the air behind its heated part (0: none; faster swings leave more)
QVR_CVAR(vr_hotblade_test, "0", CVAR_NONE)              // the QC's tests (Debug > Tests > Incandescent Blades): 1 heat the held blades, 2 quench, 3 report, 4 into the fade, 5 half built up, 6 strike the nearest monster or corpse with the main hand (a blow of base 20), 7 the main blade into the nearest map flame, 8 into the nearest lava, 9 the nearest wall torch into the off hand, 10 into the off hand's torch's flame, 11 into the nearest water or slime, 12 report the blades lying about, 13 throw the main hand's weapon at the nearest monster, 14 drop it
QVR_CVAR(vr_dummy_attacks, "0", CVAR_NONE)               // the training dummy strikes at you in melee now and then (parry practice; the firing range's button). Not saved: off at every map load, and while a motion take plays
QVR_CVAR(vr_dummy_gore, "1", CVAR_ARCHIVE)               // the training dummy bleeds as a grunt: gore sprays and mist, wounds on its model, small gibs, blood thrown onto you and your gear (0: clean, as before)
QVR_CVAR(vr_dummy_dents, "0", CVAR_ARCHIVE)              // a clean training dummy (vr_dummy_gore 0) is dented where it is hit all the same (no wounds painted); a bleeding one is dented as a grunt anyway
QVR_CVAR(vr_dummy_streams, "0", CVAR_ARCHIVE)            // a clean training dummy pours blood streams from its bullet holes all the same (vr_dummy_gore 1: as a grunt anyway)
QVR_CVAR(vr_dummy_gib, "0", CVAR_ARCHIVE)                // the training dummy dies as its enemy (a grunt) once its hits take the last of its health (vr_dummy_health): beheaded, popped, gibbed (below -35) as one; it stands again after vr_dummy_gib_respawn
QVR_CVAR(vr_dummy_gib_respawn, "2", CVAR_ARCHIVE)        // s a gibbed training dummy takes to stand again
QVR_CVAR(vr_dummy_type, "0", CVAR_ARCHIVE)              // the enemy the training dummy stands as (vr_dummy_types.qc: 0 grunt, 1 enforcer, 2 knight, 3 death knight, 4 ogre, 5 fiend, 6 shambler, 7 zombie, 8 vore, 9 scrag, 10 rottweiler, 11 spawn, 12 rotfish, 13 gremlin, 14 centroid, 15 mummy, 16 wrath, 17 overlord, 18 electric eel; Dawn of the Machine's: 19 rocket ogre, 20 demo dog, 21 ranged knight): its model, box, hit zones, head, gore and death
QVR_CVAR(vr_dummy_health, "-1", CVAR_ARCHIVE)            // the training dummy's full health (below 1: its enemy's own, a grunt's 30); what its hits take away, shown over it, and what kills it (vr_dummy_gib)
QVR_CVAR(vr_dummy_anchored, "0", CVAR_ARCHIVE)          // 1: the training dummy is never shoved away, staggered or knocked down (its flinch stays): to record shoves and bashes on it
QVR_CVAR(vr_dummy_regen, "3", CVAR_ARCHIVE)              // s without a hit after which the training dummy's health fills up again (0: never)
QVR_CVAR(vr_dummy_healthbar, "0", CVAR_ARCHIVE)          // the training dummy's health shown over it, as a bar and a number, turned to face you (0: its sign only)
QVR_CVAR(vr_leg_holster_model_enabled, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_leg_holster_model_scale, "0.5", CVAR_ARCHIVE)
QVR_CVAR(vr_leg_holster_model_x_offset, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_leg_holster_model_y_offset, "1.25", CVAR_ARCHIVE)
QVR_CVAR(vr_leg_holster_model_z_offset, "2.25", CVAR_ARCHIVE)
// 0: a weapon is dropped (thrown) as soon as its grip is let go; 1: it stays in the hand, and
// is thrown (or holstered) when the grip is let go after gripping it again.
QVR_CVAR(vr_weapon_grip_mode, "0", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_weapon_cycle_mode, "0", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_melee_bloodlust, "0", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_melee_bloodlust_mult, "0.35", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_enemy_drops, "0", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_ammobox_drops, "0", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_forcegrab_mode, "1", CVAR_ARCHIVE | QVR_PREF)             // force grab (QC vr_wpnforcegrab.qc): 0 off, 1 on
// The button an empty hand force grabs with (QC vr_wpnforcegrab.qc; a player's wish, 2026-12-20, "due to games like HL:
// Alyx"): 0 Trigger, 1 Grip (a fresh squeeze locks on, a flick pulls, the grip kept closed or closed again catches;
// what is in the hand's reach, a holster, a hold to climb come first). Flat-screen play: its own key.
QVR_CVAR(vr_forcegrab_button, "0", CVAR_ARCHIVE | QVR_PREF)
// What an empty hand aims the force grab with (his note 2026-12-20: both at once grabbed unwanted things): 0 Finger,
// where it points, 1 Palm, where the palm faces. And how lenient the aim is: the cone's width and the reach together
// times this (1: vr_forcegrab_cone and vr_forcegrab_distance as they are; the server holds it within the tunables
// vr_forcegrab_lenient_least and _most, the menu's slider too). Flat-screen play: the view, its own cone and distance
// (vr_forcegrab_flat_cone and _distance), times the leniency too.
QVR_CVAR(vr_forcegrab_aim, "0", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_forcegrab_leniency, "1", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_forcegrab_bodies_block, "1", CVAR_ARCHIVE | QVR_RULE)     // 1: a monster (alive, or a solid corpse) or a ragdoll between the hand and a thing hides it from a force grab, as a wall does (QC VR_Forcegrab_FindTarget; archive/ROUND22.md, "Force grabs: bodies block the view"); 0: only walls do
QVR_CVAR(vr_forcegrab_catch_late, "0.15", CVAR_ARCHIVE | QVR_RULE)    // or this late
QVR_CVAR(vr_forcegrab_eligible_particles, "1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_forcegrab_eligible_haptics, "1", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_grapple_rope, "1", CVAR_ARCHIVE | QVR_RULE)             // grappling hook (QC vr_grapple.qc): 1 a rope, held at its length, that reels in only while the hand's B/Y is held; 0 Rogue's grapple, pulling you in as soon as it hooks
QVR_CVAR(vr_grapple_unreel_airborne, "1", CVAR_ARCHIVE | QVR_RULE)  // the unreel button (A/X) doesn't unreel as it jumps (A, by default: it unreels only in the air); X (the reload) unreels on the ground too; 0: anywhere (its key still pressed)
QVR_CVAR(vr_grapple_stagger, "1", CVAR_ARCHIVE | QVR_RULE)          // small monsters reeled in are staggered (their pain, forced; again every second of reeling)
QVR_CVAR(vr_grapple_stamina, "0", CVAR_ARCHIVE | QVR_RULE)          // stamina a second reeling a monster in costs (the parry/shove/strike pool); short of it, it comes slower. 0: free
QVR_CVAR(vr_grapple_haptics, "1", CVAR_ARCHIVE | QVR_PREF)          // strength of the rope's haptics (the hook biting, the reel, the rope snapping taut); 0 none
QVR_CVAR(vr_grapple_drop_grace, "0.12", CVAR_ARCHIVE | QVR_RULE)    // seconds the trigger let go waits before the hook comes off: dropping or passing the gun by then keeps it in
QVR_CVAR(vr_rope_iterations, "16", CVAR_ARCHIVE | QVR_RULE)       // climbable ropes (vr_climbrope.cpp, docs/vr-port/ROPES.md): passes a step pulling each piece back to its length (more: a stiffer, less stretchy rope; 1-64)
QVR_CVAR(vr_rope_hands, "1", CVAR_ARCHIVE | QVR_RULE)            // the players' hands push the climbable ropes (a sphere round each); 0: they pass through
QVR_CVAR(vr_rope_shapes, "1", CVAR_ARCHIVE | QVR_RULE)           // (ropepush) everything physical pushes the climbable ropes by its real shape along their pieces: the props (small ones too), what a hand carries, the hands' bodies and the held weapons (their drawn hulls), a fast swing too; 0: as before (bodies' boxes and the hands' spheres at the rope's points only)
QVR_CVAR(vr_rope_cut_speed, "300", CVAR_ARCHIVE | QVR_RULE)      // (ropecut; always on since ropephys) units/s a bladed weapon's sharp part (the axes, swords, dagger, lance, chainsaw, a bayonet) must cross a rope to cut it there (not chains nor poles): the part still hung stays a rope, the part cut off falls loose; across the rope the blade needs to cut it (a deliberate swing; a slow touch pushes it)
QVR_CVAR(vr_rope_cut_climb_angle, "50", CVAR_ARCHIVE | QVR_RULE) // ... degrees from upright a cut rope's piece may lean and still be climbed (a cut rope lying near the floor, or slanting, isn't)
QVR_CVAR(vr_rope_debug, "0", CVAR_NONE)                         // climbable ropes: print each rope as it is made
QVR_CVAR(vr_rope_sleep, "1", CVAR_NONE)                         // climbable ropes, chains, poles at rest with no player near and nothing on them sleep (not stepped or sent until something reaches them), and the client builds and draws only those in view; 0: every one stepped, built and drawn every frame (to compare: vr_rope_idle_test)
// ropeshadow (his ask 2026-12-05): Off on Quest standalone (not measured on the headset), All Lights elsewhere.
#ifdef __ANDROID__
#define QVR_ROPE_SHADOWS_DEFAULT "0"
#else
#define QVR_ROPE_SHADOWS_DEFAULT "2"
#endif
QVR_CVAR(vr_rope_shadows, QVR_ROPE_SHADOWS_DEFAULT, CVAR_ARCHIVE) // ropeshadow: the climbable ropes, chains and poles cast shadows (drawn depth only into the shadow tiles, vr_ropeshadow.cpp): 0 Off, 1 your flashlight's, 2 every shadowed dynamic light's (Graphics > Shadows)
#undef QVR_ROPE_SHADOWS_DEFAULT
QVR_CVAR(vr_rope_climb, "1", CVAR_ARCHIVE | QVR_RULE)            // the climbable ropes can be held and climbed (a grip at the rope, either hand; ROPES.md "Climbing"); 0: only pushed
QVR_CVAR(vr_rope_wrap, "1", CVAR_ARCHIVE | QVR_RULE)            // (chaincollide) a climber's rope or chain bends round the world's edge it meets between its top and him (a hole's rim, a ledge's lip: he swings round it); 0: straight from the top, through it (the world collision only for the rope below his hands)
QVR_CVAR(vr_rope_swing_drag, "0.15", CVAR_ARCHIVE | QVR_RULE)    // per second, of a climber's swing on a rope lost to the air (the rope's own damping is its rope_damping)
QVR_CVAR(vr_rope_pump, "300", CVAR_ARCHIVE | QVR_RULE)           // units/s/s the stick (or WASD) pushes a climber's swing on a rope its way (pumping it, rope to rope); 0: none
QVR_CVAR(vr_rope_swing_cap, "350", CVAR_ARCHIVE | QVR_RULE)      // units/s at the hands the pump builds a rope's swing to at most (a push, a jump onto it, can swing it faster)
QVR_CVAR(vr_rope_jump, "270", CVAR_ARCHIVE | QVR_RULE)          // units/s up a jump off a rope or chain adds to the rope's swing at the hands (jump while holding one; ropemove: a normal jump's, was 200); 0: a jump lets go only (the view's way: vr_rope_jump_push)
QVR_CVAR(vr_pole_jump,"270", CVAR_ARCHIVE | QVR_RULE)          // units/s up a jump off a climbable pole gives (ropes10: a normal jump's; ropes keep vr_rope_jump)
QVR_CVAR(vr_pole_jump_push, "200", CVAR_ARCHIVE | QVR_RULE)     // units/s level a jump off a pole pushes him away from it (under a level pole: the view's way across it)
QVR_CVAR(vr_rope_hand_grip, "2", CVAR_ARCHIVE | QVR_OWN)        // a hand on a climbable rope drawn gripping it (the rope through the fist, the knuckles outwards: the right hand's to the right, the left's to the left; vr_climb.cpp ropeTurn): 1 in flat-screen play only, 2 in VR too (ropes6); 0 as on a ledge (vr_climb_hand_pitch/yaw/roll), display only
QVR_CVAR(vr_rope_spawn_length, "256", CVAR_ARCHIVE | QVR_OWN)    // the toolgun's ropes (Spawn > Props > Ropes > Rope Settings): length (units)
QVR_CVAR(vr_rope_spawn_thickness, "1.5", CVAR_ARCHIVE | QVR_OWN) // ... thickness (units across)
QVR_CVAR(vr_rope_spawn_segments, "0", CVAR_ARCHIVE | QVR_OWN)    // ... pieces (0: one every 16 units)
QVR_CVAR(vr_rope_spawn_mass, "0", CVAR_ARCHIVE | QVR_OWN)        // ... mass (kg, the whole rope; 0: 5 a rope, 20 a chain)
QVR_CVAR(vr_rope_spawn_stiffness, "1", CVAR_ARCHIVE | QVR_OWN)   // ... stiffness (0.05-1: each pass's share of a stretched piece's pull back)
QVR_CVAR(vr_rope_spawn_damping, "0.5", CVAR_ARCHIVE | QVR_OWN)   // ... damping (per second, of its swing lost to the air)
QVR_CVAR(vr_rope_spawn_pinned, "0", CVAR_ARCHIVE | QVR_OWN)      // ... its bottom pinned where it first hangs (1) or free (0)
QVR_CVAR(vr_rope_spawn_span, "0", CVAR_ARCHIVE | QVR_OWN)        // ... (ropes7) 0: hung from the ceiling; else strung from 80 over the ghost to this many units ahead (the ghost's facing), its end pinned there (ropes8a: a pole too, taut: level or slanted)
QVR_CVAR(vr_rope_spawn_rise, "0", CVAR_ARCHIVE | QVR_OWN)        // ... a strung rope's end this many units higher (negative: lower) than its start
QVR_CVAR(vr_rope_spawn_slack, "0.02", CVAR_ARCHIVE | QVR_OWN)    // ... a strung rope's slack: its length over the straight line between its ends (0.02: 2% longer; a 256 span then sags about 26 under a climber)
QVR_CVAR(vr_rope_spawn_metal, "0", CVAR_ARCHIVE | QVR_OWN)       // ... a pole's look and sounds: 1 metal, 0 wood
QVR_CVAR(vr_rope_spawn_pole_thickness, "3", CVAR_ARCHIVE | QVR_OWN) // ... a pole's thickness (units across)
QVR_CVAR(vr_ladder_spawn_length, "128", CVAR_ARCHIVE | QVR_OWN)  // the toolgun's ladders (vr_ladders.cpp; Spawn > Props > Ropes > Settings > Ladder): length (units, the rails' height)
QVR_CVAR(vr_ladder_spawn_width, "24", CVAR_ARCHIVE | QVR_OWN)    // ... width (units between the rails: the rungs' length)
QVR_CVAR(vr_ladder_spawn_spacing, "20", CVAR_ARCHIVE | QVR_OWN)  // ... rung spacing (units from rung to rung; vrtutorial's 20)
QVR_CVAR(vr_ladder_spawn_rail, "3", CVAR_ARCHIVE | QVR_OWN)      // ... rail thickness (units across)
QVR_CVAR(vr_ladder_spawn_rung, "3", CVAR_ARCHIVE | QVR_OWN)      // ... rung thickness (units across)
QVR_CVAR(vr_ladder_spawn_metal, "0", CVAR_ARCHIVE | QVR_OWN)     // ... 1 metal, 0 wood (its look: the climbing poles')
QVR_CVAR(vr_rope_monkey_angle, "45", CVAR_ARCHIVE | QVR_RULE)    // (ropes7) degrees from straight up and down past which a rope pinned at both ends (or a pole) is traversed hanging under it, hand over hand along it (a monkey traverse), not climbed
QVR_CVAR(vr_grapple_rope_sim, "1", CVAR_ARCHIVE | QVR_RULE)         // the rope is a physical thing (vr_ropesim.cpp): it hangs, lies and wraps round the world and the props, never through them, and pulls along where it lies; 0: a straight line (drawn sagging)
QVR_CVAR(vr_grapple_trigger_release, "0", CVAR_ARCHIVE | QVR_RULE)  // the trigger let go: 0 nothing (the hook stays in: the detach button on the gun takes it off); 1 it comes straight back (as the reel-in button); 2 it comes loose on its rope (reel it in with B/Y)
QVR_CVAR(vr_grapple_shootable, "1", CVAR_ARCHIVE | QVR_RULE)        // shooting a hook that is in the world or a door (any weapon) takes it off
QVR_CVAR(vr_grapple_front_button, "1", CVAR_ARCHIVE | QVR_RULE)     // the grappling gun's front button (near the muzzle): the instant reel-in (the back one only detaches)
QVR_CVAR(vr_grapple_sag, "1", CVAR_ARCHIVE | QVR_RULE)              // a slack rope is drawn hanging (0: always straight)
QVR_CVAR(vr_grapple_debug, "0", CVAR_NONE)               // with developer 1: what the hook bites and each reel (mass, class, speeds); 2 also the rope four times a second; 3 every frame the rope holds you; 4 also every rope drawn, every frame (the client)
QVR_CVAR(vr_grapple_quick_time, "0.5", CVAR_ARCHIVE | QVR_RULE)     // seconds the front button's reel-in takes (the hook reeled in, speeding up then slowing down; a short rope quicker); 0: straight back at vr_grapple_quick_speed
QVR_CVAR(vr_weapondrop_particles, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_2h_throw_velocity_mult, "1.3", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_2h_handoff, "1", CVAR_ARCHIVE | QVR_PREF)                // letting go of a two-handed weapon leaves it in the other hand: a sword changes hands, a gun hangs from its foregrip
QVR_CVAR(vr_2h_grip_sound, "0.6", CVAR_ARCHIVE)      // the volume of the click as the other hand takes a weapon's foregrip (half as it lets go; vr_twohand.cpp gripFeedback; 0 none; the pulse stays)
QVR_CVAR(vr_headbutt, "1", CVAR_ARCHIVE | QVR_RULE)                 // lunge your head at something to headbutt it
QVR_CVAR(vr_headbutt_speed, "1.5", CVAR_ARCHIVE | QVR_RULE)           // m/s the head must lunge (roughly towards where it looks)
QVR_CVAR(vr_damage_to_enemies, "1", CVAR_ARCHIVE | QVR_RULE)        // damage the player deals to monsters
QVR_CVAR(vr_damage_to_player, "1", CVAR_ARCHIVE | QVR_RULE)         // damage monsters (and the world) deal to the player
QVR_CVAR(vr_damage_self, "1", CVAR_ARCHIVE | QVR_RULE)              // damage the player deals to themselves (rockets, grenades)
QVR_CVAR(vr_selfshot, "1", CVAR_ARCHIVE | QVR_RULE)                 // in a headset, your shots and missiles hit your own drawn body, arms and hands (vr_selfshot.qc; not the head)
QVR_CVAR(vr_selfshot_damage, "1", CVAR_ARCHIVE | QVR_RULE)          // the damage of a shot into your own body (times the weapon's; in place of vr_damage_self)
QVR_CVAR(vr_selfshot_debug, "0", CVAR_NONE)                     // prints each shot of yours that hits your own body (vr_selfshot.qc)
QVR_CVAR(vr_headshot_mult, "1.5", CVAR_ARCHIVE | QVR_RULE)          // positional damage: headshots,
QVR_CVAR(vr_limbshot_mult, "0.6", CVAR_ARCHIVE | QVR_RULE)         // arms (far from the body's middle),
QVR_CVAR(vr_legshot_mult, "0.6", CVAR_ARCHIVE | QVR_RULE)           // and legs
QVR_CVAR(vr_melee_push, "0.5", CVAR_ARCHIVE | QVR_RULE)               // how far your melee blows push what they hit (the living, standing; a ragdoll or a corpse: by mass, below)
QVR_CVAR(vr_melee_ragdoll_bounce, "0.2", CVAR_ARCHIVE | QVR_RULE)     // a blow on a ragdoll or a corpse (a weapon's, a hand's body meeting it; a blow's push): the restitution, 0 dead .. 1 elastic; it moves by the weapon's mass and the arm's behind it against its own (vr_box3d_weapon_arm_mass)
QVR_CVAR(vr_melee_ragdoll_most, "5", CVAR_ARCHIVE | QVR_RULE)         // m/s at most a blow gives the ragdoll's part it strikes (0: no cap)
QVR_CVAR(vr_melee_push_player, "0.6", CVAR_ARCHIVE | QVR_RULE)        // how far monsters' melee blows push you
QVR_CVAR(vr_melee_room_enemy, "0", CVAR_ARCHIVE | QVR_OWN)            // the melee practice room's panel (vr_meleeroom.cpp): the enemy its Spawn button makes (the armed humanoids' kind: 0 grunt, 1 enforcer, ...)
QVR_CVAR(vr_melee_room_weapon, "-1", CVAR_ARCHIVE | QVR_OWN)          // ... and the melee weapon it holds (an armed monster's "weapon" code; -1 its fists; made one that enemy may hold)
QVR_CVAR(vr_melee_room_random_enemy, "0", CVAR_ARCHIVE | QVR_OWN)     // ... 1: a random enemy each time
QVR_CVAR(vr_melee_room_random_weapon, "0", CVAR_ARCHIVE | QVR_OWN)    // ... 1: a random melee weapon of those that enemy may hold (its fists one of them)
QVR_CVAR(vr_parry_push_enemy, "0.55", CVAR_ARCHIVE | QVR_RULE)      // how far a parry pushes the attacker back
QVR_CVAR(vr_parry_push_player, "0.8", CVAR_ARCHIVE | QVR_RULE)        // and you
QVR_CVAR(vr_enemy_shove, "1", CVAR_ARCHIVE | QVR_RULE)              // grunts, enforcers and vores shove you away when you stand too close (QC vr_enemyshove.qc)
QVR_CVAR(vr_enemy_shove_range, "50", CVAR_ARCHIVE | QVR_RULE)       // how close (units between your middles, flat; touching is 32)
QVR_CVAR(vr_enemy_shove_delay, "0.5", CVAR_ARCHIVE | QVR_RULE)      // seconds that close before it shoves (not while it fires, is staggered or knocked away)
QVR_CVAR(vr_enemy_shove_cooldown, "1.5", CVAR_ARCHIVE | QVR_RULE)     // seconds from one shove to its next (parried or not)
QVR_CVAR(vr_enemy_shove_damage, "5", CVAR_ARCHIVE | QVR_RULE)       // a shove's damage (0: none, and it can't be parried)
QVR_CVAR(vr_enemy_shove_distance, "128", CVAR_ARCHIVE | QVR_RULE)    // how far it pushes you (units, a slide; not scaled by vr_push)
QVR_CVAR(vr_enemy_shove_vore, "1", CVAR_ARCHIVE | QVR_RULE)         // vores shove you too (a swing of their arms; their reach is 16 units longer: they are wider)
QVR_CVAR(vr_agrunt_shove, "1", CVAR_ARCHIVE | QVR_RULE)             // armed humanoids' shove: 1 the Shove pose (the pose keys; guns only; the default), 2 the Shove pose with every weapon and the fists (QC vr_armedgrunt_pose.qc VR_AGP_Shove)
// Holding enemies (vr_foegrab.cpp, QC vr_foegrab.qc; Combat > Holding Enemies): an empty hand that grips on a living
// monster's model holds on to that spot, slows it and drags it, until let go or pulled too far.
QVR_CVAR(vr_foegrab, "1", CVAR_ARCHIVE | QVR_RULE)                  // experimental: an empty hand can hold on to a living enemy
QVR_CVAR(vr_foegrab_leniency, "1", CVAR_ARCHIVE | QVR_RULE)       // cm: how far off its model the hand's skin may be and still take hold
QVR_CVAR(vr_foegrab_break, "20", CVAR_ARCHIVE | QVR_RULE)           // cm: the hand (tracked) this far from the spot it holds lets go
QVR_CVAR(vr_foegrab_slow, "0.8", CVAR_ARCHIVE | QVR_RULE)           // share of a fully held enemy's own movement taken off (times its hold)
QVR_CVAR(vr_foegrab_follow, "1", CVAR_ARCHIVE | QVR_RULE)           // share of the holding hands' own move (flat) the enemy follows, times its hold (a grunt comes along)
QVR_CVAR(vr_foegrab_drag, "20", CVAR_ARCHIVE | QVR_RULE)            // 1/s: how fast the hand pulls the spot it holds to it (times the hold)
QVR_CVAR(vr_foegrab_drag_onehand, "1", CVAR_ARCHIVE | QVR_RULE)     // where one hand alone (the other not on it) drags a standing enemy by (the follow and the pull above): 1 its torso and shoulders only (a hand on its legs is the one-hand leg pull's, on its head the head hold's, on a forearm or hand neither), 2 its head too
QVR_CVAR(vr_foegrab_by_mass, "0", CVAR_ARCHIVE | QVR_RULE)          // 1: the hold from the enemy's mass instead (full at _mass_light kg, none at _mass_heavy)
QVR_CVAR(vr_foegrab_shove, "0", CVAR_ARCHIVE | QVR_RULE)            // a held grunt's or enforcer's shove: 0 resisted (vr_foegrab_shove_resist), 1 pushes you fully and breaks your hold
QVR_CVAR(vr_foegrab_step_in, "1", CVAR_ARCHIVE | QVR_RULE)          // 1: while a hand holds an enemy your body and its body don't meet (step in, bring the other hand to its head); let go, overlapping, they are pushed gently apart (vr_bodycontact.cpp)
QVR_CVAR(vr_foegrab_step_in_depth, "8", CVAR_ARCHIVE | QVR_RULE)    // units (0..32): with step in, the player's own moves go at most this deep into the held enemy (past where their bodies would meet), then slide along it as a solid body; 0: no cap (he can walk right through it). Its moves and stepping back are free
// The two-hand throw (vr_foegrab.cpp throwCheck, QC vr_foegrab_throw.qc): both hands holding one enemy, turned over hard
// (the hands' turn about it, level axis, and their speed) knock it down that way, for sure, by its kind and health.
QVR_CVAR(vr_foegrab_throw, "1", CVAR_ARCHIVE | QVR_RULE)             // 1: the two-hand throw on
QVR_CVAR(vr_foegrab_throw_debug, "0", CVAR_NONE)          // 1: the judo throw's diagnostic over the held (or nearest) enemy: the hands' turn and speed against their thresholds, the turn's way, what stops it; each try printed (vr_foegrab.cpp grabDebugDraw)
QVR_CVAR(vr_foegrab_throw_away, "0", CVAR_ARCHIVE | QVR_RULE)        // 1: a throw straight away from you (within 45 degrees) counts too (0: that's a shove's)
QVR_CVAR(vr_foegrab_throw_by_mass, "0", CVAR_ARCHIVE | QVR_RULE)     // 0: by its monster group (vr_mgrp_<group>_throw); 1: by mass (_mass_always, _mass_hurt)
QVR_CVAR(vr_foegrab_throw_grunt_sound, "2", CVAR_ARCHIVE | QVR_OWN)  // which grunt (the mantle's list, vr_climb.cpp mantleGrunts): 0 the jump's, 1 a hard landing's, 2 the jump's deeper, 3 a hard landing's deeper, 4 a short pain grunt
QVR_CVAR(vr_foegrab_throw_hold, "1", CVAR_ARCHIVE | QVR_RULE)        // 1: after the throw the enemy's ragdoll stays in your hands, held softly (it still topples and falls; you steer and drag it; let go of the grips to drop or throw it); 0: thrown, let go
// The lift (vr_foegrab.cpp liftCheck, QC VR_FoeGrab_Lift): walked up close to a humanoid, both hands on it pull it up
// (instead of to a side: the judo throw): off its feet as a ragdoll, flailing, carried, thrown down; it breaks free.
QVR_CVAR(vr_foegrab_lift, "1", CVAR_ARCHIVE | QVR_RULE)               // 1: the lift on
QVR_CVAR(vr_foegrab_lift_debug, "0", CVAR_NONE)            // 1: the lift's diagnostic over the held (or nearest) humanoid: the hands' pull up and its angle against their thresholds, your reach, what stops it; each try printed (vr_foegrab.cpp grabDebugDraw)
QVR_CVAR(vr_foegrab_lift_speed, "1.2", CVAR_ARCHIVE | QVR_RULE)       // m/s: the hands' mean speed up (within 45 degrees of straight up) that lifts
QVR_CVAR(vr_foegrab_lift_reach, "48", CVAR_ARCHIVE | QVR_RULE)        // units: and you this near it (your middle to its, level; a grunt held at arm's length is about 36 off)
QVR_CVAR(vr_foegrab_lift_time, "3.5", CVAR_ARCHIVE | QVR_RULE)          // s: held up this long it breaks free (you're shoved back, it gets up)
QVR_CVAR(vr_foegrab_free_sound, "1", CVAR_ARCHIVE | QVR_OWN)         // 1: breaking free plays the shove sound
// Leg grabs (vr_foegrab.cpp legCheck; archive/ROUND22.md, "Leg grabs"): both hands holding a humanoid's legs (one leg with both,
// or one each), below the knees: pulled towards you, it topples (its feet slide to you, its body falls away: the leg
// sweep's fall); pulled up, it is lifted by the legs, head down (the lift's: carried, thrown, it breaks free).
QVR_CVAR(vr_foegrab_leggrab, "1", CVAR_ARCHIVE | QVR_RULE)            // 1: the leg pull and the leg lift on
QVR_CVAR(vr_foegrab_leggrab_debug, "0", CVAR_NONE)         // 1: the leg grabs' diagnostic over the held (or nearest) humanoid: the part each hand holds, the pull towards you and up against their thresholds, what stops it; each try printed (vr_foegrab.cpp grabDebugDraw)
QVR_CVAR(vr_foegrab_leggrab_thigh, "0", CVAR_ARCHIVE | QVR_RULE)      // a hand on a thigh (above the knee) counts this much (0: not a leg grab; 0.5: it counts, the speeds needed doubled)
QVR_CVAR(vr_foegrab_legpull_onehand, "1", CVAR_ARCHIVE | QVR_RULE)    // one hand alone on its leg (the other free, on a ledge, holding something else) pulls it out too, at Pull Speed times this (0: both hands only)
// Manhandling (vr_foegrab.cpp tryTake, QC VR_FoeGrab_Manhandle): a hand taking hold of a humanoid (the lift's classes)
// that is staggered (a shove, an unbalancing hit or throw, a stagger just recovered from) or weak knocks it down as a
// ragdoll held in that hand, as a lift's (it flails and breaks free after Lift Time). A staggering ragdoll a hand takes
// goes down (box3d grabRagdoll).
QVR_CVAR(vr_foegrab_manhandle_stagger, "1.5", CVAR_ARCHIVE | QVR_RULE) // s: staggered this recently it can be manhandled (0: never)
QVR_CVAR(vr_foegrab_manhandle_health, "0.25", CVAR_ARCHIVE | QVR_RULE) // at or under this share of its full health it can be manhandled (0: never)
// Limb grabs (vr_foegrab.cpp limbGrab; archive/ROUND28.md "grabragdoll"): a hand taking a humanoid of a group whose Limb
// Grab is on (grunts, enforcers, knights, death knights) by any limb makes it an active ragdoll held there.
QVR_CVAR(vr_foegrab_ragdoll, "1", CVAR_ARCHIVE | QVR_RULE) // 1: limb grabs on (0: the standing hold, its throw, lift and leg grabs)
QVR_CVAR(vr_foegrab_rip, "0", CVAR_ARCHIVE | QVR_RULE) // tearing a held enemy's arm, leg or head off (vr_foegrab_rip.cpp): 0 never (the default); 1 zombies always, the soldiers and knights with Quad Damage or Berserk (Monster Groups > Tear Limbs Off); 2 those always
QVR_CVAR(vr_foegrab_shoveoff, "1", CVAR_ARCHIVE | QVR_RULE) // 1: an enemy held by a limb and still standing shoves you off after vr_foegrab_raggrab_free s times its group's Break Free (a tell first; vr_foegrab.cpp shoveOffStep), one that is down stays held; 0: held by a limb it breaks free after that time, standing or down, with no shove to see
// A hold that slips (foelimbs s1; vr_box3d_ragparts.cpp syncRagdollGrabs): a hand holding an enemy's ragdoll (by a limb,
// thrown, lifted, dragged, its body) lets go once the drawn hand is visibly off the limb it holds.
QVR_CVAR(vr_foegrab_slip, "30", CVAR_ARCHIVE | QVR_RULE)        // cm: the hand this far from the point it holds for vr_foegrab_slip_time: it slips
QVR_CVAR(vr_foegrab_slip_far, "80", CVAR_ARCHIVE | QVR_RULE)    // cm: this far: it slips at once
QVR_CVAR(vr_foegrab_slip_time, "0.3", CVAR_ARCHIVE | QVR_RULE)  // s: the grace past vr_foegrab_slip (a sharp yank's limb comes back within it)
// Hurt enemies are easier to control (foelimbs s3; vr_foegrab.cpp limbResist): a limb grab's resistance (its group's
// Weight, Balance and Recover times it, its Break Free time divided by it) falls with its health and while it is in pain
// or staggered.
QVR_CVAR(vr_foegrab_control_hurt, "0.6", CVAR_ARCHIVE | QVR_RULE)       // the share of its resistance a limb-grabbed enemy has lost at no health (in proportion above: 0.3 of it at half health); 0: its health doesn't count
QVR_CVAR(vr_foegrab_control_pain, "0.5", CVAR_ARCHIVE | QVR_RULE)       // the share it has lost while in its pain animation or just staggered (times the health's); 0: its pain doesn't count
QVR_CVAR(vr_foegrab_control_pain_time, "0.75", CVAR_ARCHIVE | QVR_RULE) // s: that share fades away over this after its pain animation ends (after a stagger: from then)
// The neck snap (vr_foegrab.cpp neckCheck, ragdollNeckCheck; QC VR_FoeGrab_NeckSnap): both hands holding a humanoid's head
// (standing, staggering, knocked down, lifted: alive) twist it round: its neck snaps, it dies, its body limp in your hands.
QVR_CVAR(vr_foegrab_necksnap, "1", CVAR_ARCHIVE | QVR_RULE)           // 1: the neck snap on
QVR_CVAR(vr_foegrab_necksnap_angle, "75", CVAR_ARCHIVE | QVR_RULE)    // degrees: the hands' twist of the head (the hand line: the line between the palms, across its neck and relative to its head, against where it pointed up to vr_foegrab_necksnap_window ago; or both wrists rolling the same way) turned this far one way within the window: its neck snaps
QVR_CVAR(vr_foegrab_necksnap_window, "0.15", CVAR_ARCHIVE | QVR_RULE) // seconds (0.1-1): the hand line's window
QVR_CVAR(vr_foegrab_necksnap_margin, "0", CVAR_ARCHIVE | QVR_RULE)    // units: the head zone (the headshots') grown by this for the hands' holds
QVR_CVAR(vr_foegrab_necksnap_neck, "0", CVAR_ARCHIVE | QVR_RULE)      // units: its neck's length: holds this far below its head (the head sphere's bottom) are at its head too, within its neck's width (vr_foegrab.cpp HeadZone); lower or out at its shoulders they are the judo throw's and the lift's
QVR_CVAR(vr_foegrab_necksnap_debug, "0", CVAR_NONE)       // 1: the neck snap's diagnostic over the held (or nearest) humanoid: its head zone, where each hand holds, the hand line's twist against Twist Angle; each hold's largest turn printed (vr_foegrab.cpp neckDebugDraw)
QVR_CVAR(vr_foegrab_necksnap_loose, "1", CVAR_ARCHIVE | QVR_RULE)    // 1: a snapped neck's ragdoll joints (its head's up to its chest) go loose (box3d ragdollNeckSnapped): its head flops
QVR_CVAR(vr_foegrab_throw_grace, "0.75", CVAR_ARCHIVE | QVR_RULE)    // s: the thrown enemy's ragdoll passes through your hands (and your body: vr_box3d_throw_grace_body) this long; 0: they knock it as it goes
QVR_CVAR(vr_foegrab_debug, "0", CVAR_NONE)                      // 1: logs holds taken and let go (and why); 2: and each held frame
QVR_CVAR(vr_push, "0.6", CVAR_ARCHIVE | QVR_RULE)                    // knockback: all of it (the others scale this)
QVR_CVAR(vr_hit_push, "1", CVAR_ARCHIVE | QVR_RULE)                 // heavy weapon hits shove monsters
QVR_CVAR(vr_kill_push, "1", CVAR_ARCHIVE | QVR_RULE)                // killing blows throw the bodies
QVR_CVAR(vr_enemy_liquid_damage, "1", CVAR_ARCHIVE | QVR_RULE)      // monsters burn in slime/lava and drown underwater (QC vr_liquids.qc)
QVR_CVAR(vr_knockdown_wiggle, "1.5", CVAR_ARCHIVE | QVR_RULE) // physical struggling of living knockdowns; 0 disables (0.7 before config 89)
QVR_CVAR(vr_knockdown_wiggle_frequency, "1.5", CVAR_ARCHIVE | QVR_RULE) // struggling frequency, Hz (1.2 before config 89)
QVR_CVAR(vr_explosion_rumble, "1", CVAR_ARCHIVE | QVR_RULE)         // explosions near you rumble in your hands
QVR_CVAR(vr_heartbeat, "1", CVAR_ARCHIVE | QVR_RULE)                // a heartbeat in your hands when your health is low
QVR_CVAR(vr_deflect, "1", CVAR_ARCHIVE | QVR_RULE)                  // melee swings bat monsters' projectiles back
QVR_CVAR(vr_deflect_speed, "0.6", CVAR_ARCHIVE | QVR_RULE)          // a batting swing's speed (the weapon's far end), times vr_melee_speed (a blow's least is 1)
QVR_CVAR(vr_deflect_window, "0.2", CVAR_ARCHIVE | QVR_RULE)         // s a swing's path keeps batting (a swing a little early still bats)
QVR_CVAR(vr_deflect_swing, "1", CVAR_ARCHIVE | QVR_RULE)            // batting needs a swing as a blow does (the hand moving, from far enough, not wiggled): a turn of the wrist or a gun brought round bats nothing
QVR_CVAR(vr_grenade_catch, "2", CVAR_ARCHIVE | QVR_RULE)            // grenades as physics you can catch and throw back: 0 off (Quake's), 1 the ogres', 2 also your own (the default since round 21's misc fixes: config 41)
QVR_CVAR(vr_grenade_countdown, "1", CVAR_ARCHIVE | QVR_RULE)       // 1: a launcher's or a monster's grenade fizzes and ticks quicker and quicker to its blast, as a hand grenade does; 0: only one a hand has lit
QVR_CVAR(vr_grenade_fuse_regrab, "0", CVAR_ARCHIVE | QVR_RULE)      // 1: every catch sets the fuse again; 0: once a throw (the catch of the monster's throw)
QVR_CVAR(vr_grenade_return_full, "1", CVAR_ARCHIVE | QVR_RULE)     // a grenade you throw or bat back goes off as your grenade launcher's (120 damage, 160 units round), not its thrower's (an ogre's 40)
QVR_CVAR(vr_grenade_shoot, "1", CVAR_ARCHIVE | QVR_RULE)          // shots, blows and blasts set grenades off (live or a hand grenade's dud; the ogres', yours): the one who hit it gets the kills (QC vr_grenade.qc)
QVR_CVAR(vr_grenade_shoot_melee, "1", CVAR_ARCHIVE | QVR_RULE)   // melee blows meet grenades: a very strong one sets it off (vr_grenade_melee_*), any other bats it (one in flight of a monster's: a weapon bats, an empty hand catches)
QVR_CVAR(vr_handgrenade, "1", CVAR_ARCHIVE | QVR_RULE)             // hand grenades: an empty hand gripping at the grenade pouch (the small of the back) takes one while you have rockets
QVR_CVAR(vr_handgrenade_arm, "0", CVAR_ARCHIVE | QVR_PREF)         // 0: the trigger pulls the pin (let go of unarmed, it is a dud); 1: letting go arms it (the lever flies off)
QVR_CVAR(vr_ogre_aim_height, "1", CVAR_ARCHIVE | QVR_RULE)          // ogres (and zombies) lob at your height: a ballistic arc at their throw's speed (0: Quake's flat lob)
QVR_CVAR(vr_activestartpaknameidx, "0", CVAR_ARCHIVE)  // the hub's campaign lecterns: what its teleporter starts (0 Quake, 1 Scourge of Armagon, 2 Dissolution of Eternity: "start"; 3 Dimension of the Past, 4 Dimension of the Machine, 5 Dawn of the Machine: the selector, VR_CanChangeCampaignMap; 100 Arena Mode: VR_HUB_ARENA)
QVR_CVAR(vr_verbosebots, "0", CVAR_NONE)
QVR_CVAR(vr_bot_freeze, "0", CVAR_NONE)  // Debug: the bots stand still (FrikBot's BotAI: no keys, buttons or turning)
QVR_CVAR(vr_finger_grip_bias, "0.0", CVAR_ARCHIVE)
QVR_CVAR(vr_forcegrabbable_box_scale, "0.2", CVAR_ARCHIVE | QVR_RULE) // size of those ammo and health boxes
QVR_CVAR(vr_finger_auto_close_thumb, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_hand_fit, "1", CVAR_ARCHIVE)               // round 21: with the jointed hand, the fingers wrap what the hand holds (guns' grips, a foregrip, carried boxes, gibs, the flashlight), closing joint by joint onto its triangles (vr_grasp.cpp)
QVR_CVAR(vr_weapon_hotspot, "1", CVAR_NONE)            // the Weapon Offsets page's hotspot being edited (1..4)
QVR_CVAR(vr_weapon_holster, "1", CVAR_NONE)            // the Weapon Offsets page's kind of holster whose Holstered pose is edited (1 hips, 2 chest, 3 back)
QVR_CVAR(vr_weapon_holster_preview, "1", CVAR_ARCHIVE) // while a Holstered setting is chosen there, the page's weapon is drawn in both holsters of that kind
QVR_CVAR(vr_show_weapon_hotspots, "0", CVAR_NONE)      // marks the held weapons' hotspots, where the other hand may hold them (the edited one white)
QVR_CVAR(vr_show_controller, "0", CVAR_NONE)            // round 21, third pass: draws each controller as tracked (at the runtime's grip pose, before any offset), translucent, with its axes
QVR_CVAR(vr_show_controller_laser, "0", CVAR_NONE)      // and, for a held weapon, lasers: the controller's aim (white), the weapon's aim from the muzzle (red), its barrel (green)
// Align Sights to My Aim (vr_sightalign.cpp): the eye that looks along the sights (0 right, 1 left); each held gun's sight
// line and its rear (yellow) and front (cyan) points; how many times the aim is captured (3..5), averaged.
QVR_CVAR(vr_dominant_eye, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_show_sight_line, "0", CVAR_NONE)
// After the posing test: the Show Controller preview (a Quest 3 Touch Plus controller drawn at the runtime's grip pose)
// moved and turned to match the real controllers: centimetres along its drawn axes (x red: along the handle, y green:
// left, z blue: up), degrees (pitch up, yaw left, roll). The main hand's; the off hand's mirrors them (y, yaw and roll
// the other way) unless vr_show_controller_off_own is 1, then it takes its own.
QVR_CVAR(vr_show_controller_off_own, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_show_controller_off_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_show_controller_off_roll, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_pose_weapon_hand, "1", CVAR_NONE)           // the weapon posing mode (vr_posing.cpp): the hand that holds the floating weapon and poses it (1 main, 0 off: mirrored); the other poses its hotspots and confirms
QVR_CVAR(vr_pose_reset_offsets, "0", CVAR_NONE)         // and confirming a pose sets the tuning offsets to 0 (the weapon's Hand and Weapon Together and Hand Only; a hotspot's Held Hand)
QVR_CVAR(vr_hand_fit_thumb_wide, "1", CVAR_ARCHIVE)   // with it: a thumb in the In-the-Palm prop open at every usual turn (a hand grenade's side) opens wider, swung up to 60 degrees away from the index, and wraps round its outside instead of lying sunk in it (0: it lies along it, sunk in)
QVR_CVAR(vr_hand_fit_thumb_outside, "1", CVAR_ARCHIVE) // cm: a prop held In the Palm (a rock, a brick, a grenade) has the thumb round its outside, its base sunk into it as far as this, never tucked between the palm and it (0: as any held thing's)
QVR_CVAR(vr_model_collide, "2", CVAR_ARCHIVE)         // round 21: held weapons stop at the models' drawn triangles (drawn only: the game reads the tracked hands; vr_modelcollide.cpp): 0 off, 1 monsters (corpses, other players), 2 things on the ground too
QVR_CVAR(vr_model_collide_rest, "1", CVAR_ARCHIVE | QVR_RULE)    // a thing lying on a hand (held up by it: an open palm, a fist, a gun) never pushes that hand away (the physics keeps them apart); 0: it does, as other things
QVR_CVAR(vr_debug_model_collide, "0", CVAR_NONE)      // 1: print each hand's push while a model stops it; 2: and draw its rays (grey as tracked, green/red as drawn) and the push (yellow)
QVR_CVAR(vr_debug_hand_offset, "0", CVAR_NONE)       // 3: also each fast frame's strike-pass test (vr_melee_world_pass_*: the far part's box, the body found); 1: print each hand drawn away from where it is tracked (0.01 units or more), and by what: the walls, the weight's spring, the models, a prop in the other hand, the body; 2: every frame (tests)
QVR_CVAR(vr_test_give_wid, "-1", CVAR_NONE)           // impulse 149 (tests): that weapon id, loaded, in the main hand (any id: impulse 150 + id reaches 19)
QVR_CVAR(vr_test_give_variant, "0", CVAR_NONE)       // impulse 149 (tests, the Reload Studio): 1 AD's upgrade on it (the Widowmaker, the Plasma Gun), 2 Dwell's Rotary Shotgun
QVR_CVAR(vr_test_give_ad, "0", CVAR_NONE)            // impulse 149 (tests): 1 gives the AD soldiers' guns without AD's data too (their models made from the burst rifle's, as armed grunts hold them anywhere; flatfx_test.sh)
QVR_CVAR(vr_test_give_flags, "0", CVAR_NONE)         // impulse 149 (tests): the weapon flags it gives with (3072 with id 13: the dagger; flash_grab_test.py otherweapon)
QVR_CVAR(vr_test_spawn, "0", CVAR_NONE)               // impulse 241 (tests): what it puts ahead of you: 0..17 the firing range's dispenser monsters (0 grunt, 1 ogre, 2 zombie, 3 shambler, ...; 18 the Guardian, 19 the dragon, 20 the marksman ogre: tests only), 100 a health box, 101 a shells box, 102/103 an explosive box/a small one, 104 an explosive box that never blows up, 107-109 crates, 110 the rocks and bricks (a row of each), 111/112 a barrel upright/lying, 113 the silver key, 114 a long plank, 115 a brick (the leg sweep tests), 116 a super shotgun pickup (the map's, on the floor: mp_forcegrab), 120..124 the climbing tests' crates square to you (a large one, two large stacked, a large one on its side, a small one on a large one, a small one)
QVR_CVAR(vr_test_spawn_dist, "56", CVAR_NONE)         // and how far ahead (units)
QVR_CVAR(vr_test_spawn_facing, "0", CVAR_NONE)        // the test spawners' monsters (impulse 241 and 244, vr_physics_spawn): 0 as each did (241 and 244 facing you, vr_physics_spawn its own angle), 1 facing you, 2 facing away (trailer shots), 3 their own angle (a map's 0), 4 its left side to you, 5 its right side to you
QVR_CVAR(vr_test_pile_count, "500", CVAR_NONE)       // the props a pile of rocks, bricks or both has (vr_physics_bigpile without a count)
QVR_CVAR(vr_test_pile_crates, "80", CVAR_NONE)       // and the crates its Wall of Crates has (vr_physics_bigpile crates)
QVR_CVAR(vr_test_spawn_hold, "0", CVAR_NONE)          // 1: a box or a crate (vr_test_spawn 100..104, 107..109) put into the empty main hand (QC weapons.qc)
QVR_CVAR(vr_test_spawn_flags, "0", CVAR_NONE)         // a test monster's spawnflags (vr_test_spawn 0..20; QC buttons.qc): 2 a Rogue statue knight or hell knight, a multi-grenade ogre
QVR_CVAR(vr_probe_kinds, "1", CVAR_ARCHIVE)          // the kinds of monster that can appear later on a map (the firing range's dispensers, the training dummies' types, monsters waiting for a trigger) made ready as it loads: their models, sounds, limbs and compiled hull (QC vr_probe.qc; no 15-25 ms hitch at their first appearance); 0: at their first appearance
QVR_CVAR(vr_probe_test_spawn, "0", CVAR_NONE)     // ... and the debug spawner's monsters made ready as each map loads (QC vr_probe.qc: models, sounds, limbs, hull; no hitch at its first impulse 241): 1 vr_test_spawn's kind, 2 every kind (a longer load); 0 none (the firing range's dispensers, dummies and waiting monsters are always)
QVR_CVAR(vr_test_spawn_dead, "0", CVAR_NONE)          // 1: a monster killed at once (a corpse); 2: killed hard enough to gib (QC weapons.qc: 100 damage past its health)
QVR_CVAR(vr_test_spawn_yaw, "0", CVAR_NONE)           // 100..104: a box let loose (a physics prop), turned this many degrees about its upright (grappling hook tests: a turned box's empty corners)
QVR_CVAR(vr_test_spawn_tilt, "0", CVAR_NONE)          // ... and tipped this many degrees about the way you face, its lowest corner on the floor (it topples: sv_gravity 0 holds it so)
QVR_CVAR(vr_test_axe, "0", CVAR_NONE)               // impulse 209 (tests): an axe thrown ahead from the eyes: 0 blade first, 1 flat, 2 handle first, 3 spinning end over end; a hand's throw at random: 4 overhand, 5 sidearm, 6 sloppy, 8 upright, 9 knife-style, 10 spear-like, 11 flat, 12 handle first
QVR_CVAR(vr_test_axe_side, "0", CVAR_NONE)          // ... from this many units to your left
QVR_CVAR(vr_test_axe_loft, "1", CVAR_NONE)          // ... 4-12: aimed up to meet what is ahead level with your eyes
QVR_CVAR(vr_test_axe_what, "0", CVAR_NONE)          // ... 1: a gib, 2 an explosive box (never blowing up) thrown the same way instead (the spin in the air's tests)
QVR_CVAR(vr_test_axe_speed, "10", CVAR_NONE)        // ... at this many m/s
QVR_CVAR(vr_test_axe_damage, "1", CVAR_NONE)        // ... hurting what it hits (0: no damage, to see a monster bleed)
QVR_CVAR(vr_test_axe_weapon, "0", CVAR_NONE)        // ... this weapon (QC WID_*: 7 the super nailgun, 4 the shotgun) thrown instead of the axe (0: the axe)
QVR_CVAR(vr_test_axe_dist, "0", CVAR_NONE)          // ... you moved first to this many units from what is ahead of your eyes (0: where you are)
QVR_CVAR(vr_test_axe_up, "0", CVAR_NONE)            // ... at a target: this many units above its middle (15: a grunt's head; the decapitation tests)
QVR_CVAR(vr_test_axe_at, "0", CVAR_NONE)            // ... at the nearest live monster (1), door (2), loose prop (3) or wall button (4), from its side facing you, level with its middle
QVR_CVAR(vr_test_axe_host, "0", CVAR_NONE)          // impulse 208 (tests), once: the props axes are stuck in pushed (1) or broken (2) first (vr_axestick.qc)
QVR_CVAR(vr_test_weaponinst, "0", CVAR_NONE)          // impulse 120 (tests): the weapons moved by the game's own functions (QC vr_weaponinst_test.qc): 0 list what has which weapon (id, magazine), 1 holster the main hand's, 2 draw it, 3 drop the main hand's, 4 take the nearest lying, 5 hand off to the off hand, 6 take back, 7 switch hands, 8 back, 9 drop the off hand's
QVR_CVAR(vr_test_weaponinst_slot, "0", CVAR_NONE)     // ... the holster (QC QVR_HS_*: 3-6 shoulders and hips, 8-9 upper; 0 the right hip)
QVR_CVAR(vr_test_held_destroy, "0", CVAR_NONE)       // impulse 252 (tests): its gib or head can be destroyed, as a real one (VR_Gib_MakeDestroyable; gib_2h_throw_test.sh)
QVR_CVAR(vr_test_held_pick, "-1", CVAR_NONE)          // impulse 252 (tests): which gib or head (0 gib1, 1 h_player, 2 gib2, 3 gib3, 4-8 heads; 9 the nearest rock, 10 a hand grenade, 11 the nearest shells box, 12 the nearest brick, 13 the nearest crate or barrel, 14 the nearest bayonet); -1 each gib in turn (gib_2h_throw_test.sh MODELS)
QVR_CVAR(vr_test_held_hand, "0", CVAR_NONE)          // impulse 252 (tests): the hand it fills: 0 the off hand, 1 the main hand (reload_test.sh: a prop in the main hand hitting the super shotgun's barrels)
QVR_CVAR(vr_test_fling_speed, "12", CVAR_NONE)        // impulse 232 (tests): the prop nearest you sent at the nearest monster at this many m/s (VR_Test_Fling)
QVR_CVAR(vr_test_fling_at, "0", CVAR_NONE)            // and at: 0 the nearest monster, 1 you (from ahead)
QVR_CVAR(vr_test_fling_away, "0", CVAR_NONE)          // 1: from inside the edge of its box, away from it (a prop batted away, still in your box)
QVR_CVAR(vr_test_projectile, "0", CVAR_NONE)          // impulse 246 (tests): the projectile fired at you: 0 a knight's spike, 1 a laser, 2 a scrag's spit, 3 a vore's ball, 4 an ogre's grenade, 5 a zombie's flesh (6: impulse 240's ogre throws a multi-grenade)
QVR_CVAR(vr_test_walltorch_shot, "-1", CVAR_NONE)      // Debug > Tests: the wall torch nearest you, shot off its wall: 10 a shotgun pellet, 1 a nail, 0 a rocket, 2 a grenade, 3 a super nail, 4 a laser, 20 the loose prop nearest you sent at it at vr_test_fling_speed m/s; -1 nothing (it sets itself back)
QVR_CVAR(vr_test_grenade_shot, "10", CVAR_NONE)       // impulse 210 (tests): what shoots the nearest grenade from your eyes (vr_physics_fire's kinds: 10 a shotgun pellet, 1 a nail, 0 a rocket, 4 a laser)
QVR_CVAR(vr_test_grenade_dist, "256", CVAR_NONE)      // impulse 211 (tests): units ahead a dud hand grenade is put on the floor
QVR_CVAR(vr_test_grenade_height, "0", CVAR_NONE)      // ... and this many units over the floor (in the air: it falls; at hand height, to punch or swing at)
QVR_CVAR(vr_test_grenade_yours, "1", CVAR_NONE)       // ... yours (1: your blows pass it, as your own grenades), or nobody's (0: as an enemy's lying about, your blows meet it)
QVR_CVAR(vr_test_throw_up_body, "0", CVAR_NONE)      // impulse 222 (tests): 1: let go at your chest, inside your box (a gentle release at the body), not over your head
QVR_CVAR(vr_test_drop_height, "256", CVAR_NONE)       // vr_knockdown_test 59 (tests): you put this many units over the nearest standing monster's top (Landing Crush); 60/61: your feet this many over a ragdoll's feet, over its head/shin
QVR_CVAR(vr_test_throw_up_speed, "10", CVAR_NONE)    // impulse 222 (tests): the loose prop nearest you thrown straight up as yours from over your head at this many m/s
QVR_CVAR(vr_test_projectile_side, "0", CVAR_NONE)     // and from how many degrees to your left of ahead
QVR_CVAR(vr_hand_collide_fingers, "1", CVAR_ARCHIVE | QVR_RULE)  // with it: the free hand's fingers react to the other hand's weapon: they rest on it or bend out of it (0: only the hand is pushed, by its fingertips too)
QVR_CVAR(vr_hand_collide_props_keep_out, "1", CVAR_ARCHIVE | QVR_RULE) // with it: a free hand pushed into the prop the other hand holds alone never sinks in: past the push it is drawn resting on the surface however deep, and its grab of that prop (taking it in both hands) takes it there, outside, not where the real hand is in it (archive/ROUND22.md, "The free hand out of a held prop"); melee and throws are the real hand's (0: it sinks in past vr_hand_collide, as a weapon)
QVR_CVAR(vr_hand_over_ledge, "1", CVAR_ARCHIVE | QVR_RULE) // with it: a hand the straight line from the chest would stop at a ledge's front still reaches onto the ledge when the way up from the chest and across to the hand is clear (an arm goes over the lip; btnhand7, e1m1's secret alcove); 0: the straight line only, as before
QVR_CVAR(vr_body_collide, "1", CVAR_ARCHIVE)         // round 21: the drawn hands and held weapons stop at each other, the other arm, the wrist gadget and the body (drawn only: the game reads the tracked hands; vr_selfcollide.cpp); 0 off
QVR_CVAR(vr_body_collide_pass, "0.7", CVAR_ARCHIVE)  // pushed this share of the way through what stops it (the whole hand or weapon), it lets go and passes through (1: only once all the way through; held out at most this times 15 cm)
QVR_CVAR(vr_body_collide_elbows, "1", CVAR_ARCHIVE)  // with it: the elbows swing out of the torso rather than through it (the arm's IK)
QVR_CVAR(vr_debug_body_collide, "0", CVAR_NONE)      // 1: print each hand's drawn offset and its contacts every frame one is on; 2: and draw the proxies (capsules) and the contacts' pushes
QVR_CVAR(vr_debug_grasp, "0", CVAR_NONE)               // print each grasp solve (1), and each finger's stops (2)
QVR_CVAR(vr_debug_grasp_trace, "0", CVAR_NONE)         // write the drawn hand's joints every frame to grasp_trace.txt in the game folder: 1 the main hand, 2 the off hand, 3 both
QVR_CVAR(vr_jobs_threads, "0", CVAR_NONE)             // the game's thread pool (vr_jobs.hpp): its workers (0: the hardware's threads less one, at most 31); changed, the pool is made again
// zancleup: how long (microseconds) a pool worker that ran out of jobs keeps polling for the next before it sleeps (at
// most 2 at once: Zancle's ThreadPool::setWorkerSpin): a sooner start for the next parallelFor of a frame, at the cost of
// a busy core meanwhile; 0: they sleep at once (as before Zancle #58). Off on Quest standalone (power; untested there).
#ifdef __ANDROID__
#define QVR_JOBS_SPIN_DEFAULT "0"
#else
#define QVR_JOBS_SPIN_DEFAULT "50"
#endif
QVR_CVAR(vr_jobs_spin, QVR_JOBS_SPIN_DEFAULT, CVAR_NONE)
QVR_CVAR(vr_jobs_parallel, "1", CVAR_NONE)          // parallelFor (the grasp solve, the liquids' volume, the occlusion bakes) split between the pool's threads; 0: the calling thread runs every chunk (the single-threaded reference: the same results)
// Reloading (docs/vr-port/RELOAD.md): 0 off (the guns fire from the reserve); 1 a gun held at any holster reloads, 2 at
// the hip holsters (manual-simple); 3 manual-immersive (shipped; vr_cfg_version 97 gives it to configs with the old default
// 2): the guns that load by hand (the shotgun so far) take rounds from the ammo pouch on the front of the belt, held in the
// other hand and pushed into the gun's loading port; the others reload at the hip holsters, as 2. Bots never reload.
QVR_CVAR(vr_reload_mode, "3", CVAR_ARCHIVE | QVR_RULE)
// Per-weapon reload overrides (Advanced Settings > Weapons > Reloading > Per-Weapon Reload Overrides): the reloading mode of
// one gun, in vr_reload_mode's values (0 off, 1 all holsters, 2 hip holsters, 3 immersive); -1 (the default) follows
// vr_reload_mode. Per gun: vr_reload_mode_<shot|sshot|nail|snail|gl|prox|rl|light> (QC VR_Reload_ModeOf; the server's
// STAT_QVR_RELOADMODE is the highest of the global and these, so the clients draw the pouch and magazines if any gun needs them).
QVR_CVAR(vr_reload_mode_shot, "-1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_reload_mode_sshot, "-1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_reload_mode_nail, "-1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_reload_mode_snail, "-1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_reload_mode_gl, "-1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_reload_mode_prox, "-1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_reload_mode_rl, "-1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_reload_mode_light, "-1", CVAR_ARCHIVE | QVR_RULE)
QVR_CVAR(vr_reload_mode_widow, "-1", CVAR_ARCHIVE | QVR_RULE)    // AD support: the Widowmaker's (the super shotgun with AD's upgrade)
QVR_CVAR(vr_reload_mode_adplasma, "-1", CVAR_ARCHIVE | QVR_RULE) // AD support: the Plasma Gun's (the thunderbolt with AD's upgrade)
QVR_CVAR(vr_reload_mode_npistol, "-1", CVAR_ARCHIVE | QVR_RULE)  // the nail pistol's
QVR_CVAR(vr_reload_mode_revolver, "-1", CVAR_ARCHIVE | QVR_RULE) // the heavy revolver's
// The ammo pouch (vr_reload_mode 3; QC vr_reload.qc, vr_view.cpp setupAmmoPouch): on the front of the belt between the
// hip holsters. X forward, units: with the body drawn, the default (0) is on the belly and X moves it from there; Y to
// the right; Z up (times the height calibration, as the holsters'). Reach: units a hand must be within to be at it (the
// holsters' competition: the one a hand is most within). Pitch, Yaw, Roll: degrees, its top away from the body, about
// where the hand reaches for it; Size: times the model's.
QVR_CVAR(vr_ammo_pouch_x, "3", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_armor_x, "1.25", CVAR_ARCHIVE) // (his, 2026-11-16) units the pouch moves further forward while the armour's plates show on your body (they can pass through it); 0 off
QVR_CVAR(vr_ammo_pouch_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_z, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_thresh, "5", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_pitch, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_yaw, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_roll, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_scale, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_show, "1", CVAR_ARCHIVE)        // draw it (0: it works unseen)
// The ammo pouch's counter: how many of what it gives are left, on a small screen (the guns' ammo screens' look), off the
// pouch: X out of the body, Y to the right, Z up (units, times its Size); its turn off facing the eyes looking down at it.
QVR_CVAR(vr_ammo_pouch_counter, "0", CVAR_ARCHIVE)
// What the ammo pouch holds (vr_view.cpp setupAmmoPouchItems; archive/ROUND22.md, "Ammo pouch contents"): the rounds' own held
// models at their held sizes, a shell each up to vr_ammo_pouch_shells_max (1..20, a loose pile), a magazine each (a
// nailgun's 24 nails, the super nailgun's or the thunderbolt's 36, part-filled counting) up to vr_ammo_pouch_mags_max
// (1..6, two rows of three; QC vr_reload.qc VR_Reload_PouchMagCount reads it too), up to 5 rockets or grenades. Wobble:
// how much they sway and jostle as the pouch moves (0 still, 1 as shipped, up to 3). Wobble Test (Debug): the pouch
// shaken as if walking, headless or standing still.
QVR_CVAR(vr_ammo_pouch_shells_max, "20", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_pouch_mags_max, "6", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_ammo_pouch_wobble_test, "0", CVAR_NONE)
QVR_CVAR(vr_ammo_pouch_wobble_each, "1", CVAR_ARCHIVE)      // each round on its own spring (its own frequency, damping, drive; lying ones tilt too), kept clear of the others; 0: one spring for all, as one block
QVR_CVAR(vr_ammo_pouch_leg_follow, "0.15", CVAR_ARCHIVE) // it rides both thighs' animation (full body: walking), as the hip holsters do (vr_holster_leg_follow): 0 fixed on the belt, 1 all the way
// Immersive reloading's rules (QC vr_reload.qc; Weapons > Reloading).
QVR_CVAR(vr_reload_shell_pairs, "1", CVAR_ARCHIVE)     // 1: the pouch gives two shells taped together (both go in at once; one if one fits); a single one when only one is left or the gun in the other hand has one place left (1.1: the default)
// The cell cords (vr_cellcord.cpp; QC vr_reload.qc VR_Reload_Corded; Weapons > Reloading > Cell Cords): a weapon that
// draws cells held, a coiled cord (the flashlight's Coiled) from its bottom into a cell standing in the ammo pouch (the
// pouch then gives and shows cells); no cells left, it falls loose off the gun, and plugs back in when there are some.
QVR_CVAR(vr_cellcord_laser, "1", CVAR_ARCHIVE | QVR_PREF)         // the laser cannon's (Hipnotic)
QVR_CVAR(vr_cellcord_hammer, "0", CVAR_ARCHIVE | QVR_PREF)        // Mjolnir's (Hipnotic)
QVR_CVAR(vr_cellcord_superaxe, "0", CVAR_ARCHIVE | QVR_PREF)      // the Super Axe's (MG3)
QVR_CVAR(vr_cellcord_lance, "1", CVAR_ARCHIVE | QVR_PREF)         // Dwell's Crystal Lance's (vr_dw_lance_pole: no magazine, from the butt of its pole; dwellweap2)
// Magnetic holsters (QC vr_magholster.qc, vr_magholster.cpp; Immersion > Magnetic Holsters; archive/ROUND22.md, "Magnetic
// holsters"), as RE4VR's: a hand at a holster with a weapon in it presses the bind button, and the weapon is bound to
// that holster (pressed again: unbound). Thrown or dropped, it flies back into it on its own once it has been out of the
// hands that long or is that far from the holster, through walls; a hand closing on it on the way takes it.
QVR_CVAR(vr_magholster, "1", CVAR_ARCHIVE | QVR_RULE)       // 0: off (bindings kept, nothing comes back, no chains)
QVR_CVAR(vr_magholster_button, "0", CVAR_ARCHIVE)           // the bind button: 0 either stick's click, 1 the off hand's stick, 2 the main hand's stick, 3 the lower face button (A, X) of the hand at the holster
QVR_CVAR(vr_magholster_gear_return_range, "2", CVAR_ARCHIVE | QVR_OWN) // belt lamp and lighter, relative to their pickup zones
QVR_CVAR(vr_magholster_return_time, "3", CVAR_ARCHIVE)      // seconds out of the hands before it comes back (0: never by time)
QVR_CVAR(vr_magholster_return_distance, "4", CVAR_ARCHIVE)  // metres from its holster before it comes back (0: never by distance)
QVR_CVAR(vr_magholster_flight_time, "0.4", CVAR_ARCHIVE)    // seconds its flight back takes
QVR_CVAR(vr_magholster_land_time, "1", CVAR_ARCHIVE)        // seconds a thrown or dropped weapon must lie still on the ground (or stuck in a wall) before either return may bring it back: a throw is let finish, never called back mid-air (0: off, it may turn back in the air)
QVR_CVAR(vr_magholster_style, "1", CVAR_ARCHIVE)          // the chain shown: 0 a lanyard (a short chain hanging off the bound weapon, a stub of it at the empty holster), 1 a tether (from the holster to the weapon whenever it is out of it, held too, however far: past vr_magholster_chain_lod along it a plain line), 2 both, 3 none
QVR_CVAR(vr_magholster_chain_size, "0.6", CVAR_ARCHIVE)     // its links' size, times the flashlight chain's (1.6 cm links of 4 mm bar)
QVR_CVAR(vr_magholster_chain_alpha, "1", CVAR_ARCHIVE)      // its opacity (below 1: see-through)
QVR_CVAR(vr_magholster_chain_lod, "5", CVAR_ARCHIVE)        // metres along the tether from the holster drawn as links; on from there to the weapon a plain thin line along the same curve (cheap; 0: all a line)
// The tether as a chain of points lying on and wrapping round the world (2026-10-17: "goes through the floor and walls
// too easily"): the grappling hook rope's steps (vr_verlet.cpp), client-side only; its links drawn along it.
QVR_CVAR(vr_magholster_chain_spacing, "0.25", CVAR_ARCHIVE) // metres between its points (finer: truer on edges and the floor, more work; a long tether's farther apart: vr_magholster_chain_points at most)
QVR_CVAR(vr_magholster_chain_points, "40", CVAR_ARCHIVE)    // the most pieces it has (4 .. 256)
QVR_CVAR(vr_magholster_chain_iterations, "12", CVAR_ARCHIVE) // passes a frame holding its pieces to their length (more: less stretch, more work; 1 .. 64)
QVR_CVAR(vr_magholster_chain_limit, "0.1", CVAR_ARCHIVE)    // each piece kept within this share of its length, however fast the hand moves (0: off; 0.01 .. 0.9)
QVR_CVAR(vr_magholster_chain_stiffness, "1", CVAR_ARCHIVE)  // the share of a piece's stretch each pass takes out (0.05 .. 1; lower: stretchier, softer)
QVR_CVAR(vr_magholster_chain_collide, "1", CVAR_ARCHIVE)    // 1: its points and pieces kept out of the world (traced); 0: through it (cheaper)
QVR_CVAR(vr_magholster_chain_radius, "0.75", CVAR_ARCHIVE)  // units its points keep off what they lie on
QVR_CVAR(vr_magholster_chain_drag, "2", CVAR_ARCHIVE)       // a second: its speed lost to the air (it settles from a swing)
QVR_CVAR(vr_magholster_chain_slide, "0.6", CVAR_ARCHIVE)    // the share of its speed along a surface a point keeps where it touches it (lower: rougher floor)
QVR_CVAR(vr_magholster_chain_carry, "1", CVAR_ARCHIVE)      // the share of your movement that carries the chain along near the holster (none of it at the weapon; 0: it is only pulled)
QVR_CVAR(vr_magholster_chain_sway, "0.1", CVAR_ARCHIVE)     // the share of the stick's walk and turn (artificial movement) the chain lags behind and swings from (0: carried along whole, still to you; 1: as before, all of it)
QVR_CVAR(vr_magholster_chain_log, "0", CVAR_NONE)         // 1: prints each chain's state every frame (magchain: its springs' worst stretch from relaxed, its nodes' most movement and jerk off its anchor, mm; tests)
// The chains' end at the holster (2026-10-17: "still a little off"), units in the body's frame: forward, outwards (the
// left holsters' to the left), up; every holster's (_x/_y/_z), plus each kind's own.
QVR_CVAR(vr_magholster_chain_x, "-2", CVAR_ARCHIVE)
QVR_CVAR(vr_magholster_chain_y, "-0.75", CVAR_ARCHIVE)
QVR_CVAR(vr_magholster_chain_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_magholster_chain_hip_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_magholster_chain_hip_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_magholster_chain_hip_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_magholster_chain_upper_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_magholster_chain_upper_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_magholster_chain_upper_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_magholster_chain_shoulder_x, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_magholster_chain_shoulder_y, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_magholster_chain_shoulder_z, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_magholster_zip_volume, "0.5", CVAR_ARCHIVE)     // a bound weapon flying home: the reel's zip as it winds the chain back in (0 none)
QVR_CVAR(vr_magholster_draw_volume, "0.5", CVAR_ARCHIVE)    // a bound weapon drawn from its holster: the chain paid out, over the holster's own sound (0 none)
// Magazines (phase 2: the nailgun, the super nailgun, the thunderbolt; vr_reload.qc).
QVR_CVAR(vr_reload_bump_speed, "3", CVAR_ARCHIVE)      // m/s a hit on a seated magazine must come at to knock it out (a fist, a held prop or magazine, the other gun: the bump reload's first step)
QVR_CVAR(vr_reload_reinsert_clearance, "1.5", CVAR_ARCHIVE) // units past the insertion reach a just-ejected or bumping magazine must withdraw before reseating; hysteresis (0: just outside)
QVR_CVAR(vr_reload_reinsert_time, "0.25", CVAR_ARCHIVE) // or seconds after it came out (or knocked one out) a held magazine may reseat though kept close (0: by the clearance only)
QVR_CVAR(vr_reload_mag_release, "1", CVAR_ARCHIVE)     // 1: a held magazine leaves the hand as it seats, pulling it out again needs a fresh grip; 0: the hand still gripping holds it on (pulls it out again at once)
QVR_CVAR(vr_weapon_load_grace, "0.75", CVAR_ARCHIVE)   // seconds after loading a save the restored held weapons ignore an unpressed grip (0: no grace)
QVR_CVAR(vr_reload_hit_reach, "2", CVAR_ARCHIVE)       // units from a seated magazine (its box, anywhere on it) a hit counts within (the fist, a held prop, the other gun's line)
QVR_CVAR(vr_reload_pull_reach, "2", CVAR_ARCHIVE | QVR_RULE)      // units off the attached magazine's box within which a gripping hand holds it (0: on it)
QVR_CVAR(vr_reload_mag_collide, "1", CVAR_ARCHIVE)     // a seated magazine is solid as the gun is: props and the other hand, empty or holding something, are kept off it, as is the other gun (0: they pass through it)
QVR_CVAR(vr_reload_battery_sparks, "14", CVAR_ARCHIVE)  // sparks a thunderbolt cell throws as it is seated or taken out (0: none)
QVR_CVAR(vr_reload_battery_smoke_time, "7", CVAR_ARCHIVE) // seconds a spent thunderbolt cell (and a spent lava nails magazine) smokes, taken out empty (held or lying about; 0: never)
// The super shotgun broken open (phase 2b; vr_reload.qc; vr_view.cpp draws it open: make_ssg_open.py's parts).
QVR_CVAR(vr_reload_insert_time, "0.13", CVAR_ARCHIVE) // seconds a shell (the super shotgun's pair) let go of at a gun's load point is drawn sliding into it (vr_collectfx.cpp; 0: gone at once). Loaded at once all the same
QVR_CVAR(vr_reload_ssg_break, "1", CVAR_ARCHIVE | QVR_PREF)       // with Immersive: its spent shells stay in; broken open (the ways below) it throws them out and loads by hand (0: the flick reloads it as before)
QVR_CVAR(vr_reload_ssg_open_angle, "45", CVAR_ARCHIVE | QVR_RULE) // degrees its barrels drop about the hinge, open (server rule: the load point goes with them)
QVR_CVAR(vr_ssg_fire_anim_speed, "1.75", CVAR_ARCHIVE) // the super shotgun's firing animation speed (1: id's 0.6 s; 1.75: 0.34 s): it breaks open only once it is over (QC player.qc player_shot_pace)
// How it opens (each its own switch; opening throws every shell out, spent and live) and closes.
QVR_CVAR(vr_reload_ssg_open_flick, "0", CVAR_ARCHIVE | QVR_PREF)  // open by the flick (the old flick reload's gesture)
QVR_CVAR(vr_reload_ssg_pry, "1", CVAR_ARCHIVE | QVR_PREF)         // open by the pry: both hands on it (the two-handed hold), the front one pushing the barrels down against the back one
QVR_CVAR(vr_reload_ssg_open_hit, "1", CVAR_ARCHIVE | QVR_PREF)    // open by a hit from above on the front of its barrels (a fist, a held prop, the other gun)
QVR_CVAR(vr_reload_ssg_open_button, "1", CVAR_ARCHIVE | QVR_PREF) // open by its controller's B/Y
QVR_CVAR(vr_reload_ssg_close_flick, "1", CVAR_ARCHIVE | QVR_PREF) // close by the flick
QVR_CVAR(vr_reload_ssg_close_pry, "1", CVAR_ARCHIVE | QVR_PREF)   // close by lifting the barrels back with both hands on it (the reverse pry)
QVR_CVAR(vr_reload_ssg_close_hit, "1", CVAR_ARCHIVE | QVR_PREF)   // close by a hit from below on the front of its open barrels
QVR_CVAR(vr_reload_ssg_close_auto, "0", CVAR_ARCHIVE | QVR_PREF)  // close by itself once both chambers are loaded
QVR_CVAR(vr_reload_ssg_close_button, "0", CVAR_ARCHIVE | QVR_PREF) // close by its controller's B/Y too (accessibility: opened and closed with a button, no gesture; a press within 0.35 s of the last toggle does nothing)
// Their thresholds.
QVR_CVAR(vr_reload_ssg_flick_open_speed, "650", CVAR_ARCHIVE)  // degrees a second the wrist must turn to flick it open (the classic flick reload: vr_spinreload_x_angular_threshold)
QVR_CVAR(vr_reload_ssg_flick_close_speed, "400", CVAR_ARCHIVE) // and to flick it shut
QVR_CVAR(vr_reload_ssg_close_flick_loaded, "1.15", CVAR_ARCHIVE) // leniency of the flick shut while both barrels hold shells: Flick Close Speed divided by it (1: as empty; the author: a loaded one a tiny bit easier to flick shut than one still to load)
QVR_CVAR(vr_reload_ssg_pry_angle, "60", CVAR_ARCHIVE)  // degrees the front hand must go down from the back hand's aim (or the stock up), from its least since they took hold
QVR_CVAR(vr_reload_ssg_pry_speed, "250", CVAR_ARCHIVE) // degrees a second it must be moving at (a steady two-handed aim never pries)
QVR_CVAR(vr_reload_ssg_lift_angle, "60", CVAR_ARCHIVE) // degrees the front hand must come back up from its most (the barrels lifted shut)
QVR_CVAR(vr_reload_ssg_lift_hold, "0", CVAR_ARCHIVE) // seconds it must stay lifted that far (a jolt doesn't shut it)
QVR_CVAR(vr_reload_ssg_hit_after_load, "0.13", CVAR_ARCHIVE) // seconds after a shell goes into it before a hit opens or shuts it (the loading hand drawing back; was 0.6: the author's note of 2026-10-08, a long wait after loading); about vr_reload_insert_time
QVR_CVAR(vr_reload_eject_button, "1", CVAR_ARCHIVE)    // the gun's controller's B/Y lets its magazine drop (0: off; weapon cycling keeps the button then)
// Each gun's load point (vr_reload_port_<gun>_x/y/z/radius), its magazine's reference point (vr_reload_mag_<gun>_*), its
// well (vr_reload_well_<gun>_*) and the other hand on its magazine (vr_reload_hold_<gun>_*): weapon values now
// (quakevr/data/weapons.txt's reload_* keys, by these names: vr_weaponvalues.inc).
// Loose rounds (lying, dropped, thrown) load by contact (QC vr_reload.qc VR_Reload_LooseFrame): one within a held gun's
// load point lying the way it goes in (within vr_reload_contact_angle degrees: a shell's open end along the shotgun's
// tube or the super shotgun's open barrels, a magazine's feed end up its well) goes in, as a held one does but within
// vr_reload_contact_leniency cm more (the gun's hull covers its port or well: the shotgun's 4 cm, the thunderbolt's 6);
// one that fits passes through the gun's collision within that leniency more again, to reach it.
QVR_CVAR(vr_reload_contact, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_reload_contact_leniency, "6", CVAR_ARCHIVE)
// A magazine just out of its gun (B/Y, knocked out; the super shotgun's live shells thrown out) goes back in by contact
// only once it has left the load points of both hands' guns and this many seconds have passed (the author's note
// vrfiringrange_2026-10-09_12-33-54: one ejected from the off hand's nailgun went straight back in, the main hand's gun
// having called it gone).
QVR_CVAR(vr_reload_eject_cooldown, "0.35", CVAR_ARCHIVE)
// The launchers loaded at the muzzle (QC vr_reload.qc, "Front-loaded launchers"; the author's note
// vrfiringrange_2026-10-07_22-18-57): with Immersive, the grenade, proximity and rocket launchers take a round from the
// ammo pouch (a rocket, a grenade, a proximity grenade; the multi-rocket or multi-grenade in their other ammo mode) put
// butt first into the muzzle (a proximity grenade any way round), held or loose (thrown, or the launcher brought to one
// lying about), a round at a time up to their magazine; 0: they reload at the hip holsters as before. A rocket or a
// grenade goes in lying within vr_reload_front_angle degrees of the barrel, its nose out of the muzzle.
QVR_CVAR(vr_reload_front, "1", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_reload_front_angle, "40.5", CVAR_ARCHIVE)
// Pouch reloading (QC vr_reload.qc VR_Reload_PouchFrame; the author's request 2026-10-13: dual-wielded super shotguns with
// no free hand to fetch shells): a gun brought to the ammo pouch by its load point takes its rounds from it, out of the
// reserve as a hand would: the super shotgun broken open fills its empty chambers (its open breech within
// vr_reload_pouch_sshot_contact cm of the rounds standing in the pouch, at any angle under vr_reload_pouch_sshot_angle
// 180), the shotgun a shell per touch (its port's opening facing down into the pouch, within vr_reload_pouch_angle
// degrees), the nailgun, super nailgun and thunderbolt a fresh magazine with their well empty (the well along the
// magazines standing in it, within that angle); within vr_reload_pouch_contact cm of the rounds. The next touch counts once
// the load point has left them by vr_reload_pouch_clearance cm more. Never at a holster (the gun's hand at one: the
// holster wins). Per gun: vr_reload_pouch_<shot|sshot|nail|snail|light>.
QVR_CVAR(vr_reload_pouch_shot, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_reload_pouch_sshot, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_reload_pouch_nail, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_reload_pouch_snail, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_reload_pouch_light, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_reload_pouch_npistol, "1", CVAR_ARCHIVE)
// The magazine guns at the pouch (the author's note 2026-10-19: the receiver had to go left or right of the magazine
// drawn): their well's load point against each magazine as drawn in the pouch (its slot's top: make_ammo_pouch.py MAGS,
// through the pouch's own transform; view::ammoPouchMags), the nearest of those its gun's reserve shows: within
// vr_reload_pouch_mag_contact cm of its top across it and along it, the well within vr_reload_pouch_mag_angle degrees of
// it. 0: the whole row of rounds (vr_reload_pouch_contact, vr_reload_pouch_angle), as before.
QVR_CVAR(vr_reload_pouch_mag_slots, "1", CVAR_ARCHIVE)
// A magazine with rounds left out of a gun by itself (B/Y's eject, a hit), falling into the ammo pouch, is collected, drawn
// going in (QC vr_reload.qc VR_Reload_PouchCatchFrame; his note 2026-11-02): on, and cm from the pouch's rounds it counts as
// falling in (the magazine's own radius added).
QVR_CVAR(vr_reload_pouch_catch, "1", CVAR_ARCHIVE)
// The button an EMPTY hand takes from the ammo and grenade pouches with (GitHub #85 item 2; QC vr_handgrabutil.cpp
// VR_PouchTrig_*): 0 Grip (as before), 1 Trigger (the grip there does its other things only), 2 Either. A trigger take
// is the grip's take (same items, haptics, sounds, rules), started by a fresh press of the trigger of the empty hand;
// what it took stays held while that trigger (or the grip) is held. An armed hand's trigger fires as always; flat-screen
// play is unaffected.
QVR_CVAR(vr_pouch_grab_button, "0", CVAR_ARCHIVE | QVR_PREF)
QVR_CVAR(vr_reload_pouch_catch_reach, "10", CVAR_ARCHIVE)
// A launcher's round's turn in the hand as it is taken from the ammo pouch (the author's note vrfiringrange_2026-10-08_
// 22-18-19: the same for every round, easy to load): every round, whatever its Held Object Offsets, its middle in the
// fist's grip channel, its long axis along the hand's forward, its nose ahead (the multi-grenade's too), then turned about
// its middle (pitch up, yaw left, roll right; mirrored for the left hand), as the grenade pouch's vr_grenade_pouch_hold_*. 90: standing in the fist, nose up
// out of its thumb side, butt down out of its little finger's: the thumb turned forward, it lies along the barrel, butt to
// the muzzle.
QVR_CVAR(vr_reload_front_hold_pitch, "45", CVAR_ARCHIVE)
// The grenades' size (the author's notes vrfiringrange_2026-10-08_10-34-52 .. 10-37-30: the original models, "around
// 25% smaller", the same in the hand and in flight): progs/grenade.mdl, the multi-grenade's progs/mervup.mdl and the
// proximity grenade's progs/proxbomb.mdl drawn at this size wherever they are (the launchers' shots, the pouches' grenades
// held, lying about and going into a launcher, the ogres' grenades, the ammo pouch's), their Box3D bodies, hit boxes and
// boxes with them (vr_props.cpp drawnSize, times their Held Object Offsets Size). vr_rocket_scale: the rocket in flight
// (progs/missile.mdl), nearer the size of the ammo pouch's rocket (10-39-35).
// vr_prox_scale: the proximity grenade's own (progs/proxbomb.mdl, everywhere vr_grenade_scale is the others': its mines
// in flight and stuck, held, in the pouches, going into its launcher; their boxes with them): 0.47, 40% smaller than the
// others' (the author's note vrfiringrange_2026-10-08_14-30-12: 35-40% smaller, the prop and the projectile).
QVR_CVAR(vr_prox_scale, "0.47", CVAR_ARCHIVE)
// vr_nail_scale: the nails in flight drawn at this size (the author's backlog: "30-40%" smaller): the nailgun's and the
// traps' progs/spike.mdl, the super nailgun's progs/s_spike.mdl, Dissolution of Eternity's lava nails
// (progs/lspike.mdl) and, AD support, Arcane Dimensions' (progs/proj_ng.mdl, proj_ngred.mdl, proj_sng.mdl), whoever
// fires them. Drawn only: a nail meets things as a point (QC launch_spike's setsize 0), the monster's model as drawn.
QVR_CVAR(vr_nail_scale, "0.65", CVAR_ARCHIVE)
QVR_CVAR(vr_reload_collide_leniency, "4", CVAR_ARCHIVE) // cm a round held from the pouch may go into the other hand's gun's box before they are drawn kept apart (Held Things Collide), to reach its port or well
QVR_CVAR(vr_reload_show_ports, "0", CVAR_NONE)          // draw each held gun's load point (yellow), its acceptance range (green) and a well's pull reach (blue)
QVR_CVAR(vr_weapon_button_cone, "50", CVAR_ARCHIVE)   // degrees off a weapon's ammo button's face the other fingertip may come from and press it (180: from anywhere, behind or beside it too)
QVR_CVAR(vr_weapon_button_depth, "0.5", CVAR_ARCHIVE) // units behind the button's middle that cone's tip is (a fingertip coming in flat just above its face counts)
QVR_CVAR(vr_ammo_switch_empty_hand, "1", CVAR_ARCHIVE | QVR_PREF) // the ammo type switch button works only while the other hand holds nothing at all (not akimbo, no prop, torch or grabbed enemy); 0: always. Flat-screen play (the N key) always works
QVR_CVAR(vr_reload_debug, "0", CVAR_NONE)              // 1: print the reload's takes, loads, refunds and losses (dprint), and each held round's distance to the port
QVR_CVAR(vr_reload_test, "0", CVAR_NONE)               // Debug > Tests > Reloading: the step `impulse 125` runs (vr_reload.qc VR_Reload_Test)
QVR_CVAR(vr_show_weapon_text, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_weapon_screen, "1", CVAR_ARCHIVE)          // the weapons' ammo counters on a small screen (colours: vr_gadget_screen_*)
QVR_CVAR(vr_weapon_screen_padding, "1", CVAR_ARCHIVE)  // room around the text on it
QVR_CVAR(vr_weapon_screen_crt, "1", CVAR_ARCHIVE)      // it looks like a small CRT, as the wrist gadget's (scanlines, a flicker, faint static, now and then a glitch): strength (0 off, up to 2)
QVR_CVAR(vr_ammo_mag_scale, "1", CVAR_ARCHIVE)        // reloading on, an ammo screen's numbers (the magazine's rounds over the total) on a gun with a housing: 1 as big as fills its glass (the gun's widest numbers, a margin round them), less shrinks them (0.1 .. 4; times the gun's wpntxt_font)
QVR_CVAR(vr_ammo_total_scale, "0.6", CVAR_ARCHIVE)    // reloading on, an ammo screen's total (the line under the magazine's rounds): its size, times the magazine number's (0.1 .. 4)
QVR_CVAR(vr_ammo_total_bright, "0.8", CVAR_ARCHIVE)    // and its brightness: 1 the magazine number's, 0 the screen's face (0 .. 1; a low or empty warning dims the same way; 0.8: in the empty red still 0.8 of the magazine number's contrast on the glass, archive/ROUND24.md)
QVR_CVAR(vr_weapon_screen_style, "1", CVAR_ARCHIVE)    // 1: rounded dark glass set in its frame (rounded corners, a vignette, an inner bevel, softer digits; per weapon: vr_screenstyle.cpp's table, the shotgun's in its modelled housing); 0: the old square screen
QVR_CVAR(vr_ammo_screen_text_white, "1", CVAR_ARCHIVE) // the ammo screens' and the ammo pouch counter's text: 1 near-white (the wrist gadget's), 0 the screen's colour (between: a mix); their face and glow stay the screen's colour
// A held gun's ammo screen warns (vr_view_weapon.cpp ammoWarning): its text turns vr_ammo_color_empty when no round is
// loaded (the magazine, clip or chamber; with reloading off, the ammo it fires from) and vr_ammo_color_low when fewer than
// vr_ammo_low_frac of the magazine's capacity are (with reloading off: of a magazine's worth; a gun with no magazine size,
// as an enemy's or the flare gun, warns only when empty). The colours: a hue in degrees (0 red, 30 orange: the menu's
// sliders), or "r g b" (0..1) typed in the console.
QVR_CVAR(vr_ammo_color_warn, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_color_low, "30", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_color_empty, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_low_frac, "0.35", CVAR_ARCHIVE)
QVR_CVAR(vr_ammo_color_debug, "0", CVAR_NONE)          // 1: print each change of a held gun's ammo screen warning (its state, the loaded rounds, the colour) and keep it in vr_ammo_color_seen / _seen2 (main / off hand: loaded * 10000 + capacity * 10 + state, state 0 normal, 1 low, 2 empty; the test vr_ammocolor_test.qc reads them)
QVR_CVAR(vr_ammo_color_seen, "-1", CVAR_NONE)
QVR_CVAR(vr_ammo_color_seen2, "-1", CVAR_NONE)
QVR_CVAR(vr_ammo_color_seen3, "-1", CVAR_NONE)         // (the same, for the holster whose stat is vr_ammo_color_probe)
QVR_CVAR(vr_ammo_color_seen4, "-1", CVAR_NONE)         // (the same, for the nearest gun lying in the world)
QVR_CVAR(vr_ammo_color_probe, "-1", CVAR_NONE)         // (the holster stat read into vr_ammo_color_seen3; -2: any holster with a gun)
QVR_CVAR(vr_ammocolor_test, "0", CVAR_NONE)            // 1: the ammo screens' warning colours test (vr_ammocolor_test.qc; Debug > Tests): guns in hand at full, 20% and empty magazines, the option off; ends "ammocolor: N passed, M failed"
QVR_CVAR(vr_weapon_screen_idle, "1", CVAR_ARCHIVE)    // the weapons in the holsters and lying in the world show their ammo screen and button too (0: only held ones)
// The weapons lying in the world that carry their attachments (ammo screen, button, magazine and well): the nearest
// vr_weapon_world_attach_max of them (up to 48) within vr_weapon_world_attach_range units of the head (were 6 within 320;
// all 32 of vrfiringrange's cost about 0.08 ms of CPU a frame, the GPU's within its noise).
QVR_CVAR(vr_weapon_world_attach_range, "2500", CVAR_ARCHIVE)
QVR_CVAR(vr_weapon_world_attach_max, "48", CVAR_ARCHIVE)
QVR_CVAR(vr_weapon_morph_time, "0.4", CVAR_ARCHIVE)    // switching a gun's ammo (the button) morphs it into its other model over this many seconds (0 at once)
QVR_CVAR(vr_worldtext_crt, "1", CVAR_ARCHIVE)          // map text boards (world texts) are CRT screens with glowing text, as the wrist gadget's: strength (0 plain text, up to 2)
QVR_CVAR(vr_worldtext_hue, "110", CVAR_ARCHIVE)         // their phosphor's hue (degrees; 40 amber, 128 green, 200 blue)
QVR_CVAR(vr_worldui, "1", CVAR_ARCHIVE)                 // the maps' menu panels (func_vr_worldui: a VR page on a wall, used in the game by the laser or the screen's middle): 0 hidden
QVR_CVAR(vr_worldui_reach, "128", CVAR_ARCHIVE)         // ... how near (units) the pointer must be to use one (the laser's, or the view's middle on a flat screen)
QVR_CVAR(vr_worldui_draw_distance, "1024", CVAR_ARCHIVE) // ... drawn afresh within this distance (units); further, its last image
QVR_CVAR(vr_worldui_refresh, "1", CVAR_ARCHIVE)          // ... a panel unchanged is drawn again this often anyway (seconds; 0 only on a change: its settings, selection, pointer)
QVR_CVAR(vr_worldui_cull, "1", CVAR_NONE)                // ... a panel out of view (behind the eyes, past the field of view) is neither drawn afresh nor its walls traced, nor queued; 0: as before (to compare)
QVR_CVAR(vr_disablehaptics, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_haptics_strength, "1", CVAR_ARCHIVE)        // every vibration's strength, times this (0: none; Options' Vibration Strength; vr_backend_openxr.cpp haptic)
// All fingers and base
// All fingers and base (off-hand only)
// All fingers
// Thumb
// Index
// Middle
// Ring
// Pinky
// Base

// Exact uncached-reference checks for prop optimization regression runs; never archived.
QVR_CVAR(vr_prop_query_verify, "0", CVAR_NONE)

// findradius() through the area grid (vr_findradius.cpp; archive/ROUND24.md, "findradius through the area grid"): the same
// chain as Quake's walk of every edict, quicker on a big map.
QVR_CVAR(vr_findradius_grid, "1", CVAR_NONE)       // 0 Quake's walk; 1 the grid on maps with 100 edicts or more; 2 the grid always

// The external map index (Quake/vr/vr_mapindex.cpp): Quaddicted's package index, fetched at start-up on a thread of
// its own and cached in <base>/cache/maps_index.txt. Its page is vr_menu_maps.inc; also maps_list / maps_info /
// maps_stats in the console, and Debug > Tools.
QVR_CVAR(vr_maps_index_url, "https://www.quaddicted.com/api/v1/", CVAR_ARCHIVE) // where the index comes from (a paged API: ?q=*:*&rows=200&start=N). Another URL re-fetches: a cached copy of a different one is not used
QVR_CVAR(vr_maps_allow_progs, "0", CVAR_ARCHIVE)       // packages that carry their own progs.dat: 0 left out of the list (they cannot run: no QuakeC interpreter), 1 included (the index tests). They are in the index either way (maps_info shows them; maps_stats counts them)
QVR_CVAR(vr_maps_max_download_mb, "0", CVAR_ARCHIVE)  // a package's zip refused over this many MB (the index's size, and the bytes as they arrive); 0: no limit (the free disk space is checked either way)
QVR_CVAR(vr_maps_debug_free_mb, "0", CVAR_NONE)       // test aid: the free disk space the map installer is told it has, in MB (0: the real one). A low disk simulated
QVR_CVAR(vr_maps_skill, "1", CVAR_ARCHIVE)              // the Run Setup screen's Difficulty (the Map Library's Play, New Game, the hub): the last choice (0 Easy .. 3 Nightmare; an old config's 4, Bloody Nightmare, becomes 3), selected next time. A start map with skill halls skips it
// The run setup (vr_runsetup.cpp; docs/vr-port/MUTATORS.md): vr_runpick_<id> is the Run Setup screen's choice (saved,
// selected next time), vr_run_<id> the run's own (not saved in the config: in each saved game, restored on its load;
// the QC reads it). `vr_run` prints them all, `vr_run <id> <value>` sets one.
QVR_CVAR(vr_runsetup_ask, "1", CVAR_ARCHIVE)          // 1: New Game, the Map Library's Play, Official Campaigns and the hub's teleporter show the Run Setup screen first; 0: the run starts at once with the last choices
QVR_CVAR(vr_runpick_bn, "0", CVAR_NONE)               // old: Run Setup's Bloody Nightmare toggle (out of the menus since runsetup3): set to 1 (an old config) it sets vr_maps_skill 3 (Nightmare) and goes back to 0
QVR_CVAR(vr_runpick_style, "3", CVAR_ARCHIVE)         // Run Setup: Style, the Gameplay preset at the run's start: 0 My Settings, 1 Classic, 2 Light, 3 Unleashed
QVR_CVAR(vr_runpick_gore, "0", CVAR_ARCHIVE)          // Run Setup: the Gore preset at the run's start: 0 My Settings, 1 Full, 2 Minimal, 3 Off
QVR_CVAR(vr_runpick_armed, "0", CVAR_ARCHIVE)         // Run Setup: Armed Humanoids: 0 as the Style sets them, 1 off, 2 on
QVR_CVAR(vr_runpick_smartai, "0", CVAR_ARCHIVE)       // Run Setup: Smarter AI (vr_ai_enhanced): 0 as the Style sets it, 1 off, 2 on
QVR_CVAR(vr_runpick_startgun, "0", CVAR_ARCHIVE)      // Run Setup: Starting gun: 0 shotgun, 1 nail pistol, 2 heavy revolver, 3 nothing
QVR_CVAR(vr_runpick_startmelee, "0", CVAR_ARCHIVE)    // Run Setup: Starting melee weapon: 0 axe, 1 dagger, 2 nothing, 3 spear
QVR_CVAR(vr_runpick_meleeonly, "0", CVAR_ARCHIVE)     // Run Setup: Melee Only
QVR_CVAR(vr_runpick_glasscannon, "0", CVAR_ARCHIVE)   // Run Setup: Glass Cannon
QVR_CVAR(vr_runpick_pickups, "0", CVAR_ARCHIVE)       // Run Setup: Randomized Pickups: 0 off, 1 balanced (same kind, similar value), 2 anything goes
QVR_CVAR(vr_runpick_ironman, "0", CVAR_ARCHIVE)       // Run Setup: Ironman (no saving; a death restarts the level)
QVR_CVAR(vr_runpick_enemycount, "0", CVAR_ARCHIVE)    // Run Setup: Enemy Count: 0 1x (the map's), 1 2x, 2 3x
QVR_CVAR(vr_runpick_enemyrandom, "0", CVAR_ARCHIVE)   // Run Setup: Randomized Enemies: 0 off, 1 balanced, 2 anything goes
QVR_CVAR(vr_run_bn, "0", CVAR_NONE)                   // a loaded save's Bloody Nightmare (`bn=1`: its summary says so; 0 at every start: the game's serverflags carry it)
QVR_CVAR(vr_run_style, "0", CVAR_NONE)                // the run's Style (as vr_runpick_style): applied at its start and on loading its saves
QVR_CVAR(vr_run_gore, "0", CVAR_NONE)                 // the run's Gore preset (as vr_runpick_gore)
QVR_CVAR(vr_run_armed, "0", CVAR_NONE)                // the run's Armed Humanoids (as vr_runpick_armed)
QVR_CVAR(vr_run_smartai, "0", CVAR_NONE)              // the run's Smarter AI (as vr_runpick_smartai)
QVR_CVAR(vr_run_startgun, "0", CVAR_NONE)             // the run's Starting gun (as vr_runpick_startgun; QC vr_run_startgun.qc, at a new game's parms)
QVR_CVAR(vr_run_startmelee, "0", CVAR_NONE)           // the run's Starting melee weapon (as vr_runpick_startmelee; the same file)
QVR_CVAR(vr_run_meleeonly, "0", CVAR_NONE)            // the run's Melee Only: guns are not picked up and do not fire, the axe at the start (QC vr_run_meleeonly.qc)
QVR_CVAR(vr_run_glasscannon, "0", CVAR_NONE)          // the run's Glass Cannon: the player and the monsters take double damage (QC vr_run_glasscannon.qc)
QVR_CVAR(vr_run_pickups, "0", CVAR_NONE)             // the run's Randomized Pickups (as vr_runpick_pickups): the map's pickups swapped as it loads (QC vr_run_pickups.qc)
QVR_CVAR(vr_run_ironman, "0", CVAR_NONE)              // the run's Ironman: save, quicksave and autosave refused; a death restarts the level with what you entered it with (QC vr_run_ironman.qc)
QVR_CVAR(vr_run_seed, "0", CVAR_NONE)                 // the run's seed, a new one at each run's start (sv_random_seed's in tests), kept in its saves: Randomized Pickups, and the maps' content seed (crates and barrels, enemy swaps): the same map the same through the run, an Ironman restart too; 0: the server's random numbers
QVR_CVAR(vr_ironman_refused, "0", CVAR_NONE)          // test aid: the saves Ironman refused since the game started (vr_ironman_test)
QVR_CVAR(vr_runpickups_test, "0", CVAR_NONE)          // 1: Randomized Pickups' test (QC vr_run_test.qc: e1m1, e1m2, save and load, a new run; verdict "runpickups: N passed, M failed"); 2: the map loaded now only (another game's maps: AD's)
QVR_CVAR(vr_ironman_test, "0", CVAR_NONE)             // 1: Ironman's test (QC vr_run_test.qc: saves refused, a death on e1m2 restarts it with what e1m1 left you; verdict "ironman: N passed, M failed")
QVR_CVAR(vr_run_test_step, "0", CVAR_NONE)            // test aid: the run mutators' tests' step across map loads (vr_run_test.qc)
QVR_CVAR(vr_run_test_tally, "0", CVAR_NONE)           // test aid: their tally across map loads (passed * 1000 + failed)
QVR_CVAR(vr_run_test_a, "0", CVAR_NONE)               // test aid: a number kept across map loads (a layout's hash)
QVR_CVAR(vr_run_test_b, "0", CVAR_NONE)               // test aid: another (unresolved targets)
QVR_CVAR(vr_run_test_c, "0", CVAR_NONE)               // test aid: another (the map's monsters)
QVR_CVAR(vr_run_enemycount, "0", CVAR_NONE)           // the run's Enemy Count: copies of each map monster beside it as the map loads (QC vr_run_enemycount.qc)
QVR_CVAR(vr_run_enemyrandom, "0", CVAR_NONE)          // the run's Randomized Enemies: map monsters swapped as the map loads (QC vr_run_enemyrandom.qc)
QVR_CVAR(vr_run_hubgo, "0", CVAR_NONE)                // the hub's teleporter: set by the Run Setup screen's Start, the teleporter then lets the player through (QC clears it)
QVR_CVAR(vr_runpick_rangedknights, "0", CVAR_ARCHIVE) // Run Setup: Ranged Knights (held Off while Armed Humanoids is off)
QVR_CVAR(vr_runpick_wildweapons, "0", CVAR_ARCHIVE)   // Run Setup: Wild Weaponry (held Off while Armed Humanoids is off)
QVR_CVAR(vr_runpick_armoredfoes, "0", CVAR_ARCHIVE)   // Run Setup: Armored Foes (held Off while Armed Humanoids is off)
QVR_CVAR(vr_run_rangedknights, "0", CVAR_NONE)        // the run's Ranged Knights: armed knights and death knights spawn with and take up ranged weapons (QC vr_armedrepl.qc VR_AKN_Pick)
QVR_CVAR(vr_run_wildweapons, "0", CVAR_NONE)          // the run's Wild Weaponry: armed humanoids' rolled weapons ignore what the player owns and the rare weapons' map (QC VR_AGR_Eligible)
QVR_CVAR(vr_run_armoredfoes, "0", CVAR_NONE)          // the run's Armored Foes: armed humanoids spawn armoured far more often (QC vr_agarmor.qc VR_AgArmor_Roll, vr_armoredfoes_chance)
QVR_CVAR(vr_runpick_allelites, "0", CVAR_ARCHIVE)     // Run Setup: All Elites (the campaigns' and Arena Mode's)
QVR_CVAR(vr_run_allelites, "0", CVAR_NONE)            // the run's All Elites: every armed humanoid spawns an elite (QC vr_run_allelites.qc, through vr_run.qc VR_Run_ForcesElite)
QVR_CVAR(vr_runpick_promote, "0", CVAR_ARCHIVE)       // Run Setup: Promote Humanoids: 0 off, 1 rare, 2 common, 3 extreme
QVR_CVAR(vr_run_promote, "0", CVAR_NONE)              // the run's Promote Humanoids: a map's grunt may become an enforcer, knight or death knight (a roll a step, vr_promote_* by the skill), keeping its gun (Quake/game/vr_run_promote.cpp)
QVR_CVAR(vr_rangedknights_w_sword, "6", CVAR_ARCHIVE | QVR_RULE)    // Ranged Knights' pool weights (0: never): his own sword
QVR_CVAR(vr_rangedknights_dual, "0.2", CVAR_ARCHIVE | QVR_RULE)     // 0..1: ... the chance a sword knight holds a second sword
QVR_CVAR(vr_rangedknights_w_crossbow, "2.5", CVAR_ARCHIVE | QVR_RULE) // ... AD's crossbow (only with Arcane Dimensions' rules on: AD mounted)
QVR_CVAR(vr_rangedknights_xbow_sword, "0.35", CVAR_ARCHIVE | QVR_RULE) // 0..1: ... the chance a crossbow knight keeps his sword in the other hand
QVR_CVAR(vr_rangedknights_w_chainsaw, "0.6", CVAR_ARCHIVE | QVR_RULE) // ... the chainsaw (once a player owns it, unless Wild Weaponry)
QVR_CVAR(vr_rangedknights_w_gun, "0.3", CVAR_ARCHIVE | QVR_RULE)    // ... any other gun of the replacements' tiers (each once a player owns it, unless Wild Weaponry)
QVR_CVAR(vr_armoredfoes_chance, "0.75", CVAR_ARCHIVE | QVR_RULE)    // Armored Foes: the chance an armed humanoid the skill's roll left bare is armoured after all (the skill's type and pieces)
QVR_CVAR(vr_maps_slipseer, "1", CVAR_ARCHIVE)         // Slipseer (slipseer.com) listed in the Map Library beside Quaddicted (vr_slipseer.cpp): its listing pages read politely at start-up (cached on disk), a map's own page when it is picked. 0: Slipseer left out, nothing fetched from it
QVR_CVAR(vr_maps_slipseer_delay, "5", CVAR_ARCHIVE)   // seconds at least between two Slipseer page requests (each wait is this to twice it, at random; never under 1): a person's pace
QVR_CVAR(vr_maps_cache_mb, "512", CVAR_ARCHIVE)       // the map download cache (cache/maps/<sha256>.zip): at most this many MB kept, the oldest zips removed first when a download would pass it (and at start-up, and when it is lowered). 0: nothing kept once a package is installed. The Slipseer page and screenshot cache (cache/slipseer/) is held under the same size at start-up, the least recently fetched first (0: not trimmed)
QVR_CVAR(vr_maps_allow_local, "0", CVAR_NONE)        // test aid: the Map Library may fetch screenshots and downloads from local addresses (localhost, 127/8, a LAN's 10/8, 172.16/12, 192.168/16, 169.254/16, ::1, fc00::/7, fe80::/10). 0: refused (the tests' local servers set it to 1)

// Mission-pack installation state, derived from the owned data (vr_gamedir.cpp).
QVR_CVAR(vr_hipnotic_status, "0", CVAR_ROM)
QVR_CVAR(vr_rogue_status, "0", CVAR_ROM)

// Official native campaign ABI: id1, hipnotic, rogue, dopa, mg1, mg3, ad (0..6).
QVR_CVAR(vr_campaign, "0", CVAR_ROM)
QVR_CVAR(vr_campaign_schema, "0", CVAR_ROM)
QVR_CVAR(vr_dopa_status, "0", CVAR_ROM)
QVR_CVAR(vr_mg1_status, "0", CVAR_ROM)
QVR_CVAR(vr_mg3_status, "0", CVAR_ROM)
QVR_CVAR(vr_ad_status, "0", CVAR_ROM) // Arcane Dimensions' data (campaign 6; vr_gamedir.cpp, vr_ad.cpp): 0 missing, 1 1.80 patch 1 (the latest), 2 incomplete/corrupt, 3 another version (refused)
QVR_CVAR(vr_dwell_status, "0", CVAR_ROM) // Dwell's data (campaign 7; vr_gamedir.cpp, vr_dwell.cpp): 0 missing, 1 v2.2, 2 incomplete/corrupt, 3 another version (refused)
QVR_CVAR(vr_quoth_status, "0", CVAR_ROM) // Quoth's data (campaign 8; vr_gamedir.cpp, vr_quoth.cpp): 0 missing, 1 2.2, 2 incomplete/corrupt, 3 another version (refused)
QVR_CVAR(vr_dw_lance_pole, "1", CVAR_ARCHIVE) // Dwell's Crystal Lance (dwellwpn2): 1 a two-handed lance (its model from Dwell's world model, the lightning gun's grip under its pole, weapons.txt slot 55; the other hand anywhere on its pole, sliding: a pole grip; its crystal head's blow a blade's, QC DW_LanceMelee; its beam from the head's tip), 0 the pistol from Dwell's view model (slot 53)
QVR_CVAR(vr_dw_rotary_gauntlet, "1", CVAR_ARCHIVE) // Dwell's Rotary Shotgun (dwellwpn3): 1 held as a gauntlet, the super nailgun's way (its model from Dwell's view model laid round the super nailgun's hand, weapons.txt slot 56: the hand inside its housing), its shell port on the housing's inner side (the Widowmaker's tube and handful: vr_reload_port_widow_*), 0 the super shotgun's grip under it (slot 52; no port: loaded at the pouch)
QVR_CVAR(vr_ruleset, "0", CVAR_ROM)   // the ruleset the map now running plays by (vr_rules.cpp: its campaign's, else its entities' signals): 0 Quake's, 1 Machine Games', 2 Arcane Dimensions', 3 Copper's; QC VR_Ruleset()
QVR_CVAR(vr_ad_rules, "0", CVAR_ROM)  // the map now running plays by AD's rules (vr_ruleset 2: the AD campaign, or AD's signals in its entities while AD's data is mounted); AD's code and tests
QVR_CVAR(vr_ad_evil, "0", CVAR_NONE)          // AD's Evil skill (decision 30; QC vr_ad_player.qc AD_Evil): with Nightmare (skill 3) and AD's data installed, any campaign plays Evil: 50 health at most (megahealth 100), the Shadow Axe's blows, AD's monsters at its skill 4. A game's choice like skill (kept in its saves); AD's own skill 4 sets it
QVR_CVAR(vr_ad_tints, "1", CVAR_ARCHIVE | QVR_RULE)      // AD's screen tints (its debuffs' colours, a book's dark background; vr_ad.cpp VR_AD_TintBlend), times this, eased in and out (0: none). A cinematic camera's fades are not scaled
QVR_CVAR(vr_ad_everywhere, "1", CVAR_ARCHIVE | QVR_RULE) // AD's monsters, new artifacts, custom pickups (keys, vials, custom items), ladders and weapons (upgrades per vr_ad_upgrades; the soldiers' guns) spawn in any map that places them (custom maps, the toolgun) while AD's data is installed (vr_ad.cpp everywhereClasses; decision 16): 0 only in AD maps
QVR_CVAR(vr_ad_mounted, "0", CVAR_ROM) // AD's data is on the search path for the map now running (the AD campaign; vr_ad.cpp): AD's models and sounds can be used (vr_ad_projectiles 2)

// Arcane Dimensions' projectile weapons (QC vr_ad_bridge.qc; Options > Arcane Dimensions).
QVR_CVAR(vr_ad_projectiles, "0", CVAR_ARCHIVE | QVR_RULE)    // whose rules for shotguns and monster projectiles: 0 Auto (AD's in AD maps, Quake's elsewhere), 1 Vanilla everywhere (hitscan shotguns, Quake's missile speeds), 2 AD's wherever its data is mounted (projectile pellets, the vanilla monsters' missiles at AD's speeds by skill). AD's own monsters always use AD's
QVR_CVAR(vr_ad_pellet_spread, "1", CVAR_ARCHIVE | QVR_RULE)  // AD's projectile pellets: their spread, times this (AD's: shotgun 0.04, super shotgun 0.14 x 0.08)
QVR_CVAR(vr_ad_enemy_pellet_speed, "1", CVAR_ARCHIVE | QVR_RULE) // AD monster shotgun speed multiplier; independent of the player
QVR_CVAR(vr_ad_pellet_speed, "1", CVAR_ARCHIVE | QVR_RULE)   // their speed, times this (AD's: the player's shotgun 2000, super shotgun 1500; monsters' 800 + 150 a skill level; all x1.755)
QVR_CVAR(vr_ad_pellet_damage, "1", CVAR_ARCHIVE | QVR_RULE)  // their damage, times this (AD's: 4 a pellet; the Weapon Damage settings apply too)
QVR_CVAR(vr_ad_ammo_models, "1", CVAR_ARCHIVE | QVR_RULE) // AD support: 0 original ammo boxes, 1 AD models in AD maps, 2 everywhere; applies to newly spawned boxes
QVR_CVAR(vr_ad_resistance, "2", CVAR_ARCHIVE | QVR_RULE) // AD support: 0 off, 1 AD maps, 2 any map; only entities with resistance keys are affected
QVR_CVAR(vr_ad_upgrades, "2", CVAR_ARCHIVE | QVR_RULE) // AD support: 0 off, 1 with AD content (AD maps, and any map while vr_ad_everywhere is on: QC AD_UpgradeScope), 2 any map; existing upgrade ownership retained
QVR_CVAR(vr_ad_test, "0", CVAR_NONE)            // Debug > Tests > Arcane Dimensions (AD maps): 1 play the map's first cinematic camera on you, 2 report the cinematic and player state, 3 fire the Widowmaker, 4 the Plasma Gun (they are given), 5 put a Widowmaker pickup ahead (vr_pickup_test 2 takes it), 6 report the upgrades held (QC vr_ad_bridge.qc AD_Test); in any map with AD's data, 10-27 the rules follow-ups' tests (QC vr_ad_test.qc: 10/11 artifacts, 12/13 Nail Piercer, 14-19 debuffs, 20 custom key, 21 ammo resistance, 22/23 Evil, 24 ladders, 25 player state, 26 spawnflags, 27 crouched sight; 40-42 pellet hits, 44 pellets passing, 50-57 projectile pellet flights, 58 pellet speeds, 59 ogre grenade, 60 grunt rocket (vr_ad_shots_test.qc), 61 buttons, 62 backpacks, 63 ladder movement, 64 flat ladder (vr_ad_world_test.qc), 65 scopes and ammo models, 66 AD sky and sky fog; 70-80 the soldiers' guns (70 fire each, 71 drop each, 72 their settings, 73-80 one in the main hand), 81-85 AD weapons made, fired and reported (vr_ad_enemyguns.qc), 86 the spawner's placement, 87/88 guns carried through a level change, 89 a stand-in gun model)
QVR_CVAR(vr_ad_mtest, "0", CVAR_NONE)           // Debug > Tests > Arcane Dimensions Monsters (AD maps): 1 report the map's AD monsters (registered, rigged), 2 report the nearest one's VR state (QC vr_ad_monsters_test.qc; not archived)
QVR_CVAR(vr_deadanim_test, "0", CVAR_NONE)       // tests: dead monsters animating again (QC vr_deadanim.qc: 1 the watch's report, 2..7 the nearest's state; Misc/quakevr/deadanim_test.sh; not archived)
QVR_CVAR(vr_honey_context, "0", CVAR_ROM) // actual start map source is Honey, never inferred from its name

// Continue and the autosaves (vr_continue.cpp).
QVR_CVAR(vr_autosave_level_start, "1", CVAR_ARCHIVE) // with sv_autosave on: an autosave as each campaign map starts (a map, a changelevel; not a load), besides Ironwail's every sv_autosave_interval seconds of quiet play. 0: Ironwail's only
QVR_CVAR(vr_continue_available, "0", CVAR_ROM)       // a save Continue would load (the hub's Continue button shows only then: QC buttons.qc)
QVR_CVAR(vr_autosave_slots, "3", CVAR_ARCHIVE)       // the autosaves kept per map (1-9): autosave/<name>.sav the newest, <name>@2.sav, @3... the older ones (VR_AutosaveRotate); 1: one, overwritten (Ironwail's)
QVR_CVAR(vr_autosave_list_all, "0", CVAR_ARCHIVE)    // the Load Autosave menu and the death menu list every game's autosaves (each other campaign's or map package's named after its title); 0: only the game played now's (its campaign, or its map package)
QVR_CVAR(vr_autosave_safe, "1", CVAR_ARCHIVE)        // an autosave due waits until it is safe (the checks below; host.c Host_AutosaveUnsafe): 0 none of them
QVR_CVAR(vr_autosave_safe_alerted, "1", CVAR_ARCHIVE) // not while a living monster is after you (its enemy is you), wherever it is
QVR_CVAR(vr_autosave_safe_radius, "600", CVAR_ARCHIVE) // not while a living monster you can see (or that sees you) is within this many units (0: off)
QVR_CVAR(vr_autosave_safe_health, "40", CVAR_ARCHIVE) // not while your health is below this percent of its maximum (0: off); the longest wait doesn't end this one
QVR_CVAR(vr_autosave_safe_maxdelay, "60", CVAR_ARCHIVE) // seconds an autosave due waits for the monsters (alerted, near) before it is made anyway (a monster stuck hunting you); 0: waits as long as it takes
QVR_CVAR(vr_death_menu, "2", CVAR_ARCHIVE)           // single player death menu: 0 disabled, 1 automatic after vr_death_menu_delay, 2 on request
QVR_CVAR(vr_death_menu_delay, "5", CVAR_ARCHIVE)     // seconds dead before the death menu opens (the author's 5, 2026-10-23; was 2)

QVR_CVAR(vr_mg_world_test, "0", CVAR_NONE) // Debug > Tests: 1 report authored native fog; 2 environment acceptance with a destructive e5m1 barrel test

QVR_CVAR(vr_mg_trigger_test, "0", CVAR_NONE) // Debug > Tests: 1 shared triggers, 2 authored mge5m2 route, 3 lightning damage, 4 teleporter retarget

QVR_CVAR(vr_mg_horde_test, "0", CVAR_NONE) // Debug > Tests: authored Horde waves, currency, pickups, revival and save reports
QVR_CVAR(vr_mg_hub_test, "0", CVAR_NONE) // Debug > Tests: 1 MG1 hub/rune semantics, 2 authored electrode/egg route, 3 progression/inventory report; destructive tests reload afterward
QVR_CVAR(vr_mg_hub_stage, "0", CVAR_NONE) // Private QC transition acceptance continuation index; not archived
QVR_CVAR(vr_mg3_mtest, "0", CVAR_NONE) // Debug > Tests > Dawn of the Machine Monsters: 1 report, 2 the infected, 3 a lying death knight, 4 the map's infected, 5 the rocket ogre, 6 the demo dog, 7 the ranged knight (Quake/game/vr_mg3_monsters_test.cpp; not archived)
QVR_CVAR(vr_mg3_shubtest, "0", CVAR_NONE) // Debug > Tests > Dawn of the Machine: Shub: 1 report, 2 her phases and children, 3 her zombies and pillars, 4 her death and the credits (Quake/game/vr_mg3_shub_test.cpp; not archived)
QVR_CVAR(vr_mg3_btest, "0", CVAR_NONE) // Debug > Tests > Dawn of the Machine Bestiary: 1 report, 2 the orb (Quake/game/vr_mg3_bestiary_test.cpp; not archived)
QVR_CVAR(vr_mg3_ctest, "0", CVAR_NONE) // Debug > Tests > Dawn of the Machine: Chthon: 1 report, 2 a Chthon of the spawner's (any map), 3 the boss map's fight (Quake/game/vr_mg3_chthon_test.cpp; not archived)
QVR_CVAR(vr_flare_test, "0", CVAR_NONE) // Debug > Tests > Flare Gun: 1 its self-test, 2 one in your hand, 3 in both, 4 in the right hip and upper holsters, 5 its muzzles' test, 6 the eyeshots' scene (9: in the dark), 7 the crates' flare guns planned twice (Quake/game/vr_flaregun_test.cpp; "flaretest: N passed, M failed"; not archived)
QVR_CVAR(vr_rv_test, "0", CVAR_NONE) // Debug > Tests > Heavy Revolver: 1 its self-test (Quake/game/vr_revolver_test.cpp; "rvtest: N passed, M failed"), 2 one loaded in the main hand, 3 in both, 4 one swung out with live and spent shells, 5 an armed grunt with one (not archived)
QVR_CVAR(vr_nailslide_debug, "0", CVAR_NONE) // Print: each frame the nail pistol's slide moves, "nailslide: hand H pos P (travel T) back B" (vr_nailslide.cpp; not archived)
QVR_CVAR(vr_magslide_test, "0", CVAR_NONE) // Debug > Tests > Nail Pistol: magazines sliding home and out: 1 its self-test (vr_magslide_test.qc), 2 a new magazine seated in the main hand's gun, now
QVR_CVAR(vr_np_test, "0", CVAR_NONE) // Debug > Tests > Nail Pistol: 1 its self-test, 2 in your hand, 3 in both, 4 in the right hip and upper holsters (Quake/game/vr_nailpistol_test.cpp; "nptest: N passed, M failed"; not archived)
QVR_CVAR(vr_np_probe, "0", CVAR_NONE)        // (its self-test sets it: 1, the engine writes what it draws into vr_np_seen_*: vr_nailslide.cpp probe)
QVR_CVAR(vr_np_seen_screen, "0", CVAR_NONE)  // (written while vr_np_probe: the main hand's ammo screen moved by its slide, model units; vr_nailslide.cpp probe)
QVR_CVAR(vr_np_seen_holster, "0", CVAR_NONE) // (and the holstered nail pistols drawn locked back + 100 x closed)
QVR_CVAR(vr_np_seen_prop, "0", CVAR_NONE)    // (and those lying about, the same)
QVR_CVAR(vr_nail_test, "0", CVAR_NONE) // Debug > Tests > Nail Pistol: 1 the nails' speed, hit box and drawn size test, and a dropped backpack's (its last step, which 3 runs alone) ("nailtest: N passed, M failed"), 2 three nails hung before your eyes for 30 s (Quake/game/vr_nail_test.cpp; not archived)
QVR_CVAR(vr_mg3_wtest, "0", CVAR_NONE) // Debug > Tests > Dawn of the Machine Weapons: 1 report, 2 Super Axe blows (Quake/game/vr_mg3_weapons_test.cpp; not archived)
QVR_CVAR(vr_mg_route_stage, "0", CVAR_NONE) // MG1/MG3 route sweep driver: each new map's first frame runs mg1route<stage>.cfg (MG3: mg3route<stage>.cfg) once (0 off; the scripts raise it); not archived
QVR_CVAR(vr_mg3_test, "0", CVAR_NONE) // Debug > Tests > Dawn of the Machine Tests: 1 state report (developer campaign only; not archived)
QVR_CVAR(vr_mg3_ghost_alpha, "0.4", CVAR_NONE) // Dawn of the Machine's ghosts: how opaque they are drawn (0.05..1; 1 solid; Quake/game/vr_mg3_ghost.cpp, Debug > Tests > Dawn of the Machine Tests)
QVR_CVAR(vr_mg3_aggro_groups, "0", CVAR_NONE) // Dawn of the Machine: a waking monster wakes what its aggro_target names (upstream ships this off; Debug > Tests > Dawn of the Machine Tests)
QVR_CVAR(vr_mg3_bn_discovered, "0", CVAR_ARCHIVE) // Dawn of the Machine: Bloody Nightmare found in a game (the hell knight's head; QC sets it; no menu row since runsetup3)
QVR_CVAR(vr_mg3_bn_start, "0", CVAR_NONE) // console/test aid (no menu sets it since runsetup3): the next Dawn of the Machine start map begins a Bloody Nightmare game (QC clears it)
// Debug > Cheats and Recording (vr_cheats.cpp, QC vr_cheats.qc; not saved, not in deathmatch):
QVR_CVAR(vr_cheat_ammo, "0", CVAR_NONE) // infinite ammunition: your shells, nails, rockets and cells (the mission packs' too) kept full, and the magazines in your hands
QVR_CVAR(vr_freeze_monsters, "0", CVAR_NONE) // the living monsters stand frozen where they are (their thinking and moving skipped; a blow still kills)
QVR_CVAR(vr_shot_hide, "0", CVAR_NONE) // hidden for a clean shot (vr_view.cpp): 1 the wrist gadget (its screen, its messages), 2 your hands and what they hold, 4 your body and holsters, 8 your hands alone (what they hold still drawn; added up: 7 the first three)
// Combat > Stealth AI (QC vr_stealth.qc; docs/vr-port/STEALTH.md): monsters Idle, Alert (investigating) or Hostile.
QVR_CVAR(vr_ai_enhanced, "1", CVAR_ARCHIVE | QVR_RULE)          // every rule below at once (the umbrella: 0 is Quake's monster AI, at once, mid-map too)
QVR_CVAR(vr_stealth_meter, "1", CVAR_ARCHIVE | QVR_RULE)        // sight is a suspicion meter (light, distance, facing, movement, crouching): 0 Quake's instant sight
QVR_CVAR(vr_stealth_contact, "0", CVAR_ARCHIVE | QVR_RULE)      // touching a monster (body, hands, a held prop) gives you away (0, the author's 2026-10-13: only taking hold of it does: VR_FoeGrab_Taken)
QVR_CVAR(vr_stealth_noise, "1", CVAR_ARCHIVE | QVR_RULE)        // monsters hear noises (running, props, blows, shots, blasts) through the level
QVR_CVAR(vr_stealth_run_speed, "280", CVAR_ARCHIVE | QVR_RULE)  // units/s over which you run (and are heard)
QVR_CVAR(vr_stealth_noise_guns, "1.5", CVAR_ARCHIVE | QVR_RULE)   // times each weapon's shot's reach (a shotgun 1100 units)
QVR_CVAR(vr_stealth_noise_blasts, "1.75", CVAR_ARCHIVE | QVR_RULE) // times an explosion's reach (8 units a point of its damage, at least 800)
QVR_CVAR(vr_stealth_gates, "1", CVAR_ARCHIVE | QVR_RULE)        // through paired teleporters: every monster sees you, noises are heard, and Alert ones walk through to look
QVR_CVAR(vr_stealth_seethrough, "1", CVAR_ARCHIVE | QVR_RULE)  // fences, grates and see-through walls ('{' textures, alpha) let sight, light and sound through
QVR_CVAR(vr_stealth_investigate, "1", CVAR_ARCHIVE | QVR_RULE)  // an Alert monster walks to what it heard or saw (0: it only turns and looks)
QVR_CVAR(vr_stealth_share_near, "256", CVAR_ARCHIVE | QVR_RULE) // units: a monster this near another that turns Alert or Hostile does too (0: none)
QVR_CVAR(vr_stealth_share_view, "1000", CVAR_ARCHIVE | QVR_RULE) // units: one that sees it turn Hostile within this does too (Alert: half)
QVR_CVAR(vr_stealth_share_hear, "800", CVAR_ARCHIVE | QVR_RULE) // units: a monster hurt or killed by you unawares cries out, heard this far (round walls less): Alert at it (0: none)
QVR_CVAR(vr_stealth_flashlight, "1", CVAR_ARCHIVE | QVR_RULE)   // the flashlight's beam alerts monsters it lights or that see it
QVR_CVAR(vr_stealth_sneak, "1.25", CVAR_ARCHIVE | QVR_RULE)     // damage times this to a monster that hasn't noticed anything (1: none)
QVR_CVAR(vr_stealth_ambush_deaf, "1", CVAR_ARCHIVE | QVR_RULE)  // monsters placed in ambush (spawnflag 1) don't hear noises or other monsters (Quake's meaning)
QVR_CVAR(vr_stealth_senses, "1", CVAR_ARCHIVE | QVR_RULE)       // each kind its own senses (dogs hear better, zombies are near deaf)
QVR_CVAR(vr_stealth_lose, "1", CVAR_ARCHIVE | QVR_RULE)         // a Hostile monster that lost you hunts for you a while (your trail), then gives up and searches (Alert)
QVR_CVAR(vr_stealth_lose_time, "14", CVAR_ARCHIVE | QVR_RULE)   // s without seeing you before it gives up
QVR_CVAR(vr_stealth_lose_far, "1500", CVAR_ARCHIVE | QVR_RULE)  // units: with you farther than this it gives up after a quarter of that (0: never sooner)
QVR_CVAR(vr_stealth_chase_trail, "1", CVAR_ARCHIVE | QVR_RULE)  // out of sight it follows your trail: where it saw you last, then the way you were going (0: straight at you, Quake's)
QVR_CVAR(vr_stealth_chase_predict, "1.5", CVAR_ARCHIVE | QVR_RULE) // s of your speed it guesses ahead along your way
QVR_CVAR(vr_stealth_chase_tele, "5", CVAR_ARCHIVE | QVR_RULE)   // s: you went into a teleporter within this of its last sighting (or of its being woken onto you): your trail goes through it (0: off)
QVR_CVAR(vr_ai_props, "1", CVAR_ARCHIVE | QVR_RULE)             // a monster blocked by a crate or a barrel walks round it (0: Quake's movetogoal: it steps in place)
QVR_CVAR(vr_ai_prop_push, "1", CVAR_ARCHIVE | QVR_RULE)         // and pushes it as it meets it (by its weight: a light one moves, a heavy one hardly)
QVR_CVAR(vr_stealth_gem, "1", CVAR_ARCHIVE | QVR_RULE)          // a gem on the wrist gadget: how visible (its glow) and how loud (its ring) you are
QVR_CVAR(vr_stealth_marks, "0", CVAR_ARCHIVE | QVR_RULE)        // a "?" over a monster turning Alert, "!" turning Hostile
QVR_CVAR(vr_stealth_debug, "0", CVAR_NONE)           // 1: state changes printed; 2: each sighting's meter and each noise heard
QVR_CVAR(vr_anim_smooth_tension, "0", CVAR_ARCHIVE)  // r_lerpmodels 3 (vr_animsmooth.cpp): the spline's tension: 0 Catmull-Rom (the speed carried through each frame), 1 easing to rest at each frame; between: less overshoot
QVR_CVAR(vr_anim_smooth_rig, "1", CVAR_ARCHIVE)      // ... and a rigged monster's limbs (vr_ragdoll.cpp's rig) swung round their joints between frames, keeping their length (0: the spline alone)
QVR_CVAR(vr_anim_smooth_rebuild, "1", CVAR_ARCHIVE)  // a rigged monster drawn from its fitted skeleton every frame (vr_animsmooth.cpp): each vertex its rest place on its bone moved with it, the frames' rounding gone (any Model Animation); a vertex its bone fits worse keeps the frames' place
QVR_CVAR(vr_monster_lerp_continue, "1", CVAR_ARCHIVE | QVR_RULE) // a monster's next step drawn on from where it is drawn, not from its last step's end (no snap: the dogs' turns)
QVR_CVAR(vr_debug_drawn_moves, "", CVAR_NONE)       // a part of model names (progs/dog): those monsters drawn jumping between frames logged ("drawnmove:")
QVR_CVAR(vr_drawnlerp_log, "0", CVAR_NONE)           // 1: vr_drawnlerp_watch prints every frame of its monster ("drawnlerp frame:": the drawn lerp against the hit model's)
QVR_CVAR(vr_drawnlerp_result, "-1", CVAR_NONE)       // vr_drawnlerp_watch's last watch: 1 smooth and in step with the hit model (the armour), 0 not, -1 too few frames (read by vr_agarmor_test 21)
QVR_CVAR(vr_drawnhits_result, "-1", CVAR_NONE)       // vr_drawnhits_check's last check: 1 the shots at the drawn pieces' middles struck those pieces (the server's hit model and shotPiece; at least 96.5%), 0 not, -1 no pieces drawn (read by vr_agarmor_test 21; ROUND26 "drawnhits")
QVR_CVAR(vr_debug_lift, "0", CVAR_NONE)              // 1: the player and monsters riding a moving lift: how far their boxes, drawn models and the drawn eye sink into it, each ride's worst logged as it stops ("liftdebug:"; a local game)
QVR_CVAR(vr_debug_lift_player, "-999", CVAR_NONE)    // (read-only, for tests) the last ride's worst sink of the player (box or drawn feet), -999 none measured
QVR_CVAR(vr_debug_lift_eye, "-999", CVAR_NONE)       // ... and of his drawn eye (under its height over his feet standing still)
QVR_CVAR(vr_debug_lift_monster, "-999", CVAR_NONE)   // (read-only, for tests) ... and of a monster riding it (box or drawn)
QVR_CVAR(vr_view_lift_follow, "400", CVAR_ARCHIVE)   // the eye rides a rising lift (a rise no faster than this, units a second) instead of Quake's stair smoothing lagging it up to 12 units behind; 0: Quake's
QVR_CVAR(vr_debug_pose_check, "0", CVAR_NONE)        // 1: monsters drawn collapsed logged ("posecheck:": held squashed between two poses over 0.2 s, a pose out of range, a blend not in 0..1, an uneven scale; vr_posecheck.cpp); 2: every frame of theirs; 3: as 1, and a screenshot at each long squash
QVR_CVAR(vr_debug_pose_check_model, "", CVAR_NONE)  // ... only models whose names contain this (progs/knight)
QVR_CVAR(vr_stealth_debug_meters, "0", CVAR_NONE)    // each monster's state and suspicion meter drawn over it (Debug > Tests > Stealth AI)
QVR_CVAR(vr_stealth_debug_meters_range, "2000", CVAR_NONE) // units from your head within which they are drawn
QVR_CVAR(vr_stealth_light_force, "-1", CVAR_NONE)    // tests: the players' light level as this (-1: measured)
QVR_CVAR(vr_stealth_test, "0", CVAR_NONE)            // tests: vr_stealth.qc's numbered scenes (Debug > Tests > Stealth)
QVR_CVAR(vr_stealth_test_count, "60", CVAR_NONE)     // tests: the horde scene's monsters (vr_stealth_test 103)
QVR_CVAR(vr_stealth_test_fence, "", CVAR_NONE)      // tests: textures whose names start with one of these (space-separated) count as fences ('{' ones) for sight and sound
QVR_CVAR(vr_stealth_test_kinds, "0", CVAR_NONE)      // tests: the kinds scene's one kind (vr_stealth_test 106; the dispenser's number; 0 all)
QVR_CVAR(vr_stealth_test_quitclient, "0", CVAR_NONE) // tests: the coop scene (vr_stealth_test 102) tells the other player's game to quit at its end (stealth_mp_test.sh)

// The toolgun (vr_toolgun.cpp, QC vr_toolgun.qc; docs/vr-port/TOOLGUN.md): its menu's settings and its tools'.
QVR_CVAR(vr_debug_spawn_toolgun, "0", CVAR_ARCHIVE)  // 1: each spawn (a new level, a respawn; not a load), a toolgun in the first empty holster (right hip, left hip, right chest, left chest, right shoulder, left shoulder) unless you carry one; Debug > Toolgun
QVR_CVAR(vr_toolgun_tool, "0", CVAR_ARCHIVE)          // the tool the trigger uses: 0 spawn, 1 remove, 2 physgun, 3 scale, 4 joint, 5 brush
QVR_CVAR(vr_toolgun_joint, "0", CVAR_ARCHIVE)         // the joint tool's: 0 weld, 1 ball, 2 hinge, 3 slider, 4 rope, 5 spring, 6 unjoin (removes a prop's joints)
QVR_CVAR(vr_toolgun_scale_uniform, "1", CVAR_ARCHIVE | QVR_OWN) // the scale tool's face handles scale the whole prop (1) or along their axis alone (0); corners always the whole
QVR_CVAR(vr_toolgun_turn_axis, "1", CVAR_ARCHIVE | QVR_OWN)     // X/A held, the gun's stick left and right turns the ghost or the held thing about: 0 its pitch, 1 its yaw, 2 its roll
QVR_CVAR(vr_toolgun_move_speed, "64", CVAR_ARCHIVE | QVR_OWN)   // ... and moves it at most this many units a second (the sticks pushed all the way)
QVR_CVAR(vr_toolgun_turn_speed, "90", CVAR_ARCHIVE | QVR_OWN)   // ... and turns it at most this many degrees a second
QVR_CVAR(vr_toolgun_range, "2048", CVAR_ARCHIVE)      // how far the toolgun reaches (units)
QVR_CVAR(vr_toolgun_panel_size, "6", CVAR_ARCHIVE | QVR_OWN)    // the toolgun's panel over the gun (B/Y): its width (units; its height three quarters of it)
QVR_CVAR(vr_toolgun_menu_up, "4", CVAR_ARCHIVE | QVR_OWN)       // ... its bottom edge this many units over the controller
QVR_CVAR(vr_toolgun_menu_forward, "2", CVAR_ARCHIVE | QVR_OWN)  // ... and this many ahead of it along the gun
QVR_CVAR(vr_toolgun_menu_tilt, "20", CVAR_ARCHIVE | QVR_OWN)    // ... leaning back from upright by this many degrees
QVR_CVAR(vr_toolgun_laser_size, "0.3", CVAR_ARCHIVE | QVR_OWN)  // ... the other hand's laser at it: its width and its spot, times the menus' laser's
QVR_CVAR(vr_toolgun_physgun_wrist, "1", CVAR_ARCHIVE | QVR_OWN) // the physgun turns what it holds as the gun's hand turns (and the body: it keeps its way to you); 0: only the sticks turn it
QVR_CVAR(vr_toolgun_physgun_ragdoll_force, "4", CVAR_ARCHIVE) // ... that spring's most pull, times the ragdoll's weight
QVR_CVAR(vr_toolgun_snap, "15", CVAR_ARCHIVE | QVR_OWN)         // X/A held, what the physgun holds turns in steps of this many degrees (its angles snapped); 0: never
QVR_CVAR(vr_toolgun_screen_scale, "0.02", CVAR_ARCHIVE | QVR_OWN) // the gun's screen (the tool's name): its letters' size (a character 8 times this, units); 0: none
QVR_CVAR(vr_toolgun_screen_up, "3.2", CVAR_ARCHIVE | QVR_OWN)     // ... how far over the hand (units)
QVR_CVAR(vr_toolgun_brush_mode, "0", CVAR_ARCHIVE | QVR_OWN)      // the Brush tool's trigger: 0 create (drag a box), 1 move, 2 resize (a face's handle), 3 paint (the texture chosen), 4 copy, 5 delete, 6 rotate (turn the hand)
QVR_CVAR(vr_toolgun_brush_grid, "8", CVAR_ARCHIVE | QVR_OWN)      // ... its grid (units: corners, moves and sizes snap to it)
QVR_CVAR(vr_toolgun_brush_paint_all, "1", CVAR_ARCHIVE | QVR_OWN) // ... painting textures the whole brush (0: the face shot)
QVR_CVAR(vr_toolgun_brush_shape, "0", CVAR_ARCHIVE | QVR_OWN)     // ... what Create makes in the box dragged: 0 a box, 1 a wedge (rising away from the gun), 2 a cylinder, 3 a pyramid
QVR_CVAR(vr_toolgun_brush_sides, "8", CVAR_ARCHIVE | QVR_OWN)     // ... a cylinder's or pyramid's sides (3..12)
QVR_CVAR(vr_toolgun_armed_kind, "0", CVAR_ARCHIVE | QVR_OWN)      // the spawn panel's Armed Humanoid page: its kind (QC vr_armedmon.qc's row: 0 grunt, 1 enforcer, ...)
QVR_CVAR(vr_toolgun_armed_weapon, "0", CVAR_ARCHIVE | QVR_OWN)    // ... its right hand's weapon (the "weapon" key: 0 random from the pool, -1 unarmed, else the weapon's code)
QVR_CVAR(vr_toolgun_armed_weapon2, "0", CVAR_ARCHIVE | QVR_OWN)   // ... its left hand's ("weapon2": 0 none; a one-handed weapon, with a one-handed one in the right)
QVR_CVAR(vr_toolgun_armed_armor, "0", CVAR_ARCHIVE | QVR_OWN)     // ... its armour (vr_agarmor.qc VR_AgArmor_Toolgun): 0 none, 1 green, 2 yellow, 3 red, 4 one of them at random
QVR_CVAR(vr_toolgun_armed_infected, "0", CVAR_ARCHIVE | QVR_OWN)  // ... what it is infected with: a row of QC's VR_INFECT_ROWS (0 none; killed, it bursts and rises as that monster)
QVR_CVAR(vr_toolgun_armed_elite, "0", CVAR_ARCHIVE | QVR_OWN)  // ... 1: an elite (QC vr_attrs.qc: much faster fire, reaction, aim and melee, 1.25x steps, shrugs pains; its own dye)
QVR_CVAR(vr_toolgun_armed_altammo, "0", CVAR_ARCHIVE | QVR_OWN) // ... 1: its weapons loaded with their alternative ammo where they have one (lava nails, multi rockets and grenades, plasma: vr_armedgrunt_altammo.cpp); 0: never (no roll)
QVR_CVAR(vr_toolgun_armed_pieces, "1", CVAR_ARCHIVE | QVR_OWN)    // ... its armour's pieces: 0 the cuirass and the helmet, 1 all ten, 2 random (the cuirass, the helmet and some of the rest)
QVR_CVAR(vr_toolgun_beast_armor, "5", CVAR_ARCHIVE | QVR_OWN)     // the spawn panel's Monsters page: a beast's armour (the rottweiler, ogre, scrag, fiend: VR_AgArmor_Toolgun's 0-4 as vr_toolgun_armed_armor; 5 as the skill rolls, the skill's roll held otherwise)
QVR_CVAR(vr_toolgun_beast_pieces, "1", CVAR_ARCHIVE | QVR_OWN)    // ... its pieces: 0 the core (its cuirass group and its helmet), 1 all its pieces, 2 random (the core and some of the rest)
QVR_CVAR(vr_toolgun_armed_tiles,"0", CVAR_ARCHIVE | QVR_OWN)    // 1: the Monsters tab also lists the Armed Grunt and Armed Enforcer tiles for each weapon (the page replaces them)
// Permanent entities (vr_permanent.cpp; docs/vr-port/TOOLGUN.md, "Permanent entities"): the toolgun's spawns kept in a
// companion file for the map (quakevr/<dir>/<game>/<map>.ent), spawned with it at every load.
QVR_CVAR(vr_toolgun_permanent, "0", CVAR_NONE)          // the spawn panel's Permanent switch: 1 each spawn is also written to the map's companion file
QVR_CVAR(vr_toolgun_permanent_load, "1", CVAR_ARCHIVE)  // 1: a map's companion file's entities are spawned with it (0: the maps as they are)
QVR_CVAR(vr_toolgun_permanent_dir, "permanent", CVAR_NONE) // debug: the companion files' folder under quakevr/ (the tests' own: permanent_test)
QVR_CVAR(sv_toolgun_permanent_remote, "0", CVAR_ARCHIVE | QVR_RULE) // (systool) 1: a remote player's toolgun may write the host's permanent entities (its Permanent spawns, removes and moves in quakevr/permanent/<map>.ent); 0 (default) the host's players only (vr_toolgun_pick.inc permanentWrites)
QVR_CVAR(vr_toolgun_brush_texlock, "1", CVAR_ARCHIVE | QVR_OWN)   // ... Rotate turns the textures with the faces (0: each face gets the world's alignment)

// Runtime brushes (vr_brushes.cpp; docs/vr-port/BRUSH_TOOL.md): boxes made in the game, the map's kind of geometry.
QVR_CVAR(vr_brush_shade, "1", CVAR_ARCHIVE)             // their faces' flat light shaded by their way (the top full, the sides 0.8, the bottom 0.55); 0: all as the light there
QVR_CVAR(vr_brush_bake, "1", CVAR_ARCHIVE)              // their faces' light baked in the game from the map's lights (shadows, lightstyles, sun; vr_brushlight.cpp), a few ms a frame; 0: the flat light where each face is
QVR_CVAR(vr_brush_bake_report, "0", CVAR_NONE)                // ... each bake said on the console (tests)
QVR_CVAR(vr_brush_bake_world, "1", CVAR_ARCHIVE)        // geomodrelight: the world's own light round a carve made again (light through the hole, shadows gone or new), nearest the crater first, faded in (vr_worldrelight.cpp); 0: the map's light as compiled
QVR_CVAR(vr_brush_autoload, "0", CVAR_ARCHIVE)         // a map started (not a saved game) gets the brushes of its brush file (vr_brush_save: <game folder>/brushes/<map>.brushes)

// Flatscreen play (-flatscreenmode; vr_flatplay.cpp, docs/vr-port/FLATPLAY.md): the VR gameplay played on the desktop
// screen, driven by the mouse and keyboard. None of it is archived: the mode follows the command line, and the game runs
// exactly as before without the flag.
QVR_CVAR(vr_flatplay, "0", CVAR_NONE)                   // 1 while the mode runs (the flag given and no headset session): set by the engine every frame, read by the game code (QC vr_flatplay) for the controls it takes over
QVR_CVAR(vr_flatplay_debug, "0", CVAR_NONE)             // each frame's flatscreen pose: the aim, the hands, the punch, what the keys did
QVR_CVAR(vr_flat_crouch_trace, "0", CVAR_NONE)          // N: the next N frames print the crouch's eye and hand heights (flatcrouch: lines) and the drawn main gun in the view (flatcrouchdrawn:), then the biggest step either took against what the ease allows (and, on its sights throughout, the gun's: flatcrouchsight:), and it goes back to 0 (Debug > Tests > Flat Crouch Trace)
QVR_CVAR(vr_flat_pitch_up, "85", CVAR_ARCHIVE)          // flatscreen look: how far up the view may look, in degrees from straight ahead (0..90; 90: all the way up, as the plain game's cl_minpitch -90 allowed it). Only the flatscreen view is bounded this way (vr_flatplay.cpp VR_FlatPitchClamp, Quake/cl_main.c): plain and headset play keep cl_maxpitch / cl_minpitch as they were
QVR_CVAR(vr_flat_pitch_down, "85", CVAR_ARCHIVE)        // the same, looking down (0..90; 90: all the way down, as the plain game's cl_maxpitch 90 allowed it)
QVR_CVAR(vr_flat_crouch_fire, "0", CVAR_ARCHIVE)        // the crouch keys (vr_flat_key_crouch: C, Left Ctrl) and their binds: 0 (the default) while flatscreen play runs they only crouch -- their binds do not run (VR_FlatKeyOwned, as every flat key's; Quake/default_cfg.h binds CTRL +attack), the binds themselves untouched; 1: they keep their binds, so holding Ctrl crouches and fires
QVR_CVAR(vr_flat_crouch_swim, "1", CVAR_ARCHIVE)        // flatscreen play, in water: 1 (the default) the crouch keys (vr_flat_key_crouch) also swim down, as C's +movedown did before C crouched; 0 they only crouch
QVR_CVAR(vr_flat_block_ads_reload, "1", CVAR_ARCHIVE)
QVR_CVAR(vr_flat_lighter_pitch, "5", CVAR_ARCHIVE)
QVR_CVAR(vr_flat_lighter_yaw, "-25", CVAR_ARCHIVE)
QVR_CVAR(vr_flat_lighter_roll, "-10", CVAR_ARCHIVE)
QVR_CVAR(vr_flat_aim_mode, "0", CVAR_ARCHIVE)           // the right mouse button's ironsight (one weapon held, either hand, the other hand empty: vr_flatsight.cpp): 0 held while the button is held, 1 a press turns it on and the next off
QVR_CVAR(vr_flat_zoom_centre, "0.5", CVAR_ARCHIVE)      // the zoom-only aim (fsight_mode 1, vr_flat_aim_zoom): the gun is brought this share of the way sideways to the middle of the screen as the view narrows (0 stays in its pose .. 1 under the crosshair), raised and pushed out by vr_flat_zoom_up / _fwd, over vr_flat_zoom_time; the shot still goes through the crosshair (vr_flatsight.cpp zoomCentre)
QVR_CVAR(vr_flat_zoom_visor, "0.5", CVAR_ARCHIVE)       // the zoom-only aim: a visor zoom look over the view while zoomed (the lens edge tinted and lined, a thin frame round the middle, a shimmer and a scan as it engages): strength (0 off .. 1; flat-screen only, the flat look's pass, vr_flatlook.cpp)
QVR_CVAR(vr_flat_aim_zoom, "-1", CVAR_ARCHIVE)          // the right mouse button's aim: -1 each gun's own (weapons.txt fsight_mode: the ironsight, or zoom for the guns with no sights to look down), 0 every gun's ironsight, 1 every gun zooms (the view narrows as in the ironsight, the gun stays in its pose and the crosshair stays)
QVR_CVAR(vr_flat_route_seen, "-1", CVAR_NONE)           // test aid: vr_flat_route_probe's bits (the mouse's routing by what the hands hold; vr_flatitems_test 10)
QVR_CVAR(vr_flat_aim_sens, "1", CVAR_ARCHIVE | QVR_OWN)           // the look's speed in the flatscreen ironsight (mouse, gyro, stick; vr_flataimsens.cpp): times this on top of the field of view's own slowing (vr_flat_aim_sens_match), blended in with the travel (0.05..5; 1: none)
QVR_CVAR(vr_flat_aim_sens_match, "0", CVAR_ARCHIVE)     // the ironsight's monitor distance match (vr_flataimsens.cpp): a mouse move that puts a point this many half screen heights from the centre on the crosshair at hipfire does it sighted too (0..4; 0: the centre, the zoom's tangent ratio; 1.33 the 4:3 edge, Battlefield's uniform aiming; 1.78 the 16:9 edge)
QVR_CVAR(vr_flat_key_swap, "3 YBUTTON_ALT", CVAR_ARCHIVE)           // the key that swaps what the two hands hold (impulse 48, QC VR_FlatSwapHands), by its bind name ("3", "x", ...; "" none); read from the keyboard's state like F and H (3 was the third weapon's slot key: in the mode the weapons are reached with 1, 2 and the wheel)
QVR_CVAR(vr_flat_key_shove, "mouse5 YBUTTON", CVAR_ARCHIVE)   // the key that shoves (an open hand pushed out in front of you: the headset's one-hand shove, QC vr_melee_bash.qc VR_FlatShove), by its bind name; "" none
QVR_CVAR(vr_flat_shove, "1", CVAR_ARCHIVE | QVR_PREF)            // flatscreen play: 1 the shove key shoves; 0 it does nothing
QVR_CVAR(vr_flat_shove_cooldown, "0.4", CVAR_ARCHIVE) // seconds after a shove before the key shoves again (a press meanwhile does nothing)
QVR_CVAR(vr_flat_shove_push, "0.6", CVAR_ARCHIVE)     // how hard it throws what it reaches back, times the headset's one-hand shove (vr_shove_push_onehand); the front kick's push is this times vr_flat_kick_push too (0.6: his words 2026-12-01, kicked dogs flew 7-8 m; 1 before)
QVR_CVAR(vr_flat_shove_damage, "1", CVAR_ARCHIVE)     // its damage, times the headset's one-hand shove's
QVR_CVAR(vr_flat_shove_reach, "1.15", CVAR_ARCHIVE)   // how far ahead of the hand it reaches, times the headset shove's (VR_BASH_REACH; 1.15: his notes 2026-11-08, 15% more lenient)
QVR_CVAR(vr_flat_shove_wind_time, "0.06", CVAR_ARCHIVE) // seconds the shove's windup takes: the hands drawn back, the palms turning to the target (0..1; until 2026-11-10 a share of vr_flat_shove_time 0.4)
QVR_CVAR(vr_flat_shove_push_time, "0.06", CVAR_ARCHIVE) // seconds the push out takes; the shove lands at its end (0.02..0.5)
QVR_CVAR(vr_flat_shove_hold_time, "0.04", CVAR_ARCHIVE) // seconds the hands stay out after it (0..0.5)
QVR_CVAR(vr_flat_shove_recover_time, "0.16", CVAR_ARCHIVE) // seconds the hands take back to where they were (0.05..1); the cooldown is at least the four together
QVR_CVAR(vr_flat_shove_anim_reach, "32", CVAR_ARCHIVE) // units the hand pushes out ahead of where it rests (the animation only; 0..96; 64: his value 2026-11-08, was 14)
QVR_CVAR(vr_handsource_gate, "1", CVAR_ARCHIVE)        // 1: hand motion the game makes up (the flat-screen look, a lean, the wall tilt: vr_handsource.cpp) triggers no gesture (a swing, a flick, a pry); 0: every motion does, as before (a test's comparison, a way back)
QVR_CVAR(vr_handsource_force, "0", CVAR_NONE)         // test aid: 1 marks both hands' motion synthesized every frame (as the flat-screen pose's), in a headset too: no gesture may fire on it (vr_handsource.cpp; crawl_test.py)
QVR_CVAR(vr_handsource_debug, "0", CVAR_NONE)         // 1: prints each hand's motion source as it changes (vr_handsource.cpp: tracked, synthesized, action; motion-triggered gestures read tracked and action motion only)
QVR_CVAR(vr_flat_key_bullettime, "z RSHOULDER_ALT", CVAR_ARCHIVE)     // the key that starts and stops bullet time (the gadget tap's rules: vr_bullettime_trigger_cooldown, the meter, the cooldown), by its bind name; "" none
QVR_CVAR(vr_flat_key_grab, "mouse4 DPAD_RIGHT", CVAR_ARCHIVE)      // the key that force-grabs what the view is pointed at (impulse 46: the dominant hand when both are empty, else the empty one), by its bind name; "" none (mouse 4: the side button the shove (mouse 5) leaves; was R, before that E)
QVR_CVAR(vr_flat_grab_preview, "1", CVAR_ARCHIVE)      // flatscreen play: 1 what the grab key (mouse 4) would take now glows with the force grab's outline, as an open hand's aim shows it in the headset (QC VR_Forcegrab_FlatPreview); 0 no preview
QVR_CVAR(vr_flat_key_reload, "r XBUTTON", CVAR_ARCHIVE)         // the key that reloads (impulse 55: every hand whose gun's clip has room and whose ammo has rounds; vr_flatreload.cpp, QC vr_flatreload.qc), by its bind name; "" none
QVR_CVAR(vr_flat_key_ammo, "n XBUTTON_ALT", CVAR_ARCHIVE)           // flat-screen (N; B until 2026-11-25, his words): the key that switches the main hand's weapon to its other ammo (impulse 43, as the headset's weapon button: QC ToggleSecondaryAmmo: the rocket and grenade launchers' multi-rockets and -grenades, the thunderbolt's plasma, the hell knight's sword...; nothing for one without); not with the toolgun in hand (N is its adjust key there), by its bind name; "" none
QVR_CVAR(vr_flat_key_pull, "h BBUTTON_ALT", CVAR_ARCHIVE)           // flatscreen Grab / Pull key (H; replaces retired vr_flat_key_drop, which merged into B): uses every available empty hand to grab physics props, crates, ragdolls, gibs in front of the player (Toggle by default, or Hold via vr_flat_grab_hold); by its bind name; "" none
QVR_CVAR(vr_flat_1h_dagger, "1", CVAR_ARCHIVE | QVR_PREF)  // flatgrip3 (his flat item 7, 2026-11-26): flatscreen, a dagger is always held in one hand: no two-handed stance, the free hand never takes its grip, nor joins it stuck in a body (0: as any blade; vr_flatplay.cpp oneHandOnly)
QVR_CVAR(vr_flat_1h_axe, "1", CVAR_ARCHIVE | QVR_PREF)     // flatgrip3: the same for the axes (the axe, AD's Shadow Axe, MG3's super axe): "2H poses for axes are a bit awkward, I would prefer them to always be held 1H like daggers"
QVR_CVAR(vr_flat_overhand_both, "1", CVAR_ARCHIVE | QVR_OWN)  // flatfeedback 2026-11-26 (flatmelee6): flatscreen quick melee (V) with both hands empty: 1 both fists' two-handed overhead blow, raised and brought down together, one hit (vr_flat_overhand_2h_*; the client's own: the move tells the server, .handsynth 256); 0 the one-fist overhand blow (vr_flat_overhand)
QVR_CVAR(vr_flat_grab_hold, "0", CVAR_ARCHIVE | QVR_OWN)  // flatscreen Grab / Pull key (H, vr_flat_key_pull) mode (his own: the client picks the impulse it sends, the server never reads it): 0 Toggle (default: press to grab, press again to release); 1 Hold (hold to grab and carry, let go to release)
QVR_CVAR(vr_flat_drag_slowdown, "0.55", CVAR_ARCHIVE | QVR_RULE) // flatscreen play: extra walk-speed reduction (0..0.90) while dragging heavy props or bodies via Grab / Pull (H) so keyboard movement does not outrun the grab spring; 0 uses only vr_carry_drag
// The holsters' number keys (his words 2026-11-22; vr_flat_holsters on only: off, 1 .. 7 pick weapons as before; vr_flatplay.cpp
// pollKeysFlat, QC vr_flatholster.qc VR_FlatHolster_Cycle / _Put). "Left" and "right" as the holster menu's: the off hand, the main hand.
QVR_CVAR(vr_flat_key_cycle_left, "1 LSHOULDER", CVAR_ARCHIVE)     // the key that cycles the left hand through the holstered weapons, holster order, then the empty hand (impulse 86); by its bind name; "" none
QVR_CVAR(vr_flat_key_cycle_right, "2 RSHOULDER", CVAR_ARCHIVE)    // the same for the right hand (impulse 87); by its bind name; "" none
QVR_CVAR(vr_flat_key_holster_left, "4", CVAR_ARCHIVE)   // the key that puts the left hand's weapon in a free holster (the one it came from, else the nearest on its side; impulse 88); by its bind name; "" none
QVR_CVAR(vr_flat_key_holster_right, "5", CVAR_ARCHIVE)  // the same for the right hand (impulse 89); by its bind name; "" none
QVR_CVAR(vr_flat_key_drop_left, "6", CVAR_ARCHIVE)      // the key that drops what the left hand holds (impulse 78: the holster menu's left DROP); by its bind name; "" none
QVR_CVAR(vr_flat_key_drop_right, "7", CVAR_ARCHIVE)     // the same for the right hand (impulse 79); by its bind name; "" none
QVR_CVAR(vr_flat_key_grenade, "g DPAD_DOWN", CVAR_ARCHIVE)        // the quick grenade key (impulse 57, QC vr_flatgrenade.qc; vr_flatgrenade.cpp): a free hand fetches the back pouch's grenade, the fire button arms it, held winds up, let go throws; by its bind name; "" none
QVR_CVAR(vr_flat_key_throw, "b DPAD_LEFT", CVAR_ARCHIVE)          // the unified throw / drop key (B; impulse 39 down, 40 up; QC vr_flatgrenade.qc "The throw key"; vr_flatgrenade.cpp): a quick tap (< vr_flat_throw_tap_time) drops what a hand holds (gentle short toss) or lets go of an embedded blade; held longer, winds up behind the shoulder and throws the held weapon or H-grabbed prop/crate/ragdoll/gib along the crosshair; by its bind name; "" none
QVR_CVAR(vr_flat_grenade, "1", CVAR_ARCHIVE)            // flat-screen play: 1 the quick grenade key (vr_flat_key_grenade) takes a grenade from the pouch; 0 it does nothing
QVR_CVAR(vr_flat_grenade_arm_mode, "1", CVAR_ARCHIVE | QVR_PREF)   // the quick grenade's fire button: 1 a press arms it (its fuse runs), the next press held winds up the throw and its release throws; 0 one press: it arms, held winds up, let go throws
QVR_CVAR(vr_flat_grenade_debug, "0", CVAR_NONE)         // 1: the quick grenade's drawn hand printed step by step (flatgren: ...; vr_flatgrenade.cpp); developer 1 prints the game's side (flat grenade: ...)
QVR_CVAR(vr_flat_swap_anim, "1", CVAR_ARCHIVE)          // flat-screen play: 1 the swap key's hands meet, swap and go back (vr_flatswap.cpp: vr_flat_swap_in / _out / _gap); 0 the swap at once, as before
QVR_CVAR(vr_flat_swap_debug, "0", CVAR_NONE)            // 1: the hand swap's animation printed step by step (flatswap: ...; vr_flatswap.cpp)
QVR_CVAR(vr_flat_swap_seen, "-1", CVAR_NONE)            // test aid: how the last swap key press was drawn (vr_flatswap.cpp): 0 at once (nothing drawn), 1 the hands met, 2 a weapon in both hands (release, pass, attach); QC vr_flatswap_test
QVR_CVAR(vr_flat_swap_vis_faults, "-1", CVAR_NONE)      // test aid: the watch through the last swap key press (vr_flatswap.cpp, vr_flatswap_vis_report): its faulty frames (a hand or the weapon not drawn, the weapon off the screen, a hand dipping off it, not a number); -1 while watching; QC vr_flatswap_test 3
QVR_CVAR(vr_flatswap_test, "0", CVAR_NONE)              // -flatscreenmode only: the swap key with every two-handed weapon and with carried things (vr_flatswap_test.qc; Debug > Tests > Flat Swap)
QVR_CVAR(vr_flat_reload, "1", CVAR_ARCHIVE | QVR_RULE)             // flat-screen play reloads: every gun has its clip, filled from the ammo by the hip-holster reload (VR's Reloading: Hip Holsters), started by R or vr_flat_autoreload; 0: no clips, every shot from the ammo (as before 2026-11-08)
QVR_CVAR(vr_flat_attach_debug, "0", CVAR_NONE)         // 1: the flat-screen Attach key's trip printed step by step (flatattach: ...; vr_flatattach.cpp)
QVR_CVAR(vr_flat_reload_debug, "0", CVAR_NONE)         // 1: the flat-screen reload's drawn trip printed step by step (flatreload: ...; vr_flatreload.cpp)
QVR_CVAR(vr_flat_reload_pose, "-1", CVAR_NONE)         // test aid: 0..1 holds the main hand that far on the way to its hip holster, muzzle down, with no reload (-1 off): a hand at the holster that must not reload
QVR_CVAR(vr_flat_ssg_break, "1", CVAR_ARCHIVE | QVR_PREF)          // flat-screen play with clips (vr_flat_reload): the super shotgun fired empty breaks open by itself (vr_flat_ssg_break_delay later), its spent shells thrown out, and can't fire until a reload closes it (his words 2026-11-10); 0: as before (its shells out at the hip)
QVR_CVAR(vr_flat_mag_eject, "1", CVAR_ARCHIVE | QVR_PREF)          // the same: a magazine gun (nailgun, super nailgun, thunderbolt, nail pistol) fired empty drops its magazine (VR's physical one, vr_flat_mag_eject_delay later); the reload seats a new one at the hip
QVR_CVAR(vr_flat_revolver_eject, "1", CVAR_ARCHIVE | QVR_PREF)     // the same: the revolver fired empty swings its cylinder out by itself (vr_flat_revolver_open_delay later), its spent shells thrown out, and dry-clicks out; a reload with shells left swings it out as it starts; home after the rounds go in (vr_flat_reload_close_delay)
QVR_CVAR(vr_flat_autoreload, "0", CVAR_ARCHIVE | QVR_PREF)        // flat-screen play: 1: a gun whose clip is empty reloads by itself (when its ammo has rounds); 0 (default since 2026-11-09, his call): only R reloads
QVR_CVAR(vr_flat_proc_reload, "1", CVAR_ARCHIVE | QVR_RULE)       // flat-screen play (flatprocreload, his words 2026-11-28): 1: the shotgun held in one hand, the other empty, reloads as a headset does: the free hand takes taped pairs from the ammo pouch (shown) to its port until it is full (vr_flatprocreload.cpp, QC vr_flatreload.qc; Tunables > Flatscreen > Procedural Reload); 0: the timed trip to the hip (vr_flat_reload_*). Dual wielding: vr_flat_dual_reload. The host's value holds (the server decides, the client follows its bit)
QVR_CVAR(vr_flat_dual_reload_test_cut, "0", 0)                  // dualreload's tests: the dual reload's step N (1 put, 2 first reload, 3 pause, 4 swap, 5 second reload, 6 pause, 7 draw back, 8 draw the other back) interrupted once as it runs (its reload cancelled as a punch cancels it; a trip or pause as a shot), then back to 0 (QC vr_flatdualreload.qc)
QVR_CVAR(vr_flat_dual_reload, "1", CVAR_ARCHIVE | QVR_RULE)       // flat-screen play (dualreload, his words 2026-11-28): 1: R with a gun in each hand (the procedural reload and the holsters on) holsters one gun, the free hand reloads the other by the procedural reload, then the other the same way, each gun back in its own hand (QC vr_flatdualreload.qc); needs a free holster (else refused, a word); 0: both guns' timed trips to the hip as before. The host's value holds
QVR_CVAR(vr_flat_proc_reload_debug, "0", CVAR_NONE)  // 1: the flat-screen procedural reload's hand printed step by step (flatprocreload: ...; vr_flatprocreload.cpp); 2: and the gun as drawn each frame (fprl_trace: ...)
QVR_CVAR(vr_flat_prl_lock, "0", CVAR_NONE)           // the procedural reload held at a keyframe's pose to tune it (prlfix; reloadsys: any key): N the end of key N of the gun's reload (vr_reloadsys.hpp), -1 the scrub (vr_flat_prl_scrub), 0 off
QVR_CVAR(vr_flat_prl_scrub, "0", CVAR_NONE)          // with vr_flat_prl_lock -1: the share of one pass through the reload's keys held (0 its start .. 1 its end)
QVR_CVAR(vr_reload_file, "data/reloads.txt", CVAR_NONE) // debug (vr_reloadsys.cpp): the procedural reloads' keyframes' file under quakevr/ (the tests' own)
QVR_CVAR(vr_flat_prl_hold, "0", CVAR_NONE)           // a test aid (reloadstudio2): a real procedural reload held at the end of key N (from 1) of its gun's reload until set back to 0, its item kept in the hand (the studio-vs-game pose check: vr_flatprocreload_pose); 0 off
QVR_CVAR(vr_flat_prl_path, "0", CVAR_NONE)           // a test aid (flatfix4): the procedural reload's free hand's path printed every frame (fprl_path: ...), from the trip's start until it holds the gun's 2H grip again (or a second after the trip, none); 2 also a screenshot every 4th frame from the reload's end (16, for a frame strip); 0 off
QVR_CVAR(vr_flat_prl_posetrace, "0", CVAR_NONE)      // a test aid (reloadstudio4): the procedural reload's pose sample printed every frame of a trip or the lock (fprl_trace: key, share, the free hand placed and drawn off the gun hand, the grasp's palm, the hands in the body's frame); 0 off
QVR_CVAR(vr_flat_prl_lock_t, "1", CVAR_NONE)          // a test aid (reloadstudio4): the share of the locked key (vr_flat_prl_lock N) the lock holds the hands at (0 its start .. 1 its end, the default)
QVR_CVAR(vr_flat_prl_lock_open, "-1", CVAR_NONE)      // a test aid and studio preview (reloadstudio5): the lock's super shotgun or revolver before its first key: -1 as the gun is (the server's), 0 shut, 1 broken open / swung out (the first key then starts from the open pose, as a real reload of an open gun does)
QVR_CVAR(vr_agrunt_dazzle_head, "6", CVAR_NONE)       // the dazzle shield (the engine's pose): its weapons kept this far from its head's middle (the grunt's units, scaled by its kind's arm; ROUND26.md "dazzle4"); 0 off
QVR_CVAR(vr_agrunt_dazzle_clear, "1", CVAR_NONE)      // the dazzle shield on each client: 1 its drawn weapons' surfaces kept out of its drawn head (the least turn of the hand at its wrist, the shielding forearm never moved, the gun hand's slid when 40 degrees at its wrist are not enough; eased; ROUND26.md "dazzle5"); 0 off (still measured: the Dazzle Studio sweep's "uncorrected"); 2 on, each correction printed every frame ("dazzleclear ...")
QVR_CVAR(vr_flat_prl_test_miss, "0", CVAR_NONE)      // the tests' blocked port: units the procedural reload's hand stops short of the port (out of its opening), so the round never goes in and the failsafe cancels
QVR_CVAR(vr_flat_key_lean_left, "q", CVAR_ARCHIVE)      // the key that leans left (vr_flat_lean; vr_flatmove.cpp), by its bind name; "" none
QVR_CVAR(vr_flat_key_lean_right, "e", CVAR_ARCHIVE)     // the key that leans right, by its bind name; "" none
QVR_CVAR(vr_flat_key_flycam, "F8", CVAR_ARCHIVE)        // the key that turns the fly camera on and off (vr_flat_flycam_toggle; vr_flycam.cpp), by its bind name; "" none
QVR_CVAR(vr_flat_key_toolgun, "F7", CVAR_ARCHIVE)        // the key that puts the toolgun in the right hand, and again gives back what that hand held (impulse 49; vr_flatplay.cpp toolgunKeys), by its bind name; "" none
QVR_CVAR(vr_flat_key_toolgun_menu, "mouse3", CVAR_ARCHIVE) // with the toolgun in hand: the key that opens and closes its panel on the screen (the mouse moves its cursor, the left button clicks, Esc closes it too; vr_toolgun_panel.cpp drawFlat), by its bind name; "" none
QVR_CVAR(vr_flat_key_toolgun_adjust, "n", CVAR_ARCHIVE)  // (N with the ammo key, B until 2026-11-25: B throws) with the toolgun in hand: held, the headset's X/A on its hand (the physgun's angles snap; the mouse is the tool's instead of the view's: up/down pushes the held prop out/in (the brush's push, the scale tool's size), left/right turns it), by its bind name; "" none
QVR_CVAR(vr_flat_key_toolgun_slide, "ALT", CVAR_ARCHIVE) // (systool) with the toolgun's physgun holding something: held, the mouse slides the held prop left/right and lifts it up/down (the headset's other stick; vr_flat_toolgun_push_scale units a count) instead of turning the view, by its bind name; "" none. The other hand's fire freezes it (the headset's other trigger)
QVR_CVAR(vr_flat_toolgun_push_scale, "0.5", CVAR_ARCHIVE) // vr_flat_key_toolgun_adjust held: units the mouse's up/down pushes out or pulls in a count
QVR_CVAR(vr_flat_toolgun_turn_scale, "0.4", CVAR_ARCHIVE) // vr_flat_key_toolgun_adjust held: degrees the mouse's left/right turns the held prop a count (vr_toolgun_turn_axis's way)
QVR_CVAR(vr_flat_toolgun_panel_size, "0.75", CVAR_ARCHIVE) // flatscreen play: the toolgun panel's height on the window, a share of the window's (narrowed to fit its width)
QVR_CVAR(vr_flat_toolgun_panel_x, "0.5", CVAR_ARCHIVE)  // flatscreen play: the toolgun panel's middle across the window (0 left .. 1 right; kept on the window)
QVR_CVAR(vr_flat_toolgun_panel_y, "0.5", CVAR_ARCHIVE)  // flatscreen play: the toolgun panel's middle down the window (0 top .. 1 bottom; kept on the window)
QVR_CVAR(vr_flat_holsters, "1", CVAR_ARCHIVE | QVR_PREF)           // flatscreen play carries what a headset does: six holsters and two hands, the weapon keys doing nothing (3 swaps the hands), the wheel's button holding the holster menu (vr_flatholster.cpp, QC vr_flatholster.qc); 0: the number keys and the wheel cycle through every weapon collected, as before 2026-11-10
QVR_CVAR(vr_flat_key_lighter, "l", CVAR_ARCHIVE) // take and open the lighter or put it away
QVR_CVAR(vr_flat_key_flashlight, "f DPAD_UP", CVAR_ARCHIVE)     // the key that switches the flashlight (vr_flashlight_toggle; vr_flatplay.cpp pollKeysFlat), by its bind name; "" none (menu: Key Setup, Quake VR (flat screen))
QVR_CVAR(vr_flat_key_gearlights, "9", CVAR_ARCHIVE)    // the key that dims and lights the gear (vr_gear_lights_toggle: the visor, the guns' ammo screens; the wrist gadget's side button in VR), by its bind name; "" none (9: bound to nothing by default.cfg)
QVR_CVAR(vr_flat_key_attach, "j LSHOULDER_ALT", CVAR_ARCHIVE)        // weapon attachments (QC vr_attach.qc, impulse 52): the key that puts the attachment the other hand holds (a bayonet) on the gun in one hand, or takes the gun's off into the empty other hand, by its bind name; "" none
QVR_CVAR(vr_flat_kick, "1", CVAR_ARCHIVE | QVR_PREF)            // flatscreen play: the front kick (vr_flat_key_kick; vr_flatkick.cpp, the game's VR_FlatKick: the two-handed shove's blow, stronger, dearer, more often a knockdown; flatkick, his words 2026-12-01); 0 off
QVR_CVAR(vr_flat_key_kick, "mouse3", CVAR_ARCHIVE)    // the key that kicks (the front kick, vr_flat_kick), by its bind name; "" none. The middle mouse button since flatkick (his words 2026-12-01: "bound to MMB by default (replace the existing melee binding)"): the quick punch keeps V (vr_flat_key_punch); a key both list kicks
QVR_CVAR(vr_flat_kick_debug, "0", CVAR_NONE)          // kickspot (Debug > Show Front Kick Spot): 1 draws where the kick key pressed now would land (a ball the foot's size: green a body, yellow a wall or a prop, red nothing; cyan a stomp's body), the sweep's hull and the foot's path, and prints each kick's spot (vr_flatkick_spot.cpp)
QVR_CVAR(vr_flat_key_punch, "v RTHUMB", CVAR_ARCHIVE)  // (flatkick 2026-12-01: MMB left it for the front kick, vr_flat_key_kick) the key that punches with the right hand (vr_flatplay.cpp pollKeys: a fist thrown out; the fire buttons punch too), by its bind name; "" none. The middle mouse button too since flatmenu4 (his words 2026-11-28: "Now that TAB opens the inventory, consider a better default use for the MMB button"): a quick melee without leaving the mouse or the movement keys; not while the toolgun is in hand and its panel key (vr_flat_key_toolgun_menu, mouse3) is the same
QVR_CVAR(vr_flat_key_voicechat, "CAPSLOCK", CVAR_ARCHIVE) // multiplayer voice chat's push-to-talk key, held (vr_voicechat.cpp; flat play owns it, VR reads it too); by its bind name; "" none
QVR_CVAR(vr_flat_key_holster_menu, "TAB LTHUMB", CVAR_ARCHIVE) // flatscreen play: the holster menu's keys (bind names; "" none; how it opens and picks: vr_flat_holster_menu_mode); TAB too since flatmenu3 (his words 2026-11-28: one key for the menu, the bindings reminder and the level's stats: TAB's scoreboard is its level bar, vr_flat_holster_menu_levelbar). MMB (mouse3) left it with flatmenu4 for the quick punch (vr_flat_key_punch)
QVR_CVAR(vr_flat_holster_menu_mode, "0", CVAR_ARCHIVE) // flatscreen play: 0 hold the key, hover a button and let go: that button (let go over nothing: just closed; a left click while held clicks too, and then letting go only closes); 1 a press opens it, left clicks as many as wanted, the next press (or Esc) closes it (his words 2026-11-10)
QVR_CVAR(vr_flat_holster_menu_timescale, "0.3", CVAR_ARCHIVE) // flatscreen play: time's speed while the holster menu is open (bullet time's slow motion; 1 not slowed)
QVR_CVAR(vr_flat_holster_menu_blur, "6", CVAR_ARCHIVE)  // flatscreen play: the view's blur behind the holster menu and the weapon wheel (pixels at 1080p, 0 none)
QVR_CVAR(vr_flat_holster_menu_xhair_fade, "1", CVAR_ARCHIVE) // flatscreen play: how far the crosshair fades out while the holster menu is open (1 gone, 0 kept)
QVR_CVAR(vr_flat_holster_menu_size, "0.58", CVAR_ARCHIVE) // flatscreen play: the holster menu's height, a share of the window's (0.62 before flatmenu3: a little smaller, the level bar under it)
QVR_CVAR(vr_flat_holster_menu_levelbar, "1", CVAR_ARCHIVE) // flatscreen play: the level bar under the open holster menu (flatmenu3): the level's name, kills, secrets, skill and time (a deathmatch: the frags), TAB's old scoreboard in the menus' look; 0 none
QVR_CVAR(vr_flat_holster_menu_fade_time, "0.12", CVAR_ARCHIVE) // flatscreen play: seconds the holster menu takes to fade in or out (real time)
QVR_CVAR(vr_flat_holster_menu_cursor_speed, "1", CVAR_ARCHIVE) // flatscreen play: the holster menu's cursor speed (1: as the desktop's pointer)
QVR_CVAR(vr_flat_holster_menu_crt, "0.5", CVAR_ARCHIVE) // flatscreen play: the holster menu's screen's CRT look (scanlines, flicker; 0 none), as the visor's panels
QVR_CVAR(vr_weaponwheel, "0", CVAR_ARCHIVE)            // the headset's weapon wheel (vr_weaponwheel.cpp): holding vr_weaponwheel_button opens a wheel of the holsters round that hand, time slowed, the hand its cursor; let go on a slot: that hand takes it (as reaching there would); 0 off (the default since 2026-11-24, his note: flatscreen play has its own, vr_flat_wheel, on)
QVR_CVAR(vr_weaponwheel_button, "0", CVAR_ARCHIVE)     // the weapon wheel's button, held on either hand (that hand picks): 0 the upper face button (B, Y), 1 the stick's click, 2 the lower face button (A, X); its tap still does what it is bound to
QVR_CVAR(vr_weaponwheel_hold, "0.22", CVAR_ARCHIVE)    // the weapon wheel: seconds the button is held before it opens; a shorter press is a quick tap, the button's own (a magazine's eject, a dagger's grip), sent as it is let go (0.35 before 2026-11-24: his note, too lenient)
QVR_CVAR(vr_weaponwheel_timescale, "0.5", CVAR_ARCHIVE) // the weapon wheel: time's speed while it is open (bullet time's slow motion, single player; 1 not slowed)
QVR_CVAR(vr_weaponwheel_size, "16", CVAR_ARCHIVE)      // the weapon wheel's width (units; about 26 a metre): how far the hand moves to a slot
QVR_CVAR(vr_weaponwheel_distance, "3", CVAR_ARCHIVE)   // the weapon wheel: its middle this many units beyond the hand as it opens (away from the eyes), facing them
QVR_CVAR(vr_flat_wheel, "1", CVAR_ARCHIVE)             // flatscreen play (holsters on): holding 1 / 2 (vr_flat_key_cycle_left / _right) opens the weapon wheel where that hand is on the screen, time slowed, the mouse its cursor; let go on a slot: that hand takes it (a tap still cycles); 0: 1 / 2 only cycle, on the press, as before (his words 2026-11-23)
QVR_CVAR(vr_flat_wheel_hold, "0.15", CVAR_ARCHIVE)     // flatscreen play: seconds 1 / 2 are held before the weapon wheel opens (a shorter press cycles the hand when let go)
QVR_CVAR(vr_flat_wheel_size, "0.5", CVAR_ARCHIVE)      // flatscreen play: the weapon wheel's height, a share of the window's
QVR_CVAR(vr_flat_bind_panel, "1", CVAR_ARCHIVE)      // flatscreen play: the most used flat keys as key caps in a panel over the holster menu and the weapon wheel, and in the main menu left of its rows with Setup Bindings under it (vr_bindpanel.cpp; wheelui, his words 2026-11-28); with a gamepad the device last used, its bound buttons' glyphs and actions instead (bindpanel2); 0 none
QVR_CVAR(vr_menu_bind_panel_scale, "1.5", CVAR_ARCHIVE) // the menus' bindings reminder panel's letters, times 8 menu units at most (it shrinks to fit the room; two columns when too short for one; vr_menuui.cpp drawBindPanel; panelsize, his words 2026-11-28)
QVR_CVAR(vr_ctrlicons, "1", CVAR_ARCHIVE)            // texts that name a control ({btn:<id>}: VR Calibration's, the tutorial's boards and tips) show its button's glyph for the controller in use, as the bindings reminder (vr_ctrlicons.cpp; ctrlicons, his VR note 2026-12-04); 0 the text alone
QVR_CVAR(vr_wheel_bind_panel, "1", CVAR_ARCHIVE)     // the headset's weapon wheel: a panel above it with the detected controllers' pictures, each bound button's glyph and action beside it (vr_bindpanel.cpp; bindpanel2, his words 2026-11-28); 0 none
QVR_CVAR(vr_flat_holster_drop_ahead, "20", CVAR_ARCHIVE | QVR_PREF) // flatscreen play: how far ahead of him (units) a holster's DROP lays its weapon
QVR_CVAR(vr_flat_unload_volume, "0.8", CVAR_ARCHIVE) // flatscreen play: the holster menu's UNLOAD sound's volume (its rounds back into the pouch); 0 silent
QVR_CVAR(vr_flat_toolgun_cursor_speed, "1", CVAR_ARCHIVE) // flatscreen play: the toolgun panel's cursor speed (1: as the desktop's pointer, a mouse count a window pixel)
QVR_CVAR(vr_flat_flycam, "0", CVAR_NONE)                // flatscreen play's fly camera (vr_flycam.cpp): 1 the view flies free (mouse looks, W A S D, Space up, Ctrl down, Shift faster) while you stand exactly as you were, nothing of yours moving; 0 back in your eyes. Not saved; a headset ignores it
QVR_CVAR(vr_flat_flycam_pause, "1", CVAR_ARCHIVE)       // the fly camera: 1 the game is paused while it flies (single player, or a game this client's server runs alone); 0 the world runs on (you still stand still: no key reaches you). Multiplayer never pauses
QVR_CVAR(vr_flat_flycam_speed, "320", CVAR_ARCHIVE)     // the fly camera's speed, units a second
QVR_CVAR(vr_flat_flycam_accel, "1600", CVAR_ARCHIVE)    // the fly camera's acceleration and braking, units a second each second; 0 instant
QVR_CVAR(vr_flat_flycam_fast, "3", CVAR_ARCHIVE)        // the fly camera's speed with Shift held, times vr_flat_flycam_speed
QVR_CVAR(vr_flat_lean, "1", CVAR_ARCHIVE)             // flatscreen play: Q / E lean the view, the weapon and the body sideways round a corner (vr_flat_lean_*); 0 off
QVR_CVAR(vr_flat_lean_toggle, "0", CVAR_ARCHIVE)        // the lean keys: 0 lean while held; 1 a press leans, the next press of the same key (or the other's) stands straight
QVR_CVAR(vr_flat_lean_mouse, "1", CVAR_ARCHIVE)         // flatscreen play: 1 the mouse (and the stick, the gyro) turn the view along the screen as it is rolled -- leant, strafing, hit -- straight up is up the tilted screen; 0 Quake's yaw and pitch, the roll ignored (vr_flatmove.cpp VR_FlatLookTurn)
QVR_CVAR(vr_flat_slide, "1", CVAR_ARCHIVE | QVR_PREF)              // flatscreen play: crouching while running faster than vr_flat_slide_min slides (vr_flat_slide_*; vr_flatmove.cpp); 0 off
QVR_CVAR(vr_slide, "1", CVAR_ARCHIVE)                   // a headset slides too (on by default since his ask, 2026-11-21), the turning stick pulled straight down while running faster than vr_flat_slide_min (the flat slide's own: vr_flat_slide_*; vr_slide.cpp); 0 off (the stick's down is +movedown as ever)
QVR_CVAR(vr_slide_stick_threshold, "0.85", CVAR_ARCHIVE) // vr_slide: how far down the turning stick must be pulled (0.5..0.99 of its reach), from the middle
QVR_CVAR(vr_slide_stick_angle, "20", CVAR_ARCHIVE)      // vr_slide: within this many degrees of straight down (5..45; a turn swept round to it never counts)
QVR_CVAR(vr_slide_body, "1", CVAR_ARCHIVE)              // vr_slide: the drawn body takes the flat slide's pose (the trunk leant back, the legs out in front); 0 none
QVR_CVAR(vr_slide_legs, "1", CVAR_ARCHIVE)              // vr_slide_body: the hips and legs point the slide's way, the chest turned back to the tracked body's, as the flat slide's (vr_flat_slide_legs and its tunables; slide::legsTurnStep; his ask, 2026-11-21); 0 the legs face the tracked body
QVR_CVAR(vr_slide_camera, "1", CVAR_ARCHIVE)            // vr_slide: the view (the head, eyes, hands and body with it) eases down to the flat slide's eye height while sliding and back up after, on top of the tracked head (vr_slide.cpp viewDrop); 0 the view stays at the real head
QVR_CVAR(vr_slide_camera_time, "0.15", CVAR_ARCHIVE)    // vr_slide_camera: seconds (0.05..0.5) the view takes down and back up (95% of the way; critically damped, no overshoot)
QVR_CVAR(vr_walljump, "1", CVAR_ARCHIVE | QVR_RULE)     // wall jumps, flatscreen and headset (his ask 2026-12-01): jump pressed in the air by a wall bounces him off it (vr_walljump_*; vr_walljump.cpp); 0 off
QVR_CVAR(vr_walljump_debug, "0", 0)                     // prints each wall jump (its way in and out, the wall, the stamina, the sounds; vr_walljump.cpp) and its puff of dust (where, by the drawn foot's planted point); 2 and up: the flat step each frame; 3: a screenshot 0.15 s after each puff
QVR_CVAR(vr_flat_speed_fov, "1", CVAR_ARCHIVE | QVR_OWN)          // flatscreen play: faster than the run along the floor (a slide, a bunny hop chain) the view widens, eased (vr_flat_speed_fov_*; vr_flatspeedfov.cpp); 0 off
QVR_CVAR(vr_flat_speed_fov_max, "1.2", CVAR_ARCHIVE | QVR_OWN)    // the speed FOV: the field of view times this at vr_flat_speed_fov_top and faster (1..1.5)
QVR_CVAR(vr_flat_speed_fov_from, "350", CVAR_ARCHIVE)   // the speed FOV: none up to this speed along the floor (units/s; 320: the run, sv_maxspeed)
QVR_CVAR(vr_flat_speed_fov_top, "420", CVAR_ARCHIVE)    // the speed FOV: all of vr_flat_speed_fov_max from this speed (units/s), smoothstep between (400: a slide's start, the run and its boost; a bunny hop chain passes it)
QVR_CVAR(vr_flat_speed_fov_ease, "0.3", CVAR_ARCHIVE)  // the speed FOV: seconds (time constant) it widens over as the speed comes (0: at once)
QVR_CVAR(vr_flat_slide_fov_bonus, "0.15", CVAR_ARCHIVE)    // the speed FOV: added to its multiplier while sliding, on top of the speed's (0..0.5; 0.04 takes a level slide to about x1.1)
QVR_CVAR(vr_flat_speed_fov_ease_out, "0.3", CVAR_ARCHIVE) // the speed FOV: seconds (time constant) it narrows back over as the speed goes (landing, stopping; 0: at once)
QVR_CVAR(vr_flat_mantle_fov_bonus, "0.06", CVAR_ARCHIVE)    // the speed FOV: added to its multiplier while mantling (0..0.5; 0 none; 0.06: 40% of the slide's vr_flat_slide_fov_bonus; vr_flatspeedfov.cpp)
QVR_CVAR(vr_flat_mantle_fov_ease, "0.15", CVAR_ARCHIVE)     // the mantle's FOV kick: seconds (time constant) it widens over as a mantle starts (0: at once)
QVR_CVAR(vr_flat_mantle_fov_ease_out, "0.25", CVAR_ARCHIVE) // the mantle's FOV kick: seconds (time constant) it narrows back over after the mantle (0: at once)
QVR_CVAR(vr_flat_tp, "0", CVAR_ARCHIVE)                 // flatscreen play: 1 an over-the-shoulder third-person camera (vr_flat_tp_*; vr_flattp.cpp, FLATPLAY.md "The third-person camera"); 0 his own eyes, as before. A headset ignores it
QVR_CVAR(vr_flat_tp_back, "56", CVAR_ARCHIVE)           // the third-person camera: units behind the eye, along the look (0..200)
QVR_CVAR(vr_flat_tp_right, "16", CVAR_ARCHIVE)          // the third-person camera: units out to the shoulder's side (0..64; vr_flat_tp_side picks the shoulder)
QVR_CVAR(vr_flat_tp_up, "6", CVAR_ARCHIVE)              // the third-person camera: units above the eye, in the look's frame (-64..64)
QVR_CVAR(vr_flat_tp_fov, "1", CVAR_ARCHIVE)           // the third-person camera: the field of view times this while it is out (0.5..1.5; 1 the view's own)
QVR_CVAR(vr_flat_tp_probe, "8", CVAR_ARCHIVE)           // the third-person camera: its collision ball's radius, units (0..16): it stops this far short of a wall, past the near plane's corners
QVR_CVAR(vr_flat_tp_ease_out, "0.35", CVAR_ARCHIVE)     // the third-person camera: seconds (time constant) it eases back out over after a wall pulled it in (0: at once); in is always at once
QVR_CVAR(vr_flat_tp_shoulder_holsters, "0", CVAR_ARCHIVE)
QVR_CVAR(vr_flat_tp_side, "0", CVAR_ARCHIVE)            // the third-person camera: 0 over the right shoulder, 1 over the left
QVR_CVAR(vr_flat_tp_auto_swap, "1", CVAR_ARCHIVE)       // the third-person camera: 1 the near shoulder's side blocked (a wall at that side) and the other clearer, it moves to the other shoulder, and back when clear; 0 never
QVR_CVAR(vr_flat_tp_ease_side, "0.2", CVAR_ARCHIVE)     // the third-person camera: seconds (time constant) a shoulder swap takes (0: at once)
QVR_CVAR(vr_flat_tp_aim, "0", CVAR_ARCHIVE)             // the third-person camera while aiming down the sights: 0 into his own eyes over the ironsight's travel, back out after; 1 kept over the shoulder, drawn in (vr_flat_tp_aim_scale), the sight's zoom as in first person
QVR_CVAR(vr_flat_tp_aim_scale, "0.5", CVAR_ARCHIVE)     // the third-person camera, vr_flat_tp_aim 1: its distance behind times this while sighted, the shoulder's offset kept (0.1..1)
QVR_CVAR(vr_flat_tp_fade, "28", CVAR_ARCHIVE)           // the third-person camera: nearer the eye than this (units) the body, hands and weapons fade, to vr_flat_tp_fade_min at 8 (0: never fade)
QVR_CVAR(vr_flat_tp_fade_min, "0.25", CVAR_ARCHIVE)     // the third-person camera: the body's opacity at its nearest (0..1)
QVR_CVAR(vr_flat_tp_pitch, "0", CVAR_ARCHIVE)           // the third-person camera: degrees its view is turned down (- up) from the look (-90..90; e.g. a bird's eye view with vr_flat_tp_up raised); the aim is the look's, the crosshair shows where it goes; gone over the sights' travel
QVR_CVAR(vr_flat_tp_yaw, "0", CVAR_ARCHIVE)             // the third-person camera: degrees its view is turned left (- right) from the look (-180..180); the aim is the look's
QVR_CVAR(vr_flat_tp_roll, "0", CVAR_ARCHIVE)            // the third-person camera: degrees its view is rolled (-180..180); the aim is the look's
QVR_CVAR(vr_flat_tp_death, "1", CVAR_ARCHIVE)           // the third-person camera, dead: 1 it stays out, following your ragdoll (vr_flat_tp_death_lift above its head) instead of the first-person death view; 0 the death view as with it off
QVR_CVAR(vr_flat_tp_death_lift, "16", CVAR_ARCHIVE)     // the third-person camera following your ragdoll (vr_flat_tp_death 1): units above its head the camera's pivot is (0..64), so a body on the floor keeps it off the floor
QVR_CVAR(vr_flat_death_vomit, "1", CVAR_ARCHIVE)        // flatscreen play, dying with the view in the ragdoll's head (vr_death_view 2): 1 Vomit Mode for that death whatever vr_death_view_vomit says (the cvar untouched; vr_deathview.cpp vomit()); 0 vr_death_view_vomit decides, as in the headset
QVR_CVAR(vr_flat_death_vomit_look, "0", CVAR_ARCHIVE)   // flatscreen play in Vomit Mode on death (vr_deathview.cpp flatView): 0 the view is exactly the ragdoll head's turn, the mouse ignored (the author's note 2026-11-08); 1 the mouse's look added on top of the head's turn (the old behaviour)
QVR_CVAR(vr_flat_body_height, "1.55", CVAR_ARCHIVE)      // flatscreen play: the body's eye height in metres (1..2.2; vr_units.hpp eyeHeight): the body, its poses and the held weapons are sized to it, not to the headset's Height (vr_height_calibration, kept for VR; the author's decision 2026-11-08)
QVR_CVAR(vr_flat_mantle, "1", CVAR_ARCHIVE | QVR_PREF)             // flatscreen play: 1 mantling (vr_climb.cpp flatMantle): after a jump, the jump key held and the view looking up (vr_flat_mantle_look), a ledge in reach ahead pulls him up onto it -- the headset's mantle (its search for room, its way up and over, its grunt); 0 off
QVR_CVAR(vr_flat_mantle_reach, "20", CVAR_ARCHIVE | QVR_PREF)      // flatscreen mantle: units, how far ahead of his box's front a ledge's lip may be (2..64)
QVR_CVAR(vr_flat_mantle_height, "24", CVAR_ARCHIVE | QVR_PREF)     // flatscreen mantle: units, the highest a ledge's top may be over his eyes, as he rises in the jump (-32..64; the lowest is vr_climb_min_height over the feet)
QVR_CVAR(vr_flat_mantle_look, "25", CVAR_ARCHIVE | QVR_PREF)       // flatscreen mantle: degrees, the least the view must look up (-90..90; 0: level counts, negative: a little down too; 30 his, 2026-11-08, from 5)
QVR_CVAR(vr_flat_mantle_look_max, "90", CVAR_ARCHIVE | QVR_PREF)   // flatscreen mantle: degrees, the most the view may look up (over it: no mantle; 90 his, 2026-11-08, from 80)
QVR_CVAR(vr_flat_mantle_grunt_delay, "0.35", CVAR_ARCHIVE | QVR_PREF) // flatscreen mantle: seconds after the jump left the ground before the mantle's grunt (vr_climb_mantle_grunt) plays, so the jump's own grunt has ended and it is heard (0..1; 0: as the mantle starts)
QVR_CVAR(vr_flat_mantle_time, "1", CVAR_ARCHIVE | QVR_PREF)        // flatscreen mantle: seconds after the jump left the ground that a ledge may still be mantled (the jump key held all along)
QVR_CVAR(vr_flat_mantle_fp, "1", CVAR_ARCHIVE | QVR_OWN)          // flatscreen mantle: 1 its body animation in first person too, as in third person (vr_climb.cpp plantBodyShown: the drawn body leant in over the ledge, the forearms down on it, the armed hands and their weapons on it; the camera stays where it was); 0 only in third person (the hands on the lip, an armed one keeping its weapon where it was held, vr_flat_mantle_arms)
QVR_CVAR(vr_flat_ladder, "1", CVAR_ARCHIVE | QVR_PREF)             // flatscreen play: 1 ledge ladders (vr_climb.cpp flatLadder): walking forward into a stack of graspable ledges (rungs) takes hold of them, as a headset's hands do; forward climbs hand over hand (looking down or back: down), jump pushes off, the top mantles over; 0 off (tuning: vr_flat_ladder_speed, _look_down, _push, _reach, _water)
QVR_CVAR(vr_flat_rope,"1", CVAR_ARCHIVE | QVR_PREF)               // flatscreen play: 1 climbable ropes (vr_climb.cpp flatRope; needs vr_rope_climb): walking or jumping into a rope takes hold of it, both hands on it; looking up or down forward climbs it hand over hand, back climbs down (or the move up / down keys), looking level they pump its swing, the strafe keys always pump (vr_flat_rope_keys, vr_flat_rope_climb_pitch), jump lets go keeping the swing; 0 off (tuning: vr_flat_rope_look, vr_flat_ladder_speed, _reach)
QVR_CVAR(vr_flat_hud, "1", CVAR_ARCHIVE | QVR_OWN)               // the status bar at hudstyle 1 (vr_flathud.cpp): 1 flatscreen play's own (portrait and health over the ammo bar in the middle, each hand's ammo at its own bottom corner, the bullet time bar); 0 Ironwail's
// The visor HUD (vr_visor.cpp; archive/ROUND24.md, "Flat-screen visor HUD"): flatscreen play's HUD as a helmet's visor, the wrist
// gadget's screens in small 3D panels near the view's corners.
QVR_CVAR(vr_flat_visor, "1", CVAR_ARCHIVE)              // flatscreen play's HUD: 1 the visor (panels in mounts on the screen's edges: health and armour top left, bullet time, stamina and the ammo carried top right, each hand's ammo at its bottom corner, the log low in the middle, keys and powerups at the sides' middles); 0 the status bar (hudstyle, vr_flat_hud)
QVR_CVAR(vr_flat_visor_scale, "1", CVAR_ARCHIVE)        // the visor's panels' size (0.5..2; shrunk to fit a narrow screen)
QVR_CVAR(vr_flat_visor_opacity, "0.55", CVAR_ARCHIVE)   // the panels' dark backing over the view (0 clear .. 1 solid; the values always opaque)
QVR_CVAR(vr_flat_visor_crt, "0.6", CVAR_ARCHIVE)        // the panels' CRT look (scanlines, flicker, static: 0..2; the gadget's vr_gadget_crt)
QVR_CVAR(vr_flat_visor_sway, "1", CVAR_ARCHIVE)         // the panels' sway: lagging a turn a fraction of a degree, bobbing with the walk (0 rigid .. 2); never moving standing still
QVR_CVAR(vr_flat_visor_warp, "-0.08", CVAR_ARCHIVE)     // the visor's lens: the mounts and their panels bowed round the middle like a curved glass (barrel), negative the other way (pincushion); the edges still met (-0.2 .. 0.2)
QVR_CVAR(vr_flat_visor_zoom, "0.94", CVAR_ARCHIVE)        // the whole visor zoomed about the screen's middle before the lens: over 1 the panels further off the edges (less of their empty face seen), under 1 further in (0.85 .. 1.2; past about 1.08 the small side mounts slide off; a barrel lens pairs with a little over 1, a pincushion one with a little under)
QVR_CVAR(vr_flat_visor_depth, "1", CVAR_ARCHIVE)       // the panels' depth: a back plate a little behind each face that lags the sway, the contents a touch behind the glass (0 flat .. 3)
QVR_CVAR(vr_flat_visor_bevel, "1.5", CVAR_ARCHIVE)       // the frames lit from above (brighter on top, darker below) with a thin inner highlight (0 flat .. 2)
QVR_CVAR(vr_flat_visor_glow_outer, "0.35", CVAR_ARCHIVE) // a glow outside each frame, in its colour (red with the low-health pulse) (0 none .. 2)
QVR_CVAR(vr_flat_visor_glow_inner, "0.25", CVAR_ARCHIVE) // and inside it (0 none .. 2)
QVR_CVAR(vr_flat_visor_glow_width, "8", CVAR_ARCHIVE)  // the glows' width, pixels at 1080p (scaled with the screen; 1 .. 60)
QVR_CVAR(vr_flat_visor_edge, "2", CVAR_ARCHIVE)        // the frame line's thickness, pixels at 1080p (scaled with the screen; 0 none .. 8)
QVR_CVAR(vr_flat_visor_scanlines, "0.65", CVAR_ARCHIVE) // moving scanlines over the panels (never the game's view), and a faint bright band rolling down them (0 none .. 1)
QVR_CVAR(vr_flat_visor_scanline_speed, "6", CVAR_ARCHIVE) // how fast the scanlines drift, pixels a second at 1080p (0 still)
QVR_CVAR(vr_flat_visor_ss, "2", CVAR_ARCHIVE)          // the visor drawn at this many times the screen's resolution and brought down (smooth edges: 1 .. 4; its frame lines are antialiased at 1 too)
QVR_CVAR(vr_flat_visor_cache, "1", CVAR_NONE)         // debug: 1 the panels and the layer drawn again only when what they show changes; 0 every frame (Debug > Profiling: the cost of drawing them)
QVR_CVAR(vr_flat_visor_panels, "127", CVAR_ARCHIVE)    // the visor's panels shown, a bit each: 1 health, 2 the bars and ammo grid, 4 the left hand, 8 the right hand, 16 the log, 32 the left side (keys), 64 the right side (powerups); 127 all
QVR_CVAR(vr_flat_visor_frame, "1", CVAR_ARCHIVE)        // the visor's glass: a faint dark rim at the screen's edges, no glare (0 none .. 3)
QVR_CVAR(vr_flat_visor_damage, "2", CVAR_ARCHIVE)       // a hit glitches the panels for a moment, more for more damage (0 never .. 2)
QVR_CVAR(vr_flat_visor_fog, "1", CVAR_ARCHIVE)          // under water the visor's edges fog up, clearing over vr_flat_visor_fog_clear seconds after surfacing (0 never .. 2)
QVR_CVAR(vr_flat_visor_fog_clear, "1.5", CVAR_ARCHIVE)  // seconds the visor's fog takes to clear after surfacing (0.2..10)
QVR_CVAR(vr_flat_visor_low_health, "25", CVAR_ARCHIVE)  // health at or under which the health panel pulses red (faster and stronger at half of it; 0 never)
QVR_CVAR(vr_flat_visor_boot, "0.8", CVAR_ARCHIVE)       // seconds of the panels' power-on sweep at a spawn, a respawn and a new map (0: none)
QVR_CVAR(vr_flat_visor_boot_seq, "1", CVAR_ARCHIVE)     // 1: the visor boots at a spawn, a respawn, a new map and a loaded save: no panels, a power-up sound, the panels fading in with a glitch, then the sweep (its times: Debug > Tunables > Visor Boot); 0: the sweep alone, as before
QVR_CVAR(vr_flat_visor_log, "1", CVAR_ARCHIVE)          // the console's notify lines in the visor's low panel (its last three, short) instead of the screen's top left; 0 as before
QVR_CVAR(vr_flat_visor_autohide_log, "1", CVAR_ARCHIVE) // 1: the visor's log panel (top middle) fades away while it has no lines and back when a message arrives; 0 always shown
QVR_CVAR(vr_flat_visor_log_width, "1", CVAR_ARCHIVE)   // the log panel's size (top middle: its width, the text shrinking or growing with it; 0.3 .. 2, shrunk to fit between the top corners' panels)
QVR_CVAR(vr_flat_visor_log_out, "0", CVAR_ARCHIVE)     // how far the log panel reaches down from the top edge: its gap to the edge times this (-4 .. 8; under 0 pulled up past the edge, sliding off the screen; at 0 and over the edge still met)
QVR_CVAR(vr_flat_visor_centerprint, "1", CVAR_ARCHIVE)  // 1: the game's centre prints (a key door's, a secret's, a level's messages) in a popup panel of the visor's just under the log's mount; 0 drawn over the view as before (the intermission's and the finale's text always are)
QVR_CVAR(vr_flat_visor_center_gap, "6", CVAR_ARCHIVE)   // the centre print panel's gap under where the log's mount ends (shown or hidden), the visor's virtual pixels (-20 .. 80)
QVR_CVAR(vr_flat_visor_center_width, "320", CVAR_ARCHIVE) // the centre print panel's widest, the visor's virtual pixels (its lines wrapped to it; 120 .. 600, never wider than the view)
QVR_CVAR(vr_flat_visor_center_pop, "0.2", CVAR_ARCHIVE) // seconds the centre print panel takes to pop in (a scale, a fade and the power-on scan; 0 at once)
QVR_CVAR(vr_flat_visor_center_fade, "0.3", CVAR_ARCHIVE) // seconds the centre print panel takes to fade out when the game's centre print time ends (0 at once)
QVR_CVAR(vr_flat_visor_side_out, "-1", CVAR_ARCHIVE)     // how far the side mounts (keys left, powerups right) reach in from the screen's edges: their gap to the edge and their padding times this (-4 .. 8; under 0 pulled back past the edges, sliding off the screen; at 0 and over the edges still met)
QVR_CVAR(vr_flat_visor_scanline_width, "4", CVAR_ARCHIVE) // the visor's scanlines' thickness (a dark line and its gap), pixels at 1080p (1.5 .. 16)
QVR_CVAR(vr_flat_visor_side_scale, "1", CVAR_ARCHIVE)   // the side panels' size (keys left, powerups right), times the panels' own (0.5 .. 2; scaled with the screen's height as the rest)
QVR_CVAR(vr_flat_visor_ink_crt, "0.3", CVAR_ARCHIVE)     // the scanlines and the CRT look on the panels' readings (the text, digits, icons), times theirs on the panels' faces: crisp glyphs (0 none .. 1 as on the faces)
QVR_CVAR(vr_flat_visor_depth_opacity, "0.9", CVAR_ARCHIVE) // the back plate's opacity, times the panels' backing (vr_flat_visor_opacity) (0 .. 2, at most solid)
QVR_CVAR(vr_flat_visor_depth_color, "", CVAR_ARCHIVE)   // the back plate's colour "r g b" (0 .. 1); empty: the face's own, darker (as shipped)
QVR_CVAR(vr_flat_visor_depth_size, "0", CVAR_ARCHIVE)   // how far the back plate reaches past its face all round, pixels at 1080p (0 .. 60)
QVR_CVAR(vr_flat_visor_depth_offset, "12", CVAR_ARCHIVE) // how far the back plate sits towards the screen's middle, pixels at 1080p times vr_flat_visor_depth (0 .. 20)
QVR_CVAR(vr_flat_visor_depth_lag, "0.5", CVAR_ARCHIVE) // how much the back plate lags the sway and the shake, times vr_flat_visor_depth (0 moves with the face .. 1 still)
QVR_CVAR(vr_flat_visor_depth_content_lag, "0.12", CVAR_ARCHIVE) // how much the readings lag the sway and the shake behind the glass, times vr_flat_visor_depth (0 .. 1)
QVR_CVAR(vr_flat_visor_depth_bevel, "0.6", CVAR_ARCHIVE) // the back plate's bevel: its rim lit from above, shaded below, as the front frame (0 none .. 2)
QVR_CVAR(vr_flat_visor_depth_bevel_width, "2", CVAR_ARCHIVE) // the back plate's bevel's width, pixels at 1080p (0.5 .. 12)
QVR_CVAR(vr_flat_visor_shake, "4", CVAR_ARCHIVE)        // a hit shakes the visor, more for more damage, the back plate and the readings lagging as with a turn (0 never .. 6)
QVR_CVAR(vr_flat_visor_shake_time, "0.5", CVAR_ARCHIVE) // seconds a hit's shake takes to settle (0.1 .. 2)
QVR_CVAR(vr_flat_visor_no_bt_tint, "1", CVAR_ARCHIVE)   // the visor's panels keep their colours in bullet time (its drained, tinted look on the view around them alone); 0 tinted with the view
QVR_CVAR(vr_flat_visor_glass_blur, "6", CVAR_ARCHIVE)   // frosted glass: the view behind each mount blurred this far, pixels at 1080p (0 none .. 40)
QVR_CVAR(vr_flat_visor_glass_distort, "0.4", CVAR_ARCHIVE) // and bent: a ripple through the glass and its edges bending the view like a lens (0 none .. 3)
QVR_CVAR(vr_flat_visor_glass_tint, "0", CVAR_ARCHIVE)   // and tinted towards the screens' colour (0 none .. 1)
QVR_CVAR(vr_flat_visor_glass_desat, "0", CVAR_ARCHIVE)  // and its colour drained (0 none .. 1)

// Flatscreen play's visor crosshair (vr_flatxhair.cpp; FLATPLAY.md, "The visor crosshair"). Sizes in pixels at 1080 rows.
QVR_CVAR(vr_flat_xhair, "1", CVAR_ARCHIVE)              // 1 the visor crosshair: at the true screen place each gun's shot will hit (centred when near it), in the visor's colours; 0 the classic crosshair (crosshair; its own 0, the game's default, hides it)
QVR_CVAR(vr_flat_xhair_style, "2", CVAR_ARCHIVE)        // 0 dot, 1 cross, 2 cross and dot, 3 circle, 4 circle and dot, 5 T, 6 chevron, 7 corner brackets
QVR_CVAR(vr_flat_xhair_size, "10", CVAR_ARCHIVE)        // how far its lines reach from the point (1..64; the circle's radius, the brackets' half width)
QVR_CVAR(vr_flat_xhair_thickness, "2", CVAR_ARCHIVE)    // its lines' width (0.5..12)
QVR_CVAR(vr_flat_xhair_gap, "4", CVAR_ARCHIVE)          // the cross's empty middle, from the point (0..48)
QVR_CVAR(vr_flat_xhair_opacity, "0.6", CVAR_ARCHIVE)    // (0..1)
QVR_CVAR(vr_flat_xhair_outline, "1", CVAR_ARCHIVE)      // a dark outline round its lines, this wide (0 none .. 6)
QVR_CVAR(vr_flat_xhair_glow, "0.25", CVAR_ARCHIVE)       // the visor's glow round it (0 none .. 2)
QVR_CVAR(vr_flat_xhair_snap, "8", CVAR_ARCHIVE)         // a shot's point this near the centre is drawn exactly on it (0..200); two guns' points this near each other share one crosshair
QVR_CVAR(vr_flat_xhair_static, "0", CVAR_ARCHIVE)        // 1: the visor crosshair stays at the centre always (same look, still widening with recoil and a melee blow's kick): no throw landing, no wall or reload reaction, no point off the centre (his words 2026-12-01)
QVR_CVAR(vr_flat_xhair_smooth, "0.15", CVAR_ARCHIVE)    // seconds it takes to follow a point off the centre (no jitter; 0 at once .. 0.5)
QVR_CVAR(vr_flat_xhair_kick, "2", CVAR_ARCHIVE)          // a shot's feedback (his words 2026-11-10): the visor crosshair's lines pushed out from the point, their length kept, this many pixels at 1080 per degree of the gun's drawn muzzle rise and cm of its kick back (its recoil, in sync; 0 off .. 10); two merged crosshairs: the more kicked
QVR_CVAR(vr_flat_xhair_kick_max, "24", CVAR_ARCHIVE)     // and no further than this (pixels at 1080; 0..64)
QVR_CVAR(vr_flat_xhair_kick_smooth, "0.04", CVAR_ARCHIVE) // and smoothed over this (seconds; 0 the recoil as is .. 0.3)
QVR_CVAR(vr_flat_xhair_reload_alpha, "0.35", CVAR_ARCHIVE) // a gun away on its reload trip (vr_flat_reload): its crosshair at this share of its opacity, as a gun the wall stops (0 hidden .. 1 as ever)
QVR_CVAR(vr_flat_wall_shot, "1", CVAR_ARCHIVE)           // flatscreen play: 1 a gun a wall turned (vr_flat_wall_tilt, vr_flat_wall_slide) shoots from its muzzle the way it points, and the visor crosshair shows that hit; 0 its shots still go through the crosshair
QVR_CVAR(vr_flat_viewmodel_z_smooth, "0", CVAR_ARCHIVE) // terrainik5: optional extra flatscreen drawn viewmodel vertical smoothing (seconds to 95% settle; 0 off .. 0.3)
QVR_CVAR(vr_flat_bob_ik_sync, "1", CVAR_ARCHIVE)      // terrainik5: 1 syncs flatscreen weapon walk bob to the avatar IK gait cycle; 0 legacy independent bob
QVR_CVAR(vr_flat_bob_side, "0.3", CVAR_ARCHIVE)      // flatbobfix: left-right weapon walk bob multiplier (0..3; 1 = legacy 0.7 u sway)
QVR_CVAR(vr_flat_bob_up, "0.5", CVAR_ARCHIVE)           // flatbobfix: vertical weapon walk bob multiplier (0..3; 1 = 0.6 u)
QVR_CVAR(vr_flat_bob_gun_fwd, "0.25", CVAR_ARCHIVE)   // flatbobfix2: forward/back step-synced weapon walk bob multiplier (0..3; 0 = none, 1 = full 0.6 u)
QVR_CVAR(vr_flat_bob_roll, "0.4", CVAR_ARCHIVE)       // flatbobfix: weapon roll & yaw tilt during walk bob (0..3; 1 = legacy 0.8/0.3 deg)
QVR_CVAR(vr_flat_bob_2h_side, "0.25", CVAR_ARCHIVE)   // flatbobfix: extra multiplier on side/roll/yaw walk bob when holding a weapon with two hands (0..1)
QVR_CVAR(vr_flat_bob_tp_scale, "2.2", CVAR_ARCHIVE)   // flatbobfix2: extra multiplier on weapon walk bob in third-person view (0..5)


QVR_CVAR(vr_ragimpact_crush_push, "1", CVAR_ARCHIVE | QVR_RULE)     // a landing that crushes a ragdoll (down or a corpse) pushes the part under your feet down and out at this times your landing speed (the body jolts up at 0.6 of that); 0: it lies still
QVR_CVAR(vr_knockdown_keep_time, "1", CVAR_ARCHIVE | QVR_RULE)      // seconds holding, dragging or lifting one knocked down keeps it down after you let go, past its own timer (never past vr_knockdown_keep_max in all)
QVR_CVAR(vr_knockdown_keep_max, "7", CVAR_ARCHIVE | QVR_RULE)     // seconds: the most one stays down in all while you keep at it (hits, stomps, holding it); its own timer is never cut short; 0: nothing keeps it down past its own timer

// Loot beams (vr_lootbeams.cpp; archive/ROUND22.md, "Loot beams"): a soft pillar of light rising from things lying about to pick
// up, as Diablo's and Path of Exile's, so they stand out among the corpses and gibs. Not while held, holstered, carried
// or flying: it fades in once the thing has come to rest.
QVR_CVAR(vr_lootbeams, "1", CVAR_ARCHIVE | QVR_RULE)               // on (the categories below choose what has one)
QVR_CVAR(vr_lootbeam_weapons, "1", CVAR_ARCHIVE)        // weapons lying about: dropped, thrown, a map's (the expansions' and Arcane Dimensions' too)
QVR_CVAR(vr_lootbeam_mags, "1", CVAR_ARCHIVE)           // magazines dropped, fuller than vr_lootbeam_mag_min
QVR_CVAR(vr_lootbeam_ammo, "1", CVAR_ARCHIVE)           // ammo boxes
QVR_CVAR(vr_lootbeam_health, "1", CVAR_ARCHIVE)         // health boxes
QVR_CVAR(vr_lootbeam_armor, "0", CVAR_ARCHIVE)          // armour
QVR_CVAR(vr_lootbeam_powerups, "0", CVAR_ARCHIVE)       // power-ups (quad, pentagram, ring, suit; the expansions')
QVR_CVAR(vr_lootbeam_keys, "0", CVAR_ARCHIVE)           // keys and runes
QVR_CVAR(vr_lootbeam_backpacks, "0", CVAR_ARCHIVE)      // backpacks
QVR_CVAR(vr_lootbeam_debug, "0", CVAR_NONE)             // a console line a second: the beams drawn by category, and the things skipped (held, moving, an empty magazine)
// Ambient life (ambfx, vr_amb_fx.cpp; his words 2026-12-05): Options > Display and Graphics > Ambient, each 0 Off,
// 1 Low, 2 Medium, 3 High (a level keeps a share of the map's sources, scales their rates and distance). The Quest: the
// steam's big soft puffs cost fill rate (Off); embers and drips are a few small particles (Low).
#ifdef __ANDROID__
#define QVR_AMB_LOW_DEFAULT "1"
#define QVR_AMB_STEAM_DEFAULT "0"
#else
#define QVR_AMB_LOW_DEFAULT "2"
#define QVR_AMB_STEAM_DEFAULT "0" // ambfix3: Off until he reviews it (id1 has no texture that is surely an open vent)
#endif
QVR_CVAR(vr_amb_embers, QVR_AMB_LOW_DEFAULT, CVAR_ARCHIVE)  // embers rising off lava, torches' flames and burning bodies
QVR_CVAR(vr_amb_steam, QVR_AMB_STEAM_DEFAULT, CVAR_ARCHIVE) // steam puffing out of grates and vents, wisping off slime
QVR_CVAR(vr_amb_drips, QVR_AMB_LOW_DEFAULT, CVAR_ARCHIVE)   // drops falling from damp ceilings and ceilings over water, heard
#undef QVR_AMB_LOW_DEFAULT
#undef QVR_AMB_STEAM_DEFAULT
