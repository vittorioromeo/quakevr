
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Round.hpp"

// vr_menu_pages.inc -- the VR menu's pages, included by vr_menu.cpp. The long ones are split into pages of a screenful
// or so (Graphics in seven).

[[nodiscard]] za::Vector<Item> pageMenuSettings()
{
    za::Vector<Item> items{
        row(opt::vr_menu_scale),
        command("Reset Menu Zoom", "vr_menu_zoom reset vr")
            .help("Menu Scale back to its default (the - and + buttons under the corner's buttons step it in the headset)."),
        row(opt::vr_menu_distance),
        row(opt::vr_intermission_panel_scale),
        row(opt::vr_menu_bindpanel_headset),
        row(opt::vr_menu_grab),
        row(opt::vr_menu_resolution),
        row(opt::vr_menu_sharpen),
        row(opt::vr_menu_status),
        row(opt::vr_menu_version),
        row(opt::vr_update_check),
        row(opt::vr_discord),
        row(opt::vr_menu_flat_scale),
        command("Reset Flat Menu Panel", "vr_menu_zoom reset flat")
            .help("The flat screen's VR menu panel back to its shipped size, in the window's middle."),
        // (Ironwail's niche desktop extras, from Options > HUD, Haptics and Sound: optfix)
        classic("OPT_PIXELASPECT").flatOnly().help("Square pixels, or 5:6 tall ones as Quake's 320x200 screens had (menus and HUD only)."),
        classic("OPT_SHOWSPEED").flatOnly().help("Your speed, under the crosshair."),
        // (menuopts, his words 2026-12-05: from Options > HUD, Haptics and Sound to Advanced Settings; Live Preview's
        // row is below, by the menu background's)
        classic("OPT_UIMOUSE", "Menu Mouse")
            .flatOnly()
            .help("Whether the mouse moves a pointer in the menus, and whether it clicks as it moves over items."),
        classic("OPT_CONALPHA").flatOnly().help("How see-through the console is."),
        classic("OPT_CONBRIGHTNESS").flatOnly().help("How dark the console's background picture is."),
        row(opt::vr_menu_fine_step),
        row(opt::vr_menu_section_gap),
        open("Menu Look", pageIndex(pageMenuLook)).help("Headers, folding sections, footers, highlights and gaps."),
        open("Laser Colour: Colours", pageIndex(pageColours)).help("Every colour is on HUD and Menus > Colours."),
        row(opt::vr_menu_recolor_strength),
        hueSlider("Red Colour", vr_menu_recolor_hue)
            .help("With Blood Red Menus: the hue they turn to. 0 red, the banner's (as shipped); 345 crimson, 20 a fiery red-orange. Player's: the Player Effects Hue."),
        row(opt::vr_menu_recolor_saturation),
        row(opt::vr_menu_spacing),
        row(opt::vr_menu_height),
        classic("OPT_MENUBGSTYLE", "Menu Background")
            .flatOnly() // (menurows: from Options > HUD, Haptics and Sound, item 17)
            .help("What is behind a menu on the desktop screen: the game dimmed, blurred, or nothing."),
        row(opt::scr_menubgalpha),
        classic("OPT_CONFIRMQUIT").bothModes().help("Ask before quitting."), // (menurows: item 17)
        row(opt::ui_live_preview),
        cycle("Menu Button", vr_menu_button, menuButtonChoices()).help(menuButtonHelp),
        row(opt::vr_menu_remember),
        row(opt::vr_menu_help_wpm),
        row(opt::vr_menu_dropdown),
        header("Fonts"), // (vr_fontstyle.cpp: each change remade at once)
    };
    for (const Item& i : fontRows(static_cast<int>(qvr::fontstyle::Surface::Menu)))
    {
        items.pushBack(i);
    }
    items.pushBack(
        command("Show a Sample Message", "vr_fontstyle_sample")
            .help("A centre message and a console line in white and gold, to see the font over the game as you tweak it."));
    return items;
}

// Menu Look (archive/ROUND25.md, "Menu look"): the menus' visual hierarchy, every part a setting.
[[nodiscard]] za::Vector<Item> pageMenuLook()
{
    return {
        header("Settings Pages"),
        row(opt::vr_menu_section_gap),
        row(opt::vr_menu_header_scale),
        row(opt::vr_menu_fold_time),
        command("Unfold Every Section", "vr_menu_folded \"\"").help("Every page's folded sections open again."),
        row(opt::vr_menu_minor_scale),
        row(opt::vr_menu_minor_alpha),
        row(opt::vr_menu_wheel_scroll),
        row(opt::vr_menu_smooth_scroll),
        row(opt::vr_menu_flash_time),
        row(opt::vr_menu_flash_strength),
        header("Main Menu"),
        row(opt::vr_menu_main_gap),
        row(opt::vr_menu_big_hl_alpha),
        header("Run Setup"),
        row(opt::vr_runsetup_big),
        row(opt::vr_menu_icon_size),
        row(opt::vr_menu_icon_dim),
        row(opt::vr_menu_icon_gap),
        row(opt::vr_menu_icon_name_pitch),
        header("Select Campaign"),
        row(opt::vr_menu_group_scale),
        row(opt::vr_menu_group_gap),
        row(opt::vr_menu_group_indent),
        header("Shortcut Buttons"),
        row(opt::vr_menu_toolbar_groups),
        header("Breadcrumbs"), // (menunav4, his item 8)
        row(opt::vr_menu_crumb_pad).flatOnly(),
        row(opt::vr_menu_crumb_pad_vr).vrOnly(),
    };
}

// A kind of text's font (vr_fontstyle.cpp): the same rows for each, on Menu > Fonts and Screens' font pages.
[[nodiscard]] za::Vector<Item> fontRows(int surface)
{
    const qvr::fontstyle::SurfaceCvars& c = qvr::fontstyle::cvars(static_cast<qvr::fontstyle::Surface>(surface));
    return {
        cycle("Upscaling", c.upscale, {{0.f, "Classic"}, {1.f, "Nearest 4x + Sharp Bilinear"}, {2.f, "Scale4x"}, {3.f, "4xBR"}})
            .help("How the text's 8-pixel font is enlarged. Classic: Quake's pixels, columns uneven at most sizes. Nearest 4x + Sharp Bilinear: the same pixels with even, soft edges. Scale4x: rounded diagonals, Quake's own colours. 4xBR: the smoothest slopes and curves."),
        slider("Outline Thickness", c.outline, 0.f, 2.f, 0.25f, "%.2f px")
            .help("An outline round the letters, in the font's pixels (an 8 x 8 letter's). 0: none. Never on boxes, sliders or Quake's textured pieces."),
        slider("Outline Red", c.outlineRgb[0], 0.f, 1.f, 0.05f, "%.2f"),
        slider("Outline Green", c.outlineRgb[1], 0.f, 1.f, 0.05f, "%.2f"),
        slider("Outline Blue", c.outlineRgb[2], 0.f, 1.f, 0.05f, "%.2f"),
        slider("Shadow Opacity", c.shadowOpacity, 0.f, 1.f, 0.05f, "%.2f")
            .help("A drop shadow under the letters (and their outline). 0: none."),
        slider("Shadow Size", c.shadowGrow, 0.f, 2.f, 0.25f, "%.2f px")
            .help("The shadow's shape grown by this many of the font's pixels. 0: the letter's own."),
        slider("Shadow Spread", c.shadowSpread, 0.f, 2.f, 0.25f, "%.2f px")
            .help("How soft the shadow is: its blur, in the font's pixels. 0: a hard copy."),
        slider("Shadow Offset X", c.shadowX, -2.f, 2.f, 0.25f, "%.2f px")
            .help("How far right the shadow falls (negative: left), in the font's pixels."),
        slider("Shadow Offset Y", c.shadowY, -2.f, 2.f, 0.25f, "%.2f px")
            .help("How far down the shadow falls (negative: up), in the font's pixels."),
        slider("Shadow Red", c.shadowRgb[0], 0.f, 1.f, 0.05f, "%.2f"),
        slider("Shadow Green", c.shadowRgb[1], 0.f, 1.f, 0.05f, "%.2f"),
        slider("Shadow Blue", c.shadowRgb[2], 0.f, 1.f, 0.05f, "%.2f"),
    };
}

[[nodiscard]] za::Vector<Item> pageCrosshairSettings()
{
    return {
        open("Crosshair: Options", pageIndex(pageVrsHudHapticsSound))
            .help("The crosshair's kind is on Options > HUD, Haptics and Sound."),
        row(opt::vr_crosshair_depth),
        row(opt::vr_crosshair_size),
        row(opt::vr_crosshair_alpha),
        open("Crosshair Hue: Colours", pageIndex(pageColours)).help("Every hue is on HUD and Menus > Colours."),
        row(opt::vr_crosshairy),
    };
}

[[nodiscard]] za::Vector<Item> pageFireParticles()
{
    return {
        row(opt::vr_fire_particles),
        header("Flames in the Air"),
        row(opt::vr_flame_wobble),
        row(opt::vr_flame_wobble_strength),
        row(opt::vr_flame_wobble_speed),
    };
}

// Explosion chunks in multiplayer (vr_explosion_debris_mp_max), its leftmost step -1: as many as in single player.
[[nodiscard]] Item explosionDebrisMultiplayerSlider()
{
    Item i          = row(opt::vr_explosion_debris_mp_max);
    i.negativeLabel = "Single Player's";
    return i;
}

// A separate tuning page for the physical blast fragments and their trails/glows.
[[nodiscard]] za::Vector<Item> pageExplosionDebris()
{
    return {
        row(opt::vr_explosion_debris),
        row(opt::vr_explosion_debris_count),
        row(opt::vr_explosion_debris_speed_min),
        row(opt::vr_explosion_debris_speed_max),
        row(opt::vr_explosion_debris_up),
        row(opt::vr_explosion_debris_size_min),
        row(opt::vr_explosion_debris_size_max),
        row(opt::vr_explosion_debris_life_min),
        row(opt::vr_explosion_debris_life_max),
        row(opt::vr_explosion_debris_bounce),
        row(opt::vr_explosion_debris_max),
        explosionDebrisMultiplayerSlider(),
        row(opt::vr_explosion_debris_trail),
        row(opt::vr_explosion_debris_lights),
        row(opt::vr_explosion_debris_light_radius),
        command("Preview an Explosion", "vr_explosion_debris_test")
            .help("Spawns an explosion effect ahead without blast damage. Requires a loaded map."),
    };
}

[[nodiscard]] za::Vector<Item> pageParticleSettings()
{
    return {
        open("Explosion Debris", pageIndex(pageExplosionDebris)),
        open("Fire Particles", pageIndex(pageFireParticles)),
        row(opt::vr_explosion_particles),
        row(opt::r_particles),
        row(opt::vr_particles),
        row(opt::vr_particle_mult),
        row(opt::vr_drips),
    };
}

// Locomotion > Desktop Screen Play > Third-Person Camera: the flat-screen over-the-shoulder camera (vr_flattp.cpp).
[[nodiscard]] za::Vector<Item> pageFlatThirdPerson()
{
    return {
        row(opt::vr_flat_tp),
        action("Toggle Now", [] { Cbuf_AddText("vr_flat_tp_toggle\n"); })
            .help("The third-person camera on or off now (vr_flat_tp_toggle: bind it to a key to switch while playing)."),
        row(opt::vr_flat_tp_shoulder_holsters),
        header("Where It Stands"),
        row(opt::vr_flat_tp_back),
        row(opt::vr_flat_tp_right),
        row(opt::vr_flat_tp_up),
        row(opt::vr_flat_tp_side),
        row(opt::vr_flat_tp_auto_swap),
        row(opt::vr_flat_tp_fov),
        header("Camera Angle"),
        row(opt::vr_flat_tp_pitch),
        row(opt::vr_flat_tp_yaw),
        row(opt::vr_flat_tp_roll),
        header("Walls"),
        row(opt::vr_flat_tp_probe),
        row(opt::vr_flat_tp_ease_out),
        row(opt::vr_flat_tp_ease_side),
        row(opt::vr_flat_tp_fade),
        row(opt::vr_flat_tp_fade_min),
        header("Aiming Down The Sights"),
        row(opt::vr_flat_tp_aim),
        row(opt::vr_flat_tp_aim_scale),
        header("Dying"),
        row(opt::vr_flat_tp_death),
        row(opt::vr_flat_tp_death_lift),
    };
}

// Locomotion > Desktop Screen Play > Visor HUD Look: the flat-screen visor HUD's settings (vr_visor.cpp).
[[nodiscard]] za::Vector<Item> pageVisorSettings()
{
    return {
        row(opt::vr_flat_visor),
        header("Panels"),
        visorScaleRow(1), // (menuopts: dimmed while the HUD is the status bar)
        row(opt::vr_flat_visor_opacity),
        row(opt::vr_flat_visor_log),
        row(opt::vr_flat_visor_autohide_log),
        row(opt::vr_flat_visor_log_width),
        row(opt::vr_flat_visor_log_out),
        row(opt::vr_flat_visor_centerprint),
        row(opt::vr_flat_visor_center_gap),
        row(opt::vr_flat_visor_center_width),
        row(opt::vr_flat_visor_center_pop),
        row(opt::vr_flat_visor_center_fade),
        row(opt::vr_flat_visor_side_out),
        row(opt::vr_flat_visor_side_scale),
        row(opt::vr_flat_visor_zoom),
        row(opt::vr_flat_visor_warp),
        row(opt::vr_flat_visor_sway),
        header("Frames and Glow"),
        row(opt::vr_flat_visor_edge),
        row(opt::vr_flat_visor_bevel),
        row(opt::vr_flat_visor_glow_outer),
        row(opt::vr_flat_visor_glow_inner),
        row(opt::vr_flat_visor_glow_width),
        header("Depth"),
        row(opt::vr_flat_visor_depth),
        row(opt::vr_flat_visor_depth_opacity),
        row(opt::vr_flat_visor_depth_size),
        row(opt::vr_flat_visor_depth_offset),
        row(opt::vr_flat_visor_depth_lag),
        row(opt::vr_flat_visor_depth_content_lag),
        row(opt::vr_flat_visor_depth_bevel),
        row(opt::vr_flat_visor_depth_bevel_width),
        command("Back Plate Colour: as Shipped", "vr_flat_visor_depth_color \"\"")
            .help("Each back plate in its panel's own colour, darker (vr_flat_visor_depth_color empty)."),
        command("Back Plate Colour: Gunmetal", "vr_flat_visor_depth_color \"0.34 0.36 0.4\"")
            .help("Each back plate a dark grey metal (vr_flat_visor_depth_color \"0.34 0.36 0.4\"; any \"r g b\" in the console)."),
        command("Back Plate Colour: Black", "vr_flat_visor_depth_color \"0 0 0\"")
            .help("Each back plate black (vr_flat_visor_depth_color \"0 0 0\")."),
        header("Glass"),
        row(opt::vr_flat_visor_glass_blur),
        row(opt::vr_flat_visor_glass_distort),
        row(opt::vr_flat_visor_glass_tint),
        row(opt::vr_flat_visor_glass_desat),
        row(opt::vr_flat_visor_frame),
        row(opt::vr_flat_visor_crt),
        row(opt::vr_flat_visor_scanlines),
        row(opt::vr_flat_visor_scanline_speed),
        row(opt::vr_flat_visor_scanline_width),
        row(opt::vr_flat_visor_ink_crt),
        row(opt::vr_flat_visor_ss),
        header("Effects"),
        row(opt::vr_flat_visor_damage),
        row(opt::vr_flat_visor_shake),
        row(opt::vr_flat_visor_shake_time),
        row(opt::vr_flat_visor_no_bt_tint),
        row(opt::vr_flat_visor_fog),
        row(opt::vr_flat_visor_fog_clear),
        row(opt::vr_flat_visor_low_health),
        row(opt::vr_flat_visor_boot),
        row(opt::vr_flat_visor_boot_seq),
    };
}

// vrtutorial's settings room: two menu panels on its wall (func_vr_worldui; his words 2026-12-01, words_1201e: "replace
// the wall of buttons in the vrtutorial map with a bespoke world-space menu panel that covers all those options, and
// smartly displays only what's useful for the current mode"): the old buttons' settings, the turning and the moving
// ones side by side. The other mode's rows are always hidden on them (worldPanelPage), so a flat screen shows the mouse's.
[[nodiscard]] za::Vector<Item> pageTutorialTurning()
{
    return {
        row(opt::vr_snap_turn).vrOnly(),
        row(opt::vr_turn_speed).vrOnly(),
        row(opt::vr_stick_swap).vrOnly(),
        row(opt::vr_bodycal_seated).vrOnly(),
        row(opt::vr_world_scale).vrOnly(),
        classic("OPT_MOUSESPEED").flatOnly().help("The mouse's look speed (sensitivity)."),
        classic("OPT_INVMOUSE").flatOnly().help("Moving the mouse forward looks down."),
        classic("OPT_FOV").flatOnly().help("How wide the desktop screen's view is, in degrees across."),
    };
}

[[nodiscard]] za::Vector<Item> pageTutorialMoving()
{
    return {
        row(opt::vr_comfort_preset).vrOnly(),
        row(opt::vr_movement_mode).vrOnly(),
        row(opt::vr_teleport_enabled).vrOnly(),
        row(opt::cl_alwaysrun),
        row(opt::cl_forwardspeed).vrOnly(), // (hutpanels: a flat screen's speed is not changed here)
        // (armsprint3, his note vrtesthall_2026-12-03_00-50-25: the arm-swing sprint shown here too, with its leniency)
        row(opt::vr_armrun).vrOnly(),
        row(opt::vr_armrun_leniency).vrOnly(),
    };
}

// vrtutorial's settings room's south side (gripgrab, his note vrstart_2026-12-20_04-03-08: "put the force grab settings
// there in a separate screen and have a table with a bunch of rocks or bricks ... test them directly in the same place
// where they can tweak them"). A flat screen, which aims by the view with a key of its own, has the leniency and the
// preview's glow (his words 2026-12-22: "show the world UI panel with force grab settings ... also in flatscreen mode").
[[nodiscard]] za::Vector<Item> pageTutorialForceGrab()
{
    return {
        row(opt::vr_forcegrab_button).vrOnly(),
        row(opt::vr_forcegrab_aim).vrOnly(),
        row(opt::vr_forcegrab_leniency),
        row(opt::vr_flat_grab_preview).flatOnly(),
    };
}

// vrtutorial's settings room's keys (tutbinds, his note vrtutorial_2026-12-06_01-03-35: "two more panels that allow the
// player to rebind the most common flat screen key bindings ... select the binding and then ... a prompt to rebind it
// or cancel ... There should also be a reset option"): the flat screen's keyboard and mouse keys of the actions most
// used (vr_bindpanel.cpp's), two tall panels beside the settings. A row clicked waits for a key in the game (menu::
// worldCaptureKey: Escape cancels, none reaches the game); Reset puts its panel's keys back. With a controller in use
// the wall shows the Controller Bindings screen in their place (vr_worldui.cpp: a panel's `session`).
[[nodiscard]] za::Vector<Item> pageTutorialKeysMoving()
{
    return {
        bindRow("Forward", "+forward").flatOnly(),
        bindRow("Back", "+back").flatOnly(),
        bindRow("Step Left", "+moveleft").flatOnly(),
        bindRow("Step Right", "+moveright").flatOnly(),
        bindRow("Jump", "+jump").flatOnly(),
        bindRow("Run", "+speed").flatOnly(),
        tallRow(keyRow("Crouch / Slide", vr_flat_key_crouch).flatOnly()),
        tallRow(keyRow("Lie Down", vr_flat_key_prone).flatOnly()),
        bindRow("Fire", "+attack").flatOnly(),
        bindRow("Aim / Off Hand", "+offhandattack").flatOnly(),
        tallRow(keyRow("Reload", vr_flat_key_reload).flatOnly()),
        tallRow(action("Reset These Keys", []() { resetKeyRows(pageTutorialKeysMoving()); })
                    .flatOnly()
                    .help("Puts the keys on this panel back as Quake VR ships them.")),
    };
}

[[nodiscard]] za::Vector<Item> pageTutorialKeysHands()
{
    return {
        tallRow(keyRow("Grab", vr_flat_key_pull).flatOnly()),
        tallRow(keyRow("Force Grab", vr_flat_key_grab).flatOnly()),
        tallRow(keyRow("Throw / Drop", vr_flat_key_throw).flatOnly()),
        tallRow(keyRow("Grenade", vr_flat_key_grenade).flatOnly()),
        tallRow(keyRow("Holster Menu", vr_flat_key_holster_menu).flatOnly()),
        tallRow(keyRow("Wheel: Left Hand", vr_flat_key_cycle_left).flatOnly()),
        tallRow(keyRow("Wheel: Right Hand", vr_flat_key_cycle_right).flatOnly()),
        tallRow(keyRow("Swap Hands", vr_flat_key_swap).flatOnly()),
        tallRow(keyRow("Shove", vr_flat_key_shove).flatOnly()),
        tallRow(keyRow("Punch", vr_flat_key_punch).flatOnly()),
        tallRow(keyRow("Lighter", vr_flat_key_lighter).flatOnly()),
        tallRow(keyRow("Flashlight", vr_flat_key_flashlight).flatOnly()),
        tallRow(action("Reset These Keys", []() { resetKeyRows(pageTutorialKeysHands()); })
                    .flatOnly()
                    .help("Puts the keys on this panel back as Quake VR ships them.")),
    };
}

// vrtutorial's pool (his VR note 2026-11-30 16:46: "replace the swimming button with a world UI panel, a bespoke one
// with the swimming option. If there is any other option here that would make sense to add other than the simple
// choice between immersive and vanilla, please add it, but do not overwhelm the player"): the style, the stick's speed
// while stroking, how you leave the water (the headset's). (His words 2026-12-01, words_1201t 10: no Air Supply, "a
// balance setting not meant to be changed by the user", nor Underwater FX, "niche/deprecated"; a flat screen has none
// of these rows left, so its panel is not shown there: menu::worldPageShown.)
[[nodiscard]] za::Vector<Item> pageTutorialSwimming()
{
    return {
        cycle("Swimming", vr_swim, {{1.f, "Immersive"}, {0.f, "Vanilla"}})
            .vrOnly()
            .help("Immersive: stroke with your arms, as a breaststroke, to swim (the stick is slowed in water). "
                  "Vanilla: the stick swims you where you look, as in Quake."),
        row(opt::vr_swim_stick_speed).vrOnly(),
        row(opt::vr_water_jump).vrOnly(),
        // (vrmantle, his VR note 2026-12-12 17:25: the way out of the pool: pushing down on its edge)
        row(opt::vr_climb_push).vrOnly(),
        row(opt::vr_climb_push_weapons).vrOnly(),
        row(opt::vr_climb_push_water).vrOnly(),
    };
}

// vrtutorial's first climbing area (vrmantle, his VR note 2026-12-12 17:25: "a world UI panel for the mantling related
// settings so that people can actually tweak them as they play around in the tutorial"): Automatic Mantling's four; a
// flat screen: its own mantle's switch, reach and height.
[[nodiscard]] za::Vector<Item> pageTutorialMantling()
{
    return {
        row(opt::vr_climb_push).vrOnly(),
        row(opt::vr_climb_push_weapons).vrOnly(),
        row(opt::vr_climb_push_water).vrOnly(),
        row(opt::vr_climb_push_strict).vrOnly(),
        row(opt::vr_flat_mantle).flatOnly(),
        row(opt::vr_flat_mantle_reach).flatOnly(),
        row(opt::vr_flat_mantle_height).flatOnly(),
    };
}

// The Spillway. Keep labels short enough for a fingertip-sized row on the fixed-width panels.
#define T(label, var)       toggle(label, var)
#define B(n, label, action) command(label, "vr_spill " #n " " action)
#define SPILL(n, title, a, b, c, d, ...)                                               \
    [[nodiscard]] za::Vector<Item> pageSpillway##n()                                   \
    {                                                                                  \
        return {__VA_ARGS__, command("Retake (reload map)", "vr_spill " #n " reset")}; \
    }
#include "vr_spill_stations.inc"
#undef SPILL
#undef B
#undef T

// The melee practice room's panel (the map vrmelee; yardmaps s4, his note vrarena_2026-12-12_21-01-41: "a small bespoke
// map just for melee", and his answer "let's give full control to the player"): the enemy and its melee weapon (the
// weapons that enemy may hold: the page is built again when the enemy changes), a random one of each, and the
// buttons: one enemy at a time, only when he presses (vr_meleeroom.cpp).
[[nodiscard]] za::Vector<Item> pageMeleePractice()
{
    za::Vector<Item>   out;
    za::Vector<Choice> enemies, weapons;
    for (int k = 0; k < meleeroom::enemyCount(); k++)
    {
        if (const char* name = meleeroom::enemyName(k))
        {
            enemies.pushBack(Choice{static_cast<float>(k), name});
        }
    }
    for (int i = 0; i < meleeroom::weaponCount(); i++)
    {
        weapons.pushBack(Choice{static_cast<float>(meleeroom::weaponCode(i)), meleeroom::weaponLabel(i)});
    }
    meleeroom::pageBuilt();
    if (!enemies.empty())
    {
        out.pushBack(cycle("Enemy", "vr_melee_room_enemy", ZA_MOVE(enemies))
                         .help("The enemy the Spawn button makes. Random Enemy picks one for you."));
        out.pushBack(cycle("Weapon", "vr_melee_room_weapon", ZA_MOVE(weapons))
                         .help("The melee weapon that enemy holds, of those it can hold (its bare fists first). Random "
                               "Weapon picks one for you."));
    }
    else
    {
        out.pushBack(info(meleeroom::guestNote));
    }
    out.pushBack(toggle("Random Enemy", "vr_melee_room_random_enemy")
                     .help("Spawn makes a different enemy each time, picked at random."));
    out.pushBack(toggle("Random Weapon", "vr_melee_room_random_weapon")
                     .help("Spawn gives the enemy a random melee weapon of those it can hold, or its bare fists."));
    out.pushBack(action("Spawn", meleeroom::spawnNow)
                     .help("Makes the enemy in the middle of the room, facing you. One enemy at a time: the one before "
                           "leaves if it still stands."));
    out.pushBack(action("Clear", meleeroom::clearNow).help("Removes the enemy, the bodies and the weapons they dropped."));
    out.pushBack(action("Refill Health", meleeroom::healNow).help("Your health back to 100."));
    return out;
}

// vrtutorial's firing range (his VR note 2026-11-30 16:51: "substitute the wall with the buttons with some UI world
// panels that contain the same options and maybe more of them"): the old buttons' five (Reloading, Weapon Mode,
// Two-Handed Aim, Weapon Grip, Crosshair) and Magnetic Holsters; flat: its reloading, auto reload, the right click's
// ironsight, its crosshair and whether the visor's stays still (his words 2026-12-01, words_1201t 11).
[[nodiscard]] za::Vector<Item> pageTutorialWeapons()
{
    return {
        reloadingRow(cycle("Reloading", vr_reload_mode, reloadChoices())
                         .help("Guns have magazines. Immersive: the shotgun is loaded a shell at a time from the ammo pouch on "
                               "your belt, the other guns at the hip holsters. Simple: a gun held at a hip holster reloads. "
                               "Disabled: no reloading.")),
        row(opt::vr_flat_autoreload).flatOnly(),
        cycle("Two-Handed Aim", vr_2h_mode, {{2.f, "Virtual Stock"}, {1.f, "Basic"}, {0.f, "Off"}})
            .vrOnly()
            .help("Hold a gun with both hands to steady it. Virtual Stock: a gun brought near your shoulder also aims "
                  "from it, as against a real stock."),
        row(opt::vr_weapon_grip_mode).vrOnly(),
        row(opt::vr_magholster).vrOnly(),
        row(opt::vr_flat_aim_mode).flatOnly(),
        byMode(row(opt::vr_crosshair),
               cycle("Crosshair", vr_menu_flat_crosshair, {{0.f, "Visor"}, {1.f, "Classic"}, {2.f, "Off"}})
                   .help("Visor: the visor's crosshair, at the place each gun's shot will hit. Classic: Quake's crosshair "
                         "in the middle of the screen. Off: none.")),
        row(opt::vr_flat_xhair_static).flatOnly(),
    };
}

// vrtutorial's darkness lesson (his VR note 2026-11-30 16:51: "a panel that contains options regarding the flashlight
// use ... the flashlight side ... whether the flashlight is needed or not ... the light contrast and ambient light so
// that people can decide whether they want to play with the flashlight or not"): the flashlight on or off, its side
// (the headset's), its key (flat), and the two lighting sliders (lower contrast, more ambient: no flashlight needed).
[[nodiscard]] za::Vector<Item> pageTutorialFlashlight()
{
    return {
        row(opt::vr_flashlight),
        cycle("Belt Lighter", vr_lighter, {{0.f, "Off"}, {1.f, "On"}}),
        open("Lighter Settings", pageIndex(pageLighter)),
        row(opt::vr_flashlight_side).vrOnly(),
        keyRow("Flashlight Key", vr_flat_key_flashlight)
            .flatOnly()
            .help("The key that switches your flashlight on and off. Enter, then press the key."),
        slider("Light Contrast", "vr_light_contrast", 1.f, 2.5f, 0.02f, "%.2f")
            .extend()
            .help("Darker shadows with lamps as bright: higher is moodier and needs the flashlight (1: Quake's)."),
        slider("Ambient Light", "vr_ambient_light", 0.f, 0.4f, 0.01f, "%.2f")
            .extend()
            .help("Light in the places no lamp reaches: raise it (and lower Light Contrast) to see the levels without "
                  "the flashlight (0: none)."),
    };
}

// (Climbing has its own page; the swimming toggle is on Swimming.)
[[nodiscard]] za::Vector<Item> pageLocomotionSettings()
{
    return {
        header("Movement"),
        row(opt::vr_comfort_preset),
        row(opt::vr_movement_mode),
        row(opt::vr_deadzone),
        row(opt::vr_deadzone_outer),
        row(opt::vr_move_snap),
        row(opt::vr_move_hold),
        row(opt::vr_move_curve),
        row(opt::vr_move_autorun),
        row(opt::vr_move_autorun_threshold),
        row(opt::vr_armrun),
        row(opt::vr_armrun_leniency),
        row(opt::vr_armrun_firestop),
        row(opt::cl_forwardspeed),
        row(opt::cl_alwaysrun),
        row(opt::vr_sprint_toggle),
        row(opt::vr_stick_click_debounce),
        row(opt::vr_move_doubletap),
        row(opt::vr_move_doubletap_window),
        row(opt::cl_movespeedkey),
        row(opt::vr_crouch_speed),
        row(opt::vr_crouch_speed_scale),
        row(opt::vr_slope_walk),
        header("Sliding and Wall Jumps"),
        row(opt::vr_slide),
        row(opt::vr_slide_stick_threshold),
        row(opt::vr_slide_stick_angle),
        row(opt::vr_stick_up),
        row(opt::vr_crouch_button), // (crouchtut: also on Options > Locomotion and Controls and Seated Play)
        row(opt::vr_seated_crouch_depth),
        row(opt::vr_slide_body),
        row(opt::vr_slide_legs),
        row(opt::vr_slide_camera),
        row(opt::vr_slide_camera_time),
        row(opt::vr_walljump),
        header("Desktop Screen Play"),
        action("Flat Keys (Key Setup)", []() { M_Menu_Keys_At("vr_flat_key_lean_left"); })
            .help("The keys flat play reads itself (leans, swap, grab, shove, punch, reload, drop, grenade, bullet time, flashlight, holster menu...) "
                  "are in Key Setup (Options > Keyboard, Mouse and Controller), their own group at the top of the list: rebind or clear them there as any bind. "
                  "A key that is both a flat key and a bind is marked !: in flat play the flat key wins."),
        action("Reset Flat Keys", []() { VR_FlatKeysReset(); })
            .help("Every flat key (Key Setup's Quake VR (flat screen) group) back to its default."),
        // (Ironwail's niche mouse rows, from Options > Keyboard, Mouse and Controller: optfix)
        classic("OPT_ALWAYSMLOOK").flatOnly().help("The mouse looks around (off: it moves you forward and back)."),
        classic("OPT_LOOKSTRAFE").flatOnly().help("With the mouse look key held, the mouse steps sideways."),
        classic("OPT_LOOKSPRING").flatOnly().help("The view springs back to level when you let go of the mouse look key."),
        row(opt::vr_flat_aim_mode),
        row(opt::vr_flat_block_ads_reload),
        row(opt::vr_flat_lighter_pitch),
        row(opt::vr_flat_lighter_yaw),
        row(opt::vr_flat_lighter_roll),
        row(opt::vr_flat_aim_zoom),
        row(opt::vr_flat_zoom_centre),
        row(opt::vr_flat_zoom_visor),
        row(opt::vr_flat_aim_sens),
        row(opt::vr_flat_aim_sens_match),
        row(opt::vr_flat_wall_shot),
        header("Desktop Crosshair"),
        row(opt::vr_flat_xhair),
        row(opt::vr_flat_xhair_style),
        row(opt::vr_flat_xhair_size),
        row(opt::vr_flat_xhair_thickness),
        row(opt::vr_flat_xhair_gap),
        row(opt::vr_flat_xhair_opacity),
        row(opt::vr_flat_xhair_outline),
        row(opt::vr_flat_xhair_glow),
        row(opt::vr_flat_xhair_static),
        row(opt::vr_flat_xhair_snap),
        row(opt::vr_flat_xhair_smooth),
        row(opt::vr_flat_xhair_kick),
        row(opt::vr_flat_xhair_kick_max),
        row(opt::vr_flat_xhair_kick_smooth),
        row(opt::vr_flat_xhair_reload_alpha),
        header("Desktop Reloading and Holsters"),
        flatReloadingRow().flatOnly(),
        row(opt::vr_flat_autoreload),
        row(opt::vr_flat_proc_reload),
        row(opt::vr_flat_dual_reload),
        row(opt::vr_flat_holsters),
        row(opt::vr_flat_holster_menu_mode),
        row(opt::vr_flat_holster_menu_timescale),
        row(opt::vr_flat_holster_menu_blur),
        row(opt::vr_flat_holster_menu_xhair_fade),
        row(opt::vr_flat_holster_menu_size),
        row(opt::vr_flat_holster_menu_levelbar),
        row(opt::vr_flat_holster_menu_fade_time),
        row(opt::vr_flat_holster_menu_cursor_speed),
        row(opt::vr_flat_holster_menu_crt),
        row(opt::vr_flat_wheel),
        row(opt::vr_flat_wheel_hold),
        row(opt::vr_flat_wheel_size),
        row(opt::vr_flat_holster_drop_ahead),
        row(opt::vr_flat_unload_volume),
        row(opt::vr_flat_ssg_break),
        row(opt::vr_flat_mag_eject),
        row(opt::vr_flat_revolver_eject),
        row(opt::vr_flat_grenade),
        row(opt::vr_flat_grenade_arm_mode),
        row(opt::vr_flat_swap_anim),
        header("Desktop Handling and Shoving"),
        row(opt::vr_flat_grab_preview),
        row(opt::vr_flat_grab_hold),
        row(opt::vr_flat_drag_slowdown),
        row(opt::vr_flat_overhand_both),
        row(opt::vr_flat_1h_dagger),
        row(opt::vr_flat_1h_axe),
        row(opt::vr_flat_shove),
        row(opt::vr_flat_shove_cooldown),
        row(opt::vr_flat_shove_push),
        row(opt::vr_flat_shove_reach),
        row(opt::vr_flat_shove_damage),
        row(opt::vr_flat_shove_wind_time),
        row(opt::vr_flat_shove_push_time),
        row(opt::vr_flat_shove_hold_time),
        row(opt::vr_flat_shove_recover_time),
        row(opt::vr_flat_shove_anim_reach),
        header("Desktop View"),
        row(opt::vr_flat_hud),
        row(opt::vr_flat_visor),
        open("Visor HUD Look", pageIndex(pageVisorSettings)).help("The visor HUD's panels, mounts, glass, depth and effects."),
        row(opt::vr_flat_crouch_fire),
        row(opt::vr_flat_crouch_swim),
        row(opt::vr_flat_pitch_up),
        row(opt::vr_flat_pitch_down),
        row(opt::vr_flat_death_vomit),
        row(opt::vr_flat_death_vomit_look),
        row(opt::vr_flat_body_height),
        header("Desktop Climbing"),
        row(opt::vr_flat_mantle),
        row(opt::vr_flat_mantle_reach),
        row(opt::vr_flat_mantle_height),
        row(opt::vr_flat_mantle_look),
        row(opt::vr_flat_mantle_look_max),
        row(opt::vr_flat_mantle_time),
        row(opt::vr_flat_mantle_grunt_delay),
        row(opt::vr_flat_mantle_fp),
        row(opt::vr_flat_ladder),
        row(opt::vr_flat_rope),
        row(opt::vr_flat_slide),
        row(opt::vr_flat_tp),
        open("Third-Person Camera", pageIndex(pageFlatThirdPerson))
            .help("The over-the-shoulder camera's offsets, shoulder, field of view, walls and aiming."),
        header("Desktop Speed Effects"),
        row(opt::vr_flat_speed_fov),
        row(opt::vr_flat_speed_fov_max),
        row(opt::vr_flat_speed_fov_from),
        row(opt::vr_flat_speed_fov_top),
        row(opt::vr_flat_slide_fov_bonus),
        row(opt::vr_flat_mantle_fov_bonus),
        row(opt::vr_flat_mantle_fov_ease),
        row(opt::vr_flat_mantle_fov_ease_out),
        row(opt::vr_flat_speed_fov_ease),
        row(opt::vr_flat_speed_fov_ease_out),
        row(opt::vr_flat_lean),
        row(opt::vr_flat_lean_toggle),
        row(opt::vr_flat_lean_mouse),
        header("Desktop Free Camera"),
        row(opt::vr_flat_flycam),
        row(opt::vr_flat_flycam_pause),
        row(opt::vr_flat_flycam_speed),
        row(opt::vr_flat_flycam_accel),
        row(opt::vr_flat_flycam_fast),
        header("Close Quarters"),
        row(opt::vr_closequarters),
        row(opt::vr_closequarters_live),
        row(opt::vr_closequarters_start),
        row(opt::vr_closequarters_end),
        row(opt::vr_closequarters_min),
        row(opt::vr_closequarters_strafe),
        row(opt::vr_closequarters_angle),
        row(opt::vr_closequarters_angle_falloff),
        row(opt::vr_closequarters_brake),
        row(opt::vr_closequarters_braking),
        header("Turning"),
        row(opt::vr_menu_turning),
        cycle("Snap Angle", vr_snap_turn, {{0.f, "Smooth"}, {30.f, "30"}, {45.f, "45"}, {90.f, "90"}})
            .help("Choose the angle for each snap. Turning Mode Off disables stick turning."),
        row(opt::vr_turn_speed),
        row(opt::vr_enable_joystick_turn).developer(),
        header("Teleport"),
        row(opt::vr_teleport_enabled),
        row(opt::vr_teleport_range),
        header("Leaning"),
        row(opt::vr_lean_radius),
        row(opt::vr_lean_recenter),
        row(opt::vr_lean_detect),
        row(opt::vr_lean_turn),
        header("Room Scale"),
        row(opt::vr_roomscale_move_mult),
        row(opt::vr_roomscale_jump),
        row(opt::vr_roomscale_jump_threshold),
    };
}

[[nodiscard]] za::Vector<Item> pageStamina();

// Split from Locomotion: climbing ledges and rungs.
[[nodiscard]] za::Vector<Item> pageClimbing()
{
    return {
        header("Climbing"),
        row(opt::vr_climb_min_height),
        row(opt::vr_climb_fling),
        row(opt::vr_climb_momentum),
        row(opt::vr_climb_push),
        row(opt::vr_climb_push_weapons),
        row(opt::vr_climb_push_water),
        row(opt::vr_climb_push_strict),
        row(opt::vr_climb_blast_letgo),
        row(opt::vr_climb_leniency),
        row(opt::vr_climb_leniency_air),
        row(opt::vr_climb_air_grab_time),
        row(opt::vr_climb_touch),
        row(opt::vr_climb_over_top),
        row(opt::vr_climb_free_hand),
        row(opt::vr_climb_slide)
            .extend()
            .help("When your body can't follow your hands along a ledge (past your arm's reach, against a wall), the hand slides along it and stays on your controller. Off: it stays where it took hold, and drifts away from your controller."),
        row(opt::vr_physsound_grab),
        row(opt::vr_physsound_chain),
        row(opt::vr_rope_shapes),
        row(opt::vr_rope_cut_speed),
        row(opt::vr_climb_mantle_height),
        row(opt::vr_climb_mantle_trigger),
        row(opt::vr_climb_mantle_slope),
        row(opt::vr_climb_mantle_grunt),
        cycle("Mantle Grunt Sound", "vr_climb_mantle_grunt_sound", gruntChoices())
            .help("Which grunt the mantle makes. Hard landing (the default): the strained \"oof\" of landing from a height, so it doesn't sound like a jump. The deeper ones are Quake's played slower. Hear it with Hear Mantle Grunt."),
        command("Hear Mantle Grunt", "vr_climb_mantle_grunt_test").help("Plays the mantle's grunt as set, at full volume."),
        header("Climbing Props"),
        row(opt::vr_climb_props),
        row(opt::vr_climb_prop_min_height),
        row(opt::vr_climb_prop_leniency),
        header("Climbing Stamina"),
        open("Climbing Stamina: Stamina", pageIndex(pageStamina)).help("What hanging from a hold costs is on Combat > Stamina."),
        row(opt::vr_climb_stamina_slip),
        open("Tired Arms (Stamina)", pageIndex(pageStamina))
            .help("Low on stamina, your arms shake while you hang (looks only) and your hands get heavy: on the Stamina page."),
        header("Hand on a Hold (Looks Only)"),
        row(opt::vr_climb_hand_out),
        row(opt::vr_climb_hand_up),
        row(opt::vr_climb_hand_side),
        row(opt::vr_climb_hand_turn_blend),
        row(opt::vr_climb_hand_pitch),
        row(opt::vr_climb_hand_yaw),
        row(opt::vr_climb_hand_roll),
        row(opt::vr_climb_rung_grip),
    };
}

// Swimming (vr_physics.cpp, "Swimming"): the stick in water, the strokes, and telling a stroke from
// the return of the arms for the next one.
void resetSwimming()
{
    static constexpr const char* names[] =
        {"vr_swim",
         "vr_swim_shallow_speed",
         "vr_swim_wade_speed",
         "vr_swim_stick_speed",
         "vr_swim_stroke",
         "vr_swim_stroke_min",
         "vr_swim_palm",
         "vr_swim_stroke_assist",
         "vr_swim_max_speed",
         "vr_swim_look",
         "vr_swim_recovery",
         "vr_swim_glide",
         "vr_swim_power_threshold",
         "vr_swim_power_knee",
         "vr_swim_power_whole",
         "vr_swim_intent_memory",
         "vr_swim_reverse_damp",
         "vr_swim_reverse_speed",
         "vr_swim_flat_exp",
         "vr_swim_speed_exp",
         "vr_swim_palm_dir",
         "vr_swim_against_palm",
         "vr_swim_stroke_pitch",
         "vr_air_supply",
         "vr_water_jump"};
    for (const char* name : names)
    {
        if (cvar_t* var = Cvar_FindVar(name))
        {
            Cvar_SetQuick(var, var->default_string);
        }
    }
}

[[nodiscard]] za::Vector<Item> pageSwimSettings()
{
    return {
        header("Swimming"),
        row(opt::vr_swim),
        row(opt::vr_swim_shallow_speed).developer(),
        row(opt::vr_swim_wade_speed).developer(),
        row(opt::vr_swim_stick_speed),
        row(opt::vr_air_supply),
        row(opt::vr_water_jump),
        header("Strokes"),
        row(opt::vr_swim_stroke).developer(),
        row(opt::vr_swim_speed_exp),
        row(opt::vr_swim_palm).developer(),
        row(opt::vr_swim_against_palm).developer(),
        row(opt::vr_swim_flat_exp).developer(),
        row(opt::vr_swim_recovery).developer(),
        row(opt::vr_swim_palm_dir).developer(),
        row(opt::vr_swim_stroke_min),
        header("Stroke or Return?"),
        row(opt::vr_swim_power_threshold).developer(),
        row(opt::vr_swim_power_knee).developer(),
        row(opt::vr_swim_power_whole),
        row(opt::vr_swim_intent_memory).developer(),
        row(opt::vr_swim_reverse_damp).developer(),
        row(opt::vr_swim_reverse_speed),
        header("Direction and Speed"),
        row(opt::vr_swim_look).developer(),
        row(opt::vr_swim_stroke_assist).developer(),
        row(opt::vr_swim_stroke_pitch).developer(),
        row(opt::vr_swim_glide).developer(),
        row(opt::vr_swim_max_speed).developer(),
        action("Reset Swimming to Defaults", resetSwimming).help("Every setting on this page back to its default."),
    };
}

// Hand Calibration (Hand/Gun Calibration's first section; hands::calibration): the page shows the off hand's own
// sliders (vr_handcal_off_mirror 0) or not; items() builds it again when that changes.
int handCalPageOwn = -1;

// Match Controller Preview: each hand calibrated (moved only) so that the middle of the empty hand's fist is on the
// Show Controller preview's point; the off hand too when it has its own values.
void matchControllerPreview()
{
    const hands::State& s       = hands::current();
    const float         cm      = 0.01f * units::metresToUnits();
    const bool          own     = vr_handcal_off_mirror.ofThisSeat() == 0.f;
    int                 matched = 0;
    for (const int hand : {HAND_MAIN, HAND_OFF})
    {
        if (hand == HAND_OFF && !own)
        {
            continue;
        }
        glm::vec3 d;
        if (!s.valid || !vrActive() || !view::previewGripMove(s, hand, d))
        {
            Con_Printf("Match Controller Preview: the %s hand isn't drawn: try again in a map, with that hand tracked\n",
                       hand == HAND_MAIN ? "main" : "off");
            continue;
        }
        glm::vec3 f, r, u;
        hands::angleVectors(s.gripRot[hand], f, r, u);
        const glm::vec3 local = glm::vec3{glm::dot(d, f), -glm::dot(d, r), glm::dot(d, u)} / cm;
        cvar_t&         x     = hand == HAND_MAIN ? vr_handcal_x : vr_handcal_off_x;
        cvar_t&         y     = hand == HAND_MAIN ? vr_handcal_y : vr_handcal_off_y;
        cvar_t&         z     = hand == HAND_MAIN ? vr_handcal_z : vr_handcal_off_z;
        const auto      set   = [](cvar_t& var, float v)
        { Cvar_SetQuick(&var, va("%.2f", za::round((var.value + v) * 100.f) / 100.f + 0.f)); };
        set(x, local.x);
        set(y, local.y);
        set(z, local.z);
        Con_Printf("Match Controller Preview: %s hand moved %+.2f %+.2f %+.2f cm (now %s %s %s)\n",
                   hand == HAND_MAIN ? "main" : "off",
                   local.x,
                   local.y,
                   local.z,
                   x.string,
                   y.string,
                   z.string);
        matched++;
    }
    S_LocalSound(matched ? "misc/menu2.wav" : "misc/menu3.wav");
}

// The calibration's moves and rolls back to their defaults (the shipped calibration, which the shipped weapon offsets
// were set over; not the pitch and yaw: they are the aim).
void resetHandMoves()
{
    for (cvar_t* var :
         {&vr_handcal_x,
          &vr_handcal_y,
          &vr_handcal_z,
          &vr_handcal_roll,
          &vr_handcal_off_x,
          &vr_handcal_off_y,
          &vr_handcal_off_z,
          &vr_handcal_off_roll})
    {
        Cvar_SetQuick(var, var->default_string);
    }
}

// The hand calibration first.
[[nodiscard]] za::Vector<Item> pageHandGunCalibration()
{
    const char* moveHelp =
        "Moves the whole hand, and what it holds (its aim, muzzle and melee with it), along the controller's "
        "own axes: X along the handle, Y left, Z up (Show Controller's red, green, blue). Centimetres.";
    const char* rollHelp =
        "Turns the whole hand, and what it holds, about where it points, through the controller's grip "
        "(the handle's middle): the right side down. Doesn't change where it aims.";
    za::Vector<Item> list{
        open("Fingers and Collisions", pageIndex(pageFingersCollisions))
            .help("The jointed hand's fingers fitting what it holds, and hands and weapons stopping at walls, weapons and models."),
        header("Hand Calibration"),
        info([]() -> const char* { return "1. Hold the controller as you always do."; }),
        info([]() -> const char* { return "2. Show Controller on, and look at it."; }),
        info([]() -> const char* { return "3. Move and turn the hand until the"; }),
        info([]() -> const char* { return "controller sits in its palm, just where"; }),
        info([]() -> const char* { return "your real one is."; }),
        row(opt::vr_show_controller),
        row(opt::vr_handcal_x).help(moveHelp),
        row(opt::vr_handcal_y).help(moveHelp),
        row(opt::vr_handcal_z).help(moveHelp),
        row(opt::vr_gunangle),
        row(opt::vr_offhandpitch),
        row(opt::vr_gunyaw),
        row(opt::vr_handcal_roll).help(rollHelp),
        row(opt::vr_handcal_off_mirror),
    };
    handCalPageOwn = vr_handcal_off_mirror.ofThisSeat() == 0.f ? 1 : 0;
    if (handCalPageOwn)
    {
        list.pushBackMultiple(row(opt::vr_handcal_off_x).help(moveHelp),
                              row(opt::vr_handcal_off_y).help(moveHelp),
                              row(opt::vr_handcal_off_z).help(moveHelp),
                              row(opt::vr_offhandyaw),
                              row(opt::vr_handcal_off_roll).help(rollHelp));
    }
    list.pushBackMultiple(action("Match Controller Preview", matchControllerPreview)
                              .help("Moves each hand (X, Y, Z only) so that the middle of its empty fist is on the preview's point (the "
                                    "middle of the handle, where OpenXR puts the fist). Then turn it (Pitch, Yaw, Roll) to fit, and move "
                                    "it again. The off hand only with its own values; needs the jointed hand."),
                          action("Reset Moves and Rolls", resetHandMoves)
                              .help("Both hands' X, Y, Z and Roll back to their defaults (the calibration the weapon offsets were set with). "
                                    "Pitch and Yaw stay."),
                          header("Guns"),
                          row(opt::vr_gunmodelscale),
                          row(opt::vr_gunmodely),
                          row(opt::vr_gun_z_offset),
                          row(opt::vr_finger_grip_bias),
                          row(opt::vr_finger_auto_close_thumb),
                          row(opt::vr_weapon_button_cone),
                          row(opt::vr_weapon_button_depth),
                          row(opt::vr_ammo_switch_empty_hand));
    return list;
}

// Split from Hand/Gun Calibration: the jointed hand's fingers, and hands and weapons against models.
[[nodiscard]] za::Vector<Item> pageFingersCollisions()
{
    return {
        header("Fingers"),
        row(opt::vr_hand_fit),
        row(opt::vr_hand_fit_thumb_outside),
        row(opt::vr_hand_fit_thumb_wide),
        header("Against Monsters and Things"),
        row(opt::vr_model_collide),
    };
}

[[nodiscard]] za::Vector<Item> pagePlayerCalibration()
{
    return {
        open("World Scale and Floor Offset: Body and Display", pageIndex(pageBodyDisplay))
            .help("World Scale and Floor Offset are on Body and Display."),
    };
}

// (The parry settings are on Parry and Bash.) And the headbutt.
[[nodiscard]] za::Vector<Item> pageMeleeSettings()
{
    return {
        row(opt::vr_melee_speed),
        row(opt::vr_melee_pommel_wait),
        row(opt::vr_melee_butt_run),
        row(opt::vr_melee_punch_mult),
        row(opt::vr_melee_slap),
        row(opt::vr_melee_slap_mult),
        row(opt::vr_melee_dmg_multiplier),
        row(opt::vr_melee_dmg_min),
        row(opt::vr_melee_dmg_max),
        row(opt::vr_melee_range_multiplier),
        row(opt::vr_melee_wall_hold),
        row(opt::vr_melee_bloodlust),
        row(opt::vr_melee_bloodlust_mult),
        open("Weapon Damage", pageIndex(pageWeaponDamage))
            .help("Each weapon's base damage: the fist, the axe, the crowbar, Mjolnir, the swords..."),
        open("Incandescent Blades", pageIndex(pageHotBlades))
            .help("A melee weapon held in a flame or lava glows red-hot: harder blows that set what they strike on fire."),
        open("Flail", pageIndex(pageFlail)) // AD support (vr_menu_ad_guns.inc)
            .help("Arcane Dimensions' death sergeant's flail, its spiked head swinging on a chain: the chain's length, the "
                  "head's mass and air drag, its blows' damage and speeds, its rattle, its head lying about."),
        header("Swing Sounds"),
        row(opt::vr_melee_swish),
        header("Swing Through Enemies"),
        row(opt::vr_melee_phase_speed),
        row(opt::vr_melee_phase_time),
        row(opt::vr_melee_phase_hold),
        header("Strike Past the Floor"),
        row(opt::vr_melee_world_pass_length),
        row(opt::vr_melee_world_pass_speed),
        row(opt::vr_melee_world_pass_time),
        row(opt::vr_melee_world_pass_reach),
        header("One Swing, Many Hits"),
        row(opt::vr_melee_multi_max),
        header("Headbutt"),
        row(opt::vr_headbutt),
        row(opt::vr_headbutt_speed),
    };
}

// And how weight feels (its damage on Weight and Damage).
[[nodiscard]] za::Vector<Item> pageAimingSettings()
{
    return {
        row(opt::vr_2h_mode),
        row(opt::vr_dominant_eye),
        row(opt::vr_2h_handoff),
        row(opt::vr_2h_grip_sound),
        row(opt::vr_2h_angle_threshold),
        row(opt::vr_2h_virtual_stock_factor),
        header("2H Grip Stickiness"),
        row(opt::vr_2h_sticky_fast),
        row(opt::vr_2h_sticky_fast_from),
        row(opt::vr_2h_sticky_fast_full),
        row(opt::vr_2h_sticky_fast_hold),
        header("Projectiles Keep Your Motion"),
        row(opt::vr_proj_inherit_fast_along),
        row(opt::vr_proj_inherit_fast_across),
        row(opt::vr_proj_inherit_fast_hand),
        row(opt::vr_proj_inherit_rocket_along),
        row(opt::vr_proj_inherit_rocket_across),
        row(opt::vr_proj_inherit_rocket_hand),
        row(opt::vr_proj_inherit_lobbed_along),
        row(opt::vr_proj_inherit_lobbed_across),
        row(opt::vr_proj_inherit_lobbed_hand),
        row(opt::vr_proj_inherit_spray_along),
        row(opt::vr_proj_inherit_spray_across),
        row(opt::vr_proj_inherit_spray_hand),
        header("Weight"),
        info([]() -> const char* { return "What you hold follows on a spring."; })
            .help("Heavy things lag, overshoot a little and settle, by their mass, balance and length (Weapon Weights, Held "
                  "Object Weights): long ones turn slowly, and they droop a little at arm's length. Two hands hold them much "
                  "steadier. The drawn hand stays on it, and the aim and melee follow it. Each weapon and prop multiplies the "
                  "Spring settings below with its own."),
        open("Weapon Weights (Held Weapon)", pageIndex(pageWeaponWeights)),
        open("Held Object Weights (Held Prop)", pageIndex(pageHeldObjectWeights)),
        open("Weight and Damage", pageIndex(pageWeightDamage))
            .help("How the weight of what you strike with or throw changes its damage."),
        infoLine(weightReadout, 1),
        infoLine(weightReadout, 0),
        header("Tired Arms"),
        row(opt::vr_weight_stamina),
        open("Tired Arms Shake (Stamina)", pageIndex(pageStamina))
            .help("Low on stamina, your arms shake too (looks only): on the Stamina page."),
    };
}

// Split from Aiming: the weight of what you strike with or throw, and its damage.
[[nodiscard]] za::Vector<Item> pageWeightDamage()
{
    return {};
}

// (The weapons' ammo screens and map boards are on the Screens page, force grab on Force Grab, weapon drops on
// World.)
[[nodiscard]] za::Vector<Item> pageImmersionSettings()
{
    return {
        row(opt::vr_body_interactions),
        row(opt::vr_disablehaptics),
        row(opt::vr_haptics_strength),
        header("Weapons and Holsters"),
        reloadingRow(row(opt::vr_reload_mode)),
        open("Holster Zones", pageIndex(pageHolsterZones))
            .help("Where a hand (and the gun it holds) is at a holster or a pouch: a box at each, as drawn, their sizes and "
                  "places, and a wireframe of them."),
        row(opt::vr_holster_haptics),
        row(opt::vr_weapon_cycle_mode),
        header("Weapon Wheel"),
        row(opt::vr_weaponwheel),
        row(opt::vr_weaponwheel_button),
        row(opt::vr_weaponwheel_hold),
        row(opt::vr_weaponwheel_timescale),
        row(opt::vr_weaponwheel_size),
        row(opt::vr_weaponwheel_distance),
        header("Thrown and Dropped Weapons"),
        open("Weapon Damage", pageIndex(pageWeaponDamage))
            .help("What each weapon's shots and blows do. Thrown weapons: Debug > Tunables (Thrown Weapons)."),
        row(opt::vr_weapondrop_particles),
        header("Magnetic Holsters"),
        row(opt::vr_magholster),
        row(opt::vr_magholster_button),
        row(opt::vr_magholster_return_time),
        row(opt::vr_magholster_return_distance),
        row(opt::vr_magholster_land_time),
        row(opt::vr_magholster_flight_time),
        row(opt::vr_magholster_style),
        row(opt::vr_magholster_chain_size),
        row(opt::vr_magholster_chain_alpha),
        row(opt::vr_magholster_chain_lod),
        row(opt::vr_magholster_zip_volume),
        row(opt::vr_magholster_draw_volume),
        header("Chain Physics"),
        row(opt::vr_magholster_chain_collide),
        row(opt::vr_magholster_chain_spacing),
        row(opt::vr_magholster_chain_points),
        row(opt::vr_magholster_chain_iterations),
        row(opt::vr_magholster_chain_limit),
        row(opt::vr_magholster_chain_stiffness),
        row(opt::vr_magholster_chain_radius),
        row(opt::vr_magholster_chain_drag),
        row(opt::vr_magholster_chain_slide),
        row(opt::vr_magholster_chain_carry),
        row(opt::vr_magholster_chain_sway),
        header("Chain Origin"),
        row(opt::vr_magholster_chain_x),
        row(opt::vr_magholster_chain_y),
        row(opt::vr_magholster_chain_z),
        row(opt::vr_magholster_chain_hip_x),
        row(opt::vr_magholster_chain_hip_y),
        row(opt::vr_magholster_chain_hip_z),
        row(opt::vr_magholster_chain_upper_x),
        row(opt::vr_magholster_chain_upper_y),
        row(opt::vr_magholster_chain_upper_z),
        row(opt::vr_magholster_chain_shoulder_x),
        row(opt::vr_magholster_chain_shoulder_y),
        row(opt::vr_magholster_chain_shoulder_z),
        header("Shell Casings"),
        row(opt::vr_shells),
    };
}

[[nodiscard]] za::Vector<Item> pageHeldObjectOffsets();

// Weapons > Reloading > Shotgun: its shells and its loading port.
[[nodiscard]] za::Vector<Item> pageReloadShotgun()
{
    return {
        header("Shells"),
        row(opt::vr_reload_shell_pairs),
        open("Shell Pose: Held Object Offsets", pageIndex(pageHeldObjectOffsets))
            .help("How a shell sits in the fingers: take one from the pouch, then tune it there (its Grip and Fingers). "
                  "The taped pair has its own."),
        header("At the Pouch"),
        row(opt::vr_reload_pouch_shot),
        header("Load Point"),
        row(opt::vr_reload_show_ports),
        row(opt::vr_reload_port_shot_x),
        row(opt::vr_reload_port_shot_y),
        row(opt::vr_reload_port_shot_z),
        row(opt::vr_reload_port_shot_radius),
    };
}

// Weapons > Reloading > Super Shotgun: broken open (phase 2b) and its breech.
[[nodiscard]] za::Vector<Item> pageReloadSuperShotgun()
{
    return {
        header("Break Open"),
        row(opt::vr_reload_ssg_break),
        row(opt::vr_reload_ssg_open_angle),
        row(opt::vr_ssg_fire_anim_speed),
        header("Open by"),
        row(opt::vr_reload_ssg_open_flick),
        row(opt::vr_reload_ssg_flick_open_speed),
        row(opt::vr_reload_ssg_pry),
        row(opt::vr_reload_ssg_pry_angle),
        row(opt::vr_reload_ssg_pry_speed),
        row(opt::vr_reload_ssg_open_hit),
        row(opt::vr_reload_ssg_open_button),
        header("Close by"),
        row(opt::vr_reload_ssg_close_flick),
        row(opt::vr_reload_ssg_flick_close_speed),
        row(opt::vr_reload_ssg_close_flick_loaded),
        row(opt::vr_reload_ssg_close_pry),
        row(opt::vr_reload_ssg_lift_angle),
        row(opt::vr_reload_ssg_lift_hold),
        row(opt::vr_reload_ssg_close_hit),
        row(opt::vr_reload_ssg_close_auto),
        row(opt::vr_reload_ssg_close_button),
        header("Hits (Above and Below)"),
        row(opt::vr_reload_ssg_hit_after_load),
        header("At the Pouch"),
        row(opt::vr_reload_pouch_sshot),
        header("Load Point"),
        row(opt::vr_reload_show_ports),
        row(opt::vr_reload_port_sshot_x),
        row(opt::vr_reload_port_sshot_y),
        row(opt::vr_reload_port_sshot_z),
        row(opt::vr_reload_port_sshot_radius),
    };
}

// Weapons > Reloading > Nailgun: its well, its magazine, holding and pulling it.
[[nodiscard]] za::Vector<Item> pageReloadNailgun()
{
    return {
        header("At the Pouch"),
        row(opt::vr_reload_pouch_nail),
        header("Load Point"),
        row(opt::vr_reload_show_ports),
        row(opt::vr_reload_port_nail_x),
        row(opt::vr_reload_port_nail_y),
        row(opt::vr_reload_port_nail_z),
        row(opt::vr_reload_port_nail_radius),
        header("The Magazine's Top"),
        row(opt::vr_reload_mag_nail_x),
        row(opt::vr_reload_mag_nail_y),
        row(opt::vr_reload_mag_nail_z),
        row(opt::vr_reload_mag_nail_radius),
        open("Magazine Pose in the Hand: Held Object Offsets", pageIndex(pageHeldObjectOffsets))
            .help("How a magazine out of the gun sits in the hand: take one from the pouch, then tune it there."),
        header("Receiver (looks only)"),
        row(opt::vr_reload_well_nail_x),
        row(opt::vr_reload_well_nail_y),
        row(opt::vr_reload_well_nail_z),
        row(opt::vr_reload_well_nail_pitch),
        row(opt::vr_reload_well_nail_yaw),
        row(opt::vr_reload_well_nail_roll),
        header("Holding the Attached Magazine"),
        row(opt::vr_reload_hold_nail_x),
        row(opt::vr_reload_hold_nail_y),
        row(opt::vr_reload_hold_nail_z),
        row(opt::vr_reload_hold_nail_pitch),
        row(opt::vr_reload_hold_nail_yaw),
        row(opt::vr_reload_hold_nail_roll),
        row(opt::vr_reload_hold_nail_fingers),
        row(opt::vr_reload_hold_nail_curl_thumb),
        row(opt::vr_reload_hold_nail_curl_index),
        row(opt::vr_reload_hold_nail_curl_middle),
        row(opt::vr_reload_hold_nail_curl_ring),
        row(opt::vr_reload_hold_nail_curl_pinky),
        header("Pull and Knock Out (All Magazines)"),
        row(opt::vr_reload_pull_reach),
        row(opt::vr_reload_bump_speed),
        row(opt::vr_reload_hit_reach),
    };
}

// Weapons > Reloading > Super Nailgun: its well, its magazine, holding and pulling it.
[[nodiscard]] za::Vector<Item> pageReloadSuperNailgun()
{
    return {
        header("At the Pouch"),
        row(opt::vr_reload_pouch_snail),
        header("Load Point"),
        row(opt::vr_reload_show_ports),
        row(opt::vr_reload_port_snail_x),
        row(opt::vr_reload_port_snail_y),
        row(opt::vr_reload_port_snail_z),
        row(opt::vr_reload_port_snail_radius),
        header("The Magazine's Top"),
        row(opt::vr_reload_mag_snail_x),
        row(opt::vr_reload_mag_snail_y),
        row(opt::vr_reload_mag_snail_z),
        row(opt::vr_reload_mag_snail_radius),
        open("Magazine Pose in the Hand: Held Object Offsets", pageIndex(pageHeldObjectOffsets))
            .help("How a magazine out of the gun sits in the hand: take one from the pouch, then tune it there."),
        header("Receiver (looks only)"),
        row(opt::vr_reload_well_snail_x),
        row(opt::vr_reload_well_snail_y),
        row(opt::vr_reload_well_snail_z),
        row(opt::vr_reload_well_snail_pitch),
        row(opt::vr_reload_well_snail_yaw),
        row(opt::vr_reload_well_snail_roll),
        header("Holding the Attached Magazine"),
        row(opt::vr_reload_hold_snail_x),
        row(opt::vr_reload_hold_snail_y),
        row(opt::vr_reload_hold_snail_z),
        row(opt::vr_reload_hold_snail_pitch),
        row(opt::vr_reload_hold_snail_yaw),
        row(opt::vr_reload_hold_snail_roll),
        row(opt::vr_reload_hold_snail_fingers),
        row(opt::vr_reload_hold_snail_curl_thumb),
        row(opt::vr_reload_hold_snail_curl_index),
        row(opt::vr_reload_hold_snail_curl_middle),
        row(opt::vr_reload_hold_snail_curl_ring),
        row(opt::vr_reload_hold_snail_curl_pinky),
        header("Pull and Knock Out (All Magazines)"),
        row(opt::vr_reload_pull_reach),
        row(opt::vr_reload_bump_speed),
        row(opt::vr_reload_hit_reach),
    };
}

// Weapons > Reloading > Thunderbolt: its well, its cell, holding and pulling it.
[[nodiscard]] za::Vector<Item> pageReloadThunderbolt()
{
    return {
        header("At the Pouch"),
        row(opt::vr_reload_pouch_light),
        header("Load Point"),
        row(opt::vr_reload_show_ports),
        row(opt::vr_reload_port_light_x),
        row(opt::vr_reload_port_light_y),
        row(opt::vr_reload_port_light_z),
        row(opt::vr_reload_port_light_radius),
        header("The Magazine's Top"),
        row(opt::vr_reload_mag_light_x),
        row(opt::vr_reload_mag_light_y),
        row(opt::vr_reload_mag_light_z),
        row(opt::vr_reload_mag_light_radius),
        header("Sparks and Smoke"),
        row(opt::vr_reload_battery_sparks),
        row(opt::vr_reload_battery_smoke_time),
        open("Cell Pose in the Hand: Held Object Offsets", pageIndex(pageHeldObjectOffsets))
            .help("How a cell out of the gun sits in the hand: take one from the pouch, then tune it there."),
        header("Receiver (looks only)"),
        row(opt::vr_reload_well_light_x),
        row(opt::vr_reload_well_light_y),
        row(opt::vr_reload_well_light_z),
        row(opt::vr_reload_well_light_pitch),
        row(opt::vr_reload_well_light_yaw),
        row(opt::vr_reload_well_light_roll),
        header("Holding the Attached Cell"),
        row(opt::vr_reload_hold_light_x),
        row(opt::vr_reload_hold_light_y),
        row(opt::vr_reload_hold_light_z),
        row(opt::vr_reload_hold_light_pitch),
        row(opt::vr_reload_hold_light_yaw),
        row(opt::vr_reload_hold_light_roll),
        row(opt::vr_reload_hold_light_fingers),
        row(opt::vr_reload_hold_light_curl_thumb),
        row(opt::vr_reload_hold_light_curl_index),
        row(opt::vr_reload_hold_light_curl_middle),
        row(opt::vr_reload_hold_light_curl_ring),
        row(opt::vr_reload_hold_light_curl_pinky),
        header("Pull and Knock Out (All Magazines)"),
        row(opt::vr_reload_pull_reach),
        row(opt::vr_reload_bump_speed),
        row(opt::vr_reload_hit_reach),
    };
}

// Weapons > Reloading > Heavy Revolver (QC vr_revolver.qc): its cylinder swung out and home, its shells dropped, spun.
[[nodiscard]] za::Vector<Item> pageReloadRevolver()
{
    return {
        header("Swinging It Out"),
        row(opt::vr_revolver_open_flick),
        row(opt::vr_revolver_open_flick_speed),
        row(opt::vr_revolver_open_flick_angle),
        row(opt::vr_revolver_open_flick_time),
        row(opt::vr_revolver_open_flick_arm_share),
        row(opt::vr_revolver_open_button),
        header("Dropping the Shells"),
        row(opt::vr_revolver_eject_speed),
        row(opt::vr_revolver_eject_impulse),
        row(opt::vr_revolver_eject_rod),
        row(opt::vr_revolver_eject_rod_reach),
        row(opt::vr_revolver_eject_rod_speed),
        row(opt::vr_revolver_spent_first),
        header("Loading It"),
        row(opt::vr_revolver_shell_pairs),
        header("Spinning It"),
        row(opt::vr_revolver_spin),
        row(opt::vr_revolver_spin_speed),
        row(opt::vr_revolver_spin_hold),
        header("Swinging It Home"),
        row(opt::vr_revolver_close_flick_speed),
        row(opt::vr_revolver_close_flick_angle),
        row(opt::vr_revolver_close_push),
        row(opt::vr_revolver_close_button),
        header("Load Point"),
        toggle("Show Load Points", "vr_reload_show_ports")
            .help("Draws each held gun's load point (yellow) and its radius (green), to tune the offsets live."),
        row(opt::vr_reload_port_revolver_x),
        row(opt::vr_reload_port_revolver_y),
        row(opt::vr_reload_port_revolver_z),
        row(opt::vr_reload_port_revolver_radius),
    };
}

// Weapons > Reloading > Nail Pistol: its well (the grip's bottom), its magazine, holding and pulling it.
[[nodiscard]] za::Vector<Item> pageReloadNailPistol()
{
    return {
        header("At the Pouch"),
        row(opt::vr_reload_pouch_npistol),
        header("Load Point"),
        row(opt::vr_reload_show_ports),
        row(opt::vr_reload_port_npistol_x),
        row(opt::vr_reload_port_npistol_y),
        row(opt::vr_reload_port_npistol_z),
        row(opt::vr_reload_port_npistol_radius),
        header("The Magazine's Top"),
        row(opt::vr_reload_mag_npistol_x),
        row(opt::vr_reload_mag_npistol_y),
        row(opt::vr_reload_mag_npistol_z),
        row(opt::vr_reload_mag_npistol_radius),
        open("Magazine Pose in the Hand: Held Object Offsets", pageIndex(pageHeldObjectOffsets))
            .help("How a magazine out of the gun sits in the hand: take one from the pouch, then tune it there."),
        header("Holding the Attached Cell"),
        row(opt::vr_reload_hold_npistol_x),
        row(opt::vr_reload_hold_npistol_y),
        row(opt::vr_reload_hold_npistol_z),
        row(opt::vr_reload_hold_npistol_pitch),
        row(opt::vr_reload_hold_npistol_yaw),
        row(opt::vr_reload_hold_npistol_roll),
        row(opt::vr_reload_hold_npistol_fingers),
        row(opt::vr_reload_hold_npistol_curl_thumb),
        row(opt::vr_reload_hold_npistol_curl_index),
        row(opt::vr_reload_hold_npistol_curl_middle),
        row(opt::vr_reload_hold_npistol_curl_ring),
        row(opt::vr_reload_hold_npistol_curl_pinky),
        header("Pull and Knock Out (All Magazines)"),
        row(opt::vr_reload_pull_reach),
        row(opt::vr_reload_bump_speed),
        row(opt::vr_reload_hit_reach),
    };
}

// Weapons > Reloading > Widowmaker (AD support: the super shotgun with AD's upgrade; QC vr_ad_bridge.qc
// AD_FireWidowmaker): an auto shotgun, its tube loaded by the handful at the shell port on its receiver's inner side.
[[nodiscard]] za::Vector<Item> pageReloadWidowmaker()
{
    return {
        header("Barrels"),
        row(opt::vr_ad_widowmaker_motor),
        header("Load Point"),
        toggle("Show Load Points", "vr_reload_show_ports")
            .help("Draws each held gun's load point (yellow) and its radius (green), to tune the offsets live."),
        row(opt::vr_reload_port_widow_x),
        row(opt::vr_reload_port_widow_y),
        row(opt::vr_reload_port_widow_z),
        row(opt::vr_reload_port_widow_radius),
    };
}

// Weapons > Reloading > Plasma Gun (AD support: the thunderbolt with AD's upgrade): its cell's well on its inner side.
[[nodiscard]] za::Vector<Item> pageReloadPlasmaGun()
{
    return {
        header("Load Point"),
        toggle("Show Load Points", "vr_reload_show_ports")
            .help("Draws each held gun's load point (yellow) and its radius (green), a held magazine's reference point and "
                  "radius (orange), and an attached magazine's box (blue), to tune the offsets live."),
        row(opt::vr_reload_port_adplasma_x),
        row(opt::vr_reload_port_adplasma_y),
        row(opt::vr_reload_port_adplasma_z),
        row(opt::vr_reload_port_adplasma_radius),
        header("Receiver (looks only)"),
        row(opt::vr_reload_well_adplasma_x),
        row(opt::vr_reload_well_adplasma_y),
        row(opt::vr_reload_well_adplasma_z),
        row(opt::vr_reload_well_adplasma_pitch),
        row(opt::vr_reload_well_adplasma_yaw),
        row(opt::vr_reload_well_adplasma_roll),
        open("The Cell, Holding It, Pulling It: Thunderbolt", pageIndex(pageReloadThunderbolt))
            .help("The cell is the thunderbolt's: its top, its sparks and smoke, the hand holding it and the pull are there."),
    };
}

// Weapons > Reloading > Launchers: the grenade, proximity and rocket launchers loaded at the muzzle (QC vr_reload.qc,
// "Front-loaded launchers"), each muzzle's load point.
[[nodiscard]] za::Vector<Item> pageReloadLaunchers()
{
    return {
        row(opt::vr_reload_front),
        row(opt::vr_reload_front_angle),
        row(opt::vr_reload_front_hold_pitch),
        open("Round Pose: Held Object Offsets", pageIndex(pageHeldObjectOffsets))
            .help("How a rocket or grenade sits in the hand when taken from where it lies (its Grip). From the ammo pouch, "
                  "every round sits the same way, in the fist's grip channel, turned by Round In Hand above."),
        row(opt::vr_prox_scale),
        row(opt::vr_nail_scale),
        toggle("Show Load Points", "vr_reload_show_ports")
            .help("Draws each held gun's load point (yellow) and its radius (green), to tune the offsets live."),
        header("Grenade Launcher"),
        row(opt::vr_reload_port_gl_x),
        row(opt::vr_reload_port_gl_y),
        row(opt::vr_reload_port_gl_z),
        row(opt::vr_reload_port_gl_radius),
        header("Proximity Launcher"),
        row(opt::vr_reload_port_prox_x),
        row(opt::vr_reload_port_prox_y),
        row(opt::vr_reload_port_prox_z),
        row(opt::vr_reload_port_prox_radius),
        header("Rocket Launcher"),
        row(opt::vr_reload_port_rl_x),
        row(opt::vr_reload_port_rl_y),
        row(opt::vr_reload_port_rl_z),
        row(opt::vr_reload_port_rl_radius),
    };
}

// Weapons > Reloading > Cord Points: where the cell cords leave their weapons (vr_cellcord.cpp).
[[nodiscard]] za::Vector<Item> pageReloadCellCords()
{
    return {
        command("Cell Cord Info", "vr_cellcord_info")
            .help("vr_cellcord_info: in the console, each cord's weapon, its ends (the weapon's, the cell's), loose or "
                  "plugged in, its length and rings."),
    };
}

// Weapons > Reloading > Per-Weapon Reload Overrides: each gun's own reloading mode (vr_reload_mode_<gun>), or the global one.
[[nodiscard]] za::Vector<Item> pageReloadOverrides()
{
    const auto mode = [](const char* label, const char* cvar)
    {
        return cycle(label,
                     cvar,
                     {{-1.f, "Use Global"}, {3.f, "Immersive"}, {2.f, "Simple"}, {1.f, "Simple (all holsters)"}, {0.f, "Disabled"}})
            .help(
                "This gun's reloading mode. Use Global: Reloading's mode. Immersive: loaded by hand (the shotgun a "
                "shell at a time, the nailguns and the thunderbolt a magazine, the launchers a round at the muzzle), "
                "from the ammo pouch. Simple: reloaded at a hip holster. Simple (all holsters): at any holster. "
                "Disabled: it fires from your ammo, no magazine. On the desktop screen any mode but Disabled reloads with R.");
    };
    za::Vector<Item> list{
        header("Per-Weapon Reload Overrides"),
        mode("Shotgun", "vr_reload_mode_shot"),
        mode("Super Shotgun", "vr_reload_mode_sshot"),
        mode("Nailgun", "vr_reload_mode_nail"),
        mode("Super Nailgun", "vr_reload_mode_snail"),
        mode("Grenade Launcher", "vr_reload_mode_gl"),
        mode("Rocket Launcher", "vr_reload_mode_rl"),
        mode("Thunderbolt", "vr_reload_mode_light"),
        mode("Nail Pistol", "vr_reload_mode_npistol"),
        mode("Heavy Revolver", "vr_reload_mode_revolver"),
        mode("Widowmaker (Arcane Dimensions)", "vr_reload_mode_widow"),
        mode("Plasma Gun (Arcane Dimensions)", "vr_reload_mode_adplasma"),
    };
    // (Hipnotic's proximity gun only where Hipnotic is installed.)
    const cvar_t* hipnotic = Cvar_FindVar("vr_hipnotic_status");
    if (hipnotic && hipnotic->value == 1.f) // (1: installed and valid)
    {
        list.pushBack(mode("Proximity Gun (Hipnotic)", "vr_reload_mode_prox"));
    }
    return list;
}

// Weapons > Reloading (General): the mode, a page per gun, the ammo pouch, what is the same for every gun
// (docs/vr-port/RELOAD.md; QC vr_reload.qc).
[[nodiscard]] za::Vector<Item> pageReloading()
{
    return {
        reloadingRow(
            cycle("Reloading",
                  "vr_reload_mode",
                  {{0.f, "Off"}, {1.f, "Holsters (All)"}, {2.f, "Holsters (Hips)"}, {3.f, "Immersive"}})
                .help("Off: the guns fire from your ammo, no magazines. Holsters: a gun held at a holster (any, or the hips') "
                      "reloads. Immersive: guns are loaded by hand from the ammo pouch on the front of your belt (it gives "
                      "what the gun in your other hand takes): the shotgun a shell at a time into the port under it; the "
                      "nailgun, the super nailgun and the thunderbolt a magazine into its well (out by B/Y, a hard pull, or "
                      "bumped out by the next); the grenade, proximity and rocket launchers a round at a time butt first into "
                      "the muzzle; the other guns reload at the hip holsters for now. A gun brought to the pouch by its port "
                      "or well reloads there too (Reloading at the Pouch: two guns, no free hand).")),
        open("Per-Weapon Reload Overrides", pageIndex(pageReloadOverrides))
            .help("A reloading mode of its own for each gun (or Use Global): the shotgun loaded by hand while the nailguns reload at the hips, say."),
        header("Weapons"),
        open("Shotgun", pageIndex(pageReloadShotgun)).help("Its shells (pairs, their pose) and its loading port."),
        open("Super Shotgun", pageIndex(pageReloadSuperShotgun))
            .help("Broken open: each way to open and close it, their thresholds; its breech."),
        open("Nailgun", pageIndex(pageReloadNailgun))
            .help("Its well, its magazine's top, its receiver, the hand holding the magazine, pulling it out."),
        open("Super Nailgun", pageIndex(pageReloadSuperNailgun))
            .help("Its well, its magazine's top, its receiver, the hand holding the magazine, pulling it out."),
        open("Thunderbolt", pageIndex(pageReloadThunderbolt))
            .help("Its well, its cell's top, its receiver, the hand holding the cell, pulling it out."),
        open("Nail Pistol", pageIndex(pageReloadNailPistol))
            .help("Its well (the grip's bottom), its magazine's top, the hand holding the magazine, pulling it out."),
        open("Heavy Revolver", pageIndex(pageReloadRevolver))
            .help("Its cylinder swung out (the flick: its force and wrist flick; B/Y) and home, its shells out (a push of the hand back along the bore, the ejector), spun, its load point."),
        open("Launchers", pageIndex(pageReloadLaunchers))
            .help("The grenade, proximity and rocket launchers loaded at the muzzle: on or off, the round's angle, each muzzle's load point."),
        open("Widowmaker (Arcane Dimensions)", pageIndex(pageReloadWidowmaker))
            .help("Its tube, the handful of shells the pouch gives for it, its fire rate, its shell port's load point."),
        open("Plasma Gun (Arcane Dimensions)", pageIndex(pageReloadPlasmaGun))
            .help("Its cell's well on its inner side: the load point and the receiver (the cell itself: the Thunderbolt's page)."),
        header("Cell Cords"),
        row(opt::vr_cellcord_laser),
        row(opt::vr_cellcord_hammer),
        row(opt::vr_cellcord_superaxe),
        row(opt::vr_cellcord_lance),
        open("Cord Points", pageIndex(pageReloadCellCords)).help("Where each cord leaves its weapon (off its lowest point), to tune."),
        header("All Guns"),
        row(opt::vr_reload_reinsert_clearance),
        row(opt::vr_reload_reinsert_time),
        row(opt::vr_reload_mag_release),
        row(opt::vr_reload_insert_time),
        row(opt::vr_reload_show_ports),
        row(opt::vr_reload_collide_leniency),
        row(opt::vr_reload_mag_collide),
        row(opt::vr_reload_contact),
        row(opt::vr_reload_contact_leniency),
        row(opt::vr_reload_eject_cooldown),
        row(opt::vr_reload_eject_button),
        header("Reloading at the Pouch"),
        row(opt::vr_pouch_grab_button),
        toggle("Shotgun", "vr_reload_pouch_shot")
            .help("Its port brought down onto the shells in the ammo pouch, upright: a shell a touch."),
        toggle("Super Shotgun", "vr_reload_pouch_sshot")
            .help("Broken open, its open barrels touched to the shells in the pouch at any angle: its chambers fill. Its "
                  "page has its own contact and angle."),
        toggle("Nailgun", "vr_reload_pouch_nail")
            .help("Its well empty, brought down onto the magazines in the pouch along them: a fresh one seats."),
        toggle("Super Nailgun", "vr_reload_pouch_snail")
            .help("Its well empty, brought onto the magazines in the pouch along them (the gun on its side): a fresh one "
                  "seats."),
        toggle("Thunderbolt", "vr_reload_pouch_light")
            .help("Its well empty, brought down onto the cells in the pouch along them: a fresh one seats."),
        toggle("Nail Pistol", "vr_reload_pouch_npistol")
            .help("Its grip empty, brought down onto the magazines in the pouch along them: a fresh one seats."),
        row(opt::vr_reload_pouch_mag_slots),
        row(opt::vr_reload_pouch_catch),
        row(opt::vr_reload_pouch_catch_reach),
        header("Ammo Pouch"),
        row(opt::vr_ammo_pouch_show),
        row(opt::vr_ammo_pouch_x),
        row(opt::vr_ammo_pouch_armor_x),
        row(opt::vr_ammo_pouch_y),
        row(opt::vr_ammo_pouch_z),
        row(opt::vr_ammo_pouch_thresh),
        row(opt::vr_ammo_pouch_pitch),
        row(opt::vr_ammo_pouch_yaw),
        row(opt::vr_ammo_pouch_roll),
        row(opt::vr_ammo_pouch_scale),
        row(opt::vr_ammo_pouch_counter),
        row(opt::vr_ammo_screen_text_white),
        row(opt::vr_ammo_pouch_leg_follow),
        // (Options had these until the author's note of 2026-10-22: "too fine-grained" for the basic settings.)
        header("Ammo Pouch Wobble"),
        row(opt::vr_ammo_pouch_wobble_each),
    };
}

[[nodiscard]] za::Vector<Item> pageGraphicsLights();
[[nodiscard]] za::Vector<Item> pageGraphicsShadows();
[[nodiscard]] za::Vector<Item> pageGraphicsSurfaces();
[[nodiscard]] za::Vector<Item> pageGraphicsLiquids();
[[nodiscard]] za::Vector<Item> pageGraphicsFoam();
[[nodiscard]] za::Vector<Item> pageGraphicsTeleporters();
[[nodiscard]] za::Vector<Item> pageGraphicsPost();
[[nodiscard]] za::Vector<Item> pageGraphicsModels();
[[nodiscard]] za::Vector<Item> pageGraphicsLootBeams();
[[nodiscard]] za::Vector<Item> pageGraphicsRetro();
[[nodiscard]] za::Vector<Item> pageGraphicsRetroLight();
[[nodiscard]] za::Vector<Item> pageGraphicsRelighting();
[[nodiscard]] za::Vector<Item> pageTransparencyOptions();
[[nodiscard]] za::Vector<Item> pageRecording(); // vr_menu_recording.inc

[[nodiscard]] za::Vector<Item> pageGraphics();

// Options > Graphics Presets (vr_gfxpresets.cpp): the presets, My Settings, and which the settings match now.
[[nodiscard]] za::Vector<Item> pageGraphicsPresets()
{
    return {
        info(gfxpresets::menuStateLine),
        info(gfxpresets::menuNoteLine),
        header("Presets"),
        action("Off (Quake)", []() { gfxpresets::menuApply(0); })
            .help("Quake's own look: flat dynamic lights, no shadows, bumps, ambient occlusion, bloom or tone mapping, "
                  "plain liquids, no teleporter views. The least GPU time."),
        action("Low", []() { gfxpresets::menuApply(1); })
            .help("For weaker graphics cards: Quake VR's lighting and look with few shadows (2 dynamic lights, none from "
                  "the map), no bumps, parallax, ambient occlusion, refraction, teleporter views or heat haze. About a "
                  "third of High's GPU time."),
        action("Medium", []() { gfxpresets::menuApply(2); })
            .help("Most of it at about half High's GPU time: bumps, parallax (without its depth: things meet the wall's "
                  "surface, not its carved relief), ambient occlusion, every liquid effect and teleporter views, with "
                  "fewer and smaller shadows (4 dynamic lights, 2 map lights)."),
        action("High (as shipped)", []() { gfxpresets::menuApply(3); })
            .help("The game's defaults: everything on, 8 shadowed dynamic lights and 4 map lights out to 3072 units."),
        action("Ultra", []() { gfxpresets::menuApply(4); })
            .help("Past the defaults, for fast graphics cards: 12 shadowed dynamic lights and 6 map lights out to 4096 "
                  "units, more torch lights, particles at full resolution, the finer bloom, deeper parallax steps."),
        action("Standalone",
               []()
    {
        gfxpresets::menuApplyStandalone(0);
    }).help("Quest 3 and 3S at 72 Hz. Low with fewer effects, dynamic resolution and lower particle and body limits. Also available on PC."),
        action("Standalone: Quest 3 90 Hz",
               []()
    {
        gfxpresets::menuApplyStandalone(1);
    }).help("Lighter settings for 90 Hz on Quest 3 and 3S, or a slower PC. The display sets the actual refresh rate."),
        action("Standalone: Quest 3 120 Hz", []() { gfxpresets::menuApplyStandalone(3); })
            .help("Targets 120 Hz on Quest 3 and 3S with softer edges. Resolution can reach 1x in the campaign "
                  "and falls in busy scenes. Your dynamic resolution limit still applies. Try 90 Hz for demanding maps."),
        action("Standalone: Quest 2 / Pro 72 Hz", []() { gfxpresets::menuApplyStandalone(2); })
            .help("Quest Pro and Quest 2 at 72 Hz. Quest 2 is untested. The largest maps may exceed its 6 GB of memory."),
        header("Your Own"),
        action("My Settings", gfxpresets::menuRestoreMine)
            .help("Your own graphics settings back, exactly as they were before you first picked a preset (or as you "
                  "last saved them). Switching between presets never changes them."),
        action("Save as My Settings", gfxpresets::menuSaveMine)
            .help("Keep the graphics settings as they are now as My Settings, in place of the ones kept. Press it twice."),
        open("Every Graphics Setting", pageIndex(pageGraphics))
            .help("Each setting on its own page (Advanced Settings > Graphics): change any after picking a preset; "
                  "the line above then says Custom."),
    };
}

// Graphics, in pages: this one, the preset and the image, and links to the others (Memory Log is on Debug).
[[nodiscard]] za::Vector<Item> pageGraphics()
{
    za::Vector<Item> out = {
        info(gfxpresets::menuStateLine),
        open("Presets", pageIndex(pageGraphicsPresets))
            .help("Off (Quake), Low, Medium, High (as shipped) and Ultra set the settings on the Graphics pages at once; My Settings sets yours back. Also on Options."),
        header("Image"),
        row(opt::vid_fsaa).unavailableBecause(msaaRowsOff()), // (dlssopts: TAA or DLSS in its place)
        row(opt::vid_fsaamode).unavailableBecause(msaaRowsOff()),
        row(opt::vr_texture_smooth),
        row(opt::gl_texture_anisotropy),
        row(opt::vr_alpha_coverage),
        row(opt::vr_relit_maps),
        open("Relighting", pageIndex(pageGraphicsRelighting))
            .help("Relight the map you are in, with brighter or dimmer lamps, glowing panels, lava, bounced light and ambient occlusion, and see it at once."),
        row(opt::vr_gamma),
        row(opt::vr_contrast),
        // (grassmenu, his words 2026-12-04: "Move 'Grass wind', 'Interactive grass', 'grass density', and 'grass distance'
        // to advanced settings": here, with Grass Height and the Grass row itself, Options > Display and Graphics')
        header("Grass"),
        grassRow(),
    };
    for (Item& it : grassDetailRows())
    {
        out.pushBack(ZA_MOVE(it));
    }
    za::Vector<Item> more = {
        header("More Graphics"),
        open("Lights", pageIndex(pageGraphicsLights)),
        open("Shadows", pageIndex(pageGraphicsShadows)),
        open("Surfaces", pageIndex(pageGraphicsSurfaces)),
        open("Liquids", pageIndex(pageGraphicsLiquids)),
        open("Teleporters", pageIndex(pageGraphicsTeleporters)),
        open("Post-processing", pageIndex(pageGraphicsPost)),
        open("Models and Effects", pageIndex(pageGraphicsModels)),
        open("Loot Beams", pageIndex(pageGraphicsLootBeams))
            .help("A soft pillar of light over weapons, magazines and (if you want) other things to pick up lying about, so they stand out among corpses and gibs."),
        open("Retro Textures", pageIndex(pageGraphicsRetro)),
        open("Retro Lighting", pageIndex(pageGraphicsRetroLight)),
        open("Particles", pageIndex(pageParticleSettings)),
        open("Transparency", pageIndex(pageTransparencyOptions)),
        open("Recording (Window View)", pageIndex(pageRecording)),
        header("Performance"),
        row(opt::vr_profile),
        row(opt::vr_gadget_fps),
        row(opt::vr_agarms_lod),
        row(opt::vr_agarms_lod_near),
        row(opt::vr_agarms_lod_far),
        row(opt::vr_agarms_lod_distant),
        row(opt::vr_agarms_lod_distant_at),
        row(opt::vr_agarms_lod_unseen),
        row(opt::vr_agarms_lod_margin),
    };
    for (Item& it : more)
    {
        out.pushBack(ZA_MOVE(it));
    }
    return out;
}

// Graphics: the light, dynamic lights and the things that make them.
[[nodiscard]] za::Vector<Item> pageGraphicsLights()
{
    return {
        row(opt::vr_light_contrast),        row(opt::vr_ambient_light),
        row(opt::vr_colored_lights),        row(opt::vr_dlight_falloff),
        row(opt::vr_dlight_uncapped),       row(opt::vr_dlight_models),
        row(opt::vr_dlight_angle),          header("Light Sources"),
        row(opt::vr_flash_scale),           row(opt::vr_explosion_light_scale),
        row(opt::vr_projectile_lights),     row(opt::vr_lavanail_lights),
        row(opt::vr_lavagun_light),         row(opt::vr_lavagun_light_radius),
        row(opt::vr_lavagun_light_flicker), row(opt::vr_lavagun_light_idle),
        row(opt::vr_beam_lights),           row(opt::vr_flame_lights),
        row(opt::vr_flame_light_scale),     row(opt::vr_beam_arcs),
        row(opt::vr_beam_arcs_spread),      row(opt::vr_beam_arcs_width),
        row(opt::vr_torch_lights),          row(opt::vr_torch_light_scale),
        row(opt::vr_torch_light_shadows),   row(opt::vr_weapon_screen_light),
        row(opt::vr_torch_flicker_rate),
    };
}

// Graphics: shadows, and the blob shadows standing in for them.
[[nodiscard]] za::Vector<Item> pageGraphicsShadows()
{
    return {
        row(opt::vr_shadow_dlights),
        row(opt::vr_shadow_dlight_size),
        row(opt::vr_shadow_muzzleflash),
        row(opt::vr_rope_shadows),
        row(opt::vr_shadow_maplights),
        row(opt::vr_shadow_maplight_size),
        row(opt::vr_shadow_maplight_strength),
        row(opt::vr_shadow_maplight_models),
        row(opt::vr_shadow_self),
        row(opt::vr_shadow_filter),
        row(opt::vr_shadow_distance),
        row(opt::vr_shadow_atlas),
        row(opt::vr_shadow_atlas_grow),
        row(opt::vr_shadow_bias),
        row(opt::vr_shadow_stats),
        header("Ambient Occlusion"),
        row(opt::vr_ao_dynamic),
        row(opt::vr_ao_dynamic_range),
        row(opt::vr_ao_brush),
        row(opt::vr_ao_models),
        header("Blob Shadows"),
        row(opt::vr_blob_shadows),
        row(opt::vr_player_shadows),
        row(opt::vr_entity_shadows),
    };
}

// Graphics: the walls' and models' surfaces: sheen, bumps, parallax, detail.
[[nodiscard]] za::Vector<Item> pageGraphicsSurfaces()
{
    return {
        row(opt::vr_specular),
        row(opt::vr_specular_aa),
        header("Bumps"),
        row(opt::vr_normalmaps),
        row(opt::vr_normalmap_strength),
        row(opt::vr_normalmap_baked),
        row(opt::vr_deluxemap),
        row(opt::vr_normalmap_models),
        row(opt::vr_normalmap_authored),
        header("Parallax"),
        row(opt::vr_parallax),
        row(opt::vr_parallax_depth),
        row(opt::vr_parallax_distance),
        row(opt::vr_parallax_refine),
        row(opt::vr_parallax_grazing),
        row(opt::vr_parallax_depth_write),
        row(opt::vr_parallax_items),
        row(opt::vr_parallax_models),
        row(opt::vr_parallax_authored),
        header("External Maps"),
        row(opt::vr_extmaps),
        row(opt::vr_extmaps_normals),
        row(opt::vr_extmaps_spec),
        row(opt::vr_extmaps_spec_scale),
        row(opt::vr_extmaps_luma),
        row(opt::vr_extmaps_match),
        header("Detail Textures"),
        row(opt::vr_detail),
        row(opt::vr_detail_strength),
        row(opt::vr_detail_distance),
    };
}

// Graphics: retro textures (vr_retro.cpp): high-resolution textures drawn in Quake's chunky look, each kind of thing
// with its own settings (a page each: pageRetroCategory).
[[nodiscard]] za::Vector<Item> pageRetroOverride();
[[nodiscard]] za::Vector<Item> pageRetroAll();

[[nodiscard]] za::Vector<Item> pageGraphicsRetro()
{
    using retro::Category;
    za::Vector<Item> items{
        row(opt::vr_retro),
    };
    const auto kind = [&items](Category c, int page)
    { items.pushBack(open(retro::categoryLabel(c), page).help(retro::categoryHelp(c))); };
    kind(Category::World, pageIndex(pageRetroCategory<Category::World>));
    kind(Category::Brush, pageIndex(pageRetroCategory<Category::Brush>));
    kind(Category::Items, pageIndex(pageRetroCategory<Category::Items>));
    kind(Category::Props, pageIndex(pageRetroCategory<Category::Props>));
    kind(Category::Gibs, pageIndex(pageRetroCategory<Category::Gibs>));
    kind(Category::SmallGibs, pageIndex(pageRetroCategory<Category::SmallGibs>));
    kind(Category::Weapons, pageIndex(pageRetroCategory<Category::Weapons>));
    kind(Category::Held, pageIndex(pageRetroCategory<Category::Held>));
    kind(Category::Monsters, pageIndex(pageRetroCategory<Category::Monsters>));
    kind(Category::Hands, pageIndex(pageRetroCategory<Category::Hands>));
    kind(Category::Arms, pageIndex(pageRetroCategory<Category::Arms>));
    kind(Category::Torso, pageIndex(pageRetroCategory<Category::Torso>));
    kind(Category::Legs, pageIndex(pageRetroCategory<Category::Legs>));
    kind(Category::Gear, pageIndex(pageRetroCategory<Category::Gear>));
    kind(Category::Decals, pageIndex(pageRetroCategory<Category::Decals>));
    kind(Category::Particles, pageIndex(pageRetroCategory<Category::Particles>));
    kind(Category::Sprites, pageIndex(pageRetroCategory<Category::Sprites>));
    kind(Category::Other, pageIndex(pageRetroCategory<Category::Other>));
    items.pushBack(header("All Kinds"));
    items.pushBack(
        open("All Categories", pageIndex(pageRetroAll))
            .help("One set of values for every kind at once (or the ones you check), only the settings you check: a consistent "
                  "look to try. Copy From takes a kind's values to start from; Live writes each change as you make it."));
    items.pushBack(command("Reset All to Defaults", "vr_retro_reset all")
                       .help("vr_retro_reset all: every kind's settings back to their defaults."));
    items.pushBack(header("One Thing: Overrides"));
    items.pushBack(
        command("Pick: Point, 3 Seconds", "vr_retro_pick hand 3")
            .help("Closes the menu; point your main hand at a model or a wall: what it meets is outlined, and after 3 seconds "
                  "its override page opens. A model (a crate, a monster, a gun) or a world texture gets settings of its own "
                  "on top of its kind's: stronger on a high-resolution prop, off on one. vr_retro_pick [hand|head] [seconds]."));
    items.pushBack(command("Pick: Look, 3 Seconds", "vr_retro_pick head 3")
                       .help("As Pick: Point, with what you look at (the middle of your view)."));
    items.pushBack(
        open("Edit the Last Picked", pageIndex(pageRetroOverride)).help("The override page of what you picked last."));
    items.pushBack(command("List Overrides", "vr_retro_override list")
                       .help("vr_retro_override list: the shipped overrides (quakevr/retro_overrides_default.txt) and yours "
                             "(quakevr/retro_overrides.txt), to the console."));
    items.pushBack(command("Reload the Override Files", "vr_retro_overrides_reload")
                       .help("Reads both files again (after editing them by hand)."));
    return items;
}

[[nodiscard]] const char* retroTargetText()
{
    return retro::targetText();
}

// The retro textures' Smooth Beyond: its leftmost step (any value below 0, stored -1) "Never": no smoothing at any
// distance (vr_retro.cpp fillSet, RetroBegin).
[[nodiscard]] Item neverSlider(Item item)
{
    item.negativeLabel = "Never";
    return item;
}

// Graphics > Retro Textures > Override: the picked model's or texture's override, a mode and a value for each setting
// (Inherit: its kind's; Set: this value; Times: its kind's times this value). Saved to quakevr/retro_overrides.txt a
// second after the last change.
[[nodiscard]] za::Vector<Item> pageRetroOverride()
{
    using retro::Param;
    struct Row
    {
        Param       p;
        const char* label;
        float       min, max, step;
        const char* format;
        bool        toggle;
    };
    const Row rows[] = {
        {Param::On, "On", 0.f, 1.f, 1.f, "", true},
        {Param::Snap, "Snap to Blocks", 0.f, 1.f, 1.f, "", true},
        {Param::Block, "Block Size", 0.25f, 8.f, 0.25f, "%.2f", false},
        {Param::Units, "Block Size in World Units", 0.f, 1.f, 1.f, "", true},
        {Param::Average, "Block Colour: Average", 0.f, 1.f, 1.f, "", true},
        {Param::Soft, "Edge Softness", 0.f, 3.f, 0.25f, "%.2f", false},
        {Param::Fade, "Smooth Beyond", -0.25f, 4.f, 0.25f, "%.2f", false},
        {Param::Palette, "Quake Palette", 0.f, 1.f, 0.05f, "%.2f", false},
        {Param::Dither, "Dither", 0.f, 2.f, 0.05f, "%.2f", false},
        {Param::DitherScale, "Dither Size", 1.f, 8.f, 1.f, "%.0f", false},
        {Param::Bump, "Bumps: Smooth to Blocky", 0.f, 1.f, 0.05f, "%.2f", false},
        {Param::Detail, "Detail Textures", 0.f, 1.f, 0.05f, "%.2f", false},
    };
    za::Vector<Item> items{info(retroTargetText)};
    if (retro::targetHasBoth())
    {
        items.pushBack(
            cycle("Override For", retro::editKindCvar(), {{0.f, "The Model"}, {1.f, "The Texture"}})
                .help("A brush model (an ammo box, an explosive box) can be overridden as a whole (by its model's name) or "
                      "by the texture you pointed at (everywhere that texture is: the world, other boxes)."));
    }
    if (retro::hasTarget())
    {
        for (const Row& r : rows)
        {
            items.pushBack(header(r.label));
            items.pushBack(cycle("Mode", retro::editMode(r.p), {{0.f, "Inherit"}, {1.f, "Set"}, {2.f, "Times"}})
                               .help("Inherit: the kind's setting. Set: the value below instead. Times: the kind's setting times the value "
                                     "below (a toggle: both on)."));
            if (r.toggle)
            {
                items.pushBack(toggle("Value", retro::editValue(r.p)));
            }
            else
            {
                const Item value = slider("Value", retro::editValue(r.p), r.min, r.max, r.step, r.format).extend(0.f, 64.f);
                items.pushBack(r.p == Param::Fade ? neverSlider(value) : value); // (Smooth Beyond: Never leftmost)
            }
        }
        items.pushBack(header("This Override"));
        items.pushBack(
            action("Use the Shipped One", retro::useShipped)
                .help("Removes your override for it: the shipped one (quakevr/retro_overrides_default.txt), if any, applies again."));
        items.pushBack(action("No Override", retro::clearOverride)
                           .help("Your override for it inherits every setting (hides a shipped one)."));
        items.pushBack(
            action("Save Now", retro::saveNow)
                .help("Writes quakevr/retro_overrides.txt now (it is written a second after each change anyway)."));
    }
    items.pushBack(command("Pick Again: Point, 3 Seconds", "vr_retro_pick hand 3"));
    items.pushBack(command("Pick Again: Look, 3 Seconds", "vr_retro_pick head 3"));
    return items;
}

// The retro textures settings after On (vr_retro.hpp's Param), each on the cvar var(p): a kind's page's and All
// Categories'.
template <typename Var, typename Has>
void retroSettingItems(za::Vector<Item>& items, const Var& var, const Has& has)
{
    using retro::Param;
    const struct
    {
        Param p; // a row shown where has(p) (Param::On for headers: always)
        Item  item;
    } rows[] = {
        {Param::On, header("Blocks")},
        {Param::Snap,
         toggle("Snap to Blocks", var(Param::Snap))
             .help("The texture is read on a grid of blocks, each one colour. Off: as it was (only the palette and dither below).")},
        {Param::Block,
         slider("Block Size", var(Param::Block), 0.25f, 8.f, 0.25f, "%.2f")
             .extend(0.0625f, 64.f)
             .help("How big a block is: in the texture's own Quake texels (1: Quake's own pixels: on the world a unit at the "
                   "usual scale, on a Quake model its skin's; on our own models their textures' pixels; 2: twice as chunky; 0.5: "
                   "finer than Quake), or in world units (Block Size In).")},
        {Param::Units,
         cycle("Block Size In", var(Param::Units), {{0.f, "Texture's Texels"}, {1.f, "World Units"}})
             .help("Texture's Texels: the blocks follow each texture's own pixels, as Quake drew it (a texture scaled up in the "
                   "map gets bigger blocks). World Units: the same size everywhere, whatever the texture's scale.")},
        {Param::Average,
         cycle("Block Colour", var(Param::Average), {{1.f, "Average"}, {0.f, "Centre Texel"}})
             .help("Average: each block is the average of the high-resolution texels under it (steady, Quake-like). Centre "
                   "Texel: the one texel at its centre (sharper, noisier).")},
        {Param::Soft,
         slider("Edge Softness", var(Param::Soft), 0.f, 3.f, 0.25f, "%.2f px")
             .extend()
             .help("The blocks' edges are blended over this many pixels: 1 is crisp yet steady as your head moves; 0 hard "
                   "(crawls and shimmers in the headset); more is softer.")},
        {Param::Fade,
         neverSlider(slider("Smooth Beyond", var(Param::Fade), -0.25f, 4.f, 0.25f, "%.2f").extend(0.05f, 16.f))
             .help("Far off, where blocks get smaller than a pixel, the texture is drawn as usual (mipmapped) again: how "
                   "many blocks to a pixel it takes (it fades from half that). Lower: smooth sooner. Never (leftmost): "
                   "no smoothing at any distance, the blocks all the way (they shimmer far off).")},
        {Param::Palette, header("Palette")},
        {Param::Palette,
         slider("Quake Palette", var(Param::Palette), 0.f, 1.f, 0.05f, "%.2f")
             .help("How far the colours are pulled to Quake's own 256 (0 off, 1 only Quake's colours).")},
        {Param::Dither,
         slider("Dither", var(Param::Dither), 0.f, 2.f, 0.05f, "%.2f")
             .extend()
             .help("An ordered dither before the palette, fixed to the blocks (steady, not on the screen): smoother "
                   "gradients in Quake's colours (needs Quake Palette).")},
        {Param::DitherScale,
         slider("Dither Size", var(Param::DitherScale), 1.f, 8.f, 1.f, "%.0f blocks")
             .extend()
             .help("The dither pattern's cell, in blocks.")},
        {Param::Bump, header("Bumps")},
        {Param::Bump,
         slider("Bumps: Smooth to Blocky", var(Param::Bump), 0.f, 1.f, 0.05f, "%.2f")
             .help("The bump and specular maps: 0 smooth (the high-resolution ones), 1 snapped to the same blocks as the "
                   "colour, between: a blend.")},
    };
    for (const auto& r : rows)
    {
        if (has(r.p))
        {
            items.pushBack(r.item);
        }
    }
    if (has(Param::Detail))
    {
        items.pushBack(slider("Detail Textures", var(Param::Detail), 0.f, 1.f, 0.05f, "%.2f")
                           .help("How much of the detail textures' fine grain (Graphics > Surfaces) stays on these: 0 none (flat blocks, as "
                                 "Quake), 1 all of it. Brush models only (the boxes among Item Pickups and Props)."));
    }
}

// A retro textures category's settings (vr_retro.hpp's Param), the same on every kind's page.
[[nodiscard]] za::Vector<Item> retroCategoryItems(retro::Category c, void (*reset)())
{
    using retro::Param;
    const auto       var = [c](Param p) -> cvar_t& { return retro::cvarOf(c, p); };
    za::Vector<Item> items{
        toggle(retro::categoryLabel(c), var(Param::On)).help("Retro textures on these (with Graphics > Retro Textures on)."),
    };
    retroSettingItems(items, var, [c](Param p) { return retro::supports(c, p); });
    items.pushBack(
        action("Reset to Defaults", reset).help("This kind's settings back to their defaults (vr_retro_reset <kind>)."));
    return items;
}


void retroAllCheckSettings()
{
    retro::allCheckSettings(true);
}

void retroAllUncheckSettings()
{
    retro::allCheckSettings(false);
}

void retroAllCheckCategories()
{
    retro::allCheckCategories(true);
}

void retroAllUncheckCategories()
{
    retro::allCheckCategories(false);
}

// Graphics > Retro Textures > All Categories (vr_retro.hpp's "All Categories"): one set of values, the settings of it
// to apply and the kinds to apply them to. Per-object overrides are untouched.
[[nodiscard]] za::Vector<Item> pageRetroAll()
{
    using retro::Category;
    using retro::Param;
    za::Vector<Choice> kinds;
    for (int c = 0; c < retro::categoryCount; c++)
    {
        kinds.pushBack({static_cast<float>(c), retro::categoryLabel(static_cast<Category>(c))});
    }
    za::Vector<Item> items{
        info(retro::allSummary),
        action("Apply to Checked Categories", retro::allApplyNow)
            .help("Writes the checked settings below (Apply These Settings) to every checked kind (To These Categories). The "
                  "kinds' pages show the result; per-object overrides stay. vr_retro_all_apply."),
        toggle("Live", retro::allLiveCvar())
            .help("While on, each change to a checked setting below is written to the checked kinds as you make it. Off "
                  "again each time the game starts (vr_retro_all_live)."),
        cycle("Copy From", retro::allFromCvar(), kinds).help("The kind whose values Copy Its Values takes."),
        action("Copy Its Values", retro::allCopyChosen)
            .help("The values below become that kind's (a starting point); nothing is applied (vr_retro_all_copy <kind>)."),
        header("Values"),
        toggle("On", retro::allValue(Param::On))
            .help("The kinds' own switches (unchecked by default under Apply These Settings, so your kinds stay on or off)."),
    };
    retroSettingItems(items, [](Param p) -> cvar_t& { return retro::allValue(p); }, [](Param) { return true; });
    struct Row
    {
        Param       p;
        const char* label;
    };
    const Row rows[] = {
        {Param::On, "On"},
        {Param::Snap, "Snap"},
        {Param::Block, "Block Size"},
        {Param::Units, "Block Size In (Units)"},
        {Param::Average, "Block Colour (Average)"},
        {Param::Soft, "Edge Softness"},
        {Param::Fade, "Smooth Beyond"},
        {Param::Palette, "Quake Palette"},
        {Param::Dither, "Dither"},
        {Param::DitherScale, "Dither Size"},
        {Param::Bump, "Bumps"},
        {Param::Detail, "Detail Textures"},
    };
    items.pushBack(header("Apply These Settings"));
    for (const Row& r : rows)
    {
        items.pushBack(toggle(r.label, retro::allApply(r.p))
                           .help("Checked: Apply (and Live) write this setting; unchecked: the kinds keep theirs."));
    }
    items.pushBack(action("Check All Settings", retroAllCheckSettings));
    items.pushBack(action("Uncheck All Settings", retroAllUncheckSettings));
    items.pushBack(header("To These Categories"));
    for (int c = 0; c < retro::categoryCount; c++)
    {
        items.pushBack(toggle(retro::categoryLabel(static_cast<Category>(c)), retro::allTarget(static_cast<Category>(c)))
                           .help(retro::categoryHelp(static_cast<Category>(c))));
    }
    items.pushBack(action("Check All Categories", retroAllCheckCategories));
    items.pushBack(action("Uncheck All Categories", retroAllUncheckCategories));
    items.pushBack(action("Apply to Checked Categories", retro::allApplyNow).help("As at the top."));
    return items;
}

// Graphics > Loot Beams (vr_lootbeams.cpp): pillars of light over things to pick up.
[[nodiscard]] za::Vector<Item> pageGraphicsLootBeams()
{
    return {
        row(opt::vr_lootbeams),
        header("What Has One"),
        row(opt::vr_lootbeam_weapons),
        row(opt::vr_lootbeam_mags),
        row(opt::vr_lootbeam_ammo),
        row(opt::vr_lootbeam_health),
        row(opt::vr_lootbeam_armor),
        row(opt::vr_lootbeam_powerups),
        row(opt::vr_lootbeam_keys),
        row(opt::vr_lootbeam_backpacks),
    };
}

// Graphics: water, slime and lava.
// Graphics: teleporters that show where they lead, and going through them (vr_portals.cpp).
[[nodiscard]] za::Vector<Item> pageGraphicsTeleporters()
{
    return {
        row(opt::vr_teleporters),
        row(opt::vr_portals),
        row(opt::vr_portals_walk),
        row(opt::vr_portals_monsters),
        row(opt::vr_portals_monster_giveup).advanced(),
        row(opt::vr_portals_ai),
        row(opt::vr_teleporter_pair_exits),
        row(opt::vr_teleporter_self_head),
        row(opt::vr_portals_maxviews),
        row(opt::vr_portals_recursion),
        row(opt::vr_portals_recursion_views),
        row(opt::vr_portals_recursion_max),
        row(opt::vr_portals_recursion_scale),
        header("Teleporter Stars"),
        row(opt::vr_teleporter_surface_size),
        row(opt::vr_teleporter_surface_opacity),
        row(opt::vr_teleporter_surface_fade),
    };
}

// Graphics > Liquids > Shoreline Foam Settings: each liquid's foam on or off, its opacity and its particles
// (vr_water_foam_*, vr_lava_foam_*, vr_slime_foam_*; vr_water.cpp foamLook), a section each. Its look (how fine and how
// far, its breathing, its colour, the particles' life, size and place, the wavy edge) is tuning constants: Debug >
// Tunables > Graphics > Liquids > Shoreline Foam (vr_tunables.inc).
struct FoamRows
{
    cvar_t &    on, &opacity, &particles;
    const char* label[4]; // the header, then each row's
};

void addFoamRows(za::Vector<Item>& items, const FoamRows& r)
{
    items.pushBack(header(r.label[0]));
    items.pushBack(
        toggle(r.label[1], r.on)
            .help("This liquid's shoreline foam on or off (Shoreline Foam, on the Liquids page, is every liquid's)."));
    items.pushBack(slider(r.label[2], r.opacity, 0.f, 1.5f, 0.05f, "%.2fx").extend().help("How opaque the foam is."));
    items.pushBack(
        slider(r.label[3], r.particles, 0.f, 4.f, 0.1f, "%.1fx")
            .extend()
            .help("Small puffs of foam along the shore where the foam meets the rock, so the edge is not one straight line: how many (1: about 15 a second for each 100 units of shore near you; at most about 600 alive; 0 off)."));
}

[[nodiscard]] za::Vector<Item> pageGraphicsFoam()
{
    za::Vector<Item> items;
    items.pushBack(row(opt::vr_water_foam));
    addFoamRows(items,
                {vr_water_foam_on,
                 vr_water_foam_opacity,
                 vr_water_foam_particles,
                 {"Water", "Water Foam", "Water Opacity", "Water Particles"}});
    addFoamRows(items,
                {vr_lava_foam_on,
                 vr_lava_foam_opacity,
                 vr_lava_foam_particles,
                 {"Lava", "Lava Foam", "Lava Opacity", "Lava Particles"}});
    addFoamRows(items,
                {vr_slime_foam_on,
                 vr_slime_foam_opacity,
                 vr_slime_foam_particles,
                 {"Slime", "Slime Foam", "Slime Opacity", "Slime Particles"}});
    return items;
}

[[nodiscard]] za::Vector<Item> pageGraphicsLiquids()
{
    return {
        row(opt::vr_water_waves),
        row(opt::vr_water_fresnel),
        row(opt::vr_water_reflections),
        row(opt::vr_water_refraction),
        row(opt::vr_water_glints),
        row(opt::vr_water_lava_glow),
        row(opt::vr_water_geo_waves),
        row(opt::vr_water_geo_amplitude),
        slider("Shoreline Foam", "vr_water_foam", 0.f, 2.f, 0.1f, "%.1f")
            .extend()
            .help("Foam where water meets walls, steps and things standing in it; a scum on slime, a molten crust on lava (0 off). Each liquid's look: Shoreline Foam settings."),
        open("Shoreline Foam Settings", pageIndex(pageGraphicsFoam))
            .help("Each liquid's shoreline foam (water, lava, slime) on or off, its opacity and the foam particles along the shore."),
        row(opt::vr_heat_haze),
        row(opt::vr_heat_haze_half)
            .extend()
            .help("What the heat haze bends: a copy of the view at half size (cheaper where the haze covers much of the view, standing in fire or over lava; a little softer inside the haze: the presets below High) or at full size (sharp: the default, High and Ultra)."),
        header("Under Water"),
        row(opt::vr_water_caustics),
        row(opt::vr_water_underwater),
        row(opt::vr_water_wobble),
        header("Splashes and Ripples"),
        row(opt::vr_water_splash),
        row(opt::vr_water_splash_size),
        row(opt::vr_water_splash_ring_speed),
        row(opt::vr_water_splash_ring_size),
        row(opt::vr_water_ripples),
        row(opt::vr_water_ripple_amplitude),
        row(opt::vr_water_ripple_normal),
        row(opt::vr_water_ripple_speed),
        row(opt::vr_water_ripple_decay),
        row(opt::vr_water_ripple_wavelength),
        row(opt::vr_water_ripple_max),
        row(opt::vr_water_sounds),
    };
}

// Graphics: over the whole image: bloom, tone mapping, the colour grade, dither.
[[nodiscard]] za::Vector<Item> pageGraphicsPost()
{
    return {
        row(opt::vr_bloom),
        row(opt::vr_bloom_threshold),
        row(opt::vr_bloom_radius),
        row(opt::vr_bloom_white),
        row(opt::vr_bloom_color),
        row(opt::vr_bloom_adapt),
        header("Tone and Colour"),
        row(opt::vr_tonemap),
        row(opt::vr_exposure),
        row(opt::vr_grade),
        row(opt::vr_grade_strength),
        row(opt::vr_dither),
        header("Flat Screen"),
        row(opt::vr_flat_bloom),
        row(opt::vr_flat_grade),
        row(opt::vr_flat_grade_exposure),
        row(opt::vr_flat_grade_contrast),
        row(opt::vr_flat_grade_shadows),
        row(opt::vr_flat_grade_warmth),
        row(opt::vr_flat_grade_saturation),
        row(opt::vr_flat_vignette),
        row(opt::vr_flat_vignette_size),
        row(opt::vr_flat_taa).unavailableBecause(flatTaaOff()),
    };
}

// Graphics: models' light and reflections, glowing screens and sights, particles and decals.
[[nodiscard]] za::Vector<Item> pageGraphicsModels()
{
    return {
        row(opt::vr_model_lighting),
        row(opt::vr_model_light_parity),
        row(opt::vr_model_ambient_dir),
        row(opt::vr_model_ambient_contrast),
        row(opt::r_lerpmodels),
        row(opt::vr_anim_smooth_tension),
        row(opt::vr_anim_smooth_rig),
        row(opt::vr_anim_smooth_rebuild),
        row(opt::vr_rim_light),
        row(opt::vr_rig_plain),
        row(opt::vr_models_lean),
        row(opt::vr_models_lean_flat),
        row(opt::vr_agarmor_flat_lights),
        row(opt::vr_alias_near_first),
        row(opt::vr_viewmodel_minlight),
        row(opt::vr_weapon_reflections),
        row(opt::vr_weapon_reflections_strength),
        header("Glow"),
        open("Screen Glow: Screens", pageIndex(pageScreens)).help("The screens' glow is on HUD and Menus > Screens."),
        row(opt::vr_weapon_glow),
        open("Weapon Sight Hue: Colours", pageIndex(pageColours)).help("Every hue is on HUD and Menus > Colours."),
        header("Effects"),
        row(opt::vr_particle_light),
        row(opt::vr_soft_particles),
        row(opt::vr_soft_particles_scale),
        row(opt::vr_particle_near_fade),
        row(opt::vr_particle_near_cull),
        row(opt::vr_particle_max_screen),
        row(opt::vr_blood_near),
        row(opt::vr_blood_near_mult),
        row(opt::vr_particle_retro_min_blocks),
        row(opt::vr_particle_halfres),
        row(opt::vr_particle_trim),
        row(opt::vr_particle_saturate),
        row(opt::vr_particle_retro_halfres),
        row(opt::vr_particle_retro_halfres_pixels),
        open("Decals and Gib Blood: Gore", pageIndex(pageGore)).help("Decals and the gibs' blood are on Gore."),
        row(opt::vr_weapon_morph_time),
        // (Ironwail's niche renderer rows, from Options > Display and Graphics: optfix; all but Dynamic Lights since menurows,
        // his words 2026-11-30 item 1; its Animations is this page's Model Animation above, the same r_lerpmodels)
        header("Quake Renderer"),
        classic("OPT_SOFTEMU").bothModes().help("Draws the world in Quake's 256 colours, like the software renderer."),
        classic("OPT_ENHANCEDMODELS").bothModes().help("The 2021 re-release's smoother models, where the game has them."),
        classic("OPT_TEXFILTER").bothModes().help("Smooth (filtered) or chunky (nearest) textures."),
        classic("OPT_ALPHAMODE").bothModes().help("How see-through surfaces are sorted and blended: faster, or exact."),
        classic("OPT_PARTICLES").bothModes().help("Particles drawn round (smooth) or square (classic)."),
        classic("OPT_WATERWARP").bothModes().help("The view warps under water."),
        classic("OPT_FLASHALPHA").bothModes().help("How strongly pickups, damage and powerups tint the screen (0: never)."),
        classic("OPT_SOFTEMU_MDL").bothModes().help("8-bit Mode only: models' vertices snapped and wobbling like the software renderer's."),
        classic("OPT_FSAA_MODE")
            .bothModes()
            .help("How Antialiasing smooths edges: plain multisampling, or also the edges of see-through textures.")
            .unavailableBecause(msaaRowsOff()),
    };
}

[[nodiscard]] za::Vector<Item> pageHudConfiguration()
{
    return {
        open("HUD and Status Bar Hand: Options, Body and Display", pageIndex(pageVrsHudHapticsSound))
            .help("The HUD's kind is on Options > HUD, Haptics and Sound; the status bar's hand on Body and Display."),
        row(opt::vr_hud_scale),
        row(opt::vr_sbar_offset_x),
        row(opt::vr_sbar_offset_y),
        row(opt::vr_sbar_offset_z),
        row(opt::vr_sbar_offset_roll),
        row(opt::vr_sbar_offset_pitch),
        row(opt::vr_sbar_offset_yaw),
    };
}

// (The hip holsters are on Hip Holsters.)
[[nodiscard]] za::Vector<Item> pageHotspotSettings()
{
    return {
        header("Virtual Stock"),
        row(opt::vr_show_virtual_stock),
        header("Shoulder Holsters"),
        row(opt::vr_show_shoulder_holsters),
        row(opt::vr_shoulder_holster_offset_x),
        row(opt::vr_shoulder_holster_offset_y),
        row(opt::vr_shoulder_holster_offset_z),
        row(opt::vr_shoulder_holster_thresh),
        header("Upper Holsters"),
        row(opt::vr_show_upper_holsters),
        row(opt::vr_upper_holster_offset_x),
        row(opt::vr_upper_holster_offset_y),
        row(opt::vr_upper_holster_offset_z),
        row(opt::vr_upper_holster_thresh),
    };
}

// Immersion > Holster Zones (vr_holsterzones.hpp): the boxes where a hand, and the gun it holds, is at a holster or a
// pouch; each kind's place and shape, its size from its reach (the Threshold sliders, here too).
[[nodiscard]] za::Vector<Item> pageHolsterZones()
{
    za::Vector<Item> items{
        row(opt::vr_holster_zones),
        row(opt::vr_holster_zones_show),
        row(opt::vr_holster_zones_show_items),
        row(opt::vr_holster_zone_hand_point),
        row(opt::vr_holster_zone_handle_radius),
    };
    const auto kind =
        [&items](const char* title,
                 cvar_t&     reach,
                 cvar_t&     x,
                 cvar_t&     y,
                 cvar_t&     z,
                 cvar_t&     depth,
                 cvar_t&     width,
                 cvar_t&     height,
                 cvar_t&     item,
                 cvar_t&     drag)
    {
        items.pushBack(header(title));
        items.pushBack(
            toggle("Drag", drag)
                .help("On: grip inside one of these zones (orange; cyan while held) and move the hand to move it there, "
                      "both of the pair (its Move sliders below follow). Grip it with the other hand too and spread or "
                      "close the hands to resize it. The grip draws no gun there while this is on. Off again on the "
                      "next start."));
        items.pushBack(
            slider("Reach", reach, 0.f, 30.f, 0.1f, "%.1f")
                .extend(0.f, 100.f)
                .help("Its size (units; its Threshold elsewhere): the box's half depth, width and height are this times "
                      "the three below, stretched to take in both the holster as drawn and its reach point."));
        items.pushBack(slider("Depth", depth, 0.1f, 3.f, 0.05f, "%.2fx")
                           .extend(0.02f, 10.f)
                           .help("Out of the body's surface there (the hips': sideways), turned as the holster is."));
        items.pushBack(slider("Width", width, 0.1f, 3.f, 0.05f, "%.2fx")
                           .extend(0.02f, 10.f)
                           .help("Along the body's surface there (the hips': front to back)."));
        items.pushBack(slider("Height", height, 0.1f, 3.f, 0.05f, "%.2fx").extend(0.02f, 10.f).help("Up and down."));
        items.pushBack(
            slider("Move Forward", x, -15.f, 15.f, 0.25f, "%.2f")
                .extend(-50.f, 50.f)
                .help("Units forward (negative: back), from midway between the holster as drawn and its reach point (the "
                      "box takes in both)."));
        items.pushBack(
            slider("Move Outwards", y, -15.f, 15.f, 0.25f, "%.2f")
                .extend(-50.f, 50.f)
                .help("Units outwards, away from the body's middle (negative: towards it), mirrored for the left ones; the "
                      "pouches: to the right."));
        items.pushBack(
            slider("Move Up", z, -15.f, 15.f, 0.25f, "%.2f").extend(-50.f, 50.f).help("Units up (negative: down)."));
        items.pushBack(
            slider("Item Size", item, 1.f, 3.f, 0.05f, "%.2fx")
                .extend(0.25f, 5.f)
                .help("Scales the zone around its center for ammo, health, backpacks and pickups like keys and runes. "
                      "1 keeps the original size. Guns and grenades always use the original size."));
    };
    kind("Hip Holsters",
         vr_hip_holster_thresh,
         vr_holster_zone_hip_x,
         vr_holster_zone_hip_y,
         vr_holster_zone_hip_z,
         vr_holster_zone_hip_depth,
         vr_holster_zone_hip_width,
         vr_holster_zone_hip_height,
         vr_holster_zone_item_hip,
         vr_holster_zone_hip_drag);
    kind("Chest Holsters",
         vr_upper_holster_thresh,
         vr_holster_zone_upper_x,
         vr_holster_zone_upper_y,
         vr_holster_zone_upper_z,
         vr_holster_zone_upper_depth,
         vr_holster_zone_upper_width,
         vr_holster_zone_upper_height,
         vr_holster_zone_item_upper,
         vr_holster_zone_upper_drag);
    kind("Shoulder Holsters",
         vr_shoulder_holster_thresh,
         vr_holster_zone_shoulder_x,
         vr_holster_zone_shoulder_y,
         vr_holster_zone_shoulder_z,
         vr_holster_zone_shoulder_depth,
         vr_holster_zone_shoulder_width,
         vr_holster_zone_shoulder_height,
         vr_holster_zone_item_shoulder,
         vr_holster_zone_shoulder_drag);
    kind("Ammo Pouch",
         vr_ammo_pouch_thresh,
         vr_holster_zone_ammo_x,
         vr_holster_zone_ammo_y,
         vr_holster_zone_ammo_z,
         vr_holster_zone_ammo_depth,
         vr_holster_zone_ammo_width,
         vr_holster_zone_ammo_height,
         vr_holster_zone_item_ammo,
         vr_holster_zone_ammo_drag);
    kind("Grenade Pouch",
         vr_grenade_pouch_thresh,
         vr_holster_zone_grenade_x,
         vr_holster_zone_grenade_y,
         vr_holster_zone_grenade_z,
         vr_holster_zone_grenade_depth,
         vr_holster_zone_grenade_width,
         vr_holster_zone_grenade_height,
         vr_holster_zone_item_grenade,
         vr_holster_zone_grenade_drag);
    return items;
}

// Split from Hotspots: the hip holsters and their slots' models.
[[nodiscard]] za::Vector<Item> pageHipHolsters()
{
    return {
        row(opt::vr_show_hip_holsters),
        row(opt::vr_hip_offset_x),
        row(opt::vr_hip_offset_y),
        row(opt::vr_hip_offset_z),
        row(opt::vr_hip_holster_thresh),
        header("Holster Slots"),
        open("Holster Models: Body and Display", pageIndex(pageBodyDisplay))
            .help("Showing the holsters' models is on Body and Display."),
        row(opt::vr_leg_holster_model_scale),
        row(opt::vr_leg_holster_model_x_offset),
        row(opt::vr_leg_holster_model_y_offset),
        row(opt::vr_leg_holster_model_z_offset),
        header("Grenade Pouch"),
        row(opt::vr_show_grenade_pouch),
        row(opt::vr_grenade_pouch_x),
        row(opt::vr_grenade_pouch_y),
        row(opt::vr_grenade_pouch_z),
        row(opt::vr_grenade_pouch_thresh),
        row(opt::vr_grenade_pouch_hold_pitch),
        row(opt::vr_grenade_pouch_hold_yaw),
        row(opt::vr_grenade_pouch_hold_roll),
    };
}

[[nodiscard]] za::Vector<Item> pageTransparencyOptions()
{
    return {
        row(opt::r_novis),
        row(opt::r_wateralpha),
        row(opt::r_lavaalpha),
        row(opt::r_telealpha),
        row(opt::r_slimealpha),
        row(opt::vr_map_liquid_alpha),
    };
}

// What the Relighting page showed of the tool when built (relight::toolPageState: found, a download running): a change
// rebuilds it (items()).
int relightToolState = -1;

// Also what the button of the hub's pictures says (from bit 8 on).
[[nodiscard]] int relightPageState()
{
    return relight::toolPageState(pathsOnly) | (gatepictures::buttonState() << 8);
}

// Graphics > Relighting (vr_relight.cpp; docs/RELIGHTING.md, "Relighting in the game"): ericw-tools' light on the map
// you are in, in the background, with these settings; then the map reloaded where you are. Or many maps (Many Maps): an
// episode, a game, the Map Library's, every one, a few side by side, the bar showing how far. With no light.exe found,
// Tool offers the download of ericw-tools (vr_relight_tool.cpp).
[[nodiscard]] za::Vector<Item> pageGraphicsRelighting()
{
    relightToolState                        = relightPageState();
    [[maybe_unused]] const bool found       = (relightToolState & 1) != 0;
    const bool                  downloading = (relightToolState & 2) != 0;
    const bool       seeThrough = (relightToolState & 8) != 0; // VisPatch's data found (See-Through Liquids usable)
    za::Vector<Item> list{
        info(relight::statusLine),
        progressBar(relight::progress, relight::progressText),
        info(relight::detailLine),
        info(relight::mapLine),
        command("Relight This Map", "vr_relight")
            .help("Relights the map you are in with the settings below (a few seconds to a minute, in the background; you can keep playing), then reloads it where you are. The result is kept: the map plays with it from now on."),
        command("Cancel", "vr_relight_cancel")
            .help("Stops the relighting running now: the maps it finished keep their new light, the ones it was lighting keep the light they had (nothing half-made is left)."),
        command("Remove This Map's Relight", "vr_relight_revert")
            .help("The map you are in plays with its other light from its next start: relight_maps.py's relit map, if made, else its own."),
        row(opt::vr_relight_use),
        row(opt::vr_relight_reload),
        header("Many Maps"),
        row(opt::vr_relight_batch_set),
        row(opt::vr_relight_batch_episode),
        row(opt::vr_relight_batch_game),
        command("Relight These Maps", "vr_relight_batch")
            .help("Relights the maps chosen above one after another in the background, while you play (an episode takes a few minutes, every map an hour or more with Bounced Light). The bar above shows how far, and the time left; Cancel stops it. Maps relit with these same settings already are skipped."),
        row(opt::vr_relight_batch_force),
        row(opt::vr_relight_parallel),
        row(opt::vr_relight_batch_reload),
        row(opt::vr_relight_indicator),
        header("The Hub's Pictures"),
        info(gatepictures::statusLine),
        command(gatepictures::buttonLabel(), "vr_gate_pictures")
            .help("The hub's arch shows a picture of the place it leads to. Makes the picture of every installed campaign and of Arena Mode anew, as the maps look now (after a relight, or a campaign just added). A second, hidden copy of the game loads their first maps: you keep playing, though it may stutter for a few seconds at a time. The arch shows each as soon as it is made. Setup does this too."),
        command("Cancel The Pictures", "vr_gate_pictures cancel").help("Stops making the hub's pictures: those made so far stay."),
        header("Lamps and Glowing Textures"),
        row(opt::vr_relight_strength),
        row(opt::vr_relight_lamps),
        row(opt::vr_relight_glows),
        row(opt::vr_relight_liquids),
        header("The Map's Light"),
        row(opt::vr_relight_maplights),
        row(opt::vr_relight_sunlight),
        row(opt::vr_relight_bounce),
        row(opt::vr_relight_ao),
        row(opt::vr_relight_minlight),
        row(opt::vr_light_cap),
        row(opt::vr_light_cap_soft),
        row(opt::vr_relight_quality),
        seeThrough
            ? row(opt::vr_relight_seethrough)
            : toggle("See-Through Liquids", "vr_relight_seethrough")
                  .unavailableBecause(
                      "Needs VisPatch's data files, not part of Quake VR: id1.vis, hipnotic.vis and rogue.vis (in id1_vis.tgz, hipnotic_vis.tgz and rogue_vis.tgz, sourceforge.net/projects/vispatch, \"vispatch data\" 1.0) in quakevr/tools/vispatch. Without them id's liquids stay opaque (except in maps relight_maps.py made see-through)."),
        command("Defaults", "vr_relight_defaults").help("Every setting on this page back to the relight script's look."),
        header("Tool"),
        info(relight::toolLine),
    };
    if (downloading)
    {
        list.pushBack(progressBar(relight::tool::progress, relight::tool::progressText));
        list.pushBack(info(relight::tool::statusLine));
        list.pushBack(
            command("Cancel Download", "vr_relight_get_tool cancel").help("Stops the download: nothing of it is kept."));
    }
    else
    {
        if (relight::tool::statusLine()[0])
        {
            list.pushBack(info(relight::tool::statusLine)); // (the last download's result: a job's end rebuilds the page)
        }
#ifdef _WIN32 // (the release's light.exe: elsewhere, build ericw-tools and set vr_relight_tool)
        if (!found)
        {
            list.pushBack(
                command("Download ericw-tools (13.3 MB)", "vr_relight_get_tool")
                    .help("Relighting needs ericw-tools' light, which this copy of Quake VR does not have. Downloads Quake VR's ericw-tools "
                          "2.0.0-alpha11-qvr2 (a fork: the same light, several times faster with bounced light) from Quake VR's GitHub release (13.3 MB, checked against its known SHA-256) into "
                          "quakevr/tools/ericw-tools: light.exe, its libraries and their licences (GPL-3, Apache-2.0)."));
        }
#endif
    }
    list.pushBack(command("Status in the Console", "vr_relight_status").developer());
    list.pushBack(
        command("Tool Lookup in the Console", "vr_relight_get_tool status")
            .developer()
            .help("vr_relight_get_tool status: the light.exe found, where the download goes, the pinned file (version, size, sha256) and the last download's result."));
    list.pushBack(
        command("See-Through Data in the Console", "vr_relight_vispatch")
            .developer()
            .help("vr_relight_vispatch: where VisPatch's data files (See-Through Liquids) were looked for and found, and which liquids of the map in play were loaded see-through. vr_relight_vispatch check <file.bsp> tells it for any map; vr_relight_vispatch_dir points the lookup at a test folder."));
    list.pushBack(
        command("Write the Texture Lights", "vr_relight_lights")
            .developer()
            .help("Writes the lights this map's textures get with these settings to relight_lights.txt and lists them in the console (to compare with relight_maps.py --list-glows)."));
    return list;
}

// Graphics > Retro Lighting (vr_retrolight.cpp; archive/ROUND21.md, "Retro lighting"): the light in Quake's coarse look, to go
// with the retro textures. Every grid is fixed to the surfaces (the faces' texels, the skins'), never to the screen.
[[nodiscard]] za::Vector<Item> pageGraphicsRetroLight()
{
    const za::Vector<Choice> blocks{{0.f, "Off"}, {1.f, "1"}, {2.f, "2"}, {4.f, "4"}, {8.f, "8"}, {16.f, "16"}};
    // The shadows' may go finer than a texel (vr_retrolight.cpp's block(), 1/4 the finest): smaller pixels, still on
    // the texture's grid.
    const za::Vector<Choice> shadowBlocks{{0.f, "Off"},
                                          {0.25f, "1/4 texel"},
                                          {0.5f, "1/2 texel"},
                                          {1.f, "1"},
                                          {2.f, "2"},
                                          {4.f, "4"},
                                          {8.f, "8"},
                                          {16.f, "16"}};
    const za::Vector<Choice> cells{{1.f, "1"}, {2.f, "2"}, {4.f, "4"}};
    return {
        row(opt::vr_retrolight),
        row(opt::vr_retrolight_edge_soft),
        row(opt::vr_retrolight_spacing),
        header("World: the Baked Light"),
        row(opt::vr_retrolight_world),
        row(opt::vr_retrolight_world_steps),
        row(opt::vr_retrolight_world_soft),
        row(opt::vr_retrolight_world_dither),
        cycle("Dither Cell", "vr_retrolight_world_dither_size", cells).help("The dither's cells, in Quake texels."),
        row(opt::vr_retrolight_world_lightmap),
        row(opt::vr_retrolight_world_luxel),
        header("World: Dynamic Lights"),
        row(opt::vr_retrolight_world_dyn_steps),
        cycle("Dynamic Light Blocks", "vr_retrolight_world_dyn_block", blocks)
            .help("Dynamic lights found once a block of this many Quake texels (aligned with the texture's blocks): "
                  "pixelated pools of light. Off: per pixel."),
        header("Models"),
        row(opt::vr_retrolight_models),
        row(opt::vr_retrolight_model_steps),
        row(opt::vr_retrolight_model_soft),
        row(opt::vr_retrolight_model_dither),
        cycle("Model Dither Cell", "vr_retrolight_model_dither_size", cells).help("The dither's cells, in the skin's Quake texels."),
        row(opt::vr_retrolight_model_dyn_steps),
        cycle("Model Dynamic Light Blocks", "vr_retrolight_model_dyn_block", blocks)
            .help("Dynamic lights found once a block of the skin's texels. Off: per pixel."),
        header("Shadows"),
        row(opt::vr_retrolight_shadow_filter),
        row(opt::vr_retrolight_shadow_steps),
        row(opt::vr_retrolight_shadow_soft),
        cycle("Shadow Blocks", "vr_retrolight_shadow_block", shadowBlocks)
            .help("Shadows looked up once a block of this many texels (the face's or the skin's): blocky shadow edges on "
                  "the texture's grid. Off: per pixel (or the dynamic lights' blocks). 1/4 and 1/2 are sub-texel: the "
                  "blocks are finer than the texture, so the shadows stay pixelated with smaller pixels. Like every grid "
                  "here they turn smooth where a block gets smaller than a pixel on screen, so below 1 only shows where "
                  "the texels themselves are a few pixels wide (near surfaces)."),
        header("Looks"),
        command("Look: Software Quake",
                "vr_retrolight 1; vr_retrolight_world_steps 64; vr_retrolight_world_soft 0; vr_retrolight_world_dither 0; "
                "vr_retrolight_world_lightmap 1; vr_retrolight_world_luxel 1; vr_retrolight_world_dyn_steps 64; "
                "vr_retrolight_world_dyn_block 1; vr_retrolight_model_steps 64; vr_retrolight_model_dyn_steps 64; "
                "vr_retrolight_shadow_filter 1; vr_retrolight_shadow_steps 0; vr_retrolight_shadow_block 0")
            .help("As Quake's software renderer: each texel lit on its own, 64 light levels."),
        command("Look: Blocky Lightmaps",
                "vr_retrolight 1; vr_retrolight_world_steps 0; vr_retrolight_world_lightmap 1; vr_retrolight_world_luxel 16; "
                "vr_retrolight_world_dyn_steps 0; vr_retrolight_world_dyn_block 16; vr_retrolight_model_steps 0; "
                "vr_retrolight_model_dyn_steps 0; vr_retrolight_shadow_filter 2; vr_retrolight_shadow_steps 0; vr_retrolight_shadow_block 0")
            .help("GLQuake with nearest filtering: the light in luxel squares, the dynamic lights too; blocky shadows."),
        command("Look: Banded and Dithered",
                "vr_retrolight 1; vr_retrolight_world_steps 8; vr_retrolight_world_dither 1; vr_retrolight_world_dither_size 1; "
                "vr_retrolight_world_lightmap 0; vr_retrolight_world_dyn_steps 6; vr_retrolight_world_dyn_block 2; "
                "vr_retrolight_model_steps 8; vr_retrolight_model_dither 1; vr_retrolight_shadow_steps 2; vr_retrolight_shadow_block 2")
            .help("Few light levels, dithered between, on smooth lightmaps: a print-like look."),
        command("Reset to Defaults",
                "reset vr_retrolight_spacing; reset vr_retrolight_edge_soft; reset vr_retrolight_world; reset vr_retrolight_world_steps; reset vr_retrolight_world_soft; "
                "reset vr_retrolight_world_dither; reset vr_retrolight_world_dither_size; reset vr_retrolight_world_lightmap; "
                "reset vr_retrolight_world_luxel; reset vr_retrolight_world_dyn_steps; reset vr_retrolight_world_dyn_block; "
                "reset vr_retrolight_models; reset vr_retrolight_model_steps; reset vr_retrolight_model_soft; reset vr_retrolight_model_dither; "
                "reset vr_retrolight_model_dither_size; reset vr_retrolight_model_dyn_steps; reset vr_retrolight_model_dyn_block; "
                "reset vr_retrolight_shadow_filter; reset vr_retrolight_shadow_steps; reset vr_retrolight_shadow_block; reset vr_retrolight_shadow_soft")
            .help("Every setting on this page back to its default (the switch stays as it is)."),
    };
}
