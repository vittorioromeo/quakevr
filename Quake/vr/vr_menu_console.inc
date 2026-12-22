// vr_menu_console.inc -- Console (the corner's Console button, vr_menuui.cpp): Quake's console in the VR menus, for
// commands typed in the headset. Its text fills the page (the newest lines at the bottom, scrolled with the wheel or Page
// Up and Down), the line being typed under it; typed with the floating keyboard under the panel (vr_vkeyboard.cpp, which
// took the place of the page's own keys: vrkeyboard) or a desktop keyboard. The line is the console's own
// (key_lines[edit_line]: its history, Tab completion and hint, shared with the desktop console), edited through keys.c's
// Key_Console and Char_Console. Included by vr_menu.cpp after vr_menu_search.inc (searchText).

struct ConsolePage
{
    int           scroll{0};       // rows up from the newest
    int           visibleRows{1};  // as last drawn
    int           fit{0};          // the letters a row took as last drawn
    textedit::Box box;             // the line's box as last drawn (the mouse's and the laser's clicks: vr_textedit.hpp)
    int           drawnFrame{-10}; // host_framecount it was last drawn (menu_vr consolepagetest)
    float         drawnLeft{0.f}, drawnRight{0.f}; // its edges then (menu x)
};
ConsolePage consolePage;

struct ConsoleLayout
{
    float left, right;
    float textTop, textBottom; // the console's text
    float boxY;                // the line typed: its middle
    float half, k;             // half the line's box (true pixels); the canvas's row spacing
};

constexpr float consoleTextSize  = 6.f; // the console's letters (menu pixels)
constexpr float consoleRowHeight = 7.f;

// In the VR menu style's content column, its full width, as Search and the Map Library (his note
// vrfiringrange_2026-12-02_17-05-19: it sat at the panel's left, over the shortcut bar); else right of the corner's buttons.
void consoleEdges(float& left, float& right)
{
    if (columnEdges(left, right))
    {
        return;
    }
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float cLeft, ct, cr, cb;
    Draw_GetTransformBounds(&t, &cLeft, &ct, &cr, &cb);
    left  = cLeft + 4.f;
    left  = za::fmax(left, menuui::toolbarRight() + 4.f); // (right of the corner's buttons: the text from the top)
    right = za::fmin(cr - 4.f, left + 460.f);
}

// The page from the top down: the console's text, the line typed at the foot (the keyboard's room before vrkeyboard,
// now the text's).
[[nodiscard]] ConsoleLayout consoleLayout()
{
    const Layout    l = layout();
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    ConsoleLayout c;
    c.k    = za::fmax(1.f, -t.scale[1] * vid.guiheight / (t.scale[0] * vid.guiwidth));
    c.half = 8.5f;
    consoleEdges(c.left, c.right);
    c.boxY       = static_cast<float>(l.bottom) - 2.f - c.half / c.k;
    c.textTop    = static_cast<float>(l.top) + 2.f; // (no title: the page is the console's)
    c.textBottom = c.boxY - (c.half + 4.f) / c.k;
    return c;
}

// A letter typed into the console's line (VR_Menu_Char: the floating keyboard's, a desktop keyboard's).
void typeInConsole(char ch)
{
    if (ch >= 32 && ch < 127)
    {
        Char_Console(ch);
    }
}

// The console's rows, newest first, each line cut to `fit` letters a row (con_text's lines are as wide as the desktop
// console). The newest line left out while empty (the one being printed to). Only as many lines as make `most` rows
// (all of them if they make fewer).
struct ConsoleRow
{
    const char* text;
    int         length;
};

// The Console page's scratch (vr_mem.hpp): the rows as wrapped for the page. Its capacity stays from draw to draw, the
// whole set is given back at every map change.
struct MenuConsoleScratch
{
    za::Vector<ConsoleRow> rows;
    auto                   members()
    {
        return qvr::mem::list(rows);
    }
};
mem::Scratch<MenuConsoleScratch> consoleScratch{"menu console rows"};

void consoleRows(int fit, int most, za::Vector<ConsoleRow>& out)
{
    out.clear();
    if (!con_text || con_linewidth <= 0 || con_totallines <= 0 || fit <= 0)
    {
        return;
    }
    for (int line = con_current; line >= 0 && line > con_current - con_totallines && static_cast<int>(out.size()) < most;
         line--)
    {
        const char* text   = con_text + (line % con_totallines) * con_linewidth;
        int         length = con_linewidth;
        while (length > 0 && (text[length - 1] & 0x7f) == ' ')
        {
            length--;
        }
        if (line == con_current && length == 0)
        {
            continue;
        }
        const int parts = q_max((length + fit - 1) / fit, 1);
        for (int part = parts - 1; part >= 0; part--)
        {
            out.pushBack({text + part * fit, q_min(fit, length - part * fit)});
        }
    }
}

// The page scrolled `scroll` rows up, as far as there are any: the console's rows down to the last it shows there.
za::Vector<ConsoleRow>& consoleScrollTo(int scroll)
{
    za::Vector<ConsoleRow>& rows = consoleScratch.rows;
    consoleRows(consolePage.fit, q_max(scroll, 0) + consolePage.visibleRows, rows);
    consolePage.scroll = CLAMP(0, scroll, q_max(static_cast<int>(rows.size()) - consolePage.visibleRows, 0));
    return rows;
}

void drawConsolePage()
{
    const ConsoleLayout      c = consoleLayout();
    const menupaint::Painter p;
    namespace colors       = menupaint::colors;
    consolePage.drawnFrame = host_framecount;
    consolePage.drawnLeft  = c.left;
    consolePage.drawnRight = c.right;
    // The console's text, on a dark panel: the newest at the bottom.
    const float textHalf = (c.textBottom - c.textTop) * 0.5f;
    p.rounded(c.left, c.right, c.textTop + textHalf, textHalf * c.k, 3.f, colors::boxFill);
    consolePage.fit         = static_cast<int>((c.right - c.left - 6.f) / consoleTextSize);
    consolePage.visibleRows = q_max(static_cast<int>((c.textBottom - c.textTop - 4.f) / consoleRowHeight), 1);
    const za::Vector<ConsoleRow>& rows = consoleScrollTo(consolePage.scroll);
    const int                     note = consolePage.scroll > 0 ? 1 : 0; // (scrolled up: the bottom row says so)
    for (int i = 0; i < consolePage.visibleRows - note; i++)
    {
        const int r = consolePage.scroll + i;
        if (r >= static_cast<int>(rows.size()))
        {
            break;
        }
        const float y = c.textBottom - 2.f - consoleRowHeight * static_cast<float>(i + 1 + note);
        for (int j = 0; j < rows[r].length; j++)
        {
            Draw_CharacterEx(c.left + 3.f + consoleTextSize * static_cast<float>(j),
                             y,
                             consoleTextSize,
                             consoleTextSize,
                             static_cast<unsigned char>(rows[r].text[j]));
        }
    }
    if (consolePage.scroll > 0)
    {
        char more[48];
        q_snprintf(more, sizeof(more), "%d rows newer below", consolePage.scroll);
        searchText(c.right - 5.f * static_cast<float>(strlen(more)) - 4.f,
                   c.textBottom - 2.f - consoleRowHeight + 1.f,
                   5.f,
                   c.right - c.left,
                   more,
                   false);
    }

    // The line typed: "]" and the text, the cursor where it is (the line's end shown if it is long), the completion's
    // hint after it.
    p.rounded(c.left, c.right, c.boxY, c.half, 3.f, colors::boxBorder);
    p.rounded(c.left + 1.f, c.right - 1.f, c.boxY, c.half - 1.f, 2.f, colors::boxFill);
    // (textedit: the selection highlighted, the caret a bar; vr_textedit.hpp)
    const textedit_t te     = Key_LineEdit();
    const int        length = static_cast<int>(strlen(te.text));
    const float      tx     = c.left + 5.f;
    const float      ty     = c.boxY - 4.f;
    textedit::draw(te, consolePage.box, tx, ty, 8.f, c.right - c.left - 2.f);
    const textedit::Box& b     = consolePage.box;
    int                  shown = length - b.first;
    if (key_linepos >= length && key_tabhint[0])
    {
        for (int i = 0; key_tabhint[i] && shown < b.visible; i++, shown++)
        {
            Draw_CharacterEx(tx + 8.f * static_cast<float>(shown), ty, 8.f, 8.f, key_tabhint[i] | 128); // (dim)
        }
    }
}

// The console's text scrolled by `rows` (up: older).
void consoleScroll(int rows)
{
    consoleScrollTo(consolePage.scroll + rows);
}

// The keys: the console's own (Enter runs the line and keeps it in the history, Tab completes, Up and Down walk the
// history, Left and Right move the cursor); the wheel and Page Up and Down scroll the text.
void consoleKey(int key)
{
    switch (key)
    {
        case K_ESCAPE:
        case K_BBUTTON:
        case K_MOUSE2:
        case K_MOUSE4:
            goBack();
            return;
        case K_ENTER:
        case K_KP_ENTER:
            Key_Console(K_ENTER);
            consolePage.scroll = 0; // (to see what it printed)
            return;
        case K_TAB:
        case K_BACKSPACE:
        case K_DEL:
        case K_INS:
        case K_HOME:
        case K_END:
        case K_UPARROW:
        case K_DOWNARROW:
        case K_LEFTARROW:
        case K_RIGHTARROW:
            Key_Console(key);
            return;
        case K_MWHEELUP:
            consoleScroll(2);
            return;
        case K_MWHEELDOWN:
            consoleScroll(-2);
            return;
        case K_PGUP:
            consoleScroll(q_max(consolePage.visibleRows - 2, 1));
            return;
        case K_PGDN:
            consoleScroll(-q_max(consolePage.visibleRows - 2, 1));
            return;
        case K_MOUSE1:
        {
            // A click (the mouse, the laser) on the line: its caret placed, a word or the line selected (textedit).
            textedit_t te = Key_LineEdit();
            if (textedit::mouseDownField(te, consolePage.box, m_mousex, m_mousey))
            {
                Key_LineEditDone(&te, TEXTEDIT_HANDLED);
            }
            return;
        }
        default:
            if (Key_Seat()->down[K_CTRL] && key < 128)
            {
                Key_Console(key); // (Ctrl+A, C, X, V, Z, Y: the line's editor)
            }
            return; // (typing: VR_Menu_Char)
    }
}

// The mouse (the laser) moved: a drag from the line's box selects (textedit).
void consoleMouse(float x)
{
    textedit_t te = Key_LineEdit();
    textedit::mouseMoveField(te, consolePage.box, x);
    Key_LineEditDone(&te, TEXTEDIT_IGNORED);
}

// Console, from any menu (the corner's button): the line as it was left, the newest text.
void openConsolePage()
{
    const int target = pageIndex(pageConsole);
    if (m_state == m_vr && ui().page == target)
    {
        S_LocalSound("misc/menu1.wav");
        return;
    }
    consolePage.scroll = 0;
    openFromAnywhere(target); // (Back: where it was opened from)
}

// menu_vr consolepagetest [check] (vrmenu3; his note vrfiringrange_2026-12-02_17-05-19): the Console page opened from
// the main menu, then (each frame until it is drawn, 100 at most) its text and line checked inside the VR menu style's
// content column, its full width, clear of the shortcut bar. Ends "console_page_test: N passed, M failed".
struct ConsolePageTest
{
    testkit::Tally tally;
    int            waits{0};
    int            opened{0}; // host_framecount it was opened
};
ConsolePageTest consolePageTest; // seat-shared: a console test's state (seat 1's full menu)

void consolePageTestRun(bool check)
{
    ConsolePageTest& t    = consolePageTest;
    const char*      name = "console_page_test";
    if (!check)
    {
        t        = ConsolePageTest{};
        t.opened = host_framecount;
        M_Menu_Main_f();
        openConsolePage();
        Cbuf_InsertText("wait\nmenu_vr consolepagetest check\n");
        return;
    }
    const bool drawn = consolePage.drawnFrame > t.opened && m_state == m_vr && ui().page == pageIndex(pageConsole);
    if (!drawn && ++t.waits < 100)
    {
        Cbuf_InsertText("wait\nmenu_vr consolepagetest check\n");
        return;
    }
    t.tally.check(drawn, name, "the Console page drawn");
    float       x0, x1, y0, y1;
    const bool  column = menuui::contentColumn(x0, x1, y0, y1);
    const float left = consolePage.drawnLeft, right = consolePage.drawnRight;
    Con_Printf("%s: page %.1f .. %.1f, content column %.1f .. %.1f, shortcut bar to %.1f (%s)\n",
               name,
               left,
               right,
               x0,
               x1,
               menuui::toolbarRight(),
               menuui::inHeadset() ? "headset" : "flat");
    if (column)
    {
        t.tally.check(left >= x0 - 0.5f && right <= x1 + 0.5f, name, "inside the content column");
        t.tally.check(right - left >= (x1 - x0) - 10.f, name, "its full width");
        t.tally.check(za::fabs((left + right) * 0.5f - (x0 + x1) * 0.5f) < 1.f, name, "centred on the column");
    }
    t.tally.check(left > menuui::toolbarRight(), name, "clear of the shortcut bar");
    t.tally.verdict(name);
}
