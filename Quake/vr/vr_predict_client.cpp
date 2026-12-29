#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "edict.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_netragdoll.hpp"
#include "vr_netmove_client.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_net.hpp"
#include "vr_api_phys.h"
#include "vr_pmove.hpp"
#include "vr_seat.hpp"
#include "vr_move_limits.hpp"
#include "vr_units.hpp"
#include "vr_api_host.h"

#include "vr_api_proto.h"
#include "vr_api_phys.h"
#include "vr_climb.hpp"
#include "vr_posture_queries.hpp"
#include "vr_climbrope.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "vr_slide.hpp"
#include "cvars/vr_cvars_hull.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "cvars/vr_cvars_mp.hpp"
#include "cvars/vr_cvars_net.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "vr_hull.hpp"
#include "cvars/vr_cvars_hull.hpp"
#include "vr_brushes.hpp"
#include "vr_geom.hpp"
#include "vr_netsnap.hpp"
#include "vr_physics.hpp"
#include "vr_protocol.hpp"
#include "vr_trace_client.hpp"
#include "vr_mem.hpp"

#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memmove.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_predict_client.hpp"
#include "vr_predict_internal.hpp"
#include "vr_seat_dispatch.hpp"
#include "q_edict_flags.h"
namespace qvr::predict
{
namespace
{

constexpr int   pastRing = 64;   // predictions kept by move number (netmove::ring)
constexpr float snapAt   = 64.f; // a correction this long is a teleport: drawn at once, not eased
constexpr float easeTime = 0.1f; // a correction's offset decays by e in this long

// ---------------------------------------------------------------------------------------------------------------------
// Client

struct Past
{
    za::U32 seq{0};
    vec3_t  org{0.f, 0.f, 0.f};
    vec3_t  vel{0.f, 0.f, 0.f};    // (B14: his move's result, compared bit for bit with the server's)
    int     on{0};                 // the mover he stood on after it (0: none) ...
    vec3_t  liftAt{0.f, 0.f, 0.f}; // ... where the replay had it
    bool    contact{false};        // this move landed him on a moving mover or one pushed him (B18)
};

// NOLINTNEXTLINE(clang-analyzer-optin.performance.Padding): fields kept in their reading order (one per seat)
struct ClientPredict
{
    struct ReplayInput
    {
        za::U32      seq{};
        float        scale{};
        pmove::Input input{};
    };
    ReplayInput inputs[pastRing]{};
    // The server's newest state (QVR_SVC_PREDICT).
    bool         have{false};
    za::U32      seq{0};
    int          bits{0};
    vec3_t       origin{}, velocity{}, groundNormal{0.f, 0.f, 1.f};
    float        groundAge{1e6f};
    pmove::Rules rules;
    float        hullWidth{0.f}; // the server's vr_hull_width (0: Quake's hull 1)
    struct Mover
    {
        int    num{0};
        vec3_t at{0.f, 0.f, 0.f}; // (B24) its exact origin at the state
        vec3_t vel{0.f, 0.f, 0.f};
        float  left{0.f};
    };
    Mover movers[maxMovers]; // the movers near him in motion (B8e)
    int   numMovers{0};
    // (B24) the server's tick, seconds: a mover goes on by one a move in his replay (the server's move buffer runs one
    // of his moves a tick), not by his move's own time (his frames' clock: a few percent off the server's, a lift's
    // step with it); 0: an older state, the move's time
    float             serverTick{0.f};
    float             holdLeft{0.f};                            // .teleport_time less the message's time
    float             jumpDir[2]{0.f, 0.f};                     // .movedir's x, y (a water jump's push)
    int               waterLevel{0}, waterType{CONTENTS_EMPTY}; // the water his last move found (B11b part 2)
    float             crawl[2]{0.f, 0.f};                       // the crawl's own speed (lying down: B8g)
    slide::Slide      slide; // a headset's slide at the state (B14: the times against the replay's clock, 0 there)
    int               slideBits{0};      // ... its record's bits (a snapshot's same record)
    float             staminaLeft{1e9f}; // ... his stamina at the state
    walljump::State   wallJump;          // wall jumps' memory at the state (vr_walljump.hpp)
    float             walkLeft{-1.f};    // his room-scale budget at the state (vr_moveguard.hpp; -1 full: review B6)
    pmove::Mantle     mantle;            // mantling: its way and time at the state (B8h)
    pmove::Hang       hang;              // hanging: the holds, the hands' last places, the owed at the state (B8i)
    climb::TakeRules  take; // the take's rules (not enabled: none) and press memory at the state (B8j part 2)
    climb::TakeMemory takeMem;
    pmove::Grapple    grapple;        // the grapple's rope in his moves at the state (B8j part 4; not on: none)
    bool   grappleOffNow{false};      // this state has the hook come off that the last one held him by (not predicted)
    bool   transNow{false};           // this state begins a mantle the last one hung (the server's test: not predicted)
    vec3_t transError{0.f, 0.f, 0.f}; // the part of `error` that is such a transition's (eased in, apart)
    bool   fresh{false};              // a new state since the last replay

    // The replay.
    int     frame{-1}; // host_framecount of the last one
    Past    past[pastRing], cur[pastRing];
    vec3_t  error{0.f, 0.f, 0.f}; // the eased correction drawn on top
    vec3_t  drawn{0.f, 0.f, 0.f};
    bool    drawing{false};
    vec3_t  velocity1{0.f, 0.f, 0.f}; // his velocity after his newest move (ownVelocity)
    za::U32 lastNewest{0};            // the newest move sent at the last frame ...
    double  lastNewTime{0.0};         // ... when it was first seen (realtime), and its frame's time
    float   lastDt{0.f};
    double  lastRelink{0.0};                     // realtime of the last frame drawn (the offset's decay)
    int     ridden{0};                           // the brush entity he stands on (drawn where his replay has it) ...
    vec3_t  riddenAt{0.f, 0.f, 0.f};             // ... its newest place at the last replay
    vec3_t  riddenVel{0.f, 0.f, 0.f};            // ... its motion between the newest messages
    float   riddenBefore{0.f}, riddenAfter{0.f}; // ... the replay's time before and after its newest move
    float   drawFrac{1.f};                       // how far through his newest move he is drawn
    float   riddenLeft{0.f};                     // the time to its stop
    vec3_t  liftError{0.f, 0.f, 0.f}; // the part of `error` that is the lift's own (its place's prediction moved): it
                                      // eases in under him with him, the lift drawn with it

    // vr_mp_predict_report.
    int       states{0}, frames{0}, unpredicted{0}, unWalked{0};
    long long depthSum{0};
    int       corrN{0}, flatN{0}, airN{0}, rideN{0};      // (rideN: states a lift under him moved since the last)
    int       contactN{0};                                // (B18: corrections of a move that met a mover, apart) ...
    float     contactMax{0.f};                            // ... the longest
    int       swimN{0}, wjN{0}, landMovingN{0}, pushN{0}; // (states swimming, in a water jump; replays landing him on a
                                                    // brush model still moving; replayed moves a mover pushed him)
    int   crawlN{0};                  // (states lying down: the lying box, B8g)
    int   slideN{0};                  // (states sliding: a headset's slide, B14)
    int   grappleN{0};                // (states with the grapple's rope in his moves: B8j part 4) ...
    float grappleMax{0.f};            // ... the longest correction of one
    int   grappleOffN{0};             // (corrections at the hook's coming off) ...
    float grappleOffMax{0.f};         // ... the longest
    int   mantleN{0};                 // (states mantling: B8h)
    int   hangN{0};                   // (states hanging, walked move by move: B8i) ...
    float hangZ0{0.f}, hangRise{0.f}; // ... the first one's height since the reset, the most above it
    int   transN{0};                  // (corrections at a hang's mantle starting: B8i) ...
    float transMax{0.f};              // ... the longest
    float swimMax{0.f}, liftMax{0.f}; // (liftMax: the lift's own predicted place moved under him, a state)
    float corrMax{0.f}, corrSum{0.f}, flatMax{0.f}, airMax{0.f}, errMax{0.f};
    // B14: the determinism of his moves -- his replay's result for the move a new state is after, against the server's,
    // bit for bit (origin; velocity apart: the server's frame may change it after his moves), and FNV-1a hashes of both.
    int     exactN{0}, exactMiss{0}, velMiss{0}, exactHeld{0};
    float   exactMax{0.f}; // (the farthest a result missed by)
    za::U64 hashSv{14695981039346656037ull}, hashCl{14695981039346656037ull};

    // vr_mp_predict_probe.
    bool    probing{false};
    char    probeLabel[32]{};
    int     probeFrame{0};
    za::U32 probeMove{0};  // the newest move sent when armed
    za::U32 jumpTraced{0}; // vr_mp_watch: the move whose replayed jump was printed last
    za::U32 slideTraced{0};
    double  probeTime{0.0};
    vec3_t  probeOrg{0.f, 0.f, 0.f};
};
[[nodiscard]] SeatCtx predictionContext()
{
    return seat::currentCtx(glm::vec3{0.f});
}
ClientPredict& prediction(const SeatCtx& ctx)
{
    return seat::part<ClientPredict>(ctx.mutableSeat(), seat::Part::Predict);
}

// (B13) The corrections since the game started and their lengths' sum (never reset: the net HUD's rate over its window);
// only those of half a unit or more (a state's replay off by less is not seen: most states' are 0 to a few hundredths)
constexpr float hudCorrectionMin = 0.5f;
struct CorrectionTotals
{
    za::U64 n{0};
    double  sum{0.0};
};
CorrectionTotals& totals(const SeatCtx& ctx)
{
    return seat::part<CorrectionTotals>(ctx.mutableSeat(), seat::Part::PredictTotals);
}

// A brush model of the map (a door, a lift) in the newest message, unturned: a move meets it there.
[[nodiscard]] bool brushMover(const SeatCtx& ctx, const entity_t& e)
{
    return e.model && e.model->type == mod_brush && e.model->name[0] == '*' && e.msgtime == ctx.client().mtime[0] &&
           e.msg_angles[0][0] == 0.f && e.msg_angles[0][1] == 0.f && e.msg_angles[0][2] == 0.f;
}

// Brush entity `num`'s motion as the newest state sent it, units a second (0: still or not near him) -> the time to its
// stop, seconds.
float moverVel(const ClientPredict& cp, int num, vec3_t out)
{
    for (int k = 0; k < cp.numMovers; k++)
    {
        if (cp.movers[k].num == num)
        {
            VectorCopy(cp.movers[k].vel, out);
            return cp.movers[k].left;
        }
    }
    VectorCopy(vec3_origin, out);
    return 0.f;
}

// ... where it will be `t` seconds of the server's ticks after the newest message (B8e: a lift or door goes on to its
// stop; the server runs a move before the movers of its frame, so the replay's first move meets them where the message
// has them). (B24) From its exact place in the state (the entity update's is to 1/16 unit: a replay's lift up to 1/32
// off, his place on it with it).
void moverAt(const SeatCtx& ctx, const ClientPredict& cp, int num, float t, vec3_t out)
{
    for (int k = 0; k < cp.numMovers; k++)
    {
        if (cp.movers[k].num == num)
        {
            VectorMA(cp.movers[k].at, q_min(t, cp.movers[k].left), cp.movers[k].vel, out);
            return;
        }
    }
    VectorCopy(ctx.entities()[num].msg_origins[0], out);
}

// The client's world as a move sees it: the map's hull 1 and the brush models (doors, lifts) where they will be.
// (The narrowed box, the server's vr_hull_width, through vr_hull.cpp's brushes rebuilt from this map: as SV_Move meets it.)
struct ClientBody final : pmove::Body
{
    const SeatCtx& ctx;
    ClientPredict& cp;
    float          boxHeight;
    ClientBody(const SeatCtx& owner, ClientPredict& state) : ctx(owner), cp(state), boxHeight(state.rules.boxHeight)
    {
    }
    MoveTrace traceLog{"cl"};
    int       hit{0};        // the brush entity the last trace met (0: the world or none)
    int       ground{0};     // ... the floor last met
    float     moveTime{0.f}; // the replay's time before this move (the movers' motion)

    int contents(const float* p) override
    {
        // (SV_PointContents: the world's hull 0, a current as water)
        int carved = 0;
        if (VR_GeomodPointContents(p, &carved))
        {
            return carved; // (the carved world's replica: vr_geomod_net.cpp)
        }
        const int cont = SV_HullPointContents(&ctx.client().worldmodel->hulls[0], 0, const_cast<float*>(p));
        return cont <= CONTENTS_CURRENT_0 && cont >= CONTENTS_CURRENT_DOWN ? CONTENTS_WATER : cont;
    }

    // His box from `start` to `end` against brush entity `k` placed at `at`.
    trace_t moverTrace(int k, const float* at, const float* start, const float* end)
    {
        const entity_t& e      = ctx.entities()[k];
        const bool      narrow = (cp.bits & bitHullBrushModels) != 0;
        vec3_t          s, t;
        VectorSubtract(start, at, s);
        VectorSubtract(end, at, t);
        trace_t tr;
        ZA_MEMSET(&tr, 0, sizeof(tr));
        tr.fraction = 1.f;
        tr.allsolid = true;
        VectorCopy(end, tr.endpos);
        if (brushes::isGroup(e.model))
        {
            // geomoddraw: a crater group's pieces met by hull 1's box (its model keeps no hull 1: brushes::merge)
            const hull_t& h1 = e.model->hulls[1];
            (void)brushes::clipBox(e.model, geom::vec(s), geom::vec(h1.clip_mins), geom::vec(h1.clip_maxs), geom::vec(t), tr);
            if (tr.fraction == 1.f)
            {
                VectorCopy(end, tr.endpos);
            }
        }
        else if (!narrow || !hull::clientPlayerTrace(ctx.client().worldmodel, e.model, cp.hullWidth, boxHeight, s, t, tr))
        {
            hull_t* h = &e.model->hulls[1];
            SV_RecursiveHullCheck(h, h->firstclipnode, 0.f, 1.f, s, t, &tr);
        }
        if (tr.fraction != 1.f)
        {
            VectorAdd(tr.endpos, at, tr.endpos);
        }
        return tr;
    }

    // The movers going on after his move (the server runs them after the players in its frame): the one he stands on
    // carries him, and one moving into him pushes him by its move (SV_PushMove: a box left inside the pusher's new
    // place -- the fall onto a rising lift that meets it between his moves; B8f) -> the one he stands on (0: none),
    // `liftAt` its new place.
    int moversAfter(float dt, vec3_t liftAt)
    {
        VectorCopy(vec3_origin, liftAt);
        const int on = (flags & FL_ONGROUND) && ground > 0 && ground < ctx.client().num_entities ? ground : 0;
        for (const int k : worldtrace::brushModelEntities()) // (the message's brush models: mpreview B3)
        {
            vec3_t v;
            if (!brushMover(ctx, ctx.entities()[k]) || (k != on && moverVel(cp, k, v) <= 0.f))
            {
                continue;
            }
            vec3_t was, now;
            moverAt(ctx, cp, k, moveTime, was);
            moverAt(ctx, cp, k, moveTime + dt, now);
            if (k == on)
            {
                VectorCopy(now, liftAt);
            }
            else if (VectorCompare(was, now) || !moverTrace(k, now, origin, origin).startsolid)
            {
                continue;
            }
            else
            {
                pushedNow = true;
                pushedBy  = k;
            }
            for (int i = 0; i < 3; i++)
            {
                origin[i] += now[i] - was[i];
            }
        }
        return on;
    }
    bool pushedNow{false}; // (vr_mp_watch's trace)
    int  pushedBy{0};      // (B18) ... the mover that pushed him in this move

    trace_t trace(const float* start, const float* end) override
    {
        trace_t best;
        ZA_MEMSET(&best, 0, sizeof(best));
        best.fraction = 1.f;
        best.allsolid = true;
        VectorCopy(end, best.endpos);
        if (!hull::clientPlayerTrace(ctx.client().worldmodel, ctx.client().worldmodel, cp.hullWidth, boxHeight, start, end, best))
        {
            hull_t* hull = &ctx.client().worldmodel->hulls[1];
            SV_RecursiveHullCheck(hull, hull->firstclipnode, 0.f, 1.f, const_cast<float*>(start), const_cast<float*>(end), &best);
        }
        {
            // A carved world's crater (the replica of the server's: vr_geomod_net.cpp) with his box, as SV_Move meets it.
            const float half = (cp.hullWidth > 0.f ? cp.hullWidth : 32.f) * 0.5f;
            const float lo[3]{-half, -half, -24.f}, hi[3]{half, half, -24.f + (boxHeight > 0.f ? boxHeight : 56.f)};
            (void)geomodnet::clientTrace(start, lo, hi, end, best);
        }
        hit = 0;
        for (const int k : worldtrace::brushModelEntities()) // (the message's brush models: mpreview B3)
        {
            const entity_t& e = ctx.entities()[k];
            if (!brushMover(ctx, e))
            {
                continue;
            }
            vec3_t at;
            moverAt(ctx, cp, k, moveTime, at);
            const trace_t tr = moverTrace(k, at, start, end);
            // (SV_ClipToLinks' choice)
            if (tr.allsolid || tr.startsolid || tr.fraction < best.fraction)
            {
                const bool wasStuck = best.startsolid;
                best                = tr;
                best.startsolid     = best.startsolid || wasStuck;
                hit                 = k;
            }
            else if (tr.startsolid)
            {
                best.startsolid = true;
            }
        }
        // Both traces meet entities, using the same synchronized rule as VR_HullEntBox.
        const float width = hull::entityWidth(cp.hullWidth, vr_hull_ent_width.value);
        const float half  = (width > 0.f ? width : 32.f) * 0.5f;
        const float mins[3]{-half, -half, -24.f}, maxs[3]{half, half, -24.f + (boxHeight > 0.f ? boxHeight : 56.f)};
        if (climbrope::clientSolidTrace(start, mins, maxs, end, best))
        {
            hit = 0;
        }
        if (netrag::clientBodyTrace(ctx, moveTime, start, mins, maxs, end, best)) // (a staggering enemy's body: flatshove)
        {
            hit     = 0;
            bodyMet = true;
        }
        traceLog.logTrace("box", start, end, best);
        return best;
    }
    bool metBsp(const trace_t&) override
    {
        return true;
    }
    int carvedGround(const trace_t& tr) override
    {
        if (hit != 0 || geomod::boxCount() == 0)
        {
            return VR_GRIP_NONE; // (a door, a lift; no hole)
        }
        const float half = (cp.hullWidth > 0.f ? cp.hullWidth : 32.f) * 0.5f;
        const float lo[3]{-half, -half, -24.f}, hi[3]{half, half, -24.f + (boxHeight > 0.f ? boxHeight : 56.f)};
        return geomodnet::carvedGround(ctx.client().worldmodel, tr.endpos, lo, hi, tr.plane.normal);
    }
    trace_t line(const float* start, const float* end) override
    {
        // (the world's hull 0, then the brush models where they will be: MOVE_NOMONSTERS)
        trace_t best;
        ZA_MEMSET(&best, 0, sizeof(best));
        best.fraction = 1.f;
        best.allsolid = true;
        VectorCopy(end, best.endpos);
        hull_t* hull = &ctx.client().worldmodel->hulls[0];
        SV_RecursiveHullCheck(hull, hull->firstclipnode, 0.f, 1.f, const_cast<float*>(start), const_cast<float*>(end), &best);
        const float point[3]{0.f, 0.f, 0.f};
        (void)geomodnet::clientTrace(start, point, point, end, best); // (a carved world's crater: vr_geomod_net.cpp)
        for (const int k : worldtrace::brushModelEntities())          // (the message's brush models: mpreview B3)
        {
            if (!brushMover(ctx, ctx.entities()[k]))
            {
                continue;
            }
            vec3_t at, s, t;
            moverAt(ctx, cp, k, moveTime, at);
            VectorSubtract(start, at, s);
            VectorSubtract(end, at, t);
            trace_t tr;
            ZA_MEMSET(&tr, 0, sizeof(tr));
            tr.fraction = 1.f;
            tr.allsolid = true;
            VectorCopy(t, tr.endpos);
            hull_t* h = &ctx.entities()[k].model->hulls[0];
            SV_RecursiveHullCheck(h, h->firstclipnode, 0.f, 1.f, s, t, &tr);
            if (tr.allsolid || tr.startsolid || tr.fraction < best.fraction)
            {
                VectorAdd(tr.endpos, at, tr.endpos);
                best = tr;
            }
        }
        traceLog.logTrace("line", start, end, best);
        return best;
    }
    bool overDropoff(const float* vel, float speed) override
    {
        // (VR_HullOverDropoff: a point at the box's leading edge, its feet, finds no floor within 34 units; with
        // vr_hull_edge_probe the narrowed box's edge, and a point in solid has floor)
        const bool  fix  = (cp.bits & bitEdgeProbe) != 0;
        const float edge = fix && cp.hullWidth > 0.f ? q_min(16.f, za::clamp(cp.hullWidth, 8.f, 32.f) * 0.5f) : 16.f;
        vec3_t      start, stop;
        start[0] = stop[0] = origin[0] + vel[0] / speed * edge;
        start[1] = stop[1] = origin[1] + vel[1] / speed * edge;
        start[2]           = origin[2] - 24.f;
        stop[2]            = start[2] - 34.f;
        trace_t tr;
        ZA_MEMSET(&tr, 0, sizeof(tr));
        tr.fraction = 1.f;
        tr.allsolid = true;
        VectorCopy(stop, tr.endpos);
        hull_t* hull = &ctx.client().worldmodel->hulls[0];
        SV_RecursiveHullCheck(hull, hull->firstclipnode, 0.f, 1.f, start, stop, &tr);
        const float point[3]{0.f, 0.f, 0.f};
        (void)geomodnet::clientTrace(start, point, point, stop, tr); // (geomodtraces: a crater's rim, as the server's)
        bool  solid    = tr.startsolid;
        float fraction = tr.fraction;
        // (and the brush models: MOVE_NOMONSTERS meets them -- the lift or door he walks on, B8d)
        for (const int k : worldtrace::brushModelEntities())
        {
            if (fraction != 1.f)
            {
                break;
            }
            const entity_t& e = ctx.entities()[k];
            if (!brushMover(ctx, e))
            {
                continue;
            }
            vec3_t at, s, t;
            moverAt(ctx, cp, k, moveTime, at);
            VectorSubtract(start, at, s);
            VectorSubtract(stop, at, t);
            trace_t et;
            ZA_MEMSET(&et, 0, sizeof(et));
            et.fraction = 1.f;
            et.allsolid = true;
            VectorCopy(t, et.endpos);
            hull_t* h = &e.model->hulls[0];
            SV_RecursiveHullCheck(h, h->firstclipnode, 0.f, 1.f, s, t, &et);
            if (et.allsolid || et.startsolid || et.fraction < fraction)
            {
                fraction = et.fraction;
                solid    = solid || et.startsolid;
            }
        }
        return fraction == 1.f && !(fix && solid);
    }
    void floorMet(const trace_t&) override
    {
        ground = hit;
    }
    bool jumpedNow{false}; // (vr_mp_watch's trace)
    void jumped() override
    {
        jumpedNow = true;
    }
    void steppedOnto(const trace_t&) override
    {
        ground = hit;
    }
};

[[nodiscard]] bool clientActive(const SeatCtx& ctx, const ClientPredict& cp)
{
    return vr_net_predict.value != 0.f && cp.have && (cp.bits & bitWalked) && netmove::clientUses() &&
           cls.signon == SIGNONS && !cls.demoplayback && ctx.client().worldmodel && ctx.client().viewentity > 0 &&
           ctx.client().viewentity < ctx.client().num_entities;
}


// FNV-1a over a vector's bytes (B14's move results).
[[nodiscard]] za::U64 hashOf(za::U64 h, const float* v)
{
    unsigned char bytes[sizeof(vec3_t)];
    ZA_MEMCPY(bytes, v, sizeof(bytes));
    for (const unsigned char c : bytes)
    {
        h = (h ^ c) * 1099511628211ull;
    }
    return h;
}

// The moves after the server's state replayed: the predicted origin (false: the moves are gone from the ring).
static const pmove::Input* replayInput(ClientPredict& cp, za::U32 seq, float scale)
{
    auto& cached = cp.inputs[seq % pastRing];
    if (!seq)
        return nullptr;
    if (cached.seq != seq || cached.scale != scale)
    {
        netmove::WireMove move;
        if (!netmove::clientMoveAt(seq, move))
            return nullptr;
        cached = {seq, scale, inputOf(move, scale)};
    }
    return &cached.input;
}

bool replay(const SeatCtx& ctx, ClientPredict& cp, vec3_t out, vec3_t before)
{
    ClientBody b{ctx, cp};
    VectorCopy(cp.origin, b.origin);
    VectorCopy(cp.velocity, b.velocity);
    b.flags = (cp.bits & bitOnGround ? FL_ONGROUND : 0) | (cp.bits & bitWaterJump ? FL_WATERJUMP : 0) |
              (cp.bits & bitJumpReleased ? FL_JUMPRELEASED : 0);
    VectorCopy(cp.groundNormal, b.groundNormal);
    b.groundAge  = cp.groundAge;
    b.holdLeft   = cp.holdLeft;
    b.jumpDir[0] = cp.jumpDir[0];
    b.jumpDir[1] = cp.jumpDir[1];
    b.waterLevel = b.thinkLevel = cp.waterLevel;
    b.waterType                 = cp.waterType;
    b.crawl[0]                  = cp.crawl[0];
    b.crawl[1]                  = cp.crawl[1];
    b.slide                     = cp.slide; // (his moves slide as on the server: B14)
    b.slideClock                = 0.0;
    b.staminaLeft               = cp.staminaLeft;
    b.wallJump                  = cp.wallJump; // (wall jumps: his moves jump off walls as on the server)
    b.mantle                    = cp.mantle;
    b.hang                      = cp.hang;
    b.grapple                   = cp.grapple; // (the grapple's rope holds and reels him as on the server: B8j part 4)
    climb::TakeRules  take      = cp.take;    // (his moves take holds as the server's do: B8j part 2)
    climb::TakeMemory takeMem   = cp.takeMem;
    const za::U32     newest    = netmove::clientNewest();
    if (newest < cp.seq || newest - cp.seq >= static_cast<za::U32>(pastRing))
    {
        return false;
    }
    if (cp.fresh)
    {
        cp.swimN += cp.waterLevel >= 2 ? 1 : 0;
        cp.crawlN += cp.bits & bitLying ? 1 : 0;
    }
    pmove::MoveNotes notes;
    const float      upm          = moveguard::unitsPerMetre(units::worldScale());
    bool             landedMoving = false; // (a move landed him on a lift or door still moving)
    int              depth        = 0;
    float            lastDt       = 0.f;
    bool             slidingHull  = false;
    float walkLeft = cp.walkLeft; // (his room-scale budget, the server's at the state: his moves cut as there, review B6)
    VectorCopy(b.origin, before);
    for (za::U32 s = cp.seq + 1; s <= newest; s++)
    {
        const auto* input = replayInput(cp, s, upm);
        if (!input)
        {
            return false;
        }
        VectorCopy(b.origin, before);
        b.jumpedNow     = false;
        pmove::Input in = *input;
        (void)moveguard::budget(walkLeft, in.roomscale, in.dt, upm);
        // The server lowers the collision hull on the next move after starting
        // a slide. A replay can reach a ramp long before that state arrives.
        if (b.slide.on && !slidingHull)
        {
            const float lowered = hull::bodyQueries().crouchHeight(ctx.client().worldmodel, slide::slideEye());
            if (lowered > 0.f && (b.boxHeight <= 0.f || lowered < b.boxHeight))
            {
                b.boxHeight = lowered;
                if (!cp.slide.on && s != cp.slideTraced && vr_mp_watch.value != 0.f)
                {
                    cp.slideTraced = s;
                    Con_Printf("mp_predict_slide_hull: move=%u ack=%u height=%.2f\n", s, cp.seq, b.boxHeight);
                }
            }
            slidingHull = true;
        }
        const bool inAir   = !(b.flags & FL_ONGROUND);
        const bool hangWas = b.hang.on;
        b.traceLog.select(s);
        if (b.traceLog.now)
        {
            Con_Printf("mp_tracelog: cl move=%u o=%.9g %.9g %.9g v=%.9g %.9g %.9g fl=%d dt=%.9g\n",
                       s,
                       b.origin[0],
                       b.origin[1],
                       b.origin[2],
                       b.velocity[0],
                       b.velocity[1],
                       b.velocity[2],
                       b.flags,
                       in.dt);
        }
        pmove::playerMove(b, in, cp.rules, &notes);
        if (b.traceLog.now)
        {
            Con_Printf("mp_tracelog: cl after o=%.9g %.9g %.9g v=%.9g %.9g %.9g\n",
                       b.origin[0],
                       b.origin[1],
                       b.origin[2],
                       b.velocity[0],
                       b.velocity[1],
                       b.velocity[2]);
        }
        b.traceLog.now = false;
        if (take.enabled)
        {
            if ((hangWas && !b.hang.on && !b.mantle.on) || b.mantledNow)
            {
                take.noGrabLeft = climb::regrabDelay; // (the server's climb lets go, or the mantle ends: its regrab delay)
            }
            const bool hangBefore = b.hang.on;
            take.noGrabLeft -= static_cast<float>(in.dt);
            hull::bodyQueries().worldGrips(b, takeMem, take, in, units::metresToUnits());
            if (b.hang.on && !hangBefore)
            {
                b.hang.minsZ        = take.minsZ;
                b.hang.maxsXY[0]    = take.maxsX;
                b.hang.maxsXY[1]    = take.maxsY;
                b.hang.mantleTime   = take.mantleTime;
                b.hang.mantleHeight = za::clamp(take.mantleHeight, 0.f, 40.f);
                b.hang.mantleSlope  = za::clamp(take.mantleSlope, 0.f, 60.f);
            }
            if (b.hang.on && !hangBefore && cp.fresh && vr_mp_watch.value != 0.f)
            {
                Con_Printf("mp_predict_take: replay s=%u seq=%u z=%.2f\n", s, cp.seq, b.origin[2]);
            }
        }
        // The lift under him goes on after his move, carrying him; one moving into him pushes him.
        vec3_t liftAt;
        b.pushedNow      = false;
        b.pushedBy       = 0;
        const float step = cp.serverTick > 0.f ? cp.serverTick : in.dt; // (B24: the movers go on by the server's tick)
        const int   on   = b.moversAfter(step, liftAt);
        cp.pushN += b.pushedNow && cp.fresh ? 1 : 0;
        vec3_t      onVel;
        const float onLeft = moverVel(cp, on, onVel); // (0 and still: none)
        landedMoving       = landedMoving || (inAir && on > 0 && onLeft > b.moveTime && VectorLength(onVel) > 0.f);
        lastDt             = step;
        b.moveTime += step;
        if (b.jumpedNow && s != cp.jumpTraced && vr_mp_watch.value != 0.f)
        {
            cp.jumpTraced = s; // (each move's jump once: a replay that moves it to another move prints that one)
            Con_Printf("mp_predict_jump: s=%u seq=%u bits=%d z=%.2f\n", s, cp.seq, cp.bits, cp.origin[2]);
        }
        if (vr_mp_watch.value >= 2.f && cp.fresh)
        {
            vec3_t      gv;
            const float gl = b.ground > 0 ? moverVel(cp, b.ground, gv) : 0.f;
            Con_Printf(
                "mp_predict_m: s=%u seq=%u y=%.2f z=%.2f vz=%.1f fl=%d dt=%.4f box=%.1f on=%d ground=%d lift=%.2f "
                "left=%.3f t=%.4f nm=%d\n",
                s,
                cp.seq,
                b.origin[1],
                b.origin[2],
                b.velocity[2],
                b.flags,
                in.dt,
                b.boxHeight,
                on,
                b.ground,
                liftAt[2],
                gl,
                b.moveTime,
                cp.numMovers);
        }
        Past& p = cp.cur[s % pastRing];
        p.seq   = s;
        VectorCopy(b.origin, p.org);
        VectorCopy(b.velocity, p.vel);
        p.on = on;
        VectorCopy(liftAt, p.liftAt);
        // (B18) his move's meeting with a mover: landed on one moving or pushed by one (see the correction's use)
        p.contact = (inAir && on > 0 && VectorLength(onVel) > 0.f) || b.pushedBy > 0;
        depth++;
    }
    VectorCopy(b.origin, out);
    VectorCopy(b.velocity, cp.velocity1);
    cp.depthSum += depth;
    const int ridden = (b.flags & FL_ONGROUND) && b.ground < ctx.client().num_entities ? b.ground : 0;
    // The lift he stands on, drawn where his replay has it at his newest move (B8e: it goes on in the replay, carrying
    // him; B8d's carry between states, its newest place since the last, is that replay's own now).
    const bool liftMoved = ridden > 0 && ridden == cp.ridden &&
                           !VectorCompare(ctx.entities()[ridden].msg_origins[0], cp.riddenAt);
    cp.ridden            = ridden;
    VectorCopy(vec3_origin, cp.riddenVel);
    if (ridden > 0)
    {
        VectorCopy(ctx.entities()[ridden].msg_origins[0], cp.riddenAt);
        cp.riddenLeft   = moverVel(cp, ridden, cp.riddenVel);
        cp.riddenAfter  = b.moveTime;
        cp.riddenBefore = b.moveTime - lastDt;
    }
    cp.landMovingN += cp.fresh && landedMoving ? 1 : 0;

    if (cp.fresh)
    {
        // His move's result against the server's (B14): the last replay's for the move this state is after, bit for bit.
        const Past& mine = cp.past[cp.seq % pastRing];
        cp.exactHeld += cp.slideBits & 128 ? 1 : 0; // (a move held to the server's clock: his time, not his moves')
        if (mine.seq == cp.seq && (cp.bits & bitWalked) && !(cp.slideBits & 128))
        {
            const bool same = ZA_MEMCMP(mine.org, cp.origin, sizeof(vec3_t)) == 0;
            cp.exactN += same ? 1 : 0;
            cp.exactMiss += same ? 0 : 1;
            cp.exactMax = q_max(cp.exactMax, dist(mine.org, cp.origin));
            if (!same && vr_mp_watch.value != 0.f)
            {
                Con_Printf("mp_predict_exact_miss: seq=%u mine=%.6f %.6f %.6f sv=%.6f %.6f %.6f states=%d\n",
                           cp.seq,
                           mine.org[0],
                           mine.org[1],
                           mine.org[2],
                           cp.origin[0],
                           cp.origin[1],
                           cp.origin[2],
                           cp.states);
            }
            const bool velSame = ZA_MEMCMP(mine.vel, cp.velocity, sizeof(vec3_t)) == 0;
            cp.velMiss += velSame ? 0 : 1;
            if (!velSame && vr_mp_watch.value != 0.f)
            {
                Con_Printf(
                    "mp_predict_vel_miss: seq=%u org_same=%d mine=%.6f %.6f %.6f sv=%.6f %.6f %.6f at=%.3f %.3f %.3f "
                    "bits=%d normal=%.4f %.4f %.4f\n",
                    cp.seq,
                    same ? 1 : 0,
                    mine.vel[0],
                    mine.vel[1],
                    mine.vel[2],
                    cp.velocity[0],
                    cp.velocity[1],
                    cp.velocity[2],
                    cp.origin[0],
                    cp.origin[1],
                    cp.origin[2],
                    cp.bits,
                    cp.groundNormal[0],
                    cp.groundNormal[1],
                    cp.groundNormal[2]);
            }
            cp.hashSv = hashOf(cp.hashSv, cp.origin);
            cp.hashCl = hashOf(cp.hashCl, mine.org);
        }
        // The correction: the newest move both this replay and the last one predicted, where each put him.
        for (za::U32 s = newest; s > cp.seq; s--)
        {
            Past        was = cp.past[s % pastRing];
            const Past& now = cp.cur[s % pastRing];
            if (was.seq != s || now.seq != s)
            {
                continue;
            }
            // (on the same mover in both: his correction is his place on it; the mover's own predicted place moved by
            // its frames' timing, which the replay cannot know -- a move run a server frame sooner or later -- and
            // eases in under him, the two drawn together)
            vec3_t lift{0.f, 0.f, 0.f};
            if (was.on > 0 && was.on == now.on)
            {
                VectorSubtract(was.liftAt, now.liftAt, lift);
                cp.liftMax = q_max(cp.liftMax, VectorLength(lift));
            }
            vec3_t rel;
            for (int i = 0; i < 3; i++)
            {
                rel[i] = was.org[i] - now.org[i] - lift[i];
            }
            const float c = VectorLength(rel);
            if (c > (vr_mp_watch.value >= 3.f ? 0.05f : 1.f) && vr_mp_watch.value != 0.f)
            {
                Con_Printf("mp_predict_corr: c=%.2f s=%u seq=%u newest=%u bits=%d was=%.2f %.2f %.2f now=%.2f %.2f %.2f sv=%.2f %.2f %.2f vel=%.1f %.1f %.1f notes=%d%d%d\n",
                           c,
                           s,
                           cp.seq,
                           newest,
                           cp.bits,
                           was.org[0],
                           was.org[1],
                           was.org[2],
                           now.org[0],
                           now.org[1],
                           now.org[2],
                           cp.origin[0],
                           cp.origin[1],
                           cp.origin[2],
                           cp.velocity[0],
                           cp.velocity[1],
                           cp.velocity[2],
                           notes.wall ? 1 : 0,
                           notes.stepped ? 1 : 0,
                           notes.air ? 1 : 0);
            }
            if (cp.transNow || cp.grappleOffNow)
            {
                // (the hang's mantle begun by the server's test, once a frame: the replay hung on until it heard; the
                // grapple's hook come off, B8j part 4: the server's trigger, quick release or loosening)
                if (cp.grappleOffNow)
                {
                    cp.grappleOffN++;
                    cp.grappleOffMax = q_max(cp.grappleOffMax, c);
                }
                else
                {
                    cp.transN++;
                    cp.transMax = q_max(cp.transMax, c);
                }
                if (c < snapAt)
                {
                    for (int i = 0; i < 3; i++)
                    {
                        cp.error[i] += was.org[i] - now.org[i];
                        cp.transError[i] += was.org[i] - now.org[i];
                    }
                }
                break;
            }
            cp.corrN++;
            cp.corrSum += c;
            if (c >= hudCorrectionMin)
            {
                totals(ctx).n++;
                totals(ctx).sum += c;
            }
            // (B18) The move that met a mover (landed on it moving, or pushed by it) in either replay: the server runs
            // the movers once a tick and his moves as they come, so one of his moves bunched with another in a tick
            // (or a tick without one) inside the unacknowledged window puts the mover a step off where the replay met
            // it -- a land against a push, up to one step of it (2.08 units for e1m1's lift at 72 Hz). Measured apart.
            const bool contact = was.contact || now.contact;
            if (contact)
            {
                cp.contactN++;
                cp.contactMax = q_max(cp.contactMax, c);
            }
            cp.corrMax = contact ? cp.corrMax : q_max(cp.corrMax, c);
            if (cp.grapple.on)
            {
                cp.grappleMax = q_max(cp.grappleMax,
                                      c); // (the grapple's rope in his moves: B8j part 4)
            }
            const bool flat = !notes.wall && !notes.stepped && !notes.air && !notes.slope && (cp.bits & bitOnGround);
            if (flat)
            {
                cp.flatN++;
                cp.flatMax = q_max(cp.flatMax, c);
            }
            if (notes.air)
            {
                cp.airN++;
                cp.airMax = contact ? cp.airMax : q_max(cp.airMax, c);
            }
            if (liftMoved)
            {
                cp.rideN++;
            }
            if (notes.swim)
            {
                cp.swimMax = q_max(cp.swimMax, c);
            }
            if (c >= snapAt)
            {
                VectorCopy(vec3_origin, cp.error);
                VectorCopy(vec3_origin, cp.liftError);
                VectorCopy(vec3_origin, cp.transError);
            }
            else
            {
                for (int i = 0; i < 3; i++)
                {
                    cp.error[i] += was.org[i] - now.org[i];
                    cp.liftError[i] += lift[i];
                }
            }
            break;
        }
        cp.fresh    = false;
        cp.transNow = cp.grappleOffNow = false;
    }
    ZA_MEMCPY(cp.past, cp.cur, sizeof(cp.past));
    return true;
}

void probeCheck(ClientPredict& cp, const float* origin)
{
    if (!cp.probing || dist(origin, cp.probeOrg) <= 0.05f)
    {
        return;
    }
    cp.probing = false;
    Con_Printf("mp_predict_moved: label=%s moves=%u frames=%d ms=%d predicted=%d\n",
               cp.probeLabel,
               netmove::clientNewest() - cp.probeMove,
               host_framecount - cp.probeFrame,
               static_cast<int>((realtime - cp.probeTime) * 1000.0),
               cp.drawing ? 1 : 0);
}

void probe_f()
{
    const auto ctx = predictionContext();
    auto&      cp  = prediction(ctx);
    q_strlcpy(cp.probeLabel, Cmd_Argc() > 1 ? Cmd_Argv(1) : "-", sizeof(cp.probeLabel));
    if (cls.signon != SIGNONS || ctx.client().viewentity <= 0 || ctx.client().viewentity >= ctx.client().num_entities)
    {
        Con_Printf("vr_mp_predict_probe: not in a game\n");
        return;
    }
    cp.probing    = true;
    cp.probeFrame = host_framecount;
    cp.probeMove  = netmove::clientNewest();
    cp.probeTime  = realtime;
    VectorCopy(ctx.entities()[ctx.client().viewentity].origin, cp.probeOrg);
}

} // namespace
void parseState()
{
    const auto    ctx       = predictionContext();
    auto&         cp        = prediction(ctx);
    const int     bits      = MSG_ReadShort() & 0xffff;
    const int     climbBits = MSG_ReadByte(); // (bit 3 the grapple's rope, bits 4-7 the water: below)
    const za::U32 seq       = static_cast<za::U32>(MSG_ReadLong());
    vec3_t        o, v, n;
    for (float* p : {o, v, n})
    {
        for (int i = 0; i < 3; i++)
        {
            p[i] = MSG_ReadFloat();
        }
    }
    const float age          = MSG_ReadFloat();
    const float teleportTime = MSG_ReadFloat();
    float       jumpDir[2];
    jumpDir[0] = MSG_ReadFloat();
    jumpDir[1] = MSG_ReadFloat();
    float crawl[2];
    crawl[0]             = MSG_ReadFloat();
    crawl[1]             = MSG_ReadFloat();
    const float walkLeft = MSG_ReadFloat(); // (his room-scale budget after the move: review B6)
    // A headset's slide (B14): its state, the server's numbers once his slide input reached it, its times.
    const int    slideBits = MSG_ReadByte();
    slide::Slide sl;
    sl.on       = (slideBits & 1) != 0;
    sl.held     = (slideBits & 2) != 0;
    sl.grounded = (slideBits & 4) != 0;
    sl.airborne = (slideBits & 8) != 0;
    // NOLINTNEXTLINE(clang-analyzer-core.uninitialized.Assign): analyzer: an out-parameter the code fills (it does not follow it)
    sl.lastZ                  = o[2];
    slide::Tuning slideTuning = slide::cvarTuning(); // (none sent yet: his own settings', no stamina)
    float         staminaLeft = 1e9f;
    if (slideBits & 32)
    {
        sl.lastZ    = MSG_ReadFloat();
        staminaLeft = MSG_ReadFloat();
        for (float* f :
             {&slideTuning.least,
              &slideTuning.top,
              &slideTuning.boost,
              &slideTuning.end,
              &slideTuning.slope,
              &slideTuning.steer,
              &slideTuning.friction,
              &slideTuning.cooldown,
              &slideTuning.staminaPart,
              &slideTuning.staminaStep})
        {
            *f = MSG_ReadFloat();
        }
        slideTuning.staminaParts = MSG_ReadByte();
    }
    if (slideBits & 64)
    {
        sl.partsPaid     = MSG_ReadByte();
        sl.cooldownUntil = MSG_ReadFloat(); // (his replay's slide clock starts at 0 at the state)
        sl.startedAt     = -MSG_ReadFloat();
    }
    // Wall jumps (vr_walljump.hpp; VR_WritePredict's).
    const int       wjBits = MSG_ReadByte();
    walljump::State wj;
    wj.jumpWas = (wjBits & 2) != 0;
    // A slide record already includes the shared stamina pool.
    const float wjStamina = ((wjBits & 1) && !(slideBits & 32)) ? MSG_ReadFloat() : staminaLeft;
    if (wjBits & 4)
    {
        for (float* f :
             {&wj.pressAgo,
              &wj.wallAgo,
              &wj.cooldown,
              &wj.normal[0],
              &wj.normal[1],
              &wj.inVel[0],
              &wj.inVel[1],
              &wj.lastNormal[0],
              &wj.lastNormal[1]})
        {
            *f = MSG_ReadFloat();
        }
        wj.used = MSG_ReadByte();
    }
    pmove::Mantle mantle;
    if (bits & bitMantle)
    {
        mantle.on = true;
        for (float* p : {mantle.from, mantle.mid, mantle.to})
        {
            for (int i = 0; i < 3; i++)
            {
                p[i] = MSG_ReadFloat();
            }
        }
        mantle.at        = MSG_ReadFloat();
        mantle.time      = MSG_ReadFloat();
        mantle.zoneFrom  = MSG_ReadFloat(); // (mantleanim: its push up's zone)
        mantle.zoneTo    = MSG_ReadFloat();
        mantle.zoneShare = MSG_ReadFloat();
        mantle.hold      = MSG_ReadFloat(); // (mantle4: the catch's wait, the rise eased in)
        mantle.easeIn    = MSG_ReadFloat();
    }
    pmove::Hang hang;
    if (bits & bitHang)
    {
        hang.on       = true;
        const int hb  = MSG_ReadByte();
        hang.slipping = (hb & 16) != 0;
        if (hb & 128) // (climbmomentum: a push's hold)
        {
            const int sb          = MSG_ReadByte();
            hang.grips[0].support = (sb & 1) != 0;
            hang.grips[1].support = (sb & 2) != 0;
            hang.grips[0].closes  = (sb & 4) != 0; // (vrmantle: the hand empty, a grip closed on it holds it)
            hang.grips[1].closes  = (sb & 8) != 0;
            hang.grips[0].pushZ   = MSG_ReadFloat();
            hang.grips[1].pushZ   = MSG_ReadFloat();
        }
        for (int k = 0; k < 2; k++)
        {
            pmove::HangGrip& g = hang.grips[k];
            g.active           = (hb & (1 << (k * 2))) != 0;
            g.light            = (hb & (2 << (k * 2))) != 0;
            g.missed           = (hb & (32 << k)) != 0;
            for (float* v : {g.hold, g.lastRel})
            {
                for (int i = 0; i < 3; i++)
                {
                    v[i] = MSG_ReadFloat();
                }
            }
            g.top = MSG_ReadFloat();
            for (float* f :
                 {&g.out[0], &g.out[1], &g.relAtGrabZ, &g.depth[0], &g.depth[1], &g.depth[2], &g.depth[3], &g.depth[4]})
            {
                *f = MSG_ReadFloat();
            }
            if (g.missed)
            {
                for (float* f :
                     {&g.missAge,
                      &g.missOrigin[0],
                      &g.missOrigin[1],
                      &g.missOrigin[2],
                      &g.missHold[0],
                      &g.missHold[1],
                      &g.missHold[2],
                      &g.missTop})
                {
                    *f = MSG_ReadFloat();
                }
            }
        }
        for (int i = 0; i < 3; i++)
        {
            hang.owed[i] = MSG_ReadFloat();
        }
        for (float* f :
             {&hang.minsZ, &hang.maxsXY[0], &hang.maxsXY[1], &hang.mantleTime, &hang.mantleHeight, &hang.mantleSlope})
        {
            *f = MSG_ReadFloat();
        }
    }
    climb::TakeRules  take; // (not enabled: no take block)
    climb::TakeMemory takeMem;
    if (bits & bitTake)
    {
        const int tb           = MSG_ReadByte();
        take.enabled           = true;
        takeMem.pressedLast[0] = (tb & 1) != 0;
        takeMem.pressedLast[1] = (tb & 2) != 0;
        take.tired             = (tb & 4) != 0;
        take.busy[0]           = (tb & 8) != 0;
        take.busy[1]           = (tb & 16) != 0;
        take.pushHands[0]      = (tb & 32) != 0; // (climbmomentum: the hands that may push down on a top)
        take.pushHands[1]      = (tb & 64) != 0;
        take.holster[0]        = static_cast<unsigned>(MSG_ReadLong());
        take.holster[1]        = static_cast<unsigned>(MSG_ReadLong());
        for (float* f :
             {&takeMem.missAge[0],
              &takeMem.missAge[1],
              &take.noGrabLeft,
              &take.airGrabTime,
              &take.leniency,
              &take.leniencyAir,
              &take.minHeight,
              &take.propMinHeight,
              &take.minsZ,
              &take.maxsX,
              &take.maxsY,
              &take.mantleTime,
              &take.mantleHeight,
              &take.mantleSlope,
              &take.pushStrict})
        {
            *f = MSG_ReadFloat();
        }
    }
    pmove::Grapple grapple; // (not on: no grapple block; B8j part 4)
    if (climbBits & 8)
    {
        const int gb    = MSG_ReadByte();
        grapple.on      = true;
        grapple.drivers = gb & 3;
        grapple.hand    = ((gb >> 2) & 3) - 1;
        grapple.taut    = (gb & 16) != 0;
        for (float* f :
             {&grapple.at[0],
              &grapple.at[1],
              &grapple.at[2],
              &grapple.beyond,
              &grapple.len,
              &grapple.speed,
              &grapple.reelAge,
              &grapple.shortest,
              &grapple.payout})
        {
            *f = MSG_ReadFloat();
        }
    }
    pmove::Rules r;
    for (float* f :
         {&r.maxspeed,    &r.stickScale,   &r.accelerate,     &r.friction,  &r.stopspeed, &r.edgefriction, &r.gravity,
          &r.maxvelocity, &r.stepsize,     &r.roomscaleScale, &r.jumpSpeed, &r.boxHeight, &r.feetZ,        &r.waistZ,
          &r.eyeZ,        &r.shallowStick, &r.wadeStick,      &r.swimStick, &r.swimMax,   &r.glide,        &r.swimMost,
          &r.maxsZ,       &r.crawlTop,     &r.crawlFriction,  &r.crawlMost, &r.minsZ,     &r.crouchStick})
    {
        *f = MSG_ReadFloat();
    }
    const float          width = MSG_ReadFloat();
    ClientPredict::Mover movers[maxMovers];
    const int            sentMovers = MSG_ReadByte(); // (q_min is a macro: read once)
    const int            numMovers  = sentMovers < maxMovers ? sentMovers : maxMovers;
    for (int k = 0; k < numMovers; k++)
    {
        movers[k].num = MSG_ReadShort();
        for (int i = 0; i < 3; i++)
        {
            movers[k].at[i] = MSG_ReadFloat();
        }
        for (int i = 0; i < 3; i++)
        {
            movers[k].vel[i] = MSG_ReadFloat();
        }
        movers[k].left = MSG_ReadFloat();
        if (movers[k].num <= 0 || movers[k].num >= ctx.client().num_entities)
        {
            movers[k].num = 0;
        }
    }
    const float serverTick = MSG_ReadFloat(); // (B24)
    if (msg_badread || (cp.have && seq < cp.seq))
    {
        return; // (an older one: the snapshot's base kept past the room)
    }
    // (A snapshot parses its unchanged records again: the same state is not a new one.)
    if (cp.have && seq == cp.seq && bits == cp.bits && VectorCompare(o, cp.origin) && VectorCompare(v, cp.velocity) &&
        crawl[0] == cp.crawl[0] && crawl[1] == cp.crawl[1] && grapple.len == cp.grapple.len && slideBits == cp.slideBits &&
        sl.lastZ == cp.slide.lastZ && ZA_MEMCMP(hang.owed, cp.hang.owed, sizeof(hang.owed)) == 0 &&
        ZA_MEMCMP(hang.grips[0].lastRel, cp.hang.grips[0].lastRel, sizeof(hang.grips[0].lastRel)) == 0 &&
        ZA_MEMCMP(hang.grips[1].lastRel, cp.hang.grips[1].lastRel, sizeof(hang.grips[1].lastRel)) == 0)
    {
        return;
    }
    r.slopeWalk    = (bits & bitSlopeWalk) != 0;
    r.nostep       = (bits & bitNoStep) != 0;
    r.waterDrag    = (bits & bitWaterDrag) != 0;
    r.waterJumpOut = (bits & bitWaterJumpOut) != 0;
    r.roomscaleOn  = (bits & bitRoomscale) != 0;
    r.crawl        = (bits & bitCrawl) != 0;
    r.slide        = (slideBits & 16) != 0; // remote flat or headset
    r.slideTuning  = slideTuning;
    r.wallJump     = walljump::tuning();
    r.wallJump.on  = (wjBits & 1) != 0; // (the server's rule)
    cp.wallJump    = wj;
    cp.slide       = sl;
    cp.slideBits   = slideBits;
    cp.staminaLeft = wjStamina;
    cp.walkLeft    = walkLeft;
    cp.slideN += sl.on ? 1 : 0;
    cp.have     = true;
    cp.crawl[0] = crawl[0];
    cp.crawl[1] = crawl[1];
    cp.mantle   = mantle;
    cp.mantleN += mantle.on ? 1 : 0;
    // (a hold taken, or the hang's mantle begun: the server's searches, once a frame: the replay learns of them now)
    // (B19: until a replay takes it -- two states read in one frame, the second already hanging, lost the take's)
    cp.transNow = cp.transNow || (mantle.on && cp.hang.on) || (hang.on && !cp.hang.on);
    cp.hang     = hang;
    cp.take     = take;
    cp.takeMem  = takeMem;
    cp.grappleOffNow = cp.grappleOffNow || (cp.grapple.on && !grapple.on); // (the hook come off: the server's, once a frame)
    cp.grapple = grapple;
    cp.grappleN += grapple.on ? 1 : 0;
    if (hang.on && (bits & bitWalked))
    {
        cp.hangZ0 = cp.hangN == 0 ? o[2] : cp.hangZ0;
        cp.hangN++;
        cp.hangRise = q_max(cp.hangRise, o[2] - cp.hangZ0);
    }
    cp.holdLeft   = q_max(static_cast<float>(teleportTime - ctx.client().mtime[0]), -1.f);
    cp.jumpDir[0] = jumpDir[0];
    cp.jumpDir[1] = jumpDir[1];
    cp.waterLevel = (climbBits >> 4) & 3; // (his next move's walk or swim goes by them: B11b part 2)
    cp.waterType  = waterOfCode((climbBits >> 6) & 3);
    cp.numMovers  = numMovers;
    ZA_MEMCPY(cp.movers, movers, sizeof(movers));
    cp.serverTick = serverTick > 0.f && serverTick < 0.1f ? serverTick : 0.f;
    if (bits & bitWaterJump)
    {
        cp.wjN++;
    }
    cp.seq  = seq;
    cp.bits = bits;
    VectorCopy(o, cp.origin);
    VectorCopy(v, cp.velocity);
    VectorCopy(n, cp.groundNormal);
    cp.groundAge = age;
    cp.rules     = r;
    cp.hullWidth = width;
    cp.fresh     = true;
    cp.states++;
}

static void clientClear(const SeatCtx& ctx)
{
    auto&               cp   = prediction(ctx);
    const ClientPredict keep = cp; // (the report's counts and a probe span connections)
    cp                       = ClientPredict{};
    cp.states                = keep.states;
    cp.frames                = keep.frames;
    cp.unpredicted           = keep.unpredicted;
    cp.unWalked              = keep.unWalked;
    cp.depthSum              = keep.depthSum;
    cp.corrN                 = keep.corrN;
    cp.flatN                 = keep.flatN;
    cp.corrMax               = keep.corrMax;
    cp.corrSum               = keep.corrSum;
    cp.flatMax               = keep.flatMax;
    cp.airN                  = keep.airN;
    cp.rideN                 = keep.rideN;
    cp.airMax                = keep.airMax;
    cp.contactN              = keep.contactN;
    cp.contactMax            = keep.contactMax;
    cp.errMax                = keep.errMax;
    cp.swimN                 = keep.swimN;
    cp.swimMax               = keep.swimMax;
    cp.liftMax               = keep.liftMax;
    cp.wjN                   = keep.wjN;
    cp.landMovingN           = keep.landMovingN;
    cp.pushN                 = keep.pushN;
    cp.crawlN                = keep.crawlN;
    cp.slideN                = keep.slideN;
    cp.exactN                = keep.exactN;
    cp.exactMiss             = keep.exactMiss;
    cp.velMiss               = keep.velMiss;
    cp.exactHeld             = keep.exactHeld;
    cp.exactMax              = keep.exactMax;
    cp.hashSv                = keep.hashSv;
    cp.hashCl                = keep.hashCl;
    cp.mantleN               = keep.mantleN;
    cp.hangN                 = keep.hangN;
    cp.hangZ0                = keep.hangZ0;
    cp.hangRise              = keep.hangRise;
    cp.transN                = keep.transN;
    cp.transMax              = keep.transMax;
    cp.grappleN              = keep.grappleN;
    cp.grappleMax            = keep.grappleMax;
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): no state from the server: his own walk drawn as
// it comes until one, B8. seat-shared: the reset hook (it clears the current seat's)
mem::Reset predictClientStateReset{"predict", mem::ResetEvent::ClientState, mem::ResetPhase::State, &clientClear};
} // namespace

void correctionTotals(za::U64& n, double& sum)
{
    const auto ctx = predictionContext();
    n              = totals(ctx).n;
    sum            = totals(ctx).sum;
}

void report()
{
    const auto ctx = predictionContext();
    auto&      cp  = prediction(ctx);
    Con_Printf(
        "mp_predict: on=%d plain=%d states=%d frames=%d unpredicted=%d unwalked=%d depth_mean=%.1f corr_n=%d "
        "corr_max=%.3f corr_mean=%.3f flat_n=%d flat_max=%.3f air_n=%d air_max=%.3f ride_n=%d err=%.3f "
        "err_max=%.3f maxspeed=%.1f box=%.1f jump=%.0f swim_n=%d swim_max=%.3f wj_n=%d land_moving=%d "
        "lift_max=%.3f pushed=%d lying=%d arms=%d crawl_n=%d slide_n=%d mantle_n=%d hang_n=%d hang_rise=%.2f trans_n=%d trans_max=%.3f "
        "grapple=%d grapple_n=%d grapple_max=%.3f grapple_off_n=%d grapple_off_max=%.3f "
        "exact_n=%d exact_miss=%d exact_max=%.6f vel_miss=%d exact_held=%d contact_n=%d contact_max=%.3f "
        "hash_sv=%016llx hash_cl=%016llx seq=%u newest=%u view_drop_max=%.2f\n",
        vr_net_predict.value != 0.f && netmove::clientUses() ? 1 : 0,
        cp.bits & bitWalked ? 1 : 0,
        cp.states,
        cp.frames,
        cp.unpredicted,
        cp.unWalked,
        cp.frames > 0 ? static_cast<double>(cp.depthSum) / cp.frames : 0.0,
        cp.corrN,
        cp.corrMax,
        cp.corrN > 0 ? cp.corrSum / cp.corrN : 0.f,
        cp.flatN,
        cp.flatMax,
        cp.airN,
        cp.airMax,
        cp.rideN,
        VectorLength(cp.error),
        cp.errMax,
        cp.rules.maxspeed,
        cp.rules.boxHeight,
        cp.rules.jumpSpeed,
        cp.swimN,
        cp.swimMax,
        cp.wjN,
        cp.landMovingN,
        cp.liftMax,
        cp.pushN,
        cp.bits & bitLying ? 1 : 0,
        cp.rules.crawl ? 1 : 0,
        cp.crawlN,
        cp.slideN,
        cp.mantleN,
        cp.hangN,
        cp.hangRise,
        cp.transN,
        cp.transMax,
        cp.grapple.on ? 1 : 0,
        cp.grappleN,
        cp.grappleMax,
        cp.grappleOffN,
        cp.grappleOffMax,
        cp.exactN,
        cp.exactMiss,
        cp.exactMax,
        cp.velMiss,
        cp.exactHeld,
        cp.contactN,
        cp.contactMax,
        static_cast<unsigned long long>(cp.hashSv),
        static_cast<unsigned long long>(cp.hashCl),
        cp.seq,
        netmove::clientNewest(),
        slide::viewDropMax());
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(0), "vr_mp_predict_report") && !q_strcasecmp(Cmd_Argv(1), "reset"))
    {
        // (vr_mp_predict_report reset: the counts from here, a test's setup left out; the states read go on)
        slide::viewDropMaxReset();
        cp.frames = cp.unpredicted = cp.unWalked = cp.corrN = cp.flatN = cp.airN = cp.rideN = 0;
        cp.swimN = cp.wjN = cp.landMovingN = cp.pushN = cp.crawlN = cp.slideN = cp.mantleN = cp.hangN = cp.grappleN = cp.grappleOffN = 0;
        cp.hangRise = cp.transMax = cp.grappleMax = cp.grappleOffMax = 0.f;
        cp.transN = cp.exactN = cp.exactMiss = cp.velMiss = cp.exactHeld = cp.contactN = 0;
        cp.contactMax                                                                  = 0.f;
        cp.hashSv = cp.hashCl = 14695981039346656037ull;
        cp.exactMax           = 0.f;
        cp.depthSum           = 0;
        cp.corrMax = cp.corrSum = cp.flatMax = cp.airMax = cp.errMax = cp.swimMax = cp.liftMax = 0.f;
    }
}

void init()
{
    Cmd_AddCommand("vr_mp_predict_report", report);
    Cmd_AddCommand("vr_mp_predict_probe", probe_f);
}

void playerSize(const SeatCtx& ctx, float& width, float& height)
{
    if (const auto* cp = seat::partIfMade<ClientPredict>(ctx.mutableSeat(), seat::Part::Predict); cp && cp->have)
    {
        width  = cp->hullWidth;
        height = cp->rules.boxHeight;
    }
}

bool crouchFits(const SeatCtx& ctx)
{
    auto* cp = seat::partIfMade<ClientPredict>(ctx.mutableSeat(), seat::Part::Predict);
    if (!cp || !cp->have || !ctx.hasWorld())
        return true;
    ClientBody body{ctx, *cp};
    body.boxHeight = hull::bodyQueries().crouchHeight(ctx.client().worldmodel, 0.f);
    // cp.origin and moverAt(time=0) are from the same authoritative tick.
    const trace_t tr = body.trace(cp->origin, cp->origin);
    return !tr.startsolid && !tr.allsolid;
}

bool ownSlide(bool& on, bool& airborne)
{
    const auto ctx = predictionContext();
    auto&      cp  = prediction(ctx);
    on = airborne = false;
    if (cls.state != ca_connected || !cp.have)
    {
        return false;
    }
    on       = cp.slide.on;
    airborne = cp.slide.airborne;
    return true;
}

bool ownVelocity(const SeatCtx& ctx, glm::vec3& out)
{
    const auto* cp = seat::partIfMade<ClientPredict>(ctx.mutableSeat(), seat::Part::Predict);
    if (!cp || !cp->drawing)
    {
        return false;
    }
    out = geom::vec(cp->velocity1);
    return true;
}


} // namespace qvr::predict
using namespace qvr;
using namespace qvr::predict;
extern "C" void VR_PredictRelink(int num, float* origin)
{
    const auto ctx = predictionContext();
    auto&      cp  = prediction(ctx);
    if (num != ctx.client().viewentity)
    {
        if (num == cp.ridden && num > 0 && cp.drawing)
        {
            // (the lift he stands on: where his replay has it, between his newest move's start and end as he is drawn)
            const float t = cp.riddenBefore + cp.drawFrac * (cp.riddenAfter - cp.riddenBefore);
            moverAt(ctx, cp, num, t, origin);
            VectorAdd(origin, cp.liftError, origin);
        }
        return;
    }
    if (cp.frame == host_framecount)
    {
        if (cp.drawing)
        {
            VectorCopy(cp.drawn, origin);
        }
        return;
    }
    cp.frame             = host_framecount;
    const double since   = cp.lastRelink > 0.0 ? q_min(realtime - cp.lastRelink, 0.25) : 0.0;
    cp.lastRelink        = realtime;
    const za::U32 newest = netmove::clientNewest();
    if (newest != cp.lastNewest)
    {
        const auto* input = replayInput(cp, newest, moveguard::unitsPerMetre(units::worldScale()));
        cp.lastNewest     = newest;
        cp.lastNewTime    = realtime;
        cp.lastDt         = input ? input->dt : 0.f;
    }
    vec3_t predicted, before;
    cp.drawing = clientActive(ctx, cp) && replay(ctx, cp, predicted, before);
    if (!cp.drawing)
    {
        if (netmove::clientUses() && cls.signon == SIGNONS)
        {
            cp.unpredicted++;
            cp.unWalked += cp.have && !(cp.bits & bitWalked) ? 1 : 0; // (the server's frame not run move by move)
        }
        VectorCopy(vec3_origin, cp.error);
        VectorCopy(vec3_origin, cp.transError);
        cp.ridden = 0;
        for (Past& p : cp.past)
        {
            p.seq = 0;
        }
        probeCheck(cp, origin);
        return;
    }
    cp.frames++;
    // Frames drawn faster than moves are made (a 90 Hz headset on 72 Hz ticks, an uncapped window): between the place
    // before the newest move and after it, by the time since it was made over its frame's (no step a move, no
    // overshoot at a stop; a move's time behind).
    const float frac = cp.lastDt > 0.f
                           ? q_min(q_max(static_cast<float>((realtime - cp.lastNewTime) / cp.lastDt), 0.f), 1.f)
                           : 1.f;
    cp.drawFrac      = frac;
    const float k    = ZA_MATH_EXPF(-static_cast<float>(since) / easeTime);
    VectorScale(cp.error, k, cp.error);
    VectorScale(cp.liftError, cp.ridden > 0 ? k : 0.f, cp.liftError);
    VectorScale(cp.transError, k, cp.transError);
    vec3_t own; // (his offset on what he stands on, less a mantle's start: the transition's, counted apart)
    VectorSubtract(cp.error, cp.liftError, own);
    VectorSubtract(own, cp.transError, own);
    cp.errMax = q_max(cp.errMax, VectorLength(own));
    for (int i = 0; i < 3; i++)
    {
        // NOLINTNEXTLINE(clang-analyzer-core.UndefinedBinaryOperatorResult): before: filled by replay(ctx, cp) above
        cp.drawn[i] = before[i] + frac * (predicted[i] - before[i]) + cp.error[i];
    }
    VectorCopy(cp.drawn, origin);
    probeCheck(cp, origin);
}
