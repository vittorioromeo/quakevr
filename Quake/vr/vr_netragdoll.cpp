#include "vr_deathview.hpp"
// vr_netragdoll.cpp -- the server's ragdolls drawn by a remote client as the server has them (see the header; ragsync).

#include "vr_netrag_wire.hpp"
#include "vr_svstatus.hpp"
#include "vr_players_iter.hpp"
#include "vr_netragdoll.hpp"
#include "vr_ragbody.hpp"
#include "vr_drawnpose.hpp"
#include "vr_model_lerp.h"
#include "q_types.h"
#include "vr_netquat.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "net.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "progs.h"
#include "world.h"
#include "mathlib.h"
#include "glquake.h"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_held.hpp"
#include "vr_rigpose.hpp"
#include "vr_seat.hpp"
#include "vr_api_render.h"
#include "vr_box3d.hpp"
#include "cvars/vr_cvars_net.hpp"
#include "vr_mpavatar.hpp"
#include "vr_netsnap_client.hpp"
#include "vr_protocol.hpp"
#include "vr_ragdoll.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"


namespace qvr::netrag
{
namespace
{

constexpr int ringLen = 40; // poses kept per ragdoll on the client: 0.55 s at 72 Hz, past the
                            // interpolation clock's furthest lag (netsnap::interpReach). (mpopen: 24, a
                            // third of a second, covered the longest delay but not a hitch's catch-up:
                            // the clock before the oldest pose drew the parts held there, 3-4 ticks
                            // ahead, mp_ragsync's parts p95 9.3 units in 1 run of 5)
static_assert(ringLen / 72.0 >= netsnap::interpReach, "the ragdolls' pose ring must outlast the clock's lag");
// ---- Client --------------------------------------------------------------------------------------------------------

constexpr float brakes    = 0.15f; // s: a carried on pace's fading
constexpr float paceOver  = 0.05f; // s: a body's pace measured over (clientBodyTrace)
constexpr float aheadMost = 0.4f;  // s: ... and carried on for at most

struct Sample
{
    double                                  time{0.0};
    int                                     bodies{0};
    za::U32                                 cut{0};
    bool                                    bleeds{false};
    float                                   scale{1.f};
    za::Array<glm::quat, ragdoll::maxBones> rot{};
    za::Array<glm::vec3, ragdoll::maxBones> pos{};
    int                                     heldBy{0}; // (ragsync2: his own hands on it, and where the server had them)
    glm::vec3                               hand[2]{glm::vec3{0.f}, glm::vec3{0.f}};
};
struct Ring
{
    int                 num{0}; // (0: free)
    qmodel_t*           model{nullptr};
    const ragdoll::Rig* rig{nullptr};
    int                 n{0}, head{0}; // its samples: s[(head + i) % ringLen], i 0 the oldest
    za::U32             seen{0};
    bool                met{false}; // his body meets it (bodyMetFlag): its newest sample's shape in his way
    ragbody::Fit        fit{};
    ragbody::Shape      shape{};
    glm::vec2           pace{0.f};
    bool                paced{false}; // ... known (two samples at least)
    double              retireAt{-1.0};
    Sample              s[ringLen];

    void reset(int entity)
    {
        num   = entity;
        model = nullptr;
        rig   = nullptr;
        n = head = 0;
        seen     = 0;
        met = paced = false;
        fit         = {};
        shape       = {};
        pace        = glm::vec2{0.f};
        retireAt    = -1.0;
    }

    [[nodiscard]] const Sample& at(int i) const
    {
        return s[(head + i) % ringLen];
    }
};
struct ClientRags
{
    BodyLog                         log;
    BodyLog                         armLog; // vr_mp_armlog's
    za::Vector<za::UniquePtr<Ring>> rings;
    za::Vector<Ring*>               byEntity;
    box3d::RagdollHold              grip[2];
    za::U32                         stamp{0};
};
ClientRags& rags(const SeatCtx& ctx)
{
    return seat::part<ClientRags>(ctx.mutableSeat(), seat::Part::NetRagdoll);
}

[[nodiscard]] Ring* ringOf(ClientRags& state, int num, bool make)
{
    const auto index = static_cast<za::SizeT>(num);
    if (index < state.byEntity.size() && state.byEntity[index] && state.byEntity[index]->num == num)
        return state.byEntity[index];
    if (!make)
        return nullptr;
    if (index >= state.byEntity.size())
        state.byEntity.resize(index + 1, nullptr);
    Ring* free = nullptr;
    for (auto& item : state.rings)
    {
        if (item->num == 0)
        {
            free = item.get();
            break;
        }
    }
    if (!free)
    {
        state.rings.emplaceBack(za::makeUnique<Ring>());
        free = state.rings.back().get();
    }
    free->num             = num;
    state.byEntity[index] = free;
    return free;
}

void dropRing(Ring& r)
{
    ragdoll::unpublish(r.num);
    r.reset(0);
}

[[nodiscard]] ragdoll::NetPose poseOf(const Ring& r, const Sample& s)
{
    ragdoll::NetPose p;
    p.rig     = r.rig;
    p.bodies  = s.bodies;
    p.cut     = s.cut;
    p.bleeds  = s.bleeds;
    p.scale   = s.scale;
    p.time    = s.time;
    p.rot     = s.rot.data();
    p.pos     = s.pos.data();
    p.heldBy  = s.heldBy;
    p.hand[0] = s.hand[0];
    p.hand[1] = s.hand[1];
    return p;
}

// Its body in his way, as its newest sample has it.
void shapeNow(Ring& r)
{
    if (r.n <= 0)
    {
        return;
    }
    if (r.fit.rig != r.rig)
    {
        r.fit = ragbody::fit(*r.rig);
    }
    r.shape = ragbody::place(r.fit, poseOf(r, r.at(r.n - 1)));
    // Its hips' level pace, over about paceOver s.
    const Sample& now = r.at(r.n - 1);
    r.pace            = glm::vec2{0.f};
    r.paced           = false;
    for (int k = r.n - 2; k >= 0; k--)
    {
        const Sample& was = r.at(k);
        const float   dt  = static_cast<float>(now.time - was.time);
        if (dt >= paceOver || (k == 0 && dt > 0.01f))
        {
            r.pace  = glm::vec2{now.pos[0] - was.pos[0]} / dt;
            r.paced = true;
            break;
        }
    }
}

// ---- vr_mp_bodylog ---------------------------------------------------------------------------------------------------

void bodylog_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf(
            "usage: vr_mp_bodylog <seconds> [radius]: the physics things near you each tick of game time (mp_bl, "
            "mp_bp lines; a server's as it has them, a remote client's as it draws them)\n");
        return;
    }
    const double seconds = Q_atof(Cmd_Argv(1));
    const float  radius  = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 400.f;
    const int    seatId  = Cmd_LocalSeat();
    if (svstatus::local().active)
        qvr::svstatus::queries().logBodies(seatId, seconds, radius);
    else
        seat::withLocalSeat(seatId, [&](const SeatCtx& ctx) { rags(ctx).log.begin(seconds, radius, "cl"); });
}

void armlog_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf(
            "usage: vr_mp_armlog <seconds> [radius]: the armed humanoids near you as this machine draws them, each frame "
            "of game time (mp_ah: where each one's head looks; mp_aw: the tanks and packs on their backs)\n");
        return;
    }
    const double seconds = Q_atof(Cmd_Argv(1));
    const float  radius  = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 700.f;
    seat::withLocalSeat(Cmd_LocalSeat(), [&](const SeatCtx& ctx) { rags(ctx).armLog.begin(seconds, radius, "drawn"); });
}

// A tank or a pack of its own that an armed humanoid may wear.
[[nodiscard]] bool wornModel(const char* name)
{
    return ZA_STRSTR(name, "vr_fueltank") || ZA_STRSTR(name, "progs/backpack.mdl") || ZA_STRSTR(name, "vrenfpack");
}

void logArmedClient(const SeatCtx& ctx, BodyLog& log)
{
    if (log.seconds <= 0 || ctx.viewEntity() <= 0 || ctx.viewEntity() >= ctx.client().num_entities)
        return;
    // Stepping monsters use the renderer's movement clock (CL_RelinkEntities),
    // not the delayed snapshot clock used for remote ragdolls.
    const double t = r_lerpmove.value ? ctx.client().time : netsnap::drawClock(ctx).time;
    if (!log.sample(t, 1.0 / 144.0))
        return;
    struct Body
    {
        int            num{0};
        rigpose::Rigid chest;
    };
    za::Vector<Body> bodies;
    const float*     me = ctx.entities()[ctx.viewEntity()].origin;
    for (const entity_t& e : nonPlayerEntities(ctx))
    {
        const int       num = static_cast<int>(&e - ctx.entities());
        drawnpose::Seen s;
        if (!e.model || e.model->type != mod_alias || !near(e.origin, me, log.radius) || ragdoll::published(num) ||
            !drawnpose::seen(num, s) || !s.body)
        {
            continue;
        }
        bodies.pushBack({num, s.chest});
        Con_Printf("mp_ah: t=%.4f n=%d m=%s yaw=%.2f fw=%.4f,%.4f,%.4f tilt=%.4f f=%s\n",
                   t,
                   num,
                   e.model->name,
                   s.angles.y,
                   s.headFw.x,
                   s.headFw.y,
                   s.headFw.z,
                   s.headLeft.z,
                   s.frame);
    }
    for (const entity_t& e : nonPlayerEntities(ctx))
    {
        const int       num = static_cast<int>(&e - ctx.entities());
        drawnpose::Seen s;
        if (!e.model || e.model->type != mod_alias || !wornModel(e.model->name) || !near(e.origin, me, log.radius) ||
            !drawnpose::seen(num, s))
        {
            continue;
        }
        // (on whose back: the nearest chest; its place and a point 12 units along its up, in that chest's space)
        const Body* on   = nullptr;
        float       most = 40.f;
        for (const Body& b : bodies)
        {
            const float d = glm::distance(b.chest.pos + b.chest.rot * glm::vec3{0.f, 0.f, 30.f}, s.origin);
            on            = d < most ? &b : on;
            most          = za::min(most, d);
        }
        if (!on)
        {
            continue;
        }
        const glm::quat undo = glm::inverse(on->chest.rot);
        const glm::mat3 axes = held::axesFromAngles(&s.angles[0], false);
        const glm::vec3 at = undo * (s.origin - on->chest.pos), up = undo * (s.origin + axes[2] * 12.f - on->chest.pos);
        Con_Printf("mp_aw: t=%.4f n=%d m=%s on=%d p=%.3f,%.3f,%.3f u=%.3f,%.3f,%.3f\n",
                   t,
                   num,
                   e.model->name,
                   on->num,
                   at.x,
                   at.y,
                   at.z,
                   up.x,
                   up.y,
                   up.z);
    }
}

void logClient(const SeatCtx& ctx, ClientRags& state)
{
    auto& bodyLog = state.log;
    if (bodyLog.seconds <= 0 || ctx.viewEntity() <= 0 || ctx.viewEntity() >= ctx.client().num_entities)
        return;
    const auto   clock = netsnap::drawClock(ctx);
    const double t     = clock.time;
    if (!bodyLog.sample(t, 1.0 / 144.0))
        return;
    for (const auto& item : state.rings)
    {
        const Ring& r = *item;
        if (r.num != 0 && r.n > 0)
        {
            Con_Printf("mp_blring: n=%d t=%.4f oldest=%.4f newest=%.4f samples=%d interp=%d\n",
                       r.num,
                       t,
                       r.at(0).time,
                       r.at(r.n - 1).time,
                       r.n,
                       clock.interpolated ? 1 : 0);
        }
    }
    const float* me = ctx.entities()[ctx.viewEntity()].origin;
    for (const entity_t& ent : nonPlayerEntities(ctx))
    {
        const auto* e   = &ent;
        const int   num = static_cast<int>(e - ctx.entities());
        if (!e->model || e->model->name[0] == '*' || e->model->type != mod_alias || !near(e->origin, me, bodyLog.radius))
        {
            continue;
        }
        const bool rag = ragdoll::published(num);
        char       name[MAX_QPATH];
        q_strlcpy(name, e->model->name, sizeof(name));
        if (char* hash = ZA_STRCHR(name, '#'))
        {
            *hash = 0; // (its skinned copy drawn: the .mdl's name)
        }
        int way = 4, samples = 0, restarts = 0, why = 0; // (mpopen: how it was interpolated, after rag=)
        static_cast<void>(netsnap::interpWay(ctx, num, way, samples, restarts, why));
        Con_Printf("mp_bl: side=cl t=%.4f n=%d m=%s o=%.2f,%.2f,%.2f a=%.2f,%.2f,%.2f rag=%d way=%d h=%d rs=%d why=%d\n",
                   t,
                   num,
                   name,
                   e->origin[0],
                   e->origin[1],
                   e->origin[2],
                   e->angles[0],
                   e->angles[1],
                   e->angles[2],
                   rag ? 1 : 0,
                   way,
                   samples,
                   restarts,
                   why);
        if (rag)
        {
            for (int b = 0; b < ragdoll::maxBones; b++)
            {
                glm::quat           rot;
                glm::vec3           pos;
                float               scale = 1.f;
                const ragdoll::Rig* rig   = nullptr;
                if (!ragdoll::drawnPart(num, b, rot, pos, scale, &rig) || !rig || b >= rig->numBones)
                {
                    break;
                }
                printPart("cl", t, num, b, rot * (scale * rig->bones[b].pivot) + pos, rot, "rag");
            }
            continue;
        }
        // Drawn animated (its frame): each rig bone as that frame places it (vr_drawnpose.cpp livePlacement's matrix).
        const ragdoll::Rig* rig = ZA_STRCHR(e->model->name, '#') ? nullptr : ragdoll::rigFor(e->model);
        if (!rig)
        {
            continue;
        }
        float m16[16];
        R_EntityMatrix(m16, e->origin, e->angles, e->scale);
        VR_AliasPreTransform(e, m16);
        VR_AliasPostTransform(e, m16);
        const glm::mat4 m = glm::make_mat4(m16);
        const glm::mat3 a{glm::normalize(glm::vec3{m[0]}), glm::normalize(glm::vec3{m[1]}), glm::normalize(glm::vec3{m[2]})};
        const glm::quat turn = glm::quat_cast(a);
        const int       pose = ragdoll::poseOfFrame(e->model, e->frame);
        for (int b = 0; b < rig->numBones; b++)
        {
            glm::quat rot;
            glm::vec3 pos;
            ragdoll::bonePose(*rig, pose, b, rot, pos);
            const glm::vec3 pivot = glm::vec3{m * glm::vec4{rot * rig->bones[b].pivot + pos, 1.f}};
            printPart("cl", t, num, b, pivot, turn * rot, "anim");
        }
    }
}

} // namespace

// ---- Client --------------------------------------------------------------------------------------------------------

void clientParse(const SeatCtx& ctx)
{
    Sample    in;
    const int num       = MSG_ReadShort();
    const int nb        = MSG_ReadByte();
    in.bodies           = nb & 63;
    const bool authored = (nb & 128) != 0;
    const int  flags    = MSG_ReadByte();
    in.bleeds           = (flags & 1) != 0;
    in.heldBy           = (flags >> 1) & 3;
    in.cut              = (flags & 8) ? static_cast<za::U32>(MSG_ReadLong()) : 0u;
    in.scale            = (flags & 16) ? MSG_ReadFloat() : 1.f;
    in.time             = static_cast<double>(MSG_ReadLong()) / 1000.0;
    if (in.bodies <= 0 || in.bodies > ragdoll::maxBones)
    {
        msg_badread = true;
        return;
    }
    glm::vec3 root;
    for (int k = 0; k < 3; k++)
    {
        root[k] = static_cast<float>(MSG_ReadLong()) / posScale;
    }
    in.pos[0]       = root;
    in.rot[0]       = readQuat();
    za::U32 farMask = 0;
    for (int i = 0; i < maskBytes(in.bodies); ++i)
    {
        farMask |= static_cast<za::U32>(MSG_ReadByte() & 255) << (i * 8);
    }
    for (int b = 1; b < in.bodies; b++)
    {
        glm::vec3 d;
        if (farMask & (1u << b))
        {
            for (int k = 0; k < 3; k++)
            {
                d[k] = static_cast<float>(MSG_ReadShort()) / posScale;
            }
        }
        else
        {
            for (int k = 0; k < 3; k++)
            {
                d[k] = static_cast<float>(MSG_ReadChar()) / childByteScale;
            }
        }
        in.pos[static_cast<za::SizeT>(b)] = root + d;
        in.rot[static_cast<za::SizeT>(b)] = readQuat();
    }
    for (int h = 0; h < 2; h++)
    {
        for (int k = 0; k < 3 && (in.heldBy & (1 << h)); k++)
        {
            in.hand[h][k] = static_cast<float>(MSG_ReadLong()) / posScale;
        }
    }
    if (msg_badread || num <= 0 || num >= cl_max_edicts || svstatus::local().active)
    {
        return; // (a listen host draws its own server's: never a record's)
    }
    auto&               state = rags(ctx);
    qmodel_t*           model = ctx.entities()[num].model;
    const ragdoll::Rig* rig   = model ? (authored ? ragdoll::rigFor(model) : ragdoll::derivedRigFor(model)) : nullptr;
    if (model && !rig && !authored)
    {
        rig = ragdoll::limbRigFor(model); // (a cut-off limb's)
    }
    rig = authored ? mpavatar::clientDollRig(ctx, rig, ctx.entities()[num], in.scale)
                   : rig; // (a dead player's doll: his proportions, as the server's)
    if (!rig || rig->authored != authored || in.bodies > rig->numBones)
    {
        if (Ring* r = ringOf(state, num, false))
        {
            dropRing(*r);
        }
        return;
    }
    Ring* r = ringOf(state, num, true);
    if (r->model != model || r->rig != rig || r->retireAt >= 0.0)
    {
        const int keep = r->num;
        if (r->model)
        {
            ragdoll::unpublish(keep);
            r->reset(keep);
        }
        r->num   = keep;
        r->model = model;
        r->rig   = rig;
    }
    r->seen           = state.stamp;
    const bool metNow = (flags & bodyMetFlag) != 0 && !r->met;
    r->met            = (flags & bodyMetFlag) != 0;
    if (flags & ownDeathDollFlag)
        deathview::receiveDoll(ctx, num);
    if (r->n > 0 && !(in.time > r->at(r->n - 1).time))
    {
        if (metNow)
        {
            shapeNow(*r);
        }
        return; // (the same pose: its record unchanged, read again with each snapshot)
    }
    if (r->n < ringLen)
    {
        r->s[(r->head + r->n) % ringLen] = in;
        r->n++;
    }
    else
    {
        r->s[r->head] = in;
        r->head       = (r->head + 1) % ringLen;
    }
    if (r->met)
    {
        shapeNow(*r);
    }
}

bool clientBodyTrace(const SeatCtx& ctx,
                     float          ahead,
                     const float*   start,
                     const float*   mins,
                     const float*   maxs,
                     const float*   end,
                     trace_t&       best)
{
    bool met = false;
    for (const auto& item : rags(ctx).rings)
    {
        const Ring& r = *item;
        if (r.num <= 0 || !r.met || r.n <= 0 || !r.paced)
        {
            continue; // (its first record alone stopped him where it had been shoved from, and the next let him go: 20 units)
        }
        // (Carried on to the move's time at its hips' level pace: by its place as sent, a round trip old, it stopped
        // him where the server had it 20 units farther on.) His move met in its frame instead, the same.
        const float on = za::clamp(static_cast<float>(ctx.client().mtime[0] - r.at(r.n - 1).time) + ahead, 0.f, aheadMost);
        const glm::vec2 by = r.pace * (brakes * (1.f - za::exp(-on / brakes))); // (a stagger brakes)
        const vec3_t    from{start[0] - by.x, start[1] - by.y, start[2]}, to{end[0] - by.x, end[1] - by.y, end[2]};
        trace_t         t;
        if (ragbody::near(r.shape, from, mins, maxs, to) && ragbody::clip(r.shape, from, mins, maxs, to, t) &&
            t.fraction < best.fraction)
        {
            t.startsolid = best.startsolid;
            t.endpos[0] += by.x;
            t.endpos[1] += by.y;
            t.plane.dist = t.plane.normal[0] * t.endpos[0] + t.plane.normal[1] * t.endpos[1];
            best         = t;
            met          = true;
        }
    }
    return met;
}

void clientSnapshotBegin(const SeatCtx& ctx)
{
    auto& state = rags(ctx);
    ++state.stamp;
    deathview::receiveDoll(ctx, 0);
    state.grip[0] = state.grip[1] = {};
}

void clientSnapshotEnd(const SeatCtx& ctx)
{
    auto& state = rags(ctx);
    for (auto& item : state.rings)
    {
        Ring& r = *item;
        if (r.num != 0 && r.seen != state.stamp)
        {
            r.met = false;
            if (r.retireAt < 0.0)
                r.retireAt = ctx.client().mtime[0]; // render the remaining samples on the interpolation clock
        }
    }
}

void setGrip(const SeatCtx& ctx, int hand, const box3d::RagdollHold& hold)
{
    rags(ctx).grip[hand] = hold;
}

bool grip(int seatIndex, int hand, box3d::RagdollHold& out)
{
    out = {};
    seat::withLocalSeat(seatIndex,
                        [&](const SeatCtx& ctx)
    {
        if (const auto* data = seat::partIfMade<ClientRags>(ctx.mutableSeat(), seat::Part::NetRagdoll))
            out = data->grip[hand];
    });
    return out.num > 0;
}

int heldBody(int seatIndex, int hand)
{
    int holding = 0;
    seat::withLocalSeat(seatIndex,
                        [&](const SeatCtx& ctx)
    {
        const auto* data = seat::partIfMade<ClientRags>(ctx.mutableSeat(), seat::Part::NetRagdoll);
        holding          = data && (hand == 0 || hand == 1) ? data->grip[hand].num : 0;
    });
    return holding;
}

void clientFrame(const SeatCtx& ctx)
{
    if (svstatus::local().active || !ctx.hasWorld())
        return;
    auto* data = seat::partIfMade<ClientRags>(ctx.mutableSeat(), seat::Part::NetRagdoll);
    if (!data || data->rings.empty())
    {
        return;
    }
    const double clock = netsnap::drawClock(ctx).time;
    for (auto& item : data->rings)
    {
        Ring& r = *item;
        if (r.num == 0 || r.n == 0)
        {
            continue;
        }
        if (r.retireAt >= 0.0 && clock >= r.retireAt)
        {
            dropRing(r);
            continue;
        }
        if (r.num >= ctx.client().num_entities || ctx.entities()[r.num].model != r.model)
        {
            ragdoll::unpublish(r.num); // (the entity shows another model now: a head; drawn as it is)
            continue;
        }
        // The two poses around the clock (before the oldest: the oldest; past the newest: the newest, held still).
        int lo = 0, hi = 0;
        for (int i = 0; i < r.n; i++)
        {
            if (r.at(i).time <= clock)
            {
                lo = hi = i;
            }
        }
        if (r.at(lo).time <= clock && lo + 1 < r.n)
        {
            hi = lo + 1;
        }
        if (r.at(lo).bodies != r.at(hi).bodies)
            hi = lo; // topology changes at the later sample, never blend across them
        auto older = poseOf(r, r.at(lo));
        auto newer = poseOf(r, r.at(hi));
        for (int h = 0; h < 2; ++h)
            if (data->grip[h].num != r.num)
            {
                older.heldBy &= ~(1 << h);
                newer.heldBy &= ~(1 << h);
            }
        ragdoll::publishNet(r.num, older, newer, clock);
    }
}

void clientClear(const SeatCtx& ctx)
{
    auto* data = seat::partIfMade<ClientRags>(ctx.mutableSeat(), seat::Part::NetRagdoll);
    if (!data)
        return;
    for (auto& item : data->rings)
        if (item->num != 0)
            dropRing(*item);
    data->byEntity.clear();
    data->rings.clear();
    data->grip[0] = data->grip[1] = {};
    data->log                     = {};
}

void logFrame(const SeatCtx& ctx)
{
    if (auto* data = seat::partIfMade<ClientRags>(ctx.mutableSeat(), seat::Part::NetRagdoll))
        logClient(ctx, *data);
}

void logArmed(const SeatCtx& ctx)
{
    if (auto* data = seat::partIfMade<ClientRags>(ctx.mutableSeat(), seat::Part::NetRagdoll))
        logArmedClient(ctx, data->armLog);
}

void initClient()
{
    Cmd_AddCommand("vr_mp_armlog", armlog_f);
    Cmd_AddCommand("vr_mp_bodylog", bodylog_f);
}
} // namespace qvr::netrag
