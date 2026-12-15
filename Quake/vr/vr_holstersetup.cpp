#include "vr_svstatus.hpp"
// vr_holstersetup.cpp -- see vr_holstersetup.hpp.

#include "vr_holstersetup.hpp"
#include "cvar_type.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_items.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "keys.h"
#include "host.h"
#include "vr_posing.hpp"
#include "vr_backend.hpp"
#include "vr_body.hpp"
#include "vr_bodyclone.hpp"
#include "cvars/vr_cvars_ammo.hpp"
#include "cvars/vr_cvars_flashlight.hpp"
#include "cvars/vr_cvars_lighter.hpp"
#include "cvars/vr_cvars_holster.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_u.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter_pose.hpp"
#include "vr_hands.hpp"
#include "vr_holsterzones.hpp"
#include "vr_lines.hpp"
#include "vr_main.hpp"
#include "vr_menu.hpp"
#include "vr_menuui.hpp"
#include "vr_seated.hpp"
#include "vr_text3d.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/Memset.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/String/String.hpp"
#include "vr_toolpanel.hpp"


namespace qvr::holstersetup
{
namespace
{

using zones::ZoneCount;

// Every setting it can change (Undo's and Cancel's snapshot): the pairs' offsets standing and seated, the pouches'
// (likewise), each holster's trim, each zone's size.
cvar_t* const managedCvars[] =
    {&vr_hip_offset_x,
     &vr_hip_offset_y,
     &vr_hip_offset_z,
     &vr_upper_holster_offset_x,
     &vr_upper_holster_offset_y,
     &vr_upper_holster_offset_z,
     &vr_shoulder_holster_offset_x,
     &vr_shoulder_holster_offset_y,
     &vr_shoulder_holster_offset_z,
     &vr_hip_holster_seated_x,
     &vr_hip_holster_seated_y,
     &vr_hip_holster_seated_z,
     &vr_upper_holster_seated_x,
     &vr_upper_holster_seated_y,
     &vr_upper_holster_seated_z,
     &vr_shoulder_holster_seated_x,
     &vr_shoulder_holster_seated_y,
     &vr_shoulder_holster_seated_z,
     &vr_ammo_pouch_x,
     &vr_ammo_pouch_y,
     &vr_ammo_pouch_z,
     &vr_ammo_pouch_seated_x,
     &vr_ammo_pouch_seated_y,
     &vr_ammo_pouch_seated_z,
     &vr_grenade_pouch_x,
     &vr_grenade_pouch_y,
     &vr_grenade_pouch_z,
     &vr_grenade_pouch_seated_x,
     &vr_grenade_pouch_seated_y,
     &vr_grenade_pouch_seated_z,
     &vr_holster_trim_lshoulder_x,
     &vr_holster_trim_lshoulder_y,
     &vr_holster_trim_lshoulder_z,
     &vr_holster_trim_rshoulder_x,
     &vr_holster_trim_rshoulder_y,
     &vr_holster_trim_rshoulder_z,
     &vr_holster_trim_lhip_x,
     &vr_holster_trim_lhip_y,
     &vr_holster_trim_lhip_z,
     &vr_holster_trim_rhip_x,
     &vr_holster_trim_rhip_y,
     &vr_holster_trim_rhip_z,
     &vr_holster_trim_lupper_x,
     &vr_holster_trim_lupper_y,
     &vr_holster_trim_lupper_z,
     &vr_holster_trim_rupper_x,
     &vr_holster_trim_rupper_y,
     &vr_holster_trim_rupper_z,
     &vr_holster_size_lshoulder,
     &vr_holster_size_rshoulder,
     &vr_holster_size_lhip,
     &vr_holster_size_rhip,
     &vr_holster_size_lupper,
     &vr_holster_size_rupper,
     &vr_holster_size_ammopouch,
     &vr_holster_size_grenadepouch,
     &vr_flashlight_forward,
     &vr_flashlight_out,
     &vr_flashlight_up,
     &vr_flashlight_tilt,
     &vr_flashlight_yaw,
     &vr_flashlight_roll,
     &vr_flashlight_grab_range,
     &vr_lighter_forward,
     &vr_lighter_out,
     &vr_lighter_up,
     &vr_lighter_tilt,
     &vr_lighter_yaw,
     &vr_lighter_roll,
     &vr_lighter_grab_range};
constexpr int managedCount = static_cast<int>(sizeof(managedCvars) / sizeof(managedCvars[0]));

// The belt torch (round 26, "flashgrab"): a slot after the zones (flashlight::beltSlot), dragged like them (its
// vr_flashlight_forward/_out/_up), turned by the holding hand's turn (_tilt/_yaw/_roll), its grab zone sized by both
// hands or the stick (vr_flashlight_grab_range: the zone, not the model). No seated layout of its own.
constexpr int ZoneTorch   = ZoneCount;
constexpr int ZoneLighter = ZoneCount + 1;
constexpr int SlotCount   = ZoneCount + 2;

bool isBelt(int zone)
{
    return zone == ZoneTorch || zone == ZoneLighter;
}

bool beltSlotOf(const hands::State& s, int zone, flashlight::BeltSlot& slot)
{
    return zone == ZoneLighter ? lighterpose::beltSlot(s, slot) : flashlight::beltSlot(s, slot);
}
constexpr float TURN_DEAD_ZONE = 4.f; // degrees the holding hand turns before the torch turns with it

struct Snapshot
{
    float v[managedCount]{};
};

// The three settings a drag moves (forward, outwards or right, up: as the sliders), and their scale: what a move is
// rounded to, how near the shipped value snaps to it, how far either way it may go, a solver step's most (the holsters'
// in units; the torch's in metres).
struct Params
{
    cvar_t* c[3]{};
    float   round{0.05f};
    float   snap{0.6f};
    float   limit{60.f};
    float   maxStep{6.f};
};

// The panel's buttons, in order (vr_mock_hand_to <hand> setupbutton <index>).
enum ButtonId : int
{
    BtnSymmetry,
    BtnUndo,
    BtnResetOne,
    BtnResetAll,
    BtnCancel,
    BtnDone,
    BtnCount
};

constexpr float PANEL_DISTANCE = 0.55f; // metres ahead of the eyes
constexpr float PANEL_DROP     = 0.1f;  // metres below them
constexpr float BUTTON_WIDTH   = 0.17f; // metres
constexpr float BUTTON_HEIGHT  = 0.055f;
constexpr float BUTTON_GAP     = 0.015f;
constexpr float BUTTON_DEPTH   = 0.08f; // a hand this atShipped the panel's plane (metres) is at a button
constexpr float HOVER_RATIO    = 1.2f;  // a hand this deep in a zone's box (1: its surface) is at it
constexpr float DEAD_ZONE      = 0.75f; // units the hands move before a held holster follows (no accidental drags)
constexpr float SETUP_SIZE_MIN = 0.5f;
constexpr float SETUP_SIZE_MAX = 2.5f;
constexpr int   UNDO_MAX       = 64;
// (Params: a holster this near its shipped place (units) goes to it; its settings 60 units either way at most, or the
// value on entering if beyond.)

// The holster or pouch held, by one hand or two (a bit each: 1 << hand).
struct Edit
{
    int       zone{-1};
    int       hands{0};
    bool      live{false}; // the hands moved past DEAD_ZONE: it follows
    bool      changed{false};
    bool      snapped{false}; // at its shipped place (SNAP_RADIUS)
    glm::vec3 grabMid{0.f};   // the hands' middle when they took hold (or one let go)
    glm::vec3 pivot0{0.f};    // the zone's reach point then
    glm::vec3 params0{0.f};
    glm::vec3 params{0.f}; // the solver's (unrounded)
    glm::mat3 solve{1.f};  // a move of the reach point to the settings' (damped least squares of the probed Jacobian)
    float     spread0{1.f};
    float     size0{1.f};
    glm::vec3 lastTick{0.f}; // the reach point at the last haptic tick
    // The torch: the holding hand's turn and the torch's when it took hold, and whether it turns with the hand yet.
    glm::quat handRot0{1.f, 0.f, 0.f, 0.f};
    glm::quat beltRot0{1.f, 0.f, 0.f, 0.f};
    bool      turning{false};
};

struct Session
{
    bool                 active{false};
    int                  world{0};
    int                  returnPage{-1};
    Snapshot             entry;
    za::Vector<Snapshot> undo;
    Edit                 edit;
    int                  lastZone{-1};                    // the holster Reset Holster resets (the last held or hovered)
    int                  hover[HAND_COUNT]{-1, -1};       // the zone each hand is at
    int                  hoverButton[HAND_COUNT]{-1, -1}; // the panel button each hand is at
    bool                 eaten[HAND_COUNT][6]{};
    glm::vec2            stick[HAND_COUNT]{};
    // The panel, placed on entering: its middle, its axes (right, up; facing the eyes) and the eyes' yaw then.
    glm::vec3  panelAt{0.f}, panelRight{0.f, -1.f, 0.f}, panelUp{0.f, 0.f, 1.f}, panelNormal{-1.f, 0.f, 0.f};
    float      panelYaw{0.f};
    za::String feedback;
    double     feedbackUntil{0.0};
};
Session ses;

[[nodiscard]] float defaultOf(const cvar_t& c)
{
    return c.default_string ? static_cast<float>(Q_atof(c.default_string)) : 0.f;
}

void setIfChanged(cvar_t* c, float v)
{
    if (za::fabs(c->value - v) > 1e-5f)
    {
        Cvar_SetValueQuick(c, v);
    }
}

[[nodiscard]] Snapshot take()
{
    Snapshot s;
    for (int i = 0; i < managedCount; i++)
    {
        s.v[i] = managedCvars[i]->value;
    }
    return s;
}

void restore(const Snapshot& s)
{
    for (int i = 0; i < managedCount; i++)
    {
        setIfChanged(managedCvars[i], s.v[i]);
    }
}

[[nodiscard]] bool same(const Snapshot& a, const Snapshot& b)
{
    for (int i = 0; i < managedCount; i++)
    {
        if (za::fabs(a.v[i] - b.v[i]) > 1e-5f)
        {
            return false;
        }
    }
    return true;
}

void pushUndo()
{
    toolpanel::pushUndo(ses.undo, UNDO_MAX, take());
}

void holstersetupSay(const za::String& text)
{
    toolpanel::say(ses.feedback, ses.feedbackUntil, "Holster Setup", text, 2.5);
}

[[nodiscard]] bool isHolster(int zone)
{
    return zone >= 0 && zone < body::HolsterCount;
}

[[nodiscard]] int pairOf(int zone)
{
    return isHolster(zone) ? zone ^ 1 : -1; // (body::Holster: left, right of each kind)
}

[[nodiscard]] const char* label(int zone)
{
    switch (zone)
    {
        case body::LeftShoulder:
            return "Left Back";
        case body::RightShoulder:
            return "Right Back";
        case body::LeftHip:
            return "Left Hip";
        case body::RightHip:
            return "Right Hip";
        case body::LeftUpper:
            return "Left Chest";
        case body::RightUpper:
            return "Right Chest";
        case zones::ZoneAmmoPouch:
            return "Ammo Pouch";
        case ZoneLighter:
            return "Lighter";
        case ZoneTorch:
            return "Flashlight";
        default:
            return "Grenade Pouch";
    }
}

[[nodiscard]] const char* slotName(int zone)
{
    return zone == ZoneLighter ? "lighter" : zone == ZoneTorch ? "torch" : zones::name(zone);
}

// A slot's reach point now (a zone's; the torch's middle).
[[nodiscard]] bool pivotOf(const hands::State& s, int zone, glm::vec3& out)
{
    if (isBelt(zone))
    {
        flashlight::BeltSlot slot;
        if (!beltSlotOf(s, zone, slot))
        {
            return false;
        }
        out = slot.middle;
        return true;
    }
    return zones::pivotNow(s, zone, out);
}

// A slot's box (a zone's; round the torch's axis, its grab zone's reach about it).
[[nodiscard]] bool boxOf(const hands::State& s, int zone, zones::Box& out)
{
    if (!isBelt(zone))
    {
        return zones::boxNow(s, zone, out);
    }
    flashlight::BeltSlot slot;
    if (!beltSlotOf(s, zone, slot))
    {
        return false;
    }
    const glm::mat3 m = glm::mat3_cast(slot.rot);
    out.centre        = slot.middle;
    out.axis[0]       = m[0];
    out.axis[1]       = m[1];
    out.axis[2]       = m[2];
    out.half          = glm::vec3{slot.reach};
    out.half[zone == ZoneLighter ? 2 : 0] += 0.5f * glm::distance(slot.tail, slot.lens);
    return true;
}

// How deep `p` is in a slot (1: its surface): a zone's box, the torch's grab zone (round its axis, as a press is judged).
[[nodiscard]] float ratioOf(const hands::State& s, int zone, const zones::Box& b, const glm::vec3& p)
{
    flashlight::BeltSlot slot;
    if (isBelt(zone) && beltSlotOf(s, zone, slot))
    {
        return flashlight::beltRatio(slot, p);
    }
    return zones::ratioIn(b, p);
}

// A slot's size: a zone's (its box and model), the torch's grab zone (vr_flashlight_grab_range: the model as it is).
[[nodiscard]] cvar_t& sizeOf(int zone)
{
    return zone == ZoneLighter ? vr_lighter_grab_range
           : zone == ZoneTorch ? vr_flashlight_grab_range
                               : zones::sizeCvar(zone);
}

[[nodiscard]] float sizeMin(int zone)
{
    return isBelt(zone) ? 0.25f : SETUP_SIZE_MIN;
}

[[nodiscard]] float sizeMax(int zone)
{
    return isBelt(zone) ? 4.f : SETUP_SIZE_MAX;
}

// A hand's turn in the world (its Quake angles).
[[nodiscard]] glm::quat handTurn(const hands::State& s, int hand)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors(s.rot[hand], fwd, right, up);
    return glm::normalize(glm::quat_cast(glm::mat3{fwd, -right, up}));
}

[[nodiscard]] Params beltParams(int zone)
{
    Params p  = zone == ZoneLighter ? Params{{&vr_lighter_forward, &vr_lighter_out, &vr_lighter_up}}
                                    : Params{{&vr_flashlight_forward, &vr_flashlight_out, &vr_flashlight_up}};
    p.round   = 0.0025f; // metres
    p.snap    = 0.01f;
    p.limit   = 1.f;
    p.maxStep = 0.2f;
    return p;
}

[[nodiscard]] bool symmetry()
{
    return vr_holstersetup_symmetry.value != 0.f;
}

// The pair's offsets (standing or seated) for a holster's kind.
[[nodiscard]] Params pairParams(int zone, bool seated)
{
    switch (zone)
    {
        case body::LeftHip:
        case body::RightHip:
            return seated ? Params{{&vr_hip_holster_seated_x, &vr_hip_holster_seated_y, &vr_hip_holster_seated_z}}
                          : Params{{&vr_hip_offset_x, &vr_hip_offset_y, &vr_hip_offset_z}};
        case body::LeftUpper:
        case body::RightUpper:
            return seated ? Params{{&vr_upper_holster_seated_x, &vr_upper_holster_seated_y, &vr_upper_holster_seated_z}}
                          : Params{{&vr_upper_holster_offset_x, &vr_upper_holster_offset_y, &vr_upper_holster_offset_z}};
        default:
            return seated
                       ? Params{{&vr_shoulder_holster_seated_x, &vr_shoulder_holster_seated_y, &vr_shoulder_holster_seated_z}}
                       : Params{{&vr_shoulder_holster_offset_x, &vr_shoulder_holster_offset_y, &vr_shoulder_holster_offset_z}};
    }
}

[[nodiscard]] Params trimParams(int zone)
{
    switch (zone)
    {
        case body::LeftShoulder:
            return {{&vr_holster_trim_lshoulder_x, &vr_holster_trim_lshoulder_y, &vr_holster_trim_lshoulder_z}};
        case body::RightShoulder:
            return {{&vr_holster_trim_rshoulder_x, &vr_holster_trim_rshoulder_y, &vr_holster_trim_rshoulder_z}};
        case body::LeftHip:
            return {{&vr_holster_trim_lhip_x, &vr_holster_trim_lhip_y, &vr_holster_trim_lhip_z}};
        case body::RightHip:
            return {{&vr_holster_trim_rhip_x, &vr_holster_trim_rhip_y, &vr_holster_trim_rhip_z}};
        case body::LeftUpper:
            return {{&vr_holster_trim_lupper_x, &vr_holster_trim_lupper_y, &vr_holster_trim_lupper_z}};
        default:
            return {{&vr_holster_trim_rupper_x, &vr_holster_trim_rupper_y, &vr_holster_trim_rupper_z}};
    }
}

[[nodiscard]] Params pouchParams(int zone, bool seated)
{
    if (zone == zones::ZoneAmmoPouch)
    {
        return seated ? Params{{&vr_ammo_pouch_seated_x, &vr_ammo_pouch_seated_y, &vr_ammo_pouch_seated_z}}
                      : Params{{&vr_ammo_pouch_x, &vr_ammo_pouch_y, &vr_ammo_pouch_z}};
    }
    return seated ? Params{{&vr_grenade_pouch_seated_x, &vr_grenade_pouch_seated_y, &vr_grenade_pouch_seated_z}}
                  : Params{{&vr_grenade_pouch_x, &vr_grenade_pouch_y, &vr_grenade_pouch_z}};
}

// What dragging `zone` moves now: a pouch's own offsets; a holster's pair's (Symmetry) or its trim; seated, the seated
// layout's.
[[nodiscard]] Params paramsFor(int zone)
{
    const bool seated = seated::active();
    if (isBelt(zone))
    {
        return beltParams(zone);
    }
    if (!isHolster(zone))
    {
        return pouchParams(zone, seated);
    }
    return symmetry() ? pairParams(zone, seated) : trimParams(zone);
}

void toDefaults(const Params& p)
{
    for (cvar_t* c : p.c)
    {
        setIfChanged(c, defaultOf(*c));
    }
}

[[nodiscard]] glm::vec3 get(const Params& p)
{
    return {p.c[0]->value, p.c[1]->value, p.c[2]->value};
}

// The values alone, for a probe (put back at once): no callbacks, nothing saved.
void setRaw(const Params& p, const glm::vec3& v)
{
    for (int i = 0; i < 3; i++)
    {
        p.c[i]->value = v[i];
    }
}

[[nodiscard]] bool pivotWith(const hands::State& s, int zone, const Params& p, const glm::vec3& v, glm::vec3& out)
{
    const glm::vec3 was = get(p);
    setRaw(p, v);
    const bool ok = pivotOf(s, zone, out);
    setRaw(p, was);
    return ok;
}

// The reach point's moves for each setting's (one unit each), probed: a move wanted to the settings' (damped least
// squares, so that a setting that barely moves it, a holster round the back of the torso, doesn't run away).
[[nodiscard]] glm::mat3 solverAt(const hands::State& s, int zone, const Params& p, const glm::vec3& v)
{
    glm::vec3 base;
    if (!pivotWith(s, zone, p, v, base))
    {
        return glm::mat3{0.f};
    }
    glm::mat3 j{0.f};
    for (int i = 0; i < 3; i++)
    {
        glm::vec3 probe = v, moved;
        probe[i] += 1.f;
        if (pivotWith(s, zone, p, probe, moved))
        {
            j[i] = moved - base;
        }
    }
    const glm::mat3 jt = glm::transpose(j);
    glm::mat3       a  = jt * j;
    for (int i = 0; i < 3; i++)
    {
        a[i][i] += 0.02f;
    }
    return glm::inverse(a) * jt;
}

[[nodiscard]] glm::vec3 handsMid(int handBits, const hands::State& s)
{
    glm::vec3 sum{0.f};
    int       n = 0;
    for (int h = 0; h < HAND_COUNT; h++)
    {
        if (handBits & (1 << h))
        {
            sum += s.pos[h];
            n++;
        }
    }
    return n > 0 ? sum / static_cast<float>(n) : sum;
}

// The held zone's start again from now (a hand took hold or let go): no jump.
void rebase(const hands::State& s)
{
    Edit&        e = ses.edit;
    const Params p = paramsFor(e.zone);
    e.params0 = e.params = get(p);
    e.solve              = solverAt(s, e.zone, p, e.params0);
    if (!pivotOf(s, e.zone, e.pivot0))
    {
        e.pivot0 = glm::vec3{0.f};
    }
    e.lastTick = e.pivot0;
    e.grabMid  = handsMid(e.hands, s);
    e.spread0  = za::max(0.5f, glm::distance(s.pos[HAND_OFF], s.pos[HAND_MAIN]));
    e.size0    = sizeOf(e.zone).value;
    e.live     = e.live && e.hands != 0; // (the dead zone again only for a new hold)
    // A belt accessory turns with one holding hand: from their turns now.
    flashlight::BeltSlot slot;
    if (isBelt(e.zone) && (e.hands == 1 || e.hands == 2) && beltSlotOf(s, e.zone, slot))
    {
        e.handRot0 = handTurn(s, e.hands == 1 ? 0 : 1);
        e.beltRot0 = slot.rot;
    }
}

// Sets `zone`'s size (and its pair's, with Symmetry), rounded.
void setSize(int zone, float v)
{
    v = za::clamp(ZA_MATH_ROUNDF(v / 0.05f) * 0.05f, sizeMin(zone), sizeMax(zone));
    setIfChanged(&sizeOf(zone), v);
    if (symmetry() && pairOf(zone) >= 0)
    {
        setIfChanged(&zones::sizeCvar(pairOf(zone)), v);
    }
}

void endEdit()
{
    Edit& e = ses.edit;
    if (e.zone >= 0 && !ses.undo.empty() && same(ses.undo.back(), take()))
    {
        ses.undo.popBack(); // (nothing changed: no undo step)
    }
    e = Edit{};
}

void grab(int hand, int zone)
{
    const hands::State& s = hands::current();
    Edit&               e = ses.edit;
    if (e.zone < 0)
    {
        pushUndo();
        e            = Edit{};
        e.zone       = zone;
        e.hands      = 1 << hand;
        ses.lastZone = zone;
        rebase(s);
        haptics::pulse(hand, 0.04f, 0.6f);
        return;
    }
    if (e.zone != zone || (e.hands & (1 << hand)))
    {
        haptics::pulse(hand, 0.02f, 0.15f); // (one holster at a time)
        return;
    }
    e.hands |= 1 << hand; // both hands: resize it (and move it with their middle)
    rebase(s);
    e.live = true;
    haptics::pulse(hand, 0.04f, 0.6f);
}

void release(int hand)
{
    Edit& e = ses.edit;
    if (e.zone < 0 || !(e.hands & (1 << hand)))
    {
        return;
    }
    e.hands &= ~(1 << hand);
    haptics::pulse(hand, 0.02f, 0.3f);
    if (e.hands == 0)
    {
        endEdit();
        return;
    }
    rebase(hands::current());
}

void editFrame(const hands::State& s)
{
    Edit& e = ses.edit;
    if (e.zone < 0 || !s.valid)
    {
        return;
    }
    const glm::vec3 d = handsMid(e.hands, s) - e.grabMid;
    if (!e.live && glm::length(d) > DEAD_ZONE)
    {
        e.live = true;
    }
    const bool both = e.hands == 3;
    // A belt accessory held in one hand turns as the hand turns (past TURN_DEAD_ZONE degrees), about its middle: it
    // starts to follow then, so that the middle stays with the hand.
    if (isBelt(e.zone) && !both)
    {
        const glm::quat turn  = handTurn(s, e.hands == 1 ? 0 : 1) * glm::inverse(e.handRot0);
        const float     angle = glm::degrees(2.f * za::acos(za::clamp(za::fabs(turn.w), 0.f, 1.f)));
        if (!e.turning && angle > TURN_DEAD_ZONE)
        {
            e.turning = true;
            e.live    = true;
        }
        if (e.turning)
        {
            const auto setTurn = e.zone == ZoneLighter ? lighterpose::setBeltTurn : flashlight::setBeltTurn;
            setTurn(s, glm::normalize(turn * e.beltRot0));
            e.changed = true;
        }
    }
    if (e.live)
    {
        // Where the reach point goes: as far as the hands' middle has moved since they took hold, solved for the settings
        // (two steps a frame of the probed solver; its nonlinearity, the torso's front and sides, is caught up over frames).
        const Params    p      = paramsFor(e.zone);
        const glm::vec3 target = e.pivot0 + d;
        for (int it = 0; it < 2; it++)
        {
            glm::vec3 now;
            if (!pivotWith(s, e.zone, p, e.params, now))
            {
                break;
            }
            glm::vec3   step = e.solve * (target - now);
            const float len  = glm::length(step);
            if (len > p.maxStep)
            {
                step *= p.maxStep / len;
            }
            e.params += step;
            for (int i = 0; i < 3; i++)
            {
                const float lo = za::min(-p.limit, e.params0[i]), hi = za::max(p.limit, e.params0[i]);
                e.params[i] = za::clamp(e.params[i], lo, hi);
            }
        }
        // Near its shipped place: snapped there (a tick).
        glm::vec3 shipped;
        bool      atShipped = true;
        for (int i = 0; i < 3; i++)
        {
            shipped[i] = defaultOf(*p.c[i]);
            atShipped  = atShipped && za::fabs(e.params[i] - shipped[i]) < p.snap;
        }
        if (atShipped && !e.snapped)
        {
            for (int h = 0; h < HAND_COUNT; h++)
            {
                if (e.hands & (1 << h))
                {
                    haptics::pulse(h, 0.03f, 0.5f);
                }
            }
        }
        e.snapped = atShipped;
        for (int i = 0; i < 3; i++)
        {
            const float v = atShipped ? shipped[i] : ZA_MATH_ROUNDF(e.params[i] / p.round) * p.round;
            if (za::fabs(p.c[i]->value - v) > 1e-5f)
            {
                Cvar_SetValueQuick(p.c[i], v);
                e.changed = true;
            }
        }
        // A light tick every unit (3 cm) it goes.
        glm::vec3 at;
        if (pivotOf(s, e.zone, at) && glm::distance(at, e.lastTick) >= 1.f)
        {
            e.lastTick = at;
            for (int h = 0; h < HAND_COUNT; h++)
            {
                if (e.hands & (1 << h))
                {
                    haptics::pulse(h, 0.01f, 0.12f);
                }
            }
        }
    }
    if (both)
    {
        const float spread = glm::distance(s.pos[HAND_OFF], s.pos[HAND_MAIN]);
        setSize(e.zone, e.size0 * spread / e.spread0);
    }
    else
    {
        // One hand: its stick up (larger) or down.
        const int   h = e.hands == 1 ? 0 : 1;
        const float y = ses.stick[h].y;
        if (za::fabs(y) > 0.25f)
        {
            const float dt = static_cast<float>(za::clamp(host_frametime, 0.0, 0.1));
            const float v = za::clamp(sizeOf(e.zone).value * ZA_MATH_EXPF(y * 0.8f * dt), sizeMin(e.zone), sizeMax(e.zone));
            // (Kept unrounded while the stick is held: small steps add up.)
            setIfChanged(&sizeOf(e.zone), v);
            if (symmetry() && pairOf(e.zone) >= 0)
            {
                setIfChanged(&zones::sizeCvar(pairOf(e.zone)), v);
            }
        }
    }
}

// The belt accessory's place, turn and grab zone as shipped.
void resetBelt(int zone)
{
    toDefaults(beltParams(zone));
    const bool lighterSlot = zone == ZoneLighter;
    for (cvar_t* c : {lighterSlot ? &vr_lighter_tilt : &vr_flashlight_tilt,
                      lighterSlot ? &vr_lighter_yaw : &vr_flashlight_yaw,
                      lighterSlot ? &vr_lighter_roll : &vr_flashlight_roll,
                      &sizeOf(zone)})
    {
        setIfChanged(c, defaultOf(*c));
    }
}

void resetZone(int zone)
{
    if (zone < 0)
    {
        holstersetupSay("hold or point at a holster first");
        return;
    }
    pushUndo();
    const bool seated = seated::active();
    if (isBelt(zone))
    {
        resetBelt(zone);
        holstersetupSay(za::String{label(zone)} + ": back to its shipped place, turn and grab zone");
    }
    else if (!isHolster(zone))
    {
        toDefaults(pouchParams(zone, seated));
        setIfChanged(&zones::sizeCvar(zone), 1.f);
        holstersetupSay(za::String{label(zone)} + ": back to its shipped place");
    }
    else if (symmetry())
    {
        toDefaults(pairParams(zone, seated));
        for (const int z : {zone, pairOf(zone)})
        {
            toDefaults(trimParams(z));
            setIfChanged(&zones::sizeCvar(z), 1.f);
        }
        holstersetupSay(za::String{label(zone)} + " and its pair: back to their shipped place");
    }
    else
    {
        toDefaults(trimParams(zone));
        setIfChanged(&zones::sizeCvar(zone), 1.f);
        holstersetupSay(za::String{label(zone)} + ": back with its pair (mirrored)");
    }
}

void resetAll()
{
    pushUndo();
    const bool seated = seated::active();
    for (int z = 0; z < ZoneCount; z++)
    {
        toDefaults(isHolster(z) ? pairParams(z, seated) : pouchParams(z, seated));
        if (isHolster(z))
        {
            toDefaults(trimParams(z));
        }
        setIfChanged(&zones::sizeCvar(z), 1.f);
    }
    resetBelt(ZoneTorch);
    resetBelt(ZoneLighter);
    holstersetupSay(seated ? "every holster and pouch back to its shipped place (seated)"
                           : "every holster and pouch back to its shipped place");
}

void undo()
{
    if (ses.edit.zone >= 0)
    {
        return; // (let go first)
    }
    if (ses.undo.empty())
    {
        holstersetupSay("nothing to undo");
        return;
    }
    restore(ses.undo.back());
    ses.undo.popBack();
    holstersetupSay("undone");
}

void press(int b)
{
    switch (b)
    {
        case BtnSymmetry:
            Cvar_SetValueQuick(&vr_holstersetup_symmetry, symmetry() ? 0.f : 1.f);
            holstersetupSay(
                symmetry() ? "Symmetry on: a holster moves its pair mirrored" : "Symmetry off: each holster on its own");
            break;
        case BtnUndo:
            undo();
            break;
        case BtnResetOne:
            resetZone(ses.lastZone);
            break;
        case BtnResetAll:
            resetAll();
            break;
        case BtnCancel:
            finish(false);
            break;
        case BtnDone:
            finish(true);
            break;
        default:
            break;
    }
}

[[nodiscard]] const char* buttonLabel(int b)
{
    switch (b)
    {
        case BtnSymmetry:
            return symmetry() ? "Symmetry: On" : "Symmetry: Off";
        case BtnUndo:
            return "Undo";
        case BtnResetOne:
            return "Reset Holster";
        case BtnResetAll:
            return "Reset All";
        case BtnCancel:
            return "Cancel";
        default:
            return "Done";
    }
}

// Button `b`'s middle on the panel (3 a row: Symmetry, Undo, Reset Holster; Reset All, Cancel, Done).
// The panel's buttons (toolpanel: their grid, the panel's frame).
constexpr toolpanel::Grid buttonGrid{BUTTON_WIDTH, BUTTON_HEIGHT, BUTTON_GAP, BUTTON_DEPTH};

[[nodiscard]] toolpanel::Frame buttonFrame()
{
    return toolpanel::Frame{ses.panelAt, ses.panelRight, ses.panelUp, ses.panelNormal};
}

[[nodiscard]] glm::vec3 buttonAt(int b)
{
    const float col = static_cast<float>(b % 3 - 1), row = static_cast<float>(b / 3);
    return toolpanel::buttonCentre(buttonFrame(), buttonGrid, col, 0.5f - row);
}

[[nodiscard]] int buttonAtHand(const glm::vec3& p)
{
    return toolpanel::buttonUnder(buttonFrame(), buttonGrid, BtnCount, p, buttonAt, [](int) { return true; });
}

// Each hand's zone (the one it is deepest in, within HOVER_RATIO) and panel button; a tick on reaching a new one.
void hoverFrame(const hands::State& s)
{
    for (int h = 0; h < HAND_COUNT; h++)
    {
        int   best      = -1;
        float bestRatio = HOVER_RATIO;
        for (int z = 0; z < SlotCount; z++)
        {
            zones::Box b;
            if (!boxOf(s, z, b))
            {
                continue;
            }
            const float r = ratioOf(s, z, b, s.pos[h]);
            if (r <= bestRatio)
            {
                best      = z;
                bestRatio = r;
            }
        }
        if (ses.edit.hands & (1 << h))
        {
            best = ses.edit.zone;
        }
        const int button = buttonAtHand(s.pos[h]);
        if ((best != ses.hover[h] && best >= 0) || (button != ses.hoverButton[h] && button >= 0))
        {
            haptics::pulse(h, 0.015f, 0.25f);
        }
        ses.hover[h]       = best;
        ses.hoverButton[h] = button;
        if (best >= 0 && ses.edit.zone < 0)
        {
            ses.lastZone = best;
        }
    }
}

void box(const zones::Box& b, const glm::vec4& fill, const glm::vec4& edge, float width)
{
    glm::vec3 c[8];
    for (int i = 0; i < 8; i++)
    {
        c[i] = b.centre + b.axis[0] * (i & 1 ? b.half.x : -b.half.x) + b.axis[1] * (i & 2 ? b.half.y : -b.half.y) +
               b.axis[2] * (i & 4 ? b.half.z : -b.half.z);
    }
    // Its six faces (two triangles each), see-through, over the body.
    constexpr int faces[6][4] = {{0, 2, 6, 4}, {1, 3, 7, 5}, {0, 1, 5, 4}, {2, 3, 7, 6}, {0, 1, 3, 2}, {4, 5, 7, 6}};
    for (const auto& f : faces)
    {
        lines::triangle(c[f[0]], c[f[1]], c[f[2]], fill, true);
        lines::triangle(c[f[0]], c[f[2]], c[f[3]], fill, true);
    }
    for (int i = 0; i < 8; i++)
    {
        for (int bit = 1; bit < 8; bit <<= 1)
        {
            if (!(i & bit))
            {
                lines::line(c[i], c[i | bit], width, edge, edge);
            }
        }
    }
}

void drawZones(const hands::State& s)
{
    const glm::vec3 angles{0.f, s.headAngles.y, 0.f};
    // The body's mirror image beside the panel (vr_bodyclone.cpp): each box and its name on it too, at the same place.
    glm::mat4  mirror;
    const bool cloned = bodyclone::mirror(mirror);
    for (int z = 0; z < SlotCount; z++)
    {
        zones::Box b;
        if (!boxOf(s, z, b))
        {
            continue;
        }
        const bool      held    = ses.edit.zone == z;
        const bool      paired  = ses.edit.zone >= 0 && symmetry() && pairOf(ses.edit.zone) == z;
        const bool      hovered = ses.hover[HAND_OFF] == z || ses.hover[HAND_MAIN] == z;
        const glm::vec4 fill    = held      ? glm::vec4{0.2f, 1.f, 0.35f, 0.28f}
                                  : paired  ? glm::vec4{0.2f, 0.8f, 1.f, 0.2f}
                                  : hovered ? glm::vec4{1.f, 0.85f, 0.15f, 0.24f}
                                            : glm::vec4{0.3f, 0.6f, 1.f, 0.12f};
        const glm::vec4 edge{fill.r, fill.g, fill.b, 0.9f};
        box(b, fill, edge, held || hovered ? 0.2f : 0.12f);
        // Its name over it (the back holsters' too: seen in a mirror), and its size when not 1.
        za::String  text{label(z)};
        const float size = isBelt(z) ? sizeOf(z).value : zones::size(z);
        if (za::fabs(size - 1.f) > 0.01f)
        {
            text += va(isBelt(z) ? " grab %.2fx" : " %.2fx", static_cast<double>(size));
        }
        text3d::queueOverlay(text, b.centre + b.axis[2] * (b.half.z + 1.2f), angles, 0.05f);
        if (cloned)
        {
            zones::Box m = b;
            m.centre     = glm::vec3{mirror * glm::vec4{b.centre, 1.f}};
            for (glm::vec3& axis : m.axis)
            {
                axis = glm::mat3{mirror} * axis;
            }
            box(m, fill, edge, held || hovered ? 0.2f : 0.12f);
            text3d::queueOverlay(text, m.centre + m.axis[2] * (m.half.z + 1.2f), angles, 0.07f);
        }
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const bool holding = (ses.edit.hands & (1 << h)) != 0;
        lines::point(s.pos[h],
                     holding ? 0.5f : 0.35f,
                     holding ? glm::vec4{0.2f, 1.f, 0.35f, 1.f} : glm::vec4{1.f, 1.f, 1.f, 0.8f});
    }
}

void drawPanel(const hands::State& s)
{
    const float     m2u = units::metresToUnits();
    const glm::vec3 angles{0.f, ses.panelYaw, 0.f};
    for (int b = 0; b < BtnCount; b++)
    {
        const glm::vec3 at      = buttonAt(b);
        const bool      hovered = ses.hoverButton[HAND_OFF] == b || ses.hoverButton[HAND_MAIN] == b;
        const glm::vec4 color   = hovered ? glm::vec4{1.f, 0.85f, 0.15f, 1.f} : glm::vec4{0.5f, 0.7f, 1.f, 0.8f};
        const glm::vec3 r = ses.panelRight * (BUTTON_WIDTH * 0.5f * m2u), u = ses.panelUp * (BUTTON_HEIGHT * 0.5f * m2u);
        // Its face (dark, lighter while a hand is at it) just behind its label, and its frame.
        const glm::vec3 back = at - ses.panelNormal * 0.15f;
        const glm::vec4 face = hovered ? glm::vec4{0.35f, 0.3f, 0.05f, 0.85f} : glm::vec4{0.04f, 0.06f, 0.1f, 0.8f};
        lines::triangle(back - r - u, back + r - u, back + r + u, face);
        lines::triangle(back - r - u, back + r + u, back - r + u, face);
        const glm::vec3 c[4] = {at - r - u, at + r - u, at + r + u, at - r + u};
        for (int i = 0; i < 4; i++)
        {
            (hovered ? lines::glow : lines::line)(c[i], c[(i + 1) % 4], hovered ? 0.25f : 0.12f, color, color);
        }
        // The label, plain text, one size for all: the longest ("Symmetry: Off", 13 characters) in 85% of the width
        // (each character 8 x scale units), at most 55% of the height.
        const char*     name  = buttonLabel(b);
        constexpr float chars = 13.f;
        const float     scale = za::min(BUTTON_WIDTH * 0.85f * m2u / (8.f * chars), BUTTON_HEIGHT * 0.55f * m2u / 8.f);
        text3d::queue(name, at, angles, text3d::Align::Centre, scale);
    }
    // The hints over the panel, in short lines (about the panel's width at HINT_SCALE), readable at its distance.
    za::String text = va("%c%c%c%c%c%c%c %c%c%c%c%c%s",
                         'H' | 0x80,
                         'O' | 0x80,
                         'L' | 0x80,
                         'S' | 0x80,
                         'T' | 0x80,
                         'E' | 0x80,
                         'R' | 0x80,
                         'S' | 0x80,
                         'E' | 0x80,
                         'T' | 0x80,
                         'U' | 0x80,
                         'P' | 0x80,
                         seated::active() ? " (seated)" : "");
    text += "\ngrip a box: drag it";
    text += "\nboth grips on it: resize it";
    text += "\n(or hold it and push the stick)";
    text += "\nflashlight or lighter: turn your hand,";
    text += "\nresizing sizes its grab zone";
    text += "\nbutton: touch it, pull the trigger";
    text += "\nB/Y: undo     menu button: done";
    int lineCount = 8;
    if (realtime < ses.feedbackUntil)
    {
        text += "\n" + ses.feedback;
        lineCount++;
    }
    constexpr float HINT_SCALE = 0.055f;
    const float     half = 8.f * HINT_SCALE * (static_cast<float>(lineCount) * 0.5f + 0.4f); // (the backing's pad)
    const float     top  = (BUTTON_HEIGHT * 1.5f + BUTTON_GAP * 0.5f + 0.02f) * m2u; // the panel's top, and a gap
    text3d::queueOverlay(text, ses.panelAt + ses.panelUp * (top + half), angles, HINT_SCALE);
    (void)s;
}

void placePanel(const hands::State& s)
{
    const float m2u = units::metresToUnits();
    glm::vec3   fwd, right, up;
    hands::angleVectors({0.f, s.headAngles.y, 0.f}, fwd, right, up);
    ses.panelAt     = s.head + fwd * (PANEL_DISTANCE * m2u) - up * (PANEL_DROP * m2u);
    ses.panelRight  = right;
    ses.panelUp     = up;
    ses.panelNormal = -fwd;
    ses.panelYaw    = s.headAngles.y;
}

[[nodiscard]] bool single()
{
    return qvr::svstatus::local().singlePlayer() && !cls.demoplayback;
}

// vr_holstersetup: enters it (from the console: no page reopened).
void start_f()
{
    start(-1);
}

void done_f()
{
    finish(true);
}

void cancel_f()
{
    finish(false);
}

void undo_f()
{
    undo();
}

// vr_holstersetup_reset [all]: Reset Holster (the last held or hovered) or Reset All.
void reset_f()
{
    if (!ses.active)
    {
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "all"))
    {
        resetAll();
    }
    else
    {
        resetZone(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : ses.lastZone);
    }
}

// vr_holstersetup_report: whether it runs, what is held, and each zone's reach point (units from the eyes in the body's
// frame: forward, right, up) and size.
void holstersetupReport_f()
{
    const hands::State& s = hands::current();
    Con_Printf("setup active %d paused %d symmetry %d seated %d held %s hands %d undo %d\n",
               ses.active ? 1 : 0,
               pausesGame() ? 1 : 0,
               symmetry() ? 1 : 0,
               seated::active() ? 1 : 0,
               ses.edit.zone >= 0 ? slotName(ses.edit.zone) : "none",
               ses.edit.hands,
               static_cast<int>(ses.undo.size()));
    if (!s.valid)
    {
        return;
    }
    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, s.bodyYaw, 0.f}, fwd, right, up);
    for (int z = 0; z < SlotCount; z++)
    {
        glm::vec3 p;
        if (!pivotOf(s, z, p))
        {
            continue;
        }
        const glm::vec3 d = p - s.head;
        Con_Printf("setup %s at %.2f %.2f %.2f size %.2f\n",
                   slotName(z),
                   static_cast<double>(glm::dot(d, fwd)),
                   static_cast<double>(glm::dot(d, right)),
                   static_cast<double>(glm::dot(d, up)),
                   static_cast<double>(isBelt(z) ? sizeOf(z).value : zones::size(z)));
    }
    Con_Printf("setup lighter settings %.4f %.4f %.4f turn %.1f %.1f %.1f grab %.2f\n",
               vr_lighter_forward.value,
               vr_lighter_out.value,
               vr_lighter_up.value,
               vr_lighter_tilt.value,
               vr_lighter_yaw.value,
               vr_lighter_roll.value,
               vr_lighter_grab_range.value);
    // The torch's settings (round 26): its place (metres), turn (degrees) and grab zone.
    Con_Printf("setup torch settings %.4f %.4f %.4f turn %.1f %.1f %.1f grab %.2f\n",
               vr_flashlight_forward.value,
               vr_flashlight_out.value,
               vr_flashlight_up.value,
               vr_flashlight_tilt.value,
               vr_flashlight_yaw.value,
               vr_flashlight_roll.value,
               vr_flashlight_grab_range.value);
}

// vr_holstersetup_press <index>: presses panel button `index` (as a hand's trigger there).
void press_f()
{
    if (ses.active && Cmd_Argc() > 1)
    {
        press(Q_atoi(Cmd_Argv(1)));
    }
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_holstersetup", start_f);
    Cmd_AddCommand("vr_holstersetup_done", done_f);
    Cmd_AddCommand("vr_holstersetup_cancel", cancel_f);
    Cmd_AddCommand("vr_holstersetup_undo", undo_f);
    Cmd_AddCommand("vr_holstersetup_reset", reset_f);
    Cmd_AddCommand("vr_holstersetup_report", holstersetupReport_f);
    Cmd_AddCommand("vr_holstersetup_press", press_f);
}

bool active()
{
    return ses.active && ses.world == worldGeneration();
}

bool pausesGame()
{
    return active() && single();
}

bool start(int returnPage)
{
    const auto refuse = [](const char* why)
    {
        Con_Printf("Holster Setup: %s\n", why);
        return false;
    };
    if (ses.active)
    {
        return false;
    }
    if (!vrActive())
    {
        return refuse("it needs the headset (or vr_backend mock)");
    }
    if (cls.state != ca_connected || !cl.worldmodel || !hands::current().valid)
    {
        return refuse("start a map first");
    }
    if (!single())
    {
        return refuse("only in a single player game (it pauses the game)");
    }
    if (cl.intermission || cl.stats[STAT_HEALTH] <= 0)
    {
        return refuse("not now");
    }
    if (posing::active())
    {
        posing::stop(false);
    }
    if (key_dest == key_menu)
    {
        menuui::backToGame(HAND_MAIN);
    }
    Cbuf_AddText("-attack\n-offhandattack\n");
    twohand::reset();

    ses.active     = true;
    ses.world      = worldGeneration();
    ses.returnPage = returnPage;
    ses.entry      = take();
    ses.undo.clear();
    ses.edit     = Edit{};
    ses.lastZone = -1;
    for (int h = 0; h < HAND_COUNT; h++)
    {
        ses.hover[h] = ses.hoverButton[h] = -1;
        ses.stick[h]                      = glm::vec2{0.f};
    }
    ZA_MEMSET(ses.eaten, 0, sizeof(ses.eaten));
    placePanel(hands::current());
    holstersetupSay(seated::active() ? "started (seated: the seated layout is edited)" : "started");
    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
    return true;
}

void finish(bool keep)
{
    if (!ses.active)
    {
        return;
    }
    ses.edit = Edit{};
    if (!keep)
    {
        restore(ses.entry);
    }
    const int      page    = ses.returnPage;
    int            changed = 0;
    const Snapshot now     = take();
    for (int i = 0; i < managedCount; i++)
    {
        changed += za::fabs(now.v[i] - ses.entry.v[i]) > 1e-5f ? 1 : 0;
    }
    ses.active = false;
    ses.undo.clear();
    Con_Printf("Holster Setup: %s (%d settings changed)\n", keep ? "done" : "cancelled, everything put back", changed);
    S_LocalSound(keep ? "misc/menu2.wav" : "misc/menu1.wav");
    if (page >= 0)
    {
        menu::reopen(page);
    }
}

bool button(int hand, posing::Button b, bool down)
{
    const int i = static_cast<int>(b);
    if (hand < 0 || hand >= HAND_COUNT || i < 0 || i >= 6)
    {
        return false;
    }
    if (!down)
    {
        const bool mine    = ses.eaten[hand][i];
        ses.eaten[hand][i] = false;
        if (mine && b == posing::Button::Grip)
        {
            release(hand);
        }
        // A grip held since before keeps the game's hold (its release kept from it), as the posing mode.
        return mine || (active() && b == posing::Button::Grip);
    }
    if (!active() || key_dest != key_game)
    {
        return false;
    }
    ses.eaten[hand][i] = true;
    switch (b)
    {
        case posing::Button::Grip:
            if (ses.hover[hand] >= 0)
            {
                grab(hand, ses.hover[hand]);
            }
            break;
        case posing::Button::Trigger:
            if (ses.hoverButton[hand] >= 0)
            {
                haptics::pulse(hand, 0.03f, 0.5f);
                press(ses.hoverButton[hand]);
            }
            break;
        case posing::Button::Secondary:
            undo();
            break;
        case posing::Button::Menu:
            finish(true);
            break;
        default:
            break; // (A/X, the stick's press: nothing)
    }
    return true;
}

void sticks(const glm::vec2& off, const glm::vec2& main)
{
    ses.stick[HAND_OFF]  = off;
    ses.stick[HAND_MAIN] = main;
}

void frame()
{
    if (!ses.active)
    {
        return;
    }
    // Leaving with the map, the game, the headset (the changes kept); the menu opened some other way: likewise.
    if (ses.world != worldGeneration() || cls.state != ca_connected || !vrActive() || key_dest == key_menu)
    {
        ses.returnPage = -1;
        finish(true);
        return;
    }
    const hands::State& s = hands::current();
    if (!s.valid)
    {
        return;
    }
    hoverFrame(s);
    editFrame(s);
    drawZones(s);
    drawPanel(s);
}

bool highlighted(int zone)
{
    return active() && zone >= 0 && (ses.edit.zone == zone || ses.hover[HAND_OFF] == zone || ses.hover[HAND_MAIN] == zone);
}

bool buttonPoint(int index, glm::vec3& out)
{
    if (!active() || index < 0 || index >= BtnCount)
    {
        return false;
    }
    out = buttonAt(index);
    return true;
}

bool panelQuad(glm::vec3& corner, glm::vec3& xAxis, glm::vec3& yAxis)
{
    if (!active())
    {
        return false;
    }
    // The two rows of three buttons (buttonAt), centred on panelAt.
    const float m2u = units::metresToUnits();
    xAxis           = ses.panelRight * ((3.f * BUTTON_WIDTH + 2.f * BUTTON_GAP) * m2u);
    yAxis           = ses.panelUp * ((2.f * BUTTON_HEIGHT + BUTTON_GAP) * m2u);
    corner          = ses.panelAt - 0.5f * (xAxis + yAxis);
    return true;
}

} // namespace qvr::holstersetup
