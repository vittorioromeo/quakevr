#include "q_types.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vid.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "world.h"
#include "keys.h"
#include "host.h"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Round.hpp"
#include "vr_backend.hpp"
#include "vr_move.hpp"
#include "vr_lighter.hpp"
#include "vr_lighter_pose.hpp"
#include "vr_lighter_fx.hpp"
#include "vr_api_host.h"
#include "vr_flatplay.hpp"
#include "vr_flathand.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_main.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_server.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "cvars/vr_cvars_lighter.hpp"
#include "Zancle/Math/Clamp.hpp"

namespace qvr::lighter
{
namespace
{
struct State
{
    int       hand{-1};
    bool      open{}, fire{}, strike{}, armed{};
    bool      consumed[2][2]{};
    double    changed{-1}, last{-1};
    float     lid{};
    glm::vec3 at{};
    glm::quat rot{1.f, 0.f, 0.f, 0.f};
};
State& state()
{
    return seat::part<State>(seat::current(), seat::Part::Lighter);
}
bool empty(int h)
{
    const int slot = weapons::heldSlot(h);
    return (slot < 0 || slot == weapons::fistSlot()) && held::handEmpty(h) && !flashlight::holds(h);
}
void home()
{
    auto& t = state();
    t.hand  = -1;
    t.open = t.fire = t.strike = t.armed = false;
    t.lid                                = 0;
    lighterfx::clear();
}
void flip()
{
    auto& t = state();
    if (t.hand < 0 || realtime - t.changed < 0.16)
        return;
    t.open    = !t.open;
    t.changed = realtime;
    t.strike  = t.open;
    t.fire    = false;
    S_LocalSound(t.open ? "vr/gadget_click_on.wav" : "vr/gadget_click_off.wav");
}
void take(int h)
{
    auto& t   = state();
    t.hand    = h;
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
    if (enabled() && hands::current().valid && cl.stats[STAT_HEALTH] > 0 && empty(h))
        take(h);
    else
        Con_Printf("Lighter needs an empty hand.\n");
}
void info()
{
    const auto& t = state();
    const auto  p = t.at + t.rot * glm::vec3{0.f, -0.15f, 1.18f};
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
bool lit()
{
    return state().fire;
}
int frame()
{
    return static_cast<int>(state().lid * 8.f + 0.5f);
}
void reset()
{
    state() = State{};
    lighterfx::clear();
}
void flatKey()
{
    if (heldHand() >= 0)
    {
        home();
        return;
    }
    if (!enabled() || cl.stats[STAT_HEALTH] <= 0 || cl.intermission)
        return;
    for (int h : {HAND_OFF, HAND_MAIN})
        if (flathand::free(h) && empty(h))
        {
            take(h);
            flip();
            return;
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
            home();
        return true;
    }
    if (took)
        return true;
    const auto& s = hands::current();
    if (!enabled() || !s.valid || key_dest != key_game || cl.stats[STAT_HEALTH] <= 0 || cl.intermission)
        return false;
    if (held(h))
    {
        if (!grip)
            flip();
    }
    else if (!empty(h))
        return false;
    else if (t.hand >= 0)
    {
        // A deliberate pinch at the lid, distinct from simply smothering the flame.
        const glm::vec3 lid = t.at + t.rot * (t.open ? glm::vec3{0.f, -1.45f, 0.6f} : glm::vec3{0.f, 0.f, 0.9f});
        if (glm::distance(s.pos[h], lid) > 0.105f * units::metresToUnits())
            return false;
        flip();
    }
    else
    {
        flashlight::BeltSlot slot{};
        if (!grip || !lighterpose::beltSlot(s, slot))
            return false;
        const float d = lighterpose::beltRatio(slot, s.pos[h]);
        if (d > 1.f || d > flashlight::reachRatio(s, h))
            return false;
        take(h);
    }
    took = true;
    return true;
}
void update(const hands::State& s)
{
    auto& t = state();
    if (t.hand < 0)
        return;
    if (!empty(t.hand) || !lighterpose::pose(s, t.at, t.rot))
    {
        home();
        return;
    }
    const float dt = static_cast<float>(za::clamp(vr_gametime - t.last, 0., 0.1));
    t.last         = vr_gametime;
    // Tracked wrist velocity excludes artificial turn. Rearm only after the wrist settles.
    const float rate  = glm::degrees(glm::length(s.angVel[t.hand]));
    const float speed = za::max(90.f, vr_lighter_flick_speed.value);
    if (rate < speed * 0.4f && realtime - t.changed > 0.32)
        t.armed = true;
    if (t.armed && rate > speed && vr_lighter_flick.value && key_dest == key_game && !flatplay::active())
    {
        t.armed = false;
        flip();
    }
    t.lid = za::clamp(t.lid + (t.open ? 1.f : -1.f) * dt / 0.115f, 0.f, 1.f);
    if (t.strike && frame() >= 5)
    {
        t.fire   = true;
        t.strike = false;
    }
}
void flame()
{
    auto& t = state();
    if (t.hand < 0)
        return;
    if (t.fire)
        t.fire = lighterfx::update(t.hand, t.at + t.rot * glm::vec3{0.f, -0.15f, 1.18f}, t.rot * glm::vec3{0.f, 0.f, 1.f});
    if (!t.fire)
        lighterfx::clear();
}
void writeMove(VrMove& m)
{
    const auto& t = state();
    if (t.hand < 0)
        return;
    auto& h = m.drawn[t.hand];
    h.flags |= VrDrawnHand::weaponBit | VrDrawnHand::lighterBit;
    h.weaponModel  = 0;
    h.weaponSkin   = t.fire ? 1 : 0;
    h.weaponFrame  = static_cast<za::U8>(frame());
    h.weaponOrigin = t.at + view::netDrawnShift(m.origin);
    held::anglesFromAxes(glm::mat3_cast(t.rot), &h.weaponAngles.x, false);
}
// Only the fuse query accepts this small flame. Never publish it to the general heat-source list.
bool touchesFuse(const glm::vec3& a, const glm::vec3& b)
{
    for (int i = 0; i < svs.maxclients; ++i)
    {
        auto& c = svs.clients[i];
        if (!c.active || !c.spawned || !c.edict || c.edict->v.health <= 0)
            continue;
        const auto* m = server::clientMove(c.edict);
        if (!m)
            continue;
        for (int j = 0; j < 2; ++j)
        {
            const auto& h = m->drawn[j];
            if (!(h.flags & VrDrawnHand::lighterBit) || !h.weaponSkin || h.weaponFrame < 5 || h.weaponFrame > 8 ||
                !(m->buttons & (j ? protocol::QVR_BUTTON_MAINHANDBUSY : protocol::QVR_BUTTON_OFFHANDBUSY)))
                continue;
            const auto axes = held::axesFromAngles(&h.weaponAngles.x, false);
            glm::vec3  p    = h.weaponOrigin + axes * glm::vec3{0.f, -0.15f, 1.18f} + glm::vec3{0.f, 0.f, 0.45f};
            const auto d    = b - a;
            glm::vec3  q    = a + d * za::clamp(glm::dot(p - a, d) / za::max(0.001f, glm::dot(d, d)), 0.f, 1.f);
            if (!(glm::distance(p, q) < 1.45f && glm::distance(p, m->hands[j].pos) < 10.f))
                continue;
            const auto tr = SV_Move(&p.x, vec3_origin, vec3_origin, &q.x, MOVE_NOMONSTERS, c.edict);
            if (!tr.startsolid && tr.fraction == 1.f)
                return true;
        }
    }
    return false;
}
} // namespace qvr::lighter
