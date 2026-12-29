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
// again from the screen over the running game. Verdict "split_join_test: N passed, M failed". (Its tests and the
// screen's commands: vr_splitjoin_test.cpp; what they share: vr_splitjoin_internal.hpp.)
#include "q_types.h"
#include "vid_rect.h"
#include "keys_seat.h"
#include "vr_seat.hpp"
#include "vr_splitjoin_internal.hpp"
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
#include "vr_menu.hpp"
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
#include "vr_svstatus.hpp"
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
#include "pr_comp.h"
#include "edict.h"

#include "SDL_gamecontroller.h"

namespace qvr::seat
{

namespace splitjoin // (shared with its tests: vr_splitjoin_internal.hpp)
{

JoinScreen screen; // seat-shared: the join screen (one screen: seat 1's menu) and its pads' last presses

[[nodiscard]] bool localMpGame()
{
    return qvr::svstatus::local().supports(2) && !cls.demoplayback;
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

constexpr float splitLabelRight = 88.f; // the rows' labels end here (right-aligned, as the settings pages')
constexpr float splitValueX0 = 96.f, splitValueX1 = 304.f;
constexpr float splitCardX0 = 16.f, splitCardX1 = 212.f;        // the seats' cards
constexpr float splitPictureX0 = 220.f, splitPictureX1 = 304.f; // the picture's column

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
        if (VR_IsActive() && r == RowLayout)
        {
            splitLay.row[r] = SplitBox{64.f, y, 256.f, y + boxH};
            y += static_cast<float>(rowStep);
            splitLay.choices[r] = 0;
            continue;
        }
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
    splitLay.row[RowCoop] = {};
    if (!screen.dm)
    {
        splitLay.row[RowCoop] = SplitBox{64.f, y, 256.f, y + boxH};
        y += static_cast<float>(rowStep);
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
    if (qvr::svstatus::local().active)
    {
        Cbuf_AddText("disconnect\n");
    }
    if (VR_IsActive())
    {
        Cbuf_AddText("vr_coop_flatseat 1\n");
    }
    Cbuf_AddText(va("maxplayers %d\n", VR_IsActive() ? 2 : maxSeats));
    Cbuf_AddText(va("deathmatch %d\ncoop %d\n", screen.dm ? 1 : 0, screen.dm ? 0 : 1));
    Cbuf_AddText(va("skill %d\n", screen.skill));
    Cbuf_AddText("campaign 0\n");
    Cbuf_AddText(va("map %s\n", Cmd_Quote(splitMapName())));
    Con_Printf("splitscreen: %s on %s, %d seat(s)\n", screen.dm ? "deathmatch" : "coop", splitMapName(), inPlay());
}

extern "C" void M_Splitscreen_StartNow()
{
    startNow();
}

void splitjoinStart()
{
    if (qvr::svstatus::local().active)
    {
        M_Confirm("End this game and start a new one\nwith these seats?", 0.f, M_Splitscreen_StartNow);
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
            if (VR_IsActive())
                return;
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
    M_Splitscreen_Resume();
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
        case RowLayout:
            if (VR_IsActive())
                menu::openDeskAudio();
            else
                change(1);
            return;
        case RowMap:
            splitOpenMapPicker();
            return;
        case RowCoop:
            VR_OpenCoopSettings();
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
    do
        screen.cursor = (screen.cursor + dir + rows()) % rows();
    while (screen.dm && screen.cursor == RowCoop);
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
            screen.showButtons = !VR_IsActive() && !screen.showButtons;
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
    if (screen.showButtons) // (the Game rows hidden under the controller layout: none to hover or click, gemrev2)
    {
        return;
    }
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

} // namespace splitjoin

} // namespace qvr::seat

using namespace qvr::seat;
using namespace qvr::seat::splitjoin;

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
    return !VR_IsActive() && (M_Splitscreen_Open() || screen.picking);
}

extern "C" void M_Menu_Splitscreen_f()
{
    screen.skill = CLAMP(0, static_cast<int>(Cvar_VariableValue("skill") + 0.5f), 3);
    M_Splitscreen_Resume();
}

// Returning from desk audio or map selection preserves the pending game setup.
extern "C" void M_Splitscreen_Resume()
{
    IN_DeactivateForMenu();
    key_dest     = key_menu;
    m_state      = m_splitscreen;
    m_entersound = true;
    if (VR_IsActive())
    {
        screen.showButtons = false;
    }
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
// there to type the filter", 2026-12-05): X shows or hides the keyboard for the filter's box (the list's own X: the
// other filter panels'); while it shows, A is the menu cursor's (a key of the keyboard under it: vr_menuui
// VR_MenuPadKey) and B hides it (bugs1207; a second B: the list's as before).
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
    if (key == PadB && VR_ListFilterPadKeyboard())
    {
        M_Keydown(K_BBUTTON, false); // (bugs1207: B hides the keyboard first: vr_menu_filter.inc filterKeyboardBack)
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
            screen.showButtons = !VR_IsActive() && !screen.showButtons;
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
    // Players: seat 1 the keyboard and mouse, the others the controllers that joined (or how to join); their tiles
    VR_MenuDrawSectionHeader(160, splitLay.playersY + splitLay.hdr - 8, "Players");
    if (VR_IsActive())
    {
        const int y = splitLay.playersY + splitLay.hdr + 5;
        M_PrintWhite(24, y, "Player 1   VR headset");
        M_PrintWhite(24, y + 12, "Player 2   Desktop window");
        M_Print(24, y + 26, "Use the keyboard and mouse or a pad");
        M_Print(24, y + 36, "on the desktop to play together.");
    }
    else
    {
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
    }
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
        if (!VR_IsActive())
        {
            const SplitBox& pics = splitLay.choice[RowLayout][0];
            splitDrawLabel(RowLayout, "Layout", pics.y0, pics.y1 - pics.y0);
            splitDrawLayouts();
        }
        if (VR_IsActive())
            splitDrawButton(RowLayout, "Desk Player Audio");
        if (!screen.dm)
            splitDrawButton(RowCoop, "Co-op Settings");
        splitDrawButton(RowStart, qvr::svstatus::local().active ? "Start a New Game" : "Start Game");
        if (localMpGame())
        {
            splitDrawButton(RowBack, "Back to the Game");
        }
    }

    if (VR_IsActive())
    {
        return;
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
