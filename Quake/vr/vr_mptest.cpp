#include "vr_svstatus.hpp"
#include "vr_mptest_hosted.hpp"
// vr_mptest.cpp -- the multiplayer test aids (docs/vr-port/MP_PLAN.md, "Test harness"; Misc/quakevr/mp/mp_harness.py).
//
// - `-cmdinbox <file>` (command line): every host frame, the lines appended to that file since the last frame are run as
//   console commands (whole lines only). The harness drives several headless games (a dedicated server, listen hosts,
//   clients) through their inboxes: one writer, append-only; the game only reads it.
// - `vr_mp_watch 1` (Debug > Reports > Network: Watch Players): the client prints, with a wall-clock time in
//   milliseconds (comparable between processes on one machine), when it has joined a map ("mp_event: ... joined"), left
//   it, first sees another player's entity ("mp_seen"), sees a player start moving from rest ("mp_move": farther than
//   vr_mp_watch_dist from where he stood still) and every 32 units of travel after ("mp_pos").
// - `vr_mp_mark <label>`: prints "mp_mark: t=<ms> <label> org=<own origin>" (a scenario's step, timestamped).
// - `vr_mp_status` (Debug > Reports > Network: Players Seen): this client's view of the players (and on a server, its
//   clients): who is in, where, whether this frame's message carried them.
// - `vr_mp_avatars` (Debug > Reports > Network: Player Avatars; vr_mpavatar.cpp): the other players' heads and hands this
//   client has (QVR_SVC_AVATAR: "mp_avatar:") and, hosting, the server's (from their moves: "mp_avatar_sv:").
// - `vr_mp_near <ent>` (Debug > Reports > Network: Drawn Near Me; the sync audit, MP_PLAN.md): the models, lights and
//   sounds this client has round a player (near_f).
// - The lockstep (B14b: runs that repeat bit for bit): a dedicated server with `vr_mp_lockstep N` steps its world only
//   once N clients are in and each one's next move (by number) is read, one move of each a step (vr_fixed_frames 1: a
//   step 1/72 s; sv_random_seed); `vr_mp_lockstep_until S` holds it after step S ("mp_lockstep: held step=S"), for the
//   harness's commands (hashes, spawns) at a known step. Its clients (`vr_mp_lockstep_ahead K`) make at most K moves
//   the server has not acknowledged; their frames wait meanwhile (no time passes), so a command a waiting client runs
//   lands on a known move. `vr_mp_lockstep_status`: "mp_lockstep:", "mp_lockstep_slot:", "mp_lockstep_cl:".

#include "q_types.h"
#include "keys_seat.h"
#include "cvars/vr_cvars_mp.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "q_items.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "net.h"
#include "cmd.h"
#include "progdefs.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "keys.h"
#include "host.h"
#include "vr_protocol.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "vr_api_host.h"
#include "vr_api_proto.h"
#include "vr_box3d.hpp"
#include "vr_geom.hpp"
#include "vr_mpavatar.hpp"
#include "vr_avatar.hpp"
#include "vr_bodyaction_view.hpp"
#include "vr_netmove_client.hpp"
#include "vr_predict_client.hpp"
#include "vr_netsnap_client.hpp"
#include "vr_clientprefs.hpp"
#include "vr_playercolour.hpp"
#include "vr_playerscheme.hpp"
#include "vr_nethud.hpp"
#include "vr_serverbrowser.hpp"
#include "vr_teleport.hpp"
#include "vr_trace_client.hpp"
#include "vr_view.hpp"
#include "vr_lagcomp.hpp"
#include "vr_wounds.hpp"

#include "Zancle/Base/Memchr.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Chrono/Time.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Container/Vector.hpp"

#include <stdio.h>

namespace
{

using qvr::geom::vec;

// The inbox (-cmdinbox): its path and how far it was read.
struct Inbox
{
    char path[MAX_OSPATH]{};
    long offset{0};
    bool on{false};
    bool skipping{false}; // (in a line longer than the read: dropped up to its end, mpreview D8)
};
// seat-shared: the MP tests' own
Inbox inbox;

// One player's entity as this client watched it.
struct Watched
{
    bool      seen{false};
    bool      moving{false};
    glm::vec3 rest{0.f};      // where it stood still
    double    restSince{0.0}; // since when (realtime)
    glm::vec3 printed{0.f};   // the last mp_pos / mp_move printed
    glm::vec3 last{0.f};      // last frame's origin
};
constexpr int watchedMost = MAX_SCOREBOARD + 1;
// seat-shared: the MP tests' own
Watched watched[watchedMost];
// seat-shared: the MP tests' own
bool joined = false; // signed on to a map (the last frame)


// Counts the frames this test client waited for a step.
long long clientWaits = 0;

// (B11) The game's score as this client last printed it: each scoreboard slot's name and frags ("mp_frags"), the
// intermission and its own health ("mp_event: intermission", "died", "respawned").
struct Score
{
    bool shown{false};
    int  frags{0};
    char name[32]{};
};
struct ScoreWatch
{
    Score slots[MAX_SCOREBOARD];
    int   intermission{0};
    bool  alive{true};
};
// seat-shared: the MP tests' own
ScoreWatch scoreWatch;

// vr_mp_trace <ent> <frames>: each frame, another player's copy as this client drew it (his entity and both hands: B7's
// mp_loss, their steps frame by frame), for that many frames, then "mp_trace: done".
struct Trace
{
    int ent{0};
    int left{0};
    int lastFrame{-1};
};
// seat-shared: the MP tests' own
Trace trace;

// vr_mp_legtrace <ent> <seconds> (mpbodysync; Debug > Reports > Network: Trace a Player's Legs): each frame for that
// many seconds of this client's game time, a player's body as posed here -- this client's own (his entity, or 0) or
// another player's copy -- its ankles off its pelvis and his body action (kind, time into it) as this client has it
// ("mp_legs:"), then "mp_legs: done" with each ankle's farthest from where it was at the start (the peak). mp_test.py
// bodysync compares a kicker's own trace with another client's trace of his copy.
struct LegTrace
{
    int       ent{0};
    double    until{-1.0};
    double    lastTime{-1.0};
    int       n{0};
    int       kinds{0}; // the body actions seen (1 << kind)
    bool      restSet{false};
    glm::vec3 rest[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float     most[2]{0.f, 0.f};
};
// seat-shared: the MP tests' own
LegTrace legTrace;

// vr_mp_near's sounds: the last ones started on this game (S_StartSoundPitch, sound on), whoever started them.
struct HeardSound
{
    double    at{0.0}; // realtime
    int       ent{0};
    int       chan{0};
    char      name[48]{};
    glm::vec3 org{0.f};
};
constexpr int heardMost = 96;
struct Heard
{
    HeardSound ring[heardMost];
    int        next{0};
};
// seat-shared: the MP tests' own
Heard heard;

constexpr double restTime = 0.25;  // s still before a move counts as one from rest
constexpr float  stillEps = 0.25f; // units a frame that still counts as still
constexpr float  posStep  = 32.f;  // units of travel between mp_pos lines

[[nodiscard]] long long wallMs() // epoch milliseconds: compared across processes (za::Clock::now's epoch is unspecified)
{
    return za::Clock::nowUnixNanoseconds() / 1'000'000; // (system_clock's, truncated as duration_cast did)
}

// The new whole lines of the inbox, to the command buffer.
void pollInbox()
{
    FILE* f = fopen(inbox.path, "rb");
    if (!f)
    {
        return;
    }
    char buf[4096];
    if (fseek(f, inbox.offset, SEEK_SET) == 0)
    {
        const za::SizeT got = fread(buf, 1, sizeof(buf) - 1, f);
        if (inbox.skipping)
        {
            // (the rest of a too-long line: dropped up to its newline, the lines after it read from the next frame)
            const void*     nl   = ZA_MEMCHR(buf, '\n', got);
            const za::SizeT drop = nl ? static_cast<za::SizeT>(static_cast<const char*>(nl) - buf) + 1 : got;
            inbox.offset += static_cast<long>(drop);
            inbox.skipping = nl == nullptr;
            fclose(f);
            return;
        }
        za::SizeT end = got;
        while (end > 0 && buf[end - 1] != '\n')
        {
            end--; // (a line still being written waits for the next frame)
        }
        if (end == 0 && got == sizeof(buf) - 1)
        {
            // A line longer than the read would stall the inbox for good: dropped, with a word (mpreview D8).
            Con_Printf("vr_mptest: an inbox line longer than %d bytes dropped\n", static_cast<int>(sizeof(buf) - 1));
            inbox.offset += static_cast<long>(got);
            inbox.skipping = true;
        }
        if (end > 0)
        {
            buf[end] = 0;
            Cbuf_AddText(buf);
            inbox.offset += static_cast<long>(end);
        }
    }
    fclose(f);
}

[[nodiscard]] bool signedOn()
{
    return cls.state == ca_connected && cls.signon == SIGNONS && cl_entities && cl.maxclients > 0;
}

[[nodiscard]] bool inMessage(const entity_t& e)
{
    return e.model && e.msgtime == cl.mtime[0];
}

// (B11) The scoreboard's changes (a player or bot named, his frags), the intermission's start and end and this
// client's own deaths and respawns, as they happen: deathmatch's events for mp_dm.
void watchScore()
{
    const int most = q_min(cl.maxclients, MAX_SCOREBOARD);
    for (int i = 0; cl.scores && i < most; i++)
    {
        const scoreboard_t& sc    = cl.scores[i];
        Score&              w     = scoreWatch.slots[i];
        const bool          named = sc.name[0] != 0;
        if (named == w.shown && (!named || (sc.frags == w.frags && ZA_STRCMP(sc.name, w.name) == 0)))
        {
            continue;
        }
        w.shown = named;
        w.frags = sc.frags;
        q_strlcpy(w.name, sc.name, sizeof(w.name));
        Con_Printf("mp_frags: t=%lld slot=%d named=%d name=\"%s\" frags=%d\n", wallMs(), i, named ? 1 : 0, sc.name, sc.frags);
    }
    if (cl.intermission != scoreWatch.intermission)
    {
        scoreWatch.intermission = cl.intermission;
        Con_Printf("mp_event: t=%lld intermission=%d\n", wallMs(), cl.intermission);
    }
    const bool alive = cl.stats[STAT_HEALTH] > 0;
    if (alive != scoreWatch.alive)
    {
        scoreWatch.alive    = alive;
        const glm::vec3 org = cl.viewentity > 0 && cl.viewentity < cl.num_entities
                                  ? vec(cl_entities[cl.viewentity].origin)
                                  : glm::vec3{0.f};
        Con_Printf("mp_event: t=%lld %s org=%.1f %.1f %.1f\n", wallMs(), alive ? "respawned" : "died", org.x, org.y, org.z);
    }
}

void watchFrame()
{
    const bool now = signedOn();
    if (now != joined)
    {
        joined = now;
        for (Watched& w : watched)
        {
            w = Watched{};
        }
        scoreWatch = ScoreWatch{};
        if (qvr::vr_mp_watch.value == 0.f)
        {
            // (the harness's lines: it sets vr_mp_watch on every game; a player's console never shows them, mpreview D2)
        }
        else if (now)
        {
            Con_Printf("mp_event: t=%lld joined map=%s self=%d maxclients=%d\n", wallMs(), cl.mapname, cl.viewentity, cl.maxclients);
        }
        else
        {
            Con_Printf("mp_event: t=%lld left\n", wallMs());
        }
    }
    if (!now || qvr::vr_mp_watch.value == 0.f)
    {
        return;
    }
    watchScore();
    const float dist = q_max(qvr::vr_mp_watch_dist.value, 0.1f);
    const int   most = q_min(cl.maxclients, watchedMost - 1);
    for (int i = 1; i <= most; i++)
    {
        const entity_t& e    = cl_entities[i];
        Watched&        w    = watched[i];
        const glm::vec3 org  = vec(e.origin);
        const bool      self = i == cl.viewentity;
        if (!w.seen)
        {
            if (!inMessage(e))
            {
                continue;
            }
            w.seen = true;
            w.rest = w.printed = w.last = org;
            w.restSince                 = realtime;
            Con_Printf("mp_seen: t=%lld ent=%d self=%d name=\"%s\" org=%.1f %.1f %.1f\n",
                       wallMs(),
                       i,
                       self ? 1 : 0,
                       cl.scores ? cl.scores[i - 1].name : "",
                       org.x,
                       org.y,
                       org.z);
            continue;
        }
        if (glm::distance(org, w.last) > stillEps)
        {
            if (!w.moving && glm::distance(org, w.rest) > dist)
            {
                w.moving  = true;
                w.printed = org;
                Con_Printf("mp_move: t=%lld ent=%d self=%d org=%.1f %.1f %.1f\n", wallMs(), i, self ? 1 : 0, org.x, org.y, org.z);
            }
            else if (w.moving && glm::distance(org, w.printed) >= posStep)
            {
                w.printed = org;
                Con_Printf("mp_pos: t=%lld ent=%d self=%d org=%.1f %.1f %.1f\n", wallMs(), i, self ? 1 : 0, org.x, org.y, org.z);
            }
            if (!w.moving)
            {
                w.restSince = realtime; // (creeping under the distance: not a rest yet)
            }
        }
        else if (realtime - w.restSince > restTime || w.moving)
        {
            if (w.moving)
            {
                w.moving    = false;
                w.restSince = realtime;
                Con_Printf("mp_stop: t=%lld ent=%d self=%d org=%.1f %.1f %.1f\n", wallMs(), i, self ? 1 : 0, org.x, org.y, org.z);
            }
            w.rest = org;
        }
        w.last = org;
    }
}

// (B13) vr_mp_after <seconds> <label>: "mp_after: t=<ms> <label>" once the server's game time has gone that far (the
// soak's window: a counted stretch of the server's frames, whatever their wall-clock pace).
struct After
{
    bool   pending{false};
    double at{0.0};
    char   label[64]{};
};
// seat-shared: the MP tests' own
After after;

void after_f()
{
    if (Cmd_Argc() < 3 || !qvr::svstatus::local().active)
    {
        Con_Printf("vr_mp_after <seconds> <label>: a server's\n");
        return;
    }
    after.pending = true;
    after.at      = qvr::svstatus::local().mapTime + Q_atof(Cmd_Argv(1));
    q_strlcpy(after.label, Cmd_Argv(2), sizeof(after.label));
}

void mark_f()
{
    const char* label = Cmd_Argc() > 1 ? Cmd_Args() : "";
    glm::vec3   org{0.f};
    if (signedOn() && cl.viewentity > 0 && cl.viewentity < cl.num_entities)
    {
        org = vec(cl_entities[cl.viewentity].origin);
    }
    Con_Printf("mp_mark: t=%lld %s org=%.1f %.1f %.1f\n", wallMs(), label, org.x, org.y, org.z);
}

void trace_f()
{
    if (Cmd_Argc() < 3)
    {
        Con_Printf("vr_mp_trace <player entity> <frames>: each frame, his copy as drawn here (entity, hands)\n");
        return;
    }
    trace.ent       = Q_atoi(Cmd_Argv(1));
    trace.left      = q_max(Q_atoi(Cmd_Argv(2)), 0);
    trace.lastFrame = -1;
}

void traceFrame()
{
    if (trace.left <= 0)
    {
        return;
    }
    glm::vec3 body, hands[2];
    int       frame = -1;
    if (!qvr::mpavatar::drawnPlaces(trace.ent, body, hands, frame) || frame == trace.lastFrame)
    {
        return; // (not drawn this frame: counted when it is)
    }
    trace.lastFrame = frame;
    double st       = 0.0;
    float  so[3]{};
    if (!qvr::netsnap::interpSample(trace.ent, 0, st, so))
    {
        st = -1.0;
    }
    Con_Printf(
        "mp_trace: t=%lld ent=%d f=%d ct=%.4f org=%.2f %.2f %.2f h0=%.2f %.2f %.2f h1=%.2f %.2f %.2f rt=%.4f "
        "nw=%.4f dl=%.1f rl=%.4f st=%.4f so=%.2f %.2f %.2f\n",
        wallMs(),
        trace.ent,
        frame,
        cl.time,
        body.x,
        body.y,
        body.z,
        hands[0].x,
        hands[0].y,
        hands[0].z,
        hands[1].x,
        hands[1].y,
        hands[1].z,
        qvr::netsnap::interpTime(),
        qvr::netsnap::interpNewest(),
        qvr::netsnap::interpDelayMs(),
        realtime,
        st,
        so[0],
        so[1],
        so[2]);
    if (--trace.left == 0)
    {
        Con_Printf("mp_trace: done\n");
    }
}

void legTraceDone()
{
    Con_Printf("mp_legs: done ent=%d n=%d most=%.2f %.2f kinds=%d\n",
               legTrace.ent,
               legTrace.n,
               static_cast<double>(legTrace.most[0]),
               static_cast<double>(legTrace.most[1]),
               legTrace.kinds);
    legTrace.until = -1.0;
}

void legTrace_f()
{
    if (Cmd_Argc() < 3)
    {
        Con_Printf(
            "vr_mp_legtrace <player entity, 0 you> <seconds>: each frame, his ankles off his pelvis as posed here and "
            "his body action\n");
        return;
    }
    const int ent  = Q_atoi(Cmd_Argv(1));
    legTrace       = LegTrace{};
    legTrace.ent   = ent > 0 ? ent : cl.viewentity;
    legTrace.until = cl.time + q_max(Q_atof(Cmd_Argv(2)), 0.f);
    if (cls.signon != SIGNONS)
    {
        Con_Printf("mp_legs: not connected\n");
        legTraceDone();
    }
}

void legTraceFrame()
{
    if (legTrace.until < 0.0)
    {
        return;
    }
    if (cls.signon != SIGNONS || cl.time >= legTrace.until)
    {
        legTraceDone();
        return;
    }
    if (cl.time == legTrace.lastTime)
    {
        return; // (no time passed: one sample a game frame)
    }
    const bool            own = legTrace.ent == cl.viewentity;
    qvr::avatar::Skeleton k;
    if (own ? !qvr::avatar::skeleton(k) : !qvr::mpavatar::drawnSkeleton(legTrace.ent, k))
    {
        return; // (not posed this frame)
    }
    legTrace.lastTime              = cl.time;
    const qvr::bodyaction::State a = own ? qvr::bodyaction::local() : qvr::mpavatar::heardActionOf(legTrace.ent);
    const glm::vec3              at[2]{k.ankle[0] - k.pelvis, k.ankle[1] - k.pelvis};
    for (int side = 0; side < 2; side++)
    {
        if (legTrace.restSet)
        {
            legTrace.most[side] = q_max(legTrace.most[side], glm::distance(at[side], legTrace.rest[side]));
        }
        else
        {
            legTrace.rest[side] = at[side];
        }
    }
    legTrace.restSet = true;
    legTrace.kinds |= 1 << (a.kind & 7);
    legTrace.n++;
    Con_Printf("mp_legs: ent=%d ct=%.4f k=%d fl=%d s=%.3f l=%.2f %.2f %.2f r=%.2f %.2f %.2f\n",
               legTrace.ent,
               cl.time,
               a.kind,
               a.flags,
               static_cast<double>(a.since),
               static_cast<double>(at[0].x),
               static_cast<double>(at[0].y),
               static_cast<double>(at[0].z),
               static_cast<double>(at[1].x),
               static_cast<double>(at[1].y),
               static_cast<double>(at[1].z));
}

void mptestStatus_f()
{
    // (intermission, health: this client's view, cl.intermission and its health stat: the coop exit and death, B4b;
    // kills: its count of monsters killed, svc_killedmonster's: mpfast's mp_shoot; stale_events: the datagrams
    // overtaken on the way whose one-shot events it read, mpjitter)
    Con_Printf(
        "mp_status: t=%lld dedicated=%d server=%d clients=%d connected=%d map=%s self=%d intermission=%d health=%d "
        "menu=%d kills=%d stale_events=%d\n",
        wallMs(),
        isDedicated ? 1 : 0,
        qvr::svstatus::local().active ? 1 : 0,
        qvr::svstatus::local().active ? qvr::svstatus::local().capacity : 0,
        signedOn() ? 1 : 0,
        signedOn() ? cl.mapname : "-",
        signedOn() ? cl.viewentity : 0,
        signedOn() ? cl.intermission : 0,
        signedOn() ? cl.stats[STAT_HEALTH] : 0,
        key_dest == key_menu ? 1 : 0,
        signedOn() ? cl.stats[STAT_MONSTERS] : 0,
        VR_StaleEventSpansRead());
    // (a remote server's snapshots read, undecodable ones, records; the interpolation buffer: on, its delay, the frames
    // its time passed the newest message; B7b)
    const qvr::netsnap::ClientCounts cs = qvr::netsnap::clientCounts();
    Con_Printf("mp_snapcl: decoded=%d undecodable=%d bad=%d records=%d bytes=%lld interp=%d delay_ms=%.1f holds=%d\n",
               cs.decoded,
               cs.undecodable,
               cs.bad,
               cs.records,
               cs.bytes,
               qvr::netsnap::interpActive() ? 1 : 0,
               qvr::netsnap::interpDelayMs(),
               qvr::netsnap::interpHolds());
    qvr::predict::report(); // (B8: our own walk predicted)

    qvr::mptest::serverStatus();
    if (!signedOn())
    {
        return;
    }
    // This client's teleport aim, and its own trace straight down from its player (worldtrace::move: the local server's
    // world hosting, else the client's own map: B3d's client-side traces; "none": no trace).
    const qvr::teleport::Status tp = qvr::teleport::status();
    Con_Printf("mp_teleport: aiming=%d valid=%d sent=%d impact=%.1f %.1f %.1f\n",
               tp.aiming ? 1 : 0,
               tp.valid ? 1 : 0,
               tp.sent,
               tp.impact.x,
               tp.impact.y,
               tp.impact.z);
    if (cl.viewentity > 0 && cl.viewentity < cl.num_entities)
    {
        const glm::vec3 from = vec(cl_entities[cl.viewentity].origin);
        const za::Optional<trace_t>
            tr = qvr::worldtrace::move(from, glm::vec3{0.f}, glm::vec3{0.f}, from - glm::vec3{0.f, 0.f, 256.f}, MOVE_NOMONSTERS);
        if (tr)
        {
            Con_Printf("mp_trace: hosted=%d frac=%.3f floor=%.1f normal=%.2f\n",
                       qvr::svstatus::local().active ? 1 : 0,
                       tr->fraction,
                       tr->endpos[2],
                       tr->plane.normal[2]);
        }
        else
        {
            Con_Printf("mp_trace: none\n");
        }
    }
    for (int i = 1; i <= cl.maxclients && i < cl.num_entities; i++)
    {
        const entity_t& e = cl_entities[i];
        if (!e.model && !(cl.scores && cl.scores[i - 1].name[0]))
        {
            continue;
        }
        Con_Printf("mp_player: ent=%d self=%d name=\"%s\" inmsg=%d org=%.1f %.1f %.1f\n",
                   i,
                   i == cl.viewentity ? 1 : 0,
                   cl.scores ? cl.scores[i - 1].name : "",
                   inMessage(e) ? 1 : 0,
                   e.origin[0],
                   e.origin[1],
                   e.origin[2]);
    }
}

// (B15) vr_mp_world: this client's world as the server's messages built it, for comparing two clients' (a player joining
// a game in progress sees what those there from its start see): each entity after the players' in the last message
// ("mp_went: n= m= f= sk= o="), then the precaches, static entities and light styles ("mp_world: ...").
void world_f()
{
    if (!signedOn())
    {
        Con_Printf("mp_world: not connected\n");
        return;
    }
    int ents = 0;
    for (int i = cl.maxclients + 1; i < cl.num_entities; i++)
    {
        const entity_t& e = cl_entities[i];
        if (!e.model || !inMessage(e))
        {
            continue;
        }
        ents++;
        Con_Printf("mp_went: n=%d m=%s f=%d sk=%d o=%.1f %.1f %.1f\n",
                   i,
                   e.model->name,
                   e.frame,
                   e.skinnum,
                   e.origin[0],
                   e.origin[1],
                   e.origin[2]);
    }
    int models = 0, sounds = 0;
    for (int i = 1; i < MAX_MODELS && cl.model_precache[i]; i++)
    {
        models++;
    }
    for (int i = 1; i < MAX_SOUNDS && cl.sound_precache[i]; i++)
    {
        sounds++;
    }
    za::U32 styles = 2166136261u; // (FNV-1a over every light style's string)
    for (int i = 0; i < MAX_LIGHTSTYLES; i++)
    {
        for (const char* p = cl_lightstyle[i].map; *p; ++p)
        {
            styles = (styles ^ static_cast<za::U8>(*p)) * 16777619u;
        }
        styles = (styles ^ 0xffu) * 16777619u;
    }
    Con_Printf("mp_world: ents=%d models=%d sounds=%d statics=%d styles=%08x\n",
               ents,
               models,
               sounds,
               cl.num_statics,
               static_cast<unsigned>(styles));
}

// (ammosync2) vr_mp_clip: this client's own main-hand weapon as the server tells it (STAT_QVR_WEAPONUID / _WEAPONCLIP):
// "mp_clip: uid=N clip=N" (mp_test.py ammosync: a gun passed between players keeps its count on the taker's client too)
void clip_f()
{
    if (!signedOn())
    {
        Con_Printf("mp_clip: not connected\n");
        return;
    }
    Con_Printf("mp_clip: uid=%d clip=%d\n",
               cl.stats[qvr::protocol::STAT_QVR_WEAPONUID],
               cl.stats[qvr::protocol::STAT_QVR_WEAPONCLIP]);
}


// vr_mp_near <ent> [radius] [seconds] (Debug > Reports > Network: Drawn Near a Player; MP_PLAN.md, "Sync audit
// 2026-11-21"): what this client draws, lights and hears round player entity `ent` (0: its own), for a scenario to
// compare a player's own view of himself with another client's view of him. Each model drawn within `radius` (96) of
// his entity's origin ("mp_near_ent:": whose -- this client's own view entity, another player's copy, an entity -- the
// model, distance, alpha, effects, skin, frame), each dynamic light ("mp_near_light:") and each sound started in the
// last `seconds` (2) by him or within the radius ("mp_near_snd:"; sound on: not with -nosound), then "mp_near: done".
void near_f()
{
    if (cls.state != ca_connected || cl.viewentity <= 0)
    {
        Con_Printf("mp_near: not connected\nmp_near: done\n");
        return;
    }
    int ent              = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 0;
    ent                  = ent > 0 ? ent : cl.viewentity;
    const float  radius  = Cmd_Argc() > 2 ? Q_atof(Cmd_Argv(2)) : 96.f;
    const double seconds = Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 2.0;
    if (ent >= cl_max_edicts)
    {
        Con_Printf("mp_near: no entity %d\nmp_near: done\n", ent);
        return;
    }
    const glm::vec3 at = vec(cl_entities[ent].origin);
    Con_Printf("mp_near: ent=%d self=%d at=%.1f %.1f %.1f radius=%.0f\n", ent, ent == cl.viewentity ? 1 : 0, at.x, at.y, at.z, radius);
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || !e->model || e->model->type == mod_brush || e == &cl_entities[0])
        {
            continue;
        }
        const float d = glm::distance(vec(e->origin), at);
        if (d > radius)
        {
            continue;
        }
        char whose[24];
        if (qvr::view::find(e))
        {
            q_strlcpy(whose, "own", sizeof(whose));
        }
        else if (qvr::mpavatar::find(e))
        {
            q_strlcpy(whose, "copy", sizeof(whose));
        }
        else if (e >= cl_entities && e < cl_entities + cl_max_edicts)
        {
            q_snprintf(whose, sizeof(whose), "ent%d", static_cast<int>(e - cl_entities));
        }
        else
        {
            q_strlcpy(whose, "other", sizeof(whose));
        }
        Con_Printf("mp_near_ent: whose=%s model=%s d=%.1f alpha=%d fx=%d skin=%d frame=%d glow=%.2f wound=%d\n",
                   whose,
                   COM_SkipPath(e->model->name),
                   d,
                   e->alpha,
                   e->effects,
                   e->skinnum,
                   e->frame,
                   qvr::view::powerupGlow(e),
                   qvr::wounds::bloody(e) ? 1 : 0); // (wound: a painted wounds mask on it, syncfix5)
    }
    for (const dlight_t& l : cl_dlights)
    {
        if (l.radius <= 0.f || l.die < cl.time)
        {
            continue;
        }
        const float d = glm::distance(vec(l.origin), at);
        if (d <= radius)
        {
            Con_Printf("mp_near_light: key=%d radius=%.0f d=%.1f color=%.2f %.2f %.2f\n",
                       l.key,
                       l.radius,
                       d,
                       l.color[0],
                       l.color[1],
                       l.color[2]);
        }
    }
    for (const HeardSound& h : heard.ring)
    {
        if (!h.name[0] || realtime - h.at > seconds)
        {
            continue;
        }
        const float d = glm::distance(h.org, at);
        if (h.ent == ent || d <= radius)
        {
            Con_Printf("mp_near_snd: name=%s ent=%d chan=%d ago=%.2f d=%.1f\n", h.name, h.ent, h.chan, realtime - h.at, d);
        }
    }
    Con_Printf("mp_near: done\n");
}

// vr_mp_lockstep_status: a server's step, whether it holds, each player's newest move run and whether his next is read;
// a client's moves ahead of the server's acknowledgement and whether its frames wait.
void lockstepStatus_f()
{

    qvr::mptest::lockstepStatus();
    if (qvr::netmove::clientUses())
    {
        const za::U32 pending = qvr::netmove::clientPending();
        const float   ahead   = qvr::vr_mp_lockstep_ahead.value;
        Con_Printf("mp_lockstep_cl: newest=%u pending=%u waiting=%d waits=%lld\n",
                   qvr::netmove::clientNewest(),
                   pending,
                   ahead >= 1.f && pending >= static_cast<za::U32>(ahead) ? 1 : 0,
                   clientWaits);
    }
}

} // namespace

namespace
{
// (B14e) A lockstep client in the game: its moves go by the server's acknowledgements.
[[nodiscard]] bool lockstepIn()
{
    return qvr::vr_mp_lockstep_ahead.value >= 1.f && qvr::netmove::clientUses() && cls.signon == SIGNONS;
}
} // namespace

extern "C" int VR_LockstepReadHeld(void)
{
    return lockstepIn() ? 1 : 0;
}

extern "C" int VR_LockstepReadsMore(void)
{
    if (qvr::vr_mp_lockstep_ahead.value < 1.f)
    {
        return 1;
    }
    return lockstepIn() && qvr::netmove::clientPending() < static_cast<za::U32>(qvr::vr_mp_lockstep_ahead.value) ? 0 : 1;
}

extern "C" int VR_LockstepWaits(void)
{
    const float ahead = qvr::vr_mp_lockstep_ahead.value;
    if (ahead < 1.f || (lockstepIn() && qvr::netmove::clientPending() < static_cast<za::U32>(ahead)))
    {
        return 0;
    }
    // (B14e) also until it is in the game: the frames from its start to its first move, as many as the machine's speed
    // made them, moved its hands' and body's eased states (the throw's, the ammo pouch's) apart between runs
    clientWaits++;
    za::ThisThread::sleepFor(za::microseconds(200)); // (the server's step and its acknowledgement are a round trip away)
    return 1;
}

extern "C" void VR_MpTestInit(void)
{
    const int i = COM_CheckParm("-cmdinbox");
    if (i && i + 1 < com_argc)
    {
        q_strlcpy(inbox.path, com_argv[i + 1], sizeof(inbox.path));
        inbox.on = true; // (from its start: the harness makes it empty before the game starts, then writes at once)
    }
    Cmd_AddCommand("vr_mp_mark", mark_f);
    Cmd_AddCommand("vr_mp_after", after_f); // (B13)

    qvr::mptest::initServer();
    Cmd_AddCommand("vr_mp_status", mptestStatus_f);
    Cmd_AddCommand("vr_mp_clip", clip_f);   // (ammosync2)
    Cmd_AddCommand("vr_mp_world", world_f); // (B15)
    Cmd_AddCommand("vr_mp_trace", trace_f);
    Cmd_AddCommand("vr_mp_legtrace", legTrace_f); // (mpbodysync)
    Cmd_AddCommand("vr_mp_lockstep_status", lockstepStatus_f);
    Cmd_AddCommand("vr_mp_near", near_f); // (the sync audit, 2026-11-21)
    qvr::netmove::init();                 // vr_netmove_selftest
    qvr::predict::init();                 // vr_mp_predict_report, vr_mp_predict_probe
    qvr::netsnap::initClient();
    qvr::lagcomp::init(); // vr_mp_shoot, the "vr_lagcomp_shot" client command
    // (vr_goto_exit, vr_hurt: vr_cheats.cpp, their bots' and attackers' parts for the harness there)
    qvr::mpavatar::init();     // vr_mp_avatars
    qvr::clientprefs::init();  // vr_mp_prefs, the "vr_prefs" client command
    qvr::playercolour::init(); // the "vr_hue" client command (splitmenu2)
    qvr::playerscheme::init(); // the "vr_scheme" client command (nameicons)
    qvr::browser::init();      // (B13) vr_mp_browse, vr_mp_favourite
    qvr::nethud::init();       // (B13) vr_net_hud_report
}

extern "C" void VR_MpHeardSound(int entnum, int entchannel, const char* name, const float* origin)
{
    HeardSound& h = heard.ring[heard.next];
    heard.next    = (heard.next + 1) % heardMost;
    h.at          = realtime;
    h.ent         = entnum;
    h.chan        = entchannel;
    q_strlcpy(h.name, name ? name : "?", sizeof(h.name));
    h.org = origin ? glm::vec3{origin[0], origin[1], origin[2]} : glm::vec3{0.f};
    if (cl_entities && entnum > 0 && entnum < cl_max_edicts &&
        (!origin || (origin[0] == 0.f && origin[1] == 0.f && origin[2] == 0.f)))
    {
        h.org = vec(cl_entities[entnum].origin); // (a local sound has no place of its own: its entity's)
    }
}

extern "C" void VR_MpTestFrame(void)
{
    if (inbox.on)
    {
        pollInbox();
    }
    if (after.pending && qvr::svstatus::local().active && qvr::svstatus::local().mapTime >= after.at)
    {
        after.pending = false;
        Con_Printf("mp_after: t=%lld %s sv_time=%.3f\n", wallMs(), after.label, qvr::svstatus::local().mapTime);
    }
    if (!isDedicated)
    {
        watchFrame();
        traceFrame();
        legTraceFrame();
    }
}
