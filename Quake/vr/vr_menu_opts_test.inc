// vr_menu_opts_test.inc -- menu_vr optstest (Misc/quakevr/menu_opts_test.sh; docs/vr-port/archive/ROUND26.md, "menuopts"): his
// flat-screen menu feedback of 2026-12-05, items 1, 2, 4 and 5, checked on the pages as built (no map needed):
//   1. Visor Panel Size dimmed while the HUD is the status bar (vr_flat_visor 0), on HUD, Haptics and Sound and on Visor
//      HUD Look; not dimmed with the visor; the pages built again when the HUD changes (items(): visorRowsBuilt);
//   2. one Player Markers row (vr_menu_coop_markers: Off, Dimmed Markers, Edge Arrow) for vr_coop_markers and
//      vr_coop_markers_hidden, both ways; its changed mark theirs; the two old rows gone;
//   4. Menu Mouse, Console Alpha, Darken Console and Live Preview off Options, on Advanced Settings > HUD and Menus > Menu;
//   5. everyday settings under Options and specialized controls on their Advanced pages.
// Verdict "menu_opts_test: N passed, M failed". Part of vr_menu.cpp (its anonymous namespace).

// The row of `list` showing `var` (or labelled `label`), its index; -1 none.
[[nodiscard]] int optsTestRow(const za::Vector<Item>& list, const cvar_t* var, const char* label)
{
    for (int i = 0; i < static_cast<int>(list.size()); i++)
    {
        const Item& it = list[i];
        if ((var && it.cvar == var && it.kind != Item::Action) ||
            (label && it.label && it.kind != Item::Header && !ZA_STRCMP(it.label, label)))
        {
            return i;
        }
    }
    return -1;
}

void optsTest()
{
    testkit::Tally tally;
    const auto     check    = tally.reporter("menu_opts_test");
    const int      hud      = pageIndex(pageVrsHudHapticsSound);
    const int      visor    = pageIndex(pageVisorSettings);
    const int      menuPage = pageIndex(pageMenuSettings);
    const int      display  = pageIndex(pageVrsDisplayGraphics);
    const float    visorWas = vr_flat_visor.value;
    const float    markWas = vr_coop_markers.value, hiddenWas = vr_coop_markers_hidden.value;

    // 1. Visor Panel Size
    const auto scaleDimmed = [](int page)
    {
        const za::Vector<Item>& list = items(page);
        const int               i    = optsTestRow(list, &vr_flat_visor_scale, nullptr);
        return i < 0 ? -1 : list[i].unavailable ? 1 : 0;
    };
    for (const float v : {1.f, 0.f, 1.f})
    {
        Cvar_SetValueQuick(&vr_flat_visor, v);
        const int a = scaleDimmed(hud), b = scaleDimmed(visor), want = v == 0.f ? 1 : 0;
        check(a == want && b == want,
              va("HUD %s: Visor Panel Size %s on HUD, Haptics and Sound (%d) and Visor HUD Look (%d)",
                 v != 0.f ? "Visor" : "Status Bar",
                 want ? "dimmed" : "not dimmed",
                 a,
                 b));
    }
    Cvar_SetValueQuick(&vr_flat_visor, visorWas);

    // Both choices and their dependent controls must refresh on an already-open page.
    const int  locomotion = pageIndex(pageLocomotionSettings);
    const int  immersion  = pageIndex(pageImmersionSettings);
    const int  coopPage   = pageIndex(pageCoopSettings);
    const auto dimmed     = [](int page, cvar_t& setting)
    {
        const auto& list = items(page);
        const int   i    = optsTestRow(list, &setting, nullptr);
        return i < 0 ? -1 : static_cast<int>(list[i].unavailable);
    };
    const float hapticsWas = vr_disablehaptics.value, deathWas = vr_mp_death_mode.value;
    for (const int v : {0, 1, 0})
    {
        Cvar_SetValueQuick(&vr_disablehaptics, v);
        check(dimmed(hud, vr_haptics_strength) == v && dimmed(immersion, vr_haptics_strength) == v,
              "event vibration controls strength on both pages");
        Cvar_SetValueQuick(&vr_mp_death_mode, v);
        check(dimmed(coopPage, vr_mp_downed_ragdoll) == 1 - v, "ragdoll option follows the death rule");
    }
    Cvar_SetValueQuick(&vr_disablehaptics, hapticsWas);
    Cvar_SetValueQuick(&vr_mp_death_mode, deathWas);
    const int   crosshairPage = pageIndex(pageCrosshairSettings);
    const auto& movement      = items(locomotion);
    check(optsTestRow(movement, &vr_menu_flat_crosshair, nullptr) < 0 &&
              optsTestRow(movement, &vr_flat_xhair_style, nullptr) < 0 &&
              optsTestRow(movement, &vr_flat_holster_menu_xhair_fade, nullptr) < 0 &&
              optsTestRow(movement, &vr_crosshair, nullptr) < 0,
          "Locomotion has no crosshair controls");
    const auto& aim = items(crosshairPage);
    check((optsTestRow(aim, &vr_crosshair, nullptr) >= 0) == vrActive() &&
              (optsTestRow(aim, &vr_crosshair_size, nullptr) >= 0) == vrActive() &&
              (optsTestRow(aim, &vr_menu_flat_crosshair, nullptr) >= 0) == !vrActive() &&
              (optsTestRow(aim, &vr_flat_xhair_style, nullptr) >= 0) == !vrActive() &&
              (optsTestRow(aim, &vr_flat_holster_menu_xhair_fade, nullptr) >= 0) == !vrActive(),
          "Advanced Crosshair shows only the active mode's controls");
    if (!vrActive())
    {
        const float staticWas = vr_flat_xhair_static.value;
        const float flatWas = vr_flat_xhair.value, classicWas = crosshair.value, vrWas = vr_crosshair.value;
        for (const int choice : {3, 1, 2, 0})
        {
            Cvar_SetValueQuick(&vr_menu_flat_crosshair, choice);
            const auto& list = items(crosshairPage);
            const int   i    = optsTestRow(list, &vr_menu_flat_crosshair, nullptr);
            cvar_t*     settings[rowCvarsMax];
            check(i >= 0 && list[i].choices.size() == 4 && rowCvars(list[i], settings) == 3 &&
                      settings[2] == &vr_flat_xhair_static && settings[0] == &vr_flat_xhair && settings[1] == &crosshair &&
                      vr_crosshair.value == vrWas && (vr_flat_xhair.value != 0.f) == (choice == 0 || choice == 3) &&
                      ((choice == 0 || choice == 3) ? (vr_flat_xhair_static.value != 0.f) == (choice == 3)
                                                    : (crosshair.value != 0.f) == (choice == 1)),
                  "flat crosshair choice and reset targets leave the headset alone");
            check(dimmed(crosshairPage, vr_flat_xhair_style) == (choice != 0 && choice != 3),
                  "visor styling follows the flat crosshair");
        }
        Cvar_SetValueQuick(&vr_flat_xhair_static, staticWas);
        Cvar_SetValueQuick(&vr_flat_xhair, flatWas);
        Cvar_SetValueQuick(&crosshair, classicWas);
    }
    const auto& hudRows = items(hud);
    check(optsTestRow(hudRows, vrActive() ? &vr_crosshair : &vr_menu_flat_crosshair, nullptr) >= 0,
          "Options shows the active mode's crosshair");
    check(optsTestRow(items(immersion), &vr_reload_mode, nullptr) < 0 &&
              optsTestRow(items(locomotion), &vr_reload_mode, nullptr) < 0 &&
              optsTestRow(items(pageIndex(pageReloading)), &vr_reload_mode, nullptr) >= 0,
          "Advanced has one editable global reload rule");
    check(optsTestRow(items(locomotion), vrActive() ? &vr_slide : &vr_flat_slide, nullptr) >= 0,
          "Slide edits the active input mode");

    // 2. Player Markers
    {
        const za::Vector<Item>& list = items(hud);
        const int               row  = optsTestRow(list, &vr_menu_coop_markers, nullptr);
        check(row >= 0 && list[row].label && !ZA_STRCMP(list[row].label, "Player Markers") && list[row].choices.size() == 3,
              "HUD, Haptics and Sound: one Player Markers row of three choices");
        check(optsTestRow(list, &vr_coop_markers, nullptr) < 0 && optsTestRow(list, &vr_coop_markers_hidden, nullptr) < 0 &&
                  optsTestRow(list, nullptr, "Players Behind Walls") < 0,
              "... the old Player Markers and Players Behind Walls rows gone");
    }
    struct Way
    {
        float choice, markers, hidden;
    };
    for (const Way w : {Way{0.f, 0.f, 1.f}, Way{2.f, 1.f, 0.f}, Way{1.f, 1.f, 1.f}, Way{0.f, 0.f, 1.f}})
    {
        Cvar_SetValueQuick(&vr_menu_coop_markers, w.choice);
        check(vr_coop_markers.value == w.markers && vr_coop_markers_hidden.value == w.hidden,
              va("Player Markers %.0f: vr_coop_markers %.0f, vr_coop_markers_hidden %.0f (%.0f, %.0f)",
                 w.choice,
                 w.markers,
                 w.hidden,
                 vr_coop_markers.value,
                 vr_coop_markers_hidden.value));
    }
    for (const Way w : {Way{2.f, 1.f, 0.f}, Way{0.f, 0.f, 0.f}, Way{1.f, 1.f, 1.f}})
    {
        Cvar_SetValueQuick(&vr_coop_markers, w.markers); // (an old config's, the console's)
        Cvar_SetValueQuick(&vr_coop_markers_hidden, w.hidden);
        const za::Vector<Item>& list = items(hud);
        const int               row  = optsTestRow(list, &vr_menu_coop_markers, nullptr);
        check(vr_menu_coop_markers.value == w.choice && row >= 0 && rowChanged(list[row]) == (w.choice != 1.f),
              va("vr_coop_markers %.0f, vr_coop_markers_hidden %.0f shown as %.0f (%.0f), changed %s",
                 w.markers,
                 w.hidden,
                 w.choice,
                 vr_menu_coop_markers.value,
                 w.choice != 1.f ? "yes" : "no"));
    }
    Cvar_SetValueQuick(&vr_coop_markers, markWas);
    Cvar_SetValueQuick(&vr_coop_markers_hidden, hiddenWas);

    // 4. the desktop menu's and console's rows
    for (const char* label : {"Menu Mouse", "Console Alpha", "Darken Console", "Live Preview"})
    {
        const int onOptions = optsTestRow(items(hud), nullptr, label);
        const int onMenu    = optsTestRow(items(menuPage), nullptr, label);
        check(onOptions < 0 && onMenu >= 0,
              va("%s: not on Options > HUD, Haptics and Sound (%d), on Advanced Settings > HUD and Menus > Menu (%d)",
                 label,
                 onOptions,
                 onMenu));
    }

    // Everyday controls should be reachable in Options. Advanced tuning belongs on the topic page.
    const auto has = [](int page, const cvar_t& setting) { return optsTestRow(items(page), &setting, nullptr) >= 0; };
    const int  weapons = pageIndex(pageVrsWeaponsBulletTime);
    check(has(pageIndex(pageVrsLocoControls), vr_handedness) && has(pageIndex(pageVrsComfortTurning), vr_comfort_preset) &&
              has(pageIndex(pageControlsDesktop), vr_flat_slide) && has(pageIndex(pageVrsLocoControls), vr_slide),
          "Handedness, comfort and slide are in the corresponding Options sections");
    check(has(weapons, vr_flat_aim_mode) && has(weapons, vr_flat_autoreload) && has(weapons, vr_reload_mode) &&
              has(weapons, vr_dominant_eye) && has(weapons, vr_bullettime_enabled) &&
              has(weapons, vrActive() ? vr_weaponwheel : vr_flat_wheel),
          "Weapons and Bullet Time offers aiming, reloading and the active weapon wheel");
    check(has(hud, vr_coop_markers_icons) && has(hud, vr_player_hue) && has(hud, vr_menu_scale),
          "HUD includes the local player marker controls and headset scale");
    check(has(coopPage, vr_mp_death_mode) && has(coopPage, vr_mp_friendly_fire) && has(coopPage, vr_mp_share_keys) &&
              has(coopPage, vr_mp_respawn_ammo),
          "Common co-op rules stay on the host's setup page");
    // Opening Advanced Settings raises Menu Detail. Verify the whole link chain at that level,
    // including settings that would otherwise only be reachable at Developer detail.
    const int previousLevel = levelOverride;
    levelOverride           = LevelStandard;
    const int appearance    = pageIndex(pageVrsAppearance);
    check(has(pageIndex(pageVrsLocoControls), vr_move_doubletap), "Double-tap speed choice in regular Locomotion");
    check(has(appearance, vr_glove_hue) && has(appearance, vr_glove_thickness) && has(appearance, vr_nails) &&
              has(appearance, vr_nail_hue) && has(appearance, vr_nail_gloss),
          "Gloves and nails in regular Player Appearance");
    check(!has(appearance, vr_ghost_hands) && has(pageIndex(pageGhostHands), vr_ghost_hands_alpha) &&
              homeOf(pageIndex(pageGhostHands)) == pageIndex(pageVrsComfortTurning),
          "Ghost Hands lives under Comfort");
    const za::String savedFolds{vr_menu_folded.string};
    Cvar_Set("vr_menu_folded", "");
    for (const RelatedPage& link : relatedPages)
    {
        const auto& list = items(pageIndex(link.from));
        const int   to   = pageIndex(link.to);
        check(za::anyOf(list.begin(),
                        list.end(),
                        [&](const Item& row)
        {
            return row.relatedSetting && row.page == to && !ZA_STRCMP(row.relatedSetting, link.setting) &&
                   row.folded == (pages[to].level != LevelStandard);
        }),
              va("Standard shortcut from %s to %s", pages[pageIndex(link.from)].title, link.label));
    }
    const int  equipment = pageIndex(pageVrsBodyEquipment);
    const auto linksOpen = [](int page)
    {
        const auto& list = items(page);
        return za::anyOf(list.begin(), list.end(), [](const Item& row) {
            return row.relatedSetting && pages[row.page].level != LevelStandard && !row.folded;
        });
    };
    setFolded(equipment, advancedLinksHeader, false);
    check(linksOpen(equipment) && !linksOpen(coopPage), "Opening Advanced Settings affects only the current page");
    setFolded(equipment, advancedLinksHeader, true);
    check(!linksOpen(equipment), "Advanced Settings closes again");
    Cvar_Set("vr_menu_folded", "+*");
    check(linksOpen(equipment) && linksOpen(coopPage), "Unfold Every Section includes Advanced Settings");
    Cvar_Set("vr_menu_folded", savedFolds.cStr());
    levelOverride = LevelAdvanced;
    for (const RelatedPage& link : relatedPages)
    {
        if (!link.setting[0])
            continue;
        const auto& rows = items(pageIndex(link.to));
        check(za::anyOf(rows.begin(),
                        rows.end(),
                        [&](const Item& row) { return row.cvar && !ZA_STRCMP(row.cvar->name, link.setting); }),
              va("%s has focus target %s", link.label, link.setting));
    }
    const auto reachable = [](int page)
    {
        for (int depth = 0; depth < pageCount && page != PageAdvanced; ++depth)
        {
            const int   parent = homeOf(page);
            const auto& rows   = items(parent);
            if (parent == page || !za::anyOf(rows.begin(), rows.end(), [page](const Item& row) {
                return row.kind == Item::Action && row.page == page && !row.actionArg;
            }))
                return false;
            page = parent;
        }
        return page == PageAdvanced;
    };
    const auto moved = [&](int from, int to, const cvar_t& setting)
    {
        check(!has(from, setting) && has(to, setting) && reachable(to),
              va("%s moved to %s", setting.name, pages[to].title));
    };
    moved(display, pageIndex(pageGraphics), vr_grass_shadows);
    moved(display, pageIndex(pageAmbientDetails), vr_amb_flies);
    moved(display, pageIndex(pageDisplayDetails), vr_dynres_target);
    moved(appearance, pageIndex(pageAppearanceDetails), vr_body_motion);
    moved(pageIndex(pageVrsHolsters), pageIndex(pageHolsterOffsets), vr_menu_holster_pouch_x);
    moved(pageIndex(pageVrsHolsters), pageIndex(pageHolsterOffsets), vr_hip_holster_pitch);
    moved(pageIndex(pageVrsBodyEquipment), pageIndex(pageBody), vr_body_tweak_shoulders_out);
    moved(pageIndex(pageSaves), pageIndex(pageSaveDetails), vr_autosave_safe_radius);
    moved(hud, pageIndex(pageSoundDetails), vr_menu_desk_audio);
    moved(pageIndex(pageVoiceChat), pageIndex(pageSoundDetails), vr_voicechat_agc);
    moved(coopPage, pageIndex(pageCoopResources), vr_mp_ammo_delay);
    moved(locomotion, pageIndex(pageHudDetails), vr_flat_hud);
    moved(locomotion, pageIndex(pageDesktopWeapons), vr_flat_holster_menu_blur);
    moved(locomotion, pageIndex(pageDesktopHandling), vr_flat_shove_damage);
    moved(locomotion, pageIndex(pageDesktopCamera), vr_flat_pitch_up);
    check(shortcutItem(display, "vr_grass_shadows") && shortcutItem(coopPage, "vr_mp_ammo_delay") &&
              shortcutItem(pageIndex(pageAppearanceDetails), "vr_glove_thickness") &&
              shortcutItem(appearance, "vr_ghost_hands_alpha"),
          "Saved shortcuts resolve after moving settings");
    levelOverride = previousLevel;
    check(has(display, vr_menu_grass), "Grass quality stays in Display and Graphics");
    tally.verdict("menu_opts_test");
}
