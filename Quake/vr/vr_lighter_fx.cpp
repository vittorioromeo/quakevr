// vr_lighter_fx.cpp -- a small flame drawn at the wick. The core writes depth, with a warmer, translucent
// envelope around it. Breath and movement bend the flame more towards its tip.

#include "vr_lighter_fx.hpp"

#include "q_types.h"
#include "q_limits.h"
#include "bspfile.h"
#include "cvar.h"
#include "protocol.h"
#include "client.h"
#include "host.h"
#include "gl_model.h"
#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "tunables/vr_tunables_grass.hpp"
#include "vr_amb_moss.hpp"
#include "vr_amb_webs.hpp"
#include "vr_client.hpp"
#include "vr_emissive.hpp"
#include "vr_geom.hpp"
#include "vr_gfx.hpp"
#include "vr_grasp.hpp"
#include "vr_grassburn.hpp"
#include "vr_held.hpp"
#include "vr_main.hpp"
#include "vr_geom_closest.hpp"
#include "vr_trace.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_voicenotes.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::lighterfx
{
namespace
{
constexpr int       lightKey = -0x146000;
constexpr glm::vec3 vertical{0.f, 0.f, 1.f};

struct Flame
{
    int       frame{-1};
    glm::vec3 wick{0.f}, axis{0.f}, bend{0.f}, lag{0.f};
    float     gust{}, strength{};
    double    nextBurn{};
};
// seat-shared: separate view and breath for each seat. Slot 0 local, others the player entity number.
Flame flames[MAX_SPLITSEATS][MAX_SCOREBOARD + 1];

// A broad surface across the flame: centre and three of the four rays round it. A thin attachment or
// point passing through it leaves air on both sides. A fuse is entirely separate from its prop's mesh.
bool covers(const entity_t& e, bool mirrored, const glm::vec3& foot, const glm::vec3& top)
{
    const grasp::Shape* shape = grasp::shapeOf(e, -1);
    if (!shape)
    {
        return false;
    }
    const glm::mat4 m   = grasp::shapeToWorld(e, mirrored);
    const auto      hit = [&](glm::vec3 off)
    {
        glm::vec3 at, normal;
        bool      entering;
        return grasp::rayHit(*shape, m, foot + off, top + off, at, normal, entering);
    };
    if (!hit(glm::vec3{0.f}))
    {
        return false;
    }
    constexpr glm::vec3 x{0.25f, 0.f, 0.f}, y{0.f, 0.25f, 0.f};
    return hit(x) + hit(-x) + hit(y) + hit(-y) >= 3;
}

bool covered(int hand, const glm::vec3& foot, const glm::vec3& top)
{
    const int other = 1 - hand;
    for (const glm::vec4& sphere : view::drawnHandSpheres(other))
    {
        if (geom::segmentDistance(glm::vec3{sphere}, foot, top) < sphere.w + 0.15f)
        {
            return true;
        }
    }
    const view::ViewEntity* weapon = view::heldWeapon(other);
    if (weapon && covers(weapon->ent, weapon->mirrored, foot, top))
    {
        return true;
    }
    const int own     = held::heldEntity(hand);
    const int carried = held::heldEntity(other);
    for (int i = 0; i < cl_numvisedicts; ++i)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || !e->model || (e->model->type != mod_alias && e->model->type != mod_brush) || e->alpha == ENTALPHA_ZERO)
        {
            continue;
        }
        const glm::vec3 d = geom::vec(e->origin) - foot;
        if (glm::dot(d, d) > 48.f * 48.f)
        {
            continue;
        }
        const int num = client::entityNumber(e);
        if (num <= 0 || num == own)
        {
            continue;
        }
        const client::EntityVr* net = client::entityVr(num);
        if ((num == carried || (net && (net->noRotate || net->weaponUid || net->loot >= 0))) && covers(*e, false, foot, top))
        {
            return true;
        }
    }
    return false;
}

// Same meter, setting, threshold, hold time and reach as muzzlewisps::blowFrame. A soft breath bends
// the flame. To put it out the harder puff must last the hold time, not just peak once.
bool blownOut(Flame& f, const glm::vec3& at, float dt, glm::vec3& wind)
{
    glm::vec3 mouth, facing;
    if (vrActive() && vr_smoke_blow.value != 0.f && voicenotes::mouth(mouth, facing))
    {
        const float reach    = za::clamp(vr_smoke_blow_reach.value, 0.01f, 2.f) * units::metresToUnits();
        const float distance = glm::distance(mouth, at);
        if (distance < 2.f * reach && glm::dot(at - mouth, facing) > 0.f)
        {
            voicenotes::wantMicLevel();
            const float level = voicenotes::micLevel() / za::max(vr_smoke_blow_threshold.value, 0.001f);
            const float felt  = level * (1.f - glm::smoothstep(0.5f * reach, reach, distance));
            wind              = facing * (0.32f * za::clamp(felt - 0.25f, 0.f, 2.f));
            if (felt >= 1.65f)
            {
                f.gust += dt;
                return f.gust >= vr_smoke_blow_hold.value;
            }
        }
    }
    f.gust = 0.f;
    return false;
}

void show(Flame& f, int player, const glm::vec3& wick, const glm::vec3& axis, const glm::vec3& wind, float dt)
{
    const float     t       = static_cast<float>(cl.time) + 2.71f * player;
    const float     flutter = za::sin(35.f * t) * 0.6f + za::sin(53.f * t) * 0.4f;
    const glm::vec3 move    = wick - f.wick;
    if (dt > 0.f && glm::length(move) < 12.f)
    {
        const glm::vec3 drag = -move * (0.025f / dt);
        const glm::vec3 to   = wind + drag * (0.4f / za::max(0.4f, glm::length(drag)));
        f.lag += (to - f.lag) * za::min(1.f, 26.f * dt);
    }
    f.wick     = wick;
    f.frame    = host_framecount;
    f.axis     = axis * (1.1f + 0.095f * flutter);
    f.bend     = glm::vec3(f.lag.x, f.lag.y, za::clamp(f.lag.z, -0.23f, 0.12f)) +
                 glm::vec3{za::sin(t * 19.f), za::sin(t * 27.f), 0.f} * (0.052f + glm::length(wind) * 0.18f);
    f.strength = 0.9f + 0.1f * flutter;
    const glm::vec3 centre = wick + f.axis * 0.5f + f.bend * 0.25f;
    emissive::powerupGlowLight(lightKey - player, centre, f.strength, 38.f, {1.f, 0.53f, 0.18f});

    // Only the three kinds of decorative growth. No generic heat event, torch model or damage source.
    if (cl.time >= f.nextBurn)
    {
        f.nextBurn = cl.time + 0.05;
        ambmoss::burn(centre, 1.3f);
        ambwebs::touchFlame(centre, 1.f);
        // The grass map has eight-unit cells. Avoid its usual torch reach (16 units above the floor).
        const float radius = za::min(8.f, vr_grass_burn_flame.value);
        if (radius > 0.f && worldtrace::worldOnly(wick, wick - 4.f * vertical).fraction < 1.f)
        {
            (void)grass::burnmap::flame(wick, radius);
        }
    }
}

void draw(bool shell)
{
    constexpr glm::vec2 sides[]{{1.f, 0.f},
                                {0.707f, 0.707f},
                                {0.f, 1.f},
                                {-0.707f, 0.707f},
                                {-1.f, 0.f},
                                {-0.707f, -0.707f},
                                {0.f, -1.f},
                                {0.707f, -0.707f}};
    constexpr int       steps = 5, n = 8;
    constexpr float     heights[steps]{0.f, 0.12f, 0.33f, 0.67f, 1.f};
    constexpr float     radii[steps]{0.045f, 0.115f, 0.127f, 0.072f, 0.f};
    constexpr glm::vec4 core[steps]{{0.18f, 0.37f, 1.f, 1.f},
                                    {0.72f, 0.83f, 1.f, 1.f},
                                    {1.8f, 1.55f, 0.77f, 1.f},
                                    {1.6f, 1.05f, 0.23f, 1.f},
                                    {1.35f, 0.55f, 0.08f, 1.f}};
    constexpr glm::vec4 halo[steps]{{0.18f, 0.25f, 1.f, 0.14f},
                                    {0.55f, 0.35f, 1.f, 0.24f},
                                    {1.f, 0.54f, 0.12f, 0.4f},
                                    {1.f, 0.34f, 0.035f, 0.37f},
                                    {1.f, 0.17f, 0.01f, 0.06f}};
    for (const Flame& f : flames[CL_SeatIndex()])
    {
        if (f.frame != host_framecount)
        {
            continue;
        }
        gfx::Vertex tris[(steps - 1) * n * 6];
        int         count = 0;
        gfx::Vertex rings[2][n];
        for (int i = 0; i < steps; ++i)
        {
            auto&           current = rings[i & 1];
            auto&           prev    = rings[1 - (i & 1)];
            const float     h       = heights[i] * (shell ? 1.f : 0.79f);
            const glm::vec3 p       = f.wick + h * f.axis + h * h * f.bend;
            const float     r       = radii[i] * (shell ? 1.55f : 1.f) * f.strength;
            for (int j = 0; j < n; ++j)
            {
                current[j] = {p + glm::vec3{sides[j] * r, 0.f}, glm::vec2{0.f}, shell ? halo[i] : core[i]};
            }
            if (i > 0)
            {
                for (int j = 0; j < n; ++j)
                {
                    const int k   = (j + 1) % n;
                    tris[count++] = prev[j];
                    tris[count++] = prev[k];
                    tris[count++] = current[k];
                    tris[count++] = prev[j];
                    tris[count++] = current[k];
                    tris[count++] = current[j];
                }
            }
        }
        gfx::State state;
        state.blend      = shell ? gfx::Blend::Additive : gfx::Blend::Opaque;
        state.depthWrite = !shell;
        gfx::draw(tris, gfx::sceneViewProjection(), state);
    }
}

} // namespace

void clear()
{
    Flame& f = flames[CL_SeatIndex()][0];
    if (f.frame >= 0)
    {
        emissive::powerupGlowLight(lightKey, f.wick, 0.f, 0.f, glm::vec3{0.f});
        f = Flame{};
    }
}

bool update(int hand, const glm::vec3& wick, const glm::vec3& up)
{
    Flame& f = flames[CL_SeatIndex()][0];
    if (f.frame < host_framecount - 1)
    {
        f      = Flame{};
        f.wick = wick;
    }
    const glm::vec3 axis = glm::normalize(vertical + up * 0.22f);
    const float     dt   = za::clamp(static_cast<float>(cl.time - cl.oldtime), 0.f, 0.05f);
    glm::vec3       wind{0.f};
    if (up.z < -0.1f || worldtrace::isLiquid(worldtrace::liquidContents(wick, true)) ||
        covered(hand, wick + axis * 0.06f, wick + axis * 1.05f) || blownOut(f, wick + axis * 0.5f, dt, wind))
    {
        clear();
        return false;
    }
    show(f, 0, wick, axis, wind, dt);
    return true;
}

void remote(int player, const glm::vec3& wick, const glm::vec3& up)
{
    if (player < 1 || player > MAX_SCOREBOARD)
    {
        return;
    }
    Flame& f = flames[CL_SeatIndex()][player];
    if (f.frame < host_framecount - 1)
    {
        f      = Flame{};
        f.wick = wick;
    }
    show(f,
         player,
         wick,
         glm::normalize(vertical + up * 0.22f),
         glm::vec3{0.f},
         za::clamp(static_cast<float>(cl.time - cl.oldtime), 0.f, 0.05f));
}

void drawOpaque()
{
    draw(false);
}

void drawTranslucent()
{
    draw(true);
}

} // namespace qvr::lighterfx
