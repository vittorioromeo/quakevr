// vr_menu_colourpop_test.inc -- vr_menu_colourpop_test (Debug > Tools; included by vr_menu.cpp after
// vr_menu_colour_test.inc; ROUND26.md, "colorpop"): the colour pop-up (vr_menu_colourpop.inc) opened from three rows,
// each by another input, its colour changed by each:
//   1. Glove Hue, by the keyboard: Enter opens it on the gloves' Hue, Saturation and Lightness (Hue selected, the
//      "before" swatch the gloves' colour); right steps the hue, down then right the saturation; Enter is OK: kept.
//   2. Player Effects Lightness, by the pointer (the mouse on a flat screen, the laser and its trigger in the headset): a
//      click on its swatch opens it on the player's Hue, Saturation and Lightness (Lightness selected); the hue strip
//      pressed half way and dragged to a quarter sets the hue there; Cancel clicked: all three back as they were.
//   3. Crosshair Hue, by the gamepad: A opens it (the hue alone); the d-pad right twice steps it; B cancels (back);
//      A again, d-pad left, down to OK, A: kept.
// Every setting put back. Ends on "menu_colourpop: N passed, M failed". "show <cvar>" / "show setup": a pop-up open.

namespace
{

struct ColourPopTest
{
    testkit::Tally         tally;
    za::Vector<ColourKept> kept;
    float                  level{0.f};
    float                  expect{0.f};
    float                  step{0.f};
    float                  before{0.f};
    int                    tries{0};
};
ColourPopTest colourPopTest; // seat-shared: a console test's state, run from one console

constexpr const char* colourPopTestName = "menu_colourpop";

void popCheck(bool ok, const char* what)
{
    if (colourPopTest.tally.check(ok, colourPopTestName, what))
    {
        Con_Printf("%s: PASS %s\n", colourPopTestName, what);
    }
}

void keepPopSetting(cvar_t& var)
{
    for (const ColourKept& k : colourPopTest.kept)
    {
        if (k.var == &var)
        {
            return;
        }
    }
    colourPopTest.kept.pushBack({&var, za::String{var.string}});
}

void restoreColourPopTest()
{
    closeColourPop();
    for (const ColourKept& k : colourPopTest.kept)
    {
        Cvar_SetQuick(k.var, k.value.cStr());
    }
    colourPopTest.kept.clear();
    Cvar_SetValueQuick(&vr_menu_level, colourPopTest.level);
}

// The pointer (the laser and its trigger in the headset, else the mouse) at (x, y): moved there, and pressed and let go
// (`click`), or pressed (`press`) or let go (`release`) there, or only moved (`move`).
[[nodiscard]] const char* popPointer(float x, float y, const char* what)
{
    const bool vr      = vrActive();
    const bool press   = !strcmp(what, "click") || !strcmp(what, "press");
    const bool release = !strcmp(what, "click") || !strcmp(what, "release");
    return va("%s%s%s",
              vr ? va("vr_mock_laser %.1f %.1f\nwait\nwait\nwait\n", x, y) : va("vr_mock_mouse %.1f %.1f\nwait\n", x, y),
              press ? (vr ? "vr_mock_button main trigger 1\nwait\nwait\nwait\n" : "vr_mock_mouse press\nwait\n") : "",
              release ? (vr ? "vr_mock_button main trigger 0\nwait\nwait\n" : "vr_mock_mouse release\nwait\n") : "");
}

// A strip's spot at `frac` along it (x) and its middle (y).
[[nodiscard]] float popTestX(const ColourPop& pop, float frac)
{
    return colourPopStripLeft(pop) + popThumbIn + (popStripW - 2 * popThumbIn) * frac;
}

[[nodiscard]] float popTestY(const ColourPop& pop, int i)
{
    return static_cast<float>(colourPopRowY(pop, i)) + 4.f;
}

[[nodiscard]] bool popHas(const ColourPop& pop, int i, const cvar_t& var)
{
    return i < pop.count && pop.channels[i].cvar == &var;
}

} // namespace

void qvr::menu::colourPopTest_f()
{
    const char*    phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    ColourPopTest& t     = colourPopTest;
    const auto     next  = [](const char* keys, const char* then)
    { Cbuf_AddText(va("%svr_menu_colourpop_test %s\n", keys, then)); };
    if (!strcmp(phase, "start"))
    {
        restoreColourPopTest(); // (a run cut short before)
        t                    = ColourPopTest{};
        t.level              = vr_menu_level.value;
        cvar_t* const vars[] = {&vr_glove_hue,
                                &vr_glove_saturation,
                                &vr_glove_lightness,
                                &vr_player_hue,
                                &vr_player_saturation,
                                &vr_player_lightness,
                                &vr_crosshair_hue};
        for (cvar_t* var : vars)
        {
            keepPopSetting(*var);
        }
        Cvar_SetValueQuick(&vr_menu_level, LevelDeveloper);
        Cvar_SetQuick(&vr_glove_hue, "100");
        Cvar_SetQuick(&vr_glove_saturation, "0.5");
        Cvar_SetQuick(&vr_glove_lightness, "0.5");
        Cvar_SetQuick(&vr_player_hue, "60");
        Cvar_SetQuick(&vr_player_saturation, "1");
        Cvar_SetQuick(&vr_player_lightness, "0.5");
        Cvar_SetQuick(&vr_crosshair_hue, "180");
        Cbuf_AddText("menu_vr\nwait\nvr_menu_colourpop_test kb\n");
        return;
    }
    const ColourPop& pop = colourPopState();
    // 1. The keyboard, from Glove Hue.
    if (!strcmp(phase, "kb"))
    {
        popCheck(openColourRow(&vr_glove_hue), "Glove Hue's row opened");
        next("wait\nvr_mock_key enter\nwait\n", "kbopen");
        return;
    }
    if (!strcmp(phase, "kbopen"))
    {
        popCheck(pop.open && pop.count == 3 && popHas(pop, 0, vr_glove_hue) && popHas(pop, 1, vr_glove_saturation) &&
                     popHas(pop, 2, vr_glove_lightness),
                 va("Enter on Glove Hue: the pop-up open on the gloves' Hue, Saturation, Lightness (%d strips)", pop.count));
        popCheck(pop.focus == 0, "Hue selected (the row it opened from)");
        popCheck(colourNear(pop.beforeColour, gloveColour(ColourProbe{})), "its Before swatch the gloves' colour");
        t.before = vr_glove_saturation.value;
        t.step   = pop.count > 1 ? sliderStep(pop.channels[1]) : 0.f;
        next("vr_mock_key rightarrow\nwait\nvr_mock_key downarrow\nwait\nvr_mock_key rightarrow\nwait\n", "kbmid");
        return;
    }
    if (!strcmp(phase, "kbmid"))
    {
        popCheck(vr_glove_hue.value == 105.f, va("right: Glove Hue 100 -> 105 (%s)", vr_glove_hue.string));
        popCheck(pop.open && pop.focus == 1 && za::fabs(vr_glove_saturation.value - (t.before + t.step)) < 0.001f,
                 va("down, right: Saturation a step up, %g (%s)", t.before + t.step, vr_glove_saturation.string));
        popCheck(!colourNear(pop.beforeColour, gloveColour(ColourProbe{})), "the Now colour changed, Before kept");
        next("vr_mock_key enter\nwait\n", "kbok");
        return;
    }
    if (!strcmp(phase, "kbok"))
    {
        popCheck(!pop.open && vr_glove_hue.value == 105.f &&
                     za::fabs(vr_glove_saturation.value - (t.before + t.step)) < 0.001f,
                 "Enter (OK): closed, the gloves' new hue and saturation kept");
        // 2. The pointer, from Player Effects Lightness's swatch (its row shown first).
        popCheck(openColourRow(&vr_player_lightness), "Player Effects Lightness's row opened");
        t.tries = 0;
        next("wait\n", "maim");
        return;
    }
    if (!strcmp(phase, "maim"))
    {
        int        row = -1;
        float      cy  = 0.f;
        const bool on  = rowPlace(&vr_player_lightness, nullptr, row, cy) && row == cursorRow() &&
                         !items(ui().page)[row].folded;
        if (!on)
        {
            if (++t.tries > 60)
            {
                popCheck(false, "Player Effects Lightness's row shown (timed out)");
                next("", "pad");
                return;
            }
            next("wait\n", "maim");
            return;
        }
        next(popPointer(static_cast<float>(midPos) + 94.f, cy, "click"), "mopen");
        return;
    }
    if (!strcmp(phase, "mopen"))
    {
        popCheck(pop.open && pop.count == 3 && popHas(pop, 0, vr_player_hue) && popHas(pop, 1, vr_player_saturation) &&
                     popHas(pop, 2, vr_player_lightness),
                 va("%s on the swatch: the pop-up open on the player's Hue, Saturation, Lightness (%d strips)",
                    vrActive() ? "the laser's trigger" : "a click",
                    pop.count));
        popCheck(pop.focus == 2, "Lightness selected (the row it opened from)");
        if (!pop.open || pop.count < 1)
        {
            next("", "pad");
            return;
        }
        // (the step nearest a quarter, aimed at its middle: the pointer's place is in whole window pixels)
        const Item& hue  = pop.channels[0];
        t.expect         = colourPopValueAt(hue, 0.25f);
        const float frac = (t.expect - hue.min) / (hue.max - hue.min);
        za::String  keys{popPointer(popTestX(pop, 0.5f), popTestY(pop, 0), "press")};
        keys += popPointer(popTestX(pop, frac), popTestY(pop, 0), "move");
        keys += popPointer(popTestX(pop, frac), popTestY(pop, 0), "release");
        next(keys.cStr(), "mdrag");
        return;
    }
    if (!strcmp(phase, "mdrag"))
    {
        popCheck(pop.open && za::fabs(vr_player_hue.value - t.expect) < 0.001f && t.expect != 60.f,
                 va("the hue strip pressed half way, dragged to a quarter: Player Effects Hue %g (%s)",
                    t.expect,
                    vr_player_hue.string));
        const float cx = colourPopButtonLeft(pop, true) + popButtonW * 0.5f;
        next(popPointer(cx, colourPopButtonsY(pop), "click"), "mcancel");
        return;
    }
    if (!strcmp(phase, "mcancel"))
    {
        popCheck(!pop.open && !strcmp(vr_player_hue.string, "60") && !strcmp(vr_player_saturation.string, "1") &&
                     !strcmp(vr_player_lightness.string, "0.5"),
                 va("Cancel clicked: closed, the player's colour back (%s %s %s)",
                    vr_player_hue.string,
                    vr_player_saturation.string,
                    vr_player_lightness.string));
        next(vrActive() ? "vr_mock_laser off\nwait\n" : "", "pad");
        return;
    }
    // 3. The gamepad, from Crosshair Hue.
    if (!strcmp(phase, "pad"))
    {
        popCheck(openColourRow(&vr_crosshair_hue), "Crosshair Hue's row opened");
        next("wait\nvr_mock_key abutton\nwait\n", "popen");
        return;
    }
    if (!strcmp(phase, "popen"))
    {
        popCheck(pop.open && pop.count == 1 && popHas(pop, 0, vr_crosshair_hue),
                 va("A on Crosshair Hue: the pop-up open on its hue alone (%d strips)", pop.count));
        t.step = pop.count > 0 ? sliderStep(pop.channels[0]) : 0.f;
        next("vr_mock_key dpad_right\nwait\nvr_mock_key dpad_right\nwait\n", "pright");
        return;
    }
    if (!strcmp(phase, "pright"))
    {
        popCheck(pop.open && za::fabs(vr_crosshair_hue.value - (180.f + 2.f * t.step)) < 0.001f,
                 va("the d-pad right twice: %g (%s)", 180.f + 2.f * t.step, vr_crosshair_hue.string));
        next("vr_mock_key bbutton\nwait\n", "pcancel");
        return;
    }
    if (!strcmp(phase, "pcancel"))
    {
        popCheck(!pop.open && !strcmp(vr_crosshair_hue.string, "180"),
                 va("B (Cancel): closed, Crosshair Hue back to 180 (%s)", vr_crosshair_hue.string));
        next("vr_mock_key abutton\nwait\nvr_mock_key dpad_left\nwait\nvr_mock_key dpad_down\nwait\n", "pdown");
        return;
    }
    if (!strcmp(phase, "pdown"))
    {
        popCheck(pop.open && pop.focus == pop.count, "A, the d-pad left, down: OK selected");
        next("vr_mock_key abutton\nwait\n", "pok");
        return;
    }
    if (!strcmp(phase, "pok"))
    {
        popCheck(!pop.open && za::fabs(vr_crosshair_hue.value - (180.f - t.step)) < 0.001f,
                 va("A on OK: closed, Crosshair Hue %g kept (%s)", 180.f - t.step, vr_crosshair_hue.string));
        restoreColourPopTest();
        t.tally.verdict(colourPopTestName);
        return;
    }
    if (!strcmp(phase, "show"))
    {
        // (screenshots: `show <cvar>`: that row's pop-up open; `show setup`: Multiplayer > Setup's, its menu open)
        if (Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "setup"))
        {
            VR_MenuSetupColourPop(0);
            return;
        }
        cvar_t* var = Cmd_Argc() > 2 ? Cvar_FindVar(Cmd_Argv(2)) : &vr_glove_hue;
        Cvar_SetValueQuick(&vr_menu_level, LevelDeveloper);
        int page = -1, row = -1;
        if (var && openColourRow(var) && findColourRow(var, page, row))
        {
            openColourPop(items(page)[row], &items(page), page, false);
        }
        return;
    }
    Con_Printf("vr_menu_colourpop_test [show <cvar>]: the colour pop-up (vr_menu_colourpop.inc)\n");
}
