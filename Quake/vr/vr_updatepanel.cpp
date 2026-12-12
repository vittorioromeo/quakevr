// vr_updatepanel.cpp -- the main menu's "Update highlights" panel: see vr_updatepanel.hpp.

#include "vr_updatepanel.hpp"

#include "q_types.h"
#include "cvar_type.h"
#include "keys_seat.h"
#include "q_defs.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vid.h"
#include "screen.h"
#include "draw.h"
#include "q_sound.h"
#include "client.h"
#include "keys.h"
#include "menu.h"
#include "host.h"
#include "vr_api_runtime.h"
#include "vr_cvars.hpp"
#include "vr_menu.hpp"
#include "vr_menupaint.hpp"
#include "vr_menuui.hpp"
#include "vr_scenario.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/String/String.hpp"

#include <glm/vec4.hpp>

extern "C" const char* M_Main_RowLabel(void); // menu_main.c: the main menu's selected row
// menu_main.c: the main menu's rows' right end (menu x, its scrollbar's too) and Continue's card (its right end, its
// top and bottom: menu y; right -1e9 without one), as last drawn: what the panel keeps clear of.
extern "C" void M_Main_PanelRoom(float* rowsRight, float* cardRight, float* cardTop, float* cardBottom);

extern "C" float m_mousex, m_mousey; // menu.c: the menus' mouse (the laser), in menu coordinates

namespace qvr::updatepanel
{
namespace
{

// This version's highlights, top to bottom. `scenario`: quakevr/scenarios/<id>.txt, what TRY IT OUT starts (a card
// whose scene or map is not installed is left out).
struct Card
{
    const char* title;
    const char* text;
    const char* scenario;
};
constexpr Card cards[] = {
    {"Dynamic destruction system", "Completely destroy any level geometry using explosives or drills", "highlight_destruction"},
    {"New telegraphed melee attacks",
     "Enemy melee attacks now have more clear wind-up animations for more consistent parrying",
     "highlight_melee"},
    {"Physical ropes and chains", "Climb them, swing across lava pits, or cut them with a blade", "highlight_ropes"},
};
constexpr int cardCount = static_cast<int>(sizeof(cards) / sizeof(cards[0]));

constexpr const char* buttonText    = "TRY IT OUT";
constexpr char        scenePrefix[] = "highlight_"; // every highlight's scenario's name starts with it

// The panel at its full size (menu pixels, up and down "true" ones: vr_menupaint.hpp); all of it scaled down together
// where there is less room, to minScale at most (smaller: unreadable, left out).
constexpr float panelWidth = 252.f;
constexpr float overColumn = 0.44f; // this much of it over the content column (the mockup's), the rest right of it
constexpr float minScale   = 0.7f;
constexpr float clearance  = 10.f; // from the rows, the card, the status box, the zoom buttons and the logo
constexpr float panelPad   = 8.f;
constexpr float headerSize = 8.f;
constexpr float header     = 28.f; // the title's room over the first card
constexpr float closeSide  = 16.f;
constexpr float cardGap    = 7.f;
constexpr float cardPad    = 7.f;
constexpr float titleSize  = 7.5f;
constexpr float titleGap   = 5.f; // between a card's title, its text and its button
constexpr float textSize   = 7.f;
constexpr float textStep   = 9.f;
constexpr float buttonWide = 86.f;
constexpr float buttonTall = 16.f;

constexpr int closePart = cardCount; // the panel's buttons: a card's (0..), the X
constexpr int noPart    = -1;
constexpr int maxLines  = 5;

struct Box
{
    float x0{0.f}, x1{-1.f}, y0{0.f}, y1{-1.f}; // menu x and y

    [[nodiscard]] bool has(float x, float y) const
    {
        return x >= x0 && x <= x1 && y >= y0 && y <= y1;
    }
    [[nodiscard]] bool meets(const Box& o) const
    {
        return x0 < o.x1 && o.x0 < x1 && y0 < o.y1 && o.y0 < y1;
    }
};

struct Lines
{
    int count{0};
    int from[maxLines]{};
    int length[maxLines]{};
};

struct Layout
{
    const char* leftOut{"no main menu drawn yet"}; // why it was not drawn (nullptr: drawn)
    float       scale{1.f};
    Box         panel;
    Box         card[cardCount]; // a card left out: an empty box
    Box         button[closePart + 1];
    Lines       lines[cardCount];
};

struct State
{
    bool   closed{false}; // its X pressed: till the game starts again
    int    frame{-10};    // when the main menu last drew it, or left it out (host_framecount)
    int    focus{noPart}; // the keys' button
    int    pending{0};    // the card the question is about (M_Confirm's action takes no argument)
    bool   installed[cardCount]{};
    Layout layout;
};
State state; // seat-shared: the one main menu's (no panel with several seats' menus)

// `text` wrapped at spaces to `columns` characters a line.
[[nodiscard]] Lines wrap(const char* text, int columns)
{
    Lines     out;
    const int size = static_cast<int>(ZA_STRLEN(text));
    int       from = 0;
    while (from < size && out.count < maxLines)
    {
        int length = size - from;
        if (length > columns)
        {
            length = columns;
            while (length > 1 && text[from + length] != ' ')
            {
                length--;
            }
        }
        out.from[out.count]     = from;
        out.length[out.count++] = length;
        from += length;
        while (text[from] == ' ')
        {
            from++;
        }
    }
    return out;
}

[[nodiscard]] float cardHeight(const Lines& lines)
{
    return cardPad + titleSize + titleGap + textStep * static_cast<float>(lines.count) - (textStep - textSize) +
           titleGap + buttonTall + cardPad;
}

// Whether the panel stands over the menu now (drawn this frame or the last).
[[nodiscard]] bool shown()
{
    return !state.layout.leftOut && key_dest == key_menu && m_state == m_main && host_framecount - state.frame <= 2;
}

[[nodiscard]] Layout makeLayout()
{
    Layout out;
    if (state.closed)
    {
        out.leftOut = "closed";
        return out;
    }
    if (!menuui::active() || menu::currentInstance() != 0)
    {
        out.leftOut = "not the first menu panel";
        return out;
    }
    if (VR_SeatMenusOn() || CL_SeatIndex() != 0)
    {
        out.leftOut = "several seats' menus";
        return out;
    }

    const int columns = static_cast<int>((panelWidth - 2.f * (panelPad + cardPad)) / textSize);
    float     tall    = header - cardGap + panelPad;
    for (int i = 0; i < cardCount; i++)
    {
        if (state.installed[i])
        {
            out.lines[i] = wrap(cards[i].text, columns);
            tall += cardGap + cardHeight(out.lines[i]);
        }
    }
    if (tall < header + panelPad)
    {
        out.leftOut = "no highlight's scene installed";
        return out;
    }

    // The room: right of the rows, left of the logo, under the status box, over the zoom buttons.
    const menupaint::Painter p;
    float                    left = glcanvas.left, right = glcanvas.right - 4.f;
    float                    top = glcanvas.top + 4.f / p.k, bottom = glcanvas.bottom - 4.f / p.k;
    float                    column = right;
    if (float x0, x1, y0, y1; menuui::contentColumn(x0, x1, y0, y1))
    {
        column = x1;
    }
    if (float x0, x1, y0, y1; menuui::bannerColumnRect(x0, x1, y0, y1) && menuui::bannerColumnShown())
    {
        right = x0 - clearance;
    }
    bottom = za::fmin(bottom, menuui::zoomButtonsTop() - clearance / p.k);
    float rows, cardRight, cardTop, cardBottom;
    M_Main_PanelRoom(&rows, &cardRight, &cardTop, &cardBottom);
    left            = za::fmax(left, rows + clearance);
    top             = za::fmax(top, menuui::statusBottom(right) + clearance / p.k);
    const float mid = (glcanvas.top + glcanvas.bottom) * 0.5f;

    const auto fit = [&](float from, float to, float over, float under)
    { return za::fmin(1.f, za::fmin((to - from) / panelWidth, (under - over) * p.k / tall)); };
    // Continue's card may reach further right than the rows: the panel under it, or over it, or right of it, where it
    // is the largest (the first of those equal).
    float scale = -1.f;
    if (cardRight + clearance <= left)
    {
        scale = fit(left, right, top, bottom);
    }
    else
    {
        const float under   = za::fmax(top, cardBottom + clearance / p.k),
                    over    = za::fmin(bottom, cardTop - clearance / p.k);
        const float beside  = cardRight + clearance;
        const float sUnder  = fit(left, right, under, bottom);
        const float sOver   = fit(left, right, top, over);
        const float sBeside = fit(beside, right, top, bottom);
        scale               = za::fmax(sUnder, za::fmax(sOver, sBeside));
        if (scale == sUnder)
        {
            top = under;
        }
        else if (scale == sBeside)
        {
            left = beside;
        }
        else
        {
            bottom = over;
        }
    }
    if (scale < minScale)
    {
        out.leftOut = "no room for it beside the menu";
        return out;
    }

    out.leftOut      = nullptr;
    out.scale        = scale;
    const float s    = scale;
    const float v    = s / p.k; // (true pixels down, as menu y)
    const float wide = panelWidth * s;
    out.panel.x0     = za::fmax(left, za::fmin(column - wide * overColumn, right - wide));
    out.panel.x1     = out.panel.x0 + wide;
    out.panel.y0     = za::fmax(top, za::fmin(mid - tall * v * 0.5f, bottom - tall * v));
    out.panel.y1     = out.panel.y0 + tall * v;
    Box& close       = out.button[closePart];
    close            = {out.panel.x1 - (closeSide + 4.f) * s, out.panel.x1 - 4.f * s, out.panel.y0 + 4.f * v, 0.f};
    close.y1         = close.y0 + closeSide * v;
    float y          = out.panel.y0 + header * v;
    for (int i = 0; i < cardCount; i++)
    {
        if (!state.installed[i])
        {
            continue;
        }
        Box& c        = out.card[i];
        c             = {out.panel.x0 + panelPad * s, out.panel.x1 - panelPad * s, y, y + cardHeight(out.lines[i]) * v};
        out.button[i] = {c.x1 - (cardPad + buttonWide) * s,
                         c.x1 - cardPad * s,
                         c.y1 - (cardPad + buttonTall) * v,
                         c.y1 - cardPad * v};
        y             = c.y1 + cardGap * v;
    }
    return out;
}

// `length` characters of `text` from x on the line whose middle is ym (menu y), `size` across, in the menus' tan (red
// with them) or white.
void drawText(float x, float ym, float size, const char* text, int length, bool white)
{
    for (int i = 0; i < length; i++, x += size)
    {
        Draw_CharacterEx(x, ym - size * 0.5f, size, size, white ? text[i] : text[i] | 128);
    }
}

void drawBox(const menupaint::Painter& p, const Box& b, float radius, const glm::vec4& edge, const glm::vec4& fill)
{
    const float yc = (b.y0 + b.y1) * 0.5f, half = (b.y1 - b.y0) * 0.5f * p.k;
    p.rounded(b.x0, b.x1, yc, half, radius, edge);
    p.rounded(b.x0 + 1.f, b.x1 - 1.f, yc, half - 1.f, radius - 1.f, fill);
}

// The button under the mouse or the laser, else the keys'.
[[nodiscard]] int partAt(float x, float y)
{
    for (int i = 0; i <= closePart; i++)
    {
        if (state.layout.button[i].has(x, y))
        {
            return i;
        }
    }
    return noPart;
}

// The title: "Update highlights (1.2.0)", the build's version without its prerelease tag.
[[nodiscard]] za::String title()
{
    const char* version = VR_Version();
    int         length  = 0;
    while ((version[length] >= '0' && version[length] <= '9') || version[length] == '.')
    {
        length++;
    }
    return za::String{va("Update highlights (%.*s)", length, version)};
}

// Whether starting a scene would lose something: any game under way (a campaign's, the arena, the tutorial, a game
// joined) but the hub, where Quake VR starts, another highlight's scene, or a demo.
[[nodiscard]] bool gameInProgress()
{
    if (!sv.active)
    {
        return cls.state == ca_connected && !cls.demoplayback;
    }
    if (svs.maxclients > 1)
    {
        return true;
    }
    if (!q_strncasecmp(scenario::current(), scenePrefix, static_cast<int>(sizeof(scenePrefix)) - 1))
    {
        return false; // (a scene a highlight's map starts itself too: the destruction yard's EXTREME)
    }
    return ZA_STRCMP(sv.name, "vrstart") != 0;
}

void startPending()
{
    const Card& c = cards[state.pending];
    Con_Printf("highlights: trying \"%s\" (scene %s)\n", c.title, c.scenario);
    if (scenario::start(c.scenario))
    {
        menuui::backToGame(1); // (the main hand's buzz)
    }
}

void activate(int part)
{
    menuui::uiSound(menuui::UiSound::Select);
    if (part == closePart)
    {
        state.closed = true;
        state.focus  = noPart;
        Con_DPrintf("highlights: closed\n");
        return;
    }
    state.pending = part;
    if (gameInProgress())
    {
        M_Confirm(va("%s:\ntry it out?\n\nThe game in progress ends: you go\nto a test map.", cards[part].title),
                  "Try It",
                  "Cancel",
                  0.f,
                  startPending);
        return;
    }
    startPending();
}

} // namespace

void draw()
{
    if (m_state != m_main || glcanvas.type != CANVAS_MENU)
    {
        return;
    }
    if (host_framecount - state.frame > 2) // (the main menu opened: from the game, another page or a question)
    {
        state.focus = noPart;
        for (int i = 0; i < cardCount; i++)
        {
            state.installed[i] = !state.closed && scenario::available(cards[i].scenario);
        }
    }
    state.frame     = host_framecount;
    state.layout    = makeLayout();
    const Layout& l = state.layout;
    if (l.leftOut)
    {
        state.focus = noPart;
        return;
    }

    namespace colors = menupaint::colors;
    const menupaint::Painter p;
    const float              s = l.scale, v = s / p.k;
    const int                hot = menuui::pointerOn(true) ? partAt(m_mousex, m_mousey) : noPart;
    const auto               lit = [&](int part) { return part == hot || part == state.focus; };
    const glm::vec4 back = glm::vec4{glm::vec3{colors::boxFill}, 1.f}; // (solid: the column's edge is behind it)
    drawBox(p, l.panel, 4.f, colors::fill, back);

    const za::String name = title();
    drawText(l.panel.x0 + (panelPad + 3.f) * s,
             l.panel.y0 + header * 0.5f * v,
             headerSize * s,
             name.cStr(),
             static_cast<int>(name.size()),
             true);
    const Box& close = l.button[closePart];
    menuui::paintButton(close.x0, close.x1, (close.y0 + close.y1) * 0.5f, closeSide * 0.5f * s, lit(closePart));
    drawText((close.x0 + close.x1) * 0.5f - 4.f * s, (close.y0 + close.y1) * 0.5f, 8.f * s, "X", 1, lit(closePart));

    for (int i = 0; i < cardCount; i++)
    {
        const Box& c = l.card[i];
        if (c.x1 <= c.x0)
        {
            continue;
        }
        drawBox(p, c, 3.f, colors::boxBorder, colors::track);
        const float x = c.x0 + cardPad * s;
        float       y = c.y0 + (cardPad + titleSize * 0.5f) * v;
        drawText(x, y, titleSize * s, cards[i].title, static_cast<int>(ZA_STRLEN(cards[i].title)), false);
        y += (titleSize * 0.5f + titleGap + textSize * 0.5f) * v;
        for (int n = 0; n < l.lines[i].count; n++, y += textStep * v)
        {
            drawText(x, y, textSize * s, cards[i].text + l.lines[i].from[n], l.lines[i].length[n], true);
        }
        const Box& b = l.button[i];
        menuui::paintButton(b.x0, b.x1, (b.y0 + b.y1) * 0.5f, buttonTall * 0.5f * s, lit(i));
        const int length = static_cast<int>(ZA_STRLEN(buttonText));
        drawText((b.x0 + b.x1 - textSize * s * static_cast<float>(length)) * 0.5f,
                 (b.y0 + b.y1) * 0.5f,
                 textSize * s,
                 buttonText,
                 length,
                 lit(i));
    }
}

bool at(float x, float y)
{
    return shown() && state.layout.panel.has(x, y);
}

bool buttonAt(float x, float y)
{
    return shown() && partAt(x, y) != noPart;
}

bool press()
{
    if (!at(m_mousex, m_mousey) || !menuui::pointerOn(false))
    {
        state.focus = noPart;
        return false;
    }
    if (const int part = partAt(m_mousex, m_mousey); part != noPart)
    {
        activate(part);
    }
    return true;
}

bool focused()
{
    return state.focus != noPart && shown();
}

void unfocus()
{
    state.focus = noPart;
}

// The keys' order: the X, then the cards' buttons down the panel.
[[nodiscard]] static int partBeside(int part, int dir)
{
    for (int at = (part == closePart ? -1 : part) + dir; at >= -1 && at < cardCount; at += dir)
    {
        if (at == -1)
        {
            return closePart;
        }
        if (state.layout.button[at].x1 > state.layout.button[at].x0)
        {
            return at;
        }
    }
    return part; // (its end)
}

bool key(int key, bool repeat)
{
    if (!focused())
    {
        return false;
    }
    switch (key)
    {
        case K_UPARROW:
        case K_DOWNARROW:
            if (const int next = partBeside(state.focus, key == K_DOWNARROW ? 1 : -1); next != state.focus)
            {
                state.focus = next;
                menuui::uiSound(menuui::UiSound::Move);
            }
            return true;
        case K_RIGHTARROW:
            return true;
        case K_LEFTARROW:
        case K_ESCAPE:
        case K_BBUTTON:
        case K_MOUSE2:
        case K_MOUSE4:
            state.focus = noPart;
            menuui::uiSound(menuui::UiSound::Move);
            return true;
        case K_ENTER:
        case K_KP_ENTER:
        case K_ABUTTON:
            if (!repeat)
            {
                activate(state.focus);
            }
            return true;
        case K_MWHEELUP:
        case K_MWHEELDOWN:
            return false; // (the menu's: its rows scroll)
        default:
            state.focus = noPart; // another key: the menu's again
            return false;
    }
}

bool spot(const char* name, float& x, float& y)
{
    if (q_strncasecmp(name, "highlight", 9) != 0)
    {
        return false;
    }
    const char* which = name + 9;
    const Box&  b     = !q_strcasecmp(which, "x")      ? state.layout.button[closePart]
                        : !q_strcasecmp(which, "text") ? state.layout.panel
                                                       : state.layout.button[CLAMP(0, Q_atoi(which), cardCount - 1)];
    x                 = (b.x0 + b.x1) * 0.5f;
    y                 = (b.y0 + b.y1) * 0.5f;
    if (!q_strcasecmp(which, "text"))
    {
        y = b.y0 + 8.f * state.layout.scale; // (the title's row: none of the buttons)
    }
    if (!shown() || b.x1 <= b.x0)
    {
        Con_Printf("highlights: %s is not shown\n", name);
    }
    return true;
}

void command_f()
{
    const char* what = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "";
    if (!q_strcasecmp(what, "show") || !q_strcasecmp(what, "close"))
    {
        state.closed = !q_strcasecmp(what, "close");
        state.frame  = -10; // (the scenes looked for again)
        Con_Printf("highlights: %s\n", state.closed ? "closed" : "shown on the main menu");
        return;
    }
    const Layout& l = state.layout;
    if (!shown())
    {
        Con_Printf("highlights: not shown (%s)\n", l.leftOut ? l.leftOut : "another page");
        return;
    }
    Con_Printf("highlights: shown, scale %.2f, x %.1f..%.1f, y %.1f..%.1f, focus %d\n",
               l.scale,
               l.panel.x0,
               l.panel.x1,
               l.panel.y0,
               l.panel.y1,
               state.focus);
}

// ---- vr_menu_highlights_test

namespace
{

struct Test
{
    testkit::Tally tally;
    bool           quick{false}; // (the menu's part only: no map started)
    int            waits{0};     // the frames a stage waited
    int            card{0};      // the card tried, the next after it
    char           row[40]{};    // the menu's selected row before the panel was used
    float          hintTime{0.f};
};
Test test; // seat-shared: a console test's, from one console

void check(bool ok, const char* what)
{
    test.tally.check(ok);
    Con_Printf("highlights: %s %s\n", ok ? "PASS" : "FAIL", what);
}

// The commands that press a spot of the panel: the laser and the trigger in the headset, the desktop mouse else.
[[nodiscard]] const char* pressSpot(const char* name)
{
    return menuui::inHeadset()
               ? va("vr_mock_laser %s\nwait\nwait\nwait\nvr_mock_button main trigger 1\nwait\nwait\nwait\n"
                    "vr_mock_button main trigger 0\nwait\nwait\nwait\nvr_mock_laser off\n",
                    name)
               : va("vr_mock_mouse %s\nwait\nvr_mock_mouse %s click\nwait\nwait\nwait\n", name, name);
}

void stage(const char* commands, const char* next)
{
    Cbuf_AddText(commands);
    Cbuf_AddText(va("vr_menu_highlights_test %s\n", next));
}

// The panel as drawn against everything round it.
void checkPlace()
{
    const Layout&   l = state.layout;
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float left, top, right, bottom;
    Draw_GetTransformBounds(&t, &left, &top, &right, &bottom);
    check(l.panel.x0 >= left && l.panel.x1 <= right && l.panel.y0 >= top && l.panel.y1 <= bottom,
          va("on the menu's panel (x %.1f..%.1f of %.1f..%.1f, y %.1f..%.1f of %.1f..%.1f, scale %.2f)",
             l.panel.x0,
             l.panel.x1,
             left,
             right,
             l.panel.y0,
             l.panel.y1,
             top,
             bottom,
             l.scale));
    float rows, cardRight, cardTop, cardBottom;
    M_Main_PanelRoom(&rows, &cardRight, &cardTop, &cardBottom);
    check(l.panel.x0 > rows, va("clear of the rows (%.1f, the longest to %.1f)", l.panel.x0, rows));
    check(!l.panel.meets({0.f, cardRight, cardTop, cardBottom}),
          va("clear of Continue's card (to x %.1f, y %.1f..%.1f)", cardRight, cardTop, cardBottom));
    check(l.panel.y0 >= menuui::statusBottom(l.panel.x1) && l.panel.y1 <= menuui::zoomButtonsTop(),
          va("between the status box and the zoom buttons (%.1f, %.1f)",
             menuui::statusBottom(l.panel.x1),
             menuui::zoomButtonsTop()));
    Box        banner, version;
    const bool beside = menuui::bannerColumnRect(banner.x0, banner.x1, banner.y0, banner.y1);
    check(!menuui::bannerColumnShown() || !l.panel.meets(banner),
          va("clear of the logo (x %.1f..%.1f, %s)", banner.x0, banner.x1, beside ? "at the right edge" : "in the corner"));
    check(!menuui::versionBoxRect(version.x0, version.y0, version.x1, version.y1) || !l.panel.meets(version),
          "clear of the version box");
    bool inside = true;
    for (int i = 0; i < cardCount; i++)
    {
        const Box& c = l.card[i];
        inside = inside &&
                 (c.x1 <= c.x0 || (c.x0 > l.panel.x0 && c.x1 < l.panel.x1 && c.y0 > l.panel.y0 && c.y1 < l.panel.y1 &&
                                   l.lines[i].count > 0 && l.button[i].y0 > c.y0 && l.button[i].y1 < c.y1));
        for (int n = 0; n < l.lines[i].count; n++)
        {
            inside = inside && c.x0 + (cardPad + textSize * static_cast<float>(l.lines[i].length[n])) * l.scale <= c.x1;
        }
        inside = inside &&
                 (c.x1 <= c.x0 ||
                  c.x0 + (cardPad + titleSize * static_cast<float>(ZA_STRLEN(cards[i].title))) * l.scale <= c.x1);
    }
    check(inside, "every card, its title, its lines and its button inside the panel");
}

[[nodiscard]] int cardsShown()
{
    int n = 0;
    for (const Box& c : state.layout.card)
    {
        n += c.x1 > c.x0 ? 1 : 0;
    }
    return n;
}

// From card `from` on, the first shown (cardCount: none).
[[nodiscard]] int nextCard(int from)
{
    while (from < cardCount && !state.installed[from])
    {
        from++;
    }
    return from;
}

void finish()
{
    state.closed = false;
    test.tally.verdict("highlights");
}

// The next card's button: the mouse or the laser, then the keyboard, then a gamepad, in turn.
void tryNext()
{
    test.card = nextCard(test.card);
    if (test.card >= cardCount)
    {
        stage("vr_scenario stop\nwait\n", "ended");
        return;
    }
    stage("menu_main\nwait\nwait\nwait\n", "try");
}

} // namespace

// Shown by itself on the main menu, its place, nothing of the menu's taken (the selected row, a click on the panel);
// left out on other pages; the keyboard, a gamepad, the mouse or the laser; the X, the menu closed and opened again;
// each card's button: its scene starts, at once from the hub or nothing, asked about over a game (Cancel keeps it); the
// settings the scenes changed put back. (A new start of the game shows it again: highlights_test.sh's second run.)
void test_f()
{
    const char* at = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "";
    if (!at[0] || !q_strcasecmp(at, "quick"))
    {
        test          = {};
        test.quick    = at[0] != 0;
        test.hintTime = vr_scenario_hint_time.value;
        stage("disconnect\nwait\nwait\nmenu_main\nwait\nwait\nwait\n", "shown");
        return;
    }
    // config: the config written before any scene and within each (cfgtest_hl_before.cfg, cfgtest_hl_<card>.cfg), then
    // the game quit inside the last: highlights_test.sh compares them all (a scene's settings never reach it).
    if (!q_strcasecmp(at, "config"))
    {
        test = {};
        for (int i = 0; i < cardCount; i++)
        {
            state.installed[i] = scenario::available(cards[i].scenario);
        }
        test.card = nextCard(0);
        stage(va("writeconfig cfgtest_hl_before\nvr_scenario %s\nwait\n", cards[test.card].scenario), "configin");
        return;
    }
    if (!q_strcasecmp(at, "configin"))
    {
        if ((!scenario::active() || ZA_STRCMP(scenario::current(), cards[test.card].scenario) != 0) && ++test.waits < 2000)
        {
            stage("wait\n", "configin");
            return;
        }
        check(scenario::active(), va("%s running, the config written in it", cards[test.card].scenario));
        test.waits      = 0;
        const int here  = test.card;
        test.card       = nextCard(here + 1);
        const bool last = test.card >= cardCount;
        if (last)
        {
            test.tally.verdict("highlights_config");
            Cbuf_AddText(va("writeconfig cfgtest_hl_%d\nquit\n", here)); // (quit inside the scene)
            return;
        }
        stage(va("writeconfig cfgtest_hl_%d\nvr_scenario %s\nwait\n", here, cards[test.card].scenario), "configin");
        return;
    }
    // yard: from the hub, the first card (the destruction yard's: vr_geomod 0 before) pressed: the setting on while the
    // hub still runs, the yard loaded in that same frame, so never switched on in play (a long frame on a Quest).
    // yardquit: the game quit where it is.
    if (!q_strcasecmp(at, "yard"))
    {
        test = {};
        check(shown() && state.installed[0] && vr_geomod.value == 0.f, "the yard's card shown, vr_geomod 0");
        test.waits = host_framecount;
        Cbuf_InsertText("vr_menu_highlights_test yardloaded\n"); // (after the scene's `map`, which goes before it)
        state.focus = 0;
        Key_Event(K_ENTER, true);
        Key_Event(K_ENTER, false);
        check(vr_geomod.value == 1.f && !ZA_STRCMP(sv.name, "vrstart"), "vr_geomod 1 before the yard loads");
        return;
    }
    if (!q_strcasecmp(at, "yardloaded"))
    {
        check(vr_geomod.value == 1.f && !ZA_STRCMP(sv.name, "vrdestruct") && host_framecount == test.waits,
              va("the yard loaded with it on, %d frames later", host_framecount - test.waits));
        test.tally.verdict("highlights_yard");
        return;
    }
    if (!q_strcasecmp(at, "yardquit"))
    {
        Con_Printf("highlights: quitting in %s, scene %s, vr_geomod %g\n", sv.name, scenario::current(), vr_geomod.value);
        Cbuf_AddText("quit\n");
        return;
    }
    if (!q_strcasecmp(at, "shown"))
    {
        if (!shown() && ++test.waits < 120)
        {
            stage("wait\n", "shown"); // (a flat screen's first menu frames come later)
            return;
        }
        check(shown(), va("shown on the main menu by itself (%s)", state.layout.leftOut ? state.layout.leftOut : "drawn"));
        Con_Printf("highlights: title \"%s\", %d of %d cards\n", title().cStr(), cardsShown(), cardCount);
        for (int i = 0; i < cardCount; i++)
        {
            Con_Printf("highlights: card %d \"%s\" scene %s: %s\n",
                       i,
                       cards[i].title,
                       cards[i].scenario,
                       state.installed[i] ? "installed" : "not installed, left out");
        }
        if (!shown())
        {
            finish();
            return;
        }
        check(!focused(), "the menu keeps the keys' selection when it opens");
        checkPlace();
        q_strlcpy(test.row, M_Main_RowLabel(), sizeof(test.row));
        stage(pressSpot("highlighttext"), "text");
        return;
    }
    if (!q_strcasecmp(at, "text"))
    {
        check(shown() && m_state == m_main && !ZA_STRCMP(test.row, M_Main_RowLabel()),
              va("a click on the panel beside its buttons does nothing (row \"%s\", was \"%s\")", M_Main_RowLabel(), test.row));
        Key_Event(K_RIGHTARROW, true);
        Key_Event(K_RIGHTARROW, false);
        const int first = state.focus;
        check(focused() && first != closePart, va("Right from a row: a card's button selected (%d)", first));
        Key_Event(K_LEFTARROW, true);
        Key_Event(K_LEFTARROW, false);
        check(!focused() && !ZA_STRCMP(test.row, M_Main_RowLabel()), "Left: back to the same row");
        Key_Event(K_RIGHTARROW, true);
        Key_Event(K_RIGHTARROW, false);
        for (int i = 0; i < cardCount + 1; i++)
        {
            Key_Event(K_DOWNARROW, true);
            Key_Event(K_DOWNARROW, false);
        }
        const int last = state.focus;
        for (int i = 0; i < cardCount + 1; i++)
        {
            Key_Event(K_UPARROW, true);
            Key_Event(K_UPARROW, false);
        }
        check(last != closePart && nextCard(last + 1) == cardCount && state.focus == closePart,
              va("Down to the last card (%d), up to the X", last));
        Key_Event(K_BBUTTON, true);
        Key_Event(K_BBUTTON, false);
        check(!focused() && m_state == m_main && key_dest == key_menu, "B gives the selection back, the menu stays");
        stage("menu_options\nwait\nwait\nwait\n", "options");
        return;
    }
    if (!q_strcasecmp(at, "options") || !q_strcasecmp(at, "loads") || !q_strcasecmp(at, "maps"))
    {
        check(m_state != m_main && !shown(), va("not on another page (menu %d)", m_state));
        stage(!q_strcasecmp(at, "options") ? "menu_load\nwait\nwait\nwait\n"
              : !q_strcasecmp(at, "loads") ? "menu_maps\nwait\nwait\nwait\n"
                                           : "menu_main\nwait\nwait\nwait\n",
              !q_strcasecmp(at, "options") ? "loads"
              : !q_strcasecmp(at, "loads") ? "maps"
                                           : "back");
        return;
    }
    if (!q_strcasecmp(at, "back"))
    {
        check(shown(), "there again back on the main menu");
        stage(pressSpot("highlightx"), "closed");
        return;
    }
    if (!q_strcasecmp(at, "closed"))
    {
        check(!shown() && m_state == m_main && key_dest == key_menu, "the X closes it, the main menu stays");
        Key_Event(K_RIGHTARROW, true);
        Key_Event(K_RIGHTARROW, false);
        check(!focused(), "closed: Right selects nothing of it");
        stage("togglemenu\nwait\nwait\nwait\nmenu_main\nwait\nwait\nwait\n", "reopened");
        return;
    }
    if (!q_strcasecmp(at, "reopened"))
    {
        check(!shown() && m_state == m_main, "the menu closed and opened again: still closed");
        stage("vr_update_highlights show\nwait\nwait\nwait\n", "padclose");
        return;
    }
    if (!q_strcasecmp(at, "padclose"))
    {
        check(shown(), "shown again by vr_update_highlights show");
        Key_Event(K_RIGHTARROW, true);
        Key_Event(K_RIGHTARROW, false);
        for (int i = 0; i < cardCount; i++)
        {
            Key_Event(K_UPARROW, true);
            Key_Event(K_UPARROW, false);
        }
        Key_Event(K_ABUTTON, true);
        Key_Event(K_ABUTTON, false);
        check(state.closed && m_state == m_main, "a gamepad closes it: Right, up to the X, A");
        state.closed = false;
        if (test.quick)
        {
            finish();
            return;
        }
        tryNext();
        return;
    }
    if (!q_strcasecmp(at, "try"))
    {
        check(shown(), va("card %d: the panel shown to press it", test.card));
        const int way = test.card % 3;
        test.waits    = 0;
        if (way == 0)
        {
            stage(pressSpot(va("highlight%d", test.card)), "pressed");
            return;
        }
        state.focus   = test.card;
        const int key = way == 1 ? K_ENTER : K_ABUTTON;
        Key_Event(key, true);
        Key_Event(key, false);
        stage("wait\n", "pressed");
        return;
    }
    if (!q_strcasecmp(at, "pressed"))
    {
        // (The first from no game, the next ones from another highlight's scene: at once, nothing lost.)
        check(m_state != m_confirm, va("card %d: no question, nothing would be lost", test.card));
        stage("wait\n", "running");
        return;
    }
    if (!q_strcasecmp(at, "running"))
    {
        const char* scene = cards[test.card].scenario;
        if ((!scenario::active() || ZA_STRCMP(scenario::current(), scene) != 0) && ++test.waits < 2000)
        {
            stage("wait\n", "running");
            return;
        }
        check(scenario::active() && !ZA_STRCMP(scenario::current(), scene) && key_dest == key_game,
              va("card %d: TRY IT OUT starts %s (in %s, the menu closed)", test.card, scene, sv.name));
        test.card++;
        tryNext();
        return;
    }
    if (!q_strcasecmp(at, "ended"))
    {
        check(za::fabs(vr_scenario_hint_time.value - test.hintTime) < 0.001f, "the scenes' settings put back");
        // A game under way (the last scene's map, its scene ended): asked first; Cancel keeps it, Try It goes.
        stage("menu_main\nwait\nwait\nwait\n", "ask");
        return;
    }
    if (!q_strcasecmp(at, "ask") || !q_strcasecmp(at, "kept"))
    {
        const bool again = !q_strcasecmp(at, "kept");
        test.card        = nextCard(0);
        if (again)
        {
            check(m_state == m_main && sv.active && !*scenario::current(), "Cancel: the game goes on, the main menu back");
        }
        state.focus = test.card;
        Key_Event(K_ENTER, true);
        Key_Event(K_ENTER, false);
        check(m_state == m_confirm, "over a game in progress: asked first");
        test.waits = 0;
        // (The answers by Key_Event: vr_mock_key moves the queued text's end to its front, wrong after a scene's start.)
        stage("wait\n", again ? "yes" : "no");
        return;
    }
    if (!q_strcasecmp(at, "no") || !q_strcasecmp(at, "yes"))
    {
        const bool yes = !q_strcasecmp(at, "yes");
        const int  key = yes ? K_ENTER : K_ESCAPE;
        Key_Event(key, true);
        Key_Event(key, false);
        stage("wait\nwait\nwait\n", yes ? "agreed" : "kept");
        return;
    }
    if (!q_strcasecmp(at, "agreed"))
    {
        if (!scenario::active() && ++test.waits < 2000)
        {
            stage("wait\n", "agreed");
            return;
        }
        check(scenario::active() && !ZA_STRCMP(scenario::current(), cards[test.card].scenario), "Try It: the scene starts");
        finish();
        return;
    }
    Con_Printf(
        "vr_menu_highlights_test [quick | config | yard | yardquit]: the main menu's Update highlights panel (a verdict line)\n");
}

} // namespace qvr::updatepanel

// menu_main.c: Right on a row of the main menu with nothing to open: the panel's card beside it (its middle: menu y).
extern "C" int VR_UpdatePanelFocus(float y)
{
    using namespace qvr::updatepanel;
    if (!shown())
    {
        return 0;
    }
    float nearest = 1e9f;
    for (int i = 0; i < cardCount; i++)
    {
        const Box&  c    = state.layout.card[i];
        const float away = za::fabs((c.y0 + c.y1) * 0.5f - y);
        if (c.x1 > c.x0 && away < nearest)
        {
            nearest     = away;
            state.focus = i;
        }
    }
    qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
    return 1;
}
