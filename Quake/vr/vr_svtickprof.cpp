// vr_svtickprof.cpp -- the server tick's profiler (vr_svtickprof.h): where Host_ServerFrame's time goes, by part. Each
// part (an engine phase, SV_Move, SV_LinkEdict, a builtin, a game function the engine calls or a builtin the game
// calls) adds its calls, its own time (its nested parts' taken off) and its inclusive time (outermost calls only), so
// the own times add up to the tick's. Ticks are the TSC on x86, the virtual counter on AArch64 (vr_findradius.cpp's
// clock), turned into time against the wall clock over the window. The profiler's own reads add to the parent parts.
//
// vr_svtickprof start | stop | print [rows] | max [rows] | reset (Debug > Profiling and Memory). max: by each part's
// longest single call (its own time): a one-tick hitch the per-tick averages hide (geomodquest4).

#include "vr_progs.hpp" // (first: glm before quakedef.h's macros; progs::ServerVm)
#include "vr_svtickprof.h"
#include "q_types.h"
#include "sys.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"

#if defined(_MSC_VER) && !defined(__clang__)
    #include <intrin.h>
#elif !defined(__x86_64__) && !defined(__i386__) && !defined(__aarch64__)
    #include <time.h>
#endif

extern "C"
{
    int vr_svprof_on = 0; // seat-shared: the server's profiler (one server)
}

namespace
{

unsigned long long ticks()
{
#if defined(_MSC_VER) && !defined(__clang__)
    return __rdtsc();
#elif defined(__x86_64__) || defined(__i386__)
    return __builtin_ia32_rdtsc();
#elif defined(__aarch64__)
    unsigned long long v;
    __asm__ volatile("mrs %0, cntvct_el0" : "=r"(v));
    return v;
#else
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<unsigned long long>(ts.tv_sec) * 1000000000ull + static_cast<unsigned long long>(ts.tv_nsec);
#endif
}

constexpr const char* engineNames[SVP_COUNT] = {
    "tick (own)",
    "VR_ServerFrameBegin",
    "SV_RunClients (own)",
    "SV_Physics_Client (own)",
    "SV_Physics loop (own)",
    "VR_PhysicsEntityBegin/End",
    "movetype push (own)",
    "movetype step (own)",
    "movetype toss (own)",
    "movetype none/noclip (own)",
    "VR_MonsterHealth_Frame",
    "VR_Footsteps_Frame",
    "VR_PhysicsFrameEnd (Box3D)",
    "VR_ServerFrameEnd",
    "SV_SendClientMessages",
    "SV_Move (trace)",
    "SV_LinkEdict (own)",
    "SV_TouchLinks (own)",
    "bi traceline (own)",
    "bi tracebox (own)",
    "bi findradius",
    "bi walkmove (own)",
    "bi movetogoal (own)",
    "bi droptofloor (own)",
    "bi checkbottom (own)",
    "bi pointcontents",
    "bi setorigin (own)",
    "bi setmodel (own)",
    "bi find",
    "bi spawn",
    "bi remove (own)",
};

struct Slot
{
    long long          calls{0};
    unsigned long long own{0}, inclusive{0};
    unsigned long long maxOwn{0}; // its longest single call's own time
    int                open{0};   // calls of it on the stack (inclusive time at the outermost)
};
struct Open
{
    int                slot;
    unsigned long long start, nested;
};
constexpr int maxDepth = 256;
constexpr int maxNamed = 128; // VR_SvProfNamed's parts (a game function's own pieces)
struct Edge
{
    long long          calls{0};
    unsigned long long inclusive{0};
};

// The window's state (the main thread: the server runs there).
struct State
{
    za::Vector<Slot> slots; // SVP_COUNT engine parts, the server progs' functions by number, then the named parts
    int              functionSlots{0};  // the progs' functions' slots
    const char*      named[maxNamed]{}; // the named parts (string literals: kept over resets)
    int              namedCount{0};
    ankerl::unordered_dense::map<unsigned long long, Edge> edges; // (caller << 32 | part): the part's calls from it
    Open                                                   stack[maxDepth];
    int depth{0}, lost{0}, overflow{0}; // overflow: pushes past maxDepth not on the stack (their pops pop nothing)
    long long          ticksRun{0};
    unsigned long long cycles0{0}, cycles{0};
    double             seconds0{0.}, seconds{0.};
};
State state; // seat-shared: the server's tick (one server)

void reset()
{
    state.slots.clear();
    const int functions = sv.qcvm.progs ? sv.qcvm.progs->numfunctions : 0;
    state.functionSlots = functions > 4096 ? functions : 4096;
    state.slots.resize(static_cast<za::SizeT>(SVP_COUNT + state.functionSlots + maxNamed));
    state.edges.clear();
    state.depth    = 0;
    state.overflow = 0;
    state.lost     = 0;
    state.ticksRun = 0;
    state.cycles   = 0;
    state.seconds  = 0.;
    state.cycles0  = ticks();
    state.seconds0 = Sys_DoubleTime();
}

void stopClock()
{
    if (!vr_svprof_on)
        return;
    state.cycles += ticks() - state.cycles0;
    state.seconds += Sys_DoubleTime() - state.seconds0;
}

const char* slotName(int i, char (&buffer)[48])
{
    if (i < SVP_COUNT)
        return engineNames[i];
    const int fnum = i - SVP_COUNT;
    if (fnum >= state.functionSlots)
        return fnum - state.functionSlots < state.namedCount ? state.named[fnum - state.functionSlots] : "?";
    if (!sv.qcvm.progs || fnum >= sv.qcvm.progs->numfunctions)
    {
        q_snprintf(buffer, sizeof(buffer), "function #%d", fnum);
        return buffer;
    }
    const dfunction_t& f    = sv.qcvm.functions[fnum];
    const char*        name = f.s_name ? PR_GetString(f.s_name) : nullptr;
    if (f.first_statement < 0 && (!name || !*name))
        for (int j = 0; j < pr_numbuiltindefs; j++)
            if (pr_builtindefs[j].number == -f.first_statement)
                name = pr_builtindefs[j].name;
    q_snprintf(buffer, sizeof(buffer), "%s %s", f.first_statement < 0 ? "bi" : "fn", name && *name ? name : "?");
    return buffer;
}

void print(int rows, int callerRows, bool byMax = false)
{
    const unsigned long long cycles  = state.cycles + (vr_svprof_on ? ticks() - state.cycles0 : 0);
    const double             seconds = state.seconds + (vr_svprof_on ? Sys_DoubleTime() - state.seconds0 : 0.);
    if (vr_svprof_on)
    {
        state.cycles0  = ticks();
        state.seconds0 = Sys_DoubleTime();
        state.cycles   = cycles;
        state.seconds  = seconds;
    }
    const double    msPerCycle = cycles ? seconds * 1e3 / static_cast<double>(cycles) : 0.;
    const double    n          = state.ticksRun > 0 ? static_cast<double>(state.ticksRun) : 1.;
    za::Vector<int> order;
    double          total = 0.;
    for (int i = 0; i < static_cast<int>(state.slots.size()); i++)
        if (state.slots[i].calls)
        {
            order.pushBack(i);
            total += static_cast<double>(state.slots[i].own);
        }
    za::quickSort(order.data(), order.data() + order.size(), [byMax](int a, int b) {
        return byMax ? state.slots[a].maxOwn > state.slots[b].maxOwn : state.slots[a].own > state.slots[b].own;
    });
    const qvr::progs::ServerVm vm; // (the names are the server progs')
    Con_Printf("svtickprof: %lld ticks, %.4f ms/tick own total, %d lost\n",
               state.ticksRun,
               total * msPerCycle / n,
               state.lost);
    Con_Printf("svtickprof: own ms/tick | incl ms/tick | calls/tick | own us/call | max own ms | part\n");
    const int count = static_cast<int>(order.size());
    for (int k = 0; k < count && k < rows; k++)
    {
        const Slot& s = state.slots[order[k]];
        char        buffer[48];
        Con_Printf("svtickprof: %.4f | %.4f | %.2f | %.3f | %.3f | %s\n",
                   static_cast<double>(s.own) * msPerCycle / n,
                   static_cast<double>(s.inclusive) * msPerCycle / n,
                   static_cast<double>(s.calls) / n,
                   static_cast<double>(s.own) * msPerCycle * 1e3 / static_cast<double>(s.calls),
                   static_cast<double>(s.maxOwn) * msPerCycle,
                   slotName(order[k], buffer));
    }
    // the costliest parts' callers (by the inclusive time of their calls from each)
    za::Vector<unsigned long long> keys;
    for (int k = 0; k < count && k < callerRows; k++)
    {
        keys.clear();
        for (const auto& [key, e] : state.edges)
            if (static_cast<int>(key & 0xffffffffull) == order[k])
                keys.pushBack(key);
        za::quickSort(keys.data(), keys.data() + keys.size(), [](unsigned long long a, unsigned long long b) {
            return state.edges[a].inclusive > state.edges[b].inclusive;
        });
        char buffer[48];
        Con_Printf("svtickprof callers of %s:\n", slotName(order[k], buffer));
        for (int j = 0; j < static_cast<int>(keys.size()) && j < 6; j++)
        {
            const Edge& e = state.edges[keys[j]];
            Con_Printf("svtickprof   %.4f ms/tick, %.2f calls/tick from %s\n",
                       static_cast<double>(e.inclusive) * msPerCycle / n,
                       static_cast<double>(e.calls) / n,
                       slotName(static_cast<int>(keys[j] >> 32), buffer));
        }
    }
}

void command()
{
    const char* a = Cmd_Argc() > 1 ? Cmd_Argv(1) : "print";
    if (!q_strcasecmp(a, "start"))
    {
        reset();
        vr_svprof_on = 1;
        Con_Printf("svtickprof: started\n");
    }
    else if (!q_strcasecmp(a, "stop"))
    {
        stopClock();
        vr_svprof_on = 0;
        Con_Printf("svtickprof: stopped\n");
    }
    else if (!q_strcasecmp(a, "reset"))
        reset();
    else if (!q_strcasecmp(a, "max"))
        print(Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 40, Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 12, true);
    else
        print(Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 40, Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 12);
}

} // namespace

extern "C"
{

    void VR_SvProfPush(int slot)
    {
        if (slot == SVP_TICK)
        {
            while (state.depth > 0) // (a Host_Error left the last tick's parts open)
                state.slots[state.stack[--state.depth].slot].open--;
            state.overflow = 0;
            state.ticksRun++;
        }
        if (state.depth >= maxDepth || slot < 0 || slot >= static_cast<int>(state.slots.size()))
        {
            state.lost++;
            slot = SVP_TICK;
        }
        if (state.depth >= maxDepth)
        {
            state.overflow++; // (its pop pops nothing, not the part below it)
            return;
        }
        state.stack[state.depth++] = {slot, ticks(), 0};
        state.slots[slot].open++;
    }

    void VR_SvProfPushFn(int fnum)
    {
        // (a function past the slots sized at start, a larger progs loaded since: lost, not a named part's slot)
        VR_SvProfPush(fnum >= 0 && fnum < state.functionSlots ? SVP_COUNT + fnum : -1);
    }

    void VR_SvProfPop(void)
    {
        if (state.overflow > 0)
        {
            state.overflow--;
            return;
        }
        if (state.depth <= 0)
            return;
        const unsigned long long now     = ticks();
        const Open&              o       = state.stack[--state.depth];
        const unsigned long long elapsed = now - o.start;
        Slot&                    s       = state.slots[o.slot];
        s.calls++;
        const unsigned long long own = elapsed - (o.nested < elapsed ? o.nested : elapsed);
        s.own += own;
        s.maxOwn = own > s.maxOwn ? own : s.maxOwn;
        if (--s.open == 0)
            s.inclusive += elapsed;
        if (state.depth > 0)
        {
            Open& parent = state.stack[state.depth - 1];
            parent.nested += elapsed;
            Edge& e = state.edges[static_cast<unsigned long long>(parent.slot) << 32 | static_cast<unsigned>(o.slot)];
            e.calls++;
            e.inclusive += elapsed;
        }
    }

    int VR_SvProfNamed(const char* name)
    {
        for (int k = 0; k < state.namedCount; k++)
            if (state.named[k] == name)
                return SVP_COUNT + state.functionSlots + k;
        if (state.namedCount >= maxNamed)
            return -1;
        state.named[state.namedCount] = name;
        return SVP_COUNT + state.functionSlots + state.namedCount++;
    }

    void VR_SvProfRegister(void)
    {
        Cmd_AddCommand("vr_svtickprof", command);
    }
}
