// vr_menu_colour_test.inc -- vr_menu_colour_test (Debug > Tests; included by vr_menu.cpp after vr_menu_instances.inc;
// ROUND26.md, "colorpick"): the colour picker rows (vr_menu_colour.inc).
//
// Every page built at the developer level: each colour's row found and listed (its page, label, every setting of it
// and what each stores, its text), every table setting on a page (its colour's row), one row a colour on a page
// (colorrow), and no slider named for a hue or a colour left without its picker. The swatches' colours against known
// values and the game's own (vr_hue.hpp's hue::color for an effect following the player's hue; the gloves' and nails'
// HSL; a low-ammo colour typed as "r g b", kept as typed). Then in Glove Colour's pop-up: its Hue stepped right and
// left with the keys (its cvar by its step), set with the mouse half way along the strip (180) and at 270 (the round
// trip: the value's place on the strip gives the value back), Lightness at 0.35 the same; Crosshair Colour's leftmost
// step with the mouse: the player's hue followed, the swatch the crosshair's colour, the row "Player's". Every setting
// put back. Ends on "menu_colour: N passed, M failed". `show <cvar>`: that setting's page opened on its row.

namespace
{

struct ColourKept
{
    cvar_t*    var{nullptr};
    za::String value;
};

struct ColourTest
{
    testkit::Tally         tally;
    za::Vector<ColourKept> kept;
    float                  level{0.f};
    cvar_t*                var{nullptr}; // the row the mouse sets now
    float                  expect{0.f};
    float                  cy{0.f};
    int                    tries{0};
    const char*            next{nullptr}; // the phase after the mouse's press
};
ColourTest colourTest; // seat-shared: a console test's state, run from one console

constexpr const char* colourTestName = "menu_colour";

void colourCheck(bool ok, const char* what)
{
    if (colourTest.tally.check(ok, colourTestName, what))
    {
        Con_Printf("%s: PASS %s\n", colourTestName, what);
    }
}

[[nodiscard]] bool colourNear(const glm::vec3& a, const glm::vec3& b)
{
    return za::fabs(a.x - b.x) < 0.01f && za::fabs(a.y - b.y) < 0.01f && za::fabs(a.z - b.z) < 0.01f;
}

void keepColourSetting(cvar_t& var)
{
    for (const ColourKept& k : colourTest.kept)
    {
        if (k.var == &var)
        {
            return;
        }
    }
    colourTest.kept.pushBack({&var, za::String{var.string}});
}

void restoreColourTest()
{
    for (const ColourKept& k : colourTest.kept)
    {
        Cvar_SetQuick(k.var, k.value.cStr());
    }
    colourTest.kept.clear();
    Cvar_SetValueQuick(&vr_menu_level, colourTest.level);
}

/// The page and row showing `var` (every page but Changed Settings and Search, built at the level set now): its own row,
// or its colour's (colorrow: Glove Saturation's is Glove Colour's).
[[nodiscard]] bool findColourRow(const cvar_t* var, int& page, int& row)
{
    for (int p = 0; p < pageCount; p++)
    {
        if (p == pageIndex(pageChanged) || p == pageIndex(pageSearch))
        {
            continue;
        }
        const za::Vector<Item>& list = items(p);
        for (int i = 0; i < static_cast<int>(list.size()); i++)
        {
            if (list[i].kind != Item::Slider || !list[i].cvar || list[i].partOf != 0)
            {
                continue;
            }
            cvar_t*   vars[rowCvarsMax];
            const int n = colourRowOf(list[i].cvar) ? rowCvars(list[i], vars) : 0;
            if (list[i].cvar == var || za::anyOf(vars, vars + n, [var](const cvar_t* v) { return v == var; }))
            {
                page = p;
                row  = i;
                return true;
            }
        }
    }
    page = row = -1;
    return false;
}

// `var`'s row opened, selected and scrolled to (its section unfolded as the menu draws it).
[[nodiscard]] bool openColourRow(const cvar_t* var)
{
    int page = -1, row = -1;
    if (!findColourRow(var, page, row))
    {
        return false;
    }
    openInTree(page);
    filterSetQuery(page, za::String{});
    ui().cursors[page] = row;
    ui().scrolls[page] = row;
    return true;
}

[[nodiscard]] bool hasWord(const char* label, const char* word)
{
    return label && ZA_STRSTR(label, word) != nullptr;
}

// Sliders named for a colour that pick none: amounts (bloom of the coloured lights, the flat screen's grade strength,
// the visor glass's desaturation).
constexpr const char* notColourRows[] = {"vr_bloom_color", "vr_flat_grade", "vr_flat_visor_glass_desat"};

[[nodiscard]] bool notColourRow(const cvar_t* var)
{
    for (const char* name : notColourRows)
    {
        if (!ZA_STRCMP(var->name, name))
        {
            return true;
        }
    }
    return false;
}

// The rows: listed, each picker's setting on a page, no hue or colour slider without one; the colours made.
void colourTableChecks()
{
    int converted = 0, twice = 0;
    for (int p = 0; p < pageCount; p++)
    {
        if (p == pageIndex(pageChanged) || p == pageIndex(pageSearch))
        {
            continue;
        }
        ColourOf seen[16];
        int      seenCount = 0;
        for (const Item& it : items(p))
        {
            if (it.kind != Item::Slider || !it.cvar || it.partOf != 0)
            {
                continue;
            }
            const ColourRow* c = colourRowOf(it.cvar);
            if (c)
            {
                // (colorrow: one row a colour, its every setting; the row's text)
                cvar_t*   vars[rowCvarsMax];
                const int n = rowCvars(it, vars);
                char      text[96];
                colourRowText(*c, text, sizeof(text));
                converted += n;
                for (int k = 0; k < n; k++)
                {
                    Con_Printf("%s: row %s > %s (%s): %s\n",
                               colourTestName,
                               pages[p].title,
                               it.label,
                               vars[k]->name,
                               colourRowOf(vars[k]) ? colourRowOf(vars[k])->stores : "?");
                }
                Con_Printf("%s: row %s > %s shows \"%s\"\n", colourTestName, pages[p].title, it.label, text);
                if (za::anyOf(seen, seen + seenCount, [c](ColourOf f) { return f == c->colour; }))
                {
                    ++twice;
                    Con_Printf("%s: %s > %s: a second row of one colour\n", colourTestName, pages[p].title, it.label);
                }
                else if (seenCount < 16)
                {
                    seen[seenCount++] = c->colour;
                }
            }
            else if (!notColourRow(it.cvar) &&
                     (hasWord(it.label, "Hue") || hasWord(it.label, "Colour") || hasWord(it.label, "Color")))
            {
                colourCheck(false,
                            va("%s > %s (%s): a colour slider without the picker", pages[p].title, it.label, it.cvar->name));
            }
        }
    }
    colourCheck(converted >= static_cast<int>(sizeof(colourRows) / sizeof(colourRows[0])),
                va("%d colour settings on colour rows", converted));
    colourCheck(twice == 0, va("one row a colour on each page (%d second rows)", twice));
    for (const ColourRow& c : colourRows)
    {
        int page = -1, row = -1;
        colourCheck(findColourRow(c.cvar, page, row), va("%s: on a page (its colour's row)", c.cvar->name));
    }

    // Known colours, and the game's own.
    for (const ColourRow& c : colourRows)
    {
        keepColourSetting(*c.cvar);
    }
    const auto set = [](cvar_t& v, const char* s) { Cvar_SetQuick(&v, s); };
    set(vr_glove_hue, "120");
    set(vr_glove_saturation, "1");
    set(vr_glove_lightness, "0.5");
    colourCheck(colourNear(gloveColour(ColourProbe{}), {0.f, 1.f, 0.f}), "Glove 120, 1, 0.5: green");
    colourCheck(colourNear(gloveColour(ColourProbe{&vr_glove_lightness, 1.f}), {1.f, 1.f, 1.f}),
                "Glove Lightness's strip at 1: white");
    colourCheck(colourNear(gloveColour(ColourProbe{&vr_glove_saturation, 0.f}), {0.5f, 0.5f, 0.5f}),
                "Glove Saturation's strip at 0: grey");
    set(vr_nail_hue, "240");
    set(vr_nail_saturation, "1");
    set(vr_nail_lightness, "0.25");
    colourCheck(colourNear(nailColour(ColourProbe{}), {0.f, 0.f, 0.5f}), "Nails 240, 1, 0.25: dark blue");
    set(vr_crosshair_hue, "240");
    colourCheck(colourNear(crosshairColour(ColourProbe{}), {0.f, 0.f, 1.f}), "Crosshair Hue 240: blue");
    set(vr_crosshair_hue, "-1");
    set(vr_player_hue, "120");
    set(vr_player_saturation, "1");
    colourCheck(colourNear(crosshairColour(ColourProbe{}), {0.f, 1.f, 0.f}), "Crosshair Hue Player's (120): green");
    set(vr_teleport_hue, "-1");
    set(vr_player_hue, "200");
    set(vr_player_saturation, "0.6");
    colourCheck(colourNear(teleportColour(ColourProbe{}), hue::color(vr_teleport_hue, 0.8f, 1.f)),
                "Teleport Arc following the player's: the game's colour (hue::color)");
    // (fxhsl: the player's lightness: the swatch, the strips and the game's colours alike, hue::shade)
    set(vr_player_lightness, "0.25");
    colourCheck(colourNear(teleportColour(ColourProbe{}), hue::color(vr_teleport_hue, 0.8f, 1.f)) &&
                    colourNear(playerColour(ColourProbe{}), hsv(200.f, 0.6f, 0.5f)),
                "Player Effects Lightness 0.25: the teleport arc the game's, the swatch at half its value");
    set(vr_player_lightness, "1");
    colourCheck(colourNear(playerColour(ColourProbe{}), {1.f, 1.f, 1.f}) &&
                    colourNear(playerColour(ColourProbe{&vr_player_lightness, 0.f}), {0.f, 0.f, 0.f}) &&
                    colourNear(playerColour(ColourProbe{&vr_player_lightness, 0.5f}), hsv(200.f, 0.6f, 1.f)),
                "Player Effects Lightness 1: white; its strip black at 0, the colour as made at 0.5");
    set(vr_player_lightness, "0.5");
    set(vr_forcegrab_hue, "30");
    set(vr_forcegrab_saturation, "1.5");
    colourCheck(colourNear(forceGrabColour(ColourProbe{}), hue::color(vr_forcegrab_hue, vr_forcegrab_saturation, 0.75f, 1.f)),
                "Force Grab, its own hue and saturation: the game's colour");
    set(vr_menu_laser_hue, "90");
    colourCheck(colourNear(menuLaserColour(ColourProbe{}), hue::color(vr_menu_laser_hue, 0.5f, 1.f)),
                "Menu Laser: the game's colour");
    colourCheck(colourNear(eliteEyeColour(ColourProbe{&vr_elite_eye_hue, 0.f}), {1.f, 0.03f, 0.03f}) &&
                    colourNear(eliteEyeColour(ColourProbe{&vr_elite_eye_hue, 220.f}), {0.03f, 0.353f, 1.f}),
                "Elite eyes and embers show red at 0 and blue at 220");
    set(vr_ammo_color_low, "1 0.5 0");
    colourCheck(colourNear(ammoLowColour(ColourProbe{}), {1.f, 0.5f, 0.f}),
                "Low Ammo \"1 0.5 0\" (a console RGB): as typed");
    colourCheck(colourNear(ammoLowColour(ColourProbe{&vr_ammo_color_low, 240.f}), {0.f, 0.f, 1.f}),
                "Low Ammo's strip at 240: blue");
    set(vr_humstudio_r, "1");
    set(vr_humstudio_g, "0.5");
    set(vr_humstudio_b, "0.25");
    colourCheck(colourNear(humStudioColour(ColourProbe{}), {1.f, 0.5f, 0.25f}), "Texture Studio RGB: as stored");
    set(vr_skin_tone, "0");
    colourCheck(colourNear(skinColour(ColourProbe{&vr_skin_tone, -1.f}),
                           glm::vec3{0.72f, 0.53f, 0.42f} * glm::vec3{0.22f, 0.15f, 0.12f}),
                "Skin Tone's strip at -1: the darkest");
}

/// The mouse at `frac` along `var`'s strip in its colour's pop-up (colorrow: the row opened and Enter pressed; the
// pop-up's strips are the colour's sliders now), pressed and let go; then `next` checks the value.
void colourMouseAt(cvar_t& var, float frac, float expect, const char* next)
{
    colourTest.var    = &var;
    colourTest.expect = expect;
    colourTest.next   = next;
    colourTest.tries  = 0;
    colourTest.cy     = frac; // (the fraction until the strip is placed)
    closeColourPop();
    if (!openColourRow(&var))
    {
        colourCheck(false, va("%s: its row found", var.name));
    }
    Cbuf_AddText("wait\nvr_mock_key enter\nwait\nvr_menu_colour_test aim\n");
}

} // namespace

void qvr::menu::colourTest_f()
{
    const char* phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    ColourTest& t     = colourTest;
    if (!strcmp(phase, "show"))
    {
        cvar_t* var = Cmd_Argc() > 2 ? Cvar_FindVar(Cmd_Argv(2)) : &vr_glove_hue;
        Cvar_SetValueQuick(&vr_menu_level, LevelDeveloper);
        if (!var || !openColourRow(var))
        {
            Con_Printf("%s: no colour row for %s\n", colourTestName, Cmd_Argc() > 2 ? Cmd_Argv(2) : "?");
        }
        return;
    }
    if (!strcmp(phase, "start"))
    {
        restoreColourTest(); // (a run cut short before)
        t       = ColourTest{};
        t.level = vr_menu_level.value;
        Cvar_SetValueQuick(&vr_menu_level, LevelDeveloper);
        Cbuf_AddText("menu_vr\nwait\nvr_menu_colour_test run\n");
        return;
    }
    const ColourPop& pop = colourPopState();
    if (!strcmp(phase, "run"))
    {
        colourTableChecks();
        // The keys: Glove Colour's pop-up, its Hue at 100, one step right, two left.
        Cvar_SetQuick(&vr_glove_hue, "100");
        colourCheck(openColourRow(&vr_glove_hue), "Glove Colour's row opened");
        Cbuf_AddText("wait\nvr_mock_key enter\nwait\nvr_mock_key rightarrow\nwait\nvr_menu_colour_test right\n");
        return;
    }
    if (!strcmp(phase, "right"))
    {
        colourCheck(pop.open && vr_glove_hue.value == 105.f, va("Glove Hue 100, right: 105 (%s)", vr_glove_hue.string));
        Cbuf_AddText("vr_mock_key leftarrow\nwait\nvr_mock_key leftarrow\nwait\nvr_menu_colour_test left\n");
        return;
    }
    if (!strcmp(phase, "left"))
    {
        colourCheck(vr_glove_hue.value == 95.f, va("then left twice: 95 (%s)", vr_glove_hue.string));
        colourMouseAt(vr_glove_hue, 0.5f, 180.f, "half");
        return;
    }
    if (!strcmp(phase, "aim"))
    {
        int strip = -1;
        for (int i = 0; i < pop.count && pop.open; i++)
        {
            strip = pop.channels[i].cvar == t.var ? i : strip;
        }
        if (strip < 0)
        {
            if (++t.tries > 60)
            {
                colourCheck(false, va("%s's strip shown (timed out)", t.var->name));
                Cbuf_AddText(va("vr_menu_colour_test %s\n", t.next));
                return;
            }
            Cbuf_AddText("wait\nvr_menu_colour_test aim\n");
            return;
        }
        const float x = colourPopStripLeft(pop) + popThumbIn + (popStripW - 2 * popThumbIn) * t.cy;
        const float y = static_cast<float>(colourPopRowY(pop, strip)) + 4.f;
        Cbuf_AddText(
            va("vr_mock_mouse %.2f %.2f\nwait\nvr_mock_mouse press\nwait\nvr_mock_mouse release\nwait\n"
               "vr_menu_colour_test %s\n",
               x,
               y,
               t.next));
        return;
    }
    const auto mouseSet = [&](const char* what)
    {
        colourCheck(za::fabs(t.var->value - t.expect) < 0.001f,
                    va("%s: the mouse set %s to %g (%s)", what, t.var->name, t.expect, t.var->string));
    };
    if (!strcmp(phase, "half"))
    {
        mouseSet("half way along");
        colourMouseAt(vr_glove_hue, 270.f / 360.f, 270.f, "trip");
        return;
    }
    if (!strcmp(phase, "trip"))
    {
        mouseSet("round trip, 270's place");
        Cvar_SetQuick(&vr_glove_lightness, "0.8");
        colourMouseAt(vr_glove_lightness, 0.35f, 0.35f, "light");
        return;
    }
    if (!strcmp(phase, "light"))
    {
        mouseSet("round trip, 0.35's place");
        Cvar_SetQuick(&vr_player_hue, "60");
        Cvar_SetQuick(&vr_player_saturation, "1");
        Cvar_SetQuick(&vr_crosshair_hue, "180");
        colourMouseAt(vr_crosshair_hue, 0.f, -1.f, "player"); // (the leftmost step sets -1: the player's)
        return;
    }
    if (!strcmp(phase, "player"))
    {
        mouseSet("the leftmost step (Player's)");
        colourCheck(colourNear(crosshairColour(ColourProbe{}), hue::color(vr_crosshair_hue, 1.f, 1.f)) &&
                        colourNear(crosshairColour(ColourProbe{}), {1.f, 1.f, 0.f}),
                    "Crosshair Hue Player's: the swatch the player's yellow, as the crosshair's");
        char text[96] = "";
        colourRowText(*colourRowOf(&vr_crosshair_hue), text, sizeof(text));
        colourCheck(!strcmp(text, "Player's"), va("Crosshair Colour's row: \"%s\" (want \"Player's\")", text));
        colourCheck(!strcmp(vr_ammo_color_low.string, "1 0.5 0"), "Low Ammo's \"r g b\" kept as typed while shown");
        colourRowText(*colourRowOf(&vr_ammo_color_low), text, sizeof(text));
        colourCheck(!strcmp(text, "R 1.00, G 0.50, B 0.00"), va("Low Ammo Colour's row: \"%s\" (its \"r g b\")", text));
        closeColourPop();
        restoreColourTest();
        Cbuf_AddText("vr_mock_mouse release\n");
        t.tally.verdict(colourTestName);
        return;
    }
    Con_Printf("vr_menu_colour_test [show <cvar>]: the colour rows (vr_menu_colour.inc)\n");
}
