// Only simulation code changes VM timers and physics frame lengths.
#include "vr_timescale_hosted.hpp"
#include "vr_timescale.hpp"
#include "vr_progs.hpp"
#include "vr_svstatus.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "vr_box3d.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "vr_api_host.h"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
namespace qvr::timescale
{
namespace
{
// The server's entities run in the player's own time (VR_PhysicsEntityBegin/End): the frame each was given, its
// timers before it, the player's clock ahead of the server's, and the edicts free before the player's frame (what it
// spawned in it is the player's too).
constexpr int timerCount = 5; // nextthink and the attack_finished fields (vr_fields.inc)
struct PlayerTime
{
    double             studioSpeed{1.0}; // Requested by the editor at pause and resume, never sampled from its view.
    double             worldFrame = 0.0; // the world's frame while an entity runs in the player's time (0: none)
    float              before[timerCount]{};
    double             offset = 0.0;
    za::Vector<za::U8> wasFree;
    int                edicts = 0;
    bool               spawns = false; // what the player's frame spawned is looked for (its missiles in its time)
};
PlayerTime playerTime;
// How many times faster than the world the player's own movement runs (Sandevistan, vr_timescale_move_realtime).
[[nodiscard]] double moveSpeedup()
{
    // (the Pose Studio's Live paused: the game's clock all but stopped, the player walking up to its subject in real time)
    const double live = studioMoveSpeedup();
    const float  s    = current();
    if (s == 1.f || svs.maxclients != 1 || !(sandevistan() || vr_timescale_move_realtime.value != 0.f))
    {
        return live;
    }
    return live / static_cast<double>(s);
}

// The player's timers (nextthink, then the attack_finished fields), by pointer; null for one the progs lack.
void playerTimers(edict_t* ent, float* out[timerCount])
{
    const progs::FieldOffsets& f = progs::fields();
    const int                  offsets[timerCount - 1] =
        {f.attack_finished, f.offhand_attack_finished, f.mainhand_melee_attack_finished, f.offhand_melee_attack_finished};
    out[0] = &ent->v.nextthink;
    for (int i = 1; i < timerCount; i++)
    {
        out[i] = offsets[i - 1] >= 0 ? progs::fieldPtr(ent, offsets[i - 1]) : nullptr;
    }
}

// A timer set in the player's time (`time` + its seconds): those seconds shortened to the world's.
void intoWorldTime(float& timer, float before, double time, float s)
{
    if (timer != before && timer > static_cast<float>(time))
    {
        timer = static_cast<float>(time + (static_cast<double>(timer) - time) * static_cast<double>(s));
    }
}

[[nodiscard]] bool missileType(const edict_t* ent)
{
    const int m = static_cast<int>(ent->v.movetype);
    return m == MOVETYPE_TOSS || m == MOVETYPE_BOUNCE || m == MOVETYPE_FLY || m == MOVETYPE_FLYMISSILE || m == MOVETYPE_GIB;
}

// Whether edict `num` is a client's (every player's frame and missiles are his own time, not edict 1's alone; the
// time scale is single player's today: moveSpeedup is 1 with more than one client slot).
[[nodiscard]] bool clientEdict(int num)
{
    return num >= 1 && num <= svs.maxclients;
}

} // namespace

void setStudioPause(float scale)
{
    playerTime.studioSpeed = scale > 0.f ? 1.0 / static_cast<double>(scale) : 1.0;
}

double studioMoveSpeedup()
{
    return playerTime.studioSpeed != 1.0 && vr_posestudio_live_walk.value != 0.f && svstatus::local().singlePlayer()
               ? playerTime.studioSpeed
               : 1.0;
}

void resetOffset()
{
    playerTime.offset = 0.0;
}
void probeServer(int seat, double clientTime)
{
    const progs::ServerVm vm;
    const edict_t* const  pl = progs::loopbackPlayer(seat);
    Con_Printf("probe scale %.3f%s sv %.4f real %.4f game %.4f cl %.4f own +%.4f player %.2f %.2f %.2f vel %.1f %.1f %.1f",
               current(),
               sandevistan() ? " sandevistan" : "",
               qcvm->time,
               realtime,
               vr_gametime,
               clientTime,
               playerTime.offset,
               pl ? pl->v.origin[0] : 0.f,
               pl ? pl->v.origin[1] : 0.f,
               pl ? pl->v.origin[2] : 0.f,
               pl ? pl->v.velocity[0] : 0.f,
               pl ? pl->v.velocity[1] : 0.f,
               pl ? pl->v.velocity[2] : 0.f);
}
void probeEntity()
{
    const progs::ServerVm vm;
    if (Cmd_Argc() >= 2)
    {
        edict_t*  found  = nullptr;
        const int number = Q_atoi(Cmd_Argv(1));
        if (number > 0 && number < qcvm->num_edicts && !EDICT_NUM(number)->free)
        {
            found = EDICT_NUM(number);
        }
        for (int i = 1; number <= 0 && i < qcvm->num_edicts; i++)
        {
            edict_t* const e = EDICT_NUM(i);
            if (!e->free && !ZA_STRCMP(PR_GetString(e->v.classname), Cmd_Argv(1)))
            {
                found = e; // (the newest: the loop goes on past it)
            }
        }
        if (found)
        {
            Con_Printf(" | %s %d next %.4f at %.2f %.2f %.2f vel %.1f %.1f %.1f",
                       Cmd_Argv(1),
                       NUM_FOR_EDICT(found),
                       found->v.nextthink,
                       found->v.origin[0],
                       found->v.origin[1],
                       found->v.origin[2],
                       found->v.velocity[0],
                       found->v.velocity[1],
                       found->v.velocity[2]);
        }
        else
        {
            Con_Printf(" | no %s", Cmd_Argv(1));
        }
    }
}
bool onHostError()
{
    const bool open = playerTime.worldFrame > 0.0;
    if (open)
    {
        host_frametime = playerTime.worldFrame; // (the world's frame back, as VR_PhysicsEntityEnd puts it)
    }
    playerTime.worldFrame = 0.0;
    playerTime.spawns     = false;
    return open;
}

} // namespace qvr::timescale

using qvr::timescale::playerTime;
extern "C" double VR_PlayerMoveSpeedup(void)
{
    return qvr::timescale::moveSpeedup();
}

// Host_ServerFrame, round SV_RunClients: the player's clock for QC (vr_player_time_offset); the player's moves (Quake's
// acceleration and friction) in its own time.
extern "C" double VR_PlayerRunBegin(void)
{
    // The player's clock for QC's melee (0 until a Sandevistan; then as far ahead as it got, for good).
    const qvr::progs::Bindings& b = qvr::progs::bindings();
    if (b.playerTimeOffset)
    {
        *b.playerTimeOffset = static_cast<float>(playerTime.offset);
    }
    if (b.handTimeScale)
    {
        *b.handTimeScale = qvr::timescale::handScale(); // (QC's grabs judge a hand's speed in real time: VR_AG_PropHandTouch)
    }
    const double k = qvr::timescale::moveSpeedup();
    if (k == 1.0)
    {
        return 0.0;
    }
    const double world          = host_frametime;
    host_frametime              = world * k;
    pr_global_struct->frametime = static_cast<float>(host_frametime);
    return world;
}

extern "C" void VR_PlayerRunEnd(double world)
{
    if (world > 0.0)
    {
        host_frametime              = world;
        pr_global_struct->frametime = static_cast<float>(world);
    }
}

// SV_Physics, round each entity's: the player (Sandevistan, vr_timescale_move_realtime) and its missiles
// (Sandevistan, vr_sandevistan_missiles) moved and thinking in the player's own time: their frame the player's
// (host_frametime and QC's frametime: the world's over the scale), and the timers they set in it (nextthink, the
// player's attack_finished fields; the nextthink of what the player spawned) shortened to the world's time. Returns
// the world's frame to put back (0: the entity runs in the world's time).
extern "C" double VR_PhysicsEntityBegin(edict_t* ent, int num)
{
    using namespace qvr::timescale;
    if (num == 0)
    {
        qvr::box3d::noteServerPhysicsStart(); // (vr_physics_frametime)
    }
    const double k = moveSpeedup();
    if (k == 1.0)
    {
        return 0.0;
    }
    const bool player = clientEdict(num);
    if (!player && !(sandevistan() && qvr::vr_sandevistan_missiles.value != 0.f && missileType(ent) &&
                     ent->v.owner != 0 && clientEdict(NUM_FOR_EDICT(PROG_TO_EDICT(ent->v.owner)))))
    {
        return 0.0;
    }
    const double world          = host_frametime;
    host_frametime              = world * k;
    pr_global_struct->frametime = static_cast<float>(host_frametime);
    playerTime.worldFrame       = world;
    playerTime.before[0]        = ent->v.nextthink;
    if (player)
    {
        float* timers[timerCount];
        playerTimers(ent, timers);
        for (int i = 1; i < timerCount; i++)
        {
            playerTime.before[i] = timers[i] ? *timers[i] : 0.f;
        }
        playerTime.spawns = sandevistan() && qvr::vr_sandevistan_missiles.value != 0.f;
        if (playerTime.spawns)
        {
            playerTime.edicts = qcvm->num_edicts;
            playerTime.wasFree.resize(static_cast<za::SizeT>(qcvm->num_edicts));
            for (int i = 0; i < qcvm->num_edicts; i++)
            {
                playerTime.wasFree[static_cast<za::SizeT>(i)] = EDICT_NUM(i)->free ? 1 : 0;
            }
        }
    }
    return world;
}

extern "C" void VR_PhysicsEntityEnd(edict_t* ent, int num, double world)
{
    using namespace qvr::timescale;
    host_frametime              = world;
    pr_global_struct->frametime = static_cast<float>(world);
    playerTime.worldFrame       = 0.0;
    if (ent->free)
    {
        return;
    }
    const double time = qcvm->time;
    const float  s    = static_cast<float>(1.0 / moveSpeedup()); // (the world's time over the player's)
    intoWorldTime(ent->v.nextthink, playerTime.before[0], time, s);
    if (!clientEdict(num))
    {
        return;
    }
    float* timers[timerCount];
    playerTimers(ent, timers);
    for (int i = 1; i < timerCount; i++)
    {
        if (timers[i])
        {
            intoWorldTime(*timers[i], playerTime.before[i], time, s);
        }
    }
    // What the player spawned in its frame (a rocket, a grenade, a thrown weapon): its first think in the player's time.
    if (playerTime.spawns)
    {
        const int owner = EDICT_TO_PROG(ent);
        for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
        {
            edict_t* const e     = EDICT_NUM(i);
            const bool     fresh = i >= playerTime.edicts || playerTime.wasFree[static_cast<za::SizeT>(i)] != 0;
            if (fresh && !e->free && e->v.owner == owner && e->v.nextthink > static_cast<float>(time))
            {
                e->v.nextthink = static_cast<float>(time + (static_cast<double>(e->v.nextthink) - time) * s);
            }
        }
    }
    // The player's clock: ahead by what its frame was longer than the world's (Sandevistan only: the melee's).
    if (sandevistan())
    {
        playerTime.offset += world * (1.0 / static_cast<double>(current()) - 1.0);
    }
}

extern "C" double VR_ThinkFrame(double frametime)
{
    return playerTime.worldFrame > 0.0 ? playerTime.worldFrame : frametime;
}
