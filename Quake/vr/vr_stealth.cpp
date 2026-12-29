#include "vr_seat_observations.hpp"
#include "vr_world_probes.hpp"
#include "vr_svstatus.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_stealth_observation.hpp"
#include "q_types.h"
// vr_stealth.cpp -- the monsters' senses' engine side: the light at a point and on each player, each player's flashlight
// beam (QC vr_stealth.qc; docs/vr-port/STEALTH.md). Each client measures the light on its own player and sends it
// with its lamp's beam in its VR move (vr_move.hpp): a coop client's lamp and the light he stands in are his own.

#include "vr_stealth.hpp"
#include "vr_geom.hpp"

#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_v.hpp"
#include "cvars/vr_cvars_mp.hpp"
#include "cvars/vr_cvars_stealth.hpp"
#include "q_limits.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cvar.h"
#include "pr_comp.h"
#include "edict.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "vr_flashlight.hpp"
#include "vr_geomod.hpp"
#include "vr_api_content.h" // (VR_GeomodFatPVS)
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_hands.hpp"
#include "vr_move.hpp"
#include "vr_physsound.hpp"
#include "vr_profile.h"
#include "vr_text3d.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Vocabulary/Span.hpp"

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

namespace qvr::stealth
{

namespace
{

// This client's own player's light, as last measured (lightAt: ten times a second).
struct OwnLight
{
    float           light{-1.f};
    double          at{-1.0};
    const qmodel_t* world{nullptr};
};

struct Lighting
{
    OwnLight     sample;
    lightcache_t cache{};
};
seat::PerSeat<Lighting, seat::Lifetime::Client, seat::Replication::Local> lights{"stealth light"};
[[nodiscard]] float lightNow(lightcache_t& lightCache, const glm::vec3& point, float* dynamic = nullptr)
{
    vec3_t at{point.x, point.y, point.z};
    float  light = static_cast<float>(R_LightPoint(at, 0.f, &lightCache));
    for (const dlight_t& dl : cl_dlights)
    {
        if (dl.die < cl.time || dl.radius <= 0.f || flashlight::ownsLight(dl.key))
        {
            continue;
        }
        const glm::vec3 d{at[0] - dl.origin[0], at[1] - dl.origin[1], at[2] - dl.origin[2]};
        const float     add = dl.radius - glm::length(d);
        if (add > 0.f)
        {
            // (the colour's mean: a white light's 1; the flashlight-style scaled ones aside)
            const float c = (dl.color[0] + dl.color[1] + dl.color[2]) * (1.f / 3.f);
            const float k = add * (c > 0.f ? glm::min(c, 1.f) : 1.f);
            light += k;
            if (dynamic)
            {
                *dynamic += k;
            }
        }
    }
    return light;
}


} // namespace
float hostedLightImpl(const qmodel_s* world, const glm::vec3& point)
{
    const auto ctx = seat::currentCtx({});
    if (!world || world != ctx.client().worldmodel)
        return -1.f;
    return lightNow(lights.get(ctx).cache, point);
}
float lightAt(const glm::vec3& point)
{

    const auto ctx        = seat::currentCtx({});
    auto&      lighting   = lights.get(ctx);
    auto&      ownLight   = lighting.sample;
    auto&      lightCache = lighting.cache;
    if (!ctx.client().worldmodel || cls.state != ca_connected || cls.demoplayback || cls.signon != SIGNONS)
    {
        ownLight = {};
        return -1.f;
    }
    if (vr_mp_lockstep_ahead.value >= 1.f)
    {
        // (the harness's lockstep, B14c: each move's own, read afresh -- the tenth of a second's samples fell at the
        // client's clock since its load, and the lightmap's cached spot moved with them: two runs' .stl_light apart)
        lightCache = {};
        ownLight   = {lightNow(lightCache, point), ctx.client().time, ctx.client().worldmodel};
        return ownLight.light;
    }
    // At each tenth of a second of ctx.client().time (the light styles' own steps, R_AnimateLight), not a tenth after
    // the last reading: the first reading after a connect or a load falls on whichever frame the signon ends, and with
    // "a tenth after the last" every reading after it kept that frame's phase (qc2cpp3: saveload's .stl_light apart).
    if (ownLight.world != ctx.client().worldmodel || ctx.client().time < ownLight.at ||
        glm::floor(ctx.client().time * 10.0) != glm::floor(ownLight.at * 10.0))
    {
        ownLight = {lightNow(lightCache, point), ctx.client().time, ctx.client().worldmodel};
    }
    return ownLight.light;
}

float lightFresh(const glm::vec3& point, float* dynamic)
{
    if (!cl.worldmodel || cls.state != ca_connected || cls.signon != SIGNONS)
    {
        return -1.f;
    }
    return lightNow(lights.get(seat::currentCtx({})).cache, point, dynamic);
}


// ---- The drawn moves' log (vr_debug_drawn_moves): a monster drawn jumping between frames (the dogs' turns)

namespace
{

struct DrawnTrack
{
    int       num{-1};
    double    time{-1.0};  // the client time of the last frame it was drawn at
    glm::vec3 drawn{0.f};  // and where
    float     usual{0.f};  // its usual step a frame (smoothed)
    int       restarts{0}; // move lerps begun since that frame: with a move, and with only a turn
    int       turnRestarts{0};
    float     blendAtRestart{0.f}; // how far along its move it was drawn when the last one began
    float     restartTurn{0.f};    // and its yaw's change then, its origin's, the old move's length (s) and age (s)
    float     restartMove{0.f};
    float     oldLength{0.f};
    float     oldAge{0.f};
    float     yaw{0.f}; // the way it was drawn (degrees), and sent
    float     sentYaw{0.f};
};

struct DrawnLog
{
    za::Array<DrawnTrack, 48> tracks{};
    int                       jumps{0};
    int                       frames{0};
    int   snaps{0}; // new moves begun with over 4 units of the last one left to draw (Quake's rule snaps them)
    float worstSnap{0.f};
    float worstStep{0.f};    // the farthest it was drawn to move in a frame (a leap's flight: ~5 units at 90 fps)
    int   worstStepFrame{0}; // its model frame then
    int   spins{0};          // frames it was drawn turning faster than its thinks do (turnLogged)
    int   sentSpins{0};      // messages that turned it by more than one think does
    float worstTurn{0.f};    // the farthest it was drawn to turn in a frame (degrees), and sent
    float worstSentTurn{0.f};
};
seat::PerSeat<DrawnLog, seat::Lifetime::Client, seat::Replication::Local> drawnBySeat{"drawn debug"};

[[nodiscard]] DrawnTrack* drawnTrack(DrawnLog& drawnLog, const entity_t* e)
{
    const int num = static_cast<int>(e - cl_entities);
    if (num <= 0 || num >= cl.num_entities || !e->model || !ZA_STRSTR(e->model->name, vr_debug_drawn_moves.string))
    {
        return nullptr;
    }
    DrawnTrack* free = nullptr;
    for (DrawnTrack& t : drawnLog.tracks)
    {
        if (t.num == num)
        {
            return &t;
        }
        if (!free && (t.num < 0 || cl.time - t.time > 1.0))
        {
            free = &t;
        }
    }
    if (free)
    {
        *free     = DrawnTrack{};
        free->num = num;
    }
    return free;
}

// How far the drawn body turned since its last frame, and its entity in the server's messages. One think's
// ChangeYaw is a monster's yaw_speed (20 degrees); drawn, that is spread over the lerp to its next think: more is a spin.
void turnLogged(DrawnLog& log, DrawnTrack& t, const entity_t* e, float yaw, double now)
{
    constexpr float thinkTurn = 20.f;
    const float     sent      = e->angles[1];
    const float     dt        = static_cast<float>(now - t.time);
    if (t.time >= 0.0 && dt < 0.1f)
    {
        const float length = e->movelerpfinish > e->movelerpstart
                                 ? static_cast<float>(e->movelerpfinish - e->movelerpstart)
                                 : 0.1f;
        const float turned = za::fabs(za::remainder(yaw - t.yaw, 360.f));
        const float told   = za::fabs(za::remainder(sent - t.sentYaw, 360.f));
        const bool  spun   = turned > 1.5f * thinkTurn * za::min(1.f, dt / za::max(length, 0.001f)) + 1.f;
        const bool  jumped = told > thinkTurn + 1.5f; // (1.5: a message's angle is a byte)
        log.worstTurn      = za::max(log.worstTurn, turned);
        log.worstSentTurn  = za::max(log.worstSentTurn, told);
        log.spins += spun ? 1 : 0;
        log.sentSpins += jumped ? 1 : 0;
        if (spun || jumped)
        {
            Con_Printf(
                "drawnturn: %.3f ent %d (%s) %s: drawn %.1f to %.1f, sent %.1f to %.1f; its lerp %.1f to %.1f in %.3f s; "
                "frame %d\n",
                now,
                t.num,
                e->model->name,
                jumped ? spun ? "both" : "sent" : "drawn",
                t.yaw,
                yaw,
                t.sentYaw,
                sent,
                e->previousangles[1],
                e->currentangles[1],
                length,
                static_cast<int>(e->frame));
        }
    }
    t.yaw     = yaw;
    t.sentYaw = sent;
}

} // namespace

} // namespace qvr::stealth

int VR_MoveLerpContinuous()
{
    return qvr::vr_monster_lerp_continue.value != 0.f;
}

int VR_DebugDrawnOn()
{
    return qvr::vr_debug_drawn_moves.string[0] != 0;
}

void VR_DebugDrawnRestart(const entity_t* e, int moved)
{
    using namespace qvr::stealth;
    auto&       drawnLog = drawnBySeat.get(qvr::seat::currentCtx({}));
    DrawnTrack* t        = drawnTrack(drawnLog, e);
    if (!t)
    {
        return;
    }
    // (Quake's rule would have drawn it from its last move's end: the snap that was, whichever rule is on)
    const float left = (1.f - R_MoveLerpBlend(e)) * glm::length(glm::vec3{e->currentorigin[0] - e->previousorigin[0],
                                                                          e->currentorigin[1] - e->previousorigin[1],
                                                                          e->currentorigin[2] - e->previousorigin[2]});
    if (left > 4.f)
    {
        drawnLog.snaps++;
        drawnLog.worstSnap = glm::max(drawnLog.worstSnap, left);
    }
    t->restarts++;
    t->turnRestarts += moved ? 0 : 1;
    t->blendAtRestart = R_MoveLerpBlend(e);
    float turn        = 0.f;
    for (int i = 0; i < 3; i++)
    {
        float d = e->angles[i] - e->currentangles[i];
        d       = d > 180.f ? d - 360.f : d < -180.f ? d + 360.f : d;
        turn += glm::abs(d) * (i == 1 ? 1.f : 1000.f); // (a pitch or roll change counted in thousands)
    }
    t->restartTurn = turn;
    t->restartMove = glm::length(glm::vec3{e->origin[0] - e->currentorigin[0],
                                           e->origin[1] - e->currentorigin[1],
                                           e->origin[2] - e->currentorigin[2]});
    t->oldLength = e->movelerpfinish > e->movelerpstart ? static_cast<float>(e->movelerpfinish - e->movelerpstart) : 0.1f;
    t->oldAge = static_cast<float>(cl.time - e->movelerpstart);
}

void VR_DebugDrawnMove(const entity_t* e, const float* drawn, float yaw)
{
    using namespace qvr::stealth;
    const double now      = cl.time;
    auto&        drawnLog = drawnBySeat.get(qvr::seat::currentCtx({}));
    DrawnTrack*  t        = drawnTrack(drawnLog, e);
    if (!t || t->time == now)
    {
        return; // (drawn again this frame: the other eye, a shadow)
    }
    const glm::vec3 at{drawn[0], drawn[1], drawn[2]};
    turnLogged(drawnLog, *t, e, yaw, now);
    if (t->time >= 0.0 && now - t->time < 0.1)
    {
        const float step = glm::length(at - t->drawn);
        drawnLog.frames++;
        // (a snap: a new move begun, and drawn farther in the frame than its own lerp goes: a fast step alone is not)
        const glm::vec3 prev{e->previousorigin[0], e->previousorigin[1], e->previousorigin[2]};
        const glm::vec3 cur{e->currentorigin[0], e->currentorigin[1], e->currentorigin[2]};
        const double    length = e->movelerpfinish > e->movelerpstart ? e->movelerpfinish - e->movelerpstart : 0.1;
        const float     own    = glm::length(cur - prev) * static_cast<float>((now - t->time) / length);
        if (t->restarts > 0 && step > glm::max(6.f, 3.f * t->usual) && step > 1.5f * own + 2.f)
        {
            drawnLog.jumps++;
            Con_Printf(
                "drawnmove: %.3f ent %d (%s) jumped %.1f units in a frame (usual %.1f); lerps begun %d (%d by a turn "
                "alone), the last at %.2f of its move (%.3f s old of %.3f), turning %.1f, moving %.1f; frame %d\n",
                now,
                t->num,
                e->model->name,
                step,
                t->usual,
                t->restarts,
                t->turnRestarts,
                t->blendAtRestart,
                t->oldAge,
                t->oldLength,
                t->restartTurn,
                t->restartMove,
                static_cast<int>(e->frame));
        }
        if (step > drawnLog.worstStep)
        {
            drawnLog.worstStep      = step;
            drawnLog.worstStepFrame = static_cast<int>(e->frame);
        }
        t->usual = t->usual * 0.9f + glm::min(step, 3.f * t->usual + 1.f) * 0.1f;
        if (drawnLog.frames % 900 == 0)
        {
            Con_Printf(
                "drawnmove: %d frames drawn, %d jumps; %d moves begun early (Quake's drawing snaps them; the worst %.1f "
                "units); the farthest drawn in a frame %.1f units (frame %d)\n",
                drawnLog.frames,
                drawnLog.jumps,
                drawnLog.snaps,
                drawnLog.worstSnap,
                drawnLog.worstStep,
                drawnLog.worstStepFrame);
            Con_Printf(
                "drawnturn: %d frames drawn, %d spins drawn (the farthest turn in a frame %.1f degrees), %d "
                "sent (%.1f)\n",
                drawnLog.frames,
                drawnLog.spins,
                drawnLog.worstTurn,
                drawnLog.sentSpins,
                drawnLog.worstSentTurn);
        }
    }
    t->time         = now;
    t->drawn        = at;
    t->restarts     = 0;
    t->turnRestarts = 0;
}

// ---- Debug > Logging > Lift Riders (vr_debug_lift; the test: vr_stealth_test 131): how far the player and monsters
// standing on a moving lift (a MOVETYPE_PUSH brush they stand on, moving up or down) sink into it: their boxes on the
// server, their drawn models and (the player) the drawn eye against the drawn lift. A local game only (it reads the
// server's edicts). Each ride's worst printed as the lift stops ("liftdebug: ride ..."): his notes of 2026-11-21
// (riders "compressed by the lift").
namespace qvr::stealth
{
namespace
{
struct LiftWorst
{
    float box{-999.f};   // the box's sinking into the lift's top (units; under 0: above it)
    float drawn{-999.f}; // the drawn model's (its drawn feet under the drawn lift's top)
    float eye{-999.f}; // the player's drawn eye's height over the drawn lift short of its height over his feet at rest
    int   frames{0};
};

struct LiftLog
{
    double    frameTime{-1.0}; // the frame last looked at (the first model drawn in a frame does it)
    int       lift{0};         // the lift under the player or a monster this ride, and its way (1 up, -1 down)
    int       way{0};
    float     restEye{0.f}; // the player's drawn eye over his drawn feet, last seen standing on still ground
    int       sentLift{0};  // the lift last seen in a message, that message's time, and whether the one before had it
    double    sentMsg{-1.0};
    bool      sentBefore{false};
    LiftWorst player;
    LiftWorst monsters;
};


seat::PerSeat<LiftLog, seat::Lifetime::Client, seat::Replication::Local> liftBySeat{"lift debug"};
// Lift `num`'s place came in the last message (else it is not drawn this frame: e1m1's small plat *22 near its bottom,
// out of the player's sight on the server: no drawn sinking measured then).
[[nodiscard]] bool liftSent(LiftLog& liftLog, int num)
{
    if (cl_entities[num].msgtime != cl.mtime[0])
    {
        return false;
    }
    // (and in the message before: back in sight, it is placed, not lerped, for a frame)
    if (liftLog.sentLift != num || liftLog.sentMsg != cl.mtime[0])
    {
        liftLog.sentBefore = liftLog.sentLift == num && liftLog.sentMsg == cl.mtime[1];
        liftLog.sentLift   = num;
        liftLog.sentMsg    = cl.mtime[0];
    }
    return liftLog.sentBefore;
}

// The drawn top of lift `num` whose top on the server is `top` (moved by its drawn place's offset from the server's).
[[nodiscard]] float liftDrawnTop(int num, float top, float origin)
{
    const entity_t& le = cl_entities[num];
    if (qvr::vr_debug_lift.value >= 2.f && le.msgtime != cl.mtime[0])
    {
        Con_Printf("liftdebug: %.3f lift %d not in the last message (%s)\n", cl.time, num, le.model ? "drawn" : "not drawn");
    }
    return top + le.origin[2] - origin;
}

void liftNote(LiftWorst& w, float box, float drawn, float eye)
{
    w.box   = glm::max(w.box, box);
    w.drawn = glm::max(w.drawn, drawn);
    w.eye   = glm::max(w.eye, eye);
    w.frames++;
}

void liftReport(LiftLog& liftLog)
{
    if (liftLog.lift && (liftLog.player.frames || liftLog.monsters.frames))
    {
        Con_Printf(
            "liftdebug: ride %s of lift %d: player %d frames, box %.2f drawn %.2f eye %.2f; monsters %d frames, box "
            "%.2f drawn %.2f (units sunk into it, the worst)\n",
            liftLog.way > 0 ? "up" : "down",
            liftLog.lift,
            liftLog.player.frames,
            liftLog.player.box,
            liftLog.player.drawn,
            liftLog.player.eye,
            liftLog.monsters.frames,
            liftLog.monsters.box,
            liftLog.monsters.drawn);
        // (the tests' readouts: vr_stealth_test 131)
        Cvar_SetValueQuick(&vr_debug_lift_player,
                           liftLog.player.frames ? glm::max(liftLog.player.box, liftLog.player.drawn) : -999.f);
        Cvar_SetValueQuick(&vr_debug_lift_eye, liftLog.player.frames ? liftLog.player.eye : -999.f);
        Cvar_SetValueQuick(&vr_debug_lift_monster,
                           liftLog.monsters.frames ? glm::max(liftLog.monsters.box, liftLog.monsters.drawn) : -999.f);
    }
    liftLog.player   = {};
    liftLog.monsters = {};
    liftLog.lift     = 0;
    liftLog.way      = 0;
}

// Once a frame: the ride's end (the lift stopped or turned), then the player on it.
void liftFrame(LiftLog& liftLog)
{
    if (liftLog.lift)
    {

        const int way = qvr::seatobs::fixture().world.debug.liftDirection(liftLog.lift);
        if (way != liftLog.way)
        {
            liftReport(liftLog);
        }
    }

    if (cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
        return;
    const auto rider = qvr::seatobs::fixture().world.debug.ride(cl.viewentity, false);
    const int  lift  = rider.lift < cl.num_entities ? rider.lift : 0;
    if (!lift)
    {
        // (standing still, drawn where he is: not the frames after a teleport, his drawn place catching up)
        if (rider.valid && rider.grounded && rider.velocity == 0.f &&
            glm::abs(cl_entities[cl.viewentity].origin[2] - rider.origin) < 0.1f)
        {
            liftLog.restEye = r_refdef.vieworg[2] - (cl_entities[cl.viewentity].origin[2] + rider.mins);
        }
        return;
    }
    liftLog.lift          = lift;
    liftLog.way           = rider.liftVelocity > 0.f ? 1 : -1;
    const float top       = rider.top;
    const float drawnTop  = liftDrawnTop(lift, top, rider.liftOrigin);
    const float drawnFeet = cl_entities[cl.viewentity].origin[2] + rider.mins;
    // A save can resume on a moving lift, before any stationary frame was sampled.
    if (liftLog.restEye == 0.f)
    {
        const auto& pose = hands::current();
        liftLog.restEye  = pose.head.z - pose.playerOrigin.z - rider.mins;
    }
    const float eyeOver = liftLog.restEye; // (the drawn eye's height over his feet standing still: the VR head's own)
    const float drawnEyeOver = r_refdef.vieworg[2] - drawnTop;
    const bool  sent         = liftSent(liftLog, lift);
    liftNote(liftLog.player,
             top - (rider.origin + rider.mins),
             sent ? drawnTop - drawnFeet : -999.f,
             sent ? eyeOver - drawnEyeOver : -999.f);
    if (qvr::vr_debug_lift.value >= 2.f)
    {
        Con_Printf(
            "liftdebug: %.3f player on lift %d (top %.2f, drawn %.2f, vz %.0f): feet %.2f, drawn %.2f, eye over %.2f "
            "drawn %.2f\n",
            cl.time,
            lift,
            top,
            drawnTop,
            rider.liftVelocity,
            rider.origin + rider.mins,
            drawnFeet,
            eyeOver,
            drawnEyeOver);
    }
}
} // namespace
} // namespace qvr::stealth

float VR_ViewLiftRise(float rise, float frametime)
{
    const float follow = qvr::vr_view_lift_follow.value;
    return follow > 0.f && frametime > 0.f && rise <= follow * frametime ? rise : 0.f;
}

int VR_DebugLiftOn()
{
    return qvr::vr_debug_lift.value != 0.f && qvr::svstatus::local().edictCount > 0 && !cls.demoplayback;
}

void VR_DebugLiftDrawn(const entity_t* e, const float* drawn)
{
    using namespace qvr::stealth;

    auto& liftLog = liftBySeat.get(qvr::seat::currentCtx({}));
    if (liftLog.frameTime != cl.time)
    {
        liftLog.frameTime = cl.time;
        liftFrame(liftLog);
    }
    const int num = static_cast<int>(e - cl_entities);
    if (num <= 0 || num >= cl.num_entities || num == cl.viewentity)
    {
        return;
    }

    const auto rider = qvr::seatobs::fixture().world.debug.ride(num, true);
    const int  lift  = rider.lift < cl.num_entities ? rider.lift : 0;
    if (!lift)
        return;
    if (!liftLog.lift)
    {
        liftLog.lift = lift;
        liftLog.way  = rider.liftVelocity > 0.f ? 1 : -1;
    }
    const float top      = rider.top;
    const float drawnTop = liftDrawnTop(lift, top, rider.liftOrigin);
    liftNote(liftLog.monsters,
             top - (rider.origin + rider.mins),
             liftSent(liftLog, lift) ? drawnTop - (drawn[2] + rider.mins) : -999.f,
             -999.f);
    if (qvr::vr_debug_lift.value >= 2.f)
    {
        Con_Printf("liftdebug: %.3f ent %d on lift %d (top %.2f, drawn %.2f, vz %.0f): feet %.2f, drawn %.2f (box top %.2f)\n",
                   cl.time,
                   num,
                   lift,
                   top,
                   drawnTop,
                   rider.liftVelocity,
                   rider.origin + rider.mins,
                   drawn[2] + rider.mins,
                   rider.liftOrigin + rider.liftMax);
    }
}


namespace qvr::stealth
{
void drawMeterImpl(const glm::vec3& head, const glm::vec3& top, float dist, const char* text, float meter, const glm::vec4& color)
{
    constexpr float cells = 20.f;
    // (the bar under the state, its 20 cells the meter's 0..1; the glimpse's cell marked by the track's end)
    const text3d::OverlayBar bar{1, 0.f, meter * cells, cells, color};
    const float              scale = glm::max(0.12f, 0.0022f * dist);
    const glm::vec3          at    = top + glm::vec3{0.f, 0.f, 10.f + 16.f * scale};
    const glm::vec3          to    = at - head; // (the text faces the way it is looked at, as the head's yaw does)
    const float              yaw   = glm::degrees(glm::atan(to.y, to.x));
    text3d::queueOverlay(text, at, glm::vec3{0.f, yaw, 0.f}, scale, za::Span<const text3d::OverlayBar>{&bar, 1}, 0.45f);
}


void debugFrame()
{
    if (vr_stealth_debug_meters.value && cl.worldmodel)
        qvr::seatobs::fixture().world.debug.meters(hands::current().head);
}
} // namespace qvr::stealth
