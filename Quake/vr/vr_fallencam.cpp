// vr_fallencam.cpp -- a co-op arena's fallen player looking on: see vr_fallencam.hpp.

#include "vr_fallencam.hpp"

#include "vr_seat_ctx.hpp"
#include "vr_protocol.hpp"
#include "vr_playerscheme.hpp"
#include "vr_msgtokens.hpp"
#include "vr_ctrlicons.hpp"
#include "vr_comfortfade.hpp"
#include "vr_trace_client.hpp"
#include "vr_geom.hpp"
#include "vr_hands.hpp"
#include "vr_api_core.h"
#include "vr_api_host.h"
#include "vr_api_client.h"
#include "tunables/vr_tunables_misc_d.hpp"
#include "q_items.h"
#include "console.h"
#include "client.h"
#include "draw.h"
#include "glquake.h"
#include "vid.h"

#include "Zancle/String/String.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

namespace qvr::fallencam
{
namespace
{
constexpr float pivotEase = 0.07f; // seconds (time constant): the camera eased after the teammate (their stairs, their hops)
constexpr float outEase  = 0.25f; // ... and back out once a wall behind it is gone (in to it at once)
constexpr float jumpDist = 128.f; // the teammate this far off at once (a teleporter): the camera goes there with them
constexpr float dtMost   = 0.1f;

struct Watch
{
    int       watched{0}; // whom the view was behind last (watchedBy)
    bool      was{false}; // looking on last frame (frame: the fade)
    glm::vec3 pivot{0.f};
    float     reach{0.f};
    double    time{0.0}; // the client's time of the last step
    glm::vec3 camera{0.f};
};
seat::PerSeat<Watch, seat::Lifetime::Client, seat::Replication::Local> watches{"fallen player's camera"};

// STAT_QVR_FALLEN while it holds: its message and the health's come apart, and alive again the view is the player's own.
[[nodiscard]] int cameraOf(const SeatCtx& ctx)
{
    const client_state_t& c = ctx.client();
    return ctx.signedOn() && !c.intermission && c.stats[STAT_HEALTH] <= 0 ? c.stats[protocol::STAT_QVR_FALLEN] : 0;
}

// The entity number of the teammate watched, 0 flying free.
[[nodiscard]] int watchedBy(int stat)
{
    return (stat & (moreToWatch - 1)) - freeCamera;
}

// The teammate watched as drawn, or where the server keeps this player's entity: on them.
[[nodiscard]] glm::vec3 watchedAt(const SeatCtx& ctx, int entity)
{
    const client_state_t& c = ctx.client();
    if (entity >= 1 && entity <= c.maxclients && entity < c.num_entities)
    {
        const entity_t& e = ctx.entities()[entity];
        if (e.model && e.msgtime == c.mtime[0])
        {
            return geom::vec(e.origin);
        }
    }
    return geom::vec(ctx.entities()[ctx.viewEntity()].origin);
}

// The camera behind the teammate `entity`, looking along `angles`: over their head, back as far as the walls let it.
[[nodiscard]] glm::vec3 watchFrom(Watch& w, const SeatCtx& ctx, int entity, bool cut, const glm::vec3& angles)
{
    const float     dt = za::clamp(static_cast<float>(ctx.client().time - w.time), 0.f, dtMost);
    const glm::vec3 at = watchedAt(ctx, entity);
    const trace_t   up = worldtrace::world(at, at + glm::vec3{0.f, 0.f, watchAbove + watchRoom});
    const float lift = up.startsolid || up.allsolid ? 0.f : za::max(0.f, up.fraction * (watchAbove + watchRoom) - watchRoom);
    const glm::vec3 want = at + glm::vec3{0.f, 0.f, lift};
    cut                  = cut || glm::distance(want, w.pivot) > jumpDist;
    if (!cut)
    {
        w.pivot = glm::mix(want, w.pivot, geom::approachExp(1.f, 0.f, dt, pivotEase));
    }
    if (cut || worldtrace::line(want, w.pivot) < 1.f) // (eased round a corner into its wall: with them)
    {
        w.pivot = want;
    }
    const glm::vec3 back  = -hands::forward(angles);
    const float     clear = worldtrace::ballClearAlong(w.pivot, w.pivot + back * watchBehind, watchRoom);
    w.reach               = cut || clear < w.reach ? clear : geom::approachExp(w.reach, clear, dt, outEase);
    w.camera = worldtrace::pullOutOfSolid(w.pivot, worldtrace::keepOff(w.pivot, w.pivot + back * w.reach, watchRoom));
    return w.camera;
}

// The key `command` is on, on what this player plays with.
[[nodiscard]] za::String keyNamed(const SeatCtx& ctx, const char* command, const char* none)
{
    const int key = msgtokens::boundKey(command, playerscheme::current(ctx) == playerscheme::Gamepad);
    if (key <= 0)
    {
        return za::String{none};
    }
    za::String text, name;
    msgtokens::keyText(text, key);
    ctrlicons::plain(text, name);
    return name;
}

[[nodiscard]] za::String attackKey(const SeatCtx& ctx)
{
    return keyNamed(ctx, "+attack", "Attack");
}

[[nodiscard]] za::String jumpKey(const SeatCtx& ctx)
{
    return keyNamed(ctx, "+jump", "Jump");
}

} // namespace

bool active(const SeatCtx& ctx)
{
    return cameraOf(ctx) != 0;
}

void frame(const SeatCtx& ctx)
{
    const bool on  = cameraOf(ctx) != 0;
    bool&      was = watches.get(ctx).was;
    if (on != was)
    {
        comfortfade::start(vr_death_view_fade.value); // (up from the floor, back into a new body: the jump unseen)
    }
    was = on;
}

void flatView(const SeatCtx& ctx, glm::vec3& origin, glm::vec3& angles)
{
    if (cameraOf(ctx) == 0)
    {
        watches.get(ctx).watched = 0;
        return;
    }
    Watch&                w      = watches.get(ctx);
    const client_state_t& c      = ctx.client();
    const int             entity = watchedBy(cameraOf(ctx));
    angles    = {c.viewangles[PITCH], c.viewangles[YAW], 0.f}; // (their own look: no dead roll, no kick)
    origin    = entity > 0 ? watchFrom(w, ctx, entity, entity != w.watched, angles)
                           : geom::vec(ctx.entities()[ctx.viewEntity()].origin) + glm::vec3{0.f, 0.f, c.viewheight};
    w.time    = c.time;
    w.watched = entity;
}

void printStatus(const SeatCtx& ctx)
{
    const client_state_t& c   = ctx.client();
    const Watch&          w   = watches.get(ctx);
    const refdef_t*       v   = seat::activeViewOf(ctx.seat());
    const glm::vec3       own = ctx.hasWorld() ? geom::vec(ctx.entities()[ctx.viewEntity()].origin) : glm::vec3{0.f};
    const glm::vec3       eye = v ? geom::vec(v->vieworg) : glm::vec3{0.f};
    Con_Printf(
        "fallencam: seat %d stat %d camera %d health %d noclip %d view %.1f %.1f %.1f entity %.1f %.1f %.1f in solid %d "
        "reach %.1f roll %.1f yaw %.0f keys '%s' '%s'\n",
        ctx.index() + 1,
        c.stats[protocol::STAT_QVR_FALLEN],
        cameraOf(ctx),
        c.stats[STAT_HEALTH],
        CL_NoclipActive() ? 1 : 0,
        eye.x,
        eye.y,
        eye.z,
        own.x,
        own.y,
        own.z,
        ctx.hasWorld() && worldtrace::clientSolid(eye) ? 1 : 0,
        w.reach,
        v ? v->viewangles[ROLL] : 0.f,
        c.viewangles[YAW],
        attackKey(ctx).cStr(),
        jumpKey(ctx).cStr());
}

void draw(const SeatCtx& ctx)
{
    const int       stat = cameraOf(ctx);
    const refdef_t* view = seat::activeViewOf(ctx.seat());
    if (stat == 0 || !view || VR_IsActive())
    {
        return;
    }
    const int  slot = watchedBy(stat) - 1;
    const bool more = (stat & moreToWatch) != 0;
    za::String who  = "Free camera", keys;
    if (slot >= 0)
    {
        who = va("Watching %s", slot < ctx.client().maxclients ? ctx.client().scores[slot].name : "");
        if (more)
        {
            keys = va("%s: next player    ", attackKey(ctx).cStr());
        }
    }
    if (slot >= 0 || more)
    {
        keys += va("%s: %s", jumpKey(ctx).cStr(), slot >= 0 ? "fly freely" : "watch a teammate");
    }

    Draw_SetCanvas(CANVAS_DEFAULT);
    const float kx     = static_cast<float>(vid.guiwidth) / static_cast<float>(za::max(1, glwidth));
    const float ky     = static_cast<float>(vid.guiheight) / static_cast<float>(za::max(1, glheight));
    const float width  = view->vrect.width * kx;
    const float height = view->vrect.height * ky;
    const float middle = view->vrect.x * kx + width * 0.5f;
    const float bottom = view->vrect.y * ky + height;
    // The font's 8 pixels times 1.5 a 720-high view, 2 a 1080 (in halves; 1 at least), narrower where the tile is.
    const float letters = static_cast<float>(za::max(who.size(), keys.size()));
    const float cs      = za::min(8.f * za::max(1.f, za::floor(2.f * height / 480.f) * 0.5f), width * 0.95f / letters);
    const float w       = letters * cs;
    const float top     = bottom - height * 0.14f - cs * 2.6f; // (over the scores a dead player has along the bottom)
    const float black[3]{0.f, 0.f, 0.f};
    Draw_FillEx(middle - w * 0.5f - cs, top - cs * 0.5f, w + cs * 2.f, cs * (keys.empty() ? 2.f : 3.5f), black, 0.45f);
    Draw_StringEx(middle - static_cast<float>(who.size()) * cs * 0.5f, top, cs, who.cStr());
    Draw_PushCanvasColor(1.f, 1.f, 1.f, 0.75f);
    Draw_StringEx(middle - static_cast<float>(keys.size()) * cs * 0.5f, top + cs * 1.5f, cs, keys.cStr());
    Draw_PopCanvasColor();
}

} // namespace qvr::fallencam
