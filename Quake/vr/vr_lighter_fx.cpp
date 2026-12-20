// vr_lighter_fx.cpp -- the pocket lighter's flame, a miniature of the wall torch's animated flame.

#include "vr_lighter_fx.hpp"
#include "vr_seat_ctx.hpp"

#include "q_types.h"
#include "q_limits.h"
#include "bspfile.h"
#include "cvar.h"
#include "protocol.h"
#include "client.h"
#include "host.h"
#include "gl_model.h"
#include "cvars/vr_cvars_lighter.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "tunables/vr_tunables_grass.hpp"
#include "vr_amb_moss.hpp"
#include "vr_amb_webs.hpp"
#include "vr_client.hpp"
#include "vr_emissive.hpp"
#include "vr_geom.hpp"
#include "vr_walltorch.hpp"
#include "vr_grasp.hpp"
#include "vr_grassburn.hpp"
#include "vr_treeboughs.hpp"
#include "vr_held.hpp"
#include "vr_main.hpp"
#include "vr_geom_closest.hpp"
#include "vr_trace_client.hpp"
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
    glm::vec3 wick{0.f}, lag{0.f};
    float     gust{}, covered{}, inverted{};
    double    nextBurn{};
};
// Slot 0 local, others the player entity number.
seat::PerSeat<Flame[MAX_SCOREBOARD + 1], seat::Lifetime::Client, seat::Replication::Local> flames{
    "lighter flames"}; // seat-shared: separate flames for each seat

// Previous centres for a swept touch even if the fingers cross the entire flame in one frame.
// A change of rig resets the history. Coverage uses every sphere regardless of the history limit.
struct Fingers
{
    static constexpr za::SizeT limit = 128;
    glm::vec3                  prev[limit]{};
    za::SizeT                  count{};
    int                        frame{-1};
};
seat::PerSeat<Fingers[2], seat::Lifetime::Client, seat::Replication::Local> fingers{
    "lighter fingers"}; // seat-shared: each seat's two local hands

// Centre and the whole rim must be covered together at some height. A graze on one side,
// or a thin attachment or fuse through the middle, still leaves air around the flame.
struct Test
{
    glm::vec3 foot, axis, x, y;
    float     scale;
};

bool covers(const entity_t& e, bool mirrored, const Test& test)
{
    const grasp::Shape* shape = grasp::shapeOf(e, -1);
    if (!shape)
    {
        return false;
    }
    const glm::mat4 m   = grasp::shapeToWorld(e, mirrored);
    const auto      hit = [&](const glm::vec3& off)
    {
        glm::vec3       at, normal;
        bool            entering;
        const glm::vec3 p = test.foot + off;
        return grasp::rayHit(*shape, m, p, p + test.axis, at, normal, entering);
    };
    return hit(glm::vec3{0.f}) && hit(test.x) && hit(-test.x) && hit(test.y) && hit(-test.y);
}

bool touch(const SeatCtx& ctx, int hand, const Test& test, float dt, glm::vec3& wind)
{
    auto&       history = fingers.get(ctx)[hand];
    const auto& spheres = view::drawnHandSpheres(hand);
    const bool  swept   = history.frame == host_framecount - 1 && history.count == spheres.size() && dt > 0.f;
    history.frame       = host_framecount;
    history.count       = spheres.size();
    unsigned        mask[3]{};
    const glm::vec3 offsets[]{glm::vec3{0.f}, test.x, -test.x, test.y, -test.y};
    for (za::SizeT i = 0; i < spheres.size(); ++i)
    {
        const glm::vec3 pos{spheres[i]};
        const float     radius = spheres[i].w;
        if (i < Fingers::limit)
        {
            const glm::vec3 old    = history.prev[i];
            history.prev[i]        = pos;
            const glm::vec3 move   = pos - old;
            const float     length = glm::length(move);
            if (swept && length > 2.f * dt && length < 12.f)
            {
                float           a, b;
                const float     gap = geom::segmentsDistance(old, pos, test.foot, test.foot + test.axis, a, b) - radius;
                const float     influence = (1.f - glm::smoothstep(0.f, 0.65f * test.scale, gap));
                const glm::vec3 push      = move * (influence * za::min(0.7f / length, 0.028f / dt));
                if (glm::dot(push, push) > glm::dot(wind, wind))
                {
                    wind = push;
                }
            }
        }
        if (geom::segmentDistance(pos, test.foot, test.foot + test.axis) > radius + 0.25f * test.scale)
        {
            continue;
        }
        for (int h = 0; h < 3; ++h)
        {
            const glm::vec3 centre = test.foot + test.axis * (0.2f + 0.3f * h);
            for (int j = 0; j < 5; ++j)
            {
                const glm::vec3 d = pos - (centre + offsets[j]);
                if (glm::dot(d, d) <= radius * radius)
                {
                    mask[h] |= 1u << j;
                }
            }
        }
    }
    return mask[0] == 31 || mask[1] == 31 || mask[2] == 31;
}

bool covered(const SeatCtx& ctx, int hand, const Test& test, float dt, glm::vec3& wind)
{
    bool full = false;
    for (int h = 0; h < 2; ++h)
    {
        if (h == hand)
        {
            continue;
        }
        const view::ViewEntity* weapon = view::heldWeapon(h);
        full |= touch(ctx, h, test, dt, wind) || (weapon && covers(weapon->ent, weapon->mirrored, test));
    }
    if (full)
    {
        return true;
    }
    const int own   = hand >= 0 ? held::heldEntity(hand) : 0;
    const int first = held::heldEntity(0), second = held::heldEntity(1);
    for (int i = 0; i < cl_numvisedicts; ++i)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || !e->model || (e->model->type != mod_alias && e->model->type != mod_brush) || e->alpha == ENTALPHA_ZERO)
        {
            continue;
        }
        const glm::vec3 d = geom::vec(e->origin) - test.foot;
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
        if ((num == first || num == second || (net && (net->noRotate || net->weaponUid || net->loot >= 0))) &&
            covers(*e, false, test))
        {
            return true;
        }
    }
    return false;
}

// Half the reach but the same meter, setting, threshold and hold time as muzzlewisps::blowFrame. A soft breath bends
// the flame. To put it out the harder puff must last the hold time, not just peak once.
bool blownOut(Flame& f, const glm::vec3& at, float dt, glm::vec3& wind)
{
    glm::vec3 mouth, facing;
    if (vrActive() && vr_smoke_blow.value != 0.f && voicenotes::mouth(mouth, facing))
    {
        const float reach    = 0.5f * za::clamp(vr_smoke_blow_reach.value, 0.01f, 2.f) * units::metresToUnits();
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

float sizeFor(const glm::vec3& up)
{
    return 0.32f + 0.68f * glm::smoothstep(-0.75f, 0.25f, up.z);
}

void show(const SeatCtx&   ctx,
          Flame&           f,
          int              player,
          const glm::vec3& wick,
          const glm::vec3& axis,
          const glm::vec3& wind,
          float            dt,
          float            size)
{
    const float     t       = static_cast<float>(ctx.client().time) + 2.71f * player;
    const float     flutter = za::sin(35.f * t) * 0.6f + za::sin(53.f * t) * 0.4f;
    const glm::vec3 move    = wick - f.wick;
    if (dt > 0.f && glm::length(move) < 12.f)
    {
        const glm::vec3 drag = -move * (0.025f / dt);
        const glm::vec3 to   = wind + drag * (0.4f / za::max(0.4f, glm::length(drag)));
        f.lag += (to - f.lag) * za::min(1.f, 26.f * dt);
    }
    f.wick               = wick;
    f.frame              = host_framecount;
    const glm::vec3 rise = axis * (1.1f + 0.095f * flutter);
    const glm::vec3 bend = glm::vec3(f.lag.x, f.lag.y, za::clamp(f.lag.z, -0.23f, 0.12f)) +
                           glm::vec3{za::sin(t * 19.f), za::sin(t * 27.f), 0.f} * (0.052f + glm::length(wind) * 0.18f);
    const glm::vec3 tip  = wick + (rise + bend) * size;
    // A viewer preference, independent of the network pose, smothering and ignition contacts.
    const float visual = za::clamp(vr_lighter_flame_scale.value, 0.5f, 2.f);
    walltorch::miniature(wick, wick + (tip - wick) * visual, 0.13f * player);
    const glm::vec3 centre   = (wick + tip) * 0.5f;
    const float     strength = (0.9f + 0.1f * flutter) * za::min(size, 1.f);

    emissive::powerupGlowLight(lightKey - player, centre, strength, 38.f * size, {1.f, 0.53f, 0.18f});

    // Only the four kinds of decorative growth. No generic heat event or damage source.
    if (ctx.client().time >= f.nextBurn)
    {
        f.nextBurn = ctx.client().time + 0.05;
        ambmoss::burn(centre, 1.3f * size);
        treeboughs::burn(centre, 1.3f * size);
        ambwebs::touchFlame(centre, size);
        // The grass map has eight-unit cells. Avoid its usual torch reach (16 units above the floor).
        const float radius = za::min(8.f, vr_grass_burn_flame.value);
        if (radius > 0.f && worldtrace::worldOnly(wick, wick - 4.f * size * vertical).fraction < 1.f)
        {
            (void)grass::burnmap::flame(wick, radius);
        }
    }
}

} // namespace

void clear(const SeatCtx& ctx)
{
    Flame& f = flames.get(ctx)[0];
    if (f.frame >= 0)
    {
        emissive::powerupGlowLight(lightKey, f.wick, 0.f, 0.f, glm::vec3{0.f});
        f = Flame{};
    }
}

bool update(const SeatCtx& ctx, int hand, const glm::vec3& wick, const glm::vec3& up, float scale)
{
    Flame& f = flames.get(ctx)[0];
    if (f.frame < host_framecount - 1)
    {
        f      = Flame{};
        f.wick = wick;
    }
    const glm::vec3 axis = glm::normalize(vertical + up * 0.22f);
    const float     dt   = za::clamp(static_cast<float>(ctx.client().time - ctx.client().oldtime), 0.f, 0.05f);
    const float     size = scale * sizeFor(up);
    glm::vec3       breath{0.f}, swipe{0.f};
    // Keep the smothering test the size of the uncovered flame. A shrinking flame would
    // otherwise slip out from under a stationary palm and immediately grow back.
    const Test test{wick + axis * (0.05f * size), axis * size, {0.22f * scale, 0.f, 0.f}, {0.f, 0.22f * scale, 0.f}, scale};
    const bool full = covered(ctx, hand, test, dt, swipe);
    f.covered       = full ? f.covered + dt : za::max(0.f, f.covered - 3.f * dt);
    // Briefly passing through upside-down during a wrist flick is not an inversion.
    f.inverted = up.z < -0.62f ? f.inverted + dt : 0.f;
    if (f.covered >= 1.f || f.inverted >= 0.22f || worldtrace::isLiquid(worldtrace::clientLiquidContents(wick)) ||
        blownOut(f, wick + axis * (0.5f * size), dt, breath))
    {
        clear(ctx);
        return false;
    }
    const float fade = 1.f - 0.94f * glm::smoothstep(0.f, 1.f, f.covered);
    show(ctx, f, 0, wick, axis, swipe + breath, dt, size * fade);
    return true;
}

void remote(const SeatCtx& ctx, int player, const glm::vec3& wick, const glm::vec3& up, float scale)
{
    if (player < 1 || player > MAX_SCOREBOARD)
    {
        return;
    }
    Flame& f = flames.get(ctx)[player];
    if (f.frame < host_framecount - 1)
    {
        f      = Flame{};
        f.wick = wick;
    }
    show(ctx,
         f,
         player,
         wick,
         glm::normalize(vertical + up * 0.22f),
         glm::vec3{0.f},
         za::clamp(static_cast<float>(ctx.client().time - ctx.client().oldtime), 0.f, 0.05f),
         scale * sizeFor(up));
}

} // namespace qvr::lighterfx
