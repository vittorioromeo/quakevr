// vr_growthbodies.cpp -- the bodies that push growth aside (vr_growthbodies.hpp).

#include "vr_growthbodies.hpp"

#include "vr_body_queries.hpp"
#include "vr_geom.hpp"
#include "vr_mem.hpp"
#include "vr_players_iter.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"

#include "Zancle/Algorithm/LowerBound.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/geometric.hpp>
#include <glm/vec2.hpp>

#include "q_stdinc.h"
#include "client.h"
#include "gl_model.h"
#include "render.h"

namespace qvr::growth
{
namespace
{

// Whether `e` is a body: the server's entities and the map's static ones. One the client made to draw a part of one
// (your VR body's limbs and shoulder joins, a ragdoll's skin) is not: the joins' generated model has a made-up box, 128
// units each way (as vr_grass.cpp's walkers, grassvr).
[[nodiscard]] bool isBody(const SeatCtx& ctx, const entity_t* e)
{
    return (e >= ctx.entities() && e < ctx.entities() + ctx.client().num_entities) ||
           (e >= ctx.statics() && e < ctx.statics() + MAX_STATIC_ENTITIES);
}

// visitSeatsBodies' bodies told by earlier views: entities' keys (their number; a static one's past MAX_EDICTS),
// sorted, and the views' eyes. Each visit clears it first.
struct Told
{
    za::Vector<int>       keys, adding;
    za::Vector<glm::vec3> eyes;
    int                   shared{0};
    auto                  members()
    {
        return mem::list(keys, adding, eyes, shared);
    }
};
mem::Scratch<Told> told{"growth bodies"};

// Whether `key` was told by an earlier view (counted as shared); else noted as this view's.
[[nodiscard]] bool toldBefore(Told* t, const int key)
{
    if (!t)
    {
        return false;
    }
    const auto at = za::lowerBound(t->keys.begin(), t->keys.end(), key, [](const int a, const int b) { return a < b; });
    if (at != t->keys.end() && *at == key)
    {
        ++t->shared;
        return true;
    }
    t->adding.pushBack(key);
    return false;
}

// One view's bodies (visitBodies); `t`: the views before it, to pass over what they told (null: no other view).
void visitView(const SeatCtx& ctx, const float reach, Told* t, const za::FunctionRef<void(const Body&)> fn)
{
    const glm::vec3& eye = ctx.eye();
    glm::vec3        feet{0.f};
    bool             hasPlayer = false;
    forEachVisiblePlayer(ctx,
                         [&](const PlayerSample& p)
    {
        if (p.entNum == ctx.viewEntity())
        {
            feet      = p.feet;
            hasPlayer = true;
            if (toldBefore(t, p.entNum))
            {
                return;
            }
            fn(Body{glm::vec3{eye.x, eye.y, feet.z}, eye.z + 6.f, PLAYER_RADIUS, p.velocity, false});
            return;
        }
        if (toldBefore(t, p.entNum))
        {
            return;
        }
        fn(Body{glm::vec3{p.origin.x, p.origin.y, p.feet.z}, p.origin.z + 32.f, PLAYER_RADIUS, p.velocity, false});
    });
    const float msgDt = za::max(static_cast<float>(ctx.client().mtime[0] - ctx.client().mtime[1]), 0.01f);
    for (int i = 0; i < ctx.visibleCount(); ++i)
    {
        const entity_t* e = ctx.visible(i);
        if (!e || !e->model || e->model->type == mod_brush || !isBody(ctx, e) ||
            (hasPlayer && e == &ctx.entities()[ctx.viewEntity()]))
        {
            continue;
        }
        const int entIdx = (e >= ctx.entities() && e < ctx.entities() + ctx.client().num_entities)
                               ? static_cast<int>(e - ctx.entities())
                               : 0;
        if (entIdx >= 1 && entIdx <= ctx.client().maxclients)
        {
            continue; // (already told in the player pass above)
        }
        const glm::vec3 p = geom::vec(e->origin);
        // (what you hold and wear: your hands' points)
        const glm::vec2 fromYou{p.x - feet.x, p.y - feet.y};
        if (hasPlayer && glm::dot(fromYou, fromYou) < 48.f * 48.f && p.z > feet.z - 8.f)
        {
            continue;
        }
        if (toldBefore(t, entIdx > 0 ? entIdx : MAX_EDICTS + static_cast<int>(e - ctx.statics())))
        {
            continue;
        }
        const float halfW = za::max(e->model->maxs[0] - e->model->mins[0], e->model->maxs[1] - e->model->mins[1]) * 0.5f;
        fn(Body{glm::vec3{p.x, p.y, p.z + e->model->mins[2]},
                p.z + e->model->maxs[2],
                za::clamp(halfW + 4.f, 6.f, 40.f),
                (geom::vec(e->msg_origins[0]) - geom::vec(e->msg_origins[1])) / msgDt,
                false});
    }
    bodyview::local().forEachNearbyBody(eye,
                                        reach,
                                        [&](const glm::vec3& pos, float radius, const glm::vec3& velocity, float, float halfHeight)
    {
        // (a physics body within reach of an earlier view's eye: that view told it)
        for (za::SizeT i = 0; t && i < t->eyes.size(); ++i)
        {
            if (glm::dot(pos - t->eyes[i], pos - t->eyes[i]) <= reach * reach)
            {
                ++t->shared;
                return;
            }
        }
        fn(Body{glm::vec3{pos.x, pos.y, pos.z - halfHeight * 0.5f}, pos.z + halfHeight * 0.5f, radius + 2.f, velocity, true});
    });
}

} // namespace

void visitBodies(const SeatCtx& ctx, const float reach, const za::FunctionRef<void(const Body&)> fn)
{
    visitView(ctx, reach, nullptr, fn);
}

SeatsVisit visitSeatsBodies(const SeatCtx& ctx, const float reach, const za::FunctionRef<void(const Body&)> fn)
{
    if (seat::inPlay() < 2)
    {
        visitView(ctx, reach, nullptr, fn);
        return {1, 0};
    }
    Told& t = told;
    t.keys.clear();
    t.eyes.clear();
    t.shared  = 0;
    int views = 0;
    // A view's own keys join the told ones after it (sorted), so it never passes over its own.
    const auto view = [&](const SeatCtx& v)
    {
        t.adding.clear();
        visitView(v, reach, &t, fn);
        for (const int key : t.adding)
        {
            t.keys.pushBack(key);
        }
        za::quickSort(t.keys.begin(), t.keys.end());
        t.eyes.pushBack(v.eye());
        ++views;
    };
    view(ctx);
    seat::forEachLocalSeat([&](const SeatCtx& other)
    {
        if (other.index() != ctx.index() && other.client().worldmodel == ctx.client().worldmodel)
        {
            view(other);
        }
    });
    return {views, t.shared};
}

} // namespace qvr::growth
