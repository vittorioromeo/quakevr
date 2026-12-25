// vr_menu_debug.inc -- Debug: Views, Logging, Profiling, Reports, Tools. Part of vr_menu.cpp (included where it was:
// the same translation unit, so its anonymous namespace).

[[nodiscard]] za::Vector<Item> pageDebug()
{
    return {
        header("Playtesting"),
        open("Checklist", pageIndex(pageChecklist))
            .help("What to test in the headset or give feedback on (quakevr/checklist.txt), ticked as you go. Also the "
                  "menu's corner button."),
        command("Save My Settings as Defaults", "vr_propose_defaults")
            .help("vr_propose_defaults: every setting you changed from its shipped default (weapon and held object "
                  "slots too) written to quakevr/proposed_defaults/<date>_<time>.cfg for review, sorted by menu page, "
                  "the personal and debug ones marked. Nothing changes in the game. "
#ifdef QVR_RELEASE
                  "Your config is "
#else
                  "Your config and tunables.cfg are "
#endif
                  "saved to disk too, as at quit (kept should the game crash). Also the menu's corner button "
                  "Save Default (press twice)."),
#ifndef QVR_RELEASE
        open("Tunables", pageIndex(pageTunables))
            .help("Every tuning constant as a slider, in pages like the menus they came from (Combat > Armed Grunts > "
                  "AI Behaviour): set live, kept in tunables.cfg at quit (the console: tune <name> [value], tune_reset). "
                  "Search finds them too. Not in a release."),
#endif
        command("Pose Data Recorder", "vr_poserec")
            .help("vr_poserec (a debugging tool): loads the calibration room and asks for poses in turn (standing, "
                  "squats, kneeling, sitting, on all fours, belly down, belly up, on each side...): get into each, press a "
                  "trigger, hold it 3 seconds (B/Y skips one, the menu stops). The head and both controllers go to "
                  "quakevr/poserec/<date>.txt with your floor, heights and body measurements, to improve lying and "
                  "crouch detection."),
        command("Pose Data Recorder: On the Back", "vr_poserec back")
            .help("vr_poserec back (liedown2): the Pose Data Recorder's short list for lying on your back: face up "
                  "with your hands on your chest, then a sit-up held at three heights (head and shoulders up looking at "
                  "your belt, halfway, nearly up), 3 seconds each; the same file."),
        command("Calibration Figure: Floor", "vr_caldemo floor")
            .help("vr_caldemo floor (a debugging tool): the calibration's demonstration figure (your body holding "
                  "controllers) in front of you, showing Floor Calibration's touch in a loop; vr_caldemo stand, 0..6 (Body "
                  "Calibration's poses) or off from the console. The next button hides it."),
        command("Calibration Figure: Off", "vr_caldemo off").help("Hides the calibration figure the button above showed."),
        toggle("Voice Notes", vr_notes)
            .help("Raise your off hand to your mouth and hold Y to record a note, with a screenshot and where you are; they go to "
                  "quakevr/notes. On the flat screen (or any keyboard) hold M (Voice note, Key Setup). Each note says "
                  "whether it came from VR or the flat screen."),
        open("Cheats and Recording", pageIndex(pageDebugCheats))
            .help("God, noclip, the weapons and powerups; a scene set up for footage: saved and loaded, cleaned of gibs, "
                  "corpses, props, fires and blood, slowed or frozen, the gadget and hands hidden."),
        open("Slow Motion: Recording", pageIndex(pageRecording)).help("Time Scale (slow motion) is on Graphics > Recording."),
        header("Debug"),
        open("Views", pageIndex(pageDebugViews))
            .help("Drawn in the world: physics shapes, hand bones, ledges, grab tests, the skeleton, collisions, foveation, entity boxes."),
        command("Texture Tweaks (Flat Screen)", "vr_texstudio")
            .help("vr_texstudio: the Texture Tweaks window over play (flat screen): the wall texture under the crosshair, or "
                  "any picked from its list, made brighter, duller or bumpier (baked into it: no cost), how it breaks, its "
                  "lamps and computer screens, the grass and moss on it; copy and paste, a whole family of textures at once, Undo. Bind a key to "
                  "vr_texstudio to toggle it; Escape or its X closes it."),
        command("Loadout Rules (Flat Screen)", "vr_loadoutstudio")
            .help("vr_loadoutstudio: a window over play (flat screen) with the rules for what a map's armed grunts, knights, "
                  "ogres and the rest may hold instead of their usual weapon: a chance, more with difficulty, and when "
                  "(a weapon you are eligible for or have, the map, the skill). It shows what they come to on each skill. "
                  "Written to data/loadouts.txt by its Save. Escape or its X closes it."),
        command("Weather Studio (Flat Screen)", "vr_weatherstudio")
            .help("vr_weatherstudio: a window over play (flat screen) that sets this map's rain, wind and their sounds live, "
                  "shows from above where it is sheltered, and saves it for the map or its whole campaign. Nothing is "
                  "written without Save. Escape or its X closes it."),
#ifndef QVR_RELEASE
        open("Sound Mixer", pageIndex(pageSoundMixer))
            .help("Each kind of sound's loudness while you play (your guns, enemy attacks, explosions, ambient, ...): a "
                  "slider in dB, Mute, Solo, Play an example and a live meter each. Kept in tunables.cfg. Which sound is "
                  "which: quakevr/data/sound_categories.txt. Not in a release."),
#endif
        open("Grass", pageIndex(pageDebugGrass))
            .help("The grass's tools: its mask, info, go to it, traces and tests. What grows on a texture: Texture Tweaks."),
        open("Ambient", pageIndex(pageDebugAmbient))
            .help("The ambient effects' tools: hanging moss (info, go to, texture marks, tests); cobwebs and flies "
                  "(where they are, go to one, tear or burn it, tests)."),
        open("Logging", pageIndex(pageDebugLogging))
            .help("Printed as it happens: shots and damage, throws, climbing, swimming, the hook, wounds, physics; trace files."),
        open("Profiling and Memory", pageIndex(pageDebugProfiling))
            .help("The profiler's panel, capture and hitch log; the memory log."),
        open("Reports", pageIndex(pageDebugReports))
            .help("Print once, to the console: the headset's state, the player, physics, weights, ledges, hands and weapons."),
        open("Tools", pageIndex(pageDebugTools))
            .help("Rebuild the ledge map, reload models, the hand or detail textures; save debug images; test effects."),
        open("Tests", pageIndex(pageDebugTests))
            .help("For playing and tuning in the headset: put a monster or a box ahead of you, fire a projectile at you, "
                  "make an ogre throw, hold and shove enemies; god mode, Quad."),
        open("Ragdoll Tool", pageIndex(pageRagtool))
            .help("The active ragdolls' behaviours on a monster of your choice, flat on the desktop: played, slowed, "
                  "stepped, drawn (skeleton, limits, targets, contacts, balance) and tuned live, saved as presets "
                  "(vr_ragtool; launch with -ragtool; docs/vr-port/RAGTOOL.md)."),
        open("Pose Line-up", pageIndex(pageDebugPoseLineup))
            .help("Pick an armed humanoid kind: loads vrragtriggers with that kind frozen in a line, one per weapon "
                  "category (fists, melee, pistol, rifle, launcher, ...), the Pose Studio on, to tweak every hold of a kind "
                  "in a row (vr_pose_lineup <kind>). Works in VR and flat."),
        open("Animation Recorder", pageIndex(pageAnimRecorder))
            .help("Record motions in the headset (strikes, reloads) for the flat-screen hands, after a countdown: saved to "
                  "quakevr/anims (docs/vr-port/ANIMATIONS.md); smooth them and play them back on the hands to check."),
        open("Automation & Self-Tests", pageIndex(pageDebugAutomation))
            .help("Scripted scenarios, self-tests, benchmarks, acceptance checks and crash tests, meant mostly for headless "
                  "agent runs (archive/ROUND22.md, \"Debug > Automation & Self-Tests\")."),
    };
}

// The Pose Line-up (vr_poselineup.cpp): a row for each armed humanoid kind of the running game.
za::Vector<Item> pageDebugPoseLineup()
{
    za::Vector<Item> rows;
    rows.pushBack(header("Armed Humanoid Kind"));
    const int n = poselineup::kindCount();
    if (n == 0)
    {
        rows.pushBack(command("Load the Line-up (Grunt)", "vr_pose_lineup 0")
                          .help("No game runs, so the kinds are not known yet: this loads vrragtriggers with the grunt's "
                                "line-up; open this page again for the other kinds."));
    }
    for (int k = 0; k < n; k++)
    {
        if (!poselineup::kindLabel(k))
        {
            continue; // (not offered now)
        }
        rows.pushBack(command(poselineup::kindLabel(k), poselineup::kindCommand(k))
                          .help("vr_pose_lineup <kind>: loads vrragtriggers with this kind frozen in a line, one per weapon "
                                "category, the Pose Studio on. Walk along it and pose each hold."));
    }
    return rows;
}

// The animation recorder (vr_animrec.cpp, docs/vr-port/ANIMATIONS.md): recordings for the flat-screen hands.
za::Vector<Item> pageAnimRecorder()
{
    za::Vector<Choice> buttons;
    for (int i = 0; i < recbutton::bindingCount; i++)
    {
        buttons.pushBack({static_cast<float>(i), recbutton::bindings[i].text});
    }
    return {
        header("Record"),
        info(animrec::statusLine),
        action("Start / Stop Recording", animrec::toggleRecording)
            .help("Starts the countdown, then records until pressed again (or Longest). Named by the Next Name, else by "
                  "the weapons in your hands and the date: quakevr/anims/<name>.anim."),
        toggle("Arm Record Button", vr_ar_armed)
            .help("Armed: the Record Button starts and stops recordings (its own action rests until you disarm)."),
        cycle("Record Button", vr_ar_button, ZA_MOVE(buttons))
            .help("Pressed to start and to stop, while armed. Don't arm the Motion Recorder on the same button."),
        slider("Countdown", vr_ar_countdown, 0.f, 10.f, 0.5f, "%.1f s")
            .help("Before the recording starts: a beep and a buzz each second."),
        slider("Longest", vr_ar_maxtime, 2.f, 120.f, 1.f, "%.0f s").help("A recording ends by itself after so long."),
        info(animrec::lastLine),
        header("Smooth"),
        action("Smooth Last", animrec::smoothLast)
            .help("Writes <name>.smooth.anim beside it: the jitter filtered out, and only the keyframes a spline needs to "
                  "stay within the tolerances (vr_ar_smooth <name>; Misc/quakevr/anim_smooth.py offline)."),
        slider("Jitter Filter", vr_ar_smooth_tau, 0.f, 0.1f, 0.005f, "%.3f s").help("Its time constant (0: none)."),
        slider("Position Tolerance", vr_ar_smooth_pos, 0.0005f, 0.02f, 0.0005f, "%.4f m"),
        slider("Angle Tolerance", vr_ar_smooth_ang, 0.1f, 10.f, 0.1f, "%.1f deg"),
        header("Preview"),
        action("Play Last", animrec::playLast)
            .help("On the flat-screen hands (a ghost in the headset), blended in and out of your own pose; vr_ar_play <name> "
                  "plays another."),
        action("Stop Playing", animrec::stopPreview),
        toggle("Smoothed File", vr_ar_play_smoothed).help("The recording's .smooth.anim when it has one."),
        cycle("Placed On", vr_ar_play_frame, {{0.f, "Body"}, {1.f, "Head"}})
            .help("Body: a look up or down leaves the hands where they were recorded on the body. Head: they follow it."),
        toggle("Mirror", vr_ar_play_mirror).help("Left to right: each hand plays the other's part."),
        toggle("Loop", vr_ar_play_loop),
        slider("Speed", vr_ar_play_speed, 0.1f, 2.f, 0.05f, "%.2fx"),
        slider("Blend", vr_ar_play_blend, 0.f, 1.f, 0.05f, "%.2f s").help("In from your own pose at the start, out at the end."),
        slider("Forward", vr_ar_play_x, -30.f, 30.f, 0.5f, "%.1f cm"),
        slider("Left", vr_ar_play_y, -30.f, 30.f, 0.5f, "%.1f cm"),
        slider("Up", vr_ar_play_z, -30.f, 30.f, 0.5f, "%.1f cm"),
        slider("Pitch", vr_ar_play_pitch, -90.f, 90.f, 1.f, "%.0f deg"),
        slider("Yaw", vr_ar_play_yaw, -90.f, 90.f, 1.f, "%.0f deg"),
        slider("Roll", vr_ar_play_roll, -90.f, 90.f, 1.f, "%.0f deg"),
        slider("Scale", vr_ar_play_scale, 0.5f, 1.5f, 0.01f, "%.2fx"),
    };
}

// Drawn in the world.
za::Vector<Item> pageDebugViews()
{
    return {
        row(opt::vr_menu_body_clone),
        slider("Body Clone Distance", vr_menu_body_clone_distance, 0.8f, 3.f, 0.1f, "%.1f m")
            .extend(0.5f, 5.f)
            .help("From your eyes to the image's."),
        cycle("Body Clone Side",
              vr_menu_body_clone_side,
              {{0.f, "Away from Main Hand"}, {1.f, "Left"}, {2.f, "Right"}, {3.f, "Straight Ahead"}})
            .help("Beside the menu panel, on this side; Straight Ahead: behind the panel (drawn over it)."),
        row(opt::vr_anim_surface),
        command("Retro Textures: List", "vr_retro_list")
            .help("vr_retro_list: prints each model drawn now with its retro textures kind (Graphics > Retro Textures), its "
                  "set and its skin's size, to the console."),
        command("Player's Walk Report", "vr_body_step_report")
            .help("vr_body_step_report: since the last time, the walk's counted steps a second, stride and the planted foot's "
                  "slide, the footstep sounds from the feet and from the old trigger, and how far the sounds were from the "
                  "drawn feet's touchdowns, to the console. Press it, walk, press it again."),
        command("Enemy Footsteps: Contacts", "vr_footstep_info")
            .help("vr_footstep_info: each biped seen so far with the frames its feet come down on, as read from its model, "
                  "to the console. vr_footstep_report: its steps heard, walking and running, and how far they were from the "
                  "drawn contact."),
        command("Flame Lights Info", "vr_flame_lights_info")
            .help("vr_flame_lights_info: the flamethrowers' stream lights now (Graphics' Flamethrower Lights): how many "
                  "flames were drawn last frame, the clusters they made, and each light's place, level and reach."),
        command("Lightstyle Rate (5 s)", "vr_lightstyle_rate 5")
            .help("vr_lightstyle_rate 5: for 5 s of game time, each animated lightstyle's steps a second (Quake's 10, "
                  "whatever the frame rate), its swing, changes a second and largest jump a frame, to the console (LSRATE "
                  "lines). Compare Soften Flickering Lights (Comfort) at 0 and on."),
        command("Fog Check", "vr_fog_check")
            .help("vr_fog_check: sets the fog at once at a thousand clock values, and checks a fade with the clock just "
                  "before it began: the fog drawn must be the one set, never NaN (the old division by a zero fade time "
                  "drew Arcane Dimensions' world black for a frame each time it sent its fog). Prints fogcheck: N passed, "
                  "M failed. The fog is put back."),
        command("Light Probe", "vr_light_probe")
            .help("vr_light_probe: the baked light at six points round you, as the map has it and as it is drawn with the "
                  "current Ambient Light and Light Contrast (128 is Quake's full light). The same numbers light a model "
                  "standing there: two settings, compared without looking."),
        row(opt::vr_debug_damage_numbers),
        row(opt::vr_debug_rope),
        row(opt::vr_debug_physics_shapes),
        toggle("Show Holster Zones", vr_holster_zones_show)
            .help("vr_holster_zones_show: every holster's and pouch's zone as a box: grey idle, blue with a gun in it, yellow "
                  "a candidate (a hand or its gun in it, another deeper), green where a hand is (holding a gun: where it "
                  "goes when let go); white dots: the hand and its gun's grip and body. Sizes: Immersion > Holster Zones."),
        toggle("Show Holster Item Boxes", vr_holster_zones_show_items)
            .help("vr_holster_zones_show_items: each zone's box as for a hand carrying an ammo box, a health box or a "
                  "backpack (vr_holster_zone_item_*), magenta, on you and on the menu's body clone."),
        command("Print Holster Zones", "vr_holster_zones_report")
            .help("vr_holster_zones_report: each zone's middle and size (units from the eyes) and how deep each hand's "
                  "points are in each (under 1: inside), the old spheres' share beside."),
        command("Check Equipment Anchor Headset", "vr_gear_anchor_test still; vr_gear_anchor_test verdict")
            .help("vr_gear_anchor_test still (Equipment Anchor, on Holster Calibration): with Headset, every holster and "
                  "pouch from where you stand now, leant, the hips turned and walked: each stays as far off your head "
                  "(passes: within 1 unit); the console shows each check."),
        toggle("Gear Upright Under Water", vr_gear_swim_upright)
            .help("vr_gear_swim_upright (also on Holster Calibration), for A/B: swimming, the holsters and pouches stay on "
                  "your real upright belt (on) or ride the tilted drawn body (off, as before). Knobs: Debug > Tunables, "
                  "\"Swim Gear\"."),
        command("Print Swim Gear", "vr_gear_swim_report")
            .help("vr_gear_swim_report: the body's pitch and its swimming share, the gear's upright share, and how far "
                  "the ammo pouch, the grenade pouch and each holster are from where Equipment Anchor Headset (your real "
                  "belt and chest) would put them, in units (about 3 cm)."),
        command("Check Gear Upright Under Water", "vr_gear_swim_test")
            .help("vr_gear_swim_test: the gear against your real belt with the body tilted as swimming, on and off, the "
                  "ease in and out, and Equipment Anchor Headset untouched; the console shows each check."),
        command("Print Holster Setup", "vr_holstersetup_report")
            .help("vr_holstersetup_report: whether Holster Setup runs (Options > Holster Calibration), "
                  "what is held, and each holster's and pouch's reach point (units from the eyes: forward, right, up) and size."),
        row(opt::vr_debug_hitzones),
        row(opt::vr_debug_disarm),
        row(opt::vr_knockdown_ledge_show),
        toggle("Show Directional Parry", vr_dirparry_debug)
            .help("vr_dirparry_debug: the directional parry's reading of each armed humanoid's swing (its blade, its "
                  "way, your parry line, the ideal, the score vs threshold, the angle, the contact distance), coloured "
                  "by the verdict, the last strike's held 3 s and printed. Settings: Combat > Parry and Bash, "
                  "Directional Parry."),
        slider("Enemy Melee Speed", vr_agrunt_melee_speed, 0.1f, 1.f, 0.05f, "%.2fx")
            .help("vr_agrunt_melee_speed: armed humanoids' melee swings and punches slowed (their whole timing: keys, "
                  "blow, parry window), for parry practice. 1: normal."),
        row(opt::vr_debug_hitzones_xray),
        command("Lay Bots Down", "vr_hitpose_test lie")
            .help("vr_hitpose_test lie: every bot lies down (a lying box, its eyes Flat Prone Eye over its feet) and "
                  "stays so, to look at a lying body's arms and Show Hit Zones' zones on them. Stand Bots Up: back up."),
        command("Stand Bots Up", "vr_hitpose_test stand").help("vr_hitpose_test stand: every bot laid down stands again."),
        row(opt::vr_agarmor_debug),
        cycle("Show Gadget Button",
              vr_debug_gadget_button,
              {{0.f, "Off"}, {1.f, "Its Hit Volume"}, {2.f, "And the Screen Tap"}, {3.f, "And Print Sync"}})
            .help("vr_debug_gadget_button: the wrist gadget's side button's hit volume (green ready, yellow pressed, red "
                  "cooling down) and your fingertip (the drawn index fingertip white, joined to the tuned one that "
                  "presses), its presses printed; And the Screen Tap: also bullet time's tap zone over the screen and the "
                  "striking volume (your hand's surface blue, the gun's butt orange, white on the zone); And Print "
                  "Sync: also prints each frame how far the zone is from the drawn gadget. The settings: HUD and Menus "
                  "> Wrist Gadget."),
        command("Press the Gadget Button", "vr_gadget_button_press")
            .help("vr_gadget_button_press: a press of the wrist gadget's side button without a fingertip (the light; "
                  "six quick ones open Doom, one closes it)."),
        command("Gear Lights Info", "vr_gear_lights_info")
            .help("vr_gear_lights_info: the gear lights' state, the side button's place and your fingertip's distance to "
                  "it, and the stealth AI's light on you now."),
        row(opt::vr_debug_hits),
        row(opt::vr_debug_melee_blades),
        row(opt::vr_agrunt_aim_exposed_show),
        row(opt::vr_agrunt_shotdisarm_debug),
        command("Edit Blade Shape (Main Hand)", "vr_bladeedit main")
            .help("vr_bladeedit: the main hand's weapon's melee blade shaped by hand (as Weapon Offsets > Edit Blade "
                  "Shape): its tip, near end, width, curve and head box. With the hand empty: the fist's blow line."),
        command("Pose Studio (Armed Humanoids' Grips)", "vr_posestudio")
            .help("vr_posestudio: the armed grunts' and enforcers' grips set by hand (as Armed Grunts > Grip Editor > "
                  "Drag Mode): walk up to one, grab its weapon or hand, move and turn it. vr_posestudio_report prints "
                  "its parts and grips."),
        command("Pose Studio: Live On/Off", "vr_posestudio_live")
            .help("vr_posestudio_live (the studio running: its panel's Live button): the armed humanoid shown fights in "
                  "place, its frames taped; Pause, scrub (a stick, or < 0.5 s >), Next Glitch, drag the key the readout "
                  "names at that frame. vr_posestudio_live_report prints the tape's playhead: its keys and the glitch "
                  "finder's measures."),
        command("Arena Wave Editor", "vr_waveeditor")
            .help("vr_waveeditor: the Survival Arena's waves made to order: any armed humanoid with any weapons and armour, "
                  "plain monsters, infection, counts and delays; saved as presets (quakevr/arena_waves), one chosen per "
                  "map and difficulty; Play from any wave. A window on a flat screen, a panel in a headset (either hand's "
                  "laser, its trigger the click, the stick the wheel). The game is held while it is open."),
        command("Rig Studio (Flat Screen)", "vr_rigstudio")
            .help("vr_rigstudio: the rigged humanoids' skeletons, skin weights, poses and animations edited on the desktop "
                  "screen, with Blender's mouse (docs/vr-port/RIGSTUDIO.md): a room, an armed grunt frozen in it, an "
                  "outliner, properties, a timeline with keys, new sequences QC can play. Flat screen only (start the "
                  "game with -flatscreenmode); vr_rigstudio_close closes it."),
        command("Rig Studio: Range of Motion (Authored Rig)", "vr_rigstudio;vr_rigstudio_rom on")
            .help("The Rig Studio with its Range of Motion window: the authored grunt rig (quakevr/rigs/vrgrunt.rig2.txt) "
                  "posed joint by joint within its limits (sliders, a limb dragged by its end, Sweep, Random Pose). Its "
                  "held weapons ride its hands (the right's weapon bone, the left hand) at their grip offsets. Flat "
                  "screen only."),
        command("Rig Studio: Test Weapons on the Authored Rig", "vr_rigstudio;vr_rigstudio_rom test weapon")
            .help("vr_rigstudio_rom test weapon: the subject on the authored rig at rest, an arm raised, a wrist bent, the "
                  "left arm, two random poses: each held weapon's grip read back from where it is drawn against its hand "
                  "bone's (within 0.5 units, 2 degrees), a screenshot each; the console says how many passed. Flat screen "
                  "only; pick a dual-wielding subject first (Subject menu) to test the left hand too."),
        command("Rig Studio: Test the Off Hand per Pose", "vr_rigstudio monster_vr_grunt 29;vr_rigstudio_test_offmodes")
            .help("vr_rigstudio_test_offmodes: the nail pistol grunt held in Carry, Aim, Run, Pickup and the Shove, each "
                  "pose's Off Hand set to Auto, On the Gun and Free in turn (on the gun, off it), then saved and read back "
                  "with Carry Free and On the Gun; every key put back after. The console says how many passed. Flat screen "
                  "only."),
        command("Rig Studio: Test Typing in the Fields", "vr_rigstudio;vr_rigstudio_test_typing")
            .help("vr_rigstudio_test_typing: keys, typed characters and clicks sent through the game's input loop into "
                  "the studio's text fields (a sequence's FPS typed, undone, cancelled; the Outliner's search typed; the "
                  "console's key): the console says how many passed. It makes a sequence 'typetest' (not saved). Flat "
                  "screen only; keep the mouse and keyboard still while it runs."),
        command("Rig Studio: Test the Crossbow Knight's Elbow", "vr_rigstudio monster_vr_dcrossbow;vr_rigstudio_test_xbowelbow")
            .help("vr_rigstudio_test_xbowelbow: AD's crossbow knight held in its Aim key: its right elbow's height with "
                  "the key as shipped and with its elbow pole cleared; the console says how many passed. Flat screen only."),
        command("Rig Studio: Test Keys on the Authored Rig", "vr_rigstudio;vr_rigstudio_test_rig2anim")
            .help("vr_rigstudio_test_rig2anim: the Timeline on the subject's rig (Grunt on the Authored Rig on and a map "
                  "loaded with it: the authored bones): load's chest and right upper arm keyed at frames 3 and 7, a "
                  "forearm bent past its hinge (held within it) and undone, the pose mirrored and undone, saved and read "
                  "back. It WRITES the subject's animation files (vr_rigdata_dir rigstudio_test first keeps them apart); "
                  "the console says how many passed. Flat screen only."),
        command("Weapon Studio (Flat Screen)", "vr_weaponstudio")
            .help("vr_weaponstudio: every weapon setting in one window on the desktop screen (the same store the Weapon "
                  "Offsets and Weapon Weights menus write, so the menus, the config file and the game all see it at "
                  "once): a slot picker over every weapon in use (its model, what my hands hold, what it copies), the "
                  "grips and finger bends, where the muzzle sits and where a shot goes, the crosshair, holsters, scale, "
                  "effects, and the weights (mass, damage, hits, throw). Over the game's own view it draws "
                  "the muzzle, its anchor, the shot line and the sight line with the angle between them: vr_weaponstudio_"
                  "align both prints it, vr_weaponstudio_align both apply lines the muzzle up with where the gun really "
                  "aims; the same window shows the weapon held by my hands and by an armed humanoid standing in front of "
                  "me. vr_weaponstudio_test ends on 'weaponstudio: N passed, M failed'. Flat screen only (start the game "
                  "with -flatscreenmode); vr_weaponstudio_close closes it, the game is held while it is open, and while its window is "
                  "open W A S D and Q E fly its drawn camera out of my eyes (Shift 3x; a middle-drag or an Alt+left "
                  "drag orbits it, the wheel zooms) so the weapon and both hands are seen from outside: my own walking "
                  "is paused for those frames and comes back when the window closes."),
        command("Check the Authored Grunt Rig", "vr_rig2_check")
            .help("vr_rig2_check: the authored rig swept through every joint's range, joint pairs and 1000 random poses: "
                  "see-through holes, flipped and collapsed triangles, sharp folds, stretch (the console; ends on "
                  "'rig2 check: N passed, M failed'). vr_rig2_check progs/vrgrunt.mdl 0 "
                  "envelope prints how far each joint turns cleanly."),
        row(opt::vr_agarmor),
        row(opt::vr_agarmor_pieces),
        row(opt::vr_agarmor_details),
        row(opt::vr_agarmor_hero),
        row(opt::vr_agarmor_emblem),
        row(opt::vr_agarmor_folds),
        row(opt::vr_agarmor_fold_depth),
        row(opt::vr_agarmor_clean),
        row(opt::vr_agarmor_bend),
        row(opt::vr_agarmor_pose_frame),
        row(opt::vr_agarmor_bridge_trace),
        command("Check the Elbow and Knee Leather", "vr_agarmor_bridge_check")
            .help("vr_agarmor_bridge_check [model]: each armed humanoid's elbows and knees swept through their range: the "
                  "leather's end rings on the plates' rows (and with one part worn alone), the skin between kept under it "
                  "(the console; ends on 'agarmor bridge check: N passed, M failed'). vr_agarmor_bridge_stats prints "
                  "its cost per frame since last asked."),
        command("Time the Elbow and Knee Leather", "vr_agarmor_bridge_bench")
            .help("vr_agarmor_bridge_bench [n]: the leather of each armoured body drawn now made n times (200) the fast "
                  "way and the old way (r_perf_off 524288): the time a body each way, and how many bodies' matrices "
                  "differ between the two (should be 0), in the console."),
        command("Check the Armour's Fit", "vr_agarmor_check")
            .help("vr_agarmor_check [model] [random poses]: the armour shells made twice (alike), closed, then measured on "
                  "the authored rig's rest pose, every joint near them swept and 200 random poses: body vertices inside "
                  "a plate and plate vertices inside the body, by neck, shoulders, waist and torso (the console; ends on "
                  "'agarmor check: N passed, M failed'). vr_agarmor_info prints their sizes."),
        command("Print the Authored Rig's Drawing", "vr_rig2_draw_info")
            .help("vr_rig2_draw_info: the Rig Studio's subject on the authored rig, as the renderer draws it beside its old "
                  "rig's .mdl: each model's vertices, triangles, skin and normal map, how often drawn last frame, the retro "
                  "textures' Quake skin size and lighting share (both must match: the same look)."),
        command("Print Blade Shape", "vr_blade_dump")
            .help("vr_blade_dump [slot]: the main hand's weapon's blade shape and tip as quakevr/data/weapons.txt lines (* changed)."),
        command("Print Fist Line", "vr_blade_dump fist")
            .help("vr_blade_dump fist: the empty hand's blow line (vr_melee_fist_*) as vr_cvars.inc lines (* changed)."),
        row(opt::vr_debug_hand_bones),
        row(opt::vr_debug_ledges),
        row(opt::vr_nav_debug),
        row(opt::vr_nav_debug_range),
        row(opt::vr_hull_holes_show),
        row(opt::vr_hull_holes_show_range),
        command("Print My Position", "viewpos")
            .help("Prints where you stand (your eyes' place and angles), to give a worker the place of a gap "
                  "you got through or anything else to look at."),
        command("Rebuild Gap Blockers Now", "vr_hull_holes_rebuild")
            .help("Finds the gap blockers again with the Close Gaps settings as they are now: saves the game "
                  "(holes_rebuild) and loads it (vr_hull_holes_rebuild)."),
        row(opt::vr_hull_holes_cells),
        row(opt::vr_hull_holes_cell),
        row(opt::vr_hull_holes_reach),
        row(opt::vr_nav_debug_class),
        command("Print Navmesh Info", "vr_nav_info")
            .help("vr_nav_info: the map's navmesh input (brushes, clip brushes, triangles) and each monster size class's "
                  "mesh: tiles, polygons, size, built or read from disk and how long it took; the paths found; the tiles "
                  "rebuilt round props and through the carved world's holes and craters, and their cost."),
        command("Print Navmesh Hash", "vr_nav_hash")
            .help("vr_nav_hash: one hash of the navmesh (its tiles, as doors, lifts and props left them) and one of the "
                  "monsters' paths, bit for bit: two runs of the same play print the same (determinism tests)."),
        command("Time the Chasers' Path Searches", "vr_nav_pathbench 20")
            .help("vr_nav_pathbench 20: the last 64 path searches of chasing monsters run 20 times each, by Detour's own way "
                  "and by Quake VR's faster one (the game's): the time a search each way and whether every result matched."),
        command("Print Chasers' Shared Searches", "vr_nav_sharestats reset")
            .help("vr_nav_sharestats reset: the chasers' path searches since the last press: how many a frame, full or shared "
                  "(chasers of a foe they can't reach share one search of their island), their time, why "
                  "they searched again (vr_nav_unreach_backoff_max's backoff), then starts the count again."),
        command("Crowd Stall Test (40 s)", "vr_nav_crowdtest 40")
            .help("vr_nav_crowdtest 40: every walker comes at you; each half second one moved under 8 units while over 128 "
                  "away is a stall, given its cause (a monster or a wall in the way, a ledge, in a wall, no chase...). The "
                  "console prints the causes by monster type; Show Navmesh 2 draws a post where each stalled."),
        command("Check Clip Brushes Block Paths", "vr_nav_cliptest")
            .help("vr_nav_cliptest: no navmesh polygon lies inside one of the map's clip brushes (the console; ends on "
                  "'nav cliptest: N passed, M failed')."),
        row(opt::vr_debug_hand_collide),
        row(opt::vr_debug_carry),
        row(opt::vr_debug_grab),
        row(opt::vr_debug_climb_feet),
        row(opt::vr_bodytrack_debug),
        row(opt::vr_bodytrack_debug_bones),
        command("Print Body Tracking Status", "vr_bodytrack_status"),
        command("Print Seated Status", "vr_seated_status")
            .help("vr_seated_status: seated play (Height and Hand Calibration > Seated Play): the lift, your head and the drawn "
                  "legs over the floor, the leg tracking's weights (0 seated) and where the holsters and pouches are on "
                  "the body."),
        command("Print Body Tracking Stats", "vr_bodytrack_stats")
            .help("vr_bodytrack_stats: the body's errors against the tracked one since the last reset, how far the arms "
                  "stretch while the elbows are fitted (1: the calibrated arm fits the tracked one), and per arm the elbow "
                  "fit (its weight, how often it met a limit) and how far the tracked wrist and shoulder are from ours."),
        command("Reset Body Tracking Stats", "vr_bodytrack_stats reset"),
        command("Record Body Tracking (10 s)", "vr_bodytrack_dump 10")
            .help("Writes 10 seconds of the raw tracked joints, the weights, the elbow fit and the body's joints to "
                  "bodytrack_dump.csv in the game folder (Misc/quakevr/bodytrack_dump_report.py sums it up)."),
        row(opt::vr_body_debug),
        cycle("Preview Crouch",
              vr_body_crouch_preview,
              {{-1.f, "Off"}, {0.f, "Standing"}, {0.25f, "Quarter"}, {0.5f, "Half"}, {0.75f, "Three Quarters"}, {1.f, "Full"}})
            .help("vr_body_crouch_preview: the Crouched Pose (Body) blended as if you crouched this deep, standing or not: "
                  "its offsets on the body, the holsters and the ammo pouch (the crouch itself as you are). Off: as deep "
                  "as you crouch. Not saved."),
        command("Print Crouched Pose", "vr_body_crouch_report")
            .help("vr_body_crouch_report: how much of the crouched pose (Body > Crouched Pose Offsets) the body takes now, "
                  "the pelvis, chest, shoulders and elbows, the holsters and the ammo pouch: units from your eyes, forward, "
                  "right, up."),
        command("Print Neck Bend", "vr_body_neck_report")
            .help("vr_body_neck_report: how far your body's neck bends off its chest now, degrees (forward, left): the "
                  "neck's skirt keeps it closed onto the torso at any bend (a gap there: tell us the pose)."),
        command("Print Holster Leg Bob", "vr_flat_holster_bob_report")
            .help("vr_flat_holster_bob_report: how far the walking legs carry the hip holsters and the ammo pouch now, "
                  "across and up and down (flatscreen: after Tunables > Flatscreen > Looks, Holster Bob Horizontal / "
                  "Vertical); the pouch and the right chest holster as drawn off the eye (Chest Holster Bob)."),
        command("Print Torso Direction", "vr_torso_report")
            .help("vr_torso_report: the head's yaw, the torso guess and its target, the hands' pull and weights."),
        command("Print Walking Direction", "vr_move_report")
            .help("vr_move_report: Move Towards' setting, the yaws of the head, the torso and the hands, and where you are walking."),
        row(opt::vr_debug_body_error),
        row(opt::vr_debug_body_heights),
        command("Mark Body Drift Here", "vr_body_error mark")
            .help("vr_body_error mark: measure the body's drift from where it stands now (stand straight, your feet where they "
                  "are to stay)."),
        row(opt::vr_debug_body_collide),
        command("Weapons Into the Walls", "vr_gun_wall_depth")
            .help("vr_gun_wall_depth: each hand's weapon as drawn (held by its handle, by a hotspot, anywhere, two-handed): "
                  "how deep it goes into the walls and floors, and how far they hold the hand out, in the console."),
        row(opt::vr_debug_hand_offset),
        open("Flashlight Zones: Flashlight - On a Gun or Head", pageIndex(pageFlashlightMounts))
            .help("Showing the flashlight zones is on Flashlight > On a Gun or Head."),
        command("Flashlight to Left Hand", "vr_flashlight_give left")
            .help("vr_flashlight_give left: the chest flashlight into the left controller's hand, as if gripped there (that "
                  "hand's grip lets go of it). Its buttons are then that controller's, with either Main Hand."),
        command("Flashlight to Right Hand", "vr_flashlight_give right").help("vr_flashlight_give right: the same, the right hand."),
        command("Clip Flashlight on Right Gun", "vr_flashlight_clip_gun right")
            .help("vr_flashlight_clip_gun right: the flashlight clipped on the gun in the right hand, from wherever it is "
                  "(left: the left hand's). Its place there: Weapon Offsets > Flashlight."),
        command("Clip Flashlight on Head", "vr_flashlight_clip_head right")
            .help("vr_flashlight_clip_head right: the flashlight clipped at your right temple, from wherever it is "
                  "(left: the left one)."),
        command("Flashlight Home", "vr_flashlight_home")
            .help("vr_flashlight_home: the flashlight back on the belt at once, from a hand, a gun or the head (the light "
                  "stays as it was)."),
        command("Flashlight Cord Info", "vr_flashlight_cord_info")
            .help("vr_flashlight_cord_info: in the console, the cord's last frame (Flashlight > Cord): its "
                  "length, its rings and triangles, a chain's links."),
        command("Flashlight Beam Cost", "vr_flashlight_beam_cost")
            .help("vr_flashlight_beam_cost: in the console, what shaping the visible beams in the air cost since the last "
                  "time (yours and the other players', Flashlight > Visible Beams): how many, microseconds and traces each."),
        command("Flashlight Bob Trace", "vr_flashlight_bobtrace 144")
            .help("vr_flashlight_bobtrace: in the console, over the next 144 frames (2 s), how far the torch's lens moved and "
                  "its beam turned against the view: its bob on the screen while you walk (Torch Beam Bob, "
                  "vr_flat_flashlight_bob)."),
        command("Wall Torch Flame Trace", "vr_walltorch_flametrace 144")
            .help("vr_walltorch_flametrace: in the console, over the next 144 frames (2 s), how far a held wall torch's flame "
                  "was drawn off the torch's head, and how far the drawn torch stood off where the game holds it (its bob "
                  "and lag) (Flame Follows Drawn Torch, vr_walltorch_flame_follow)."),
        command("Cell Cord Info", "vr_cellcord_info")
            .help("vr_cellcord_info: in the console, the cell cords (Weapons > Reloading > Cell Cords): each one's weapon, "
                  "its ends (the weapon's bottom, the pouch's cell), loose or plugged in, its length and rings."),
        command("Weapon Settings Inheritance", "vr_wofs_dump")
            .help("vr_wofs_dump: in the console, the weapon slots that inherit another's settings, and from which; "
                  "vr_wofs_dump <slot> ... prints every value a slot uses (\"<-n\": slot n's)."),
        command("Weapon Settings Check", "vr_wofs_check")
            .help("vr_wofs_check: in the console, that only looks of one model share settings (a weapon with a model of "
                  "its own has its own full set)."),
        command("Weapon Settings Edit Test", "vr_wofs_test")
            .help("vr_wofs_test: in the console, every weapon's every setting edited by each way (the pages' rows, the "
                  "posing mode, a hotspot, the reset) and read back on that weapon; all put back."),
        command("Held Object Slots", "vr_prop_dump")
            .help("vr_prop_dump: in the console, the held-object slots holding a model and how many of each one's "
                  "settings differ from their defaults; vr_prop_dump <slot> ... (or all) prints every value and its "
                  "default."),
        command("Monster Values", "vr_monster_dump")
            .help("vr_monster_dump: in the console, each monster classname of quakevr/data/monsters.txt (its width, "
                  "small gibs and ragdoll values) and how many differ from the file; vr_monster_dump <classname> ... "
                  "(or all) prints every value, its old setting's name and its default."),
        command("Monster Group Values", "vr_mgroup_dump")
            .help("vr_mgroup_dump: in the console, each monster group of quakevr/data/groups.txt (its Combat > Monster "
                  "Groups values) and how many differ from the file; vr_mgroup_dump <id> ... (or all) prints every "
                  "value, its old setting's name and its default."),
        command("Held Heads' Weights", "vr_prop_heads")
            .help("vr_prop_heads: in the console, each monster head's held-object slot, its Mass setting and what it "
                  "weighs (Mass -1: its share of its monster's ragdoll, an AD monster's as the class it is tuned as)."),
        command("Magnetic Holsters Info", "vr_magholster_info")
            .help("vr_magholster_info: in the console, each holster's bound weapon (Immersion > Magnetic Holsters): where it "
                  "is (holstered, held, away and how far), its chains and their links."),
        command("Magnetic Holsters: All Home", "vr_magholster_return")
            .help("vr_magholster_return: every bound weapon lying about flies back to its holster now (if it is empty)."),
        row(opt::vr_magholster_chain_log),
        command("Probe Flashlight", "vr_flashlight_probe menu")
            .help("vr_flashlight_probe: in the console, where the torch is, whether each hand is at it (lit, as the game "
                  "reads the hand, still), whether B/Y would clip it on the head or a gun, and the player's speed and turn."),
        row(opt::vr_debug_model_collide),
        row(opt::vr_foveated_debug),
        row(opt::vr_skin_edge_fill),
        row(opt::vr_temporal_debug),
        command("Print Reprojection Error", "vr_temporal_error")
            .help("vr_temporal_error: with Reprojection Test on, each eye's mean error of the last frame moved by the vectors, "
                  "against not moved (0-255), in the console."),
        row(opt::vr_parallax_debug),
        row(opt::r_showbboxes),
    };
}

// Debug > Ambient > Embers, Steam and Drips (ambfx, vr_amb_fx.cpp): the sources found on this map, the last frame's work, the goto
// rows and the test. (An "Ambient" debug page of its own for each effect would be three near-empty pages: one here.)
za::Vector<Item> pageDebugAmbientFx()
{
    return {
        info(ambfx::embersLine),
        info(ambfx::steamLine),
        info(ambfx::dripsLine),
        info(ambfx::scanLine),
        command("Print Info", "vr_amb_info")
            .help("vr_amb_info: this map's ember, steam and drip sources, the scan's time and memory, its hash (the same "
                  "on every machine), the last frame's work and the particles, drops and sounds made since."),
        command("Go to Lava Embers", "vr_amb_goto embers")
            .help("vr_amb_goto embers: you float (noclip) looking at the nearest lava ember source."),
        command("Go to a Torch's Embers", "vr_amb_goto flame 0")
            .help("vr_amb_goto flame 0: you float looking at the map's first torch flame."),
        command("Go to Grate Steam", "vr_amb_goto steam")
            .help("vr_amb_goto steam: you float looking at the nearest venting grate (it puffs now and then)."),
        command("Go to Slime Steam", "vr_amb_goto slime").help("vr_amb_goto slime: you float looking at the nearest slime wisps."),
        command("Go to Drips", "vr_amb_goto drips")
            .help("vr_amb_goto drips: you float looking at the nearest dripping ceiling and where its drops land."),
        command("Ambient Effects Test", "vr_amb_fx_test")
            .help("vr_amb_fx_test: loads e1m7, e1m1 and e1m4; each effect's sources found (the same hash on a second scan), "
                  "particles made at Medium, none Off, drops landing and heard. Its verdict in the console."),
    };
}

// Debug > Grass (grassmarks): the grass's tools (what grows on a texture: the Texture Tweaks window, vr_texstudio).
za::Vector<Item> pageDebugGrass()
{
    return {
        toggle("Grout Mask", "vr_grass_grout_show")
            .help("vr_grass_grout_show: a short magenta stub on every grout-line texel within 160 units of you, a green one "
                  "on each texel in a Grass mark's band (built where you stand as you turn it on)."),
        command("Test Texture Marks (start)", "vr_grass_marks_test")
            .help("vr_grass_marks_test: loads start and marks its grout floor, step by step (its own marks file, emptied "
                  "first): Never, Grout x2 density and height, Grass and its bands. Then vr_grass_marks_test verify after a "
                  "restart."),
        command("Grass: Info", "vr_grass_info")
            .help("vr_grass_info: this map's grass (Options > Display and Graphics > Grass): the chunks grown round you now "
                  "(blades, memory, the most so far, the streaming's ms), the whole map's blades and the textures it grew "
                  "on, what the last frame drew, its bend map (texels bent now, its memory, the last frame's shapes and "
                  "uploads) and blasts."),
        command("Grass: Print Bend Under Feet", "vr_grass_bend_info")
            .help("vr_grass_bend_info: where the grass's bend map is against you and what it holds under your feet (its "
                  "texel's age, push and crush), then the blade's angle there: a blade that does not bend says why."),
        command("Grass: Stream Test", "vr_grass_stream_test")
            .help("vr_grass_stream_test [map] [speed]: loads vrstart and runs you straight across its grass at 640 u/s: "
                  "the grass round you must be there every frame, the streaming's time small, the chunks kept few, each "
                  "the same as the whole map's. Its verdict in the console."),
        command("Grass: Hands Test", "vr_grass_hand_test")
            .help("vr_grass_hand_test [map]: loads e1m3 and moves the mock's hands over its grass: a hand swept through "
                  "the blades must push them aside and leave a wake, one pressed down a little crush, one over the tops "
                  "nothing, a shotgun dragged through them must bend them along its length. Its verdict in the console."),
        command("Grass: Print Hands", "vr_grass_hand_info")
            .help("vr_grass_hand_info: each hand's benders in the grass (the hand and what it holds), the shapes it "
                  "splatted last frame and its crush."),
        command("Grass: Watch Still Bodies' Grass", "vr_grass_bendwatch")
            .help("vr_grass_bendwatch [frames] [radius]: once every physics body within 200 u of you (crates, corpses, "
                  "ragdolls' limbs) lies still, the blade under each is watched for 288 frames: it must hold still (no "
                  "flicker or jitter). Its verdict in the console: steady or JITTER, the most a blade moved in a frame."),
        command("Grass: Verify Bend Map Bands", "vr_grass_bend_verify")
            .help("vr_grass_bend_verify [frames]: the next 300 frames' grass bends (the job pool's bands) are also "
                  "splatted the old way on one thread first and compared texel by texel. Walk or fight in grass; its "
                  "verdict in the console: PASS, or FAIL and how many texels differed."),
        command("Grass: Light Style Test", "vr_grass_style_test")
            .help("vr_grass_style_test [map]: loads e1m3; every blade must carry its floor's light styles; the style "
                  "most of its grass sits under is set dark, then bright: the grass must follow the floor's light under "
                  "it. Its verdict in the console. (vr_grass_lightstyle <style> <pattern> sets one by hand.)"),
        command("Grass: Shadow Bench", "vr_grass_shadow_bench")
            .help("vr_grass_shadow_bench [frames] [mode]: with your torch lit on grass (or the test lights below), the "
                  "frame's time with Grass Shadows off, then on (600 frames each; mode 1 Flashlight, 2 All Lights, "
                  "else the setting's), and the grass shadow passes' GPU time a frame. Its result in the console."),
        command("Grass: Shadow Test Lights", "vr_grass_shadow_testlights 3")
            .help("vr_grass_shadow_testlights [count] [radius] [height]: lasting explosion-coloured lights (3, radius "
                  "350) over the grass ahead of you, each its shadow (Grass Shadows: All Lights shows the grass's). "
                  "0 removes them."),
        command("Grass: Remove the Test Lights", "vr_grass_shadow_testlights 0"),
        command("Grass: Go to Grass", "vr_grass_goto land")
            .help("vr_grass_goto land: you stand on this map's first grass blade (noclip on: noclip 0 to walk through it)."),
        command("Grass: Go to Kelp", "vr_grass_goto water")
            .help("vr_grass_goto water: you stand on this map's first kelp under water, when it has some."),
        command("Grass: Go to Grout Weeds", "vr_grass_goto grout")
            .help("vr_grass_goto grout: you stand amid this map's most grout weeds (Advanced Settings > Graphics > Grass: "
                  "Grout Weeds on), when it has tiled floors."),
        toggle("Grass: Show the Bend Map", "vr_grass_map_show")
            .help("vr_grass_map_show: the blades dimmed and tinted by the bend map round you (2048 units across): red where "
                  "something crushes them, green where it pushes them, blue springing back past upright. Bodies, feet, props, "
                  "ragdoll limbs, shots and blasts are splatted into it each frame; what they leave springs back over "
                  "Bend: Recovery Time (Tunables > Graphics > Grass)."),
        toggle("Grass: Show the Burn Map", "vr_grass_burn_show")
            .help("vr_grass_burn_show: the blades dimmed, orange where fire burnt them: explosions, flames on the floor "
                  "(burning bodies, fireballs) and lava pools' edges. vr_grass_info prints the map (chunks, cells, MB)."),
        command("Grass: Burn Here", "vr_grass_burn_here")
            .help("vr_grass_burn_here [scale]: a rocket's burn on the floor 96 units ahead of you (Tunables > Graphics > "
                  "Grass: Burn rows). vr_grass_burn_clear: every burn gone."),
        command("Grass: Fire Info", "vr_grass_fire_info")
            .help("vr_grass_fire_info (console): what explosions set alight this map: cells caught, how many burn or wait "
                  "for the fire's front now. The same on every player's machine."),
        command("Grass: Burn Test", "vr_grass_burn_test")
            .help("vr_grass_burn_test [map]: loads e1m3, stands you on grass and burns round you: the burns where they "
                  "should be, the same whatever the order, sent to the GPU, the grass drawn lower; then regrowth. Its "
                  "verdict in the console."),
        command("Grass: Cut Here", "vr_grass_cut_here")
            .help("vr_grass_cut_here: a blade swept across the grass where you look, 4 over the floor: the stubs it "
                  "leaves, the clippings falling (Tunables > Graphics > Grass > Cut). Show the Burn Map tints the cuts blue; "
                  "vr_grass_cut_clear: every cut gone; vr_grass_cut_info prints the counts."),
        command("Grass: Cut Test", "vr_grass_cut_test")
            .help("vr_grass_cut_test [map]: loads e1m3, stands you on grass and sweeps a blade through it (and the axe in "
                  "your hand, slow and fast; flat screen: a swing): the cells it crossed cut to its height and nothing "
                  "else, Off cutting nothing, the clippings falling and gone, the grass drawn lower, the cut kept when you "
                  "go away and come back. Its verdict in the console."),
        toggle("Grass: Grout Mask", "vr_grass_grout_show")
            .help("vr_grass_grout_show: a short magenta stub on every grout-line texel within 160 units of you (built where "
                  "you stand as you turn it on): the lines the grout weeds grow on. vr_grass_grout_mask prints them."),
        toggle("Grass: Print Sound Events", "vr_grass_sound_debug")
            .help("vr_grass_sound_debug: each grass rustle and crush printed to the console (and each one dropped: too "
                  "quiet, too far, too many at once): who made it, where, how much grass, its speed and volume."),
        command("Grass: Blast Ring", "vr_grass_blast_ring")
            .help("vr_grass_blast_ring [radius]: a rocket's blast ring on the floor 96 units ahead of you: the grass it "
                  "reaches flattens outward and springs back (Advanced Settings > Graphics > Interactive Grass on)."),
        command("Grass: Walker Crossing", "vr_grass_walk")
            .help("vr_grass_walk [speed]: an unseen walker crosses the grass 80 units ahead of you, left to right: "
                  "watch the blades curve away from its feet and spring back behind it (Tunables > Graphics > Grass)."),
        command("Grass: Bend Trace", "vr_grass_trace")
            .help("vr_grass_trace [speed] [offset]: the walker crossing, and the bend of a blade 12 units past its path "
                  "printed every frame, then the most it moved in a frame and its most jolt (a stair step: a big jolt)."),
        command("Grass: Lift Trace (Jump)", "vr_grass_lift jump")
            .help("vr_grass_lift jump: stand on grass; once it is crushed under you, you jump on the spot and the "
                  "blade's angle is printed every frame till it stands: it springs back like a wake."),
        command("Grass: Lift Trace (Crate)", "vr_grass_lift crate")
            .help("vr_grass_lift crate: a crate dropped 64 units ahead onto the grass, once still, tossed straight "
                  "up: the angle of the blade it crushed printed every frame till it stands (remove: the crate removed, "
                  "as a gib or a ragdoll)."),
        command("Grass: Walk-Away Trace", "vr_grass_walkaway")
            .help("vr_grass_walkaway [speed]: stand on grass; a crate dropped 64 units ahead, once its crush holds, "
                  "you walk straight away from it: the blade's angle against your distance, printed every frame till "
                  "past the bend map's fade (its crush holds to about 810 units, gone by about 1020)."),
        command("Grass: Bodies Test", "vr_grass_bodies_test")
            .help("vr_grass_bodies_test [map]: loads vrstart in a game you host and checks that what bends the grass besides "
                  "you still does: a grunt standing on it, a crate resting on it and thrown, the grunt's ragdoll, a second "
                  "grunt's gibs, and another player when the game has one. Its verdict in the console."),
        command("Grass: Slide Test", "vr_grass_slide_test")
            .help("vr_grass_slide_test [noslide]: flatscreen play on a grassy map: from the grass sample you run "
                  "along the longest grassy lane and slide; the bend map along your path is counted (crushed on its line "
                  "and 11 units either side), then the view turns back down the trail. noslide: the same run, no slide."),
        command("Grass: Watch a Player's Slide", "vr_grass_trail_watch")
            .help("vr_grass_trail_watch [player] [old]: in multiplayer, the nearest other player's next slide on the "
                  "grass: his path as you see it counted as the slide ends (more than half "
                  "crushed) and a second later (a quarter still bent). old: the slide's body crush off meanwhile (his feet alone)."),
        command("Grass: GPU Probe", "vr_grass_probe")
            .help("vr_grass_probe [draws]: the next grass draws counted on the GPU and printed: blades, triangles, "
                  "fragments and the samples kept in the eye image (0 samples: nothing reached the image)."),
        command("Grass Test", "vr_grass_test")
            .help("vr_grass_test [grassy map] [plain map]: loads the grassy map, the plain one and the grassy one again; "
                  "checks every blade is on a floor of a matched texture (never a wall, sky or liquid), that the blades "
                  "at your feet bend and a blast's ring does, then that Grass off frees everything."),
    };
}

// Debug > Ambient > Cobwebs and Flies (ambwebs): their tools and numbers.
za::Vector<Item> pageDebugWebs()
{
    return {
        header("Cobwebs"),
        infoLine(qvr::ambwebs::pageLine, 0),
        infoLine(qvr::ambwebs::pageLine, 1),
        infoLine(qvr::ambwebs::pageLine, 2),
        toggle("Cobwebs: Show Them", "vr_amb_webs_show")
            .help("vr_amb_webs_show: every web drawn bright and opaque: green whole, red torn or burnt."),
        command("Cobwebs: Go to the Nearest", "vr_amb_webs_goto")
            .help("vr_amb_webs_goto [0 corner, 1 door frame, 2 beam gap]: you stand in front of the nearest web, "
                  "looking at it (noclip on: noclip 0 to walk)."),
        command("Cobwebs: Go to a Door Frame's", "vr_amb_webs_goto 1"),
        command("Cobwebs: Go to a Beam Gap's", "vr_amb_webs_goto 2"),
        command("Cobwebs: Tear the Nearest", "vr_amb_webs_tear_nearest")
            .help("vr_amb_webs_tear_nearest: the nearest whole web torn through its middle: watch the pieces flutter, "
                  "then hang (Tunables > Graphics > Ambient > Cobwebs: Tear rows)."),
        command("Cobwebs: Cut the Nearest Through Its Middle", "vr_amb_webs_cut_nearest 0")
            .help("vr_amb_webs_cut_nearest [off]: a blade's stroke through the nearest whole web (off: a share of its "
                  "size from its middle); through the middle it falls open, its pieces drift down (Tunables > Graphics "
                  "> Ambient > Cobwebs > Cut)."),
        command("Cobwebs: Cut the Nearest Off Its Middle", "vr_amb_webs_cut_nearest 0.5")
            .help("vr_amb_webs_cut_nearest 0.5: a cut half way out: a slit, the threads near it slack."),
        command("Cobwebs: Burn the Nearest", "vr_amb_webs_burn_nearest")
            .help("vr_amb_webs_burn_nearest: the nearest web set on fire from a corner: a glow runs across it, then it "
                  "is gone."),
        command("Cobwebs: Burn All Near", "vr_amb_webs_burn_nearest all")
            .help("vr_amb_webs_burn_nearest all [radius]: every web within 600 units of you set on fire at once (the "
                  "cost runs' many webs alight)."),
        command("Cobwebs: Info", "vr_amb_webs_info").help("vr_amb_webs_info: the map's webs, drawn, torn, cut, cost."),
        command("Cobwebs: Cut Bench", "vr_amb_webs_cut_bench")
            .help("vr_amb_webs_cut_bench [n]: the cost of a blade's swing against every web (2000 strokes, undone)."),
        command("Cobwebs: Loose Ends", "vr_amb_webs_anchors")
            .help("vr_amb_webs_anchors [n]: how many of the map's webs hang loose at an end (off the wall or the "
                  "ceiling over it), and where the first n are."),
        command("Cobwebs: Write the Texture", "vr_amb_webs_atlas")
            .help("vr_amb_webs_atlas: the webs' pictures (each kind at several sizes, at Texture Detail's pixels a "
                  "unit) written to webs_atlas.png in the game folder."),
        command("Cobwebs Test", "vr_amb_webs_test")
            .help("vr_amb_webs_test [map]: loads e1m2; webs placed in the open; a shot and your body tear them (it "
                  "stretches first); a blade cuts only the threads it crosses; Cut Off cuts nothing; the damage kept "
                  "when the webs are built again; an explosion burns one; the same webs again on a reload; Cobwebs Off "
                  "frees them. Verdict in the console."),
        header("Flies"),
        infoLine(qvr::ambflies::pageLine, 0),
        infoLine(qvr::ambflies::pageLine, 1),
        toggle("Flies: Show Them", "vr_amb_flies_show").help("vr_amb_flies_show: the flies drawn big and red."),
        command("Flies: Grunt Corpse Ahead", "god; notarget; vr_test_spawn 0; impulse 241; wait; wait; wait; vr_test_kill 1")
            .help("A grunt put ahead of you and killed: its flies come after Delay (Tunables > Graphics > Ambient > Flies)."),
        command("Flies Test", "vr_amb_flies_test")
            .help("vr_amb_flies_test [map]: loads e1m1, kills a grunt ahead: its flies come after the delay, stay round "
                  "it, scatter as you come near, settle, go with the corpse; a living monster and a corpse removed with "
                  "the toolgun leave no flies; Flies Off frees them. Verdict in the console."),
    };
}

// Debug > Ambient: a page each ambient effect.
za::Vector<Item> pageDebugAmbient()
{
    return {
        open("Light Shafts", pageIndex(pageDebugAmbShafts))
            .help("Light shafts and glows (Options > Display and Graphics > Light Shafts): stats, go to one, tests."),
        open("Dust Motes", pageIndex(pageDebugAmbMotes))
            .help("Dust motes and ash (Options > Display and Graphics > Dust Motes): stats, go to some, tests."),
        open("Cobwebs and Flies", pageIndex(pageDebugWebs))
            .help("Cobwebs and flies (Options > Display and Graphics > Ambient): counts and cost, show them, go to a "
                  "web, tear or burn one, a corpse for flies, their tests."),
        open("Moss", pageIndex(pageDebugMoss))
            .help("Hanging moss and roots (Options > Display and Graphics > Ambient): info, go to it, the texture you "
                  "aim at marked, burn, bench and test."),
        open("Embers, Steam and Drips", pageIndex(pageDebugAmbientFx))
            .help("Embers, steam and drips (Options > Display and Graphics > Ambient): their sources on this map, the "
                  "last frame's work, go to one, the test."),
    };
}

// Debug > Ambient > Moss (ambmoss; vr_amb_moss.cpp): its stats, the texture aimed at and its mark, its tools.
za::Vector<Item> pageDebugMoss()
{
    return {
        infoLine(qvr::ambmoss::pageLine, 0),
        infoLine(qvr::ambmoss::pageLine, 1),
        infoLine(qvr::ambmoss::pageLine, 2),
        command("Moss: Info", "vr_moss_info")
            .help("vr_moss_info: this map's faces looking down and their lips, the whole map's strands and their "
                  "hash, the chunks round you (strands, MB, the streaming's ms), the last frame's draws and pushers, "
                  "cuts and burns, and the textures it grows under (and why)."),
        command("Moss: Go to It", "vr_moss_goto 0")
            .help("vr_moss_goto [n]: you stand by a strand of the map's densest moss (n: the n-th densest chunk), "
                  "looking at it."),
        command("Moss: Go to the Next", "vr_moss_goto 3").help("vr_moss_goto 3: by the fourth densest chunk's moss."),
        toggle("Moss: Tint by Kind", "vr_moss_show").help("vr_moss_show: moss tinted green, roots orange, falling cut pieces red."),
        command("Mark Aimed Texture: Moss", "vr_moss_mark moss")
            .help("vr_moss_mark moss: the texture you aim at (menu closed) grows mostly moss under it (quakevr/ambient_moss.txt)."),
        command("Mark Aimed Texture: Roots", "vr_moss_mark roots").help("vr_moss_mark roots: mostly roots under it."),
        command("Mark Aimed Texture: Both", "vr_moss_mark both").help("vr_moss_mark both: moss and roots, half and half."),
        command("Mark Aimed Texture: Never", "vr_moss_mark never").help("vr_moss_mark never: nothing hangs under it."),
        command("Mark Aimed Texture: Auto", "vr_moss_mark auto")
            .help("vr_moss_mark auto: its line removed: what its name says (rock, brick, wood, dirt: yes; metal: no)."),
        command("Reload the Marks File", "vr_moss_marks_reload")
            .help("vr_moss_marks_reload: quakevr/ambient_moss.txt read again (edited by hand)."),
        infoLine(qvr::ambmoss::pageLine, 3),
        command("Moss: Near You", "vr_moss_near")
            .help("vr_moss_near [x y z] [radius]: the strands within 64 units of you: how many, burnt, cut, and the nearest."),
        command("Moss: Burn Here", "vr_moss_burn_here").help("vr_moss_burn_here [scale]: an explosion's burn 96 units ahead of you."),
        command("Moss: Bench", "vr_moss_bench 600")
            .help("vr_moss_bench [frames]: the moss's CPU and GPU time a frame over 600 frames, in the console."),
        command("Burning Growth: Info", "vr_burnfx_info")
            .help("vr_burnfx_info: the fires of burning grass, moss and webs heard and smoking now, how much burnt, the smoke "
                  "and embers made, and what they cost."),
        command("Burning Growth: Scene", "vr_burnfx_scene moss")
            .help("vr_burnfx_scene <moss|web|grass> [away] [side] [shots]: the mock headset's held torch burns the best lit "
                  "one near you, with a picture before, as it catches, as it burns and after."),
        command("Burning Growth Test", "vr_burnfx_test")
            .help("vr_burnfx_test [map] [x y z]: loads vrstart, takes a lit wall torch and holds it to moss, a cobweb and "
                  "grass: each burns, is heard and smokes, and the fire dies."),
        command("Moss Test", "vr_moss_test")
            .help("vr_moss_test [map] [map]: loads e1m3, e1m4 and e1m3 again: every strand under a face looking "
                  "down in open air, the same strands every time, drawn, cut, burnt; then Off frees it all. Its "
                  "verdict in the console."),
        command("Trees: Info", "vr_tree_info")
            .help("vr_tree_info: the trees' boughs pushed, cut and alight now, how much is burnt, and what they cost."),
        command("Trees: Burn the Nearest", "vr_tree_do burn").help("vr_tree_do burn: the nearest bough set alight at its tip."),
        command("Trees: Cut the Nearest", "vr_tree_do cut").help("vr_tree_do cut: a blade across the nearest bough."),
        command("Trees: As New", "vr_tree_fresh").help("vr_tree_fresh: every bough as at the map's load."),
        command("Tree Test", "vr_tree_test")
            .help("vr_tree_test [map]: loads vrstart: a bough pushed and springing back, cut, set alight, its fire climbing "
                  "its tree and no other, saved and loaded. Its verdict in the console (it writes tree_test.sav)."),
        command("Saved Marks: Info", "vr_savefx_info")
            .help("vr_savefx_info: the last save's grass, moss and cobweb marks (bytes, ms) and the last load's."),
        command("Saved Marks Test", "vr_savefx_test")
            .help("vr_savefx_test [map]: on e1m3 burns and cuts the grass, cuts and burns moss, tears and cuts webs, "
                  "saves, goes to e1m1 and loads: the same marks; an older build's save (no marks) loads fresh. Its "
                  "verdict in the console (it writes savefx_test.sav and savefx_old.sav)."),
    };
}

// Debug > Ambient > Light Shafts (vr_amb_shafts.cpp, vr_amb_motes.cpp).
za::Vector<Item> pageDebugAmbShafts()
{
    return {
        infoLine(qvr::ambshafts::statsLine, 0),
        infoLine(qvr::ambshafts::statsLine, 1),
        infoLine(qvr::ambshafts::statsLine, 2),
        command("Go to a Sun Shaft", "vr_amb_shafts_goto sun")
            .help("vr_amb_shafts_goto sun: you stand beside this map's strongest shaft of sunlight (the baked sun volume), "
                  "looking at it."),
        command("Go to a Torch", "vr_amb_shafts_goto torch")
            .help("vr_amb_shafts_goto torch [n]: beside a torch or flame: its glow, dust and ash round it."),
        command("Go to a Spot Light", "vr_amb_shafts_goto spot")
            .help("vr_amb_shafts_goto spot [n]: beside a spot light's cone (maps with spot lights only)."),
        command("Go to Lava", "vr_amb_shafts_goto lava").help("vr_amb_shafts_goto lava [n]: beside lava: its haze and ash rising."),
        command("Info", "vr_amb_shafts_info")
            .help("vr_amb_shafts_info [all]: what this map has (the sun's way and volume, torches, spots, lava, lamps), "
                  "the buffer's size, the build's time and hash; the last frame's draws, lit volumes and CPU time; the sources."),
        command("Rebuild", "vr_amb_shafts_rebuild")
            .help("vr_amb_shafts_rebuild: places the shafts and bakes the sun volume again now (after changing Sky: "
                  "Slant, Sun Yaw, Sun Size or the volume's rows in Tunables > Graphics > Ambient > Light Shafts)."),
        command("GPU Probe", "vr_amb_shafts_probe")
            .help("vr_amb_shafts_probe [views]: the next views' shaft draws counted on the GPU (samples kept)."),
        command("Test", "vr_amb_shafts_test")
            .help("vr_amb_shafts_test [map]: loads e1m5, checks the sun volume is baked and the same when baked again, the sun's way, "
                  "drawn beside its strongest shaft with dust lit in its light, a torch's glow with ash, your torch's beam full of dust that stays put as you turn (and the still lights' drifting slowly), "
                  "and Off drawing and keeping nothing. Its verdict in the console."),
    };
}

// Debug > Ambient > Dust Motes (vr_amb_motes.cpp): they float in the shafts' lit volumes.
za::Vector<Item> pageDebugAmbMotes()
{
    return {
        infoLine([](int) { return qvr::ambshafts::motes::statsLine(); }, 0),
        infoLine(qvr::ambshafts::statsLine, 1),
        infoLine([](int) { return qvr::ambshafts::motes::speedLine(); }, 0),
        command("Go to a Sun Shaft", "vr_amb_shafts_goto sun").help("vr_amb_shafts_goto sun: dust drifting in the sunlight."),
        command("Go to a Torch", "vr_amb_shafts_goto torch")
            .help("vr_amb_shafts_goto torch [n]: dust and grey ash rising round a torch."),
        command("Go to Lava", "vr_amb_shafts_goto lava").help("vr_amb_shafts_goto lava [n]: ash rising off lava."),
        command("Test", "vr_amb_shafts_test").help("vr_amb_shafts_test [map]: the shafts' and the motes' test (Light Shafts' page)."),
    };
}

// Printed as it happens (the console, and the wrist log), or a trace file written every frame.
za::Vector<Item> pageDebugLogging()
{
    return {
        row(opt::developer),
        header("Logs"),
        row(opt::vr_gore_sound_debug),
        row(opt::vr_bloodprints_debug),
        row(opt::vr_debug_bullettime),
        row(opt::vr_flashlight_flick_debug),
        row(opt::vr_revolver_twirl_debug),
        row(opt::vr_debug_chainsaw),
        row(opt::vr_debug_flame_wobble),
        row(opt::vr_debug_wallbuttons),
        row(opt::vr_debug_pose_check),
        row(opt::vr_debug_lift),
        row(opt::vr_debug_shots),
        row(opt::vr_debug_missiles),
        row(opt::vr_debug_throw),
        row(opt::vr_debug_angvel),
        row(opt::vr_debug_highlights),
        command("Frame Dump (60 s)", "vr_framedump 60 30")
            .help("vr_framedump <seconds> [fps] [name]: the window's frames as framedump/<name>/NNNNN.jpg, for a "
                  "recording without OBS (trailer/frames_to_video.py; TRAILER.md). vr_framedump 0 stops it."),
        row(opt::vr_debug_embed),
        row(opt::vr_debug_axestick),
        row(opt::vr_climb_debug),
        row(opt::vr_climb_debug_drawn),
        row(opt::vr_debug_hands),
        row(opt::vr_swim_debug),
        row(opt::vr_prone_crawl_debug),
        command("Low Ceiling Status", "vr_lowceil_status")
            .help("vr_lowceil_status: whether a low ceiling holds you where you are (1 lying, 2 crouched; vr_lowceil), "
                  "whether your eyes are past it, the view's darkness and blur, the message, your eyes' height over your "
                  "feet, the ceiling's and your box's. The test is Misc/quakevr/lowceil_test.py."),
        row(opt::vr_grapple_debug),
        row(opt::vr_debug_buttons),
        command("Restore Controller Bindings", "vr_bindings_reset")
            .help("vr_bindings_reset: the controller buttons' keys bound as Quake VR ships them again (quakevr/"
                  "vr_bindings.cfg: triggers fire, grips grab, A jumps...). For controls that act as a gamepad's (the left "
                  "trigger jumping, the grips changing weapons)."),
        row(opt::vr_foreign_configs),
        row(opt::vr_wounds_debug),
        row(opt::vr_drips_debug),
        command("Water Drips: Soak Everything Near", "vr_drips_soak")
            .help("vr_drips_soak: you, your hands and weapons and everything within 512 units soaked, as if just out of "
                  "the water: their drips, tapering off as they dry. vr_drips_info lists what is wet."),
        row(opt::vr_debug_grasp),
        row(opt::vr_debug_collect_fx),
        command("Check Last Pose", "vr_pose_check")
            .help("vr_pose_check: after the posing mode, how far what you set is from what you get. A weapon or hotspot: "
                  "hold it. In a holster: holster it there; each holster of that kind holding it is measured."),
        row(opt::vr_debug_physsound),
        row(opt::vr_debug_snd),
        row(opt::vr_debug_net),
        row(opt::vr_debug_ragdoll),
        row(opt::vr_debug_ragdoll_look),
        command("Print the Authored Rig's Arms", "vr_rig2_arms")
            .help("vr_rig2_arms: how the armed grunts' and enforcers' arms sat on the authored rig since it last printed; "
                  "vr_rig2_live_check how a live one's drawn mesh follows its frames, vr_rig2_frames its frames against "
                  "the joints' limits."),
        command("Print the Ragdolls' Drawing", "vr_ragdoll_draw_info")
            .help("vr_ragdoll_draw_info: each ragdoll drawn, the renderer's data for its skinned copy beside its .mdl's "
                  "(light, occlusion group, wounds, retro textures): the values that differ."),
        row(opt::vr_debug_ragdoll_gun),
        row(opt::vr_debug_ragdoll_wall),
        row(opt::vr_debug_deadanim),
        row(opt::vr_hit_react_debug),
        row(opt::vr_ragdoll_active_debug),
        row(opt::vr_debug_box3d),
        row(opt::vr_debug_debris),
        row(opt::vr_debug_crates),
        row(opt::vr_debug_arm),
        row(opt::vr_body_elbow_keep),
        row(opt::vr_body_elbow_catchup),
        row(opt::vr_debug_2h_grip),
        row(opt::vr_verbosebots),
        row(opt::vr_bot_freeze),
        row(opt::vr_debug_glstate),
        header("Trace Files (game folder)"),
        row(opt::vr_debug_grasp_trace),
        row(opt::vr_debug_weight),
        row(opt::vr_debug_lean),
    };
}

// The profiler and the memory log (moved from the Debug page).
za::Vector<Item> pageDebugProfiling()
{
    return {
        header("Profiling"),
        info(reflex::statusLine), // (flat-screen NVIDIA Reflex: on/off and its measured latency; vr_reflex.cpp)
        info(dlssfg::statusLine), // (flat-screen DLSS Frame Generation: its frames and the presents' spacing; vr_dlssfg.cpp)
        command("Reflex Latency in the Console", "vr_reflex_stats")
            .help("vr_reflex_stats: NVIDIA Reflex's state and, while on, the latency NVAPI measured over the last 64 frames: "
                  "from the frame's start to the GPU's end (the PC latency), to the present, and the GPU's render time."),
        command("Frame Rates in the Console (600 frames)", "vr_dlssfg_bench 600")
            .help("vr_dlssfg_bench: the next 600 frames timed (after 90 left out): drawn and shown frames a second (frame "
                  "generation's included), the time in the present and in Reflex's sleep, and the present thread's gaps. "
                  "Close the menu after choosing it (TEMPORAL.md 9b.5)."),
        row(opt::vr_perf_record),
        row(opt::vr_alias_prepass_world),
        command("Game Code Info", "vr_qc_cpp_info")
            .help("vr_qc_cpp_info: the game code (Quake/game, the C++ converted from QuakeC: docs/vr-port/QC_TO_CPP.md) "
                  "is built into the engine and runs every server call; prints its flavour (tests or release), the "
                  "built-in image's CRC and whether it runs (a mod that needs its own progs.dat is refused)."),
        command("Add 3 Big Test Lights", "vr_test_dlights 3")
            .help("vr_test_dlights 3: three lasting dynamic lights as big as an explosion's (radius 350), in a row 160 units "
                  "ahead: the cost of big lights on a still scene (vr_test_dlights <count> <radius> <distance>; 0 removes "
                  "them)."),
        command("Remove the Test Lights", "vr_test_dlights 0").help("vr_test_dlights 0: removes the test lights."),
        command("List the Dynamic Lights", "vr_dlights_list")
            .help("vr_dlights_list: every live dynamic light in the console: its key (who made it), radius, distance from "
                  "your eyes and colour."),
        command("List the Frame's Views", "vr_debug_views 1")
            .help("vr_debug_views 1: every scene view the next frame draws, in the console: what it is for (the window, a "
                  "splitscreen seat, an eye, the spectator camera, a view through a teleporter), where from, its size, "
                  "any drawn twice, and the views that drew the shadow maps (vr_debug_views <frames> for more frames)."),
        command("List the Frame's Render Passes", "vr_gl_passes 1")
            .help("vr_gl_passes 1: the next frame's framebuffer binds in the console, in order, each with the draws made "
                  "into it (and the profiler's scope at the bind with vr_profile on), the calls a tiler may end its render "
                  "pass at (compute, blits, buffer and texture updates) with their GL group, and its alias batches."),
        command("LRZ Probe: After the Clear", "vr_debug_lrz_probe 1")
            .help("vr_debug_lrz_probe n: at point n of each eye's scene (1 after the clear, 2 after the lenses' hidden "
                  "area, 3 after the opaque world and models, 4 after the sky, 5 at the end) a near magenta quad, then a "
                  "green one behind it that a tiler's early depth rejection kills whole (ovrgpuprofiler -t: LRZ Pixels "
                  "Killed). It covers the middle of the view while on."),
        command("LRZ Probe: Behind the Scene", "vr_debug_lrz_probe -5")
            .help("vr_debug_lrz_probe -n: at point n one quad far behind the scene (the picture kept): killed where the "
                  "scene's own draws wrote the low-resolution depth."),
        command("LRZ Probe: After Your Own Models", "vr_debug_lrz_probe 6")
            .help("vr_debug_lrz_probe 6 / 7 / 8: the quads after your own models drawn first, after the world and brush "
                  "models, or after opaque model batch vr_debug_alias_probe_at (vr_debug_alias_first and _count draw only "
                  "some batches; vr_debug_alias_lrz changes their state: questperf2)."),
        command("LRZ Probe: Off", "vr_debug_lrz_probe 0").help("vr_debug_lrz_probe 0: no probe quads."),
        command("Hide Gibs, Heads and Limbs", "vr_debug_hide_models \"gib,h_,#limb\"")
            .help("vr_debug_hide_models <parts>: alias models whose name holds any of the comma-separated parts are not "
                  "drawn in the eyes (gib, h_ and #limb: the gore). A cost found by leaving things out (the Quest's GPU "
                  "times one render pass as a whole)."),
        command("Show Every Model", "vr_debug_hide_models \"\"").help("vr_debug_hide_models \"\": every model drawn again."),
        row(opt::vr_profile_overlay),
        toggle("SpaceWarp Test Images", "vr_spacewarp_test")
            .help("vr_spacewarp_test 1: SpaceWarp's motion vectors and depth made every frame into the game's own images, "
                  "without a runtime that has it (the PC); vr_spacewarp_check prints what the left eye's hold (the walk "
                  "streams the world by, the held gun stays still)."),
        command("SpaceWarp: Depth Only", "vr_spacewarp_debug 1")
            .help("vr_spacewarp_debug 1: SpaceWarp (Quest) given no motion at all, its depth alone: a fault that goes away "
                  "with it is in the motion vectors. 2: no models' own motion; 4: no play-space delta; 0: as made."),
        command("SpaceWarp: As Made", "vr_spacewarp_debug 0")
            .help("vr_spacewarp_debug 0: SpaceWarp's motion vectors, depth and play-space delta all given (the default)."),
        command("Stick Turn Held (unworn tests)", "vr_debug_stick_turn 0.5")
            .help("vr_debug_stick_turn 0.5: the main stick held half right, as if pushed (an unworn headset's turning "
                  "tests); 0 lets go."),
        command("Stick Turn Let Go", "vr_debug_stick_turn 0").help("vr_debug_stick_turn 0: the stick's own push alone."),
        row(opt::vr_profile_csv),
        row(opt::vr_profile_hitch),
        row(opt::vr_profile_slow_ms),
        command("Foveate Scene Colours Only", "vr_gl_foveation_parts 1")
            .help("vr_gl_foveation_parts 1: Scene Foveation (the Quest's GPU) on the eyes' scene colours only."),
        command("Foveate Scene Colours and Depth", "vr_gl_foveation_parts 3")
            .help("vr_gl_foveation_parts 3: Scene Foveation on the eyes' colours and their depth/stencil (and 7: the "
                  "order-independent transparency targets too). A framebuffer the driver won't take turns it off."),
        command("Rig Lights Off the Walls (Quest)", "vr_rig_lights_world 0")
            .help("vr_rig_lights_world 0: under the ES profile's plain lights' loop (the Quest), the small lights of your "
                  "own gear (the guns' screens, the wrist gadget) light your hands and gear only, not the walls: cheaper "
                  "on the Quest (QUEST_OPTIMISATIONS.md 6zb). The look is the question; vr_rig_lights_world 1 (the default) undoes it."),
        command("Rig Lights on the Walls", "vr_rig_lights_world 1")
            .help("vr_rig_lights_world 1 (the default): the rig's small lights light the walls too."),
        row(opt::vr_gl_world_lit_reuse),
        row(opt::vr_gl_quake_dlights),
        row(opt::vr_gl_world_dlmap),
        row(opt::vr_gl_world_dlmap_coalesce),
        row(opt::vr_permdecal_table_ring),
        command("Verify Dynamic Lightmap Uploads", "vr_gl_world_dlmap_verify")
            .help("vr_gl_world_dlmap_verify: the dynamic light texture read back and compared with the copy its uploads "
                  "are sent from: 'same', or how many texels differ (an upload left out or misplaced)."),
        row(opt::vr_gl_world_dlmap_reach),
        row(opt::vr_gl_world_dlmap_rate),
        command("Print Dynamic Lightmap Info (Quest)", "vr_gl_world_dlmap_info")
            .help("vr_gl_world_dlmap_info: whether the dynamic lights are in the lightmap this frame, how many lights and "
                  "texel blocks, the CPU time of the last build, and the frames built and kept since the last print."),
        command("Capture Frame (RenderDoc)", "vr_renderdoc_capture")
            .help("vr_renderdoc_capture: a RenderDoc capture of the next frame (both eyes: the desktop window's present ends "
                  "the frame), after the delay below; the console and a message show the file's path. Only when the game "
                  "runs under RenderDoc (launched from it): else the console says so. The corner's Capture Frame button "
                  "and the toolgun panel's More page do the same."),
        row(opt::vr_renderdoc_delay),
        row(opt::vr_renderdoc_frames),
        row(opt::vr_renderdoc_hide_menu),
        command("RenderDoc Status", "vr_renderdoc_status")
            .help("vr_renderdoc_status: whether RenderDoc is attached, the captures taken and the last file's path."),
        toggle("OpenXR Timing Log", vr_xr_log_timing)
            .help("A line a second in quakevr/qvr_openxr.txt while VR runs: frames rendered or shown again, display periods "
                  "missed, each OpenXR call's time (xrWaitFrame, xrEndFrame, the images' acquire and release) and the "
                  "session's state (VISIBLE: the runtime's menu has the controllers)."),
        row(opt::vr_debug_runtime_menu),
        row(opt::vr_debug_window_unfocused),
        row(opt::vr_debug_mirror_vsync),
        row(opt::vr_debug_mirror_bgcap),
        row(opt::vr_debug_window_hidden),
        command("Minimize the Window", "vr_debug_window minimize")
            .help("vr_debug_window minimize: the desktop window really minimized (the taskbar brings it back; "
                  "vr_debug_window show)."),
        row(opt::vr_debug_frame_stall_ms),
        row(opt::vr_profile_detail),
        row(opt::vr_profile_glcalls),
        row(opt::vr_draw_merge),
        row(opt::vr_profile_gpu),
        row(opt::vr_profile_interval),
        row(opt::vr_dynres_test_load),
        cycle("Dynamic Resolution", vr_dynres, {{0.f, "Off"}, {1.f, "Headset Only"}, {2.f, "Mock Headset Too"}})
            .help("vr_dynres: 2 runs it on the mock headset too (tests); 1, the default, only with a real headset."),
        row(opt::vr_dynres_log),
        command("Print Dynamic Resolution Map Rules", "vr_dynres_rules")
            .help("vr_dynres_rules: the map's rule (the hub's lower floor, Arcane Dimensions' Render Scale cap; the "
                  "Quest's), and the floor and ceiling dynamic resolution uses now."),
        row(opt::vr_gl_markers),
        command("GL Debug Groups Report", "vr_gl_markers_report")
            .help("vr_gl_markers_report: the last frame's debug groups (console): how many were opened, the deepest "
                  "nesting, and whether the GL's group stack was back to empty at the frame's start."),
#ifdef QVR_TRACY
        command("Tracy Status", "vr_tracy_status").help("Connection, nesting, dropped zones and GPU query state."),
        command("Tracy Full Capture Preset", "vr_tracy_preset full")
            .help("Every Tracy detail on for a full capture: GPU passes, QuakeC functions, physics per edict, render "
                  "steps per model; memory events off (docs/vr-port/TRACY.md, \"Full capture\")."),
        command("Tracy Detail Off (Defaults)", "vr_tracy_preset off").help("Every Tracy detail cvar back to its default."),
        command("Tracy GPU Detail On", "vr_tracy_gpu_detail 1")
            .help("A GPU zone for every pass, per eye: depth pre-pass, world, brush entities, models, water, sky, "
                  "particles, decals, shadows, TAA, upscale, post, mirror, UI."),
        command("Tracy GPU Detail Off", "vr_tracy_gpu_detail 0"),
        command("Tracy Render Detail On", "vr_tracy_render_detail 1")
            .help("Zones for each model's draw steps (frame, light, instance, smoothing, motion): a few a model an eye."),
        command("Tracy Render Detail Off", "vr_tracy_render_detail 0"),
        command("Tracy Game Entry Zones On", "vr_tracy_qc_detail 1")
            .help("A zone named by the game function at each of the engine's calls into the game code (a think, touch, "
                  "use, spawn function, the player's pre/post think). The costly game functions (AI, damage, the armed "
                  "humanoids' thinks) have their own zones always."),
        command("Tracy Game Entry Zones Off", "vr_tracy_qc_detail 0"),
        command("Tracy Memory Detail On", "vr_tracy_memory_detail 1").help("Snapshot and allocation events for Zone, Hunk and Cache."),
        command("Tracy Memory Detail Off", "vr_tracy_memory_detail 0"),
        command("Tracy Physics Detail On", "vr_tracy_physics_detail 1")
            .help("A zone per server edict a tick, by its movetype: names what each costs, but inflates Server physics "
                  "by about 0.1 ms. The player's own physics is zoned always."),
        command("Tracy Physics Detail Off", "vr_tracy_physics_detail 0"),
#else
        command("Tracy Build Info", "echo Tracy requires the optional Release-Tracy build")
            .help("Build with Misc/quakevr/build_tracy.ps1 for external CPU/GPU captures. Normal builds compile Tracy out."),
#endif
        command("World Fragment Counts", "vr_world_fragments")
            .help("vr_world_fragments [passes]: over the next 16 opaque world passes, the pixels its depth pre-pass and its "
                  "shading run the shader on, and those the shading keeps, in the console (shaded/kept: the work spent on "
                  "hidden pixels; Parallax Depth Split on the Views page is the A/B)."),
        command("Model Fragment Counts", "vr_model_fragments")
            .help("vr_model_fragments [passes]: over the next 16 opaque model passes, each part's GPU time, vertices, "
                  "triangles, fragments and samples kept, in the console: the world's models (monsters, gibs, "
                  "corpses) and your own by part (hands, body, held, ...). On an NVIDIA GPU the fragments count as "
                  "the same whatever the draw order or the shader's discards: GPU time, not this count, shows the hidden "
                  "pixels' cost."),
        command("Log Next 3 Seconds", "vr_profile_gpu 1; vr_frame_log 270")
            .help("vr_frame_log <frames>: each frame's CPU time (its top scopes), GPU time (its top systems and the "
                  "particles') and the particles (live, within half a metre, how many views they cover, half size), in "
                  "the console and quakevr/profile/framelog_<date>_<time>.txt: press, then punch or burn; a single "
                  "event's cost. (It sets vr_profile_gpu 1: the GPU timed every frame until the game restarts.)"),
        command("Print Report", "vr_profile_report")
            .help("vr_profile_report: the last 5 seconds' table in the console (in qconsole.log with -condebug)."),
        command("Dump Profile", "vr_profile_dump")
            .help("vr_profile_dump: Performance Profile's report now, in the console and its CSV (quakevr/profile/profile_<map>_...)."),
        command("Edict Index Stats", "vr_edictindex_stats")
            .help("vr_edictindex_stats: the edict index (find() by classname and findflags() on monsters, clients, "
                  "items, lit torches and bodies step straight to the next match): its searches, rebuilds and edicts "
                  "read again since the last time."),
        row(opt::vr_findradius_grid),
        command("findradius Stats", "vr_findradius_stats")
            .help("vr_findradius_stats: QuakeC's findradius since the last time: calls a frame, how many went through "
                  "the area grid, its time a frame and a call, and with Check findradius on, the searches compared "
                  "with the walk and how many differed (0 expected)."),
        command("Item Think Verify: On", "vr_itemthink_verify 1")
            .help("vr_itemthink_verify 1: the pickups' thinks skipped as idle (a box at rest, nothing due) are made in "
                  "full anyway and checked to change nothing: a difference prints STOP in the console and stops the "
                  "skipping (sv_perf_off 262144: never skipped)."),
        command("Item Think Verify: Off", "vr_itemthink_verify 0")
            .help("vr_itemthink_verify 0: the idle pickups' thinks skipped again (a STOP lifted)."),
        command("Item Think Stats", "vr_itemthink_stats")
            .help("vr_itemthink_stats: the pickups' thinks since the last time: skipped as idle, made, verified, and "
                  "how many differed (0 expected)."),
        command("Server Tick Profile: Start", "vr_svtickprof start")
            .help("vr_svtickprof start: from now, where the server tick's time goes: each engine part, trace, link, "
                  "builtin and game function, its calls, own and inclusive time a tick."),
        command("Server Tick Profile: Print", "vr_svtickprof print")
            .help("vr_svtickprof print: the server tick's costliest parts since Start, by own time a tick (in the "
                  "console)."),
        command("Server Tick Profile: Stop", "vr_svtickprof stop")
            .help("vr_svtickprof stop: stops counting (Print still shows the window)."),
        row(opt::sv_fastpushmove),
        command("Pusher Search Stats", "sv_pushgrid_stats reset")
            .help("sv_pushgrid_stats: the pushers' grid since the last time: ticks it was built in, the pushes it "
                  "served and their entities each, and with Pusher Search on Check, the pushes compared with the "
                  "walk and the entities missed (0 expected)."),
        row(opt::sv_fte_hulltrace),
        command("Compare Hull Traces", "sv_hulltrace_compare")
            .help("sv_hulltrace_compare: 100000 seeded random moves through this map's point and player hulls, "
                  "traced by Quake's and by FTE's: how many differ, how many of each end inside solid, each one's "
                  "time."),
        command("Force Grab Search Stats", "vr_forcegrab_grid_stats")
            .help("vr_forcegrab_grid_stats: the force grab's target search (each hand, every frame, through the area "
                  "grid): the searches and the entities each tested since the last time."),
        row(opt::vr_gun_pieces_cache),
        command("Gun Shapes Stats", "vr_gun_pieces_cache_stats")
            .help("vr_gun_pieces_cache_stats: the guns' pieces this session read from the disk or cut, the files "
                  "written, and with Check on, how many were compared and differed."),
        command("Game State Hash", "vr_bench_statehash")
            .help("vr_bench_statehash: one hash of every entity's QuakeC fields (and which are in use), printed with the "
                  "server's time: the same script on two builds gives the same hash when a change left the game the same."),
        command("Trace Game State Each Tick", "vr_bench_statetrace statetrace.txt")
            .help("vr_bench_statetrace <file> | stop: the game state's hashes (whole, each field, each entity) after "
                  "every server tick into the file (here statetrace.txt in the game's folder): two runs' files "
                  "compared by statetrace_diff.py name the first tick, field and entity that differ."),
        command("Stop Game State Trace", "vr_bench_statetrace stop")
            .help("vr_bench_statetrace stop: closes the trace file and prints how many ticks it holds."),
        command("Ragdolls Hash", "vr_physics_hash ragdolls")
            .help("vr_physics_hash ragdolls: one hash of every ragdoll part's place, turn, velocity and spin, bit for "
                  "bit: the same script on two builds gives the same hash when a change left the ragdolls the same."),
        command("Server Random Seed", "sv_random_info")
            .help("sv_random_info: the seed the server's random numbers (QuakeC's random(), the monsters' turns) "
                  "started from at this map's load. sv_random_seed <that number> in the console before a map plays "
                  "its AI the same again (0, the default: the clock's, a new one each load); the client's effects "
                  "never move them."),
        command("Map Content Seed", "vr_map_seed_info")
            .help("vr_map_seed_info: the seed this map's crates and barrels, rocks and bricks, and armed enemies' weapons "
                  "and armour were dealt from (Gameplay > New Each Time; 0: the map's name alone, the same every time). "
                  "vr_map_seed <that number> in the console before a map deals the same again; -1 a new one even in a "
                  "test session (the mock headset, where it is otherwise off)."),
        command("Benchmark Capture (10 s)", "vr_bench_begin manual 10s")
            .help("vr_bench_begin manual 10s: the next 10 seconds' frame times (median, 95th and 99th percentiles, worst), "
                  "each GPU pass, the heap events and what there is, into quakevr/profile/bench/manual.json and a line in "
                  "the console (docs/vr-port/BENCHMARKS.md). Stand still and press it."),
        row(opt::vr_bench_profiler),
        row(opt::vr_shadow_layered),
        command("Check Layered Shadows", "vr_shadow_layered_check 20")
            .help("vr_shadow_layered_check 20: this frame's shadow maps drawn both ways 20 times, timed (draw calls, CPU and "
                  "GPU ms), then read back and compared texel by texel, in the console. Stand where shadows are."),
        command("Check Shadow Caster Set-up", "vr_shadow_layered_check 20 cache")
            .help("vr_shadow_layered_check 20 cache: this frame's shadow maps drawn with each caster set up again for every "
                  "light, then once a pass over the lights (as the game draws them), 20 times each, timed, then read back "
                  "and compared texel by texel, in the console. Stand where shadows are."),
        row(opt::vr_alias_eye_cache),
        row(opt::vr_wounds_budget),
        row(opt::vr_wounds_splash_budget),
        row(opt::vr_box3d_new_props_ms),
        row(opt::vr_box3d_gib_bullets),
        row(opt::vr_box3d_gib_sleep),
        row(opt::vr_box3d_gibs_awake_max),
        row(opt::vr_alias_cull_posed),
        row(opt::vr_alias_prepass_body),
        row(opt::vr_debug_head_pose),
        row(opt::vr_debug_head_pitch),
        row(opt::vr_debug_head_height),
        row(opt::vr_debug_armour),
        command("Monsters Up Close", "vr_debug_closeup 28 -24 28 10 34 -6 26 -6")
            .help("vr_debug_closeup: the four live monsters nearest you put along your view's forward, 26 to 34 units "
                  "ahead (questspikes4's up-close scene: three grunts and an ogre, Head Pitch 35, Head Height 1.0)."),
        command("Monsters' Share of the Eyes", "vr_debug_coverage")
            .help("vr_debug_coverage: how much of each eye the monsters' drawn triangles cover, in the console."),
        row(opt::vr_debug_hands_front),
        command("Lazy OIT Clear Stats", "vr_oit_stats")
            .help("vr_oit_stats: since the last time, the views with a translucent pass, how many drew something "
                  "translucent (water, slime, lava, a translucent model or particles) and how many skipped the clear."),
        row(opt::vr_shadow_setup_share),
        row(opt::vr_shadow_caster_cache),
        command("Check Kept Light Casters", "vr_shadow_layered_check 20 casters")
            .help("vr_shadow_layered_check 20 casters: this frame's shadow maps drawn with each dynamic light's exact world "
                  "casters, then with the wider set kept for a moving light, 20 times each, timed, then read back and "
                  "compared texel by texel, in the console. Stand where shadows are."),
        row(opt::vr_model_light_grid_show),
        command("Model Light Grid Info", "vr_model_light_grid_info")
            .help("vr_model_light_grid_info: the map's model light grid: its cells, probes, memory and build time, and how "
                  "much light its probes out of sight would add through thin walls, in the console."),
        command("Posed Box And Light Direction Info", "r_alias_posed_box_info; vr_model_light_dir_info")
            .help("r_alias_posed_box_info, vr_model_light_dir_info: since the last time, the ragdolls' and armour's boxes "
                  "kept while their bones held still against those made, and the models' light directions kept while "
                  "they and the doors held still against those traced (r_perf_off 32768 / 65536: the kept ones made "
                  "again and compared: those that differ should be 0), in the console."),
        command("Model Mesh Pools Info", "r_alias_pool_info")
            .help("r_alias_pool_info: the shared buffers that hold the models' vertices and indices (r_alias_pool 1, so that "
                  "the model batches are drawn without changing buffers): their blocks, use and free room, and how many of "
                  "this map's models are in them, in the console."),
        command("Model Light Grid Test", "vr_model_light_grid_test")
            .help("vr_model_light_grid_test: on this map, whether effects read what a model reads, and what each of the Light "
                  "Grid tuning constants and lit liquids does; a verdict in the console."),
        row(opt::vr_stereo_single),
        row(opt::vr_xr_foveation_bits_log),
        command("Single-Pass Stereo Info", "vr_stereo_single_info")
            .help("vr_stereo_single_info: whether the driver can, the frames drawn in a single pass since the last time "
                  "(and why not), the shaders made for it, in the console."),
        command("Multiview Shader Check", "vr_multiview_check")
            .help("vr_multiview_check: builds every shader's single-pass stereo version and lists any that fails and is "
                  "not on the known list, in the console (a hitch of a second or so)."),
        command("Load Times", "vr_startup_times")
            .help("vr_startup_times: where the start-up and the last map load spent their time (from the map command to its "
                  "first frame drawn: the stages, then the kinds of work across them), every load's total, and the last "
                  "session's quit (its stages)."),
        command("Simulate App Pause", "vr_debug_app_pause 2000")
            .help("vr_debug_app_pause: the game stops 2 s at once, as when the Quest puts it to sleep (the headset taken "
                  "off): Load Times then shows the wait on a line of its own, left out of the stages and the totals "
                  "(vr_startup_times_check tests it on a map load)."),
        command("Programs Made in Play", "vr_gl_play_compiles")
            .help("vr_gl_play_compiles: the GL programs compiled since the first map spawned, in the "
                  "console: each one made in play was a hitch at its first use (none expected); a map load's own are "
                  "marked."),
        command("Integrated GPU Check", "vr_igpu_test")
            .help("vr_igpu_test: the integrated/handheld GPU detection (the lighter first-start settings) tried on known "
                  "GL_RENDERER names, and its first-start pick on this game's settings (put back after), in the console."),
        infoLine(warmup::statusLine, 0),
        row(opt::vr_cache_warmup),
        row(opt::vr_cache_shipped),
        command("Clear Program Cache", "vr_program_cache_clear")
            .help("vr_program_cache_clear: removes the kept GL program binaries (cache/programs): the next start compiles "
                  "every shader again, as a first start does. vr_program_cache 0 turns the cache off."),
        command("Program Cache Test", "vr_program_cache_test")
            .help("vr_program_cache_test: makes the shaders again from a pack damaged five ways (cut short, garbled, "
                  "garbled with matching hashes, another file, empty) and set aside as after a crash: each is rebuilt; "
                  "an unfinished write's temp file swept; the verdict in the console (a few seconds)."),
        command("Disk Cache Test", "vr_disk_cache_test")
            .help("vr_disk_cache_test: the cache files on a test folder: read back the same, an older layout read, "
                  "eight kinds of damage an interrupted start leaves refused and written again, an unfinished write's "
                  "temp file swept; the verdict in the console (under a second)."),
        command("Clear Model Cache", "vr_model_cache_clear")
            .help("vr_model_cache_clear: removes the models' packed load products (cache/dequant, cache/skinedges): the "
                  "next loads make them again, as a first start does. vr_model_cache 0 / vr_mdl_dequant_cache 0 turn "
                  "them off; 2 makes them anyway and compares (vr_cache_info counts the differences)."),
        command("Disk Pack Test", "vr_disk_pack_test")
            .help("vr_disk_pack_test: the packs' layer on a test folder: records read back the same, a damaged record, "
                  "index, short and other-version pack each made again, a stale build not read, many packs merged; the "
                  "verdict in the console (under a second)."),
        command("Cache Info", "vr_cache_info")
            .help("vr_cache_info: each cached product (normal maps, gun pieces, hulls, occlusion, dequantised poses, rigs): its "
                  "setting, files and size on disk, and this session's reads, misses (in play: the gaps the loads didn't "
                  "prepare), writes and checks; then the warm-up's progress."),
        row(opt::vr_probe_kinds),
        row(opt::vr_probe_test_spawn),
        row(opt::vr_keep_item_boxes),
        row(opt::vr_campaign_keep_models),
        command("Kept Models Info", "vr_model_keep_info")
            .help("vr_model_keep_info: how many models the last campaign switch kept, of how many, and the time its check "
                  "took; the item boxes kept across maps, their loads and the last check (console)."),
        command("Decoded Image Cache Info", "vr_image_cache_info")
            .help("vr_image_cache_info: the images kept, their size, and since the start how many were found there and how many "
                  "decoded (console). vr_image_cache_clear empties it."),
        row(opt::vr_texture_prefetch),
        command("Textures Decoded Ahead Info", "vr_image_prefetch_info")
            .help("vr_image_prefetch_info: the images the last loads read ahead, how many the loads took (and decoded "
                  "themselves: no worker had come to them), how many they didn't ask for (console)."),
        row(opt::vr_tex_mips_jobs),
        command("Texture Upload Check", "vr_tex_upload_check")
            .help("vr_tex_upload_check: every 2D texture's levels read back from the driver and hashed, with their count "
                  "(console): load the same map with each upload way, the sums must match."),
        header("Particles' Fill"),
        toggle("Skip Hidden Particles", vr_particle_saturate)
            .help("vr_particle_saturate: in dense effects the particles are composited in reverse order into a layer of "
                  "their own, and where it is already opaque the ones under it are skipped (the same image within a "
                  "level of rounding). Off: each blended into the scene in turn, to compare with GPU Timing on."),
        row(opt::vr_particle_saturate_cover),
        row(opt::vr_particle_saturate_batches),
        row(opt::vr_particle_saturate_opacity),
        row(opt::vr_debug_particle_waste),
        command("Blood by Emitter", "vr_blood_emitters")
            .help("vr_blood_emitters: the blood particles each emitter made since the last reset (hit blood, trails, "
                  "gib trails, mist, drips, specks, droplets), and how many within 48 units of the eye (where Thinner "
                  "Blood Nearer works). In the console, vr_blood_emitters reset starts again."),
        command("Particle Fill Waste Report", "vr_particle_waste_report")
            .help("vr_particle_waste_report: since the last report, the particles' shaded fragments and the share that "
                  "were invisible or faint, by texture, for all of them and for the big ones (console)."),
        row(opt::vr_particle_threads),
        row(opt::vr_particle_halfres_force),
        row(opt::vr_particle_halfres_upsample),
        header("Server Tick"),
        row(opt::host_fixedtick),
        command("Server Tick Stats", "host_tickstats")
            .help("host_tickstats: the server's ticks since the last press (console): ticks a second, their lengths, how "
                  "many each frame ran (the last 48 frames as digits), Box3D's steps. Press it, play a while, press it again."),
        header("Threads"),
        row(opt::vr_jobs_parallel),
        row(opt::snd_mixasync),
        slider("Sound Paint Left to the Pool", snd_mixasync_lead, 0.f, 1.f, 0.1f, "%.1f")
            .help("snd_mixasync_lead: the frame's own sound paint left to the pool's mix while the sound already painted "
                  "leads the device by 60% of the mix-ahead or more (a long frame still paints at once): the spatial audio's "
                  "reverb (~2 ms on the Quest) no longer lands on the main thread every few frames. 0: both paint, as "
                  "before (the same sound). Sound Mix Stats counts the paints left to the pool."),
        toggle("Sounds Started After the Mix", snd_deferstarts)
            .help("snd_deferstarts: a sound started while the pool's mix runs waits for the next join (before the next "
                  "mix: the same samples) instead of making the frame wait for the mix (4-11 ms on the Quest in a gore "
                  "burst: the gore's sounds and the gadget's chime came just after the mix began). Off: every start "
                  "waits, as before. Sound Mix Stats counts those queued."),
        toggle("Loaded Sounds' Precaches Don't Wait", snd_precachenowait)
            .help("snd_precachenowait: a precache of a sound already loaded (a monster spawned mid-game, the VR "
                  "effects' own sounds) only looks it up instead of making the frame wait for the pool's mix (4-8 ms "
                  "on the Quest in a fight). Off: every precache waits, as before. Sound Mix Stats counts them."),
        slider("Trace Sound Mixes Over (ms)", snd_mixtrace, 0.f, 20.f, 1.f, "%.0f")
            .help("snd_mixtrace: every sound mix and every wait for one of at least this many milliseconds printed to "
                  "the console with what it was made of (the sound painted, the voices, who ran them, its thread's CPU "
                  "time and preemptions, the pool's jobs). Sound Mix Stats lists the longest. 0: off."),
        slider("Sound Clock From Frames (Hz)", snd_testclock, 0.f, 144.f, 72.f, "%.0f")
            .help("snd_testclock: a test's clock for the sound mix, counted from the frames run instead of the sound "
                  "device (72 with the test runs' fixed frames): the same script then paints the same samples in every "
                  "run, so two builds' mixes can be compared sample for sample. 0, the default: the device's clock."),
        slider("New Spatial Voices a Paint", vr_snd_voice_starts, 0.f, 64.f, 1.f, "%.0f")
            .help("vr_snd_voice_starts: at most this many new spatial voices start in one paint (a frame's mix); a burst "
                  "over it (a crowd waking) starts over the next paints, none held more than two. 0: all at once."),
        command("Spatial Voice Start Stats", "vr_snd_voice_starts_stats reset")
            .help("vr_snd_voice_starts_stats: since the last press, the new voices started and held back, the longest "
                  "held, and the spatial mix's paints: their time, the worst one's voices, a voice's cost."),
        command("Sound Mix Stats", "snd_mixstats reset")
            .help("snd_mixstats: the pool's mixes since the last press (their time, the main thread's waits for them and "
                  "where), the underruns (the device past what was painted: a glitch) and the least mix-ahead left."),
        command("Sounds Cut Off", "snd_cutoffs")
            .help("snd_cutoffs: how many sounds still playing a new one cut off since the start (on their entity's own channel, "
                  "or for want of a free one), and how many were yours. snd_cutoffs reset zeroes them."),
        command("Log Sounds Cut Off", "snd_cutoffs log")
            .help("snd_cutoffs log: each sound cut off from now on printed to the console, with the one that cut it (again: stops)."),
        row(opt::vr_zone_threadcheck),
        row(opt::vr_hitmodel_cachestress),
        row(opt::vr_jobs_threads),
        row(opt::vr_xr_thread_hints),
        command("Thread CPU Times", "vr_threads_info; vr_threads_info reset")
            .help("vr_threads_info (Linux, the Quest): every game thread's CPU time since the last press, the core it "
                  "last ran on and its scheduling (console). Nothing on Windows."),
        row(opt::vr_box3d_threads),
        command("Prop Hull Stats", "vr_physics_hull_stats")
            .help("vr_physics_hull_stats: the props' and actors' hulls made this session, their main thread time, the "
                  "slowest, how many were built ahead on the thread pool and taken (console)."),
        row(opt::vr_box3d_workers),
        row(opt::vr_box3d_threads_bodies),
        row(opt::vr_ragdoll_self_pairs),
        row(opt::vr_box3d_mesh_ghosts),
        command("Physics Step Time", "vr_physics_steptime")
            .help("vr_physics_steptime: Box3D's step time a frame since the last time (average, median, 95th and 99th "
                  "percentiles, worst, ms), the awake bodies and its threads. Run it, play, run it again."),
        command("Physics Step Time by Awake Bodies", "vr_physics_steptime bins")
            .help("vr_physics_steptime bins: the same, then the frames by how many bodies were awake as they began (the "
                  "median and 95th percentile of each range: where threads pay, against Physics Threads From) and Box3D's "
                  "own profile (collide, solve and its stages). Misc/quakevr/box3dmt/pilebench.py runs it over the piles."),
        command("Spawn a Big Prop Pile", "vr_physics_bigpile")
            .help("vr_physics_bigpile [count] [distance] [rocks | bricks | crates | mixed]: Pile Size rocks and bricks "
                  "ahead of you in leaning columns that topple into a pile: more awake bodies than Physics Threads From "
                  "while they fall (Physics on Threads at work). Physics Step Time before and after gives the step's "
                  "time. More piles, a wall of crates and Clear the Piles: Debug > Tests > Physics Stress."),
        command("Thread Pool Info", "vr_jobs_info")
            .help("vr_jobs_info: the pool's workers and what it has run (tasks, loops, the chunks each side took)."),
        command("Thread Pool Sites", "vr_jobs_sites")
            .help("vr_jobs_sites: each shared-out loop's calls, how many split between threads, its items, the chunks "
                  "the caller and the helpers took, and the caller's time a call (average, worst). Then Reset Sites "
                  "and play to see one scene's."),
        command("Thread Pool Sites Reset", "vr_jobs_sites reset")
            .help("vr_jobs_sites reset: every loop's counters back to zero (Thread Pool Sites counts from here)."),
        command("Ragdoll Hand Probe", "vr_ragdoll_hand_probe")
            .help("vr_ragdoll_hand_probe: each hand holding a ragdoll's limb: the limb's lag, the hand drawn off its "
                  "controller onto it, its palm and fingertips from the limb's mesh (cm), the fingers that met it; in a "
                  "tug-of-war, the drawn hand and the controller to its grab on the weapon as drawn, the palm off the "
                  "weapon's surface, the index finger's curl."),
        command("Flat Grab Hands: Re-pose Probe", "vr_flat_grab_repose_probe")
            .help("vr_flat_grab_repose_probe: each hand laid on what it holds with Grab / Pull, since this last ran: the "
                  "frames, the better places it moved to (vr_flat_grab_repose), its wrist's bend at most, its palm's facing "
                  "away from you, its palm off the surface, a frame's move and turn on the thing at most. Then cleared."),
        command("Flat Grab Hands: Re-pose Now", "vr_flat_grab_repose_probe move")
            .help("vr_flat_grab_repose_probe move: each laid hand moves to the best other place round its hold at once, "
                  "however little better (eased as any move: to see the ease)."),
        command("Armed Humanoids: Weapon Holds Report", "vr_agholds_report")
            .help("vr_agholds_report: each armed humanoid drawn lately, its weapon and its hands on it (one-handed, two: the "
                  "off hand on its second grip or cupping the other), what the Weapon Holds asked; vr_agholds_info the "
                  "settings' table."),
        command("Armed Humanoids: Arm Pose Slots", "vr_agrunt_armpose_check")
            .help("vr_agrunt_armpose_check: the armed humanoids drawn now and posed (their arms on their weapons), the "
                  "arm pose slots live, the drawn ones' messages that found no slot since the last check (their arms "
                  "stuck as the frames have them: should be 0) and the slots taken from undrawn ones."),
        toggle("Armed Humanoids: Arms' Warm Start", vr_agarms_warm)
            .help("vr_agarms_warm: a free hand's or fist's refinement started from last frame's forearm turn (1 or 2 solves, "
                  "not up to 4), settled fully: its hand's turn differs from the full search's (which stops short) by up to ~25 "
                  "degrees; off: from the goal's turn every frame, as before."),
        toggle("Armed Humanoids: AD Crossbow Knight Arms Retargeted", vr_agarms_retarget)
            .help("vr_agarms_retarget: the crossbow knight's weapon holds moved so one AD Knight pose key bends his elbows "
                  "as it bends the death guard's (his right forearm is shorter in AD's mesh); off: the key's places as they "
                  "are, his elbows straighter."),
        toggle("Armed Humanoids: Rig-Derived Base Pose", vr_agpose_rigbase)
            .help("vr_agpose_rigbase (rigauto3): the base pose under the pose keys takes each kind's shoulders, arms and rest "
                  "grips from its rig (the grunt's grips carried to it as a share of each arm's reach, its chest's forward "
                  "clearance); off: the numbers typed per kind, as before. His keys are tuned on the typed ones."),
        slider("Monsters' Thinks Spread over Frames", vr_think_spread, 0.f, 32.f, 1.f, "%.0f")
            .help("vr_think_spread: a server frame runs at most 12 monsters' thinks; the rest wait a frame (each at most "
                  "vr_think_spread_frames, 4) and run at that frame's time: a crowd woken together (a shot's noise) no "
                  "longer thinks all on one frame every 0.1 s (hip1m1's 69: QuakeC 11-14 ms on every 7th frame on the Quest). "
                  "0: every due think in its frame, as before."),
        command("Monsters' Thinks a Frame", "vr_think_spread_stats reset")
            .help("vr_think_spread_stats: the server frames since the last press: monsters' thinks a frame (median, 90th "
                  "percentile, most), the other thinks a frame, the thinks that waited."),
        toggle("Ambient Occlusion: Occluders on Job Threads", vr_ao_jobs)
            .help("vr_ao_jobs: the frame's occluder candidates (a shape round each visible model) gathered on the job "
                  "threads; your body, armour, reacting models, brains and flames after, on the main thread (the same "
                  "occluders: vr_ao_hash); off: all on the main thread, as before."),
        command("Ambient Occlusion: Occluders' Hash", "vr_ao_hash")
            .help("vr_ao_hash: the chosen occluders' hash over the frames since the last (compare it with Occluders on "
                  "Job Threads off: the same)."),
        cycle("Models: Set-up on Job Threads", vr_alias_jobs, {{0.f, "Off"}, {1.f, "On"}, {2.f, "On, Checked"}})
            .help("vr_alias_jobs: each animated model's light direction, light grid reading and transform (its frame "
                  "and move lerps, its matrix) worked out ahead on the job threads, then taken as the main thread sets the models up (the same rows: Models' Rows Hash); "
                  "Checked: worked out again on the main thread and compared (the counts in Models' Rows Hash); off: "
                  "all on the main thread, as before."),
        command("Models' Rows Hash", "vr_alias_rows_hash")
            .help("vr_alias_rows_hash: the first call starts hashing the animated models' instance rows; each next one "
                  "prints their hash since the last, the lists set up ahead and the parts taken (and checked)."),
        command("Armed Humanoids: Poses Made Again", "vr_agarms_pool_check")
            .help("vr_agarms_pool_check: for 72 frames each armed humanoid's bones as the job threads laid them are made "
                  "again alone and compared byte for byte; prints how many differ (none should)."),
        command("Armed Humanoids: Arms' Solve Time", "vr_agarms_cost")
            .help("vr_agarms_cost: the arms' solves since the last (one armed humanoid's arms a frame): how many, us each."),
        command("Armed Monsters' Weapons: Drawn vs Server", "vr_agrunt_weapon_probe")
            .help("vr_agrunt_weapon_probe: each armed monster's held weapon as drawn (on its drawn hands) against where the "
                  "server has it (what your grabs and a tug's hold use): cm and degrees apart; NOT DRAWN when last frame "
                  "left it out (not in the frame's entities, no or another model, hidden, far off), and why."),
        command("Grip Fit: Last", "vr_grip_fit_last")
            .help("vr_grip_fit_last: the last grip fit (Keep Fingers Out of Props): the drawn hand's overlap with the prop "
                  "before and after (the fingers apart), the move, its time; then the worst case timed 1000 times."),
        command("Grip Fit: Drawn Hand", "vr_grip_fit_drawn")
            .help("vr_grip_fit_drawn: each hand holding a prop, as drawn now: how many of its mesh's points are in the "
                  "prop's shape and how deep (cm), the hand and the fingers apart."),
        command("Grasp Sweep", "vr_grasp_sweep 5")
            .help("vr_grasp_sweep: each hand's grasp solved every way at 7 places, each on the pool and on one thread (the "
                  "same, to the last bit?), and the afresh solve timed both ways. Long output."),
        header("Memory"),
        row(opt::vr_memstats_log),
        row(opt::vr_memstats_glscan),
        row(opt::vr_memstats_log_gpu),
        command("Print Memory Now", "vr_memstats")
            .help("vr_memstats: video and system memory, the textures and models loaded, the frame times since the last one."),
        command("Video Memory Report", "vr_vram_report diff")
            .help("vr_vram_report [diff] [csv] [all]: the game's GPU memory by category (eye targets, post effects, world, "
                  "lightmaps, model skins, text screens, wounds, buffers...) from every GL object's own size, against "
                  "Windows' count for the process and the other programs (SteamVR, Virtual Desktop). diff: what was made "
                  "and freed since the last report (a leak: a group that keeps growing). csv: every object to quakevr/profile."),
        command("Allocation Sites", "vr_alloc_sites 300")
            .help("vr_alloc_sites [frames] [lines] [peak]: the main thread's C++ and C heap events over the next 300 frames by where they "
                  "were asked for (the commonest first: a frame's, the place, its caller) in the console. To find the buffers "
                  "a frame makes and frees. Includes kinds and requested bytes. Set peak to 1 for the busiest frame's stacks. Tracing affects timings."),
        command("Heap Allocator", "vr_heap")
            .help("vr_heap: what serves malloc/free and new/delete (mimalloc; the C runtime's with -nomimalloc), the "
                  "process's working set and commit, mimalloc's reserved and committed memory, pages, threads and arenas."),
        command("Heap Statistics", "vr_heap stats")
            .help("vr_heap stats: mimalloc's own statistics table and options in the console. Long output."),
        command("Physics Memory", "vr_physics_mem")
            .help("vr_physics_mem: Box3D's live memory, its world's own, the bodies and contacts, and the contact "
                  "manifolds' pools (kept at their peak until the map changes) and long arrays, with the longest seen."),
        command("Heap Stress", "vr_heap stress 8 2000")
            .help("vr_heap stress [threads] [ms]: 8 threads allocating and freeing for 2 s (a quarter freed by another "
                  "thread), each block checked: million operations a second, the heap's contention. Stalls the game."),
        row(opt::vr_heap_purge_delay),
        row(opt::vr_heap_thread_tidy),
        command("Heap: Live By Size", "vr_heap live 20")
            .help("vr_heap live [rows]: the heap's blocks in use by block size, the most bytes first, with its pages "
                  "(held, blocks made, empty). Two of these apart: a size that keeps growing is a leak; "
                  "vr_heap_sites <min> <max> ... vr_heap_sites stop: where that size's live blocks were allocated."),
        command("Heap: Return Free Memory", "vr_heap collect")
            .help("vr_heap collect: mimalloc returns the memory it holds unused to the system, then vr_heap."),
        header("Startup (GL safe mode)"),
        row(opt::vr_glsafe),
        row(opt::vr_gl_workarounds),
        row(opt::vr_startup_log),
        command("Startup Trace Summary", "vr_startup_trace")
            .help("vr_startup_trace: where this start's trace is (quakevr/startup.log: each step's begin and end, the "
                  "\"still in\" lines of a slow one) and its summary: the slowest steps."),
        command("GL Safe Mode Status", "vr_glsafe_status")
            .help("vr_glsafe_status: whether this run is in safe mode and why, each feature, and the last GL steps "
                  "(quakevr/crash/gl_startup.log has the start-up's)."),
        command("GL Storage Limits Audit", "vr_gl_limits_audit")
            .help("vr_gl_limits_audit [1]: every linked program's storage and uniform blocks against the driver's limits "
                  "(or -gllimits <bindings> <blocks> [<fragment blocks> [<compute blocks>]]'s, a smaller GPU's): the programs past them and "
                  "the heaviest stages; 1: every program. The features the limits turned off are in gl_startup.log."),
        command("Retry the Full Renderer", "vr_glsafe_retry")
            .help("vr_glsafe_retry: the automatic safe mode (kept after a start that crashed, or a safe start that was stopped) "
                  "off from the next start."),
        command("Recompile Shaders (Loading Panel)", "vr_shader_reload_queued")
            .help("vr_shader_reload_queued: the engine's shaders compiled again as at a start under OpenGL ES: queued, the "
                  "loading panel (Compiling shaders: N / M) shown until done; the timings in the console."),
        command("OpenGL ES Report", "vr_gles_report")
            .help("vr_gles_report: the Quest (OpenGL ES 3.2) profile: what -glescompat turns off, the desktop-only GL "
                  "calls given their ES form and those still pending, and the shader errors an ES compile gave."),
        command("Standalone Preset: Quest 2 72 Hz", "vr_standalone_preset 2")
            .help("vr_standalone_preset 2 (0: Quest 3 at 72 Hz, the Graphics Presets page's Standalone; 1: Quest 3 at "
                  "90 Hz; mine: back as before; vr_quest_preset is its old name): the Low graphics preset, then the "
                  "Standalone rows (resolution, MSAA, shadows, bloom, particles, marks, bodies, blood near the eyes)."),
        command("Standalone Preset: Keep These as Mine", "vr_standalone_preset save")
            .help("vr_standalone_preset save: the Standalone rows' current values kept as the ones \"mine\" (and leaving "
                  "Standalone) sets back; restored, they count as your own (the per-map rules leave them alone)."),
        command("Quest Settings Check", "vr_quest_check")
            .help("vr_quest_check (each Android start runs it after the saved config): the Standalone rows that differ "
                  "from the nearest Standalone level, and MSAA and bloom set back (vr_quest_guard 0: only said)."),
        command("Preset Revert Test: 500 ms Frames", "vr_preset_revert_test 500")
            .help("vr_preset_revert_test 500 (0: off): after the next graphics preset pick each frame counts as 500 ms, "
                  "so the pick is put back as too slow (vr_preset_revert_fps, 5 by default)."),
        command("Preset Revert Test: Off", "vr_preset_revert_test 0")
            .help("vr_preset_revert_test 0: a pick's frames timed as they are."),
        command("GL Sync Report", "vr_gl_sync_report")
            .help("vr_gl_sync_report: the GL calls that made the CPU wait for the GPU since the last report, per frame "
                  "(vr_gl_sync_count N: every N seconds)."),
        command("GL State Reads Report", "vr_gl_get_report")
            .help("vr_gl_get_report: the first starts counting the GL state reads (glGet, glIsEnabled, queries, flushes) "
                  "by call site; each next one prints them per frame, the busiest first (\"vr_gl_get_report stop\": off)."),
        command("Render Target Memory Test", "vr_rendertarget_test")
            .help("vr_rendertarget_test: a large offscreen image that gets no graphics memory is noticed and the last "
                  "one kept; a panel's image is made without waiting for the graphics driver."),
        command("ES Texture Read-Back Test", "vr_gles_readback_test")
            .help("vr_gles_readback_test: every texture, the envmap and the shadow atlases read back by glGetTexImage "
                  "and by its OpenGL ES form (a framebuffer and glReadPixels), compared byte for byte; the verdict to "
                  "the console."),
        command("Safe Mode Judge Test", "vr_glsafe_judge_test")
            .help("vr_glsafe_judge_test: which stopped starts turn on automatic GL safe mode (a crash, a quick death "
                  "after the shaders) and which don't (stopped in a shader compile, after a slow one, after living on)."),
        command("Android Layer Test", "vr_android_test")
            .help("vr_android_test: the Android platform layer (start with -fakeandroid on the PC): the base and crash "
                  "folders, the crash handler's signals and a report written as a crash writes it, no child processes; "
                  "the verdict to the console."),
        command("Eyes Check", "vr_eyecheck")
            .help("vr_eyecheck: on the Quest the game looks at its finished eye images after a map is up; black where they "
                  "should not be, they are drawn a simpler way, remembered for the headset (quakevr/crash/eye_way.txt). "
                  "This says what it found."),
        command("Eyes Check Test", "vr_eyecheck_test")
            .help("vr_eyecheck_test: the check's steps and its memory on made-up images; \"vr_eyecheck_test live 2\": on "
                  "this run's own eyes, painted black until the second simpler way. The verdict to the console."),
        command("Buffer Textures Test", "vr_gltexels_test")
            .help("vr_gltexels_test: the shaders' text as GPUs with few storage blocks (the Quest 2's) get it; the "
                  "verdict to the console."),
        command("Eye Framebuffers Probe", "vr_gl_probe 1")
            .help("vr_gl_probe 1: the next frame's eye framebuffers by numbers (complete or not, the share of pixels "
                  "not black after the scene, the post-process and the UI) and a clear-and-read self-test; to the console."),
        command("Eye Probe: Blue Under the Scene", "vr_gl_probe 2")
            .help("vr_gl_probe 2: the probe, with the eye painted blue after its clear (no depth test): blue left after "
                  "the scene means its fragments were rejected, black means they wrote 0."),
        command("Eye Probe: Red Where Nothing Drew", "vr_gl_probe 3")
            .help("vr_gl_probe 3: the probe, with red painted after the scene where the depth still holds the clear's "
                  "value (nothing drew there)."),
        command("Eye Probe: the World's Data in Green", "vr_gl_probe 4")
            .help("vr_gl_probe 4: the probe, with the world's vertices and indices drawn in green through the frame's "
                  "ViewProj by a minimal program (5: through the first instance's matrix too; 6 to 8: with the world's "
                  "clip distances): green means the data and the transform are good."),
        command("Android: Export Eye Images", "vr_android_export eyeshots")
            .standaloneOnly() // (menurows: the Quest only)
            .help("vr_android_export eyeshots: the eye images (vr_eyeshot) copied into the app's internal export/ "
                  "folder, which a debuggable APK's `adb shell run-as` reads (Android only)."),
        command("Android: Open the Game's Files to adb", "vr_android_share")
            .standaloneOnly()
            .help("vr_android_share: everything the game made in its folder (saves, autosave, config, logs, caches) "
                  "opened to adb (folders 2777, files 0666, as Setup's), so `adb pull` backs it all up before an "
                  "uninstall (Android only)."),
        header("Diagnostics"),
        command("Game Code and Folders", "vr_gamecode")
            .help("vr_gamecode: the folders the game reads from (its base dirs, game dirs and search path) and its "
                  "game code, which is built into the game itself. Said at each start too; a player's console dump has it."),
        command("Preview: Game Data Missing Notice", "vr_gamedata_notice 1")
            .help("vr_gamedata_notice 1: shows the warning a broken install gets (no quakevr folder with Quake VR's game "
                  "code in any base dir: the menus' status box, and a centre print once in the game); 0 ends the "
                  "preview. Without an argument: whether the data was found at start."),
        row(opt::vr_diagnostics),
        command("Run Logs Status", "vr_logs_status")
            .help("vr_logs_status: this run's logs folder (quakevr/logs/<date>_<time>, every run, the last 5 kept) and its "
                  "OpenXR debug messages so far. bugreport zips them (Headset > Create Bug Report)."),
        command("Diagnostics Status", "vr_diagnostics_status")
            .help("vr_diagnostics_status: whether this run is in diagnostics mode, its folder and the messages so far."),
        row(opt::vr_diagnostics_xr_validation),
        header("Startup (VR or flat screen)"),
        command("Start Mode Status", "vr_startmode_status")
            .help("vr_startmode_status: whether this start asked VR or flat screen, what it plays, and why VR didn't start. "
                  "+vr_startmode_test 1 on the command line asks in a test run too."),
        header("Startup (OpenXR runtime)"),
        row(opt::vr_xr_guard),
        row(opt::vr_xr_api_layers),
        row(opt::vr_xr_skip_incompatible_layers),
        row(opt::vr_xr_debug),
    };
}

// Printed once, to the console (and the wrist log).
za::Vector<Item> pageDebugReports()
{
    return {
        header("Arm-Swing Sprint"),
        command("Arm-Swing Sprint: Live Readout On / Off", "toggle vr_debug_armrun")
            .help("toggle vr_debug_armrun: the arm-swing sprint's detector floating below your eyes while you play (Movement > "
                  "Locomotion > Arm-Swing Sprint): sprinting, watching or paused (and why: reloading, climbing...), the "
                  "speed between the walk and the run, the good pumps in a row, the hands' correlation (in turn: near -1), "
                  "and the last pump's time, travel, top speed and forward share, good or why not."),
        command("Arm-Swing Sprint Report", "vr_armrun_report")
            .help("vr_armrun_report: the same on the console, with the good and rejected pumps and the top intensity since "
                  "the last report (then counted afresh)."),
        header("Flatscreen Play"),
        command("Splitscreen: Gamepads and Seats", "in_pads")
            .help("in_pads: the game controllers open (up to four) and the seat each drives, to the console. Seat 1 is the "
                  "keyboard and mouse; controllers join as seats 2-4 once splitscreen plays more seats. One seat (today): "
                  "pad 1 drives seat 1 as always, the others nothing."),
        command("Flatscreen Play Status", "vr_flatplay_status")
            .help("-flatscreenmode: the VR gameplay on the desktop screen. Whether the mode is on, its keys, and what it "
                  "stands in for (R reloading at the hips, the flashlight worn, 1 and 2 cycling the weapons collected)."),
        command("Held Hands on Arms: Start", "vr_hold_arm_probe 1")
            .help("vr_hold_arm_probe 1: from now, every frame a hand is drawn on a held limb or a prop dragged with Grab / Pull, "
                  "how far its wrist is past its arm's reach (it should stay 0: the hand stays on the arm at full stretch until "
                  "the hold lets go), and how smoothly the hand is drawn. Hold something, walk away from it, then Held Hands on "
                  "Arms: Report."),
        command("Held Hands on Arms: Start, Each Frame Logged", "vr_hold_arm_probe 2")
            .help("vr_hold_arm_probe 2: as Start, and every frame prints the held thing as drawn and as the server has it, the "
                  "hold's point and the drawn hand (holdjit: lines in the console and qconsole.log), for a hand that shakes."),
        command("Held Hands on Arms: Report", "vr_hold_arm_probe report")
            .help("vr_hold_arm_probe report: the frames held since the start or the last report, the most the wrist was past its "
                  "arm (cm), how often the drawn hand was pulled in to its arm, and its shake: how far it left a smooth path "
                  "(cm; it should stay well under 1 on a crate dragged with H) and slid on what it holds a frame."),
        command("Flatscreen Status Bar Report", "vr_flathud_report")
            .help("vr_flathud_report: each hand's ammo counter as the flatscreen status bar draws it (hudstyle 1, "
                  "vr_flat_hud), the ammo pools, the status bar's own ammo number, bullet time's bar and the canvas."),
        command("Visor HUD Report", "vr_flat_visor_report")
            .help("vr_flat_visor_report: the flatscreen visor HUD (vr_flat_visor): on or not, its sway, hit glitch, fog, "
                  "low-health pulse and power-on sweep now, and where each panel was drawn on the screen. Its "
                  "readings follow Gadget Screen Readings (low health, an empty hand)."),
        command("Visor: Hit Glitch", "vr_flat_visor_fx damage 40")
            .help("vr_flat_visor_fx damage 40: the visor's panels glitch as from a hit of 40, nothing hurt."),
        command("Visor: Real Hit Message", "vr_flat_visor_fx hit 30")
            .help("vr_flat_visor_fx hit 30: the server sends you a damage message of 30 with no health taken (the shake and "
                  "glitch come only from these, never from health going down by itself, as a megahealth's overheal does)."),
        command("Visor: Cache On / Off", "toggle vr_flat_visor_cache")
            .help("toggle vr_flat_visor_cache: 1 (the default) the visor's panels and layer drawn again only when what they show "
                  "changes, over the mounts' rectangles alone; 0 every frame over the whole view, as before (vr_profile: the cost)."),
        command("Visor: Power On", "vr_flat_visor_fx boot")
            .help("vr_flat_visor_fx boot: the visor powers on again as at a spawn: its boot sequence (vr_flat_visor_boot_seq: "
                  "dark, the power-up sound, the panels fading in glitching) and the sweep."),
        command("Visor: Check Panels' Atlas", "vr_flat_visor_fx atlas")
            .help("vr_flat_visor_fx atlas: the visor's panels as kept (their atlas) against a fresh drawing of them, texel by "
                  "texel (\"visor: atlas check: ... differing 0\"; more: something else drew into them, as the console or a "
                  "menu once did; visorghost_test.sh)."),
        command("Visor: Power On, Traced", "vr_flat_visor_fx trace 1; vr_flat_visor_fx boot")
            .help("vr_flat_visor_fx trace 1, then boot: every boot from now prints its phases in the console as it ends "
                  "(\"visorboot: ...\": frames dark, fading, glitching, sweeping, the sound; vr_flat_visor_fx trace 0 stops)."),
        command("Visor: Centre Message", "vr_flat_visor_fx center \"You need the gold key\"")
            .help("vr_flat_visor_fx center <text>: a centre print as the game's (\\n a new line), in the visor's centre "
                  "message panel (vr_flat_visor_centerprint) or over the view."),
        command("Visor: Long Centre Message", "vr_flat_visor_fx center long")
            .help("vr_flat_visor_fx center long: a long centre print of several lines, wrapped to the centre message "
                  "panel's width (vr_flat_visor_center_width)."),
        command("Visor: Fog Up", "vr_flat_visor_fx fog 2")
            .help("vr_flat_visor_fx fog 2: the visor fogs up as under water for two seconds, then clears as after "
                  "surfacing."),
        row(opt::vr_flatplay_debug),
        row(opt::vr_flat_kick_debug),
        command("Front Kick Aim Heights", "vr_flat_kick_aim_heights")
            .help("vr_flat_kick_aim_heights: each live monster near you: its box, its model's height range and where the "
                  "front kick's torso aim (Front Kick: Aim: Torso Height of its box) lands on its model (0% its feet, 100% "
                  "its top), now and at other heights; and how far the kick's sweep reaches (the aim's auto range)."),
        command("Flatscreen Reload Report", "vr_flatreload_report")
            .help("vr_flatreload_report: each hand's reload trip as drawn (the server's bit, the share of the way to the hip, "
                  "which hip, the hand's distance from it, its pitch and hotspot) and R's presses."),
        command("Flatscreen Attach Report", "vr_flatattach_report")
            .help("vr_flatattach_report: the Attach key's (J) hand trip as drawn: its phase, putting on or taking off, the hands, "
                  "the attachment, the hand's share of the way and the slide's, and the presses, trips, impulses sent at once and "
                  "on arrival, cancels and the last one's reason."),
        command("Flatscreen Procedural Reload Report", "vr_flatprocreload_report")
            .help("vr_flatprocreload_report: the procedural reload as drawn (the shotgun one-handed, Settings: Procedural Reload): "
                  "its phase (to the pouch, taking, carrying, pushing in, back), the hands, the server's bits, the round in the free "
                  "hand, the gun's tilt and the port's distance from the round, and the trips, takes sent, rounds seated, cancels "
                  "and the last one's reason."),
        command("Flatscreen Swim Report", "vr_flatswim_report")
            .help("vr_flatswim_report: the swimming strokes as drawn (swimming, the stroke's cycle, speed and mix of kinds), each "
                  "hand's share and take-over, and what vr_flatswim_probe measured since: each hand's path and palm."),
        command("Flatscreen Swim Probe", "vr_flatswim_probe")
            .help("vr_flatswim_probe: starts measuring each hand's swimming path, palm and where it is seen; the next Swim Report "
                  "prints it."),
        command("Flatscreen Force Grab Report", "vr_flat_fg_report")
            .help("vr_flat_fg_report: each hand's force grab as drawn (turning its palm out, pulling, back), its pose's share, how "
                  "open the hand is, the carry pose's share, the palm's angle off its object, what the server says it pulls, and E's "
                  "presses, the grabs sent, the presses with no free hand and the second presses on a busy hand."),
        command("Flatscreen Button Press Report", "vr_flatpress_report")
            .help("vr_flatpress_report: the free hand reaching for a wall button as drawn: the hand and why it was the one "
                  "(free, a two-handed grip's hand that let go), its share, the button, its distance and angle off the view, "
                  "the hand's gap to its face, the reaches and presses (and the hand the server says touched), and which hand "
                  "the panels' pointing and the button press each hold."),
        command("Flatscreen Button Press Strafe Test", "map vrstart\nvr_flatpress_strafe_test")
            .help("vr_flatpress_strafe_test [back] [old]: flat play, vrstart's campaign row strafed along and back (walking, "
                  "running, slow), the view square to the wall: the reaching hand stays out between two buttons (never back "
                  "to the chest) and never snaps. 'vr_flatpress_strafe_test 36 1': the old way (no grace, wide switch, side "
                  "depth or glide), for comparison. Each frame's line (flatpress_strafe_log) in the console."),
        command("Flatscreen Free Hands Report", "vr_flathand_report")
            .help("vr_flathand_report: each hand free, empty, on a two-handed grip, held by a user; each user (the panels' "
                  "pointing, the button press, E's force grab, the throw's guiding hand) and the hand it holds and would be "
                  "given now, and why (free, a two-handed grip's hand that lets go, kept)."),
        command("Flatscreen Force Grab: Press E", "vr_flat_fg_press")
            .help("vr_flat_fg_press: E's force grab, as the key presses it (the palm turns out first, then the grab)."),
        row(opt::vr_flat_reload_debug),
        row(opt::vr_flat_attach_debug),
        row(opt::vr_flat_proc_reload_debug),
        row(opt::vr_flat_prl_test_miss),
        row(opt::vr_flat_prl_hold),
        row(opt::vr_flat_prl_path),
        command("Procedural Reload: Pose Print", "vr_flatprocreload_pose")
            .help("vr_flatprocreload_pose: the free hand and the item in it as drawn now (a real reload's or the Reload Studio's "
                  "lock), in the gun hand's frame: the hand placed and drawn, the item, the grasp's palm move and the fingers' "
                  "curls (fprl_pose: ...)."),
        command("Procedural Reload: Studio vs Game Strip", "vr_reloadstudio strip")
            .help("vr_reloadstudio strip: with a gun in one hand and the other empty, a screenshot from the Reload Studio's orbit "
                  "camera of its lock on each key, then of a real reload held at each key's end: the same keys side by side "
                  "(Misc/quakevr/reloadstudio_strip.sh lays them out). Ends on reloadstudio_strip: N passed, M failed."),
        command("Texture Tweaks: Window Test", "vr_texstudio test")
            .help("vr_texstudio test: the window opened and its list, a slider, Undo, Redo, Copy, Paste, the family edit and "
                  "Hanging Moss clicked with a mock mouse, in marks files of its own; a wall clicked in the view, the view "
                  "turned and W, A, S and D walked. Ends on \"texstudio: N passed, M failed\"."),
        command("Texture Tweaks: Screens Test", "vr_texstudio test screens")
            .help("vr_texstudio test screens [texture]: a computer screen drawn, moved, resized and taken back with a mock mouse in "
                  "a list of its own, then shot: broken whole, kept by a save. Ends on \"screens_shot: N passed, M failed\"."),
        command("Strike Now", "vr_lightning_strike")
            .help("vr_lightning_strike [km] [degrees] [seed]: lightning at once on a map with a storm (the Weather Studio), so far off, "
                  "that way; with a seed the same bolt each time. vr_lightning_hold <seconds> keeps the flash at that moment of it, "
                  "vr_lightning_hold alone lets go; vr_lightning_info says when the next one comes."),
        command("Lightning Test", "vr_lightning_test")
            .help("vr_lightning_test: on a map with sky and a roof (vrstart), for a minute: the storm's numbers, a strike in the open and its "
                  "thunder, none of it under a roof, Soft and Off, the studio's Strike Now. It writes to a file of its own. "
                  "Ends on \"lightning_test: N passed, M failed\"."),
        command("Weather Test", "vr_weather_test")
            .help("vr_weather_test: on a map with sky and a roof (vrstart): the weather file saved and read again, no drop "
                  "under a roof, the gusts of wind as asked, a roof blown open rained through, Rain off, the Weather Studio's buttons; in a file of its "
                  "own. Ends on \"weather_test: N passed, M failed\"."),
        command("Wind: Gust Now", "vr_wind gust")
            .help("vr_wind gust: the map's next gust of wind at once (on a map whose weather has gusts: vrstart). vr_wind "
                  "alone tells the last one and the next."),
        command("Rain: Info", "vr_rain_info").help("vr_rain_info: the drops in this view, and whether it rains where you stand."),
        command("Texture Tweaks: Bake Test", "vr_textweaks_test")
            .help("vr_textweaks_test: the looks' maths, file and families, and a texture of this map baked and put back, its "
                  "texels read from the GPU; every texture's place in its file checked. Ends on \"textweaks: N passed, M failed\"."),
        command("Texture Tweaks: Reach Test", "vr_textweaks_reach_test")
            .help("vr_textweaks_reach_test: every texture of this map darkened, greyed and put back: the grass, the rubble, "
                  "a door's pieces and the debris's match follow. On a map with grass and a door (vrstart). Ends on "
                  "\"textweaks_reach: N passed, M failed\"."),
        command("Death Studio", "vr_deathstudio")
            .help("vr_deathstudio: the humanoids' active-ragdoll deaths in an ImGui window over play (flat screen; it "
                  "loads the test hall): pick a humanoid, a place and a cause, Play / Replay, slow motion, pause and step, "
                  "the behaviours that ran and the channels over time, Intensity, Duration, Force and each behaviour's "
                  "settings, Save as Defaults for Review."),
        command("Reload Studio", "vr_reloadstudio")
            .help("vr_reloadstudio: the procedural reloads' keyframes in an ImGui window over play (flat screen): pick a gun, "
                  "play, pause, step or scrub its keys, edit each key's times, ease, the gun's tilt, the free hand's offset and "
                  "turn (sliders or the gizmo on the hand), Save to quakevr/data/reloads.txt."),
        row(opt::vr_imgui_idcheck),
        row(opt::vr_flat_prl_lock),
        command("Procedural Reload: Next Key", "vr_flat_prl_lock_next")
            .help("vr_flat_prl_lock_next: holds the procedural reload at its next keyframe's pose (Lock Pose; from off, the first)."),
        command("Procedural Reload: Previous Key", "vr_flat_prl_lock_prev")
            .help("vr_flat_prl_lock_prev: holds the procedural reload at its previous keyframe's pose (Lock Pose)."),
        row(opt::vr_flat_prl_scrub),
        command("Holster Menu Dump", "vr_flat_holster_menu_dump")
            .help("vr_flat_holster_menu_dump: the holster menu's state (open, its cursor, the time scale), what each holster and "
                  "hand holds, and each button's place, whether it does something now and its impulse."),
        command("Holster Menu: Hold Open", "+flatholsters")
            .help("+flatholsters: the holster menu held open as if the wheel's button were held (-flatholsters lets go)."),
        command("Holster Menu: Let Go", "-flatholsters").help("-flatholsters: the holster menu let go (closes)."),
        command("Holster Menu Test", "vr_flatholster_test")
            .help("vr_flatholster_test: the holster menu driven by the mouse (needs the shotgun in the right hand and the "
                  "nailgun in the left: Misc/quakevr/flatholster_test.sh sets it up): DROP, L, R, SWAP, the weapon keys, "
                  "a hand's DROP, the time scale; ends \"flatholster_test: N passed, M failed\"."),
        command("Front Kick Test", "map vrtesthall; god; notarget; vr_flat_kick_test")
            .help("vr_flat_kick_test [shots]: flat-screen, a fresh grunt ahead for each blow: the front kick against the two-handed "
                  "shove: its push faster, its stamina 1.5 times, more knockdowns (same seed), its aim at the grunt's torso, and "
                  "with nothing ahead at your own. \"shots\": screenshots of the first kick from your side. Ends "
                  "\"flat_kick_test: N passed, M failed\"."),
        command("Front Kick Aim Test", "map vrtesthall; god; notarget; vr_flat_kick_aim_test")
            .help("vr_flat_kick_aim_test [shots]: flat-screen, a kick each with both hands empty, the axe and the super shotgun "
                  "(the two-handed stance turns the body): the foot goes straight ahead along the view each time. \"shots\": "
                  "a screenshot from above at each full extension. Ends \"flat_kick_aim_test: N passed, M failed\"."),
        command("Front Kick Hit Test", "map vrtesthall; god; notarget; vr_flat_kick_hit_test")
            .help("vr_flat_kick_hit_test [shots]: flat-screen, a grunt kicked rested and out of stamina (alike far), a crate and "
                  "a barrel kicked and shoved (they move), a kick and a shove at nothing (a fifth of their stamina), the low "
                  "stamina's slower kick, a kick into a wall and a crate (the foot stops there, a melee hit), a dog and a grunt "
                  "kicked and shoved (each thrown under 9 m; the farthest printed), then each knocked down standing and "
                  "running at it at Running Momentum 1 and its default (standing alike, running less far). \"shots\": the crate's "
                  "and the wall's kicks. Ends \"flat_kick_hit_test: N passed, M failed\"."),
        command("Front Kick Jump Test", "map vrtesthall; god; notarget; vr_flat_kick_jump_test")
            .help("vr_flat_kick_jump_test [shots]: flat-screen, a kick on the ground, then one in a jump: the kicking leg's pose "
                  "(off its hip) the same through both, and the jumping kick's stamina, push and damage its Jumping multipliers "
                  "(1.2) times the ground one's. \"shots\": the jumping kick from your side and in your eyes. Ends "
                  "\"flat_kick_jump_test: N passed, M failed\"."),
        command("VR Kick Test", "map vrtesthall; god; notarget; vr_kick_test")
            .help("vr_kick_test (headset): RTHUMB ships bound to vr_kick and an old config's +reloadmain there becomes it; "
                  "an old config's reload button binds (X +reloadoff) are cleared and vr_stick_up 2 becomes 0, its "
                  "other binds kept; from the right stick's click a front kick with the head level and looking up, a "
                  "stomp looking down, a jumping kick in a jump, one from the stick flicked up (vr_stick_up 1): each its "
                  "kind, the body's leg kicking, the game's blow once; the stick held up at vr_stick_up 0 does nothing; "
                  "both sticks clicked stop the kick. Ends \"vr_kick_test: N passed, M failed\"."),
        command("Crouch Toggle Test", "map vrtesthall; god; notarget; vr_crouch_toggle_test crouch")
            .help("vr_crouch_toggle_test crouch (headset): the crouch toggle standing (the head lowered by Crouch Depth and back; "
                  "a real crouch lets it go) and seated; the turning stick pulled down toggles it (not with Crouch "
                  "Button Off, not running fast: the slide); an old config's seated crouch button migrated. Also "
                  "\"holster\" (vrfiringrange: the kick's click at a holster kicks unless a gun is held still there) and "
                  "\"swim\" (vrtutorial's pool). Ends \"vr_crouch_toggle_test: N passed, M failed\"."),
        command("Crouch Over a Death and a Level Test", "map vrtesthall; notarget; vr_crouch_toggle_test life")
            .help("vr_crouch_toggle_test life (headset): crouched by the toggle, a death keeps the view's height until you are "
                  "alive again, standing; the next level and a save loaded alive keep the crouch; a disconnect and a map "
                  "started anew stand you up. Ends \"vr_crouch_toggle_test: N passed, M failed\"."),
        command("Wall Jump Test", "map vrtesthall; god; notarget; vr_walljump_test")
            .help("vr_walljump_test: runs at a wall at 45 and 80 degrees in the air and jumps near it: the way out the bank "
                  "shot's, a little lift, stamina paid, the grunt and the foot's knock sent; then a jump just after leaving "
                  "the wall (one), too late (none), with Wall Jumps off (none) and out of stamina (none); a wall jump toward a "
                  "mantle block mantles onto it (flatscreen); each kick's puff of dust on the wall at the drawn foot's "
                  "sole. vr_walljump_debug 1 prints each wall jump and puff (3: a screenshot of each puff). Ends \"walljump_test: N passed, M failed\"."),
        command("Wall Jump Off Things Test", "map vrtesthall; god; notarget; vr_walljump_ent_test")
            .help("vr_walljump_ent_test: a crate put ahead of you; which things a wall jump kicks off (heavy props, live "
                  "players and monsters, solid poles); flights at the crate's face jump off it (Wall Over Head 0, and the "
                  "defaults: its top over your feet) and not at Prop: Over Feet 128; a flight at a live grunt jumps off it "
                  "and shoves it. Ends \"walljump_ent_test: N passed, M failed\"."),
        command("Crates At Rest On Load Test", "vr_walljump_rest_test; vr_scenario walljump_ents")
            .help("vr_walljump_rest_test: the wall jump scene loaded; every crate and prop of the level watched 2 s from "
                  "its load: none starts (or is drawn) floating over where it comes to rest, none still moving. Ends "
                  "\"walljump_rest_test: N passed, M failed\"."),
        command("Wall Jump Off Enemies Reaction Test", "map vrtesthall; god; notarget; vr_walljump_react_test")
            .help("vr_walljump_react_test: a grunt, enforcer, dog, knight, ogre, fiend, death knight, shambler and zombie "
                  "made ahead of you in turn, each standing, walking and attacking, and kicked high (your waist over its "
                  "head); a wall jump off each must make it react (pain, a stagger, a shove back). Its CASE lines say how. "
                  "Arguments: first and last case (0-35). Ends \"walljump_react_test: N passed, M failed\"."),
        command("Wall Jump Pushes Crates Test", "map vrtesthall; god; notarget; vr_walljump_prop_test")
            .help("vr_walljump_prop_test: a stack of three crates and a single one ahead of you; wall jumps off the stack's "
                  "middle crate shift it and topple the top one within 4 kicks (not on the first); one off the single crate "
                  "pushes it. Its PROPKICK lines give each crate's move and tilt. Ends \"walljump_prop_test: N passed, M "
                  "failed\"."),
        command("Flat Water Rope and Mantle Test", "map vrtesthall; god; notarget; vr_flatwater_test")
            .help("vr_flatwater_test (flat-screen): two ropes hung in the pool; under water at Ladder In Water: At The "
                  "Surface a rope is not taken (swum past), at Under Water Too it is; swimming at the surface one is; at the "
                  "pool's east wall, swimming up looking up, he mantles out onto the floor. Ends "
                  "\"vr_flatwater_test: N passed, M failed\"."),
        command("Front Kick Disarm Test", "map vrtesthall; god; notarget; vr_flat_kick_disarm_test")
            .help("vr_flat_kick_disarm_test [runs]: flat-screen, an armed grunt kicked on its weapon (moved onto the foot's "
                  "path), on the ground and in a jump, `runs` times each (3): each kick disarms it as a punch would and still "
                  "shoves it; then one on its torso, which must not disarm it. Ends \"flat_kick_disarm_test: N passed, M failed\"."),
        command("Front Kick Disarm Sweep", "map vrtesthall; god; notarget; vr_flat_kick_disarm_test sweep")
            .help("vr_flat_kick_disarm_test sweep: flat-screen, ground kicks with the armed grunt's weapon placed -16 to 16 units "
                  "beside the foot's path (every 2): prints which disarm and the rate (Front Kick: Disarm Only On The Weapon, "
                  "Disarm Margin). Ends \"flat_kick_disarm_test: N passed, M failed\"."),
        command("Front Kick Camera Tilt Test", "map vrtesthall; god; notarget; vr_flat_kick_tilt_test")
            .help("vr_flat_kick_tilt_test [shots]: flat-screen, the camera's tilt of the kick (Front Kick: Aim: Camera rows): its "
                  "caps; a downed grunt kicked looking down at it, missed without the tilt and hit with it; the camera 80 deg down "
                  "capped; a jumping kick looking down. Ends \"flat_kick_tilt_test: N passed, M failed\"."),
        command("Front Kick Stomp Test", "map vrtesthall; god; notarget; vr_flat_kick_stomp_test")
            .help("vr_flat_kick_stomp_test: flat-screen, the kick looking almost straight down stomps (Front Kick: Stomp rows): a "
                  "downed grunt stomped for a punch's damage and less stamina than a kick; a standing grunt in front not "
                  "stomped; a corpse stomped; just under the threshold a front kick. Ends \"flat_kick_stomp_test: N passed, M "
                  "failed\"."),
        command("Front Kick Stomp Weapon Test", "map vrtesthall; god; notarget; vr_flat_kick_stomp_gun_test")
            .help("vr_flat_kick_stomp_gun_test: flat-screen, a stomp with a pistol, a shotgun, the two-handed super shotgun "
                  "and two shotguns: the raised knee stays clear of every held gun (Front Kick: Stomp: Weapon rows) and the "
                  "weapons' lift and turn blend in and out with no jump. Ends \"flat_kick_stomp_gun_test: N passed, M "
                  "failed\"."),
        command("Front Kick Spot Test", "map vrtesthall; god; notarget; vr_flat_kick_spot_test")
            .help("vr_flat_kick_spot_test: flat-screen, Show Front Kick Spot's prediction against the game's kicks: a grunt in "
                  "the torso aim's range but past the sweep's reach (missed, as foretold), one close (hit, as foretold, at the "
                  "aim's height); looking down, the stomp's spot; nothing ahead, no body; the marker drawn. Ends "
                  "\"flat_kick_spot_test: N passed, M failed\"."),
        command("Shove Again Test", "map vrtesthall; god; notarget; vr_flat_restagger_test")
            .help("vr_flat_restagger_test: flat-screen, a grunt shoved, then shoved again while it staggers: it goes farther "
                  "than shoved once, and at the game's knockdown chance it mostly topples at once (Shove Again rows). Ends "
                  "\"flat_restagger_test: N passed, M failed\"."),
        command("Run Into Shoved Enemies Test",
                "map vrtesthall; god; notarget; wait5; setpos 0 -300 25 0 90 0; noclip; wait15; vr_ragbody_test")
            .help("vr_ragbody_test [rounds] [still] [wall] [pair]: a grunt, an ogre, a knight and a zombie shoved while you run "
                  "on into them: how often and how deep you go into them as they stagger, fall and lie, and that nothing "
                  "holds or throws you. Ends \"ragbody_test: N passed, M failed\"."),
        command("Front Kick Report", "vr_flat_kick_report")
            .help("vr_flat_kick_report: the front kick as drawn (its parts' shares, the leg, the aim) and the game's last kick "
                  "(its aim, target, hits, push, stamina, knockdown chance). vr_flat_kick_now kicks from the console."),
        command("Arms Pose Report", "vr_flat_pose_probe")
            .help("vr_flat_pose_probe [tag]: your own arms as drawn last frame, in the view's frame (right, up, forward units "
                  "from the eye): each hand's point and drawn hand, the held weapon's origin, grip and muzzle, and the body's "
                  "shoulder, elbow and wrist (\"flatpose:\" lines). Body Calibration's shoulders move the flat hands too."),
        command("Leg Sweep Test", "map vrtesthall; god; notarget; vr_flat_legsweep_test")
            .help("vr_flat_legsweep_test [shots]: flat-screen, crouched, the kick key's sweep against a fresh monster ahead each "
                  "time: grunts swept down and falling against the sweep (either leg), death knights and ogres some of the time "
                  "(seeded), shamblers never; the damage, the stamina (1.5 times the front kick's), standing it kicks. \"shots\": "
                  "screenshots of a sweep from your side and in your eyes. Ends \"flat_legsweep_test: N passed, M failed\"."),
        command("Leg Sweep Report", "vr_flat_legsweep_report")
            .help("vr_flat_legsweep_report: the crouched leg sweep as drawn (its shares, the foot's height, angles and reach) and "
                  "the game's (stamina, what it met: its tier, mass, chance, damage, result). vr_flat_legsweep_now sweeps from "
                  "the console."),
        command("Torch at Nail Muzzle Test", "vr_scenario torchnail; vr_flat_torchnail_test")
            .help("vr_flat_torchnail_test [wid]: the torchnail scene, the torch taken by E into the left hand and held at the "
                  "nailgun's muzzle (7 the super nailgun, 29 the nail pistol), fired: lava nails; then Torch at Nail Muzzle off, "
                  "fired again: plain ones. Ends \"flat_torchnail_test: N passed, M failed\"."),
        command("Weapon Wheel Dump", "vr_weaponwheel_dump")
            .help("vr_weaponwheel_dump: the headset's weapon wheel (open, its hand, the lit slot, the cursor, the time scale, "
                  "its counts) and each slot's choice (its holster, its weapon, greyed or not)."),
        command("Weapon Wheel Test", "vr_weaponwheel_test")
            .help("vr_weaponwheel_test: the weapon wheel driven by the mock's buttons and hands (a nailgun and a shotgun given): "
                  "hold, a slot, let go, off the wheel, the other hand, EMPTY HAND, UNLOAD, DROP, the time scale; ends "
                  "\"weaponwheel_test: N passed, M failed\" (Misc/quakevr/weaponwheel_test.sh)."),
        command("Flat Weapon Wheel Test", "vr_weaponwheel_test flat")
            .help("vr_weaponwheel_test flat: flatscreen play's weapon wheel on 1 / 2 (vr_flat_wheel; the holsters on, the shotgun "
                  "in the right hand, the nailgun in the left): taps cycle, a hold opens it, the mouse picks, off the wheel, "
                  "UNLOAD, DROP, vr_flat_wheel 0; ends \"weaponwheel_test: N passed, M failed\" "
                  "(Misc/quakevr/weaponwheel_test.sh <agent> flat)."),
        command("Flatscreen Grenade Report", "vr_flatgrenade_report")
            .help("vr_flatgrenade_report: the quick grenade's phase and hand as the game sends them, each hand's shares of "
                  "the pouch trip, the held place, the wind-up and the follow-through, and G's presses."),
        row(opt::vr_flat_grenade_debug),
        command("Flatscreen Swap Report", "vr_flatswap_report")
            .help("vr_flatswap_report: the hand swap's animation (running, which kind, sent, seen, its share) and the swap "
                  "key's presses."),
        row(opt::vr_flat_swap_debug),
        row(opt::vr_flat_reload_pose),
        row(opt::vr_handsource_debug),
        row(opt::vr_handsource_force),
        command("Flatscreen Flick Test", "vr_flat_flick_test")
            .help("vr_flat_flick_test [frames] [degrees]: the view flicked hard left and right, up and down, as a fast mouse "
                  "does (2 s at 25 degrees a frame). No melee blow, flick reload or other gesture may come of it: the "
                  "hands' motion is the look's, not theirs (vr_handsource_debug shows it)."),
        command("Flatscreen Shove", "vr_flat_shove_now")
            .help("vr_flat_shove_now: the shove key's shove (mouse 5, vr_flat_key_shove), with its cooldown."),
        command("Flatscreen Melee Probe", "vr_flat_melee_probe")
            .help("vr_flat_melee_probe: from now on each punch, overhead weapon swing and shove prints its numbers to the "
                  "console as it ends: the hand over the eye, the weapon turned up and down, the shove's palm and fingers, "
                  "the view's tilt (`vr_flat_melee_probe 0` stops it)."),
        command("Flatscreen Test Hit From The Right", "vr_blood_test packet right")
            .help("A made-up 20-point hit from your right, through the game's own damage message (no health lost): the "
                  "flatscreen punch, the mark round the crosshair, the hands' knock, the screen's blood. Tuned under "
                  "Tunables > Flatscreen > Hit Feedback."),
        command("Flatscreen Crosshair Probe", "vr_flat_xhair_probe")
            .help("vr_flat_xhair_probe: the visor crosshair (vr_flat_xhair): each gun's shot's hit, its place on the screen, "
                  "whether it is on the centre and where it is drawn; and since the last probe, where your pellets landed "
                  "against it (in pixels from the drawn crosshair and from the centre, and from the drawn barrel's own "
                  "line), the wall's share of the shot (vr_flat_wall_shot) and the reload's dimming."),
        command("Flatscreen Crosshair Turn Test", "vr_flat_xhair_turntest 360 216 36")
            .help("vr_flat_xhair_turntest [degrees a second] [frames] [frames each way] [1: a line a frame]: the mouse turns "
                  "the view back and forth, and the visor crosshair is measured each frame: how far each one moves from the "
                  "frame before (its jitter, RMS and most) and how far its hit is off the centre, in pixels at 1080 rows "
                  "(flatxhair turn: lines). It turns your view."),
#ifndef QVR_RELEASE // (a release has no live tuning: no tune / tune_reset commands; make_release.ps1 checks the exe)
        command("Flatscreen Guns Shoot Straight Ahead", "tune vr_flat_aim_point 0")
            .help("tune vr_flat_aim_point 0: each gun shoots along the view from its own muzzle instead of at what the crosshair "
                  "is on, so near a wall its shots land beside the middle: the visor crosshair follows them (two when dual "
                  "wielding). Put it back with the next row: tunables are kept in tunables.cfg."),
        command("Flatscreen Guns Back At The Crosshair", "tune_reset vr_flat_aim_point")
            .help("tune_reset vr_flat_aim_point: the guns point at what the crosshair is on again (the default)."),
#endif
        command("Flatscreen Hit Probe", "vr_flat_hit_probe")
            .help("vr_flat_hit_probe: since the last one, the hands' knock before and after the ironsight's share, the "
                  "punch's largest (and before its share), what of it is in the aim now, and each mark's angle and opacity."),
        command("Flatscreen Look At Yourself", "vr_flat_orbit -60 44")
            .help("The drawn view off him, looking back at his own pose from his front right (`vr_flat_orbit yaw distance down`): the arms, "
                  "the gun, the sights. The hands and the shots are as he plays them. Flatscreen play only."),
        command("Flatscreen Back In His Eyes", "vr_flat_orbit").help("The view back in his eyes (`vr_flat_orbit` with no arguments)."),
        command("Flatscreen Legs Camera: Side", "vr_body_legs_cam 1")
            .help("vr_body_legs_cam 1: a camera following the body from its right, looking at the legs as you walk, run, "
                  "strafe and crouch (2 from the front, 3 the left, 4 behind). Flatscreen play only."),
        command("Flatscreen Legs Camera: Front", "vr_body_legs_cam 2")
            .help("vr_body_legs_cam 2: a camera following the body from its front, looking at the legs. Flatscreen play only."),
        command("Flatscreen Legs Camera: Off", "vr_body_legs_cam 0").help("vr_body_legs_cam 0: the view back in your eyes."),
        command("Flatscreen Fly Camera", "vr_flat_flycam_toggle")
            .help("The fly camera on or off (F8, vr_flat_flycam_toggle): the view flies free (mouse, W A S D, Space, Ctrl, "
                  "Shift) while he stands exactly as he was; the game paused (vr_flat_flycam_pause). Flatscreen play only."),
        command("Flatscreen Fly Camera Test", "vr_flat_flycam_test")
            .help("vr_flat_flycam_test: on, turned round, flown 200 units off and shot; checks nothing of his moved, the "
                  "game's time held (and ran with pause 0), no button reached him, and the view back in his eye exactly."),
        command("Flatscreen Fly Camera: Look at Me", "vr_flat_flycam_place")
            .help("vr_flat_flycam_place [forward right up [pitch]]: the fly camera put 60 units in front of you, looking back at "
                  "you (the hands' rest pose, the body); F8 back in your eyes. Flatscreen play only."),
        command("Flatscreen Pose Sweep", "vr_flat_sweep menu")
            .help("The look taken from straight up to straight down, standing and crouching, per weapon stance, hipfire and "
                  "ironsight: one row a step in screenshots/flatsweep_menu.csv, with a picture at each end and level. It holds the "
                  "view while it runs (some minutes). Misc/quakevr/flatsweep_check.py reads the rows. Flatscreen play only."),
        command("Flatscreen Sight Check", "vr_flat_sight_check")
            .help("The held gun's sight line as last drawn, against the view: how far each sight stands off the ray through the "
                  "crosshair, near and far, printed to the console. Flatscreen play only."),
        command("Flatscreen Punch", "vr_flat_punch")
            .help("A punch with the main hand (`vr_flat_punch off` for the off hand): the same motion the fire button of a "
                  "hand holding a swinging weapon makes, and V's punch. Flatscreen play only."),
        header("The Game"),
        command("Official Campaign Status", "vr_campaign_status")
            .help("Owned data and language readiness; active native campaign context."),
        command("Dopa Finale Text", "loc_probe $map_dopa_endtext_final")
            .help("Preview the resolved completion text. loc_probe <key> [arguments] also checks formatted expansion strings."),
        command("Campaign File Sources", "vr_campaign_probe")
            .help("Actual resolved sources for VR progs and colliding official maps; vr_campaign_probe <filename> checks any virtual file."),
        command("Music File", "vr_music_which")
            .help("vr_music_which [track]: the file a CD track plays from (the map's own track by default) and the folder it "
                  "comes from: the active campaign's, Quake's, a mod's or a map package's (never another campaign's mounted "
                  "for its models and sounds, Dwell's or Quoth's)."),
        command("Music Decode", "vr_music_decode")
            .help("vr_music_decode [track] [ms]: decodes the first 3 s of the map's CD track (or that track) as the music "
                  "plays it and prints the file, the format, the decoder (stb_vorbis on the Quest), the rate, the frames "
                  "and the peak. Needs the sound on."),
        command("Mission Pack Status", "vr_pack_status")
            .help("Prints whether Hipnotic and Rogue are available, missing or incomplete/corrupt. Both are optional for the Quake campaign."),
        command("Headset", "vr_status").help("vr_status: the backend, the eyes' sizes, the hidden area, the head's and hands' poses."),
        command("OpenXR Runtime Choice", "vr_xr_runtime_explain")
            .help("vr_xr_runtime_explain: what Headset > OpenXR Runtime chooses now and why: the runtimes installed and running, the order they are tried in, the OpenXR API layers installed and the other programs' DLLs in the game (overlays). Each VR start is logged in qvr_openxr.txt in the game folder (quakevr): what was tried, what the loader loaded, what failed."),
        command("Player", "vr_dumpplayer")
            .help("vr_dumpplayer [client]: a player's VR fields in the game (hands, weapons, hotspots)."),
        command("Models Check", "vr_model_check 1")
            .help("vr_model_check 1: every entity's model index against its model's name, and your models against the "
                  "server's; each mismatch listed (a saved game loaded wrong: buttons drawn as gibs). 0 wrong is right."),
        command("View", "vr_dumpview")
            .help("vr_dumpview: the hands, grips, palms, fingers and every entity drawn in the view (long)."),
        command("Aim Check", "vr_aim_check")
            .help("vr_aim_check: each held gun's shots against its drawn barrel and the controller's aim (degrees: Show "
                  "Controller Laser's red, green, white), their pitches, and the wrist's bend; and the shot, barrel and sight "
                  "line in the hand's frame (the same at any roll)."),
        command("Hand Check", "vr_hand_check")
            .help("vr_hand_check: each hand's aim, drawn weapon and drawn hand against the controller's grip pose (the one "
                  "Show Controller's ghost is drawn from): turn and place. Hold still and roll the controller: they should "
                  "not change."),
        command("Body Pitch", "vr_body_pitch")
            .help("vr_body_pitch: the body's forward tilt now (Body > Lean Forward Under Water): its angle and target, why "
                  "(swimming), the water level, standing on the bottom, and the distance to a ledge you can climb out at "
                  "(-1: none near)."),
        command("Body Pitch Self-Test", "vr_body_pitch_test")
            .help("vr_body_pitch_test: the under water lean's states through its ease (dry, half under, under, by a "
                  "ledge, holding on, on the bottom, off, out again, bobbing), each smooth: N passed, M failed."),
        command("Torch Lights", "vr_torch_lights_list")
            .help("vr_torch_lights_list: the torches' and flames' lights lit now (Graphics > Lights > Torch Lights): each one's "
                  "entity (a map's static one or a live one, such as the toolgun's Fire tab's), where, how far it reaches."),
        command("Flame Wobble", "vr_flame_wobble_info")
            .help("vr_flame_wobble_info: the hands' speeds, the flames swinging now (their lean and the most since the "
                  "last time), how many the map's wind can reach, the nearest flame model and torch fire to you (where "
                  "to sweep a hand)."),
        command("Flame Wind Test", "vr_flame_wind_test")
            .help("vr_flame_wind_test: a gust over this map's flames (The Hub has them outdoors and under roofs): those "
                  "under the open sky bend with it, the others stand, one carried under a roof eases upright. About 20 "
                  "seconds; ends on its own line."),
        command("Chainsaw Cord Hint", "vr_chainsaw_cord_info")
            .help("vr_chainsaw_cord_info: whether you have pulled a chainsaw's cord yet (Debug > Tunables: "
                  "Cord Hint), the handle's dangle now and the most since the last time. "
                  "vr_chainsaw_cord_pulled 0|1 sets it, as a pull does."),
        command("Bullet Time Now", "vr_bullettime").help("vr_bullettime: starts or stops bullet time, as the gadget's button."),
        command("Bullet Time Meter", "vr_bullettime_meter")
            .help("vr_bullettime_meter [level]: prints bullet time's meter and how it fills; with a level (0 .. 1) sets it. "
                  "Debug > Bullet Time 1 prints each hit's refill."),
        command("Empty the Bullet Time Meter", "vr_bullettime_meter 0")
            .help("vr_bullettime_meter 0: the meter empty, to try earning it back by hurting enemies."),
        command("Distortion Trails", "vr_bullettime_trails_list")
            .help("vr_bullettime_trails_list: each distortion trail (its kind, places, head, age), their strength now and "
                  "the vertices made."),
        command("Slow Motion Clocks", "vr_slowmo_probe")
            .help("vr_slowmo_probe [classname | number]: the time scale, the server's, real, slowed and client's clocks, the "
                  "player's origin and velocity, the main hand's speed and lag behind the controller (and an entity's)."),
        command("Body Calibration", "vr_bodycal_print").help("vr_bodycal_print: the body calibration's state and result."),
        command("Wrists and Grips", "vr_bodycal_debug").help("vr_bodycal_debug: one line a hand, next frame: the wrist and the grip."),
        header("World and Physics"),
        command("Carve the World Ahead", "vr_test_carve_world cylinder 44 64")
            .help("vr_test_carve_world [shape] [radius] [length] [detail]: the map's own wall ahead carved (Path 3 stage A, "
                  "DEFORMATION.md): its brushes round the hole made runtime brushes with the wall's textures, then the "
                  "shape cut out of them; walk through. The map's outside walls stay whole."),
        command("Carved World Report", "vr_geomod_dump")
            .help("vr_geomod_dump: the carved boxes, the world brushes by kind (breakable, unbreakable, sky) and the "
                  "promoted pieces."),
        command("Carved World Pieces Check", "vr_hull_carved check")
            .help("vr_hull_carved check [n]: the carved brushes' pieces and the trees that find them by place, then "
                  "20000 random points, boxes and sweeps round the craters asked through the trees and by walking "
                  "every piece: the answers must be the same, and each way is timed. vr_hull_carved time 1 counts the "
                  "game's own asks (printed by vr_hull_carved); vr_hull_carved walkall 1 walks every piece, as before."),
        command("Carved World Sweeps Verify", "vr_hull_carved verify 1")
            .help("vr_hull_carved verify 1: every sweep the game asks of the carved world is asked again as before "
                  "carvedtrace (each leaf of a carved brush meeting its pieces again, every piece in the sweep's "
                  "bounds) and the answers compared bit for bit; vr_hull_carved prints the count, vr_hull_carved verdict "
                  "ends on a verdict, verify 0 stops."),
        command("Carved World: Cost a Frame", "vr_geomod_perf 24")
            .help("vr_geomod_perf [frames]: the recent frames that did carved-world work (an explosion's crater: promote, "
                  "merge, cut; the brushes made, their slots uploaded, their light baked, the rubble), each step's "
                  "milliseconds and the frame's own CPU time."),
        command("Carved World Floods", "vr_geomod_water; vr_geomod_water boxes")
            .help("vr_geomod_water [boxes]: the craters flooded from a liquid they broke into (floods, cells, surface "
                  "polygons and models, rising, the main thread's and the pool's milliseconds, spills, the cells' hash: the same on a "
                  "remote client); boxes: each carved box, whether a liquid meets it, its carved cells next to one."),
        command("Carved World Floods by Pool", "vr_geomod_water pools")
            .help("vr_geomod_water pools: the flooded cells by liquid and surface height (cells, the liquid in them in "
                  "cells, those from a map's pool), the pools' cells drained and the waterfalls showing. vr_geomod_water "
                  "trace toggles a line a pool each time the floods are worked out; vr_geomod_water slice xz <y> <x0> "
                  "<z0> <x1> <z1> draws the cells along x at y (d: a pool's drained, v: flooded over its level)."),
        command("Blast Where You Look", "vr_geomodwater_test look")
            .help("vr_geomodwater_test look [pitch yaw [x y z]]: a rocket's blast (120) where your view looks (or along "
                  "those angles, from that eye), as a shot there would carve it; then vr_geomodwater_test react: once "
                  "the floods are quiet, the liquids by kind, any overrunning the other's basin, the obsidian made where "
                  "water met lava and its steam (bursts, particles, the most in a frame), in the console."),
        command("Liquids' Reactions Report", "vr_geomodwater_test react none")
            .help("vr_geomodwater_test react [none]: once the floods are quiet, the flooded cells by liquid, those of "
                  "one liquid where the map had the other (overrun: none once sealed), the obsidian boxes made where "
                  "water or slime met lava, their reactions and steam bursts and particles (one capped burst a "
                  "reaction), in the console."),
        command("Carved World Floods' Cost", "vr_geomod_water cost")
            .help("vr_geomod_water cost on starts a fresh recording, cost off stops it. This report prints a "
                  "row a carve in milliseconds: on the main thread its lists, its result, the rising surface's models, "
                  "the wave mesh's surfaces taken and its buffers swapped (and the most of these in one frame); on the "
                  "job pool the floods' working out and the wave mesh made again; then its frames' periods: all from its first "
                  "step to its last and those with a step, the late ones (a missed refresh) counted. vr_geomod_water "
                  "off|on: no floods at all, a cost run's control (console only, not saved)."),
        command("World Cells Report", "vr_cells_dump")
            .help("vr_cells_dump: the world's cells (their size and count), the runtime brushes and carved boxes they "
                  "hold, and each module told of the carve's changes (grass, moss, webs, map light shadows): the cells "
                  "it last took and what it rebuilt for them; the collision's carved brushes kept at the last carve."),
        command("Carved World in Multiplayer", "vr_geomod_net stats; vr_geomod_net hash")
            .help("vr_geomod_net stats / hash: hosting, each client's carve records sent and the world pieces held "
                  "back (a remote client replays the carves); a remote client, its replays, mismatches and the pieces "
                  "taken as they are; the world pieces' hash (compare the host's and a client's)."),
        command("Mismatch the Next Carve Replay", "vr_geomod_net mismatch")
            .help("vr_geomod_net mismatch (a remote client): the next carve it replays counts as differing from the "
                  "host's: undone, its pieces asked for and taken as they are (the fallback's test)."),
        command("Physics Props", "vr_physics_list")
            .help("vr_physics_list: the props in the physics (more with Physics Bodies logged)."),
        command("Active Ragdolls", "vr_ragdoll_active_list")
            .help("vr_ragdoll_active_list: each active ragdoll (vr_ragdoll_active): how long driven, its legs', torso's, arms' and head's strength, its pelvis pin, what its death does (stumbled, a hand on the wound, crawling); and the drive's cost a frame."),
        command("Ragdoll Goals: Measures", "vr_raggoals_stats")
            .help("vr_raggoals_stats: an aiming ragdoll's measures since the last reset, each way (vr_raggoals 0 and 1): its torso's, gun arm's and head's jitter, each goal's share of frames reached or blocked and its time to reach, the solve's cost a frame (RAGDOLL_GOALS.md). Set vr_debug_ragdoll 2 for each goal's line every frame."),
        command("Ragdoll Goals: On", "vr_raggoals 1")
            .help("vr_raggoals 1 (the default): an armed ragdoll firing while down aims by goals: its gun at you a bit above its shoulder in 0.75 s, its torso turned to you in 1 s, its head facing you in 0.1 s (Debug > Tunables, \"Ragfire Goals\")."),
        command("Ragdoll Goals: Off (Old Drives)", "vr_raggoals 0")
            .help("vr_raggoals 0: ragfire2/3's own arm, wrist, torso and head drives instead (to compare)."),
        command("Ragdoll Goals: Reset Measures", "vr_raggoals_stats reset")
            .help("vr_raggoals_stats reset: forget the ragdoll goals' measures (then let an armed grunt fire while down, and read them)."),
        command("Aim at the Nearest Ragdoll's Arm", "vr_ragdoll_aim arm")
            .help("vr_ragdoll_aim <part> [units]: turns your view (the flat crosshair) at the middle of the nearest ragdoll's part named so (arm, forearm, thigh, shin, head, chest), standing you that far from it first if given; then H grabs it (flatgrablimb_test.sh)."),
        command("Strike Holding Hands", "vr_ragdoll_env_hit")
            .help("vr_ragdoll_env_hit [speed]: each dying monster's hand holding on to a wall or a ledge struck as a shot strikes it: it lets go (Debug > Tunables: Grab Ledges)."),
        command("Test: Knock Hands Off a Ledge", "vr_ledgebreak_test a")
            .help("vr_ledgebreak_test <a|b|c|d>: the next monster hanging from a ledge by both hands (knock one off a lip first) is shot in its body (it holds on), on its left hand (that one lets go), then your feet are put on its right hand (it falls); b: an axe blow and a nail, c: a blast, d: one hand is enough. PASS/FAIL lines in the console (ledgebreak_test.sh; Ragdoll Tool > Shove > Ledge rows)."),
        command("Hit the Nearest Monster: Leg", "vr_test_hit 4")
            .help("vr_test_hit <n>: the live monster nearest you struck by a shot of yours (vr_test_hit_damage, never a kill) on its body (1), head (2), an arm (3) or a leg (4): a hit reaction to watch (Gibs and Corpses > Ragdoll Settings, Hit Reactions). vr_test_hit_calm 1: no pain frames, it doesn't turn on you."),
        command("Hit the Nearest Monster: Head", "vr_test_hit 2")
            .help("vr_test_hit 2: the live monster nearest you struck on its head (see Hit the Nearest Monster: Leg)."),
        command("Nearest Monster Guards Its Head", "vr_test_guard 1")
            .help("vr_test_guard 1: the live monster nearest you throws its arms up before its face for 0.6 s, as when your hand swings at its head (Gibs and Corpses > Ragdoll Settings > Guard the Head; standing: Hit Reactions on Limbs; a ragdoll: its body's arms)."),
        command("Hit Reactions Now", "vr_hit_react_info")
            .help("vr_hit_react_info: the monsters flinching now, each blow's age, part, size and whether its bones or its whole model take it."),
        command("Kill the Nearest Monster", "vr_test_kill 1")
            .help("vr_test_kill <n>: the live monster nearest you killed by a shot of yours struck on its body (1), head (2), an arm (3) or a leg (4): an active death to watch (Gibs and Corpses > Ragdoll Settings, Active Deaths)."),
        command("Hurt the Nearest Monster", "vr_test_hurt 15")
            .help("vr_test_hurt <damage>: the live monster nearest you takes that much from a shot of yours (15 here: half a grunt's health); earned bullet time's meter fills by it."),
        command("Cut the Nearest Monster's Leg Off", "vr_test_cut 3")
            .help("vr_test_cut <n>: the live monster nearest you killed by a sword's cut at its left arm (1), right arm (2), left leg (3), right leg (4), both legs (5), left forearm (6), left shin (7) or head (8); n + 10: the dead one nearest you cut so. With React to Lost Limbs: he balances on one leg, holds the stump, writhes, crawls with no legs."),
        command("Cut the Nearest Monster's Arm Off", "vr_test_cut 1")
            .help("vr_test_cut 1: the same at its left arm: his right hand to the stump."),
        command("Cut Both Its Legs Off", "vr_test_cut 5").help("vr_test_cut 5: the same at both legs: he crawls on his arms."),
        command("Ragdolls", "vr_ragdoll_list 2")
            .help("vr_ragdoll_list [1|2]: each ragdoll (how long limp, its parts awake, where it lies; with 1 each part's mass, place and speed and the hands holding it; with 2 also how far its flames are from its limbs), and Box3D's bodies (Gibs and Corpses > Ragdoll Settings)."),
        command("Dwell Brute's Spanning Triangles", "vr_ragdoll_rig_spans progs/e2/mon_brute.mdl")
            .help("vr_ragdoll_rig_spans <model> [max]: a rig's triangles whose corners lie on bones not joined to each "
                  "other (they stretch across the ragdoll as its limbs part), each one's vertices and bones, and how many."),
        command("Enforcer Ragdoll Without Its Pack", "vr_ragdoll_rig_hulls_test")
            .help("vr_ragdoll_rig_hulls_test: the armed enforcer's ragdoll parts hold nothing of its backpack (a worn pack "
                  "of its own now), the grunt's and knight's parts each a hull; prints rig_hulls: N passed, M failed."),
        command("Every Ragdoll Rig", "vr_ragdoll_rig_sweep")
            .help("vr_ragdoll_rig_sweep: every monster model with a ragdoll table in the loaded game folders (Arcane Dimensions' with -game ad), its rig derived: how many rigged, and why any did not (\"bone ... got 0 vertices\")."),
        command("Grunt's Ragdoll Rig", "vr_ragdoll_info")
            .help("vr_ragdoll_info [model]: the rig derived from the grunt's animation: each bone's vertices, joint, pivot and limits, how well the bones fit the frames."),
        command("Smooth Animation Check", "vr_anim_smooth_check")
            .help("vr_anim_smooth_check [model ...]: each rigged monster's frames drawn as Model Animation Smooth draws them (r_lerpmodels 3): the weights at the frames (exact), how near a frame the shape is just off it, how far mid-frame it is from Quake's blend, and how much limbs turning 30 degrees or more shrink mid-frame (Quake's blend, the spline, with the swung limbs)."),
        command("Monsters' Blow Lines",
                "vr_blowline_dump progs/knight.mdl knight_atk1 knight_runatk1;vr_blowline_dump progs/ogre.mdl ogre_swing1 ogre_smash1;vr_blowline_dump progs/demon.mdl demon1_atta1;vr_blowline_dump progs/shambler.mdl sham_smash1 sham_swingl1 sham_swingr1;vr_blowline_dump progs/dog.mdl dog_atta1")
            .help("vr_blowline_dump <model> <frame function>... (a map loaded): the line a monster's own blow has at each frame of "
                  "that animation, read from its model (the directional parry: vr_blowline.cpp): its limb's or weapon's ends, how far "
                  "it sweeps, the direction square to it: what your weapon should lie along. Show Disarm Volumes draws them on the monsters."),
        command("Steady Vertices Check", "vr_mdl_dequant_check")
            .help("vr_mdl_dequant_check [model ...]: each model's vertices dequantised (as drawn): its animation runs and loops, the largest offset from the stored values (at most half a step), how much the vertices' second differences shrink (all of them; the slow parts, where the file's rounding shows), the loops the game's QuakeC plays (their seams: second differences there and inside, stored, as before and now), how far the normals turn from frame to frame, the time it takes, and the load totals."),
        command("Skeleton Warp Check", "vr_anim_warp_check")
            .help("vr_anim_warp_check [model ...]: each rigged monster's warping (how much its vertices move on their bones from frame to frame, against the rigid limbs: the second difference along its animations, units) in its frames as stored and as drawn now (Rebuild From Skeleton, Rebuild Joints From Two Bones), and how far the drawing departs from the frames; the ogre's must be at most 0.8 of its frames'. Ends with a verdict line."),
        command("Smooth Animation Rig Hashes", "vr_anim_smooth_rig_hash")
            .help("vr_anim_smooth_rig_hash: each rigged model's rig data as made (the poses each bone fits badly in, the rebuilt keys, the rest rows, the fit statistics) hashed, by name: two builds' printouts compare their rig data byte for byte."),
        command("Smooth Animation Models", "vr_anim_smooth_info")
            .help("vr_anim_smooth_info [model [frames]]: the models drawn smoothed: the frames that follow by name or were seen, the rig's bones and how many poses each is fitted too badly in to swing."),
        command("Trace Nearest Monster's Motion", "vr_anim_smooth_trace 180")
            .help("vr_anim_smooth_trace <frames> [<entity> | <model>]: the nearest monster's drawn animation over the next frames (here 180): how much its points' speed changes from frame to frame (median, p95, most), printed at the end. Run it with Model Animation on Quake's Blend, then Smooth, to compare (even frames: vr_fixed_frames 1)."),
        command("Pin Nearest Monster Mid-Swing", "vr_anim_smooth_pin 41 42 0.5 -1 -1 ogre")
            .help("vr_anim_smooth_pin <frame1> <frame2> <blend> [<frame0> <frame3> [<entity> | <model>]]: a monster (here the nearest ogre: its chainsaw swing) drawn held between two frames, to compare Model Animation's settings on it; vr_anim_smooth_pin off lets it go."),
        command("Unpin Monster", "vr_anim_smooth_pin off").help("vr_anim_smooth_pin off: the pinned monster animates again."),
        command("Corpse Poses", "vr_corpse_poses")
            .help("vr_corpse_poses [1]: every dead monster and placed corpse: its model, "
                  "frame and where that is in its death, a ragdoll or why not; those "
                  "drawn mid-death (upright) are counted as not lying. 1: the counts only."),
        command("Corpses in the Physics", "vr_corpse_list")
            .help("vr_corpse_list: each corpse's body (fixed or pushable, box or pose, mass), where it lies, and what touches it (Gibs and Corpses > Corpse Collision)."),
        command("Held Props", "vr_carry_check")
            .help("vr_carry_check: each held prop's place and axes in the hand, drawn vs where the game has it, and the fist's gap to it (cm)."),
        command("Drawn in the Hands", "vr_held_report")
            .help("vr_held_report: for each hand, what the game says it carries and what is drawn in it (its model, its +x in the hand, how much of it is on the screen): a carried thing the hand looks empty with."),
        command("Props in Floors", "vr_physics_sink").help("vr_physics_sink: how far each prop sinks into the floor."),
        command("Props in Walls", "vr_physics_inlevel")
            .help("vr_physics_inlevel: how far each prop's box is inside walls, floors and doors (a prop held in both hands pushed into a wall should be at 0)."),
        command("Prop Approach", "vr_physics_approach")
            .help("vr_physics_approach [number | classname]: how close your box gets to the first explosive box's face from 16 directions round it (the same from every side, and as close as to a wall: your half-width)."),
        command("Watch Props Entered", "vr_physics_inside 1")
            .help("vr_physics_inside [1 | 0]: counts the frames you spend inside a solid prop's drawn shape (where none of your moves may go) and prints each time you pass into one; with no argument, the count so far (Misc/quakevr/propphase_sweep.py: the toppled-box sweep)."),
        command("Props Entered", "vr_physics_inside")
            .help("vr_physics_inside: how many times, and frames, you were inside a solid prop's shape since the watch started, and how deep."),
        command("Weights", "vr_weight_table").help("vr_weight_table: the weapons' and props' masses (the level's props too)."),
        command("Throws by Weight", "vr_throw_table")
            .help("vr_throw_table [hand m/s] [flick m/s]: how fast and far each "
                  "weapon and prop is thrown, one hand and two, by a hard throw (8 m/s, 2 of it the wrist's flick), with "
                  "Throws by Weight off and on; the least speed each hurts at, and the most spin one hand and two give it."),
        command("Ledges Ahead", "vr_climb_probe")
            .help("vr_climb_probe: the ledges 16 to 64 units ahead of you, and why each holds or not."),
        command("Rocks and Bricks", "vr_debris_list").help("vr_debris_list: the rocks and bricks placed in this map."),
        command("Crates", "vr_crates_list")
            .help("vr_crates_list: the crates in this map (health, resting), how many pieces lie about, and any two placed into each other."),
        command("Gear (Hidden When Dead)", "vr_gear_status")
            .help("vr_gear_status: what of the gear is drawn (holstered guns and their parts, holster sleeves, ammo pouch, grenade pouch, flashlight and cord, wrist gadget, body) and whether the HUD is the status bar on a hand: dead, with Hide Gear When Dead, only the status bar."),
        command("Hit Detection", "vr_hitmodel_stats")
            .help("vr_hitmodel_stats: precise hit detection's tests so far (hits, shots through a box beside the model) and their cost."),
        command("Hit Detection: Check the Box Skips", "vr_hitmodel_boxcheck 1")
            .help("vr_hitmodel_boxcheck 1: each model test a drawn body's box skips is also run the whole way; Hit Detection then says how many answered differently (never, if sound), and how many of a skipped body's vertices fell outside its sure box (never). 0 skips (the default), 2 never skips, 3 skips without the sure box (the timing before)."),
        command("Wounds", "vr_wounds_info").help("vr_wounds_info: the wound masks in use."),
        command("Flesh Dents", "vr_gore_dents_info")
            .help("vr_gore_dents_info: the bodies with flesh dents, their dents, the cost of placing them."),
        command("Dent the Nearest Monster: Nail", "vr_wounds_test nearest 2 20 0 6")
            .help("vr_wounds_test nearest 2 20 0 6: a nail's wound and flesh dent on the monster nearest you, from your view (Gore > Flesh Dents)."),
        command("Dent the Nearest Monster: Blade", "vr_wounds_test nearest 3 40 0 10")
            .help("vr_wounds_test nearest 3 40 0 10: a blade's long dent on it."),
        command("Dent the Nearest Monster: Blast", "vr_wounds_test nearest 4 80")
            .help("vr_wounds_test nearest 4 80: a blast's crater on its side facing you, a couple of lesser dents round it."),
        command("Bloody Hands and Washing", "vr_gore_hands_info")
            .help("vr_gore_hands_info: the blood on your hands and body (texels), the wounds kept to re-open, the wash and its re-opening, and the blood on your weapons and props."),
        command("Decals and Gore", "vr_decal_count").help("vr_decal_count: the decals and gore pieces in the world."),
        command("Permanent Decals", "vr_permdecal_info")
            .help("vr_permdecal_info: the marks baked for good: faces laid out, pages and atlas slots used, the atlas's layers and memory, marks baked, pages given up when it was full at its most, the flushes' cost."),
        command("Particle Lighting", "vr_particle_light_report")
            .help("vr_particle_light_report: the last frame's lit particles (Lit Particles), their mean light and colour against unlit, and the lightmap traces it took."),
        command("Particle Census", "vr_particle_census")
            .help("vr_particle_census: the live particles by kind (lying flat, on a liquid, still, emissive, bubbles, long-lived) and by atlas cell, and the last frame's lit ones and light traces."),
        command("Model Lighting", "vr_model_ambient_show").help("vr_model_ambient_show: the six nearest entities' ambient light."),
        command("Ambient Occlusion", "vr_ao_show").help("vr_ao_show: the ambient occlusion's occluders and bake."),
        command("AO Bakes on Disk", "vr_ao_cache_info")
            .help("vr_ao_cache_info: the models' occlusion bakes read from the disk cache (cache/ao) this session, baked, rejected and written, and the folder's files."),
        row(opt::vr_ao_cache),
        header("Hands and Weapons"),
        command("Lying Roll", "vr_prone_roll_report")
            .help("vr_prone_roll_report: lying down in a headset, which way the body lies (belly, a side, the back): the roll "
                  "read from the head and hands and eased, its confidence, the side, whether the ammo pouch can be reached, "
                  "the body's line and the cues (proneroll: a line)."),
        command("Lying Roll: Watch", "vr_prone_roll_report watch")
            .help("vr_prone_roll_report watch: on or off, the Lying Roll line every quarter second while lying down."),
        command("Hand Rig", "vr_hand_rig_info").help("vr_hand_rig_info: the hand's rig against the compiled one."),
        command("Wrists (Bare Forearms)", "vr_body_wrist_info")
            .help("vr_body_wrist_info: per hand, the body drawn (bare or with bracers), the hand's size against the body, how "
                  "far the arm's wrist is from the hand's, where the wrist is, the forearm's direction and the wrist's bend; "
                  "the body's and the hands' light (with bare forearms the hands are lit as the body)."),
        command("Grasp Spheres", "vr_grasp_spheres").help("vr_grasp_spheres: the fingers' and the palm's contact spheres."),
        command("Grip Frames", "vr_grip_frame")
            .help("vr_grip_frame: each hand's grip frame (the palm and the grip channel) that held props are placed by."),
        command("Weapon Anchors", "vr_anchor_where")
            .help("vr_anchor_where: where the held weapons' anchors are this frame (muzzle, ammo button and screen, magazine and well); vr_anchor_info <model> <anchor> where one binds on its model."),
        command("Ammo Screen on Model", "vr_debug_screen_where 1")
            .help("vr_debug_screen_where 1: the held gun's ammo screen prints where it is on its model, once (centre, right, up and a font pixel in model units): the numbers make_screen_housing_<gun>.py fits a housing to."),
        command("Look at Ammo Screen", "vr_debug_screen_cam 120")
            .help("vr_debug_screen_cam 120 (flatscreen play): the fly camera goes square in front of the held gun's ammo screen, 120 of its font pixels away, for a straight look at its text. F8 or vr_flat_flycam_toggle: back in your eyes."),
        toggle("Off Hand's Ammo Screen", vr_debug_screen_offhand)
            .help("vr_debug_screen_offhand: the two rows above act on the off hand's gun (in the left hand: drawn mirrored) instead of the main hand's."),
        command("Sight Lines", "vr_sight_lines").help("vr_sight_lines: every weapon's sight line (Align Sights)."),
        command("Sight Check", "vr_sight_check").help("vr_sight_check: the held weapon's sights against its aim."),
        command("Wrist Gadget", "vr_gadget_info")
            .help("vr_gadget_info: the gadget's pose (once it has been drawn) and the hologram's messages up now."),
        command("Wrist Gadget Next Page", "vr_gadget_page 1")
            .help("vr_gadget_page 1: the wrist gadget's next page, as its outer button (the HUD, Arcane Dimensions' page with its data loaded, the scoreboard in multiplayer), and prints the one shown."),
        command("Wrist Gadget Scoreboard", "vr_gadget_scores")
            .help("vr_gadget_scores: the wrist gadget's scoreboard page's rows as it draws them (multiplayer: each player's frags, in the scoreboard's order, you, talking)."),
        command("View Text Follow", "vr_view_text_status")
            .help("vr_view_text_status: the messages in front of you: the yaw they follow now (vr_view_text_smooth) and the head's."),
        header("Other"),
        command("Limits", "vr_limits")
            .help("vr_limits: every hardcoded limit's usage against its maximum (cvars, memory, models, edicts, lights...)."),
        command("Sound Counter Wrap", "vr_snd_wrap_test 1")
            .help("vr_snd_wrap_test 1: the sound's sample counter jumps to a buffer short of its wrap (after ~6h45m of play; it "
                  "used to stop every sound, the torches for good): the torches and lava should sound on through it. "
                  "vr_snd_wrap_test 2 after \"sample counter wrapped\": the static sounds checked."),
        command("Network: Entities Sent", "vr_net_stats")
            .help("vr_net_stats [reset]: the entities in use, and for each client the entities in sight and sent in its last "
                  "datagram, their bytes and its room (1400 to a remote client), the peak, the mean, the frames that were full."),
        command("Server Rules", "vr_serverrules")
            .help("vr_serverrules: the settings the server judges by for every player (every balance page's, the gameplay "
                  "preset's, the melee timing): how many, those off their defaults, and on a remote server's client the "
                  "server's against yours."),
        command("Server Rules: Self-Test", "vr_serverrules_selftest")
            .help("vr_serverrules_selftest: a remote server's rule values as a client takes them: not finite or not a "
                  "number refused, past the menu's range clamped to it; every default and gameplay preset value in range."),
        command("Server Text: Self-Test", "vr_servertext_test")
            .help("vr_servertext_test: which console commands a server you join may run in your game (screen tints, fog, the "
                  "sky...) and which are refused (settings, binds, files, quitting)."),
        command("Network: Control Reply Budget", "vr_net_ctlbudget selftest")
            .help("vr_net_ctlbudget [selftest]: the server-info, player, rule and reject replies refused so far (each source "
                  "address has a byte budget: no reflector); selftest: a budget spent, refused, refilled."),
        command("Network: Players Seen", "vr_mp_status")
            .help("vr_mp_status: the players this client sees (entity, name, where, whether the last message carried them) "
                  "and, hosting, the server's clients. The multiplayer harness (Misc/quakevr/mp) reads the same lines."),
        command("Network: Map Check Hashes", "vr_mapcheck")
            .help("vr_mapcheck [map]: this game's hashes of the map's .bsp and of its permanent entities' file (the ones a "
                  "joining client compares with the server's): run it on two machines to compare them by hand."),
        command("Splitscreen: Join Screen", "menu_splitscreen")
            .help("menu_splitscreen: the join screen (Multiplayer > Splitscreen, flatscreen): controllers join with A or "
                  "Start, leave with B; a joined controller's Start starts the game (or goes back to it). "
                  "Without a controller: seat_mockpad <pad> 1, then seat_join <pad> (a pretend one, the console's)."),
        toggle("Diagnostic: Force Desktop Seat", vr_coop_flatseat)
            .help("vr_coop_flatseat (mixedseats; SPLITSCREEN.md, \"Mixed VR + flat seats\"): in the headset hosting a local "
                  "coop or deathmatch game (maxplayers 2 or more), a second player joins on the desktop window: the "
                  "keyboard, the mouse and the controllers are his, the headset's controllers yours. Phase 1: he plays "
                  "but the window does not show his view yet (seat_status lists him)."),
        command("Local Co-op: Mixed Seats Test", "vr_seat_mixed_test")
            .help("vr_seat_mixed_test: in the headset, in a local coop game (maxplayers 2): the flat-screen player joins, "
                  "walks by the desktop's W, turns by the mouse, takes a spare controller, and leaves; your seat stays "
                  "in the headset. Verdict to the console."),
        command("Local Co-op: Gestures Test", "vr_seat_gesture_test")
            .help("vr_seat_gesture_test: in a local coop game (maxplayers 2), in the headset (with the flat-screen "
                  "player) or flat: each player's teleport aim lands him alone, where his own hand aims; a drill in each "
                  "player's hand is heard steadily, one put away stops alone. Verdict to the console."),
        command("Splitscreen: Join a Seat (Pad 1)", "seat_join 0")
            .help("seat_join <pad>: that controller's player joins this local coop or deathmatch game (maxplayers 2 or "
                  "more) as the next free seat, in a server slot of its own. Seats 2-4 play headless until the per-seat "
                  "views (SPLITSCREEN.md, phase 7): seen by the others, not drawn yet."),
        command("Splitscreen: Fill to 3 Players (Pretend Pads)", "seat_fill 3")
            .help("seat_fill <1-4>: pretend controllers (idle mock pads, no hardware) join until that many players play "
                  "(splitfix): splitscreen's tiles without the controllers. In a local coop or deathmatch game they join "
                  "it now; else the next one (Multiplayer > Splitscreen's Start). A smaller number sends pretend ones "
                  "away. Drive one with seat_mockpad <pad> 1 <lx ly rx ry>, or seat <n> <command>."),
        command("Splitscreen: Fill to 4 Players (Pretend Pads)", "seat_fill 4")
            .help("seat_fill 4: three pretend controllers join (with the keyboard and mouse: four players, the 2x2 "
                  "grid). seat_fill 1 sends them away."),
        command("Splitscreen: Fail the Direct3D 12 Present", "vr_d3dbridge_fail")
            .help("vr_d3dbridge_fail (splitfix): the window's Direct3D 12 present (Reflex, DLSS frame generation) fails "
                  "as when the graphics device is removed (his frozen splitscreen picture): it lets the window go and GL "
                  "presents into a new window (the window may blink once). The picture must keep moving; Reflex and DLSS stay off "
                  "until the game restarts. For the tests: vr_d3dbridge_fail main, present, ready, shared, idle or all has "
                  "those signals fail, late <ms> or latepresent <ms> holds a queue back."),
        command("Splitscreen: Leave the Last Seat", "seat_leave")
            .help("seat_leave [n]: seat n (or the last one that plays) leaves the game, the game running on; in coop his "
                  "things are kept for his return by name."),
        command("Splitscreen: Seats Status", "seat_status")
            .help("seat_status: each seat, its pad, its connection, signon and server slot."),
        command("Splitscreen: Seat 2's Menu", "seat_menu 2")
            .help("seat_menu <n>: opens or shuts seat n's own menu in its tile, as its pad's Start does (Resume, Look "
                  "Sensitivity, Invert Look, Controls, Controller Bindings, Customize, Leave Seat; driven by its pad). scr_splitmenu 1 gives every seat "
                  "the full menu instead; scr_splitpause: 0 a menu never pauses, 1 in coop (default), 2 also deathmatch."),
        command("Splitscreen: Seat 2's Look", "seat_look 2 _cl_name; seat_look 2 vr_body_build; seat_look 2 vr_gloves")
            .help("seat_look <n> <cvar> [value]: seat n's own name, colours or Player Appearance setting (its Start > "
                  "Customize sets them; without a value: printed, \"(seat 1's)\" while it follows seat 1's)."),
        command("Splitscreen: Seat 2 Same As Seat 1", "seat_look_reset 2")
            .help("seat_look_reset <n>: seat n's own look forgotten: it follows seat 1's name (with its number), colours "
                  "and Player Appearance again."),
        command("Splitscreen: Look Test", "vr_seat_look_test")
            .help("vr_seat_look_test: run in a coop game of 4 slots, flatscreen (Misc/quakevr/seat_look_test.sh): each "
                  "seat's prints in its own tile, seat 2's menu swallowing its d-pad and drawn in the menus' red, seat 2's "
                  "own name, colours and build. A mock pad joins seat 2. \"seat_look_test: N passed, M failed\"."),
        command("Splitscreen: Feet on the Floor", "vr_feet_floor")
            .help("vr_feet_floor: this seat's drawn feet over the floor under them, in units (below 0: sunk in it): your own "
                  "body's lowest foot vertex and every other player's body's soles. A flat-screen body stands on its box's "
                  "floor (flatfeet), and this seat's view, posed head and body eye height over its box's feet (deskcam)."),
        command("Flatscreen: Eye Height Test", "vr_flat_eye_test")
            .help("vr_flat_eye_test (Misc/quakevr/flat_eye_test.sh): standing still in a flat-screen game, the view and the "
                  "posed head at the body's own eye height over the box's feet, the lower foot "
                  "on the floor. \"flat_eye_test: N passed, M failed\"."),
        command("Flatscreen: Body Out Of The View Test", "vr_flat_bodyview_test")
            .help("vr_flat_bodyview_test [trace] (Misc/quakevr/flat_bodyview_test.sh): in a flat-screen game on vrtesthall, "
                  "every drawn frame's view against your own trunk as posed for it: looking up (30 to 90 degrees), crouched "
                  "and standing, still, walking and strafing, none of it is in the view and the eye stays clear of its "
                  "skin; looking down it is seen. \"flat_bodyview_test: N passed, M failed\"."),
        command("Splitscreen: Feet Test", "vr_flat_feet_test; deathmatch 0; coop 1; maxplayers 4; map vrtesthall")
            .help("vr_flat_feet_test (Misc/quakevr/flat_feet_test.sh): a coop game on vrtesthall, flatscreen; a mock pad "
                  "joins seat 2: each seat's own feet and its copy of the other's, standing, crouched and walking within "
                  "0.5 units of the floor; up the stairs and the ramp printed. \"flat_feet_test: N passed, M failed\"."),
        command("Network: Drawn Near Me", "vr_mp_near 0")
            .help("vr_mp_near <ent> [radius] [seconds]: the models this client draws, the lights and the sounds of the last "
                  "seconds round a player (0: you). Run it here and on another player's game with your entity number to "
                  "see what of you he gets (the sync audit's harness, mp_test.py syncaudit)."),
        command("Network: Other Players' Gear", "vr_mp_gearcheck")
            .help("vr_mp_gearcheck [ent]: each other player's or bot's copy as drawn: its hand models (two: no extra fists "
                  "in empty holsters), holstered weapons and sheaths, how far they are from its trunk and wrists, and the "
                  "sheaths' turn against its trunk (tilt, facing; mp_test.py botgear)."),
        command("Network: Holsters vs the Defaults", "vr_mp_holster_defaults")
            .help("vr_mp_holster_defaults [1]: your holsters' places as the other players get them (each player's copy "
                  "wears his own; a bot's the shipped settings') against the shipped ones: how many differ (0 at the "
                  "defaults). 1 also prints them, the table a bot's copy wears (mp_test.py holstersync)."),
        command("Network: Log Physics Bodies (5 s)", "vr_mp_bodylog 5 700")
            .help("vr_mp_bodylog <seconds> [radius]: logs each tick the physics things within the radius (props, gibs, "
                  "dropped weapons, every ragdoll part): a listen host the server's truth, a remote client what it draws "
                  "(mp_bl, mp_bp lines). Run it on both games at once to compare (mp_test.py ragsync)."),
        command("Network: Log Armed Enemies as Drawn (5 s)", "vr_mp_armlog 5 700")
            .help("vr_mp_armlog <seconds> [radius]: logs each frame where the heads of the armed enemies within the radius look "
                  "and where the tanks and packs on their backs sit, as this machine draws them (mp_ah, mp_aw lines). Run it "
                  "on both games at once to compare (mp_test.py armsync)."),
        toggle("Network: Send Ragdolls' Parts", vr_net_ragdolls)
            .help("vr_net_ragdolls: hosting, each ragdoll in a remote player's sight goes in his snapshots by its parts "
                  "(drawn as the server has it); off, his game draws the corpse's death animation (as before ragsync)."),
        command("Network: Follow the Next Player (Navmesh)", "vr_nav_follow next")
            .help("vr_nav_follow next: you walk after the next other player along the navmesh (each press the next one; past "
                  "the last, off), your view turned and forward pressed as your own keys would. Your own move, look or "
                  "jump hands control back; it walks on after vr_nav_follow_idle s. vr_nav_follow <name | slot | 0> in "
                  "the console; Show Navmesh draws its path."),
        command("Network: Lockstep Status", "vr_mp_lockstep_status")
            .help("vr_mp_lockstep_status: the multiplayer harness's reproducible runs (vr_mp_lockstep on a dedicated server, "
                  "vr_mp_lockstep_ahead on its clients): the world's step, whether it is held, each client's newest move "
                  "run; on a client, its moves ahead of the server and whether its frames wait."),
        toggle("Network: Lockstep Move Log", vr_mp_lockstep_movelog)
            .help("vr_mp_lockstep_movelog: a lockstep server prints every move it runs, each value as the world gets it "
                  "(\"mp_movelog:\" lines): the harness compares two runs' moves, the lockstep's inputs."),
        command("Network: Trace a Player's Legs", "vr_mp_legtrace 0 2")
            .help("vr_mp_legtrace <ent> <seconds> (mpbodysync): each frame, a player's ankles off his pelvis as posed here "
                  "(0: your own body; another player's entity: your copy of him) and his body action, then each ankle's "
                  "peak (\"mp_legs:\" lines; mp_test.py bodysync)."),
        toggle("Network: Body Actions Unsent", vr_mp_test_noaction)
            .help("vr_mp_test_noaction: your moves send no body action (kick, stomp, leg sweep, wall kick): the other "
                  "players see your body stand still through them (mp_test.py bodysync's red check)."),
        command("Network: Held Weapons", "vr_mp_drawn")
            .help("vr_mp_drawn: each hand's held weapon as this client draws it (its hotspots, the two-handed hold, a weapon "
                  "carried off its handle) and, hosting, as the server places each player's from what his client sent."),
        toggle("Network: Watch Players", vr_mp_watch)
            .help("vr_mp_watch: the console says when you see each player, when one starts moving from rest and every 32 "
                  "units he travels, with a wall-clock time in ms: compare two games' consoles for the delay between them."),
        command("Network: Player Avatars", "vr_mp_avatars")
            .help("vr_mp_avatars: the other players' heads, hands and weapons as this client has them (QVR_SVC_AVATAR) and, "
                  "hosting, as the server has them from their moves."),
        command("Network: Player State Sync", "vr_mp_sync_report")
            .help("vr_mp_sync_report: each player's voice, force grab, slide and gun smoke as this client has them (yours "
                  "from your settings and the server's stats, the others' from their avatars): compare two games' consoles."),
        command("Network: Player Preferences", "vr_mp_prefs")
            .help("vr_mp_prefs: your per-player preferences (grip and reload modes, gun angles...) that differ "
                  "from the defaults and, hosting, each player's as the server judges him by (those unlike the server's own)."),
        cycle("Network: Net HUD", vr_net_hud, {{0.f, "Off"}, {1.f, "Ping, Loss"}, {2.f, "And Bytes"}})
            .help("vr_net_hud: while joined to a remote server, the top right shows your ping (your moves' round trip), "
                  "the server's datagrams lost and your walk's corrections a second; And Bytes adds the bytes each way and "
                  "the reliable resends."),
        command("Network: Server Browser", "menu_servers")
            .help("menu_servers: the server browser (Multiplayer > Join a Game > Server Browser): your favourite servers, the "
                  "ones you joined last and the LAN's, with their players and pings."),
        command("Network: Edicts in Use", "vr_mp_edicts")
            .help("vr_mp_edicts: hosting, the edicts in use and the commonest classnames: what piles up in a long game."),
        toggle("Network: Install the Server's Map", vr_mp_download)
            .help("vr_mp_download: joining a server whose map is a Download Maps package you lack, it is installed as the "
                  "Download Maps Install does (your own index, its mirrors and checks: the server names only the package), "
                  "then you join again. Off: you are told what to install, and stay out."),
        toggle("Network: Keep a Leaver's Things", vr_mp_rejoin_keep)
            .help("vr_mp_rejoin_keep: hosting a coop game, a player who leaves (quits, crashes or loses his link) and "
                  "joins again by the same name gets back his weapons, ammo, health and armour, in his old slot, until the "
                  "game ends. Off: he comes back as a new player."),
        toggle("Network: Guests May Kick and Pause", vr_mp_guest_admin)
            .help("vr_mp_guest_admin: hosting, the other players (guests) may kick players, pause the game and clean the "
                  "scene, as NetQuake let any coop player. Off: only you (the host) may; a guest who tries is told so."),
        slider("Network: Server Timeout", vr_mp_client_timeout, 0.f, 120.f, 5.f, "%.0f s")
            .help("vr_mp_client_timeout: joined to a remote server that stops answering (it crashed, its link dropped), "
                  "after 3 s the top right and the view say it is not responding; after this many seconds you are taken "
                  "back to the server browser with the reason. 0: wait as long as NetQuake did (5 minutes)."),
        toggle("Network: Draw Player Hands", vr_mp_avatar_draw)
            .help("vr_mp_avatar_draw: the other players' hands (their fingers too) and held weapons drawn where their own "
                  "games drew them; off: not drawn."),
        toggle("Network: Smooth Player Hands", vr_mp_avatar_lerp)
            .help("vr_mp_avatar_lerp: the other players' heads, hands, held and holstered weapons moved smoothly between "
                  "the server's messages, in step with their bodies (a fast turn no longer leaves them a message behind); "
                  "off: each message's places as they come."),
        slider("Network: Player Hands Filter", vr_mp_avatar_smooth, 0.f, 0.05f, 0.005f, "%.3f s")
            .help("vr_mp_avatar_smooth: with Smooth Player Hands, the other players' heads, hands and weapons follow "
                  "their smoothed places with this time constant: the eighths of a unit they come in no longer kink at "
                  "every message (rough at 90 frames a second). 0: none."),
        toggle("Network: Draw Player Bodies", vr_mp_body)
            .help("vr_mp_body: the other players' bodies drawn under their heads and hands, posed by the same code as your "
                  "own from what their games send, at their height, arm length and build, with their bracers and pauldrons; "
                  "off: their player models."),
        toggle("Network: Holsters On Their Bodies", vr_mp_holsters_on_body)
            .help("vr_mp_holsters_on_body: the other players' holstered guns and sheaths placed on their bodies as drawn "
                  "here, where yours sit on yours (as a bot's); off: as their games drew them on their own bodies."),
        slider("Network: Avatar Keyframe", vr_net_avatar_keyframe, 1.f, 72.f, 1.f, "%.0f frames")
            .help("vr_net_avatar_keyframe: hosting, a player's hands unchanged since they were last sent go again only every "
                  "this many frames (1: every frame). What a lost packet or a player just come into sight waits at most."),
        slider("Network: Calibration Send Interval", vr_net_avatarcal_interval, 0.f, 2.f, 0.05f, "%.2f s")
            .help("vr_net_avatarcal_interval: in multiplayer, your avatar calibration (height, arm length, handedness, "
                  "gloves, body) goes to the server when it changes, at most this often (a slider dragged: its last value)."),
        toggle("Network: Delta Snapshots", vr_net_snapshots)
            .help("vr_net_snapshots: hosting, a remote player's datagram (his state, the entities and the other players' hands) "
                  "goes as the changes from the last one his game acknowledged: an idle player costs nearly nothing. Off: "
                  "NetQuake's whole datagram every frame."),
        toggle("Network: Interpolation Buffer", vr_net_interp)
            .help("vr_net_interp: on a remote server, the other players and things are drawn a little behind the newest "
                  "message, between the two around that time (the delay grows with lost packets): no stop and jump when "
                  "packets are lost. Off: NetQuake's lerp between the last two messages."),
        toggle("Network: Predict Own Walk", vr_net_predict)
            .help("vr_net_predict: on a remote server, your own walking shows at once: the server's state after the newest "
                  "move it ran, your later moves replayed from it by the same code the server runs them with; a correction "
                  "eases in. Off: the server's state as it comes, a round trip late."),
        toggle("Network: Lag Compensation", vr_net_lagcomp)
            .help("vr_net_lagcomp: hosting, a remote player's shots meet the players and monsters where his screen showed "
                  "them (up to vr_net_lagcomp_most back, 0.5 s). Off: where the server has them now, so he must lead his "
                  "target by his lag."),
        toggle("Network: Moves Run One by One", vr_net_permove)
            .help("vr_net_permove: hosting, a remote player's walk runs move by move, each for his own frame's time, as his "
                  "prediction replays it. Off: once a server frame with his newest move, as NetQuake (his prediction is then "
                  "off by a move whenever two come in one frame)."),
        slider("Network: Moves Left to QuakeC", vr_net_permove_skip, 0.f, 3.f, 1.f, "%.0f")
            .help("vr_net_permove_skip: hosting, these of a remote player's moves run once a frame in QuakeC instead (1: the "
                  "hands' climb out of the water; 2: the grapple's rope; 3: both), as before they were predicted: his "
                  "prediction then corrects them. A test aid; 0 for play."),
        toggle("Movement: Bots Walk Through Moves", vr_pmove_bots)
            .help("vr_pmove_bots: bots (FrikBot) walk through the same move code as players, their stick as a move each "
                  "frame: the same speed, steps, slopes, jumps, swimming and close-quarters slowing. Off: FrikBot's own "
                  "copy of Quake's physics in QuakeC, the old path, kept as the fallback (MP_PLAN B11 part 3)."),
        toggle("Movement: Trace Walk Each Frame", vr_pmove_trace)
            .help("vr_pmove_trace: each server frame, every player's place, speed and flags after his physics printed "
                  "(pmtrace: lines), to compare two runs frame by frame. A test aid."),
        command("Network: Prediction Report", "vr_mp_predict_report")
            .help("vr_mp_predict_report: the server's states read, the moves replayed a frame, the corrections (all, and on "
                  "flat ground), the frames not predicted."),
        toggle("Network: Cull Poses", vr_net_cullposes)
            .help("vr_net_cullposes: hosting, a remote player gets the armed humanoids' arm poses only of those he can see (on: "
                  "about 1.2 KB less in each of his datagrams on e1m1); off: every pose to every player, as before."),
        toggle("Network: Cull the Broadcast", vr_net_cullbroadcast)
            .help("vr_net_cullbroadcast: hosting, a remote player gets the particles, impacts, effects and sounds only of what "
                  "he can see or hear (on: with 16 players most of them were far fights); off: all of them to everyone, as "
                  "before. vr_net_broadcast_report: the bytes sent and culled (MP_PLAN B13b)."),
        slider("Deathmatch: Most Loose Gibs", vr_dm_gibs_max, 0.f, 256.f, 8.f, "%.0f")
            .help("vr_dm_gibs_max: in deathmatch, the most gibs and heads lying about; past it the oldest go first (not one "
                  "held). 0: no cap. 16 players left ~450, the server's physics most of its frame (MP_PLAN B13b)."),
        slider("Deathmatch: Most Dropped Weapons", vr_dm_weapons_max, 0.f, 128.f, 4.f, "%.0f")
            .help("vr_dm_weapons_max: in deathmatch, the most dropped and thrown weapons lying about (each also gone after "
                  "10 s); past it the oldest go first. 0: no cap (MP_PLAN B13b)."),
        toggle("Network: Poses in Snapshots", vr_net_snapposes)
            .help("vr_net_snapposes: hosting, a remote player's armed humanoids' arm poses go in his snapshot, coded against the "
                  "ones he has (on); off: each whole every frame, after the other messages, as before."),
        slider("Network: Rate Cap", vr_net_rate, 0.f, 160000.f, 4000.f, "%.0f B/s")
            .help("vr_net_rate: on a remote server, the most it sends you a second (80000 by default; 0: no cap). Under it the nearest things and "
                  "those ahead of you update first, the far ones wait (MP_PLAN B12); vr_net_bytes shows what you read."),
        slider("Network: Server Rate Cap", vr_net_rate_max, 0.f, 160000.f, 4000.f, "%.0f B/s")
            .help("vr_net_rate_max: hosting, the most this server sends any remote player a second, whatever his own Rate "
                  "Cap (his 0: this; 80000 by default; 0: no ceiling of the server's)."),
        slider("Network: Send Rate", vr_net_sendhz, 18.f, 72.f, 18.f, "%.0f Hz")
            .help("vr_net_sendhz: hosting, how many datagrams a second each remote player gets (72: one each server frame; "
                  "36: every other frame, fewer bytes, the others drawn a frame later; the events between kept for the "
                  "next). MP_PLAN B13c."),
        slider("Network: Hold Players' Updates", vr_net_test_hold, 0.f, 8.f, 1.f, "%.0f")
            .help("vr_net_test_hold: hosting, a test aid: the other players' updates to a remote player wait this many "
                  "snapshots in each one more, as under his rate cap; his shots and blows still land where his game drew "
                  "them (the lag compensation rewinds to the places he was sent, MP_PLAN B13c). 0: off."),
        slider("Network: Fragments' Bytes", vr_net_cosmetic_bytes, 0.f, 512.f, 16.f, "%.0f B")
            .help("vr_net_cosmetic_bytes: hosting, the most of a remote player's datagram the cosmetic fragments (small gibs, "
                  "explosion chunks) take, the nearest first; the rest wait a frame or two and his game draws them between "
                  "(MP_PLAN B12c: a gib storm's bytes). 0: no budget of their own."),
        slider("Network: Fragments' Fill", vr_net_cosmetic_fill, 0.f, 1024.f, 32.f, "%.0f B")
            .help("vr_net_cosmetic_fill: hosting, the fragments take only what a remote player's snapshot's other "
                  "updates leave under this many bytes (a quarter of their budget at least): a heavy fight leaves a gib "
                  "storm less, his link in combat under ~35 KB/s (MP_PLAN B18). 0: no such limit."),
        slider("Network: Move Buffer", vr_net_movebuffer, 0.f, 8.f, 1.f, "%.0f")
            .help("vr_net_movebuffer: hosting, a remote player's moves run one a server tick in order, at most this many "
                  "waiting (more run together): his packets bunched on the way, a lift still meets each move where his "
                  "game's prediction met it (MP_PLAN B19). 0: run as they come."),
        slider("Network: Move Buffer Most", vr_net_movebuffer_max, 0.f, 16.f, 1.f, "%.0f")
            .help("vr_net_movebuffer_max: hosting, the move buffer deepens with a player's jitter up to this many moves "
                  "(his moves' lateness over the last 2 s), so a jittery link's moves still run one a tick; at or under "
                  "Move Buffer: a fixed depth (MP_PLAN B20)."),
        open("Voice Chat", pageIndex(pageVoiceChat))
            .help("Options > Voice Chat: its settings, each player's mute and volume, its "
                  "Report and Self-Test (MP_PLAN B10v)."),
        command("Player Markers Report", "vr_coop_markers_report")
            .help("vr_coop_markers_report: each view's player markers as last drawn (seen, behind a wall, or an edge "
                  "arrow; where on screen; the distance) and the places the server sent (QVR_SVC_PLAYERPOS)."),
        cycle("Player Markers: Say Scheme",
              vr_coop_markers_scheme,
              {{0.f, "Real"}, {1.f, "Headset"}, {2.f, "Keyboard+Mouse"}, {3.f, "Gamepad"}})
            .help("vr_coop_markers_scheme: the control scheme this game's players tell the server (the icon by their "
                  "name on the other players' markers, nameicons): Real is the one each plays with now."),
        slider("Network: Voice Budget", vr_net_voice_bytes, 0.f, 16000.f, 500.f, "%.0f B/s")
            .help("vr_net_voice_bytes: hosting, each player's voice chat bytes a second at most (at most half his rate cap); "
                  "frames waiting over 0.3 s are dropped. 0: no voice relayed."),
        command("Keyboard Hook", "vr_keyhook_status")
            .help("vr_keyhook_status: whether this game holds the desktop keyboard hook (only with the window's focus) and "
                  "the longest it went unserviced since the last report: every key press on the desktop waits for it."),
        command("Microphones", "vr_note_devices").help("vr_note_devices: the microphones Voice Notes can record from."),
        command("Check Voice Sound Quality", "vr_voicechat_quality_check")
            .help("vr_voicechat_quality_check: voice chat's and Test Microphone's sound path measured on test tones: the "
                  "play-out's resampler, Opus's bandwidth at your bitrate, Automatic Gain's levels, voices kept out of "
                  "Quake's 11 kHz lowpass (console: each tone's dB, before and after)."),
        command("Check Microphone Picker and Test", "vr_voicechat_mic_check")
            .help("vr_voicechat_mic_check: Voice Chat's Microphone list (Default first, a pick kept by name, a missing one "
                  "falls back to Default) and Test Microphone on a test tone (the meter moves, played back, nothing sent; off "
                  "when its page is not shown). Your Microphone setting is put back after (console)."),
        row(opt::vr_debug_mic_level),
        row(opt::vr_test_mic_level),
        command("Check Blowing on Smoke", "vr_smoke_blow_check")
            .help("vr_smoke_blow_check: fake breath on fake wisps at your mouth and past its reach: what moves and fades, what does not (console)."),
        command("Save Note Context", "vr_note_context")
            .help("vr_note_context: a voice note's context saved now without a sound (quakevr/notes): the .txt (checklist "
                  "item, hands, monsters near, settings changed), the instant replay take, the console's lines, the frame times."),
        command("Check Voice Note Key", "vr_note_test")
            .help("vr_note_test (in a map): a voice note recorded by holding M on a test tone (no microphone): the note's "
                  "files, its mode line (VR or flat-screen), its screenshot without the REC line, nothing fired or moved "
                  "(console). \"vr_note_test menu\" does it with the menu open. Your settings are put back after."),
        command("Check Menu Note", "vr_menu_note_test")
            .help("vr_menu_note_test (in a map): a menu row's record icon at the developer level (vr_menu_level 2), and "
                  "the voice note a click on it records -- the note's .txt tagged with the screen and the entry, its .wav "
                  "a real note (console). Your settings are put back after."),
        command("Note Replay Cost", "vr_note_replay_stats")
            .help("vr_note_replay_stats: the instant replay's cost a frame, its rows and memory, the console and frame "
                  "rings (Voice Notes on: vr_note_replay, vr_note_replay_seconds)."),
        command("Detail Textures", "vr_detail_list").help("vr_detail_list: each texture's detail kind (long)."),
        command("External Maps", "vr_extmaps_stats all")
            .help("vr_extmaps_stats all: each texture of the map and what it got from the external pack (Graphics: External "
                  "Maps): its picture's match, normal, specular and glow maps (long; without 'all' only the totals)."),
        command("Companion Maps", "vr_pbr_stats all")
            .help("Each world texture's source hash, generated companion coverage, and authored normal and height components."),
        command("Animated Surfaces", "vr_extmaps_frames")
            .help("vr_extmaps_frames: each animated texture of the map (the wall buttons' +0basebtn...) frame by frame: the "
                  "frame whose surface it is drawn with, its normal, specular and glow maps and detail, and whether its "
                  "frames share one surface (Animated Surfaces A/B)."),
        command("Relighting: Texture Lights", "vr_relight_lights")
            .help("vr_relight_lights: the lights the map's glowing textures get with Graphics > Relighting's settings, a line "
                  "each texture (its kind, where its glow came from: fullbright pixels or a glow image's file, its lights), "
                  "and the lights into relight_lights.txt (to compare with relight_maps.py --list-glows)."),
        command("Relighting: Status", "vr_relight_status")
            .help("vr_relight_status: the relighting's state (a batch's maps done, each light running: its stage and process id; the progress and time left), how the map in play is lit, the light.exe found."),
        command("Relighting: Tool Lookup", "vr_relight_get_tool status")
            .help("vr_relight_get_tool status: the light.exe found (or not), the folder Download ericw-tools writes, the pinned file (version, size, sha256), its URL and the last download's result. vr_relight_tool_dir points both lookup and download at a test folder; vr_relight_tool_url at a test server."),
        command("Relighting: Batch's Maps", "vr_relight_batch -list")
            .help("vr_relight_batch -list: the maps Graphics > Relighting's Relight These Maps would take (Maps, Episode, Game), with their files and sizes, without relighting them."),
        command("Menu Panel Place", "vr_menu_panel")
            .help("vr_menu_panel: where the menu panel is (MENUPANEL: moved by a hand or not, held, its middle, from the head, the way it faces, its size). vr_menu_panel reset puts it back in front of you."),
        command("Menu Zoom: Where", "vr_menu_zoom")
            .help("vr_menu_zoom: the menu's zoom in each layout (MENUZOOM: the headset's Menu Scale, the flat screen's panel's size and place in the window) and which one the - and + buttons step now. vr_menu_zoom in | out | reset [vr | flat]: a step, or back to the shipped size."),
        command("Menu Panel Back in Front", "vr_menu_panel reset")
            .help("vr_menu_panel reset: the menu panel, moved by a grip, back in front of your head, as it opens."),
        command("Menu Panels", "vr_menu_panels")
            .help("vr_menu_panels: the menu panels open (MENUPANELS: each one's menu, page, selected row and its value as last drawn). vr_menu_panels open, close <n> or focus <n>: another opened (as the corner's New Panel), one closed or given the keys."),
        command("Menu Panel in the World Here", "vr_worldui_add")
            .help("vr_worldui_add [page] [width] [x0 y0 x1 y1]: a menu panel in the map, 48 units in front of you (Locomotion's rows by default), as a map's func_vr_worldui: point at it (the laser, or the view's middle on a flat screen) and the attack button or the trigger is its click. For this map."),
        command("World Panels: Controller Session", "vr_worldui_session controller")
            .help("vr_worldui_session controller: the map's session panels as with a controller in use (vrtutorial's keys "
                  "wall: the Controller Bindings screen, a generic gamepad's on a flat screen with none). "
                  "vr_worldui_session keyboard: the keyboard's keys panels; auto: as detected."),
        command("World Panels: Session As Detected", "vr_worldui_session auto")
            .help("vr_worldui_session auto: the map's session panels follow the device in use again."),
        command("Test Tutorial Keys Wall", "vr_worldui_keys_test")
            .help("vr_worldui_keys_test (load the scene tutorial_keys first): the keys panels' rows rebound through the "
                  "real keys (Escape cancels, a key pressed while a row waits reaches nothing else, the Keys menu's "
                  "rule), Reset; then the Controller Bindings screen on the wall: an action picked, Reset to Defaults. "
                  "Prints \"worldui_keys_test: N passed, M failed\"."),
        command("Test World Panels' Pictures", "vr_worldui_face_test")
            .help("vr_worldui_face_test (in front of two menu panels, as in vrstart's hut): what each panel shows against its whole menu drawn afresh in the same frame, every pixel: the pointer still, moving, gone, on two panels, a slider dragged. Ends \"worldui_face_test: N passed, M failed\"."),
        command("Test World Panels, Two Players", "maxplayers 2;coop 1;vr_worldui_seats_test;map vrstart")
            .help("vr_worldui_seats_test (a flat screen; starts a local coop game in vrstart): two players back to back in the "
                  "hut: each one's wall of menu panels is drawn and kept up to date, and a wall nobody faces costs nothing. "
                  "Prints \"worldui_seats_test: N passed, M failed\"."),
        command("Test Idle World Panels", "vr_worldui_idle_test")
            .help("vr_worldui_idle_test (map vrtutorial): its panel drawn afresh every frame, then moved in front of you, behind you "
                  "(culled, then vr_worldui_cull 0), far ahead and back: redraws, wall traces and queued draws counted (worldui_idle: "
                  "cost lines). Prints PASS/FAIL lines."),
        toggle("World Panels Culled Out of View", vr_worldui_cull)
            .help("vr_worldui_cull: a world menu panel behind you or past your field of view is neither drawn afresh, traced nor drawn. "
                  "Off: as before (to compare)."),
        command("World Menu Panels", "vr_worldui_dump")
            .help("vr_worldui_dump: the map's menu panels (WORLDUI: page, place, clip, size, image) and what is pointed at (the row under the cursor and its setting). vr_worldui_test: their test (vrtutorial's panel)."),
        command("World Menu Panels: Redraws and Why", "vr_worldui_redraws;vr_worldui_redraws reset")
            .help("vr_worldui_redraws [reset]: how often each of the map's menu panels was drawn afresh since the last reset, for which reason (first, settings: any cvar changed, menu: its own rows, held: a click, pointer: moved on it, timer: vr_worldui_refresh), and the main thread's time for it. This row prints and starts again."),
        command("Test This Map's Menu Panels", "vr_worldui_map_test")
            .help("vr_worldui_map_test [nobuttons] [page ...]: each of this map's menu panels in turn (you are moved in front of each): drawn (a page with none of this mode's rows: not shown), its rows this mode's alone, its layout the same through every value of every row (put back after), a click on a setting changes it (put back at once); the named pages on panels, and with nobuttons no setting buttons left (vrstart's pavilion). Ends \"worldui_map_test: N passed, M failed\"."),
        command("Test the Next Run Panel (vrstart)", "vr_runpanel_test")
            .help("vr_runpanel_test (in vrstart; a headset or a flat screen): the Next Run panel shown on the platform before the teleporter, left of it (placed, the way in clear, taller than wide, reached by a laser from the teleporter's step), every Run Setup choice's row on it, a click on Glass Cannon (flat: the view's middle and attack) changes the Run Setup's own pick, its rows spaced out (no recap lines); vr_worldui 0: the Run Setup screen instead; then you are put in the teleporter: the start map with that run, no screen. The pick put back. Ends \"runpanel_test: N passed, M failed\"."),
        command("Check This Map's Promoted Humanoids", "vr_run_promote_check;vr_run_promote_check verdict")
            .help("vr_run_promote_check [promote] (runpreset2): this map's humanoids as the run's Promote Humanoids spawned them: each promoted one listed on the console (its old kind, its kind, the gun it holds and the one its old kind rolls there); none with it off. Ends \"runpromote: N passed, M failed\"."),
        command("Test This Map's Supplies", "vr_restock_test")
            .help("vr_restock_test [seconds, 60]: lets the game run, then each of the map's restocks (func_vr_restock: vrtutorial's blades table, ammo, rocks) has no more near it than half way, and a weapon's its own one (vrtutorial's daggers piled up before). Ends \"restock_test: N passed, M failed\"."),
        command("Test the Underwater View", "vr_water_view_test")
            .help("vr_water_view_test: with the view under water (dive in first), the underwater view's fog, wobble and blur are on, a flat screen's too. Ends \"water_view_test: N passed, M failed\"."),
        command("Test the Menu Under Water", "vr_water_ui_test")
            .help("vr_water_ui_test: with the view under water and a menu open (flat, or splitscreen), the window's menu and HUD pixels are not warped: compared with the no-warp window, and with the mask left off. Ends \"water_ui_test: N passed, M failed\"."),
        command("Test Screenshots' Frames", "vr_shotframe_test")
            .help("vr_shotframe_test: a small square in the window's corner takes a new colour each frame; read back as the screenshot command reads the window, it must be the colour of the frame just drawn, whether that frame was presented or not. Ends \"shotframe_test: N passed, M failed\"."),
        command("Open Another Menu Panel", "vr_menu_panels open")
            .help("vr_menu_panels open: another menu panel beside this one, on this page (as the corner's New Panel; three at most, in the headset)."),
        command("Menu Rows by Mode", "menu_vr modes")
            .help("menu_vr modes [page]: every VR page's one-mode rows (MMODE: page, label, vr or flat, dimmed now), the counts of VR-only, flat-only, both and untagged rows, and the mode check's verdict (no page given). The other mode's rows are dimmed, their help saying so (menumerge: MENUS.md, Mode tags)."),
        command("Menu Rows", "menu_vr rows")
            .help("menu_vr rows: this page's rows as drawn (MROW: row, top, label), the scroll, the section gap, and whether the laser and mouse find each row where it is drawn."),
        row(opt::vr_menu_link_dryrun),
        command("Check for Updates Now", "vr_update_check_now")
            .help("vr_update_check_now: the release feed (latest.json) read now, whatever the hour's cache and Check for "
                  "Updates say, and what it found in the console; the notice above the version box follows. "
                  "vr_update_url points it at a test server, vr_update_test_version fakes the feed's version."),
        command("Update Check: Status", "vr_update_status")
            .help("vr_update_status: this game's version, the latest the feed gave (where from, how long ago, cached or "
                  "asked), the feeds, the cache file's age, and the notice shown."),
        command("OBS: Status", "vr_obs_status")
            .help("vr_obs_status: OBS's connection (Graphics > Recording > OBS): found or not and why, the address, whether "
                  "a password is set (never the password), obs-websocket's version, the recording's state and time, and "
                  "the menus' row as it reads."),
        row(opt::vr_obs_process_check),
        command("Discord: Status", "vr_discord_status")
            .help("vr_discord_status: Discord Rich Presence (Menu Settings > Discord Status): on or off, the application "
                  "id set or not, the thread's connection (the pipe, tries, activities sent), Discord's last error and "
                  "the activity as last handed over."),
        command("Discord: Self-Test", "vr_discord_test")
            .help("vr_discord_test: a fake Discord on a pipe of its own (never the real one): no Discord, the handshake, "
                  "single player, nothing sent unchanged, flat screen, co-op, the Survival Arena's wave, Discord restarted, "
                  "turned off. It loads maps (e1m1, e1m2, vrarena) and ends on its verdict line."),
        row(opt::vr_obsrec_as_if),
        command("Main Menu Lettering", "vr_bigfont")
            .help("vr_bigfont: which of the main menu's letters were cut from the menu pictures, and which were left out (a mod's own picture: the menu then shows the picture)."),
    };
}

// Rebuilds, reloads, debug images, test effects.
[[nodiscard]] const char* armourStudioStatus()
{
    return qvr::armourstudio::status();
}

[[nodiscard]] const char* armourStudioAnimStatus()
{
    return qvr::armourstudio::animStatus();
}

// The Armour Studio (vr_armourstudio.hpp; docs/vr-port/ARMOUR_STUDIO.md): the armour's plates tweaked by hand, per kind and piece.
za::Vector<Item> pageArmourStudio()
{
    return {
        info(armourStudioStatus),
        command("Open the ImGui Window (Flat Screen)", "vr_armourstudio_window open")
            .help("vr_armourstudio_window: this page's rows in a floating window over play (flat screen only), the same studio: "
                  "a change in one shows in the other. Bind a key to vr_armourstudio_window to toggle it; Escape or its X "
                  "closes it."),
        command("Start: the Kind Ahead", "vr_armourstudio")
            .help("vr_armourstudio: the kind below put ahead of you with its fists, held still and unhurt, in the tier below, "
                  "the part picked outlined in cyan. The player's kind is your own body (the menu's body clone, a mirror)."),
        cycle("Kind",
              vr_armourstudio_kind,
              {{0.f, "Grunt"},
               {1.f, "Enforcer"},
               {2.f, "Knight"},
               {3.f, "Death Knight"},
               {4.f, "Player (Your Body)"},
               {5.f, "Death Guard (AD)"},
               {6.f, "Crossbow Knight (AD)"},
               {7.f, "Rottweiler"},
               {8.f, "Ogre"},
               {9.f, "Scrag"},
               {10.f, "Fiend"}})
            .help("vr_armourstudio_kind: whose armour is edited (quakevr/data/armour.txt's kind: grunt also the plain soldier, "
                  "enforcer both enforcers, player every body build; AD's death guard and crossbow knight share one set while "
                  "their rigs match; a beast by its model, its pieces rigid on its bones, each with a leather junction)."),
        cycle("Tier", vr_armourstudio_tier, {{1.f, "Green"}, {2.f, "Yellow"}, {3.f, "Red"}})
            .help("vr_armourstudio_tier: the subject's armour."),
        slider("Turn", vr_armourstudio_turn, -180.f, 180.f, 15.f, "%.0f deg")
            .help("vr_armourstudio_turn: the subject turned from facing you (180: its back)."),
        slider("Body Ghost", vr_armourstudio_ghost, 0.f, 1.f, 0.05f, "%.2f")
            .help("vr_armourstudio_ghost: how opaque the subject's body is drawn (1 as it is), the plates whole."),
        slider("Subject Away", vr_armourstudio_subject_x, -48.f, 48.f, 2.f, "%.0f")
            .help("vr_armourstudio_subject_x: the subject moved this far further from you than where it was put (units; not saved "
                  "in armour.txt)."),
        slider("Subject Left", vr_armourstudio_subject_y, -48.f, 48.f, 2.f, "%.0f")
            .help("vr_armourstudio_subject_y: ... to your left."),
        slider("Subject Up", vr_armourstudio_subject_z, -32.f, 48.f, 2.f, "%.0f")
            .help("vr_armourstudio_subject_z: ... up (a beast's back or a helmet's top at your eyes)."),
        slider("Subject Pitch", vr_armourstudio_subject_pitch, -90.f, 90.f, 5.f, "%.0f deg")
            .help("vr_armourstudio_subject_pitch: the subject tipped (its top or underside in view)."),
        slider("Subject Roll", vr_armourstudio_subject_roll, -90.f, 90.f, 5.f, "%.0f deg")
            .help("vr_armourstudio_subject_roll: the subject rolled onto its side."),
        toggle("Wear the Part Alone", vr_armourstudio_alone)
            .help("vr_armourstudio_alone: the subject wears only the part picked (both sides), the rest of its armour off."),
        toggle("Close With the Menu or Window", vr_armourstudio_autoclose)
            .help("vr_armourstudio_autoclose: leaving the menu, or closing the studio's window, closes the studio too: its subject "
                  "removed, the armed humanoids free to move and be hurt again. Off: it runs until Close."),
        header("Part"),
        cycle("Part",
              vr_armourstudio_part,
              // clang-format off
            {{0.f, "Cuirass"}, {1.f, "Helmet"}, {2.f, "Pauldrons (Upper Arms)"}, {3.f, "Bracers (Forearms)"}, {4.f, "Thighs"},
                {5.f, "Shins"}, {6.f, "Elbow Sleeves (Upper Arm's)"}, {7.f, "Elbow Sleeves (Forearm's)"}, {8.f, "Knee Sleeves (Thigh's)"},
                {9.f, "Knee Sleeves (Shin's)"}, {10.f, "Cuirass's Leather (Beasts)"}, {11.f, "Helmet's Leather (Beasts)"},
                {12.f, "Plate 8 (Beasts; the Scrag's Front)"}, {13.f, "Plate 9 (Beasts)"}, {14.f, "Plate 8's Leather (Beasts)"}, {15.f, "Plate 9's Leather (Beasts)"},
                {16.f, "Tail (Beasts)"}, {17.f, "Tail's Leather (Beasts)"}, {18.f, "Plate 8 Back (Scrag)"},
                {19.f, "Plate 8 Back's Leather (Scrag)"}})
            // clang-format on
            .help("vr_armourstudio_part: the piece edited, outlined on the subject. A beast's sleeves are each piece's leather "
                  "junction to the piece it joins (the line above names both); a part not on the kind says so."),
        cycle("Side", vr_armourstudio_side, {{0.f, "Both (Mirrored)"}, {1.f, "Left Only"}, {2.f, "Right Only"}})
            .help("vr_armourstudio_side: a limb's part edited on both sides (the left's values, the right the mirror image), or "
                  "one side's own values over them."),
        slider("Forward", vr_armourstudio_offset_x, -6.f, 6.f, 0.1f, "%.1f")
            .help("vr_armourstudio_offset_x: the part moved along the body's forward (units)."),
        slider("Left", vr_armourstudio_offset_y, -6.f, 6.f, 0.1f, "%.1f")
            .help("vr_armourstudio_offset_y: ... along its left (the right side's: mirrored)."),
        slider("Up", vr_armourstudio_offset_z, -6.f, 6.f, 0.1f, "%.1f").help("vr_armourstudio_offset_z: ... along its up."),
        slider("Pitch", vr_armourstudio_pitch, -45.f, 45.f, 1.f, "%.0f deg")
            .help("vr_armourstudio_pitch: turned about the body's left axis, round the part's middle."),
        slider("Yaw", vr_armourstudio_yaw, -45.f, 45.f, 1.f, "%.0f deg").help("vr_armourstudio_yaw: ... about its up axis."),
        slider("Roll", vr_armourstudio_roll, -45.f, 45.f, 1.f, "%.0f deg").help("vr_armourstudio_roll: ... about its forward axis."),
        slider("Scale", vr_armourstudio_scale, 0.5f, 1.5f, 0.02f, "%.2fx").help("vr_armourstudio_scale: its size round its middle."),
        slider("Size Forward", vr_armourstudio_scale_x, 0.5f, 1.5f, 0.02f, "%.2fx")
            .help("vr_armourstudio_scale_x: its size along the body's forward alone (times the scale; scale_x in armour.txt). "
                  "A piece's, not a sleeve's."),
        slider("Size Left", vr_armourstudio_scale_y, 0.5f, 1.5f, 0.02f, "%.2fx")
            .help("vr_armourstudio_scale_y: ... along its left (its width across the body; scale_y)."),
        slider("Size Up", vr_armourstudio_scale_z, 0.5f, 1.5f, 0.02f, "%.2fx")
            .help("vr_armourstudio_scale_z: ... along its up (scale_z)."),
        slider("Stand-off", vr_armourstudio_standoff, -1.f, 2.f, 0.05f, "%.2f")
            .help("vr_armourstudio_standoff: units further off the skin (below 0 closer): a plate piece's rows' radii, a sleeve or "
                  "the helmet pushed out from its middle."),
        slider("Start Along", vr_armourstudio_start, -4.f, 4.f, 0.1f, "%.1f")
            .help("vr_armourstudio_start: units its first row of plates starts further along it, towards the waist, the hand or "
                  "the foot (below 0: further up). Not the helmet or a sleeve."),
        slider("End Along", vr_armourstudio_end, -4.f, 4.f, 0.1f, "%.1f")
            .help("vr_armourstudio_end: units its last row ends further along it (longer; below 0 shorter)."),
        slider("Rows", vr_armourstudio_rows, 0.f, 8.f, 1.f, "%.0f")
            .help("vr_armourstudio_rows: its rows of plates (0 the generator's; the cuirass counts its collar row; a limb's two "
                  "sides take the larger)."),
        slider("Taper at Start", vr_armourstudio_taper_start, 0.5f, 1.5f, 0.02f, "%.2fx")
            .help("vr_armourstudio_taper_start: the plate rows' size round the part's line at its first row (the waist side of "
                  "a thigh: the hip), lerped row by row to the taper at its end. 1 as made. A sleeve part's leather the "
                  "same, its end nearer the body (its ring under the plates stays under them). Not the helmet."),
        slider("Taper at End", vr_armourstudio_taper_end, 0.5f, 1.5f, 0.02f, "%.2fx")
            .help("vr_armourstudio_taper_end: ... at its last row (a thigh's knee). A death knight's thighs wider at the "
                  "pelvis, narrower at the knee: 1.15 and 0.9."),
        toggle("Leather Sleeve Shown", vr_armourstudio_leather)
            .help("vr_armourstudio_leather: a sleeve part's leather (over the elbow or the knee) drawn, or not at all (saved as "
                  "leather \"0\"). Pick a sleeve part and a side to hide one strap alone."),
        slider("Leather Sag (Beasts)", vr_armourstudio_sag, -4.f, 4.f, 0.1f, "%.1f")
            .help("vr_armourstudio_sag: a beast's leather junction's middle dropped this far (units; below 0 raised). Its width "
                  "at each end is the tapers, its thickness the stand-off; Leather Sleeve Shown turns it off."),
        slider("Sleeve: Own End Forward", vr_armourstudio_start_offset_x, -6.f, 6.f, 0.1f, "%.1f")
            .help("vr_armourstudio_start_offset_x: a sleeve part's (leather junction's) end on its own piece moved along the body's "
                  "forward (units; start_offset in armour.txt). It rides its piece. A humanoid's joint: the thigh's sleeve moves the "
                  "thigh's end, the shin's the shin's. 0 as made."),
        slider("Sleeve: Own End Left", vr_armourstudio_start_offset_y, -6.f, 6.f, 0.1f, "%.1f")
            .help("vr_armourstudio_start_offset_y: ... along the body's left (the right side's mirrored)."),
        slider("Sleeve: Own End Up", vr_armourstudio_start_offset_z, -6.f, 6.f, 0.1f, "%.1f")
            .help("vr_armourstudio_start_offset_z: ... along the body's up."),
        slider("Sleeve: Joined End Forward", vr_armourstudio_end_offset_x, -6.f, 6.f, 0.1f, "%.1f")
            .help("vr_armourstudio_end_offset_x: the sleeve's end on the piece it joins moved along the body's forward (units; "
                  "end_offset). A humanoid's: used when that piece's own sleeve sets none."),
        slider("Sleeve: Joined End Left", vr_armourstudio_end_offset_y, -6.f, 6.f, 0.1f, "%.1f")
            .help("vr_armourstudio_end_offset_y: ... along the body's left."),
        slider("Sleeve: Joined End Up", vr_armourstudio_end_offset_z, -6.f, 6.f, 0.1f, "%.1f")
            .help("vr_armourstudio_end_offset_z: ... along the body's up."),
        slider("Sleeve: Own End Size", vr_armourstudio_start_radius, 0.5f, 2.f, 0.02f, "%.2fx")
            .help("vr_armourstudio_start_radius: the end ring on the sleeve's own piece made larger or smaller round its middle "
                  "(start_radius; 1 as made)."),
        slider("Sleeve: Joined End Size", vr_armourstudio_end_radius, 0.5f, 2.f, 0.02f, "%.2fx")
            .help("vr_armourstudio_end_radius: ... the end ring on the piece it joins (end_radius)."),
        toggle("Sleeve: Own End on Far Edge (Beasts)", vr_armourstudio_start_edge)
            .help("vr_armourstudio_start_edge: a beast's junction's end on its own piece's far edge instead of the edge facing "
                  "the other piece (start_edge 1)."),
        toggle("Sleeve: Joined End on Far Edge (Beasts)", vr_armourstudio_end_edge)
            .help("vr_armourstudio_end_edge: ... the joined piece's far edge (end_edge 1)."),
        slider("Sleeve: Twist", vr_armourstudio_twist, -90.f, 90.f, 1.f, "%.0f deg")
            .help("vr_armourstudio_twist: the joined end's ring turned round the line between the ends, so the leather's columns "
                  "spiral (degrees; twist)."),
        slider("Sleeve: Bulge Forward", vr_armourstudio_bulge_x, -4.f, 4.f, 0.1f, "%.1f")
            .help("vr_armourstudio_bulge_x: the sleeve's middle pushed along the body's forward, nothing at its ends (units; bulge)."),
        slider("Sleeve: Bulge Left", vr_armourstudio_bulge_y, -4.f, 4.f, 0.1f, "%.1f")
            .help("vr_armourstudio_bulge_y: ... along its left."),
        slider("Sleeve: Bulge Up", vr_armourstudio_bulge_z, -4.f, 4.f, 0.1f, "%.1f")
            .help("vr_armourstudio_bulge_z: ... along its up."),
        slider("Sleeve: Segments", vr_armourstudio_segments, 0.f, 8.f, 1.f, "%.0f")
            .help("vr_armourstudio_segments: the sleeve's rings less one (1-8; 0 as made, from its folds)."),
        toggle("Sleeve: Closed All Round (Beasts)", vr_armourstudio_fill)
            .help("vr_armourstudio_fill: a beast's junction closed all round: the columns where one piece has no edge (open "
                  "strips where plates meet at the flanks) laid round its end at their neighbours' reach (fill 1)."),
        toggle("Hero Plates", vr_armourstudio_hero)
            .help("vr_armourstudio_hero: the part's hero plates, a row's plates drawn as one: the cuirass's breastplate, the "
                  "pauldrons' top row as two big plates, the bracers' elbow cop, the shins' knee cop. Off: every plate its own "
                  "(saved as hero \"0\"). The thighs, the helmet and the sleeves have none."),
        header("Animation"),
        info(armourStudioAnimStatus),
        toggle("Play an Animation", vr_armourstudio_anim)
            .help("vr_armourstudio_anim: the subject plays one of its model's animations (its frames grouped by name: stand, "
                  "run, attack, pain, death...), the plates on it as in play; off, it stands still."),
        slider("Animation", vr_armourstudio_anim_group, 0.f, 40.f, 1.f, "%.0f")
            .help("vr_armourstudio_anim_group: which animation (the line above names it)."),
        toggle("Playing", vr_armourstudio_anim_play).help("vr_armourstudio_anim_play: playing, or paused on the frame below."),
        slider("Speed", vr_armourstudio_anim_speed, -2.f, 3.f, 0.1f, "%.1fx")
            .help("vr_armourstudio_anim_speed: 1 Quake's 10 frames a second; below 0 backwards."),
        slider("Frame", vr_armourstudio_anim_frame, 0.f, 30.f, 1.f, "%.0f")
            .help("vr_armourstudio_anim_frame: the frame within the animation (pause, then scrub it)."),
        header("Edits"),
        command("Undo", "vr_armourstudio_undo").help("vr_armourstudio_undo: the last change back (a slider's run of steps is one)."),
        command("Reset Part", "vr_armourstudio_reset_part")
            .help("vr_armourstudio_reset_part: this part's (and side's) values cleared."),
        command("Reset Kind", "vr_armourstudio_reset_kind").help("vr_armourstudio_reset_kind: every part of this kind cleared."),
        command("Save", "vr_armourstudio_save")
            .help("vr_armourstudio_save: quakevr/data/armour.txt written (every kind's tweaks). It is read at start and again "
                  "whenever it changes on disk."),
        command("Reload the File", "vr_armour_reload").help("vr_armour_reload: armour.txt read again (unsaved edits lost)."),
        command("Print the Tweaks", "vr_armour_print")
            .help("vr_armour_print: the tweaks as the file would have them, to the console."),
        command("Close (Remove the Subject)", "vr_armourstudio_close")
            .help("vr_armourstudio_close: the subject removed, the armed humanoids free to move again (vr_agrunt_freeze back)."),
    };
}

[[nodiscard]] const char* textureStudioStatus()
{
    return qvr::humlook::studioStatus();
}

[[nodiscard]] const char* textureStudioRowHelp(int)
{
    return "The skin's palette row (its 8-bit indices / 16) counted as clothes (dyed by the clothes' row), pack (by the pack's "
           "row) or none (never changed: faces, flesh, metal). Click to cycle. Rows 1 and 10 are the browns and tans of the "
           "uniforms and leather, 7 the flesh, 4 the blood.";
}

// The Texture Studio (vr_humstudio.cpp; ARMED_MONSTERS.md "Recolours by weapon"): the armed humanoids' recolours and masks.
za::Vector<Item> pageTextureStudio()
{
    za::Vector<Item> items{
        info(textureStudioStatus),
        command("Line Up the Type Ahead", "vr_humstudio_lineup")
            .help("vr_humstudio_lineup: six of the type below ahead of you, one per scheme (a shotgun as it is, a rocket "
                  "launcher, the thunderbolt, a flamethrower, a poison sprayer: AD's guns with AD's data; a nailgun, grey), "
                  "the last row gone, with the options below."),
        toggle("Line Up Without Backpacks", vr_humstudio_nopack)
            .help("vr_humstudio_nopack: the lineup wears no backpacks (they get in the way of the backs and heads; paint a "
                  "pack on its own stand)."),
        toggle("Line Up a Backpack on a Stand", vr_humstudio_packstand)
            .help("vr_humstudio_packstand: a backpack alone at the lineup's right end, its back to you, to paint (Part: Pack)."),
        toggle("Line Up Without Armour", vr_humstudio_noarmour).help("vr_humstudio_noarmour: the lineup wears no armour plates."),
        toggle("Line Up Without Weapons Drawn", vr_humstudio_noweapon)
            .help("vr_humstudio_noweapon: the lineup's weapons are not drawn (still held: the hands stay where they hold them)."),
        toggle("Hold Still", vr_agrunt_freeze)
            .help("vr_agrunt_freeze: every armed humanoid holds still in its idle pose, its AI held (the turntable's turn stays)."),
        slider("Turntable", vr_humstudio_turn, 0.f, 345.f, 15.f, "%.0f deg")
            .help("vr_humstudio_turn: the lineup turned in place this far from facing you (with Hold Still they stay turned)."),
        cycle("Type",
              vr_humstudio_kind,
              {{0.f, "Grunt"},
               {1.f, "Enforcer"},
               {2.f, "Knight"},
               {3.f, "Death Knight"},
               {4.f, "Death Guard (AD)"},
               {5.f, "Crossbow Knight (AD)"},
               {6.f, "Player Body"}})
            .help("vr_humstudio_kind: the row of the table edited, and whose mask the palette rows below edit. AD's death "
                  "guard and crossbow knight need AD's data (without it they line up as knights); as shipped they keep "
                  "AD's skins (no rows of theirs): give a row a strength and pick their palette rows to dye them. Player "
                  "Body: Quake VR's body, its clothes' mask (the shirt and trousers dyed in each player's colour): Line Up "
                  "shows five, the first in your Player Effects Colour below, then red, blue, green, yellow; paint and "
                  "save its mask as the others'. Its colours have no table row (the Colour sliders do nothing)."),
        slider("Player Body Skin", vr_humstudio_bodyskin, 0.f, 3.f, 1.f, "%.0f")
            .help("Player body for painting: 0 bare, 1 green, 2 yellow, 3 red armour."),
        playerColourRow(), // (clothhue2: the Player Body lineup's first figure wears it, live)
        cycle("Weapon Category",
              vr_humstudio_cat,
              {{1.f, "Explosive"},
               {2.f, "Energy"},
               {3.f, "Flame"},
               {4.f, "Poison"},
               {5.f, "Shells"},
               {6.f, "Nails"},
               {7.f, "Melee"},
               {8.f, "Its Own Gun"},
               {15.f, "Elite"}})
            .help("vr_humstudio_cat: the weapon it spawned with (nails: grey, a grey colour with Tint 0 whose Strength is "
                  "the desaturation; shells, melee and its own gun have no row: give one a strength to make one). Elite: an elite's clothes whatever it holds (its pack keeps its weapon's colour; "
                  "the lineup shows the weapons' colours: make one elite with Enemy Attributes on the Tools page)."),
        cycle("Part", vr_humstudio_part, {{0.f, "Clothes"}, {1.f, "Pack"}})
            .help("vr_humstudio_part: its body's clothes, or its pack (its worn backpack, and the pack in an enforcer's skin)."),
        header("Colour"),
        slider("Dye Colour", vr_humstudio_r, 0.f, 1.f, 0.05f, "%.2f")
            .help("vr_humstudio_r, _g, _b: the colour the texels are dyed (red, green, blue 0..1)."),
        slider("Strength", vr_humstudio_strength, 0.f, 1.f, 0.05f, "%.2f")
            .help("vr_humstudio_strength: how much of the dye (0: none, the row off). Each texel keeps its own lightness, so "
                  "its shading stays. With a grey colour (Red = Green = Blue, Tint 0: the Nails rows) it is the "
                  "desaturation strength, and Lightness darkens or lightens the grey."),
        slider("Lightness", vr_humstudio_light, 0.25f, 2.f, 0.05f, "%.2f")
            .help("vr_humstudio_light: the dyed texels' lightness times this."),
        slider("Tint", vr_humstudio_tint, 0.f, 1.f, 0.05f, "%.2f")
            .help("vr_humstudio_tint: 0 the dye (the colour at each texel's lightness: a red stays red); 1 the texel's own "
                  "colour times the colour (more of its detail, less of the colour)."),
        header("Mask"),
        toggle("Show the Masks", vr_humstudio_overlay)
            .help("vr_humstudio_overlay: on the recoloured humanoids, the clothes texels green, the pack's blue, the rest "
                  "(never changed) dark red."),
        command("This Skin's Own Rows (Toggle)", "vr_humstudio_ownrows")
            .help("vr_humstudio_ownrows: the rows below edit this skin alone (its own rows, from its kind's), or all the "
                  "type's skins again."),
    };
    for (int r = 0; r < 16; r++)
    {
        items.pushBack(row(qvr::humlook::studioRowText, textureStudioRowHelp, qvr::humlook::studioRowPick, r, -1));
    }
    items.pushBack(
        toggle("Paint (Menu Closed)", vr_humstudio_paint)
            .help("vr_humstudio_paint: with the menu closed, point at an armed humanoid: in the headset a trigger paints, its "
                  "grip erases (back to its row's), B/Y undoes; on a flat screen the crosshair, attack paints. Where rows "
                  "are shared (an enforcer's pack)."));
    items.pushBack(
        cycle("Paint As", vr_humstudio_class, {{1.f, "Clothes"}, {2.f, "Pack"}, {3.f, "Never"}, {0.f, "Erase"}})
            .help("vr_humstudio_class: what a stroke paints: clothes, pack, never (left as it is, whatever its row), or "
                  "erase (back to its row's)."));
    items.pushBack(
        cycle("Paint On", vr_humstudio_target, {{0.f, "The Part Picked"}, {1.f, "Bodies"}, {2.f, "Packs"}, {3.f, "Either"}})
            .help("vr_humstudio_target: what the ray paints: the part picked (Clothes: the bodies, a pack in the way passed "
                  "through; Pack: the packs), bodies, packs, or whichever is nearest."));
    items.pushBack(
        slider("Brush Radius", vr_humstudio_brush, 0.f, 20.f, 0.5f, "%.1f cm")
            .help("vr_humstudio_brush: the brush's radius on the model's surface (0: the texel under the ray alone)."));
    items.pushBack(toggle("Show the Brush", vr_humstudio_cursor)
                       .help("vr_humstudio_cursor: while painting, the texels the brush would change shown yellow on the model (on every "
                             "place its skin repeats them) and on the skin's flat view in the top right."));
    items.pushBack(command("Undo", "vr_humstudio_undo").help("vr_humstudio_undo: the last stroke or row change undone."));
    items.pushBack(command("Clear This Skin's Painting", "vr_humstudio_clearpaint")
                       .help("vr_humstudio_clearpaint: its painted texels back to their rows' (undoable)."));
    items.pushBack(header("File"));
    items.pushBack(command("Save", "vr_humstudio_save")
                       .help("vr_humstudio_save: quakevr/humlook.txt (the colours) and quakevr/humlook_masks.txt (the rows and painted "
                             "texels) written."));
    items.pushBack(
        command("Reload (Unsaved Edits Lost)", "vr_humlook_reload").help("vr_humlook_reload: both files read again."));
    items.pushBack(command("Check the Masks", "vr_humstudio_check")
                       .help("vr_humstudio_check: per mask its clothes and pack texels and how many are on the flesh and blood rows, "
                             "to the console."));
    items.pushBack(command("Check the Pick", "vr_humstudio_picktest")
                       .help("vr_humstudio_picktest: each type lined up in turn, rays at its hands, forearm, the back of its head and its "
                             "back beside the pack must paint the texel there (pass/fail lines to the console)."));
    return items;
}

za::Vector<Item> pageDebugTools()
{
    return {
        header("Drill"),
        row(opt::vr_drill_sound_old), // drillsound: the recorded set or the old synthesised one (an A/B)
        header("Armour"),
        open("Armour Studio", pageIndex(pageArmourStudio))
            .help("The armour's plates tweaked by hand per kind and piece (moved, turned, scaled, further off the skin, longer, "
                  "more rows), live on a subject ahead of you; saved to quakevr/data/armour.txt."),
        open("Texture Studio", pageIndex(pageTextureStudio))
            .help("The armed humanoids' recolours by weapon: each row's colour, strength, lightness and tint, and which "
                  "texels they dye (palette rows, painted texels), live on a row lined up ahead; saved to quakevr/humlook.txt."),
        command("Rig Studio: Dazzle Shield (Flat Screen)",
                "vr_rigstudio monster_vr_grunt 4;vr_rigstudio_panel posedata 1;vr_rigstudio_posekey kind 0 class 1 pose 5")
            .help("The Rig Studio on a shotgun grunt with its Pose Studio Data window on the Dazzle Shield pose: the flashlight "
                  "dazzle's shield per armed humanoid kind and weapon class (Hand Place, Hand Turn, Elbow, Forearm Twist, "
                  "Extra IK Stretch, Gun Place, Gun Turn; Live, Subject Aims). It replaced the Dazzle Studio. Flat screen only."),
        header("Enemy Attributes"),
        command("Make the Nearest Monster Elite", "vr_attr_set elite 1")
            .help("vr_attr_set elite 1: the monster nearest you an elite (much faster fire, reaction, aim and swings, 1.25x "
                  "steps, more health, most pains shrugged off; an armed humanoid's dark gold dye). QC vr_attrs.qc."),
        command("Make the Nearest Monster Ordinary", "vr_attr_set elite 0")
            .help("vr_attr_set elite 0: the monster nearest you no longer an elite (its health and turning back)."),
        command("Infect the Nearest Monster", "vr_attr_set infected 1")
            .help("vr_attr_set infected 1: the monster nearest you infected (killed, it bursts and rises as a zombie; an elite "
                  "can be infected too)."),
        command("Check the Elites' Dye", "vr_humlook_dyetest")
            .help("vr_humlook_dyetest: each elite's clothes as drawn (its skin's masked texels through its dye) "
                  "against its stock skin, in the console: PASS when warmer, towards gold. Armour plates cover the dye "
                  "where they sit: Armour Studio or vr_agarmor_set <entity> 0 to see it bare."),
        command("Check the Elites' Marker", "vr_humlook_glowtest")
            .help("vr_humlook_glowtest: the elite marker as last drawn, in the console: each elite's body and armour plates "
                  "glowing gold (and its plates the gold-trimmed skins), every ordinary armed humanoid's not (vr_elite_glow, "
                  "vr_elite_trim)."),
        command("Check Dead Elites' Fade", "vr_humlook_fadetest")
            .help("vr_humlook_fadetest: with three armed humanoids near (vr_scenario elite_marker), all made elite, one killed, "
                  "one overkilled, one left alive: the dead ones' marker eases to nothing over vr_elite_death_fade, printed in "
                  "the console every quarter second, the living one's unchanged."),
        header("Controller Bindings"),
        command("Controller Bindings Screen", "menu_bindsetup")
            .help("menu_bindsetup [model]: the Controller Bindings screen for the controller in use (or a model's: quest3, "
                  "index, vive, xboxone, playstation...; its arrows step through every picture)."),
        command("Print Controller Bindings", "vr_bindsetup_print")
            .help("vr_bindsetup_print [model]: the controller detected, and each of its buttons' key and binding."),
        command("Bindings Screen Tests", "vr_bindsetup_detect_test; vr_bindsetup_test")
            .help("The detection table (profiles and gamepad types to pictures) and the screen's swap, pick and reset on "
                  "the binds (put back after): their verdict lines in the console."),
        command("Reminder Panels: Next Controller", "vr_bindpanel_device next")
            .help("vr_bindpanel_device next: the bindings reminder panels (above the weapon wheel, the main menu's) show the "
                  "next controller's buttons and glyphs, as if it were connected (a pad's panel without a pad)."),
        command("Reminder Panels: Detected Controller", "vr_bindpanel_device auto")
            .help("vr_bindpanel_device auto: the reminder panels show the controller in use again."),
        command("Reminder Panels Report", "vr_bindpanel_report")
            .help("vr_bindpanel_report: the flat panel's rows (keys or a pad's glyphs) and the headset panel's callouts."),
        command("Control Icons in Texts: On / Off", "toggle vr_ctrlicons")
            .help("vr_ctrlicons: the texts that name a control (VR Calibration's, the tutorial's boards and tips) show its "
                  "button's glyph for the controller in use (Next Controller above changes it too), or the text alone."),
        command("Control Icons Test", "vr_ctrlicons_test")
            .help("vr_ctrlicons_test: the controls' glyphs on a Quest 3 and an Index (none on a pad or the keyboard), a "
                  "text's layout with the controller in use, the text alone with them off: its verdict in the console."),
        command("Flat Gamepad Layout Test", "vr_flat_pad_test")
            .help("vr_flat_pad_test (flat play, in a map): the flat-screen gamepad's default layout (every action on a "
                  "button, none twice), Back's alt layer, filling an older config, reset; the verdict line in the console "
                  "(FLATPLAY.md \"A gamepad\")."),
        command("Gamepad Menu Cursor Test", "vr_menu_pad_test")
            .help("vr_menu_pad_test: on the Controller Bindings screen (an Xbox pad) the left stick's cursor is moved, "
                  "steered onto B's label and clicked with A, then the d-pad steps; the verdict line in the console."),
        command("Gamepad Menu Cursor Report", "vr_menu_pad_report")
            .help("vr_menu_pad_report: the menus' gamepad cursor: shown or hidden, where, its moves, clicks and hides "
                  "(Tunables > Flatscreen > Gamepad tunes it)."),
        command("Fill Flat Gamepad Defaults", "vr_flat_pad_defaults_version 0; vr_checkbindings")
            .help("Runs the once-only fill again: each flat key without a gamepad button gets its default's where no other "
                  "action has it; Back the alt layer and Back + right stick click the scoreboard where unbound."),
        header("Blood Feedback"),
        command("Blood Feedback Report", "vr_blood_info"),
        command("Damage Protocol Preview", "vr_blood_test packet right")
            .help("Round-trip a 20-damage hit through the real packet reader, including existing hand feedback and Screen Tints. Cosmetic debug preview."),
        command("Preview Hit Left", "vr_blood_test left"),
        command("Preview Hit Right", "vr_blood_test right"),
        command("Preview Hit Front", "vr_blood_test front"),
        command("Preview Hit Rear", "vr_blood_test rear"),
        command("Preview Hit Above", "vr_blood_test up"),
        command("Preview Hit Below", "vr_blood_test down"),
        command("Preview Neutral Hit", "vr_blood_test neutral"),
        command("Preview Armor Hit", "vr_blood_test armor"),
        command("Clear Hit Preview", "vr_blood_test clear"),
        header("Rebuild and Reload"),
        command("Rebuild Ledge Map", "vr_ledges rebuild")
            .help("vr_ledges rebuild: the map's ledges found again (a moment), with their count."),
        command("Reload Models", "vr_model_reload")
            .help("vr_model_reload: every model read again from its file (edited in Blender), with the hands' and collisions' caches."),
        command("Reload Hand Model", "vr_hand_reload").help("vr_hand_reload: the jointed hand (progs/hand_rig.md5mesh) read again."),
        command("Reload Glove Paint", "vr_gloves_reload")
            .help("vr_gloves_reload: the gloves' painted leather (progs/hand_rig_00_00_glove.png, _glove_height.png) read "
                  "again, as edited in an image editor (docs/vr-port/GLOVES.md). A map change reads it again too."),
        command("Reload Detail Textures", "vr_detail_reload")
            .help("vr_detail_reload: the detail textures' settings read again, the textures rebuilt."),
        command("Reload Shaders", "vr_shader_reload")
            .help("vr_shader_reload [n]: the engine's shaders compiled again (n: QVR_SHADER_AB, 0 by default; a shader change's A/B in one run, paused, for images and timings)."),
        header("Model Previews"),
        command("Nail Pistol Art", "vr_physics_spawn viewthing reach; viewmodel progs/vr_nailpistol_preview.mdl")
            .help("The nail pistol's art before it is a weapon (Misc/quakevr/models_src/nailpistol/README.md): its preview "
                  "model floats ahead at arm's reach, at the size it would be in your hand (a viewthing given the model: "
                  "until the map changes, player.mdl is drawn as it too). The scenario nailpistol_art adds the nailgun and "
                  "the shotgun beside it."),
        command("Flare Gun Art", "vr_physics_spawn viewthing reach; viewmodel progs/vr_flaregun_preview.mdl")
            .help("The disposable double-barrelled flare gun's art before it is a weapon (Misc/quakevr/models_src/flaregun/"
                  "README.md): its preview model floats ahead at arm's reach, at the size it would be in your hand (a "
                  "viewthing given the model: until the map changes, player.mdl is drawn as it too). The scenario "
                  "flaregun_art adds the nail pistol and the shotgun beside it."),
        command("Heavy Revolver Art", "vr_physics_spawn viewthing reach; viewmodel progs/vr_revolver_preview.mdl")
            .help("The heavy revolver's art before it is a weapon (Misc/quakevr/models_src/revolver/README.md): its "
                  "preview model, six shells chambered, floats ahead at arm's reach at the size it would be in your "
                  "hand (a viewthing given the model: until the map changes, player.mdl is drawn as it too). The "
                  "scenario revolver_art adds the shotgun beside it."),
        command("Heavy Revolver Art: Swung Out",
                "vr_physics_spawn viewthing reach; viewmodel progs/vr_revolver_preview.mdl; viewframe 1")
            .help("The same, its cylinder swung out on its crane (the chambered shells' heads showing); viewframe 2: "
                  "the hammer cocked, viewframe 0: back to rest."),
        command("Widowmaker Art", "vr_physics_spawn viewthing reach; viewmodel progs/vr_widowmaker_preview.mdl")
            .help("AD's Widowmaker as made by hand after Vittorio's mockup (Misc/quakevr/models_src/widowmaker/README.md): its "
                  "preview model floats ahead at arm's reach, at the size it is in your hand (a viewthing given the model: "
                  "until the map changes, player.mdl is drawn as it too). The scenario widowmaker_art also puts one in "
                  "your hand."),
        header("Save to Files (game folder)"),
        command("Wound Masks", "vr_wounds_dump").help("vr_wounds_dump: each model's wound mask, to wounds/mask_<n>_<model>.png."),
        command("Decal Atlas", "vr_decal_atlas").help("vr_decal_atlas: the decals' atlas, to decal_atlas.png."),
        command("Hand Mesh", "vr_grasp_dump").help("vr_grasp_dump: the main hand as drawn, to grasp_dump.obj (for Blender)."),
        command("Gadget Screen", "vr_gadget_screen_dump")
            .help("vr_gadget_screen_dump: the wrist gadget's screen, to screenshots/gadget_screen.png."),
        command("Arena Director Plans", "vr_arena_director_print 1 1 30")
            .help("vr_arena_director_print 1 1 30: the budget director's waves 1-30 for seed 1 at Normal, each foe with its cost, to the console (vr_arena_director_log 1 prints a live run's)."),
        command("Arena Director Test", "vr_arena_director_test")
            .help("vr_arena_director_test: the budget director's own checks (seeds, budgets, caps, the gun guarantee, themes, supplies), its verdict to the console."),
        command("Arena Director Reload", "vr_arena_director_reload")
            .help("vr_arena_director_reload: quakevr/data/arena_director.txt read again (the next run plays it)."),
        command("Arena Banner", "vr_panelboard_dump")
            .help("vr_panelboard_dump: the Survival Arena banners' image and what it holds, to screenshots/panel_board.png (no image: no banners here, or Arena Banners off)."),
        cycle("Flat HDR: Pretend an HDR Screen",
              "vr_flat_hdr_force",
              {{0.f, "Off"}, {1.f, "Through D3D12"}, {2.f, "GL Chain Only"}})
            .help("vr_flat_hdr_force (flathdr): HDR output as if Windows HDR were on for this screen (peak: HDR Peak "
                  "Brightness, else 1000 nits). Through D3D12: the scRGB swapchain too (an SDR screen clips it); GL Chain "
                  "Only: the float target and its SDR picture, GL's own present (any card)."),
        command("Flat HDR Info", "vr_flathdr_info")
            .help("vr_flathdr_info: the window's screen (Windows HDR on or not, its peak), whether HDR output is on, paper "
                  "white and peak in use, the bridge's present format."),
        command("Flat HDR Test", "vr_flat_hdr_force 1; vr_flathdr_test")
            .help("vr_flathdr_test (flathdr; in a map, flat-screen play): the mapping (paper white at 1.0, the peak "
                  "clamp, the UI's level), the float chain, the SDR picture and the presented scRGB image checked. Verdict "
                  "to the console; set Pretend an HDR Screen back to Off after."),
        command("Eye Images (with the UI)", "vr_eyeshot 3")
            .help("vr_eyeshot 3: both eyes as the headset shows them (the HUD panel, the menu), to eyeshots/<map>_<n>_L.png and _R.png."),
        command("Texture Checksums", "imagehash")
            .help("imagehash: every loaded texture's checksum as the GPU holds it, to imagehash.txt, and their sum in the console (two texture packs, or TGA and PNG files, compared)."),
        command("Reflection Map", "vr_envmap_dump")
            .help("vr_envmap_dump: the held weapon's reflection map, to envmap.tga (Weapon Reflections on)."),
        command("Weight Test", "vr_weight_test csv")
            .help("vr_weight_test: the weight's spring on test cases (swings, wrist snaps, wrist steps: pitch, yaw and roll), tables in the console and weight_test.csv."),
        command("Heavy Handling Test", "vr_heavy_test")
            .help("vr_heavy_test: every weapon's weight class and what it makes of it (Weapon Weights > Heavy Handling): droop in one hand and two, an abrupt wrist snap's lag with the struggle and without, the extreme snap that wrenches it out, a one-handed shot's kick and recovery."),
        command("Heavy Wobble Test", "vr_heavy_wiggle")
            .help("vr_heavy_wiggle [slot] [motion hands]: each heavy weapon's steadiness, one-handed and two: the wrist wiggled (yaw +-30..60 degrees at 2-5 Hz, roll, pitch), flicked, a blow stopped dead: its swing over the wrist's (gain), fastest turn, swings back and forth once still (ring), degrees still off 0.3 s after (late)."),
        toggle("Ghost Hands (test aid)", vr_ghost_hands)
            .help("vr_ghost_hands: each hand drawn see-through where your real controller is when the game draws it elsewhere (Player Appearance > Ghost Hands)."),
        row(opt::vr_ghost_hands_test_offset),
        header("External Map Index (vr_mapindex.cpp)"),
        command("Map Index Stats", "maps_stats")
            .help("maps_stats: how many packages the external index holds, by type / game_mode / map_size, how many carry their own progs.dat (left out unless the setting below is on), what the fetch cost, and where its cache is."),
        command("List Maps (newest first)", "maps_list limit=20")
            .help("maps_list [text] [type=map] [mode=singleplayer] [size=large] [sort=date|bytes|title] [limit=20] [progs=1] [oldest=1]: the index as a table, newest first (maps_info <sha256> for one package)."),
        command("List Large Maps", "maps_list type=map size=large sort=bytes limit=40")
            .help("maps_list type=map size=large sort=bytes: the big single-player maps, largest first."),
        command("Fetch the Map Index", "maps_fetch force")
            .help("maps_fetch force: Quaddicted's index fetched again now, on its own thread (the cached copy forgotten). Nothing waits for it; maps_stats says what happened."),
        row(opt::vr_maps_allow_progs),
        row(opt::vr_maps_cache_mb),
        row(opt::vr_maps_max_download_mb),
        row(opt::vr_maps_debug_free_mb),
        command("Download Cache Usage", "maps_cache")
            .help("maps_cache [trim]: the download cache's zips, oldest first (the first removed when it is over the size above), and how much of it they use. maps_cache trim: trimmed to the size now."),
        command("Map Browser Costs", "maps_page_stats")
            .help("maps_page_stats: the Download Maps page - how many times its list was built and what it cost, what a frame of the page costs, and its layout, and where its first row, Uninstall and Reinstall are drawn. The list is built when the text, a filter or the index changes, never per frame."),
        command("Clear Search's Recent List", "menu_vr recent clear")
            .help("menu_vr recent [clear]: the Search page's results opened recently (quakevr/search_recent.txt), printed with where each is drawn, or cleared."),
        command("Slipseer Status", "maps_slipseer")
            .help("maps_slipseer: what the Slipseer source is doing (its listing pass, the page being read), how many requests it made this session, its cache, and whether it is backing off (a 429 or a 5xx from the site). vr_maps_slipseer 0 leaves Slipseer out."),
        row(opt::vr_maps_slipseer),
        row(opt::vr_maps_slipseer_delay),
        row(opt::vr_maps_allow_local),
        command("Pick the First Map", "maps_page; maps_page_pick 0")
            .help("maps_page_pick <row> [source]: Download Maps open with that row picked (its detail; a Slipseer map's page read). Source: 0 both, 1 Quaddicted, 2 Slipseer."),
        command("Search Flash Test", "vr_menu_flash_test")
            .help("vr_menu_flash_test: a Search result opened (Campaign Gap on Menu Look) lands on its row, which flashes and sits in the list's middle; the flash over after its time; none with Search Result Flash 0. Prints a verdict."),
        command("Preset Row Cycle Test", "vr_menu_preset_cycle_test")
            .help("vr_menu_preset_cycle_test: Comfort, Handedness and Gore Preset stepped both ways through their choices: each step shows another choice, never Custom (Left-handed clicked on is Right-handed again); the settings put back. Prints a verdict."),
        command("Floating Keyboard Test", "vr_keyboard_test")
            .help("vr_keyboard_test: the floating keyboard typed into Search, the Console page, Download Maps and (in the headset) the drop-down console through its hit tests: Clear, Backspace, Shift, Caps Lock, a history chip put back; the console's Time button pressed with the laser's pointer. Prints a verdict."),
        command("Reset Keyboard Place", "vr_keyboard_reset")
            .help("vr_keyboard_reset: the floating keyboard back below the menu panel at its default size and tilt (vr_keyboard_x, _y, _z, _size, _tilt)."),
        command("Ironwail Rows Test", "vr_menu_ironwail_test")
            .help("vr_menu_ironwail_test: Ironwail's own options on the VR pages (Mouse Speed, Field Of View, Always Run, View Bob, Animations) changed: the * by the row, on Changed Settings, Reset This Page puts every setting of it back; Search finds them by label and cvar and opens their row; the filter panel keeps them. Prints a verdict."),
        command("Colour Picker Test", "vr_menu_colour_test")
            .help("vr_menu_colour_test: every colour setting's row drawn as a colour picker (listed in the console with what each stores), none missed; the swatches' colours against the game's; Glove Hue stepped with the keys and set with the mouse (the round trip), Crosshair Hue's Player's step. Settings put back. Prints a verdict."),
        command("Colour Pop-up Test", "vr_menu_colourpop_test")
            .help("vr_menu_colourpop_test: the colour pop-up opened from Glove Hue (Enter; keys step, Enter is OK: kept), Player Effects Lightness's swatch (the mouse, or the laser in the headset: a strip dragged, Cancel puts all three back) and Crosshair Hue (A; the d-pad steps, B cancels, OK with A keeps). Settings put back. Prints a verdict."),
        command("Filter Panel Test", "vr_menu_filter_test")
            .help("vr_menu_filter_test: the settings pages' filter panel right of the scrollbar: typing filters Menu Look's rows (Search's match), Backspace and Escape, the suggestions best first, Collapse All and Expand All, the other mode's rows hidden and greyed, \"recoil\" on Options keeping Display and Graphics marked with its matches (no header alone), a submenu's suggestion opened on its row, Enter to the best. Prints a verdict."),
        command("List Filter Test", "vr_menu_listfilter_test")
            .help("vr_menu_listfilter_test: the list menus' filter panels: each campaign's title typed on Select Campaign shows its row, the best suggestion; a level's name typed on Play Custom Map lists the levels holding it and the near misses (fuzzy), the exact name best and selected; Backspace, Escape, nonsense, a suggestion clicked; an autosave's map typed on Load Autosave (one made on e1m1 if none) lists those holding it first. Then the panel's place (flat: at 3440 x 1441, 1920 x 1080 and 960 x 540, the window resized; VR: the headset's canvas): the same on Play Custom Map, Load Autosave, Choose a Map, Select Campaign and Options, in the right column clear of the list, the centre area, the status box, the zoom buttons and the banner. Loads e1m1 when there is no autosave. Prints a verdict."),
        command("Splitscreen Menu Test", "vr_split_menu_test")
            .help("vr_split_menu_test [layout]: Multiplayer > Splitscreen laid out for this canvas (no part over another, the picture beside the seats' text; \"layout\": only that, and a screenshot); then a controller joins, Map's Enter opens the map list, the pad's X shows the on-screen keyboard and its stick and A type \"e1m3\" (the best of the list), the second seat's pad's A takes it and a 2-seat game starts on it; Multiplayer > New Game's Level opens the list, \"grisly\" (a title) typed, Enter, a listen game begins on e1m4. Ends any game first. Prints a verdict."),
        command("Search Filter Test", "vr_menu_search_filter_test")
            .help("vr_menu_search_filter_test: Search's filter row (Show: Both, Cvars, Tunables): each choice's results, then chosen by the mouse, the laser and the sticks; a release build: no row. Prints a verdict."),
        command("Main Menu, Corner and Scrollbar Test", "vr_menu_quick_test")
            .help("vr_menu_quick_test: the main menu's rows (Play Tutorial, Go to Hub, Advanced Settings; VR Calibration only with VR on), the corner's buttons named as their pages (Console only with VR on), a long page's scrollbar 8 wide, clear of the status box, lit hovered and dragged. Prints its verdict line."),
        command("Main Menu Sections Test", "vr_menu_main_test")
            .help("vr_menu_main_test: the main menu's sections in his mockup's order, all open by default; a header's Enter, A and click fold and open it (remembered in vr_menu_main_collapsed), Left and Right too; the arrows skip a folded section's rows; the cursor kept in view (it scrolls where it does not fit); Load and Setup opened from their rows, Back to them; with a save, Continue's drawn whole. Prints \"main_menu_sections: N passed, M failed\"."),
        command("Console Zone Test", "vr_console_zone_test")
            .help("vr_console_zone_test: the drop-down console in the headset opened: its rectangle lies inside the menus' central zone and, at full height (con_height_vr 1, the headset's own console height), fills it; its text is not much smaller than the menus'. Prints \"console_zone: N passed, M failed\"."),
        command("Console Page Test", "menu_vr consolepagetest")
            .help("menu_vr consolepagetest: the corner's Console page opened: its text and line inside the content column, clear of the shortcut bar. Prints \"console_page_test: N passed, M failed\"."),
        command("VR Bindings Reminder Test", "vr_menu_bindpanel_vr_test")
            .help("vr_menu_bindpanel_vr_test (headset): the main menu's bindings reminder shows the VR controllers' bound buttons; its Setup Bindings pressed with the laser opens Controller Bindings. Prints \"bindpanel_vr_test: N passed, M failed\"."),
        command("Laser Fingertip Test", "vr_laser_finger_test")
            .help("vr_laser_finger_test (headset, hands drawn): each laser leaves its index fingertip as if fully extended; the triggers squeezed, the finger curls and the origin stays put. Prints \"laser_finger_test: N passed, M failed\"."),
        command("Update Highlights Test", "vr_menu_highlights_test")
            .help("vr_menu_highlights_test: the main menu's Update highlights panel: its place, the keyboard, a gamepad, the mouse or the laser on it, its X, the list and the FULL PATCH NOTES button under the cards (its address printed, no browser opened; left out in turn with less room), each card's test scene started (asked first over a game in progress). Starts test maps. Prints \"highlights: N passed, M failed\"."),
        command("Show Update Highlights Again", "vr_update_highlights show")
            .help("vr_update_highlights show: the main menu's Update highlights panel back after its X closed it (else it comes back when the game starts again)."),
        command("Menu Layout Test", "vr_menu_layout_test")
            .help("vr_menu_layout_test: the sidebar at the panel's left edge with OBS and Recording after Relighting, the zoom buttons over the version box, the bindings in their box in the bottom left corner, the logo at the right edge, nothing overlapping; the main menu, then Options. Prints its verdict line."),
        command("Menu Stops Walking Test", "vr_menu_stop_test")
            .help("vr_menu_stop_test: on e1m1, +forward walks; Options opened over the running game (live preview): no movement button held, the move 0, he comes to rest; closed, nothing resumes. Plays e1m1. Prints a verdict."),
        command("Continue Rows Test", "vr_continue_rows_test")
            .help("vr_continue_rows_test: Continue on Select Campaign's and Download Maps' rows -- none without an autosave; a Hard / Classic / Glass cannon run saved: Quake's row gets \"Continue (just now): <run>\" (a map package's fixture save too), pressing it loads the save with its run's choices; its files removed afterwards. Plays e1m1. Prints a verdict."),
        command("List Continue Rows", "vr_continue_rows")
            .help("vr_continue_rows: each game's Continue (the campaigns' and the map packages' newest autosave), with its row's text."),
        command("Run Setup Screen Test", "vr_runsetup_screen_test")
            .help("vr_runsetup_screen_test: the Run Setup screen -- Download Maps' Play, New Game, Official Campaigns and the hub open it, Start the first row on every way in, a start hall with skill selection has no Difficulty (elsewhere it is second), Difficulty's cards spaced as the guns', a held row is a line, Back cancels, Start makes the choices the run's. Prints a verdict."),
        command("Run Launch Test", "vr_runlaunch_test")
            .help("vr_runlaunch_test: every way a run starts (the Levels list, Download Maps' Play, New Game, Official Campaigns, the hub's teleporter, a saved run loaded, the Firing Range button, a map from the console), each with other choices than the last: the map spawns with the new run's choices and plays as they say (Glass Cannon on a monster and the firing range's dummy by a gun's and a hand's blow, Melee Only on the map's guns and ammunition, the enemies and pickups on e1m1). Loads maps; prints a verdict."),
        command("Run Setup Test", "vr_runsetup_test")
            .help("vr_runsetup_test: the run's choices -- the registry, a run's start (presets, mutators), Melee Only's rule, the save line written and loaded back (a run's choices and the presets' values), an old save's defaults. The presets' My Settings in test files; settings set back. Prints a verdict."),
        command("Open the Map Browser", "maps_page")
            .help("maps_page [text]: the Download Maps page (the corner's Maps button, the main menu's Download Maps), with the text typed in. maps_install <sha> gets a package, maps_play <sha> starts it."),
        header("Test Effects"),
        command("Font Sample Message", "vr_fontstyle_sample")
            .help("vr_fontstyle_sample: a centre message and a console line in white and gold, to judge Menu > Fonts (upscaling, outline, shadow) over the game. vr_fontstyle_test: its self-test."),
        command("Font Style Live Test", "vr_fontstyle_live_test")
            .help("vr_fontstyle_live_test: in a map with boards, a weapon in hand: changes each of the World Text, Ammo Screen and Wrist Gadget fonts' outline and shadow in turn, checks that only that font's text images are drawn again, once, on the next frame, and puts the settings back."),
        command("Blood and Gore", "vr_gore_test").help("vr_gore_test: blood and gore 64 units ahead, as a 40 damage hit."),
        command("Gore Burst", "vr_gore_test burst").help("vr_gore_test burst: a body bursting into gibs 64 units ahead."),
        command("Gore Sounds: a Crowd's Tears", "vr_gore_sound_test tear 12 0.06")
            .help("vr_gore_sound_test tear 12 0.06: twelve limbs torn off round you in under a second: at most three at "
                  "once, the nearest (Gore Sounds log; vr_gore_sound_stats)."),
        command("Gore Sounds: Each Kind",
                "vr_gore_sound_test spurt; vr_gore_sound_test pour; vr_gore_sound_test choke; "
                "vr_gore_sound_test tear; vr_gore_sound_test squelch; vr_gore_sound_test step; vr_gore_sound_test slap; "
                "vr_gore_sound_test splash")
            .help("vr_gore_sound_test <kind>: one of each gore sound round you, all at once (the choke even with Chokes off)."),
        command("Gore Sounds: Counts", "vr_gore_sound_stats")
            .help("vr_gore_sound_stats: each gore sound kind played and dropped since the map began."),
        command("Blood Pool Under You", "vr_bloodprints_test pool")
            .help("vr_bloodprints_test pool: a pool of blood under you: step out of it for the splash, the wet steps and "
                  "bloody footprints."),
        command("Bloody Feet", "vr_bloodprints_test feet")
            .help("vr_bloodprints_test feet: your feet bloodied as from a pool: walk to leave Footprints prints."),
        command("Bloody Hands", "vr_bloodprints_test hands")
            .help("vr_bloodprints_test hands: both hands soaked in blood: press them on a wall, the floor or a ledge for "
                  "handprints."),
        command("Handprint on the Wall Ahead", "vr_bloodprints_test wall 40")
            .help("vr_bloodprints_test wall [height]: a handprint, fingers up, on the wall you face, 40 units over your "
                  "feet: stand at a ledge (a step's riser, a crate-high wall) to see it wrap onto the top."),
        command("Handprint on the Prop Ahead", "vr_bloodprints_test prop 24")
            .help("vr_bloodprints_test prop [height]: a bloody palm's blood on the prop (a crate, a barrel, a box) you "
                  "face, 24 units over your feet."),
        command("Bloody Prints: Info", "vr_bloodprints_info")
            .help("vr_bloodprints_info: the prints your feet have left, your hands' blood, the prints laid since the map began."),
        command("Back-splatter: Shotgun", "vr_gore_test 30 pellets")
            .help("vr_gore_test 30 pellets: a shotgun blast's blood 64 units ahead, its back-splatter close behind."),
        command("Blood Streams on Monster Ahead", "vr_gore_stream_test 3")
            .help("vr_gore_stream_test 3: three bullet holes pouring blood on the monster or corpse nearest the middle of the view."),
        command("Knock Teeth Out", "impulse 198")
            .help("impulse 198: the monster spawned last (impulse 241) punched in the face as hard as can be: its teeth fly (Gore > Knocked-out Teeth)."),
        command("Decal Stress: Splatters", "vr_decal_stress 64 48")
            .help("vr_decal_stress [count] [size] [splatter|pool|wall|run|stack|cluster]: 64 marks laid the same way each time (tests compare two builds' images); here splatters on the floor ahead."),
        row(opt::vr_permdecal_show),
        command("Decal Stress: Pools", "vr_decal_stress 64 48 pool")
            .help("vr_decal_stress 64 48 pool: 64 pools spreading on the floor ahead (over 6 seconds, darkening)."),
        command("Decal Stress: Wall", "vr_decal_stress 64 32 wall")
            .help("vr_decal_stress 64 32 wall: 64 splatters on the wall ahead."),
        command("Decal Stress: Runs", "vr_decal_stress 64 16 run")
            .help("vr_decal_stress 64 16 run: 64 runs spreading down the wall ahead (over 3 seconds)."),
        command("Decal Stress: Stacked Pools",
                "vr_decal_stress 1 112 stack; vr_decal_stress 64 40 cluster; vr_decal_stress 64 40 cluster")
            .help("A big pool 96 units ahead, then 128 smaller pools piled round it (as gibs' pools piled up): every pool shows, the older under the newer, with no square holes (decal_stack_test.sh)."),
        command("Carved Marks", "vr_decal_carve_test")
            .help("vr_decal_carve_test: where you look (a wall or the floor), a mark of each weapon carved (Carved Holes and Craters): pellets, nails, super nails, lava nails and a blast's crater."),
        command("Carved Marks: 192", "vr_decal_carve_test 64; wait; vr_decal_carve_test 64; wait; vr_decal_carve_test 64")
            .help("vr_decal_carve_test 64 (three times): 192 pellet, nail and super nail holes in a lattice where you look, for their cost (vr_profile)."),
        command("Drill Pits", "vr_decal_carve_test pit row")
            .help("vr_decal_carve_test pit row: where you look, the drill's pit (Drilling Wear) five times in a row, as it is at 0, 25, 50, 75 and 99% of the hold, each turned on from the last."),
        command("Melee Marks", "vr_decal_carve_test melee")
            .help("vr_decal_carve_test melee: where you look, the melee marks (Melee Marks): blunt dents of 10, 20 and 40 damage, a sword's slashes across, slanting and up, an axe's chop and a stab. Try each Carve Style on them."),
        command("Melee Marks: 128", "vr_decal_carve_test melee 64; wait; vr_decal_carve_test melee 64")
            .help("vr_decal_carve_test melee 64 (twice): 128 dents and slashes in a lattice where you look, for their cost (vr_profile)."),
        command("Carved Marks: Look Grazing", "vr_decal_carve_test look graze 64")
            .help("vr_decal_carve_test look graze 64: you moved to look at the last carved marks laid from 64 units, 15 degrees over their surface (look head-on: vr_decal_carve_test look head 40)."),
        command("Blood Mist", "vr_gore_mist_test").help("vr_gore_mist_test: a bleed's blood mist 64 units ahead (Gore > Blood Mist)."),
        command("Blood in Water", "vr_water_blood_test")
            .help("vr_water_blood_test [distance] [amount]: a cloud of blood on the water or slime below a point 96 units ahead (Gore > Blood in Water)."),
        command("Blood Spray Ahead", "vr_water_blood_spray")
            .help("vr_water_blood_spray [distance] [count]: a hit's blood 64 units ahead; under water it slows into sinking clouds (Gore > Blood in Water)."),
        command("Blood in Water: Clouds", "vr_water_blood_info")
            .help("vr_water_blood_info: the blood clouds on the liquids now (where, how big, how strong), in the console."),
        command("Shoreline Foam Particles", "vr_water_foam_info")
            .help("vr_water_foam_info: the shore's foam particles (Graphics > Liquids > Shoreline Foam): the map's shore segments, those near you, the last frame's spawned, how many the rates ask to be alive (capped at 600) and their cost, in the console."),
        command("Gib Blood on Hand", "vr_gore_hands_test main")
            .help("vr_gore_hands_test main: a gib's blood on the main hand, as taking one (Gore > Bloody Hands and Washing)."),
        command("Wrist Blood from Hand", "vr_wrist_blood_test hand main")
            .help("A wound across the hand/arm seam, starting on the main hand."),
        command("Wrist Blood from Arm", "vr_wrist_blood_test arm main")
            .help("A wound across the hand/arm seam, starting on the main arm."),
        command("Wash a Quarter Off", "vr_gore_wash_test 0.25")
            .help("vr_gore_wash_test 0.25: a quarter of the blood washed off your hands and body at once, as water over them (Gore > Bloody Hands and Washing); hurt, your wounds re-open after, bleeding back in (Re-open Bleed)."),
        command("Rain Wash Test", "vr_gore_rain_test")
            .help("vr_gore_rain_test: on a map with rain and a roof (vrstart): blood put on you, kept under the roof, washed off in the rain, your wounds open again once you are dry (about a minute; it moves you and sets your health)."),
        command("Wash All Off", "vr_gore_wash_test 1")
            .help("vr_gore_wash_test 1: all the blood washed off your hands and body at once; hurt, your wounds re-open after, bleeding back in over Re-open Bleed (watch them with Bloody Hands and Washing)."),
        command("Blood from a Blow", "vr_gore_spatter_test blow")
            .help("vr_gore_spatter_test blow: a blow's blood thrown onto what the main hand holds, the hand and the arm (Gore > Blood on You and Your Gear)."),
        command("List Clean Weapon Skins", "vr_cleanskins")
            .help("vr_cleanskins: the weapon skins with a clean version (a patch beside the model: progs/<model>_<skin>.clean), whether it applies to your files, how often it was applied (Gore > Clean Weapon Skins)."),
        command("Blood from a Blow on Your Prop", "vr_gore_spatter_test prop")
            .help("vr_gore_spatter_test prop: a blow on what the main hand holds (a weapon, a box, a crate, a brick), on its side facing you: the blood on held props (Gore > Blood on You and Your Gear)."),
        command("Blood from a Blow on the Off Hand's Prop", "vr_gore_spatter_test propoff")
            .help("vr_gore_spatter_test propoff: as Blood from a Blow on Your Prop, on what the off hand holds (the super shotgun's blood stays on it broken open and shut)."),
        command("Blood from a Chainsaw Cut", "vr_gore_spatter_test saw")
            .help("vr_gore_spatter_test saw: a chainsaw cut's spray just ahead of the main hand."),
        command("Blood from a Close Shot", "vr_gore_spatter_test shot")
            .help("vr_gore_spatter_test shot: a shot hitting 40 units ahead of your eyes."),
        command("Marks on Your Main Forearm", "vr_gore_spatter_test arm main")
            .help("vr_gore_spatter_test arm main: three bleeding marks on the main forearm alone: none on the other arm (chunky or fine)."),
        command("Gib Strikes Your Hand", "vr_gore_spatter_test gib")
            .help("vr_gore_spatter_test gib: a gib flying into your main hand."),
        command("Blood from a Swing of Your Prop", "vr_gore_spatter_test propblow")
            .help("vr_gore_spatter_test propblow: what the main hand holds swung away from you into a monster: the far side (the one that struck) takes the blood; a box lists its sides."),
        command("Blood on Your Left Hip's Weapon", "vr_gore_spatter_test holster 2")
            .help("vr_gore_spatter_test holster <0..5>: a hit's blood just out from a holster's weapon (2 the left hip, 3 the right): holstered weapons take blood (Holstered Weapons Too)."),
        command("A Gibbing Ahead", "vr_gore_spatter_test burst")
            .help("vr_gore_spatter_test burst [distance] [size]: a monster gibbed 48 units ahead: the weapons and props lying near take its blood, what lies right there soaked (Things Lying Near, Gibbed Monsters' Drops)."),
        command("Log Weapon Blood as Drawn", "vr_wounds_debug 4")
            .help("vr_wounds_debug 4: each bloody weapon drawn (in a hand, a holster, lying about, or the parts drawn in its place: the auto pump's, the open super shotgun's, the model an ammo switch morphs out of), once a frame, with its blood or without (\"wounds: drawn ... blood none\"). Debug > Wounds turns it off."),
        command("Burn Your Arms", "vr_wounds_test self 4 90 0 12")
            .help("vr_wounds_test self 4 90 0 12: an explosion's burns on your front and the arms held before you (Gore > Your Wounds' Detail)."),
        command("Wound Your Arms", "vr_wounds_test self 1 20 4 14")
            .help("vr_wounds_test self 1 20 4 14: a shot's bleeding wound at your arms' height, held before your chest."),
        command("Wound Your Head (Mirror)", "vr_body_head_wound_test keep")
            .help("vr_body_head_wound_test keep: five small wounds on your body's head (front, left, right, back, crown), each checked where it was struck, then left on: look in a mirror or the Ranger Head page's clone."),
        command("Soak Your Arms", "vr_wounds_test self 9 0 0 52")
            .help("vr_wounds_test self 9 0 0 52: wet as from water up to your chest; dries in about 25 seconds."),
        command("Test Light", "vr_light_test").help("vr_light_test: a white light 48 units ahead for 5 seconds."),
        command("Test Bullet Time Empty Notice", "vr_bullettime_meter 0; vr_bullettime")
            .help("vr_bullettime_meter 0; vr_bullettime: bullet time pressed with its meter empty (earned bullet time: the gadget's hologram says how to refill it)."),
        command("Test Message", "vr_message_test")
            .help("vr_message_test: a message in the gadget's hologram (once the gadget has been drawn)."),
        command("Test Console Line", "vr_message_test console Test console log line")
            .help("vr_message_test console <text>: an engine log line, as a warning: in the notify lines only with HUD and Menus > Screens > Console Log on the HUD (vr_hud_console_log 1)."),
        command("Notify Lines Info", "vr_notify_info")
            .help("vr_notify_info: prints the notify lines shown now, in view and in the gadget's log (which of the game's messages and the console's log pass vr_hud_console_log)."),
        row(opt::vr_gadget_test_state),
        command("Eject a Casing", "vr_shells_eject").help("vr_shells_eject: a spent casing out of the held weapon's port."),
        command("Lightning Shock", "vr_shock_test 0")
            .help("vr_shock_test 0: the lightning gun's shock in water (the flash, the arcs over your arms and body), without the damage."),
        command("Lightning Strikes You", "vr_shock_self_test 10; vr_shock_self_info")
            .help("vr_shock_self_test [damage]: struck by a bolt of that much (10 a shambler's, 30 a lightning gun's): Quad's arcs over "
                  "your hands, arms and body (Gore > Lightning Shock > Arcs on You), without the damage. vr_shock_self_info: the arcs "
                  "on you last frame by part (console)."),
        command("Quad Damage On You", "impulse 190; vr_powerup_info")
            .help("impulse 190: Quad Damage on (an hour) or off; vr_powerup_info: its look (Body > Quad Damage Look), the glow on your "
                  "hands and body and its lights last frame (console)."),
        command("Pentagram On You", "impulse 191; vr_powerup_info")
            .help("impulse 191: the pentagram of protection on (an hour) or off: its red glow (Debug > Tunables: Pentagram Glow); vr_powerup_info as above."),
        command("Biosuit On You", "impulse 193; vr_powerup_info")
            .help("impulse 193: the biosuit on (an hour) or off: its green glow (Debug > Tunables: Biosuit Glow); vr_powerup_info as above. "
                  "With more than one power-up the glows take turns."),
        command("Electrified Water", "vr_shock_test 1")
            .help("vr_shock_test 1 [radius] [seconds]: arcs on the water below the point 128 units ahead."),
        command("Lightning into Water", "vr_waterzap_test 1")
            .help("vr_waterzap_test 1: moves you over the widest open water on the map and fires the thunderbolt by the trigger, down into it, "
                  "for a look at the arcs on the surface (2 glancing, 3 Mjolnir on a knight, 4 a shambler's bolt). The test is Misc/quakevr/waterzap_test.sh."),
        command("Struck by a Bolt from Behind", "vr_shockarcs_test 1")
            .help("vr_shockarcs_test 1: a shambler's real bolts into you from behind (you turned to look along open space), for a look at the arcs on "
                  "your arms (2 looking down, 3 crouched a little, 4 the look swinging). The test is Misc/quakevr/sa_shockarcs_test.sh."),
        command("Lightning Bolt at the Nearest", "vr_shock_hit_test 30")
            .help("vr_shock_hit_test <damage>: a lightning gun's bolt from your eyes into the nearest monster or corpse: its arcs and a burn "
                  "where it strikes; it keeps Quad's arcs crawling over it (Lightning Shock), alive or dead, a ragdoll convulsing, a kill charred."),
        command("Lightning Kill the Nearest", "vr_shock_hit_test -1")
            .help("vr_shock_hit_test -1: the same, just enough to kill it (not to gib it)."),
        command("Throw a Brick at the Nearest", "vr_dents_test 1; vr_gore_dents_info")
            .help("vr_dents_test 1: a brick thrown into the nearest monster or corpse (a thrown prop's touch): its wound and its blunt "
                  "dent; vr_gore_dents_info the dents (console). 2: a hand's blow with what you hold, 3: a pommel strike, 4: a sword "
                  "held by its blade struck pommel first into a corpse (the ragdoll strike's path), 5: the same by its handle."),
        command("Pommel Strike the Nearest Corpse", "vr_dents_test 4; vr_gore_dents_info")
            .help("vr_dents_test 4: a sword held by its blade swung pommel first into the nearest corpse or ragdoll, as the ragdoll "
                  "strike's path has it: its damage, a wound and a round blunt dent; vr_gore_dents_info the dents (console)."),
        command("Shotgun Pellets into the Nearest", "vr_dents_test 6")
            .help("vr_dents_test 6: five pellets' wounds round where you look at the nearest monster, corpse or training dummy "
                  "(no damage): their dents and blood streams (at Stream Chance; the dummy's with Dummy Dents and Dummy Blood Streams)."),
        command("Blood Streams: Where They Start", "vr_gore_streams_info")
            .help("vr_gore_streams_info: each stream pouring, how far its start is from the dented surface at its wound, and how far "
                  "the vertex nearest the hit (the binding before) is; and the worst stretch drawn since the last time (a piece's "
                  "length over its length as poured: about 1 smooth, high a ribbon), the pieces faded and broken for it, the cuts "
                  "where the wound jumped (console)."),
        command("Clear the Dummy's Dents and Streams", "vr_dummy_gore_reset")
            .help("vr_dummy_gore_reset: every training dummy's dents, blood streams and painted wounds gone at once."),
        command("Shocked Bodies", "vr_shock_info; vr_shock_ragdoll_check")
            .help("vr_shock_info: the bodies with arcs on them (kind 3 a hit's, 4 lasting; the arcs drawn; next frame: how far off the "
                  "skin they lie, bodyshock-arcs); vr_shock_ragdoll_check: each "
                  "ragdoll's shock left, its limbs' turning speed, its fastest part and its joints' stretch (console)."),
        command("Smoke Off the Bodies Near", "vr_smoulder_test 10")
            .help("vr_smoulder_test [seconds]: every monster and body within 1000 units smokes that long as a lightning bolt's burns "
                  "would (Smouldering Smoke); vr_smoulder_info: the smoking bodies and the wisps made since the last print."),
        command("Smouldering Bodies", "vr_smoulder_info")
            .help("vr_smoulder_info: the smoking bodies (lightning's smoke left, the fire's flames out in, the smoke left) and the wisps made since the last print (console)."),
        command("Mjolnir's Lightning", "impulse 215")
            .help("impulse 215: Mjolnir in the main hand strikes its lightning now, "
                  "as a blow does (15 cells). In water: the shock, with its damage."),
        header("VR Calibration"),
        command("Run the Calibration Here", "vr_setup here")
            .help("vr_setup here: VR Calibration's steps (height, body, main hand) in this map, now."),
        command("Skip the Calibration Step", "vr_setup_skip")
            .help("vr_setup_skip: its next step at once (not Body Calibration's poses)."),
        row(opt::vr_setup_debug),
        header("Toolgun"),
        command("A Toolgun in Your Hand", "impulse 169").help("impulse 169: the toolgun in the main hand (189: the off hand)."),
        row(opt::vr_debug_spawn_toolgun),
        command("Toolgun Spawn Catalog", "vr_toolgun_spawnlist")
            .help("Lists every AD spawn entry and whether it is available in this map."), // AD support
        command("Armed Humanoid Lists", "vr_toolgun_armed_list")
            .help("vr_toolgun_armed_list: the toolgun's Armed Humanoid page's lists: the kinds (the armed monsters' table's "
                  "rows) and every weapon's code and name, held two-handed (2h), one-handed (1h: it pairs) or not (-) by "
                  "each kind (console). vr_toolgun_select_armed <kind> <weapon> <weapon2> chooses a loadout."),
        row(opt::vr_toolgun_armed_tiles),
        command("Trace the Chosen Spawn", "vr_toolgun_spawn_trace")
            .help("vr_toolgun_spawn_trace [entry] [frames]: the spawn panel's choice made ahead of you, its model, scale, "
                  "box and place on the server and the client printed the frame it is made and the next 4 (a size that "
                  "changes after it shows, a model the client doesn't draw), then removed (console)."),
        row(opt::vr_toolgun_permanent_load),
        command("List Permanent Entities", "vr_toolgun_permanent_list")
            .help("vr_toolgun_permanent_list: this map's companion file (quakevr/permanent/<game>/<map>.ent), its entries "
                  "and the edict each one is now (console). The spawn panel's Permanent button keeps each spawn in it."),
        command("Test Permanent Entities", "vr_toolgun_permanent_dir permanent_test; vr_toolgun_permanent_test")
            .help("vr_toolgun_permanent_test: a rope, a crate and an armour made permanent here (in permanent_test/, not "
                  "the shipped files), then the map reloaded, saved, loaded, an entry removed and a coop server started: "
                  "each one there exactly once each time (console). Ends disconnected."),
        command("Test Permanent Entities at Load", "vr_toolgun_permanent_dir permanent_test; vr_toolgun_permanent_loadtest")
            .help("vr_toolgun_permanent_loadtest: a rope, a crate, an armour and a ladder made permanent here (in "
                  "permanent_test/), a save made, then loaded, the map started again and a changelevel: each one drawn "
                  "at its spot on the first frame after each (console)."),
        command("Spawn Ladders Ahead", "vr_ladder_spawn wood -24; vr_ladder_spawn metal 24")
            .help("vr_ladder_spawn [wood|metal] [side]: a ladder of the spawn panel's settings against the wall ahead (or the "
                  "nearest round you), here a wooden and a metal one side by side; climb them (vr_ladders.cpp)."),
        command("Toolgun Status", "vr_toolgun_status")
            .help("vr_toolgun_status: its hand and tool, where it aims and what it meets (its place, pinned or loose, its joints), "
                  "the spawn choice and ghost (its offsets, turn, and which hand holds it), what the physgun holds, the scale "
                  "gizmo, the joints (console)."),
        command("Unfreeze Everything", "vr_toolgun_unfreeze_all")
            .help("vr_toolgun_unfreeze_all: every prop the physgun froze falls again."),
        command("Remove Every Joint", "vr_toolgun_unjoin_all").help("vr_toolgun_unjoin_all: the toolgun's joints, all of them."),
        command("Open or Close Its Panel", "vr_toolgun_menu")
            .help("vr_toolgun_menu: the toolgun's panel over the gun, as its B or Y (with the toolgun in a hand; shown when this "
                  "menu closes)."),
        command("Next Tool", "vr_toolgun_next").help("vr_toolgun_next: the next tool, as the gun's stick press (-1: the one before)."),
        command("Panel Widgets", "vr_toolgun_panel_dump")
            .help("vr_toolgun_panel_dump: the panel's state, where the laser meets it, and its widgets' names and places "
                  "(its 256 x 192 pixels), for vr_toolgun_mock_laser (console)."),
        command("Thumbnails", "vr_toolgun_icons")
            .help("vr_toolgun_icons: the spawn grid's thumbnails made, failed and waiting, and the time they took (console)."),
        header("Boxes (Brush Tool)"),
        command("A Box Ahead", "vr_brush_here 64")
            .help("vr_brush_here [size] [height] [texture] [distance]: a box of the map's kind on the floor ahead (stand on it, "
                  "climb it, shoot it; the toolgun's Brush tool moves, sizes, paints and removes it)."),
        command("A Ledge to Climb Ahead", "vr_brush_here 96 48 \"\" 72")
            .help("vr_brush_here 96 48: a box 48 high just ahead, its top a ledge to take with both hands and mantle onto."),
        command("Undo the Last Brush Edit", "vr_brush_undo")
            .help("vr_brush_undo: the last brush made, changed or removed in this map taken back (64 deep; the Brush tool's "
                  "panel has it too)."),
        command("Save This Map's Brushes", "vr_brush_save")
            .help("vr_brush_save [name]: every brush of this map to <game folder>/brushes/<map>.brushes (plain .map text with "
                  "a header; saved games keep their brushes themselves)."),
        command("Load This Map's Brushes", "vr_brush_load")
            .help("vr_brush_load [name] [add]: the brushes of <game folder>/brushes/<map>.brushes made, this map's own "
                  "removed first (\"add\": kept)."),
        row(opt::vr_brush_autoload),
        row(opt::vr_brush_bake),
        row(opt::vr_brush_bake_world),
        command("World Relight Status", "vr_brush_bake_world_info")
            .help("vr_brush_bake_world_info: the world's relight round the craters: surfaces queued, relit, fading, the "
                  "pool's time, the main thread's worst frame; and the models' light probes gathered again round them."),
        command("Light Fixtures", "vr_light_fixtures")
            .help("vr_light_fixtures [off|on|auto all|<light>|near x y z r]: the light fixtures the map has, the lights each "
                  "holds and which are out (a fixture blasted away puts its lights out); or lights forced off or on, the "
                  "room relit (console)."),
        command("Shot-Out Lights", "vr_shootlights_lamps")
            .help("vr_shootlights_lamps: the lamps of the map's light textures (their glowing parts, each shot out on its own: "
                  "glass, the lamp dark, its lights out and the room relit) and its computer screens (each whole: "
                  "quakevr/data/screens.txt), the textures that have them and the broken "
                  "ones (console)."),
        command("Mend Shot-Out Lights", "vr_shootlights_lamps mend")
            .help("vr_shootlights_lamps mend: every lamp shot out whole again, its lights back on."),
        command("Shot-Out Lights: What You Aim At", "vr_shootlights_lamps aim")
            .help("vr_shootlights_lamps aim: what your head and your main hand point at -- the entity, the surface's texture, its "
                  "lamps (what counts as lamp: its Light Threshold and Edge Grow), the lamp there and whether a shot breaks "
                  "it (console)."),
        command("Carved Supports", "vr_carve_support")
            .help("vr_carve_support: the map's wall torches and standing flames, what each is mounted on and which lost it "
                  "to a carve (a torch whose wall is carved away falls, a flame whose pedestal is goes out; console)."),
        command("Bake Every Brush Again", "vr_brush_rebake all")
            .help("vr_brush_rebake [id | all]: the brushes' light laid out and baked again (after changing the bake's settings)."),
        command("Bake a Map Copy with Its Brushes", "vr_brush_bake_map")
            .help("vr_brush_bake_map [new_name]: saves a new playable map with these brushes, lit by ericw-tools (their light and their "
                  "shadows on the world, as Relighting makes them; minutes). The console gives the new map name. Existing maps "
                  "and the scene you are editing stay unchanged; load the copy when ready."),
        command("The Lights the Bake Sees", "vr_brush_lights")
            .help("vr_brush_lights [x y z | styled]: the map's lights, sun and minimum as the brush bake reads them; near a "
                  "point, the five nearest and whether the sun is seen there (console)."),
        command("List the Boxes", "vr_brush_list")
            .help("vr_brush_list: the boxes made in this map: their entity, revision, texture, bounds and the marks on them "
                  "(console). vr_brush_text <id>: one's .map text."),
        command("Grow the Brush Reserve", "vr_brush_grow")
            .help("vr_brush_grow: the room for boxes and carved pieces doubled now, as a carve that fills it does; its time "
                  "and how it was made (console). The world must look the same after it."),
        command("Remove Every Box", "vr_brush_delete all").help("vr_brush_delete all: every box made in this map, gone."),
        command("Brush Tool Status", "vr_toolgun_brush_status")
            .help("vr_toolgun_brush_status: the Brush tool's mode, grid and texture, what it holds and its ghost (console)."),
        row(opt::vr_brush_shade),
    };
}
