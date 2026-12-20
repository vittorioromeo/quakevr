// vr_menuui.cpp -- the VR menu style: Ironwail's menus, and the port's own VR
// pages, as they are, made for a headset by what draws them rather than by menus of their own.
//
// - The menu canvas (CANVAS_MENU) fills the panel's height, whatever scr_menuscale says, and
//   scales y by vr_menu_spacing more than x (VR_MenuCanvas): every row the menus lay out 8 pixels
//   apart comes out further apart, and hit tests, which go through the same transform (the menus'
//   mouse code), follow. The 2D layer draws characters and pictures at their own size there,
//   centred on where they were (gl_draw.c, Draw_KeepMenuGlyphSize), so the text is not stretched.
//   The panel is vr_menu_height times Quake's 200 rows high (more rows at once, with room to spare
//   in a headset): Quake's 320 x 200 stays in its middle, and the menus that lay out from the
//   canvas's bounds (Ironwail's lists: options, key bindings, maps, mods) and the VR pages use the
//   rows above and below. Menus drawn from pictures with a cursor stepping over them (the main,
//   single player and multiplayer menus...) keep Quake's spacing: their rows are already 20
//   pixels apart.
// - The widgets are drawn anew (the menus call Quake's M_Draw* functions, which hand over): the
//   slider is a track filled up to a round thumb, the checkbox a switch, the text box a panel with
//   a thin border (and a list's scrollbar thumb a pill), and the selected row gets a highlight bar.
// - A laser from the pointing hand (the main hand, or the one whose trigger was pressed last)
//   meets the panel: that spot is the menu's mouse (M_Mousemove), so rows under it are selected as
//   with a mouse, and the trigger is the left mouse button there: it picks an item, sets a slider
//   where it points and drags it, drags a list's scrollbar. The sticks, A and B work as
//   before.
// - "Back to game": a button at the panel's top left (or the menu button, vr_input.cpp)
//   closes the menu from whatever page it is on; opening it again (the menu button, Escape,
//   togglemenu) returns to that page, its selection and scroll as they were (vr_menu_remember).
//   Only that way of closing it is remembered: Escape from the main menu, or a menu closing
//   because a game started or loaded, opens the main menu next time, as Quake does.
// - Under it, "Quicksave" and "Quickload" use the keyboard bindings' quick slot; "Advanced Settings" and
//   "Levels" jump to their pages from any menu. The laser clicks the shortcuts; the sticks reach them too: a stick's
//   click on any menu, or up from a VR page's first setting (down from its last), then up and down, A to press, B back.
// - The main hand's stick scrolls a page with a scrollbar (the VR pages, and Ironwail's lists: the
//   options, maps, mods, key bindings), a row at a time at a rate growing with the push, the
//   selection kept where it is while it stays in view. It never changes a setting: its left and
//   right do nothing in menus, only the off hand's stick (and the laser) change values
//   (vr_input.cpp).
// - On a flat screen (VR off) the same layout draws on a panel in the window (FlatPanel: the menu
//   canvas's viewport), the desktop mouse as the laser; its corners dragged move it, the wheel while dragging resizes
//   it. The "-" and "+" buttons under the corner's buttons zoom the menu in every layout (zoomMenu).

#include "vr_menu_server.hpp"
#include "vr_local_motion.hpp"
#include "vr_svstatus.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include "vid_rect.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include "vr_checklist.hpp"
#include "vr_cvars.hpp"
#include "tunables/vr_tunables_misc_m.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_items.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "console.h"
#include "wad.h"
#include "vid.h"
#include "screen.h"
#include "draw.h"
#include "q_sound.h"
#include "client.h"
#include "keys.h"
#include "input.h"
#include "menu.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_backend.hpp"
#include "vr_gadget.hpp"
#include "vr_hands.hpp"
#include "vr_gfx.hpp"
#include "vr_hue.hpp"
#include "cvars/vr_cvars_gadget.hpp"
#include "vr_view.hpp"
#include "vr_main.hpp"
#include "vr_mirrorcap.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "vr_mem.hpp"
#include "vr_menu.hpp"
#include "vr_menuui.hpp"
#include "vr_menupaint.hpp"
#include "vr_updatepanel.hpp"
#include "vr_testkit.hpp"
#include "vr_bindpanel.hpp"
#include "vr_bindsetup.hpp"

extern "C" void     M_Main_RowsExtent(float* left, float* right);    // menu.c: the main menu's rows' ends as last drawn
extern "C" qboolean M_Main_ContinueRows(float* top, float* nextTop); // menu_main.c: Continue's row's top and the next's
#include "vr_ragtool.hpp"
#include "vr_obs.hpp"
#include "vr_renderdoc.hpp"
#include "vr_panel.hpp"
#include "vr_propose_defaults.hpp"
#include "vr_stereo.hpp"
#include "vr_protocol.hpp"
#include "vr_toolgun.hpp"
#include "vr_units.hpp"
#include "vr_flatholster.hpp"
#include "vr_vkeyboard.hpp"

#include "Zancle/Base/Exchange.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_phys.h"
#include "vr_api_client.h"
#include "vr_api_content.h"
#include "vr_api_render.h"


extern "C"
{
    extern float     m_mousex, m_mousey;                  // menu.c: the menus' mouse, in menu coordinates
    extern cvar_t    ui_mouse;                            // menu.c: the desktop mouse in the menus
    int              Key_StringToKeynum(const char* str); // keys.c: a key's number from its name (vr_mock_key)
    void             Char_Event(int key);                 // keys.c: a letter typed (vr_mock_key text)
    extern m_state_e m_skill_prevmenu, m_quit_prevstate;  // menu.c: where the skill and quit menus came from

    // menu.c: its menus' openers, and its lists for the VR controllers (M_ScrollList: // QVR).
    void     M_Menu_SinglePlayer_f(void);
    void     M_Menu_Load_f(void);
    void     M_Menu_Save_f(void);
    void     M_Menu_Maps_f(void);
    void     M_Menu_MultiPlayer_f(void);
    void     M_Menu_Setup_f(void);
    void     M_Options_Init(m_state_e state);
    void     M_Menu_Keys_f(void);
    void     M_Menu_Mods_f(void);
    void     M_Menu_Help_f(void);
    qboolean M_ScrollList(int rows);
    qboolean M_ListPosition(int* cursor, int* scroll, qboolean set);
}

using namespace qvr;

namespace
{

// ----------------------------------------------------------------------------
// Layout
// ----------------------------------------------------------------------------

int worldMenuHeight = 0; // seat-shared: the world panel being drawn or handled's own height (setWorldHeight), 0: none

[[nodiscard]] float ownSpacing()
{
    return CLAMP(1.f, vr_menu_spacing.value, 2.f);
}

[[nodiscard]] int ownHeight()
{
    return static_cast<int>(za::lround(200.f * CLAMP(1.f, vr_menu_height.value, 2.f) / 8.f)) * 8;
}

[[nodiscard]] float spacingSetting()
{
    if (worldMenuHeight > 0)
    {
        return CLAMP(1.f, static_cast<float>(ownHeight()) * ownSpacing() / static_cast<float>(worldMenuHeight), 2.f);
    }
    return ownSpacing();
}

// The menu's height in menu pixels (Quake's 200, times vr_menu_height), whole rows; a tall world panel's own.
[[nodiscard]] int heightSetting()
{
    return worldMenuHeight > 0 ? worldMenuHeight : ownHeight();
}

// The current menu's row spacing: 1 for the menus drawn from pictures, whose cursor steps over a
// picture's rows (spacing would move the cursor off them).
[[nodiscard]] float rowSpacing()
{
    // A confirmation dialog: as the menu under it (drawn under it, not laid out again).
    switch (m_state == m_confirm ? M_Confirm_PrevState() : m_state)
    {
        case m_main:
        case m_singleplayer:
        case m_multiplayer:
        case m_skill:
        case m_help:
        case m_autosaves: // (two lines a row, laid out in its own 20-unit rows)
        case m_quit:      // drawn over the menu it came from
            return 1.f;
        default:
            return spacingSetting();
    }
}

// Canvas (2D) units per menu pixel across: the menu, 320 wide and heightSetting() high, its rows
// spaced out as much as they can be, fits the canvas; the same for every menu, so that the text is
// the same size in all. Quake's 320 x 200 stays in the middle: the menus that lay out from the
// canvas's bounds (Ironwail's lists, the VR pages) get the rows above and below it.
[[nodiscard]] float canvasScale()
{
    return za::fmin(vid.guiwidth / 320.f, vid.guiheight / (heightSetting() * spacingSetting()));
}

// The styled widgets are drawn only into the menu canvas while it is the VR one.
[[nodiscard]] bool styled()
{
    return menuui::active() && glcanvas.type == CANVAS_MENU;
}

// ----------------------------------------------------------------------------
// Drawing, in menu coordinates
// ----------------------------------------------------------------------------

namespace colors = qvr::menupaint::colors;
using qvr::menupaint::Painter;


// ----------------------------------------------------------------------------
// The pointer
// ----------------------------------------------------------------------------

struct Hit
{
    bool      valid{false};
    glm::vec3 point{0.f};
    glm::vec2 uv{0.f};          // on the canvas, v up
    bool onRuntimePanel{false}; // on the runtime's own panel (the menus before a map): no world to draw the laser in
    bool frame{false};          // not valid: just outside the panel, on its frame (a grip there moves it: PanelGrab)
    int  menu{0};               // which menu's panel (menu::instanceCount: the nearest the ray meets)
};

// The panel's frame: a band this much of its height wide round it, where a grip takes hold of it.
constexpr float frameBand = 0.08f;

int  pointingHand = HAND_MAIN;
Hit  hits[HAND_COUNT];
bool mouseHeld[HAND_COUNT]{};
int  heldMenu[HAND_COUNT]{}; // the menu a hand's trigger clicked (its release goes there)

// Each menu's mouse as the laser last moved it (window position, and the menus' mouse it made).
struct SentMouse
{
    glm::ivec2 window{-100000};
    glm::vec2  menu{0.f};
};
SentMouse sentMouse[menu::instanceSlots];

// The selected row's highlight as last drawn (the menu, its y), and as the pointer last saw it: a
// tick in the pointing hand when the pointer moves the selection. Each menu panel's.
struct Highlight
{
    int  menu{m_none};
    int  y{0};
    bool operator==(const Highlight&) const = default;
};
Highlight drawnHighlight[menu::instanceSlots], seenHighlight[menu::instanceSlots];

// A hand's pointing ray in the world: the controller as tracked, aimed as a gun is (the hand calibration's pitch and
// yaw: vr_gunangle, vr_offhandpitch), placed from the head. Not the hands' state's pose, which follows a held
// weapon's weight in game time (frozen while a menu pauses the game).
// With its whole orientation (`basis`: the pointing direction, left and up as columns), for holding the panel.
[[nodiscard]] bool pointerFrame(const hands::State& s, int hand, glm::vec3& origin, glm::mat3& basis)
{
    const TrackingState& t = tracking();
    if (!s.valid || !t.head.valid || !t.hands[hand].valid)
    {
        return false;
    }

    const auto      quakeFromTracking = [](const glm::vec3& v) { return glm::vec3{-v.z, -v.x, v.y}; };
    const float     turn              = hands::playSpaceYaw();
    const glm::quat aim = hands::aimedController(t.hands[hand].orientation, hand); // the calibration's pitch and yaw

    origin = s.head +
             hands::rotateYaw(quakeFromTracking(t.hands[hand].position - t.head.position) * units::metresToUnits(), turn);
    const glm::vec3 fwd = glm::normalize(hands::rotateYaw(quakeFromTracking(aim * glm::vec3{0.f, 0.f, -1.f}), turn));
    const glm::vec3 up  = glm::normalize(hands::rotateYaw(quakeFromTracking(aim * glm::vec3{0.f, 1.f, 0.f}), turn));
    basis               = glm::mat3{fwd, glm::cross(up, fwd), up};
    // The laser leaves the drawn hand's index fingertip (the gadget button's: forward, outward, up from the hand),
    // along the same aim; before the hand is drawn, the button's reach ahead of the hand. vrmenu3 (his note
    // vrragtriggers_2026-12-02_17-16-34: "the origin should always be as if the finger was fully extended"): where the
    // tip is with the finger straight, never moved by its curl (the trigger's).
    const float cm = 0.01f * units::metresToUnits();
    glm::vec3   tip{vr_gadget_button_reach.value * cm, 0.f, 0.f};
    if (glm::vec3 drawn; vr_gadget_fingertip_drawn.value != 0.f && view::drawnIndexTipStraight(hand, drawn))
    {
        tip = drawn;
    }
    // (From the drawn hand's place: the controller moved by the hand calibration, as the hand is drawn.)
    origin += hands::rotateYaw(quakeFromTracking(hands::calibrationOffset(hand)) * units::metresToUnits(), turn);
    origin += basis * glm::vec3{tip.x, hand == HAND_OFF ? tip.y : -tip.y, tip.z}; // (basis: forward, left, up)
    return true;
}

[[nodiscard]] bool pointerRay(const hands::State& s, int hand, glm::vec3& origin, glm::vec3& dir)
{
    glm::mat3 basis;
    if (!pointerFrame(s, hand, origin, basis))
    {
        return false;
    }
    dir = basis[0];
    return true;
}

// vr_mock_laser (tests): the main hand's laser on a spot of the menu (menu coordinates), whatever
// the hand's pose.
struct MockLaser
{
    bool      on{false};
    glm::vec2 spot{0.f};
    bool      frame{false}; // (vr_mock_laser frame: on the panel's frame, above its top edge's middle)
    int       menu{-1};     // on that menu's panel (vr_mock_laser ... panel <n>; -1: the focused one's as it was set)
};
MockLaser mockLaser;    // (the main hand's; the toolgun's panel has its own: vr_toolgun_mock_laser)
MockLaser mockOffLaser; // (the off hand's: vr_mock_laser ... hand off, for both hands at once)

[[nodiscard]] MockLaser* mockFor(int hand)
{
    MockLaser* m = hand == HAND_MAIN ? &mockLaser : &mockOffLaser;
    return m->on ? m : nullptr;
}

// The mock laser's spot on the canvas (v up).
[[nodiscard]] glm::vec2 mockLaserUv(const MockLaser& m = mockLaser)
{
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    return {(m.spot.x * t.scale[0] + t.offset[0] + 1.f) * 0.5f, (m.spot.y * t.scale[1] + t.offset[1] + 1.f) * 0.5f};
}

// Where a hand points on the runtime's own panel, which shows the menus while the world is not drawn (before a map, over
// a demo: Backend::runtimePanel), in tracking space: the controller as tracked, aimed as a gun is.
// Where each hand's ray last met the runtime panel's plane (uv, even off it; menu_vr pos).
glm::vec2 runtimePanelUv[HAND_COUNT]{};

[[nodiscard]] Hit intersectRuntimePanel(int hand)
{
    Hit       hit;
    Backend*  be = backend();
    Pose      panel;
    glm::vec2 size{0.f};
    if (!be || !be->runtimePanel(panel, size) || size.x <= 0.f || size.y <= 0.f)
    {
        return hit;
    }
    if (mockLaser.on && hand == HAND_MAIN)
    {
        return {true, glm::vec3{0.f}, mockLaserUv(), true};
    }
    const Pose& controller = tracking().hands[hand];
    if (!controller.valid)
    {
        return hit;
    }

    const glm::vec3 dir    = hands::aimedController(controller.orientation, hand) * glm::vec3{0.f, 0.f, -1.f};
    const glm::vec3 normal = panel.orientation * glm::vec3{0.f, 0.f, 1.f};
    const float     along  = glm::dot(dir, normal);
    if (za::fabs(along) < 1e-6f)
    {
        return hit;
    }
    const float t = glm::dot(panel.position - controller.position, normal) / along;
    if (t <= 0.f)
    {
        return hit;
    }
    const glm::vec3 local = glm::inverse(panel.orientation) * (controller.position + dir * t - panel.position);
    const glm::vec2 uv{local.x / size.x + 0.5f, local.y / size.y + 0.5f};
    runtimePanelUv[hand] = uv;
    if (uv.x < 0.f || uv.x > 1.f || uv.y < 0.f || uv.y > 1.f)
    {
        return hit;
    }
    return {true, glm::vec3{0.f}, uv, true};
}

// A spot `uv` of a panel (corner, axes): on it, on its frame, or neither.
[[nodiscard]] Hit hitAt(const glm::vec3& p, const glm::vec2& uv, const glm::vec3& xAxis, const glm::vec3& yAxis, int menu)
{
    Hit hit;
    hit.menu = menu;
    if (uv.x >= 0.f && uv.x <= 1.f && uv.y >= 0.f && uv.y <= 1.f)
    {
        hit.valid = true;
        hit.point = p;
        hit.uv    = uv;
        return hit;
    }

    // Outside it: on its frame?
    const float bandX = frameBand * glm::length(yAxis) / za::fmax(1e-3f, glm::length(xAxis));
    if (uv.x >= -bandX && uv.x <= 1.f + bandX && uv.y >= -frameBand && uv.y <= 1.f + frameBand)
    {
        hit.frame = true;
        hit.point = p;
        hit.uv    = uv;
    }
    return hit;
}

// Where a hand's laser meets the menus' panels (several: MULTI_MENU.md): the nearest it is on, else the nearest whose
// frame it is on.
[[nodiscard]] Hit intersect(const hands::State& s, int hand)
{
    Hit hit;
    hit.menu = menu::currentInstance();
    glm::vec3 corner, xAxis, yAxis, origin, dir;
    if (!s.valid || !panel::menuQuad(s, 0, corner, xAxis, yAxis))
    {
        hit      = intersectRuntimePanel(hand); // (the menu is not in the eyes: the focused menu's, the one drawn)
        hit.menu = menu::currentInstance();
        return hit;
    }
    if (const MockLaser* m = mockFor(hand))
    {
        // On its panel (the one it was set on, while open), wherever it is.
        const int target = m->menu >= 0 && menu::instanceOpen(m->menu) ? m->menu : 0;
        const int was    = menu::currentInstance();
        menu::selectInstance(target); // (its menu's canvas transform)
        const glm::vec2 uv = m->frame ? glm::vec2{0.5f, 1.f + frameBand * 0.5f} : mockLaserUv(*m);
        menu::selectInstance(was);
        if (!panel::menuQuad(s, target, corner, xAxis, yAxis))
        {
            return hit;
        }
        const glm::vec3 p = corner + xAxis * uv.x + yAxis * uv.y;
        if (!m->frame)
        {
            hit.valid = true; // (wherever it is, as before)
            hit.point = p;
            hit.uv    = uv;
            hit.menu  = target;
            return hit;
        }
        return hitAt(p, uv, xAxis, yAxis, target);
    }
    if (!pointerRay(s, hand, origin, dir))
    {
        return hit;
    }

    float best = 0.f;
    for (int i = 0; i < menu::instanceCount; i++)
    {
        if (!panel::menuQuad(s, i, corner, xAxis, yAxis))
        {
            continue;
        }
        const glm::vec3 normal = glm::cross(xAxis, yAxis);
        const float     along  = glm::dot(dir, normal);
        if (za::fabs(along) < 1e-6f)
        {
            continue;
        }
        const float t = glm::dot(corner - origin, normal) / along;
        if (t <= 0.f)
        {
            continue;
        }
        const glm::vec3 p = origin + dir * t;
        const glm::vec2 uv{glm::dot(p - corner, xAxis) / glm::dot(xAxis, xAxis),
                           glm::dot(p - corner, yAxis) / glm::dot(yAxis, yAxis)};
        const Hit       h = hitAt(p, uv, xAxis, yAxis, i);
        const bool better = (h.valid && (!hit.valid || t < best)) || (h.frame && !hit.valid && (!hit.frame || t < best));
        if (better)
        {
            hit  = h;
            best = t;
        }
    }
    return hit;
}

// ----------------------------------------------------------------------------
// Moving the panel (MULTI_MENU.md, stage 1): a grip with the laser on the panel's frame takes hold of it at once; on
// its face (vr_menu_grab 2), once the hand has moved vr_menu_grab_deadzone cm with the grip held, the trigger not held
// and no stick pushed (else the grip is the sliders' fine modifier, as before). Held, the panel keeps where it is from
// the hand's laser (moved and turned with it, kept upright); let go, it stays there while the menus are open.
// ----------------------------------------------------------------------------

struct PanelGrab
{
    int       hand{-1};                 // the hand holding the panel (-1: none)
    int       menu{0};                  // which menu's panel (menu::currentInstance when taken)
    bool      pressTaken[HAND_COUNT]{}; // the grip's press took hold (its key not sent): its release is the grab's too
    int       armedHand{-1};            // a grip pressed on the panel's face, not yet moved
    int       armedMenu{0};             // on that menu's panel
    glm::vec3 armedAt{0.f};             // where that hand was then
    glm::vec3 armedSpot{0.f};           // and its laser on the panel
    bool      sticksMoved{false};       // a stick was pushed while it was armed: the fine modifier, not a grab
    glm::vec3 centre{0.f}, right{0.f}, up{0.f}, spot{0.f}; // the panel and the laser's spot, in the hand's frame
    glm::vec3 dirAtTake{1.f, 0.f, 0.f};                    // from the head to the panel's middle when taken
    glm::vec3 handFromHead{0.f};                           // the hand's place from the head then
    float     distAtTake{0.f};                             // the panel's middle's distance from the head then (units)
};
PanelGrab panelGrab;


[[nodiscard]] int grabMode()
{
    return static_cast<int>(vr_menu_grab.value);
}

// The panel taken by `hand`, its laser at `spot` (world).
[[nodiscard]] bool takeHold(const hands::State& s, int hand, int menuIndex, const glm::vec3& spot)
{
    glm::vec3 origin, corner, xAxis, yAxis;
    glm::mat3 basis;
    if (!pointerFrame(s, hand, origin, basis) || !panel::menuQuad(s, menuIndex, corner, xAxis, yAxis))
    {
        return false;
    }
    const glm::mat3 toHand  = glm::transpose(basis);
    panelGrab.hand          = hand;
    panelGrab.menu          = menuIndex;
    panelGrab.centre        = toHand * (corner + (xAxis + yAxis) * 0.5f - origin);
    panelGrab.right         = toHand * glm::normalize(xAxis);
    panelGrab.up            = toHand * glm::normalize(yAxis);
    panelGrab.spot          = toHand * (spot - origin);
    const glm::vec3 toPanel = corner + (xAxis + yAxis) * 0.5f - s.head;
    panelGrab.distAtTake    = glm::length(toPanel);
    panelGrab.dirAtTake     = panelGrab.distAtTake > 1.f ? toPanel / panelGrab.distAtTake : glm::vec3{1.f, 0.f, 0.f};
    panelGrab.handFromHead  = origin - s.head;
    pointingHand            = hand;
    return true;
}

// The held panel where the hand has it now, upright (its right edge level).
void followHold(const hands::State& s)
{
    glm::vec3 origin;
    glm::mat3 basis;
    if (!pointerFrame(s, panelGrab.hand, origin, basis))
    {
        return;
    }
    glm::vec3       right  = basis * panelGrab.right;
    glm::vec3       up     = basis * panelGrab.up;
    const glm::vec3 facing = glm::normalize(glm::cross(up, right)); // (away from the viewer)
    if (za::fabs(facing.z) < 0.98f)
    {
        right = glm::normalize(glm::cross(facing, glm::vec3{0.f, 0.f, 1.f}));
        up    = glm::cross(right, facing);
    }
    // Pushed and pulled: the hand's move towards or away from where the panel was (from the head) counts
    // vr_menu_grab_reach times, so that an arm's length is the room's worth; the distance kept within
    // vr_menu_grab_dist_min..max cm (never pinched in from where it was taken).
    glm::vec3   centre = origin + basis * panelGrab.centre;
    const float reach  = za::fmax(1.f, vr_menu_grab_reach.value);
    if (reach > 1.f)
    {
        const glm::vec3 toPanel = centre - s.head;
        const float     dist    = glm::length(toPanel);
        if (dist > 1.f)
        {
            const float radial = glm::dot((origin - s.head) - panelGrab.handFromHead, panelGrab.dirAtTake);
            const float lo = za::fmin(panelGrab.distAtTake, vr_menu_grab_dist_min.value * 0.01f * units::metresToUnits());
            const float hi = za::fmax(panelGrab.distAtTake, vr_menu_grab_dist_max.value * 0.01f * units::metresToUnits());
            const float want = za::fmax(lo, za::fmin(hi, dist + (reach - 1.f) * radial));
            centre           = s.head + toPanel * (want / dist);
        }
    }
    const int was = menu::currentInstance(); // (the menu held, whichever the menu code works on)
    menu::selectInstance(panelGrab.menu);
    panel::placeMenu(s, centre, right, up);
    menu::selectInstance(was);
}

void updateGrab(const hands::State& s, bool on)
{
    if (!on)
    {
        panelGrab.hand      = -1;
        panelGrab.armedHand = -1;
        return;
    }
    if (const int h = panelGrab.armedHand; h >= 0)
    {
        glm::vec3 origin;
        glm::mat3 basis;
        if (panelGrab.sticksMoved || mouseHeld[h] || panelGrab.hand >= 0)
        {
            panelGrab.armedHand = -1;
        }
        else if (pointerFrame(s, h, origin, basis) &&
                 glm::distance(origin, panelGrab.armedAt) >
                     za::fmax(0.f, vr_menu_grab_deadzone.value) * 0.01f * units::metresToUnits())
        {
            panelGrab.armedHand = -1;
            const bool onIt     = hits[h].valid && hits[h].menu == panelGrab.armedMenu;
            if (takeHold(s, h, panelGrab.armedMenu, onIt ? hits[h].point : panelGrab.armedSpot))
            {
                haptics::pulse(h, 0.03f, 0.3f, 200.f);
            }
        }
    }
    if (panelGrab.hand >= 0)
    {
        followHold(s);
    }
}

// The spot as a window position (the canvas covers the 2D layer's viewport) to M_Mousemove: when
// it moved past the hand's tremor (so that it does not undo the sticks' moves), at all while the
// button is held (dragging), or when the desktop's mouse moved the menus' since. The hit's menu is selected first (the
// panel pointed at is the focused one: MULTI_MENU.md).
void moveMouse(const Hit& hit, bool force, bool held)
{
    menu::selectInstance(hit.menu);
    SentMouse&       sent = sentMouse[menu::currentInstance()];
    const glm::ivec2 p{glx + static_cast<int>(hit.uv.x * glwidth), gly + static_cast<int>((1.f - hit.uv.y) * glheight)};
    const glm::ivec2 d         = glm::abs(p - sent.window);
    const int        threshold = held ? 0 : 3;
    if (force || d.x > threshold || d.y > threshold || glm::vec2{m_mousex, m_mousey} != sent.menu)
    {
        sent.window = p;
        M_Mousemove(p.x, p.y);
        sent.menu = {m_mousex, m_mousey};
    }
}

// A camera-facing strip from `a` to `b` (soft edges), or a disc at `a` (b == a).
void appendStrip(za::Vector<gfx::Vertex>& v,
                 const glm::vec3&         a,
                 const glm::vec3&         b,
                 float                    width,
                 const glm::vec4&         colorA,
                 const glm::vec4&         colorB)
{
    glm::vec3 eye, right, up;
    gfx::sceneCamera(eye, right, up);
    const float h = width * 0.5f;

    if (a == b)
    {
        const glm::vec3   r = right * h;
        const glm::vec3   u = up * h;
        const gfx::Vertex q[4]{{a - r - u, {-1.f, -1.f}, colorA},
                               {a + r - u, {1.f, -1.f}, colorA},
                               {a + r + u, {1.f, 1.f}, colorA},
                               {a - r + u, {-1.f, 1.f}, colorA}};
        for (const int i : {0, 1, 2, 0, 2, 3})
        {
            v.pushBack(q[i]);
        }
        return;
    }

    const glm::vec3   side = glm::normalize(glm::cross(b - a, eye - a)) * h;
    const gfx::Vertex q[4]{{a - side, {-1.f, 0.f}, colorA},
                           {a + side, {1.f, 0.f}, colorA},
                           {b + side, {1.f, 0.f}, colorB},
                           {b - side, {-1.f, 0.f}, colorB}};
    for (const int i : {0, 1, 2, 0, 2, 3})
    {
        v.pushBack(q[i]);
    }
}

// ----------------------------------------------------------------------------
// The corner's buttons: Back to game, Search, Console, VR Settings, Advanced Settings, Levels, Map Library, Relighting,
// Checklist
// ----------------------------------------------------------------------------

// A column at the panel's top left, over every menu: "Back to game" (closes the menu, which reopens where it was),
// "Quicksave" and "Quickload" (the same quick slot as the keyboard bindings), "Search" and "Console" (Quake's console
// with a keyboard: commands typed in the headset), "VR Settings" (the VR Settings page), "Advanced Settings" (the
// Advanced Settings page), "Download Maps" (the Map Library), "Play Custom Map" (Ironwail's level list), "Relighting"
// (Graphics > Relighting) and, at Menu Detail: Developer, "Toolgun", "Save Default" (the settings changed from their
// defaults written for review, a second press confirming: vr_propose_defaults.hpp) and "Checklist" (the playtest
// checklist, its open items counted on it; vr_checklist.hpp), from any page. The laser clicks them; the sticks reach
// them too (focus): a click of either stick on any menu, or on a VR page up from its first setting (down from its
// last).
enum Tool
{
    ToolBack,
    ToolQuicksave,
    ToolQuickload,
    // (Main Menu retired: the breadcrumb trail's first crumb is it, from every menu; menunav4, his item 9.)
    ToolSearch, // the VR menus' Search page (vr_menu_search.inc)
    ToolFavorites,
    ToolConsole,  // Quake's console with a keyboard (vr_menu_console.inc)
    ToolSettings, // the Options page (the merged Options, the VR menu's root)
    ToolAdvanced,
    // (Download Maps before Play Custom Map, as the main menu has them: menunav4, his item 10.)
    ToolMaps, // the map browser: the external map index, installed and played from here (vr_menu_maps.inc)
    ToolLevels,
    ToolRelighting,   // Graphics > Relighting (the map's lights baked again: vr_relight)
    ToolNewPanel,     // another menu panel (MULTI_MENU.md): in the headset only
    ToolObs,          // OBS's recording (vr_obs.cpp): its state and time, a press starts or stops it; while OBS answers
    ToolRecording,    // Graphics > Recording (the desktop window's view, the spectator camera, OBS)
    ToolToolgun,      // a toolgun in the main hand, the off hand when the main hand holds something (Developer only)
    ToolSaveDefaults, // the settings changed from their defaults written for review (vr_propose_defaults; Developer only)
    ToolChecklist,    // (the last: shown at Menu Detail: Developer only)
    ToolCount
};

// Each named as the menu row that opens the same (his words 2026-11-30): the main menu's Options (menumerge: VR
// Settings merged into it), Advanced Settings, Play Custom Map and Download Maps, Graphics' Relighting, Debug's
// Checklist. (The checklist's count after its label: "Checklist 99" at most; the column as wide as the widest,
// "Play Custom Map".)
constexpr const char*
    toolLabels[ToolCount]{"Back to game",
                          "Quicksave",
                          "Quickload",
                          "Search",
                          "Favorites",
                          "Console",
                          "Options",
                          "Adv. Settings",
                          "Download Maps",
                          "Play Custom Map",
                          "Relighting",
                          "New Panel",
                          "OBS",
                          "Recording",
                          "Toolgun",
                          "Save Default",
                          "Checklist 99"};

// Their names for the tests' commands (vr_mock_laser, vr_mock_mouse).
constexpr const char*
    toolNames[ToolCount]{"back",
                         "quicksave",
                         "quickload",
                         "search",
                         "favorites",
                         "console",
                         "settings",
                         "advanced",
                         "maps",
                         "levels",
                         "relighting",
                         "newpanel",
                         "obs",
                         "recording",
                         "toolgun",
                         "savedefaults",
                         "checklist"};

// menulayout (his words 2026-11-30): the OBS button's label is OBS's state, short ("OBS: Idle", "OBS: 00:12:34" while
// recording: vr_obs.cpp, Banner::text) with its light at the button's right end: muted grey, a blinking red while
// recording. The label keeps within the column's width (as wide as "Advanced Settings") less the light's room: 15
// letters at most (vr_obs.cpp).
constexpr float     obsLightRadius = 2.5f;
constexpr glm::vec4 obsIdleLight{0.42f, 0.42f, 0.42f, 1.f};    // muted grey (the menus' recolour leaves greys alone)
constexpr glm::vec4 obsRecordingLight{1.f, 0.12f, 0.08f, 1.f}; // bright red
constexpr double    obsBlink    = 1.0; // seconds a blink takes while recording: lit for obsBlinkLit of them
constexpr double    obsBlinkLit = 0.6;

// The OBS button's light: grey while not recording, a blinking bright red while recording, a steady dim red paused.
[[nodiscard]] glm::vec4 obsLight(const qvr::obs::Banner& o)
{
    if (!o.recording)
    {
        return obsIdleLight;
    }
    glm::vec4 c = obsRecordingLight;
    if (o.paused)
    {
        c.a = 0.45f;
        return c;
    }
    const double phase = realtime / obsBlink - static_cast<double>(static_cast<long long>(realtime / obsBlink));
    c.a                = phase < obsBlinkLit ? 1.f : 0.2f;
    return c;
}

// Save Default: a first press arms it ("Press again", saveDefaultsConfirm seconds), a second writes the proposal file
// (vr_propose_defaults.hpp); then it says "Saved N" for saveDefaultsShown seconds.
constexpr double saveDefaultsConfirm = 3.0;
constexpr double saveDefaultsShown   = 5.0;
constexpr double saveDefaultsWarm = 0.001; // seconds a frame of the menu pages built ahead while armed (warmSaveDefaults)
struct SaveDefaultsButton
{
    double armedAt{-1e9};  // realtime of the first press
    double warmedAt{-1e9}; // of the last frame that built pages ahead (once a frame)
    bool   warmed{false};  // every page the save's menu paths need built (since the first press)
    double savedAt{-1e9};  // of the save
    int    saved{0};       // settings written (-1: the file could not be written)
    char   label[16]{};    // "Saved 123", "Not saved"
};
SaveDefaultsButton saveDefaultsButton;

// While Save Default is armed, the menu pages its menu paths walk are built a little each frame (about a millisecond:
// menu::warmSettingPaths), so the second press finds them built (savelag, 2026-12-03: 40 ms of pages the first time).
void warmSaveDefaults()
{
    SaveDefaultsButton& s = saveDefaultsButton;
    if (s.warmed || s.warmedAt == realtime || realtime - s.armedAt > saveDefaultsConfirm)
    {
        return;
    }
    s.warmedAt = realtime;
    s.warmed   = menu::warmSettingPaths(saveDefaultsWarm);
}

// The buttons shown: the Checklist (the last) only at Menu Detail: Developer (the playtest checklist is the author's).
[[nodiscard]] int toolsShown()
{
    return menu::developerLevel() ? ToolCount : ToolToolgun;
}

// The Capture Frame button (vr_renderdoc.cpp): only at Menu Detail: Developer, and only while RenderDoc is attached.
[[nodiscard]] bool renderdocShown()
{
    return menu::developerLevel() && qvr::renderdoc::attached();
}

// The bottom left corner's rows, from the bottom: 0 the spectator camera's switch (the headset's), 1 the RenderDoc
// button (Developer, RenderDoc attached). (menulayout: OBS's row and the Recording button are the sidebar's buttons
// now.) The flat screen's VR layout has no spectator camera's switch (its window shows no headset's mirror), so the
// rest are a row lower; its top row -1: none.
[[nodiscard]] int cornerRowShift()
{
    return qvr::menuui::inHeadset() ? 0 : 1;
}

[[nodiscard]] int cornerTopRow()
{
    return renderdocShown() ? 1 : 0; // (as bannerRowLayout takes it)
}

// The corner's rows shown (0: none, the flat screen's VR layout without RenderDoc).
[[nodiscard]] int cornerRows()
{
    return cornerTopRow() - cornerRowShift() + 1;
}

// New Panel only in the headset (its panels are), and Console only with VR on (on a flat screen Quake's own ~ key opens
// the console; his words 2026-11-30): on a flat screen they are left out, the buttons after them nearer (toolSlot).
// OBS only while OBS answers (or is found and says why not: vr_obs.cpp).
[[nodiscard]] bool toolHidden(int tool)
{
    if (tool == ToolNewPanel)
    {
        return !qvr::menuui::inHeadset();
    }
    if (tool == ToolObs || tool == ToolRecording)
    {
        return !qvr::menuui::active() || (tool == ToolObs && !qvr::obs::banner().shown);
    }
    return tool == ToolConsole && !vrActive();
}

[[nodiscard]] int toolSlot(int tool)
{
    int slot = tool;
    for (int t = 0; t < tool; t++)
    {
        slot -= toolHidden(t) ? 1 : 0;
    }
    return slot;
}

// Menu Look: the buttons in groups, vr_menu_toolbar_groups pixels between them: the game (Back to game), saves, menus
// and settings (Search, Console, Options, Advanced Settings: menunav4, his item 9), levels (Download Maps, Play Custom
// Map), tools (Relighting, New Panel), recording (OBS, Recording), the developer's.
[[nodiscard]] bool toolGroupStart(int tool)
{
    return tool == ToolQuicksave || tool == ToolSearch || tool == ToolConsole || (tool == ToolSettings && !vrActive()) ||
           tool == ToolMaps || tool == ToolRelighting || tool == ToolObs || tool == ToolToolgun;
}

[[nodiscard]] int toolGroupsBefore(int tool)
{
    int groups = 0;
    for (int t = 1; t <= tool; t++)
    {
        groups += !toolHidden(t) && toolGroupStart(t) ? 1 : 0;
    }
    return groups;
}

[[nodiscard]] float toolGroupGap()
{
    return CLAMP(0.f, vr_menu_toolbar_groups.value, 12.f);
}

// The last button shown.
[[nodiscard]] int lastTool()
{
    return toolHidden(toolsShown() - 1) ? toolsShown() - 2 : toolsShown() - 1;
}

// A button's label: on a menu panel after the first (MULTI_MENU.md), Back to game closes that panel only.
[[nodiscard]] const char* toolLabel(int tool)
{
    if (tool == ToolSaveDefaults)
    {
        SaveDefaultsButton& s = saveDefaultsButton;
        if (realtime - s.armedAt <= saveDefaultsConfirm)
        {
            return "Press again";
        }
        if (realtime - s.savedAt <= saveDefaultsShown)
        {
            if (s.saved < 0)
            {
                return "Not saved";
            }
            q_snprintf(s.label, sizeof(s.label), "Saved %d", s.saved);
            return s.label;
        }
    }
    return tool == ToolBack && menu::currentInstance() > 0 ? "Close Panel" : toolLabels[tool];
}

// Whether a quick.sav is there (load quick's lookup: the game's folder, then the base folders): looked for on disk at
// most once a second for the buttons drawn each frame, and afresh when `fresh` (the button pressed).
struct QuickSaveSeen
{
    double at{-1e9}; // realtime it was looked for
    bool   found{false};
};
QuickSaveSeen quickSaveSeen;

[[nodiscard]] bool quickSaveThere(bool fresh)
{
    QuickSaveSeen& q = quickSaveSeen;
    if (!fresh && realtime >= q.at && realtime - q.at < 1.0)
    {
        return q.found;
    }
    q.at    = realtime;
    q.found = Sys_FileExists(va("%s/quick.sav", com_gamedir));
    for (int i = com_numbasedirs - 1; i >= 0 && !q.found; i--)
    {
        q.found = Sys_FileExists(va("%s/quick.sav", com_basedirs[i]));
    }
    return q.found;
}

// Match save quick's restrictions and load quick's file lookup. Leave unavailable buttons in the same place, so
// opening a menu before a game or after dying never moves the other shortcuts under the laser. `fresh`: the files
// looked at now (a press), not as seen up to a second ago (the buttons drawn).
[[nodiscard]] const char* toolUnavailable(int tool, bool fresh = false)
{
    if (tool == ToolNewPanel)
    {
        glm::vec3 corner, xAxis, yAxis;
        if (!qvr::menuui::inHeadset() || !panel::menuQuad(hands::current(), 0, corner, xAxis, yAxis))
        {
            return "Only with the menu in the headset";
        }
        if (menu::openInstances() >= menu::instanceCount)
        {
            return "Three panels open at most";
        }
    }
    if (tool == ToolToolgun)
    {
        if (!qvr::svstatus::local().singlePlayer() || qvr::menuserver::deathmatchGame())
        {
            return "Only in a local single-player game";
        }
        if (cl.stats[STAT_HEALTH] <= 0)
        {
            return "Not while dead";
        }
        return nullptr;
    }
    if (tool == ToolQuicksave)
    {
        const auto server = qvr::svstatus::local();
        if (!server.active)
        {
            return "Not playing a local game";
        }
        if (VR_ArenaNoSave())
        {
            return "No saving in Arena Mode";
        }
        if (VR_RunIronman())
        {
            return "Ironman: no saving";
        }
        if (qvr::svstatus::local().noMonsters)
        {
            return "Cannot save with nomonsters";
        }
        if (cl.intermission)
        {
            return "Cannot save in intermission";
        }
        if (server.capacity != 1 && qvr::menuserver::deathmatchGame()) // (a coop host saves: vr_coopsave.cpp)
        {
            return "Cannot save deathmatch games";
        }
        if (const auto player = qvr::localmotion::host().sample(CL_SeatIndex()); player.valid && !player.alive)
        {
            return "Cannot save a dead player";
        }
    }
    else if (tool == ToolQuickload)
    {
        if (Host_IsSaving())
        {
            return "Saving game; try again shortly";
        }
        return quickSaveThere(fresh) ? nullptr : "No quicksave in this game";
    }
    return nullptr;
}

// Where the column goes: across, menu pixels; up and down, from the canvas's top in true pixels
// (menu pixels as wide as they are across: `k` menu rows' pixels each, the canvas's row spacing). The same on a flat
// screen (the VR menu layout's panel; flatclassic: Quake's own menus and their row of icons are gone).
constexpr int         eyeButton   = 3;
constexpr int         newsButton  = 4;
constexpr int         zoomButtons = 5;
constexpr const char* audioVars[] = {"volume", "bgmvolume"};

struct ToolbarLayout
{
    static constexpr float corner = 4.f; // true pixels from the panel's edges
    // The column (and the bottom left corner's rows: OBS's, the spectator camera's switch) large for the laser: 20
    // tall, 4 apart (the author's note vrstart_2026-10-09_14-57-46: they were 14 and 2, easy to miss and to press the
    // one next to it).
    static constexpr float half             = 10.f;             // half a button's height (the column's)
    static constexpr float gap              = 4.f;              // between two buttons (the column's)
    static constexpr float pad              = 6.f;              // the column's icon and label from its buttons' ends
    static constexpr float labelGap         = 5.f;              // a label from its icon
    static constexpr float icon             = 9.f;              // an icon's width
    static constexpr float iconColumnButton = pad + icon + pad; // the column's without its label
    static constexpr float columnGap        = 8.f; // at least this clear of the menu's leftmost text (menu x)

    float left{0.f}, top{0.f}; // the canvas's corner
    float bottom{0.f};         // the canvas's bottom edge (menu y)
    float k{1.f};
    float columnHalf{half}, buttonGap{gap}; // smaller only when the column would reach the bottom corner's rows
    float groupGap{0.f};                    // between groups of buttons (toolGroupGap; the column's, as smaller)
    float x0{0.f}, x1{0.f};                 // the column's edges
    float limit{0.f}; // the nearest the column may come to the menu (menu::contentLeft, less columnGap)
    float zoomRight{0.f}, zoomMid{0.f}; // the column's zoom buttons: their right end (menu x) and middle (menu y)
    bool  labels{false};
    float audioStep{};
    float audioX(int i) const
    {
        return x1 + gap + (i + 0.5f) * audioStep;
    }
    float audioTop() const
    {
        return top + (corner + 7.f) / k;
    }
    float audioEnd() const
    {
        return yc(ToolAdvanced) - (bh() + gap + 16.f) / k;
    }
    int audioAt(float x, float y) const
    {
        if (audioStep < 12.f || y < top + corner / k || y > audioEnd() + 7.f / k)
            return -1;
        for (int i = 0; i < 2; ++i)
            if (za::fabs(x - audioX(i)) < audioStep * 0.5f)
                return i;
        return -1;
    }
    void adjustAudio(int i, float y) const
    {
        const float frac  = CLAMP(0.f, (audioEnd() - y) / (audioEnd() - audioTop()), 1.f);
        const float value = za::lround(frac * 100.f) * 0.01f;
        if (za::fabs(Cvar_VariableValue(audioVars[i]) - value) > .00001f)
        {
            Cvar_SetValue(audioVars[i], value);
            menu::editedSetting(audioVars[i]);
        }
    }

    // Half a button's height (true pixels), and a button's middle (menu y).
    [[nodiscard]] float bh() const
    {
        return columnHalf;
    }
    [[nodiscard]] float yc(int tool) const
    {
        return top + (corner + columnHalf + toolSlot(tool) * (2.f * columnHalf + buttonGap) +
                      toolGroupsBefore(tool) * groupGap) /
                         k;
    }

    // A button's left and right edges.
    [[nodiscard]] float bx0(int) const
    {
        return x0;
    }
    [[nodiscard]] float bx1(int) const
    {
        return x1;
    }

    // The zoom buttons (zoomOut "-", zoomIn "+"): small squares, side by side (menulayout, his words 2026-11-30) in the
    // canvas's bottom right corner, right-aligned over the version box
    // (as far above it as it is from the canvas's edges: zoomRight, zoomMid). Their middle (menu y), half height (true
    // pixels), left edge, side (menu x).
    [[nodiscard]] float zoomYc() const
    {
        return zoomMid;
    }
    [[nodiscard]] float zoomHalf() const
    {
        return half;
    }
    [[nodiscard]] float zoomSide() const
    {
        return 2.f * zoomHalf();
    }
    // The third button, "RESET" (the shipped size, the flat panel's middle too): wide enough for its label.
    [[nodiscard]] float zoomWidth(int button) const
    {
        return button == newsButton ? 90.f : button == 2 ? 8.f * 5.f + 6.f : zoomSide();
    }
    [[nodiscard]] float zoomGap() const
    {
        return gap;
    }
    [[nodiscard]] float zoomsWidth() const
    {
        return menuui::zoomButtonsWidth;
    }
    [[nodiscard]] float zoomX0(int button) const
    {
        const float first = zoomRight - zoomsWidth();
        if (button == newsButton)
            return first;
        if (button == eyeButton)
            return zoomRight - zoomSide();
        return first + zoomWidth(newsButton) + zoomGap() + static_cast<float>(button) * (zoomSide() + zoomGap());
    }
    // Their top edge (menu y).
    [[nodiscard]] float zoomTop() const
    {
        return zoomYc() - zoomHalf() / k;
    }
    // What a click on one takes: half the gap round it.
    [[nodiscard]] bool zoomHit(int button, float x, float y) const
    {
        if (VR_MenuPreview() && button != eyeButton)
            return false;
        const float g    = zoomGap() * 0.5f;
        const float half = (zoomHalf() + g) / k;
        return x >= zoomX0(button) - g && x <= zoomX0(button) + zoomWidth(button) + g && y >= zoomYc() - half &&
               y <= zoomYc() + half;
    }

    // The last button's bottom edge (menu y), and the buttons' right edge.
    [[nodiscard]] float buttonsBottom() const
    {
        return yc(lastTool()) + bh() / k;
    }
    [[nodiscard]] float right() const
    {
        return audioStep >= 12.f ? x1 + gap + 2.f * audioStep : bx1(lastTool());
    }

    // What a click on `tool` takes: as far as the panel's edges, split halfway between buttons.
    [[nodiscard]] bool hit(int tool, float x, float y) const
    {
        const bool  last = tool == lastTool();
        const float y0   = tool == 0 ? top : yc(tool) - (columnHalf + buttonGap * 0.5f) / k;
        const float y1   = yc(tool) + (columnHalf + (last ? 2.f : buttonGap * 0.5f)) / k;
        return x >= left && x <= x1 + 2.f && y >= y0 && y <= y1;
    }
};

constexpr int columnInset = 8; // Ironwail's lists this far inside the content column's edges (menu x: VR_MenuBounds)

static_assert(2.f * ToolbarLayout::half == menuui::zoomButtonsHeight, "vr_menuui.hpp");
static_assert(3.f * 2.f * ToolbarLayout::half + 4.f * ToolbarLayout::gap + 46.f + 90.f == menuui::zoomButtonsWidth,
              "vr_menuui.hpp");

// From the menu canvas's transform (as the menus lay out, and whether or not it is the one set).
[[nodiscard]] ToolbarLayout toolbarLayout()
{
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float         right;
    ToolbarLayout l;
    Draw_GetTransformBounds(&t, &l.left, &l.top, &right, &l.bottom);
    l.k = za::fmax(1.f, -t.scale[1] * vid.guiheight / (t.scale[0] * vid.guiwidth)); // as Painter's

    // All as wide as the widest label, in the panel's left edge (menulayout, his words 2026-11-30: "completely to the
    // left of the menu"), clear left of what the menus draw (the VR pages' labels reach left of Quake's 320 columns,
    // right-aligned to the values' column; Ironwail's lists span the canvas's middle): no nearer the menu than `limit`
    // (menu::contentLeft); where the labels do not fit, only the icons, in the corner.
    float widest = 0.f;
    for (const char* label : toolLabels)
    {
        widest = za::fmax(widest, 8.f * static_cast<float>(ZA_STRLEN(label)));
    }
    const float width = ToolbarLayout::pad + ToolbarLayout::icon + ToolbarLayout::labelGap + widest + ToolbarLayout::pad;
    l.limit    = menu::contentLeft() - ToolbarLayout::columnGap;
    l.x0       = l.left + ToolbarLayout::corner;
    l.x1       = l.x0 + width;
    l.labels   = l.x1 <= l.limit;
    l.groupGap = toolGroupGap();
    {
        // The zoom buttons over the version box, bottom right (vr_menubrand.cpp: zoomCorner).
        float zoomBottom = l.bottom;
        menuui::zoomCorner(l.zoomRight, zoomBottom);
        l.zoomMid = zoomBottom - ToolbarLayout::half / l.k;

        // Keep every shortcut above the bottom left corner's rows (the spectator camera's switch, RenderDoc's) even
        // with Menu Height and Row Spacing at their smallest. Normal panels keep the author's large targets;
        // constrained panels fit the column as a whole.
        const int   rows    = cornerRows();
        const float reserve = rows > 0 ? ToolbarLayout::corner +
                                             static_cast<float>(rows) * (2.f * ToolbarLayout::half + ToolbarLayout::gap)
                                       : 0.f;
        const float room    = (l.bottom - l.top) * l.k - ToolbarLayout::corner - reserve;
        const float height  = toolsShown() * (2.f * ToolbarLayout::half + ToolbarLayout::gap) - ToolbarLayout::gap +
                              static_cast<float>(toolGroupsBefore(lastTool())) * l.groupGap;
        const float fit     = za::fmin(1.f, za::fmax(0.1f, room / height));
        l.columnHalf *= fit;
        l.buttonGap *= fit;
        l.groupGap *= fit;
    }
    if (!l.labels)
    {
        l.x0 = l.left + ToolbarLayout::corner;
        l.x1 = l.x0 + ToolbarLayout::iconColumnButton;
    }
    if (VR_MenuPreview())
    {
        float x0, x1, y0, y1;
        if (menuui::contentColumn(x0, x1, y0, y1))
        {
            l.zoomRight = za::fmin(right, x1 + l.zoomSide());
            l.zoomMid   = y1 - l.zoomHalf() / l.k;
        }
    }
    else
    {
        l.audioStep = za::fmin(20.f, (l.limit - l.x1 - ToolbarLayout::gap) * 0.5f);
    }
    return l;
}

struct Toolbar
{
    int       menu{m_none}; // the menu it was last drawn over (m_none: not drawn)
    int       hovered{-1};  // the button under the laser
    int       drawnFrame{-10};
    bool      preview{};
    int       audioDrag{-1};
    int       zoomHovered{-1};         // the zoom button under it (0 "-", 1 "+", 2 "RESET")
    int       focused{-1};             // the button the sticks selected (-1: the menu has the selection)
    bool      bannerHovered{false};    // the spectator camera's switch under the laser
    bool      renderdocHovered{false}; // the RenderDoc button above it (vr_renderdoc.cpp)
    bool      linkHovered{false};      // the version box's Ko-fi link under the laser
    int       focusMenu{m_none};
    glm::vec2 focusMouse{0.f}; // the laser's spot when they did: moving it on gives the selection back
};
Toolbar toolbars[menu::instanceSlots]; // each menu panel's (MULTI_MENU.md): the current menu's, tb()

[[nodiscard]] Toolbar& tb()
{
    return toolbars[menu::currentInstance()];
}

// The status box (VR_MenuDrawStatus) as last drawn: its lines' count and the longest's length, for the menus' rows to
// keep clear of it (menuui::statusBottom).
struct StatusBox
{
    int lines{0}; // its rows of text
    int gaps{0};  // and the gaps between its groups (menulayout3, his item 26)
    int widest{0};
    int room{0}; // the most characters a row may have: as fit beside the content column (wrapped beyond)
};
StatusBox statusBox;

// Its size: small on a flat screen (the menu's canvas is near the window's size); nearer the corner buttons' 8 in the
// headset. Measured in true pixels down (the box, the rows' tops), as the Painter draws: on a page whose rows are
// spaced out (vr_menu_spacing, the canvas's y scaled by k) the characters keep their size (Draw_KeepMenuGlyphSize),
// so the rows are placed in true pixels too, and the box fits them on every page.
struct StatusMetrics
{
    float               size, step, pad;
    [[nodiscard]] float gap() const
    {
        return step * 0.6f;
    } // between two groups of rows
    [[nodiscard]] float width(int widest) const
    {
        return size * static_cast<float>(widest) + 2.f * pad;
    }
    [[nodiscard]] float height(int lines, int gaps) const
    {
        return step * static_cast<float>(lines) + gap() * static_cast<float>(gaps) + 2.f * pad - (step - size);
    }
    [[nodiscard]] float height(const StatusBox& b) const
    {
        return height(b.lines, b.gaps);
    }
};
[[nodiscard]] StatusMetrics statusMetrics()
{
    const bool headset = menuui::active();
    return {headset ? 7.f : 5.f, headset ? 9.f : 7.f, 4.f};
}
constexpr int statusReserve = 40; // the box taken as this many characters wide at least, for the rows below it (so
                                  // that a line growing by a digit does not move them)

// The most characters a status row may have (menulayout3, his item 26): as fit between the content column (and its gap)
// and the canvas's right corner; 1000 where the column is not shown; 12 at least.
[[nodiscard]] int statusRoom(const StatusMetrics& m)
{
    float cx0, cx1, cy0, cy1;
    if (!menuui::contentColumn(cx0, cx1, cy0, cy1))
    {
        return 1000;
    }
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float left, top, right, bottom;
    Draw_GetTransformBounds(&t, &left, &top, &right, &bottom);
    const float room = right - ToolbarLayout::corner - (cx1 + CLAMP(0.f, vr_menu_column_gap.value, 64.f)) - 2.f * m.pad;
    return q_max(12, static_cast<int>(room / m.size));
}

// On a flat screen the desktop mouse lights a button up only once it has moved over the menus (until then the menus'
// mouse is where it was last, or where the laser left it).
struct FlatMouse
{
    glm::vec2 seen{0.f};
    int       frame{-10}; // the frame the buttons were last drawn in (host_framecount)
    bool      moved{false};
};
FlatMouse flatMouse;

// The zoom button at a spot of the menu (0 "-", 1 "+", 2 "RESET"; -1: none).

[[nodiscard]] int zoomAt(float x, float y)
{
    if (tb().menu != m_state)
    {
        return -1;
    }
    const ToolbarLayout l = toolbarLayout();
    for (int z = 0; z < zoomButtons; z++)
    {
        if (l.zoomHit(z, x, y))
        {
            return z;
        }
    }
    return -1;
}

// The button at a spot of the menu (-1: none; the zoom buttons come first, the row's last icon's click reaching them).
[[nodiscard]] int toolAt(float x, float y)
{
    if (VR_MenuPreview() || tb().menu != m_state || zoomAt(x, y) >= 0)
    {
        return -1;
    }
    const ToolbarLayout l = toolbarLayout();
    for (int t = 0; t < toolsShown(); t++)
    {
        if (!toolHidden(t) && l.hit(t, x, y))
        {
            return t;
        }
    }
    return -1;
}

// The breadcrumb trail (menulayout3, his item 18: "at the very top of the menu ... each breadcrumb individually clickable
// ... a distinct look"): along the content column's top, from its left, each crumb a small chip (its page's name) with a
// chevron to the next, the last (where the menu is) lit; where they do not all fit, the root, "..." and the last ones.
struct CrumbLayout
{
    static constexpr int   max = 16;
    static constexpr float top = 3.f; // the chips from the column's top (true pixels)
    float                  pad{4.f};  // a chip's text from its ends (vr_menu_crumb_pad[_vr] + 1)
    menu::Crumb            crumbs[max]{};
    float                  x0[max]{}, x1[max]{}; // each chip's ends (menu x; x1 < x0: left out)
    int                    n{0};
    float                  ellipsisX{-1e9f}; // where "..." is drawn (menu x; -1e9: nothing left out)
    float                  yc{0.f}, half{0.f}, size{0.f}, k{1.f};
    float                  bottom{-1e9f}; // the chips' bottom (menu y)
};

[[nodiscard]] CrumbLayout crumbLayout()
{
    CrumbLayout c;
    float       cx0, cx1, cy0, cy1;
    if (!menuui::contentColumn(cx0, cx1, cy0, cy1) || M_WaitingForKeyBinding())
    {
        return c;
    }
    c.n = menu::breadcrumbs(c.crumbs, CrumbLayout::max);
    if (c.n <= 0)
    {
        return c;
    }
    c.k    = toolbarLayout().k;
    c.size = 8.f; // (the rows' letters: readable on a flat screen's panel too)
    // (menunav4, his item 8: chunkier in the headset, the padding a setting each, Menu Look's.)
    const float room  = CLAMP(0.f, menuui::inHeadset() ? vr_menu_crumb_pad_vr.value : vr_menu_crumb_pad.value, 10.f);
    c.pad             = room + 1.f;
    c.half            = c.size * 0.5f + room;
    c.yc              = cy0 + (CrumbLayout::top + c.half) / c.k;
    c.bottom          = cy0 + (CrumbLayout::top + 2.f * c.half) / c.k;
    const float sep   = c.size * 2.f; // a chevron's room between two chips
    const auto  width = [&](int i) { return 2.f * c.pad + c.size * static_cast<float>(ZA_STRLEN(c.crumbs[i].label)); };
    // Left out from the second on while they do not fit (the root and the last always shown).
    const float avail = cx1 - cx0 - 2.f * c.pad;
    float       total = 0.f;
    for (int i = 0; i < c.n; i++)
    {
        total += width(i) + (i > 0 ? sep : 0.f);
    }
    int         skipTo   = 1; // the crumbs 1 .. skipTo - 1 left out
    const float ellipsis = c.size * 3.f + sep;
    while (total > avail && skipTo < c.n - 1)
    {
        total -= width(skipTo) + sep;
        if (skipTo == 1)
        {
            total += ellipsis;
        }
        skipTo++;
    }
    float x = cx0 + c.pad;
    for (int i = 0; i < c.n; i++)
    {
        if (i > 0 && i < skipTo)
        {
            c.x0[i] = 0.f;
            c.x1[i] = -1.f;
            if (i == 1)
            {
                c.ellipsisX = x + sep;
                x += ellipsis;
            }
            continue;
        }
        x += i > 0 ? sep : 0.f;
        c.x0[i] = x;
        c.x1[i] = x + width(i);
        x       = c.x1[i];
    }
    return c;
}

// The crumb at a spot of the menu (-1: none; the last, where the menu is, too).
[[nodiscard]] int crumbAt(const CrumbLayout& c, float x, float y)
{
    if (y < c.yc - c.half / c.k || y > c.yc + c.half / c.k)
    {
        return -1;
    }
    for (int i = 0; i < c.n; i++)
    {
        if (c.x1[i] >= c.x0[i] && x >= c.x0[i] - 1.f && x <= c.x1[i] + 1.f)
        {
            return i;
        }
    }
    return -1;
}

int crumbHovered = -1; // seat-shared: the crumb under the laser or the mouse as last drawn

void drawCrumbs(const Painter& p)
{
    const CrumbLayout c = crumbLayout();
    crumbHovered        = -1;
    if (c.n <= 0)
    {
        return;
    }
    if (menuui::pointerOn(true))
    {
        crumbHovered = crumbAt(c, m_mousex, m_mousey);
    }
    for (int i = 0; i < c.n; i++)
    {
        if (c.x1[i] < c.x0[i])
        {
            continue;
        }
        const bool here = i == c.n - 1;
        const bool hot  = i == crumbHovered && !here;
        menuui::drawCrumbChip(c.x0[i], c.x1[i], c.yc, c.half, c.size, c.pad, c.crumbs[i].label, hot, here, !here);
    }
    if (c.ellipsisX > -1e8f)
    {
        for (int d = 0; d < 3; d++)
        {
            p.disc(c.ellipsisX + c.size * (0.5f + static_cast<float>(d)), c.yc, 1.f, colors::fill);
        }
    }
}

void focusTool(int tool)
{
    tb().focused    = tool;
    tb().focusMenu  = m_state;
    tb().focusMouse = {m_mousex, m_mousey};
}

// The page "Back to game" left (m_none: none), to open again.
struct Remembered
{
    int  state{m_none};
    int  vrPage{0};
    bool list{false}; // a list's selection and scroll
    int  cursor{0};
    int  scroll{0};
};
Remembered remembered;

// The menu to reopen for `state`: the one under a dialog (the skill and quit menus: the menu they
// came from; a mod's details: the mods), the first page of a flow that cannot be resumed on its own
// (the multiplayer game setup, searches and server lists: the multiplayer menu); m_none for the
// main menu (nothing to remember) or none.
[[nodiscard]] int reopenable(int state)
{
    if (state == m_skill)
    {
        state = m_skill_prevmenu;
    }
    else if (state == m_quit)
    {
        state = m_quit_prevstate;
    }
    else if (state == m_confirm)
    {
        state = M_Confirm_PrevState();
    }

    switch (state)
    {
        case m_calibration:
            return m_gamepad;
        case m_lanconfig:
        case m_gameoptions:
        case m_search:
        case m_slist:
            return m_multiplayer;
        case m_main:
        case m_skill:
        case m_quit:
        case m_confirm:
            return m_none;
        default:
            return state;
    }
}

// The spectator camera's switch, in the bottom left corner of every menu in the headset (the VR menu style): whether
// the window shows the spectator camera (a whole extra render of the scene: so that it is not left on after
// recording), a click switches it (Graphics > Recording > Window View, and the desktop mirror on if it was off).
[[nodiscard]] bool spectatorOn()
{
    return vr_mirror.value > 0.f && static_cast<int>(vr_window_view.value) == 2;
}

struct BannerLayout
{
    float       x0{0.f}, x1{0.f}, yc{0.f};
    const char* text{""};
};

// A row's light (its middle) and text from its left end, as the column's icons and labels.
constexpr float bannerLightX = ToolbarLayout::pad + 3.f;
constexpr float bannerTextX  = ToolbarLayout::pad + 6.f + ToolbarLayout::labelGap;

// From the panel's left edge, as the column (menulayout), the long text where it ends clear of the menu, else the
// short. `row` 0 the spectator camera's switch, 1 the RenderDoc button above it; its text `textX` from its left end
// (after the light).
[[nodiscard]] BannerLayout bannerRowLayout(const ToolbarLayout& l, const char* const (&texts)[2], int row, float textX = bannerTextX)
{
    BannerLayout b;
    row -= cornerRowShift();
    b.yc = l.bottom - (ToolbarLayout::corner + ToolbarLayout::half +
                       static_cast<float>(row) * (2.f * ToolbarLayout::half + ToolbarLayout::gap)) /
                          l.k;
    b.x0 = l.left + ToolbarLayout::corner;
    for (const char* text : texts)
    {
        b.text = text;
        b.x1   = b.x0 + textX + 8.f * static_cast<float>(ZA_STRLEN(text)) + ToolbarLayout::pad;
        if (b.x1 <= l.limit)
        {
            return b;
        }
    }
    return b;
}

[[nodiscard]] BannerLayout bannerLayout(const ToolbarLayout& l)
{
    const bool        on = spectatorOn();
    const char* const texts[2]{on ? "Spectator camera: On" : "Spectator camera: Off",
                               on ? "Spectator: On" : "Spectator: Off"};
    return bannerRowLayout(l, texts, 0);
}

// Whether a spot of the menu is on the bottom left corner's row `row` laid out as `b` (from the panel's left edge, half
// the gap above and below it, the bottom one's down to the panel's bottom; drawn over this menu: the VR style's).
[[nodiscard]] bool cornerRowAt(const ToolbarLayout& l, const BannerLayout& b, int row, float x, float y)
{
    const float reach = (ToolbarLayout::half + ToolbarLayout::gap * 0.5f) / l.k;
    return tb().menu == m_state && qvr::menuui::active() && x >= l.left && x <= b.x1 + 2.f && y >= b.yc - reach &&
           (row == cornerRowShift() ? y <= l.bottom : y < b.yc + reach);
}

// The spectator camera's switch (in the headset only).
[[nodiscard]] bool bannerAt(float x, float y)
{
    if (!qvr::menuui::inHeadset())
    {
        return false;
    }
    const ToolbarLayout l = toolbarLayout();
    return cornerRowAt(l, bannerLayout(l), 0, x, y);
}

// The RenderDoc button (Capture Frame), above the switch.
constexpr int              renderdocRow   = 1;
constexpr float            renderdocTextX = ToolbarLayout::pad + 6.f + ToolbarLayout::labelGap;
[[nodiscard]] BannerLayout renderdocBannerLayout(const ToolbarLayout& l)
{
    const char* const texts[2]{"RenderDoc: Capture Frame", "Capture Frame"};
    return bannerRowLayout(l, texts, renderdocRow, renderdocTextX);
}
[[nodiscard]] bool renderdocAt(float x, float y)
{
    if (!renderdocShown())
    {
        return false;
    }
    const ToolbarLayout l = toolbarLayout();
    return cornerRowAt(l, renderdocBannerLayout(l), renderdocRow, x, y);
}

// wheelui (his words 2026-11-28): the flat bindings reminder in the menus on a flat screen, left of the menu's rows
// under the corner's buttons (vr_bindpanel.cpp's rows: an action, its keys as caps), its letters as large as fit there
// (the corner buttons' 8 at most), and Setup Bindings under it (bindpanel::setupBindings). Its button as last drawn
// (menu x and y), for the click. panelfix (his words 2026-11-28): on every menu page where it fits (not only the main
// menu; never over the page's content: left of its leftmost text), a margin from the panel's left edge, its bottom left
// corner at the bottom left (keyboard and pad alike: the pad's used to hang under the corner's buttons), above the
// bottom corner's rows (the Recording button, OBS's and RenderDoc's: Setup Bindings reached down over them and lit
// them), the minor rows smaller under their groups' titles.
struct BindPanelMenu
{
    static constexpr float most = 8.f; // the letters' size at most (menu units; vr_menu_bind_panel_scale times it), and the least drawn
    static constexpr float least = 4.f;
    static constexpr float minor = 0.85f; // a minor row's letters, of the main rows'
    static constexpr float gap = 8.f; // from the corner's buttons above, the rows right of it, the corner's rows under it
    static constexpr float boxPad = 6.f;  // its rows from its box's edges (menulayout: true pixels)
    static constexpr float glyph  = 1.5f; // a pad button's glyph (bindpanel2), in letters
    static constexpr float glyphGrow = 1.3f; // (flatmenu3) drawn this much larger round its place's middle, the layout kept
    static constexpr float step = 1.6f;      // a row, in its letters
    static constexpr float headerStep = 1.4f; // a group's title's row (in minor letters), and the space over it (in letters)
    static constexpr float       headerGap = 0.5f;
    static constexpr const char* button    = "Setup Bindings";
    float                        x0{0.f}, x1{-1.f}, y0{0.f}, y1{-1.f};
    int                          frame{-10};   // host_framecount it was drawn in
    int                          menu{m_none}; // the page it was drawn on
    int                          rows{0};      // (vr_bindpanel_report: menuui::bindPanelReport)
    float                        size{0.f};
    float                        top{0.f}, right{0.f}; // the panel's extent drawn (menu units; the report's)
    int                          cols{1};              // 2: the minor rows' groups in a second column (panelsize)
    glm::vec4                    room{0.f};            // x0, y0, x1, y1 (menu units)
    glm::vec4                    box{0.f};             // its box drawn (x0, y0, x1, y1; menu units)
    const char*                  leftOut{"no menu drawn yet"}; // why it was not drawn (nullptr: drawn)
    int                          cornerHits{0};                // the hover's hit test, as last drawn (drawBindPanel)
    float bottom{0.f}, cornerTop{0.f}; // the canvas's bottom, the bottom corner's rows' top (menu y; the report's)
};
BindPanelMenu bindPanelMenu; // seat-shared: the main menu's bindings panel (seat 1's full menu)

[[nodiscard]] bool reminderGivesWay(); // (below: the spectator camera's preview)

[[nodiscard]] bool bindPanelButtonAt(float x, float y)
{
    const BindPanelMenu& b = bindPanelMenu;
    return b.frame >= host_framecount - 1 && b.menu == m_state && key_dest == key_menu && x >= b.x0 && x <= b.x1 &&
           y >= b.y0 && y <= b.y1;
}

// A row's letters `sz` large (true pixels: square on a stretched canvas, Draw_CharacterEx keeping them so), their
// middle at menu y `yc`, from `x`; `tan`: the menus' tan.
void drawBindText(float x, float yc, float sz, const char* text, bool tan)
{
    for (const char* c = text; *c; c++)
    {
        Draw_CharacterEx(x + static_cast<float>(c - text) * sz, yc - sz * 0.5f, sz, sz, tan ? (*c | 128) : *c);
    }
}

// A key's cap (its letters `sz` large, capPad of a letter inside each end, 0.2 of one above and below: keycaps, the
// coordinator's review 2026-12-05: the letters clear of its border) at `kx`, its middle at `yc`: its width.
constexpr float capPad = 0.25f; // (the rows as wide as before: the panel's letters keep their size)
float           drawBindCap(const Painter& p, float kx, float yc, float sz, const char* key)
{
    const float pad = sz * capPad;
    const float w   = static_cast<float>(ZA_STRLEN(key)) * sz + 2.f * pad;
    p.rounded(kx, kx + w, yc, sz * 0.7f + 1.f, 2.f, colors::boxBorder);
    p.rounded(kx + 1.f, kx + w - 1.f, yc, sz * 0.7f, 1.5f, colors::boxFill); // (its border a pixel wide all round)
    drawBindText(kx + pad, yc, sz, key, false);
    return w;
}

void drawBindPanel(const Painter& p, const ToolbarLayout& l)
{
    BindPanelMenu& b = bindPanelMenu;
    b.leftOut        = "off";
    // vrmenu3 (his note vrtesthall_2026-12-02_17-33-11): in the headset too, the VR controllers' bound buttons
    // (bindpanel::headsetRows), its Setup Bindings their binding screen.
    const bool headset = menuui::inHeadset();
    if (m_state == m_none || m_state == m_bindsetup || !(headset ? bindpanel::inHeadsetMenus() : bindpanel::inMainMenu()))
    {
        return; // (the Controller Bindings screen is the bindings themselves)
    }
    if (headset && reminderGivesWay())
    {
        b.leftOut = "the spectator preview's place"; // (specthird: no room for the preview beside it on this page)
        return;
    }
    gadget::BindPanelRow rows[bindpanel::maxRows];
    const int n = headset ? bindpanel::headsetRows(rows, bindpanel::maxRows) : bindpanel::rows(rows, bindpanel::maxRows);
    if (n <= 0)
    {
        b.leftOut = "no rows";
        return;
    }
    // The room: from the panel's left (under the corner's buttons) to the page's leftmost text, from under the corner's
    // buttons to over the bottom corner's rows (or a flat screen's Recording box). menulayout (his words 2026-11-30):
    // in a box of its own (as the version box's), the bottom left corner's, as far from the canvas's edges as that box
    // is from its; its rows `boxPad` inside it.
    const float boxPad = BindPanelMenu::boxPad;
    float       y0     = l.buttonsBottom() + (BindPanelMenu::gap + boxPad) / l.k;
    float       x1     = 0.f;
    if (m_state == m_main)
    {
        float rowsLeft = 0.f, rowsRight = 0.f;
        M_Main_RowsExtent(&rowsLeft, &rowsRight);
        x1 = za::fmin(rowsLeft, menu::contentLeft()) - BindPanelMenu::gap; // (left of the content column too: menulayout3)
    }
    else
    {
        x1 = za::fmin(menu::contentLeft(), menu::contentLeftBelow(y0)) - BindPanelMenu::gap;
    }
    x1 -= boxPad;
    float y1 = l.bottom - (ToolbarLayout::corner + boxPad) / l.k;
    if (menuui::active())
    {
        y1 = za::fmin(y1, menuui::cornerRowsTop() - (BindPanelMenu::gap + boxPad) / l.k);
    }
    const float x0 = l.left + ToolbarLayout::corner + boxPad; // (the bottom left corner for every device)
    // menulayout3 (his item 14): the box no larger than vr_menu_bindpanel_max_width (menu x) by _max_height (true
    // pixels), however much room there is (bottom left aligned, as before).
    x1 = za::fmin(x1, x0 + CLAMP(40.f, vr_menu_bindpanel_max_width.value, 2000.f) - 2.f * boxPad);
    y0 = za::fmax(y0, y1 + boxPad / l.k - CLAMP(40.f, vr_menu_bindpanel_max_height.value, 2000.f) / l.k + boxPad / l.k);
    // In letters: each size's longest action and its keys' caps (each its letters, a quarter letter a side, half a
    // letter apart), the rows' and the groups' titles' height, Setup Bindings's (a letter over it, its own).
    float labelMain = 0.f, keysMain = 0.f, labelMinor = 0.f, keysMinor = 0.f, tallMain = 0.f, tallMinor = 0.f;
    for (int i = 0; i < n; i++)
    {
        const gadget::BindPanelRow& r     = rows[i];
        const float                 label = static_cast<float>(ZA_STRLEN(r.action)) + 1.f;
        float                       k     = 0.f;
        for (int s = 0; s < 2; s++)
        {
            const char* key = r.keys[s];
            k += r.glyphs[s] ? BindPanelMenu::glyph + 0.5f
                 : key[0]    ? static_cast<float>(ZA_STRLEN(key)) + 2.f * capPad + 0.5f
                             : 0.f;
            k += r.icons[s] && !r.glyphs[s] ? BindPanelMenu::glyph + 0.25f : 0.f; // (keycaps: a mouse button's icon)
        }
        float& labelOf     = r.minor ? labelMinor : labelMain;
        float& keysOf      = r.minor ? keysMinor : keysMain;
        labelOf            = za::fmax(labelOf, label);
        keysOf             = za::fmax(keysOf, k);
        const float sz     = r.minor ? BindPanelMenu::minor : 1.f;
        float&      tallOf = r.minor ? tallMinor : tallMain;
        tallOf += BindPanelMenu::step * sz;
        if (r.header[0])
        {
            tallOf += BindPanelMenu::headerGap + BindPanelMenu::headerStep * BindPanelMenu::minor;
        }
    }
    const float wideMain = za::fmax(labelMain + keysMain + 1.f, static_cast<float>(ZA_STRLEN(BindPanelMenu::button)) + 1.f);
    const float wideMinor = (labelMinor + keysMinor) * BindPanelMenu::minor + 1.f;
    const float buttonRows = 1.f + 1.f; // (Setup Bindings: a letter over it, and its letters; 6 true pixels more: buttonH)
    const float buttonH = 6.f;
    const float colGap  = 2.f; // (letters between the two columns)
    // (Heights in true pixels: menu y times l.k on a stretched canvas, as the letters keep square.)
    const float K        = l.k;
    const float scaleMax = BindPanelMenu::most * CLAMP(0.5f, vr_menu_bind_panel_scale.value, 3.f);
    // One column (the main rows, then the groups), or two (the main rows and Setup Bindings; the groups right of them)
    // when the room is too short for one: whichever gives the larger letters.
    const auto fit = [&](float fx1, float fy0, int nc)
    {
        const float h = ((y1 - fy0) * K - buttonH);
        if (nc == 2)
        {
            return tallMinor > 0.f
                       ? za::fmin(scaleMax,
                                  za::fmin((fx1 - x0) / (wideMain + colGap + wideMinor),
                                           h / za::fmax(tallMain + buttonRows, tallMinor)))
                       : 0.f;
        }
        return za::fmin(scaleMax,
                        za::fmin((fx1 - x0) / za::fmax(wideMain, wideMinor), h / (tallMain + tallMinor + buttonRows)));
    };
    float       s    = fit(x1, y0, 1);
    int         cols = 1;
    const float s2   = fit(x1, y0, 2);
    if (s2 > s)
    {
        s    = s2;
        cols = 2;
    }
    b.room      = {x0, y0, x1, y1};
    b.bottom    = l.bottom;
    b.cornerTop = menuui::active() ? menuui::cornerRowsTop() : l.bottom;
    if (s < BindPanelMenu::least)
    {
        b.leftOut = "no room";
        return; // (no room: not drawn)
    }
    b.leftOut        = nullptr;
    b.frame          = host_framecount;
    b.menu           = m_state;
    b.rows           = n;
    b.size           = s;
    b.cols           = cols;
    const float col2 = x0 + (wideMain + colGap) * s; // (the second column's left)
    // From the bottom: Setup Bindings's bottom at the room's.
    float y = y1 - (((cols == 2 ? tallMain : tallMain + tallMinor) + buttonRows) * s + buttonH) / K; // (menu y)
    b.top   = cols == 2 ? za::fmin(y, y1 - tallMinor * s / K) : y;
    b.right = cols == 2 ? col2 + wideMinor * s : x0 + za::fmax(wideMain, wideMinor) * s;
    // Its box (as the version box's, vr_menubrand.cpp), behind the rows: round them and Setup Bindings (the room's
    // bottom), boxPad clear of them.
    {
        const float buttonRight = x0 +
                                  static_cast<float>(ZA_STRLEN(BindPanelMenu::button)) *
                                      za::fmin(s * 1.15f, s + buttonH - 2.f) +
                                  10.f;
        const float bx0 = x0 - boxPad, bx1 = za::fmax(b.right, buttonRight) + boxPad;
        const float by0 = b.top - boxPad / K, by1 = y1 + boxPad / K;
        const float half = (by1 - by0) * K * 0.5f, yc = (by0 + by1) * 0.5f;
        p.rounded(bx0, bx1, yc, half, 3.f, colors::boxBorder);
        p.rounded(bx0 + 1.f, bx1 - 1.f, yc, half - 1.f, 2.f, colors::boxFill);
        b.box = {bx0, by0, bx1, by1};
    }
    float yMain  = y;  // (two columns: where the main column's rows ended)
    float cx     = x0; // the column's left
    bool  second = false;
    for (int i = 0; i < n; i++)
    {
        const gadget::BindPanelRow& r  = rows[i];
        const float                 sz = r.minor ? s * BindPanelMenu::minor : s;
        if (cols == 2 && r.minor && !second)
        {
            second = true;
            yMain  = y;
            cx     = col2;
            y      = y1 - tallMinor * s / K; // (bottom aligned)
        }
        if (r.header[0])
        {
            // A group's title: small, a rule after it to the keys' end.
            y += BindPanelMenu::headerGap * s / K;
            const float hs = s * BindPanelMenu::minor, hc = y + hs * 0.5f / K;
            drawBindText(cx, hc, hs, r.header, false);
            const float rx0 = cx + (static_cast<float>(ZA_STRLEN(r.header)) + 1.f) * hs;
            const float rx1 = cx + (labelMinor + keysMinor) * hs;
            if (rx1 > rx0)
            {
                p.rect(rx0, rx1, hc, 0.5f, colors::boxBorder);
            }
            y += BindPanelMenu::headerStep * hs / K;
        }
        const float yc = y + sz * 0.5f / K;
        drawBindText(cx, yc, sz, r.action, true);
        float kx = cx + (r.minor ? labelMinor : labelMain) * sz;
        for (int slot = 0; slot < 2; slot++)
        {
            const char* key = r.keys[slot];
            // keycaps: a mouse button's icon before its cap (as the glyph below; then the cap).
            const void* g    = r.glyphs[slot] ? r.glyphs[slot] : r.icons[slot];
            const bool  icon = !r.glyphs[slot] && g;
            if (g)
            {
                // A pad's button (bindpanel2): its glyph, square on the stretched canvas, centred on the row. flatmenu3
                // (his words 2026-11-28: hard to read, too small): drawn BindPanelMenu::glyphGrow larger round the same
                // middle; its place in the row (gw) unchanged. On the panel itself, the art's own transparency kept
                // (his note 2026-12-07: "the mouse button icons ... have a black background, I would prefer the bg to
                // be transparent": the dark plate flatmenu3 put under every glyph and mouse icon is gone).
                const float gw = BindPanelMenu::glyph * sz, k = Draw_MenuStretch();
                const float big = gw * BindPanelMenu::glyphGrow, bx = kx - (big - gw) * 0.5f;
                Draw_SubPic(bx,
                            yc - big * 0.5f / k - big * (1.f - 1.f / k) * 0.5f,
                            big,
                            big,
                            static_cast<qpic_t*>(const_cast<void*>(g)),
                            0.f,
                            0.f,
                            1.f,
                            1.f,
                            nullptr,
                            1.f);
                kx += gw + sz * (icon ? 0.25f : 0.5f);
                if (!icon)
                {
                    continue;
                }
            }
            if (key[0])
            {
                kx += drawBindCap(p, kx, yc, sz, key) + sz * 0.5f;
            }
        }
        y += BindPanelMenu::step * sz / K;
    }
    // Setup Bindings: a button under the rows.
    // menulayout3 (his item 31: "needs to stand out a bit more"): its letters a little larger (in the same height) and
    // white, on a warm fill with a bright frame, brighter under the mouse.
    const float by  = (cols == 2 ? yMain : y) + s / K;
    const float sb  = za::fmin(s * 1.15f, s + buttonH - 2.f);
    const float bw  = static_cast<float>(ZA_STRLEN(BindPanelMenu::button)) * sb + 10.f;
    b.x0            = x0;
    b.x1            = x0 + bw;
    b.y0            = by;
    b.y1            = by + (s + buttonH) / K;
    const bool  hot = (headset ? menuui::pointerOn(true) : flatMouse.moved && ui_mouse.value) &&
                      bindPanelButtonAt(m_mousex, m_mousey);            // (the headset's: under the laser)
    const float yc = (b.y0 + b.y1) * 0.5f, half = (s + buttonH) * 0.5f; // (half: true pixels, as Painter takes it)
    p.rounded(b.x0, b.x1, yc, half, 3.f, hot ? colors::thumb : colors::highlightEdge);
    p.rounded(b.x0 + 1.f,
              b.x1 - 1.f,
              yc,
              half - 1.f,
              2.f,
              hot ? glm::vec4{0.62f, 0.36f, 0.10f, 0.97f} : glm::vec4{0.42f, 0.22f, 0.06f, 0.95f});
    drawBindText(b.x0 + 5.f, yc, sb, BindPanelMenu::button, false);
    // The hover's hit test (vr_bindpanel_report; in this canvas: the menu's transform): spots over Setup Bindings (5
    // across, 3 down) that a corner button or row would take too (the column's buttons, the zoom buttons, Recording,
    // RenderDoc's, the spectator camera's switch): 0 when nothing else is under it.
    b.cornerHits = 0;
    for (int i = 0; i < 15; i++)
    {
        const float hx = b.x0 + (b.x1 - b.x0) * static_cast<float>(i % 5) * 0.25f;
        const float hy = b.y0 + (b.y1 - b.y0) * static_cast<float>(i / 5) * 0.5f;
        b.cornerHits += toolAt(hx, hy) >= 0 || zoomAt(hx, hy) >= 0 || renderdocAt(hx, hy) || bannerAt(hx, hy) ? 1 : 0;
    }
}

// The spot vr_mock_laser and vr_mock_mouse take for it (false: not shown).
[[nodiscard]] bool recordingSpot(glm::vec2& spot)
{
    const ToolbarLayout l = toolbarLayout();
    spot                  = {(l.bx0(ToolRecording) + l.bx1(ToolRecording)) * 0.5f, l.yc(ToolRecording)};
    return qvr::menuui::active() && tb().menu == m_state;
}

// The spectator camera's preview (vr_spectator_preview), while it is on: above its switch, as wide as the switch
// (within the column left of Quake's plaque), the window's shape; smaller where the corner's buttons leave less room,
// none where too small to make out. Placed by the 2D pass in the canvas (u0, v0, u1, v1), drawn by the eyes over the
// panel (drawPreview): not into the canvas, which the camera sees in the world (it would show itself, a frame late,
// over and over).
// specthird (his note vrtesthall_2026-12-05_02-56-57: the preview "overlaps the controller binding reminder panel ... it
// should be moved to the right a bit ... make a little bit bigger ... the third person could be a quick button there
// above the preview ... a few other things ... commonly used for recording"): it stands right of the bindings reminder's
// box and the corner's rows, its bottom at the panel's (vr_spectator_preview_y higher), as wide as
// vr_spectator_preview_width where the menu leaves the room (narrower where its rows or help come down beside it;
// vr_spectator_preview_x further right), with a row of quick buttons over it (vr_spectator_preview_buttons): Third
// Person (vr_spectator_third), the field of view in steps (the one in use: third person's or the camera's), the flat
// HUD over it (vr_window_hud_spectator) and Recording Mode (vr_recording_clean). Where nothing fits there (a page whose
// rows come down to the bottom beside the reminder) it is left out while the reminder shows; with no reminder it goes
// above the switch as before (no buttons).
enum SpecButton
{
    SpecThird,
    SpecFov,
    SpecHud,
    SpecClean,
    SpecButtonCount
};
constexpr const char* specButtonNames[SpecButtonCount]{"third", "fov", "hud", "clean"};
constexpr float       specFovSteps[]{70.f, 90.f, 110.f, 130.f, 150.f};

struct PreviewPlace
{
    glm::vec4   image{0.f};
    glm::vec4   frame{0.f};
    int         placed{-10};                // host_framecount when placed
    glm::vec4   box{0.f};                   // the frame (menu x0, y0, x1, y1; the report's)
    glm::vec4   buttons[SpecButtonCount]{}; // each quick button (menu x0, y0, x1, y1); x1 < x0: not shown
    int         buttonsMenu{m_none};        // the page they were drawn on
    int         hovered{-1};                // the quick button under the laser
    const char* where{"not placed"};        // beside the reminder, above the switch (the report's)
    bool        giveWay{false};             // the reminder steps aside for it on this page (no room beside it)
    int         giveWayMenu{m_none};
    int         giveWayPage{-1};
    float tried[6]{}; // the widest try: its left, right limit, the menu's text left of it, its top, the column's right, the canvas's top
};
PreviewPlace previewPlace;

// Whether the bindings reminder steps aside for the preview on the page shown (no room beside it there: placePreview).
[[nodiscard]] bool reminderGivesWay()
{
    const PreviewPlace& pp = previewPlace;
    return pp.giveWay && pp.giveWayMenu == m_state && pp.giveWayPage == (m_state == m_vr ? menu::currentPage() : -1) &&
           vr_spectator_preview.value && spectatorOn() && qvr::menuui::inHeadset() && menu::currentInstance() == 0;
}

[[nodiscard]] cvar_t& specFovCvar()
{
    return vr_spectator_third.value != 0.f && vr_spectator_third_fov.value > 0.f ? vr_spectator_third_fov : vr_spectator_fov;
}

// A quick button's text now (its state in it), and whether it is on (its light).
[[nodiscard]] const char* specButtonText(int i, bool& on)
{
    on = false;
    switch (i)
    {
        case SpecThird:
            on = vr_spectator_third.value != 0.f;
            return "3rd Person";
        case SpecFov:
            return va("FOV %d", static_cast<int>(specFovCvar().value + 0.5f));
        case SpecHud:
            on = vr_window_hud_spectator.value != 0.f;
            return "HUD";
        default:
            on = vr_recording_clean.value != 0.f;
            return "Clean";
    }
}

void pressSpecButton(int i, int hand)
{
    switch (i)
    {
        case SpecThird:
            Cvar_SetValueQuick(&vr_spectator_third, vr_spectator_third.value != 0.f ? 0.f : 1.f);
            break;
        case SpecFov:
        {
            cvar_t& c    = specFovCvar();
            float   next = specFovSteps[0];
            for (const float f : specFovSteps)
            {
                if (f > c.value + 0.5f)
                {
                    next = f;
                    break;
                }
            }
            Cvar_SetValueQuick(&c, next);
            break;
        }
        case SpecHud:
            Cvar_SetValueQuick(&vr_window_hud_spectator, vr_window_hud_spectator.value != 0.f ? 0.f : 1.f);
            break;
        default:
            Cvar_SetValueQuick(&vr_recording_clean, vr_recording_clean.value != 0.f ? 0.f : 1.f);
            break;
    }
    bool        on   = false;
    const char* text = specButtonText(i, on);
    Con_DPrintf("spectator quick button %s pressed: %s%s\n",
                specButtonNames[i],
                text,
                i == SpecFov ? ""
                : on         ? " on"
                             : " off");
    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
    haptics::pulse(hand, 0.02f, 0.3f, 200.f);
}

[[nodiscard]] int specButtonAt(float x, float y)
{
    const PreviewPlace& pp = previewPlace;
    if (host_framecount - pp.placed > 2 || pp.buttonsMenu != m_state || key_dest != key_menu ||
        menu::currentInstance() != 0 || !qvr::menuui::inHeadset())
    {
        return -1;
    }
    for (int i = 0; i < SpecButtonCount; i++)
    {
        const glm::vec4& r = pp.buttons[i];
        if (r.z > r.x && x >= r.x && x <= r.z && y >= r.y && y <= r.w)
        {
            return i;
        }
    }
    return -1;
}

// The quick buttons' sizes: their letters (menu units), half their height (true pixels), their light, the gaps.
constexpr float specLetter = 7.f;
constexpr float specHalf   = 8.f;
constexpr float specPad    = 4.f;
constexpr float specLight  = 8.f; // the light's room at a button's left
constexpr float specGap    = 3.f;

[[nodiscard]] float specButtonWidth(int i)
{
    bool        on   = false;
    const char* text = specButtonText(i, on);
    return specPad + (i == SpecFov ? 0.f : specLight) + specLetter * static_cast<float>(ZA_STRLEN(text)) + specPad;
}

// The quick buttons laid out left to right from `x0` in rows `w` wide (from the bottom row up): how many rows; each
// button's x0, x1 and row (0 the bottom one).
[[nodiscard]] int specButtonRows(float x0, float w, float (&bx)[SpecButtonCount][2], int (&row)[SpecButtonCount])
{
    int   rows = 1;
    float x    = x0;
    for (int i = 0; i < SpecButtonCount; i++)
    {
        const float bw = specButtonWidth(i);
        if (x > x0 && x + bw > x0 + w)
        {
            rows++;
            x = x0;
        }
        bx[i][0] = x;
        bx[i][1] = x + bw;
        row[i]   = rows - 1;
        x += bw + specGap;
    }
    return rows;
}

void placePreview(const Painter& p, const ToolbarLayout& l, const BannerLayout& b)
{
    constexpr float border   = 1.5f; // the frame round it (true pixels)
    constexpr float smallest = 48.f;
    constexpr float gap      = 8.f; // from the reminder and the corner's rows (menu x), and from the menu's text
    PreviewPlace&   pp       = previewPlace;
    for (glm::vec4& r : pp.buttons)
    {
        r = glm::vec4{0.f, 0.f, -1.f, 0.f};
    }
    pp.buttonsMenu = m_state;
    if (!vr_spectator_preview.value || !spectatorOn() || vid.width <= 0 || vid.height <= 0)
    {
        pp.where = "off";
        return;
    }
    const float aspect = static_cast<float>(vid.height) / static_cast<float>(vid.width); // the camera's: the window's
    const BindPanelMenu& bp       = bindPanelMenu;
    const bool           reminder = !bp.leftOut && bp.frame == host_framecount && bp.menu == m_state;
    const bool hidden  = !reminder &&
                         reminderGivesWay(); // (this page's reminder stepped aside for it: its box as last drawn here)
    float      canvasL = 0.f, canvasT = 0.f, canvasR = 0.f, canvasB = 0.f;
    Draw_GetTransformBounds(&glcanvas.transform, &canvasL, &canvasT, &canvasR, &canvasB);

    // Beside the reminder: right of its box and of the corner's rows; the right limit a little past the canvas's middle
    // (the zoom buttons and the version box keep the bottom right).
    float x0 = za::fmax(bannerLayout(l).x1, renderdocShown() ? renderdocBannerLayout(l).x1 : -1e9f);
    if (reminder || hidden)
    {
        x0 = za::fmax(x0, bp.box.z);
    }
    x0 += gap + CLAMP(-400.f, vr_spectator_preview_x.value, 400.f);
    const float bottom  = l.bottom - (ToolbarLayout::corner + CLAMP(0.f, vr_spectator_preview_y.value, 400.f)) / l.k;
    const float xr      = (canvasL + canvasR) * 0.5f + 0.15f * (canvasR - canvasL);
    const bool  buttons = vr_spectator_preview_buttons.value != 0.f;
    const float rowH    = 2.f * specHalf + specGap; // (true pixels)
    float       x1 = -1.f, top = 0.f;
    int         nRows = 0;
    float       bx[SpecButtonCount][2]{};
    int         row[SpecButtonCount]{};
    // The widest that fits: the image clear of the page's text beside it, then its buttons over it in as few rows as
    // the room there allows (they may reach further right than the image, where the page leaves room above it).
    for (float w = CLAMP(smallest, vr_spectator_preview_width.value, 800.f); w >= smallest; w *= 0.92f)
    {
        const float h      = (w - 2.f * border) * aspect + 2.f * border; // (true pixels)
        const float tp     = bottom - h / l.k;
        const float rowTop = tp - rowH / l.k;
        nRows              = 0;
        float right        = x0 + w; // (the image's and its buttons' right end)
        if (buttons)
        {
            const float rowRoom = za::fmax(w, za::fmin(xr, menu::pageLeftBelow(rowTop)) - gap - x0);
            nRows               = specButtonRows(x0, rowRoom, bx, row);
            for (int i = 0; i < SpecButtonCount; i++)
            {
                right = za::fmax(right, bx[i][1]);
            }
        }
        const float t       = tp - static_cast<float>(nRows) * rowH / l.k;
        const float colLeft = t < l.buttonsBottom() + gap / l.k ? qvr::menuui::toolbarRight() + gap : -1e9f;
        if (w >= vr_spectator_preview_width.value - 0.01f)
        {
            pp.tried[0] = x0, pp.tried[1] = xr, pp.tried[2] = menu::pageLeftBelow(t), pp.tried[3] = t;
            pp.tried[4] = colLeft, pp.tried[5] = canvasT;
        }
        if (x0 >= colLeft && x0 + w + gap <= za::fmin(xr, menu::pageLeftBelow(tp)) &&
            right + gap <= za::fmin(xr, menu::pageLeftBelow(t)) && t > canvasT + 4.f * gap / l.k)
        {
            x1  = x0 + w;
            top = tp;
            break;
        }
    }
    float px0 = x0, frameBottom = bottom;
    if (x1 >= 0.f)
    {
        pp.where   = "beside the reminder";
        pp.giveWay = false; // (the reminder back from the next frame, should it have stepped aside)
    }
    else if (reminder)
    {
        // No room beside it on this page (its rows or help come down beside the reminder): the reminder steps aside
        // for the preview on this page from the next frame (the preview was here first; vrmenu3's reminder came
        // over it), nothing this frame.
        pp.giveWay     = true;
        pp.giveWayMenu = m_state;
        pp.giveWayPage = m_state == m_vr ? menu::currentPage() : -1;
        pp.where       = "no room beside the reminder";
        return;
    }
    else
    {
        // In the corner above the switch (and RenderDoc's button), as wide as the reminder's box was (or the switch),
        // its quick buttons over it, as tall as the column leaves.
        px0                 = za::fmax(b.x0, l.left + ToolbarLayout::corner);
        x1                  = za::fmin(za::fmax(b.x1, hidden ? bp.box.z : b.x1), l.limit);
        const float bottom2 = b.yc - (ToolbarLayout::half + 2.f * ToolbarLayout::gap) / l.k;
        const float room    = (bottom2 - (l.buttonsBottom() + 2.f * ToolbarLayout::gap / l.k)) * l.k; // true pixels
        nRows               = buttons ? specButtonRows(px0, x1 - px0, bx, row) : 0;
        const float above   = static_cast<float>(nRows) * rowH;
        float       height  = (x1 - px0 - 2.f * border) * aspect + 2.f * border;
        if (height + above > room)
        {
            height = room - above;
            x1     = px0 + (height - 2.f * border) / aspect + 2.f * border;
        }
        if (x1 - px0 < smallest)
        {
            pp.where = "no room";
            return;
        }
        top         = bottom2 - height / l.k;
        frameBottom = bottom2;
        pp.where    = hidden ? "in the reminder's place" : "above the switch";
    }
    pp.box = {px0, top, x1, frameBottom};

    // The quick buttons over it, from the bottom row up (drawn into the canvas: they are the menu's).
    for (int i = 0; i < SpecButtonCount && nRows > 0; i++)
    {
        const float yc  = top - (specGap + specHalf + static_cast<float>(row[i]) * (2.f * specHalf + specGap)) / l.k;
        bool        on  = false;
        const char* txt = specButtonText(i, on);
        const bool  hot = pp.hovered == i;
        p.rounded(bx[i][0], bx[i][1], yc, specHalf, 3.f, hot ? colors::highlightEdge : colors::boxBorder);
        p.rounded(bx[i][0] + 1.f, bx[i][1] - 1.f, yc, specHalf - 1.f, 2.f, hot ? colors::buttonHover : colors::boxFill);
        float x = bx[i][0] + specPad;
        if (i != SpecFov)
        {
            p.disc(x + 2.5f, yc, 2.5f, on ? colors::recording : colors::boxBorder);
            x += specLight;
        }
        for (const char* c = txt; *c; c++, x += specLetter)
        {
            Draw_CharacterEx(x, yc - specLetter * 0.5f, specLetter, specLetter, hot || on ? *c : (*c | 128));
        }
        pp.buttons[i] = {bx[i][0], yc - specHalf / l.k, bx[i][1], yc + specHalf / l.k};
    }
    const drawtransform_t& t  = glcanvas.transform;
    const auto             uv = [&](float ax, float ay, float bx, float by)
    {
        const float u0 = (ax * t.scale[0] + t.offset[0] + 1.f) * 0.5f, u1 = (bx * t.scale[0] + t.offset[0] + 1.f) * 0.5f;
        const float v0 = (ay * t.scale[1] + t.offset[1] + 1.f) * 0.5f, v1 = (by * t.scale[1] + t.offset[1] + 1.f) * 0.5f;
        return glm::vec4{za::fmin(u0, u1), za::fmin(v0, v1), za::fmax(u0, u1), za::fmax(v0, v1)};
    };
    pp.frame  = uv(pp.box.x, pp.box.y, pp.box.z, pp.box.w);
    pp.image  = uv(pp.box.x + border, pp.box.y + border / l.k, pp.box.z - border, pp.box.w - border / l.k);
    pp.placed = host_framecount;
}

[[nodiscard]] bool previewPlaced()
{
    return vr_spectator_preview.value && host_framecount - previewPlace.placed <= 2;
}

// What the switch changed, to put back when it is switched off: the window's view before, and the desktop mirror's
// setting when it was off (-1: it was on).
struct SpectatorSwitch
{
    float view{0.f};
    float mirror{-1.f};
};
SpectatorSwitch spectatorSwitch;

void toggleSpectator(int hand)
{
    SpectatorSwitch& s = spectatorSwitch;
    if (spectatorOn())
    {
        Cvar_SetValueQuick(&vr_window_view, s.view);
        if (s.mirror >= 0.f)
        {
            Cvar_SetValueQuick(&vr_mirror, s.mirror);
        }
        s = {};
    }
    else
    {
        s.view   = static_cast<int>(vr_window_view.value) == 2 ? 0.f : vr_window_view.value;
        s.mirror = vr_mirror.value > 0.f ? -1.f : vr_mirror.value;
        Cvar_SetValueQuick(&vr_window_view, 2.f);
        if (vr_mirror.value <= 0.f)
        {
            Cvar_SetValueQuick(&vr_mirror, 1.f);
        }
    }
    Con_DPrintf("spectator camera switched %s (vr_window_view %g, vr_mirror %g)\n",
                spectatorOn() ? "on" : "off",
                vr_window_view.value,
                vr_mirror.value);
    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
    haptics::pulse(hand, 0.02f, 0.3f, 200.f);
}

// ----------------------------------------------------------------------------
// Scrolling with the stick
// ----------------------------------------------------------------------------

// Scrolls the current menu's list by `rows` (0: only whether it can).
[[nodiscard]] bool scrollMenu(int rows)
{
    return m_state == m_vr ? menu::scroll(rows) : M_ScrollList(rows) != 0;
}

// The laser's strips and the spectator camera's preview, each eye (the main thread).
struct MenuUiScratch
{
    za::Vector<gfx::Vertex> laser;
    za::Vector<gfx::Vertex> frame; // (the panel's frame, lit under the laser or held)
    za::Vector<gfx::Vertex> preview;
    za::Vector<za::String>  status;
    za::Vector<za::String>  statusOwn;  // (statusLines's, after the unfocused window's warning)
    za::Vector<za::String>  statusRows; // (the box's rows: the lines wrapped to its width, an empty one a gap)
    auto                    members()
    {
        return qvr::mem::list(laser, frame, preview, status, statusOwn, statusRows);
    }
};
mem::Scratch<MenuUiScratch> scratch{"menu laser"};

// The preview in the eye being rendered, over the panel: its frame, then the camera's image (not in the camera's own
// view; nothing until vr_stereo.cpp has made it from an image).
void drawPreview(const hands::State& s)
{
    float          aspect  = 0.f;
    const unsigned texture = previewPlaced() && !stereo::isSpectator() ? stereo::spectatorPreview(aspect) : 0;
    glm::vec3      corner, xAxis, yAxis;
    if (!texture || !panel::menuQuad(s, 0, corner, xAxis, yAxis))
    {
        return;
    }
    za::Vector<gfx::Vertex>& v    = scratch.preview;
    const auto               quad = [&](const glm::vec4& r, const glm::vec4& color)
    {
        v.clear();
        const glm::vec2 c[4]{{r.x, r.y}, {r.z, r.y}, {r.z, r.w}, {r.x, r.w}};
        const glm::vec2 st[4]{{0.f, 0.f}, {1.f, 0.f}, {1.f, 1.f}, {0.f, 1.f}};
        for (const int i : {0, 1, 2, 0, 2, 3})
        {
            v.pushBack({corner + xAxis * c[i].x + yAxis * c[i].y, st[i], color});
        }
    };
    const gfx::State state{.shade = gfx::Shade::Color, .blend = gfx::Blend::Alpha, .depthTest = false, .depthWrite = false};
    quad(previewPlace.frame, colors::boxBorder);
    gfx::draw(v, gfx::sceneViewProjection(), state);
    quad(previewPlace.image, glm::vec4{1.f});
    gfx::draw(v,
              gfx::sceneViewProjection(),
              {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Opaque, .depthTest = false, .depthWrite = false},
              texture);
}

// ----------------------------------------------------------------------------
// The zoom buttons, and the flat screen's VR layout
// ----------------------------------------------------------------------------

// The zoom buttons' step, and each layout's limits: the headset's Menu Scale (as far as its slider's row takes it: its
// extent), the flat screen's panel (a share of the window: all of it at most, so that a corner of it is always on the
// window), the flat menus' scr_menuscale (1 up to what their canvas fits: gl_draw.c, CANVAS_MENU).
constexpr float zoomStep = 1.1f;
constexpr float flatZoomStep = 1.05f; // the flat screen's VR-style panel: half the step (his note 2026-11-08: 1.1 was coarse)
constexpr float vrScaleMin   = 0.02f;
constexpr float vrScaleMax   = 1.5f;
constexpr float flatScaleMin = 0.4f;
constexpr float flatScaleMax = 1.f;

// The flat screen's panel: the window's shape, vr_menu_flat_scale of its size, its middle at vr_menu_flat_x, _y (shares
// of the window, 0 to 1: with the panel no bigger than the window, a corner of it always on the window). The menu
// canvas is laid out as on the whole window and drawn into the panel's rect (gl_draw.c GL_SetCanvas: the viewport), so
// the layout is the headset's whatever its size; the desktop mouse goes through the same rect (menu.c M_Mousemove). Its
// corners take the mouse: pressed, the panel follows it; the wheel while held resizes it round the mouse (the zoom
// buttons' step), as the Weapon Studio's window moves and keeps its rect.
struct FlatPanel
{
    static constexpr float grabOutside = 14.f; // a corner's grab zone: this many window pixels outside the panel's corner
    static constexpr float handle = 18.f;      // a corner handle's arms (window pixels)
    bool                   dragging{false};
    glm::vec2              grab{0.f}; // the mouse from the panel's middle while dragging (window pixels)
    glm::vec2 mouse{-1e4f}; // the window's mouse as last seen (window pixels, from the 2D viewport's top left)
    int corner{-1}; // the corner under the mouse, or held (0 top left, 1 top right, 2 bottom left, 3 bottom right)
    int cursor{-1}; // the mouse cursor set for it (MOUSECURSOR_MOVE; -1: the engine's own)
    int moves{0};   // the drags' moves, and the wheel's steps while dragging (MENUZOOM, for the tests)
    int wheelZooms{0};
};
FlatPanel flatPanelState;

struct WindowRect
{
    float x{0.f}, y{0.f}, w{0.f}, h{0.f}; // window pixels: its top left, its size
};

[[nodiscard]] float flatScale()
{
    return CLAMP(flatScaleMin, vr_menu_flat_scale.value, flatScaleMax);
}

[[nodiscard]] glm::vec2 flatCentre()
{
    return {CLAMP(0.f, vr_menu_flat_x.value, 1.f) * static_cast<float>(glwidth),
            CLAMP(0.f, vr_menu_flat_y.value, 1.f) * static_cast<float>(glheight)};
}

// In whole pixels (the viewport's).
[[nodiscard]] WindowRect flatRect()
{
    const float     s = flatScale();
    const glm::vec2 c = flatCentre();
    WindowRect      r;
    r.w = static_cast<float>(za::lround(static_cast<float>(glwidth) * s));
    r.h = static_cast<float>(za::lround(static_cast<float>(glheight) * s));
    r.x = static_cast<float>(za::lround(c.x - r.w * 0.5f));
    r.y = static_cast<float>(za::lround(c.y - r.h * 0.5f));
    return r;
}

// Preview shifts the menu canvas within the original viewport. Project only
// the visible column for frame drawing and corner picking, leaving zoom intact.
WindowRect flatFrameRect()
{
    auto  r = flatRect();
    float left, right, top, bottom;
    if (VR_MenuPreview() && menuui::contentColumn(left, right, top, bottom))
    {
        drawtransform_t t;
        Draw_GetCanvasTransform(CANVAS_MENU, &t);
        r.x += za::round((1.f + t.offset[0] + left * t.scale[0]) * r.w * .5f);
        r.w = za::round((right - left) * t.scale[0] * r.w * .5f);
    }
    return r;
}

// The corner whose grab zone a window spot is in (-1: none): from grabOutside outside the corner to the corner buttons'
// margin inside it (ToolbarLayout::corner: never over a button).
[[nodiscard]] int flatCornerAt(const glm::vec2& m)
{
    const WindowRect r = flatFrameRect();
    drawtransform_t  t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    const float inside = za::fmax(4.f, ToolbarLayout::corner * t.scale[0] * flatRect().w * 0.5f);
    for (int c = 0; c < 4; c++)
    {
        const bool  right = (c & 1) != 0, bottom = (c & 2) != 0;
        const float out_x = right ? m.x - (r.x + r.w) : r.x - m.x; // (outwards from the corner: positive)
        const float out_y = bottom ? m.y - (r.y + r.h) : r.y - m.y;
        if (out_x >= -inside && out_x <= FlatPanel::grabOutside && out_y >= -inside && out_y <= FlatPanel::grabOutside)
        {
            return c;
        }
    }
    return -1;
}

void setFlatPlace(float scale, const glm::vec2& centre)
{
    Cvar_SetValueQuick(&vr_menu_flat_scale, za::lround(CLAMP(flatScaleMin, scale, flatScaleMax) * 1000.f) / 1000.f);
    Cvar_SetValueQuick(&vr_menu_flat_x,
                       za::lround(CLAMP(0.f, centre.x / static_cast<float>(glwidth), 1.f) * 1000.f) / 1000.f);
    Cvar_SetValueQuick(&vr_menu_flat_y,
                       za::lround(CLAMP(0.f, centre.y / static_cast<float>(glheight), 1.f) * 1000.f) / 1000.f);
}

// The flat panel zoomed by `factor` round a window spot (what is there on the panel stays there, within the limits):
// false if it was at the limit already.
bool zoomFlatAround(const glm::vec2& at, float factor)
{
    const float s0 = flatScale();
    const float s1 = CLAMP(flatScaleMin, s0 * factor, flatScaleMax);
    if (za::fabs(s1 - s0) < 1e-4f)
    {
        return false;
    }
    setFlatPlace(s1, at + (flatCentre() - at) * (s1 / s0));
    return true;
}

// The mouse cursor over a corner, or while dragging one: the move cursor (set only when it changes).
void showFlatCursor(bool move)
{
    FlatPanel& f = flatPanelState;
    if (move ? f.cursor == MOUSECURSOR_MOVE : f.cursor < 0)
    {
        return;
    }
    VID_SetMouseCursor(move ? MOUSECURSOR_MOVE : MOUSECURSOR_DEFAULT);
    f.cursor = move ? MOUSECURSOR_MOVE : -1;
}

// Which layout the zoom buttons step: the headset's (with VR on: Menu Scale) or the flat screen's panel.
enum class ZoomLayout
{
    Headset,
    Flat
};

[[nodiscard]] ZoomLayout zoomLayoutShown()
{
    return vrActive() ? ZoomLayout::Headset : ZoomLayout::Flat;
}

// A zoom step (dir 1 in, -1 out) in that layout, the flat panel's round `at` (window pixels); dir 0 back to the shipped
// size (the flat panel also to the window's middle). False: at the limit already.
bool zoomMenu(ZoomLayout layout, int dir, const glm::vec2& at)
{
    const float by   = layout == ZoomLayout::Flat ? flatZoomStep : zoomStep;
    const float f    = dir > 0 ? by : 1.f / by;
    const auto  step = [&](cvar_t& var, float lo, float hi)
    {
        // (From the value in effect: a scr_menuscale past what the canvas fits zooms out at the first press.)
        const float v = CLAMP(lo, za::lround(CLAMP(lo, var.value, hi) * f * 1000.f) / 1000.f, hi);
        if (za::fabs(v - var.value) < 1e-4f)
        {
            return false;
        }
        Cvar_SetValueQuick(&var, v);
        return true;
    };
    switch (layout)
    {
        case ZoomLayout::Headset:
            if (dir == 0)
            {
                Cvar_SetQuick(&vr_menu_scale, vr_menu_scale.default_string);
                return true;
            }
            return step(vr_menu_scale, vrScaleMin, vrScaleMax);
        case ZoomLayout::Flat:
            if (dir == 0)
            {
                Cvar_SetQuick(&vr_menu_flat_scale, vr_menu_flat_scale.default_string);
                Cvar_SetQuick(&vr_menu_flat_x, vr_menu_flat_x.default_string);
                Cvar_SetQuick(&vr_menu_flat_y, vr_menu_flat_y.default_string);
                return true;
            }
            return zoomFlatAround(at, f);
    }
    return false;
}

// A press of a zoom button (0 "-", 1 "+", 2 "RESET": back to the shipped size and place): the panel zoomed round the
// button (the flat panel's: it stays under the mouse, for the next press), a sound, a pulse in the pointing hand.
void pressZoom(int button, int hand)
{
    const bool done = zoomMenu(zoomLayoutShown(), button == 2 ? 0 : button > 0 ? 1 : -1, flatPanelState.mouse);
    qvr::menuui::uiSound(done ? qvr::menuui::UiSound::Adjust : qvr::menuui::UiSound::Deny);
    if (done)
    {
        haptics::pulse(hand, 0.02f, 0.3f, 200.f);
    }
}

// vr_menu_layout_test's counts and checks (menuui::layoutTest_f).
qvr::testkit::Tally layoutTest;      // seat-shared: a console test's counts (seat 1's full menu)
int                 layoutWaits = 0; // seat-shared: the frames it waited for the page to be drawn

// The main menu's Continue card as last drawn (VR_MenuDrawContinueCard; vr_menu_layout_test: clear of the row below;
// frame -1: never).
struct ContinueCardDrawn
{
    int   frame{-1};
    float x0{0.f}, x1{0.f}, y0{0.f}, y1{0.f}; // (menu x and y)
};
ContinueCardDrawn continueCard; // seat-shared: the main menu's last draw, any seat's (a test's look)

void layoutCheck(bool ok, const char* what)
{
    layoutTest.check(ok);
    Con_Printf("menu_layout: %s %s\n", ok ? "PASS" : "FAIL", what);
}

struct LayoutRect
{
    const char* name;
    float       x0, y0, x1, y1; // menu x and y
};

void layoutChecks(const char* stage)
{
    constexpr float eps = 0.05f;
    if (!menuui::active() || tb().menu != m_state)
    {
        layoutCheck(false,
                    va("%s: the VR menu style's sidebar drawn (active %d, drawn over %d, menu %d)",
                       stage,
                       menuui::active() ? 1 : 0,
                       tb().menu,
                       m_state));
        return;
    }
    const ToolbarLayout l = toolbarLayout();
    drawtransform_t     tr;
    Draw_GetCanvasTransform(CANVAS_MENU, &tr);
    float left, top, right, bottom;
    Draw_GetTransformBounds(&tr, &left, &top, &right, &bottom);
    const float k = l.k;

    layoutCheck(l.labels && za::fabs(l.x1 - l.x0 - (2.f * l.pad + l.icon + l.labelGap + 15.f * 8.f)) < eps,
                va("%s: shortcuts sized to Play Custom Map", stage));
    layoutCheck(l.audioAt(l.audioX(0), l.audioTop()) == 0 && l.audioAt(l.audioX(1), l.audioEnd()) == 1 &&
                    l.audioX(1) + l.audioStep * .5f <= l.limit + eps && l.audioEnd() > l.audioTop(),
                va("%s: separate sound and music tracks clear the content", stage));

    // 5: the sidebar in the panel's left edge.
    layoutCheck(za::fabs(l.x0 - (left + ToolbarLayout::corner)) < eps,
                va("%s: the sidebar at the panel's left edge (x %.1f, edge %.1f)", stage, l.x0, left));
    // 1: OBS and Recording right after Relighting (New Panel between them in the headset); Recording pressed there.
    const int after = toolSlot(ToolRelighting) + 1 + (toolHidden(ToolNewPanel) ? 0 : 1);
    layoutCheck(!toolHidden(ToolRecording) && toolSlot(ToolObs) == after &&
                    toolSlot(ToolRecording) == after + (toolHidden(ToolObs) ? 0 : 1) &&
                    !ZA_STRCMP(toolLabels[ToolRecording], "Recording"),
                va("%s: OBS and Recording after Relighting (Recording slot %d, OBS %s)",
                   stage,
                   toolSlot(ToolRecording),
                   toolHidden(ToolObs) ? "not shown" : "shown"));
    layoutCheck(toolAt((l.bx0(ToolRecording) + l.bx1(ToolRecording)) * 0.5f, l.yc(ToolRecording)) == ToolRecording,
                va("%s: a click on Recording takes Recording", stage));
    const qvr::obs::Banner o = qvr::obs::banner();
    layoutCheck(!o.shown || ZA_STRLEN(o.text) <= 15,
                va("%s: OBS's label short enough for its light (\"%s\")", stage, o.shown ? o.text : "not shown"));

    // 2: the zoom buttons over the version box, right-aligned with it, as far above it as it is from the corner.
    float       vx0, vy0, vx1, vy1;
    const bool  version = menuui::versionBoxRect(vx0, vy0, vx1, vy1);
    const float zx0 = l.zoomX0(newsButton), zx1 = l.zoomRight, zy0 = l.zoomTop(), zy1 = l.zoomYc() + l.zoomHalf() / k;
    layoutCheck(za::fabs(zx1 - (right - ToolbarLayout::corner)) < eps,
                va("%s: the zoom buttons' right end at the version box's (%.1f, %.1f)", stage, zx1, right - ToolbarLayout::corner));
    layoutCheck(version && za::fabs(zy1 - (vy0 - ToolbarLayout::corner / k)) < 0.5f &&
                    za::fabs(vy1 - (bottom - ToolbarLayout::corner / k)) < 0.5f,
                va("%s: the zoom buttons as far over the version box as it is from the bottom (zoom to %.1f, box %.1f..%.1f)",
                   stage,
                   zy1,
                   vy0,
                   vy1));
    bool zoomHits = true;
    for (int z = 0; z < zoomButtons; z++)
    {
        zoomHits = zoomHits && zoomAt(l.zoomX0(z) + l.zoomWidth(z) * 0.5f, l.zoomYc()) == z;
    }
    layoutCheck(zoomHits, va("%s: a click on each zoom button takes it", stage));
    layoutCheck(menu::contentRightBelow(zy0) < zx0, va("%s: the zoom buttons clear of the menu", stage));

    // 5: the banner at the right edge, between the status box and the zoom buttons, clear of the menu.
    float      bx0, bx1, by0, by1;
    const bool atRight = menuui::bannerColumnRect(bx0, bx1, by0, by1);
    const bool banner  = menuui::bannerColumnShown();
    layoutCheck(banner && atRight && za::fabs(bx1 - (right - 8.f)) < 0.5f,
                va("%s: the banner at the right edge (x %.1f..%.1f, canvas to %.1f, shown %d, at the right %d)",
                   stage,
                   bx0,
                   bx1,
                   right,
                   banner ? 1 : 0,
                   atRight ? 1 : 0));
    layoutCheck(!banner ||
                    (by0 >= menuui::statusBottom(1e9f) - eps && by1 <= zy0 + eps && menu::contentRightBelow(by0) < bx0),
                va("%s: the banner between the status box and the zoom buttons, clear of the menu (y %.1f..%.1f)",
                   stage,
                   by0,
                   by1));

    // 3: the bindings in their box in the bottom left corner (a flat screen's main menu).
    const BindPanelMenu& bp = bindPanelMenu;
    const bool bind = !menuui::inHeadset() && bp.frame >= host_framecount - 2 && bp.menu == m_state && !bp.leftOut;
    if (!menuui::inHeadset() && m_state == m_main)
    {
        float rowsLeft = 0.f, rowsRight = 0.f;
        M_Main_RowsExtent(&rowsLeft, &rowsRight);
        layoutCheck(bind && za::fabs(bp.box.x - (left + ToolbarLayout::corner)) < eps &&
                        za::fabs(bp.box.w - (bottom - ToolbarLayout::corner / k)) < eps &&
                        bp.box.y >= l.buttonsBottom() && bp.box.z <= rowsLeft,
                    va("%s: the bindings' box in the bottom left corner, under the sidebar, left of the rows (%.1f %.1f .. %.1f %.1f)",
                       stage,
                       bp.box.x,
                       bp.box.y,
                       bp.box.z,
                       bp.box.w));
    }

    // menulayout3 (his item 20): the content column top to bottom, as wide on every page, the main menu's rows in it.
    float      cx0, cx1, cy0, cy1;
    const bool column = menuui::contentColumn(cx0, cx1, cy0, cy1);
    const float want = za::fmin(CLAMP(160.f, vr_menu_column_width.value, 2000.f), right - left - 2.f * ToolbarLayout::corner);
    // (menulayout4, his item 13: the panel's whole height, a vertical slice.)
    layoutCheck(column && za::fabs((cx1 - cx0) - want) < eps && za::fabs(cy0 - top) < eps && za::fabs(cy1 - bottom) < eps,
                va("%s: the content column %.0f wide, the panel's whole height (x %.1f..%.1f, y %.1f..%.1f)",
                   stage,
                   want,
                   cx0,
                   cx1,
                   cy0,
                   cy1));
    if (m_state == m_main)
    {
        float rowsLeft = 0.f, rowsRight = 0.f;
        M_Main_RowsExtent(&rowsLeft, &rowsRight);
        layoutCheck(rowsLeft >= cx0 && rowsRight <= cx1,
                    va("%s: the rows within the column (x %.1f..%.1f)", stage, rowsLeft, rowsRight));
        // menulayout4 (his item 4): the Continue card (a save to continue: shown) no taller than its row's selection
        // bar (row + 10, 11 each way: VR_MenuDrawBigHighlight), so off the row below (Load Autosave's) as much as the
        // bar is; at full size it reached 3 further each way.
        if (float rowTop, nextTop; M_Main_ContinueRows(&rowTop, &nextTop) && continueCard.frame >= host_framecount - 2)
        {
            layoutCheck(continueCard.y0 >= rowTop - 1.5f &&
                            continueCard.y1 <= za::fmin(rowTop + 21.5f, nextTop + 2.f) && continueCard.x1 <= cx1,
                        va("%s: Continue card y %.1f..%.1f (row %.1f, next %.1f) clear of the row below",
                           stage,
                           continueCard.y0,
                           continueCard.y1,
                           rowTop,
                           nextTop));
        }
    }

    // menulayout3 (his item 18): the breadcrumb trail along the column's top, in it: "Main Menu" (> "Options").
    {
        const CrumbLayout trail  = crumbLayout();
        const bool        onMain = m_state == m_main;
        bool              inside = trail.n > 0 && trail.yc - trail.half / k >= cy0 - eps && trail.bottom <= cy1;
        for (int i = 0; i < trail.n; i++)
        {
            inside = inside && (trail.x1[i] < trail.x0[i] || (trail.x0[i] >= cx0 && trail.x1[i] <= cx1));
        }
        const char* last = trail.n > 0 ? trail.crumbs[trail.n - 1].label : "";
        layoutCheck(trail.n == (onMain ? 1 : 2) && inside && !ZA_STRCMP(last, onMain ? "Main Menu" : "Options"),
                    va("%s: the breadcrumb trail in the column's top, %d crumbs, the last \"%s\" (y %.1f..%.1f)",
                       stage,
                       trail.n,
                       last,
                       trail.yc - trail.half / k,
                       trail.bottom));
    }

    // Nothing overlapping, all on the panel.
    LayoutRect rects[10];
    int        n = 0;
    if (column)
    {
        rects[n++] = {"content column", cx0, cy0, cx1, cy1};
    }
    rects[n++] = {"sidebar", l.x0, l.yc(0) - l.bh() / k, l.x1, l.buttonsBottom()};
    rects[n++] = {"zoom buttons", zx0, zy0, zx1, zy1};
    if (version)
    {
        rects[n++] = {"version box", vx0, vy0, vx1, vy1};
    }
    if (banner)
    {
        rects[n++] = {"banner", bx0, by0, bx1, by1};
    }
    if (statusBox.lines > 0)
    {
        const StatusMetrics m = statusMetrics();
        rects[n++]            = {"status box",
                                 right - ToolbarLayout::corner - m.width(statusBox.widest),
                                 l.top + ToolbarLayout::corner / k,
                                 right - ToolbarLayout::corner,
                                 l.top + (ToolbarLayout::corner + m.height(statusBox)) / k};
        layoutCheck(statusBox.gaps > 0 && statusBox.widest <= statusBox.room,
                    va("%s: the status box in groups, within %d characters (%d rows, %d gaps, widest %d)",
                       stage,
                       statusBox.room,
                       statusBox.lines,
                       statusBox.gaps,
                       statusBox.widest));
    }
    if (bind)
    {
        rects[n++] = {"bindings box", bp.box.x, bp.box.y, bp.box.z, bp.box.w};
    }
    if (menuui::inHeadset())
    {
        const BannerLayout s = bannerLayout(l);
        rects[n++] = {"spectator switch", s.x0, s.yc - ToolbarLayout::half / k, s.x1, s.yc + ToolbarLayout::half / k};
    }
    int overlaps = 0, outside = 0;
    for (int i = 0; i < n; i++)
    {
        const LayoutRect& a = rects[i];
        if (a.x0 < left - eps || a.x1 > right + eps || a.y0 < top - eps || a.y1 > bottom + eps)
        {
            outside++;
            Con_Printf("menu_layout: %s: %s off the panel (%.1f %.1f .. %.1f %.1f)\n", stage, a.name, a.x0, a.y0, a.x1, a.y1);
        }
        for (int j = i + 1; j < n; j++)
        {
            const LayoutRect& b = rects[j];
            if (a.x0 < b.x1 && b.x0 < a.x1 && a.y0 < b.y1 && b.y0 < a.y1)
            {
                overlaps++;
                Con_Printf("menu_layout: %s: %s overlaps %s\n", stage, a.name, b.name);
            }
        }
    }
    layoutCheck(overlaps == 0 && outside == 0, va("%s: %d parts, none overlapping, all on the panel", stage, n));
}

} // namespace

namespace qvr::menuui
{
void drawCrumbChip(float x0, float x1, float yc, float half, float size, float pad, const char* label, bool hot, bool here, bool arrow)
{
    const Painter p;
    // The chip: a thin frame; lit under the pointer; the last filled (you are here).
    p.rounded(x0, x1, yc, half, half, hot || here ? colors::highlightEdge : colors::boxBorder);
    p.rounded(x0 + 1.f,
              x1 - 1.f,
              yc,
              half - 1.f,
              half - 1.f,
              hot    ? colors::buttonHover
              : here ? glm::vec4{0.30f, 0.17f, 0.05f, 0.95f}
                     : colors::boxFill);
    float x = x0 + pad;
    for (const char* ch = label; *ch; ch++, x += size)
    {
        Draw_CharacterEx(x, yc - size * 0.5f, size, size, hot || here ? *ch : (*ch | 128));
    }
    // The chevron to the next shown (or to "...").
    if (arrow)
    {
        const float mx = x1 + size, arm = size * 0.3f;
        for (int s = 0; s < 5; s++)
        {
            const float t  = static_cast<float>(s) / 4.f;
            const float px = mx - arm * 0.5f + arm * (1.f - za::fabs(t * 2.f - 1.f));
            p.disc(px, yc + (t - 0.5f) * 2.f * arm / p.k, 0.9f, colors::fill);
        }
    }
}


void bindPanelReport()
{
    const BindPanelMenu& b     = bindPanelMenu;
    const bool           drawn = b.frame >= host_framecount - 2 && b.menu == m_state;
    // panelfix: the page, the hover's hit test (spots over Setup Bindings a corner button or row takes too: 0 none), OBS's
    // row shown, the canvas's bottom and the corner rows' top, Setup Bindings's bottom clear of them.
    // (Two short lines: the console wraps long ones.)
    Con_Printf("bindpanel: menu panel %s: %d rows, letters %.2f, page %s, corner hits %d, obs row %d, clear %.0f\n",
               drawn ? "drawn" : "not drawn",
               b.rows,
               b.size,
               m_state == m_main                         ? "main"
               : m_state == m_options || m_state == m_vr ? "options"
               : m_state == m_keys                       ? "keys"
                                                         : "other",
               b.cornerHits,
               qvr::obs::banner().shown ? 1 : 0,
               b.cornerTop - b.y1);
    Con_Printf("bindpanel: menu panel room %.0f %.0f .. %.0f %.0f, button %.0f %.0f .. %.0f %.0f, corner top %.0f\n",
               b.room.x,
               b.room.y,
               b.room.z,
               b.room.w,
               b.x0,
               b.y0,
               b.x1,
               b.y1,
               b.cornerTop);
    // panelsize: the panel's extent (its rows' and button's), in the room, in columns 1 or 2.
    Con_Printf("bindpanel: menu panel extent %.0f %.0f .. %.0f %.0f, columns %d\n", b.room.x, b.top, b.right, b.y1, b.cols);
    if (!drawn)
    {
        Con_Printf("bindpanel: menu panel left out: %s\n", b.leftOut ? b.leftOut : "not this page");
    }
}

namespace
{

// The breadcrumb trail shown is `want`, crumb by crumb (menunav4).
template <int N>
[[nodiscard]] bool trailIs(const char* const (&want)[N])
{
    const CrumbLayout trail = crumbLayout();
    for (int i = 0; i < N; i++)
    {
        if (i >= trail.n || ZA_STRCMP(trail.crumbs[i].label, want[i]) != 0)
        {
            Con_Printf("menu_layout: crumb %d \"%s\", not \"%s\"\n", i, i < trail.n ? trail.crumbs[i].label : "", want[i]);
            return false;
        }
    }
    return trail.n == N;
}

// The commands that press crumb `i` (the laser and the trigger in the headset, the desktop mouse on a flat screen),
// then run the test's `next` stage. (Three frames for each to take: the laser's hit, the press, the release.)
[[nodiscard]] const char* pressCrumb(int i, const char* next)
{
    return menuui::inHeadset()
               ? va("vr_mock_laser crumb%d\nwait\nwait\nwait\nvr_mock_button main trigger 1\nwait\nwait\nwait\n"
                    "vr_mock_button main trigger 0\nwait\nwait\nwait\nvr_mock_laser off\nvr_menu_layout_test %s\n",
                    i,
                    next)
               : va("vr_mock_mouse crumb%d click\nwait\nwait\nwait\nvr_menu_layout_test %s\n", i, next);
}

} // namespace

namespace
{
qvr::testkit::Tally consoleZoneTally; // seat-shared: vr_console_zone_test's counts
int                 consoleZoneWaits; // seat-shared: its frames waited for the console to come down
} // namespace

void consoleZoneTest_f()
{
    qvr::testkit::Tally& t     = consoleZoneTally;
    const bool           check = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "check");
    if (!check)
    {
        t.reset();
        consoleZoneWaits = 0;
        Cbuf_InsertText("toggleconsole\nvr_console_zone_test check\n");
        return;
    }
    // (The console slides down at scr_conspeed: until it has settled at its height, 400 frames at most.)
    float      zx, zy, zw, zh;
    const bool inZone = VR_ConsoleZone(&zx, &zy, &zw, &zh) != 0;
    if (inZone && key_dest == key_console && ++consoleZoneWaits < 400 &&
        scr_con_current < glheight * Con_HeightFraction() - 0.5f)
    {
        Cbuf_InsertText("wait\nvr_console_zone_test check\n");
        return;
    }
    t.check(inZone, "console_zone", "the headset has a central zone for the console");
    t.check(key_dest == key_console, "console_zone", "the console is down");
    if (inZone)
    {
        drawtransform_t tr;
        Draw_GetCanvasTransform(CANVAS_CONSOLE, &tr);
        const float guiw = static_cast<float>(vid.guiwidth), guih = static_cast<float>(vid.guiheight);
        const float left   = (0.f * tr.scale[0] + tr.offset[0] + 1.f) * 0.5f * guiw;
        const float right  = (static_cast<float>(vid.conwidth) * tr.scale[0] + tr.offset[0] + 1.f) * 0.5f * guiw;
        const float top    = (1.f - (static_cast<float>(vid.conheight) *
                                         (1.f - scr_con_current / static_cast<float>(glheight)) * tr.scale[1] +
                                     tr.offset[1])) *
                             0.5f * guih;
        const float bottom = (1.f - (static_cast<float>(vid.conheight) * tr.scale[1] + tr.offset[1])) * 0.5f * guih;
        Con_Printf(
            "console_zone: zone %.1f %.1f .. %.1f %.1f, console %.1f %.1f .. %.1f %.1f, conwidth %d x %d, vislines %d, "
            "char %.2f gui units (the menu's %.2f)\n",
            zx,
            zy,
            zx + zw,
            zy + zh,
            left,
            top,
            right,
            bottom,
            vid.conwidth,
            vid.conheight,
            static_cast<int>(scr_con_current * vid.conheight / glheight),
            8.f * zw / static_cast<float>(vid.conwidth),
            8.f * canvasScale());
        constexpr float eps = 1.5f;
        t.check(left >= zx - eps && right <= zx + zw + eps && top >= zy - eps && bottom <= zy + zh + eps,
                "console_zone",
                "the console's rectangle lies inside the zone");
        t.check(left <= zx + eps && right >= zx + zw - eps, "console_zone", "it uses the zone's whole width");
        if (Con_HeightFraction() >= 0.99f)
        {
            t.check(top <= zy + eps && bottom >= zy + zh - eps,
                    "console_zone",
                    "at full height it uses the zone's whole height");
        }
        t.check(8.f * zw / static_cast<float>(vid.conwidth) >= 8.f * canvasScale() * 0.45f,
                "console_zone",
                "its text is not much smaller than the menus'");
        t.check(zx + zw <= guiw + eps && zy + zh <= guih + eps && zx >= -eps && zy >= -eps,
                "console_zone",
                "the zone lies on the canvas");
    }
    t.verdict("console_zone");
    Cbuf_InsertText("toggleconsole\n");
}

// vr_menu_layout_test (menulayout, his words 2026-11-30): the main menu, then Options' root page, each checked as
// drawn; the breadcrumbs pressed and the trail on pages of each root (menunav4).
void layoutTest_f()
{
    qvr::testkit::Tally& t     = layoutTest;
    const char*          stage = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "";
    if (!stage[0])
    {
        t.reset();
        layoutWaits = 0;
        Cbuf_AddText("menu_main\nwait\nwait\nwait\nvr_menu_layout_test main\n");
        return;
    }
    const bool main = !q_strcasecmp(stage, "main");
    // (Until the page is drawn with the sidebar over it: a flat screen's first menu frames come later; 120 frames at
    // most.) (Options with the OBS mock: until its button shows.)
    const bool crumbed = !q_strcasecmp(stage, "crumbed");
    const bool obsPage = !q_strcasecmp(stage, "page");
    if ((tb().menu != m_state || host_framecount - tb().drawnFrame > 2 || (obsPage && toolHidden(ToolObs))) &&
        ++layoutWaits < 120)
    {
        Cbuf_AddText(va("wait\nvr_menu_layout_test %s\n", stage));
        return;
    }
    layoutWaits = 0;
    if (crumbed)
    {
        // menulayout3 (his item 18): the trail's first crumb pressed on Options: the main menu.
        layoutCheck(m_state == m_main,
                    va("a press on the breadcrumb \"Main Menu\" opens the main menu (menu %d)", m_state));
        // menunav4 (his item 2): a page under Options, its crumb its name alone ("Player Appearance").
        Cbuf_AddText("menu_vr title Options - Player Appearance\nwait\nwait\nwait\nvr_menu_layout_test appearance\n");
        return;
    }
    if (!q_strcasecmp(stage, "appearance"))
    {
        layoutCheck(trailIs({"Main Menu", "Options", "Player Appearance"}),
                    "Player Appearance: the trail Main Menu > Options > Player Appearance (no \"Options - \" in its crumb)");
        // menunav4 (his item 1): its "Options" crumb pressed opens Options (it did nothing).
        Cbuf_AddText(pressCrumb(1, "upcrumbed"));
        return;
    }
    if (!q_strcasecmp(stage, "upcrumbed"))
    {
        layoutCheck(m_state == m_vr && trailIs({"Main Menu", "Options"}),
                    va("a press on Player Appearance's breadcrumb \"Options\" opens Options (menu %d)", m_state));
        // menunav4 (his item 7): the Map Library and Advanced Settings the main menu's children.
        Cbuf_AddText("menu_vr title Download Maps\nwait\nwait\nwait\nvr_menu_layout_test library\n");
        return;
    }
    if (!q_strcasecmp(stage, "library"))
    {
        layoutCheck(trailIs({"Main Menu", "Download Maps"}), "Download Maps: the trail Main Menu > Download Maps");
        Cbuf_AddText("menu_vr title Advanced Settings\nwait\nwait\nwait\nvr_menu_layout_test advanced\n");
        return;
    }
    if (!q_strcasecmp(stage, "advanced"))
    {
        layoutCheck(trailIs({"Main Menu", "Advanced Settings"}),
                    "Advanced Settings: the trail Main Menu > Advanced Settings");
        Cbuf_AddText("menu_autosaves\nwait\nwait\nwait\nvr_menu_layout_test autosaves\n");
        return;
    }
    if (!q_strcasecmp(stage, "autosaves"))
    {
        layoutCheck(trailIs({"Main Menu", "Load Autosave"}), "Load Autosave: the trail Main Menu > Load Autosave");
        t.verdict("menu_layout");
        return;
    }
    layoutChecks(main ? "main menu" : "Options");
    if (main)
    {
        Cbuf_AddText("vr_obs_mock 1\nmenu_vr\nwait\nwait\nwait\nvr_menu_layout_test page\n");
        return;
    }
    layoutCheck(!toolHidden(ToolObs) && !ZA_STRCMP(qvr::obs::banner().text, "OBS: Idle"),
                va("Options: OBS's button shown with the mock, \"OBS: Idle\" (\"%s\")", qvr::obs::banner().text));
    Cvar_SetValueQuick(&vr_obs_mock, 0.f);
    // The trail's first crumb pressed (the laser and the trigger in the headset, the desktop mouse on a flat screen).
    // (Three frames for each to take: the laser's hit, the press, the release; "wait" one frame each.)
    Cbuf_AddText(pressCrumb(0, "crumbed"));
}

void zoom_f()
{
    const char* names[2]{"vr", "flat"};
    if (Cmd_Argc() >= 2)
    {
        const char* what   = Cmd_Argv(1);
        const int   dir    = !q_strcasecmp(what, "in")      ? 1
                             : !q_strcasecmp(what, "out")   ? -1
                             : !q_strcasecmp(what, "reset") ? 0
                                                            : 2;
        ZoomLayout  layout = zoomLayoutShown();
        bool        named  = Cmd_Argc() < 3;
        for (int i = 0; i < 2 && !named; i++)
        {
            if (!q_strcasecmp(Cmd_Argv(2), names[i]))
            {
                layout = static_cast<ZoomLayout>(i);
                named  = true;
            }
        }
        if (dir == 2 || !named)
        {
            Con_Printf("vr_menu_zoom [in | out | reset] [vr | flat]\n");
            return;
        }
        // (Round the flat panel's middle: a command has no mouse.)
        const glm::vec2 at   = flatCentre();
        const bool      done = zoomMenu(layout, dir, at);
        Con_Printf("vr_menu_zoom: %s %s%s\n", names[static_cast<int>(layout)], what, done ? "" : " (at its limit)");
    }
    const FlatPanel& f = flatPanelState;
    const WindowRect r = flatRect();
    Con_Printf("MENUZOOM vr: vr_menu_scale %.3f (%.2f to %.2f, shipped %s)\n",
               vr_menu_scale.value,
               vrScaleMin,
               vrScaleMax,
               vr_menu_scale.default_string);
    Con_Printf(
        "MENUZOOM flat: on, vr_menu_flat_scale %.3f (%.2f to %.2f), middle %.3f %.3f, rect %.0f %.0f %.0f x %.0f of "
        "%d x %d, %s, moves %d, wheel %d\n",
        vr_menu_flat_scale.value,
        flatScaleMin,
        flatScaleMax,
        vr_menu_flat_x.value,
        vr_menu_flat_y.value,
        r.x,
        r.y,
        r.w,
        r.h,
        glwidth,
        glheight,
        f.dragging ? "dragging" : "not dragging",
        f.moves,
        f.wheelZooms);
    Con_Printf("MENUZOOM buttons: %s, shown %s\n",
               names[static_cast<int>(zoomLayoutShown())],
               tb().menu == m_state && key_dest == key_menu ? "yes" : "no");
}

bool inHeadset()
{
    return vrActive() && key_dest == key_menu && m_state != m_none;
}

bool laserRay(const hands::State& s, int hand, glm::vec3& origin, glm::vec3& dir)
{
    return pointerRay(s, hand, origin, dir);
}

// The drop-down console in the headset (vrkeyboard): the laser on its panel is its mouse (Con_VRPointer): its buttons,
// its bottom edge dragged, the scroll bar, a selection.
[[nodiscard]] bool consoleLaser()
{
    return vrActive() && key_dest == key_console;
}

// The laser's spot on the console's panel as a window position, given to the console as its mouse.
void consolePoint(const Hit& hit, bool force)
{
    const glm::ivec2 p{glx + static_cast<int>(hit.uv.x * glwidth), gly + static_cast<int>((1.f - hit.uv.y) * glheight)};
    SentMouse&       sent = sentMouse[0];
    Con_VRPointer(true, p.x, p.y);
    if (force || p != sent.window)
    {
        sent.window = p;
        Con_Mousemove(p.x, p.y);
    }
}

bool flatPanel()
{
    return !vrActive() && key_dest == key_menu && m_state != m_none;
}

bool active()
{
    return inHeadset() || flatPanel();
}

bool toolbarShown()
{
    if (menu::barePage())
    {
        return false; // (the start's own pages: alone)
    }
    if (active())
    {
        return true;
    }
    // On a flat screen (VR off; not the headset's flat-style menus, which have no laser): for the desktop mouse.
    return !vrActive() && key_dest == key_menu && m_state != m_none;
}

float panelHeight()
{
    return inHeadset() ? vid.guiheight / canvasScale() * vr_menu_scale.value : 0.f;
}

float styledPanelHeight()
{
    // (canvasScale with the spacing setting: the most a menu's rows are spaced, the panel's height for every menu)
    return vid.guiheight > 0 ? vid.guiheight / canvasScale() * vr_menu_scale.value : 0.f;
}

int menuHeight()
{
    return active() ? heightSetting() : 320; // (flat: the menu canvas fits 420 x 320, gl_draw.c CANVAS_MENU)
}

void setWorldHeight(int menuPixels)
{
    worldMenuHeight = menuPixels > 0 ? za::clamp(menuPixels / 8 * 8, 200, 1600) : 0;
}

// A hand's laser on its menu (hits[hand]): the menu's mouse moved there (that menu selected), a tick when it moves the
// selection, the corner's buttons and the bottom rows lit under it, with a tick. False when it keeps to another panel
// (a held trigger's).
bool pointTo(int hand)
{
    const Hit& hit = hits[hand];
    if (mouseHeld[hand] && hit.menu != heldMenu[hand])
    {
        return false;
    }
    moveMouse(hit, false, mouseHeld[hand]);

    const int i  = menu::currentInstance();
    Backend*  be = backend();
    if (drawnHighlight[i] != seenHighlight[i] && drawnHighlight[i].menu == seenHighlight[i].menu && be &&
        !vr_disablehaptics.value)
    {
        be->haptic(hand, 0.01f, 200.f, 0.12f);
    }

    const int hovered = toolAt(m_mousex, m_mousey);
    if (hovered >= 0 && hovered != tb().hovered)
    {
        haptics::pulse(hand, 0.01f, 0.15f, 200.f);
    }
    tb().hovered          = hovered;
    const int zoomHovered = zoomAt(m_mousex, m_mousey);
    if (zoomHovered >= 0 && zoomHovered != tb().zoomHovered)
    {
        haptics::pulse(hand, 0.01f, 0.15f, 200.f);
    }
    tb().zoomHovered = zoomHovered;

    // And the spectator camera's switch, RenderDoc's button above it, the version box's Ko-fi link (or the update
    // notice above it).
    const auto light = [hand](bool now, bool& was)
    {
        if (now && !was)
        {
            haptics::pulse(hand, 0.01f, 0.15f, 200.f);
        }
        was = now;
    };
    light(bannerAt(m_mousex, m_mousey), tb().bannerHovered);
    light(renderdocAt(m_mousex, m_mousey), tb().renderdocHovered);
    light(versionLinkAt(m_mousex, m_mousey) || updatepanel::buttonAt(m_mousex, m_mousey), tb().linkHovered);
    if (const int sb = specButtonAt(m_mousex, m_mousey); sb != previewPlace.hovered && menu::currentInstance() == 0)
    {
        if (sb >= 0)
        {
            haptics::pulse(hand, 0.01f, 0.15f, 200.f);
        }
        previewPlace.hovered = sb;
    }
    return true;
}

void update(const hands::State& s)
{
    menu::tidyInstances();            // (the menu closed, or a panel after the first left the VR pages)
    const bool on      = inHeadset(); // (the laser meets the panel in the eyes, or the runtime's: intersect)
    const bool console = consoleLaser();
    for (int h = 0; h < HAND_COUNT; h++)
    {
        hits[h] = (on || console) && !vkeyboard::laserOn(h) ? intersect(s, h) : Hit{};
    }
    if (console)
    {
        if (hits[pointingHand].valid)
        {
            consolePoint(hits[pointingHand], false);
        }
        return;
    }
    Con_VRPointer(false, 0, 0);
    updateGrab(s, on);

    // Each laser moves the mouse of the menu it is on (a held trigger keeps to its panel). With several panels both
    // hands at once (MULTI_MENU.md, stage 4): the other hand's on a panel the pointing hand's is not on, first; then
    // the pointing hand's, whose menu takes the keys and the sticks (focused).
    bool      lit[menu::instanceCount]{};
    const int other = 1 - pointingHand;
    if (on && menu::openInstances() >= 2 && hits[other].valid &&
        (!hits[pointingHand].valid || hits[other].menu != hits[pointingHand].menu))
    {
        lit[hits[other].menu] = pointTo(other);
    }
    if (on && hits[pointingHand].valid)
    {
        lit[hits[pointingHand].menu] = pointTo(pointingHand);
    }
    for (int i = 0; i < menu::instanceCount; i++)
    {
        seenHighlight[i] = drawnHighlight[i];
        if (!lit[i])
        {
            // Nothing lit under a laser on a panel no laser is on.
            Toolbar& t = toolbars[i];
            t.hovered = t.zoomHovered = -1;
            t.bannerHovered = t.renderdocHovered = t.linkHovered = false;
            if (i == 0)
            {
                previewPlace.hovered = -1;
            }
        }
    }

    // The sticks' selection on them lasts while the menu stays and the laser is not moved on (a
    // hand's tremor aside).
    if (tb().focused >= 0 &&
        (!toolbarShown() || m_state != tb().focusMenu || M_WaitingForKeyBinding() ||
         (on && hits[pointingHand].valid && glm::distance(glm::vec2{m_mousex, m_mousey}, tb().focusMouse) > 12.f)))
    {
        tb().focused = -1;
    }
}

// vr_laser_finger_test: each hand's laser starts within 1.5 cm of its drawn index fingertip fully extended
// (view::drawnIndexTipStraight, in the hand's own frame), along the hand's aim; vrmenu3 (his note
// vrragtriggers_2026-12-02_17-16-34): then both triggers squeezed (vr_mock_fingers), each frame until the drawn tips
// have curled 1 cm or more (60 frames at most), and the lasers' origins checked unmoved in the hand's frame. Ends
// "laser_finger_test: N passed, M failed".
struct LaserFingerTest
{
    testkit::Tally tally;
    glm::vec3      origin[HAND_COUNT]{}; // the open hand's laser origins and drawn tips (the hand's frame)
    glm::vec3      tip[HAND_COUNT]{};
    int            waits{0};
};
LaserFingerTest laserFingerTest; // seat-shared: a console test's state (the headset's hands)

// `p` in hand `h`'s frame (forward, right, up from its tracked place).
[[nodiscard]] glm::vec3 inHandFrame(const hands::State& s, int h, const glm::vec3& p)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors(s.rot[h], fwd, right, up);
    const glm::vec3 d = p - s.pos[h];
    return {glm::dot(d, fwd), glm::dot(d, right), glm::dot(d, up)};
}

void spectatorPreviewReport_f()
{
    const PreviewPlace&  pp    = previewPlace;
    const BindPanelMenu& bp    = bindPanelMenu;
    const bool           shown = previewPlaced();
    Con_Printf("spectator preview: %s, %s, frame %.1f %.1f .. %.1f %.1f (%.0f wide)\n",
               shown ? "shown" : "not shown",
               pp.where,
               pp.box.x,
               pp.box.y,
               pp.box.z,
               pp.box.w,
               pp.box.z - pp.box.x);
    Con_Printf(
        "spectator preview: widest try: left %.1f, right limit %.1f, the menu's text from %.1f, top %.1f, the column "
        "to %.1f, the canvas's top %.1f\n",
        pp.tried[0],
        pp.tried[1],
        pp.tried[2],
        pp.tried[3],
        pp.tried[4],
        pp.tried[5]);
    Con_Printf("spectator preview: reminder %s, box %.1f %.1f .. %.1f %.1f\n",
               bp.leftOut ? bp.leftOut : "shown",
               bp.box.x,
               bp.box.y,
               bp.box.z,
               bp.box.w);
    for (int i = 0; i < SpecButtonCount; i++)
    {
        const glm::vec4& r    = pp.buttons[i];
        bool             on   = false;
        const char*      text = specButtonText(i, on);
        Con_Printf("spectator preview: button %s \"%s\" %s, %s %.1f %.1f .. %.1f %.1f\n",
                   specButtonNames[i],
                   text,
                   on ? "on" : "off",
                   shown && r.z > r.x ? "shown" : "not shown",
                   r.x,
                   r.y,
                   r.z,
                   r.w);
    }
}

void laserFingerTest_f()
{
    LaserFingerTest&    t    = laserFingerTest;
    const hands::State& s    = hands::current();
    const float         cm   = 0.01f * units::metresToUnits();
    const bool          curl = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "curl");
    const char*         name = "laser_finger_test";
    if (!curl)
    {
        t = LaserFingerTest{};
        for (int h = 0; h < HAND_COUNT; h++)
        {
            glm::vec3 o, d, tip;
            if (!laserRay(s, h, o, d) || !view::drawnIndexTipStraight(h, tip))
            {
                t.tally.check(false, name, va("hand %d: no laser or no drawn hand", h));
                continue;
            }
            glm::vec3 fwd, right, up;
            hands::angleVectors(s.rot[h], fwd, right, up);
            const float     out    = h == HAND_OFF ? -1.f : 1.f;
            const glm::vec3 want   = s.pos[h] + fwd * tip.x + right * (tip.y * out) + up * tip.z;
            const float     dist   = glm::length(o - want) / cm;
            const float     aimDot = glm::dot(d, fwd);
            // The expected tip and the laser share a cache. Check the controller too, in case another
            // player's hand overwrote both while drawing a bot.
            const float reach = glm::length(o - s.pos[h]) / cm;
            const bool  ok    = dist <= 1.5f && aimDot > 0.99f && reach < 40.f;
            Con_Printf("%s: hand %d: %.2f cm from the extended fingertip, %.2f cm from hand, aim dot %.4f: %s\n",
                       name,
                       h,
                       dist,
                       reach,
                       aimDot,
                       ok ? "ok" : "FAIL");
            t.tally.check(ok);
            t.origin[h] = inHandFrame(s, h, o);
            (void)view::drawnIndexTip(h, t.tip[h]);
        }
        Cbuf_InsertText("vr_mock_fingers main 1 0\nvr_mock_fingers off 1 0\nwait\nvr_laser_finger_test curl\n");
        return;
    }
    // The triggers squeezed: until both drawn tips have curled 1 cm (or 60 frames).
    float curled[HAND_COUNT]{};
    for (int h = 0; h < HAND_COUNT; h++)
    {
        glm::vec3 tip;
        curled[h] = view::drawnIndexTip(h, tip) ? glm::length(tip - t.tip[h]) / cm : 0.f;
    }
    if ((curled[0] < 1.f || curled[1] < 1.f) && ++t.waits < 60)
    {
        Cbuf_InsertText("wait\nvr_laser_finger_test curl\n");
        return;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        glm::vec3   o, d;
        const bool  ray   = laserRay(s, h, o, d);
        const float moved = ray ? glm::length(inHandFrame(s, h, o) - t.origin[h]) / cm : 1e9f;
        Con_Printf("%s: hand %d: the drawn tip curled %.2f cm (%d frames), the laser's origin moved %.3f cm\n",
                   name,
                   h,
                   curled[h],
                   t.waits,
                   moved);
        t.tally.check(curled[h] >= 1.f, name, va("hand %d: the trigger curled the drawn finger", h));
        t.tally.check(moved < 0.05f, name, va("hand %d: the laser's origin unmoved by the curl", h));
    }
    Cbuf_InsertText("vr_mock_fingers main 0 0\nvr_mock_fingers off 0 0\n");
    t.tally.verdict(name);
}

struct BindPanelVrTest
{
    testkit::Tally tally;
    int            waits{0};
};
BindPanelVrTest bindPanelVrTest; // seat-shared: a console test's state (the headset's menu)

void bindPanelVrTest_f()
{
    BindPanelVrTest&     t     = bindPanelVrTest;
    const BindPanelMenu& b     = bindPanelMenu;
    const char*          name  = "bindpanel_vr_test";
    const char*          stage = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "";
    if (!stage[0])
    {
        t = BindPanelVrTest{};
        if (!vrActive())
        {
            t.tally.check(false, name, "a headset (VR on)");
            t.tally.verdict(name);
            return;
        }
        Cbuf_InsertText("menu_main\nwait\nvr_menu_bindpanel_vr_test drawn\n");
        return;
    }
    if (!q_strcasecmp(stage, "drawn"))
    {
        // Until the main menu has drawn it (100 frames at most).
        const bool drawn = !b.leftOut && b.frame >= host_framecount - 1 && b.menu == m_state && m_state == m_main;
        if (!drawn && ++t.waits < 100)
        {
            Cbuf_InsertText("wait\nvr_menu_bindpanel_vr_test drawn\n");
            return;
        }
        t.tally.check(inHeadset(), name, "the headset's menu");
        t.tally.check(drawn, name, va("the bindings reminder drawn on the main menu (%s)", b.leftOut ? b.leftOut : "drawn"));
        // The rows: the Controller Bindings screen's bound buttons (the menu button left out), as bound now.
        bindsetup::PanelPictures pics;
        bindsetup::PanelButton   buttons[32];
        const int                count = bindsetup::panelButtons(bindsetup::detect(), pics, buttons, 32);
        int                      bound = 0;
        for (int i = 0; i < count; i++)
        {
            if (!buttons[i].fixed && buttons[i].action[0])
            {
                Con_Printf("%s: %s: %s\n", name, buttons[i].name, buttons[i].action);
                bound++;
            }
        }
        const int want = q_min(bound, bindpanel::maxRows);
        t.tally.check(b.rows == want && want > 0,
                      name,
                      va("its rows the %s's %d bound buttons (%d drawn, letters %.1f)",
                         bindsetup::modelName(bindsetup::detect()),
                         want,
                         b.rows,
                         b.size));
        t.tally.check(b.box.z <= menu::contentLeft() + 0.5f,
                      name,
                      va("its box left of the content column (x %.1f .. %.1f, column from %.1f)",
                         b.box.x,
                         b.box.z,
                         menu::contentLeft()));
        t.tally.check(b.cornerHits == 0, name, "nothing else under Setup Bindings");
        Cbuf_InsertText(
            "vr_mock_laser bindings\nwait\nwait\nwait\nvr_mock_button main trigger 1\nwait\nwait\nwait\n"
            "vr_mock_button main trigger 0\nwait\nwait\nwait\nvr_mock_laser off\n"
            "vr_menu_bindpanel_vr_test opened\n");
        return;
    }
    t.tally.check(m_state == m_bindsetup,
                  name,
                  va("Setup Bindings pressed with the laser opens Controller Bindings (menu %d)", m_state));
    t.tally.verdict(name);
}

void mockLaser_f()
{
    // Trailing options: panel <n> (that menu panel, MULTI_MENU.md; else the focused one), hand off (the off hand's laser).
    int argc   = Cmd_Argc();
    int target = menu::currentInstance();
    int hand   = HAND_MAIN;
    while (argc >= 3)
    {
        if (!q_strcasecmp(Cmd_Argv(argc - 2), "panel"))
        {
            target = CLAMP(0, Q_atoi(Cmd_Argv(argc - 1)) - 1, menu::instanceCount - 1);
        }
        else if (!q_strcasecmp(Cmd_Argv(argc - 2), "hand"))
        {
            hand = q_strcasecmp(Cmd_Argv(argc - 1), "off") ? HAND_MAIN : HAND_OFF;
        }
        else
        {
            break;
        }
        argc -= 2;
    }
    MockLaser& m   = hand == HAND_MAIN ? mockLaser : mockOffLaser;
    const int  was = menu::currentInstance();
    menu::selectInstance(target); // (its menu's layout: the named spots)
    [&]
    {
        if (argc == 2 && !q_strcasecmp(Cmd_Argv(1), "off"))
        {
            m = {};
            return;
        }
        if (argc == 2 && !q_strcasecmp(Cmd_Argv(1), "frame"))
        {
            m            = {true, {0.f, 0.f}, true};
            m.menu       = target;
            pointingHand = hand;
            return;
        }
        if (float x, y; argc == 2 && (!q_strcasecmp(Cmd_Argv(1), "yes") || !q_strcasecmp(Cmd_Argv(1), "no")))
        {
            if (!M_Confirm_ButtonSpot(q_strcasecmp(Cmd_Argv(1), "yes") ? 1 : 0, &x, &y))
            {
                Con_Printf("vr_mock_laser %s: no confirmation dialog is up\n", Cmd_Argv(1));
                return;
            }
            m            = {true, {x, y}};
            m.menu       = target;
            pointingHand = hand;
            return;
        }
        if (float x = 0.f, y = 0.f; argc == 2 && !q_strncasecmp(Cmd_Argv(1), "crumb", 5))
        {
            if (!crumbSpot(Q_atoi(Cmd_Argv(1) + 5), x, y))
            {
                Con_Printf("vr_mock_laser %s: no such breadcrumb shown\n", Cmd_Argv(1));
            }
            m            = {true, {x, y}};
            m.menu       = target;
            pointingHand = hand;
            return;
        }
        if (argc == 2 && !q_strcasecmp(Cmd_Argv(1), "bindings")) // (the bindings panel's Setup Bindings: vrmenu3)
        {
            const BindPanelMenu& b = bindPanelMenu;
            if (b.leftOut || b.x1 <= b.x0)
            {
                Con_Printf("vr_mock_laser bindings: the bindings panel is not shown\n");
            }
            m            = {true, {(b.x0 + b.x1) * 0.5f, (b.y0 + b.y1) * 0.5f}};
            m.menu       = target;
            pointingHand = hand;
            return;
        }
        if (float x, y; argc == 2 && updatepanel::spot(Cmd_Argv(1), x, y))
        {
            m            = {true, {x, y}};
            m.menu       = target;
            pointingHand = hand;
            return;
        }
        if (float x, y; argc == 2 && !q_strcasecmp(Cmd_Argv(1), "kofi"))
        {
            if (!versionLinkSpot(x, y))
            {
                Con_Printf("vr_mock_laser kofi: the version box is not shown\n");
            }
            m            = {true, {x, y}};
            m.menu       = target;
            pointingHand = hand;
            return;
        }
        if (float x, y; argc == 2 && !q_strcasecmp(Cmd_Argv(1), "update"))
        {
            if (!updateLinkSpot(x, y))
            {
                Con_Printf("vr_mock_laser update: the update notice is not shown\n");
            }
            m            = {true, {x, y}};
            m.menu       = target;
            pointingHand = hand;
            return;
        }
        if (argc == 2 && !q_strcasecmp(Cmd_Argv(1), "obs") && toolHidden(ToolObs))
        {
            Con_Printf("vr_mock_laser obs: OBS's button is not shown\n");
            return;
        }
        if (glm::vec2 spot; argc == 2 && !q_strcasecmp(Cmd_Argv(1), "recording"))
        {
            if (!recordingSpot(spot))
            {
                Con_Printf("vr_mock_laser recording: the Recording button is not shown\n");
            }
            m            = {true, spot};
            m.menu       = target;
            pointingHand = hand;
            return;
        }
        if (argc == 2 && (!q_strcasecmp(Cmd_Argv(1), "zoomin") || !q_strcasecmp(Cmd_Argv(1), "zoomout") ||
                          !q_strcasecmp(Cmd_Argv(1), "zoomreset")))
        {
            const ToolbarLayout l = toolbarLayout();
            const int z  = !q_strcasecmp(Cmd_Argv(1), "zoomreset") ? 2 : q_strcasecmp(Cmd_Argv(1), "zoomin") ? 0 : 1;
            m            = {true, {l.zoomX0(z) + l.zoomWidth(z) * 0.5f, l.zoomYc()}};
            m.menu       = target;
            pointingHand = hand;
            return;
        }
        if (argc == 2 && !q_strncasecmp(Cmd_Argv(1), "spec", 4) && Cmd_Argv(1)[4] >= '0' && Cmd_Argv(1)[4] <= '9')
        {
            const int        i = Q_atoi(Cmd_Argv(1) + 4);
            const glm::vec4& r = i < SpecButtonCount ? previewPlace.buttons[i] : glm::vec4{0.f, 0.f, -1.f, 0.f};
            if (r.z <= r.x)
            {
                Con_Printf("vr_mock_laser %s: no such quick button shown\n", Cmd_Argv(1));
                return;
            }
            m            = {true, {(r.x + r.z) * 0.5f, (r.y + r.w) * 0.5f}};
            m.menu       = target;
            pointingHand = hand;
            return;
        }
        if (argc == 2 && !q_strcasecmp(Cmd_Argv(1), "spectator"))
        {
            const BannerLayout b = bannerLayout(toolbarLayout());
            m                    = {true, {(b.x0 + b.x1) * 0.5f, b.yc}};
            m.menu               = target;
            pointingHand         = hand;
            return;
        }
        if (argc == 2)
        {
            for (int t = 0; t < ToolCount; t++)
            {
                if (!toolHidden(t) && !q_strcasecmp(Cmd_Argv(1), toolNames[t])) // (a button not shown: none to point at)
                {
                    const ToolbarLayout l = toolbarLayout();
                    m                     = {true, {(l.bx0(t) + l.bx1(t)) * 0.5f, l.yc(t)}};
                    m.menu                = target;
                    pointingHand          = hand;
                    return;
                }
            }
        }
        if (argc == 3)
        {
            m            = {true, {Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2))}};
            m.menu       = target;
            pointingHand = hand;
            return;
        }
        Con_Printf(
            "vr_mock_laser <x> <y> | back | quicksave | quickload | main | search | console | settings | advanced | levels | maps | relighting | "
            "obs | recording | toolgun | savedefaults | checklist | zoomin | zoomout | zoomreset | spectator | kofi | update | yes | no | frame | off [panel <n>] [hand off]: a hand's laser (the main one's; hand off: the other's) on that spot of the menu (panel <n>: of that menu panel) "
            "(yes, no: a confirmation dialog's buttons)\n");
    }();
    menu::selectInstance(was);
}

void mockMouse_f()
{
    // The window's own mouse (tests of the flat screen's VR layout): press / release (the left button, as the window
    // sends it), wheel <up | down>, window <x> <y> (window pixels), corner <tl | tr | bl | br> (in that corner's grab
    // zone, just outside the panel's corner).
    FlatPanel& f = flatPanelState;
    if (Cmd_Argc() == 2 && (!q_strcasecmp(Cmd_Argv(1), "press") || !q_strcasecmp(Cmd_Argv(1), "release")))
    {
        Key_Event(K_MOUSE1, !q_strcasecmp(Cmd_Argv(1), "press"));
        Con_Printf("vr_mock_mouse: %s, menu %d, %s\n", Cmd_Argv(1), m_state, f.dragging ? "dragging the panel" : "not dragging");
        return;
    }
    if (Cmd_Argc() == 3 && !q_strcasecmp(Cmd_Argv(1), "wheel"))
    {
        const int key = q_strcasecmp(Cmd_Argv(2), "down") ? K_MWHEELUP : K_MWHEELDOWN;
        Key_Event(key, true);
        Key_Event(key, false);
        Con_Printf("vr_mock_mouse: wheel %s, menu %d, panel size %.3f\n",
                   key == K_MWHEELUP ? "up" : "down",
                   m_state,
                   vr_menu_flat_scale.value);
        return;
    }
    glm::vec2 window{0.f};
    bool      byWindow = false;
    if (Cmd_Argc() == 4 && (!q_strcasecmp(Cmd_Argv(1), "window") || !q_strcasecmp(Cmd_Argv(1), "by")))
    {
        window   = glm::vec2{Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))} +
                   (q_strcasecmp(Cmd_Argv(1), "by") ? glm::vec2{0.f} : f.mouse);
        byWindow = true;
    }
    else if (Cmd_Argc() == 3 && !q_strcasecmp(Cmd_Argv(1), "corner"))
    {
        const char* names[4]{"tl", "tr", "bl", "br"};
        for (int c = 0; c < 4; c++)
        {
            if (!q_strcasecmp(Cmd_Argv(2), names[c]))
            {
                const WindowRect r   = flatFrameRect();
                const float      out = FlatPanel::grabOutside * 0.5f;
                window               = {(c & 1) ? r.x + r.w + out : r.x - out, (c & 2) ? r.y + r.h + out : r.y - out};
                byWindow             = true;
            }
        }
    }
    if (byWindow)
    {
        M_Mousemove(glx + static_cast<int>(za::lround(window.x)), gly + static_cast<int>(za::lround(window.y)));
        Con_Printf("vr_mock_mouse: window %.0f %.0f, menu at %.1f %.1f, corner %d, %s\n",
                   window.x,
                   window.y,
                   m_mousex,
                   m_mousey,
                   f.corner,
                   f.dragging ? "dragging the panel" : "not dragging");
        return;
    }

    glm::vec2 spot{0.f};
    int       next = 0;
    if (Cmd_Argc() >= 3 && (Cmd_Argv(1)[0] == '-' || (Cmd_Argv(1)[0] >= '0' && Cmd_Argv(1)[0] <= '9')))
    {
        spot = {Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2))};
        next = 3;
    }
    else if (Cmd_Argc() >= 2 && updatepanel::spot(Cmd_Argv(1), spot.x, spot.y))
    {
        next = 2;
    }
    else if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "kofi"))
    {
        if (!versionLinkSpot(spot.x, spot.y))
        {
            Con_Printf("vr_mock_mouse kofi: the version box is not shown\n");
        }
        next = 2;
    }
    else if (Cmd_Argc() >= 2 && !q_strncasecmp(Cmd_Argv(1), "crumb", 5))
    {
        if (!crumbSpot(Q_atoi(Cmd_Argv(1) + 5), spot.x, spot.y))
        {
            Con_Printf("vr_mock_mouse %s: no such breadcrumb shown\n", Cmd_Argv(1));
        }
        next = 2;
    }
    else if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "recording"))
    {
        if (!recordingSpot(spot))
        {
            Con_Printf("vr_mock_mouse recording: the Recording button is not shown\n");
        }
        next = 2;
    }
    else if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "update"))
    {
        if (!updateLinkSpot(spot.x, spot.y))
        {
            Con_Printf("vr_mock_mouse update: the update notice is not shown\n");
        }
        next = 2;
    }
    else if (Cmd_Argc() >= 2 && (!q_strcasecmp(Cmd_Argv(1), "yes") || !q_strcasecmp(Cmd_Argv(1), "no")))
    {
        if (!M_Confirm_ButtonSpot(q_strcasecmp(Cmd_Argv(1), "yes") ? 1 : 0, &spot.x, &spot.y))
        {
            Con_Printf("vr_mock_mouse %s: no confirmation dialog is up\n", Cmd_Argv(1));
        }
        next = 2;
    }
    else if (Cmd_Argc() >= 3 && (!q_strcasecmp(Cmd_Argv(1), "sound") || !q_strcasecmp(Cmd_Argv(1), "music")))
    {
        const ToolbarLayout l = toolbarLayout();
        const int           i = !q_strcasecmp(Cmd_Argv(1), "music");
        spot                  = {l.audioX(i), l.audioEnd() - (l.audioEnd() - l.audioTop()) * Q_atof(Cmd_Argv(2))};
        next                  = 3;
    }
    else if (Cmd_Argc() >= 2 && (!q_strcasecmp(Cmd_Argv(1), "eye") || !q_strcasecmp(Cmd_Argv(1), "news")))
    {
        const ToolbarLayout l = toolbarLayout();
        const int           z = !q_strcasecmp(Cmd_Argv(1), "eye") ? eyeButton : newsButton;
        spot                  = {l.zoomX0(z) + l.zoomWidth(z) * .5f, l.zoomYc()};
        next                  = 2;
    }
    else if (Cmd_Argc() >= 2 && (!q_strcasecmp(Cmd_Argv(1), "zoomin") || !q_strcasecmp(Cmd_Argv(1), "zoomout") ||
                                 !q_strcasecmp(Cmd_Argv(1), "zoomreset")))
    {
        const ToolbarLayout l = toolbarLayout();
        const int z = !q_strcasecmp(Cmd_Argv(1), "zoomreset") ? 2 : q_strcasecmp(Cmd_Argv(1), "zoomin") ? 0 : 1;
        spot        = {l.zoomX0(z) + l.zoomWidth(z) * 0.5f, l.zoomYc()};
        next        = 2;
    }
    else if (Cmd_Argc() >= 2)
    {
        const ToolbarLayout l = toolbarLayout();
        for (int t = 0; t < ToolCount; t++)
        {
            if (!toolHidden(t) && !q_strcasecmp(Cmd_Argv(1), toolNames[t]))
            {
                spot = {(l.bx0(t) + l.bx1(t)) * 0.5f, l.yc(t)};
                next = 2;
            }
        }
    }
    if (next == 0)
    {
        Con_Printf(
            "vr_mock_mouse <x> <y> | eye | news | sound <fraction> | music <fraction> | back | quicksave | quickload | main | search | console | settings | advanced | levels | maps | relighting | "
            "obs | recording | toolgun | savedefaults | checklist | zoomin | zoomout | zoomreset | kofi | update | yes | no [click]: the desktop mouse on that spot of the menu (yes, no: a "
            "confirmation dialog's buttons), clicked with click. vr_mock_mouse window <x> <y> | by <dx> <dy> | corner <tl | tr | bl | br> | press | release | wheel <up | down>: "
            "the window's mouse (window pixels; a corner of the flat screen's VR menu panel), its left button, its wheel\n");
        return;
    }

    // The window position M_Mousemove takes back to that spot (its sums the other way round; the flat screen's VR
    // menu panel: its rect of the window).
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    const float nx = spot.x * t.scale[0] + t.offset[0];
    const float ny = spot.y * t.scale[1] + t.offset[1];
    int         px = glx, py = gly, pw = glwidth, ph = glheight, fx, fy, fw, fh;
    if (VR_MenuFlatViewport(&fx, &fy, &fw, &fh))
    {
        px = glx + fx;
        py = gly + fy;
        pw = fw;
        ph = fh;
    }
    M_Mousemove(px + static_cast<int>(za::lround((nx + 1.f) * 0.5f * static_cast<float>(pw))),
                py + static_cast<int>(za::lround((1.f - ny) * 0.5f * static_cast<float>(ph))));
    Con_Printf("vr_mock_mouse: at %.1f %.1f, menu %d\n", m_mousex, m_mousey, m_state);
    if (Cmd_Argc() > next && !q_strcasecmp(Cmd_Argv(next), "click"))
    {
        Key_Event(K_MOUSE1, true);
        Key_Event(K_MOUSE1, false);
        Con_Printf("vr_mock_mouse: clicked, menu %d%s\n", m_state, key_dest == key_menu ? "" : " (closed)");
    }
}

void mockKey_f()
{
    if (Cmd_Argc() == 3 && !q_strcasecmp(Cmd_Argv(1), "text"))
    {
        // Letters typed, as a keyboard's text input gives them (Char_Event: the console's line, Search's box).
        char text[128];
        q_strlcpy(text, Cmd_Argv(2), sizeof(text));
        for (const char* c = text; *c; c++)
        {
            Char_Event(static_cast<unsigned char>(*c));
        }
        Con_Printf("vr_mock_key: typed \"%s\"\n", text);
        return;
    }
    const int key = Cmd_Argc() == 2 || Cmd_Argc() == 3 ? Key_StringToKeynum(Cmd_Argv(1)) : -1;
    if (key < 0)
    {
        Con_Printf(
            "vr_mock_key <key> [down|up] | text <letters>: that key pressed and released, or only pressed (held) or released (a "
            "key's name as bind takes it: uparrow, enter, shift...)\n");
        return;
    }
    char name[32];
    q_strlcpy(name, Cmd_Argv(1), sizeof(name)); // (a key's action may tokenize another command: Levels)
    const bool down = Cmd_Argc() < 3 || q_strcasecmp(Cmd_Argv(2), "up");
    const bool up   = Cmd_Argc() < 3 || q_strcasecmp(Cmd_Argv(2), "down");
    // A bind's command (Key_Event adds it at the end of the command text) runs next, as a real key's does between two
    // frames -- not after the rest of a script already queued (a press, its waits and its release then all ran at the end).
    const int queued = Cbuf_Pending();
    if (down)
    {
        Key_Event(key, true);
    }
    if (up)
    {
        Key_Event(key, false);
    }
    Cbuf_TailToFront(Cbuf_Pending() - queued);
    Con_Printf("vr_mock_key: %s, menu %d, corner button %d%s\n",
               name,
               m_state,
               toolbarFocused() ? tb().focused : -1,
               key_dest == key_menu ? "" : " (menu closed)");
}

void printRecordingButton()
{
    const ToolbarLayout l = toolbarLayout();
    if (active())
    {
        Con_Printf("menu_vr pos: recording button \"%s\" x %.0f..%.0f, y %.1f (the sidebar's, slot %d)%s%s\n",
                   toolLabels[ToolRecording],
                   l.bx0(ToolRecording),
                   l.bx1(ToolRecording),
                   l.yc(ToolRecording),
                   toolSlot(ToolRecording),
                   tb().menu == m_state ? "" : " (not drawn)",
                   tb().hovered == ToolRecording ? " (lit)" : "");
        return;
    }
    Con_Printf("menu_vr pos: recording button not drawn (no menu open)\n");
}

void printLaser()
{
    const Hit&      h = hits[pointingHand];
    Pose            panel;
    glm::vec2       size{0.f};
    Backend*        be      = backend();
    const bool      runtime = be && be->runtimePanel(panel, size);
    const glm::vec2 uv      = h.valid ? h.uv : runtimePanelUv[pointingHand];
    Con_Printf("menu_vr pos: laser (%s hand) %s, at %.3f %.3f of the panel%s\n",
               pointingHand == HAND_MAIN ? "main" : "off",
               !h.valid           ? "off the menu"
               : h.onRuntimePanel ? "on the runtime's panel"
                                  : "on the panel in the eyes",
               uv.x,
               uv.y,
               runtime ? " (the runtime's panel shown)" : "");
}

bool pointerOn(bool hover)
{
    if (inHeadset())
    {
        return hits[pointingHand].valid && hits[pointingHand].menu == menu::currentInstance();
    }
    if (vrActive() || !ui_mouse.value)
    {
        return false; // (the headset's flat-style menus: no laser)
    }
    return !hover || (flatMouse.moved && flatMouse.frame >= host_framecount - 1);
}

float cornerRowsTop()
{
    if (!active())
    {
        return 1e9f;
    }
    if (cornerRows() <= 0)
    {
        return 1e9f; // (none: the flat screen's VR layout without RenderDoc)
    }
    const ToolbarLayout l   = toolbarLayout();
    const int           top = cornerTopRow();
    return bannerRowLayout(l, {"", ""}, top).yc - ToolbarLayout::half / l.k;
}

float zoomButtonsTop()
{
    if (!active() || menu::barePage())
    {
        return 1e9f;
    }
    return toolbarLayout().zoomTop();
}

float toolbarBottom()
{
    return toolbarShown() ? toolbarLayout().buttonsBottom() : -1e9f;
}

float toolbarRight()
{
    return toolbarShown() ? toolbarLayout().right() : -1e9f;
}

float toolbarLeft()
{
    return toolbarShown() ? toolbarLayout().bx0(0) : -1e9f;
}

float toolbarTop()
{
    if (!toolbarShown())
    {
        return -1e9f;
    }
    const ToolbarLayout l = toolbarLayout();
    return l.yc(0) - l.bh() / l.k;
}

bool toolbarBeside()
{
    if (VR_MenuPreview())
        return true;
    if (!toolbarShown())
    {
        return false;
    }
    const ToolbarLayout l = toolbarLayout();
    return l.right() <= l.limit;
}

float statusBottom(float contentRight)
{
    if (VR_MenuPreview() || statusBox.lines <= 0) // (none drawn: vr_menu_status 0 and the window focused)
    {
        return -1e9f;
    }
    const ToolbarLayout l = toolbarLayout();
    drawtransform_t     t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float left, top, right, bottom;
    Draw_GetTransformBounds(&t, &left, &top, &right, &bottom);
    const StatusMetrics m = statusMetrics();
    const float x0 = right - ToolbarLayout::corner - m.width(q_max(statusBox.widest, q_min(statusReserve, statusRoom(m))));
    if (contentRight <= x0 - 2.f)
    {
        return -1e9f;
    }
    return l.top + (ToolbarLayout::corner + m.height(statusBox)) / l.k;
}

bool contentColumn(float& x0, float& x1, float& y0, float& y1)
{
    if (!active() || menu::barePage())
    {
        x0 = y0 = 0.f;
        x1 = y1 = -1.f;
        return false;
    }
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float left, top, right, bottom;
    Draw_GetTransformBounds(&t, &left, &top, &right, &bottom);
    // Round the menus' middle (x 160: Quake's 320 columns, Ironwail's lists centred on it), never wider than the canvas.
    const float half = CLAMP(160.f, vr_menu_column_width.value, 2000.f) * 0.5f;
    x0               = za::fmax(160.f - half, left + ToolbarLayout::corner);
    x1               = za::fmin(160.f + half, right - ToolbarLayout::corner);
    // The panel's whole height: a vertical slice, only its left and right edges drawn (menulayout4, his item 13: no
    // lines along the top and bottom, their room the page's).
    y0 = top;
    y1 = bottom;
    return true;
}

float breadcrumbBottom()
{
    return crumbLayout().bottom;
}

bool crumbSpot(int i, float& x, float& y)
{
    const CrumbLayout c = crumbLayout();
    if (i < 0 || i >= c.n || c.x1[i] < c.x0[i])
    {
        return false;
    }
    x = (c.x0[i] + c.x1[i]) * 0.5f;
    y = c.yc;
    return true;
}

float toolbarLimit()
{
    return toolbarShown() ? toolbarLayout().limit : 0.f;
}

bool toolbarFocused()
{
    return toolbarShown() && tb().focused >= 0 && tb().focusMenu == m_state;
}

void focusToolbar(int dir)
{
    focusTool(dir > 0 ? ToolBack : lastTool());
    qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
}

void backToGame(int hand)
{
    if (key_dest != key_menu || m_state == m_none)
    {
        return;
    }
    // (The other panels hide with the menu and come back with it, as left: only Close Panel closes one. The menu
    // reopens on the first panel's page, whichever panel this was pressed on.)
    menu::selectInstance(0);

    remembered       = {};
    remembered.state = reopenable(m_state);
    if (remembered.state == m_vr)
    {
        remembered.vrPage = menu::currentPage();
        if (menu::startPageShown(false) || menu::startPageShown(true))
        {
            remembered = {}; // (the start's question comes back by itself until answered, and never after)
        }
    }
    else if (remembered.state == m_state)
    {
        remembered.list = M_ListPosition(&remembered.cursor, &remembered.scroll, false);
    }

    // As Quake's main menu leaves for the game.
    IN_Activate();
    key_dest = key_game;
    m_state  = m_none;
    haptics::pulse(hand, 0.04f, 0.4f, 200.f);
}

// A corner button pressed (`hand` its pulse). The jumps go where the menus' own links go, so Back
// from there walks up the menus as always (Advanced Settings: to the VR Settings; the levels: to
// Single Player), never round in a loop; the page left keeps its selection and scroll for when it is
// shown again.
void useTool(int tool, int hand)
{
    if (const char* reason = toolUnavailable(tool, true))
    {
        Con_Printf("%s: %s.\n", toolLabels[tool], reason);
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        return;
    }
    tb().focused = -1;
    switch (tool)
    {
        case ToolBack:
            if (menu::currentInstance() > 0)
            {
                menu::closeInstance(menu::currentInstance()); // (a panel after the first: Close Panel)
                haptics::pulse(hand, 0.04f, 0.4f, 200.f);
                break;
            }
            backToGame(hand);
            break;
        case ToolQuicksave:
            backToGame(hand);
            Cbuf_InsertText("echo Quicksaving...; wait; save quick\n");
            break;
        case ToolQuickload:
            remembered = {}; // A loaded game reopens the main menu, as the Load menu does.
            IN_Activate();
            key_dest = key_game;
            m_state  = m_none;
            haptics::pulse(hand, 0.04f, 0.4f, 200.f);
            Cbuf_InsertText("echo Quickloading...; wait; load quick\n");
            break;
        case ToolSearch:
            menu::openSearch();
            break;
        case ToolFavorites:
            menu::openFavorites();
            break;
        case ToolConsole:
            menu::openConsole();
            break;
        case ToolSettings:
            menu::jumpToSettings();
            break;
        case ToolAdvanced:
            menu::jumpToAdvanced();
            break;
        case ToolLevels:
            if (m_state == m_maps)
            {
                qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
                break;
            }
            VR_NavJump(m_maps);              // (Back from them: here)
            Cmd_TokenizeString("menu_maps"); // (it looks at its command's arguments)
            M_Menu_Maps_f();
            break;
        case ToolToolgun:
        {
            // (impulse 150 + 19 / 170 + 19: the weapon in that hand; the off hand when the main one holds a weapon)
            const int mainWpn = cl.stats[protocol::STAT_QVR_WEAPON], offWpn = cl.stats[protocol::STAT_QVR_WEAPON2];
            backToGame(hand);
            if (mainWpn == qvr::toolgun::weaponId || offWpn == qvr::toolgun::weaponId)
            {
                Con_Printf("Toolgun: already in a hand.\n");
                break;
            }
            Cbuf_InsertText(mainWpn != 0 ? "wait; impulse 189\n" : "wait; impulse 169\n");
            Con_Printf("Toolgun: in the %s hand.\n", mainWpn != 0 ? "off" : "main");
            break;
        }
        case ToolSaveDefaults:
        {
            SaveDefaultsButton& s = saveDefaultsButton;
            if (realtime - s.armedAt > saveDefaultsConfirm)
            {
                s.armedAt = realtime;
                s.savedAt = -1e9;
                s.warmed  = false; // (the pages built ahead from now: warmSaveDefaults)
                Con_Printf(
                    "Save Default: press again within %.0f seconds to save your settings to disk and write the "
                    "changed ones for review.\n",
                    saveDefaultsConfirm);
                qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
                haptics::pulse(hand, 0.04f, 0.4f, 200.f);
                break;
            }
            s.armedAt = -1e9;
            za::String path;
            s.saved   = proposedefaults::write(path); // (prints "Saved N settings for review: <path>")
            s.savedAt = realtime;
            S_LocalSound(s.saved >= 0 ? "misc/menu2.wav" : "misc/menu1.wav");
            haptics::pulse(hand, 0.08f, 0.8f, 200.f);
            break;
        }
        case ToolChecklist:
            menu::jumpToChecklist();
            break;
        case ToolMaps:
            menu::openMaps();
            break;
        case ToolRelighting:
            menu::jumpToRelighting();
            break;
        case ToolNewPanel:
            menu::openInstance();
            break;
        case ToolObs:
            if (qvr::obs::press())
            {
                haptics::pulse(hand, 0.02f, 0.3f, 200.f);
            }
            break;
        case ToolRecording:
            haptics::pulse(hand, 0.02f, 0.3f, 200.f);
            menu::jumpToRecording();
            break;
        default:
            break;
    }
}

namespace
{
// scrollStick's stick (the menu's frame).
struct ScrollStick
{
    bool   pushed = false;
    double carry  = 0.0;
    double last   = 0.0;
};
ScrollStick scrollStickState;
} // namespace

bool scrollStick(float y)
{
    bool&        pushed = scrollStickState.pushed;
    double&      carry  = scrollStickState.carry;
    double&      last   = scrollStickState.last;
    const double dt     = realtime - last;
    last                = realtime;

    if (key_dest != key_menu || !scrollMenu(0))
    {
        pushed = false;
        return false;
    }

    // Past a dead zone, 3 rows a second up to 25 at full push; the first row at once.
    constexpr float deadzone = 0.2f;
    const float     t        = (za::fabs(y) - deadzone) / (1.f - deadzone);
    if (t <= 0.f)
    {
        pushed = false;
        return true;
    }
    if (!pushed || dt > 0.25)
    {
        pushed = true;
        carry  = 1.0;
    }
    else
    {
        carry += (3.0 + 22.0 * t * t) * dt;
    }

    const int rows = static_cast<int>(carry);
    carry -= rows;
    if (rows > 0 && scrollMenu(y > 0.f ? -rows : rows))
    {
        haptics::pulse(HAND_MAIN, 0.005f, 0.06f, 200.f);
    }
    return true;
}

int triggerKey(int hand, bool down, int key)
{
    if (!down)
    {
        if (mouseHeld[hand])
        {
            mouseHeld[hand] = false;
            if (menu::instanceOpen(heldMenu[hand]))
            {
                menu::selectInstance(heldMenu[hand]); // (released on the menu it pressed)
            }
            return K_MOUSE1;
        }
        return key;
    }

    // The drop-down console: the laser on its panel clicks as its mouse (its buttons, its bottom edge, a selection).
    if (consoleLaser())
    {
        if (!hits[hand].valid)
        {
            return key;
        }
        pointingHand = hand;
        consolePoint(hits[hand], true);
        mouseHeld[hand] = true;
        heldMenu[hand]  = 0;
        return K_MOUSE1;
    }
    // Binding a key takes the trigger as itself.
    if (!inHeadset() || M_WaitingForKeyBinding())
    {
        return key;
    }

    pointingHand = hand;
    if (!hits[hand].valid)
    {
        return key;
    }
    // One mouse button: the other hand's click (still held, on another panel or this one) is let go of first.
    const int other = 1 - hand;
    if (mouseHeld[other])
    {
        mouseHeld[other] = false;
        if (menu::instanceOpen(heldMenu[other]))
        {
            menu::selectInstance(heldMenu[other]);
        }
        Key_Event(K_MOUSE1, false);
    }
    moveMouse(hits[hand], true, true); // the click lands where it points now (its menu focused)
    mouseHeld[hand] = true;
    heldMenu[hand]  = hits[hand].menu;
    return K_MOUSE1;
}

bool spectatorPreviewWanted()
{
    return inHeadset() && previewPlaced();
}

void drawHandLaser(const hands::State& s, int h); // (a hand's laser and the frame it lights)

void drawInEye(const hands::State& s)
{
    if ((!inHeadset() && !consoleLaser()) || !s.valid)
    {
        return;
    }
    if (inHeadset())
    {
        drawPreview(s);
    }
    drawHandLaser(s, pointingHand);
    if (const int other = 1 - pointingHand; vkeyboard::laserOn(other))
    {
        drawHandLaser(s, other); // (the other hand's on the floating keyboard)
        return;
    }
    // With several panels, the other hand's laser too where it is on (or holds) a panel the pointing hand's is not on:
    // one laser a panel, each moving its own panel's mouse (update).
    const int other = 1 - pointingHand;
    if (menu::openInstances() >= 2 &&
        (panelGrab.hand == other || ((hits[other].valid || hits[other].frame) &&
                                     (!hits[pointingHand].valid || hits[other].menu != hits[pointingHand].menu))))
    {
        drawHandLaser(s, other);
    }
}

void drawHandLaser(const hands::State& s, int h)
{
    // At the pose the eyes are drawn with.
    glm::vec3 start, dir;
    if (!pointerRay(s, h, start, dir))
    {
        return;
    }
    if (glm::vec3 onKeyboard; vkeyboard::laserOn(h, &onKeyboard))
    {
        drawLaser(start, onKeyboard, true, false, 1.f); // (on the floating keyboard: vr_vkeyboard.cpp)
        return;
    }
    const Hit hit = intersect(s, h);

    // The panel's frame lit while the laser is on it or the panel is held (where a grip takes hold of it).
    const bool holding = panelGrab.hand == h;
    if (glm::vec3 corner, xAxis, yAxis;
        (holding || hit.frame) && panel::menuQuad(s, holding ? panelGrab.menu : hit.menu, corner, xAxis, yAxis))
    {
        za::Vector<gfx::Vertex>& vertices = scratch.frame;
        vertices.clear();
        const float     band = frameBand * glm::length(yAxis);
        const glm::vec3 x    = glm::normalize(xAxis) * (band * 0.3f);
        const glm::vec3 y    = glm::normalize(yAxis) * (band * 0.3f);
        const glm::vec3 c[4]{corner - x - y, corner + xAxis + x - y, corner + xAxis + yAxis + x + y, corner + yAxis - x + y};
        const glm::vec4 colour = hue::color(vr_menu_laser_hue, 0.5f, 1.f, holding ? 0.9f : 0.6f);
        for (int i = 0; i < 4; i++)
        {
            appendStrip(vertices, c[i], c[(i + 1) % 4], band * (holding ? 0.15f : 0.1f), colour, colour);
        }
        gfx::draw(vertices,
                  gfx::sceneViewProjection(),
                  {.shade = gfx::Shade::SoftEdge, .blend = gfx::Blend::Alpha, .depthTest = false, .depthWrite = false});
    }

    if (holding)
    {
        glm::vec3 origin;
        glm::mat3 basis;
        if (pointerFrame(s, h, origin, basis))
        {
            drawLaser(start, origin + basis * panelGrab.spot, true, true, 1.f);
        }
        return;
    }
    drawLaser(start, hit.valid || hit.frame ? hit.point : start + dir * 30.f, hit.valid || hit.frame, mouseHeld[h], 1.f);
}

bool gripButton(int hand, bool down)
{
    if (!down)
    {
        if (panelGrab.armedHand == hand)
        {
            panelGrab.armedHand = -1;
        }
        if (panelGrab.hand == hand)
        {
            panelGrab.hand = -1;
        }
        return za::exchange(panelGrab.pressTaken[hand], false);
    }

    const Hit& hit = hits[hand];
    if (grabMode() <= 0 || !inHeadset() || M_WaitingForKeyBinding() || panelGrab.hand >= 0 || hit.onRuntimePanel)
    {
        return false;
    }
    if (hit.frame)
    {
        if (takeHold(hands::current(), hand, hit.menu, hit.point))
        {
            panelGrab.pressTaken[hand] = true;
            haptics::pulse(hand, 0.03f, 0.3f, 200.f);
            return true;
        }
        return false;
    }
    glm::vec3 origin;
    glm::mat3 basis;
    if (grabMode() >= 2 && hit.valid && !mouseHeld[hand] && pointerFrame(hands::current(), hand, origin, basis))
    {
        panelGrab.armedHand   = hand; // (the grip goes on to the menu: the fine modifier until the hand moves)
        panelGrab.armedAt     = origin;
        panelGrab.armedSpot   = hit.point;
        panelGrab.armedMenu   = hit.menu;
        panelGrab.sticksMoved = false;
    }
    return false;
}

void sticksPushed()
{
    if (panelGrab.armedHand >= 0)
    {
        panelGrab.sticksMoved = true;
    }
}

void panelPlace_f()
{
    if (Cmd_Argc() == 2 && !q_strcasecmp(Cmd_Argv(1), "reset"))
    {
        panel::unplaceMenu();
        return;
    }
    glm::vec3           corner, xAxis, yAxis;
    const hands::State& s = hands::current();
    if (!s.valid || !panel::menuQuad(s, corner, xAxis, yAxis))
    {
        Con_Printf("MENUPANEL not shown in the eyes\n");
        return;
    }
    const glm::vec3 centre   = corner + (xAxis + yAxis) * 0.5f;
    const glm::vec3 facing   = glm::normalize(glm::cross(yAxis, xAxis));
    const glm::vec3 fromHead = centre - s.head;
    Con_Printf(
        "MENUPANEL placed %d held %d armed %d centre %.1f %.1f %.1f from head %.1f %.1f %.1f facing yaw %.1f pitch %.1f "
        "size %.1f x %.1f\n",
        panel::menuPlaced() ? 1 : 0,
        panelGrab.hand,
        panelGrab.armedHand,
        centre.x,
        centre.y,
        centre.z,
        fromHead.x,
        fromHead.y,
        fromHead.z,
        glm::degrees(za::atan2(facing.y, facing.x)),
        glm::degrees(za::asin(CLAMP(-1.f, facing.z, 1.f))),
        glm::length(xAxis),
        glm::length(yAxis));
}

void drawLaser(const glm::vec3& start, const glm::vec3& end, bool onPanel, bool held, float size)
{
    za::Vector<gfx::Vertex>& vertices = scratch.laser;
    vertices.clear();
    const float bright = held ? 1.f : 0.8f;
    // In the player's hue (vr_menu_laser_hue; 35 its old amber, the menus' own).
    appendStrip(vertices,
                start,
                end,
                0.3f * size,
                hue::color(vr_menu_laser_hue, 0.6f, 1.f, 0.9f * bright),
                hue::color(vr_menu_laser_hue, 0.5f, 1.f, onPanel ? 0.5f * bright : 0.f));
    if (onPanel)
    {
        appendStrip(vertices, end, end, 1.6f * size, hue::color(vr_menu_laser_hue, 0.3f, 1.f, 1.f), {});
        appendStrip(vertices, end, end, 0.7f * size, {1.f, 1.f, 1.f, 1.f}, {});
    }

    gfx::draw(vertices,
              gfx::sceneViewProjection(),
              {.shade = gfx::Shade::SoftEdge, .blend = gfx::Blend::Alpha, .depthTest = false, .depthWrite = false});
}

} // namespace qvr::menuui

// ----------------------------------------------------------------------------
// Engine hooks
// ----------------------------------------------------------------------------

extern "C" int VR_MenuPreview()
{
    return key_dest == key_menu && menuui::active() && tb().preview;
}

extern "C" float VR_MenuPreviewShift(float scale)
{
    if (!VR_MenuPreview())
        return 0.f;
    const float half = CLAMP(160.f, vr_menu_column_width.value, 2000.f) * 0.5f;
    return za::fmax(0.f, 1.f - (half + ToolbarLayout::corner) * scale);
}

extern "C" int VR_MenuCanvas(float* scalex, float* scaley)
{
    if (!menuui::active())
    {
        return 0;
    }
    const float s = canvasScale();
    *scalex       = s;
    *scaley       = s * rowSpacing();
    return 1;
}

// The central zone the menus' 320 x 200 (menu height) sits in, as canvasScale fits it: the drop-down console in the
// headset is drawn inside it (his note vrtesthall_2026-11-30_17-28-10), as the other non-menu screens are in front of the head.
extern "C" int VR_ConsoleZone(float* x, float* y, float* w, float* h)
{
    if (!vrActive() || vid.guiwidth <= 0 || vid.guiheight <= 0)
    {
        return 0;
    }
    const float s = canvasScale();
    *w            = 320.f * s;
    *h = za::fmin(static_cast<float>(vid.guiheight), static_cast<float>(heightSetting()) * spacingSetting() * s);
    *x = (static_cast<float>(vid.guiwidth) - *w) * 0.5f;
    *y = (static_cast<float>(vid.guiheight) - *h) * 0.5f;
    return 1;
}

extern "C" int VR_MenuFlatViewport(int* x, int* y, int* w, int* h)
{
    if (!menuui::flatPanel() || glwidth <= 0 || glheight <= 0)
    {
        return 0;
    }
    const WindowRect r = flatRect();
    *x                 = static_cast<int>(r.x);
    *y                 = static_cast<int>(r.y);
    *w                 = static_cast<int>(r.w);
    *h                 = static_cast<int>(r.h);
    return 1;
}

extern "C" int VR_MenuFlatMouse(int screenx, int screeny)
{
    FlatPanel& f = flatPanelState;
    f.mouse      = {static_cast<float>(screenx - glx), static_cast<float>(screeny - gly)};
    if (f.dragging && (!Key_Seat()->down[K_MOUSE1] || !menuui::flatPanel()))
    {
        f.dragging = false; // (let go: VR_MenuDrawFlatPanel notices it too, without a move)
    }
    if (!menuui::flatPanel())
    {
        f.corner = -1;
        showFlatCursor(false);
        return 0;
    }
    if (f.dragging)
    {
        setFlatPlace(flatScale(), f.mouse - f.grab);
        f.moves++;
        return 1;
    }
    f.corner = flatCornerAt(f.mouse);
    showFlatCursor(f.corner >= 0);
    return 0;
}

extern "C" void VR_MenuDrawFlatPanel()
{
    FlatPanel& f = flatPanelState;
    if (f.dragging && (!Key_Seat()->down[K_MOUSE1] || !menuui::flatPanel()))
    {
        f.dragging = false;
        f.corner   = flatCornerAt(f.mouse);
        showFlatCursor(f.corner >= 0 && menuui::flatPanel());
    }
    if ((!menuui::flatPanel() && !VR_MenuPreview()) || glcanvas.type != CANVAS_MENU)
    {
        return;
    }
    // The panel's face: as dark as the headset's panel over the game (the window's fade is under it, all round it).
    const Painter   p;
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float left, top, right, bottom;
    Draw_GetTransformBounds(&t, &left, &top, &right, &bottom);
    if (VR_MenuPreview() && !menuui::contentColumn(left, right, top, bottom))
        return;
    p.rect(left, right, (top + bottom) * 0.5f, (bottom - top) * p.k * 0.5f, {0.035f, 0.028f, 0.022f, 0.88f});
}

extern "C" void VR_MenuDrawFlatFrame()
{
    if (!menuui::flatPanel())
    {
        return;
    }
    GL_SetCanvas(CANVAS_DEFAULT); // (the window's viewport again: the handles reach outside the panel)
    const FlatPanel& f = flatPanelState;
    const WindowRect r = flatFrameRect();
    // Window pixels to the default canvas's units (the window's virtual screen).
    const float gx   = static_cast<float>(vid.guiwidth) / static_cast<float>(glwidth);
    const float gy   = static_cast<float>(vid.guiheight) / static_cast<float>(glheight);
    const auto  fill = [gx, gy](float x, float y, float w, float h, const glm::vec4& c)
    {
        const float rgb[3]{c.r, c.g, c.b};
        Draw_FillEx(x * gx, y * gy, w * gx, h * gy, rgb, c.a);
    };
    // Its frame, a line round it.
    glm::vec4 edge = colors::boxBorder;
    edge.a         = 0.8f;
    fill(r.x - 1.f, r.y - 1.f, r.w + 2.f, 1.f, edge);
    fill(r.x - 1.f, r.y + r.h, r.w + 2.f, 1.f, edge);
    fill(r.x - 1.f, r.y, 1.f, r.h, edge);
    fill(r.x + r.w, r.y, 1.f, r.h, edge);
    // Each corner's handle just outside it: an L, lit under the mouse and while held.
    constexpr float thick = 3.f, off = 3.f, arm = FlatPanel::handle;
    for (int c = 0; c < 4; c++)
    {
        const bool right = (c & 1) != 0, bottomSide = (c & 2) != 0;
        const bool lit = f.corner == c && (f.dragging || ui_mouse.value);
        glm::vec4  ink = lit ? colors::highlightEdge : colors::fill;
        ink.a          = lit ? 1.f : 0.55f;
        const float ox = right ? r.x + r.w + off : r.x - off; // the L's inner corner (off the panel's)
        const float oy = bottomSide ? r.y + r.h + off : r.y - off;
        fill(right ? ox + thick - arm : ox - thick, bottomSide ? oy : oy - thick, arm, thick, ink); // its arm across
        fill(right ? ox : ox - thick, bottomSide ? oy + thick - arm : oy - thick, thick, arm, ink); // and down
    }
}

namespace
{

// Quake's slider: 10 cells from x, the thumb's middle at x + 4 .. x + 76 (as the menus' mouse
// code maps it), the value's text at x + 96. A value past an end (`past` -1 left, 1 right): the
// thumb at that end in another colour, and an arrow just outside it (between the bar and the text,
// or between the row's cursor and the bar).
void drawStyledSlider(int x, int y, float range, float marker, int past, const char* desc)
{
    const Painter p;
    const float   yc    = y + 4.f;
    const float   thumb = x + 4.f + 72.f * (past ? (past > 0 ? 1.f : 0.f) : CLAMP(0.f, range, 1.f));

    p.rounded(x - 1.f, x + 81.f, yc, 1.75f, 1.75f, colors::track);
    p.rounded(x - 1.f, thumb, yc, 1.75f, 1.75f, colors::fill);
    if (marker >= 0.f)
    {
        const float m = x + 4.f + 72.f * CLAMP(0.f, marker, 1.f);
        p.rect(m - 0.6f, m + 0.6f, yc, 4.f, colors::marker);
    }
    p.disc(thumb, yc, 4.5f, past ? colors::thumbRingPast : colors::thumbRing);
    p.disc(thumb, yc, 3.25f, past ? colors::thumbPast : colors::thumb);
    if (past > 0)
    {
        p.arrowHeadRight(x + 89.f, 5.f, yc, 3.f, colors::thumbPast);
    }
    else if (past < 0)
    {
        p.arrowHead(x - 9.f, 5.f, yc, 3.f, colors::thumbPast);
    }

    if (x + 96 + 5 * 8 < glcanvas.right)
    {
        M_Print(x + 96, y, desc);
    }
}

} // namespace

bool qvr::menuui::drawSlider(int x, int y, float range, int past, const char* desc)
{
    if (!styled())
    {
        return false;
    }
    drawStyledSlider(x, y, range, -1.f, past, desc);
    return true;
}

bool qvr::menuui::drawProgress(int x0, int x1, int y, float fraction)
{
    if (!styled())
    {
        return false;
    }
    const Painter p;
    const float   yc = y + 4.f;
    p.rounded(static_cast<float>(x0), static_cast<float>(x1), yc, 3.f, 3.f, colors::track);
    if (fraction > 0.f)
    {
        // (at least its rounded ends: a sliver shows that it started)
        const float end = x0 + q_max(6.f, (x1 - x0) * CLAMP(0.f, fraction, 1.f));
        p.rounded(static_cast<float>(x0), end, yc, 3.f, 3.f, colors::fill);
    }
    return true;
}

// The death menu opening (menu.c M_CheckDeathMenu): the panel in front of where you look now, not where a hand left it
// (moved with the body, it can be anywhere round a dead player; author's note 2026-10-20: no death menu seen in VR).
extern "C" void VR_MenuPanelInFront(void)
{
    if (panelGrab.hand < 0)
    {
        panel::unplaceMenu();
    }
}

extern "C" int VR_MenuDrawSlider(int x, int y, float range, float marker, const char* desc)
{
    if (!styled())
    {
        return 0;
    }
    drawStyledSlider(x, y, range, marker, 0, desc);
    return 1;
}

extern "C" int VR_MenuDrawCheckbox(int x, int y, int on)
{
    if (!styled())
    {
        return 0;
    }
    menuui::paintSwitch(static_cast<float>(x), static_cast<float>(y), on != 0);
    return 1;
}

void qvr::menuui::paintSwitch(float x, float y, bool on)
{
    const Painter p;
    const float   yc = y + 4.f;
    p.rounded(x, x + 19.f, yc, 4.25f, 4.25f, on ? colors::fill : colors::switchOff);
    p.disc(on ? x + 14.75f : x + 4.25f, yc, 3.f, on ? colors::thumb : colors::knobOff);
}

void qvr::menuui::paintSlider(int x, int y, float range, const char* desc)
{
    drawStyledSlider(x, y, range, -1.f, 0, desc);
}

// The next scrollbar thumb's look (VR_MenuScrollbarState): 0 as it is, 1 hovered, 2 dragged; its track (menu y), for
// the hovered or dragged bar's track drawn behind it. Taken (and cleared) by the thumb's drawing.
struct ScrollThumbNext
{
    int   state{0};
    float trackTop{0.f}, trackBottom{0.f};
};
ScrollThumbNext scrollThumbNext;    // seat-shared: set just before the one thumb it is for is drawn, and cleared there
qvr::menuui::ThumbDrawn thumbDrawn; // seat-shared: the last thumb drawn, whichever seat drew it (a test's look: lastThumb)

extern "C" void VR_MenuScrollbarState(int state, int trackTop, int trackBottom)
{
    if (state >= scrollThumbNext.state)
    {
        scrollThumbNext = {state, static_cast<float>(trackTop), static_cast<float>(trackBottom)};
    }
}

// Quake's box: a border 8 pixels wide round `width` (rounded up to even) characters across and
// `lines` rows, from x, y.
extern "C" int VR_MenuDrawTextBox(int x, int y, int width, int lines)
{
    const ScrollThumbNext thumbNext = width <= 0 ? scrollThumbNext : ScrollThumbNext{};
    if (width <= 0)
    {
        scrollThumbNext = {};
    }
    if (!styled())
    {
        return 0;
    }

    const Painter p;
    const float   inner = ((width + 1) / 2) * 16.f;

    if (width <= 0)
    {
        // A list's scrollbar thumb: 8 wide (his words 2026-11-30: twice the 4 it was), its middle where it was (x + 8),
        // within its rows (Quake's box reaches 4 above and below them: over the status box above a list), brighter
        // hovered, brightest dragged, its track shown behind it then.
        const float top = y + 4.f, bottom = y + 4.f + 8.f * (lines + 1);
        const float yc   = (top + bottom) * 0.5f;
        const float half = za::fmax(1.f, 4.f * (lines + 1) * p.k - 1.f);
        if (thumbNext.state > 0 && thumbNext.trackBottom > thumbNext.trackTop)
        {
            const float tc = (thumbNext.trackTop + thumbNext.trackBottom) * 0.5f;
            p.rounded(x + 3.f,
                      x + 13.f,
                      tc,
                      za::fmax(1.f, (thumbNext.trackBottom - thumbNext.trackTop) * 0.5f * p.k),
                      3.f,
                      colors::scrollTrackHover);
        }
        p.rounded(x + 4.f,
                  x + 12.f,
                  yc,
                  half,
                  3.f,
                  thumbNext.state >= 2   ? colors::scrollThumbDrag
                  : thumbNext.state == 1 ? colors::scrollThumbHover
                                         : colors::scrollThumb);
        thumbDrawn = {true, x + 4.f, x + 12.f, yc - half / p.k, yc + half / p.k, thumbNext.state};
        return 1;
    }

    // Round its rows' characters (their middles 8 apart in the spaced coordinates).
    const float yc   = y + 8.f + 4.f * lines;
    const float half = 4.f * (lines - 1) * p.k + 4.f + 3.5f;
    const float x0   = x + 8.f - 5.f;
    const float x1   = x + 8.f + inner + 5.f;
    p.rounded(x0, x1, yc, half, 3.f, colors::boxBorder);
    p.rounded(x0 + 1.f, x1 - 1.f, yc, half - 1.f, 2.f, colors::boxFill);
    return 1;
}

// The arrow cursor's row, across the menu: from the arrow (or the menu's left, where the row's
// label is), as far to the other side of the menu's middle. Nonzero: the menu's cursor is not drawn
// at all (the sticks' selection is on the corner's buttons).
extern "C" int VR_MenuDrawHighlight(int cx, int cy)
{
    if (VR_MenuSideFocus())
    {
        return 1;
    }
    if (!styled())
    {
        return 0;
    }

    return VR_MenuDrawHighlightTo(cx, cy, 320.f - za::fmin(cx - 4.f, 8.f));
}

// As VR_MenuDrawHighlight, the bar ending at `right` (menu x): the level list's short of its scrollbar (menulayout3,
// his item 30).
extern "C" int VR_MenuDrawHighlightTo(int cx, int cy, float right)
{
    if (VR_MenuSideFocus())
    {
        return 1;
    }
    if (!styled())
    {
        return 0;
    }

    drawnHighlight[menu::currentInstance()] = {m_state, cy};

    const Painter p;
    const float   left = za::fmin(cx - 4.f, 8.f);
    const float   yc   = cy + 4.f;
    p.rounded(left, right, yc, 5.5f, 2.f, colors::highlight);
    p.rect(left, left + 1.5f, yc, 4.5f, colors::highlightEdge);
    return 0;
}

// A confirmation dialog's button (M_Confirm): x0..x1 across, round its label's row y; the selected one (the laser's,
// the keys') lit.
extern "C" int VR_MenuDrawButton(int x0, int x1, int y, int selected)
{
    if (!styled())
    {
        return 0;
    }
    menuui::paintButton(static_cast<float>(x0), static_cast<float>(x1), y + 4.f, 8.f, selected != 0);
    return 1;
}

// splitmenu3: the settings pages' section header on the C screens (Splitscreen, Multiplayer > New Game): white letters
// at the pages' header size (vr_menu_header_scale), centred on xc, their bottom the row y's bottom, the open fold arrow
// left of them.
extern "C" int VR_MenuSectionHeaderSize(void)
{
    return static_cast<int>(za::lround(8.f * CLAMP(1.f, vr_menu_header_scale.value, 2.f)));
}

extern "C" void VR_MenuDrawSectionHeader(int xc, int y, const char* title)
{
    const int dim = VR_MenuSectionHeaderSize();
    const int len = static_cast<int>(ZA_STRLEN(title));
    const int x   = xc - dim * len / 2;
    const int ty  = y + 8 - dim;
    if (styled())
    {
        menuui::paintFoldArrow(static_cast<float>(x) - static_cast<float>(dim) * 0.5f - 5.f,
                               static_cast<float>(ty) + static_cast<float>(dim) * 0.5f,
                               static_cast<float>(dim) * 0.32f,
                               1.f);
    }
    M_PrintWhiteEx(x, ty, dim, title);
}

void qvr::menuui::paintButton(float x0, float x1, float yc, float half, bool lit)
{
    const Painter p;
    p.rounded(x0, x1, yc, half, 3.f, lit ? colors::highlightEdge : colors::boxBorder);
    p.rounded(x0 + 1.f, x1 - 1.f, yc, half - 1.f, 2.f, lit ? colors::buttonHover : colors::track);
}

bool qvr::menuui::rowHighlight(float x0, float x1, float yc, float half)
{
    if (VR_MenuSideFocus() || !styled())
    {
        return false;
    }
    drawnHighlight[menu::currentInstance()] = {m_state, static_cast<int>(yc - 3.5f)};
    const Painter p;
    p.rounded(x0, x1, yc, half, 2.f, colors::highlight);
    p.rect(x0, x0 + 1.5f, yc, half - 1.f, colors::highlightEdge);
    return true;
}

void qvr::menuui::paintFoldArrow(float xc, float yc, float size, float open)
{
    // An equilateral triangle, its tip at `angle` (0 right, 90 degrees down), filled a canvas unit high at a time.
    const Painter p;
    const float   angle = CLAMP(0.f, open, 1.f) * 1.5707963f;
    float         vx[3], vy[3];
    for (int v = 0; v < 3; v++)
    {
        const float a = angle + static_cast<float>(v) * 2.0943951f;
        vx[v]         = size * ZA_MATH_COSF(a);
        vy[v]         = size * ZA_MATH_SINF(a);
    }
    const float top    = za::fmin(vy[0], za::fmin(vy[1], vy[2]));
    const float bottom = za::fmax(vy[0], za::fmax(vy[1], vy[2]));
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): sampling by a tuned step: a last-sample drift is harmless
    for (float t = top; t < bottom; t += p.step)
    {
        const float t1 = za::fmin(t + p.step, bottom);
        const float ym = (t + t1) * 0.5f;
        float       lo = 1e9f, hi = -1e9f;
        for (int e = 0; e < 3; e++)
        {
            const int f = (e + 1) % 3;
            if ((vy[e] <= ym) == (vy[f] <= ym))
            {
                continue; // (the line misses this edge)
            }
            const float x = vx[e] + (ym - vy[e]) * (vx[f] - vx[e]) / (vy[f] - vy[e]);
            lo            = za::fmin(lo, x);
            hi            = za::fmax(hi, x);
        }
        if (lo < hi)
        {
            p.band(xc + lo, xc + hi, yc, t, t1, colors::fill);
        }
    }
}

int qvr::menuui::wheelRows(int visible)
{
    // (His note 2026-11-13: "whenever a menu has a scroll bar, the wheel scrolls the bar".)
    const float part = CLAMP(0.f, vr_menu_wheel_scroll.value, 1.f);
    return part <= 0.f ? 0 : q_max(1, static_cast<int>(static_cast<float>(visible) * part + 0.5f));
}

extern "C" int VR_MenuWheelRows(int visible)
{
    return qvr::menuui::wheelRows(visible);
}

// The main menu's Continue: its save (the level, then the game and how long ago) in a small card right of the row,
// centred on it (menulayout3, his item 29: the two loose lines beside it looked out of place), the box like the
// corner's, an accent along its left edge; cut to the content column's right edge (the canvas's without it).
namespace
{
// The card's farthest right: the content column's right edge, the canvas's without it.
float continueCardEdge()
{
    float right = glcanvas.right - 4.f;
    if (float cx0, cx1, cy0, cy1; menuui::contentColumn(cx0, cx1, cy0, cy1))
    {
        right = cx1 - 6.f;
    }
    return right;
}

// At vr_menu_continue_scale (menulayout4, his item 4: ~80%, the full size touched Load Autosave's row below).
float continueCardScale()
{
    return CLAMP(0.5f, vr_menu_continue_scale.value, 1.f);
}
} // namespace

// mainmenucaret (his "Yes, fix both" 2026-12-05: the title cut short where the main menu scrolls): where the card from
// x would end with both lines whole (*full) and how far right it may go (*edge), before it is drawn, so that the main
// menu places its rows and scrollbar for it. 0: the VR menu style is off (the menu's own two lines instead).
extern "C" int VR_MenuContinueCardFit(float x, const char* title, const char* detail, float* full, float* edge)
{
    if (!styled())
    {
        return 0;
    }
    const float s = continueCardScale();
    const int   n = q_max(static_cast<int>(ZA_STRLEN(title)), static_cast<int>(ZA_STRLEN(detail)));
    *full         = x + 3.f * s + 2.f * 5.f * s + 8.f * s * static_cast<float>(n);
    *edge         = continueCardEdge();
    return 1;
}

extern "C" float VR_MenuDrawContinueCard(float x, float yc, const char* title, const char* detail, float limit)
{
    if (!styled())
    {
        return -1e9f;
    }
    // (mainmenusect: short of the main menu's scrollbar, when it scrolls)
    const float right = za::fmin(continueCardEdge(), limit);
    const float s     = continueCardScale();
    const float size = 8.f * s, pad = 5.f * s, step = 10.f * s, accent = 3.f * s;
    const int   room = static_cast<int>((right - x - 2.f * pad - accent) / size);
    if (room < 8)
    {
        return -1e9f;
    }
    char lines[2][96];
    q_strlcpy(lines[0], title, sizeof(lines[0]));
    q_strlcpy(lines[1], detail, sizeof(lines[1]));
    int widest = 0;
    for (auto& line : lines)
    {
        if (static_cast<int>(ZA_STRLEN(line)) > room)
        {
            line[room] = '\0';
        }
        widest = q_max(widest, static_cast<int>(ZA_STRLEN(line)));
    }
    const Painter p;
    const float   x1   = x + accent + 2.f * pad + size * static_cast<float>(widest);
    const float   half = pad + (step + size) * 0.5f;
    continueCard       = {host_framecount, x, x1, yc - half / p.k, yc + half / p.k};
    p.rounded(x, x1, yc, half, 3.f * s, glm::vec4{glm::vec3{colors::boxBorder}, 0.8f});
    p.rounded(x + 1.f, x1 - 1.f, yc, half - 1.f, 2.f * s, colors::boxFill);
    p.rect(x + 1.f, x + accent, yc, half - 3.f * s, colors::highlightEdge);
    for (int i = 0; i < 2; i++)
    {
        const float ym = yc + (static_cast<float>(i) - 0.5f) * step / p.k;
        float       cx = x + accent + pad;
        for (const char* c = lines[i]; *c; c++, cx += size)
        {
            Draw_CharacterEx(cx, ym - size * 0.5f, size, size, i == 0 ? *c : (*c | 128));
        }
    }
    return x1;
}

// Menu Look: the big-letter menus' selected row (main menu, Single Player, Multiplayer, Skill):
// a soft bar behind it, x0..x1 round yc (menu y), `half` true pixels each way, fading out at its edges (a glow).
extern "C" void VR_MenuDrawBigHighlight(float x0, float x1, float yc, float half)
{
    if (VR_MenuSideFocus() || !styled())
    {
        return;
    }
    // vr_menu_big_hl_alpha: the bar's opacity at its middle, the bar and its three glow rings together (his note
    // 2026-11-13: too opaque; 0.14, the small rows' bar's, colors::highlight; the first look was about 0.31).
    const float     a = CLAMP(0.02f, vr_menu_big_hl_alpha.value, 0.5f);
    const Painter   p;
    const glm::vec4 glow{1.f, 0.62f, 0.25f, a * 0.16f};
    for (int ring = 3; ring >= 1; ring--)
    {
        const float grow = 2.f * static_cast<float>(ring);
        p.rounded(x0 - grow, x1 + grow, yc, half + grow, 4.f + grow, glow);
    }
    p.rounded(x0, x1, yc, half, 4.f, glm::vec4{glm::vec3{colors::highlight}, a * 0.6f});
    p.rect(x0, x0 + 2.f, yc, half - 2.f, colors::highlightEdge);
}

void qvr::menuui::paintFlash(float x0, float x1, float yc, float half, float alpha)
{
    // Warm glow rings round a bar (the big menus' highlight's shape), in both menu styles; alpha its strength.
    const Painter   p;
    const glm::vec4 glow{1.f, 0.62f, 0.25f, alpha * 0.22f};
    for (int ring = 3; ring >= 1; ring--)
    {
        const float grow = 2.f * static_cast<float>(ring);
        p.rounded(x0 - grow, x1 + grow, yc, half + grow, 4.f + grow, glow);
    }
    p.rounded(x0, x1, yc, half, 4.f, glm::vec4{1.f, 0.7f, 0.35f, alpha * 0.45f});
}


// Menu Look: the gap between the main menu's groups over Quake's (vr_menu_main_gap).
extern "C" float VR_MenuMainGap(void)
{
    return CLAMP(0.f, vr_menu_main_gap.value, 3.f);
}

void qvr::menuui::drawListHighlight(float x0, float x1, int y)
{
    const Painter p;
    const float   yc = y + 4.f;
    p.rounded(x0, x1, yc, 4.5f, 2.f, colors::listHover);
    p.rect(x0, x0 + 1.5f, yc, 3.5f, colors::highlightEdge);
}

// The menus that lay out from the canvas's bounds (Ironwail's lists: levels, mods, options, key bindings). In the
// headset (the VR menu style): no wider than leaves the corner's column where it stands on the other menus, left of
// them (columnRight, columnGap), and from the top, beside it (below the buttons only where a narrow panel puts them
// over the lists; below the status box where a list reaches under it).
extern "C" int VR_MenuContentRight(void)
{
    if (float cx0, cx1, cy0, cy1; menuui::contentColumn(cx0, cx1, cy0, cy1))
    {
        return static_cast<int>(cx1) - columnInset;
    }
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float left, top, right, bottom;
    Draw_GetTransformBounds(&t, &left, &top, &right, &bottom);
    return static_cast<int>(right) - 4;
}

extern "C" void VR_MenuBounds(int* left, int* top, int* width, int* height)
{
    // Within the content column (menulayout3, his item 20: the Play Custom Map list's width its ballpark), a little
    // inside its edges, centred as before.
    if (float cx0, cx1, cy0, cy1; menuui::contentColumn(cx0, cx1, cy0, cy1))
    {
        const int lo = static_cast<int>(za::ceil(cx0)) + columnInset;
        const int hi = static_cast<int>(cx1) - columnInset;
        if (*left < lo || *left + *width > hi)
        {
            const int centre = *left + *width / 2;
            *width           = q_max(320, 2 * q_min(centre - lo, hi - centre)) & ~15;
            *left            = centre - *width / 2;
        }
    }
    // (The lists centred: their right edge as far right of x 160 as their left is left of it.) Under the breadcrumb trail.
    const float bottom = za::fmax(za::fmax(menuui::toolbarBeside() ? -1e9f : menuui::toolbarBottom(),
                                           menuui::active() ? menuui::statusBottom(320.f - menu::contentLeft()) : -1e9f),
                                  menuui::breadcrumbBottom());
    const int below = static_cast<int>(za::ceil(bottom)) + 4;
    if (bottom < -1e8f || below <= *top)
    {
        return;
    }
    const int end = *top + *height;
    *top          = below;
    *height       = q_max(end - below, 0) & ~7;
}

// The content column (menuui::contentColumn): a very subtle fill and a thin line down each side (vr_menu_column_fill,
// _border), under the page, the panel's whole height (menulayout4, his item 13: a vertical slice, no top or bottom line).
extern "C" void VR_MenuDrawColumn()
{
    float x0, x1, y0, y1;
    if (glcanvas.type != CANVAS_MENU || !menuui::contentColumn(x0, x1, y0, y1))
    {
        return;
    }
    const Painter p;
    const float   yc = (y0 + y1) * 0.5f, half = (y1 - y0) * 0.5f * p.k;
    const float   fill   = CLAMP(0.f, vr_menu_column_fill.value, 1.f);
    const float   border = CLAMP(0.f, vr_menu_column_border.value, 1.f);
    if (fill > 0.f)
    {
        p.rect(x0, x1, yc, half, glm::vec4{glm::vec3{colors::boxFill}, colors::boxFill.a * fill});
    }
    if (border > 0.f)
    {
        const glm::vec4 c{glm::vec3{colors::boxBorder}, border};
        p.rect(x0, x0 + 1.f, yc, half, c);
        p.rect(x1 - 1.f, x1, yc, half, c);
    }
}

namespace
{

// A button's icon, `x` its left, `yc` its middle: Back to game's arrow, Search's magnifying glass, the console's
// prompt, Options' cog, Advanced Settings's sliders, the levels' flag, the Map Library's map, Relighting's sun, the
// checklist's lines.
void drawToolIcon(const Painter& p, int tool, float x, float yc, const glm::vec4& ink)
{
    const float w = ToolbarLayout::icon;
    switch (tool)
    {
        case ToolBack:
            if (menu::currentInstance() > 0)
            {
                // Close Panel (a menu panel after the first): a cross.
                for (int i = 0; i < 7; i++)
                {
                    const float t = static_cast<float>(i) * 1.2f - 3.6f;
                    p.disc(x + 4.5f + t, yc + t / p.k, 0.9f, ink);
                    p.disc(x + 4.5f + t, yc - t / p.k, 0.9f, ink);
                }
                break;
            }
            p.arrowHead(x, 5.f, yc, 4.5f, ink);
            p.rect(x + 4.f, x + w, yc, 1.25f, ink);
            break;
        case ToolNewPanel:
            // Another panel: a sheet, a plus beside it.
            p.band(x, x + 5.f, yc, -4.5f, 4.5f, ink);
            p.band(x + 1.f, x + 4.f, yc, -3.5f, 3.5f, colors::boxFill);
            p.rect(x + 5.5f, x + w, yc, 0.7f, ink);
            p.band(x + 6.65f, x + 7.85f, yc, -1.75f, 1.75f, ink);
            break;
        case ToolQuicksave:
        case ToolQuickload:
            // A tray with a down arrow to save, an up arrow to load.
            p.band(x, x + 1.3f, yc, 1.5f, 4.5f, ink);
            p.band(x + w - 1.3f, x + w, yc, 1.5f, 4.5f, ink);
            p.rect(x, x + w, yc + 4.f / p.k, 0.6f, ink);
            p.band(x + 3.9f, x + 5.1f, yc, -4.5f, 0.f, ink);
            for (int i = 0; i < 3; i++)
            {
                const float t = static_cast<float>(i);
                const float y = tool == ToolQuicksave ? -1.f + t : -2.5f - t;
                p.rect(x + 2.f + t, x + 7.f - t, yc + y / p.k, 0.6f, ink);
            }
            break;
        case ToolSearch:
            // A magnifying glass: a ring, its handle down to the right.
            p.disc(x + 3.5f, yc - 1.f / p.k, 3.5f, ink);
            p.disc(x + 3.5f, yc - 1.f / p.k, 2.f, colors::boxFill);
            for (int i = 0; i < 4; i++)
            {
                const float t = static_cast<float>(i);
                p.rect(x + 5.5f + t, x + 7.f + t, yc + (2.f + t) / p.k, 0.9f, ink);
            }
            break;
        case ToolFavorites:
        {
            constexpr int star[] = {8, 8, 127, 62, 28, 54, 34};
            for (int r = 0; r < 7; ++r)
                for (int j = 0; j < 7; ++j)
                    if (star[r] & (1 << j))
                        p.rect(x + j + 1.f, x + j + 2.f, yc + (r - 3.f) / p.k, .55f, ink);
            break;
        }
        case ToolConsole:
            // A prompt: ">" and "_".
            p.arrowHeadRight(x + 4.f, 4.f, yc - 1.f / p.k, 3.f, ink);
            p.rect(x + 5.f, x + w, yc + 3.f / p.k, 0.8f, ink);
            break;
        case ToolSettings:
        {
            // Options (his words 2026-11-30): a cog: its wheel, eight teeth round it, a hole in its middle.
            constexpr float d = 3.6f, e = 2.55f; // (the teeth's middles from the wheel's: straight, and diagonal)
            constexpr float tx[8]{d, e, 0.f, -e, -d, -e, 0.f, e}, ty[8]{0.f, e, d, e, 0.f, -e, -d, -e};
            for (int i = 0; i < 8; i++)
            {
                p.disc(x + 4.5f + tx[i], yc + ty[i] / p.k, 1.1f, ink);
            }
            p.disc(x + 4.5f, yc, 3.3f, ink);
            p.disc(x + 4.5f, yc, 1.4f, colors::boxFill);
            break;
        }
        case ToolRelighting:
            // A sun: a disc, its rays round it.
            p.disc(x + 4.5f, yc, 2.f, ink);
            p.rect(x, x + 1.4f, yc, 0.6f, ink);
            p.rect(x + w - 1.4f, x + w, yc, 0.6f, ink);
            p.band(x + 3.9f, x + 5.1f, yc, -4.8f, -3.3f, ink);
            p.band(x + 3.9f, x + 5.1f, yc, 3.3f, 4.8f, ink);
            for (int i = 0; i < 4; i++)
            {
                const float dx = i & 1 ? 3.2f : -3.2f, dy = i & 2 ? 3.2f : -3.2f;
                p.disc(x + 4.5f + dx, yc + dy / p.k, 0.75f, ink);
            }
            break;
        case ToolAdvanced:
            // Three sliders, their knobs set apart.
            for (int i = 0; i < 3; i++)
            {
                const float y    = yc + (i - 1) * 3.5f / p.k;
                const float knob = x + (i == 0 ? 2.5f : i == 1 ? 6.5f : 4.f);
                p.rect(x, x + w, y, 0.6f, ink);
                p.rect(knob - 1.f, knob + 1.f, y, 1.5f, ink);
            }
            break;
        case ToolLevels:
            // A flag on its pole.
            p.band(x + 1.f, x + 2.4f, yc, -4.5f, 4.5f, ink);
            p.arrowHeadRight(x + w, w - 2.4f, yc - 2.f / p.k, 2.6f, ink);
            break;
        case ToolMaps:
            // A map: a sheet with a fold down its middle, a place marked on it.
            p.rect(x, x + w, yc - 4.f / p.k, 0.7f, ink);
            p.rect(x, x + w, yc + 4.f / p.k, 0.7f, ink);
            p.band(x, x + 1.2f, yc, -4.7f, 4.7f, ink);
            p.band(x + w - 1.2f, x + w, yc, -4.7f, 4.7f, ink);
            p.band(x + 4.4f, x + 5.6f, yc, -4.7f, 4.7f, ink);
            p.disc(x + 2.6f, yc - 1.2f / p.k, 1.3f, ink);
            break;
        case ToolObs:
            // OBS's mark: a ring, three discs inside it round its middle.
            p.disc(x + 4.5f, yc, 4.5f, ink);
            p.disc(x + 4.5f, yc, 3.6f, colors::boxFill);
            {
                // (1.9 from the middle: straight up, then a third of a turn apart)
                constexpr float dx[3]{0.f, -1.645f, 1.645f}, dy[3]{-1.9f, 0.95f, 0.95f};
                for (int i = 0; i < 3; i++)
                {
                    p.disc(x + 4.5f + dx[i], yc + dy[i] / p.k, 1.2f, ink);
                }
            }
            break;
        case ToolRecording:
            // A film camera: its body and its lens's hood opening to the right.
            p.rounded(x, x + 6.f, yc, 2.8f, 1.f, ink);
            p.arrowHead(x + 5.f, w - 5.f, yc, 3.2f, ink);
            break;
        case ToolToolgun:
            // A pistol: a barrel, a grip down from it.
            p.band(x, x + w, yc, -3.f, 0.f, ink);
            p.band(x + 1.f, x + 4.f, yc, 0.f, 4.5f, ink);
            p.band(x + w - 1.2f, x + w, yc, -4.f, -3.f, ink);
            break;
        case ToolSaveDefaults:
            // Two sliders over a tray (settings kept).
            p.band(x, x + 1.3f, yc, 1.5f, 4.5f, ink);
            p.band(x + w - 1.3f, x + w, yc, 1.5f, 4.5f, ink);
            p.rect(x, x + w, yc + 4.f / p.k, 0.6f, ink);
            for (int i = 0; i < 2; i++)
            {
                const float y    = yc + (-3.5f + i * 3.f) / p.k;
                const float knob = x + (i == 0 ? 3.f : 6.f);
                p.rect(x + 1.f, x + w - 1.f, y, 0.6f, ink);
                p.rect(knob - 1.f, knob + 1.f, y, 1.3f, ink);
            }
            break;
        case ToolChecklist:
            // Three lines, each after a box.
            for (int i = 0; i < 3; i++)
            {
                const float y = yc + (i - 1) * 3.5f / p.k;
                p.rect(x, x + 2.f, y, 1.f, ink);
                p.rect(x + 3.5f, x + w, y, 0.6f, ink);
            }
            break;
        default:
            break;
    }
}

} // namespace

// The status box (vr_menu_status), over every menu, in VR and on a flat screen: in the canvas's top right corner, its
// lines (qvr::statusLines) in small letters on a box like the corner's buttons.
extern "C" void VR_MenuDrawStatus()
{
    // The desktop window without the focus: a warning first (white on red), with the box's lines or alone. In VR only
    // when the window is slowed (the controllers need no focus, and a recording of the window shows this box).
    const bool slowed    = headsetUp() && (mirrorcap::capHz() > 0.0 || vr_window_unfocused_rate.value == 2.f);
    const bool unfocused = windowUnfocused() && (slowed || !headsetUp());
    // Quake VR's game data not found at start (a broken install: vr_gamedir.cpp), the same warning in every menu.
    const char* missingIn = VR_GameDataMissingFolder();
    if ((!vr_menu_status.value && !unfocused && !missingIn) || M_WaitingForKeyBinding())
    {
        statusBox.lines = M_WaitingForKeyBinding() ? statusBox.lines : 0;
        return;
    }
    GL_SetCanvas(CANVAS_MENU);
    auto& lines = scratch.status;
    auto& own   = scratch.statusOwn;
    lines.clear();
    if (unfocused)
    {
        lines.pushBack(za::String{"! Game window not focused:"});
        lines.pushBack(za::String{slowed ? "! its frame rate is reduced;" : "! input/performance may suffer;"});
        lines.pushBack(za::String{"! click the game's desktop window"});
    }
    if (missingIn)
    {
        // (the folder cut from its start to fit the box: its end names it)
        const za::SizeT len = ZA_STRLEN(missingIn);
        lines.pushBack(za::String{"! Quake VR's game data wasn't found"});
        lines.pushBack(
            za::String{va("! looked for quakevr in %s%s", len > 34 ? "..." : "", missingIn + (len > 34 ? len - 34 : 0))});
        lines.pushBack(za::String{"! reinstall with QuakeVR-Setup"});
        lines.pushBack(za::String{"! or start from its shortcut"});
    }
    const za::SizeT ownFirst = lines.size(); // (the mode's line)
    if (vr_menu_status.value && !menu::barePage())
    {
        statusLines(own);
        for (const za::String& line : own)
        {
            lines.pushBack(line);
        }
    }
    if (lines.empty())
    {
        statusBox.lines = 0;
        return;
    }
    const Painter       p;
    const ToolbarLayout l     = toolbarLayout();
    float               right = 0.f;
    {
        drawtransform_t t;
        Draw_GetCanvasTransform(CANVAS_MENU, &t);
        float left, top, bottom;
        Draw_GetTransformBounds(&t, &left, &top, &right, &bottom);
    }
    const StatusMetrics m    = statusMetrics();
    const float         size = m.size, step = m.step, pad = m.pad;
    // menulayout3 (his item 26): the rows beside the content column, a line too long for them wrapped at a space (its
    // rest indented; a warning's with its '!'), an empty line a gap between groups (none at the ends, none twice).
    const int room = statusRoom(m);
    auto&     rows = scratch.statusRows;
    rows.clear();
    za::SizeT ownRow = static_cast<za::SizeT>(-1);
    for (za::SizeT i = 0; i < lines.size(); i++)
    {
        const char* text = lines[i].cStr();
        if (!*text)
        {
            if (!rows.empty() && rows.back().size() > 0)
            {
                rows.pushBack(za::String{});
            }
            continue;
        }
        if (i == ownFirst)
        {
            ownRow = rows.size();
        }
        const bool    warning = text[0] == '!';
        constexpr int indent  = 2; // ("! " or two spaces before a wrapped line's rest)
        bool          first   = true;
        while (*text)
        {
            const int avail = first ? room : room - indent;
            int       len   = static_cast<int>(ZA_STRLEN(text));
            if (len > avail)
            {
                int cut = avail;
                while (cut > avail / 2 && text[cut] != ' ')
                {
                    cut--;
                }
                len = text[cut] == ' ' ? cut : avail;
            }
            rows.pushBack(za::String{va("%s%.*s", first ? "" : warning ? "! " : "  ", len, text)});
            text += len;
            while (*text == ' ')
            {
                text++;
            }
            first = false;
        }
    }
    while (!rows.empty() && rows.back().size() == 0)
    {
        rows.popBack();
    }
    za::SizeT widest = 0;
    int       gaps   = 0;
    for (const za::String& row : rows)
    {
        widest = row.size() > widest ? row.size() : widest;
        gaps += row.size() == 0 ? 1 : 0;
    }
    statusBox.lines    = static_cast<int>(rows.size()) - gaps;
    statusBox.gaps     = gaps;
    statusBox.widest   = static_cast<int>(widest);
    statusBox.room     = room;
    const float width  = m.width(statusBox.widest);
    const float x1     = right - ToolbarLayout::corner;
    const float x0     = x1 - width;
    const float height = m.height(statusBox);
    const float y0     = l.top + ToolbarLayout::corner / l.k;
    const float yc     = y0 + height * 0.5f / p.k;
    p.rounded(x0, x1, yc, height * 0.5f, 3.f, colors::boxBorder);
    p.rounded(x0 + 1.f, x1 - 1.f, yc, height * 0.5f - 1.f, 2.f, colors::boxFill);
    float down = pad; // (true pixels from the box's top to the next row's top)
    for (za::SizeT i = 0; i < rows.size(); i++)
    {
        if (rows[i].size() == 0)
        {
            // The gap: a faint rule across its middle.
            const float ry = y0 + (down - step + size + m.gap() * 0.5f + (step - size) * 0.5f) / p.k;
            p.rect(x0 + pad, x1 - pad, ry, 0.35f, glm::vec4{glm::vec3{colors::boxBorder}, 0.45f});
            down += m.gap();
            continue;
        }
        // A row's middle (menu y), where its characters are centred at their own size.
        const float ym = y0 + (down + size * 0.5f) / p.k;
        down += step;
        float x = x0 + pad;
        // A warning (the eyes too large: statusLines), from its '!': white on a red band (a hue alone is lost under
        // the menus' tint).
        const bool warning = rows[i].cStr()[0] == '!';
        if (warning)
        {
            p.rounded(x0 + 2.f, x1 - 2.f, ym, step * 0.5f, 1.5f, colors::recording);
        }
        for (const char* c = rows[i].cStr(); *c; c++, x += size)
        {
            // The first line (the mode) white, the rest in the menus' tan.
            Draw_CharacterEx(x, ym - size * 0.5f, size, size, i == ownRow || warning ? *c : (*c | 128));
        }
    }
}

// The corner's buttons (over every menu, not while a key is being bound): their labels where they fit
// left of the menu (toolbarLayout), else only their icons. In the headset and on a flat screen (VR off), where the
// desktop mouse lights them up.
static void drawAudio(const Painter& p, const ToolbarLayout& l)
{
    Toolbar& t = tb();
    if (!Key_Seat()->down[K_MOUSE1] || m_state == m_confirm || l.audioStep < 12.f || VR_MenuPreview())
        t.audioDrag = -1;
    if (l.audioStep < 12.f || VR_MenuPreview())
        return;
    if (t.audioDrag >= 0 && menuui::pointerOn(false))
        l.adjustAudio(t.audioDrag, m_mousey);
    const int hover = t.audioDrag >= 0 ? t.audioDrag : menuui::pointerOn(true) ? l.audioAt(m_mousex, m_mousey) : -1;
    for (int i = 0; i < 2; ++i)
    {
        const float x = l.audioX(i), top = l.audioTop(), end = l.audioEnd();
        const float thumb = end - CLAMP(0.f, Cvar_VariableValue(audioVars[i]), 1.f) * (end - top);
        const float y     = end + 14.f / p.k;
        const auto  ink   = hover == i ? colors::thumb : colors::fill;
        p.rounded(x - l.audioStep * .44f,
                  x + l.audioStep * .44f,
                  (top + y) * .5f,
                  (y - top) * p.k * .5f + 7.f,
                  3.f,
                  hover == i ? colors::buttonHover : colors::boxFill);
        p.rect(x - 1.5f, x + 1.5f, (top + end) * .5f, (end - top) * .5f * p.k, colors::track);
        p.rect(x - 1.5f, x + 1.5f, (thumb + end) * .5f, (end - thumb) * .5f * p.k, ink);
        p.disc(x, thumb, 4.7f, colors::thumb);
        p.disc(x, thumb, 3.4f, colors::fill);
        if (i == 0)
        {
            p.rect(x - 5, x - 2, y, 1.8f, ink);
            p.rect(x - 2, x - 1, y, 3.f, ink);
            p.rect(x - 1, x + 1, y, 4.5f, ink);
            p.rect(x + 2, x + 3, y, 1.6f, ink);
            p.rect(x + 4, x + 5, y, 3.f, ink);
        }
        else
        {
            p.band(x - 3, x + 4, y, -5, -3, ink);
            for (float dx : {-3.f, 3.f})
            {
                p.band(x + dx, x + dx + 1.5f, y, -4, 3, ink);
                p.disc(x + dx - 1.f, y + 3.f / p.k, 2.f, ink);
            }
        }
    }
}

extern "C" void VR_MenuDrawOverlay()
{
    warmSaveDefaults(); // (Save Default armed: the pages its second press walks)
    tb().menu = m_none;
    if (!menuui::inHeadset() && key_dest == key_menu)
    {
        // (Whether or not the buttons are shown: the version box's link lights up under the mouse too.)
        const glm::vec2 mouse{m_mousex, m_mousey};
        FlatMouse&      fm = flatMouse;
        fm.moved = fm.frame >= host_framecount - 1 && (fm.moved || mouse != fm.seen); // (afresh when the menu opens)
        fm.seen  = mouse;
        fm.frame = host_framecount;
    }
    if (!menuui::toolbarShown() || glcanvas.type != CANVAS_MENU || M_WaitingForKeyBinding())
    {
        return;
    }

    const Painter p;
    drawCrumbs(p); // (the breadcrumb trail, over the content column's top: menulayout3)
    const ToolbarLayout l = toolbarLayout();
    BannerLayout        previewTop{}; // (the corner's top row: the preview's place with no reminder)
    if (!menuui::inHeadset())
    {
        const FlatMouse& fm = flatMouse;
        tb().hovered = tb().zoomHovered = -1;
        for (int t = 0; fm.moved && ui_mouse.value && t < toolsShown(); t++)
        {
            if (!toolHidden(t) && l.hit(t, m_mousex, m_mousey))
            {
                tb().hovered = t;
            }
        }
        for (int z = 0; fm.moved && ui_mouse.value && z < zoomButtons; z++)
        {
            if (l.zoomHit(z, m_mousex, m_mousey))
            {
                tb().zoomHovered = z;
                tb().hovered     = -1; // (the row's last icon's click reaches to them: they come first, as in toolAt)
            }
        }
    }
    drawAudio(p, l);
    if (!VR_MenuPreview())
    {
        checklist::refresh(); // (the file looked at once a second)
        char      checklistLabel[16];
        const int open = checklist::openCount();
        if (open > 0)
        {
            q_snprintf(checklistLabel, sizeof(checklistLabel), "Checklist %d", q_min(open, 99));
        }
        else
        {
            q_strlcpy(checklistLabel, "Checklist", sizeof(checklistLabel));
        }
        for (int t = 0; t < toolsShown(); t++)
        {
            if (toolHidden(t))
            {
                continue;
            }
            const bool  enabled  = !toolUnavailable(t);
            const bool  selected = tb().hovered == t || (menuui::toolbarFocused() && tb().focused == t);
            const bool  hot      = enabled && selected;
            const float yc       = l.yc(t);
            const float x0 = l.bx0(t), x1 = l.bx1(t);
            p.rounded(x0, x1, yc, l.bh(), 3.f, selected ? colors::highlightEdge : colors::boxBorder);
            p.rounded(x0 + 1.f, x1 - 1.f, yc, l.bh() - 1.f, 2.f, hot ? colors::buttonHover : colors::boxFill);

            const glm::vec4 ink = (hot ? colors::thumb : colors::fill) * (enabled ? 1.f : 0.4f);
            const float     ix  = x0 + ToolbarLayout::pad;
            drawToolIcon(p, t, ix, yc, ink);

            if (t == ToolObs)
            {
                // OBS: its state after "OBS:" white (the label tan), its light at the button's right end (over the
                // icon's corner without labels).
                const qvr::obs::Banner o = qvr::obs::banner();
                if (l.labels)
                {
                    float       x     = ix + ToolbarLayout::icon + ToolbarLayout::labelGap;
                    const char* state = ZA_STRCHR(o.text, ':');
                    for (const char* c = o.text; *c; c++, x += 8.f)
                    {
                        Draw_CharacterEx(x, yc - 4.f, 8.f, 8.f, hot || (state && c > state) ? *c : (*c | 128));
                    }
                }
                const float lx = l.labels ? x1 - ToolbarLayout::pad - obsLightRadius : ix + ToolbarLayout::icon;
                const float ly = l.labels ? yc : yc - 3.f / p.k;
                p.disc(lx, ly, obsLightRadius + 0.75f, colors::boxFill);
                p.disc(lx, ly, obsLightRadius, obsLight(o));
                continue;
            }
            if (l.labels)
            {
                float x = ix + ToolbarLayout::icon + ToolbarLayout::labelGap;
                GL_PushCanvasColor(1.f, 1.f, 1.f, enabled ? 1.f : 0.4f);
                const char* label = t == ToolChecklist ? checklistLabel : toolLabel(t);
                for (const char* c = label; *c; ++c, x += 8.f)
                    Draw_CharacterEx(x, yc - 4.f, 8.f, 8.f, hot && t != ToolSearch && t != ToolFavorites ? *c : (*c | 128));
                const char* suffix = t == ToolFavorites                        ? va("%d", menu::favoriteCount())
                                     : t == ToolSearch && !menuui::inHeadset() ? "Ctrl+F"
                                                                               : "";
                x += 8.f;
                for (const char* c = suffix; *c; ++c, x += 8.f)
                    Draw_CharacterEx(x, yc - 4.f, 8.f, 8.f, *c);
                GL_PopCanvasColor();
            }
        }
    }
    // The zoom buttons at the list's end: "-" and "+", small squares (the menu panel zoomed out and in: zoomMenu), and
    // RESET (back to the shipped size, and the flat panel's place).
    for (int z = 0; z < zoomButtons; z++)
    {
        if (VR_MenuPreview() && z != eyeButton)
            continue;
        const bool  hot = tb().zoomHovered == z;
        const float x0 = l.zoomX0(z), x1 = x0 + l.zoomWidth(z), yc = l.zoomYc();
        p.rounded(x0, x1, yc, l.bh(), 3.f, hot ? colors::highlightEdge : colors::boxBorder);
        p.rounded(x0 + 1.f,
                  x1 - 1.f,
                  yc,
                  l.bh() - 1.f,
                  2.f,
                  hot                ? colors::buttonHover
                  : VR_MenuPreview() ? glm::vec4{.055f, .025f, .02f, 1.f}
                                     : colors::boxFill);
        const glm::vec4 ink = hot ? colors::thumb : colors::fill;
        if (z == eyeButton)
        {
            const float cx = (x0 + x1) * .5f;
            for (int i = -7; i <= 7; ++i)
                p.rect(cx + i - .5f, cx + i + .5f, yc, 5.f - 0.085f * i * i, ink);
            p.disc(cx, yc, 3.8f, colors::track);
            p.disc(cx, yc, VR_MenuPreview() ? 2.6f : 1.6f, ink);
            continue;
        }
        if (z == 2 || z == newsButton)
        {
            const char* label = z == 2 ? "RESET" : "Update Highlights";
            const float size  = z == 2 ? 8.f : 4.8f;
            float       x     = x0 + (x1 - x0 - size * static_cast<float>(ZA_STRLEN(label))) * .5f;
            for (; *label; ++label, x += size)
                Draw_CharacterEx(x, yc - size * .5f, size, size, hot ? *label : (*label | 128));
            continue;
        }
        const float cx = (x0 + x1) * 0.5f, arm = l.bh() * 0.5f, bar = za::fmax(0.75f, l.bh() * 0.1f);
        p.rect(cx - arm, cx + arm, yc, bar, ink);
        if (z == 1)
        {
            p.rect(cx - bar, cx + bar, yc, arm, ink);
        }
    }

    tb().menu       = m_state;
    tb().drawnFrame = host_framecount;

    if (!VR_MenuPreview())
    {
        // The spectator camera's switch (the headset's menus: the window's view is the headset's mirror), bottom left.
        // (The flat screen's VR layout: the row above it a row lower; no switch, no preview.)
        if (menuui::active())
        {
            BannerLayout top{};
            if (menuui::inHeadset())
            {
                const BannerLayout b   = bannerLayout(l);
                const bool         hot = tb().bannerHovered;
                const bool         on  = spectatorOn();
                p.rounded(b.x0, b.x1, b.yc, ToolbarLayout::half, 3.f, hot ? colors::highlightEdge : colors::boxBorder);
                p.rounded(b.x0 + 1.f, b.x1 - 1.f, b.yc, ToolbarLayout::half - 1.f, 2.f, hot ? colors::buttonHover : colors::boxFill);
                p.disc(b.x0 + bannerLightX,
                       b.yc,
                       2.5f,
                       on ? colors::recording : colors::boxBorder); // as a camera's recording light
                float       x     = b.x0 + bannerTextX;
                const char* state = ZA_STRCHR(b.text, ':');
                for (const char* c = b.text; *c; c++, x += 8.f)
                {
                    // The label in the menus' tan, On or Off white (all white under the laser).
                    Draw_CharacterEx(x, b.yc - 4.f, 8.f, 8.f, hot || (state && c > state) ? *c : (*c | 128));
                }
                top = b;
            }
            else
            {
                // The flat screen's: lit under the desktop mouse (the headset's laser lights them: pointTo).
                // (Not under the bindings panel's Setup Bindings, should they ever meet: panelfix.)
                const bool on         = menuui::pointerOn(true) && !bindPanelButtonAt(m_mousex, m_mousey);
                tb().renderdocHovered = on && renderdocAt(m_mousex, m_mousey);
            }

            // The RenderDoc button above it (Developer, RenderDoc attached): a capture of the next frame. The spectator
            // camera's preview goes above them all.
            if (renderdocShown())
            {
                const BannerLayout db    = renderdocBannerLayout(l);
                const bool         dbHot = tb().renderdocHovered;
                p.rounded(db.x0, db.x1, db.yc, ToolbarLayout::half, 3.f, dbHot ? colors::highlightEdge : colors::boxBorder);
                p.rounded(db.x0 + 1.f,
                          db.x1 - 1.f,
                          db.yc,
                          ToolbarLayout::half - 1.f,
                          2.f,
                          dbHot ? colors::buttonHover : colors::boxFill);
                p.disc(db.x0 + bannerLightX, db.yc, 2.5f, dbHot ? colors::thumb : colors::fill);
                float dx = db.x0 + renderdocTextX;
                for (const char* c = db.text; *c; c++, dx += 8.f)
                {
                    Draw_CharacterEx(dx, db.yc - 4.f, 8.f, 8.f, dbHot ? *c : (*c | 128));
                }
                top.yc = db.yc;
            }
            previewTop = top;
        }

        drawBindPanel(p, l);
        updatepanel::draw(); // (the main menu's Update highlights)
        // The spectator camera's preview and its quick buttons: beside the reminder just drawn (on the first panel only).
        if (menuui::active() && menuui::inHeadset() && menu::currentInstance() == 0)
        {
            placePreview(p, l, previewTop);
        }
    }
    // On the runtime's panel (no world to draw the laser in), where the laser points: a dot in its hue.
    if (const Hit& hit = hits[pointingHand]; hit.valid && hit.onRuntimePanel)
    {
        p.disc(m_mousex, m_mousey, 3.f, hue::color(vr_menu_laser_hue, 0.3f, 1.f, 1.f));
        p.disc(m_mousex, m_mousey, 1.4f, {1.f, 1.f, 1.f, 1.f});
    }
}

// The corner's buttons take the laser's clicks on them, and the sticks' keys while they have the
// selection: up and down move it (off the column's ends back to the menu: on a VR page, round to its
// other end), A or Enter presses, B gives it back; a click of either stick takes it (or gives it back).
extern "C" int VR_MenuKey(int key, int repeat)
{
    if (!vrActive() && (key == 'f' || key == 'F') && Key_Seat()->down[K_CTRL] && !M_WaitingForKeyBinding())
    {
        if (!repeat)
        {
            tb().focused = -1;
            updatepanel::unfocus();
            menu::openSearch();
        }
        return 1;
    }
    if (!menuui::inHeadset() && (key == K_UPARROW || key == K_DOWNARROW || key == K_LEFTARROW || key == K_RIGHTARROW))
    {
        flatMouse.moved = false;
        flatMouse.seen  = {m_mousex, m_mousey};
    }
    if (key == K_MOUSE1 && !repeat && !M_WaitingForKeyBinding() && vkeyboard::mouseClick())
    {
        return 1; // (the flat floating keyboard's: a key, its minimize toggle, its bar dragged; kbmin)
    }
    // On a flat screen (VR off), Escape is Back to game
    // (always): the menu closes from whatever page and resumes, as the menu button does in a headset, and opens again
    // on that page. Not without a game (Quake's main menu then: the demos), nor while Escape is the
    // page's own (a drop-down open, a slider held) or a key binding waits.
    if (key == K_ESCAPE && !repeat && !vrActive() && !M_WaitingForKeyBinding() && key_dest == key_menu &&
        m_state != m_none && cls.state == ca_connected && !menu::escapeLocal())
    {
        tb().focused = -1;
        menuui::uiSound(menuui::UiSound::Move);
        menuui::backToGame(HAND_MAIN);
        return 1;
    }
    // The flat screen's VR layout: a press on a corner of its panel takes hold of it (it follows the mouse while held:
    // VR_MenuFlatMouse); the wheel while held resizes it round the mouse.
    if (FlatPanel& f = flatPanelState; menuui::flatPanel() && !M_WaitingForKeyBinding() && ui_mouse.value)
    {
        if (key == K_MOUSE1 && !repeat && zoomAt(m_mousex, m_mousey) < 0 && (f.corner = flatCornerAt(f.mouse)) >= 0)
        {
            f.dragging = true;
            f.grab     = f.mouse - flatCentre();
            showFlatCursor(true);
            return 1;
        }
        if (f.dragging && (key == K_MWHEELUP || key == K_MWHEELDOWN))
        {
            if (zoomFlatAround(f.mouse, key == K_MWHEELUP ? flatZoomStep : 1.f / flatZoomStep))
            {
                f.wheelZooms++;
            }
            f.grab = f.mouse - flatCentre();
            return 1;
        }
    }
    if (key == K_MOUSE1 && !repeat && !M_WaitingForKeyBinding() && !VR_MenuPreview() && menuui::versionLinkPress())
    {
        tb().focused = -1;
        haptics::pulse(pointingHand, 0.02f, 0.3f, 200.f);
        return 1;
    }
    if (!menuui::toolbarShown() || M_WaitingForKeyBinding())
    {
        tb().focused = -1;
        return 0;
    }
    if (key == K_MOUSE1 && !repeat && menuui::pointerOn(false))
    {
        tb().audioDrag            = -1;
        const ToolbarLayout l     = toolbarLayout();
        const int           audio = l.audioAt(m_mousex, m_mousey);
        if (audio >= 0)
        {
            tb().focused   = -1;
            tb().audioDrag = audio;
            l.adjustAudio(audio, m_mousey);
            return 1;
        }
        const int z = zoomAt(m_mousex, m_mousey);
        if (z == eyeButton || z == newsButton)
        {
            tb().focused = -1;
            updatepanel::unfocus();
            if (z == eyeButton)
            {
                tb().preview = !tb().preview;
                tb().hovered = tb().zoomHovered = -1;
                if (tb().preview && menu::currentInstance() == 0)
                    previewPlace.placed = -10;
            }
            else
            {
                if (m_state != m_main)
                    M_Menu_Main_f();
                updatepanel::reopen();
            }
            menuui::uiSound(menuui::UiSound::Adjust);
            return 1;
        }
    }
    // The main menu's Update highlights panel: a press on it, or its keys while it has the selection.
    if (!VR_MenuPreview() && key == K_MOUSE1 && !repeat && updatepanel::press())
    {
        tb().focused = -1;
        haptics::pulse(pointingHand, 0.02f, 0.3f, 200.f);
        return 1;
    }
    if (!VR_MenuPreview() && !menuui::toolbarFocused() && updatepanel::key(key, repeat != 0))
    {
        return 1;
    }

    // A breadcrumb: its page (menulayout3, his item 18).
    if (key == K_MOUSE1 && !repeat && menuui::pointerOn(false))
    {
        const CrumbLayout c = crumbLayout();
        if (const int i = crumbAt(c, m_mousex, m_mousey); i >= 0)
        {
            tb().focused = -1;
            haptics::pulse(pointingHand, 0.02f, 0.3f, 200.f);
            Con_Printf("menu crumb: %s\n", c.crumbs[i].label);
            menu::openCrumb(c.crumbs[i]);
            return 1;
        }
    }

    if (VR_MenuPreview())
        return key == K_MOUSE1 && VR_MenuMouseOnButtons(m_mousex, m_mousey);
    if (key == K_MOUSE1 && !repeat && bindPanelButtonAt(m_mousex, m_mousey))
    {
        tb().focused = -1;
        if (menuui::inHeadset())
        {
            haptics::pulse(pointingHand, 0.02f, 0.3f, 200.f);
            bindpanel::setupHeadsetBindings(); // (the VR controllers' binding screen: vrmenu3)
            return 1;
        }
        bindpanel::setupBindings(); // (the bindings panel's Setup Bindings: wheelui)
        return 1;
    }
    if (key == K_MOUSE1 && !repeat && renderdocAt(m_mousex, m_mousey))
    {
        tb().focused = -1;
        if (qvr::renderdoc::captureFromCvars())
        {
            haptics::pulse(pointingHand, 0.02f, 0.3f, 200.f);
        }
        return 1;
    }
    if (const int sb = specButtonAt(m_mousex, m_mousey); key == K_MOUSE1 && !repeat && sb >= 0)
    {
        tb().focused = -1;
        pressSpecButton(sb, pointingHand);
        return 1;
    }
    if (key == K_MOUSE1 && bannerAt(m_mousex, m_mousey))
    {
        tb().focused = -1;
        toggleSpectator(pointingHand);
        return 1;
    }
    if (const int z = zoomAt(m_mousex, m_mousey); key == K_MOUSE1 && !repeat && z >= 0 && menuui::pointerOn(false))
    {
        tb().focused = -1;
        pressZoom(z, pointingHand);
        return 1;
    }
    if (key == K_MOUSE1)
    {
        const int t = toolAt(m_mousex, m_mousey);
        if (t < 0)
        {
            tb().focused = -1;
            return VR_MenuMouseOnButtons(m_mousex, m_mousey);
        }
        menuui::useTool(t, pointingHand);
        return 1;
    }

    if (key == K_LTHUMB || key == K_RTHUMB)
    {
        if (repeat)
        {
            return 1;
        }
        if (menuui::toolbarFocused())
        {
            tb().focused = -1;
        }
        else
        {
            focusTool(ToolBack);
        }
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        return 1;
    }

    if (!menuui::toolbarFocused())
    {
        tb().focused = -1;
        return 0;
    }

    switch (key)
    {
        case K_UPARROW:
        case K_DOWNARROW:
        {
            const int dir  = key == K_DOWNARROW ? 1 : -1;
            int       next = tb().focused + dir;
            while (next >= 0 && next < toolsShown() && toolHidden(next)) // (over a button not shown: toolHidden)
            {
                next += dir;
            }
            if (next >= 0 && next < toolsShown())
            {
                tb().focused = next;
            }
            else if (repeat)
            {
                return 1; // a held stick stops at the column's end: a new push leaves it
            }
            else
            {
                tb().focused = -1;
                if (m_state == m_vr)
                {
                    menu::selectEnd(dir); // on round the page: its first setting below, its last above
                }
            }
            qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
            return 1;
        }
        case K_ENTER:
        case K_KP_ENTER:
        case K_ABUTTON:
            menuui::useTool(tb().focused, HAND_MAIN);
            return 1;
        case K_ESCAPE:
        case K_BBUTTON:
        case K_MOUSE2:
        case K_MOUSE4:
            tb().focused = -1;
            qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
            return 1;
        case K_LEFTARROW:
        case K_RIGHTARROW:
            return 1; // nothing to change here (and nothing under it changed)
        default:
            tb().focused = -1; // another key: the menu's again
            return 0;
    }
}

// One of Ironwail's menus opened as its own way in opens it (the menu's cursor as it was left): "Back to game"'s menu
// reopened, Back from a VR page to the menu it was opened from (vr_menu.cpp, NavStack). m_none: the menu closed.
void qvr::menuui::openMenu(int state)
{
    switch (state)
    {
        case m_none:
            IN_Activate();
            key_dest = key_game;
            m_state  = m_none;
            break;
        case m_main:
            M_Menu_Main_f();
            break;
        case m_singleplayer:
            M_Menu_SinglePlayer_f();
            break;
        case m_load:
            M_Menu_Load_f();
            break;
        case m_save:
            M_Menu_Save_f();
            break;
        case m_maps:
            Cmd_TokenizeString("menu_maps"); // it looks at its command's arguments
            M_Menu_Maps_f();
            break;
        case m_splitscreen:
            M_Splitscreen_Resume();
            break;
        case m_multiplayer:
            M_Menu_MultiPlayer_f();
            break;
        case m_setup:
            M_Menu_Setup_f();
            break;
        case m_options:
            M_Menu_Options_f();
            break; // (menumerge: the merged Options, not Ironwail's list)
        case m_video:
        case m_graphics:
        case m_interface:
        case m_game:
        case m_gamepad:
            M_Options_Init(static_cast<m_state_e>(state));
            break;
        case m_keys:
            M_Menu_Keys_f();
            break;
        case m_help:
            M_Menu_Help_f();
            break;
        case m_autosaves:
            Cmd_TokenizeString("menu_autosaves"); // it looks at its command's arguments
            M_Menu_Autosaves_f();
            break;
        case m_bindsetup:
            VR_BindSetup_Open();
            break;
        case m_vr:
            VR_Menu_Open();
            break; // (the bind setup's Back: the page it was opened from, optfix his item 2)
        default:
            M_Menu_Main_f();
            break;
    }
}

// Opening the menu: the page "Back to game" left, over the main menu (where pages that go back
// where they came from lead, and what is left when a page cannot open now: saving outside a single
// player game). Once: the next time, the main menu again unless it closed that way again.
extern "C" int VR_MenuMouseOnButtons(float x, float y)
{
    if (!menuui::toolbarShown())
        return 0;
    float left, right, top, bottom;
    if (menuui::contentColumn(left, right, top, bottom) &&
        (x < left || ((VR_MenuPreview() || m_state == m_main) && x > right) || y < top || y > bottom))
        return 1;
    if (zoomAt(x, y) >= 0 || crumbAt(crumbLayout(), x, y) >= 0)
        return 1;
    if (!VR_MenuPreview() && (tb().audioDrag >= 0 || toolbarLayout().audioAt(x, y) >= 0 || toolAt(x, y) >= 0 ||
                              updatepanel::at(x, y) || menuui::versionLinkAt(x, y) || bindPanelButtonAt(x, y) ||
                              renderdocAt(x, y) || bannerAt(x, y) || specButtonAt(x, y) >= 0))
        return 1;
    return 0;
}

extern "C" int VR_MenuSideFocus()
{
    float left, right, top, bottom;
    if (m_state != m_confirm && menuui::pointerOn(true) && menuui::contentColumn(left, right, top, bottom) &&
        m_mousex > right)
        return 1;
    return m_state != m_confirm && (menuui::toolbarFocused() || updatepanel::focused() ||
                                    (menuui::pointerOn(true) && VR_MenuMouseOnButtons(m_mousex, m_mousey)));
}

extern "C" int VR_MenuReopen()
{
    const Remembered r = remembered;
    remembered         = {};
    if (!vr_menu_remember.value || r.state == m_none) // (the flat screen's Back to game too)
    {
        return 0;
    }

    M_Menu_Main_f();
    if (r.state == m_vr)
    {
        menu::reopen(r.vrPage);
    }
    else if (r.state != m_main)
    {
        menuui::openMenu(r.state);
    }

    if (r.list && m_state == r.state)
    {
        int cursor = r.cursor;
        int scroll = r.scroll;
        M_ListPosition(&cursor, &scroll, true);
    }
    return 1;
}

// Live preview (Ironwail's ui_live_preview, on by default): in VR, a single player game keeps
// running under the settings pages (the options and their pages, the VR Settings), so that what
// they change can be seen in motion (water, lights, effects). The main menu and the others still
// pause it, and so do the settings pages while a monster is after the player: the menu is still a
// safe pause in a fight. (Lava, slime and drowning go on hurting under it.)
extern "C" cvar_t ui_live_preview; // menu.c

extern "C" int VR_MenuRunsGame()
{
    if (ragtool::active() && key_dest == key_menu && qvr::svstatus::local().singlePlayer() && !cl.intermission)
    {
        return 1; // (the ragdoll tool: its subject moves on behind its page)
    }
    if (!ui_live_preview.value || !vrActive() || key_dest != key_menu || !qvr::svstatus::local().singlePlayer() ||
        cl.intermission)
    {
        return 0;
    }
    switch (menu::mainState()) // (the first panel's menu: the others show VR pages only)
    {
        case m_options:
        case m_video:
        case m_graphics:
        case m_interface:
        case m_game:
        case m_gamepad:
        case m_vr:
            return !qvr::menuserver::local().monsterHunting();
        default:
            return 0;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// A gamepad's menu cursor (padflat; his words 2026-11-28: "there needs to be a cursor in the menu that can be controlled
// with the thumbstick. Leave discrete navigation for the directional keypad."). The left stick moves a mouse-like cursor
// over the flat screen's menus (in_sdl.c IN_Commands: VR_MenuPadStick, in place of its emulated arrow keys), A clicks
// while it shows (the left mouse button, its press and release: VR_MenuPadKey), the d-pad still steps the rows and hides
// it, as the mouse moving or a key does (VR_MenuPadHide). Not in a headset (its laser). Tunables > Flatscreen > Gamepad.
// ---------------------------------------------------------------------------------------------------------------------

extern "C" cvar_t ui_mouse; // menu.c: the menus follow the mouse

namespace
{
struct MenuPad
{
    bool  shown{false};
    bool  placed{false};
    float x{0.f}, y{0.f}; // the window's pixels (M_Mousemove's)
    float fullFor{0.f};   // seconds held at full tilt (vr_pad_cursor_accel)
    bool  aMouse{false};  // A's press went out as the left mouse button: its release does too
    int   seat{0};        // the menu's seat when placed (splitmenu2: another seat's menu starts it afresh in its tile)
    int   moves{0}, clicks{0}, hides{0};
};
MenuPad menuPad; // seat-shared: the open menu's gamepad cursor (one menu at a time: its owner's pad moves it)

[[nodiscard]] bool menuPadOn()
{
    return vr_pad_cursor.value != 0.f && ui_mouse.value != 0.f && !vrActive();
}

// splitmenu2: where the cursor goes, in window pixels (top down): the window, or a seat 2-4's menu's tile, where that
// menu is drawn (its hit tests, M_Mousemove, laid out there too: SCR_MenuWindowBegin)
struct PadArea
{
    float x0, y0, x1, y1;
};
[[nodiscard]] PadArea padArea()
{
    const int seat = VR_MenuSeat();
    if (seat > 0)
    {
        vrect_t t;
        SCR_SeatRect(seat, &t);
        return {static_cast<float>(glx + t.x),
                static_cast<float>(gly + t.y),
                static_cast<float>(glx + t.x + t.width - 1),
                static_cast<float>(gly + t.y + t.height - 1)};
    }
    return {static_cast<float>(glx),
            static_cast<float>(gly),
            static_cast<float>(glx + glwidth - 1),
            static_cast<float>(gly + glheight - 1)};
}
} // namespace

extern "C" int VR_MenuPadStick(float x, float y, float dt)
{
    // (Key_SeatDest: the menu's own seat's pad; splitmenu2)
    if (!menuPadOn() || Key_SeatDest() != key_menu || glwidth <= 0 || glheight <= 0)
    {
        return 0;
    }
    const float len  = za::sqrt(x * x + y * y);
    const float dead = za::clamp(vr_pad_cursor_deadzone.value, 0.f, 0.9f);
    if (len <= dead)
    {
        menuPad.fullFor = 0.f;
        return 1;
    }
    const float tilt  = za::pow((za::min(len, 1.f) - dead) / (1.f - dead), za::max(vr_pad_cursor_curve.value, 1.f));
    menuPad.fullFor   = len > 0.95f ? menuPad.fullFor + dt : 0.f;
    const float accel = 1.f + za::max(vr_pad_cursor_accel.value, 0.f) *
                                  za::clamp(menuPad.fullFor / za::max(vr_pad_cursor_accel_time.value, 0.01f), 0.f, 1.f);
    const PadArea a   = padArea();
    const float   step = za::max(vr_pad_cursor_speed.value, 0.f) * (a.y1 - a.y0 + 1.f) * tilt * accel * dt;
    if (!menuPad.placed || menuPad.seat != VR_MenuSeat())
    {
        menuPad.x      = (a.x0 + a.x1) * 0.5f;
        menuPad.y      = (a.y0 + a.y1) * 0.5f;
        menuPad.seat   = VR_MenuSeat();
        menuPad.placed = true;
    }
    menuPad.x     = za::clamp(menuPad.x + x / len * step, a.x0, a.x1);
    menuPad.y     = za::clamp(menuPad.y + y / len * step, a.y0, a.y1);
    menuPad.shown = true;
    menuPad.moves++;
    M_Mousemove(static_cast<int>(menuPad.x), static_cast<int>(menuPad.y));
    return 1;
}

extern "C" int VR_MenuPadKey(int key, int down)
{
    if (key == K_ABUTTON && !down && vkeyboard::flatRelease())
    {
        return -1; // (the floating keyboard's bar let go: kbmin)
    }
    if (key == K_ABUTTON && !down && menuPad.aMouse)
    {
        menuPad.aMouse = false; // (wherever the click took the game: its release goes with it)
        return K_MOUSE1;
    }
    if (Key_SeatDest() != key_menu) // (splitmenu2: the pad's seat's: another seat's A is its game's)
    {
        return key;
    }
    if (key == K_ABUTTON && down && menuPad.shown && menuPadOn() && menuPad.seat == VR_MenuSeat())
    {
        if (menuPad.aMouse)
        {
            return -1; // (held: one click, no repeats)
        }
        if (vkeyboard::flatClick(menuPad.x, menuPad.y))
        {
            menuPad.clicks++;
            return -1; // (a key of the floating keyboard: vr_vkeyboard.cpp)
        }
        menuPad.aMouse = true;
        menuPad.clicks++;
        M_Mousemove(static_cast<int>(menuPad.x),
                    static_cast<int>(menuPad.y)); // (the menu under it now: a new one may have opened)
        return K_MOUSE1;
    }
    if (down && key >= K_DPAD_UP && key <= K_DPAD_RIGHT)
    {
        VR_MenuPadHide();
    }
    return key;
}

extern "C" void VR_MenuPadHide(void)
{
    menuPad.hides += menuPad.shown ? 1 : 0;
    menuPad.shown   = false;
    menuPad.fullFor = 0.f;
}

bool qvr::menuui::padCursor(float& x, float& y)
{
    x = menuPad.x;
    y = menuPad.y;
    return menuPad.shown && menuPadOn() && key_dest == key_menu && menuPad.seat == VR_MenuSeat();
}

void qvr::menuui::drawPadCursor()
{
    float x, y;
    if (padCursor(x, y))
    {
        flatholster::drawCursorOnWindow({x - static_cast<float>(glx), y - static_cast<float>(gly)}, 1.f);
    }
}

const char* qvr::menuui::toolShownLabel(const char* name)
{
    for (int t = 0; t < toolsShown(); t++)
    {
        if (!q_strcasecmp(name, toolNames[t]))
        {
            return toolHidden(t) ? nullptr : toolLabels[t];
        }
    }
    return nullptr;
}

qvr::menuui::ThumbDrawn qvr::menuui::lastThumb()
{
    return thumbDrawn;
}

bool qvr::menuui::toolPlace(const char* label, float& cx, float& cy)
{
    if (tb().menu != m_state)
    {
        return false;
    }
    const ToolbarLayout l = toolbarLayout();
    for (int t = 0; t < toolsShown(); t++)
    {
        if (!toolHidden(t) && !ZA_STRCMP(toolLabels[t], label))
        {
            cx = (l.bx0(t) + l.bx1(t)) * 0.5f;
            cy = l.yc(t);
            return true;
        }
    }
    return false;
}

const char* qvr::menuui::toolUnderMouse()
{
    const int t = toolAt(m_mousex, m_mousey);
    return t >= 0 ? toolLabels[t] : nullptr;
}

void qvr::menuui::padCursorReport()
{
    Con_Printf("menu pad cursor: %s at %.0f %.0f (window %d x %d), seat %d's menu, %d moves, %d clicks, %d hides, vr_pad_cursor %g\n",
               menuPad.shown ? "shown" : "hidden",
               menuPad.x,
               menuPad.y,
               glwidth,
               glheight,
               menuPad.seat + 1,
               menuPad.moves,
               menuPad.clicks,
               menuPad.hides,
               vr_pad_cursor.value);
}

namespace
{

// The world UI panels' sounds played (VR_MenuLocalSound): how many, the last.
struct WorldSounds
{
    int         played{0};
    const char* last{""};
};
WorldSounds worldSounds; // seat-shared: the local sounds, one mixer

// The menu's sounds (uiSoundPath's, and the same paths played directly) and a world panel's own for each.
struct WorldSoundSwap
{
    const char* menu;
    const char* world;
};
constexpr WorldSoundSwap worldSoundSwaps[] = {
    {"misc/menu1.wav", "vr/worldui_move.wav"},
    {"misc/menu2.wav", "vr/worldui_select.wav"},
    {"misc/menu3.wav", "vr/worldui_adjust.wav"},
    {"doors/basetry.wav", "vr/worldui_deny.wav"},
};

} // namespace

int qvr::menuui::worldSoundsPlayed()
{
    return worldSounds.played;
}

const char* qvr::menuui::worldSoundLast()
{
    return worldSounds.last;
}

// (menupause, his words 2026-12-03: "For the world UI menus, at the moment, any interaction sound is the same as the
// one in the menus [...] I would prefer some sort of a computer click or beep sound when you are pressing the menus
// widgets in the world") A world panel's moves, presses, steps and refusals (the menu code acting on a world instance:
// menu::worldMouse, worldClick, worldDraw) play its own terminal sounds; the menu's own, everywhere else, are unchanged.
extern "C" const char* VR_MenuLocalSound(const char* name)
{
    if (!name || !menu::isWorldInstance(menu::currentInstance()))
    {
        return name;
    }
    for (const WorldSoundSwap& s : worldSoundSwaps)
    {
        if (!q_strcasecmp(name, s.menu))
        {
            worldSounds.played++;
            worldSounds.last = s.world;
            return s.world;
        }
    }
    return name;
}
