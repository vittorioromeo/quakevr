// vr_seatmenu.cpp -- splitscreen phase 9 (docs/vr-port/SPLITSCREEN.md): menus per seat.
//
// His answer (section 7, question 4): customizable; by default in coop opening the menu pauses the game and only seat 1
// opens the full menu, the other seats their own small menu. So:
//   - seat 1 (index 0: the keyboard and mouse, and the pad no seat has) has the full menu and the console, as always
//     (key_dest is his);
//   - a seat 2-4's Start opens its seat menu, drawn in its tile and driven by its own pad only (keys.c routes a seat's
//     keys by Key_SeatDest: its seat menu, or the game; never the full menu or the console): Resume, Look Sensitivity
//     and Invert Look (the seat's own, on its stick), Controls (its pad's buttons), Controller Bindings (split20: the
//     Controller Bindings screen for its own pad's bindings, vr_bindsetup.cpp, in its tile), Leave Seat (asked twice);
//   - scr_splitmenu (archived, default 0): 1 gives every seat's Start the full menu (one menu, as before phase 9);
//   - scr_splitpause (archived, default 1): a menu open (seat 1's full menu or any seat menu) holds the local game while
//     more than one seat plays: 0 never, 1 in coop (deathmatch runs on), 2 in coop and deathmatch. Only a game of local
//     players pauses (a network player in it: no pause).
// One seat in play: nothing here acts (Key_SeatDest is key_dest, no pause, the look exactly as before).
//
// vr_seat_menu_test (Misc/quakevr/seat_menu_test.sh: coop and deathmatch): the full menu by pad 1 with one seat; seat 2's
// Start opens its seat menu (not the full menu), its pad drives it (cursor, sensitivity, invert), its stick walks no one
// while it is open; seat 1's pad opens the full menu meanwhile and each pad drives its own seat's menu; the pause by mode
// and option; the console stays seat 1's; scr_splitmenu 1 gives seat 2 the full menu; Leave Seat. Verdict
// "seat_menu_test: N passed, M failed".
#include "vr_seat.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include "vr_bindpanel.hpp"
#include "vr_bindsetup.hpp"
#include "vr_engine.hpp"
#include "vr_backend.hpp" // HAND_OFF / HAND_MAIN
#include "vr_flatholster.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_cvars.hpp"
#include "vr_menu.hpp"
#include "vr_mpavatar.hpp"
#include "vr_testkit.hpp"
#include "vr_visor.hpp"

#include <SDL.h>

cvar_t scr_splitmenu = {"scr_splitmenu", "0", CVAR_ARCHIVE};   // 0: seats 2-4 open their seat menu; 1: the full menu
cvar_t scr_splitpause = {"scr_splitpause", "1", CVAR_ARCHIVE}; // a menu holds the game: 0 never, 1 coop, 2 coop and dm

namespace qvr::seat
{

namespace
{

enum Item
{
    ItemResume,
    ItemSens,
    ItemInvert,
    ItemControls,
    ItemBindings, // split20: the Controller Bindings screen, the seat's own (bindsetup::openInSeat)
    ItemCustomize, // splitmenu: the seat's own look (its name, colours, Player Appearance: vr_seatlook.cpp)
    ItemLeave,
    ItemCount
};

constexpr float sensStep = 0.25f;
constexpr float sensMin = 0.25f;
constexpr float sensMax = 4.f;

struct SeatMenuState
{
    bool open = false;
    int cursor = ItemResume;
    bool controls = false;     // the Controls page shown
    bool bindings = false;     // split20: the seat's Controller Bindings screen shown (its pad drives it)
    bool confirmLeave = false; // Leave Seat asked once: A again leaves, anything else not
    bool customize = false;    // splitmenu: the Customize page shown
    int lookCursor = 0;        // its row (LookRow, then the Player Appearance page's settings)
    int lookTop = 0;           // its first row shown
    bool nameEdit = false;     // its name being spelled (the d-pad: up/down the last letter, right one more, left one less)
    char name[16]{};
    bool leaveArmed = false;   // A pressed on the question: the seat leaves on its release (no press carried to seat 1)
    float lookScale = 1.f;     // the seat's stick look sensitivity (its own; phase 12's profiles take the cvars)
    bool invertLook = false;   // its own invert, on top of joy_invert
};

[[nodiscard]] SeatMenuState& stateOf(const int s)
{
    return part<SeatMenuState>(at(s), Part::SeatMenu);
}

[[nodiscard]] bool seatMenus()
{
    return scr_splitmenu.value == 0.f && inPlay() > 1;
}

void shut(SeatMenuState& m)
{
    m.open = false;
    m.controls = false;
    m.bindings = false;
    m.customize = false;
    m.nameEdit = false;
    m.confirmLeave = false;
    m.leaveArmed = false;
}

void openMenu(const int s)
{
    SeatMenuState& m = stateOf(s);
    shut(m);
    m.open = true;
    m.cursor = ItemResume;
    CL_ReleaseMoveButtons(); // (the current seat's: what it held lets go, as the full menu does)
}

[[nodiscard]] bool isKey(const int key, const int a, const int b)
{
    return key == a || key == b;
}

// ---- splitmenu (item 11): the Customize page, the seat's own look --------------------------------------------------
// Its name, its shirt and pants colours, then every setting of VR Settings > Player Appearance (and its Ranger Head
// page), the page's own rows (menu::seatLook*), then "Same As Seat 1" (seat_look_reset). A change is the seat's own at
// once (vr_seatlook.cpp: set while the seat is current) and its client sends it as any player's.
enum LookRow
{
    LookName,
    LookShirt,
    LookPants,
    LookFirstSetting
};
constexpr int lookRowsShown = 14;
constexpr char nameLetters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -_.";
constexpr int nameMost = 15; // (the server's: Host_Name_f)

[[nodiscard]] int lookRowCount()
{
    return LookFirstSetting + menu::seatLookCount() + 1; // (the last: Same As Seat 1)
}

[[nodiscard]] int colourOf(const bool shirt)
{
    const int c = static_cast<int>(cl_color.value);
    return shirt ? (c >> 4) & 15 : c & 15;
}

// The seat's colours (as its "color" command: its own, forwarded to the server for its player)
void setColours(const int shirt, const int pants)
{
    Cmd_ExecuteString(va("color %d %d\n", shirt, pants), src_command);
}

void lookChange(SeatMenuState& m, const int dir)
{
    const int row = m.lookCursor;
    if(row == LookShirt || row == LookPants)
    {
        int shirt = colourOf(true), pants = colourOf(false);
        int& c = row == LookShirt ? shirt : pants;
        c = (c + dir + 14) % 14; // (Quake's 14 colours: the setup menu's)
        setColours(shirt, pants);
    }
    else if(row >= LookFirstSetting && row < lookRowCount() - 1)
    {
        menu::seatLookChange(row - LookFirstSetting, dir);
    }
}

void lookNameKey(SeatMenuState& m, const int key, const bool back, const bool enter)
{
    const int len = static_cast<int>(ZA_STRLEN(m.name));
    if(enter && len > 0)
    {
        Cmd_ExecuteString(va("name \"%s\"\n", m.name), src_command); // (its own: forwarded for its player)
        m.nameEdit = false;
        return;
    }
    if(back)
    {
        m.nameEdit = false;
        return;
    }
    const int letters = static_cast<int>(ZA_STRLEN(nameLetters));
    if((isKey(key, K_UPARROW, K_DPAD_UP) || isKey(key, K_DOWNARROW, K_DPAD_DOWN)) && len > 0)
    {
        int i = 0;
        while(i < letters && nameLetters[i] != m.name[len - 1])
        {
            i++;
        }
        const int dir = isKey(key, K_UPARROW, K_DPAD_UP) ? 1 : -1;
        m.name[len - 1] = nameLetters[(i % letters + dir + letters) % letters];
    }
    else if(isKey(key, K_RIGHTARROW, K_DPAD_RIGHT) && len < nameMost)
    {
        m.name[len] = len > 0 ? m.name[len - 1] : 'a';
        m.name[len + 1] = 0;
    }
    else if(isKey(key, K_LEFTARROW, K_DPAD_LEFT) && len > 0)
    {
        m.name[len - 1] = 0;
    }
}

void lookKey(const int s, SeatMenuState& m, const int key, const bool back, const bool enter)
{
    if(m.nameEdit)
    {
        lookNameKey(m, key, back, enter);
        return;
    }
    const int count = lookRowCount();
    if(back)
    {
        m.customize = false;
        return;
    }
    if(isKey(key, K_UPARROW, K_DPAD_UP) || isKey(key, K_DOWNARROW, K_DPAD_DOWN))
    {
        m.lookCursor = (m.lookCursor + (isKey(key, K_UPARROW, K_DPAD_UP) ? count - 1 : 1)) % count;
        m.lookTop = za::max(za::min(m.lookTop, m.lookCursor), m.lookCursor - lookRowsShown + 1);
        return;
    }
    const bool left = isKey(key, K_LEFTARROW, K_DPAD_LEFT);
    if(!left && !isKey(key, K_RIGHTARROW, K_DPAD_RIGHT) && !enter)
    {
        return;
    }
    if(m.lookCursor == LookName)
    {
        if(enter)
        {
            CL_SeatName(s, m.name, sizeof(m.name));
            m.nameEdit = true;
        }
        return;
    }
    if(m.lookCursor == count - 1)
    {
        if(enter)
        {
            lookReset(s); // (seat 1's look again: its name with the seat's number, his colours)
            char name[32];
            CL_SeatName(s, name, sizeof(name));
            Cmd_ExecuteString(va("name \"%s\"\n", name), src_command);
            setColours(colourOf(true), colourOf(false));
            lookReset(s); // (those two sends set them as its own: followed again)
        }
        return;
    }
    lookChange(m, left ? -1 : 1);
}

void menuKeyDown(const int s, const int key)
{
    SeatMenuState& m = stateOf(s);
    const bool back = isKey(key, K_ESCAPE, K_BBUTTON);
    const bool enter = isKey(key, K_ENTER, K_ABUTTON) || key == K_KP_ENTER;
    if(m.bindings)
    {
        m.bindings = bindsetup::seatKey(key); // (the seat's own bindings; Back returns here)
        return;
    }
    if(m.customize)
    {
        lookKey(s, m, key, back, enter); // (splitmenu: the seat's own look)
        return;
    }
    if(m.controls)
    {
        if(back || enter)
        {
            m.controls = false;
        }
        return;
    }
    if(m.confirmLeave)
    {
        if(enter)
        {
            m.leaveArmed = true; // (on the release: VR_SeatMenuKey)
        }
        else
        {
            m.confirmLeave = false;
        }
        return;
    }
    if(back)
    {
        shut(m);
        return;
    }
    if(isKey(key, K_UPARROW, K_DPAD_UP))
    {
        m.cursor = (m.cursor + ItemCount - 1) % ItemCount;
    }
    else if(isKey(key, K_DOWNARROW, K_DPAD_DOWN))
    {
        m.cursor = (m.cursor + 1) % ItemCount;
    }
    else if(isKey(key, K_LEFTARROW, K_DPAD_LEFT) || isKey(key, K_RIGHTARROW, K_DPAD_RIGHT) || enter)
    {
        const int dir = isKey(key, K_LEFTARROW, K_DPAD_LEFT) ? -1 : 1;
        switch(m.cursor)
        {
            case ItemResume:
                if(enter)
                {
                    shut(m);
                }
                break;
            case ItemSens:
                m.lookScale += static_cast<float>(dir) * sensStep;
                m.lookScale = m.lookScale > sensMax ? (enter ? sensMin : sensMax) : m.lookScale < sensMin ? sensMin : m.lookScale;
                break;
            case ItemInvert: m.invertLook = !m.invertLook; break;
            case ItemControls:
                if(enter)
                {
                    m.controls = true;
                }
                break;
            case ItemBindings:
                if(enter)
                {
                    m.bindings = bindsetup::openInSeat();
                }
                break;
            case ItemCustomize:
                if(enter)
                {
                    m.customize = true;
                    m.nameEdit = false;
                }
                break;
            case ItemLeave:
                if(enter)
                {
                    m.confirmLeave = true;
                }
                break;
            default: break;
        }
    }
}

void drawItem(const int y, const char* label, const char* value, const bool selected)
{
    M_Print(88, y, label);
    if(value)
    {
        M_PrintWhite(232, y, value);
    }
    if(selected)
    {
        M_DrawCharacter(76, y, 12 + (static_cast<int>(realtime * 4) & 1));
    }
}

// `text` at (x, y), cut to `chars` characters
void printCut(const int x, const int y, const char* text, const int chars, const bool white)
{
    char buf[32];
    q_strlcpy(buf, text, static_cast<size_t>(za::min(static_cast<int>(sizeof(buf)), chars + 1)));
    white ? M_PrintWhite(x, y, buf) : M_Print(x, y, buf);
}

// splitmenu: the Customize page (lookKey's rows), as many as fit, the cursor's in view
void drawLook(const int s, const SeatMenuState& m)
{
    M_DrawTextBox(8, 20, 36, 19);
    M_PrintWhite(24, 30, va("seat %d: customize", s + 1));
    const int count = lookRowCount();
    for(int i = 0; i < lookRowsShown && m.lookTop + i < count; i++)
    {
        const int row = m.lookTop + i;
        const int y = 44 + i * 9;
        char value[32] = "";
        const char* label = "";
        if(row == LookName)
        {
            label = "Name";
            if(m.nameEdit)
            {
                q_snprintf(value, sizeof(value), "%s%c", m.name, (static_cast<int>(realtime * 4) & 1) ? '_' : ' ');
            }
            else
            {
                CL_SeatName(s, value, sizeof(value));
            }
        }
        else if(row == LookShirt || row == LookPants)
        {
            label = row == LookShirt ? "Shirt Colour" : "Pants Colour";
            q_snprintf(value, sizeof(value), "%d", colourOf(row == LookShirt));
        }
        else if(row == count - 1)
        {
            label = "Same As Seat 1";
        }
        else
        {
            label = menu::seatLookLabel(row - LookFirstSetting);
            menu::seatLookText(row - LookFirstSetting, value, sizeof(value));
        }
        printCut(24, y, label, 21, false);
        printCut(200, y, value, 13, true);
        if(row == m.lookCursor)
        {
            M_DrawCharacter(14, y, 12 + (static_cast<int>(realtime * 4) & 1));
        }
    }
    M_Print(24, 44 + lookRowsShown * 9 + 2, m.nameEdit ? "d-pad: spell  A: done  B: cancel" : "A, left/right: change  B: back");
}

void drawMenu(const int s, const SeatMenuState& m)
{
    GL_SetCanvas(CANVAS_MENU);
    if(m.bindings && bindsetup::seatScreenOpen())
    {
        bindsetup::seatDraw(); // (the seat's current: its own bindings, its pad's picture)
        return;
    }
    if(m.customize)
    {
        drawLook(s, m); // (splitmenu)
        return;
    }
    if(m.controls)
    {
        // split11: the seat's controller layout (split21 labels: seat::padRows, what each button really does for this
        // seat: its flat keys, its own buttons included, else its binds), the alt layer's (Back held) beside it
        PadRow main[16], alt[16];
        const int count = padRows(main, 16, false, false);
        const int altCount = padRows(alt, 16, false, true);
        M_DrawTextBox(8, 20, 36, 19);
        M_PrintWhite(24, 30, va("seat %d: controls", s + 1));
        for(int i = 0; i < count; i++)
        {
            printCut(16, 44 + i * 8, main[i].name, 6, true);
            printCut(64, 44 + i * 8, main[i].action, 12, false);
        }
        M_PrintWhite(168, 44, "With Back held:");
        for(int i = 0; i < altCount; i++)
        {
            printCut(168, 56 + i * 8, alt[i].name, 6, true);
            printCut(216, 56 + i * 8, alt[i].action, 11, false);
        }
        M_Print(168, 172, "B: back");
        return;
    }
    M_DrawTextBox(64, 48, 24, 12);
    M_PrintWhite(80, 60, va("seat %d", s + 1));
    drawItem(76, "Resume", nullptr, m.cursor == ItemResume);
    drawItem(88, "Look Sensitivity", va("x%.2f", static_cast<double>(m.lookScale)), m.cursor == ItemSens);
    drawItem(100, "Invert Look", m.invertLook ? "on" : "off", m.cursor == ItemInvert);
    drawItem(112, "Controls", nullptr, m.cursor == ItemControls);
    drawItem(124, "Controller Bindings", nullptr, m.cursor == ItemBindings);
    drawItem(136, "Customize", nullptr, m.cursor == ItemCustomize);
    drawItem(148, "Leave Seat", nullptr, m.cursor == ItemLeave);
    if(m.confirmLeave)
    {
        M_PrintWhite(80, 164, "leave? A: yes  B: no");
    }
    else if(VR_SeatMenusPause())
    {
        M_Print(80, 164, "the game is paused");
    }
}

int lookDraws = 0; // seat-shared: splitmenu: seat menus drawn in the menus' look (vr_seat_look_test)

// The seat whose menu holds the game (for the other tiles' note; -1: seat 1's full menu or none).
[[nodiscard]] int holdingSeat()
{
    for(int s = 1; s < maxSeats; s++)
    {
        if(plays(s) && stateOf(s).open)
        {
            return s;
        }
    }
    return -1;
}

void menuCommand_f()
{
    const int s = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) - 1 : -1;
    if(s < 1 || s >= maxSeats || !plays(s))
    {
        Con_Printf("seat_menu <2-%d> : that seat's own menu opened or shut (its Start; a seat that plays)\n", maxSeats);
        return;
    }
    if(stateOf(s).open)
    {
        shut(stateOf(s));
        return;
    }
    const Scope in(at(s));
    openMenu(s);
}

} // namespace

void closeMenu(const int i)
{
    if(i > 0 && i < maxSeats)
    {
        shut(stateOf(i));
    }
}

} // namespace qvr::seat

extern "C" int VR_SeatMenusOn()
{
    return qvr::seat::seatMenus() ? 1 : 0;
}

extern "C" int VR_SeatMenuIsOpen(const int seat)
{
    using namespace qvr::seat;
    return seat > 0 && seat < maxSeats && plays(seat) && stateOf(seat).open ? 1 : 0;
}

extern "C" void VR_SeatMenuToggle()
{
    using namespace qvr::seat;
    const int s = current().index;
    if(s <= 0 || !plays(s))
    {
        return;
    }
    if(stateOf(s).open)
    {
        shut(stateOf(s));
    }
    else
    {
        openMenu(s);
    }
}

extern "C" void VR_SeatMenuKey(const int key, const int down)
{
    using namespace qvr::seat;
    const int s = current().index;
    if(s <= 0 || !plays(s))
    {
        return;
    }
    SeatMenuState& m = stateOf(s);
    if(down)
    {
        menuKeyDown(s, key);
        return;
    }
    if(m.leaveArmed && (isKey(key, K_ENTER, K_ABUTTON) || key == K_KP_ENTER))
    {
        shut(m);
        Cbuf_AddText(va("seat_leave %d\n", s + 1)); // (vr_seatplay.cpp's leave, as the console's)
    }
}

extern "C" void VR_SeatMenuDraw()
{
    using namespace qvr::seat;
    const int s = current().index;
    // splitmenu (item 8): in the menus' look, seat 1's (M_BeginMenuLook: Quake VR: UNLEASHED's red, the text's outline)
    if(s > 0 && seatMenus() && plays(s) && stateOf(s).open)
    {
        const qboolean was = M_BeginMenuLook();
        lookDraws++;
        drawMenu(s, stateOf(s));
        M_EndMenuLook(was);
        return;
    }
    if(VR_SeatMenusPause())
    {
        const int h = holdingSeat();
        const char* line = h > 0 ? va("paused: seat %d's menu", h + 1) : "paused";
        const qboolean was = M_BeginMenuLook();
        GL_SetCanvas(CANVAS_MENU);
        M_PrintWhite(160 - 4 * static_cast<int>(ZA_STRLEN(line)), 8, line);
        M_EndMenuLook(was);
    }
}

extern "C" int VR_SeatMenusPause()
{
    using namespace qvr::seat;
    if(inPlay() < 2 || !sv.active || !svs.clients || svs.maxclients < 2)
    {
        return 0;
    }
    const int mode = static_cast<int>(scr_splitpause.value);
    if(mode <= 0 || (deathmatch.value != 0.f && mode < 2))
    {
        return 0;
    }
    bool open = key_dest == key_menu; // (seat 1's full menu, or any seat's with scr_splitmenu 1)
    for(int s = 1; s < maxSeats && !open; s++)
    {
        open = seatMenus() && plays(s) && stateOf(s).open;
    }
    if(!open)
    {
        return 0;
    }
    for(int i = 0; i < svs.maxclients; i++)
    {
        const client_t& c = svs.clients[i];
        if(c.active && c.netconnection && !NET_QSocketIsLocal(c.netconnection))
        {
            return 0; // (a network player in the game: it runs on for him)
        }
    }
    return 1;
}

extern "C" float VR_SeatLookScale()
{
    using namespace qvr::seat;
    const int s = current().index;
    return s > 0 ? stateOf(s).lookScale : 1.f;
}

extern "C" int VR_SeatInvertLook()
{
    using namespace qvr::seat;
    const int s = current().index;
    return s > 0 && stateOf(s).invertLook ? 1 : 0;
}

// ---- vr_seat_menu_test ----------------------------------------------------------------------------------------------

namespace qvr::seat
{

namespace
{

// seat-shared: vr_seat_menu_test's own state machine
struct MenuTest
{
    testkit::Tally tally;
    bool on = false;
    int stage = 0;
    int frames = 0;      // in this stage (its give-up)
    int wait = 0;        // frames before the next stage (a press's down and up, a counted hold)
    int releasePad = -1; // the pad whose button lets go during the wait
    int releaseButton = -1;
    double svTime = 0.0; // the server's time when a hold started
    vec3_t origin{};     // seat 2's player where its stick was pushed
    bool dm = false;
} menuTest;

constexpr int seatPad = 0;          // the mock pad that joins seat 2
constexpr int hostPad = 1;          // the mock pad that drives seat 1 once seat 2 plays
constexpr int holdFrames = 12;      // a counted hold for the pause's checks (the server's time held or not)
constexpr int stageFrames = 1440;   // a stage's give-up (20 s of game time): a FAIL "timed out"

bool mcheck(const bool ok, const char* what)
{
    if(menuTest.tally.check(ok, "seat_menu_test", what))
    {
        Con_Printf("seat_menu_test: PASS %s\n", what);
    }
    return ok;
}

void press(const int pad, const int button)
{
    IN_MockPadButton(pad, button, true);
    menuTest.releasePad = pad;
    menuTest.releaseButton = button;
    menuTest.wait = 4;
}

void hold(const int frames)
{
    menuTest.svTime = sv.qcvm.time;
    menuTest.wait = frames;
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] edict_t* seatPlayer(const int s)
{
    for(int i = 0; sv.active && svs.clients && i < svs.maxclients; i++)
    {
        if(svs.clients[i].active && svs.clients[i].netconnection &&
            NET_QSocketLocalSeat(svs.clients[i].netconnection) == s)
        {
            return svs.clients[i].edict;
        }
    }
    return nullptr;
}

[[nodiscard]] keydest_t destOf(const int s)
{
    const Scope in(at(s));
    return Key_SeatDest();
}

void finish()
{
    MenuTest& t = menuTest;
    for(int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; b++)
    {
        IN_MockPadButton(seatPad, b, false);
        IN_MockPadButton(hostPad, b, false);
    }
    IN_MockPadAxes(seatPad, 0.f, 0.f, 0.f, 0.f);
    Cvar_Set("scr_splitmenu", "0");
    Cvar_Set("scr_splitpause", "1");
    if(plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(seatPad, false);
    IN_MockPad(hostPad, false);
    if(key_dest == key_menu)
    {
        key_dest = key_game;
    }
    t.on = false;
    t.tally.verdict("seat_menu_test");
}

void next()
{
    menuTest.stage++;
    menuTest.frames = 0;
}

[[nodiscard]] bool held()
{
    return sv.qcvm.time == menuTest.svTime;
}

void testStage()
{
    MenuTest& t = menuTest;
    SeatMenuState& m = stateOf(1);
    switch(t.stage)
    {
        case 0: // the local game in play: one seat, pad 1's Start opens the full menu as before
            if(!sv.active || !signedOn(0))
            {
                return;
            }
            t.dm = deathmatch.value != 0.f;
            IN_MockPad(seatPad, true);
            mcheck(IN_PadSeat(seatPad) == 0 && !VR_SeatMenusOn(), "one seat: pad 1 drives seat 1, no seat menus");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 1:
            mcheck(key_dest == key_menu && !VR_SeatMenusPause(), "one seat: its Start opens the full menu (no splitscreen pause)");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 2:
            mcheck(key_dest == key_game, "one seat: Start again shuts it");
            Cbuf_AddText(va("seat_join %d\n", seatPad));
            next();
            return;
        case 3: // seat 2 in: its Start opens its own menu
            if(!signedOn(1))
            {
                return;
            }
            IN_MockPad(hostPad, true);
            mcheck(IN_PadSeat(seatPad) == 1 && IN_PadSeat(hostPad) == 0, "two seats: pad 1 drives seat 2, pad 2 seat 1");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 4:
            mcheck(m.open && m.cursor == ItemResume, "seat 2's Start opens seat 2's own menu");
            mcheck(key_dest == key_game && destOf(0) == key_game && destOf(1) == key_menu,
                "the full menu stays shut: seat 1 plays, seat 2's keys go to its menu");
            hold(holdFrames);
            next();
            return;
        case 5:
            if(t.dm)
            {
                mcheck(!held() && !VR_SeatMenusPause(), va("deathmatch: the game runs on (server time +%.3f)", sv.qcvm.time - t.svTime));
            }
            else
            {
                mcheck(held() && VR_SeatMenusPause(), "coop: seat 2's menu pauses the game (server time held)");
            }
            press(seatPad, SDL_CONTROLLER_BUTTON_DPAD_DOWN);
            next();
            return;
        case 6:
            mcheck(m.cursor == ItemSens, "seat 2's d-pad moves its cursor");
            press(seatPad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
            next();
            return;
        case 7:
            mcheck(za::fabs(m.lookScale - 1.25f) < 0.001f, va("seat 2's look sensitivity up (x%.2f)", static_cast<double>(m.lookScale)));
            {
                const Scope in(at(1));
                mcheck(za::fabs(VR_SeatLookScale() - 1.25f) < 0.001f, "the stick's look scale is seat 2's");
            }
            mcheck(VR_SeatLookScale() == 1.f && !VR_SeatInvertLook(), "seat 1's look exactly as before (x1, not inverted)");
            press(seatPad, SDL_CONTROLLER_BUTTON_DPAD_DOWN);
            next();
            return;
        case 8:
            press(seatPad, SDL_CONTROLLER_BUTTON_A);
            next();
            return;
        case 9:
        {
            mcheck(m.invertLook && m.open, "seat 2's A toggles its Invert Look");
            edict_t* p = seatPlayer(1);
            if(p)
            {
                VectorCopy(p->v.origin, t.origin);
            }
            IN_MockPadAxes(seatPad, 0.f, -1.f, 0.f, 0.f); // (the stick forward while its menu is open)
            hold(holdFrames * 3);
            next();
            return;
        }
        case 10:
        {
            edict_t* p = seatPlayer(1);
            const float d = p ? za::sqrt((p->v.origin[0] - t.origin[0]) * (p->v.origin[0] - t.origin[0]) +
                                          (p->v.origin[1] - t.origin[1]) * (p->v.origin[1] - t.origin[1]))
                              : -1.f;
            IN_MockPadAxes(seatPad, 0.f, 0.f, 0.f, 0.f);
            mcheck(p && d < 1.f, va("seat 2's stick walks no one while its menu is open (%.1f units)", static_cast<double>(d)));
            mcheck(m.cursor == ItemSens && key_dest == key_game,
                va("its stick's up arrow moves its own menu's cursor (to %d), not seat 1's", m.cursor));
            press(hostPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        }
        case 11:
            mcheck(key_dest == key_menu && m.open, "seat 1's pad opens the full menu; seat 2's menu stays its own");
            press(seatPad, SDL_CONTROLLER_BUTTON_DPAD_DOWN);
            next();
            return;
        case 12:
            mcheck(m.cursor == ItemInvert && key_dest == key_menu, "pad 1's d-pad drives seat 2's menu under the full menu");
            press(hostPad, SDL_CONTROLLER_BUTTON_DPAD_DOWN);
            next();
            return;
        case 13:
            mcheck(m.cursor == ItemInvert && key_dest == key_menu, "pad 2's d-pad (seat 1's) leaves seat 2's menu alone");
            press(seatPad, SDL_CONTROLLER_BUTTON_B);
            next();
            return;
        case 14:
            mcheck(!m.open && key_dest == key_menu, "seat 2's B shuts its menu only");
            mcheck(VR_SeatMenusPause() == (t.dm ? 0 : 1), t.dm ? "deathmatch: seat 1's menu doesn't pause" : "coop: seat 1's full menu pauses");
            press(hostPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 15:
            mcheck(key_dest == key_game && !VR_SeatMenusPause(), "seat 1's Start shuts the full menu: no pause");
            hold(holdFrames);
            next();
            return;
        case 16:
            mcheck(!held(), "the game runs again");
            {
                const Scope in(at(1));
                Con_ToggleConsole_f();
            }
            mcheck(key_dest == key_game, "the console stays seat 1's (seat 2's toggleconsole does nothing)");
            Cvar_Set("scr_splitpause", t.dm ? "2" : "0");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 17:
            mcheck(m.open, "seat 2's menu again");
            hold(holdFrames);
            next();
            return;
        case 18:
            if(t.dm)
            {
                mcheck(held() && VR_SeatMenusPause(), "scr_splitpause 2: deathmatch pauses too");
            }
            else
            {
                mcheck(!held() && !VR_SeatMenusPause(), "scr_splitpause 0: coop runs on");
            }
            Cvar_Set("scr_splitpause", "1");
            press(seatPad, SDL_CONTROLLER_BUTTON_B);
            next();
            return;
        case 19:
            mcheck(!m.open, "B shuts it");
            Cvar_Set("scr_splitmenu", "1");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 20:
            mcheck(key_dest == key_menu && !m.open, "scr_splitmenu 1: seat 2's Start opens the full menu (as before phase 9)");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 21:
            mcheck(key_dest == key_game, "and shuts it");
            Cvar_Set("scr_splitmenu", "0");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 22: // the picture: seat 2's menu in its tile
            mcheck(m.open, "seat 2's menu for the picture");
            Cbuf_AddText("screenshot\n"); // (screenshots/: run.sh -Out composes it)
            t.wait = 3;
            next();
            return;
        case 23:
            press(seatPad, SDL_CONTROLLER_BUTTON_DPAD_UP); // (from Resume, up wraps to Leave Seat)
            next();
            return;
        case 24:
            mcheck(m.cursor == ItemLeave, "up from Resume: Leave Seat");
            press(seatPad, SDL_CONTROLLER_BUTTON_A);
            next();
            return;
        case 25:
            mcheck(m.confirmLeave && plays(1), "Leave Seat asks first");
            press(seatPad, SDL_CONTROLLER_BUTTON_A);
            next();
            return;
        case 26:
            if(plays(1))
            {
                return;
            }
            mcheck(IN_PadSeat(seatPad) < 0 && key_dest == key_game && !VR_SeatMenusOn(), // (split11: the pad that left drives no seat)
                "A again: seat 2 leaves, its pad drives no seat (its Start or A joins), no menu open");
            finish();
            return;
        default: finish(); return;
    }
}

void registerTestCommand_f()
{
    menuTest = MenuTest{};
    menuTest.on = true;
    Con_Printf("seat_menu_test: started\n");
}

} // namespace

void menuTestFrame()
{
    MenuTest& t = menuTest;
    if(!t.on)
    {
        return;
    }
    if(t.wait > 0)
    {
        t.wait--;
        if(t.wait == 2 && t.releasePad >= 0)
        {
            IN_MockPadButton(t.releasePad, t.releaseButton, false);
            t.releasePad = -1;
        }
        return;
    }
    if(++t.frames > stageFrames)
    {
        mcheck(false, va("timed out (stage %d)", t.stage));
        finish();
        return;
    }
    testStage();
}

// ---- vr_seat_bind_test (split20) ------------------------------------------------------------------------------------
//
// Each seat's own controller bindings: seat 2 joins by mock pad 1, opens its seat menu (Start), goes down to Controller
// Bindings and opens it (A): its own screen, its pad's picture; X picks the selected button, the d-pad moves, X swaps the
// two. Seat 2's two bindings swapped, seat 1's pad bindings unchanged, seat 2's bindings panel shows the swap; B back to
// the seat menu, B shuts it; then "writeconfig seatbind_test" (quakevr/seatbind_test.cfg). `vr_seat_bind_test check`
// (the next run, after "exec seatbind_test.cfg": a restart): the config's seat_bind lines read, seat 2 joins again and
// gets them: against a fresh join's copy (seat 3's), exactly two pad buttons differ, swapped. Verdict "seat_bind_test: N
// passed, M failed" (Misc/quakevr/seat_bind_test.sh runs both).

namespace
{

// seat-shared: vr_seat_bind_test's own state machine
struct BindTest
{
    testkit::Tally tally;
    bool on = false;
    bool checkRun = false; // the second run: the saved bindings read back
    int stage = 0;
    int frames = 0;
    int wait = 0;
    int releaseButton = -1;
    int keyA = -1, keyB = -1;
    za::String bindA, bindB;
    za::String host[MAX_KEYS]; // seat 1's pad bindings as the test began
    za::String panelBefore[bindpanel::maxRows]; // seat 2's panel rows before the swap
    int panelCount = 0;
} bindTest;

bool bcheck(const bool ok, const char* what)
{
    if(bindTest.tally.check(ok, "seat_bind_test", what))
    {
        Con_Printf("seat_bind_test: PASS %s\n", what);
    }
    return ok;
}

void bpress(const int button)
{
    IN_MockPadButton(seatPad, button, true);
    bindTest.releaseButton = button;
    bindTest.wait = 4;
}

[[nodiscard]] bool isPadKey(const int k)
{
    return (Key_GetDeviceMaskForKeynum(k) & KDM_GAMEPAD) != 0;
}

// What seat s's button k does as its Controller Bindings screen shows it (flatscreen play, padflat): the flat key that
// has it (the seat's own buttons: split21's seat_flatkey), else its bind.
[[nodiscard]] const char* bindOf(const int s, const int k)
{
    if(k < 0)
    {
        return "";
    }
    {
        const Scope as{at(s)};
        for(const cvar_t* c : flatplay::keyCvars())
        {
            if(flatplay::keyIs(*c, k))
            {
                return c->name;
            }
        }
    }
    const char* b = Key_SeatOf(s)->bindings[k];
    return b ? b : "";
}

void bfinish()
{
    for(int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; b++)
    {
        IN_MockPadButton(seatPad, b, false);
    }
    if(plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(seatPad, false);
    bindTest.on = false;
    bindTest.tally.verdict("seat_bind_test");
}

void bnext()
{
    bindTest.stage++;
    bindTest.frames = 0;
}

// seat `s`'s bindings panel rows (its own pad's buttons and their actions), as "button=action" texts: how many
int panelRows(const int s, za::String (&out)[bindpanel::maxRows])
{
    const Scope in(at(s));
    gadget::BindPanelRow r[bindpanel::maxRows];
    const int n = bindpanel::rows(r, bindpanel::maxRows);
    for(int i = 0; i < n; i++)
    {
        out[i] = va("%s=%s", r[i].keys[0], r[i].action);
    }
    return n;
}

// seat 2's panel now against before the swap: the same rows but two, whose actions changed places
[[nodiscard]] bool panelSwapped()
{
    za::String now[bindpanel::maxRows];
    const int n = panelRows(1, now);
    int diff[3] = {-1, -1, -1};
    int d = 0;
    for(int i = 0; i < n && n == bindTest.panelCount; i++)
    {
        if(!(now[i] == bindTest.panelBefore[i]))
        {
            diff[za::min(d, 2)] = i;
            d++;
        }
    }
    Con_Printf("seat_bind_test: panel %d rows (before %d), %d changed%s%s%s%s\n", n, bindTest.panelCount, d,
        d > 0 ? ": " : "", d > 0 ? now[diff[0]].cStr() : "", d > 1 ? ", " : "", d > 1 ? now[diff[1]].cStr() : "");
    return n > 0 && n == bindTest.panelCount && d == 2;
}

void bindEditStage()
{
    BindTest& t = bindTest;
    SeatMenuState& m = stateOf(1);
    switch(t.stage)
    {
        case 0:
            if(!sv.active || !signedOn(0))
            {
                return;
            }
            for(int k = 0; k < MAX_KEYS; k++)
            {
                t.host[k] = isPadKey(k) ? bindOf(0, k) : "";
            }
            bcheck(!bindsSaved(1), "a fresh run: seat 2 has no saved bindings");
            IN_MockPad(seatPad, true);
            Cbuf_AddText(va("seat_join %d\n", seatPad));
            bnext();
            return;
        case 1:
            if(!signedOn(1))
            {
                return;
            }
            bcheck(Key_SeatHasBindings(1), "seat 2 joined with its own bindings (seat 1's copied)");
            bpress(SDL_CONTROLLER_BUTTON_START);
            bnext();
            return;
        case 2:
            if(m.cursor != ItemBindings && m.open)
            {
                bpress(SDL_CONTROLLER_BUTTON_DPAD_DOWN);
                return;
            }
            bcheck(m.open && m.cursor == ItemBindings, "seat 2's menu: down to Controller Bindings");
            bpress(SDL_CONTROLLER_BUTTON_A);
            bnext();
            return;
        case 3:
        {
            const Scope in(at(1));
            bcheck(m.bindings && bindsetup::seatScreenOpen() && key_dest == key_game,
                "A opens seat 2's own Controller Bindings screen (in its tile; the full menu stays shut)");
            t.wait = 3; // (its tile draws it: the labels laid out)
            bnext();
            return;
        }
        case 4:
        {
            const Scope in(at(1));
            Cbuf_AddText("screenshot\n"); // (seat 2's screen in its tile: run.sh -Out composes it)
            t.keyA = bindsetup::cursorKey();
            t.bindA = bindOf(1, t.keyA);
            t.panelCount = panelRows(1, t.panelBefore);
            bpress(SDL_CONTROLLER_BUTTON_X);
            bnext();
            return;
        }
        case 5:
            bpress(SDL_CONTROLLER_BUTTON_DPAD_DOWN);
            bnext();
            return;
        case 6:
        {
            const Scope in(at(1));
            t.keyB = bindsetup::cursorKey();
            t.bindB = bindOf(1, t.keyB);
            bcheck(t.keyA >= 0 && t.keyB >= 0 && t.keyA != t.keyB && !(t.bindA == t.bindB),
                va("X picked %s (\"%s\"), the d-pad moved to %s (\"%s\")", Key_KeynumToString(t.keyA), t.bindA.cStr(),
                    t.keyB >= 0 ? Key_KeynumToString(t.keyB) : "-", t.bindB.cStr()));
            bpress(SDL_CONTROLLER_BUTTON_X);
            bnext();
            return;
        }
        case 7:
        {
            bcheck(t.bindB == bindOf(1, t.keyA) && t.bindA == bindOf(1, t.keyB), "X again: seat 2's two bindings swapped");
            int changed = 0;
            for(int k = 0; k < MAX_KEYS; k++)
            {
                changed += isPadKey(k) && !(t.host[k] == bindOf(0, k)) ? 1 : 0;
            }
            bcheck(changed == 0, va("seat 1's pad bindings unchanged (%d differ)", changed));
            bcheck(bindsSaved(1), "seat 2's bindings now its own (saved)");
            bcheck(panelSwapped(), "seat 2's bindings panel (its pad's buttons) shows the swap");
            bpress(SDL_CONTROLLER_BUTTON_B);
            bnext();
            return;
        }
        case 8:
            bcheck(!m.bindings && m.open, "B: back to seat 2's menu");
            bpress(SDL_CONTROLLER_BUTTON_B);
            bnext();
            return;
        case 9:
            bcheck(!m.open, "B again shuts it");
            Cbuf_AddText("writeconfig seatbind_test\n");
            Con_Printf("seat_bind_test: swapped %s and %s, written to seatbind_test.cfg\n", Key_KeynumToString(t.keyA),
                Key_KeynumToString(t.keyB));
            t.wait = 2;
            bnext();
            return;
        default: bfinish(); return;
    }
}

void bindCheckStage()
{
    BindTest& t = bindTest;
    switch(t.stage)
    {
        case 0:
            if(!sv.active || !signedOn(0))
            {
                return;
            }
            bcheck(bindsSaved(1) && !bindsSaved(2), "the restart read seat 2's saved bindings (and none for seat 3)");
            bcheck(!Key_SeatHasBindings(1), "seat 2 not yet joined: no bindings");
            IN_MockPad(seatPad, true);
            Cbuf_AddText(va("seat_join %d\n", seatPad));
            bnext();
            return;
        case 1:
        {
            if(!signedOn(1))
            {
                return;
            }
            const bool seat3Had = Key_SeatHasBindings(2);
            Key_SeatCopyBindings(2, 0); // (a fresh join's copy: seat 3, never saved)
            int diff[3] = {-1, -1, -1};
            int n = 0;
            for(int k = 0; k < MAX_KEYS; k++)
            {
                if(isPadKey(k) && ZA_STRCMP(bindOf(1, k), bindOf(2, k)))
                {
                    diff[za::min(n, 2)] = k;
                    n++;
                }
            }
            bcheck(n == 2 && !ZA_STRCMP(bindOf(1, diff[0]), bindOf(2, diff[1])) && !ZA_STRCMP(bindOf(1, diff[1]), bindOf(2, diff[0])),
                va("seat 2 joined with its saved bindings: %d pad buttons differ from a fresh join's (%s, %s), swapped", n,
                    diff[0] >= 0 ? Key_KeynumToString(diff[0]) : "-", diff[1] >= 0 ? Key_KeynumToString(diff[1]) : "-"));
            if(!seat3Had)
            {
                const Scope in(at(2));
                for(int k = 0; k < MAX_KEYS; k++)
                {
                    Key_SetBinding(k, nullptr);
                }
            }
            bfinish();
            return;
        }
        default: bfinish(); return;
    }
}

void bindTest_f()
{
    bindTest = BindTest{};
    bindTest.on = true;
    bindTest.checkRun = Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "check");
    Con_Printf("seat_bind_test: started%s\n", bindTest.checkRun ? " (check)" : "");
}

} // namespace

void bindTestFrame()
{
    BindTest& t = bindTest;
    if(!t.on)
    {
        return;
    }
    if(t.wait > 0)
    {
        t.wait--;
        if(t.wait == 2 && t.releaseButton >= 0)
        {
            IN_MockPadButton(seatPad, t.releaseButton, false);
            t.releaseButton = -1;
        }
        return;
    }
    if(++t.frames > stageFrames)
    {
        bcheck(false, va("timed out (stage %d)", t.stage));
        bfinish();
        return;
    }
    if(t.checkRun)
    {
        bindCheckStage();
    }
    else
    {
        bindEditStage();
    }
}

// ---- split21: vr_seat_split21_test (Misc/quakevr/seat_split21_test.sh) ------------------------------------------------
// The features of 11-27/28 each seat's own, flatscreen coop e1m1, seat 2 joined by a mock pad: its visor boots on its own
// (seat 1's stays up); both seats fire a shot and press R in the same frame: each its own procedural reload (its free hand,
// its trip counted once in its own state, a round seated in each); seat 2 takes a grenade from its back pouch into its off
// hand (vr_wheel_pick through its own connection): its hand holds it, seat 1's hands none. Verdict "seat_split21_test: N
// passed, M failed".
namespace
{
struct Split21Test
{
    testkit::Tally tally;
    bool on = false;
    int stage = 0;
    int frames = 0;
    float shells[2] = {0.f, 0.f}; // each seat's player's shells as R went down (the pouch's rounds come out of them)
} split21Test; // seat-shared: a test's own state

[[nodiscard]] float shellsOf(const int s)
{
    const edict_t* e = seatPlayer(s);
    return e ? e->v.ammo_shells : -1.f;
}

bool scheck(const bool ok, const char* what)
{
    if(split21Test.tally.check(ok, "seat_split21_test", what))
    {
        Con_Printf("seat_split21_test: PASS %s\n", what);
    }
    return ok;
}

void snext()
{
    split21Test.stage++;
    split21Test.frames = 0;
}

void sfinish()
{
    Cbuf_AddText("seat 1 -attack; seat 2 -attack\n");
    if(plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(seatPad, false);
    split21Test.on = false;
    split21Test.tally.verdict("seat_split21_test");
}

[[nodiscard]] bool bootedIn(const int s)
{
    const Scope in(at(s));
    return visor::active() && visor::booted();
}

[[nodiscard]] flatprocreload::Status reloadOf(const int s)
{
    const Scope in(at(s));
    return flatprocreload::status();
}

[[nodiscard]] bool freeHandBusy(const int s)
{
    const Scope in(at(s));
    return flatprocreload::busy(HAND_OFF);
}

[[nodiscard]] int grenadeIn(const int s, const int hand)
{
    const Scope in(at(s));
    return flatholster::handGrenade(hand);
}

constexpr int shotFrames = 36; // a shotgun's shot fired and its trigger let go (half a second at 72)

void split21Stage()
{
    Split21Test& t = split21Test;
    switch(t.stage)
    {
        case 0:
            if(!sv.active || !signedOn(0) || !bootedIn(0))
            {
                return; // (seat 1's visor up first)
            }
            Cbuf_AddText("vr_flat_holsters 0; vr_flat_autoreload 0; vr_flat_proc_reload 1; seat 1 god; seat 1 notarget\n");
            IN_MockPad(seatPad, true);
            Cbuf_AddText(va("seat_join %d\n", seatPad));
            snext();
            return;
        case 1:
            if(!signedOn(1))
            {
                return;
            }
            scheck(!bootedIn(1) && bootedIn(0), "seat 2 joined: its visor boots on its own, seat 1's stays up");
            Cbuf_AddText("seat 2 god; seat 2 notarget; seat 1 impulse 154; seat 2 impulse 154\n"); // (the shotguns)
            snext();
            return;
        case 2:
            if(!bootedIn(1))
            {
                return;
            }
            scheck(bootedIn(0), "seat 2's visor booted (seat 1's up all along)");
            Cbuf_AddText("seat 1 +attack; seat 2 +attack\n");
            snext();
            return;
        case 3:
            if(t.frames < shotFrames)
            {
                return;
            }
            t.shells[0] = shellsOf(0);
            t.shells[1] = shellsOf(1);
            Cbuf_AddText("seat 1 -attack; seat 2 -attack; seat 1 vr_mock_key r down; seat 2 vr_mock_key r down\n");
            snext();
            return;
        case 4:
            if(t.frames < 3)
            {
                return;
            }
            Cbuf_AddText("seat 1 vr_mock_key r up; seat 2 vr_mock_key r up\n");
            snext();
            return;
        case 5:
            if(!reloadOf(0).tripOn || !reloadOf(1).tripOn)
            {
                return;
            }
            scheck(freeHandBusy(0) && freeHandBusy(1), "both seats reload at once: each seat's off hand on its own trip");
            snext();
            return;
        case 6:
        {
            const flatprocreload::Status a = reloadOf(0), b = reloadOf(1);
            if(a.tripOn || b.tripOn)
            {
                return;
            }
            scheck(a.trips == 1 && b.trips == 1 && a.cancels == 0 && b.cancels == 0,
                va("each seat counted its own trip, none cancelled (seat 1 %d/%d, seat 2 %d/%d)", a.trips, a.cancels, b.trips, b.cancels));
            const float took0 = t.shells[0] - shellsOf(0), took1 = t.shells[1] - shellsOf(1);
            scheck(took0 >= 1.f && took1 >= 1.f, va("each seat's player took its own rounds from its pouch (seat 1 %.0f, seat 2 %.0f)",
                                                     static_cast<double>(took0), static_cast<double>(took1)));
            Cbuf_AddText("seat 2 give r 10; seat 2 cmd vr_wheel_pick 0 -5\n"); // (BACK POUCH into seat 2's off hand)
            snext();
            return;
        }
        case 7:
            if(grenadeIn(1, HAND_OFF) <= 0)
            {
                return;
            }
            scheck(grenadeIn(0, HAND_OFF) == 0 && grenadeIn(0, HAND_MAIN) == 0,
                va("seat 2 holds a grenade (kind %d), seat 1's hands none", grenadeIn(1, HAND_OFF)));
            sfinish();
            return;
        default: sfinish(); return;
    }
}

void split21Test_f()
{
    split21Test = Split21Test{};
    split21Test.on = true;
    Con_Printf("seat_split21_test: started (it runs once the map is up)\n");
}
} // namespace

void split21TestFrame()
{
    Split21Test& t = split21Test;
    if(!t.on)
    {
        return;
    }
    if(++t.frames > stageFrames)
    {
        for(int s = 0; s < 2; s++)
        {
            const flatprocreload::Status r = reloadOf(s);
            Con_Printf("seat_split21_test: seat %d: reload trips %d on %d seated %d cancels %d (%s); off hand grenade %d\n", s + 1,
                r.trips, r.tripOn ? 1 : 0, r.seated, r.cancels, r.lastCancel, grenadeIn(s, HAND_OFF));
        }
        scheck(false, va("timed out (stage %d)", t.stage));
        sfinish();
        return;
    }
    split21Stage();
}

// ---- split21 labels: vr_seat_padlabels_test (Misc/quakevr/seat_padlabels_test.sh) ------------------------------------
// The controller layout's labels show what each button really does (seat::padRows): the join screen's (a seat joining
// now) and seat 2's Controls page match padflat's layout (L3 the holster menu, the d-pad flashlight / grenade / throw /
// force grab, ...; Back the alt layer and its buttons); seat 2 moves the flashlight onto the d-pad's Down in its
// Controller Bindings (the screen's pick, bindsetup::bindButton): its Controls page shows it there, seat 1's layout and
// the join screen's stay as they were. Pictures: the join screen's layout, seat 2's Controls page before and after.
// Verdict "seat_padlabels_test: N passed, M failed".
namespace
{
struct PadLabelsTest
{
    testkit::Tally tally;
    bool on = false;
    int stage = 0;
    int frames = 0;
    int wait = 0;
} padLabelsTest; // seat-shared: a test's own state

bool lcheck(const bool ok, const char* what)
{
    if(padLabelsTest.tally.check(ok, "seat_padlabels_test", what))
    {
        Con_Printf("seat_padlabels_test: PASS %s\n", what);
    }
    return ok;
}

void lnext(const int wait = 0)
{
    padLabelsTest.stage++;
    padLabelsTest.frames = 0;
    padLabelsTest.wait = wait;
}

// Seat s's layout rows (fresh: a joining seat's, the join screen's) as "button=action; ..." in one text
za::String layoutText(const int s, const bool fresh, const bool alt)
{
    const Scope in(at(s));
    PadRow rows[16];
    const int n = padRows(rows, 16, fresh, alt);
    za::String out;
    for(int i = 0; i < n; i++)
    {
        out += va("%s%s=%s", i ? "; " : "", Key_KeynumToString(rows[i].key), rows[i].action);
    }
    return out;
}

// The action seat s's row for `key` shows ("" no row)
za::String actionOf(const int s, const bool fresh, const int key)
{
    const Scope in(at(s));
    PadRow rows[16];
    const bool alt = key >= K_LTHUMB_ALT && key <= K_RTRIGGER_ALT;
    const int n = padRows(rows, 16, fresh, alt);
    for(int i = 0; i < n; i++)
    {
        if(rows[i].key == key)
        {
            return za::String{rows[i].action};
        }
    }
    return za::String{};
}

// padflat's layout (FLATPLAY.md "A gamepad"), as the rows name it
constexpr struct
{
    int key;
    const char* action;
} padflatLayout[] = {{K_BBUTTON, "Crouch / slide"}, {K_XBUTTON, "Reload"}, {K_YBUTTON, "Shove"},
    {K_RSHOULDER, "Cycle right hand"}, {K_LSHOULDER, "Cycle left hand"}, {K_DPAD_UP, "Flashlight"},
    {K_DPAD_DOWN, "Quick grenade"}, {K_DPAD_LEFT, "Throw / drop"}, {K_DPAD_RIGHT, "Force grab"}, {K_LTHUMB, "Holster menu"},
    {K_RTHUMB, "Punch"}, {K_BACK, "Alt layer"}, {K_ABUTTON_ALT, "Lie down"}, {K_YBUTTON_ALT, "Swap hands"},
    {K_XBUTTON_ALT, "Next ammo type"}, {K_BBUTTON_ALT, "Grab / pull"}, {K_RSHOULDER_ALT, "Bullet time"},
    {K_LSHOULDER_ALT, "Attach / detach"}};

// Seat s's rows against padflat's layout: how many differ (each printed)
int layoutMisses(const int s, const bool fresh, const char* what)
{
    int miss = 0;
    for(const auto& l : padflatLayout)
    {
        const za::String a = actionOf(s, fresh, l.key);
        if(!(a == l.action))
        {
            Con_Printf("seat_padlabels_test: %s: %s shows \"%s\", padflat's \"%s\"\n", what, Key_KeynumToString(l.key), a.cStr(), l.action);
            miss++;
        }
    }
    return miss;
}

void lfinish()
{
    if(stateOf(1).open)
    {
        shut(stateOf(1));
    }
    Cbuf_AddText("seat_unbindall 2\n"); // (seat 2's own buttons and binds the test made: none saved)
    if(plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(seatPad, false);
    padLabelsTest.on = false;
    padLabelsTest.tally.verdict("seat_padlabels_test");
}

void padLabelsStage()
{
    PadLabelsTest& t = padLabelsTest;
    switch(t.stage)
    {
        case 0:
            if(!sv.active || !signedOn(0))
            {
                return;
            }
            {
                const int miss = layoutMisses(0, true, "join screen");
                lcheck(miss == 0, va("the join screen's layout is padflat's (%d of %d differ)", miss,
                                      static_cast<int>(za::getArraySize(padflatLayout))));
            }
            Con_Printf("seat_padlabels_test: join screen: %s | Back held: %s\n", layoutText(0, true, false).cStr(),
                layoutText(0, true, true).cStr());
            M_Menu_Splitscreen_f();
            M_Splitscreen_Key(K_YBUTTON); // (the layout in the rows' place)
            lnext(4);
            return;
        case 1:
            Cbuf_AddText("screenshot\n"); // (the join screen's layout: run.sh -Out composes the pictures)
            lnext(2);
            return;
        case 2:
            M_Splitscreen_Key(K_YBUTTON);
            IN_Activate();
            key_dest = key_game;
            m_state = m_none;
            IN_MockPad(seatPad, true);
            Cbuf_AddText(va("seat_join %d\n", seatPad));
            lnext();
            return;
        case 3:
        {
            if(!signedOn(1))
            {
                return;
            }
            const int miss = layoutMisses(1, false, "seat 2");
            lcheck(miss == 0, va("seat 2's Controls page is padflat's layout, the alt layer's too (%d differ)", miss));
            Cbuf_AddText("seat_menu 2\n");
            lnext(2);
            return;
        }
        case 4:
            if(!stateOf(1).open)
            {
                return;
            }
            stateOf(1).controls = true;
            lnext(4);
            return;
        case 5:
            Cbuf_AddText("screenshot\n"); // (seat 2's Controls page in its tile)
            lnext(2);
            return;
        case 6:
        {
            const za::String host = layoutText(0, false, false), join = layoutText(0, true, false);
            {
                const Scope in(at(1));
                bindsetup::bindButton(K_DPAD_DOWN, "vr_flat_key_flashlight"); // (seat 2's Controller Bindings' pick)
            }
            const za::String down = actionOf(1, false, K_DPAD_DOWN), up = actionOf(1, false, K_DPAD_UP);
            lcheck(down == "Flashlight" && !(up == "Flashlight"),
                va("seat 2 moved the flashlight: its Controls page shows Down \"%s\", Up \"%s\"", down.cStr(), up.cStr()));
            lcheck(host == layoutText(0, false, false) && join == layoutText(0, true, false) &&
                       actionOf(0, false, K_DPAD_UP) == "Flashlight" && actionOf(0, false, K_DPAD_DOWN) == "Quick grenade",
                "seat 1's layout and the join screen's unchanged (Up the flashlight, Down the grenade)");
            lnext(4);
            return;
        }
        case 7:
            Cbuf_AddText("screenshot\n"); // (seat 2's Controls page with its own button)
            lnext(2);
            return;
        default: lfinish(); return;
    }
}

void padLabelsTest_f()
{
    padLabelsTest = PadLabelsTest{};
    padLabelsTest.on = true;
    Con_Printf("seat_padlabels_test: started (it runs once the map is up)\n");
}
} // namespace

void padLabelsTestFrame()
{
    PadLabelsTest& t = padLabelsTest;
    if(!t.on)
    {
        return;
    }
    if(t.wait > 0)
    {
        t.wait--;
        return;
    }
    if(++t.frames > stageFrames)
    {
        lcheck(false, va("timed out (stage %d)", t.stage));
        lfinish();
        return;
    }
    padLabelsStage();
}

// ---- splitmenu: vr_seat_look_test (Misc/quakevr/seat_look_test.sh) --------------------------------------------------
// His items 4, 7, 8 and 11 (2026-11-28; SPLITSCREEN.md section 38), coop e1m1, seat 2 joined by mock pad 1:
//   4  a print the server sends seat 2's player shows in seat 2's tile only, seat 1's in his only, a broadcast in both,
//      a centre print sent to seat 2 is seat 2's alone;
//   7  seat 2's menu open: its d-pad moves its menu's cursor and reaches none of its game keys (the flashlight's d-pad up
//      not held for the game); shut, the same press is the game's;
//   8  its menu drawn in the menus' look (M_BeginMenuLook: the red);
//   11 "seat 2 name", "seat 2 color" and its Customize page's Body Build are seat 2's own: its server slot's name and
//      colours and its avatar calibration's build (as seat 1's client has it) change, seat 1's cvars and slot do not;
//      the config's seat_look lines carry them (writeconfig seatlook_test), seat 1's lines stay his.
// A picture of seat 2's Customize page. Verdict "seat_look_test: N passed, M failed".
namespace
{
struct LookTest
{
    testkit::Tally tally;
    bool on = false;
    int stage = 0;
    int frames = 0;
    int wait = 0;
    char name1[64]{};
    float colour1 = 0.f;
    float build1 = 0.f;
    float build2 = 0.f;
    int draws = 0;
} lookTest; // seat-shared: a test's own state

constexpr const char* lookName2 = "Ranger Two";
constexpr int lookColour2 = 4 * 16 + 11;
constexpr int calBuildField = 13; // (vr_mpavatar.cpp calFields: "build")

bool kcheck(const bool ok, const char* what)
{
    if(lookTest.tally.check(ok, "seat_look_test", what))
    {
        Con_Printf("seat_look_test: PASS %s\n", what);
    }
    return ok;
}

void knext(const int wait = 0)
{
    lookTest.stage++;
    lookTest.frames = 0;
    lookTest.wait = wait;
}

void kfinish()
{
    for(int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; b++)
    {
        IN_MockPadButton(seatPad, b, false);
    }
    shut(stateOf(1));
    Cbuf_AddText("seat_look_reset 2\n");
    if(plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(seatPad, false);
    lookTest.on = false;
    lookTest.tally.verdict("seat_look_test");
}

[[nodiscard]] client_t* clientOfSeat(const int s)
{
    const edict_t* e = seatPlayer(s);
    for(int i = 0; e && i < svs.maxclients; i++)
    {
        if(svs.clients[i].edict == e)
        {
            return &svs.clients[i];
        }
    }
    return nullptr;
}

[[nodiscard]] bool notifyIn(const int s, const char* text)
{
    const Scope in(at(s));
    return Con_NotifyShown(text);
}

[[nodiscard]] bool flashKeyIn(const int s)
{
    const Scope in(at(s));
    return flatplay::keyHeld(vr_flat_key_flashlight);
}

[[nodiscard]] float valueIn(const int s, const cvar_t& var)
{
    const Scope in(at(s));
    return var.value;
}

[[nodiscard]] int buildRow()
{
    for(int i = 0; i < menu::seatLookCount(); i++)
    {
        if(menu::seatLookCvar(i) == &vr_body_build)
        {
            return LookFirstSetting + i;
        }
    }
    return -1;
}

void sendPrint(client_t* c, const int svc, const char* text)
{
    MSG_WriteByte(&c->message, svc);
    MSG_WriteString(&c->message, text);
}

void lookStage()
{
    LookTest& t = lookTest;
    SeatMenuState& m = stateOf(1);
    switch(t.stage)
    {
        case 0:
            if(!sv.active || !signedOn(0))
            {
                return;
            }
            q_strlcpy(t.name1, cl_name.string, sizeof(t.name1));
            t.colour1 = cl_color.value;
            t.build1 = vr_body_build.value;
            IN_MockPad(seatPad, true);
            Cbuf_AddText(va("seat_join %d\n", seatPad));
            knext();
            return;
        case 1:
        {
            client_t* c0 = clientOfSeat(0);
            client_t* c1 = clientOfSeat(1);
            if(!signedOn(1) || !c0 || !c1 || !c1->spawned) // (spawned: the broadcast reaches it)
            {
                return;
            }
            sendPrint(c1, svc_print, "seatlook: seat 2 got the cells\n");
            sendPrint(c0, svc_print, "seatlook: seat 1 got the shells\n");
            sendPrint(c1, svc_centerprint, "seatlook centre 2");
            SV_BroadcastPrintf("seatlook: to everyone\n");
            knext();
            return;
        }
        case 2: // item 4
            if(!notifyIn(1, "seat 2 got the cells") || !notifyIn(0, "seat 1 got the shells"))
            {
                return;
            }
            kcheck(!notifyIn(0, "seat 2 got the cells"), "4: seat 2's pickup message shows in seat 2's tile, not seat 1's");
            kcheck(!notifyIn(1, "seat 1 got the shells"), "4: seat 1's pickup message shows in seat 1's tile, not seat 2's");
            kcheck(notifyIn(0, "to everyone") && notifyIn(1, "to everyone"),
                va("4: a broadcast shows in both tiles (seat 1 %d, seat 2 %d)", notifyIn(0, "to everyone") ? 1 : 0,
                    notifyIn(1, "to everyone") ? 1 : 0));
            kcheck(ZA_STRSTR(SCR_SeatHudOf(1)->centerstring, "seatlook centre 2") != nullptr &&
                       ZA_STRSTR(SCR_SeatHudOf(0)->centerstring, "seatlook centre 2") == nullptr,
                "4: a centre print sent to seat 2 is seat 2's alone");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            knext(4);
            return;
        case 3: // item 7: the menu has the d-pad
            if(!m.open)
            {
                return;
            }
            IN_MockPadButton(seatPad, SDL_CONTROLLER_BUTTON_DPAD_UP, true);
            knext(4);
            return;
        case 4:
            kcheck(Key_SeatOf(1)->down[K_DPAD_UP] && !flashKeyIn(1),
                "7: seat 2's menu open: its d-pad up held reaches no game key (the flashlight's)");
            kcheck(m.cursor == ItemLeave, "7: ... and moves its menu's cursor (Resume up to Leave Seat)");
            IN_MockPadButton(seatPad, SDL_CONTROLLER_BUTTON_DPAD_UP, false);
            press(seatPad, SDL_CONTROLLER_BUTTON_B);
            knext(4);
            return;
        case 5:
            kcheck(!m.open, "7: B shuts seat 2's menu");
            IN_MockPadButton(seatPad, SDL_CONTROLLER_BUTTON_DPAD_UP, true);
            knext(4);
            return;
        case 6:
            kcheck(flashKeyIn(1), "7: menu shut: seat 2's d-pad up is its game's (the flashlight's key held)");
            IN_MockPadButton(seatPad, SDL_CONTROLLER_BUTTON_DPAD_UP, false);
            Cbuf_AddText(va("seat 2 name \"%s\"; seat 2 color %d %d\n", lookName2, lookColour2 >> 4, lookColour2 & 15));
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            knext(4);
            return;
        case 7: // item 11 by its Customize page: Body Build one step right
            if(!m.open)
            {
                return;
            }
            m.cursor = ItemCustomize; // (the rows between are the menu test's)
            press(seatPad, SDL_CONTROLLER_BUTTON_A);
            knext(4);
            return;
        case 8:
            kcheck(m.customize, "11: A on Customize opens seat 2's Customize page");
            m.lookCursor = buildRow();
            m.lookTop = za::max(0, m.lookCursor - 3);
            kcheck(m.lookCursor >= LookFirstSetting, "11: the page has Player Appearance's Body Build");
            t.draws = lookDraws;
            press(seatPad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
            knext(4);
            return;
        case 9:
            t.build2 = valueIn(1, vr_body_build);
            kcheck(t.build2 != t.build1 && valueIn(0, vr_body_build) == t.build1,
                va("11: seat 2's Body Build its own (%.0f), seat 1's as it was (%.0f)", static_cast<double>(t.build2),
                    static_cast<double>(valueIn(0, vr_body_build))));
            kcheck(lookDraws > t.draws, "8: seat 2's menu drawn in the menus' look (Quake VR's red)");
            Cbuf_AddText("screenshot\n");
            knext(2);
            return;
        case 10:
            shut(m); // (the menu holds coop: the server reads seat 2's commands once it is shut)
            knext();
            return;
        case 11:
        {
            const client_t* c0 = clientOfSeat(0);
            const client_t* c1 = clientOfSeat(1);
            const mpavatar::Calibration* cal = c1 ? mpavatar::calibrationOf(static_cast<int>(c1 - svs.clients) + 1) : nullptr; // (its player entity: its slot + 1)
            if(!c0 || !c1 || ZA_STRCMP(c1->name, lookName2) != 0 || c1->colors != lookColour2 || !cal ||
                static_cast<float>(cal->v[calBuildField]) != t.build2)
            {
                return; // (the commands and the calibration on their way)
            }
            kcheck(true, "11: seat 2's name, colours and build reached its server slot and seat 1's client");
            kcheck(!ZA_STRCMP(c0->name, t.name1) && static_cast<float>(c0->colors) == t.colour1,
                va("11: seat 1's slot keeps his name and colours (%s, %d)", c0->name, c0->colors));
            kcheck(!ZA_STRCMP(cl_name.string, t.name1) && cl_color.value == t.colour1,
                "11: seat 1's cvars (his config's) unchanged");
            {
                const Scope in(at(1));
                kcheck(!ZA_STRCMP(cl_name.string, lookName2), "11: in seat 2's scope cl_name is its own");
            }
            Cbuf_AddText("writeconfig seatlook_test\n");
            knext(4);
            return;
        }
        case 12:
        {
            char path[MAX_OSPATH];
            q_snprintf(path, sizeof(path), "%s/seatlook_test.cfg", com_gamedir);
            FILE* f = Sys_fopen(path, "rb");
            za::String text;
            char buf[4096];
            za::SizeT n = 0;
            while(f && (n = fread(buf, 1, sizeof(buf), f)) > 0)
            {
                text.append(buf, n);
            }
            if(f)
            {
                fclose(f);
            }
            kcheck(ZA_STRSTR(text.cStr(), va("seat_look 2 _cl_name \"%s\"", lookName2)) != nullptr &&
                       ZA_STRSTR(text.cStr(), "seat_look 2 vr_body_build") != nullptr &&
                       ZA_STRSTR(text.cStr(), va("seat_look 2 _cl_color \"%d\"", lookColour2)) != nullptr,
                "11: the config has seat 2's own look (seat_look lines)");
            kcheck(ZA_STRSTR(text.cStr(), va("_cl_name \"%s\"", t.name1)) != nullptr,
                "11: ... and seat 1's name as his");
            // the config's lines read back as a restart's exec does (seat_look), after seat_look_reset
            lookReset(1);
            kcheck(!lookOwns(1, &vr_body_build) && !ZA_STRCMP(lookString(1, &cl_name), t.name1),
                "11: seat_look_reset 2: seat 2 follows seat 1's look again");
            Cmd_ExecuteString("seat_look 2 vr_body_build 3", src_command);
            kcheck(lookOwns(1, &vr_body_build) && !ZA_STRCMP(lookString(1, &vr_body_build), "3") &&
                       valueIn(1, vr_body_build) == 3.f && valueIn(0, vr_body_build) == t.build1,
                "11: a config's seat_look line gives seat 2 its own value, seat 1's kept");
            kfinish();
            return;
        }
        default: kfinish(); return;
    }
}

void lookTest_f()
{
    lookTest = LookTest{};
    lookTest.on = true;
    Con_Printf("seat_look_test: started\n");
}
} // namespace

void lookTestFrame()
{
    LookTest& t = lookTest;
    if(!t.on)
    {
        return;
    }
    if(t.wait > 0)
    {
        if(--t.wait == 2 && menuTest.releasePad >= 0)
        {
            IN_MockPadButton(menuTest.releasePad, menuTest.releaseButton, false);
            menuTest.releasePad = -1;
        }
        return;
    }
    if(++t.frames > stageFrames)
    {
        for(int s = 0; s < 2; s++)
        {
            const Scope in(at(s));
            Con_Printf("seat_look_test: seat %d's notify lines:\n", s + 1);
            Cmd_ExecuteString("vr_notify_info", src_command);
        }
        kcheck(false, va("timed out (stage %d)", t.stage));
        kfinish();
        return;
    }
    lookStage();
}

void registerMenuCommands()
{
    Cmd_AddCommand("vr_seat_padlabels_test", padLabelsTest_f);
    Cmd_AddCommand("vr_seat_split21_test", split21Test_f);
    Cvar_RegisterVariable(&scr_splitmenu);
    Cvar_RegisterVariable(&scr_splitpause);
    Cmd_AddCommand("seat_menu", menuCommand_f);
    Cmd_AddCommand("vr_seat_menu_test", registerTestCommand_f);
    Cmd_AddCommand("vr_seat_bind_test", bindTest_f);
    Cmd_AddCommand("vr_seat_look_test", lookTest_f);
}

} // namespace qvr::seat
