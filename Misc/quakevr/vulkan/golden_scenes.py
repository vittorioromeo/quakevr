"""The scenes of golden.py: what each exercises and the game's commands. In a script, besides the game's commands:
  @shot <label>    the eyes (VR: vr_eyeshot 1, two pictures) or the window (flat: screenshot, one)
  @ui <label>      the eyes with the UI pass (menus, console, centre prints, the HUD panel)
  @hdr <label>     the eyes and their float scene before the tone curve (a .pfm beside each .png)
  @win <label>     the window in a VR run (the mirror, the spectator camera)
  @expect <label>  a window picture that the game's own test takes at this point (no command)
`until`: the scene is a test of the game's: it ends on this line of the log (the script's own end is left out).
`unstable`: why a scene's pictures differ from run to run with ONE renderer (golden.py stability measures how much).
`flat`: a headset scene's script for the flat screen (golden.py --flat), where the one made from `script` won't do.
`games`: the game folders beside quakevr (run.sh -Games): Arcane Dimensions' maps.
`cfg`: commands that the script runs with `exec golden.cfg` (a script itself has room for 8000 letters)."""

SCENES = []


def add(name, features, script, mode="vr", base="qbase", timeout=100, unstable="", until="", flat="", games="", cfg=""):
    SCENES.append(dict(name=name, features=features, script=script, mode=mode, base=base, timeout=timeout, unstable=unstable, until=until, flat=flat, games=games, cfg=cfg))


def spawn(*rows):
    """vr_physics_spawn <class> <ahead> <left>."""
    return ";".join("vr_physics_spawn %s %g %g" % r for r in rows)


CALM = "wait15;god 1;notarget 1"                                    # after a map: nothing hunts the player
E1M1 = "map e1m1;" + CALM                                           # its start: a dark hall
ROOM = E1M1 + ";setpos 1312 1150 -240 0 270 0"                      # its computer room: brighter, two grunts, long shadows
RANGE = "map vrfiringrange;" + CALM                                 # Quake VR's busiest map: its spawn looks down the range
HALL = "map vrtesthall;" + CALM + ";setpos 0 -288 25 0 90 0"        # a bright hall: a fine grid, text boards, stairs
POOL = "map vrtesthall;" + CALM + ";setpos 190 -264 25 0 0 0;vr_mock_look 25 0"  # ... its pool
LINE = HALL + ";" + spawn(("monster_army", 130, 90), ("monster_dog", 120, 45), ("monster_ogre", 150, 0), ("monster_knight", 130, -50),
                          ("monster_enforcer", 130, -95), ("monster_shambler", 260, 60), ("monster_demon1", 240, -50),
                          ("monster_zombie", 250, -120), ("monster_wizard", 260, 130)) + ";vr_ao_finish;wait40"

# ---- the world
add("world_e1m1", "world, lightmaps, lightstyles, slime, rain, bloom, tone curve", E1M1 + ";wait100;@shot start;setpos 1312 1150 -240 0 270 0;wait60;@shot computers;setpos 200 2820 -60 0 0 0;wait60;@shot slime")
add("world_e4m7", "world: id's biggest map, sky, rain, moss", "map e4m7;" + CALM + ";wait100;@shot start")
add("world_qrp", "a high-resolution pack: normal maps, parallax, retro textures, each switched off in turn", ROOM + ";vr_mock_look 40 0;wait100;@shot grazing;vr_retro 0;wait10;@shot noretro;vr_parallax 0;wait5;@shot noparallax;vr_normalmaps 0;wait5;@shot flatlit", base="qrp")
add("world_depthwrite", "parallax writing depth (gl_FragDepth)", ROOM + ";vr_parallax_depth_write 1;vr_mock_look 40 0;wait100;@shot pdo", base="qrp")
add("world_debug", "r_lightmap, r_fullbright, r_showtris (lines), r_showbboxes", E1M1 + ";wait60;r_lightmap 1;wait3;@shot lightmap;r_lightmap 0;r_fullbright 1;wait3;@shot fullbright;r_fullbright 0;r_showtris 1;wait3;@shot tris;r_showtris 0;r_showbboxes 1;wait3;@shot boxes")
add("world_e1m2", "torches, sky opening with shafts, rain, brush models", "map e1m2;" + CALM + ";wait100;@shot start")
add("world_ad", "an Arcane Dimensions map: 139 textures in sight, fences, fog, hundreds of brush entities; r_showtris over it", "vr_campaign_native ad;wait30;map ad_tfuma;" + CALM + ";wait100;@shot start;setpos -1200 0 300 10 0 0;wait30;@shot over", timeout=200, games="-game ad -game quakevr")
add("world_hipnotic", "a Scourge of Armagon map", "map hip1m1;" + CALM + ";wait100;@shot start", timeout=150)
add("world_rogue", "a Dissolution of Eternity map", "map r2m6;" + CALM + ";wait100;@shot start", timeout=150)
# (two things NVIDIA's OpenGL does its own way show at each edge of 4500 faces: its anisotropic filter, and the place in the
# pixel that is shaded with sample shading on at a share of 0. Both are left out, so what remains is ours.)
add("world_many", "over 4096 draws of brush models: 750 boxes, each its own model with a texture a face (the hall has 12 brushes of its own)", HALL + ";gl_texture_anisotropy 1;vr_gl_sample_shading 0;exec golden.cfg;wait400;@shot many", timeout=200, cfg="\n".join(
    ["vr_brush_box -118 -170 4 -112 -164 10 qvr_wall"] +
    ["vr_brush_texture 13 %s %d" % t for t in (("qvr_ceiling", 0), ("qvr_floor", 1), ("qvr_light", 2), ("qvr_trim", 3), ("qvr_panel", 4), ("qvr_button", 5))] +
    ["vr_brush_duplicate 13 %d %d %d" % (i % 25 * 9, i // 250 * 24, i // 25 % 10 * 9) for i in range(1, 750)]))
# ---- sky, weather, fog
add("sky_scroll", "the two-layer scrolling sky, rain", "map e1m5;" + CALM + ";vr_mock_look -30 0;wait100;@shot up",
    flat="map e1m5;" + CALM + ";setpos -576 192 171 -30 90 0;wait100;@shot up")
add("sky_hub", "the hub: skybox, vista, grass, trees, lake, braziers, rain, 3D boards", "map vrstart;" + CALM + ";wait150;@shot start;setpos -1360 -330 136 0 78 0;wait60;@shot terrace", timeout=150)
add("lightning", "a lightning strike held: the bolt, the lit sky and world", "map vrstart;" + CALM + ";wait100;vr_lightning_strike 1 90 7;vr_lightning_hold 0.1;wait3;@shot strike", timeout=150)
add("fog", "global fog, fog on the sky", ROOM + ";fog 0.3 0.35 0.3 0.25;wait60;@shot room;map e1m5;" + CALM + ";fog 0.15 0.4 0.3 0.4;wait60;@shot sky")
# ---- liquids
add("water", "water from above: waves, refraction, reflections, foam, caustics; without OIT; r_wateralpha", POOL + ";wait100;@shot above;r_oit 0;wait5;@shot nooit;r_oit 1;r_wateralpha 0.5;wait5;@shot alpha")
add("water_under", "under water: fog, tint, blur, caustics", RANGE + ";setpos 600 450 -150 0 0 0;wait100;@shot under;map vrtesthall;" + CALM + ";setpos 300 -264 -60 0 0 0;wait60;@shot pool")
add("water_splash", "an explosion in a pool: splashes, ripples; blood in water", POOL + ";wait60;vr_physics_blast 330 -264 -20 1;wait12;@shot splash;vr_water_blood_test;wait12;@shot blood")
add("water_plain", "Quake's own liquid: every water option off", POOL + ";vr_water_waves 0;vr_water_geo_waves 0;vr_water_reflections 0;vr_water_refraction 0;vr_water_foam 0;vr_water_caustics 0;vr_water_glints 0;vr_water_fresnel 0;wait100;@shot above")
add("lava", "lava: glow, embers, heat haze at full and half size, off", "map e1m7;" + CALM + ";setpos -50 48 20 0 0 0;wait100;@shot lava;vr_heat_haze_half 1;wait5;@shot halfhaze;vr_heat_haze 0;wait5;@shot nohaze")
# ---- models
add("alias_lineup", "alias models: smoothing, baked and screen AO, map lights' shadows; AO off; no lerp", LINE + ";@shot lineup;vr_ao_dynamic 0;vr_ao_models 0;vr_ao_brush 0;wait3;@shot noao;r_lerpmodels 0;gl_overbright_models 0;wait3;@shot plain")
add("alias_items", "items: guns, armour, keys, power-ups, ammo and health boxes (brush models with parallax), loot beams", HALL + ";vr_mock_look 30 0;" + spawn(
    ("weapon_supershotgun", 60, 40), ("weapon_nailgun", 60, 15), ("weapon_rocketlauncher", 60, -15), ("weapon_lightning", 60, -40), ("item_armor1", 100, 60),
    ("item_armorInv", 100, 30), ("item_artifact_super_damage", 100, 0), ("item_artifact_invisibility", 100, -30), ("item_health", 100, -60),
    ("item_shells", 140, 40), ("item_rockets", 140, -40)) + ";vr_ao_finish;wait60;@shot items")
add("hands_body", "hands, the body, holsters, the wrist gadget; the body from outside", HALL + ";vr_mock_hand main 0.15 1.35 -0.45 0 0 0;vr_mock_hand off -0.2 1.35 -0.4 -40 40 60;wait60;@ui hands;vr_mock_look 60 0;wait20;@ui down;vr_mock_camera 0.8 1.4 -1.2 5 140;wait10;@shot outside")
add("armed", "armed humanoids: skinning, attachments, clothes; the pose studio's panel", "vr_scenario pose_lineup;wait60;god 1;notarget 1;wait60;@shot lineup")
add("alias_ring", "translucent models: the ring of shadows on your hands and body, with OIT, sorted and unsorted, without MSAA", HALL + ";vr_mock_look 40 0;" + spawn(("item_artifact_invisibility", 0, 0), ("weapon_rocketlauncher", 60, -15), ("item_armor1", 60, 20)) + ";gl_polyblend 0;wait90;@shot oit;r_oit 0;wait5;@shot sorted;r_alphasort 0;wait5;@shot unsorted;vid_fsaa 0;wait10;@shot single;r_oit 1;wait5;@shot singleoit;r_alphasort 1;gl_polyblend 1;vid_fsaa 4")
# ---- sprites, beams, particles, fire
add("particles", "textured particles: smoke, blood, big smoke", RANGE + ";wait60;vr_particle_test 4 80;wait8;@shot smoke;vr_particle_test 1 80;wait8;@shot blood;vr_particle_test 11 80;wait8;@shot bigsmoke")
add("particles_classic", "Quake's own particles, round and square, and its explosion sprite", RANGE + ";wait60;vr_particles 0;r_particles 1;vr_physics_blast 200 -556 40 1;wait6;@shot round;r_particles 2;wait3;@shot square")
add("explosion", "an explosion: sprites, debris, dynamic lights, haze, scorch", RANGE + ";wait60;vr_explosion_debris_test normal;wait3;@shot flash;wait6;@shot ball;wait20;@shot smoke")
add("torches", "eight burning wall torches: fire particles, haze, embers, light", RANGE + ";vr_walltorch 1;vr_fire_particles 1;" + spawn(*[("light_torch_small_walltorch", 96 + (i // 4) * 48, (i % 4 - 1.5) * 50) for i in range(8)]) + ";wait100;@shot fire")
add("firefields", "burning crates and monsters, smoke over a crowd", "vr_scenario bench_tanks;wait30;god 1;notarget 1;vr_physics_blast 0 60 30 60;wait60;@shot fields",
    unstable="fire: where the flames and the thrown crate are differs from run to run")
add("beam", "a held gun with reflections and its ammo screen; its lightning beam", RANGE + ";vr_mock_hand main 0.12 1.52 -0.5 0 15 0;wait10;+grabright;vr_mock_button main grip 1;wait5;vr_test_give_wid 11;impulse 149;wait10;give c 50;impulse 55;wait60;@shot held;+attack;wait12;@shot bolt",
    unstable="bolt: the light round a shocked body flickers by unseeded random numbers")
add("ropes", "ropes and chains", "map vrropes;" + CALM + ";wait120;@shot start")
# ---- marks, gore
HOLES = ";".join("vr_physics_fire 10 %d %d 0;wait" % (-60 + (i * 37) % 120, -230 + (i * 23) % 60) for i in range(40))
add("decals", "bullet holes carved into a floor, a scorch, blood; carving off", HALL + ";vr_mock_look 50 0;" + HOLES + ";wait30;@shot carved;vr_decal_stress 48 64;wait10;@shot blood;vr_decal_carve 0;wait3;@shot flat")
add("gore", "wounds, blood streams and mist, cut limbs, ragdolls, pools", HALL + ";vr_ragdoll 1;vr_gore_test_crowd 1024;" + spawn(("monster_army", 100, 60), ("monster_ogre", 110, 0), ("monster_knight", 100, -60)) + ";wait30;vr_limb_test 4;wait6;@shot cut;wait30;@shot falling;wait250;@shot lying",
    unstable="ragdolls: the physics step differs from run to run")
add("wounds", "wounds painted on standing monsters, then burning", HALL + ";" + spawn(("monster_ogre", 90, 35), ("monster_shambler", 130, -40)) + ";wait30;vr_gore_test;wait10;@shot wounds;vr_burn_test 1;wait40;@shot burning",
    unstable="the blood's drops fall otherwise from run to run")
# ---- light and shadow
LIGHTS = ";vr_mock_look 0 30;wait2;vr_light_test 220 60 90;vr_mock_look 0 -30;wait2;vr_light_test 200 60 110;vr_mock_look 0 0;wait2;vr_light_test 180 60 40 20;wait10"
add("lights", "two dynamic point lights and a spot with shadow maps, clustered lighting; shadows off", ROOM + ";wait60" + LIGHTS + ";@shot shadows;vr_shadow_dlights 0;vr_shadow_maplights 0;wait3;@shot noshadows")
add("flashlight", "the flashlight worn on the head: its spot light with shadows, its beam in the air; put out", ROOM + ";vr_flashlight_shadows 1;vr_flashlight_beams 2;vr_flashlight 2;wait60;@shot lit;vr_flashlight_toggle;wait20;@shot out")
add("maplights", "a relit map, its lights' shadows of a model; hard filter; smooth light", "map e2m1;" + CALM + ";" + spawn(("monster_ogre", 110, 20)) + ";vr_ao_finish;wait80;@shot relit;vr_shadow_filter 0;wait3;@shot hard;vr_retrolight 0;wait3;@shot smooth")
add("notrelit", "the map's own light (vr_relight_use 0)", "vr_relight_use 0;map e2m1;" + CALM + ";wait60;@shot own")
add("ambient", "light shafts from the sky, a torch's glow and motes, cobwebs, hanging moss", "vr_scenario ambshafts_sky_e1m4;wait120;@shot sky;vr_scenario ambshafts_torch_e1m4;wait120;@shot torch;vr_scenario amb_webs_e1m2;wait120;@shot webs;vr_scenario moss_e2m3;wait120;@shot moss", timeout=170)
# ---- grass and trees
add("grass", "3D grass by a crate, in the hub by lamps", "vr_scenario grass_e1m1;wait120;@shot e1m1;vr_scenario hub_grass;wait120;@shot hub", timeout=150)
add("hub_trees", "pines, a grove under the moon, the hills from above", "vr_scenario hub_pine;wait150;@shot pine;vr_scenario hub_grove;wait120;@shot grove;vr_scenario hub_hills;wait120;@shot hills", timeout=200)
# ---- portals
add("portal", "a teleporter showing its destination, per eye; Quake's shimmer", "map start;" + CALM + ";setpos 544 1320 24 0 90 0;wait100;@shot gate;vr_portals 0;wait3;@shot shimmer")
add("hub_gate", "the hub gate's still of a map: taken in the map (five views, read back), then shown", "map start;" + CALM + ";wait60;vr_gate_picture take;wait200;vr_gate_picture on;map vrstart;" + CALM + ";setpos -1360 -330 136 0 78 0;wait300;@shot still",
    unstable="the still is read back, packed and loaded on jobs: how far it has faded in depends on the clock")
add("portal_loop", "gates within gates (vr_portals_recursion 2)", "map vrteleporters;" + CALM + ";setpos -1560 560 24 0 180 0;wait100;@shot loop;setpos -1280 600 24 0 0 0;wait30;@shot room")
add("portal_edge", "a gate at the edge of sight that one eye alone sees: the left one, then the right", "map start;" + CALM + ";setpos 544 1320 24 0 24 0;wait100;@shot left;setpos 544 1320 24 0 156 0;wait30;@shot right")
add("hub_gate_front", "the hub gate's still from before the gate, straight and from the side", "map start;" + CALM + ";wait60;vr_gate_picture take;wait200;vr_gate_picture on;map vrstart;" + CALM + ";setpos -1150 -110 154 0 90 0;wait300;@shot front;setpos -1200 -60 154 0 60 0;wait30;@shot side",
    timeout=150)
# ---- the post-process
add("post_tone", "the tone curve: packed float, half float, 8-bit clamp; exposure, bloom, a grade; all off", ROOM + ";wait80;@hdr packed;vr_tonemap 1;wait5;@hdr half;vr_tonemap 0;wait5;@shot clamp;vr_tonemap 2;vr_exposure 1.6;vr_bloom 0.5;vr_grade 2;wait5;@shot coldbloom;vr_grade 0;vr_bloom 0;wait5;@shot plain")
add("post_dither", "the last dither into 8 bits", ROOM + ";vr_dither 1;wait60;@shot dither")
add("taa", "temporal anti-aliasing, still and just after a turn", LINE + ";vr_taa 1;wait60;@shot still;vr_mock_look 0 10;wait2;@shot turning")
add("upscale", "render scale 0.6: bilinear, FSR 1, NIS, nearest", LINE + ";vr_render_scale 0.6;vr_upscale 0;wait10;@shot bilinear;vr_upscale 1;wait5;@shot fsr;vr_upscale 2;wait5;@shot nis;vr_upscale 3;wait5;@shot nearest")
add("msaa", "MSAA 4x, sample shading, alpha to coverage; water over a multisampled scene", "vid_fsaa 4;" + LINE + ";@shot edges;vid_fsaamode 1;wait5;@shot samples;setpos 190 -264 25 0 0 0;vr_mock_look 25 0;wait30;@shot water;map e1m2;" + CALM + ";wait60;@shot fences")
add("bullettime", "bullet time's grade and its shots' distortion trails", LINE + ";vr_bullettime_duration 600;vr_bullettime_recharge 0.1;vr_bullettime;wait40;vr_bullettime_trails_test 8 20 96;wait3;@shot trails;wait20;@shot fading")
add("softemu", "Ironwail's software looks: banded, full with affine models, dithered", "r_softemu 2;" + LINE + ";@shot banded;r_softemu 3;r_softemu_mdl_warp 1;wait5;@shot full;r_softemu 1;wait5;@shot dither")
add("foveated", "variable-rate shading's rings and their debug view", LINE + ";vr_foveated 3;wait10;@shot rings;vr_foveated_debug 1;wait3;@shot debug")
add("hidden_area", "the lens's hidden area masked", LINE + ";vr_mock_hidden_area 1;wait10;@shot masked")
add("stereo_single", "single-pass stereo (multiview) after two passes", LINE + ";@shot twopass;vr_stereo_single 1;vr_waituntil vr_stereo_single_ran == 1 20000;wait3;@shot single", timeout=150)
# ---- windows and panels in VR
add("mirror", "the window's mirror of an eye; the spectator camera", LINE + ";@win mirror;vr_window_view 2;wait20;@win spectator")
add("menu_vr", "the VR menu: 3D panel, text, keyboard; a settings page", RANGE + ";wait60;@ui boards;menu_vr;wait20;@ui menu;menu_vr title Graphics;wait20;@ui graphics")
add("console_vr", "the console in the headset", HALL + ";wait30;toggleconsole;wait60;@ui console;toggleconsole;wait20", unstable="the console prints start-up times",
    flat=HALL + ";wait30;toggleconsole;wait60;clear;wait1;@shot console;toggleconsole;wait20")
add("panels3d", "the calibration room: 3D text and pictures", "vr_scenario vrcalibration_panels;wait150;@ui panels")
# ---- the flat screen
add("flat_e1m1", "the flat view: hands, visor HUD, corner HUD, classic bar, gamma and contrast", E1M1 + ";wait100;@shot visor;vr_flat_visor 0;wait20;@shot hud;hudstyle 0;viewsize 100;wait3;@shot classic;gamma 0.7;contrast 1.4;wait3;@shot gamma", mode="flat")
add("flat_boot", "the visor's boot sweep and glitch", E1M1 + ";wait3;@shot fading;wait26;@shot sweeping", mode="flat")
add("flat_menus", "2D menus: main, options, keys, settings", E1M1 + ";wait30;menu_main;wait5;@shot main;menu_options;wait5;@shot options;menu_keys;wait5;@shot keys;menu_vr;wait10;@shot settings", mode="flat")
add("flat_menuclip", "the 2D batch ungrouped: small pictures new to the scrap; 2D's clip rectangle (Search's cards sliding, cut at the list's ends); the multiplied background",
    "vr_draw_merge 0;hudstyle 0;vr_flat_visor 0;" + E1M1 + ";wait60;@shot bar;gl_texture_anisotropy 1;scr_menubgstyle 3;vr_menu_smooth_scroll_speed 1;menu_vr title Search;wait20;vr_mock_key text water;wait20;vr_mock_key mwheeldown;wait40;@shot search", mode="flat")
# Fill the console one frame before the readback. A wait after cvarlist lets frame-watch warnings scroll the text on a busy machine.
add("flat_console", "the console over the game", E1M1 + ";wait60;toggleconsole;wait59;clear;cvarlist con_;cvarlist scr_con;wait;@shot text;toggleconsole", mode="flat")
add("flat_water", "under water: r_waterwarp 1 and 2, the colour shift", RANGE + ";setpos 600 450 -150 0 0 0;wait100;@shot under;r_waterwarp 2;wait5;@shot warp2", mode="flat")
add("flat_beam", "the thunderbolt's beam; an enforcer's laser", RANGE + ";vr_test_give_wid 11;impulse 149;wait10;give c 50;impulse 55;wait60;+attack;wait12;@shot bolt;-attack;wait30;vr_physics_fire 4 0 -556 40;wait4;@shot laser", mode="flat")
add("flat_aa", "flat TAA; render scale 0.6; MSAA 4x", HALL + ";vr_flat_taa 1;wait80;@shot taa;vr_flat_taa 0;vr_flat_render_scale 0.6;wait10;@shot scaled;vr_flat_render_scale 1;vid_fsaa 4;wait10;@shot msaa", mode="flat")
add("flat_hdr", "HDR output forced on: the 8-bit view of it", HALL + ";vr_flat_hdr_force 1;wait80;@shot hdr", mode="flat")
add("flat_imgui", "ImGui windows over the game", E1M1 + ";wait30;vr_weatherstudio;wait20;@shot weather;vr_weatherstudio;vr_loadoutstudio;wait20;@shot loadout", mode="flat")
add("flat_split", "split screen, four seats: each its own view, HUD, visor, screen flashes", "deathmatch 0;coop 1;maxplayers 4;vr_seat_render_test 4;map e1m1;@expect tiles;@expect flashes", mode="flat", timeout=150, until="seat_render_test: [0-9]+ passed")
add("mixed_seats", "a headset's player and one at the desk: both eyes, the window with the second one's view and HUD, nobody's again when they leave", "deathmatch 0;coop 1;maxplayers 2;map e1m1;" + CALM + ";wait30;vr_coop_flatseat 1;wait80;@win desk;@ui eyes;vr_coop_flatseat 0;wait40;@win left")
add("flat_loading", "the loading panel over the last frame dimmed: the window, and the panel's own picture", "map e1m2;wait30;" + E1M1 + ";wait30;vr_load_panel_shot 0.5;map e1m2;wait30;vr_load_panel_shot 0;" + ";".join(
    "@expect %s_window;@expect %s" % (p, p) for p in ("entities", "models", "sounds")), mode="flat", unstable="the seconds under the bar")
add("flat_maps", "maps one after another: the new map's picture, nothing left of the old", E1M1 + ";wait30;map e1m2;wait60;@shot e1m2;map e1m1;" + CALM + ";wait100;@shot back", mode="flat")
add("flat_resize", "the window smaller, larger and as it was: its render targets made anew", HALL + ";wait60;vid_unlock;vid_width 800;vid_height 600;vid_restart;wait30;@shot small;vid_width 1280;vid_height 720;vid_restart;wait30;@shot large;vid_width 960;vid_height 540;vid_restart;wait30;@shot back", mode="flat")
add("flat_video", "frames taken one after another, as a video is made of them (vr_screenshot_frames)", RANGE + ";wait60;+left;wait5;vr_screenshot_frames 3;@expect first;@expect second;@expect third;wait10;-left", mode="flat")
add("flat_retro", "chunky pixels (r_scale 3); the software look", HALL + ";r_scale 3;wait60;@shot scale3;r_scale 1;r_softemu 3;wait5;@shot softemu", mode="flat")
