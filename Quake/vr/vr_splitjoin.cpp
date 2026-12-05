// vr_splitjoin.cpp -- splitscreen phase 10 (docs/vr-port/SPLITSCREEN.md section 20): Multiplayer > Splitscreen, the
// join screen (flatscreen; with a headset the Multiplayer menu is as it was).
//
// Seat 1 is the keyboard and mouse (his answer). While the screen is up it reads every controller itself (in_sdl.c's
// IN_PadsToJoinScreen: no pad's keys reach a menu or a seat): a controller's A or Start joins it as the next free seat
// (2-4), its B leaves, and once joined its Start starts the game (or, a local multiplayer game running, goes back to
// it: the drop-in). Any controller's d-pad or left stick moves through the rows; an unjoined controller's B backs out.
// The keyboard and mouse drive the rows as any menu's: the game (coop or deathmatch), the map, the skill, the layout
// (scr_splitlayout) beside a picture of the tiles the seats will have, Start Game. A seat joins with no game running:
// it is in play and connects to the next local game (vr_seatplay.cpp's CL_SeatFrame), the one Start Game begins
// (maxplayers 4: room for another controller to drop in later).
//
// vr_split_join_test <seats 2-4> <coop|dm>: pads join, leave and join again on the screen, the screen's keys, Start on
// a joined pad starts the game; every seat signs on in its own slot driven by its own pad; then a seat leaves and joins
// again from the screen over the running game. Verdict "split_join_test: N passed, M failed".
#include "q_types.h"
#include "vid_rect.h"
#include "keys_seat.h"
#include "vr_seat.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_flatholster.hpp"
#include "vr_vkeyboard.hpp"
#include "vr_api_phys.h"
#include "cvars/vr_cvars_flat.hpp"
#include "vr_flatplay.hpp"
#include "vr_menuui.hpp"
#include "vr_menupaint.hpp"
#include "vr_api_client.h"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"

#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "net.h"
#include "cmd.h"
#include "server.h"
#include "console.h"
#include "screen.h"
#include "draw.h"
#include "q_sound.h"
#include "client.h"
#include "keys.h"
#include "input.h"
#include "menu.h"
#include "host.h"
#include "vr_api_host.h"
#include "vr_testkit.hpp"
#include "vr_scenario.hpp"
#include "pr_comp.h"
#include "progs.h"
#include "vr_progs.hpp"

#include "SDL_gamecontroller.h"

namespace qvr::seat
{

namespace
{

enum Row
{
    RowMode,
    RowMap,
    RowSkill,
    RowLayout,
    RowStart,
    RowBack, // (a local multiplayer game running: back to it)
};

// The buttons the screen reads from each pad (its d-pad and left stick as arrows).
enum PadKey
{
    PadA,
    PadB,
    PadStart,
    PadUp,
    PadDown,
    PadLeft,
    PadRight,
    PadY, // split11: the controller layout shown (or the rows again)
    PadX, // menufix1205: in the map list, the on-screen keyboard for its filter (as the other filter panels' X)
    PadKeys
};

// seat-shared: the join screen (one screen: seat 1's menu) and its pads' last presses
struct JoinScreen
{
    int   cursor              = RowMode;
    bool  dm                  = false;
    char  map[MAX_QPATH]      = {}; // splitmenu3: the map chosen ("": the mode's first of the game's own levels)
    int   skill               = 1;
    bool  padHeld[4][PadKeys] = {};
    bool  showButtons = false; // split11: the controller layout in the rows' place (a pad's Y, the keyboard's Tab)
    bool  picking     = false; // splitmenu3: its Map's picker (Play Custom Map's list) open: every pad drives it
    float mouseX = -1.f, mouseY = -1.f; // the mouse as last moved (menu units)
} screen;

[[nodiscard]] bool localMpGame()
{
    return sv.active && svs.maxclients > 1 && !cls.demoplayback;
}

[[nodiscard]] int rows()
{
    return localMpGame() ? RowBack + 1 : RowStart + 1;
}

// ---- the screen's places (splitmenu3, his item 9 of 2026-12-05 evening) ----------------------------------------------
// Laid out for the canvas each frame, as the settings pages are: a Players section (the seats' cards, the picture of
// their tiles in a column of its own right of them, never over their text), a Game section (its rows: the game and the
// skill as choices side by side, the map as a field that opens the map list, the layouts as pictures), the buttons, the
// keys' hints at the foot. Compact where the canvas is short (the classic look's 200 rows): the hints fewer last.

struct SplitBox
{
    float x0 = 0.f, y0 = 0.f, x1 = 0.f, y1 = 0.f;

    [[nodiscard]] bool has(const float x, const float y) const
    {
        return x >= x0 && x < x1 && y >= y0 && y < y1;
    }
    [[nodiscard]] bool meets(const SplitBox& o) const
    {
        return x0 < o.x1 && o.x0 < x1 && y0 < o.y1 && o.y0 < y1;
    }
};

constexpr int   splitChoicesMax = 5;
constexpr float splitLabelRight = 88.f; // the rows' labels end here (right-aligned, as the settings pages')
constexpr float splitValueX0 = 96.f, splitValueX1 = 304.f;
constexpr float splitCardX0 = 16.f, splitCardX1 = 212.f;        // the seats' cards
constexpr float splitPictureX0 = 220.f, splitPictureX1 = 304.f; // the picture's column

struct SplitLayout
{
    float    top = 0.f, bottom = 200.f;
    bool     compact  = false;
    int      hdr      = 8; // the section headers' letters
    int      playersY = 0; // a header's top
    int      gameY    = 0;
    SplitBox card[maxSeats];
    SplitBox picture; // the tiles' frame (its label under it)
    int      pictureLabelY = 0;
    SplitBox row[RowBack + 1]; // each row's band (label to value); Start's and Back's: their buttons
    SplitBox choice[RowBack + 1][splitChoicesMax];
    int      choices[RowBack + 1] = {};
    int      footY = 0, footLines = 0, footStep = 9;
};
SplitLayout splitLay; // seat-shared: as last laid out (drawn, or the test's check)

constexpr const char* layoutNames[5]    = {"Auto", "Side by side", "Stacked", "One wide on top", "Grid"};
constexpr const char* skillNames[4]     = {"Easy", "Normal", "Hard", "Nightmare"};
constexpr const char* splitModeNames[2] = {"Cooperative", "Deathmatch"};

// Choices side by side from splitValueX0, each as wide as its name (and pad) over the room they have.
void splitLayChoices(const int r, const char* const* names, const int n, const float y0, const float y1)
{
    float chars = 0.f;
    for (int i = 0; i < n; i++)
    {
        chars += static_cast<float>(ZA_STRLEN(names[i]));
    }
    constexpr float gap = 4.f;
    const float pad = (splitValueX1 - splitValueX0 - gap * static_cast<float>(n - 1) - chars * 8.f) / static_cast<float>(n);
    float x             = splitValueX0;
    splitLay.choices[r] = n;
    for (int i = 0; i < n; i++)
    {
        const float w         = static_cast<float>(ZA_STRLEN(names[i])) * 8.f + pad;
        splitLay.choice[r][i] = SplitBox{x, y0, x + w, y1};
        x += w + gap;
    }
}

void splitLayOutOnce(const bool compact)
{
    splitLay.compact   = compact;
    splitLay.hdr       = VR_MenuSectionHeaderSize();
    const int seatStep = compact ? 12 : 16;
    const int rowStep  = compact ? 13 : 17;
    const int picH     = compact ? 16 : 22;
    float     y        = splitLay.top + 2.f;
    splitLay.playersY  = static_cast<int>(y);
    y += static_cast<float>(splitLay.hdr + (compact ? 3 : 6));
    for (int s = 0; s < maxSeats; s++)
    {
        const float cy   = y + static_cast<float>(s * seatStep);
        splitLay.card[s] = SplitBox{splitCardX0, cy, splitCardX1, cy + static_cast<float>(seatStep - 2)};
    }
    // the picture: as the window is shaped, in its column above its label, no taller than the cards
    {
        vrect_t win;
        SCR_SeatWindow(&win);
        const float aspect = static_cast<float>(win.height) / static_cast<float>(q_max(1, win.width));
        const float maxH   = static_cast<float>(maxSeats * seatStep - 2 - 10);
        float       w      = splitPictureX1 - splitPictureX0;
        float       h      = za::fmax(16.f, w * aspect);
        if (h > maxH)
        {
            h = maxH;
            w = za::fmin(w, h / za::fmax(aspect, 0.01f));
        }
        const float x0         = (splitPictureX0 + splitPictureX1 - w) * 0.5f;
        splitLay.picture       = SplitBox{x0, y, x0 + w, y + h};
        splitLay.pictureLabelY = static_cast<int>(y + h + 2.f);
    }
    y += static_cast<float>(maxSeats * seatStep + (compact ? 2 : 6));
    splitLay.gameY = static_cast<int>(y);
    y += static_cast<float>(splitLay.hdr + (compact ? 3 : 6));
    const float boxH = static_cast<float>(rowStep - 3);
    for (int r = RowMode; r <= RowLayout; r++)
    {
        const float h       = r == RowLayout ? static_cast<float>(picH + 9) : boxH;
        splitLay.row[r]     = SplitBox{16.f, y, splitValueX1 + 4.f, y + h};
        splitLay.choices[r] = 0;
        if (r == RowMode)
        {
            splitLayChoices(r, splitModeNames, 2, y, y + boxH);
        }
        else if (r == RowSkill)
        {
            splitLayChoices(r, skillNames, 4, y, y + boxH);
        }
        else if (r == RowLayout)
        {
            splitLay.choices[r] = 5;
            constexpr float gap = 6.f;
            const float     w   = (splitValueX1 - splitValueX0 - 4.f * gap) / 5.f;
            for (int i = 0; i < 5; i++)
            {
                const float x0        = splitValueX0 + static_cast<float>(i) * (w + gap);
                splitLay.choice[r][i] = SplitBox{x0, y, x0 + w, y + static_cast<float>(picH)};
            }
        }
        y += h + 3.f;
    }
    y += compact ? 1.f : 4.f;
    // the buttons: Start alone in the middle; with Back (a local game running) side by side
    constexpr float buttonH = 14.f;
    if (localMpGame())
    {
        splitLay.row[RowStart] = SplitBox{40.f, y, 156.f, y + buttonH};
        splitLay.row[RowBack]  = SplitBox{164.f, y, 280.f, y + buttonH};
    }
    else
    {
        splitLay.row[RowStart] = SplitBox{96.f, y, 224.f, y + buttonH};
        splitLay.row[RowBack]  = SplitBox{};
    }
    y += buttonH + (compact ? 3.f : 8.f);
    splitLay.footStep  = compact ? 8 : 9;
    splitLay.footY     = static_cast<int>(y);
    splitLay.footLines = CLAMP(0, static_cast<int>((splitLay.bottom - y) / static_cast<float>(splitLay.footStep)), 3);
}

// The canvas's room for it: the VR menu style's content column under the breadcrumbs, else Quake's 200 rows.
void splitLayOut()
{
    float x0, x1, y0, y1;
    if (qvr::menuui::contentColumn(x0, x1, y0, y1))
    {
        splitLay.top    = za::fmax(y0, menuui::breadcrumbBottom()) + 4.f;
        splitLay.bottom = y1 - 4.f;
    }
    else
    {
        splitLay.top    = 4.f;
        splitLay.bottom = 198.f;
    }
    splitLayOutOnce(false);
    if (splitLay.footLines < 3)
    {
        splitLayOutOnce(true);
    }
}

// Where the layout's parts meet or leave the room (the test's no-overlap check): 0 none; `what` the first.
int splitLayoutProblems(char* what, const int size)
{
    splitLayOut();
    SplitBox    parts[32];
    const char* names[32];
    int         n   = 0;
    auto        add = [&](const SplitBox& b, const char* name)
    {
        if (n < 32 && b.x1 > b.x0)
        {
            parts[n]   = b;
            names[n++] = name;
        }
    };
    add(SplitBox{16.f, static_cast<float>(splitLay.playersY), 304.f, static_cast<float>(splitLay.playersY + splitLay.hdr)},
        "Players header");
    for (int s = 0; s < maxSeats; s++)
    {
        add(splitLay.card[s], "a seat's card");
    }
    add(SplitBox{splitLay.picture.x0, splitLay.picture.y0, splitLay.picture.x1, static_cast<float>(splitLay.pictureLabelY + 8)},
        "the picture");
    add(SplitBox{16.f, static_cast<float>(splitLay.gameY), 304.f, static_cast<float>(splitLay.gameY + splitLay.hdr)},
        "Game header");
    for (int r = RowMode; r <= RowBack; r++)
    {
        add(splitLay.row[r], "a row");
    }
    for (int i = 0; i < splitLay.footLines; i++)
    {
        const float y = static_cast<float>(splitLay.footY + i * splitLay.footStep);
        add(SplitBox{12.f, y, 308.f, y + 8.f}, "a hint line");
    }
    int problems = 0;
    what[0]      = 0;
    for (int i = 0; i < n; i++)
    {
        if (parts[i].y0 < splitLay.top - 0.5f || parts[i].y1 > splitLay.bottom + 0.5f)
        {
            if (!problems++)
            {
                q_snprintf(what,
                           size,
                           "%s outside %.0f..%.0f",
                           names[i],
                           static_cast<double>(splitLay.top),
                           static_cast<double>(splitLay.bottom));
            }
        }
        for (int j = i + 1; j < n; j++)
        {
            if (parts[i].meets(parts[j]) && !problems++)
            {
                q_snprintf(what, size, "%s over %s", names[i], names[j]);
            }
        }
    }
    return problems;
}

[[nodiscard]] bool isDmLevel(const char* name)
{
    return !ZA_STRNCMP(name, "dm", 2);
}

// The mode's first level: coop e1m1 (or the game's second, its first after "start"), deathmatch the first "dm".
[[nodiscard]] int firstLevel(const bool dm)
{
    const int n = M_NetLevelCount();
    for (int i = 0; i < n; i++)
    {
        if (dm ? isDmLevel(M_NetLevelName(i)) : !ZA_STRCMP(M_NetLevelName(i), "e1m1"))
        {
            return i;
        }
    }
    return dm || n < 2 ? 0 : 1;
}

// The map the game starts on (splitmenu3: any map, chosen from the map list; at first the mode's first level).
[[nodiscard]] const char* splitMapName()
{
    if (!screen.map[0])
    {
        q_strlcpy(screen.map, M_NetLevelName(firstLevel(screen.dm)), sizeof(screen.map));
    }
    return screen.map;
}

// The game's own level it is (the arrows step through those), -1 another map.
[[nodiscard]] int splitLevelOfMap()
{
    const char* name = splitMapName();
    for (int i = 0; i < M_NetLevelCount(); i++)
    {
        if (!q_strcasecmp(M_NetLevelName(i), name))
        {
            return i;
        }
    }
    return -1;
}

void sound(const char* s)
{
    S_LocalSound(s);
}

void startNow()
{
    IN_Activate();
    key_dest = key_game;
    m_state  = m_none;
    if (sv.active)
    {
        Cbuf_AddText("disconnect\n");
    }
    Cbuf_AddText(va("maxplayers %d\n", maxSeats));
    Cbuf_AddText(va("deathmatch %d\ncoop %d\n", screen.dm ? 1 : 0, screen.dm ? 0 : 1));
    Cbuf_AddText(va("skill %d\n", screen.skill));
    Cbuf_AddText("campaign 0\n");
    Cbuf_AddText(va("map %s\n", splitMapName()));
    Con_Printf("splitscreen: %s on %s, %d seat(s)\n", screen.dm ? "deathmatch" : "coop", splitMapName(), inPlay());
}

extern "C" void M_Splitscreen_StartNow()
{
    startNow();
}

void splitjoinStart()
{
    if (sv.active)
    {
        M_Confirm("End this game and start a new one\nwith these seats?", "Start", "Cancel", 0.f, M_Splitscreen_StartNow);
        return;
    }
    startNow();
}

void backToGame()
{
    IN_Activate();
    key_dest = key_game;
    m_state  = m_none;
}

void change(const int dir)
{
    switch (screen.cursor)
    {
        case RowMode:
            screen.dm     = !screen.dm;
            screen.map[0] = 0; // (the mode's first level)
            break;
        case RowMap: // the arrows: the game's own levels in turn (a map from the list: the mode's first)
        {
            const int n  = M_NetLevelCount();
            const int at = splitLevelOfMap();
            q_strlcpy(screen.map,
                      M_NetLevelName(n <= 0   ? 0
                                     : at < 0 ? firstLevel(screen.dm)
                                              : (at + dir + n) % n),
                      sizeof(screen.map));
            break;
        }
        case RowSkill:
            screen.skill = (screen.skill + dir + 4) % 4;
            break;
        case RowLayout:
        {
            const int l = static_cast<int>(Cvar_VariableValue("scr_splitlayout"));
            Cvar_SetValue("scr_splitlayout", static_cast<float>((CLAMP(0, l, 4) + dir + 5) % 5));
            break;
        }
        default:
            return;
    }
    sound("misc/menu3.wav");
}

// splitmenu3: the map list's choice (NULL: Back), the screen again on Map.
void splitMapPicked(const char* name)
{
    screen.picking = false;
    if (name && name[0])
    {
        q_strlcpy(screen.map, name, sizeof(screen.map));
    }
    M_Menu_Splitscreen_f();
    screen.cursor = RowMap;
}

// Map's Enter, A or click: Play Custom Map's list (its filter panel, suggestions...) to choose any map from.
void splitOpenMapPicker()
{
    sound("misc/menu2.wav");
    screen.picking = true;
    M_Menu_MapsPick(splitMapName(), splitMapPicked);
}

void activate()
{
    switch (screen.cursor)
    {
        case RowMap:
            splitOpenMapPicker();
            return;
        case RowStart:
            sound("misc/menu2.wav");
            splitjoinStart();
            return;
        case RowBack:
            sound("misc/menu2.wav");
            backToGame();
            return;
        default:
            change(1);
            return;
    }
}

void move(const int dir)
{
    screen.cursor = (screen.cursor + dir + rows()) % rows();
    sound("misc/menu1.wav");
}

// A pad's press on the screen (k: the pad; joined: the seat it plays as, -1 none).
void padPress(const int k, const int key)
{
    const int joined = seatOfPad(k);
    switch (key)
    {
        case PadA:
        case PadStart:
            if (joined < 0)
            {
                if (joinPad(k) > 0)
                {
                    sound("misc/menu2.wav");
                }
                return;
            }
            if (key == PadStart)
            {
                localMpGame() ? backToGame() : splitjoinStart();
            }
            else
            {
                activate(); // splitmenu3: a joined pad's A is the keyboard's Enter (Map: the map list)
            }
            return;
        case PadB:
            if (joined > 0)
            {
                leaveSeat(joined);
                sound("misc/menu3.wav");
            }
            else
            {
                M_Menu_MultiPlayer_f();
            }
            return;
        case PadUp:
            move(-1);
            return;
        case PadDown:
            move(1);
            return;
        case PadLeft:
            change(-1);
            return;
        case PadRight:
            change(1);
            return;
        case PadY:
            screen.showButtons = !screen.showButtons;
            return;
        default:
            return;
    }
}

constexpr float stickThreshold = 0.6f;

// Seat i's colour in the picture (as the seats' markers: 1 blue, 2 red, 3 green, 4 yellow).
constexpr float seatColors[4][3] = {{0.25f, 0.45f, 0.9f}, {0.85f, 0.25f, 0.2f}, {0.25f, 0.7f, 0.3f}, {0.85f, 0.75f, 0.2f}};

void printClipped(const int x, const int y, const char* text, const int chars, const bool white)
{
    char line[64];
    q_strlcpy(line, text, q_min(static_cast<int>(sizeof(line)), q_max(0, chars) + 1));
    white ? M_PrintWhite(x, y, line) : M_Print(x, y, line);
}

void splitPrintCentred(const float xc, const float y, const char* text, const bool white)
{
    const int x = static_cast<int>(xc) - static_cast<int>(ZA_STRLEN(text)) * 4;
    white ? M_PrintWhite(x, static_cast<int>(y), text) : M_Print(x, static_cast<int>(y), text);
}

// splitmenu3: n seats' tiles as `layout` lays them out (0: Auto's) in b, in the seats' colours: those in play first,
// then the free ones (a picture of two seats while one plays).
void splitDrawTiles(const SplitBox& b, const int layout, const int n, const bool numbers)
{
    constexpr float frame[3] = {0.f, 0.f, 0.f};
    Draw_FillEx(b.x0, b.y0, b.x1 - b.x0, b.y1 - b.y0, frame, 0.8f);
    int order[maxSeats];
    int count = 0;
    for (int pass = 0; pass < 2; pass++)
    {
        for (int s = 0; s < maxSeats; s++)
        {
            if ((pass == 0) == (s == 0 || plays(s)))
            {
                order[count++] = s;
            }
        }
    }
    const int w = static_cast<int>(b.x1 - b.x0), h = static_cast<int>(b.y1 - b.y0);
    for (int i = 0; i < n && i < count; i++)
    {
        vrect_t t;
        SCR_LayoutTileAs(layout, n, i, w, h, &t);
        Draw_FillEx(b.x0 + static_cast<float>(t.x + 1),
                    b.y0 + static_cast<float>(t.y + 1),
                    static_cast<float>(t.width - 2),
                    static_cast<float>(t.height - 2),
                    seatColors[order[i]],
                    0.9f);
        if (numbers && t.width >= 10 && t.height >= 10)
        {
            M_DrawCharacter(static_cast<int>(b.x0) + t.x + t.width / 2 - 4,
                            static_cast<int>(b.y0) + t.y + t.height / 2 - 4,
                            '1' + order[i]);
        }
    }
}

// A seat's card: its colour and number, who plays it (or how to join), how to leave.
void splitDrawCard(const int s)
{
    const SplitBox& b    = splitLay.card[s];
    const float     yc   = (b.y0 + b.y1) * 0.5f;
    const bool      on   = s == 0 || plays(s);
    const int       ty   = static_cast<int>(yc) - 4;
    const int       tx   = static_cast<int>(b.x0) + 20;
    const int       room = (static_cast<int>(b.x1) - 4 - tx) / 8;
    menuui::paintButton(b.x0, b.x1, yc, (b.y1 - b.y0) * 0.5f, false);
    Draw_FillEx(b.x0 + 3.f, b.y0 + 2.f, 13.f, b.y1 - b.y0 - 4.f, seatColors[s], on ? 0.95f : 0.3f);
    M_DrawCharacter(static_cast<int>(b.x0) + 6, ty, '1' + s);
    if (s == 0)
    {
        printClipped(tx, ty, "Keyboard and mouse", room, true);
    }
    else if (!plays(s))
    {
        printClipped(tx, ty, "Free: press A to join", room, false);
    }
    else
    {
        const char* name = IN_PadName(padOf(s));
        printClipped(tx, ty, name ? name : "controller", room - 7, true);
        M_Print(static_cast<int>(b.x1) - 4 - 6 * 8, ty, "B: out");
    }
}

// A row's label (right-aligned to the values, white when selected) and the selected row's bar (or Quake's cursor).
void splitDrawLabel(const int r, const char* label, const float y0, const float h)
{
    const int ty = static_cast<int>(y0 + h * 0.5f) - 4;
    if (r == screen.cursor && !VR_MenuDrawHighlightTo(static_cast<int>(splitLay.row[r].x0), ty, splitLay.row[r].x1))
    {
        M_DrawCharacter(static_cast<int>(splitLay.row[r].x0), ty, 12 + (static_cast<int>(realtime * 4) & 1));
    }
    const int x = static_cast<int>(splitLabelRight) - static_cast<int>(ZA_STRLEN(label)) * 8;
    r == screen.cursor ? M_PrintWhite(x, ty, label) : M_Print(x, ty, label);
}

// Choices side by side, the one chosen lit.
void splitDrawChoices(const int r, const char* const* names, const int chosen)
{
    for (int i = 0; i < splitLay.choices[r]; i++)
    {
        const SplitBox& c  = splitLay.choice[r][i];
        const float     yc = (c.y0 + c.y1) * 0.5f;
        menuui::paintButton(c.x0, c.x1, yc, (c.y1 - c.y0) * 0.5f, i == chosen);
        splitPrintCentred((c.x0 + c.x1) * 0.5f, yc - 4.f, names[i], i == chosen);
    }
}

// The map as a field: its name, its title, an arrow: Enter, A or a click opens the map list.
void splitDrawMapField()
{
    const SplitBox& row = splitLay.row[RowMap];
    const float     yc  = (row.y0 + row.y1) * 0.5f;
    menuui::paintButton(splitValueX0, splitValueX1, yc, (row.y1 - row.y0) * 0.5f, screen.cursor == RowMap);
    const char* name  = splitMapName();
    const char* title = M_MapTitle(name);
    const int   tx    = static_cast<int>(splitValueX0) + 5;
    const int   ty    = static_cast<int>(yc) - 4;
    const int   room  = (static_cast<int>(splitValueX1) - 14 - tx) / 8;
    const int   len   = q_min(room, static_cast<int>(ZA_STRLEN(name)));
    printClipped(tx, ty, name, room, true);
    if (title[0] && len + 2 < room)
    {
        printClipped(tx + (len + 1) * 8, ty, title, room - len - 1, false);
    }
    const menupaint::Painter p;
    p.arrowHeadRight(splitValueX1 - 4.f, 5.f, yc, 3.5f, menupaint::colors::fill);
}

// The layouts as pictures of the seats' tiles (two at least), the one chosen lit and named under them.
void splitDrawLayouts()
{
    const int chosen = CLAMP(0, static_cast<int>(Cvar_VariableValue("scr_splitlayout")), 4);
    const int n      = q_max(2, inPlay());
    for (int i = 0; i < splitLay.choices[RowLayout]; i++)
    {
        const SplitBox& c  = splitLay.choice[RowLayout][i];
        const float     yc = (c.y0 + c.y1) * 0.5f;
        menuui::paintButton(c.x0, c.x1, yc, (c.y1 - c.y0) * 0.5f, i == chosen);
        splitDrawTiles(SplitBox{c.x0 + 3.f, c.y0 + 3.f, c.x1 - 3.f, c.y1 - 3.f}, i, n, false);
    }
    const SplitBox& first = splitLay.choice[RowLayout][0];
    splitPrintCentred((splitValueX0 + splitValueX1) * 0.5f, first.y1 + 1.f, layoutNames[chosen], screen.cursor == RowLayout);
}

void splitDrawButton(const int r, const char* label)
{
    const SplitBox& b  = splitLay.row[r];
    const float     yc = (b.y0 + b.y1) * 0.5f;
    menuui::paintButton(b.x0, b.x1, yc, (b.y1 - b.y0) * 0.5f, r == screen.cursor);
    splitPrintCentred((b.x0 + b.x1) * 0.5f, yc - 4.f, label, true);
}

// The row and choice under the mouse (choice -1: the row, none of its choices; row -1: none).
void splitHitAt(const float x, const float y, int& row, int& choice)
{
    row    = -1;
    choice = -1;
    for (int r = 0; r < rows(); r++)
    {
        if (splitLay.row[r].has(x, y))
        {
            row = r;
            for (int i = 0; i < splitLay.choices[r]; i++)
            {
                choice = splitLay.choice[r][i].has(x, y) ? i : choice;
            }
            return;
        }
    }
}

// A click: a choice taken, the map field's list, a button pressed; elsewhere on a row: as Enter.
void splitClick()
{
    int r, c;
    splitHitAt(screen.mouseX, screen.mouseY, r, c);
    if (r < 0)
    {
        return;
    }
    screen.cursor = r;
    if (c < 0)
    {
        activate();
        return;
    }
    if (r == RowMode && (c == 1) != screen.dm)
    {
        change(1);
    }
    else if (r == RowSkill)
    {
        screen.skill = c;
        sound("misc/menu3.wav");
    }
    else if (r == RowLayout)
    {
        Cvar_SetValue("scr_splitlayout", static_cast<float>(c));
        sound("misc/menu3.wav");
    }
}

} // namespace

// ---- the join screen's tests: vr_split_join_test ---------------------------------------------------------------------

namespace
{

// seat-shared: vr_split_join_test's own state machine
struct JoinTest
{
    testkit::Tally tally;
    bool           on            = false;
    int            seats         = 2;
    bool           dm            = false;
    int            stage         = 0;
    int            frames        = 0; // in this stage (its give-up)
    int            wait          = 0; // frames before the next stage (a press's down and up)
    int            pad           = 0; // the pad being joined
    int            releasePad    = -1;
    int            releaseButton = -1;
    int            releaseKey    = -1;    // a keyboard key let go after the wait
    int            slot          = -1;    // the leaving seat's server slot
    bool           wasGame       = false; // a game ran when the test started
    bool           scene         = false; // splitfix: the split_coop scene first (`scene`)
    float yaw = 0.f; // split11: the pad seat's yaw as its holster menu opened (the look stick moves the cursor)
} joinTest;

constexpr int stageFrames = 1440; // a stage's give-up (20 s of game time): a FAIL "timed out"

bool jcheck(const bool ok, const char* what)
{
    if (joinTest.tally.check(ok, "split_join_test", what))
    {
        Con_Printf("split_join_test: PASS %s\n", what);
    }
    return ok;
}

void jpress(const int pad, const int button)
{
    IN_MockPadButton(pad, button, true);
    joinTest.releasePad    = pad;
    joinTest.releaseButton = button;
    joinTest.wait          = 4;
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] int slotOfSeat(const int s)
{
    for (int i = 0; sv.active && svs.clients && i < svs.maxclients; i++)
    {
        if (svs.clients[i].active && svs.clients[i].netconnection && NET_QSocketLocalSeat(svs.clients[i].netconnection) == s)
        {
            return i;
        }
    }
    return -1;
}

void jnext()
{
    joinTest.stage++;
    joinTest.frames = 0;
}

void jfinish()
{
    JoinTest& t = joinTest;
    for (int k = 0; k < 4; k++)
    {
        for (int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; b++)
        {
            IN_MockPadButton(k, b, false);
        }
    }
    for (int s = maxSeats - 1; s > 0; s--)
    {
        leaveSeat(s);
    }
    for (int k = 0; k < 4; k++)
    {
        IN_MockPad(k, false);
    }
    if (key_dest == key_menu)
    {
        backToGame();
    }
    t.on = false;
    t.tally.verdict("split_join_test");
}

void jstage()
{
    JoinTest& t       = joinTest;
    const int lastPad = t.seats - 2;
    switch (t.stage)
    {
        case 0: // no game: one seat; the Multiplayer menu's Splitscreen row opens the screen
            if (t.frames < 2)
            {
                return;
            }
            if (t.scene && !(scenario::active() && sv.active && signedOn(0)))
            {
                // splitfix: a coop test scene running first (his split_coop): its put-back of coop and deathmatch as
                // the new game began was the first splitscreen deathmatch's single spawn
                if (t.frames == 2)
                {
                    Cbuf_AddText("vr_scenario split_coop\n");
                }
                return;
            }
            t.wasGame = sv.active; // (the run may start in a map: then Start Game asks first)
            jcheck(inPlay() == 1, va("start: one seat (%s)", sv.active ? va("a game on %s", sv.name) : "no game"));
            for (int k = 0; k <= lastPad; k++)
            {
                IN_MockPad(k, true);
            }
            jcheck(M_Splitscreen_Shown(), "flatscreen: Multiplayer has the Splitscreen row");
            M_Menu_MultiPlayer_f();
            for (int i = 0; i < 3; i++) // (to the fourth row, from the first)
            {
                M_Keydown(K_DOWNARROW, false);
            }
            M_Keydown(K_ENTER, false);
            jnext();
            return;
        case 1:
            jcheck(M_Splitscreen_Open() && M_Splitscreen_OwnsPads(),
                   "Multiplayer > Splitscreen opens the join screen, which reads the pads");
            jpress(0, SDL_CONTROLLER_BUTTON_A);
            jnext();
            return;
        case 2:
            jcheck(seatOfPad(0) == 1 && inPlay() == 2,
                   va("pad 1's A joins it as seat 2 (seat %d, %d in play)", seatOfPad(0) + 1, inPlay()));
            jcheck(M_Splitscreen_Open(), "the A reached no menu (the screen stays up)");
            jpress(0, SDL_CONTROLLER_BUTTON_B);
            jnext();
            return;
        case 3:
            jcheck(!plays(1) && inPlay() == 1 && M_Splitscreen_Open(), "its B leaves seat 2 (the screen stays up)");
            jpress(0, SDL_CONTROLLER_BUTTON_START);
            t.pad = 1;
            jnext();
            return;
        case 4: // the other pads join, one a stage
            if (t.pad == 1)
            {
                jcheck(seatOfPad(0) == 1, "pad 1's Start joins it again as seat 2");
            }
            else
            {
                jcheck(seatOfPad(t.pad - 1) == t.pad, va("pad %d's A joins it as seat %d", t.pad, t.pad + 1));
            }
            if (t.pad <= lastPad)
            {
                jpress(t.pad, SDL_CONTROLLER_BUTTON_A);
                t.pad++;
                return;
            }
            jcheck(inPlay() == t.seats, va("%d seats in play before any game (%d)", t.seats, inPlay()));
            jcheck(sv.active == t.wasGame && M_Splitscreen_Open(), "no game started yet, the screen up");
            if (t.dm)
            {
                jpress(lastPad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT); // (the Game row: deathmatch, by a pad: split11)
            }
            jnext();
            return;
        case 5:
            jcheck(screen.dm == t.dm && isDmLevel(splitMapName()) == t.dm,
                   va("the game row: %s on %s", screen.dm ? "deathmatch" : "coop", splitMapName()));
            Cbuf_AddText("screenshot\n"); // (screenshots/: run.sh -Out composes them)
            t.wait = 2;
            jnext();
            return;
        case 6:          // a joined pad's Start starts the game
            if (t.scene) // (over the scene's running game a pad's Start goes back to it: the screen's Start row then)
            {
                screen.cursor = RowStart;
                activate();
                jnext();
                return;
            }
            jpress(lastPad, SDL_CONTROLLER_BUTTON_START);
            jnext();
            return;
        case 7:
        {
            if (m_state == m_confirm && key_dest == key_menu) // (a game ran: "End this game?", answered by the pad's A)
            {
                jcheck(t.wasGame && M_Splitscreen_Open() && M_Splitscreen_OwnsPads(),
                       "a game running: Start asks first, the pads still the screen's");
                jpress(lastPad, SDL_CONTROLLER_BUTTON_A);
                return;
            }
            bool all = sv.active && key_dest == key_game;
            if (t.wasGame) // (the game that ran: its seats signed on there until the new one is up)
            {
                all = all && !ZA_STRCMP(sv.name, splitMapName()) && sv.state == ss_active;
            }
            for (int s = 0; s < t.seats; s++)
            {
                all = all && signedOn(s);
            }
            if (!all)
            {
                return;
            }
            jcheck(!M_Splitscreen_Open(), "Start shut the screen");
            jcheck((deathmatch.value != 0.f) == t.dm && (coop.value != 0.f) == !t.dm && svs.maxclients == maxSeats,
                   va("the game: deathmatch %g, coop %g, maxplayers %d",
                      static_cast<double>(deathmatch.value),
                      static_cast<double>(coop.value),
                      svs.maxclients));
            jcheck(!ZA_STRCMP(sv.name, splitMapName()), va("on the chosen map (%s)", sv.name));
            bool slots = slotOfSeat(0) == 0;
            for (int s = 1; s < t.seats; s++)
            {
                slots = slots && slotOfSeat(s) > 0 && IN_PadSeat(s - 1) == s;
            }
            jcheck(slots, va("each of the %d seats signed on in its own slot, driven by its own pad", t.seats));
            if (t.dm && sv.active && sv.state == ss_active)
            {
                const progs::ServerVm vm; // (the client's frame: the server's edicts)
                // splitfix: each player at a spawn of his own (one spawn for all: the telefrags of his first try)
                float closest = 1e9f;
                bool  alive   = true;
                for (int a = 0; a < t.seats; a++)
                {
                    const int sa = slotOfSeat(a);
                    alive        = alive && sa >= 0 && EDICT_NUM(sa + 1)->v.health > 0.f;
                    for (int b = a + 1; b < t.seats && sa >= 0; b++)
                    {
                        const int sb = slotOfSeat(b);
                        if (sb >= 0)
                        {
                            vec3_t d;
                            VectorSubtract(EDICT_NUM(sa + 1)->v.origin, EDICT_NUM(sb + 1)->v.origin, d);
                            closest = q_min(closest, VectorLength(d));
                        }
                    }
                }
                jcheck(alive && closest > 64.f,
                       va("deathmatch: every player alive at a spawn of his own (the closest two %.0f units apart)",
                          static_cast<double>(closest)));
            }
            t.wait = 8; // (Start let go meanwhile: no seat menu from it)
            jnext();
            return;
        }
        case 8:
        {
            bool menus = key_dest == key_game;
            for (int s = 1; s < t.seats; s++)
            {
                const Scope in(at(s));
                menus = menus && Key_SeatDest() == key_game;
            }
            jcheck(menus, "the Start that began the game opened no menu");
            Cbuf_AddText("screenshot\n");
            t.wait = 2;
            jnext();
            return;
        }
        case 9: // drop out and in over the running game: the screen again
            M_Menu_Splitscreen_f();
            t.slot = slotOfSeat(lastPad + 1);
            jpress(lastPad, SDL_CONTROLLER_BUTTON_B);
            jnext();
            return;
        case 10:
            if (t.slot >= 0 && svs.clients[t.slot].active)
            {
                return;
            }
            jcheck(!plays(lastPad + 1) && inPlay() == t.seats - 1,
                   va("in the game: pad %d's B leaves seat %d, its slot freed", lastPad + 1, lastPad + 2));
            jpress(lastPad, SDL_CONTROLLER_BUTTON_A);
            jnext();
            return;
        case 11:
            if (!signedOn(lastPad + 1))
            {
                return;
            }
            jcheck(seatOfPad(lastPad) == lastPad + 1 && slotOfSeat(lastPad + 1) > 0,
                   va("its A joins the running game again (seat %d, slot %d)", lastPad + 2, slotOfSeat(lastPad + 1)));
            jpress(lastPad, SDL_CONTROLLER_BUTTON_START);
            jnext();
            return;
        case 12:
        {
            jcheck(!M_Splitscreen_Open() && key_dest == key_game, "its Start goes back to the game");
            // split21: a controller seat's flat-play layout is next's padflat (its flat keys' gamepad buttons,
            // FLATPLAY.md "A gamepad"): the holster menu on L3, reload on X, as the seat reads them
            {
                const Scope in(at(lastPad + 1));
                const bool  menuL3  = flatplay::keyIs(vr_flat_key_holster_menu, K_LTHUMB);
                const bool  reloadX = flatplay::keyIs(vr_flat_key_reload, K_XBUTTON);
                jcheck(menuL3 && reloadX,
                       va("seat %d's pad has the holster menu (L3: %d) and reload (X: %d)",
                          lastPad + 2,
                          menuL3 ? 1 : 0,
                          reloadX ? 1 : 0));
            }
            // the holster menu (the weapon wheel) by the pad: L3 held, the look stick pushed right
            IN_MockPadButton(lastPad, SDL_CONTROLLER_BUTTON_LEFTSTICK, true);
            t.wait = 8;
            jnext();
            return;
        }
        case 13: // (the menu open: then the stick, so none of it turns the view before the menu has it)
        {
            {
                const Scope in(at(lastPad + 1));
                t.yaw = cl.viewangles[YAW];
            }
            IN_MockPadAxes(lastPad, 0.f, 0.f, 1.f, 0.f);
            t.wait = 16;
            jnext();
            return;
        }
        case 14:
        {
            {
                const Scope in(at(lastPad + 1));
                const float moved = flatholster::cursorFromMiddleX();
                jcheck(flatholster::open() && moved > 20.f && ZA_MATH_FABSF(cl.viewangles[YAW] - t.yaw) < 0.5f,
                       va("seat %d: L3, holster menu %d; look stick, cursor %.0f, view %.1f",
                          lastPad + 2,
                          flatholster::open() ? 1 : 0,
                          static_cast<double>(moved),
                          static_cast<double>(cl.viewangles[YAW] - t.yaw)));
            }
            IN_MockPadAxes(lastPad, 0.f, 0.f, 0.f, 0.f);
            IN_MockPadButton(lastPad, SDL_CONTROLLER_BUTTON_LEFTSTICK, false);
            t.wait = 8;
            jnext();
            return;
        }
        case 15:
            // drop out in the game (no screen), then in again by the pad alone: Start, then A
            t.slot = slotOfSeat(lastPad + 1);
            leaveSeat(lastPad + 1);
            jnext();
            return;
        case 16:
        case 19:
            if (t.slot >= 0 && svs.clients[t.slot].active)
            {
                return;
            }
            jcheck(!plays(lastPad + 1) && IN_PadSeat(lastPad) < 0,
                   va("seat %d left in the game: its pad drives no seat (not seat 1's: %d)",
                      lastPad + 2,
                      IN_PadSeat(lastPad) + 1));
            jpress(lastPad, t.stage == 16 ? SDL_CONTROLLER_BUTTON_START : SDL_CONTROLLER_BUTTON_A);
            jnext();
            return;
        case 17:
        case 20:
        {
            if (!signedOn(lastPad + 1))
            {
                return;
            }
            const bool splitjoinStart = t.stage == 17;
            jcheck(seatOfPad(lastPad) == lastPad + 1 && slotOfSeat(lastPad + 1) > 0 && !M_Splitscreen_Open() &&
                       key_dest == key_game,
                   va("its %s joins the running game directly (seat %d, slot %d, no screen)",
                      splitjoinStart ? "Start" : "A",
                      lastPad + 2,
                      slotOfSeat(lastPad + 1)));
            t.wait = 8; // (let go meanwhile: the press that joined is no press in the seat)
            jnext();
            return;
        }
        case 18:
        case 21:
        {
            const Scope in(at(lastPad + 1));
            jcheck(Key_SeatDest() == key_game && !Key_Seat()->down[K_ESCAPE] && !Key_Seat()->down[K_ABUTTON],
                   va("the %s that joined opened no seat menu, pressed nothing in the seat", t.stage == 18 ? "Start" : "A"));
            if (t.stage == 18)
            {
                t.slot = slotOfSeat(lastPad + 1);
                leaveSeat(lastPad + 1);
            }
            else
            {
                jfinish();
                return;
            }
            jnext();
            return;
        }
        default:
            jfinish();
            return;
    }
}

// vr_split_join_test <seats 2-4> <coop|dm>: run with no game (-flatscreenmode); it ends with its verdict.
void joinTest_f()
{
    joinTest       = JoinTest{};
    joinTest.seats = Cmd_Argc() > 1 ? CLAMP(2, Q_atoi(Cmd_Argv(1)), maxSeats) : 2;
    joinTest.dm    = Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(2), "dm");
    joinTest.scene = Cmd_Argc() > 3 && !ZA_STRCMP(Cmd_Argv(3), "scene");
    joinTest.on    = true;
    screen         = JoinScreen{};
    Con_Printf("split_join_test: started (%d seats, %s%s)\n",
               joinTest.seats,
               joinTest.dm ? "deathmatch" : "coop",
               joinTest.scene ? ", after the split_coop scene" : "");
}

// ---- splitmenu3: vr_split_menu_test [layout] ---------------------------------------------------------------------------
// The reworked screen at this window's size: no part over another, all inside the canvas ("layout": only that). Then a
// map picked by filtering the map list: Splitscreen's Map (Enter, "e1m3" typed by the pad on the on-screen keyboard: X,
// stick, A; menufix1205; the second seat's pad's A takes it) and a 2-seat game started on it; Multiplayer > New Game's
// Level (Enter, the title's "grisly" typed, Enter) and a listen game begun on e1m4. Verdict "split_menu_test: N passed,
// M failed". Run with no game (-flatscreenmode -noudp).
struct SplitMenuTest
{
    bool on         = false;
    bool layoutOnly = false;
    int  stage      = 0;
    int  frames     = 0; // in this stage (its give-up: stageFrames)
    int  wait       = 0;
    int  passed     = 0;
    int  failed     = 0;
    int  releasePad = -1;
    bool shot       = false; // (a stage's screenshot asked for: the stage again once it is taken)
    int  padStep    = 0;     // menufix1205: the pad typing the filter on the keyboard: its step, the letters typed
    int  typed      = 0;
};
SplitMenuTest splitMenuTest; // seat-shared: the one test running

bool splitMenuCheck(const bool ok, const char* what)
{
    ok ? splitMenuTest.passed++ : splitMenuTest.failed++;
    Con_Printf("split_menu_test: %s %s\n", ok ? "ok" : "FAIL", what);
    return ok;
}

void splitMenuFinish()
{
    splitMenuTest.on = false;
    if (splitMenuTest.releasePad >= 0)
    {
        IN_MockPadButton(splitMenuTest.releasePad, SDL_CONTROLLER_BUTTON_A, false);
    }
    testkit::verdict("split_menu_test", splitMenuTest.passed, splitMenuTest.failed);
}

void splitMenuNext(const int wait)
{
    splitMenuTest.stage++;
    splitMenuTest.frames = 0;
    splitMenuTest.wait   = wait;
}

// A screenshot of the screen as this stage finds it (not in the layout-only run): true while it is taken (the stage
// returns and runs again after).
bool splitMenuShot()
{
    if (splitMenuTest.layoutOnly || splitMenuTest.shot)
    {
        splitMenuTest.shot = false;
        return false;
    }
    Cbuf_AddText("screenshot\n");
    splitMenuTest.shot = true;
    splitMenuTest.wait = 3;
    return true;
}

void splitMenuType(const char* text)
{
    for (const char* c = text; *c; c++)
    {
        M_Charinput(*c);
    }
}

// menufix1205: seat 2's pad (mock pad 0) types `text` into the map list's filter as a player would: X shows the
// on-screen keyboard, the left stick steers the menu's cursor onto each key (closed loop: full tilt when far, gentler
// near), A presses it; X again hides it. One step a frame; true once done (its checks made).
bool splitMenuPadTypes(const char* text)
{
    SplitMenuTest& t = splitMenuTest;
    switch (t.padStep)
    {
        case 0:
            t.typed = 0;
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_X, true);
            t.padStep = 1;
            t.wait    = 2;
            return false;
        case 1:
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_X, false);
            t.padStep = 2;
            t.wait    = 2;
            return false;
        case 2:
            // (in the headset the box's keyboard is the floating one, typed with the lasers: only X's toggle checked)
            splitMenuCheck(VR_ListFilterPadKeyboard() && (VR_IsActive() || qvr::vkeyboard::flatShown()),
                           "seat 2's pad's X shows the on-screen keyboard for the filter");
            if (qvr::vkeyboard::flatShown())
            {
                t.padStep = 3;
                return false;
            }
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_X, true);
            t.padStep = 5;
            t.wait    = 2;
            return false;
        case 3:
        {
            if (!text[t.typed])
            {
                IN_MockPadAxes(0, 0.f, 0.f, 0.f, 0.f);
                if (splitMenuShot()) // (the keyboard with the text typed)
                {
                    return false;
                }
                splitMenuCheck(!ZA_STRCMP(VR_ListFilterText(VR_LISTFILTER_LEVELS), text),
                               va("the pad typed \"%s\" on it (the box: \"%s\")",
                                  text,
                                  VR_ListFilterText(VR_LISTFILTER_LEVELS)));
                IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_X, true);
                t.padStep = 5;
                t.wait    = 2;
                return false;
            }
            float x0, y0, x1, y1, cx = 0.f, cy = 0.f;
            if (!qvr::vkeyboard::flatKeyRect(text[t.typed], x0, y0, x1, y1))
            {
                splitMenuCheck(false, va("the keyboard's '%c' key", text[t.typed]));
                t.padStep = 6;
                return false;
            }
            const bool  placed = qvr::menuui::padCursor(cx, cy);
            const float dx = (x0 + x1) * 0.5f - cx, dy = (y0 + y1) * 0.5f - cy;
            const float dist = za::sqrt(dx * dx + dy * dy);
            if (placed && za::fabs(dx) < (x1 - x0) * 0.3f && za::fabs(dy) < (y1 - y0) * 0.3f)
            {
                IN_MockPadAxes(0, 0.f, 0.f, 0.f, 0.f);
                IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_A, true);
                t.padStep = 4;
                t.wait    = 2;
                return false;
            }
            const float tilt = !placed ? 0.5f : dist > 80.f ? 1.f : dist > 25.f ? 0.7f : 0.45f;
            IN_MockPadAxes(0, placed ? dx / dist * tilt : tilt, placed ? dy / dist * tilt : 0.f, 0.f, 0.f);
            return false;
        }
        case 4:
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_A, false);
            t.typed++;
            t.padStep = 3;
            t.wait    = 2;
            return false;
        case 5:
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_X, false);
            t.padStep = 6;
            t.wait    = 2;
            return false;
        default:
            splitMenuCheck(!VR_ListFilterPadKeyboard() && !qvr::vkeyboard::flatShown(), "X again hides it");
            if (!VR_ListFilterText(VR_LISTFILTER_LEVELS)[0])
            {
                splitMenuType(text); // (the keyboard failed: the rest of the test goes on typed)
            }
            t.padStep = 0;
            return true;
    }
}

void splitMenuTestStage()
{
    SplitMenuTest& t = splitMenuTest;
    switch (t.stage)
    {
        case 0:
        {
            if (sv.active)
            {
                if (t.frames % 36 == 1)
                {
                    Cbuf_AddText("disconnect\n"); // (the game running ends first: the start's map may come late)
                }
                return;
            }
            if (!M_Splitscreen_Open())
            {
                M_Menu_Splitscreen_f();
                t.wait = 3; // (drawn first: the VR menu style's column known)
                return;
            }
            char      what[128];
            const int problems = splitLayoutProblems(what, sizeof(what));
            splitMenuCheck(problems == 0,
                           va("Splitscreen laid out in %dx%d (rows %.0f..%.0f, %s): %s",
                              vid.width,
                              vid.height,
                              static_cast<double>(splitLay.top),
                              static_cast<double>(splitLay.bottom),
                              splitLay.compact ? "compact" : "roomy",
                              problems ? what : "no part over another, all inside, the picture beside the seats' text"));
            if (t.layoutOnly)
            {
                Cbuf_AddText("screenshot\n"); // (the screen as checked; then the verdict)
                t.stage = 100;
                t.wait  = 3;
                return;
            }
            IN_MockPad(0, true);
            M_Menu_Splitscreen_f();
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_A, true);
            t.releasePad = 0;
            splitMenuNext(6);
            return;
        }
        case 1:
            if (splitMenuShot())
            {
                return;
            }
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_A, false);
            t.releasePad = -1;
            splitMenuCheck(M_Splitscreen_Open() && inPlay() == 2, va("a pad's A joins: %d seats", inPlay()));
            screen.cursor = RowMode;
            M_Keydown(K_DOWNARROW, false);
            M_Keydown(K_ENTER, false);
            splitMenuNext(2);
            return;
        case 2:
            if (t.padStep == 0)
            {
                splitMenuCheck(M_Maps_Picking() && M_Splitscreen_OwnsPads(),
                               "Map's Enter opens the map list as a picker, the pads its");
            }
            if (!splitMenuPadTypes("e1m3"))
            {
                return; // (each frame until typed)
            }
            splitMenuNext(2);
            return;
        case 3:
            if (splitMenuShot())
            {
                return;
            }
            splitMenuCheck(M_Maps_ShownCount() >= 1 && !q_strcasecmp(M_Maps_CursorName(), "e1m3"),
                           va("\"e1m3\" typed: %d maps listed (near misses kept: menufix1205), %s the best, selected",
                              M_Maps_ShownCount(),
                              M_Maps_CursorName()));
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_A, true); // (seat 2's pad)
            t.releasePad = 0;
            splitMenuNext(6);
            return;
        case 4:
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_A, false);
            t.releasePad = -1;
            splitMenuCheck(M_Splitscreen_Open() && !q_strcasecmp(splitMapName(), "e1m3") && screen.cursor == RowMap,
                           va("seat 2's pad's A takes it: Splitscreen again on Map, %s (%s)",
                              splitMapName(),
                              M_MapTitle(splitMapName())));
            for (int i = 0; i < 3; i++) // (Map to Start)
            {
                M_Keydown(K_DOWNARROW, false);
            }
            splitMenuCheck(screen.cursor == RowStart, "Down from Map: Skill, Layout, Start Game");
            M_Keydown(K_ENTER, false);
            splitMenuNext(0);
            return;
        case 5:
            if (!(sv.active && sv.state == ss_active && signedOn(0) && signedOn(1)))
            {
                return;
            }
            splitMenuCheck(!q_strcasecmp(sv.name, "e1m3") && inPlay() == 2,
                           va("a 2-seat game on %s (%d seats)", sv.name, inPlay()));
            leaveSeat(1);
            Cbuf_AddText("disconnect\n");
            splitMenuNext(4);
            return;
        case 6:
            if (sv.active)
            {
                return;
            }
            M_Menu_GameOptions_f();
            gameoptions_cursor = 8; // (Level)
            M_Keydown(K_ENTER, false);
            splitMenuNext(2);
            return;
        case 7:
            splitMenuCheck(M_Maps_Picking() && !M_Splitscreen_OwnsPads(),
                           "Multiplayer > New Game's Level: Enter opens the map list");
            splitMenuType("grisly");
            splitMenuNext(2);
            return;
        case 8:
            if (splitMenuShot())
            {
                return;
            }
            splitMenuCheck(M_Maps_ShownCount() >= 1 && !q_strcasecmp(M_Maps_CursorName(), "e1m4"),
                           va("\"grisly\" typed (a title): %d maps listed (near misses kept), %s the best, selected",
                              M_Maps_ShownCount(),
                              M_Maps_CursorName()));
            M_Keydown(K_ENTER, false);
            splitMenuNext(2);
            return;
        case 9:
            if (splitMenuShot())
            {
                return;
            }
            splitMenuCheck(key_dest == key_menu && m_state == m_gameoptions && gameoptions_cursor == 8 &&
                               !q_strcasecmp(M_GameOptions_MapName(), "e1m4"),
                           va("Enter takes it: New Game again on Level, its map %s", M_GameOptions_MapName()));
            gameoptions_cursor = 0; // (Begin Game)
            M_Keydown(K_ENTER, false);
            splitMenuNext(0);
            return;
        case 10:
            if (!(sv.active && sv.state == ss_active && signedOn(0)))
            {
                return;
            }
            splitMenuCheck(!q_strcasecmp(sv.name, "e1m4") && svs.maxclients >= 2,
                           va("a listen game on %s (%d players)", sv.name, svs.maxclients));
            splitMenuFinish();
            return;
        default:
            splitMenuFinish();
            return;
    }
}

void splitMenuTest_f()
{
    splitMenuTest            = SplitMenuTest{};
    splitMenuTest.layoutOnly = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "layout");
    splitMenuTest.on         = true;
    screen                   = JoinScreen{};
    if (sv.active)
    {
        Cbuf_AddText("disconnect\n"); // (a game running: Start Game would ask first; stage 0 waits for none)
    }
    Con_Printf("split_menu_test: started%s\n", splitMenuTest.layoutOnly ? " (layout)" : "");
}

void splitMenuTestFrame()
{
    SplitMenuTest& t = splitMenuTest;
    if (!t.on)
    {
        return;
    }
    if (t.wait > 0)
    {
        t.wait--;
        return;
    }
    if (++t.frames > stageFrames)
    {
        splitMenuCheck(false, va("timed out (stage %d)", t.stage));
        splitMenuFinish();
        return;
    }
    splitMenuTestStage();
}

} // namespace

void registerJoinCommands()
{
    Cmd_AddCommand("menu_splitscreen", M_Menu_Splitscreen_f);
    Cmd_AddCommand("vr_split_join_test", joinTest_f);
    Cmd_AddCommand("vr_split_menu_test", splitMenuTest_f); // (splitmenu3)
    registerHotplugCommands();                             // (splitfix: vr_split_hotplug_test)
}

void joinTestFrame()
{
    splitMenuTestFrame(); // (splitmenu3: vr_split_menu_test's)
    JoinTest& t = joinTest;
    if (!t.on)
    {
        return;
    }
    if (t.wait > 0)
    {
        if (--t.wait == 2 && t.releasePad >= 0)
        {
            IN_MockPadButton(t.releasePad, t.releaseButton, false);
            t.releasePad = -1;
        }
        if (t.wait == 2 && t.releaseKey >= 0)
        {
            IN_MockKeyboardKey(t.releaseKey, false);
            t.releaseKey = -1;
        }
        return;
    }
    if (++t.frames > stageFrames)
    {
        jcheck(false, va("timed out (stage %d)", t.stage));
        jfinish();
        return;
    }
    jstage();
}

} // namespace qvr::seat

using namespace qvr::seat;

extern "C" qboolean M_Splitscreen_Shown()
{
    return !VR_IsActive();
}

extern "C" qboolean M_Splitscreen_Open()
{
    return key_dest == key_menu &&
           (m_state == m_splitscreen || (m_state == m_confirm && M_Confirm_PrevState() == m_splitscreen));
}

// (splitmenu3: and its map list while that is open from it: every pad, the second seat's too, drives the list)
extern "C" qboolean M_Splitscreen_OwnsPads()
{
    if (screen.picking && !M_Maps_Picking())
    {
        screen.picking = false; // (the list left some other way: the menu closed)
    }
    return M_Splitscreen_Open() || screen.picking;
}

extern "C" void M_Menu_Splitscreen_f()
{
    IN_DeactivateForMenu();
    key_dest     = key_menu;
    m_state      = m_splitscreen;
    m_entersound = true;
    screen.skill = CLAMP(0, static_cast<int>(skill.value + 0.5f), 3);
    if (screen.cursor >= rows())
    {
        screen.cursor = RowMode;
    }
    for (int k = 0; k < 4; k++) // (the pads' buttons held as it opens are not presses)
    {
        screen.padHeld[k][PadA]     = IN_PadDown(k, SDL_CONTROLLER_BUTTON_A);
        screen.padHeld[k][PadB]     = IN_PadDown(k, SDL_CONTROLLER_BUTTON_B);
        screen.padHeld[k][PadStart] = IN_PadDown(k, SDL_CONTROLLER_BUTTON_START);
        screen.padHeld[k][PadUp]    = IN_PadDown(k, SDL_CONTROLLER_BUTTON_DPAD_UP);
        screen.padHeld[k][PadDown]  = IN_PadDown(k, SDL_CONTROLLER_BUTTON_DPAD_DOWN);
        screen.padHeld[k][PadLeft]  = IN_PadDown(k, SDL_CONTROLLER_BUTTON_DPAD_LEFT);
        screen.padHeld[k][PadRight] = IN_PadDown(k, SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
    }
}

// splitmenu3: a pad's press in the map list opened from the screen: the list's keys (up and down a map, left and right
// a page, A takes it, B clears the filter's text or goes back). menufix1205 (his "a pad can open the on-screen keyboard
// there to type the filter", 2026-12-05): X shows or hides the keyboard for the filter's box (the list's own X: the other
// filter panels'); while it shows, A is the menu cursor's (a key of the keyboard under it: vr_menuui VR_MenuPadKey).
static void pickerPress(const int key)
{
    constexpr int keys[PadKeys] = {K_ENTER, K_ESCAPE, K_ENTER, K_UPARROW, K_DOWNARROW, K_PGUP, K_PGDN, 0, K_XBUTTON};
    if (key == PadA && VR_ListFilterPadKeyboard())
    {
        const int k = VR_MenuPadKey(K_ABUTTON, 1);
        if (k > 0)
        {
            M_Keydown(k == K_ABUTTON ? K_ENTER : k, false); // (the cursor hidden: Enter takes the map, as before)
        }
        return;
    }
    if (keys[key])
    {
        M_Keydown(keys[key], false);
    }
}

// menufix1205: the map list's pads while its keyboard shows: the left stick that leans the most moves the menu's
// gamepad cursor (as IN_Commands does in the other menus; the d-pad still steps the list), A let go ends a press there.
static void pickerKeyboardPads(const bool (&aHeldBefore)[4])
{
    float bestX = 0.f, bestY = 0.f, best = -1.f;
    for (int k = 0; k < 4; k++)
    {
        if (!IN_PadName(k))
        {
            continue;
        }
        const float x = IN_PadAxis(k, SDL_CONTROLLER_AXIS_LEFTX), y = IN_PadAxis(k, SDL_CONTROLLER_AXIS_LEFTY);
        if (x * x + y * y > best)
        {
            best  = x * x + y * y;
            bestX = x;
            bestY = y;
        }
        if (aHeldBefore[k] && !IN_PadDown(k, SDL_CONTROLLER_BUTTON_A))
        {
            (void)VR_MenuPadKey(K_ABUTTON, 0);
        }
    }
    if (best >= 0.f)
    {
        (void)VR_MenuPadStick(bestX, bestY, static_cast<float>(host_rawframetime));
    }
}

// A pad's press while the screen's question is up ("End this game?"): the question's keys.
static void confirmPress(const int key)
{
    switch (key)
    {
        case PadA:
        case PadStart:
            M_Keydown(K_ENTER, false);
            return;
        case PadB:
            M_Keydown(K_ESCAPE, false);
            return;
        case PadUp:
            M_Keydown(K_UPARROW, false);
            return;
        case PadDown:
            M_Keydown(K_DOWNARROW, false);
            return;
        case PadLeft:
            M_Keydown(K_LEFTARROW, false);
            return;
        case PadRight:
            M_Keydown(K_RIGHTARROW, false);
            return;
        default:
            return;
    }
}

extern "C" void M_Splitscreen_Pads()
{
    // menufix1205: the map list's keyboard showing: the sticks move the menu's cursor, not the list's rows
    const bool keyboard = M_Splitscreen_OwnsPads() && !M_Splitscreen_Open() && VR_ListFilterPadKeyboard();
    if (keyboard)
    {
        bool aHeld[4];
        for (int k = 0; k < 4; k++)
        {
            aHeld[k] = screen.padHeld[k][PadA];
        }
        pickerKeyboardPads(aHeld);
    }
    for (int k = 0; k < 4 && M_Splitscreen_OwnsPads(); k++)
    {
        bool now[PadKeys] = {};
        if (IN_PadName(k))
        {
            const float lx = keyboard ? 0.f : IN_PadAxis(k, SDL_CONTROLLER_AXIS_LEFTX);
            const float ly = keyboard ? 0.f : IN_PadAxis(k, SDL_CONTROLLER_AXIS_LEFTY);
            now[PadA]      = IN_PadDown(k, SDL_CONTROLLER_BUTTON_A);
            now[PadB]      = IN_PadDown(k, SDL_CONTROLLER_BUTTON_B);
            now[PadStart]  = IN_PadDown(k, SDL_CONTROLLER_BUTTON_START);
            now[PadUp]     = IN_PadDown(k, SDL_CONTROLLER_BUTTON_DPAD_UP) || ly < -stickThreshold;
            now[PadDown]   = IN_PadDown(k, SDL_CONTROLLER_BUTTON_DPAD_DOWN) || ly > stickThreshold;
            now[PadLeft]   = IN_PadDown(k, SDL_CONTROLLER_BUTTON_DPAD_LEFT) || lx < -stickThreshold;
            now[PadRight]  = IN_PadDown(k, SDL_CONTROLLER_BUTTON_DPAD_RIGHT) || lx > stickThreshold;
            now[PadY]      = IN_PadDown(k, SDL_CONTROLLER_BUTTON_Y);
            now[PadX]      = IN_PadDown(k, SDL_CONTROLLER_BUTTON_X);
        }
        for (int b = 0; b < PadKeys && M_Splitscreen_OwnsPads(); b++)
        {
            const bool pressed   = now[b] && !screen.padHeld[k][b];
            screen.padHeld[k][b] = now[b];
            if (pressed)
            {
                if (m_state == m_confirm)
                {
                    confirmPress(b);
                }
                else if (!M_Splitscreen_Open())
                {
                    pickerPress(b);
                }
                else
                {
                    padPress(k, b);
                }
            }
        }
    }
}

extern "C" void M_Splitscreen_Key(const int key)
{
    switch (key)
    {
        case K_ESCAPE:
        case K_BBUTTON:
        case K_MOUSE4:
        case K_MOUSE2:
            M_Menu_MultiPlayer_f();
            return;
        case K_UPARROW:
            move(-1);
            return;
        case K_DOWNARROW:
            move(1);
            return;
        case K_LEFTARROW:
            change(-1);
            return;
        case K_RIGHTARROW:
            change(1);
            return;
        case K_ENTER:
        case K_KP_ENTER:
        case K_ABUTTON:
            activate();
            return;
        case K_MOUSE1: // splitmenu3: what is under the mouse (a choice, the map's field, a button)
            splitClick();
            return;
        case K_TAB:
        case K_YBUTTON:
            screen.showButtons = !screen.showButtons;
            return;
        default:
            return;
    }
}

extern "C" void M_Splitscreen_Mousemove(const int cx, const int cy)
{
    screen.mouseX = static_cast<float>(cx);
    screen.mouseY = static_cast<float>(cy);
    int r, c;
    splitHitAt(screen.mouseX, screen.mouseY, r, c);
    if (r >= 0 && r != screen.cursor)
    {
        screen.cursor = r;
        sound("misc/menu1.wav");
    }
}

// splitmenu3: the settings pages' look (section headers, choices side by side, a field, buttons), laid out for the
// canvas (splitLayOut): the picture of the tiles in a column of its own, never over the seats' text.
extern "C" void M_Splitscreen_Draw()
{
    splitLayOut();
    float cx0, cx1, cy0, cy1;
    if (qvr::menuui::contentColumn(cx0, cx1, cy0, cy1))
    {
        M_DrawPlaque(16, 4); // (the VR menu style's banner beside the column; Quake's plaque would be under the cards)
    }

    // Players: seat 1 the keyboard and mouse, the others the controllers that joined (or how to join); their tiles
    VR_MenuDrawSectionHeader(160, splitLay.playersY + splitLay.hdr - 8, "Players");
    for (int s = 0; s < maxSeats; s++)
    {
        splitDrawCard(s);
    }
    const int n = inPlay();
    splitDrawTiles(splitLay.picture, static_cast<int>(Cvar_VariableValue("scr_splitlayout")), n, true);
    splitPrintCentred((splitLay.picture.x0 + splitLay.picture.x1) * 0.5f,
                      static_cast<float>(splitLay.pictureLabelY),
                      va("%d seat%s", n, n == 1 ? "" : "s"),
                      false);

    if (screen.showButtons) // split11: a controller seat's layout in the game (split21 labels: seat::padRows, what each
    {                       // button does for a seat joining now; its seat menu's Controls page shows the seat's own)
        VR_MenuDrawSectionHeader(160, splitLay.gameY + splitLay.hdr - 8, "A Controller in the Game");
        PadRow    layout[16];
        const int count = padRows(layout, 16, true, false);
        const int y0    = splitLay.gameY + splitLay.hdr + 4;
        for (int i = 0; i < count && y0 + (i / 2) * 8 + 8 <= splitLay.footY; i++)
        {
            const int x = i % 2 == 0 ? 16 : 168, y = y0 + (i / 2) * 8;
            printClipped(x, y, layout[i].name, 6, true);
            printClipped(x + 56, y, layout[i].action, 12, false);
        }
    }
    else
    {
        VR_MenuDrawSectionHeader(160, splitLay.gameY + splitLay.hdr - 8, "Game");
        const SplitBox& mode = splitLay.row[RowMode];
        splitDrawLabel(RowMode, "Game", mode.y0, mode.y1 - mode.y0);
        splitDrawChoices(RowMode, splitModeNames, screen.dm ? 1 : 0);
        const SplitBox& map = splitLay.row[RowMap];
        splitDrawLabel(RowMap, "Map", map.y0, map.y1 - map.y0);
        splitDrawMapField();
        const SplitBox& skill = splitLay.row[RowSkill];
        splitDrawLabel(RowSkill, "Skill", skill.y0, skill.y1 - skill.y0);
        splitDrawChoices(RowSkill, skillNames, CLAMP(0, screen.skill, 3));
        const SplitBox& pics = splitLay.choice[RowLayout][0];
        splitDrawLabel(RowLayout, "Layout", pics.y0, pics.y1 - pics.y0);
        splitDrawLayouts();
        splitDrawButton(RowStart, sv.active ? "Start a New Game" : "Start Game");
        if (localMpGame())
        {
            splitDrawButton(RowBack, "Back to the Game");
        }
    }

    constexpr const char* hints[3] = {
        "Pads: A joins, B leaves, Start plays",
        "Map: Enter, A or click: every map",
        "Tab or Y: buttons. Start joins a game",
    };
    for (int i = 0; i < splitLay.footLines; i++)
    {
        M_Print(12, splitLay.footY + i * splitLay.footStep, hints[i]);
    }
}
