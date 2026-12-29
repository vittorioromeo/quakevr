#include "vr_agshotmeasure.hpp"
#include "vr_pose_hosts.hpp"
namespace to
{
void test_f(); // (Quake/game/vr_to_test.cpp)
}
namespace mpblade
{
void test_f();
}
namespace achieve
{
void test_f(); // (Quake/game/vr_achieve_test.cpp)
}

namespace qvr::actor
{
extern const Tools tools;
}
namespace qvr::disarmviz
{
extern const Tools tools;
}
namespace qvr::hitmodel::detail
{
extern const Tools tools;
}
namespace qvr::held
{
extern const Queries queries;
}
namespace qvr::handobs
{
extern const Queries queries;
}
namespace qvr::armourstudio::hosted
{
extern const Subject subject;
}
namespace qvr::posestudio::pages::hosted
{
extern const Subject subject;
}
namespace qvr::flatkick
{
extern const Host operations;
}
namespace qvr::flatlegsweep
{
extern const Host operations;
}
namespace qvr::flatpress::detail
{
extern const Host operations;
void              testInit();
} // namespace qvr::flatpress::detail
namespace qvr::avatarhost
{
extern const Host operations;
}
namespace qvr::weight
{
extern const Host operations;
}
namespace qvr::view::observations
{
extern const Host operations;
}
namespace qvr::wounds
{
extern const Host operations;
}
namespace qvr::beastarmour::layout
{
extern const Host operations;
}
namespace qvr::modelcollide
{
extern const Host operations;
}
namespace qvr::weight
{
void registerDiagCommands();
}
#include "vr_mptest_hosted.hpp"
#include "q_types.h"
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
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "vr_protocol.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "vr_api_host.h"
#include "vr_api_proto.h"
#include "vr_box3d.hpp"
#include "vr_geom.hpp"
#include "vr_mpavatar.hpp"
#include "vr_netmove_server.hpp"
#include "vr_netsnap_server.hpp"
#include "vr_progs.hpp"
#include "vr_shared_world.hpp"
#include "vr_svstatus.hpp"
#include "vr_prefs_wire.hpp"
#include "vr_heldpose_wire.hpp"
#include "vr_lagcomp.hpp"
#include "vr_mpavatar_cal.hpp"
#include "vr_playercolour.hpp"
#include "vr_playerscheme.hpp"
#include "vr_moveguard.hpp"
#include "vr_predict_internal.hpp"
#include "vr_server.hpp"
#include "vr_armrun.hpp"
#include "Zancle/Base/Memchr.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include <stdio.h>

namespace
{
// The harness's lockstep (vr_mp_lockstep, MP_PLAN B14b). Server: whether this frame steps the world, the steps since
// the map's load (its clock going back: a new map), the step whose hold was printed. Client: frames that waited.
struct Lockstep
{
    bool    stepping{true};
    za::U64 step{0};
    double  lastTime{0.0};
    za::U64 heldPrinted{~0ull};
    bool    greeted[MAX_SCOREBOARD]{}; // (B14e) the server: sent his one datagram since he came in (the next at a step)
};
// seat-shared: the MP tests' own
Lockstep lockstep;
// (B13) vr_mp_edicts: the server's edicts in use and the most common classnames ("mp_edicts: used=N of M top: class=n
// ..."): what piles up in a long game (mp_soak).
void edicts_f()
{
    if (!sv.active)
    {
        return;
    }
    const qvr::progs::ServerVm vm;
    constexpr int              maxKinds = 256;
    struct Kind
    {
        const char* name;
        int         n;
    };
    za::Vector<Kind> kinds;
    int              used = 0, gibs = 0;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free)
        {
            continue;
        }
        used++;
        gibs += qvr::progs::fieldFloatOr(e, qvr::progs::fields().vr_gib, 0.f) != 0.f ? 1 : 0; // (B13b: deathmatch's cap)
        const char* name = PR_GetString(e->v.classname);
        Kind*       k    = nullptr;
        for (Kind& c : kinds)
        {
            if (!ZA_STRCMP(c.name, name))
            {
                k = &c;
                break;
            }
        }
        if (k)
        {
            k->n++;
        }
        else if (static_cast<int>(kinds.size()) < maxKinds)
        {
            kinds.pushBack(Kind{name, 1});
        }
    }
    Con_Printf("mp_edicts: used=%d of %d gibs=%d top:", used, qcvm->max_edicts, gibs);
    for (int shown = 0; shown < 12; shown++)
    {
        Kind* best = nullptr;
        for (Kind& c : kinds)
        {
            if (c.n > 0 && (!best || c.n > best->n))
            {
                best = &c;
            }
        }
        if (!best)
        {
            break;
        }
        Con_Printf(" %s=%d", best->name[0] ? best->name : "(none)", best->n);
        best->n = -best->n;
    }
    Con_Printf("\n");
    int bodies = 0, awake = 0, contacts = 0;
    qvr::box3d::profileCounts(bodies, awake, contacts);
    qvr::box3d::AwakeKinds k;
    qvr::box3d::profileAwakeKinds(k);
    Con_Printf(
        "mp_box3d: bodies=%d awake=%d contacts=%d ragdolls_living=%d ragdolls_dead=%d rag_living_awake=%d "
        "rag_dead_awake=%d gibs_awake=%d props_awake=%d other_awake=%d\n",
        bodies,
        awake,
        contacts,
        k.ragdollsLiving,
        k.ragdollsDead,
        k.ragLivingAwake,
        k.ragDeadAwake,
        k.gibsAwake,
        k.propsAwake,
        k.otherAwake);
    qvr::box3d::printMemory("mp_box3dmem"); // (B21: the soak's Box3D memory)
}
// The lockstep's players: the clients in the game that send moves (a bot has no connection; a listen host's own client
// sends none: the lockstep is a dedicated server's).
[[nodiscard]] bool lockstepPlayer(const client_t& c)
{
    return c.active && c.spawned && c.netconnection;
}


} // namespace
namespace
{
// (B13) vr_mp_after <seconds> <label>: "mp_after: t=<ms> <label>" once the server's game time has gone that far (the
// soak's window: a counted stretch of the server's frames, whatever their wall-clock pace).
struct After
{
    bool   pending{false};
    double at{0.0};
    char   label[64]{};
};
qvr::seat::SharedWorld<After, qvr::seat::Replication::Authoritative> pendingAfter{"mp test waypoint"};

void after_f()
{
    if (Cmd_Argc() < 3 || !qvr::svstatus::local().active)
    {
        Con_Printf("vr_mp_after <seconds> <label>: a server's\n");
        return;
    }
    auto& after   = pendingAfter.get();
    after.pending = true;
    after.at      = qvr::svstatus::local().mapTime + Q_atof(Cmd_Argv(1));
    q_strlcpy(after.label, Cmd_Argv(2), sizeof(after.label));
}


void dedicatedStatus()
{
    const auto host = qvr::svstatus::local();
    Con_Printf("mp_status: t=%lld dedicated=1 server=%d clients=%d connected=0 map=- self=0 intermission=0 health=0 menu=0 kills=0 stale_events=0\n",
               qvr::mptest::wallMs(),
               host.active ? 1 : 0,
               host.active ? host.capacity : 0);
    qvr::mptest::serverStatus();
}

void dedicatedAvatars()
{
    qvr::mpavatar::calibration::printHosted();
    qvr::mpavatar::calibration::printSlots();
    Con_Printf("mp_avatars: done\n");
}

void dedicatedMark()
{
    Con_Printf("mp_mark: t=%lld %s org=0.0 0.0 0.0\n", qvr::mptest::wallMs(), Cmd_Argc() > 1 ? Cmd_Args() : "");
}
} // namespace

extern "C" void VR_MpTestInit(void)
{
    qvr::mptest::initInbox();
    qvr::predict::initMoveTrace();
    Cmd_AddCommand("vr_mp_after", after_f);
#ifndef QVR_NO_TESTS
    Cmd_AddCommand("vr_msgto_test", to::test_f);
    Cmd_AddCommand("vr_mp_blade", mpblade::test_f);
    Cmd_AddCommand("vr_achievements_test", achieve::test_f);
#endif
    if (isDedicated)
    {
        Cmd_AddCommand("vr_mp_status", dedicatedStatus);
        Cmd_AddCommand("vr_mp_avatars", dedicatedAvatars);
        Cmd_AddCommand("vr_mp_prefs", qvr::clientprefs::printReceived);
        Cmd_AddCommand("vr_mp_drawn", qvr::heldpose::printServer);
        Cmd_AddCommand("vr_mp_mark", dedicatedMark);
        Cmd_AddCommand("vr_mp_lockstep_status", qvr::mptest::lockstepStatus);
    }
    // Register the network commands even on hosts that never initialize a local view.
    qvr::lagcomp::init();
    static constexpr qvr::localpose::Hosts
        hosts{qvr::actor::tools,
              qvr::disarmviz::tools,
              qvr::hitmodel::detail::tools,
              qvr::held::queries,
              qvr::handobs::queries,
              qvr::armourstudio::hosted::subject,
              qvr::posestudio::pages::hosted::subject,
              qvr::flatkick::operations,
              qvr::flatlegsweep::operations,
              qvr::flatpress::detail::operations,
              qvr::avatarhost::operations,
              qvr::weight::operations,
              qvr::view::observations::operations,
              qvr::wounds::operations,
              qvr::beastarmour::layout::operations,
              qvr::modelcollide::operations};
    qvr::localpose::attach(hosts);
    qvr::flatpress::detail::testInit();
    qvr::agshotmeasure::registerCommands();
    qvr::weight::registerDiagCommands();
    qvr::clientprefs::serverCommands();
    qvr::heldpose::serverCommands();
    qvr::playercolour::registerHue();
    qvr::playerscheme::init();
    Cmd_AddCommand_ClientCommand("vr_avatarcal", qvr::mpavatar::calibration::avatarcal_f);
    Cmd_AddCommand("vr_mp_edicts", edicts_f); // (B13)
    qvr::netsnap::init();                     // vr_netsnap_selftest
    qvr::moveguard::init();                   // vr_moveguard_selftest
}
extern "C" void VR_MpTestFrame(void)
{
    qvr::mptest::pollInbox();
    auto& after = pendingAfter.get();
    if (!after.pending)
    {
        return;
    }
    const auto host = qvr::svstatus::local();
    if (host.active && host.mapTime >= after.at)
    {
        after.pending = false;
        Con_Printf("mp_after: t=%lld %s sv_time=%.3f\n", qvr::mptest::wallMs(), after.label, host.mapTime);
    }
}

namespace qvr::mptest
{
void serverStatus()
{
    if (sv.active)
    {
        int spawned = 0;
        for (int i = 0; i < svs.maxclients; i++)
        {
            const client_t& c = svs.clients[i];
            if (!c.active)
            {
                continue;
            }
            spawned += c.spawned ? 1 : 0;
            const float* o = c.edict ? c.edict->v.origin : vec3_origin;
            // (inv: his health, armour, items, shells, nails, rockets, cells and weapon: the coop campaign's checks, B4)
            const entvars_t* v = c.edict ? &c.edict->v : nullptr;
            // (moves: how the server has him move, as his avatar tells the others: mpavatar::movesByte, B5b; merged: his
            // moves that came in a frame with one of his already, server::mergedMoves, B5d)
            // (run, lost, recovered, undecodable, bytes: a remote client's QVR_CLC_MOVES as the server read them, B7)
            const qvr::netmove::ServerCounts nm = qvr::netmove::serverCounts(i);
            // (B19: the move buffer's ticks running one, more, none; the moves left waiting after them, summed)
            Con_Printf(
                "mp_netmoves: slot=%d run=%d lost=%d recovered=%d undecodable=%d bytes=%lld tick_one=%d tick_more=%d "
                "tick_none=%d wait_sum=%lld tick_gap=%d depth=%d depth_max=%d spread_max=%d presses=%d presses_late=%d\n",
                i,
                nm.run,
                nm.lost,
                nm.recovered,
                nm.undecodable,
                nm.bytes,
                nm.ticksOne,
                nm.ticksMore,
                nm.ticksNone,
                nm.waitSum,
                nm.ticksGap,
                nm.depth,
                nm.depthMax,
                nm.spreadMax, // (B20: the gap waits, the depth)
                nm.presses,
                nm.pressesLate); // (his presses run, those of a move that never came)
            // (sent, full, delta, cut, bytes: his snapshots, whole or against the one he acknowledged; B7b)
            const qvr::netsnap::ServerCounts ns = qvr::netsnap::serverCounts(i);
            // (B12: his rate, the changed records that waited for it and the snapshots with any)
            // (B12c: the cosmetic fragments' entries' bytes and their records that waited for their budget)
            Con_Printf(
                "mp_netsnap: slot=%d sent=%d full=%d delta=%d cut=%d bytes=%lld seq=%u acked=%u rate=%d waited=%lld "
                "waitframes=%d cosmetic=%lld cwaited=%lld rwaited=%lld\n",
                i,
                ns.sent,
                ns.full,
                ns.delta,
                ns.cut,
                ns.bytes,
                ns.seq,
                ns.acked,
                ns.rate,
                ns.waited,
                ns.waitFrames,
                ns.cosmeticBytes,
                ns.cosmeticWaited,
                ns.ragWaited); // (ragsync2: the ragdolls' records among them)
            // (then his main hand's gun's magazine: its weapon record's .wi_clip; B8h, rounds loaded by hand)
            const qvr::progs::FieldOffsets& pf   = qvr::progs::fields();
            int                             clip = 0;
            if (c.edict && pf.weaponinst >= 0 && pf.wi_clip >= 0)
            {
                const int ref    = qvr::progs::fieldInt(c.edict, pf.weaponinst);
                const int stride = sv.qcvm.edict_size;
                auto* inst = ref > 0 && stride > 0 && ref % stride == 0 ? qvr::progs::edictAt(ref / stride) : nullptr;
                clip = inst && !inst->free ? static_cast<int>(qvr::progs::fieldFloatOr(inst, pf.wi_clip, 0.f)) : 0;
            }
            Con_Printf(
                "mp_client: slot=%d name=\"%s\" spawned=%d org=%.1f %.1f %.1f inv=%d,%d,%d,%d,%d,%d,%d,%d,%d moves=%d "
                "merged=%d impulses=%d forward=%.1f attack=%d flat=%d stroke=%d\n",
                i,
                c.name,
                c.spawned ? 1 : 0,
                o[0],
                o[1],
                o[2],
                v ? static_cast<int>(v->health) : 0,
                v ? static_cast<int>(v->armorvalue) : 0,
                v ? static_cast<int>(v->items) : 0,
                v ? static_cast<int>(v->ammo_shells) : 0,
                v ? static_cast<int>(v->ammo_nails) : 0,
                v ? static_cast<int>(v->ammo_rockets) : 0,
                v ? static_cast<int>(v->ammo_cells) : 0,
                v ? static_cast<int>(v->weapon) : 0,
                clip,
                c.edict ? qvr::mpavatar::movesByte(c.edict, false) : 0,
                qvr::server::mergedMoves(i),
                qvr::server::impulsesRun(i),
                c.cmd.forwardmove,
                v && v->button0 ? 1 : 0,
                c.edict && qvr::progs::fieldFloatOr(c.edict, pf.vr_flatscreen, 0.f) != 0.f ? 1 : 0,
                !c.edict || !qvr::armrun::runningArms(c.edict) ? 0
                : qvr::armrun::armsInTurn(c.edict)             ? 2
                                                               : 1);
            // (his own values held to a body's bounds, MP_DESIGN P2-6: vr_moveguard.hpp; an honest player's all 0)
            const qvr::moveguard::Counts g = qvr::moveguard::counts(i);
            Con_Printf("mp_guard: slot=%d moves=%d places=%d speeds=%d walks=%d fists=%d spots=%d rewinds=%d\n",
                       i,
                       g.moves,
                       g.places,
                       g.speeds,
                       g.walks,
                       g.fists,
                       g.spots,
                       g.rewinds);
            // (his string commands' budget, VR_ClientCommandBudget: an honest player's dropped 0)
            const qvr::server::CommandCounts cc = qvr::server::commandCounts(i);
            Con_Printf("mp_cmds: slot=%d used=%d dropped=%d least=%d\n", i, cc.used, cc.dropped, cc.least);
        }
        // (own: this game's own player's entity, loopback player, 0 none; ownslot: the command seat connection, -1
        // none: the host's own client in slot 0 whatever a loaded coop save holds, REVIEW_MP_2026-11-18 finding 3)

        const int slot = qvr::progs::clientSlot(qvr::progs::loopbackPlayer(Cmd_LocalSeat()));
        Con_Printf("mp_server: map=%s spawned=%d time=%.3f own=%d ownslot=%d\n",
                   sv.name,
                   spawned,
                   sv.qcvm.time,

                   slot + 1,
                   qvr::seat::serverSlot(Cmd_LocalSeat())); // (time: the game's clock)
    }
}
void lockstepStatus()
{
    if (sv.active)
    {
        int in = 0;
        for (int i = 0; i < svs.maxclients; i++)
        {
            if (lockstepPlayer(svs.clients[i]))
            {
                in++;
                Con_Printf("mp_lockstep_slot: slot=%d last=%u next=%d\n",
                           i,
                           qvr::netmove::serverLast(i),
                           qvr::netmove::serverHasNext(i) ? 1 : 0);
            }
        }
        Con_Printf("mp_lockstep: step=%llu held=%d in=%d time=%.4f\n",
                   static_cast<unsigned long long>(lockstep.step),
                   lockstep.stepping ? 0 : 1,
                   in,
                   sv.qcvm.time);
    }
}
} // namespace qvr::mptest
extern "C" void VR_LockstepFrameBegin(void)
{
    Lockstep& l    = lockstep;
    const int want = static_cast<int>(qvr::vr_mp_lockstep.value);
    l.stepping     = true;
    if (want <= 0 || !sv.active)
    {
        return;
    }
    if (sv.qcvm.time < l.lastTime)
    {
        l.step        = 0; // (a new map)
        l.heldPrinted = ~0ull;
    }
    l.lastTime = sv.qcvm.time;
    int  in    = 0;
    bool ready = true;
    for (int i = 0; i < svs.maxclients; i++)
    {
        client_t& c = svs.clients[i];
        if (i < MAX_SCOREBOARD && !(c.active && c.spawned))
        {
            l.greeted[i] = false;
        }
        if (lockstepPlayer(c))
        {
            in++;
            // (B14e) his next move read, and every reliable message sent him acknowledged: a step's reliable messages
            // go right after its datagram, so he reads them before the next step's, every run
            ready = ready && qvr::netmove::serverHasNext(i) && c.message.cursize == 0 &&
                    VR_ReliableBacklogBytes(i) == 0 && NET_CanSendMessage(c.netconnection);
        }
    }
    const za::U64 until = static_cast<za::U64>(q_max(qvr::vr_mp_lockstep_until.value, 0.f));
    if (in >= want && until != 0 && l.step >= until)
    {
        l.stepping = false;
        if (l.heldPrinted != l.step)
        {
            l.heldPrinted = l.step;
            Con_Printf("mp_lockstep: held step=%llu time=%.4f\n", static_cast<unsigned long long>(l.step), sv.qcvm.time);
        }
        return;
    }
    l.stepping = in >= want && ready;
    l.step += l.stepping ? 1 : 0;
}

extern "C" int VR_LockstepHolds(void)
{
    return qvr::vr_mp_lockstep.value >= 1.f && sv.active && !lockstep.stepping ? 1 : 0;
}

extern "C" int VR_LockstepSkipsDatagram(int slot)
{
    if (lockstep.stepping || slot < 0 || slot >= MAX_SCOREBOARD || !lockstepPlayer(svs.clients[slot]))
    {
        return 0;
    }
    if (!lockstep.greeted[slot])
    {
        lockstep.greeted[slot] = true; // (his first: its entities end his signon)
        return 0;
    }
    return 1;
}
