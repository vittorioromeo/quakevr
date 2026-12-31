// Belt lighter. Each seat owns its lid, ignition and button edges. Only an opening lid can strike.
#include "q_types.h"
#include "keys_seat.h"
#include "vr_framestep.hpp"
#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "edict.h"
#include "console.h"
#include "vid.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "world.h"
#include "keys.h"
#include "host.h"
#include "vr_move.hpp"
#include "vr_lighter.hpp"
#include "vr_savefx.hpp"
#include "vr_lighter_pose.hpp"
#include "vr_lighter_fx.hpp"
#include "vr_magholster.hpp"
#include "vr_backend.hpp"
#include "vr_api_host.h"
#include "vr_flatplay.hpp"
#include "vr_flathand.hpp"
#include "vr_client.hpp"
#include "vr_geom.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_main.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "cvars/vr_cvars_lighter.hpp"
#include "Zancle/Math/Clamp.hpp"

namespace qvr::lighter
{
namespace
{
// Both trips use the same reach. At the clip, change ownership once and
// let the normal hand pose (including a newly selected weapon) take over.
struct Trip
{
    int    hand{-1};
    bool   stow{}, returning{};
    float  reach{};
    double last{};
    int    impulse{}, wheelHand{-1}, key{};
};
struct State
{
    Trip               trip;
    double             swapGrace{-1};
    magholster::Flight flight;
    bool               loose{};
    bool               hover[2]{};
    int                hand{-1};
    bool               open{}, fire{}, strike{}, armed{};
    bool               consumed[2][2]{};
    double             changed{-1}, last{-1};
    float              lid{};
    glm::vec3          at{};
    glm::quat          rot{1.f, 0.f, 0.f, 0.f};
};
State& state()
{
    return seat::part<State>(seat::current(), seat::Part::Lighter);
}
bool usable()
{
    return enabled() && cl.stats[STAT_HEALTH] > 0 && !cl.intermission;
}
bool empty(int h)
{
    const int slot = weapons::heldSlot(h);
    return (slot < 0 || slot == weapons::fistSlot()) && held::handEmpty(h) && !flashlight::holds(h);
}
bool reachesLoose(const hands::State& game, int hand)
{
    const float d = glm::distance(game.pos[hand], state().at) / (0.105f * units::metresToUnits());
    return d <= 1.f && d <= flashlight::reachRatio(game, hand);
}
bool reachesBelt(const hands::State& s, const flashlight::BeltSlot& slot, int hand)
{
    const float d = flashlight::beltRatio(slot, s.pos[hand]);
    return d <= 1.f && d <= flashlight::reachRatio(s, hand);
}

void home()
{
    auto& t     = state();
    t.hand      = -1;
    t.trip      = {};
    t.swapGrace = -1;
    t.loose     = false;
    t.open = t.fire = t.strike = t.armed = false;
    t.lid                                = 0;
    lighterfx::clear(seat::currentCtx());
}
void flip()
{
    auto& t = state();
    if (t.hand < 0 || realtime - t.changed < 0.16)
        return;
    t.open    = !t.open;
    t.changed = realtime;
    t.armed   = false;
    t.strike  = t.open;
    t.fire    = false;
    S_LocalSound(t.open ? "vr/gadget_click_on.wav" : "vr/gadget_click_off.wav");
}
void take(int h)
{
    auto& t = state();
    t.hand  = h;
    t.loose = false;
    S_LocalSound("vr/flashlight_grab.wav");
    haptics::pulse(h, 0.05f, 0.45f);
    t.armed   = false;
    t.changed = realtime - 0.2; // immediate trigger, short settling period for a wrist flick
    t.last    = vr_gametime;
}
void takeCommand()
{
    if (heldHand() >= 0)
    {
        home();
        return;
    }
    const int h = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "main") ? HAND_MAIN : HAND_OFF;
    if (usable() && hands::current().valid && empty(h))
        take(h);
    else
        Con_Printf("Lighter needs an empty hand.\n");
}
void info()
{
    const auto& t = state();
    const auto  p = t.at + t.rot * lighterpose::wickOffset * scale();
    Con_Printf("lighter loose=%d scale=%.3f hover=%d speed=%.2f\n",
               t.loose,
               scale(),
               hovered(),
               t.loose ? glm::length(t.flight.vel) / units::metresToUnits() : 0.f);
    Con_Printf("lighter: hand=%d open=%d frame=%d lit=%d wick=%.2f %.2f %.2f\n", t.hand, t.open, frame(), t.fire, p.x, p.y, p.z);
}
} // namespace
bool enabled()
{
    return vr_lighter.value > 0.f && (vrActive() || flatplay::active());
}
int heldHand()
{
    return state().hand;
}
bool held(int h)
{
    return h >= 0 && heldHand() == h;
}
float scale()
{
    return static_cast<int>(za::clamp(vr_lighter_scale.value, 0.5f, 2.f) * 16.f + 0.5f) / 16.f;
}
bool hovered()
{
    const auto& t = state();
    return t.hand < 0 && (t.hover[0] || t.hover[1]);
}
bool loose()
{
    return state().loose;
}
bool loosePose(glm::vec3& pos, glm::quat& rot)
{
    auto& t = state();
    if (!t.loose)
        return false;
    pos = t.at;
    rot = t.rot;
    return true;
}
int frame()
{
    return static_cast<int>(state().lid * 8.f + 0.5f);
}
void reset()
{
    state() = State{};
    lighterfx::clear(seat::currentCtx());
}

// Keep the interaction, including a trip in either direction. Input edges,
// hover and the tracked hand pose belong to the new frame. An open lighter
// may have gone out, so opening, striking and burning are independent.
void save(savefx::Writer& w)
{
    const auto& t = state();
    if (t.hand < 0 && !t.loose && t.trip.hand < 0)
        return;
    w.u8(1);
    w.u8(static_cast<za::U8>(t.hand + 1));
    w.u8(t.open);
    w.u8(t.fire);
    w.u8(t.strike);
    w.f32(t.lid);
    w.f32(static_cast<float>(za::max(0., t.swapGrace - vr_gametime)));
    w.u8(static_cast<za::U8>(t.trip.hand + 1));
    if (t.trip.hand >= 0)
    {
        w.u8(t.trip.stow);
        w.u8(t.trip.returning);
        w.f32(t.trip.reach);
        w.i32(t.trip.impulse);
        w.i32(t.trip.wheelHand);
        w.i32(t.trip.key);
    }
    w.u8(t.loose);
    if (t.loose)
        t.flight.save(w);
}

void restore(savefx::Reader& r)
{
    if (r.u8() != 1 || !enabled())
        return;
    State t{};
    t.hand           = r.u8() - 1;
    t.open           = r.u8() != 0;
    t.fire           = r.u8() != 0;
    t.strike         = r.u8() != 0;
    t.lid            = r.f32();
    const float wait = r.f32();
    t.trip.hand      = r.u8() - 1;
    if (t.trip.hand >= 0)
    {
        t.trip.stow      = r.u8() != 0;
        t.trip.returning = r.u8() != 0;
        t.trip.reach     = r.f32();
        t.trip.impulse   = r.i32();
        t.trip.wheelHand = r.i32();
        t.trip.key       = r.i32();
        t.trip.last      = vr_gametime;
    }
    t.loose = r.u8() != 0;
    if (t.loose)
    {
        if (t.hand >= 0 || !t.flight.restore(r))
            return;
        t.at  = t.flight.at;
        t.rot = t.flight.rot;
    }
    if (!r.ok || t.hand > 1 || t.trip.hand > 1 || t.trip.wheelHand < -1 || t.trip.wheelHand > 1 ||
        !(t.lid >= 0 && t.lid <= 1 && t.trip.reach >= 0 && t.trip.reach <= 1 && wait >= 0 && wait <= 0.35f))
        return;
    if (!flatplay::active())
    {
        t.trip = {};
        if (t.hand >= 0)
            t.consumed[t.hand][1] = true;
    }
    t.last      = vr_gametime;
    t.swapGrace = wait > 0 ? vr_gametime + wait : -1;
    state()     = t;
}

bool busy(int h)
{
    return h >= 0 && (held(h) || state().trip.hand == h);
}
bool flatChanging()
{
    return state().trip.hand >= 0;
}
float flatReach(int h)
{
    const Trip& trip = state().trip;
    return trip.hand == h ? geom::smooth01(trip.reach) : 0.f;
}
void flatStow()
{
    auto& t          = state();
    t.trip.impulse   = 0;
    t.trip.wheelHand = -1;
    if (t.trip.stow)
        return;
    if (t.hand < 0)
    {
        if (flatChanging())
            t.trip.returning = true;
        return;
    }
    t.trip.hand      = t.hand;
    t.trip.stow      = true;
    t.trip.returning = false;
    t.trip.last      = vr_gametime;
    t.open = t.strike = t.fire = false;
    lighterfx::clear(seat::currentCtx());
}
void flatStowThen(int impulse)
{
    flatStow();
    state().trip.impulse   = impulse;
    state().trip.wheelHand = -1;
}
void flatStowThenWheel(int hand, int key)
{
    flatStow();
    auto& trip     = state().trip;
    trip.impulse   = 0;
    trip.wheelHand = hand;
    trip.key       = key;
}
void flatSwap()
{
    auto& t = state();
    if (t.hand >= 0 && !t.trip.stow)
    {
        t.trip      = {};
        t.hand      = 1 - t.hand;
        t.swapGrace = vr_gametime + 0.35;
    }
}
// One strike per deliberate ignition attempt. Use the usual flame checks, so
// water and full coverage still extinguish it and never trigger a retry loop.
void flatStrike()
{
    auto& t = state();
    if (flatplay::active() && t.hand >= 0 && !flatChanging() && !t.fire && !t.strike)
    {
        t.open   = true;
        t.strike = true;
    }
}
void flatKey()
{
    if (!usable())
        return;
    if (heldHand() >= 0 || flatChanging())
    {
        flatStow();
        return;
    }
    for (int h : {HAND_OFF, HAND_MAIN})
        if (flathand::availableForGear(h))
        {
            state().trip      = {};
            state().trip.hand = h;
            state().trip.last = vr_gametime;
            return;
        }
}
void flatFrame()
{
    auto& t    = state();
    auto& trip = t.trip;
    if (trip.hand < 0)
        return;
    if (!usable() || vr_gametime < trip.last)
    {
        home();
        return;
    }
    const float step = static_cast<float>((vr_gametime - trip.last) / 0.135);
    trip.last        = vr_gametime;
    if (trip.returning)
    {
        trip.reach -= step;
        if (trip.reach <= 0.f)
        {
            // Let the server see a move with this hand free before a wheel pick.
            if (trip.wheelHand >= 0)
                client::forwardCommand(va("vr_wheel_pick %d %d", trip.wheelHand, trip.key));
            else if (trip.impulse)
                Cbuf_InsertText(va("impulse %d\n", trip.impulse));
            trip = {};
        }
        return;
    }
    trip.reach = za::clamp(trip.reach + step, 0.f, 1.f);
    if (trip.reach < 1.f)
        return;
    trip.returning = true;
    if (trip.stow)
    {
        const Trip back = trip;
        S_LocalSound("weapons/holster1.wav");
        home();
        trip = back;
    }
    else if (empty(trip.hand))
    {
        take(trip.hand);
        flip();
    }
}
void init()
{
    Cmd_AddCommand("vr_lighter_take", takeCommand);
    Cmd_AddCommand("vr_lighter_toggle", flip);
    Cmd_AddCommand("vr_lighter_info", info);
}
bool button(int h, bool grip, bool pressed)
{
    auto& t    = state();
    bool& took = t.consumed[h][grip ? 1 : 0];
    if (!pressed)
    {
        if (!took)
            return false;
        took = false;
        if (grip && held(h))
        {
            const auto&          game = hands::current();
            flashlight::BeltSlot slot{};
            const bool           docking = lighterpose::beltSlot(game, slot) &&
                                           magholster::returningToBelt(flashlight::beltRatio(slot, game.pos[h]));
            t.flight.release(h, t.at, t.rot, game.valid && !docking);
            if (t.flight.recall >= 0)
            {
                t.open = t.fire = t.strike = false;
                lighterfx::clear(seat::currentCtx());
            }
            t.hand  = -1;
            t.loose = true;
        }
        return true;
    }
    if (took)
        return true;
    const auto& s = hands::current();
    if (!usable() || !s.valid || key_dest != key_game)
        return false;
    if (held(h))
    {
        if (!grip)
            flip();
    }
    else if (!empty(h))
        return false;
    else if (grip && t.hand < 0 && flashlight::litFor(h))
        // The lamp is the one lit: a lighter flying home past the hand came nearer since the view that lit it, and took
        // the press (flash_grab_test.py m3_534).
        return false;
    else if (t.hand >= 0 || t.loose)
    {
        // Gripping the case transfers it. Trigger at the hinged lid operates it.
        const glm::vec3 lid = t.at + t.rot * (t.open ? glm::vec3{0.f, -1.45f, 0.6f} : glm::vec3{0.f, 0.f, 0.9f}) * scale();
        if (grip && t.loose ? !reachesLoose(s, h)
                            : glm::distance(s.pos[h], grip ? t.at : lid) > 0.105f * units::metresToUnits())
            return false;
        if (grip)
            take(h);
        else if (!t.loose)
            flip();
        else
            return false;
    }
    else
    {
        flashlight::BeltSlot slot{};
        if (!grip || !lighterpose::beltSlot(s, slot))
            return false;
        if (!reachesBelt(s, slot, h))
            return false;
        take(h);
    }
    took = true;
    return true;
}
// Evaluate both belt items against the same unposed hands and current lamp pose.
// The grip dispatch tries the lighter first, including ties in overlapping slots.
void updateHover(const hands::State& game)
{
    auto&                t = state();
    flashlight::BeltSlot slot{};
    const bool           ready  = t.hand < 0 && key_dest == key_game && game.valid && usable() && !flatplay::active();
    const bool           onBelt = ready && !t.loose && lighterpose::beltSlot(game, slot);
    for (int h = 0; h < 2; ++h)
    {
        const bool near = t.loose ? ready && reachesLoose(game, h) : onBelt && reachesBelt(game, slot, h);
        magholster::gearHover(h, near && empty(h), t.hover[h]);
    }
}
bool hovered(int hand)
{
    return state().hover[hand];
}
void update(const SeatStep&, const hands::State& s)
{
    auto& t = state();
    if (t.loose)
    {
        flashlight::BeltSlot belt{};
        if (!usable() || !lighterpose::beltSlot(s, belt) || !t.flight.step(belt.middle, belt.rot, 0.34f * scale(), false))
        {
            home();
            return;
        }
        t.at  = t.flight.at;
        t.rot = t.flight.rot;
    }
    else
    {
        if (t.hand < 0)
            return;
        const bool clear = empty(t.hand);
        if (clear)
            t.swapGrace = -1;
        if ((!clear && t.swapGrace < vr_gametime) || !lighterpose::pose(s, t.at, t.rot))
        {
            home();
            return;
        }
    }
    const float dt = static_cast<float>(za::clamp(vr_gametime - t.last, 0., 0.1));
    t.last         = vr_gametime;
    if (t.hand >= 0 && !flatplay::active())
    {
        // Tracked wrist velocity excludes artificial turn. Rearm only after the wrist settles.
        const float rate  = glm::degrees(glm::length(s.angVel[t.hand]));
        const float speed = za::max(90.f, vr_lighter_flick_speed.value);
        if (rate < speed * 0.4f && realtime - t.changed > 0.32)
            t.armed = true;
        if (t.armed && rate > speed && vr_lighter_flick.value && key_dest == key_game)
        {
            t.armed = false;
            flip();
        }
    }
    t.lid = za::clamp(t.lid + (t.open ? 1.f : -1.f) * dt / 0.115f, 0.f, 1.f);
    if (t.strike && frame() >= 5)
    {
        t.fire = true;
    }
}
void flame()
{
    auto& t = state();
    if (t.hand < 0 && !t.loose)
        return;
    if (t.fire)
    {
        const auto wick = t.at + t.rot * lighterpose::wickOffset * scale();
        t.fire = lighterfx::update(seat::currentCtx(), t.hand, wick, t.rot * glm::vec3{0.f, 0.f, 1.f}, scale());
        if (t.fire && t.strike)
        {
            vec3_t pos{wick.x, wick.y, wick.z};
            S_StartSoundPitch(cl.viewentity, 0, S_PrecacheSound("vr/torch_light.wav"), pos, 0.23f, 1.f, 1.45f);
        }
        t.strike = false;
    }
    if (!t.fire)
        lighterfx::clear(seat::currentCtx());
}
void writeMove(VrMove& m)
{
    const auto& t = state();
    if (t.hand < 0 && !t.loose)
        return;
    auto& l = m.lamp;
    l.flags |= VrDrawnLamp::lighterBit;
    l.lid        = static_cast<za::U8>(frame() | (t.fire ? VrDrawnLamp::burning : 0) |
                                       (t.loose               ? VrDrawnLamp::loose
                                        : t.hand == HAND_MAIN ? VrDrawnLamp::main
                                                              : 0));
    l.size16     = static_cast<za::U8>(scale() * 16.f);
    l.lighterAt  = t.at + (t.loose ? glm::vec3{0.f} : view::netDrawnShift(m.origin));
    l.lighterRot = t.rot;
}
} // namespace qvr::lighter
