// vr_amb_flies.cpp -- flies round corpses and gibs (ambwebs): vr_amb_flies.hpp says how.

#include "vr_amb_flies.hpp"
#include "vr_amb_webs.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"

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
#include "world.h"

#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_amb.hpp"

#include "vr_api_render.h"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_testkit.hpp"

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
    glm::vec3       centre{0.f};
    glm::vec3       half{0.f}; // the body's half size (where flies land)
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

[[nodiscard]] za::U32 hashU32(za::U32 x)
{
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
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
        const za::U32 land = k ^ static_cast<za::U32>(za::floor(cyc)) * 0x85ebca6bu;
        const glm::vec3 spot{(hash01(land ^ 9u) - 0.5f) * 1.2f * s.half.x, (hash01(land ^ 10u) - 0.5f) * 1.2f * s.half.y, 0.5f};
        const float in = smooth(0.f, 0.05f, phase) * (1.f - smooth(0.3f, 0.35f, phase));
        p              = p + (spot - p) * in;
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
    const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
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
                    (now - t.seen > 0.3 && s.dist < 1000.f && inSight(view, s.centre));
        if (!gone && t.seen == now)
        {
            const glm::vec3 c{t.pos.x, t.pos.y, s.centre.z};
            if (glm::length(glm::vec3{t.pos.x, t.pos.y, 0.f} - glm::vec3{s.centre.x, s.centre.y, 0.f}) > 40.f)
            {
                gone = true; // (moved far: carried off)
            }
            else if (t.stillSince == now)
            {
                scatter(s, now); // (the body hit, kicked or moved)
            }
            (void)c;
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
        s.ent   = num;
        s.model = e->model;
        s.born  = now;
        s.seen  = now;
        s.seed  = hashU32(static_cast<za::U32>(num) * 0x27d4eb2du ^ static_cast<za::U32>(t.stillSince * 1000.0));
        const glm::vec3 mins{e->model->mins[0], e->model->mins[1], e->model->mins[2]};
        const glm::vec3 maxs{e->model->maxs[0], e->model->maxs[1], e->model->maxs[2]};
        const bool      gib = kind == BodyKind::Gib;
        s.half              = gib ? glm::vec3{4.f, 4.f, 2.f}
                                  : glm::vec3{za::clamp((maxs.x - mins.x) * 0.3f, 8.f, 32.f),
                                              za::clamp((maxs.y - mins.y) * 0.3f, 8.f, 32.f),
                                              6.f};
        s.centre            = glm::vec3{t.pos.x, t.pos.y, t.pos.z + (gib ? 1.f : za::clamp(mins.z, -40.f, 0.f) + 4.f)};
        s.radius            = gib ? rad * 0.6f : rad;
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
            if (test.frames < 72 * 5)
            {
                return;
            }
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
            // You walk up to it: they scatter
            Cbuf_AddText(va("noclip; setpos %.0f %.0f %.0f\n", s->centre.x + 40.f, s->centre.y, s->centre.z + 30.f));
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
                           inSight(view, s->centre) ? 1 : 0);
            }
            check(gone, "the swarm gone with its body");
            Cvar_SetValueQuick(&vr_amb_flies, 0.f);
            testGo(Step::Off);
            return;
        }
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
