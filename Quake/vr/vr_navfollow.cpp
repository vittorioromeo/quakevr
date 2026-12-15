// vr_navfollow.cpp -- the navmesh follower and vr_nav_follow (vr_navfollow.hpp; docs/vr-port/NAVMESH.md, section 22).

#include "vr_connection.hpp"
#include "vr_shared_world.hpp"
#include "vr_navfollow_path.hpp"
#include <stdlib.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "protocol.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "vr_nav.hpp"
#include "vr_navfollow.hpp"

#include "cvars/vr_cvars_misc_n.hpp"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_server.hpp"
#include "tunables/vr_tunables_nav.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::navfollow
{
namespace
{
constexpr float changedUnits = 4.f; // a plan's corner moved this far: sent again
constexpr int   maxSlots     = MAX_SCOREBOARD;

glm::vec3 feetOf(const edict_t* e)
{
    return {e->v.origin[0], e->v.origin[1], e->v.origin[2] + e->v.mins[2]};
}

// ---- Server: who follows whom -----------------------------------------------------------------------------------------

struct Follow
{
    int  target = 0; // the followed player's edict number (0: none)
    Plan plan;
    bool dirty = false; // a state to send now (begun, ended)
};
// ---- Server: the bots' plans (vr_bot_navmesh, botStep) -----------------------------------------------------------------

constexpr float botStopPlayer = 48.f; // a bot walking to a player stands this far short of him (along the path); an item: on it

struct Bot
{
    int     goal = 0; // the goal's edict number its plan is for (0: none)
    Plan    plan;
    Steer   steer;
    za::U32 serial = 0; // its plan's (a new one: the steering starts again)
    Input   last;
    float   left = 0.f; // the path left from its feet at its last step
};

struct Maps
{
    Bot     bots[maxSlots]{};
    BotPath botSent[maxSlots]{};
};
struct Reader
{
    Follow follow;
    bool   wanted{}, fresh{};
};
seat::SharedWorld<Maps, seat::Replication::Replicated>     routes{"bot paths"};
seat::PerConnection<Reader, seat::Replication::Replicated> readers{"navigation requests"};
// Both follow targets and the debug subscription refer to the current map.
void clearRequests()
{
    for (int i = 0; i < maxSlots; ++i)
        readers.get(i) = {};
}
mem::Reset navReset{"navigation map", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &clearRequests};
bool       samePath(const BotPath& a, const BotPath& b)
{
    if (a.count != b.count || a.next != b.next)
    {
        return false;
    }
    for (int i = 0; i < a.count; ++i)
    {
        if (a.corners[i].link != b.corners[i].link || a.corners[i].at != b.corners[i].at)
        {
            return false;
        }
    }
    return true;
}

void writeBotPath(sizebuf_t* msg, int slot, const BotPath& p)
{
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_BOTPATH);
    MSG_WriteByte(msg, slot);
    MSG_WriteByte(msg, p.next);
    MSG_WriteByte(msg, p.count);
    for (int i = 0; i < p.count; ++i)
    {
        MSG_WriteByte(msg, static_cast<int>(p.corners[i].link));
        for (int k = 0; k < 3; ++k)
        {
            MSG_WriteCoord(msg, p.corners[i].at[k], sv.protocolflags);
        }
    }
}
// The path's length from `feet` on from corner `next`.
float pathLeft(const nav::PathCorner* corners, int count, int next, const glm::vec3& feet)
{
    if (count < 2 || next >= count)
    {
        return 0.f;
    }
    float left = flatDist(feet, corners[next].at);
    for (int i = next; i + 1 < count; ++i)
    {
        left += glm::length(corners[i + 1].at - corners[i].at);
    }
    return left;
}
void writeState(sizebuf_t* msg, const Follow& f)
{
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_NAVFOLLOW);
    MSG_WriteByte(msg, f.target ? f.plan.state : stateOff);
    MSG_WriteByte(msg, f.plan.partial ? 1 : 0);
    MSG_WriteShort(msg, f.target);
    const int n = f.target && f.plan.state == stateOn ? f.plan.count : 0;
    MSG_WriteByte(msg, n);
    for (int i = 0; i < n; ++i)
    {
        MSG_WriteByte(msg, static_cast<int>(f.plan.corners[i].link));
        for (int k = 0; k < 3; ++k)
        {
            MSG_WriteCoord(msg, f.plan.corners[i].at[k], sv.protocolflags);
        }
    }
}

const char* nameOfNum(int num)
{
    const int slot = progs::clientSlotOfNum(num);
    return slot >= 0 ? svs.clients[slot].name : "?";
}

bool playing(int slot)
{
    return slot >= 0 && slot < svs.maxclients && svs.clients[slot].active && svs.clients[slot].spawned &&
           svs.clients[slot].edict;
}

// The player `arg` names, for the client in `self`: a slot as `status` numbers them (1 up), a name (exact, else the
// first it begins), next (the next other player after the one followed, none past the last) -> his slot, -1 none, -2 off.
int resolve(int self, const char* arg)
{
    if (!ZA_STRCMP(arg, "0") || !q_strcasecmp(arg, "off"))
    {
        return -2;
    }
    if (!q_strcasecmp(arg, "next"))
    {
        const int now = readers.get(self).follow.target ? progs::clientSlotOfNum(readers.get(self).follow.target) : -1;
        for (int s = now + 1; s < svs.maxclients; ++s)
        {
            if (s != self && playing(s))
            {
                return s;
            }
        }
        return -2;
    }
    char*      end = nullptr;
    const long n   = strtol(arg, &end, 10);
    if (end && end != arg && *end == '\0')
    {
        return n >= 1 && n <= svs.maxclients && playing(static_cast<int>(n) - 1) ? static_cast<int>(n) - 1 : -1;
    }
    for (int pass = 0; pass < 2; ++pass)
    {
        for (int s = 0; s < svs.maxclients; ++s)
        {
            if (playing(s) && (pass == 0 ? !q_strcasecmp(svs.clients[s].name, arg)
                                         : !q_strncasecmp(svs.clients[s].name, arg, static_cast<int>(ZA_STRLEN(arg)))))
            {
                return s;
            }
        }
    }
    return -1;
}

// "vr_nav_follow_ask <arg>": a client's vr_nav_follow, on the server.
void ask_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || Cmd_Argc() != 2)
    {
        return;
    }
    const int self = static_cast<int>(host_client - svs.clients);
    if (self < 0 || self >= maxSlots)
    {
        return;
    }
    if (deathmatch.value != 0.f)
    {
        SV_ClientPrintf("vr_nav_follow: not in deathmatch\n");
        return;
    }
    const progs::ServerVm vm;
    Follow&               f    = readers.get(self).follow;
    const int             slot = resolve(self, Cmd_Argv(1));
    if (slot == -1 || slot == self)
    {
        SV_ClientPrintf("vr_nav_follow: no other player \"%s\" (a name, a slot as status numbers them, next, or 0)\n",
                        Cmd_Argv(1));
        return;
    }
    f       = {};
    f.dirty = true;
    if (slot >= 0)
    {
        f.target = NUM_FOR_EDICT(svs.clients[slot].edict);
        SV_ClientPrintf("vr_nav_follow: following %s (entity %d)\n", svs.clients[slot].name, f.target);
    }
    else
    {
        SV_ClientPrintf("vr_nav_follow: off\n");
    }
}

// "vr_nav_botpaths <0 | 1>": a client draws the bots' navmesh paths (his vr_nav_debug), on the server.
void botPaths_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || Cmd_Argc() != 2)
    {
        return;
    }
    const int self = static_cast<int>(host_client - svs.clients);
    if (self < 0 || self >= maxSlots)
    {
        return;
    }
    readers.get(self).wanted = readers.get(self).fresh = atoi(Cmd_Argv(1)) != 0;
}

// Server: each bot's path sent, when it changed, to the clients drawing them; every one to a client that just asked.
void serverBotPaths()
{
    bool anyone = false;
    for (int v = 0; v < svs.maxclients && v < maxSlots; ++v)
    {
        if (readers.get(v).wanted && !playing(v))
        {
            readers.get(v).wanted = readers.get(v).fresh = false;
        }
        anyone = anyone || readers.get(v).wanted;
    }
    if (!anyone)
    {
        return;
    }
    for (int s = 0; s < svs.maxclients && s < maxSlots; ++s)
    {
        const Bot& b = routes.get().bots[s];
        BotPath    now;
        if (server::isBot(s) && b.goal && b.plan.state == stateOn && b.plan.count >= 2)
        {
            now.count = b.plan.count;
            now.next  = za::clamp(b.steer.next, 0, b.plan.count - 1);
            for (int i = 0; i < now.count; ++i)
            {
                now.corners[i] = b.plan.corners[i];
            }
        }
        const bool changed      = !samePath(now, routes.get().botSent[s]);
        routes.get().botSent[s] = now;
        for (int v = 0; v < svs.maxclients && v < maxSlots; ++v)
        {
            if (readers.get(v).wanted && (changed || (readers.get(v).fresh && now.count)))
            {
                writeBotPath(&svs.clients[v].message, s, now);
            }
        }
    }

    for (int i = 0; i < svs.maxclients && i < maxSlots; ++i)
        readers.get(i).fresh = false;
}
} // namespace

// ---- The follower ---------------------------------------------------------------------------------------------------------

bool replan(Plan& p, const edict_t* self, const edict_t* goal, double now)
{
    if (now < p.repathAt && p.state != stateOff)
    {
        return false;
    }
    p.repathAt        = now + static_cast<double>(za::max(vr_nav_follow_repath.value, 0.05f));
    Plan      q       = p;
    bool      partial = false;
    const int n       = nav::followPath(self, feetOf(self), feetOf(goal), q.corners, maxCorners, partial);
    q.state           = n < 0 ? stateBuilding : n < 2 ? stateNoPath : stateOn;
    q.count           = n >= 2 ? n : 0;
    q.partial         = partial;
    bool changed      = q.state != p.state || q.partial != p.partial || q.count != p.count;
    for (int i = 1; i < q.count && !changed; ++i)
    {
        changed = q.corners[i].link != p.corners[i].link || glm::length(q.corners[i].at - p.corners[i].at) > changedUnits;
    }
    if (changed || q.state != stateOn)
    {
        p = q;
    }
    return changed;
}

// ---- Bots ---------------------------------------------------------------------------------------------------------------

glm::vec3 botStep(const edict_t* bot, const edict_t* goal, int what)
{
    const glm::vec3 feet = feetOf(bot);
    const int       slot = NUM_FOR_EDICT(const_cast<edict_t*>(bot)) - 1;
    if (slot < 0 || slot >= svs.maxclients || slot >= maxSlots)
    {
        return what == 0 ? feet : glm::vec3{0.f};
    }
    const double now = qcvm->time;
    Bot&         b   = routes.get().bots[slot];
    if (what == 1)
    {
        const int flags = (b.last.move ? botWalk : 0) | (b.last.jump ? botJump : 0) |
                          (b.last.arrived ? botArrived : 0) | (b.plan.partial ? botPartial : 0);
        return {static_cast<float>(b.plan.state), static_cast<float>(flags), b.left};
    }
    if (what == 2)
    {
        b = {};
        return glm::vec3{0.f};
    }
    const int goalNum = NUM_FOR_EDICT(const_cast<edict_t*>(goal));
    if (what == 3)
    {
        nav::PathCorner corners[maxCorners];
        bool            partial = false;
        const glm::vec3 to      = feetOf(goal);
        const int       n       = goalNum ? nav::followPath(bot, feet, to, corners, maxCorners, partial) : 0;
        if (n < 2)
        {
            return {n < 0 ? -1.f : 0.f, 0.f, 0.f};
        }
        // (a path of maxCorners may be cut short: its length then a lower bound, on in a line to the goal)
        const float len = pathLeft(corners, n, 0, feet) + (n == maxCorners ? glm::length(to - corners[n - 1].at) : 0.f);
        return {partial ? 0.f : 1.f, len, static_cast<float>(n)};
    }
    if (!goalNum)
    {
        b = {};
        return feet;
    }
    if (goalNum != b.goal)
    {
        b      = {};
        b.goal = goalNum;
    }
    if (replan(b.plan, bot, goal, now))
    {
        ++b.serial;
    }
    if (b.plan.state != stateOn)
    {
        b.last = {};
        b.left = 0.f;
        return feet;
    }
    const float stop = (static_cast<int>(goal->v.flags) & FL_CLIENT) ? botStopPlayer : 0.f;
    b.last           = steer(b.steer, b.plan.corners, b.plan.count, b.serial, feet, now, stop);
    b.left           = pathLeft(b.plan.corners, b.plan.count, b.steer.next, feet);
    return b.last.arrived ? feetOf(goal) : b.plan.corners[b.steer.next].at;
}

// ---- vr_nav_follow ----------------------------------------------------------------------------------------------------

void init()
{
    initClient();
    Cmd_AddCommand_ClientCommand("vr_nav_follow_ask", ask_f);
    Cmd_AddCommand_ClientCommand("vr_nav_botpaths", botPaths_f);
}

void serverFrame()
{
    if (!sv.active)
    {
        return;
    }
    const double          now = sv.qcvm.time;
    const progs::ServerVm vm;
    for (int s = 0; s < svs.maxclients && s < maxSlots; ++s)
    {
        Follow& f = readers.get(s).follow;
        if (!f.target && !f.dirty)
        {
            continue;
        }
        if (!playing(s))
        {
            f = {};
            continue;
        }
        sizebuf_t* msg = &svs.clients[s].message;
        const int  ts  = progs::clientSlotOfNum(f.target);
        if (f.target && !playing(ts))
        {
            MSG_WriteByte(msg, svc_print);
            MSG_WriteString(msg, va("vr_nav_follow: %s left: off\n", nameOfNum(f.target)));
            f       = {};
            f.dirty = true;
        }
        bool send = f.dirty;
        if (f.target)
        {
            send = replan(f.plan, svs.clients[s].edict, svs.clients[ts].edict, now) || send;
        }
        if (send)
        {
            writeState(msg, f);
            f.dirty = false;
        }
    }
    serverBotPaths();
}

} // namespace qvr::navfollow
