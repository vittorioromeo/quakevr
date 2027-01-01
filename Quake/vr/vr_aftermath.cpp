// Nothing here can open a hole, launch a damaging projectile or affect a gameplay RNG.
// A short queue of mouths drives the existing shared particle pool. One probe per delayed
// flake finds a surviving edge in the *current* world. A later blast can remove that edge.
#include "vr_aftermath.hpp"
#include "q_types.h"
#include "common.h"
#include "mathlib.h"
#include "client.h"
#include "render.h"
#include "gl_model.h"
#include "vr_blastkinds.hpp"
#include "vr_carve_view.hpp"
#include "vr_client_scene.hpp"
#include "vr_decals.hpp"
#include "vr_geom.hpp"
#include "vr_particles.hpp"
#include "vr_physsound_client.hpp"
#include "vr_random.hpp"
#include "vr_rubble.hpp"
#include "vr_trace_client.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

namespace qvr::aftermath
{
namespace
{
using blastcarve::Material;
using Particle           = particles::GunParticle;
constexpr int   capacity = 24;
constexpr float times[]  = {0.03f, 0.18f, 0.39f, 0.63f, 1.1f, 1.8f, 2.7f, 4.2f, 7.6f};
struct Mouth
{
    carveview::Burst hit;
    Material         material{};
    glm::vec3        tint{}, u{}, v{};
    double           born{}, due{};
    int              phase{};
    bool             on{};

    float random(float low, float high)
    {
        return vrand::xorshiftRange(hit.seed, low, high);
    }

    [[nodiscard]] glm::vec3 side(float angle) const
    {
        return u * glm::cos(angle) + v * glm::sin(angle);
    }
};
struct State
{
    Mouth    mouths[capacity];
    Activity counts;
    int      cursor{}, first{}, active{};
    double   sounded{-1.0};
};
mem::ClientScene<State> scene{"crater effects"};

// Lit dust responds to the same lights as the rest of the smoke, including a moving flashlight.
void dust(Mouth& m, const glm::vec3& at, int count, float strength)
{
    const auto& h = m.hit;
    if (m.material == Material::Glass || m.material == Material::Metal)
        count = (count + 2) / 3;
    const float r = za::clamp(h.radius * 0.14f, 1.6f, 8.f);
    for (int i = 0; i < count; ++i)
    {
        const auto side = m.side(m.random(0.f, 6.283185f));
        Particle   g;
        g.kind    = Particle::Dust;
        g.org     = at + side * (h.radius * m.random(0.06f, 0.62f) * strength) + h.normal * 1.2f;
        g.vel     = h.normal * m.random(18.f, 66.f) * strength + side * m.random(6.f, 29.f) * strength;
        g.color   = glm::vec4{m.tint * m.random(0.82f, 1.16f), strength * m.random(0.38f, 0.63f)};
        g.scale   = r * m.random(0.7f, 1.3f);
        g.grow    = 5.f + r * 2.1f;
        g.life    = m.random(0.52f, 1.18f);
        g.drag    = 2.8f;
        g.gravity = 0.035f;
        g.turb    = 12.f;
        g.fadeIn  = 0.045f;
        if (!particles::gunParticle(g))
            break;
    }
}

bool edge(Mouth& m, float angle, glm::vec3& at)
{
    const auto& h    = m.hit;
    const auto  from = h.at - h.normal * 1.15f;
    const auto  tr   = worldtrace::move(from, {}, {}, from + m.side(angle) * (h.radius * 2.f + 3.f), MOVE_NOMONSTERS);
    if (!tr || tr->startsolid || tr->fraction >= 1.f)
        return false;
    at = geom::vec(tr->endpos) + h.normal * 1.8f;
    return true;
}

void heat(Mouth& m, const glm::vec3& at, float intensity)
{
    // An amber edge lasts beyond its white-hot core. No dynamic light per fragment.
    Particle g;
    g.kind  = Particle::Glow;
    g.org   = at;
    g.scale = za::clamp(m.hit.radius * m.random(0.95f, 1.35f), 2.3f, 8.f);
    g.color = {1.f, 0.24f, 0.026f, 0.58f * intensity};
    g.life  = m.random(0.65f, 1.65f);
    if (particles::gunParticle(g))
        ++scene.get().counts.glows;
    g.color = {1.f, 0.73f, 0.28f, intensity * 0.74f};
    g.life  = 0.25f;
    g.scale *= 0.51f;
    (void)particles::gunParticle(g);
}

void first(Mouth& m)
{
    const auto& h     = m.hit;
    const bool  glass = m.material == Material::Glass;
    const bool  metal = m.material == Material::Metal;
    const bool  blast = h.effect == carveview::Effect::Blast;
    if (glass || blast || h.hot())
    {
        if (decals::fracture(h.at, h.normal, h.radius, glass, blast, m.born))
            ++(glass ? scene.get().counts.cracks : scene.get().counts.scorches);
    }
    if (glass)
        (void)particles::spawn(h.at + h.normal * 2.f, h.normal, particles::Preset::GlassShards, 16);
    if (metal || h.hot())
    {
        const auto at = h.at + h.normal * 2.f;
        (void)particles::spawn(at, h.normal, h.hot() ? particles::Preset::ElectricSparks : particles::Preset::ContactSparks, 12);
    }
    if (h.hot() || (metal && blast))
    {
        const float turn = m.random(0.f, 6.28f);
        glm::vec3   previous{}, start{};
        bool        have = false, close = false;
        for (int i = 0; i <= 6; ++i)
        {
            glm::vec3  p     = start;
            const bool found = i == 6 ? close : edge(m, turn + i * 1.0472f + m.random(-0.15f, 0.15f), p);
            if (i == 0)
            {
                close = found;
                start = p;
            }
            if (found && have && glm::distance(p, previous) < 14.f)
                heat(m, glm::mix(p, previous, 0.5f), m.random(0.56f, 1.f));
            if (found && i < 6)
                heat(m, p, m.random(0.55f, 1.f));
            previous = p;
            have     = found;
        }
    }
}

void event(Mouth& m, double now)
{
    auto& state = scene.get();
    ++state.counts.wakes;
    auto& h = m.hit;
    if (m.phase == 0)
    {
        first(m);
        return;
    }
    const bool glass = m.material == Material::Glass;
    if (m.phase <= 2 && !glass)
    {
        // Stagger a handful of samples across two existing wakes. Use the actual rim, including
        // previous cuts, rather than a circular mask. No new geometry or per-frame tracking.
        if (h.radius >= 6.f && h.effect != carveview::Effect::Drill && vr_decals.value && vr_decal_carve.value)
        {
            const int n = h.radius >= 16.f ? 4 : 2;
            for (int i = 0; i < n; ++i)
            {
                const float a = (2 * i + m.phase + m.random(-0.45f, 0.45f)) * (3.141593f / n);
                glm::vec3   p;
                if (edge(m, a, p))
                    decals::rimChip(p - h.normal * 0.65f,
                                    h.normal,
                                    m.side(a),
                                    za::clamp(h.radius * m.random(0.27f, 0.52f), 2.f, 10.f));
            }
        }
        dust(m, h.at, 3, 0.57f);
        return;
    }
    glm::vec3 at;
    if (!edge(m, m.random(0.18f, 2.96f), at))
        return;
    if (m.phase <= 6)
    {
        const auto velocity = h.normal * m.random(8.f, 36.f) + glm::vec3{0.f, 0.f, -m.random(12.f, 45.f)};
        const auto size     = m.random(0.15f, 0.37f) * za::clamp(h.radius / 18.f, 0.6f, 1.2f);
        rubble::fling(h.texture, at, velocity, size, h.seed);
        ++state.counts.flakes;
        if (glass)
            (void)particles::spawn(at, h.normal, particles::Preset::GlassShards, 4);
        if (h.hot() && m.phase == 3)
            (void)particles::spawn(at, h.normal, particles::Preset::ElectricSparks, 4);
    }
    else if (now - state.sounded > 0.45 && vr_geomod_rubble_sound.value > 0.f)
    {
        state.sounded = now;
        physsound::localImpact(physsound::materialOfTexture(h.texture),
                               0,
                               at,
                               vr_geomod_rubble_sound.value * 0.28f,
                               m.random(0.86f, 1.18f));
        ++state.counts.sounds;
    }
    dust(m, at, 2, 0.37f);
}

// A blast doesn't transmit a second position. Find the first air behind the original BSP,
// then require the live collision world to be open all the way to it. Never guess a back
// face for a blind crater, sky, or a submodel with no backing BSP.
bool otherSide(const carveview::Burst& h, qmodel_t* map, glm::vec3& exit)
{
    const auto solid = [&](float distance)
    {
        glm::vec3 q = h.at - h.normal * distance;
        return Mod_PointInLeaf(&q.x, map)->contents == CONTENTS_SOLID;
    };
    if (!solid(1.f))
        return false;
    const int limit = static_cast<int>(za::min(144.f, h.radius * 1.4f));
    for (int step = 3; step <= limit; step += 4)
    {
        const float d = static_cast<float>(step);
        if (solid(d))
            continue;
        exit          = h.at - h.normal * d;
        const auto tr = worldtrace::move(h.at + h.normal, {}, {}, exit, MOVE_NOMONSTERS);
        return tr && !tr->startsolid && !tr->allsolid && tr->fraction == 1.f;
    }
    return false;
}

void start(const carveview::Burst& h, Material material, const glm::vec3& tint, double now)
{
    auto&  state = scene.get();
    Mouth& m     = state.mouths[state.cursor];
    state.cursor = (state.cursor + 1) % capacity;
    ++state.counts.mouths;
    m.hit = h;
    m.hit.seed |= 1u;
    m.material         = material;
    m.tint             = tint;
    const glm::vec3 up = glm::abs(h.normal.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
    m.u                = glm::normalize(glm::cross(up, h.normal));
    m.v                = glm::cross(h.normal, m.u);
    m.phase            = 0;
    m.born             = now;
    m.due              = now + times[0];
    if (!m.on)
        ++state.active;
    m.on = true;
    dust(m, h.at, za::clamp(static_cast<int>(h.radius * 0.66f), 4, 34), 1.f);
}
} // namespace

void begin(const carveview::Burst& hit, const client_state_s& client)
{
    if (!client.worldmodel || !vr_geomod_aftermath.value || hit.radius < 1.f)
        return;
    const auto material = blastcarve::materialOf(hit.texture);
    glm::vec3  tint{0.53f};
    (void)rubble::colourOf(hit.texture, tint);
    const auto powder = material == Material::Wood || material == Material::Dirt
                            ? glm::vec3{0.90f, 0.72f, 0.49f}
                            : glm::vec3{0.79f, 0.79f, 0.78f};
    tint              = glm::mix(tint, powder, 0.43f);
    start(hit, material, tint, client.time);
    auto back = hit;
    if (hit.through())
    {
        back.at = hit.tip;
        back.radius *= 1.4f;
    }
    else if (hit.effect == carveview::Effect::Blast && otherSide(hit, client.worldmodel, back.at))
    {
        back.radius *= 0.7f;
    }
    else
    {
        return;
    }
    back.normal = -hit.normal;
    back.seed ^= 0x7f4a7c15u;
    start(back, material, tint, client.time);
}

void step(double now)
{
    auto& state = scene.get();
    // Round robin keeps sustained automatic fire from starving earlier impacts. No catch-up
    // loop after a pause or a slow frame. A maximum of two scheduled events per world step.
    int budget = 2;
    for (int i = 0; i < capacity && budget && state.active; ++i)
    {
        Mouth& m    = state.mouths[state.first];
        state.first = (state.first + 1) % capacity;
        if (!m.on)
            continue;
        if (!vr_geomod_aftermath.value || !vr_geomod_rubble.value || now < m.born || now > m.born + 10.0)
        {
            m.on = false;
            --state.active;
            continue;
        }
        if (now < m.due)
            continue;
        event(m, now);
        --budget;
        const bool small  = m.hit.radius < 8.f && m.material != Material::Glass;
        const int  phases = small ? 4 : static_cast<int>(sizeof(times) / sizeof(*times));
        if (++m.phase >= phases)
        {
            m.on = false;
            --state.active;
        }
        else
        {
            m.due = m.born + times[m.phase] * m.random(0.94f, 1.09f);
        }
    }
}

Activity activity()
{
    return scene.get().counts;
}

void clear()
{
    scene.clear();
}
} // namespace qvr::aftermath
