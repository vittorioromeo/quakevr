// vr_menu_opts_test.inc -- menu_vr optstest (Misc/quakevr/menu_opts_test.sh; docs/vr-port/archive/ROUND26.md, "menuopts"): his
// flat-screen menu feedback of 2026-12-05, items 1, 2, 4 and 5, checked on the pages as built (no map needed):
//   1. Visor Panel Size dimmed while the HUD is the status bar (vr_flat_visor 0), on HUD, Haptics and Sound and on Visor
//      HUD Look; not dimmed with the visor; the pages built again when the HUD changes (items(): visorRowsBuilt);
//   2. one Player Markers row (vr_menu_coop_markers: Off, Dimmed Markers, Edge Arrow) for vr_coop_markers and
//      vr_coop_markers_hidden, both ways; its changed mark theirs; the two old rows gone;
//   4. Menu Mouse, Console Alpha, Darken Console and Live Preview off Options, on Advanced Settings > HUD and Menus > Menu;
//   5. Grass and Grass Shadows under Display and Graphics' Ambient header.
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
    const auto     check = [&tally](bool ok, const char* what)
    {
        if (tally.check(ok, "menu_opts_test", what))
        {
            Con_Printf("menu_opts_test: PASS %s\n", what);
        }
    };
    const int   hud      = pageIndex(pageVrsHudHapticsSound);
    const int   visor    = pageIndex(pageVisorSettings);
    const int   menuPage = pageIndex(pageMenuSettings);
    const int   display  = pageIndex(pageVrsDisplayGraphics);
    const float visorWas = vr_flat_visor.value;
    const float markWas = vr_coop_markers.value, hiddenWas = vr_coop_markers_hidden.value;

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

    // 5. the grass under Ambient
    {
        const za::Vector<Item>& list    = items(display);
        int                     ambient = -1;
        for (int i = 0; i < static_cast<int>(list.size()); i++)
        {
            if (list[i].kind == Item::Header && list[i].label && !ZA_STRCMP(list[i].label, "Ambient"))
            {
                ambient = i;
            }
        }
        const int grass   = optsTestRow(list, &vr_menu_grass, nullptr),
                  shadows = optsTestRow(list, &vr_grass_shadows, nullptr);
        bool      between = ambient >= 0 && grass > ambient && shadows > ambient;
        for (int i = ambient + 1; between && i < za::max(grass, shadows); i++)
        {
            between = list[i].kind != Item::Header;
        }
        check(between,
              va("Display and Graphics: Grass (%d) and Grass Shadows (%d) under the Ambient header (%d)", grass, shadows, ambient));
    }
    tally.verdict("menu_opts_test");
}
