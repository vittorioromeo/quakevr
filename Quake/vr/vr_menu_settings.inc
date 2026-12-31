// vr_menu_settings.inc -- Options: the main page, its parts (Height, Hands, Holsters, Controls, Locomotion,
// Comfort, Display...), the headset, Advanced and the hubs. Part of vr_menu.cpp (included where it was: the same
// translation unit, so its anonymous namespace).

// Options (the main menu's, the corner's): what a new player sets, each in a few
// words, in the order they come to it. Every other setting is under Advanced Settings (archive/ROUND21.md, "VR Settings for
// first-time players"), and so is each row here, on its topic's page. No link to them here (nor to Search): the main
// menu's Advanced Settings row and the corner's Advanced Settings and Search buttons open them, and the trees of Search and of the
// boards' menu paths start at both pages (menuRoots). Each of its sections is a page of its own, linked from here
// (vrSettingsParts; archive/ROUND22.md, "VR Settings' sections as submenus"); Reset All to Defaults stays here.
void startModeRows(za::Vector<Item>& list); // (vr_menu_startmode.inc)

za::Vector<Item> pageMain()
{
    za::Vector<Item> list{
        // (Classic Quake's rows were here until 2026-11-13: the Style is the Run Setup screen's now, asked at each run's
        // start; Options > Gameplay > Gameplay Presets and the pavilion's Classic Quake board stay.)
        header("Calibration"),
        open("Height and Hand Calibration", pageIndex(pageVrsHeightHands))
            .help("Your height (Set Height Now measures it), the world's scale, the floor's height, and the drawn hands "
                  "moved and turned on your controllers so they sit where your real hands are."),
        open("Body and Equipment", pageIndex(pageVrsBodyEquipment))
            .help("Fit the body to you (the legs to your height, the shoulders, the torso) and move what you wear: the "
                  "belt's height, the flashlight and the ammo pouch. Your body is shown in front of you while you "
                  "choose."),
        // (The author's note vrragtriggers_2026-10-23_01-28-41: a page of Options itself, not Body and Equipment's.)
        open("Holster Calibration", pageIndex(pageVrsHolsters))
            .help("Where the hip, chest and back holsters sit on you: Holster Setup (drag and drop, the recommended "
                  "way), or each pair's sliders; the seated places; the guns over your shoulders."),

        header("Controls and Comfort"),
        open("Locomotion and Controls", pageIndex(pageVrsLocoControls))
            .help("What opens the menu besides the menu button, where the stick takes you, running or walking, the "
                  "sticks' deadzone and swap, swimming."),
        open("Keyboard, Mouse and Controller", pageIndex(pageControlsDesktop))
            .help("Playing on the desktop screen: Key Setup, the mouse's speed and look, always run, a gamepad's settings "
                  "and its bindings."),
        open("Comfort, Teleport and Turning", pageIndex(pageVrsComfortTurning))
            .help("Blood Feedback, the vignette, the fade on scripted teleports, the view when you die; teleporting to "
                  "where you point; smooth or snap turning."),

        header("Playing"),
        open("Weapons and Bullet Time", pageIndex(pageVrsWeaponsBulletTime))
            .help("Holding the grip or sticky, two-handed guns, the reloading mode, and what starts and stops bullet time."),
        // (The author, 2026-10-22: its own page here, "easier to find"; Body and Equipment had it.)
        open("Gameplay", pageIndex(pageVrsGameplay))
            .help("The big gameplay choices on one page: armed humanoids, weapon drops, enemy shoves, knockdowns, "
                  "holding enemies, embedded blades, parry and bash, stamina, bullet time, gore, the Survival Arena."),
        open("Gameplay Presets", pageIndex(pageGameplayPresets))
            .help("Classic (as close to Quake as the mod allows), Light (Quake's rules with seamless teleporters, "
                  "reloading, melee and physics props) or Unleashed (as shipped): every gameplay switch at once. My "
                  "Settings sets your own back."),
        open("Item Collection", pageIndex(pageVrsItemCollection))
            .help("How you pick up ammo, health and backpacks (Item Pickup Mode): carry them by hand and put them away at "
                  "a holster, take them the moment you grip them, or walk into them as in Quake."),
        open("Body and Flashlight", pageIndex(pageVrsBodyFlashlight))
            .help("How much of your body you see, the wrist gadget's arm, leaning, Reset Position, and the flashlight."),
        open("Co-op Settings", pageIndex(pageCoopSettings))
            .help("Host rules for online and splitscreen co-op, including friendly fire, pickups, death and shared keys."),
        open("Player Appearance", pageIndex(pageVrsAppearance))
            .help("How you look: the body's build, the skin tone, bracers, gloves (none, fingerless or full, in any "
                  "colour) and the pauldrons, in any combination."),
        open("HUD, Haptics and Sound", pageIndex(pageVrsHudHapticsSound))
            .help("The HUD's kind, the crosshair and Doom on the wrist gadget; how strongly the controllers vibrate; the "
                  "game's and the music's volume and spatial sound."),
        // (menunav4, his item 14: a child of Options, right below HUD, Haptics and Sound.)
        open("Voice Chat", pageIndex(pageVoiceChat))
            .help("Multiplayer voice chat: push-to-talk or voice activation, your microphone, the voices' volume, and each "
                  "other player's mute and volume (who talks lights up)."),
        open("Saves and Autosaves", pageIndex(pageSaves))
            .help("Load an autosave (the last few of each map are kept), how often the game autosaves, waiting until it "
                  "is safe (no monster after you, your health not low), and the menu you get when you die."),

        header("Sight"),
        open("Display and Graphics", pageIndex(pageVrsDisplayGraphics))
            .help("The headset's brightness and contrast, the light where no lamp reaches, the eyes' render resolution, "
                  "upscaling and foveated rendering, retro looks, antialiasing, bloom and bump mapping."),
        // (The author, 2026-10-23: presets easy to find, with My Settings to go back to; vr_gfxpresets.cpp.)
        open("Graphics Presets", pageIndex(pageGraphicsPresets))
            .help("Off (Quake), Low, Medium, High (as shipped) or Ultra: all the graphics settings at once, for your "
                  "graphics card. My Settings sets your own back; the first line says which the settings match now."),

        header("More"),
        open("Recently Changed Settings", pageIndex(pageRecentSettings))
            .help("The last 30 distinct settings you edited, including resets."),
        open("All Modified Settings", pageIndex(pageChanged))
            .help("Every setting that differs from its default. Select * to reset one."),
        open("Recently Visited Pages", pageIndex(pageRecentPages)).help("Return to one of the last eight pages."),
        // (The Mods row and Ironwail's Mods screen are gone: optfix, his item 12. The campaigns play through `game`.)
        classic("OPT_CONSOLE")
            .bothModes()
            .help("Quake's console, for commands (in the headset: the corner's Console button, with a keyboard)."),

        header("Reset"),
        action(resetAllIsArmed() ? "Press Again to Reset All" : "Reset All to Defaults", resetAll)
            .help("Every Quake VR setting back to as it shipped, but not your calibration (height, floor, body and hands: "
                  "Reset Hand Offsets for those). Press it twice: the second time within 3 seconds."),
        classic("OPT_DEFAULTS", "Reset Controls and Every Setting")
            .bothModes()
            .help("Ironwail's Reset All: every key binding and every saved setting back to the defaults, asked first."),
    };
    startModeRows(list);
    return list;
}

// Default Speed (cl_alwaysrun, cl_input.c and vr_input.cpp): run or walk, the keys' and the stick's (optfix: one row for
// both modes, QuakeSpasm's behaviour; Ironwail's Vanilla, Quake's 400 forward speed, is gone: vr_cvars.cpp migrates it).
[[nodiscard]] Item runWalkRow()
{
    return cycle("Default Speed", "cl_alwaysrun", {{1.f, "Run"}, {0.f, "Walk"}})
        .bothModes()
        .help("Whether you run or walk, with the keys or the stick; holding the run key or the speed button does the other.");
}

// Keyboard, Mouse and Controller (menumerge: Ironwail's Options' controls, its Game page's mouse and running rows): the
// desktop screen's. Key Setup and Controller open Ironwail's screens (Back returns here); Controller Bindings the bind
// setup (vr_bindsetup.cpp). A flat-screen page (pageModeTags).
za::Vector<Item> pageControlsDesktop()
{
    return {
        header("Keyboard"),
        classic("OPT_CUSTOMIZE").help("Every key's action (Ironwail's Key Setup)."),
        runWalkRow(), // (optfix: the headset's Default Speed and Ironwail's Always Run were the same cvar; Vanilla dropped)
        header("Mouse"),
        classic("OPT_MOUSESPEED").help("The mouse's look speed (sensitivity)."),
        classic("OPT_INVMOUSE").help("Moving the mouse forward looks down."),
        // (optfix: Mouse Look, Look Strafe and Look Spring are Advanced Settings' (Movement > Locomotion > Desktop
        // Screen Play); Angle Limits gave way to flat play's own limits, the one place for them)
        row(opt::vr_flat_pitch_up),
        row(opt::vr_flat_pitch_down),
        header("Controller"),
        classic("OPT_GAMEPAD").help("A gamepad's sticks, speeds, deadzones, vibration and gyro (Ironwail's Controller screen)."),
        classic("OPT_CTRLBIND").help("A gamepad's buttons: what each does, shown on its picture."),
    };
}

// Saves and Autosaves (player feedback: an autosave made in an ambush trapped them, dying at each respawn): the
// rotating autosaves (vr_continue.cpp), when they wait to be safe (host.c Host_AutosaveUnsafe), the death menu (menu.c).
za::Vector<Item> pageSaves()
{
    return {
        command("Load an Autosave", "menu_autosaves")
            .help("The autosaves kept, newest first: each one's map, your health and armor, how far into the level and "
                  "how long ago (the main menu's Load Autosave row too)."),
        header("Autosaves"),
        row(opt::sv_autosave),
        row(opt::sv_autosave_interval),
        row(opt::vr_autosave_level_start),
        row(opt::vr_autosave_slots),
        row(opt::vr_autosave_list_all),
        header("Only When Safe"),
        row(opt::vr_autosave_safe),
        row(opt::vr_autosave_safe_alerted),
        row(opt::vr_autosave_safe_radius),
        row(opt::vr_autosave_safe_health),
        row(opt::vr_autosave_safe_maxdelay),
        header("When You Die"),
        row(opt::vr_death_menu),
        row(opt::vr_death_menu_delay),
        row(opt::sv_autoload),
    };
}

// Playing on the desktop screen the Height rows do nothing there: the body has its own height (vr_flat_body_height).
constexpr const char* flatHeightWhy =
    "Playing on the desktop screen the body has its own height: Locomotion > Desktop Screen Play > Body "
    "Height (vr_flat_body_height). This Height is the headset's.";

// Options' sections, merged into the pages linked from it (titled "Options - <section>").
[[nodiscard]] za::Vector<Item> pageVrsHeight()
{
    return {
        row(opt::vr_height_calibration).unavailableBecause(flatplay::active() ? flatHeightWhy : nullptr),
        action("Set Height Now", calibrateHeight)
            .help("Stand up straight, look straight ahead and press: your height is taken from the headset."),
        row(opt::vr_world_scale),
        row(opt::vr_floor_offset),
        command("Calibrate Floor", "vr_floorcal")
            .unavailableBecause(flatplay::active() ? flatHeightWhy : nullptr)
            .help("Sets Floor Offset from the real floor: hold a trigger, touch the floor with that controller (its tip, "
                  "ring or side), rub it a moment, let go. A grid then shows the floor: touch it with a hand to check, "
                  "A/X and B/Y move it 0.5 cm, the trigger keeps it, the menu button cancels."),
        open("Seated Play", pageIndex(pageSeated))
            .help("Playing sitting down: the game stands you up, the holsters and pouches where you reach them seated, "
                  "the floor in reach, a crouch toggle."),
    };
}

[[nodiscard]] za::Vector<Item> pageVrsHands()
{
    const char* handHelp =
        "Both hands, mirrored: moves or turns the drawn hands (and what they hold) on your controllers, "
        "so they sit where your real hands are. Show Controller helps; 0 is the shipped calibration.";
    return {
        toggle("Show Controller", "vr_show_controller")
            .help("Draws your real controllers, see-through, where the game tracks them: line the hands up with them "
                  "below. Not saved."),
        row(opt::vr_menu_hands_x).help(handHelp),
        row(opt::vr_menu_hands_y).help(handHelp),
        row(opt::vr_menu_hands_z).help(handHelp),
        row(opt::vr_menu_hands_pitch),
        row(opt::vr_menu_hands_yaw),
        row(opt::vr_menu_hands_roll).help(handHelp),
        action("Reset Hand Offsets", resetHandOffsets)
            .help("Both hands' moves and turns back to the shipped calibration. Each hand's own values: Advanced "
                  "Settings > Weapons > Hand/Gun Calibration."),
    };
}

// Options > Holster Calibration (the author, 2026-10-22: the holsters' rows on a page of their own, Holster Setup
// first, the recommended way; the body shown in front of you, menu::bodyClonePage; 2026-10-23: out of Body and
// Equipment, under Options' Calibration header).
[[nodiscard]] za::Vector<Item> pageVrsHolsters()
{
    const char* holsterHelp =
        "Both holsters of the pair, mirrored: moves them forward, inward (towards your middle) or up "
        "from their shipped place (0), in Quake's units (about 3 cm). Shown on your body while "
        "you choose here.";
    const char* pouchHelp =
        "The ammo pouch at your belly: moves it forward (round the hips), to the right or up from its "
        "shipped place (0), in Quake's units (about 3 cm), as Holster Setup's drag does. Shown on "
        "your body while you choose here. Crouched and seated: their own pages.";
    return {
        action("Holster Setup (drag and drop)", holsterSetupStart)
            .help("Recommended: the game pauses and every holster and pouch shows as a box on your body. Grip one and "
                  "drag it where you want it; grip it with both hands and spread them to make it bigger (or push the "
                  "stick up or down). The belt flashlight too: turn your hand to turn it; resizing it sizes its grab zone, "
                  "not the torch. Symmetry moves the other one of the pair mirrored. Done keeps it, Cancel puts "
                  "everything back. Seated, it sets the seated places. Single player only."),
        row(opt::vr_gear_anchor),
        row(opt::vr_gear_swim_upright),
        row(opt::vr_menu_holster_hip_x).help(holsterHelp),
        row(opt::vr_menu_holster_hip_y).help(holsterHelp),
        row(opt::vr_menu_holster_hip_z).help(holsterHelp),
        row(opt::vr_menu_holster_chest_x).help(holsterHelp),
        row(opt::vr_menu_holster_chest_y).help(holsterHelp),
        row(opt::vr_menu_holster_chest_z).help(holsterHelp),
        row(opt::vr_menu_holster_back_x).help(holsterHelp),
        row(opt::vr_menu_holster_back_y).help(holsterHelp),
        row(opt::vr_menu_holster_back_z).help(holsterHelp),
        row(opt::vr_menu_holster_pouch_x).help(pouchHelp),
        row(opt::vr_menu_holster_pouch_y).help(pouchHelp),
        row(opt::vr_menu_holster_pouch_z).help(pouchHelp),
        open("Seated Holsters", pageIndex(pageSeatedHolsters))
            .help("Playing seated (Height and Hand Calibration > Seated Play): where the holsters and pouches go then, on top of these."),
        action("Reset Holsters", resetHolsters)
            .help("Every pair of holsters and the ammo pouch back to their shipped places. Each pair's own values (its turn and reach too): "
                  "Advanced Settings > Weapons > Hip Holsters, and > Hotspots."),
        row(opt::vr_holster_weapons_draw_shoulder),
    };
}

// Options > Item Collection (the author, 2026-10-22: out of Body and Equipment, under Playing, easier to find; then
// one switch for the clumsy pair of rows): Item Pickup Mode (vr_menu_pickup_mode, a wrapper: vr_carry and
// vr_carry_autocollect as one), and Backpacks Too, which only matters for Auto-Collect. The detailed rows: Advanced
// Settings > Carrying and Throwing > Carrying.
int itemCollectionPageMode = -1; // the mode the page was built for (Backpacks Too dimmed or not)

[[nodiscard]] za::Vector<Item> pageVrsItemCollection()
{
    itemCollectionPageMode = static_cast<int>(vr_menu_pickup_mode.value);
    // (2026-10-18: "Auto-collect works. It shouldn't be the default, but it should be an option in the basic VR
    // settings".)
    // (Backpacks Too: the headset's too, as Auto-Collect is: flat play takes a backpack on E or walking over it.)
    Item backpacks = cycle("Backpacks Too", vr_carry_autocollect, {{1.f, "Off"}, {2.f, "On"}})
                         .vrOnly()
                         .help(
                             "Auto-Collect: a backpack you grip or force-grab is taken at once too, as the boxes are. "
                             "Off: a backpack is carried and put away at a holster.");
    if (itemCollectionPageMode != 1)
    {
        backpacks = backpacks.unavailableBecause(
            "Only for the Auto-Collect pickup mode: a backpack you grip or "
            "force-grab is taken at once too, as the boxes are.");
    }
    return {
        row(opt::vr_menu_pickup_mode).vrOnly(), // (flat play: E takes at once, walking over takes: vr_carry.qc, items.qc)
        backpacks,
    };
}

// Options > Gameplay (the author, 2026-11-06, BACKLOG "Gameplay page before 1.1": every major gameplay decision from
// one simple menu): each row is the switch of a feature whose numbers live on the Advanced Settings pages.
[[nodiscard]] za::Vector<Item> pageVrsGameplay()
{
    return {
        info(gameplaypresets::menuStateLine),
        open("Gameplay Presets", pageIndex(pageGameplayPresets))
            .help("Classic, Light and Unleashed (as shipped) set the gameplay switches at once; My Settings sets yours "
                  "back. Also on Options."),
        header("World"),
        row(opt::vr_geomod),
        header("Enemies"),
        row(opt::vr_agrunt_repl),
        row(opt::vr_enemy_drops),
        row(opt::vr_enemy_held_drops),
        row(opt::vr_enemy_shove),
        row(opt::vr_enemy_melee_arc),
        header("Hands On"),
        row(opt::vr_knockdown),
        row(opt::vr_foegrab_ragdoll),
        row(opt::vr_embed),
        row(opt::vr_embed_hold_strength),
        row(opt::vr_embed_keepblade),
        header("Melee and Parry"),
        row(opt::vr_parry),
        row(opt::vr_bash),
        row(opt::vr_parry_stamina),
        row(opt::vr_stamina_speed),
        row(opt::vr_melee_bloodlust),
        header("Bullet Time"),
        row(opt::vr_bullettime_enabled),
        header("Gore"),
        row(opt::vr_gore),
        header("Maps"),
        row(opt::vr_fresh_map_seeds),
        // (menurows, his words 2026-11-30 item 6: Arena In Any Map is Advanced Settings' (Combat > Survival Arena))
    };
}

// Options > Gameplay Presets (vr_gameplaypresets.cpp; archive/ROUND25.md, "Gameplay preset"; the rows and their taste
// calls: docs/vr-port/GAMEPLAY_PRESET.md): as the Graphics Presets page.
[[nodiscard]] za::Vector<Item> pageGameplayPresets()
{
    return {
        info(gameplaypresets::menuStateLine),
        info(gameplaypresets::menuNoteLine),
        header("Presets"),
        action("Classic", []() { gameplaypresets::menuApply(gameplaypresets::levelClassic); })
            .help("As close to Quake's monsters, combat and movement as the mod allows: Quake's grunts, knights and AI, "
                  "no knockdowns, staggers, shoves, stamina, parry or bullet time, no reloading, Quake's teleporters, no "
                  "crates or physics props. Your hands, grabbing and holsters stay. Some show from the next map.")
            .settingRules(),
        action("Light", []() { gameplaypresets::menuApply(gameplaypresets::levelLight); })
            .help("Quake's monsters and rules, with the vanilla-but-better things kept: seamless teleporters, reloading, "
                  "melee, parry and bash, physics props and crates, ragdolls. No armed grunts, knockdowns, staggers, "
                  "stamina, shoves, stealth AI or bullet time.")
            .settingRules(),
        action("Unleashed (as shipped)", []() { gameplaypresets::menuApply(gameplaypresets::levelUnleashed); })
            .help("The game's defaults: every Quake VR gameplay feature on.")
            .settingRules(),
        header("Your Own"),
        action("My Settings", gameplaypresets::menuRestoreMine)
            .help("Your own gameplay settings back, exactly as they were before you first picked a preset (or as you "
                  "last saved them). Switching between presets never changes them.")
            .settingRules(),
        action("Save as My Settings", gameplaypresets::menuSaveMine)
            .help("Keep the gameplay settings as they are now as My Settings, in place of the ones kept. Press it twice.")
            .settingRules(),
        open("Every Gameplay Switch", pageIndex(pageVrsGameplay))
            .help("The big ones on one page (more on Advanced Settings > Combat): change any after picking a preset; "
                  "the line above then says Custom."),
    };
}

// vrstart's settings pavilion: menu panels in place of its two walls of setting buttons and its Classic Quake button (his
// words 2026-11-30, vrstart_2026-11-30_17-01-41: "the hut containing all the buttons should be completely replaced by a
// series of new world UI panels"). Four panels (hutpanels, his words 2026-12-11: Moving folded into Turning and Looking,
// Body and Hands with Weapons and Play as Immersion, the two panels freed for graphics): each shows the active mode's
// rows alone (worldPanelPage: byMode rows, the headset's own tagged vrOnly), so the same panel suits both.
// North: Moving and Turning (a headset's turning, moving and arm-run rows; a flat screen's mouse, field of view and Run or
// Walk: the forward speed is the headset's alone), Graphics (the presets).
[[nodiscard]] za::Vector<Item> pageStartMoving()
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
        row(opt::vr_comfort_preset).vrOnly(),
        row(opt::vr_movement_mode).vrOnly(),
        row(opt::vr_teleport_enabled).vrOnly(),
        row(opt::cl_alwaysrun),
        row(opt::cl_forwardspeed).vrOnly(), // (his words 2026-12-11: "We don't want to change that for flat screen")
        row(opt::vr_armrun).vrOnly(),
        row(opt::vr_armrun_leniency).vrOnly(),
    };
}

// The graphics presets (Options > Graphics Presets' buttons, vr_gfxpresets.cpp) and the brightness. Standalone is the
// headset's (a standalone headset's look).
[[nodiscard]] za::Vector<Item> pageStartGraphics()
{
    return {
        info(gfxpresets::menuStateLine),
        action("Off (Quake)", []() { gfxpresets::menuApply(0); })
            .help("Quake's own look: flat dynamic lights, no shadows, bumps, ambient occlusion, bloom or tone mapping. "
                  "The least GPU time."),
        action("Low",
               []()
    {
        gfxpresets::menuApply(1);
    }).help("For weaker graphics cards: Quake VR's lighting and look with few shadows. About a third of High's GPU time."),
        action("Medium", []() { gfxpresets::menuApply(2); })
            .help("Most of it at about half High's GPU time, with fewer and smaller shadows."),
        action("High (as shipped)", []() { gfxpresets::menuApply(3); }).help("The game's defaults: everything on."),
        action("Ultra", []() { gfxpresets::menuApply(4); })
            .help("Past the defaults, for fast graphics cards: more shadowed lights, farther, finer."),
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
                  "and falls in busy scenes. Your dynamic resolution limit still applies. Arcane Dimensions and other big maps run at 90 Hz."),
        action("Standalone: Quest 2 / Pro 72 Hz", []() { gfxpresets::menuApplyStandalone(2); })
            .help("Quest Pro and Quest 2 at 72 Hz. Quest 2 is untested. The largest maps may exceed its 6 GB of memory."),
        action("My Settings", gfxpresets::menuRestoreMine)
            .help("Your own graphics settings back, exactly as they were before you first picked a preset."),
        byMode(row(opt::vr_gamma), classic("OPT_GAMMA").help("The desktop screen's brightness."), "Brightness"),
    };
}

// The headset's Reloading choices as his words have them (2026-12-11: "a combo box between off, simple, and immersive";
// the menus' reloadChoices, ordered so): Simple (all holsters) only while it is the setting.
[[nodiscard]] za::Vector<Choice> hutReloadChoices()
{
    za::Vector<Choice> out{{0.f, "Off"}, {2.f, "Simple"}};
    if (static_cast<int>(vr_reload_mode.value) == 1)
    {
        out.pushBack({1.f, "Simple (all holsters)"});
    }
    out.pushBack({3.f, "Immersive"});
    return out;
}

// South: Immersion (the body, HUD and hands; reloading, two-handed aim, swimming: a flat screen has a full body always,
// no wrist gadget for the tips, always swims Quake's way, and reloads or not), Advanced Graphics.
[[nodiscard]] za::Vector<Item> pageStartImmersion()
{
    return {
        row(opt::vr_body_mode).vrOnly(), // (flat play: the full body always, body::mode)
        byMode(row(opt::vr_hud_mode),
               cycle("HUD", vr_flat_visor, {{1.f, "Visor"}, {0.f, "Status Bar"}})
                   .help("Visor: the HUD as a helmet's visor, small panels on the screen's edges. Status Bar: Quake's status "
                         "bar.")),
        byMode(row(opt::vr_crosshair),
               cycle("Crosshair", vr_menu_flat_crosshair, {{0.f, "Visor"}, {1.f, "Classic"}, {2.f, "Off"}})
                   .help("Visor: the visor's crosshair, at the place each gun's shot will hit. Classic: Quake's crosshair "
                         "in the middle of the screen. Off: none.")),
        row(opt::vr_weapon_grip_mode).vrOnly(),
        row(opt::vr_gadget_arm).vrOnly(),
        row(opt::vr_flashlight_side).vrOnly(),
        row(opt::vr_tips).vrOnly(),
        reloadingRow(cycle("Reloading", vr_reload_mode, hutReloadChoices())
                         .help("Guns have magazines. Immersive: the shotgun is loaded a shell at a time from the ammo pouch on "
                               "your belt, the other guns at the hip holsters. Simple: a gun held at a hip holster reloads. "
                               "Off: no reloading.")),
        cycle("Two-Handed Aim", vr_2h_mode, {{0.f, "Off"}, {1.f, "Basic"}, {2.f, "Virtual Stock"}})
            .vrOnly()
            .help("Hold a gun with both hands to steady it. Virtual Stock: a gun brought near your shoulder also aims "
                  "from it, as against a real stock."),
        cycle("Swimming", vr_swim, {{0.f, "Vanilla"}, {1.f, "Immersive"}})
            .vrOnly()
            .help("Immersive: stroke with your arms, as a breaststroke, to swim (the stick is slowed in water). "
                  "Vanilla: the stick swims you where you look, as in Quake."),
        // (gripgrab: his note vrstart_2026-12-20_04-03-08; a flat screen has its own key for it. 13 rows in a headset:
        // as many as the hut's panels hold before the letters of all four get smaller, vr_worldui.cpp viewOf)
        row(opt::vr_forcegrab_button).vrOnly(),
        row(opt::vr_forcegrab_aim).vrOnly(),
        row(opt::vr_forcegrab_leniency).vrOnly(),
    };
}

// The image's size and upscaler, antialiasing, bloom, the light's two sliders (hubnotes, his words 2026-12-20: "people who
// want to play without a flashlight can tweak them also in this area"), the ambient life and the rain; a flat screen's
// DLSS, frame generation and HDR output (the rows as Advanced Settings > Graphics and the Display page have them).
[[nodiscard]] const char*      dlssModeOff(); // (below: the Scaling page's)
[[nodiscard]] za::Vector<Item> pageStartGraphicsAdvanced()
{
    const bool dlssOn = flatDlssOn();
    return {
        byMode(row(opt::vr_render_scale),
               row(opt::vr_flat_render_scale).unavailableBecause(dlssOn ? "Set by DLSS Mode while Upscaling is DLSS." : nullptr)),
        byMode(row(opt::vr_upscale), row(opt::vr_flat_upscale)),
        row(opt::vr_flat_dlss_mode).flatOnly().unavailableBecause(dlssModeOff()),
        row(opt::vr_flat_dlss_fg).flatOnly().unavailableBecause(dlssfg::unavailableReason()),
        cycle("HDR Output", "vr_flat_hdr", {{1.f, "Auto"}, {0.f, "Off"}})
            .flatOnly()
            .help("Auto: on a screen with Windows HDR on, lamps, lava, flashes and explosions shine brighter than the HUD "
                  "and menus, up to the screen's peak. Off: the SDR picture.")
            .unavailableBecause(flathdr::unavailableReason()),
        cycle("Antialiasing", "vid_fsaa", {{0.f, "Off"}, {2.f, "2x"}, {4.f, "4x"}, {8.f, "8x"}})
            .help("Smoother edges: thin lines such as the gaps between planks stop crawling as your head moves.")
            .unavailableBecause(msaaRowsOff()),
        byMode(slider("Bloom", "vr_bloom", 0.f, 1.5f, 0.02f, "%.2f")
                   .extend()
                   .help("A glow around lamps, glowing panels, flashes and explosions (0: off)."),
               row(opt::vr_flat_bloom),
               "Bloom"),
        row(opt::vr_ambient_light),
        row(opt::vr_light_contrast),
        grassRow(),
        cycle("Light Shafts", vr_amb_shafts, {{0.f, "Off"}, {1.f, "Low"}, {2.f, "Medium"}, {3.f, "High"}})
            .help("Visible beams of light in the air under skylights and windows; Medium and High: round torches, "
                  "flames and explosions too.")
            .unavailableBecause(ambshafts::allowed() ? nullptr : "Not on the Quest: they cost its graphics too much."),
        rainRow(),
        lightningRow(),
    };
}

// (Its Game Style panel went, his words 2026-12-01, words_1201t 16: "those options are handled by the run setup menu
// anyway".)

// The calibration room's two panels (calibpanels, his VR note 2026-12-04: "replace the panel on the right with the
// options that are mentioned in the text [...] quick access to the height setup, the hand calibration and so on [...]
// on the left hand side [...] another panel that has other useful calibration options"; make_vrcalibration_map.py).
// Right (east wall): each calibration the old board named, started as the menus start it (vr_setup.cpp vr_calroom).
[[nodiscard]] za::Vector<Item> pageCalRoomActions()
{
    return {
        command("Whole Calibration Again", "vr_calroom setup")
            .help("The room's calibration from the start, as on your first visit: the floor, then your body in a few "
                  "poses (seated: your height first). The words in front of you guide you."),
        command("Height Setup", "vr_calroom height")
            .help("Stand up straight and look ahead: after a countdown, held still, your eyes' height is taken. Seated "
                  "(Position, on the left panel): your seated height."),
        command("Floor Calibration", "vr_calroom floor")
            .help("Hold a trigger, touch the floor with that controller, rub it a moment, let go: Floor Offset is set from "
                  "the real floor. A grid then shows it: the trigger keeps it, the menu button cancels."),
        command("Body Calibration", "vr_calroom body")
            .help("Measures your shoulders and arms from a few poses: follow the figure in front of you. Its page opens "
                  "with the result to Apply."),
        command("Hand/Gun Calibration", "vr_calroom hands")
            .help("Opens the menu at Hand/Gun Calibration: the drawn hands moved and turned on your controllers, each "
                  "hand its own. Close the menu to come back."),
        command("Holster Setup", "vr_calroom holsters")
            .help("Every holster and pouch as a box on your body: grip one and drag it where you want it. Done keeps "
                  "them, Cancel puts them back."),
    };
}

// Left (west wall): the calibration's own values worth trying while standing here, applied at once: standing or seated,
// the height and floor, the handedness, the arms' and shoulders' tweaks over Body Calibration's (seen on the figure
// and your own arms), the hands on the controllers (Show Controller to line them up).
[[nodiscard]] za::Vector<Item> pageCalRoomSettings()
{
    const char* handHelp =
        "Both hands, mirrored: moves or turns the drawn hands (and what they hold) on your controllers, "
        "so they sit where your real hands are. Show Controller helps; 0 is the shipped calibration.";
    return {
        row(opt::vr_bodycal_seated),
        row(opt::vr_height_calibration),
        row(opt::vr_floor_offset),
        row(opt::vr_handedness),
        header("Arms and Shoulders"),
        row(opt::vr_body_tweak_upper_arm),
        row(opt::vr_body_tweak_forearm),
        row(opt::vr_body_tweak_shoulders_out),
        row(opt::vr_body_tweak_shoulders_up),
        row(opt::vr_body_tweak_shoulders_back),
        header("Hands"),
        row(opt::vr_show_controller),
        row(opt::vr_menu_hands_x).help(handHelp),
        row(opt::vr_menu_hands_y).help(handHelp),
        row(opt::vr_menu_hands_z).help(handHelp),
        row(opt::vr_menu_hands_pitch),
        row(opt::vr_menu_hands_yaw),
        row(opt::vr_menu_hands_roll).help(handHelp),
        action("Reset Hand Offsets", resetHandOffsets).help("Both hands' moves and turns back to the shipped calibration."),
    };
}

// (The author's note e1m1_2026-10-07_22-40-30: its basics here, after the holsters; the rest of it, its turn, its reach
// and the counter's place, on Advanced Settings > Weapons > Reloading.)
[[nodiscard]] za::Vector<Item> pageVrsAmmoPouch()
{
    return {
        slider("Ammo Pouch Forward", vr_ammo_pouch_x, -10.f, 10.f, 0.25f, "%+.2f")
            .extend(-40.f, 40.f)
            .help("Immersive reloading's pouch on the front of your belt, where you take rounds and magazines: forward "
                  "(negative: back, round the hips), in Quake's units (about 3 cm). With the body drawn, 0 is on the belly."),
        slider("Ammo Pouch Right", vr_ammo_pouch_y, -10.f, 10.f, 0.25f, "%+.2f")
            .extend(-40.f, 40.f)
            .help("The ammo pouch to your right (negative: left), in Quake's units (about 3 cm)."),
        slider("Ammo Pouch Up", vr_ammo_pouch_z, -10.f, 10.f, 0.25f, "%+.2f")
            .extend(-40.f, 40.f)
            .help("The ammo pouch up (negative: down) from the hip holsters' height, in Quake's units (about 3 cm)."),
        slider("Ammo Pouch Size", vr_ammo_pouch_scale, 0.2f, 3.f, 0.05f, "%.2fx")
            .extend(0.05f, 10.f)
            .help("How big the ammo pouch is drawn (how near a hand must come to reach into it: Advanced Settings > "
                  "Weapons > Reloading > Reach)."),
        toggle("Ammo Counter", vr_ammo_pouch_counter)
            .help("A small screen on the ammo pouch: how many of what it gives (shells, nails, cells) you have left."),
        // (The wobble's rows: Advanced Settings > Weapons > Reloading > Ammo Pouch Wobble; the author, 2026-10-22: "too
        // fine-grained" for here.)
        row(opt::vr_ammo_pouch_shells_max),
        row(opt::vr_ammo_pouch_mags_max),
    };
}

// Reset Body and Equipment: the shoulders, the torso, the belt, the torch on it, every holster and the ammo pouch's
// place back to as shipped (not Height nor Body Calibration's measurements).
void resetBodyEquipment()
{
    resetHolsters();
    for (cvar_t* var :
         {&vr_body_tweak_shoulders_back,
          &vr_body_tweak_shoulders_out,
          &vr_body_tweak_shoulders_up,
          &vr_body_torso_back,
          &vr_body_belt_up,
          &vr_lighter_side,
          &vr_lighter_forward,
          &vr_lighter_armor_forward,
          &vr_lighter_up,
          &vr_lighter_out,
          &vr_lighter_tilt,
          &vr_lighter_yaw,
          &vr_lighter_roll,
          &vr_lighter_grab_range,
          &vr_flashlight_forward,
          &vr_flashlight_armor_forward,
          &vr_flashlight_out,
          &vr_flashlight_up,
          &vr_flashlight_tilt,
          &vr_flashlight_yaw,
          &vr_flashlight_roll,
          &vr_ammo_pouch_x,
          &vr_ammo_pouch_armor_x,
          &vr_ammo_pouch_y,
          &vr_ammo_pouch_z,
          &vr_body_leg_fit,
          &vr_body_gear_fit})
    {
        Cvar_SetQuick(var, var->default_string);
    }
}

// Options > Body and Equipment (archive/ROUND22.md, "Body and Equipment"; players: the flashlight too far back, the
// ammo belt too low, the legs broken by a change of height): the body's fit and the places of what you wear, on one
// page, the body shown in front of you while it is open (menu::bodyClonePage). The ammo pouch's own rows (its page
// before) are here as a part; the holsters' are on Options > Holster Calibration (linked from here before 2026-10-23).
[[nodiscard]] za::Vector<Item> pageVrsBodyEquipment()
{
    const char*      cm = "%+.2f m";
    za::Vector<Item> out{
        header("Fit"),
        slider("Height", vr_height_calibration, 1.f, 2.2f, 0.01f, "%.2f m")
            .extend(0.5f, 3.f)
            .help("Your eyes' height standing (Height and Hand Calibration > Set Height Now measures it). The body is "
                  "sized to it; with Legs Fit Your Height the legs still reach the floor if it is off.")
            .unavailableBecause(flatplay::active() ? flatHeightWhy : nullptr),
        row(opt::vr_body_leg_fit),
        row(opt::vr_body_gear_fit),
        open("Body Calibration", pageIndex(pageBodyCalibration))
            .help("Measures your arms and shoulders (and your height) from a few poses."),
        header("Shoulders and Torso"),
        slider("Shoulders Back", vr_body_tweak_shoulders_back, -0.1f, 0.1f, 0.005f, cm)
            .extend(-0.3f, 0.3f)
            .help("The shoulders further back (negative: forward), on top of Body Calibration's."),
        slider("Shoulders Out", vr_body_tweak_shoulders_out, -0.1f, 0.1f, 0.005f, cm)
            .extend(-0.3f, 0.3f)
            .help("The shoulders further out to the sides (negative: in)."),
        slider("Shoulders Up", vr_body_tweak_shoulders_up, -0.1f, 0.1f, 0.005f, cm)
            .extend(-0.3f, 0.3f)
            .help("The shoulders higher (negative: lower)."),
        slider("Torso Back", vr_body_torso_back, -0.1f, 0.25f, 0.01f, "%.2f m")
            .extend(-0.5f, 0.5f)
            .help("How far the torso sits behind your neck (negative: in front): further back, looking down shows more "
                  "of the chest and belt; the chest's gear moves with it."),
        header("Belt"),
        slider("Belt Height", vr_body_belt_up, -0.15f, 0.15f, 0.01f, cm)
            .extend(-0.4f, 0.4f)
            .help("Everything on the belt higher (negative: lower): the hip holsters, the ammo pouch, the grenade pouch "
                  "and the flashlight."),
        slider("Flashlight Forward", vr_flashlight_forward, -0.1f, 0.15f, 0.005f, cm)
            .extend(-0.3f, 0.3f)
            .help("The flashlight on the belt further forward (negative: back), out of the belt's front."),
        slider("Flashlight Out", vr_flashlight_out, -0.15f, 0.15f, 0.005f, cm)
            .extend(-0.3f, 0.3f)
            .help("The flashlight further out towards its side (negative: in, towards the buckle)."),
        slider("Flashlight Up", vr_flashlight_up, 0.f, 0.5f, 0.01f, cm)
            .extend(-0.3f, 0.8f)
            .help("The flashlight's clip higher on the body (from the pelvis)."),
    };
    for (Item& it : pageVrsAmmoPouch())
    {
        out.pushBack(it);
    }
    out.pushBack(action("Reset Body and Equipment", resetBodyEquipment)
                     .help("The shoulders, torso, belt, flashlight, holsters (Options > Holster Calibration's) and "
                           "ammo pouch back to as shipped (not Height nor Body Calibration's measurements)."));
    return out;
}

[[nodiscard]] za::Vector<Item> pageVrsControls()
{
    return {cycle("Menu Button", vr_menu_button, menuButtonChoices()).help(menuButtonHelp),
            row(opt::vr_stick_up),      // (vrkick2: nothing by default, or the kick; also on Locomotion's long page)
            row(opt::vr_crouch_button), // (crouchtut: the stick pulled down by default; also on Locomotion's)
            action("Controller Bindings", []() { VR_BindSetup_Open(); }) // (its Back returns here: VR_ScreenOpened)
                .help("Your controllers drawn with each button labelled by its binding: drag a label onto another to swap "
                      "them, click one to pick its action from a list; Reset to Defaults for the shipped ones. Also in "
                      "Options.")};
}

[[nodiscard]] za::Vector<Item> pageVrsLocomotion()
{
    return {
        row(opt::vr_menu_move_towards),
        runWalkRow(),
        row(opt::vr_sprint_toggle).bothModes(), // (also the flat +speed key's toggle: VR_SpeedButton, cl_input.c)
        row(opt::vr_move_doubletap),
        row(opt::vr_deadzone),
        slider("Stick Response Curve", vr_move_curve, 1.f, 3.f, 0.1f, "%.1f")
            .help("How the moving stick's push becomes speed. 1: straight. Higher: more of the travel for slow, careful "
                  "walking, the top speed still at a full push."),
        toggle("Walk Into Run", vr_move_autorun)
            .help("Walking, pushing the moving stick all the way eases you into a run; a smaller push walks."),
        row(opt::vr_armrun),
        row(opt::vr_armrun_leniency), // (the basics: armsprint3, his note vrtesthall_2026-12-03_00-50-25)
        row(opt::vr_stick_swap),
        row(opt::vr_button_swap),
        cycle("Swimming", vr_swim, {{1.f, "Immersive"}, {0.f, "Vanilla"}})
            .help("Immersive: in water the stick slows and strokes of your hands move you. Vanilla: the stick swims as in "
                  "Quake."),
        toggle("Jump Out of Water", "vr_water_jump")
            .bothModes() // (the author: here too, as on Movement > Swimming)
            .help("On (Quake's): swimming against an edge with room above it lifts you out. Off: you climb out with your "
                  "hands, grabbing the edge."),
    };
}

[[nodiscard]] za::Vector<Item> pageVrsComfort()
{
    return {
        open("Blood Feedback", pageIndex(pageBloodFeedback))
            .help("Independent peripheral feedback for hits and low health, with timing, strength and directional controls."),
        row(opt::vr_comfort_vignette),
        row(opt::vr_comfort_vignette_strength),
        row(opt::vr_comfort_teleport_fade).bothModes(),
        row(opt::vr_lightstyle_comfort).bothModes(),
        cycle("Death View", vr_death_view, {{0.f, "Off"}, {1.f, "Third Person"}, {2.f, "Immersive"}})
            .bothModes()
            .help("When you die (not gibbed) your body falls as a ragdoll, thrown by the blow that killed you. Off: no "
                  "body, as in Quake. Third Person: your view stays where your eyes were, your body there to look at. "
                  "Immersive: your view goes into your body's head and follows it as it falls (its place smoothed, its "
                  "turns only sideways, never pitch or roll; the hands hidden; Third Person while a menu is open). Back "
                  "to normal when you respawn. Its fine tuning: Advanced Settings > Body, Death View."),
    };
}

[[nodiscard]] za::Vector<Item> pageVrsTeleport()
{
    return {
        cycle("Teleport", vr_teleport_enabled, {{0.f, "Off"}, {1.f, "Bound Button"}, {2.f, "Smooth + Teleport"}})
            .help("Jump to the spot you point at: the gentlest way to get around. Bound Button: hold a button you bind "
                  "to +teleport and aim with the off hand. Smooth + Teleport: walk with the moving stick as usual, and "
                  "push the turning stick forward to aim with that hand; let it go back to the middle to land there, "
                  "pull it back to cancel. Its left and right still turn. You teleport only from the ground, and arrive "
                  "standing still."),
        row(opt::vr_teleport_range),
    };
}

// Built with snap turning (Snap Angle shown) or smooth (Turn Speed shown): built again when that changes (items()).
[[nodiscard]] za::Vector<Item> pageVrsTurning()
{
    const bool off  = vr_enable_joystick_turn.value == 0.f;
    const bool snap = !off && vr_snap_turn.value > 0.f;
    mainPageSnap    = off ? 2 : snap ? 1 : 0;
    za::Vector<Item> list{
        row(opt::vr_menu_turning),
    };
    if (off)
    {
        return list;
    }
    if (snap)
    {
        list.pushBack(cycle("Snap Angle", vr_snap_turn, {{30.f, "30"}, {45.f, "45"}, {90.f, "90"}})
                          .help("How far each snap turns you, in degrees."));
    }
    else
    {
        list.pushBack(
            slider("Turn Speed", vr_turn_speed, 1.f, 8.f, 0.25f, "%.2f").extend().help("How fast smooth turning turns you."));
    }
    return list;
}

[[nodiscard]] za::Vector<Item> pageVrsFlashlight()
{
    return {
        row(opt::vr_flashlight),
        cycle("Belt Lighter", vr_lighter, {{0.f, "Off"}, {1.f, "On"}}),
        open("Lighter Settings", pageIndex(pageLighter)),
        row(opt::vr_flashlight_side),
    };
}

[[nodiscard]] za::Vector<Item> pageVrsLighting()
{
    return {
        slider("Ambient Light", "vr_ambient_light", 0.f, 0.4f, 0.01f, "%.2f")
            .extend()
            .help("Light in the places no lamp reaches: raise it if the levels are too dark to see without the "
                  "flashlight (0: none)."),
        slider("Light Contrast", "vr_light_contrast", 1.f, 2.5f, 0.02f, "%.2f")
            .extend()
            .help("Darker shadows with lamps as bright: higher is moodier (1: Quake's)."),
        // (grassmenu, his words 2026-12-04: "Remove the separate 'Quake renderer' subsection and move 'dynamic lights'
        // under the 'lighting' subsection": Quake's own renderer's choice, both modes; its niche ones are Advanced
        // Settings > Graphics' Quake Renderer section, menurows item 1)
        classic("OPT_DLIGHTS").bothModes().help("Light from rockets, explosions and muzzle flashes on the walls."),
    };
}

[[nodiscard]] za::Vector<Item> pageVrsWeapons()
{
    return {
        // (optfix: Weapon Grip, Grip Grace, Two-Handed and Shoot Yourself are the headset's: flat hands always hold,
        // flat play's two-handed holds follow its own stances (vr_twohand.cpp), and flat players never shoot themselves)
        row(opt::vr_weapon_grip_mode).vrOnly(),
        row(opt::vr_weapon_load_grace).vrOnly(),
        cycle("Two-Handed", vr_2h_mode, {{0.f, "Off"}, {1.f, "Basic"}, {2.f, "Virtual Stock"}})
            .vrOnly()
            .help("Hold a gun with both hands to steady it. Virtual Stock: a gun brought near your shoulder also aims "
                  "from it, as against a real stock. (On the desktop screen two-handed holds follow flat play's own "
                  "stances.)"),
        reloadingRow(cycle("Reloading Mode", vr_reload_mode, reloadChoices())
                         .help("Guns have magazines. Immersive: the shotgun is loaded a shell at a time from the ammo pouch on "
                               "your belt, the other guns at the hip holsters. Simple: a gun held at a hip holster reloads. "
                               "Disabled: no reloading.")),
        row(opt::vr_selfshot).vrOnly(), // (its damage: Advanced Settings > Combat > Damage and Knockback)
    };
}

[[nodiscard]] za::Vector<Item> pageVrsBulletTime()
{
    return {
        byMode(cycle("Activation", vr_menu_bullettime, bulletTimeChoices())
                   .help("What starts and stops bullet time (the world slowed while the gadget's TIME meter lasts). "
                         "Wrist Gadget: tap its screen hard with your other hand (or the butt of its gun). A thumbstick "
                         "press: that press does only this (never its bound key), and the screen tap does nothing. For any "
                         "other button, bind Bullet Time in Controller Bindings: it works beside these. More: "
                         "Advanced Settings > Combat > Bullet Time."),
               keyRow("Activation", vr_flat_key_bullettime)
                   .help("The key that starts and stops bullet time on the desktop screen (the world slowed while the TIME "
                         "meter lasts). Enter, then press the key. More: Advanced Settings > Combat > Bullet Time.")),
        row(opt::vr_bullettime_meter_mode),
        row(opt::vr_bullettime_tap_gesture).vrOnly(),
        row(opt::vr_bullettime_tap_blow_quiet).vrOnly(),
    };
}

[[nodiscard]] za::Vector<Item> pageVrsBody()
{
    return {
        row(opt::vr_body_mode).vrOnly(),  // (flat play: the full body always, body::mode)
        row(opt::vr_gadget_arm).vrOnly(), // (the gadget is never drawn without a headset: gadget::active)
        cycle("Leaning Detection", vr_lean_detect, {{1.f, "On"}, {0.f, "Off"}})
            .help("On: leaning over (your head lower and tilted, your hands by your hips) leaves your feet where they "
                  "stand. Off: the body always slides back under your head. How readily: Advanced Settings > Movement "
                  "> Locomotion."),
        command("Reset Position", "vr_recenter")
            .vrOnly()
            .help("Puts your body back under your head, and facing where you look, if it was left behind (after "
                  "leaning over something, or walking into a wall)."),
    };
}

[[nodiscard]] za::Vector<Item> pageVrsHaptics()
{
    return {
        // (optfix: the game's haptic events go to a gamepad too on the flat screen, scaled by this: vr_haptics.cpp)
        row(opt::vr_haptics_strength).bothModes(),
    };
}

// Visor Panel Size (menuopts, his words 2026-12-05: "Make "visor panel size" greyed out unless the visor HUD is
// selected"): dimmed while the HUD is the status bar (vr_flat_visor 0), on HUD, Haptics and Sound (which 0) and on
// Visor HUD Look (1). Each page is built again when the HUD changes (items(): visorRowsBuilt).
int visorRowsBuilt[2] = {-1, -1}; // seat-shared: the built pages are; vr_flat_visor on (1) or off (0) as each was built (-1 not yet)

[[nodiscard]] Item visorScaleRow(const int which)
{
    visorRowsBuilt[which] = vr_flat_visor.value != 0.f ? 1 : 0;
    return row(opt::vr_flat_visor_scale)
        .unavailableBecause(
            visorRowsBuilt[which] != 0 ? nullptr : "Only with the visor HUD (HUD: Visor): the size of its panels.");
}

[[nodiscard]] za::Vector<Item> pageVrsHud()
{
    return {
        // (optfix: one HUD row and one Crosshair row, the active mode's: the headset's wrist gadget or status bar, its dot
        // or laser; the desktop screen's visor or status bar, its visor, classic or no crosshair)
        byMode(row(opt::vr_hud_mode),
               cycle("HUD", vr_flat_visor, {{1.f, "Visor"}, {0.f, "Status Bar"}})
                   .help("Visor: the HUD as a helmet's visor, small panels on the screen's edges. Status Bar: Quake's status "
                         "bar (its layout, alpha and detail below). More: Advanced Settings > Movement > Locomotion > Desktop "
                         "Screen Play.")),
        byMode(row(opt::vr_crosshair),
               cycle("Crosshair", vr_menu_flat_crosshair, {{0.f, "Visor"}, {1.f, "Classic"}, {2.f, "Off"}})
                   .help("Visor: the visor's crosshair, at the place each gun's shot will hit. Classic: Quake's crosshair "
                         "in the middle of the screen. Off: none.")),
        visorScaleRow(0).flatOnly(), // (visorsize: also on Visor HUD Look, by the visor's other rows)
        // (menuopts, his words 2026-12-05: Player Markers and Players Behind Walls "into a single combobox (off/dimmed
        // markers/edge arrow)": vr_menu_coop_markers, a wrapper over vr_coop_markers and vr_coop_markers_hidden:
        // vr_menu.cpp syncGrassWrapper, onWrapperSet)
        cycle("Player Markers", vr_menu_coop_markers, {{0.f, "Off"}, {1.f, "Dimmed Markers"}, {2.f, "Edge Arrow"}})
            .help("Co-op (splitscreen or online; never deathmatch): each other player's name and distance in his colour "
                  "over him, and an arrow at the edge of your view toward a player out of view. A player in front of you "
                  "but behind a wall: Dimmed Markers, his marker dimmed where he is; Edge Arrow, an arrow at the edge "
                  "as for a player out of view. Off: none."),
        row(opt::vr_coop_markers_vr_size).vrOnly(),
        row(opt::vr_coop_markers_icons),
        playerColourRow(), // (splitmenu2, his item 4: also here, by the markers it colours; the Colours page's; colorrow)
        row(opt::vr_player_clothes_colour), // (clothhue: by the colour it dyes them)
        open("Doom on the Wrist Gadget", pageIndex(pageDoom))
            .help("Play Doom on the gadget's screen while you play Quake: touch it with your fingertip."),
    };
}

// Desk Player Audio Output's choices (mixedseats phase 4, vr_deskaudio.hpp): Default (system), then each output device
// (read as the page is built); the row's wrapper set to vr_coop_flatseat_audio's place in the list.
[[nodiscard]] za::Vector<Choice> deskAudioChoices()
{
    qvr::deskaudio::refreshDevices();
    za::Vector<Choice> out;
    for (int i = 0; i < qvr::deskaudio::deviceCount(); i++)
    {
        out.pushBack({static_cast<float>(i), qvr::deskaudio::deviceLabel(i)});
    }
    Cvar_SetValueQuick(&vr_menu_desk_audio, static_cast<float>(qvr::deskaudio::deviceChosen()));
    return out;
}

[[nodiscard]] za::Vector<Item> pageVrsSound()
{
    return {
        row(opt::volume),
        row(opt::bgmvolume),
        row(opt::snd_muteonfocusloss).flatOnly(), // (in the headset the sound is never held: in_sdl.c)
        row(opt::vr_snd_spatial), // (three ways: "In VR" does nothing on the desktop; "Always" is the flat-screen one)
        // (Voice Chat: on Options itself, under this page's row: menunav4, his item 14.)
        // (mixedseats phase 4: the flat-screen player beside the headset; his own Options show them too)
        cycle("Desk Player Audio Output", vr_menu_desk_audio, deskAudioChoices())
            .bothModes()
            .help("vr_coop_flatseat_audio: with a flat-screen player at the desk (Local Co-op: Flat-Screen Player), where "
                  "his sound plays. Default (system): the output the game already plays to (the headset's): his side's "
                  "sounds mixed in with yours at Desk Player Volume. Another device (speakers, headphones at the desk): his "
                  "own mix, heard from his view alone. Devices plugged in later show when the menu opens again."),
        slider("Desk Player Volume", vr_coop_flatseat_audio_level, 0.f, 1.f, 0.05f, "%.2f")
            .bothModes()
            .help("vr_coop_flatseat_audio_level: sharing one output, how loud the flat-screen player's side is (1: as "
                  "loud as yours; 0: not heard). A sound you both hear is never doubled."),
    };
}

[[nodiscard]] za::Vector<Item> pageVrsDisplay()
{
    return {
        // (optfix: one Gamma and one Contrast row, the active mode's: the headset's, or the desktop screen's (Ironwail's
        // Brightness and Contrast, as plain sliders: dragged with the mouse))
        byMode(slider("Gamma", "vr_gamma", 0.5f, 1.5f, 0.02f, "%.2f")
                   .extend()
                   .help("The headset's brightness: lower is brighter (1: neutral)."),
               slider("Gamma", "gamma", 0.5f, 1.f, 0.05f, "%.2f")
                   .help("The desktop screen's brightness: lower is brighter (1: neutral).")),
        byMode(slider("Contrast", "vr_contrast", 0.5f, 2.f, 0.02f, "%.2f").extend().help("The headset's contrast (1: neutral)."),
               slider("Contrast", "contrast", 1.f, 2.f, 0.1f, "%.1f").help("The desktop screen's contrast (1: neutral).")),
    };
}

const char* msaaRowsOff()
{
    return temporal::msaaOffReason(vrActive());
}

bool flatDlssOn()
{
    // (DLSS takes TAA's place: vr_temporal.cpp; the cheap checks: a row's look never starts NGX)
    return !vrActive() && flatplay::flagGiven() && dlss::chosen(false);
}

const char* flatTaaOff()
{
    if (!temporal::flatViewsCollect())
    {
        return "Temporal antialiasing is off for the desktop player sharing a game with a headset.";
    }
    return flatDlssOn() ? "Off while Upscaling is DLSS: DLSS does the antialiasing in TAA's place." : nullptr;
}

int aaRowsState()
{
    return (msaaRowsOff() ? 1 : 0) | (flatDlssOn() ? 2 : 0) | (dlss::picked() ? 4 : 0) | (dlssfg::wanted() ? 8 : 0) |
           (temporal::flatViewsCollect() ? 0 : 16);
}

// DLSS Mode's row (menupause, his words 2026-12-03: "I would also like the DLSS mode entry to be grayed out unless DLSS
// is selected as the upscaling mode"): why DLSS can't run here, or else dimmed while Upscaling is another.
[[nodiscard]] const char* dlssModeOff()
{
    if (const char* why = dlss::unavailableReason())
    {
        return why;
    }
    return dlss::picked() ? nullptr
                          : "Only with Upscaling: DLSS (the quality DLSS renders at, from DLAA to Ultra Performance).";
}

[[nodiscard]] za::Vector<Item> pageVrsScaling()
{
    const bool dlssOn = flatDlssOn();
    return {
        byMode(row(opt::vr_render_scale), // (flatscale: the window's own scale and upscaler)
               row(opt::vr_flat_render_scale).unavailableBecause(dlssOn ? "Set by DLSS Mode while Upscaling is DLSS." : nullptr)),
        row(opt::vr_dynres),
        row(opt::vr_dynres_target).advanced(),
        row(opt::vr_dynres_min),
        row(opt::vr_dynres_min_fight).advanced(),
        row(opt::vr_dynres_min_hub).advanced().standaloneOnly(), // (questdefaults: the Quest's per-map values)
        row(opt::vr_render_scale_ad_max).advanced().standaloneOnly(),
        dynresMaxSlider().advanced(),
        byMode(row(opt::vr_upscale), row(opt::vr_flat_upscale)),
        byMode(row(opt::vr_upscale_sharpness), row(opt::vr_flat_upscale_sharpness)), // (dlsssharpen: on DLSS's output too)
        row(opt::vr_flat_dlss_mode).flatOnly().unavailableBecause(dlssModeOff()),    // (TEMPORAL.md 9a.7)
        row(opt::vr_flat_dlss_fg).flatOnly().unavailableBecause(dlssfg::unavailableReason()), // (TEMPORAL.md 9b)
        row(opt::vr_foveated)
            .unavailableBecause(VR_Android() ? "NVIDIA graphics cards only: on the Quest, Quest Foveation." : nullptr),
        row(opt::vr_foveated_gaze).advanced(),
        info(foveated::gazeStatus).advanced().vrOnly(), // (the headset's foveation centre)
        // (qfov: the runtime's fixed foveation, the eyes drawn straight into its images; the PC's runtimes have none)
        // (menurows, item 2: the Quest standalone rows, hidden on a PC (PCVR and the flat screen): standaloneOnly())
        row(opt::vr_xr_foveation).standaloneOnly(),
        row(opt::vr_xr_foveation_dynamic).advanced().standaloneOnly(),
        row(opt::vr_xr_foveation_offset).advanced().standaloneOnly(),
        row(opt::vr_xr_spacewarp).standaloneOnly(),
        row(opt::vr_spacewarp_budget).advanced().standaloneOnly(),
        row(opt::vr_fov_reduce).vrOnly(), // (it narrows the headset's eye images)
    };
}

[[nodiscard]] za::Vector<Item> pageVrsGraphics()
{
    const char* const taaOff = flatTaaOff();
    return {
        toggle("Retro Textures", vr_retro)
            .help("Detailed textures drawn in Quake's chunky, pixelated look, crisp as you move your head."),
        toggle("Retro Lighting", "vr_retrolight")
            .help("Quake's coarse, banded light and blocky shadows, fixed to the walls. Goes with Retro Textures."),
        cycle("Antialiasing", "vid_fsaa", {{0.f, "Off"}, {2.f, "2x"}, {4.f, "4x"}, {8.f, "8x"}})
            .help("Smoother edges: thin lines such as the gaps between planks stop crawling and breaking into dashes "
                  "as your head moves. 4x (as shipped) does most of it; 8x takes nearly twice 4x's GPU time for little more.")
            .unavailableBecause(msaaRowsOff()),
        byMode(row(opt::vr_taa), row(opt::vr_flat_taa).unavailableBecause(taaOff), "Temporal Antialiasing (TAA)"),
        row(opt::vr_taa_sharpen)
            .bothModes() // (flat TAA reads it too: vr_temporal.cpp)
            .unavailableBecause(vrActive() ? nullptr : taaOff),
        row(opt::gl_texture_anisotropy),
        byMode(slider("Bloom", "vr_bloom", 0.f, 1.5f, 0.02f, "%.2f")
                   .extend()
                   .help("A glow around lamps, glowing panels, flashes and explosions (0: off)."),
               row(opt::vr_flat_bloom),
               "Bloom"),
        byMode(cycle("Tone Mapping", vr_tonemap, {{0.f, "Off"}, {1.f, "On (64-bit)"}, {2.f, "On"}})
                   .help("Bright lights, lava and explosions keep their colour and detail instead of turning flat yellow "
                         "and white. On (64-bit): a finer float scene, slower, the same picture."),
               cycle("Tone Mapping", vr_flat_tonemap, {{0.f, "Off"}, {1.f, "On"}})
                   .help("Bright lights, lava and explosions keep their colour and detail instead of turning flat yellow "
                         "and white (the window's scene in floats). Off: a little faster on a weak graphics card.")),
        toggle("Bump Mapping", "vr_normalmaps")
            .help("Walls and floors get bumps and grooves that catch the light. From the next map."),
        row(opt::vr_pbr),
        row(opt::vr_pbr_strength),
        toggle("Parallax Mapping", "vr_parallax")
            .help("Walls and floors look carved: their dark parts sink in as you move your head (needs Bump Mapping)."),
        // (ambient life effects, his request 2026-12-05: one row each, Off / Low / Medium / High; the grass's rows
        // first, menuopts, his words 2026-12-05: "Move the grass-related settings in "display and graphics" under the
        // "ambient" subsection")
        header("Ambient"),
        grassRow(),
        // (grassshade2, his words 2026-12-05: "Dynamic grass shadow toggle should go in the normal graphics settings";
        // its radius, blades and lights cap: Debug > Tunables > Grass)
        cycle("Grass Shadows", vr_grass_shadows, {{0.f, "Off"}, {1.f, "Flashlight"}, {2.f, "All Lights"}})
            .help("The grass near a light casts its shadow onto the floor, other blades and monsters. Flashlight: your "
                  "flashlight's only. All Lights (experimental): rockets, explosions and every other light that casts "
                  "shadows too, the few nearest you. Costs GPU: an extra pass of the grass for each light."),
        mossRow(),
        // (drillburn s3, his words 2026-12-12: "Please make all these things tweakable")
        row(opt::vr_burnfx_glow),
        row(opt::vr_burnfx_smoke),
        row(opt::vr_burnfx_smoke_size),
        ambfxRow(0), // embers, steam, drips (ambfx: vr_amb_fx.cpp)
        ambfxRow(1),
        ambfxRow(2),
        cycle("Light Shafts", vr_amb_shafts, {{0.f, "Off"}, {1.f, "Low"}, {2.f, "Medium"}, {3.f, "High"}})
            .help("Visible beams of light in the air under skylights and windows. Medium: also glows round torches and "
                  "flames, cones under spot lights and a haze over lava; High: also round shots and explosions, and "
                  "farther off. More: Debug > Tunables > Graphics > Ambient.")
            // (questdefaults, his call 2026-12-07: "Disable light shaft on quest"; ambshafts::allowed)
            .unavailableBecause(ambshafts::allowed() ? nullptr : "Not on the Quest: they cost its graphics too much."),
        cycle("Dust Motes", vr_amb_motes, {{0.f, "Off"}, {1.f, "Low"}, {2.f, "Medium"}, {3.f, "High"}})
            .help("Tiny specks of dust drifting in the light (the shafts, your torch's beam, round lamps), grey ash near "
                  "fire and lava and after explosions. Low, Medium, High: more of them. Off on the Quest as shipped."),
        rainRow(),
        lightningRow(),
        // (ambwebs: their details in Debug > Tunables > Graphics > Ambient)
        cycle("Cobwebs", vr_amb_webs, {{0.f, "Off"}, {1.f, "Low"}, {2.f, "Medium"}, {3.f, "High"}})
            .help("Faint cobwebs in dark corners, door frames and between close beams on old stone and wood; they "
                  "catch your torch's light, tear when you, a monster or a shot goes through and burn in fire. Low: "
                  "fewer, simpler; High: more, smoother. Low on the Quest as shipped."),
        cycle("Flies", vr_amb_flies, {{0.f, "Off"}, {1.f, "Low"}, {2.f, "Medium"}, {3.f, "High"}})
            .help("A small swarm of flies buzzing round corpses and gibs a while after they come to rest; they "
                  "scatter when something moves near and settle again. Low: 4 swarms at most; Medium 8; High 16."),
        row(opt::vr_flat_model_fov).flatOnly().advanced(),
    };
}

// Grass (grassmenu, his words 2026-12-04): one row, "a combobox between Off, Low, Medium, High" (vr_menu_grass, a
// wrapper over vr_grass and vr_grass_quality: vr_menu.cpp syncGrassWrapper, onWrapperSet). Its wind, interaction,
// density, distance and height are Advanced Settings > Graphics' Grass section (grassDetailRows).
[[nodiscard]] Item grassRow()
{
    return cycle("Grass", vr_menu_grass, {{0.f, "Off"}, {1.f, "Low"}, {2.f, "Medium"}, {3.f, "High"}})
        .help(
            "3D grass blades on mossy and grassy floors (kelp under water) that bend round you, monsters, wind and "
            "blasts. Low: simple blades; Medium: curved; High: smoother curves. Off on the Quest as shipped. More: "
            "Advanced Settings > Graphics > Grass.");
}

// Weather Effects (vr_weather.hpp; his request 2026-12-21): the Display page's and the hub's hut's.
[[nodiscard]] Item rainRow()
{
    return cycle("Weather Effects",
                 vr_rain,
                 {{1.f, "Authored + Random"}, {2.f, "Authored Only"}, {3.f, "Always Random"}, {0.f, "Off"}})
        .help(
            "Rain, wind, wet ground and storms, seen and heard; the rain stops at roofs, so you can take shelter. "
            "Authored + Random: a map's own weather, and random weather on maps without any. Authored Only: only "
            "maps' own. Always Random: random weather on every map. The random weather follows the game's seed (the "
            "crates' and barrels'): the same map, the same weather for everyone in the game. Off: no rain, wet ground or "
            "storm.");
}

// Lightning Flashes (vr_lightning.cpp), beside Rain.
[[nodiscard]] Item lightningRow()
{
    return cycle("Lightning Flashes", vr_storm_flashes, {{2.f, "Full"}, {1.f, "Soft"}, {0.f, "Off"}})
        .help(
            "The flashes of lightning on the maps that have a storm. Soft: one slow, dim glow for each, without flicker. "
            "Off: none, for anyone sensitive to flashing light. The thunder is heard either way.");
}

// Hanging Moss (ambmoss, vr_amb_moss.cpp): Off / Low / Medium / High on vr_moss; its details on Debug > Tunables >
// Graphics > Ambient > Moss.
[[nodiscard]] Item mossRow()
{
    return cycle("Hanging Moss", vr_moss, {{0.f, "Off"}, {1.f, "Low"}, {2.f, "Medium"}, {3.f, "High"}})
        .help(
            "Strands of moss and roots hanging under ledges, ceilings, arches and beams of rock, brick, wood and "
            "dirt. They sway in the wind, part round you and monsters, a blade cuts them and fire burns them. Low, "
            "Medium, High: more of them, longer, farther. Off on the Quest as shipped.");
}

[[nodiscard]] za::Vector<Item> grassDetailRows()
{
    return {
        // (grassgrout3: next to Grass, his "smaller, thinner, and less frequent grass blades popping out from grout
        // lines" in tiled and brick floors; Low as shipped on PC, Off on the Quest)
        cycle("Grout Weeds", vr_grass_grout, {{0.f, "Off"}, {1.f, "Low"}, {2.f, "Medium"}, {3.f, "High"}})
            .help("Now and then a few thin weeds in the grout lines of tiled and brick floors (with Grass on). Low as "
                  "shipped; Off on the Quest."),
        slider("Grass Density", vr_grass_density, 0.2f, 2.5f, 0.1f, "%.1f")
            .help("How densely grass blades cover grassy and mossy ground."),
        slider("Grass Distance", vr_grass_distance, 250.f, 3600.f, 50.f, "%.0f")
            .help("How far away grass is drawn, in Quake units. Far grass has fewer, wider blades and fades into the "
                  "ground's colour at the end."),
        slider("Grass Height", vr_grass_height, 0.4f, 2.f, 0.1f, "%.1f")
            .help("How tall the grass blades grow, times (1: as shipped)."),
        slider("Grass Wind", vr_grass_wind, 0.f, 2.5f, 0.1f, "%.1f")
            .help("Strength of ambient wind gusts and underwater current sway on grass blades."),
        toggle("Interactive Grass", vr_grass_interact)
            .help("Grass bends naturally under players, enemies, physics props, ragdolls, gunfire and explosions."),
        toggle("Grass Sounds", vr_grass_sound)
            .help("A quiet rustle when you, your hands, monsters or bodies move through grass, and a soft crush when "
                  "something lands on it or you lie down on it. Their tuning: Debug > Tunables > Sound > Grass."),
    };
}

// Sections joined on one page, each under a small header (archive/ROUND22.md, "VR Settings submenus merged"). The parts
// keep their own builders (and their own rows); the merged page lists them in turn.
void addVrsPart(za::Vector<Item>& out, const char* title, za::Vector<Item> part)
{
    out.pushBack(header(title));
    for (Item& it : part)
    {
        out.pushBack(it);
    }
}

[[nodiscard]] za::Vector<Item> pageVrsHeightHands()
{
    za::Vector<Item> out;
    addVrsPart(out, "Height", pageVrsHeight());
    addVrsPart(out, "Hands", pageVrsHands());
    return out;
}

[[nodiscard]] za::Vector<Item> pageVrsLocoControls()
{
    za::Vector<Item> out;
    addVrsPart(out, "Locomotion", pageVrsLocomotion());
    addVrsPart(out, "Controls", pageVrsControls());
    return out;
}

[[nodiscard]] za::Vector<Item> pageVrsComfortTurning()
{
    za::Vector<Item> out;
    addVrsPart(out, "Comfort", pageVrsComfort());
    addVrsPart(out, "Teleportation", pageVrsTeleport());
    addVrsPart(out, "Turning", pageVrsTurning());
    return out;
}

[[nodiscard]] za::Vector<Item> pageVrsWeaponsBulletTime()
{
    za::Vector<Item> out;
    addVrsPart(out, "Weapons", pageVrsWeapons());
    addVrsPart(out, "Bullet Time", pageVrsBulletTime());
    return out;
}

[[nodiscard]] za::Vector<Item> pageVrsBodyFlashlight()
{
    za::Vector<Item> out;
    addVrsPart(out, "Body", pageVrsBody());
    addVrsPart(out, "Flashlight", pageVrsFlashlight());
    return out;
}

// The ranger's head on the body placed live (vr_rangerhead.cpp; archive/ROUND22.md, "The ranger's head: sliders"), the
// body clone (vr_bodyclone.cpp) shown while the page is.
[[nodiscard]] za::Vector<Item> pageVrsRangerHead()
{
    return {
        row(opt::vr_body_ranger_head),
        row(opt::vr_body_ranger_head_model),
        header("Size and Neck"),
        row(opt::vr_body_head_size),
        row(opt::vr_body_head_sink),
        header("Position"),
        row(opt::vr_body_head_forward),
        row(opt::vr_body_head_side),
        row(opt::vr_body_head_up),
        header("Orientation"),
        row(opt::vr_body_head_pitch),
        row(opt::vr_body_head_yaw),
        row(opt::vr_body_head_roll),
        header("Preview"),
        row(opt::vr_menu_body_clone_distance),
        row(opt::vr_menu_body_clone_side),
        command("Reset Head Placement",
                "vr_body_head_size 1.25; vr_body_head_sink 9; vr_body_head_forward 0; vr_body_head_side 0; vr_body_head_up 0; "
                "vr_body_head_pitch 0; vr_body_head_yaw 0; vr_body_head_roll 0")
            .help("Back to the shipped size, sink and place."),
    };
}

[[nodiscard]] za::Vector<Item> pageCoopSettings()
{
    return {
        cycle("Preset", vr_menu_coop_preset, {{0.f, "Classic"}, {1.f, "Enhanced"}, {2.f, "Custom"}})
            .settingRules()
            .help("Classic restores the previous campaign rules. Enhanced shares keys, replenishes supplies and keeps your "
                  "gear. Change any setting to customize the rules. Only the host can edit these settings."),
        header("Combat"),
        toggle("Friendly Fire", vr_mp_friendly_fire)
            .help("Let players damage teammates, including with explosions. You can always damage yourself."),
        header("Resources"),
        toggle("Respawn Ammunition", vr_mp_respawn_ammo)
            .help("Restock map ammunition after pickup. Dropped items and loot from crates stay gone."),
        slider("Ammo Respawn Time", vr_mp_ammo_delay, 5.f, 120.f, 5.f, "%.0f s")
            .help("Time until a collected ammunition box returns."),
        toggle("Respawn Health Packs", vr_mp_respawn_health)
            .help("Restock ordinary map health packs. Megahealth has its own setting."),
        slider("Health Respawn Time", vr_mp_health_delay, 5.f, 120.f, 5.f, "%.0f s")
            .help("Time until a collected health pack returns."),
        toggle("Respawn Armor", vr_mp_respawn_armor).help("Restock the map's armor of every color, and armor shards."),
        slider("Armor Respawn Time", vr_mp_armor_delay, 5.f, 120.f, 5.f, "%.0f s").help("Time until collected armor returns."),
        header("Power-ups"),
        toggle("Respawn Megahealth", vr_mp_respawn_mega).help("Bring back the map's Megahealth."),
        toggle("Respawn Quad Damage", vr_mp_respawn_quad).help("Bring back the map's Quad Damage."),
        toggle("Respawn Pentagram", vr_mp_respawn_pent).help("Bring back the map's Pentagram of Protection (invulnerability)."),
        toggle("Respawn Other Power-ups", vr_mp_respawn_powerups)
            .help("Bring back the map's Ring of Shadows, Biosuit and the expansions' power-ups."),
        slider("Power-up Respawn Time", vr_mp_powerup_delay, 30.f, 600.f, 30.f, "%.0f s")
            .help("Time until a collected Megahealth or power-up returns."),
        header("Death and Respawning"),
        toggle("Keep Weapons", vr_mp_keep_weapons)
            .help("Keep both hands and all holstered weapons, including attachments and loaded rounds, instead of dropping them."),
        toggle("Keep Ammunition", vr_mp_keep_ammo).help("Keep reserve ammunition on death. No duplicate backpack is dropped."),
        toggle("Minimum Ammunition", vr_mp_min_ammo)
            .help("On respawn, top up reserves for carried guns to 12 shells, 30 nails, 4 rockets or 15 cells. "
                  "Disposable weapons never receive free ammunition."),
        slider("Respawn Health", vr_mp_spawn_health, 0.f, 100.f, 5.f, "%.0f")
            .help("Health when you return after dying. Zero uses the health you started the level with."),
        header("Team Progression"),
        toggle("Shared Keys", vr_mp_share_keys)
            .help("Share silver and gold keys with everyone, including players who join later. Opening a door spends the team's key."),
        toggle("Keep Inventory on Rejoin", vr_mp_rejoin_keep)
            .help("A player returning with the same name and game identity gets back weapons, ammo, health and armor until the session ends."),
    };
}

// How you look: every cosmetic setting of the body and the hands, any combination of them (archive/ROUND22.md, "Gloves;
// Player Appearance"). Their one home: the Body pages link here.
[[nodiscard]] za::Vector<Item> pageVrsAppearance()
{
    return {
        header("Body"),
        row(opt::vr_body_build),
        // (menurows, his words 2026-11-30 item 8: Ranger Head is Advanced Settings' (Body))
        row(opt::vr_skin_tone),
        row(opt::vr_body_bracers),
        row(opt::vr_hand_shape),
        row(opt::vr_voice),
        row(opt::vr_voice_pitch),
        row(opt::vr_voice_formant),
        command("Hear Voice", "vr_voice_hear").help("One of your voice's sounds, as set now (a different one each press)."),
        // (clothhue2, his words: "I also meant the player appearance menu in the normal settings": the same row and
        // picker as on Colours and on HUD, Haptics and Sound; each splitscreen player his own)
        header("Your Colour"),
        playerColourRow(),
        row(opt::vr_player_clothes_colour),
        header("Gloves"),
        row(opt::vr_gloves),
        row(opt::vr_glove_hue)
            .named("Glove Colour")
            .help("The leather's colour: its hue round the colour wheel (0 red, 25 brown, 60 yellow, 120 green, 240 blue, "
                  "300 purple), saturation (0 grey, black or white leather; 1 the purest) and lightness (0 black, 1 white)."),
        row(opt::vr_glove_thickness),
        row(opt::vr_glove_paint),
        row(opt::vr_glove_retro),
        row(opt::vr_glove_relief),
        header("Nails"),
        row(opt::vr_nails),
        row(opt::vr_nail_hue)
            .named("Nail Colour")
            .help("The polish's colour: its hue round the colour wheel (0 and 355 red, 20 coral, 330 pink, 270 violet, 210 "
                  "blue, 150 green), saturation and lightness."),
        row(opt::vr_nail_gloss),
        header("Random Look"), // (menurows, his words 2026-11-30 item 10: its own section, it randomizes more than the nails)
        action("Randomize", randomAppearance)
            .help("A new look at random: skin tone, gloves (none, fingerless or full; their colour, thickness and "
                  "leather), painted nails and their colour, a feminine or a masculine look (half and half: body "
                  "shape, hands and voice together), bracers, armour plates, pauldrons (style and size), clothes in "
                  "your colour and your colour (kept in deathmatch). The head and Motion stay. Press again for "
                  "another (bindable: vr_appearance_random)."),
        header("Armour Plates"),
        row(opt::vr_player_plates),
        row(opt::vr_player_plates_morph_time),
        header("Pauldrons"),
        row(opt::vr_body_pauldrons),
        row(opt::vr_body_pauldron_style),
        row(opt::vr_body_pauldron_size),
        header("Shoulders"),
        row(opt::vr_body_shoulders),
        header("Motion"),
        row(opt::vr_body_motion),
        row(opt::vr_body_motion_vr).vrOnly(),
        row(opt::vr_body_holster_sway).vrOnly(),
        header("Ghost Hands"),
        row(opt::vr_ghost_hands).vrOnly(),
        row(opt::vr_ghost_hands_which).vrOnly(),
        row(opt::vr_ghost_hands_alpha).vrOnly(),
        row(opt::vr_ghost_hands_lightness).vrOnly(),
        row(opt::vr_ghost_hands_tint).vrOnly(),
        row(opt::vr_ghost_hands_fade_from).vrOnly(),
        row(opt::vr_ghost_hands_fade_range).vrOnly(),
        row(opt::vr_ghost_hands_ignore_recoil).vrOnly(),
        row(opt::vr_ghost_hands_ignore_bodies).vrOnly(),
        row(opt::vr_ghost_hands_ignore_climb).vrOnly(),
        row(opt::vr_ghost_hands_ignore_embed).vrOnly(),
        header("Multiplayer"),
        multiplayerName(true),
        multiplayerName(false),
    };
}

// The desktop screen's HUD and menus (menumerge: Ironwail's Options > Interface), on HUD, Haptics and Sound.
[[nodiscard]] za::Vector<Item> pageDesktopInterface()
{
    return {
        // (optfix: Pixels and Show Speed are Advanced Settings' (HUD and Menus > Menu); Desktop Crosshair is the HUD
        // part's Crosshair. The status bar's rows are greyed while the visor HUD is on, Center Text BG while the visor's
        // centre print panel is: menu.c M_Options_Enabled.)
        classic("OPT_UISCALE", "Menu and HUD Scale")
            .flatOnly()
            .help("How big the menus, the console, the status bar and the crosshair are drawn on the screen."),
        // (menuopts, his words 2026-12-05: "Move "console alpha", "darken console bg", "live preview", "menu mouse" to
        // advanced settings": Advanced Settings > HUD and Menus > Menu, pageMenuSettings)
        classic("OPT_HUDSTYLE")
            .flatOnly()
            .help("The status bar's layout when the visor HUD is off: Classic, Modern or Quake Champions style."),
        classic("OPT_SBALPHA").flatOnly().help("How see-through the status bar's backing is (visor HUD off; the scoreboard always)."),
        classic("OPT_HUDLEVEL")
            .flatOnly()
            .help("How much of the status bar shows (visor HUD off): all of it, the bottom line only, or none."),
        classic("OPT_SHOWTIME").flatOnly().help("The level's clock in a corner."),
        classic("OPT_SHOWFPS").flatOnly().help("Frames per second in a corner."),
        // (menurows, his words 2026-11-30 item 17: Menu Background, its alpha and Quit Prompt are Advanced Settings' (HUD
        // and Menus > Menu; the alpha its Menu Background Opacity row, the same cvar))
        classic("OPT_CENTERPRINTBG")
            .flatOnly()
            .help("A box behind messages in the middle of the screen (the visor shows them in its own panel)."),
        classic("OPT_LANGUAGE")
            .bothModes()
            .help("The language of the 2021 re-release's text (its levels' messages); Auto follows Steam's."),
    };
}

[[nodiscard]] za::Vector<Item> pageVrsHudHapticsSound()
{
    za::Vector<Item> out;
    addVrsPart(out, "HUD", pageVrsHud());
    addVrsPart(out, "Desktop Screen HUD and Menus", pageDesktopInterface());
    addVrsPart(out, "Haptics", pageVrsHaptics());
    addVrsPart(out, "Sound", pageVrsSound());
    out.pushBack(
        classic("OPT_MUSICEXT").bothModes().help("Play the game's music from music files (mp3, ogg...) instead of the CD tracks."));
    out.pushBack(classic("OPT_WATERSNDFX").bothModes().help("Sounds muffled while your head is under water."));
    return out;
}

// The frame rate limit's choice that matches the monitor (fpsLimitRow): its label, as the page was last built; and the
// fixed choices round it.
char fpsMonitorLabel[40] = ""; // seat-shared: one desktop window, its monitor
// clang-format off
const Choice fpsLimits[] = {{30.f, "30"},   {60.f, "60"},   {72.f, "72"},   {90.f, "90"},   {100.f, "100"},
                            {120.f, "120"}, {144.f, "144"}, {165.f, "165"}, {200.f, "200"}, {240.f, "240"},
                            {250.f, "250"}, {300.f, "300"}, {360.f, "360"}, {500.f, "500"}};
// clang-format on

// (menupause, his words 2026-12-03: "in the graphics options an ability to set frame rate maximum and also to enable
// and disable V-Sync [...] modern games have more options for these sort of things") The desktop window's V-Sync
// uses FIFO for V-Sync, FIFO relaxed for Adaptive where supported, and Immediate or Mailbox for Off.
// The headset paces VR independently of the desktop mirror.
[[nodiscard]] Item vsyncRow()
{
    return cycle("V-Sync", "vid_vsync", {{0.f, "Off"}, {1.f, "On"}, {-1.f, "Adaptive"}})
        .hiddenInVr() // (vrfps: not shown in VR at all)
        .help(
            "On waits for the monitor to prevent tearing and adds a little delay. Adaptive allows tearing when "
            "a frame is late. It falls back to On if the driver lacks support. This setting applies only to flat "
            "screens. In VR the headset sets the pace.");
}

[[nodiscard]] Item fpsLimitRow()
{
    const int          refresh = vid.refreshrate > 0 ? vid.refreshrate : 0;
    za::Vector<Choice> choices{{0.f, "Unlimited"}};
    bool               matched = refresh <= 0; // (the monitor's rate among them, labelled so)
    q_snprintf(fpsMonitorLabel, sizeof(fpsMonitorLabel), "%d (Match Monitor)", refresh);
    for (const Choice& c : fpsLimits)
    {
        const int f = static_cast<int>(c.value);
        if (!matched && refresh <= f)
        {
            choices.pushBack({static_cast<float>(refresh), fpsMonitorLabel});
            matched = true;
            if (refresh == f)
            {
                continue;
            }
        }
        choices.pushBack(c);
    }
    if (!matched)
    {
        choices.pushBack({static_cast<float>(refresh), fpsMonitorLabel});
    }
    return cycle("Frame Rate Limit", "host_maxfps", ZA_MOVE(choices))
        .hiddenInVr() // (vrfps: not shown in VR at all)
        .help(
            "The most frames a second the game draws: Unlimited draws as fast as it can (with V-Sync, as fast as the "
            "monitor shows them). With NVIDIA Reflex on, Reflex keeps to this limit. Flat screen only: in VR the "
            "headset's refresh rate paces the frames.");
}

// The desktop screen (menumerge: Ironwail's Options' Brightness, Contrast and Display, its Game page's view rows).
[[nodiscard]] za::Vector<Item> pageDesktopDisplay()
{
    return {
        classic("OPT_VIDEO", "Resolution and Display Mode")
            .flatOnly()
            .help("The window's resolution, fullscreen or windowed, refresh rate, vertical sync and FPS limit (Ironwail's Display screen)."),
        vsyncRow(),
        fpsLimitRow(),
        row(opt::vr_window_unfocused_rate).bothModes(), // (Recording's too, by Window Frame Rate)
        classic("OPT_FOV").flatOnly().help("How wide the desktop screen's view is, in degrees across."),
        row(opt::vr_flat_reflex)
            .flatOnly()
            .unavailableBecause(dlssfg::wanted() ? "On while DLSS Frame Generation runs (it needs Reflex): Off here only once Frame Generation is."
                                                 : reflex::unavailableReason()), // (TEMPORAL.md 9a, 9b)
        // (flathdr, his go 2026-12-10: HDR output for the flat screen; vr_flathdr.cpp)
        cycle("HDR Output", "vr_flat_hdr", {{1.f, "Auto"}, {0.f, "Off"}})
            .flatOnly()
            .help("Auto: on a screen with Windows HDR on, lamps, lava, flashes and explosions shine brighter than the HUD "
                  "and menus, up to the screen's peak. Off: the SDR picture.")
            .unavailableBecause(flathdr::unavailableReason()),
        slider("HDR Paper White", "vr_flat_hdr_paperwhite", 80.f, 400.f, 10.f, "%.0f nits")
            .flatOnly()
            .help("With HDR output: how bright the HUD, menus, console and the scene's ordinary whites are. Match it to "
                  "Windows' SDR content brightness (often 200-280 nits) for the same look as the desktop."),
        cycle("HDR Peak Brightness",
              "vr_flat_hdr_peak",
              {{0.f, "Auto"},
               {400.f, "400 nits"},
               {600.f, "600 nits"},
               {800.f, "800 nits"},
               {1000.f, "1000 nits"},
               {1500.f, "1500 nits"},
               {2000.f, "2000 nits"},
               {4000.f, "4000 nits"}})
            .flatOnly()
            .help("With HDR output: the brightest the highlights reach, rolled smoothly up to it. Auto: the screen's own "
                  "peak, as Windows reports it; lower it if highlights look clipped or harsh."),
        // (optfix: Gun Distortion is gone: it moved Quake's gun model, never drawn with Quake VR's hands)
        classic("OPT_VIEWBOB").flatOnly().help("The view bobs as you walk and rolls as you strafe."),
        classic("OPT_RECOIL").flatOnly().help("Firing kicks the view up: off, at once (Quake's) or smoothed."),
        // (flatscale: Desktop Render Scale is gone: Scaling's Render Scale, with Upscaling Nearest for its pixelated look)
    };
}

// Embers, Steam, Drips (ambfx, vr_amb_fx.cpp; his words 2026-12-05: "highly customizable and toggleable"): one
// Off/Low/Medium/High row each in the Ambient group; the fine tunables under Debug > Tunables > Graphics > Ambient, the
// tools under Debug > Ambient > Embers, Steam and Drips.
[[nodiscard]] Item ambfxRow(int which)
{
    const za::Vector<Choice> levels{{0.f, "Off"}, {1.f, "Low"}, {2.f, "Medium"}, {3.f, "High"}};
    if (which == 0)
    {
        return cycle("Embers", vr_amb_embers, levels)
            .help(
                "Glowing embers rising off lava, torches' flames and burning bodies, drifting and cooling as they go. "
                "Low: fewer and nearer; High: more and farther.");
    }
    if (which == 1)
    {
        return cycle("Steam", vr_amb_steam, levels)
            .help(
                "Soft steam puffing out of grates and vents now and then, and thin wisps off slime. Off on the Quest "
                "as shipped (big soft puffs cost its graphics).");
    }
    return cycle("Drips", vr_amb_drips, levels)
        .help(
            "Drops falling from damp ceilings and ceilings over water, splashing (a ripple on water) with a quiet "
            "drip heard. Its volume: Debug > Tunables > Sound > Drips.");
}

// (Quake's own renderer's choices, menumerge: Dynamic Lights is Lighting's row (grassmenu); the rest are niche,
// Advanced Settings > Graphics' Quake Renderer section (menurows, his words 2026-11-30 item 1); Model Warping and AA
// Mode are Advanced Settings' (Graphics > Models), optfix.)
[[nodiscard]] za::Vector<Item> pageVrsDisplayGraphics()
{
    za::Vector<Item> out;
    addVrsPart(out, "Display", pageVrsDisplay());
    addVrsPart(out, "Desktop Screen", pageDesktopDisplay());
    addVrsPart(out, "Lighting", pageVrsLighting());
    addVrsPart(out, "Scaling", pageVrsScaling());
    addVrsPart(out, "Graphics", pageVrsGraphics());
    return out;
}


// Split from Options: its body and display settings (the quick ones; all of them under Advanced Settings).
[[nodiscard]] za::Vector<Item> pageBodyDisplay()
{
    return {
        header("Sides"),
        row(opt::vr_handedness),
        row(opt::vr_stick_swap),
        row(opt::vr_button_swap),
        cycle("Wrist Gadget Arm", vr_gadget_arm, {{0.f, "Left"}, {1.f, "Right"}}).help("The arm the wrist gadget (the HUD) is on."),
        cycle("Flashlight Side", vr_flashlight_side, {{0.f, "Left"}, {1.f, "Right"}})
            .help("The side of your belt the torch hangs on (Chest Flashlight; Always on Head: the temple it is worn at). Its place and turn from Holster Setup are mirrored to the other side."),

        header("Body"),
        slider("World Scale", vr_world_scale, 0.5f, 2.f, 0.05f, "%.2f")
            .extend(0.25f, 4.f)
            .help("How big the world feels around you (1.25: Quake's sizes as a person sees them)."),
        slider("Floor Offset", vr_floor_offset, -50.f, 30.f, 1.f, "%.0f")
            .extend(-400.f, 400.f)
            .advanced()
            .help("Moves the floor up or down: change it if you feel you are floating or sunk in the floor."),
        cycle("Belt Lighter", vr_lighter, {{0.f, "Off"}, {1.f, "On"}}),
        cycle("Chest Flashlight", vr_flashlight, {{0.f, "Off"}, {1.f, "Immersive"}, {2.f, "Always on Head"}})
            .help("Immersive: a torch on your belt (Flashlight Side): pull the trigger with an open hand at it to switch it on "
                  "or off; press the grip to take it. B or Y clips it on a gun or on your head. Always on Head: no torch on the "
                  "belt, one worn at your temple, on from the start: the trigger with an open hand at it switches it."),
        cycle("Body", vr_body_mode, {{0.f, "Only Hands"}, {2.f, "Torso and Arms"}, {3.f, "Full Body"}})
            .vrOnly() // (flat play: the full body always, body::mode)
            .help("How much of your body you see: only the hands; the torso and arms; or all of it, legs and all."),
        open("Build: Player Appearance", pageIndex(pageVrsAppearance))
            .help("The body's build, skin tone, bracers, gloves and pauldrons are on Options > Player Appearance."),
        row(opt::vr_leg_holster_model_enabled),
        row(opt::vr_holster_weapons_draw_hip),
        row(opt::vr_holster_weapons_draw_upper),
        toggle("Shoulder Holster Weapons", vr_holster_weapons_draw_shoulder)
            .help("Draws the guns in the two holsters on your back, reached over your shoulders (the highest pair; off "
                  "by default: they can get in the way of your view). Off: not drawn; you still take them and put them "
                  "away there."),

        header("Display"),
        row(opt::vr_sbar_mode),
        row(opt::vr_mirror),
        open("Recording (Window View)", pageIndex(pageRecording))
            .help("What the desktop window shows for recording: a steadied mirror or a spectator camera."),
    };
}

// Under OpenXR Runtime: the runtime the backend chose and why (vr_xr_runtime.hpp).
[[nodiscard]] const char* xrRuntimeLine()
{
    const char* line = xrruntime::statusLine();
    return line[0] ? line : "Chosen when VR starts";
}

// Split from Options: the headset.
[[nodiscard]] za::Vector<Item> pageHeadset()
{
    return {
        header("Headset"),
        row(opt::vr_enabled),
        action("Restart VR", restartVr)
            .help("Starts the headset again: if the picture froze or stayed black, or after changing the runtime."),
        row(opt::vr_xr_runtime),
        info(xrRuntimeLine),
        command("Create Bug Report", "bugreport")
            .help("Zips this run's and the last run's logs (the console, the OpenXR runtime's start and messages, the "
                  "crash report if any, the settings, the runtimes' own logs) into quakevr\\bugreports\\<date>.zip, "
                  "and opens the folder on the desktop: attach it to your bug report. After a crash, the Start menu's "
                  "'Quake VR UNLEASHED (Create Bug Report)' makes it without starting the game."),
        row(opt::vr_xr_runtime_fallback).advanced(),
        row(opt::vr_xr_steamvr_wait).advanced(),
        row(opt::vr_xr_eye_scale).advanced(),
        row(opt::vr_xr_unfocused).advanced(),
        row(opt::vr_xr_unfocused_pause).advanced(),
        row(opt::vr_xr_unfocused_volume).advanced(),
        row(opt::vr_xr_user_presence).advanced(),
        row(opt::vr_xr_exit_quits).advanced(),
        row(opt::vr_xr_vendor_profiles).advanced(),
        row(opt::vr_xr_log_timing).advanced(),
        slider("Render Scale", vr_render_scale, 0.5f, 1.5f, 0.05f, "%.2f")
            .extend(0.25f, 2.f)
            .help("Eye rendering resolution, times the headset's (SteamVR's resolution included); resampled to it."), // + the size (renderScaleHelp)
        toggle("Dynamic Resolution", vr_dynres)
            .help("When the graphics card can't keep up with the headset, the eyes are drawn smaller for a while (down to "
                  "Dynamic Lowest Scale: Options > Display and Graphics) and upscaled, instead of missing frames; back up "
                  "slowly once it can. With headroom it stays at Render Scale."),
        cycle("Upscaling", vr_upscale, {{0.f, "Bilinear"}, {1.f, "FSR"}, {2.f, "NIS"}, {3.f, "Nearest (pixelated)"}})
            .help("Below Render Scale 1: how the eyes are enlarged to the headset's size. FSR (AMD) and NIS (NVIDIA) keep edges and text sharper than bilinear, near the lens centre. Nearest: big square pixels."),
        slider("Sharpness", vr_upscale_sharpness, 0.f, 1.f, 0.05f, "%.2f")
            .help("The upscaler's sharpening (FSR, NIS). Too much makes edges shimmer."),
        cycle("Foveated Rendering", vr_foveated, {{0.f, "Off"}, {1.f, "Conservative"}, {2.f, "Balanced"}, {3.f, "Aggressive"}})
            .help("Shade the scene coarser towards the edges of the lenses, where they blur anyway: faster. NVIDIA GPUs only (variable-rate shading)."),
        row(opt::vr_visibility_mask),
        row(opt::vr_nearclip).advanced(),
        row(opt::vr_nearclip_held).advanced(),
        row(opt::vr_depth_float).advanced(),
    };
}

// Advanced Settings: every page, in groups (a page for each group of many, the others here).
za::Vector<Item> pageAdvanced()
{
    return {
        header("Setup"),
        open("Body and Display", pageIndex(pageBodyDisplay))
            .help("Each hand's side, world scale, the body, the holsters and their guns shown, the status bar, the desktop mirror."),
        open("Headset", pageIndex(pageHeadset))
            .help("VR on or off, the OpenXR runtime, render scale, upscaling and foveated rendering."),
        open("Sound", pageIndex(pageSound))
            .help("Spatial audio: sounds around your head (HRTF), muffled by walls, the room's reverb, underwater, your weapons in your hands, Doppler, sounds at your ear."),
        open("Tips", pageIndex(pageTips))
            .help("Tips for new players, shown once near what they are about: floating by it or on the wrist gadget."),
        open("Settings Shortcuts", pageIndex(pageShortcuts)).help("Favorites, recent changes and recently visited pages."),
        open("Modified Settings", pageIndex(pageChanged))
            .help("Every setting you changed from its default, from all the pages, on one page (each marked * where it lives)."),
        command("Run VR Calibration Again", "vr_setup")
            .help("The calibration room and its steps, as at the first start (the main menu's VR Calibration): your height, "
                  "your body, and the main settings on its wall buttons. Ends the game you are in."),
        header("Game"),
        open("Play", pageIndex(pagePlay)),
        open("Combat", pageIndex(pageCombat)).help("Melee, parry and bash, stamina, batting and catching, damage and knockback."),
        open("Arcane Dimensions", pageIndex(pageArcaneDimensions)) // AD support
            .help("Arcane Dimensions tweaks: independent player and enemy pellet speeds, ammo appearance and feature scope."),
        open("Movement", pageIndex(pageMovement)).help("Locomotion, climbing, swimming and the grappling hook."),
        open("Carrying and Throwing", pageIndex(pageCarryingHub))
            .help("Carrying, throwing, force grab, wall torches, rocks and bricks, gibs; what you hold's offsets and weights."),
        open("World", pageIndex(pageGameplay)).help("Monsters, the weapons they drop, weapon drops, rumble and heartbeat."),
        open("Gore", pageIndex(pageGore)),
        header("Body and Weapons"),
        open("Body", pageIndex(pageBody)).help("The body, its arms and pauldrons, body calibration, the Death View."),
        open("Flashlight", pageIndex(pageFlashlight)),
        open("Weapons", pageIndex(pageWeaponsHub))
            .help("Weapon offsets and weights, hand/gun calibration, fingers, aiming, weight, holsters and immersion."),
        header("Display"),
        open("HUD and Menus", pageIndex(pageHudHub)).help("Wrist gadget, screens, colours, status bar, crosshair and menu."),
        open("Graphics", pageIndex(pageGraphics)),
        header("Playtesting"),
        open("Motion Recorder", pageIndex(pageMotionRecorder)),
        open("Review Takes", pageIndex(pageReviewTakes)),
        open("Debug", pageIndex(pageDebug))
            .help("Voice notes; debug views, logs and reports; the profiler and memory log; reloads, dumps and tests."),
        info([]() -> const char* { return buildVersionLine(); }),
    };
}

za::Vector<Item> pageEmbeddedBlades()
{
    return {
        row(opt::vr_embed),
        row(opt::vr_embed_hold_strength),
        row(opt::vr_embed_keepblade),
    };
}

za::Vector<Item> pageCombat()
{
    return {
        open("Melee", pageIndex(pageMeleeSettings)).help("Swings and punches, bloodlust, the headbutt."),
        open("Embedded Blades", pageIndex(pageEmbeddedBlades))
            .help("Thrown swords stuck point first in walls and bodies: how fast, how square, how deep; their sag in walls; "
                  "the tug to take a blade out of a dead body."),
        open("Parry and Bash", pageIndex(pageParryBash))
            .help("Parrying, bashing and shoving, counter-attacks, the training dummy's blows."),
        open("Stamina", pageIndex(pageStamina)).help("What parries, shoves, blows and hanging from a hold cost, and being exhausted."),
        open("Batting and Catching", pageIndex(pageBatting))
            .help("Batting projectiles back; catching and returning grenades; hand grenades."),
        open("Damage and Knockback", pageIndex(pageDamage))
            .help("Hit detection, damage to monsters and to you, headshots, knockback, hits knocking your hands."),
        open("Monster Health", pageIndex(pageMonsterHealth))
            .help("Big monsters (ogres, shamblers, giants, most bosses) appear with less health, by a curve on their "
                  "health pool; small ones keep theirs. The curve, each group's own multiplier, examples."),
        open("Weapon Damage", pageIndex(pageWeaponDamage))
            .help("Every weapon's base damage, to balance them: your guns, the mission packs', melee weapons, the weapons "
                  "monsters drop, thrown weapons."),
        open("Enemy Weapons", pageIndex(pageEnemyWeapons))
            .help("The swords, chainsaws, shotguns and laser rifles monsters drop: their fuel, ammo and handling."),
        open("Enemy Shoves", pageIndex(pageEnemyShoves))
            .help("Grunts and enforcers shove you away when you stand too close: how close, how soon, how hard."),
        open("Armed Grunts", pageIndex(pageArmedGrunts))
            .help("Grunts holding one of your weapons (the toolgun's Armed Grunts, a map's monster_vr_grunt): which "
                  "weapons, their damage to you, their ammo, disarming them."),
        open("Worn Backpacks", pageIndex(pageArmedPacks)).help("Backpack behaviour and fit by monster family."),
        open("Armed Humanoid Replacements", pageIndex(pageArmedRepl))
            .help("A map's grunts and enforcers as armed ones holding their own guns (their balance kept), and weapon "
                  "variety on top. On by default."),
        open("Armed Humanoids' AI Behaviour", pageIndex(pageArmedAI))
            .help("How armed grunts and enforcers fight: aggressiveness, accuracy, reaction time, fire rate, retreat, "
                  "weapon search, and how much the skill level changes them (Difficulty Impact)."),
        open("Survival Arena", pageIndex(pageArena))
            .help("The arena maps' waves: how big they are, how many foes are up at once, their boss waves, what a "
                  "wave clear drops and pays, the perks a boss clear offers, and how far the game's difficulty (Skill) "
                  "moves all of it."),
        open("Enemy Melee", pageIndex(pageEnemyMelee))
            .help("Monsters' melee blows: the arc ahead of them where they land and their reach (both growing with "
                  "size), how fast they turn after you while swinging, how close they come; Show Melee Arcs."),
        open("Ragdoll Triggers", pageIndex(pageKdTriggers))
            .help("Hits knock humanoids down as ragdolls by stairs and ledges, on slopes, from a close shotgun blast, a "
                  "strong blow, an explosion or badly hurt: each trigger's settings, Monster Resistance."),
        open("Knockdowns", pageIndex(pageKnockdowns))
            .help("Your shoves can knock monsters down as ragdolls, alive: the chances, how long they stay down, getting up."),
        open("Holding Enemies", pageIndex(pageHoldingEnemies))
            .help("Experimental: grip a living enemy with an empty hand to hold on to it, slow it and pull it a little."),
        open("Monster Groups", pageIndex(pageMonsterGroups))
            .help("Similar monsters of every game share a group (grunts, enforcers, knights, death knights, ogres, "
                  "zombies...): each group's own setting for every ragdoll trigger and every action on it (shove, push, "
                  "hits, leg sweep, limb grab, neck snap, struggle, limb tearing). By group or by action."),
        open("Bullet Time", pageIndex(pageBulletTime))
            .help("The wrist gadget's button slows the world for as long as its meter lasts; Sandevistan; its look."),
        open("Burning", pageIndex(pageBurning))
            .help("What lit torches and lava nails set on fire: the damage (it never stacks), how long, the flames, "
                  "corpses and crates, setting things on fire by touch, nails through a torch's flame."),
        open("Stealth AI", pageIndex(pageStealth))
            .help("Enhanced AI (on/off: Quake's monsters at once). Monsters idle, alert or hostile: seeing you by the light "
                  "on you, hearing noises, investigating, spreading the alarm; sneak attacks."),
        open("Arcane Dimensions", pageIndex(pageArcaneDimensions))
            .help("The Arcane Dimensions mod's projectile pellets: whose rules play where (Auto, Vanilla, Arcane "
                  "Dimensions), their spread, speed and damage."),
    };
}

za::Vector<Item> pageMovement()
{
    return {
        open("Locomotion", pageIndex(pageLocomotionSettings)).help("Moving, turning, teleport, leaning and room scale."),
        open("Climbing", pageIndex(pageClimbing)),
        open("Swimming", pageIndex(pageSwimSettings)),
        open("Grappling Hook", pageIndex(pageGrapple)),
        open("Player Hitbox", pageIndex(pageHitbox)).help("How wide you are against walls, doors, monsters and players."),
        open("Monster Hitbox", pageIndex(pageMonsterHitbox)).help("How wide monsters are against walls (on by default)."),
    };
}

za::Vector<Item> pageCarryingHub()
{
    return {
        open("Carrying", pageIndex(pageCarrying)).help("Ammo and health boxes, explosive boxes, armour and pickups."),
        open("Throwing and Physics", pageIndex(pageThrowing)),
        open("Force Grab", pageIndex(pageForceGrab)),
        open("Wall Torches", pageIndex(pageWallTorches)),
        open("Rocks and Bricks", pageIndex(pageRocksBricks)),
        open("Crates", pageIndex(pageCrates)).help("Wooden crates by the walls: break them, carry them, hide behind them."),
        open("Gibs and Corpses", pageIndex(pageGibs)),
        header("What You Hold"),
        open("Held Object Offsets (Held Prop)", pageIndex(pageHeldObjectOffsets)),
        open("Held Object Weights (Held Prop)", pageIndex(pageHeldObjectWeights)),
    };
}

// The programmatic weapon effects (vr_weaponfx.cpp): their global settings; each weapon's are in Weapon Offsets > Effects.
za::Vector<Item> pageWeaponEffects()
{
    return {
        header("Recoil"),
        row(opt::vr_weapon_recoil),
        row(opt::vr_recoil_amount),
        row(opt::vr_recoil_2h_kick),
        row(opt::vr_recoil_2h_rise),
        row(opt::vr_recoil_2h_time),
        row(opt::vr_recoil_2h_haptic),
        header("Shotgun Auto Pump"),
        row(opt::vr_autopump_time),
        row(opt::vr_autopump_delay),
        row(opt::vr_autopump_sound),
        row(opt::vr_autopump_haptics),
        header("Weapon Clash"),
        row(opt::vr_clash_melee),
        row(opt::vr_clash_ranged),
        row(opt::vr_clash_speed),
        row(opt::vr_clash_sparks),
        row(opt::vr_clash_volume),
        row(opt::vr_clash_haptics),
        row(opt::vr_clash_cooldown),
        header("Muzzle Flash"),
        row(opt::vr_muzzle_flash),
        row(opt::vr_muzzle_flash_enemies),
        row(opt::vr_muzzle_smoke_enemies),
        header("Gunfire Particles"),
        row(opt::vr_gunfx),
        row(opt::vr_gunfx_sparks),
        row(opt::vr_gunfx_spark_amount),
        row(opt::vr_gunfx_spark_size),
        row(opt::vr_gunfx_spark_speed),
        row(opt::vr_gunfx_smoke),
        row(opt::vr_gunfx_smoke_amount),
        row(opt::vr_gunfx_smoke_size),
        row(opt::vr_gunfx_smoke_speed),
        row(opt::vr_gunfx_smoke_direction),
        row(opt::vr_gunfx_smoke_alpha),
        row(opt::vr_gunfx_port),
        row(opt::vr_gunfx_backblast),
        row(opt::vr_gunfx_heat),
        row(opt::vr_gunfx_heat_time),
        row(opt::vr_gunfx_cool_time),
        row(opt::vr_gunfx_heat_glow),
        row(opt::vr_gunfx_heat_light),
        row(opt::vr_gunfx_wisps),
        row(opt::vr_gunfx_wisp_delay),
        row(opt::vr_gunfx_wisp_time),
        row(opt::vr_gunfx_wisp_fade),
        row(opt::vr_gunfx_wisp_width),
        row(opt::vr_gunfx_wisp_spread),
        row(opt::vr_gunfx_wisp_amount),
        row(opt::vr_gunfx_wisp_opacity),
        row(opt::vr_gunfx_wisp_rise),
        row(opt::vr_smoke_blow),
        row(opt::vr_gunfx_impacts),
        row(opt::vr_gunfx_ozone),
        row(opt::vr_gunfx_enemies),
        header("Drill"),
        row(opt::vr_drill_fx),
        row(opt::vr_drill_hold_time),
        row(opt::vr_drill_pit),
        row(opt::vr_drill_shake_flat),
        header("Bullet Tracers"),
        row(opt::vr_tracers),
        row(opt::vr_tracers_enemies),
        header("Each Weapon"),
        open("Weapon Offsets (Held Weapon)", pageIndex(pageWeaponOffsets))
            .help("The held weapon's own: its Effects section turns its recoil and flash on, and changes its tracers."),
        command("Test the Held Weapon's Effects", "vr_weaponfx_test 1 3")
            .help("vr_weaponfx_test 1 3: the main hand's weapon kicks and flashes as if it fired, with 3 tracers (no shot)."),
    };
}

// The lightning gun in water (vr_lg_water*; QC weapons.qc VR_LGWater_*, vr_shock.cpp).
za::Vector<Item> pageLightningWater()
{
    return {
        row(opt::vr_lg_water),
        command("Test the Shock Effect", "vr_shock_test 0").help("Shows the shock's flash and arcs, without the damage."),
        command("Test the Electrified Water", "vr_shock_test 1")
            .help("Arcs on the water below the point ahead of you, for 3 seconds."),
    };
}

za::Vector<Item> pageWeaponsHub()
{
    return {
        header("Tuning"),
        open("Weapon Offsets (Held Weapon)", pageIndex(pageWeaponOffsets)),
        open("Weapon Weights (Held Weapon)", pageIndex(pageWeaponWeights)),
        open("Hand/Gun Calibration", pageIndex(pageHandGunCalibration)),
        open("Fingers and Collisions", pageIndex(pageFingersCollisions)),
        header("Handling"),
        open("Aiming", pageIndex(pageAimingSettings)).help("Two-handed aiming; how weight feels: the spring, tired arms."),
        open("Weight and Damage", pageIndex(pageWeightDamage)),
        open("Weapon Damage", pageIndex(pageWeaponDamage)).help("Every weapon's base damage, to balance them."),
        open("Incandescent Blades", pageIndex(pageHotBlades))
            .help("Melee weapons held in a flame or lava glow red-hot for a while: harder blows that set enemies on fire."),
        open("Immersion", pageIndex(pageImmersionSettings)).help("Holsters, reloading, throwing weapons, shell casings, haptics."),
        open("Reloading", pageIndex(pageReloading))
            .help("Reloading's mode; the ammo pouch; a page per gun (its load point, its magazine, holding and pulling it)."),
        open("Lightning Gun in Water", pageIndex(pageLightningWater)).help("The shock fired under water, and electrified water."),
        open("Weapon Effects", pageIndex(pageWeaponEffects))
            .help("Recoil, muzzle flashes, bullet tracers, your two weapons clashing."),
        header("Holsters"),
        open("Hotspots", pageIndex(pageHotspotSettings)).help("The virtual stock, the shoulder and upper holsters."),
        open("Hip Holsters", pageIndex(pageHipHolsters))
            .help("The hip holsters and their slots' models; the grenade pouch at your back."),
    };
}

// Weapons > Incandescent Blades (QC vr_hotblade.qc; the glow: vr_meleehud.cpp hotGlow).
za::Vector<Item> pageHotBlades()
{
    return {
        row(opt::vr_hotblade),
        row(opt::vr_hotblade_time),
        row(opt::vr_hotblade_fade),
        row(opt::vr_hotblade_ignite),
        row(opt::vr_hotblade_ignite_corpses),
        row(opt::vr_hotblade_quench),
        header("Look and Sound"),
        row(opt::vr_hotblade_glow),
        row(opt::vr_hotblade_light),
        row(opt::vr_hotblade_embers),
        row(opt::vr_hotblade_trail),
    };
}

za::Vector<Item> pageHudHub()
{
    return {
        open("Wrist Gadget", pageIndex(pageGadget)),
        open("Screens", pageIndex(pageScreens)),
        open("Colours", pageIndex(pageColours)),
        open("Status Bar", pageIndex(pageHudConfiguration)),
        open("Crosshair", pageIndex(pageCrosshairSettings)),
        open("Menu", pageIndex(pageMenuSettings)),
        open("Menu Look", pageIndex(pageMenuLook))
            .help("The menus' look: section headers' size, folding sections, the page footers, highlights, the main menu's and Run Setup's spacing, the shortcut buttons' groups."),
    };
}
