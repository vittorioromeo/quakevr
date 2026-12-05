// vr_amb_flies.cpp -- flies round corpses and gibs (ambwebs): vr_amb_flies.hpp says how.

#include "vr_amb_flies.hpp"
#include "vr_portals.hpp"
#include "vr_amb_webs.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "q_types.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "q_sound.h"
#include "render.h"
#include "sys.h"
#include "mathlib.h"
#include "world.h"
#include "zone.h"

#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_amb.hpp"

#include "vr_api_render.h"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_testkit.hpp"
#include "vr_hash.hpp"
#include "vr_ragdoll.hpp"
#include "vr_progs.hpp"   // (the test: the monster nearest you)
#include "vr_toolact.hpp" // (the test: removed as the toolgun does)

namespace qvr::ambflies
{
namespace
{

constexpr int         MAX_SWARMS  = 64;    // swarms kept (the nearest drawn: the level's cap)
constexpr int         MAX_FLIES   = 24;    // flies a swarm at most
constexpr float       APPEAR_STEP = 0.45f; // s between one fly's coming and the next's
constexpr float       BUZZ_RANGE  = 420.f; // units: swarms heard this near
constexpr const char* BUZZ_SOUND  = "vr/amb/flies.wav";

enum class BodyKind : za::U8
{
    None,
    Corpse,
    Gib,
};

struct Track
{
    const qmodel_t* model{nullptr};
    glm::vec3       pos{0.f};
    int             animFrame{-1};
    double          stillSince{0.0};
    double          seen{-1.0};
    int             seenFrame{-10};
};

struct Swarm
{
    int             ent{0};
    const qmodel_t* model{nullptr};
    glm::vec3       centre{0.f}; // above the body's top by vr_amb_flies_height (ambfix3)
    glm::vec3       origin{0.f}; // its entity's origin when they came (moved far from it: carried off)
    glm::vec3       half{0.f};   // the body's half size (where flies land)
    float           top{0.f};    // the body's top (world z): where they land
    int             boxFrom{0};  // (the test) 0 a guess from its model, 1 its frame's box, 2 a ragdoll's bones
    float           radius{0.f};
    int             count{0};
    double          born{0.0};
    double          scatterT{-100.0};
    double          seen{0.0};
    double          nextBuzz{0.0};
    za::U32         seed{0};
    bool            drawn{false};
    float           dist{0.f};
};

struct Stats
{
    za::U32 swarms{0};
    za::U32 drawnSwarms{0};
    za::U32 flies{0};
    za::U32 scatters{0};
    za::U32 buzzes{0};
    double  frameMs{0.0};
    double  frameMsAvg{0.0};
};

struct State
{
    za::Vector<Track>           tracks;
    za::Vector<Swarm>           swarms;
    za::Vector<ambwebs::Vertex> verts;
    Stats                       stats;
    int                         frame{-1};
    glm::vec3                   lastBody{0.f};
    glm::vec3                   lastHands[2]{};
    bool                        lastHandsValid{false};
    sfx_t*                      buzz{nullptr};
    float                       buzzSeconds{1.6f};
    za::Vector<glm::vec3>       movers; // (a frame's scratch)
};
// seat-shared: one world's bodies and swarms (splitscreen seats see the same flies).
State st;

void clientReset()
{
    st.tracks.clear();
    st.swarms.clear();
}
// seat-shared: a registration, not state.
mem::Reset clientStateReset{"ambflies", mem::ResetEvent::ClientState, mem::ResetPhase::State, &clientReset};

[[nodiscard]] int level()
{
    return za::clamp(static_cast<int>(vr_amb_flies.value), 0, 3);
}

[[nodiscard]] float hash01(const za::U32 x)
{
    return static_cast<float>(hashU32(x) >> 8) * (1.f / 16777216.f);
}

[[nodiscard]] float smooth(const float a, const float b, const float x)
{
    const float t = za::clamp((x - a) / (b - a), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}

[[nodiscard]] bool named(const char* name, const char* part)
{
    return ZA_STRSTR(name, part) != nullptr;
}

// What a model is to the flies: a monster's or a player's body, a gib or a head, or nothing.
[[nodiscard]] BodyKind kindOf(const qmodel_t* m)
{
    if (!m || m->type != mod_alias)
    {
        return BodyKind::None;
    }
    const char* n = m->name;
    if (named(n, "/gib") || named(n, "/h_") || named(n, "zom_gib"))
    {
        return vr_amb_flies_gibs.value != 0.f ? BodyKind::Gib : BodyKind::None;
    }
    for (const char* b :
         {"/soldier",
          "/dog",
          "/ogre",
          "/knight",
          "/hknight",
          "/demon",
          "/shambler",
          "/wizard",
          "/zombie",
          "/enforcer",
          "/fish",
          "/shalrath",
          "/player",
          "/mon_",
          "/grunt",
          "/army"})
    {
        if (named(n, b))
        {
            return BodyKind::Corpse;
        }
    }
    return BodyKind::None;
}

// Nothing of the world between the view and p (a body there would be seen: in the view's PVS).
// Two heights: a body lying on the floor can graze it at the lower one.
[[nodiscard]] bool inSight(const glm::vec3& from, const glm::vec3& p)
{
    for (const float up : {8.f, 24.f})
    {
        vec3_t  a{from.x, from.y, from.z};
        vec3_t  b{p.x, p.y, p.z + up};
        trace_t tr{};
        tr.fraction = 1.f;
        tr.allsolid = true;
        VectorCopy(b, tr.endpos);
        SV_RecursiveHullCheck(cl.worldmodel->hulls, 0, 0.f, 1.f, a, b, &tr);
        if (!tr.startsolid && tr.fraction >= 1.f)
        {
            return true;
        }
    }
    return false;
}

// ambfix3 (his flat notes e1m1 15-45-12, 16-24-21: the flies buzzed low, inside the ragdolls and gibs): the body as
// drawn, a world box: a ragdoll's bones as they lie (ragdoll::drawnBox; its entity's frame box is the corpse's last
// frame, not where it lies), else its frame's box turned with it (a gib's tumble, a corpse's death frame). Returns
// what it came from: 2 the bones, 1 the frame's box, 0 none.
[[nodiscard]] int bodyBox(const entity_t* e, glm::vec3& lo, glm::vec3& hi)
{
    glm::vec3 c, axes[3], h;
    if (ragdoll::drawnBox(e, c, axes, h))
    {
        const glm::vec3 ext = glm::abs(axes[0]) * h.x + glm::abs(axes[1]) * h.y + glm::abs(axes[2]) * h.z;
        lo                  = c - ext;
        hi                  = c + ext;
        return 2;
    }
    const void* data = e->model ? Cache_Peek(&e->model->cache) : nullptr;
    if (!data || e->model->type != mod_alias)
    {
        return 0;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(data);
    if (hdr->numframes <= 0)
    {
        return 0;
    }
    const int                frame = e->frame >= 0 && e->frame < hdr->numframes ? e->frame : 0;
    const maliasframedesc_t& f     = hdr->frames[frame];
    float                    m[16];
    vec3_t                   origin{e->origin[0], e->origin[1], e->origin[2]};
    vec3_t                   angles{e->angles[0], e->angles[1], e->angles[2]};
    R_EntityMatrix(m, origin, angles, e->scale);
    VR_AliasPreTransform(e, m);
    ApplyTranslation(m, hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]);
    ApplyScale(m, hdr->scale[0], hdr->scale[1], hdr->scale[2]);
    VR_AliasPostTransform(e, m);
    lo = glm::vec3{1e30f};
    hi = glm::vec3{-1e30f};
    for (int k = 0; k < 8; ++k)
    {
        const glm::vec3 p{(k & 1) ? f.bboxmax.v[0] : f.bboxmin.v[0],
                          (k & 2) ? f.bboxmax.v[1] : f.bboxmin.v[1],
                          (k & 4) ? f.bboxmax.v[2] : f.bboxmin.v[2]};
        const glm::vec3 w{m[0] * p.x + m[4] * p.y + m[8] * p.z + m[12],
                          m[1] * p.x + m[5] * p.y + m[9] * p.z + m[13],
                          m[2] * p.x + m[6] * p.y + m[10] * p.z + m[14]};
        lo = glm::min(lo, w);
        hi = glm::max(hi, w);
    }
    return 1;
}

[[nodiscard]] float flyHeight()
{
    return za::clamp(vr_amb_flies_height.value, 0.f, 128.f);
}

// Where a swarm buzzes: over the body's box (its middle, its top), its landing area; the old guess without one.
void placeSwarm(Swarm& s, const entity_t* e, const bool gib)
{
    glm::vec3 lo, hi;
    const int from = bodyBox(e, lo, hi);
    if (from > 0 && hi.z >= lo.z && hi.z - lo.z < 256.f)
    {
        s.boxFrom            = from;
        const glm::vec3 half = (hi - lo) * 0.5f;
        s.half   = gib ? glm::vec3{za::clamp(half.x, 2.f, 8.f), za::clamp(half.y, 2.f, 8.f), za::max(half.z, 1.f)}
                       : glm::vec3{za::clamp(half.x * 0.8f, 4.f, 32.f),
                                   za::clamp(half.y * 0.8f, 4.f, 32.f),
                                   za::max(half.z, 1.f)};
        s.top    = hi.z;
        s.centre = glm::vec3{(lo.x + hi.x) * 0.5f, (lo.y + hi.y) * 0.5f, hi.z + flyHeight() * (gib ? 0.6f : 1.f)};
        return;
    }
    s.boxFrom = 0;
    const glm::vec3 mins{e->model->mins[0], e->model->mins[1], e->model->mins[2]};
    const glm::vec3 maxs{e->model->maxs[0], e->model->maxs[1], e->model->maxs[2]};
    s.half   = gib ? glm::vec3{4.f, 4.f, 2.f}
                   : glm::vec3{za::clamp((maxs.x - mins.x) * 0.3f, 8.f, 32.f),
                               za::clamp((maxs.y - mins.y) * 0.3f, 8.f, 32.f),
                               6.f};
    s.top    = e->origin[2] + (gib ? 2.f : za::clamp(mins.z, -40.f, 0.f) + 12.f);
    s.centre = glm::vec3{e->origin[0], e->origin[1], s.top + flyHeight() * (gib ? 0.6f : 1.f)};
}

// Where its body would be seen from (inSight's two heights over it): by its entity's origin, low (as before
// ambfix3 lifted the swarm over the body's top: a body lying by a wall or under a ledge hid the raised swarm, so its
// swarm stayed after the body went).
[[nodiscard]] glm::vec3 bodySpot(const Swarm& s)
{
    return s.origin - glm::vec3{0.f, 0.f, 16.f};
}

[[nodiscard]] float settleTime()
{
    return za::clamp(vr_amb_flies_settle.value, 0.1f, 60.f);
}

// How scattered a swarm is now: 0 settled .. 1 wide (up fast, back over the settle time).
[[nodiscard]] float scatterOf(const Swarm& s, const double now)
{
    const float t = static_cast<float>(now - s.scatterT);
    if (t < 0.f || t > settleTime() + 0.2f)
    {
        return 0.f;
    }
    return t < 0.2f ? smooth(0.f, 0.2f, t) : 1.f - smooth(0.2f, settleTime() + 0.2f, t);
}

void scatter(Swarm& s, const double now)
{
    if (scatterOf(s, now) < 0.6f)
    {
        s.scatterT = now - (scatterOf(s, now) > 0.f ? 0.1 : 0.0);
        ++st.stats.scatters;
    }
    else
    {
        s.scatterT = now - 0.2; // (kept wide while it goes on)
    }
}

// Fly j of swarm s at time now (a function of its seed and the time: the same on every client and every view).
[[nodiscard]] glm::vec3 flyAt(const Swarm& s, const int j, const double now, const float scat)
{
    const za::U32 k     = s.seed + static_cast<za::U32>(j) * 0x9e3779b9u;
    const float   speed = za::clamp(vr_amb_flies_speed.value, 0.f, 10.f);
    const float   t     = static_cast<float>(now - s.born);
    const float   r     = s.radius * (0.35f + 0.65f * hash01(k ^ 1u)) * (1.f + 3.f * scat);
    const float   w = (2.f + 3.f * hash01(k ^ 2u)) * speed * (hash01(k ^ 3u) < 0.5f ? 1.f : -1.f) * (1.f + 1.5f * scat);
    const float   ph = hash01(k ^ 4u) * 6.2831853f;
    const float   th = w * t + ph;
    glm::vec3     p{r * za::cos(th) + 0.3f * r * za::sin(2.3f * th + ph),
                    r * za::sin(1.1f * th) + 0.3f * r * za::cos(1.7f * th),
                    s.radius * 0.5f * (0.4f + 0.6f * hash01(k ^ 5u)) * (0.6f + 0.4f * za::sin(1.9f * th + ph)) +
                        40.f * scat * (0.5f + hash01(k ^ 6u))};
    // (darting: a fast small jitter)
    p += glm::vec3{za::sin(t * 31.f + ph), za::cos(t * 27.f + ph * 1.3f), za::sin(t * 23.f + ph * 0.7f)} * 0.6f;
    // Now and then a landing on the body (not while scattered)
    const float period = 3.f + 5.f * hash01(k ^ 7u);
    const float cyc    = t / period + hash01(k ^ 8u);
    const float phase  = cyc - za::floor(cyc);
    if (phase < 0.35f && scat < 0.1f)
    {
        const za::U32   land = k ^ static_cast<za::U32>(za::floor(cyc)) * 0x85ebca6bu;
        const glm::vec3 spot{(hash01(land ^ 9u) - 0.5f) * 1.2f * s.half.x,
                             (hash01(land ^ 10u) - 0.5f) * 1.2f * s.half.y,
                             s.top - s.centre.z + 0.5f};
        const float     in = smooth(0.f, 0.05f, phase) * (1.f - smooth(0.3f, 0.35f, phase));
        p                  = p + (spot - p) * in;
    }
    return s.centre + p;
}

// Once a host frame: the bodies seen, the swarms made, scattered and gone, the buzz.
void update()
{
    const double now = cl.time;
    if (st.tracks.size() < static_cast<za::SizeT>(cl_max_edicts))
    {
        st.tracks.resize(static_cast<za::SizeT>(cl_max_edicts));
    }
    const glm::vec3 view     = portals::cameraOrigin(); // (a gate's view drawn first: its camera's, seatviews)
    const float     scatterR = za::clamp(vr_amb_flies_scatter.value, 0.f, 1000.f);
    // What moves this frame (scatters the flies near it): you, your hands, what you see moving
    za::Vector<glm::vec3>& movers = st.movers;
    movers.clear();
    if (cl.viewentity > 0 && cl.viewentity < cl_max_edicts)
    {
        const entity_t& me = cl_entities[cl.viewentity];
        const glm::vec3 body{me.origin[0], me.origin[1], me.origin[2]};
        if (glm::length(body - st.lastBody) > 0.4f)
        {
            movers.pushBack(body + glm::vec3{0.f, 0.f, -16.f});
        }
        st.lastBody = body;
    }
    glm::vec3  hands[2];
    const bool handsOk = ambwebs::handPositions(hands);
    for (int h = 0; h < 2 && handsOk && st.lastHandsValid; ++h)
    {
        if (glm::length(hands[h] - st.lastHands[h]) > 0.5f)
        {
            movers.pushBack(hands[h]);
        }
    }
    st.lastHands[0]   = hands[0];
    st.lastHands[1]   = hands[1];
    st.lastHandsValid = handsOk;

    for (int i = 0; i < cl_numvisedicts; ++i)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || !e->model || e < cl_entities || e >= cl_entities + cl_max_edicts || e->model->type != mod_alias)
        {
            continue;
        }
        const int       num = static_cast<int>(e - cl_entities);
        Track&          t   = st.tracks[static_cast<za::SizeT>(num)];
        const glm::vec3 p{e->origin[0], e->origin[1], e->origin[2]};
        const bool      moved = t.model != e->model || glm::length(p - t.pos) > 0.3f || t.animFrame != e->frame;
        if (moved)
        {
            if (t.model == e->model && t.seenFrame == host_framecount - 1 && glm::length(p - t.pos) > 0.3f &&
                num != cl.viewentity)
            {
                movers.pushBack(p);
            }
            t.stillSince = now;
        }
        t.model     = e->model;
        t.pos       = p;
        t.animFrame = e->frame;
        t.seen      = now;
        t.seenFrame = host_framecount;
    }

    // The swarms: gone with their body, scattered by what moves near (and a web torn near them)
    glm::vec3 tears[8];
    const int tearCount = ambwebs::recentTears(tears, 8);
    for (za::SizeT i = 0; i < st.swarms.size();)
    {
        Swarm&       s = st.swarms[i];
        const Track& t = st.tracks[static_cast<za::SizeT>(s.ent)];
        // (gone: another model, unseen a minute, or unseen where you would see it: removed, not out of sight)
        bool gone = t.model != s.model || now - t.seen > 60.0 ||
                    (now - t.seen > 0.3 && s.dist < 1000.f && inSight(view, bodySpot(s)));
        if (!gone && t.seen == now)
        {
            if (glm::length(glm::vec3{t.pos.x, t.pos.y, 0.f} - glm::vec3{s.origin.x, s.origin.y, 0.f}) > 40.f)
            {
                gone = true; // (moved far: carried off)
            }
            else
            {
                if (t.stillSince == now)
                {
                    scatter(s, now); // (the body hit, kicked or moved)
                }
                // (over the body as it lies now: a ragdoll settling, his height slider)
                placeSwarm(s, &cl_entities[s.ent], kindOf(s.model) == BodyKind::Gib);
            }
        }
        if (gone)
        {
            st.swarms[i] = st.swarms.back();
            st.swarms.popBack();
            continue;
        }
        s.seen = t.seen;
        for (const glm::vec3& m : movers)
        {
            if (glm::length(m - s.centre) < scatterR)
            {
                scatter(s, now);
                break;
            }
        }
        for (int k = 0; k < tearCount; ++k)
        {
            if (glm::length(tears[k] - s.centre) < scatterR * 2.f) // (webcut: a web torn near them shakes them off)
            {
                scatter(s, now);
                break;
            }
        }
        ++i;
    }

    // New swarms: bodies still for the delay, none on them yet
    const double delay = za::clamp(vr_amb_flies_delay.value, 0.f, 120.f);
    const float  cnt   = za::clamp(vr_amb_flies_count.value, 0.f, 4.f);
    const int    perLv = level() == 1 ? 5 : level() == 2 ? 8 : 12;
    const float  rad   = za::clamp(vr_amb_flies_radius.value, 1.f, 128.f);
    for (int i = 0; i < cl_numvisedicts; ++i)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || !e->model || e < cl_entities || e >= cl_entities + cl_max_edicts)
        {
            continue;
        }
        const int num = static_cast<int>(e - cl_entities);
        if (num == cl.viewentity)
        {
            continue;
        }
        const BodyKind kind = kindOf(e->model);
        const Track&   t    = st.tracks[static_cast<za::SizeT>(num)];
        if (kind == BodyKind::None || now - t.stillSince < delay)
        {
            continue;
        }
        bool has = false;
        for (const Swarm& s : st.swarms)
        {
            has = has || s.ent == num;
        }
        if (has)
        {
            continue;
        }
        Swarm s;
        s.ent          = num;
        s.model        = e->model;
        s.born         = now;
        s.seen         = now;
        s.seed         = hashU32(static_cast<za::U32>(num) * 0x27d4eb2du ^ static_cast<za::U32>(t.stillSince * 1000.0));
        const bool gib = kind == BodyKind::Gib;
        s.origin       = t.pos;
        placeSwarm(s, e, gib);
        s.radius = gib ? rad * 0.6f : rad;
        s.count = za::clamp(static_cast<int>(static_cast<float>(gib ? perLv / 2 + 1 : perLv) * cnt + 0.5f), 1, MAX_FLIES);
        if (st.swarms.size() >= MAX_SWARMS)
        {
            // (the farthest gives way)
            za::SizeT far = 0;
            for (za::SizeT k = 1; k < st.swarms.size(); ++k)
            {
                far = glm::length(st.swarms[k].centre - view) > glm::length(st.swarms[far].centre - view) ? k : far;
            }
            if (glm::length(st.swarms[far].centre - view) < glm::length(s.centre - view))
            {
                continue;
            }
            st.swarms[far] = s;
        }
        else
        {
            st.swarms.pushBack(s);
        }
    }

    // The nearest in sight drawn (the level's cap), the two nearest heard
    const int   cap = za::clamp(static_cast<int>(static_cast<float>(level() == 1   ? 4
                                                                    : level() == 2 ? 8
                                                                                   : 16) *
                                                     za::clamp(vr_amb_flies_swarms.value, 0.f, 4.f) +
                                                 0.5f),
                                0,
                                MAX_SWARMS);
    const float far = za::clamp(vr_amb_flies_distance.value, 50.f, 8000.f);
    for (Swarm& s : st.swarms)
    {
        s.dist  = glm::length(s.centre - view);
        s.drawn = false;
    }
    za::quickSort(st.swarms.begin(), st.swarms.end(), [](const Swarm& a, const Swarm& b) {
        return a.dist != b.dist ? a.dist < b.dist : a.ent < b.ent;
    });
    int         drawn = 0;
    int         heard = 0;
    const float vol   = za::clamp(vr_amb_flies_volume.value, 0.f, 1.f);
    for (Swarm& s : st.swarms)
    {
        if (drawn >= cap || s.dist > far || s.seen != now)
        {
            continue;
        }
        s.drawn = true;
        ++drawn;
        if (heard < 2 && s.dist < BUZZ_RANGE && st.buzz && vol > 0.f && now >= s.nextBuzz)
        {
            const float present = za::clamp(static_cast<float>(now - s.born) / (APPEAR_STEP * static_cast<float>(s.count)),
                                            0.f,
                                            1.f);
            vec3_t org{s.centre.x, s.centre.y, s.centre.z + 6.f};
            S_StartSoundPitch(0,
                              0,
                              st.buzz,
                              org,
                              vol * present * (1.f + 0.5f * scatterOf(s, now)),
                              2.5f,
                              0.92f + 0.16f * hash01(s.seed ^ 77u));
            s.nextBuzz = now + st.buzzSeconds - 0.03;
            ++st.stats.buzzes;
        }
        heard += s.dist < BUZZ_RANGE ? 1 : 0;
    }
    st.stats.swarms      = static_cast<za::U32>(st.swarms.size());
    st.stats.drawnSwarms = static_cast<za::U32>(drawn);
}

// This view's flies: a speck each, facing the view, at least about a pixel and a half (fainter as it shrinks).
void buildVertices()
{
    st.verts.clear();
    const double    now = cl.time;
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec3 right{vright[0], vright[1], vright[2]};
    const glm::vec3 up{vup[0], vup[1], vup[2]};
    const bool      show  = vr_amb_flies_show.value != 0.f;
    const float     size  = show ? 3.f : za::clamp(vr_amb_flies_size.value, 0.05f, 8.f);
    const float     nearR = za::clamp(vr_amb_flies_near.value, 0.f, 200.f);
    const float     far   = za::clamp(vr_amb_flies_distance.value, 50.f, 8000.f);
    float           uv[4][2];
    ambwebs::cellUv(ambwebs::CELL_SPECK, 0.f, 0.f, uv[0]);
    ambwebs::cellUv(ambwebs::CELL_SPECK, 1.f, 0.f, uv[1]);
    ambwebs::cellUv(ambwebs::CELL_SPECK, 1.f, 1.f, uv[2]);
    ambwebs::cellUv(ambwebs::CELL_SPECK, 0.f, 1.f, uv[3]);
    za::U32 flies = 0;
    for (const Swarm& s : st.swarms)
    {
        if (!s.drawn)
        {
            continue;
        }
        const float scat = scatterOf(s, now);
        const float t    = static_cast<float>(now - s.born);
        const float fade = 1.f - smooth(far * 0.8f, far, s.dist);
        for (int j = 0; j < s.count; ++j)
        {
            const float in = za::clamp((t - static_cast<float>(j) * APPEAR_STEP) / 0.5f, 0.f, 1.f);
            if (in <= 0.f)
            {
                break;
            }
            glm::vec3       p = flyAt(s, j, now, scat);
            const glm::vec3 d = p - eye;
            float           l = glm::length(d);
            if (l < nearR && l > 1e-3f)
            {
                p = eye + d * (nearR / l); // (never nearer your eyes than this)
                l = nearR;
            }
            const float half  = za::max(size, l * 0.0025f) * 0.5f;
            const float alpha = za::clamp(size * 0.5f / half, 0.f, 1.f) * in * fade;
            if (alpha < 0.02f)
            {
                continue;
            }
            const za::U8    a    = static_cast<za::U8>(alpha * 255.f);
            const za::U8    c    = show ? za::U8{255} : za::U8{10};
            const glm::vec3 q[4] = {p - right * half - up * half,
                                    p + right * half - up * half,
                                    p + right * half + up * half,
                                    p - right * half + up * half};
            for (const int k : {0, 1, 2, 0, 2, 3})
            {
                st.verts.pushBack(ambwebs::Vertex{{q[k].x, q[k].y, q[k].z},
                                                  {uv[k][0], uv[k][1]},
                                                  {c, show ? za::U8{20} : c, show ? za::U8{20} : c, a}});
            }
            ++flies;
        }
    }
    st.stats.flies = flies;
}

// ---- vr_amb_flies_test ----------------------------------------------------------------------------------------------

constexpr const char* TEST         = "vr_amb_flies_test";
constexpr int         TEST_SETTLE  = 6;
constexpr int         TEST_GIVE_UP = 72 * 40; // frames a step may wait (a safety net: "timed out")

enum class Step
{
    Idle,
    Load,
    Spawned,
    Killed,
    Swarming,
    Disturbed,
    Settled,
    Cleaned,
    RemoveSpawn, // panelstudio: a living monster spawned, then removed with the toolgun
    RemoveWatch, //   no flies where it stood
    KillSpawn,   // another spawned, killed, its corpse removed with the toolgun
    KillDead,
    KillWatch, //   no flies on a body where it lay
    Off,
};

struct Test
{
    Step           step{Step::Idle};
    za::String     map;
    int            frames{0};
    int            waited{0};
    testkit::Tally tally;
    int            ent{-1};
    glm::vec3      centre{0.f};
    float          oldLevel{2.f};
    glm::vec3      spot{0.f}; // where the monster removed with the toolgun stood or lay
    int            near{0};   // frames a swarm of that kind was near it since
};
// seat-shared: one test at a time, the local game's (it loads maps).
Test test;

void check(const bool ok, const char* what)
{
    test.tally.check(ok, TEST, what);
    if (ok)
    {
        Con_Printf("%s: ok %s\n", TEST, what);
    }
}

void testGo(const Step s)
{
    test.step   = s;
    test.frames = 0;
    test.waited = 0;
}

void testFinish()
{
    Cvar_SetValueQuick(&vr_amb_flies, test.oldLevel);
    testkit::verdict(TEST, test.tally.passed, test.tally.failed);
    test.step = Step::Idle;
}

void test_f()
{
    test          = Test{};
    test.map      = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m1"};
    test.oldLevel = vr_amb_flies.value;
    Cvar_SetValueQuick(&vr_amb_flies, 2.f);
    Cbuf_AddText(va("map %s\n", test.map.cStr()));
    testGo(Step::Load);
}

[[nodiscard]] const Swarm* swarmOf(const int ent)
{
    for (const Swarm& s : st.swarms)
    {
        if (s.ent == ent)
        {
            return &s;
        }
    }
    return nullptr;
}

// The monster nearest you on the server, living or dead (its entity number, 0: none), and where it is.
[[nodiscard]] int nearestMonster(const bool alive, glm::vec3& at)
{
    if (!sv.active)
    {
        return 0;
    }
    const progs::ServerVm vm;
    const edict_t*        me   = progs::playerEdict();
    int                   best = 0;
    float                 bestD{1e9f};
    for (int i = 1; me && i < qcvm->num_edicts; ++i)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) || (e->v.health > 0.f) != alive || !e->v.modelindex)
        {
            continue;
        }
        const glm::vec3 p{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        const float     d = glm::length(p - glm::vec3{me->v.origin[0], me->v.origin[1], me->v.origin[2]});
        if (d < bestD)
        {
            bestD = d;
            best  = i;
            at    = p;
        }
    }
    return best;
}

// Entity `num` removed as the toolgun's Remove does (the host's path: QC VR_Toolgun_Remove).
void toolgunRemove(const int num)
{
    toolact::Action a;
    a.op    = toolact::Op::Remove;
    a.num   = num;
    a.flags = toolact::spawnQuiet;
    (void)toolact::submitHost(a);
}

// Whether a swarm (a body's, or any) buzzes within 64 units of p across.
[[nodiscard]] bool swarmNear(const glm::vec3& p, const bool bodiesOnly)
{
    for (const Swarm& s : st.swarms)
    {
        if ((!bodiesOnly || kindOf(s.model) == BodyKind::Corpse) &&
            glm::length(glm::vec3{s.origin.x - p.x, s.origin.y - p.y, 0.f}) < 64.f)
        {
            return true;
        }
    }
    return false;
}

// Frames to watch a removed monster's place: the flies' delay and 2 s more.
[[nodiscard]] int watchFrames()
{
    return static_cast<int>((za::clamp(vr_amb_flies_delay.value, 0.f, 120.f) + 2.f) * 72.f);
}

} // namespace

void testFrame()
{
    if (test.step == Step::Idle)
    {
        return;
    }
    ++test.frames;
    if (++test.waited > TEST_GIVE_UP)
    {
        check(false, "timed out");
        testFinish();
        return;
    }
    const double now = cl.time;
    switch (test.step)
    {
        case Step::Load:
            if (cls.state != ca_connected || cls.signon != SIGNONS || !cl.worldmodel ||
                q_strcasecmp(cl.worldmodel->name, va("maps/%s.bsp", test.map.cStr())) || test.frames < TEST_SETTLE)
            {
                return;
            }
            check(st.swarms.empty(), "no swarm on a fresh map's start");
            Cbuf_AddText("god; notarget; vr_test_spawn 0; impulse 241\n");
            testGo(Step::Spawned);
            return;
        case Step::Spawned:
            if (test.frames < 36)
            {
                return;
            }
            Cbuf_AddText("vr_test_kill 1\n");
            testGo(Step::Killed);
            return;
        case Step::Killed:
            // (its swarm: once the body has lain still for the delay)
            for (const Swarm& s : st.swarms)
            {
                if (kindOf(s.model) == BodyKind::Corpse)
                {
                    test.ent    = s.ent;
                    test.centre = s.centre;
                }
            }
            if (test.ent < 0)
            {
                return;
            }
            Con_Printf("%s: a swarm on %s after %.1f s\n",
                       TEST,
                       st.tracks[static_cast<za::SizeT>(test.ent)].model->name,
                       static_cast<double>(test.frames) / 72.0);
            check(static_cast<float>(test.frames) / 72.f >= za::clamp(vr_amb_flies_delay.value, 0.f, 120.f) - 0.1f,
                  "the flies come only after the body has lain still for the delay");
            testGo(Step::Swarming);
            return;
        case Step::Swarming:
        {
            const Swarm* s = swarmOf(test.ent);
            if (!s)
            {
                check(false, "the swarm stays while its body lies there");
                testFinish();
                return;
            }
            // (until every fly has come: one each APPEAR_STEP, faded in over 0.5 s; 16 at his Flies per Swarm 2 took
            // 7.2 s, past the old fixed 5 s: "all its flies drawn" failed most runs, ambfix3)
            if (test.frames < 72 * 5 ||
                now - s->born < static_cast<double>(APPEAR_STEP * static_cast<float>(s->count) + 0.6f))
            {
                return;
            }
            Con_Printf("%s: drawn %d, %u flies built of %d, the body seen %.3f s ago, %.0f units away\n",
                       TEST,
                       s->drawn ? 1 : 0,
                       st.stats.flies,
                       s->count,
                       now - s->seen,
                       static_cast<double>(s->dist));
            check(s->drawn && st.stats.flies >= static_cast<za::U32>(s->count), "all its flies drawn after they came");
            float most = 0.f;
            for (int j = 0; j < s->count; ++j)
            {
                for (int k = 0; k < 50; ++k)
                {
                    most = za::max(most, glm::length(flyAt(*s, j, now + k * 0.1, 0.f) - s->centre));
                }
            }
            check(most < s->radius * 1.6f + 4.f, "settled flies stay round the body");
            Con_Printf("%s: %d flies, the farthest %.1f units from the body (radius %.0f)\n", TEST, s->count, most, s->radius);
            // ambfix3: they buzz above the body's top (its ragdoll's bones as they lie), landing on it, never inside
            {
                const Track& t     = st.tracks[static_cast<za::SizeT>(test.ent)];
                int          below = 0, landed = 0, samples = 0;
                float        sumZ = 0.f;
                for (int j = 0; j < s->count; ++j)
                {
                    for (int k = 0; k < 80; ++k)
                    {
                        const glm::vec3 p = flyAt(*s, j, now + k * 0.1, 0.f);
                        landed += za::fabs(p.z - (s->top + 0.5f)) < 0.05f;
                        below += p.z < s->top - 0.5f;
                        sumZ += p.z - s->top;
                        ++samples;
                    }
                }
                const float mean = sumZ / static_cast<float>(za::max(samples, 1));
                Con_Printf(
                    "%s: the body's top %.1f (%s; its origin z %.1f), the swarm %.1f above it; flies a mean %.1f "
                    "above it, %d of %d samples below it, %d landed\n",
                    TEST,
                    static_cast<double>(s->top),
                    s->boxFrom == 2   ? "its ragdoll's bones"
                    : s->boxFrom == 1 ? "its frame's box"
                                      : "a guess",
                    static_cast<double>(t.pos.z),
                    static_cast<double>(s->centre.z - s->top),
                    static_cast<double>(mean),
                    below,
                    samples,
                    landed);
                check(s->boxFrom > 0, "the swarm placed over the body as drawn (its bones or its frame's box)");
                check(below == 0, "no fly below the body's top (inside the body)");
                check(mean >= flyHeight() * 0.8f, "the flies buzz above the body's top by Height Above Body");
                check(landed > 0, "flies land on the body's top now and then");
            }
            // You walk up to it: they scatter
            // (beside its origin, as before ambfix3 put the swarm over the body's top: in the open, not the ceiling)
            Cbuf_AddText(va("noclip; setpos %.0f %.0f %.0f\n", s->origin.x + 40.f, s->origin.y, s->origin.z + 10.f));
            testGo(Step::Disturbed);
            return;
        }
        case Step::Disturbed:
        {
            const Swarm* s = swarmOf(test.ent);
            if (test.frames < 12 || !s)
            {
                if (!s && test.frames >= 12)
                {
                    check(false, "the swarm stays when you come near");
                    testFinish();
                }
                return;
            }
            check(scatterOf(*s, now) > 0.5f, "flies scatter when you come near the body");
            testGo(Step::Settled);
            return;
        }
        case Step::Settled:
        {
            const Swarm* s = swarmOf(test.ent);
            if (!s || test.frames < static_cast<int>((settleTime() + 0.5f) * 72.f))
            {
                return;
            }
            check(scatterOf(*s, now) < 0.05f, "they settle again once you stand still");
            Cbuf_AddText("vr_scene_clean corpses\n");
            testGo(Step::Cleaned);
            return;
        }
        case Step::Cleaned:
        {
            // (waits for the swarm to go; 2 s at most: it goes 0.3 s after its body stops being sent)
            const Swarm* s    = swarmOf(test.ent);
            const bool   gone = s == nullptr || st.tracks[static_cast<za::SizeT>(test.ent)].model != s->model;
            if (!gone && test.frames < 144)
            {
                return;
            }
            if (!gone)
            {
                const Track&    t = st.tracks[static_cast<za::SizeT>(test.ent)];
                const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
                Con_Printf("vr_amb_flies_test: the body last seen %.2f s ago, %.0f units away, in sight %d\n",
                           now - t.seen,
                           s->dist,
                           inSight(view, bodySpot(*s)) ? 1 : 0);
            }
            check(gone, "the swarm gone with its body");
            Cbuf_AddText("vr_test_spawn 0; impulse 241\n");
            testGo(Step::RemoveSpawn);
            return;
        }
        // panelstudio (his note of 2026-12-05: "if I ... remove it with the tool gun, flies spawn in the position where
        // the enemy used to be ... it shouldn't count as a death"): the toolgun's Remove is no death, no flies after it.
        case Step::RemoveSpawn:
        {
            glm::vec3 at{0.f};
            const int num = test.frames < 36 ? 0 : nearestMonster(true, at);
            if (!num)
            {
                return;
            }
            test.spot = at;
            test.near = 0;
            toolgunRemove(num);
            Con_Printf("%s: a living monster (entity %d) removed with the toolgun at %.0f %.0f %.0f\n",
                       TEST,
                       num,
                       at.x,
                       at.y,
                       at.z);
            testGo(Step::RemoveWatch);
            return;
        }
        case Step::RemoveWatch:
            test.near += swarmNear(test.spot, false) ? 1 : 0;
            if (test.frames < watchFrames())
            {
                return;
            }
            check(test.near == 0,
                  va("a living monster removed with the toolgun: no flies where it stood (%d frames with)", test.near));
            Cbuf_AddText("vr_test_spawn 0; impulse 241\n");
            testGo(Step::KillSpawn);
            return;
        case Step::KillSpawn:
            if (test.frames < 36)
            {
                return;
            }
            Cbuf_AddText("vr_test_kill 1\n");
            testGo(Step::KillDead);
            return;
        case Step::KillDead:
        {
            // (its corpse once it lies still: its death frames played, before the flies' delay)
            glm::vec3 at{0.f};
            const int num = test.frames < 72 ? 0 : nearestMonster(false, at);
            if (!num)
            {
                return;
            }
            test.spot = at;
            test.near = 0;
            toolgunRemove(num);
            Con_Printf("%s: a corpse (entity %d) removed with the toolgun at %.0f %.0f %.0f\n", TEST, num, at.x, at.y, at.z);
            testGo(Step::KillWatch);
            return;
        }
        case Step::KillWatch:
            // (a body's swarm only: a gib its death threw may get flies, his "if it was because some small gibs were
            // generated, that's fine")
            test.near += swarmNear(test.spot, true) ? 1 : 0;
            if (test.frames < watchFrames())
            {
                return;
            }
            check(test.near == 0,
                  va("a corpse removed with the toolgun: no flies on a body where it lay (%d frames with)", test.near));
            Cvar_SetValueQuick(&vr_amb_flies, 0.f);
            testGo(Step::Off);
            return;
        case Step::Off:
            if (test.frames < 3)
            {
                return;
            }
            check(st.swarms.empty() && st.verts.empty(), "Flies Off: no swarm kept, nothing drawn");
            testFinish();
            return;
        default:
            return;
    }
}

void init()
{
    Cmd_AddCommand("vr_amb_flies_test", test_f); // vr_amb_flies_test [map]
}

void prepare()
{
    st.buzz = S_PrecacheSound(BUZZ_SOUND);
    if (const sfxcache_t* c = st.buzz ? S_LoadSound(st.buzz) : nullptr; c && c->speed > 0)
    {
        st.buzzSeconds = static_cast<float>(c->length) / static_cast<float>(c->speed);
    }
}

void draw()
{
    if (level() == 0 || !cl.worldmodel)
    {
        if (!st.swarms.empty() || st.verts.capacity() != 0)
        {
            st.swarms.clear();
            st.verts.clear();
            st.verts.shrinkToFit();
            st.stats = Stats{};
        }
        return;
    }
    if (st.frame != host_framecount)
    {
        st.frame        = host_framecount;
        const double t0 = Sys_DoubleTime();
        update();
        st.stats.frameMs    = (Sys_DoubleTime() - t0) * 1000.0;
        st.stats.frameMsAvg = st.stats.frameMsAvg * 0.95 + st.stats.frameMs * 0.05;
    }
    buildVertices();
    if (!st.verts.empty())
    {
        QVR_GPU_PROFILE("vr flies");
        ambwebs::drawVertices(st.verts.data(), static_cast<int>(st.verts.size()));
    }
}

bool idle()
{
    return level() == 0 || st.swarms.empty();
}

const char* pageLine(const int line)
{
    if (line == 0)
    {
        return va("Swarms: %u (%u drawn), %u flies drawn, %u scatters",
                  st.stats.swarms,
                  st.stats.drawnSwarms,
                  st.stats.flies,
                  st.stats.scatters);
    }
    return va("CPU %.3f ms a frame; buzzes played %u", st.stats.frameMsAvg, st.stats.buzzes);
}

} // namespace qvr::ambflies
