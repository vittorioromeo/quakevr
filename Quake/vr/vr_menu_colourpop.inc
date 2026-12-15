// vr_menu_colourpop.inc -- the colour pop-up (included by vr_menu.cpp after the rows' table; ROUND26.md, "colorpop",
// "colorrow"): Enter / A on a colour's row, or a click (the laser's trigger) on it, or the row picked in Search, opens
// a box over the menu titled with the row's label: the colour large
// with the colour as it was beside it, the colour's settings as larger strips (the row's and the others of its colour:
// Player Effects Hue, Saturation and Lightness together; a hue-only setting alone), their values and the colour's RGB,
// OK and Cancel. The strips set the settings at once (the game shows the colour live, as the rows' strips do); OK
// keeps them, Cancel (Escape, B, the right mouse button) puts back what they were. Up and down pick a strip or the
// buttons, left and right step a strip (as its row: fine steps, the Player's step) or pick a button, Enter / A is OK
// (on Cancel: Cancel); the mouse and the laser set a strip where pressed and dragged, press the buttons; a click
// outside the box does nothing (a laser off the strip by a hair loses no colour). Its state is the menu's
// (MenuInstance::colourPop): each seat's menu and each map panel its own. Leaving the page another way (the menu
// closed) keeps the colour as shown.
//
// Strips rather than a hue ring and a saturation/lightness square: the colours' settings are not all HSL (a hue the
// game shows at its own saturation, an RGB dye, a tint's strength and hue, a skin's darker..lighter, the sights' hue,
// saturation and their front's shift), and a strip is its setting's own range and steps, so the pop-up stores exactly
// what the row stores (the Player's step, an old config's values) and steps evenly with the keys and a pad.

namespace
{

constexpr int popPad       = 6;                                     // the box's margin inside its edge
constexpr int popLabelW    = 84;                                    // the strips' names ("Saturation" and a gap)
constexpr int popStripW    = 128;                                   // a strip's length (a row's is 80)
constexpr int popStripX    = popPad + popLabelW;                    // a strip's left, from the box's
constexpr int popValueX    = popStripX + popStripW + 8;             // its value's text
constexpr int popWidth     = popValueX + 8 * 8 + popPad;            // (8 characters of value: "Player's")
constexpr int popRowH      = 14;                                    // a strip's row
constexpr int popTitleH    = 12;                                    // the title's row
constexpr int popPreviewH  = 28;                                    // the colour's swatches
constexpr int popPreviewW  = 56;                                    // each
constexpr int popStripsTop = popPad + popTitleH + popPreviewH + 12; // the first strip's row (labels between)
constexpr int popButtonW   = 64;
constexpr int popButtonH   = 12;
constexpr int popThumbIn   = 6; // the thumb's middle this far inside a strip's ends (its value's ends there)

[[nodiscard]] ColourPop& colourPopState()
{
    return ui().colourPop;
}

void closeColourPop()
{
    colourPopState().open = false;
    colourPopState().grab = -1;
}

// The pop-up shown here (the menu and page it opened on), or null (closed if they are gone: the colour kept as shown).
[[nodiscard]] ColourPop* colourPopShown()
{
    ColourPop& pop = colourPopState();
    if (!pop.open)
    {
        return nullptr;
    }
    const bool there = pop.setup ? m_state == m_setup : m_state == m_vr && ui().page == pop.page;
    if (!there)
    {
        closeColourPop();
        return nullptr;
    }
    return &pop;
}

// `cvar`'s slider row: on `list` (the page it opened on) if there, else from the rows' table, else the colour's row's
// slider with `cvar` (the Texture Studio's Green and Blue: Red's range and steps); false: none.
[[nodiscard]] bool colourChannelRow(const cvar_t* cvar, const za::Vector<Item>* list, const Item& opener, Item& out)
{
    if (list)
    {
        for (const Item& it : *list)
        {
            if (it.kind == Item::Slider && it.cvar == cvar && it.partOf == 0)
            {
                out = it;
                return true;
            }
        }
    }
    for (int id = 0; id < opt::Count; id++)
    {
        const RowSpec& s = rowSpecs[id];
        if (s.kind == RowSpec::Slider && (s.cvar == cvar || (!s.cvar && s.name && !ZA_STRCMP(s.name, cvar->name))))
        {
            out = row(static_cast<opt::Id>(id));
            return out.cvar == cvar;
        }
    }
    out          = opener;
    out.cvar     = const_cast<cvar_t*>(cvar);
    out.helpText = nullptr;
    return true;
}

// Opens the pop-up on `opener`'s colour (its row's slider; `list` the page's rows, null: Setup's).
void openColourPop(const Item& opener, const za::Vector<Item>* list, int page, bool setup)
{
    const ColourRow* c = colourRowOf(opener.cvar);
    if (!c || opener.kind != Item::Slider)
    {
        return;
    }
    ColourPop& pop = colourPopState();
    pop            = ColourPop{};
    pop.setup      = setup;
    pop.page       = page;
    pop.opener     = opener.cvar;
    pop.title      = opener.label;
    // The colour's settings in the table's order (Hue, Saturation, Lightness; Red, Green, Blue...).
    const ColourRow* group[3];
    const int        n = colourGroup(*c, group);
    for (int g = 0; g < n && pop.count < ColourPop::most; g++)
    {
        const ColourRow& r = *group[g];
        Item             it;
        if (r.cvar == opener.cvar)
        {
            it        = opener;
            pop.focus = pop.count;
        }
        else if (!colourChannelRow(r.cvar, list, opener, it))
        {
            continue;
        }
        pop.before[pop.count]   = za::String{r.cvar->string};
        pop.channels[pop.count] = it;
        pop.count++;
    }
    pop.beforeColour = c->colour(ColourProbe{});
    pop.height       = popStripsTop + pop.count * popRowH + 4 + popButtonH + popPad;

    // In the middle of the menu, kept inside it (a map's menu panel: inside the part it shows, menu::worldView).
    const Layout l       = layout();
    const bool   inWorld = menu::isWorldInstance(currentMenu) && worldViews[currentMenu - menu::worldInstance].set;
    const float* view    = inWorld ? worldViews[currentMenu - menu::worldInstance].box : nullptr;
    // (The menu canvas's edges, not glcanvas's: this runs from a key or a command, glcanvas then the canvas the last
    // frame's 2D pass ended on, gemrev2 2.3.)
    float           menuLeft, menuTop, menuRight, menuBottom;
    drawtransform_t menuCanvas;
    Draw_GetCanvasTransform(CANVAS_MENU, &menuCanvas);
    Draw_GetTransformBounds(&menuCanvas, &menuLeft, &menuTop, &menuRight, &menuBottom);
    const int left   = inWorld ? static_cast<int>(view[0]) + 4 : static_cast<int>(menuLeft) + 4;
    const int right  = inWorld ? static_cast<int>(view[2]) - 4 : static_cast<int>(menuRight) - 4;
    const int top    = inWorld ? static_cast<int>(view[1]) + 4 : l.top + 4;
    const int bottom = inWorld ? static_cast<int>(view[3]) - 4 : l.bottom - 4;
    const int middle = inWorld ? (left + right) / 2 : midPos; // (over the page's rows: their values start there)
    pop.x            = q_max(left, q_min(middle - popWidth / 2, right - popWidth));
    pop.top          = q_max(top, q_min((top + bottom - pop.height) / 2, bottom - pop.height));
    pop.open         = true;
    qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
}

// OK: the settings kept as they are.
void colourPopOk()
{
    const ColourPop& pop = colourPopState();
    for (int i = 0; i < pop.count; i++)
        if (ZA_STRCMP(pop.channels[i].cvar->string, pop.before[i].cStr()))
        {
            noteEdit(pop.opener);
            break;
        }
    closeColourPop();
    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
}

// Cancel: every setting back to its value as the pop-up opened.
void colourPopCancel()
{
    const ColourPop& pop = colourPopState();
    for (int i = 0; i < pop.count; i++)
    {
        if (cvar_t* const var = pop.channels[i].cvar; ZA_STRCMP(var->string, pop.before[i].cStr()))
        {
            Cvar_SetQuick(var, pop.before[i].cStr());
        }
    }
    closeColourPop();
    qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
}

// A strip's value at `frac` along it: as a row's slider sets it there (setSliderAt: its steps, the Player's step).
[[nodiscard]] float colourPopValueAt(const Item& item, float frac)
{
    float v = item.min + CLAMP(0.f, frac, 1.f) * (item.max - item.min);
    v       = za::round(v / sliderStep(item)) * sliderStep(item);
    v       = CLAMP(item.min, v, item.max);
    return item.negativeLabel && v < item.negativeStart - item.step * 0.01f ? -1.f : v;
}

[[nodiscard]] float colourPopStripLeft(const ColourPop& pop)
{
    return static_cast<float>(pop.x + popStripX);
}

// Strip i's row's top (its text's) and middle.
[[nodiscard]] int colourPopRowY(const ColourPop& pop, int i)
{
    return pop.top + popStripsTop + i * popRowH + (popRowH - 8) / 2;
}

[[nodiscard]] float colourPopFrac(float cx, const ColourPop& pop)
{
    return (cx - colourPopStripLeft(pop) - static_cast<float>(popThumbIn)) / static_cast<float>(popStripW - 2 * popThumbIn);
}

// The buttons' row: its middle; OK's and Cancel's left.
[[nodiscard]] float colourPopButtonsY(const ColourPop& pop)
{
    return static_cast<float>(pop.top + popStripsTop + pop.count * popRowH + 4) + popButtonH * 0.5f;
}

[[nodiscard]] float colourPopButtonLeft(const ColourPop& pop, bool cancel)
{
    const float mid = static_cast<float>(pop.x) + popWidth * 0.5f;
    return cancel ? mid + 4.f : mid - 4.f - popButtonW;
}

// What is at (cx, cy): a strip (0..count - 1), OK (count), Cancel (count + 1), -1 the box elsewhere, -2 outside it.
[[nodiscard]] int colourPopHit(const ColourPop& pop, float cx, float cy)
{
    if (cx < pop.x || cx >= pop.x + popWidth || cy < pop.top || cy >= pop.top + pop.height)
    {
        return -2;
    }
    for (int i = 0; i < pop.count; i++)
    {
        const float yc = static_cast<float>(colourPopRowY(pop, i)) + 4.f;
        if (za::fabs(cy - yc) <= popRowH * 0.5f && cx >= colourPopStripLeft(pop) - 4.f &&
            cx <= colourPopStripLeft(pop) + popStripW + 4.f)
        {
            return i;
        }
    }
    const float by = colourPopButtonsY(pop);
    for (int b = 0; b < 2; b++)
    {
        const float bx = colourPopButtonLeft(pop, b == 1);
        if (za::fabs(cy - by) <= popButtonH * 0.5f && cx >= bx && cx < bx + popButtonW)
        {
            return pop.count + b;
        }
    }
    return -1;
}

// Strip i set where the mouse or the laser is along it.
void colourPopSetAt(ColourPop& pop, int i, float cx)
{
    const Item& item = pop.channels[i];
    if (lockedItem(item))
    {
        return; // (the server's rule)
    }
    const float v = colourPopValueAt(item, colourPopFrac(cx, pop));
    if (v != item.cvar->value)
    {
        Cvar_SetValueQuick(item.cvar, v);
        if (ui_mouse_sound.value)
        {
            qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        }
    }
}

void colourPopFocus(ColourPop& pop, int focus)
{
    focus = CLAMP(0, focus, pop.count + 1);
    if (focus != pop.focus)
    {
        pop.focus = focus;
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
    }
}

// A key while the pop-up is open: all of them are its (true).
bool colourPopKey(int key, bool repeat)
{
    ColourPop* const shown = colourPopShown();
    if (!shown)
    {
        return false;
    }
    ColourPop& pop = *shown;
    switch (key)
    {
        case K_ESCAPE:
        case K_BBUTTON:
        case K_MOUSE2:
        case K_MOUSE4:
            colourPopCancel();
            break;
        case K_UPARROW:
            colourPopFocus(pop, pop.focus > pop.count ? pop.count - 1 : pop.focus - 1);
            break;
        case K_DOWNARROW:
            colourPopFocus(pop, pop.focus >= pop.count ? pop.focus : pop.focus + 1);
            break;
        case K_LEFTARROW:
        case K_RIGHTARROW:
            if (pop.focus < pop.count)
            {
                change(pop.channels[pop.focus], key == K_RIGHTARROW ? 1 : -1, repeat);
            }
            else
            {
                colourPopFocus(pop, key == K_RIGHTARROW ? pop.count + 1 : pop.count);
            }
            break;
        case K_MWHEELUP:
        case K_MWHEELDOWN:
            if (pop.focus < pop.count)
            {
                change(pop.channels[pop.focus], key == K_MWHEELUP ? 1 : -1);
            }
            break;
        case K_ENTER:
        case K_KP_ENTER:
        case K_ABUTTON:
            if (pop.focus == pop.count + 1)
            {
                colourPopCancel();
            }
            else
            {
                colourPopOk();
            }
            break;
        case K_MOUSE1:
        {
            const int hit = colourPopHit(pop, m_mousex, m_mousey);
            if (hit >= 0 && hit < pop.count)
            {
                pop.focus = hit;
                pop.grab  = hit;
                colourPopSetAt(pop, hit, m_mousex);
                qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
            }
            else if (hit == pop.count)
            {
                colourPopOk();
            }
            else if (hit == pop.count + 1)
            {
                colourPopCancel();
            }
            break; // (outside the box: nothing)
        }
        default:
            break;
    }
    return true;
}

// The mouse or the laser while the pop-up is open: a strip held follows it; else what is under it is selected.
bool colourPopMousemove(float cx, float cy)
{
    ColourPop* const shown = colourPopShown();
    if (!shown)
    {
        return false;
    }
    ColourPop& pop = *shown;
    if (pop.grab >= 0)
    {
        if (Key_Seat()->down[K_MOUSE1])
        {
            colourPopSetAt(pop, pop.grab, cx);
            return true;
        }
        pop.grab = -1;
    }
    const int hit = colourPopHit(pop, cx, cy);
    if (hit >= 0 && hit != pop.focus)
    {
        pop.focus = hit;
        if (ui_mouse_sound.value)
        {
            qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        }
    }
    return true;
}

// A strip's name: its setting's in the colours' table (Hue, Saturation, Lightness, Tint, Front Shift, Tone, Red...).
[[nodiscard]] const char* colourPopName(const Item& item)
{
    const ColourRow* r = colourRowOf(item.cvar);
    return r ? r->name : (item.label ? item.label : "");
}

void drawColourPop()
{
    const ColourPop* const shown = colourPopShown();
    if (!shown)
    {
        return;
    }
    const ColourPop&              pop = *shown;
    const qvr::menupaint::Painter p;
    const bool                    styled = menuui::active() && glcanvas.type == CANVAS_MENU;
    const auto                    rgba   = [](const glm::vec3& v) { return glm::vec4{v, 1.f}; };
    const float                   x0     = static_cast<float>(pop.x);
    const float                   x1     = x0 + popWidth;
    const float                   y0     = static_cast<float>(pop.top);
    const float                   y1     = y0 + static_cast<float>(pop.height);
    const ColourRow*              c      = colourRowOf(pop.opener);
    if (!c)
    {
        return;
    }

    // The page under it darkened; the box.
    p.rect(glcanvas.left,
           glcanvas.right,
           (glcanvas.top + glcanvas.bottom) * 0.5f,
           za::fabs(glcanvas.bottom - glcanvas.top) * 0.5f * p.k,
           glm::vec4{0.f, 0.f, 0.f, 0.45f});
    if (styled)
    {
        p.rounded(x0 - 1.f, x1 + 1.f, (y0 + y1) * 0.5f, ((y1 - y0) * 0.5f + 1.f) * p.k, 4.f, mpc::boxBorder);
        p.rounded(x0, x1, (y0 + y1) * 0.5f, (y1 - y0) * 0.5f * p.k, 3.f, glm::vec4{0.07f, 0.055f, 0.04f, 1.f});
    }
    else
    {
        M_DrawTextBox(pop.x - 8, pop.top - 8, popWidth / 8, (pop.height + 7) / 8); // (its inside the box's)
    }

    M_PrintWhite(pop.x + popPad, pop.top + popPad, pop.title ? pop.title : "Colour"); // (the colour's row's label)

    // The colour large: as it was, and now; their names under them; the colour's RGB beside them.
    const glm::vec3 now = c->colour(ColourProbe{});
    const float     py  = y0 + popPad + popTitleH + popPreviewH * 0.5f;
    const float     bx  = x0 + popPad;
    const float     nx  = bx + popPreviewW + 4.f;
    p.rounded(bx - 1.f,
              nx + popPreviewW + 1.f,
              py,
              (popPreviewH * 0.5f + 1.f) * p.k,
              2.f,
              styled ? mpc::boxBorder : glm::vec4{0.35f, 0.35f, 0.35f, 1.f});
    const qboolean recolor = Draw_SetMenuRecolor(false); // (the colours as they are: never Blood Red Menus')
    p.rect(bx, bx + popPreviewW, py, popPreviewH * 0.5f * p.k, rgba(pop.beforeColour));
    p.rect(nx, nx + popPreviewW, py, popPreviewH * 0.5f * p.k, rgba(now));
    Draw_SetMenuRecolor(recolor);
    const int labelY = pop.top + popPad + popTitleH + popPreviewH + 2;
    M_Print(static_cast<int>(bx), labelY, "Before");
    M_Print(static_cast<int>(nx), labelY, "Now");
    const int r = static_cast<int>(now.r * 255.f + 0.5f), g = static_cast<int>(now.g * 255.f + 0.5f),
              b  = static_cast<int>(now.b * 255.f + 0.5f);
    const int tx = static_cast<int>(nx + popPreviewW) + 10;
    M_Print(tx, pop.top + popPad + popTitleH + 2, va("R %d G %d B %d", r, g, b));
    M_Print(tx, pop.top + popPad + popTitleH + 14, va("#%02X%02X%02X", r, g, b));

    // The strips: each the colours its steps give (the others' settings as they are now), its thumb the colour picked.
    const float sx = colourPopStripLeft(pop);
    for (int i = 0; i < pop.count; i++)
    {
        const Item&      item = pop.channels[i];
        const ColourRow* rc   = colourRowOf(item.cvar);
        const int        y    = colourPopRowY(pop, i);
        const float      yc   = static_cast<float>(y) + 4.f;
        if (i == pop.focus)
        {
            menuui::drawListHighlight(x0 + 3.f, x1 - 3.f, y);
        }
        M_Print(pop.x + popPad + 2, y, colourPopName(item));
        p.rounded(sx - 2.f, sx + popStripW + 2.f, yc, 6.f, 2.f, styled ? mpc::track : glm::vec4{0.2f, 0.2f, 0.2f, 1.f});
        Draw_SetMenuRecolor(false);
        for (float cx = sx; cx < sx + popStripW; cx += 1.f)
        {
            const float v = colourPopValueAt(item, colourPopFrac(cx + 0.5f, pop));
            p.rect(cx, cx + 1.f, yc, 4.5f, rgba((rc ? rc : c)->stripColour()(ColourProbe{item.cvar, v})));
        }
        Draw_SetMenuRecolor(recolor);
        const float value = item.cvar->value;
        const float range = CLAMP(0.f, (value - item.min) / za::fmax(item.max - item.min, 1e-6f), 1.f);
        const float thumb = sx + popThumbIn + (popStripW - 2 * popThumbIn) * range;
        p.disc(thumb, yc, 6.f, glm::vec4{0.06f, 0.05f, 0.04f, 1.f});
        p.disc(thumb, yc, 5.f, i == pop.grab || i == pop.focus ? mpc::thumb : mpc::thumbRing);
        Draw_SetMenuRecolor(false);
        p.disc(thumb, yc, 3.5f, rgba((rc ? rc : c)->stripColour()(ColourProbe{item.cvar, value})));
        Draw_SetMenuRecolor(recolor);
        char text[32];
        if (item.negativeLabel && value < 0.f)
        {
            q_strlcpy(text, item.negativeLabel, sizeof(text));
        }
        else
        {
            sliderText(item, value, text, sizeof(text));
        }
        M_Print(pop.x + popValueX, y, text);
    }

    // OK and Cancel.
    const float by = colourPopButtonsY(pop);
    for (int bi = 0; bi < 2; bi++)
    {
        const float       left  = colourPopButtonLeft(pop, bi == 1);
        const bool        lit   = pop.focus == pop.count + bi;
        const char* const label = bi == 1 ? "Cancel" : "OK";
        const int         tx2   = static_cast<int>(left + popButtonW * 0.5f) - 4 * static_cast<int>(ZA_STRLEN(label));
        if (styled)
        {
            menuui::paintButton(left, left + popButtonW, by, popButtonH * 0.5f * p.k, lit);
        }
        else if (lit)
        {
            menuui::drawListHighlight(left, left + popButtonW, static_cast<int>(by) - 4);
        }
        if (lit)
        {
            M_PrintWhite(tx2, static_cast<int>(by) - 4, label);
        }
        else
        {
            M_Print(tx2, static_cast<int>(by) - 4, label);
        }
    }
}

} // namespace
