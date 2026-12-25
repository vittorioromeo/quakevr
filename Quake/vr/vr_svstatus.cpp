#include "vr_limits.hpp"
#include "vr_notectx.hpp"
#include "vr_bench_hosted.hpp"
#include "vr_mptest_hosted.hpp"
#include "vr_netrag_wire.hpp"
// vr_svstatus.cpp -- a dedicated server's status line (MP_PLAN.md, B17): a server with no screen says in its console
// what it runs and who is in, every `vr_sv_status` seconds of real time (0: never) and at once when a player comes or
// goes:
//   status: e1m1 (coop, skill 1) | 2 of 8 players: A 42 ms, B 85 ms | map 0:12:03, up 1:02:03
// `vr_sv_status_now` prints it at once (a listen host too). `status` gives each player's ping as well (host_cmd.c,
// VR_ClientPingMs). The pings are the server's own measure of each player's moves (sv_user.c's ping_times), as the
// scoreboard's `ping`.

#include "gl_model.h"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "vr_box3d.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_nav.hpp"
#include "vr_progs.hpp"
#include "vr_api_host.h"
#include "cvars/vr_cvars_misc_s.hpp"
#include "common.h"
#include "cmd.h"
#include "server.h"
#include "console.h"
#include "vr_svstatus.hpp"
#include "vr_map_publish.h"
#include "vr_menu_server.hpp"
#include "vr_host_status.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"

#include <cstdio>

namespace qvr::svstatus
{
EdictCounts countEdicts()
{
    EdictCounts e;
    const auto& server = sv;
    if (!server.active || !server.qcvm.progs)
    {
        return e;
    }
    progs::ServerVm serverVm;
    e.inUse   = 0;
    e.highest = qcvm->num_edicts;
    e.bytes   = static_cast<za::SizeT>(server.qcvm.num_edicts) * static_cast<za::SizeT>(server.qcvm.edict_size);
    progs::forEachEdict(1,
                        [&](edict_t* ent)
    {
        e.inUse++;
        const char*     classname  = PR_GetString(ent->v.classname);
        const int       modelindex = static_cast<int>(ent->v.modelindex);
        const qmodel_t* model      = modelindex > 0 && modelindex < MAX_MODELS ? server.models[modelindex] : nullptr;
        const char*     modelPath  = modelindex > 0 && modelindex < MAX_MODELS ? server.model_precache[modelindex] : "";
        const auto      info       = model ? modelmeta::get(model) : modelmeta::describePath(modelPath);
        if (!ZA_STRNCMP(classname, "monster_", 8))
        {
            (ent->v.deadflag != 0.f || ent->v.health <= 0.f ? e.corpses : e.monsters)++;
        }
        else if (info.has(modelmeta::Trait::Head))
        {
            e.heads++;
        }
        else if (info.has(modelmeta::Trait::Gib) || info.has(modelmeta::Trait::Limb))
        {
            e.gibs++;
        }
        else if (!ZA_STRCMP(classname, "thrown_weapon"))
        {
            e.thrown++;
        }
        else if (static_cast<int>(ent->v.movetype) == MOVETYPE_FLYMISSILE)
        {
            e.missiles++;
        }
    });
    return e;
}

// A global of the game's while a map runs, or null.
template <typename T>
[[nodiscard]] const T* runningGlobal(const T* global)
{
    return sv.active ? global : nullptr;
}
int arenaWave()
{
    const float* wave = runningGlobal(progs::bindings().arenaWave);
    return wave ? static_cast<int>(*wave) : 0;
}
bool arenaRuns()
{
    const int* manager = runningGlobal(progs::bindings().arenaManager);
    return manager && *manager != 0;
}
[[nodiscard]] HeldBytes heldBytes()
{
    return {nav::geometryBytes(), box3d::meshBytes(), static_cast<za::SizeT>(Host_SaveBufferBytes()), countEdicts().bytes};
}

[[nodiscard]] int freeSlots()
{
    int n = 0;
    for (int i = 0; sv.active && svs.clients && i < svs.maxclients; i++)
    {
        n += svs.clients[i].active ? 0 : 1;
    }
    return n;
}

namespace
{

struct SvstatusState
{
    char   deathnotice[128]{}; // single-player obituary, reset on each life
    double started{-1.0};      // realtime of the first frame with a map running
    double next{0.0};          // realtime of the next periodic line
    int    players{-1};        // the count at the last line (-1: none printed)
};
SvstatusState state;

constexpr int lineLength = 512;

// h:mm:ss
void clock(char* out, za::SizeT size, double seconds)
{
    const int s = seconds > 0.0 ? static_cast<int>(seconds) : 0;
    q_snprintf(out, size, "%d:%02d:%02d", s / 3600, (s / 60) % 60, s % 60);
}

[[nodiscard]] int activePlayers()
{
    int n = 0;
    for (int i = 0; i < svs.maxclients; i++)
    {
        n += svs.clients[i].active ? 1 : 0;
    }
    return n;
}

void print()
{
    char line[lineLength];
    char mode[64];
    if (deathmatch.value != 0.f)
    {
        q_snprintf(mode,
                   sizeof(mode),
                   "deathmatch %g, fraglimit %g, timelimit %g",
                   static_cast<double>(deathmatch.value),
                   static_cast<double>(fraglimit.value),
                   static_cast<double>(timelimit.value));
    }
    else
    {
        q_snprintf(mode,
                   sizeof(mode),
                   "%s, %s",
                   coop.value != 0.f ? "coop" : "single player",
                   Host_SkillName(static_cast<int>(skill.value + 0.5f)));
    }
    int len = q_snprintf(line, sizeof(line), "status: %s (%s) | %d of %d players", sv.name, mode, activePlayers(), svs.maxclients);
    const char* sep = ": ";
    for (int i = 0; i < svs.maxclients && len > 0 && len < lineLength; i++)
    {
        const client_t& c = svs.clients[i];
        if (!c.active)
        {
            continue;
        }
        len += q_snprintf(line + len, sizeof(line) - static_cast<za::SizeT>(len), "%s%s %d ms", sep, c.name, VR_ClientPingMs(i));
        sep = ", ";
    }
    char mapTime[32];
    char upTime[32];
    clock(mapTime, sizeof(mapTime), sv.qcvm.time);
    clock(upTime, sizeof(upTime), state.started >= 0.0 ? realtime - state.started : 0.0);
    if (len > 0 && len < lineLength)
    {
        q_snprintf(line + len, sizeof(line) - static_cast<za::SizeT>(len), " | map %s, up %s", mapTime, upTime);
    }
    Con_Printf("%s\n", line);
}

void now_f()
{
    if (!local().active)
    {
        Con_Printf("vr_sv_status_now: no server running\n");
        return;
    }
    print();
}

} // namespace

} // namespace qvr::svstatus

using namespace qvr;

extern "C" int VR_ClientPingMs(int slot)
{
    if (slot < 0 || slot >= svs.maxclients)
    {
        return 0;
    }
    const client_t& c     = svs.clients[slot];
    float           total = 0.f;
    for (int j = 0; j < NUM_PING_TIMES; j++)
    {
        total += c.ping_times[j];
    }
    return static_cast<int>(total / NUM_PING_TIMES * 1000.f + 0.5f);
}

extern "C" void VR_ServerStatusInit(void)
{
    Cmd_AddCommand("vr_sv_status_now", svstatus::now_f);
}

extern "C" void VR_ServerStatusFrame(void)
{
    svstatus::SvstatusState& st = svstatus::state;
    if (!isDedicated || !svstatus::local().active)
    {
        st.players = -1;
        return;
    }
    if (st.started < 0.0)
    {
        st.started = realtime;
    }
    const double every   = static_cast<double>(vr_sv_status.value);
    const int    players = svstatus::activePlayers();
    if (every > 0.0 && (players != st.players || realtime >= st.next))
    {
        svstatus::print();
        st.next = realtime + every;
    }
    st.players = players;
}

extern "C" void VR_DeathNotice(const char* part, int first)
{
    if (!svstatus::local().singlePlayer())
        return;
    if (first)
        svstatus::state.deathnotice[0] = 0;
    q_strlcat(svstatus::state.deathnotice, part, sizeof(svstatus::state.deathnotice));
}

static int DeathMenuState(int seatIndex, vr_death_state_t* out)
{
    const auto status = svstatus::local();
    if (!status.singlePlayer() || !svs.clients)
        return 0;
    const auto* player = progs::loopbackPlayer(seatIndex);
    if (!player)
        return 0;
    if (player->v.health > 0.f)
        svstatus::state.deathnotice[0] = 0;
    *out = {status.mapTime, player->v.health > 0.f, sv.autoloading != 0, svstatus::state.deathnotice};
    return 1;
}

static int DeathMenuHold(int hold)
{
    PR_SetServerGlobalFloat("vr_death_menu_hold", hold ? 1.f : 0.f);
    if (!hold || !PR_ServerGlobalFloat("vr_death_menu_asked"))
        return 0;
    PR_SetServerGlobalFloat("vr_death_menu_asked", 0.f);
    return 1;
}

static int DeathMenuRespawn(void)
{
    return PR_SetServerGlobalFloat("vr_death_menu_respawn", 1.f);
}

static int DeathMenuRestartQueued(void)
{
    return PR_ServerGlobalFloat("vr_restart_queued") != 0.f;
}

extern "C" void VR_InitHostInfo(void)
{
    menuserver::registerQueries();
    const auto& server = sv;
    svstatus::bind(
        {&svs.maxclients,
         &svs.maxclientslimit,
         server.name,
         server.modelname,
         server.lastsave,
         &server.active,
         &server.paused,
         &server.stands,
         &server.nomonsters,
         &svs.changelevel_issued,
         &server.qcvm.time,
         &server.qcvm.num_edicts,
         &progs::bindings().isVrProgs,
         {svstatus::countEdicts,
          svstatus::heldBytes,
          svstatus::freeSlots,
          svstatus::arenaWave,
          svstatus::arenaRuns,
          limits::serverUsage,
          notectx::describeServer,
          bench::serverCounts,
          mptest::serverStatus,
          mptest::lockstepStatus,
          netrag::startHostedLog},
         {DeathMenuState, DeathMenuHold, DeathMenuRespawn, DeathMenuRestartQueued}});
}
