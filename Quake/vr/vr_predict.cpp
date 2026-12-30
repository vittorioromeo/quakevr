#include "vr_predict_server.hpp"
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
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_edictindex.hpp"
#include "vr_engine_server.hpp"
#include "vr_netmove_server.hpp"
#include "vr_geomod_net.hpp"
#include "vr_api_phys.h"
#include "vr_pmove.hpp"
#include "vr_moveguard.hpp"
#include "vr_units.hpp"
#include "vr_api_host.h"
#include "vr_api_progs.h"
#include "vr_api_proto.h"
#include "vr_api_phys.h"
#include "vr_climb.hpp"
#include "vr_climbrope.hpp"
#include "vr_clientprefs.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "vr_server.hpp"
#include "vr_slide.hpp"
#include "cvars/vr_cvars_hull.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "cvars/vr_cvars_mp.hpp"
#include "cvars/vr_cvars_net.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "vr_hull.hpp"
#include "vr_brushes.hpp"
#include "vr_geom.hpp"
#include "vr_netsnap.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_trace_server.hpp"

#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memmove.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_predict_internal.hpp"
extern "C" void VR_PortalClientCross(edict_t* ent); // vr_portals_gates.cpp

namespace qvr::predict
{
namespace
{

constexpr int   maxQueued  = 32;    // moves a server frame runs at most (a burst after a stall: the oldest dropped)
constexpr float creditMost = 0.25f; // the server's time a client's moves may use up ahead of its frames, seconds
constexpr float creditRate = 1.05f; // ... earned at this much a second of the server's (a clock a little fast still fits)
constexpr int   stateKey    = netsnap::predictKey; // the snapshot record's key (after the entities and the avatars)
constexpr float moverNear   = 1024.f;              // ... within this of him, units
constexpr float moverNoStop = 1000.f;              // ... the time to its stop when it has no think ahead, seconds
constexpr float jumpSpeed   = 270.f;               // QC PlayerJump's
constexpr int   chanBody    = 4;                   // QC's CHAN_BODY

// ---------------------------------------------------------------------------------------------------------------------
// Server


// NOLINTNEXTLINE(clang-analyzer-optin.performance.Padding): fields kept in their reading order (one per seat)
struct ServerSlot
{
    pmove::Input queue[maxQueued];
    int          n{0};
    float        credit{creditMost};
    bool         plain{false};  // this frame's walk runs move by move (VR_PredictThink)
    bool         walked{false}; // ... and it did (VR_PredictPhysics: no hanging, climbing or teleport took the frame)
    float        botMove[3]{0.f, 0.f, 0.f}; // a bot's stick this frame (botThink: QC's .movevect)
    pmove::MoveNotes notes; // the walls and floors this frame's moves met (VR_PredictPhysics: a bot's obstruction)
    pmove::Rules     rules;
    vec3_t           groundNormal{0.f, 0.f, 1.f};
    float            groundAge{1e6f};
    float            crawl[2]{0.f, 0.f}; // the crawl's own speed after the frame (physics::crawlState's)
    pmove::Grapple   grapple;        // the grapple's rope in his moves after the frame (B8j part 4; not on: none) ...
    int              grappleHook{0}; // ... its hook's edict (the reel's ramp goes on while it is the same)
    bool   slideSeen{false};  // his moves' slide input seen since he joined (B14: the slide's numbers in his state)
    double slideClock{0.0};   // the slide's clock after his last frame's moves (his state's times are against it)
    float  staminaLeft{0.f};  // ... his stamina then (a slide's start in his replay: too tired for its first part)
    bool   heldNow{false};    // a move of his last frame held to the server's clock (his state's bit: B14)
    walljump::State wallJump; // wall jumps' memory after his last frame's moves (vr_walljump.hpp)
    // The water's level and type his last move found (the next move's walk or swim goes by them: B11b part 2); not
    // walked last frame: the edict's (the last frame's SV_CheckWater).
    int    waterLevel{0}, waterType{CONTENTS_EMPTY};
    double waterNext{-1.0}; // ... the server's time of the frame after the one his moves found them in (a server frame
                            // may skip a host frame or a host frame run two: its own clock, SV_Physics's increment)
};
// seat-shared: the server's, each player slot's
ServerSlot serverSlots[MAX_SCOREBOARD];

// The grapple's rope from QuakeC's fields: the hook's length, reel speed (the stamina's share), payout and taut; the
// player's corner and path beyond, shortest, reeling hands and gun's hand (`rope`: x beyond, y shortest, z the drivers'
// bits 0-1 and the hand plus one in bits 2-3), as VR_Grapple_ServiceAnchor left them for his moves (B8j part 4).
void grappleOf(edict_t* hook, pmove::Grapple& g)
{
    const progs::FieldOffsets& f = progs::fields();
    g.on                         = true;
    g.len                        = progs::fieldFloatOr(hook, f.gh_len, 0.f);
    g.speed  = progs::fieldFloatOr(hook, f.gh_speed, 0.f) * progs::fieldFloatOr(hook, f.gh_stamina_mult, 1.f);
    g.payout = progs::fieldFloatOr(hook, f.gh_payout, 0.f);
    g.taut   = progs::fieldFloatOr(hook, f.gh_taut, 0.f) != 0.f;
}
void grappleStore(edict_t* hook, const pmove::Grapple& g)
{
    progs::setFieldFloat(hook, progs::fields().gh_len, g.len);
    progs::setFieldFloat(hook, progs::fields().gh_taut, g.taut ? 1.f : 0.f);
}
// The hook his moves hold him by this frame (QC's .vr_movegrapple), or null.
[[nodiscard]] edict_t* moveGrappleHook(edict_t* ent)
{
    const int ofs = progs::fields().vr_movegrapple;
    const int num = ofs >= 0 ? progs::fieldInt(ent, ofs) : 0;
    if (num <= 0)
    {
        return nullptr;
    }
    edict_t* hook = PROG_TO_EDICT(num);
    return hook && !hook->free ? hook : nullptr; // (num 0: the world, none)
}

[[nodiscard]] ServerSlot* slotOfEdict(const edict_t* ent)
{
    if (!sv.active || !ent)
    {
        return nullptr;
    }
    const int num = NUM_FOR_EDICT(const_cast<edict_t*>(ent)) - 1;
    return num >= 0 && num < svs.maxclients && num < MAX_SCOREBOARD ? &serverSlots[num] : nullptr;
}

// A client whose moves come one by one: a remote one (QVR_CLC_MOVES; his datagrams carry the state, QVR_SVC_PREDICT).
[[nodiscard]] bool remoteMoves(int slot)
{
    return vr_net_permove.value != 0.f && slot >= 0 && slot < MAX_SCOREBOARD && netmove::serverSends(slot);
}
// This game's own player walked through the moves (B11b): one move a frame, his clc_move's.
[[nodiscard]] bool ownMoves(int slot)
{
    return slot >= 0 && slot < svs.maxclients && SV_IsLocalClient(&svs.clients[slot]);
}
// A bot walked through the moves (vr_pmove_bots, B11 part 3 part 3): FrikBot's, its slot's entity a player with no
// client; one move a frame, its stick's (botThink).
[[nodiscard]] bool botMoves(int slot)
{
    return vr_pmove_bots.value != 0.f && slot >= 0 && slot < svs.maxclients && !svs.clients[slot].active;
}
// A client whose walk runs move by move: a remote one, this game's own, or a bot (vr_pmove_bots).
[[nodiscard]] bool movesOneByOne(int slot)
{
    return remoteMoves(slot) || ownMoves(slot) || botMoves(slot);
}

// A bot's move this frame (botMoves): its stick (QC's .movevect, FrikBot's key emulation in clc_move's units), its aim
// steering it (the head's and the view's: a bot's are one), its jump key; no hands holding anything (a bot climbs nothing).
[[nodiscard]] pmove::Input botInput(const edict_t* ent, const float* move)
{
    pmove::Input in;
    in.dt      = host_frametime;
    in.forward = move[0];
    in.side    = move[1];
    in.up      = move[2];
    for (int i = 0; i < 3; i++)
    {
        in.steer[i] = ent->v.v_angle[i];
        in.view[i]  = ent->v.v_angle[i];
    }
    in.jump    = ent->v.button2 != 0.f;
    in.grabs   = 0;
    in.headZ   = ent->v.view_ofs[2];
    in.head[2] = ent->v.view_ofs[2];
    return in;
}

// The own player's move this frame (ownMoves): his clc_move (host_client->cmd, read this frame) and his VR block (the
// server's copy, server::clientMove) as a remote client's WireMove would carry them, for this server frame's time.
[[nodiscard]] pmove::Input ownInput(edict_t* ent)
{
    netmove::WireMove m;
    m.frameTime          = static_cast<float>(host_frametime);
    const usercmd_t& cmd = svs.clients[NUM_FOR_EDICT(ent) - 1].cmd;
    m.viewAngles         = glm::vec3{ent->v.v_angle[0], ent->v.v_angle[1], ent->v.v_angle[2]};
    m.forward            = static_cast<int>(cmd.forwardmove);
    m.side               = static_cast<int>(cmd.sidemove);
    m.up                 = static_cast<int>(cmd.upmove);
    m.buttons            = (ent->v.button0 != 0.f ? 1 : 0) | (ent->v.button2 != 0.f ? 2 : 0);
    if (const VrMove* vr = server::clientMove(ent))
    {
        m.vr = *vr;
    }
    pmove::Input in = inputOf(m, moveguard::unitsPerMetre(units::worldScale())); // (this game's own player, a bot)
    in.dt           = host_frametime; // (the frame's own, a double: sv_user.c's and sv_phys.c's rounding, B11b part 2)
    return in;
}

// The player's edict as a move sees him: the module's state copied in and out around every hook that runs QuakeC or
// the VR code (touches, props, the slope's record), as SV_FlyMove and SV_WalkMove keep it in the edict.
struct EdictBody final : pmove::Body
{
    MoveTrace traceLog{"sv"};
    edict_t*  ent;

    float teleportSeen{0.f}; // (.teleport_time when holdLeft was taken from it: QuakeC setting it again starts afresh)

    explicit EdictBody(edict_t* e) : ent{e}
    {
        load();
    }

    void load()
    {
        VectorCopy(ent->v.origin, origin);
        VectorCopy(ent->v.velocity, velocity);
        flags      = static_cast<int>(ent->v.flags);
        jumpDir[0] = ent->v.movedir[0];
        jumpDir[1] = ent->v.movedir[1];
        if (ent->v.teleport_time != teleportSeen || teleportSeen == 0.f)
        {
            teleportSeen = ent->v.teleport_time;
            holdLeft     = q_max(static_cast<float>(ent->v.teleport_time - qcvm->time), -1.f);
        }
    }
    void store()
    {
        VectorCopy(origin, ent->v.origin);
        VectorCopy(velocity, ent->v.velocity);
        VR_FindRadius_MayMove(ent); // (findradiusmoving's movers)
        if ((static_cast<int>(ent->v.flags) & FL_WATERJUMP) && !(flags & FL_WATERJUMP))
        {
            ent->v.teleport_time = teleportSeen = 0.f; // (SV_WaterJump's end)
        }
        ent->v.flags = static_cast<float>(flags);
    }

    int contents(const float* p) override
    {
        return SV_PointContents(const_cast<float*>(p));
    }

    trace_t trace(const float* start, const float* end) override
    {
        store();
        const trace_t t = SV_Move(const_cast<float*>(start), ent->v.mins, ent->v.maxs, const_cast<float*>(end), MOVE_NORMAL, ent);
        bodyMet = bodyMet || VR_RagBody(ent, t.ent);
        traceLog.logTrace("box", start, end, t);
        return t;
    }
    trace_t line(const float* start, const float* end) override
    {
        const trace_t t = SV_Move(const_cast<float*>(start), vec3_origin, vec3_origin, const_cast<float*>(end), MOVE_NOMONSTERS, ent);
        traceLog.logTrace("line", start, end, t);
        return t;
    }
    trace_t traceWorld(const float* start, const float* end) override
    {
        const trace_t t = SV_Move(const_cast<float*>(start), ent->v.mins, ent->v.maxs, const_cast<float*>(end), MOVE_NOMONSTERS, ent);
        traceLog.logTrace("world", start, end, t);
        return t;
    }
    trace_t traceWallJump(const float* start, const float* end, walljump::WallMet& met) override
    {
        const trace_t t = walljump::wallTrace(ent, start, end, met); // (sysprefs2, A Loco 11)
        traceLog.logTrace("wall", start, end, t);
        return t;
    }
    void waterJumped(const float* movedir) override
    {
        VectorCopy(movedir, ent->v.movedir);
        ent->v.teleport_time = teleportSeen = static_cast<float>(qcvm->time) + holdLeft;
    }
    edict_t* grappleHook{nullptr}; // (the hook whose rope holds him: B8j part 4)
    void     grappleTaut(int hand, float speed) override
    {
        store();
        progs::grappleTaut(ent, grappleHook, hand, speed); // (the twang, the jolt)
        after();
    }
    float slidePaid(float part) override
    {
        store();
        const float share = progs::staminaEffort(ent, part, "a slide"); // (the pool QuakeC keeps: VR_Stamina_Effort)
        after();
        staminaLeft = progs::staminaLeft(ent);
        return share;
    }
    void wallJumped(const walljump::Kick& k) override
    {
        store();
        (void)walljump::serverKicked(ent, k); // (the stamina, the grunt, the foot's knock, his client's kick)
        after();
        staminaLeft = progs::staminaOn() ? progs::staminaLeft(ent) : 1e9f;
    }
    bool metBsp(const trace_t& tr) override
    {
        return tr.ent && static_cast<int>(tr.ent->v.solid) == SOLID_BSP;
    }
    bool overDropoff(const float* vel, float speed) override
    {
        store();
        return VR_HullOverDropoff(ent, origin, vel, speed) != 0;
    }
    bool standsOn(const trace_t& tr) override
    {
        store();
        return tr.ent && VR_StandsOn(ent, tr.ent, tr.plane.normal) != 0;
    }
    int carvedGround(const trace_t& tr) override
    {
        return VR_CarvedGround(ent, &tr);
    }
    void floorMet(const trace_t& tr) override
    {
        if (tr.ent)
        {
            ent->v.groundentity = EDICT_TO_PROG(tr.ent);
        }
        VR_GroundPlaneMet(ent, tr.plane.normal);
    }
    void bumped(const trace_t& tr) override
    {
        if (tr.ent)
        {
            store();
            VR_PlayerBumps(ent, tr.ent, tr.plane.normal);
        }
    }
    void impact(const trace_t& tr) override
    {
        store();
        VR_FindRadius_Dirty(ent);
        if (tr.ent)
        {
            SV_Impact(ent, tr.ent);
        }
        after();
    }
    void pushed(const trace_t& tr) override
    {
        store();
        SV_LinkEdict(ent, true);
        if (tr.ent && !ent->free && !tr.ent->free)
        {
            SV_Impact(ent, tr.ent);
        }
        after();
    }
    void steppedOnto(const trace_t& tr) override
    {
        VR_GroundPlaneMet(ent, tr.plane.normal);
    }
    void closeQuarters(float* wishvel) override
    {
        store();
        VR_CloseQuartersMove(ent, wishvel);
        load(); // Keep the momentum brake when the next movement step writes the body back.
    }
    bool jumpedNow{false}; // (vr_mp_watch's trace)
    void jumped() override
    {
        jumpedNow = true;
        store();
        SV_StartSound(ent, chanBody, "player/plyrjmp8.wav", 255, 1.f); // (PlayerJump's: ATTN_NORM)
        ent->v.button2 = 0.f;
    }

    // After QuakeC ran: removed, or its changes taken.
    void after()
    {
        if (ent->free)
        {
            removed = true;
        }
        else
        {
            load();
        }
    }
};

void computeRules(edict_t* ent, pmove::Rules& r)
{
    float maxspeed = sv_maxspeed.value * VR_StaminaSpeedScale(ent) * VR_CarryMoveScale(ent) * VR_HeavyMoveScale(ent);
    r.maxspeed     = VR_CrouchSpeedMax(ent, maxspeed); // (once a server frame: its easing's step, as SV_AirMove)
    r.crouchStick  = VR_CrouchStickScale(ent);         // (its share's, as SV_AirMove: armsprint3)
    r.stickScale   = VR_CarryMoveScale(ent);
    physics::swimRules(ent, r.shallowStick, r.wadeStick, r.swimStick, r.glide, r.swimMost);
    r.swimMax = sv_maxspeed.value * r.stickScale; // (SV_WaterMove's carrymax)
    r.waterDrag = true; // (a frame walked move by move: its .vr_moveswim set, QC WaterMove leaves the drag to the moves)
    r.feetZ              = ent->v.mins[2] + 1.f;
    r.waistZ             = VR_HullWaistZ(ent) - ent->v.origin[2];
    r.eyeZ               = ent->v.view_ofs[2];
    r.accelerate         = sv_accelerate.value;
    r.friction           = sv_friction.value;
    r.stopspeed          = sv_stopspeed.value;
    r.edgefriction       = sv_edgefriction.value;
    const eval_t* g      = GetEdictFieldValueByName(ent, "gravity");
    r.gravity            = (g && g->_float ? g->_float : 1.f) * sv_gravity.value;
    r.maxvelocity        = sv_maxvelocity.value;
    r.stepsize           = VR_StepSize(18.f);
    const double speedup = VR_PlayerMoveSpeedup();
    r.roomscaleScale     = speedup > 0.0 ? static_cast<float>(1.0 / speedup) : 1.f;
    r.slopeWalk          = vr_slope_walk.value != 0.f;
    r.nostep             = sv_nostep.value != 0.f;
    r.roomscaleOn        = hull::heightHold(ent) == 0;
    r.boxHeight          = hull::crouchedHeight(ent);
    r.maxsZ              = ent->v.maxs[2];
    r.minsZ              = ent->v.mins[2];
    // Lying down, crawling with his arms (B8g): the stick's share of the crawl in each move (VR_AfterCrawlMove's).
    r.crawl         = physics::crawlState(ent) != nullptr;
    r.crawlTop      = r.crawl ? physics::crawlTop(ent) : 0.f;
    r.crawlFriction = vr_prone_crawl_friction.value;
    r.crawlMost     = vr_prone_crawl_max_speed.value;
    // A remote flat player uses the same move bit for crouch as a headset does for the
    // slide gesture. Only start slides for him when his own preference enables them.
    r.slide       = !hull::isProne(ent) && (!hull::isFlat(ent) || clientprefs::of(vr_flat_slide, ent) != 0.f);
    r.slideTuning = slide::tuning();
    r.wallJump    = walljump::tuning(); // (wall jumps: vr_walljump, a server rule; his replay reads the same)
}

} // namespace
void serverQueue(client_t* client, const netmove::WireMove& m)
{
    const int slot = static_cast<int>(client - svs.clients);
    if (!remoteMoves(slot))
    {
        return;
    }
    ServerSlot& s = serverSlots[slot];
    if (s.n == maxQueued)
    {
        ZA_MEMMOVE(&s.queue[0], &s.queue[1], sizeof(s.queue[0]) * (maxQueued - 1));
        s.n--;
    }
    pmove::Input in = inputOf(m, moveguard::unitsPerMetre(moveguard::slotScale(slot)));
    moveguard::roomscale(slot, in.roomscale, in.dt, moveguard::unitsPerMetre(moveguard::slotScale(slot))); // (his budget)
    s.queue[s.n++] = in;
}

void serverReset(int slot)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        serverSlots[slot] = ServerSlot{};
    }
}

void grappleFrame(edict_t* ent, edict_t* hook, int hand, const float* at, float beyond, bool reeling, float shortest)
{
    if (!ent || ent->free || !hook || hook->free)
    {
        return;
    }
    // One step of the frame (B9's one path: a remote client's moves run the same function each).
    pmove::Grapple g;
    grappleOf(hook, g);
    g.hand = hand;
    for (int i = 0; i < 3; i++)
    {
        g.at[i] = at[i];
    }
    g.beyond   = beyond;
    g.shortest = shortest;
    g.reelAge = reeling ? static_cast<float>(qcvm->time) - progs::fieldFloatOr(hook, progs::fields().gh_reel, 0.f) : -1.f;
    EdictBody b{ent};
    b.grappleHook = hook;
    pmove::grappleStep(b, g, reeling, pr_global_struct->frametime);
    if (!b.removed)
    {
        b.store();
        SV_LinkEdict(ent, false); // (QC's setorigin)
    }
    if (!hook->free)
    {
        grappleStore(hook, g);
    }
}

} // namespace qvr::predict

using namespace qvr;
using namespace qvr::predict;

namespace qvr::predict
{
// A frame's start for the slot's walk (a client's message read, a bot's frame).
void beginFrame(int slot, edict_t* ent)
{
    serverSlots[slot].n      = 0; // (moves a frame not walked one by one dropped: it ran the newest, as NetQuake)
    serverSlots[slot].walked = false;
    serverSlots[slot].plain  = false; // (VR_PredictThink says again: a dead or paused frame does not think)
    if (ent)
    {
        progs::setFieldFloat(ent, progs::fields().vr_movejump, 0.f); // (QuakeC's jump until it does)
        progs::setFieldFloat(ent, progs::fields().vr_moveswim, 0.f);
        progs::setFieldFloat(ent, progs::fields().vr_movewaterjump, 0.f);
    }
}
} // namespace qvr::predict

extern "C" void VR_PredictBeginRead(client_t* client)
{
    const int slot = static_cast<int>(client - svs.clients);
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        beginFrame(slot, client->edict);
    }
}

extern "C" int VR_PredictThink(edict_t* ent)
{
    ServerSlot* s = slotOfEdict(ent);
    if (!s)
    {
        return 0;
    }
    const int slot = static_cast<int>(s - serverSlots);
    // (lying down too, B8g: the lying box is the rules' box, the stick's share of the crawl the moves')
    s->plain = movesOneByOne(slot) && static_cast<int>(ent->v.movetype) == MOVETYPE_WALK && ent->v.health > 0.f &&
               (!hull::isFlat(ent) || remoteMoves(slot)); // leave a local flat player on SV_AirMove
    if (s->plain)
    {
        computeRules(ent, s->rules);
        if (ownMoves(slot))
        {
            s->n             = 0; // (his one move: this frame's clc_move, for the frame's time)
            s->queue[s->n++] = ownInput(ent);
        }
        else if (botMoves(slot))
        {
            s->n             = 0; // (its one move: its stick this frame, botThink's)
            s->queue[s->n++] = botInput(ent, s->botMove);
        }
    }
    // (PlayerPreThink leaves his jump to his moves: lying down or AD's boots, QuakeC's; the field clears for the boots)
    progs::setFieldFloat(ent, progs::fields().vr_movejump, s->plain && !hull::isProne(ent) ? 1.f : 0.f);
    progs::setFieldFloat(ent, progs::fields().vr_moveswim, s->plain ? 1.f : 0.f); // (WaterMove leaves its drag to them)
    // (what else QuakeC leaves to his moves: bit 0 the hands' climb out of the water, B8j part 3; bit 1 the grapple's
    // rope, B8j part 4 -- vr_net_permove_skip's bits left to QuakeC, once a frame)
    const int skip = static_cast<int>(vr_net_permove_skip.value);
    progs::setFieldFloat(ent, progs::fields().vr_movetakes, s->plain ? static_cast<float>(3 & ~skip) : 0.f);
    if (progs::fields().vr_movegrapple >= 0)
    {
        progs::fieldInt(ent, progs::fields().vr_movegrapple) = 0; // (VR_Grapple_ServiceAnchor sets it again)
    }
    return s->plain ? 1 : 0;
}

// SV_AirMove's wish (the walk sv_phys.c runs): just after a wall jump, none back into the wall (walljump::keepOff; his
// moves' airMove does the same).
extern "C" void VR_WallJumpWish(edict_t* ent, float* wishvel)
{
    const ServerSlot* s = slotOfEdict(ent);
    if (s && !s->plain)
    {
        walljump::keepOff(s->wallJump, wishvel);
    }
}

// The walk sv_phys.c runs (a flatscreen player: hull::isFlat; not his moves one by one): the wall
// jump's step once a frame, after SV_AirMove (walljump2: his moves were the only ones that ran it, so a flatscreen
// player never wall jumped). His jump key the frame's (.button2, his clc_move's: +jump), the stick and the steer
// SV_AirMove's, the memory his slot's.
extern "C" void VR_ClassicWallJump(edict_t* ent, int onground)
{
    ServerSlot* s = slotOfEdict(ent);
    if (!s || s->plain)
    {
        return;
    }
    pmove::Rules r;
    r.wallJump = walljump::tuning();
    if (!r.wallJump.on)
    {
        s->wallJump = walljump::State{}; // (off: nothing pending)
        return;
    }
    // (walljump3) Not walking (noclip, dead), swimming or a water jump out (sv_user.c calls it there too: the key
    // followed, a press there spent; the swim's held jump was a stale "new press" as he rose out by the pool's edge),
    // or climbing: mantling, holding a ledge, a ladder or a rope, still or moving (a mantle's or a ladder's top's
    // press, a rope's jump off): none, nor for vr_walljump_grace after.
    if (static_cast<int>(ent->v.movetype) != MOVETYPE_WALK || ent->v.health <= 0.f || ent->v.waterlevel >= 2.f ||
        (static_cast<int>(ent->v.flags) & FL_WATERJUMP) || climb::climbing(ent))
    {
        walljump::hold(s->wallJump, ent->v.button2 != 0.f, r.wallJump);
        return;
    }
    r.jumpSpeed = jumpSpeed; // (QuakeC's jump: any; the step's "no jumps" gate is the moves' own)
    r.crawl     = physics::crawlState(ent) != nullptr || hull::isProne(ent);
    r.maxsZ     = ent->v.maxs[2]; // (vr_walljump_ledge: the wall over his box's top)
    EdictBody b{ent};
    b.waterLevel = b.thinkLevel = static_cast<int>(ent->v.waterlevel);
    b.waterType                 = static_cast<int>(ent->v.watertype);
    b.grapple.on                = moveGrappleHook(ent) != nullptr;
    b.wallJump                  = s->wallJump;
    if (r.wallJump.on && r.wallJump.stamina > 0.f)
    {
        b.staminaLeft = progs::staminaOn() ? progs::staminaLeft(ent) : 1e9f; // (a wall jump's cost: the melee's pool)
    }
    const usercmd_t& cmd = svs.clients[NUM_FOR_EDICT(ent) - 1].cmd;
    pmove::Input     in;
    in.dt              = host_frametime;
    in.forward         = cmd.forwardmove;
    in.side            = cmd.sidemove;
    in.up              = cmd.upmove;
    const float* steer = VR_MoveAngles(ent, ent->v.angles);
    for (int i = 0; i < 3; i++)
    {
        in.steer[i] = steer[i];
        in.view[i]  = ent->v.v_angle[i];
    }
    in.jump = ent->v.button2 != 0.f;
    pmove::wallJump(b, in, r, onground != 0);
    if (vr_walljump_debug.value >= 2.f)
    {
        Con_Printf("walljump: classic t=%.3f at %.1f %.1f %.1f vel %.0f %.0f %.0f%s%s press %.2f wall %.2f used %d\n",
                   qcvm->time,
                   b.origin[0],
                   b.origin[1],
                   b.origin[2],
                   b.velocity[0],
                   b.velocity[1],
                   b.velocity[2],
                   onground ? " ground" : "",
                   in.jump ? " jump" : "",
                   b.wallJump.pressAgo,
                   b.wallJump.wallAgo,
                   b.wallJump.used);
    }
    b.store();
    s->wallJump = b.wallJump;
}

extern "C" int VR_PredictWalks(edict_t* ent)
{
    const ServerSlot* s = slotOfEdict(ent);
    return s && s->plain ? 1 : 0;
}

extern "C" void VR_PmoveTrace(edict_t* ent)
{
    if (vr_pmove_trace.value == 0.f || ent->free)
    {
        return;
    }
    // (the server's time, the walk's state after the physics: to compare two runs' lines one by one)
    Con_Printf("pmtrace: e=%d t=%.4f o=%.4f %.4f %.4f v=%.3f %.3f %.3f fl=%d wl=%d ge=%d m=%d\n",
               NUM_FOR_EDICT(ent),
               qcvm->time,
               ent->v.origin[0],
               ent->v.origin[1],
               ent->v.origin[2],
               ent->v.velocity[0],
               ent->v.velocity[1],
               ent->v.velocity[2],
               static_cast<int>(ent->v.flags),
               static_cast<int>(ent->v.waterlevel),
               static_cast<int>(ent->v.groundentity),
               VR_PredictWalks(ent));
}

extern "C" void VR_PredictPhysics(edict_t* ent)
{
    ServerSlot* s = slotOfEdict(ent);
    if (!s)
    {
        return;
    }
    pmove::Rules& r = s->rules;
    if (s->waterNext != qcvm->time)
    {
        s->waterLevel = static_cast<int>(ent->v.waterlevel); // (the last frame's SV_CheckWater: his walk or swim's)
        s->waterType  = static_cast<int>(ent->v.watertype);
    }
    SV_CheckWater(ent); // (the frame's, for QuakeC and the water's effects; each move finds its own)
    r.jumpSpeed    = progs::fieldFloatOr(ent, progs::fields().vr_movejump, 0.f) != 0.f ? jumpSpeed : 0.f;
    r.waterJumpOut = progs::fieldFloatOr(ent, progs::fields().vr_movewaterjump, 0.f) != 0.f; // (PlayerPreThink's)
    pmove::Mantle mantle;
    const bool    mantling = climb::mantlePath(ent, mantle); // (B8h: the mantle's way, run by his moves)
    pmove::Hang   hang;
    bool          hanging = !mantling && climb::hangPath(ent, hang); // (B8i: the hang's steps, run by his moves' hands)
    climb::TakeRules  take; // (B8j part 2: a hold taken in a move, the moves after it hang)
    climb::TakeMemory takeMem;
    const bool        takes = climb::takesInMoves(ent) && climb::takeState(ent, take, takeMem);
    if (!mantling && !hanging)
    {
        SV_CheckStuck(ent); // (not on the mantle's way nor hanging: single player's climb frames do not either)
    }
    if (hanging)
    {
        server::rebaseHands(ent); // (the newest move's hands from where he is before the moves: the frame's part's)
    }

    EdictBody b{ent};
    b.waterLevel = b.thinkLevel = s->waterLevel;
    b.waterType                 = s->waterType;
    b.mantle                    = mantle;
    b.hang                      = hang;
    // The grapple's rope (B8j part 4: QC VR_Grapple_ServiceAnchor left its hold and reel to his moves this frame).
    edict_t* hook = moveGrappleHook(ent);
    if (hook)
    {
        const int   num = NUM_FOR_EDICT(hook);
        const float age = num == s->grappleHook && s->grapple.on ? s->grapple.reelAge : -1.f;
        s->grapple      = pmove::Grapple{};
        grappleOf(hook, s->grapple);
        const glm::vec3 at   = progs::fieldVec(ent, progs::fields().vr_movegrapple_at);
        const glm::vec3 rope = progs::fieldVec(ent, progs::fields().vr_movegrapple_rope);
        for (int i = 0; i < 3; i++)
        {
            s->grapple.at[i] = at[i];
        }
        s->grapple.beyond   = rope.x;
        s->grapple.shortest = rope.y;
        s->grapple.drivers  = static_cast<int>(rope.z) & 3;
        s->grapple.hand     = ((static_cast<int>(rope.z) >> 2) & 3) - 1;
        s->grapple.reelAge  = age;
        s->grappleHook      = num;
        b.grapple           = s->grapple;
        b.grappleHook       = hook;
    }
    else
    {
        s->grapple.on  = false;
        s->grappleHook = 0;
    }
    pmove::HangSums hangSums;
    b.hangSums = hanging ? &hangSums : nullptr;
    VectorCopy(s->groundNormal, b.groundNormal);
    b.groundAge  = s->groundAge;
    float* crawl = r.crawl ? physics::crawlState(ent) : nullptr; // (the crawl's own speed: his moves carry it)
    if (crawl)
    {
        b.crawl[0] = crawl[0];
        b.crawl[1] = crawl[1];
    }
    // A headset's slide (B14: slide::move in his walking moves, as SV_AirMove's for flatscreen play): its state the
    // server's for his client number, its clock the server's time.
    const int     slideNum = slide::playerEdictNumber(ent);
    slide::Slide* slid     = slideNum >= 0 ? &slide::state(slideNum) : nullptr;
    if (slid)
    {
        if (qcvm->time < slid->lastTime)
        {
            *slid = slide::Slide{}; // (a new map: the clock starts again)
        }
        slid->lastTime = qcvm->time;
        b.slide        = *slid;
        b.slideClock   = qcvm->time;
        b.staminaLeft  = r.slideTuning.staminaPart > 0.f ? progs::staminaLeft(ent) : 0.f;
    }
    b.wallJump = s->wallJump;
    if (r.wallJump.on && r.wallJump.stamina > 0.f)
    {
        b.staminaLeft = progs::staminaOn() ? progs::staminaLeft(ent) : 1e9f; // (a wall jump's cost: the melee's pool)
    }
    s->credit         = q_min(s->credit + static_cast<float>(host_frametime) * creditRate, creditMost);
    const int    slot = static_cast<int>(s - serverSlots);
    pmove::Input newest;
    s->notes   = pmove::MoveNotes{};
    s->heldNow = false;
    for (int k = 0; k < s->n && !b.removed; k++)
    {
        pmove::Input in = s->queue[k];
        newest          = in;
        s->slideSeen    = s->slideSeen || in.slide;
        const bool held = in.dt > s->credit;
        s->heldNow      = s->heldNow || held;
        if (held)
        {
            in.dt = s->credit; // (a client running ahead of the server's clock: held to it)
        }
        s->credit -= in.dt;
        b.jumpedNow          = false;
        const za::U32 seqNow = netmove::serverLast(slot) - static_cast<za::U32>(s->n - 1 - k);
        b.traceLog.select(seqNow);
        if (b.traceLog.now)
        {
            Con_Printf("mp_tracelog: sv move=%u o=%.9g %.9g %.9g v=%.9g %.9g %.9g fl=%d dt=%.9g\n",
                       seqNow,
                       b.origin[0],
                       b.origin[1],
                       b.origin[2],
                       b.velocity[0],
                       b.velocity[1],
                       b.velocity[2],
                       b.flags,
                       in.dt);
        }
        pmove::playerMove(b, in, r, &s->notes);
        if (b.traceLog.now)
        {
            Con_Printf("mp_tracelog: sv after o=%.9g %.9g %.9g v=%.9g %.9g %.9g\n",
                       b.origin[0],
                       b.origin[1],
                       b.origin[2],
                       b.velocity[0],
                       b.velocity[1],
                       b.velocity[2]);
        }
        b.traceLog.now = false;
        int took       = 0;
        if (takes && !b.removed)
        {
            b.store(); // (the take's search and its hold read his edict: where this move left him)
            took = climb::moveTake(ent, b, take, in);
            if (took == 1 && !hanging)
            {
                hanging    = true; // (the moves after it hang; the frame's part after them: climb::hangMoved)
                b.hangSums = &hangSums;
            }
        }
        if ((b.jumpedNow || held || vr_mp_watch.value >= 2.f) && vr_mp_watch.value != 0.f)
        {
            Con_Printf("mp_predict_sv: slot=%d s=%u%s%s y=%.2f z=%.2f vz=%.1f fl=%d dt=%.4f box=%.1f ge=%d k=%d/%d\n",
                       slot,
                       netmove::serverLast(slot) - (s->n - 1 - k),
                       b.jumpedNow ? " jumped" : "",
                       held ? " held" : "",
                       b.origin[1],
                       b.origin[2],
                       b.velocity[2],
                       b.flags,
                       in.dt,
                       hull::crouchedHeight(ent),
                       ent->v.groundentity,
                       k,
                       s->n);
        }
        if (took != 0 && vr_mp_watch.value != 0.f)
        {
            Con_Printf("mp_predict_take: slot=%d s=%u z=%.2f hang=%d\n",
                       slot,
                       netmove::serverLast(slot) - (s->n - 1 - k),
                       b.origin[2],
                       b.hang.on ? 1 : 0);
        }
        if (took == 2)
        {
            break; // (a hold that moves: his frame's hang from the next frame, the rest of these moves its)
        }
    }
    if (hook)
    {
        s->grapple = b.grapple;
        if (!hook->free)
        {
            grappleStore(hook, b.grapple); // (the rope's length and taut after his moves: the hook's)
        }
        if (vr_mp_watch.value >= 2.f)
        {
            Con_Printf("mp_predict_grapple: slot=%d s=%u len=%.2f reel=%.3f taut=%d z=%.2f\n",
                       slot,
                       netmove::serverLast(slot),
                       b.grapple.len,
                       b.grapple.reelAge,
                       b.grapple.taut ? 1 : 0,
                       b.origin[2]);
        }
    }
    if (!b.removed)
    {
        b.store();
        if (mantling)
        {
            climb::mantleMoved(ent, b.mantle, !b.mantle.on); // (its time kept; at its end he stands, the climb lets go)
        }
        if (hanging)
        {
            climb::hangMoved(ent, b.hang, hangSums, b.mantle); // (the mantle begun by a move, else the frame's part)
        }
        if (b.thinkLevel >= 2 && !(b.flags & FL_WATERJUMP) && s->n > 0 && !mantling && !hanging)
        {
            // The hands' strokes (VR_AfterWaterMove's, less the glide the moves ran), once a frame on the newest move's
            // stick: the server's alone (his replay corrects to them, eased in). By the level its swim went by.
            const float scale = r.stickScale * (b.thinkLevel >= 3 || !(b.flags & FL_ONGROUND) ? r.swimStick : r.wadeStick);
            physics::swimStrokes(ent, newest.forward * scale, newest.side * scale, newest.up * scale);
        }
        if (crawl)
        {
            crawl[0] = b.crawl[0];
            crawl[1] = b.crawl[1];
            if (b.thinkLevel < 2 && s->n > 0 && !mantling && !hanging)
            {
                // The hands' pulls (VR_AfterCrawlMove's, the stick's want with them), once a frame on the newest move's
                // stick: the server's alone (his replay corrects to them, eased in).
                const float scale = r.stickScale * (b.thinkLevel >= 1 ? r.shallowStick : 1.f);
                physics::crawlHands(ent, newest.forward * scale, newest.side * scale);
            }
        }
        VR_FindRadius_Dirty(ent);
    }
    if (slid)
    {
        *slid          = b.slide;
        s->slideClock  = b.slideClock;
        s->staminaLeft = b.staminaLeft;
        if (!ent->free)
        {
            // (QC's word of the slide on the ground, as VR_SlideMove's: its charge into a monster)
            progs::setFieldFloat(ent, progs::fields().vr_sliding, slid->on && !slid->airborne ? 1.f : 0.f);
        }
    }
    s->wallJump = b.wallJump;
    if (r.wallJump.on && r.wallJump.stamina > 0.f)
    {
        s->staminaLeft = b.staminaLeft; // (his state's: a wall jump in his replay needs it too)
    }
    s->crawl[0] = crawl ? crawl[0] : 0.f;
    s->crawl[1] = crawl ? crawl[1] : 0.f;
    VectorCopy(b.groundNormal, s->groundNormal);
    s->groundAge  = b.groundAge;
    s->waterLevel = b.waterLevel;
    s->waterType  = b.waterType;
    s->waterNext  = qcvm->time + host_frametime; // (as SV_Physics advances it)
    s->n          = 0;
    s->walked     = true;
    if (!ent->free)
    {
        VR_PortalClientCross(ent); // (VR_ClientRoomscaleMove's, after the move: the room-scale walk ran in the moves)
    }
}

namespace qvr::predict
{

// A bot just off its floor: lava or slime where its box lands straight down (at most 1024 units).
[[nodiscard]] bool dropsIntoHarm(edict_t* ent)
{
    vec3_t end;
    VectorCopy(ent->v.origin, end);
    end[2] -= 1024.f;
    const trace_t t = SV_Move(ent->v.origin, ent->v.mins, ent->v.maxs, end, MOVE_NOMONSTERS, ent);
    vec3_t        feet;
    VectorCopy(t.endpos, feet);
    feet[2] += ent->v.mins[2] + 1.f;
    const int c = SV_PointContents(feet);
    return c == CONTENTS_LAVA || c == CONTENTS_SLIME;
}

int botThink(edict_t* ent, const float* move)
{
    ServerSlot* s = slotOfEdict(ent);
    if (!s || ent->free)
    {
        return 0;
    }
    const int slot = static_cast<int>(s - serverSlots);
    beginFrame(slot, ent);
    for (int i = 0; i < 3; i++)
    {
        s->botMove[i] = move[i];
    }
    return VR_PredictThink(ent);
}

void botWalk(edict_t* ent, float* obstructed)
{
    obstructed[0] = obstructed[1] = obstructed[2] = 0.f;
    ServerSlot* s                                 = slotOfEdict(ent);
    if (!s || !s->plain || ent->free)
    {
        return;
    }
    const pmove::Input in = s->n > 0 ? s->queue[s->n - 1] : pmove::Input{};
    const glm::vec3    from{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    const glm::vec2    velBefore{ent->v.velocity[0], ent->v.velocity[1]};
    const bool         groundBefore = (static_cast<int>(ent->v.flags) & FL_ONGROUND) != 0;
    // (MP B11 part 4) SV_Physics_Client's premove, as a client's: its hands' and weapons' touches (a gun or a backpack
    // its hand closes on taken by the touch's grip, as a player's), its hands in the water.
    VR_ClientPreMove(ent);
    if (ent->free)
    {
        return;
    }
    VR_PredictPhysics(ent);
    if (ent->free)
    {
        return;
    }
    // (B14d) A walk off a ledge into lava or slime (not a jump, not thrown): held at the edge as walkmove holds a
    // monster, told to its AI as a wall (its way along its speed). FrikBot's look ahead (frik_obstacles: one line 32
    // units ahead) misses a stair's or a narrow ledge's side; walked through the players' moves its bots went into
    // dm4's lava every few seconds.
    if (groundBefore && !in.jump && !(static_cast<int>(ent->v.flags) & FL_ONGROUND) && ent->v.velocity[2] <= 0.f &&
        ent->v.health > 0.f && dropsIntoHarm(ent))
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): from is a vec3 (3 floats)
        VectorCopy(&from[0], ent->v.origin);
        ent->v.velocity[0] = ent->v.velocity[1] = ent->v.velocity[2] = 0.f;
        ent->v.flags = static_cast<float>(static_cast<int>(ent->v.flags) | FL_ONGROUND);
        SV_LinkEdict(ent, false);
        VR_PmoveTrace(ent);
        const float speed = glm::length(velBefore);
        if (speed > 1e-3f)
        {
            obstructed[0] = velBefore.x * static_cast<float>(in.dt);
            obstructed[1] = velBefore.y * static_cast<float>(in.dt);
        }
        return;
    }
    SV_LinkEdict(ent, true); // (SV_Physics_Client's: the triggers it stands in touched)
    VR_PmoveTrace(ent);      // (a bot's walk runs from QuakeC's frame, not SV_Physics_Client: its line here)
    // Held by a wall: how far short of its stick's want along the wish (SV_AirMove's wish on its yaw, at most the
    // rules' speed, reached as SV_Accelerate reaches it from its speed before along that way) the frame's walk took it,
    // as FrikBot's PostPhysics measured its own (a walkmove to its physics' place failing: a wall). Along the wish only
    // (B14d): its speed before as a length, or the way across it, counted a turn or a stop as a wall, and the hold told
    // each frame cleared the ledge's obstruction frik_obstacles had just set (the bots walked off dm4's ledges into
    // the lava: frik_obstructed with no danger clears a held AI_OBSTRUCTED).
    if (!s->notes.wall || s->notes.swim || (in.forward == 0.f && in.side == 0.f))
    {
        return;
    }
    const float     yaw = DEG2RAD(in.steer[YAW]);
    const glm::vec2 fwd{ZA_MATH_COSF(yaw), ZA_MATH_SINF(yaw)}, right{ZA_MATH_SINF(yaw), -ZA_MATH_COSF(yaw)};
    const glm::vec2 wish      = fwd * in.forward + right * in.side;
    const float     wishSpeed = glm::length(wish);
    if (wishSpeed < 1e-3f)
    {
        return;
    }
    const glm::vec2     way   = wish / wishSpeed;
    const pmove::Rules& r     = s->rules;
    const float         top   = q_min(wishSpeed * r.stickScale, r.maxspeed);
    const float         along = glm::dot(velBefore, way);
    const float     want = along >= top ? along : q_min(top, along + r.accelerate * top * static_cast<float>(in.dt));
    const glm::vec2 moved{ent->v.origin[0] - from.x, ent->v.origin[1] - from.y};
    const float     shortBy = want * static_cast<float>(in.dt) - glm::dot(moved, way);
    if (want <= 0.f || shortBy <= 0.f)
    {
        return;
    }
    obstructed[0] = way.x * shortBy;
    obstructed[1] = way.y * shortBy;
}

} // namespace qvr::predict

extern "C" void VR_WritePredict(sizebuf_t* out, client_t* client)
{
    const int slot = static_cast<int>(client - svs.clients);
    if (!remoteMoves(slot) || !client->edict)
    {
        return;
    }
    // The record is written into its own buffer and goes only if all of it fits the datagram (mpreview B1: a fixed
    // reserve was smaller than the record's largest, and a datagram's overflow ends the server). Its size is whatever
    // the fields below add up to, so a field added later can't overflow the datagram either.
    byte      recBuf[4096];
    sizebuf_t rec{};
    rec.data                  = recBuf;
    rec.maxsize               = sizeof(recBuf);
    rec.allowoverflow         = true; // (a record past 4 KB: dropped, never written in part)
    sizebuf_t* const    msg   = &rec;
    const ServerSlot&   s     = serverSlots[slot];
    const edict_t*      ent   = client->edict;
    const pmove::Rules& r     = s.rules;
    const int           flags = static_cast<int>(ent->v.flags);
    const int bits = (s.walked ? bitWalked : 0) | (flags & FL_ONGROUND ? bitOnGround : 0) |
                     (flags & FL_WATERJUMP ? bitWaterJump : 0) | (r.slopeWalk ? bitSlopeWalk : 0) |
                     (r.nostep ? bitNoStep : 0) | (r.waterDrag ? bitWaterDrag : 0) |
                     (r.roomscaleOn ? bitRoomscale : 0) | (vr_hull_brushmodels.value != 0.f ? bitHullBrushModels : 0) |
                     (vr_hull_edge_probe.value != 0.f ? bitEdgeProbe : 0) |
                     (flags & FL_JUMPRELEASED ? bitJumpReleased : 0) | (r.waterJumpOut ? bitWaterJumpOut : 0) |
                     (r.crawl ? bitCrawl : 0) | (hull::hasLyingBox(ent) ? bitLying : 0);
    pmove::Mantle     mantle;
    const bool        mantling = climb::mantlePath(const_cast<edict_t*>(ent), mantle);
    pmove::Hang       hang;
    const bool        hanging = !mantling && s.walked && climb::hangPath(const_cast<edict_t*>(ent), hang);
    climb::TakeRules  take;
    climb::TakeMemory takeMem;
    const bool takes = !mantling && s.walked && climb::takeState(const_cast<edict_t*>(ent), take, takeMem) && take.enabled;
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_PREDICT);
    MSG_WriteShort(msg, bits | (mantling ? bitMantle : 0) | (hanging ? bitHang : 0) | (takes ? bitTake : 0));
    const bool grappled = s.walked && s.grapple.on; // (the grapple's rope in his moves: B8j part 4)
    // (the hands' climb out: B8j part 3; the water his last move found, his next move's walk or swim's: B11b part 2)
    const bool waterOwn = s.waterNext == sv.qcvm.time; // (after SV_Physics; else the next frame's start from the edict's)
    const int waterLevel = waterOwn ? s.waterLevel : static_cast<int>(ent->v.waterlevel);
    const int waterType  = waterOwn ? s.waterType : static_cast<int>(ent->v.watertype);
    MSG_WriteByte(msg, (grappled ? 8 : 0) | ((waterLevel & 3) << 4) | (waterCode(waterType) << 6));
    MSG_WriteLong(msg, static_cast<int>(netmove::serverLast(slot)));
    for (const float* p : {ent->v.origin, ent->v.velocity, static_cast<const float*>(s.groundNormal)})
    {
        for (int i = 0; i < 3; i++)
        {
            MSG_WriteFloat(msg, p[i]);
        }
    }
    MSG_WriteFloat(msg, s.groundAge);
    MSG_WriteFloat(msg, ent->v.teleport_time); // (its time left read against the message's time: an idle record stays)
    MSG_WriteFloat(msg, ent->v.movedir[0]);
    MSG_WriteFloat(msg, ent->v.movedir[1]);
    MSG_WriteFloat(msg, s.crawl[0]);
    MSG_WriteFloat(msg, s.crawl[1]);
    MSG_WriteFloat(msg, moveguard::walkLeft(slot)); // (his room-scale budget after the move: his replay's own, review B6)
    // A headset's slide (B14): its state; once his moves sent its input, its numbers (the server's: his replay slides
    // as his moves do here) and, sliding or cooling down, its times against the slide's clock after his moves. An idle
    // record stays the same. Bit 128: a move of his frame held to the server's clock (his results' check skips it).
    const int          slideNum   = slide::playerEdictNumber(ent);
    const slide::Slide sl         = slideNum >= 0 ? slide::state(slideNum) : slide::Slide{};
    const double       clock      = s.walked ? s.slideClock : sv.qcvm.time;
    const bool         slideTimes = s.slideSeen && (sl.on || sl.cooldownUntil > clock);
    MSG_WriteByte(msg,
                  (sl.on ? 1 : 0) | (sl.held ? 2 : 0) | (sl.grounded ? 4 : 0) | (sl.airborne ? 8 : 0) |
                      (r.slide ? 16 : 0) | (s.slideSeen ? 32 : 0) | (slideTimes ? 64 : 0) | (s.heldNow ? 128 : 0));
    if (s.slideSeen)
    {
        const slide::Tuning& t = r.slideTuning;
        for (const float f :
             {sl.lastZ, s.staminaLeft, t.least, t.top, t.boost, t.end, t.slope, t.steer, t.friction, t.cooldown, t.staminaPart, t.staminaStep})
        {
            MSG_WriteFloat(msg, f);
        }
        MSG_WriteByte(msg, t.staminaParts);
    }
    if (slideTimes)
    {
        MSG_WriteByte(msg, sl.partsPaid);
        MSG_WriteFloat(msg, static_cast<float>(sl.cooldownUntil - clock));
        MSG_WriteFloat(msg, static_cast<float>(clock - sl.startedAt));
    }
    // Wall jumps (vr_walljump.hpp): on (the server rule; his replay's numbers are his build's own tunables), his
    // stamina, and the memory after his moves unless idle (an idle record stays the same).
    const walljump::State& wj      = s.wallJump;
    const bool             wjState = r.wallJump.on && !wj.idle();
    MSG_WriteByte(msg, (r.wallJump.on ? 1 : 0) | (wj.jumpWas ? 2 : 0) | (wjState ? 4 : 0));
    if (r.wallJump.on && !s.slideSeen)
    {
        MSG_WriteFloat(msg, s.staminaLeft);
    }
    if (wjState)
    {
        for (const float f :
             {wj.pressAgo,
              wj.wallAgo,
              wj.cooldown,
              wj.normal[0],
              wj.normal[1],
              wj.inVel[0],
              wj.inVel[1],
              wj.lastNormal[0],
              wj.lastNormal[1]})
        {
            MSG_WriteFloat(msg, f);
        }
        MSG_WriteByte(msg, za::clamp(wj.used, 0, 255));
    }
    if (mantling)
    {
        for (const float* p : {mantle.from, mantle.mid, mantle.to})
        {
            for (int i = 0; i < 3; i++)
            {
                MSG_WriteFloat(msg, p[i]);
            }
        }
        MSG_WriteFloat(msg, mantle.at);
        MSG_WriteFloat(msg, mantle.time);
        MSG_WriteFloat(msg, mantle.zoneFrom); // (mantleanim)
        MSG_WriteFloat(msg, mantle.zoneTo);
        MSG_WriteFloat(msg, mantle.zoneShare);
        MSG_WriteFloat(msg, mantle.hold); // (mantle4)
        MSG_WriteFloat(msg, mantle.easeIn);
    }
    if (hanging)
    {
        int hb = hang.slipping ? 16 : 0;
        for (int k = 0; k < 2; k++)
        {
            hb |= (hang.grips[k].active ? 1 << (k * 2) : 0) | (hang.grips[k].light ? 2 << (k * 2) : 0) |
                  (hang.grips[k].missed ? 32 << k : 0);
        }
        // (climbmomentum: a push's hold, bit 128, then which hands' and how high each lets go)
        const bool support = hang.grips[0].support || hang.grips[1].support;
        MSG_WriteByte(msg, hb | (support ? 128 : 0));
        if (support)
        {
            MSG_WriteByte(msg,
                          (hang.grips[0].support ? 1 : 0) | (hang.grips[1].support ? 2 : 0) |
                              (hang.grips[0].closes ? 4 : 0) | (hang.grips[1].closes ? 8 : 0));
            MSG_WriteFloat(msg, hang.grips[0].pushZ);
            MSG_WriteFloat(msg, hang.grips[1].pushZ);
        }
        for (const pmove::HangGrip& g : hang.grips)
        {
            for (const float* v : {g.hold, g.lastRel})
            {
                for (int i = 0; i < 3; i++)
                {
                    MSG_WriteFloat(msg, v[i]);
                }
            }
            MSG_WriteFloat(msg, g.top);
            // (the mantle's test, B8j: the ledge, the pull down's start, the depths; the search that found no room)
            for (const float f :
                 {g.out[0], g.out[1], g.relAtGrabZ, g.depth[0], g.depth[1], g.depth[2], g.depth[3], g.depth[4]})
            {
                MSG_WriteFloat(msg, f);
            }
            if (g.missed)
            {
                for (const float f :
                     {g.missAge,
                      g.missOrigin[0],
                      g.missOrigin[1],
                      g.missOrigin[2],
                      g.missHold[0],
                      g.missHold[1],
                      g.missHold[2],
                      g.missTop})
                {
                    MSG_WriteFloat(msg, f);
                }
            }
        }
        for (int i = 0; i < 3; i++)
        {
            MSG_WriteFloat(msg, hang.owed[i]);
        }
        for (const float f :
             {hang.minsZ, hang.maxsXY[0], hang.maxsXY[1], hang.mantleTime, hang.mantleHeight, hang.mantleSlope})
        {
            MSG_WriteFloat(msg, f);
        }
    }
    if (takes)
    {
        // (B8j part 2: his replay takes holds as his moves do on the server, on these)
        MSG_WriteByte(msg,
                      (takeMem.pressedLast[0] ? 1 : 0) | (takeMem.pressedLast[1] ? 2 : 0) | (take.tired ? 4 : 0) |
                          (take.busy[0] ? 8 : 0) | (take.busy[1] ? 16 : 0) | (take.pushHands[0] ? 32 : 0) |
                          (take.pushHands[1] ? 64 : 0));
        MSG_WriteLong(msg, static_cast<int>(take.holster[0]));
        MSG_WriteLong(msg, static_cast<int>(take.holster[1]));
        for (const float f :
             {takeMem.missAge[0],
              takeMem.missAge[1],
              take.noGrabLeft,
              take.airGrabTime,
              take.leniency,
              take.leniencyAir,
              take.minHeight,
              take.propMinHeight,
              take.minsZ,
              take.maxsX,
              take.maxsY,
              take.mantleTime,
              take.mantleHeight,
              take.mantleSlope,
              take.pushStrict})
        {
            MSG_WriteFloat(msg, f);
        }
    }
    if (grappled)
    {
        // (B8j part 4: his replay holds and reels him as his moves do on the server, on these)
        const pmove::Grapple& g = s.grapple;
        MSG_WriteByte(msg, g.drivers | ((g.hand + 1) << 2) | (g.taut ? 16 : 0));
        for (const float f : {g.at[0], g.at[1], g.at[2], g.beyond, g.len, g.speed, g.reelAge, g.shortest, g.payout})
        {
            MSG_WriteFloat(msg, f);
        }
    }
    for (const float f :
         {r.maxspeed,    r.stickScale,   r.accelerate,     r.friction,  r.stopspeed, r.edgefriction, r.gravity,
          r.maxvelocity, r.stepsize,     r.roomscaleScale, r.jumpSpeed, r.boxHeight, r.feetZ,        r.waistZ,
          r.eyeZ,        r.shallowStick, r.wadeStick,      r.swimStick, r.swimMax,   r.glide,        r.swimMost,
          r.maxsZ,       r.crawlTop,     r.crawlFriction,  r.crawlMost, r.minsZ,     r.crouchStick})
    {
        MSG_WriteFloat(msg, f);
    }
    MSG_WriteFloat(msg, vr_hull_width.value > 0.f ? vr_hull_width.value : 0.f);
    // The movers near him in motion (B8e): their velocity and the time to their stop (SV_PushMove ends a move at its
    // think: SUB_CalcMove's), so his replay meets a lift or door where it will be, and no further than it goes.
    int   nums[maxMovers];
    float distances[maxMovers];
    int   n = 0;
    // (each player's datagram asks: the edicts SV_Physics visits, every one that is not MOVETYPE_NONE among them)
    const int end = qcvm->num_edicts;
    for (int e = edictindex::nextAwake(svs.maxclients, end); e > 0; e = edictindex::nextAwake(e, end))
    {
        const edict_t* m = EDICT_NUM(e);
        if (m->free || static_cast<int>(m->v.movetype) != MOVETYPE_PUSH || VectorCompare(m->v.velocity, vec3_origin))
        {
            continue;
        }
        float distance = 0.f;
        for (int i = 0; i < 3; ++i)
        {
            const float p = ent->v.origin[i];
            const float d = p - za::max(m->v.absmin[i], za::min(m->v.absmax[i], p));
            distance += d * d;
        }
        if (ent->v.groundentity && PROG_TO_EDICT(ent->v.groundentity) == m)
            distance = -1.f;
        if (distance > moverNear * moverNear)
            continue;
        int at = n;
        while (at && distances[at - 1] > distance)
        {
            if (at < maxMovers)
            {
                distances[at] = distances[at - 1];
                nums[at]      = nums[at - 1];
            }
            --at;
        }
        if (at < maxMovers)
        {
            nums[at]      = e;
            distances[at] = distance;
            if (n < maxMovers)
                ++n;
        }
    }
    MSG_WriteByte(msg, n);
    for (int k = 0; k < n; k++)
    {
        const edict_t* m = EDICT_NUM(nums[k]);
        MSG_WriteShort(msg, nums[k]);
        for (int i = 0; i < 3; i++)
        {
            MSG_WriteFloat(msg, m->v.origin[i]);
        }
        for (int i = 0; i < 3; i++)
        {
            MSG_WriteFloat(msg, m->v.velocity[i]);
        }
        MSG_WriteFloat(msg, m->v.nextthink > m->v.ltime ? m->v.nextthink - m->v.ltime : moverNoStop);
    }
    // (B24) the server's tick (its last: a dedicated server's are all host_netinterval, a listen host's follow his
    // headset's frames by a little)
    MSG_WriteFloat(msg, n > 0 ? static_cast<float>(host_frametime) : 0.f);
    if (rec.overflowed || out->cursize + rec.cursize > out->maxsize)
    {
        return; // (no room this datagram: the next one's record has the newer state anyway)
    }
    const int at = out->cursize;
    SZ_Write(out, rec.data, rec.cursize);
    VR_SnapTake(out, at, stateKey); // (a snapshot record: an idle player's costs a few bytes)
}
