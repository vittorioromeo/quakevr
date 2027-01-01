// vr_fgfx.cpp -- see vr_fgfx.hpp.

#include "vr_fgfx.hpp"
#include "vr_foegrab.hpp"
#include "vr_geom.hpp"
#include "cvar_type.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include "console.h"
#include "render.h"
#include "client.h"
#include "host.h"
#include "vr_color.hpp"
#include "vr_hands.hpp"
#include "vr_portals.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter.hpp"
#include "vr_grip.hpp"
#include "vr_held.hpp"
#include "vr_hue.hpp"
#include "vr_lines.hpp"
#include "vr_hotblade.hpp"
#include "vr_meleehud.hpp"
#include "vr_menu.hpp"
#include "vr_mpavatar.hpp"
#include "vr_playercolour.hpp"
#include "vr_particles.hpp"
#include "vr_protocol.hpp"
#include "vr_weapons.hpp"
#include "vr_toolgun.hpp"
#include "vr_view.hpp"

#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_render.h"


namespace qvr::fgfx
{
namespace
{

enum FgfxState : int
{
    None,
    Aimed,
    Locked,
    Flying
};

struct Target
{
    int ent{0};
    int state{None};
};

// By seat (CL_SeatIndex): each player's own aim.
ankerl::unordered_dense::map<int, float> glows[MAX_SPLITSEATS]; // entity -> current glow
double                                   lastTime[MAX_SPLITSEATS]{-1.0, -1.0, -1.0, -1.0};

// Flatscreen play (vr_flatplay.cpp) has no UI pass to draw the eyes' glow lines in: its beams go into the scene's
// translucent pass instead (lines::sceneGlow), the same beams, tendril and trail as in the headset.
bool flatPass = false;

// (mpsync) Another player's beams are drawn in his colour (playercolour::slotColour), not this client's: tint's while set.
const playercolour::Colour* tintOf = nullptr; // seat-shared: set and cleared within one queueOthers call

void beam(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& ca, const glm::vec4& cb)
{
    (flatPass ? lines::sceneGlow : lines::glow)(a, b, width, ca, cb);
}

void beamPoint(const glm::vec3& p, float size, const glm::vec4& c)
{
    if (flatPass)
    {
        lines::sceneGlow(p, p + glm::vec3{0.f, 0.f, size * 0.1f}, size, c, c);
        return;
    }
    lines::glowPoint(p, size, c);
}

[[nodiscard]] int statOf(int stat)
{
    return cl.stats[stat];
}

[[nodiscard]] Target target(int stat)
{
    const int v = statOf(stat);
    return {v >> 2, v & 3};
}

[[nodiscard]] bool valid(int ent)
{
    return ent > 0 && ent < cl.num_entities && cl_entities[ent].model;
}

[[nodiscard]] const entity_t& entityOf(int ent)
{
    return cl_entities[ent];
}

// Where the force grab takes an entity, as the QC's forcegrabpoint: a weapon by its handle (its origin:
// weapons::heldAtOrigin), anything else by its middle as drawn (its model's box, turned with it, with the networked
// scale and offset: dropped backpacks are drawn well off their origin).
[[nodiscard]] glm::vec3 centre(int ent)
{
    const entity_t& e = entityOf(ent);
    if (weapons::heldAtOrigin(e.model))
    {
        return {e.origin[0], e.origin[1], e.origin[2]};
    }
    return held::drawnCentre(ent);
}

// The effects' colours: the force grab's hue (vr_forcegrab_hue; by default the player's,
// vr_player_hue: vr_hue.hpp) at each part's own saturation and brightness (made in blue, 215), the
// saturation times vr_forcegrab_saturation (and vr_player_saturation while the hue is the
// player's). Hues of the same brightness are not as bright to the eye (green far more than blue):
// half the difference in luminance with the blue as made is taken back, so every hue, paler or
// not, glows about as much.
[[nodiscard]] glm::vec3 tint(float saturation, float value)
{
    const glm::vec3 c    = tintOf ? hue::shade(tintOf->hue, saturation, value, tintOf->saturation, tintOf->lightness)
                                  : hue::color(vr_forcegrab_hue, vr_forcegrab_saturation, saturation, value);
    const glm::vec3 blue = hsv(215.f, saturation, value);
    const glm::vec3 luma{0.2126f, 0.7152f, 0.0722f};
    const float     l    = glm::dot(c, luma);
    const float     want = glm::dot(blue, luma);
    return l > 1e-4f ? c * za::clamp(za::sqrt(want / l), 0.6f, 1.6f) : c;
}

[[nodiscard]] glm::vec4 tint(float saturation, float value, float alpha)
{
    return glm::vec4{tint(saturation, value), alpha};
}

// A small hash noise, -1..1 (unsigned arithmetic: the keys and the hash wrap).
[[nodiscard]] float noise(unsigned a, unsigned b)
{
    unsigned h = a * 73856093u ^ b * 19349663u;
    h          = (h ^ (h >> 13)) * 1274126177u;
    return static_cast<float>(h & 0xFFFF) / 32767.5f - 1.f;
}

// A crackling tendril from `a` to `b`: jittered segments, redrawn a few dozen times a second, a
// bright core inside a wide soft glow, bulging in the middle.
void tendril(const glm::vec3& a, const glm::vec3& b, float strength, int seed)
{
    const glm::vec3 d   = b - a;
    const float     len = glm::length(d);
    if (len < 1.f)
    {
        return;
    }
    const glm::vec3 dir   = d / len;
    const glm::vec3 side1 = glm::normalize(
        glm::cross(dir, za::fabs(dir.z) < 0.9f ? glm::vec3{0, 0, 1} : glm::vec3{1, 0, 0}));
    const glm::vec3 side2     = glm::cross(dir, side1);
    const glm::vec4 haloColor = tint(0.83f, 0.9f, 1.f);
    const glm::vec4 coreColor = tint(0.3f, 1.f, 1.f);

    const unsigned tick      = static_cast<unsigned>(static_cast<int>(realtime * 24.0));
    const unsigned key       = static_cast<unsigned>(seed);
    const int      segments  = za::clamp(static_cast<int>(len / 6.f), 6, 24);
    const float    amplitude = za::min(4.f, len * 0.06f);
    for (int strand = 0; strand < 2; strand++)
    {
        glm::vec3 prev = a;
        for (int i = 1; i <= segments; i++)
        {
            const float t     = static_cast<float>(i) / segments;
            const float bulge = za::sin(t * 3.14159265f) * amplitude * (strand == 0 ? 1.f : 0.6f);
            glm::vec3   p     = a + d * t;
            if (i < segments)
            {
                const unsigned k = static_cast<unsigned>(strand), n = static_cast<unsigned>(i);
                p += side1 * (noise(tick + key * 31u + k * 7u, n) * bulge) +
                     side2 * (noise(tick + key * 17u + k * 3u, n + 97u) * bulge);
            }
            const float     fade = strength * (strand == 0 ? 1.f : 0.5f);
            const glm::vec4 halo = haloColor * (0.22f * fade);
            const glm::vec4 core = coreColor * (0.9f * fade);
            beam(prev, p, 1.4f, halo, halo);
            beam(prev, p, 0.35f, core, core);
            prev = p;
        }
    }
    beamPoint(a, 2.5f * strength, tint(0.6f, 1.f, 1.f) * (0.5f * strength));
}

// While the menu's colour settings that the force grab takes are selected: a tendril from the off
// hand, to see the colour as it is set.
void previewInMenu(const hands::State& s)
{
    const cvar_t* selected = menu::selectedSetting();
    const bool    colour   = selected == &vr_player_hue || selected == &vr_player_saturation ||
                             selected == &vr_player_lightness || selected == &vr_forcegrab_hue ||
                             selected == &vr_forcegrab_saturation;
    if (!s.valid || !colour)
    {
        return;
    }
    const int       hand  = 0; // the off hand (the main one points at the menu)
    const glm::vec3 fwd   = hands::forward(s.rot[hand]);
    const glm::vec3 palm  = palmOrigin(s, hand);
    const float     pulse = 0.85f + 0.15f * static_cast<float>(za::sin(realtime * 17.0));
    tendril(palm, palm + fwd * 28.f, pulse, 4242);
}

// mpsync (his item 1: the force grab's effect was only its own player's): every other player's force grab as his avatar
// has it (mpavatar::Avatar::forceGrab, the server's, as your STAT_QVR_FG*), from his copy's hand as drawn to its target,
// the beam or tendril yours are, in his colour. Flat-screen players' aims draw none (as yours: the outline alone).
void queueOthers()
{
    if (cl.maxclients <= 1)
    {
        return;
    }
    for (int ent = 1; ent <= za::min(cl.maxclients, MAX_SCOREBOARD); ent++)
    {
        const mpavatar::Avatar* a = ent == cl.viewentity ? nullptr : mpavatar::of(ent);
        glm::vec3               body{0.f}, hand[2]{};
        int                     frame = 0;
        if (!a || !a->valid || (!a->forceGrab[0] && !a->forceGrab[1]) || !mpavatar::drawnPlaces(ent, body, hand, frame))
        {
            continue;
        }
        playercolour::Colour colour;
        const bool           coloured = playercolour::slotColour(ent - 1, colour);
        tintOf                        = coloured ? &colour : nullptr;
        for (int h = 0; h < 2; h++)
        {
            const Target t{a->forceGrab[h] >> 2, a->forceGrab[h] & 3};
            if (t.state == None || !valid(t.ent))
            {
                continue;
            }
            const glm::vec3 to = centre(t.ent);
            if (t.state == Aimed)
            {
                if (!a->flat)
                {
                    const glm::vec4 beam = tint(0.7f, 1.f, 1.f);
                    fgfx::beam(hand[h], to, 0.3f, beam * 0.18f, beam * 0.03f);
                }
                continue;
            }
            const float pulse = 0.85f + 0.15f * static_cast<float>(za::sin(realtime * 17.0));
            tendril(hand[h], to, (t.state == Flying ? 1.f : 0.75f) * pulse, t.ent + h * 1000 + ent * 7919);
        }
        tintOf = nullptr;
    }
}

} // namespace

void queue(const hands::State& s, bool flat)
{
    flatPass         = flat;
    auto&        own = glows[CL_SeatIndex()];
    double&      was = lastTime[CL_SeatIndex()];
    const double now = cl.time;
    const float  dt  = was < 0.0 ? 0.f : static_cast<float>(za::clamp(now - was, 0.0, 0.1));
    was              = now;

    // The glows fade towards each hand's target: aimed at, softly; locked on or flying, fully.
    Target targets[2] = {target(protocol::STAT_QVR_FGOFF), target(protocol::STAT_QVR_FGMAIN)};
    // A hand holding the flashlight does not force grab (the server is told; this spares the
    // round trip).
    for (int hand = 0; hand < 2; hand++)
    {
        if (lighter::held(hand) || flashlight::holds(hand) ||
            (flat && targets[hand].state == Aimed && !vr_flat_grab_preview.value))
        {
            targets[hand] = Target{};
        }
    }
    const auto wanted = [](const Target& t) { return t.state != None && valid(t.ent); };
    const auto goalOf = [&](int ent)
    {
        float goal = 0.f;
        for (const Target& t : targets)
        {
            if (t.ent == ent && wanted(t))
            {
                goal = za::max(goal, t.state == Aimed ? 0.55f : 1.f);
            }
        }
        return goal;
    };
    for (const Target& t : targets)
    {
        if (wanted(t))
        {
            own.try_emplace(t.ent, 0.f);
        }
    }
    const float k = 1.f - za::exp(-dt * 8.f);
    for (auto it = own.begin(); it != own.end();)
    {
        const float goal = goalOf(it->first);
        it->second += (goal - it->second) * k;
        if (goal == 0.f && it->second < 0.01f)
        {
            it = own.erase(it);
        }
        else
        {
            ++it;
        }
    }

    if (vr_forcegrab_fx.value)
    {
        queueOthers(); // (mpsync: the other players' beams)
    }
    // The beams, from the palm.
    if (!s.valid || !vr_forcegrab_fx.value)
    {
        return;
    }
    previewInMenu(s);
    for (int hand = 0; hand < 2; hand++)
    {
        const Target& t = targets[hand];
        if (!wanted(t))
        {
            continue;
        }
        const glm::vec3 palm = palmOrigin(s, hand);
        // To where it is seen from the hand: through a teleporter, its image behind the gate's surface (the beam is
        // drawn over the scene, so it goes on into the gate to the thing seen there), not its place in the room beyond.
        const glm::vec3 to = portals::pullImageSeen(palm, centre(t.ent));
        if (vr_portals_debug_split.value != 0.f)
        {
            Con_Printf("force grab beam: hand %d ent %d to %.1f %.1f %.1f (its middle %.1f %.1f %.1f)\n",
                       hand,
                       t.ent,
                       to.x,
                       to.y,
                       to.z,
                       centre(t.ent).x,
                       centre(t.ent).y,
                       centre(t.ent).z);
        }
        if (t.state == Aimed)
        {
            if (flat)
            {
                continue; // (flatscreen play's preview: the outline alone; no hand points, the free one hangs)
            }
            const glm::vec4 beam = tint(0.7f, 1.f, 1.f);
            fgfx::beam(palm, to, 0.3f, beam * 0.18f, beam * 0.03f);
            continue;
        }
        const float pulse = 0.85f + 0.15f * static_cast<float>(za::sin(realtime * 17.0));
        tendril(palm, to, (t.state == Flying ? 1.f : 0.75f) * pulse, t.ent + hand * 1000);
        if (t.state == Flying && dt > 0.f)
        {
            particles::spawn(to, glm::vec3{0.f}, particles::Preset::ForceGrabTrail, 2);
        }
    }
}

float entityGlow(const entity_t* e)
{
    const auto& own = glows[CL_SeatIndex()];
    if (!e || e < cl_entities || e >= cl_entities + cl.num_entities || own.empty())
    {
        return 0.f;
    }
    const auto it = own.find(static_cast<int>(e - cl_entities));
    if (it == own.end())
    {
        return 0.f;
    }
    const float breathe = 0.88f + 0.12f * static_cast<float>(za::sin(realtime * 4.0));
    return za::clamp(it->second * breathe * vr_forcegrab_outline.value, 0.f, 1.f);
}

glm::vec3 glowColor()
{
    return tint(0.65f, 1.f);
}

// What the server sends of hand `hand`, a force grab's or H's reach (state None). False: nothing.
static bool sentTarget(int hand, int& ent, int& state, glm::vec3& at)
{
    if (hand < 0 || hand > 1 || cls.state != ca_connected)
    {
        return false;
    }
    const Target t = target(hand == 1 ? protocol::STAT_QVR_FGMAIN : protocol::STAT_QVR_FGOFF);
    if (!valid(t.ent))
    {
        return false;
    }
    ent   = t.ent;
    state = t.state;
    at    = centre(t.ent);
    return true;
}

bool handTarget(int hand, int& ent, int& state, glm::vec3& at)
{
    return sentTarget(hand, ent, state, at) && state != None;
}

bool reachSpot(int hand, glm::vec3& at)
{
    if (hand < 0 || hand > 1 || foegrab::holding(hand))
    {
        return false;
    }
    const int       first = hand == 1 ? protocol::STAT_QVR_FOEGRABMAINX : protocol::STAT_QVR_FOEGRABOFFX;
    const glm::vec3 spot{static_cast<float>(statOf(first)),
                         static_cast<float>(statOf(first + 1)),
                         static_cast<float>(statOf(first + 2))};
    if (spot == glm::vec3{0.f})
    {
        return false;
    }
    at = spot / foegrab::statScale;
    return true;
}

bool reachTarget(int hand, int& ent, glm::vec3& at)
{
    int state = None;
    if (!sentTarget(hand, ent, state, at) || state != None)
    {
        return false;
    }
    (void)reachSpot(hand, at); // (a living enemy: the spot on it, not its middle)
    return true;
}

bool placeOf(int ent, glm::vec3& pos, glm::quat& rot)
{
    if (!valid(ent))
    {
        return false;
    }
    const entity_t& e = entityOf(ent);
    pos               = geom::vec(e.origin);
    rot               = glm::quat_cast(held::axesFromAngles(e.angles, e.model->type == mod_brush));
    return true;
}

glm::vec3 setOffFrom(int ent)
{
    const entity_t& e = entityOf(ent);
    return centre(ent) + geom::vec(e.msg_origins[1]) - geom::vec(e.origin);
}

glm::vec3 palmOrigin(const hands::State& s, int hand)
{
    // The palm's middle (the empty jointed hand's, as drawn), moved vr_forcegrab_fx_along towards the fingers (the
    // hand's forward, off the palm's normal) and vr_forcegrab_fx_out out of the palm (his VR note 2026-11-10: it began
    // near the fingertips; the palm, or between it and the fingers on the palm's side, looks better).
    const grip::HandFrame f     = grip::handFrame(hand, hand == 0, true);
    glm::vec3             n     = glm::length(f.palmNormal) > 1e-3f ? glm::normalize(f.palmNormal)
                                                                    : glm::vec3{0.f, hand == 0 ? -1.f : 1.f, 0.f};
    glm::vec3             along = glm::vec3{1.f, 0.f, 0.f} - n * n.x;
    along                       = glm::length(along) > 1e-3f ? glm::normalize(along) : glm::vec3{1.f, 0.f, 0.f};
    glm::vec3 fwd, right, up;
    hands::angleVectors(s.rot[hand], fwd, right, up);
    const glm::mat3 axes{fwd, -right, up}; // the hand's frame: forward, left, up
    const float     a = za::clamp(vr_forcegrab_fx_along.value, -10.f, 10.f);
    const float     o = za::clamp(vr_forcegrab_fx_out.value, -10.f, 10.f);
    return hands::palmPoint(s, hand) + axes * (along * a + n * o);
}

} // namespace qvr::fgfx

extern "C" float VR_EntityGlow(const entity_t* e)
{
    // The toolgun's target (vr_toolgun.cpp: its hue's, or 2..3 red: the remover's), else the force grab's (in the
    // player's hue, +), else the counter glow (gold, -: vr_meleehud.cpp), else an incandescent blade's (4 and over: its
    // colour and strength coded, vr_hotblade.cpp entityGlow), else a power-up's on your hands and body (under -2: its
    // colour and strength coded, vr_view.cpp powerupGlow).
    // (A glowing blade's heat comes first: aiming at a dropped hot blade must not hide that it is incandescent.)
    const float hotFirst = qvr::hotblade::entityGlow(e);
    if (hotFirst != 0.f)
    {
        return hotFirst;
    }
    const float t = qvr::toolgun::entityGlow(e);
    if (t != 0.f)
    {
        return t;
    }
    const float g = qvr::fgfx::entityGlow(e);
    if (g > 0.f)
    {
        return g;
    }
    const float counter = qvr::meleehud::entityGlow(e);
    if (counter > 0.f)
    {
        return -counter;
    }
    return qvr::view::powerupGlow(e);
}

extern "C" void VR_EntityGlowColor(float rgb[3])
{
    const glm::vec3 c = qvr::fgfx::glowColor();
    rgb[0]            = c.r;
    rgb[1]            = c.g;
    rgb[2]            = c.b;
}
