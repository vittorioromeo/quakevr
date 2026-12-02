// vr_toolact.cpp -- the toolgun's one sync path (vr_toolact.hpp; docs/vr-port/TOOLGUN.md, "Sync: tool actions"): the
// ops' table, the dispatch (the server's), the wire (a seat's actions as "vr_toolact" client commands), the counters
// and the run-time check of the tables.

#include "vr_toolact.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "vr_client.hpp"
#include "vr_progs.hpp"
#include "vr_strings.hpp"
#include "vr_testkit.hpp"
#include "vr_toolgun.hpp"
#include "vr_weapon_ids.h"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::toolact
{
namespace
{

using ServeFn = Result (*)(const Action&);

struct Entry
{
    Op          op;
    const char* name;
    ServeFn     serve;
};

// clang-format off
constexpr Entry entries[] = {
    {Op::Spawn,       "spawn",        &serve::spawn},
    {Op::Remove,      "remove",       &serve::remove},
    {Op::DragStart,   "drag_start",   &serve::dragStart},
    {Op::DragMove,    "drag_move",    &serve::dragMove},
    {Op::DragEnd,     "drag_end",     &serve::dragEnd},
    {Op::Scale,       "scale",        &serve::scale},
    {Op::Joint,       "joint",        &serve::joint},
    {Op::Unjoin,      "unjoin",       &serve::unjoin},
    {Op::BrushCreate, "brush_create", &serve::brushCreate},
    {Op::BrushChange, "brush_change", &serve::brushChange},
    {Op::BrushRemove, "brush_remove", &serve::brushRemove},
};
// clang-format on
constexpr int opCount = static_cast<int>(Op::Count);
static_assert(sizeof(entries) / sizeof(entries[0]) == opCount, "every tool action has its serve function (vr_toolact.hpp)");

[[nodiscard]] constexpr bool entriesInOrder()
{
    for (int i = 0; i < opCount; i++)
    {
        if (static_cast<int>(entries[i].op) != i)
        {
            return false;
        }
    }
    return true;
}
static_assert(entriesInOrder(), "vr_toolact.cpp's entries in Op's order");

// The server's dispatch in progress (seat-shared: the server's, one dispatch at a time) and the counters (seat-shared:
// the process's, read by the tests and vr_toolact_stats).
struct Dispatch
{
    edict_t* actor{nullptr};
    int      depth{0};
};
// seat-shared: the server's dispatch (one at a time)
Dispatch dispatchNow;

struct Counters
{
    int  served[opCount]{};
    int  refused{0};
    int  sent{0};
    int  outside{0};
    bool wire{false}; // vr_toolact_wire: a local seat's actions over the wire too (the wire's own test)
    bool saidOutside{false};
};
// seat-shared: the process's counters (the tests, vr_toolact_stats)
Counters counters;

constexpr int numberCount = 27; // (the numbers on the wire, in this order: numbers())

void numbers(const Action& a, float (&out)[numberCount])
{
    int n    = 0;
    out[n++] = static_cast<float>(a.num);
    out[n++] = static_cast<float>(a.num2);
    out[n++] = static_cast<float>(a.kind);
    out[n++] = static_cast<float>(a.flags);
    for (const glm::vec3* v : {&a.a, &a.b, &a.c, &a.d})
    {
        for (int k = 0; k < 3; k++)
        {
            out[n++] = (*v)[k];
        }
    }
    out[n++] = a.value;
    out[n++] = a.value2;
    out[n++] = a.weaponFlags;
    out[n++] = a.distance;
    out[n++] = a.range;
    for (const float f : a.armour)
    {
        out[n++] = f;
    }
}

void fromNumbers(Action& a, const float (&in)[numberCount])
{
    int n   = 0;
    a.num   = static_cast<int>(in[n++]);
    a.num2  = static_cast<int>(in[n++]);
    a.kind  = static_cast<int>(in[n++]);
    a.flags = static_cast<int>(in[n++]);
    for (glm::vec3* v : {&a.a, &a.b, &a.c, &a.d})
    {
        for (int k = 0; k < 3; k++)
        {
            (*v)[k] = in[n++];
        }
    }
    a.value       = in[n++];
    a.value2      = in[n++];
    a.weaponFlags = in[n++];
    a.distance    = in[n++];
    a.range       = in[n++];
    for (float& f : a.armour)
    {
        f = in[n++];
    }
}

[[nodiscard]] bool holdsToolgun(edict_t* p)
{
    if (!p || p->free || p->v.health <= 0.f)
    {
        return false;
    }
    return static_cast<int>(p->v.weapon) == toolgun::weaponId ||
           static_cast<int>(progs::fieldFloatOr(p, progs::fields().weapon2, 0.f)) == toolgun::weaponId;
}

// The one door: an action served for `actor` (trusted: the host's own, no toolgun needed).
Result dispatch(const Action& a, edict_t* actor, bool trusted)
{
    const int op = static_cast<int>(a.op);
    if (!sv.active || op < 0 || op >= opCount)
    {
        counters.refused++;
        return {};
    }
    if (!trusted && !holdsToolgun(actor))
    {
        counters.refused++;
        Con_DPrintf("toolact: %s refused (the player holds no toolgun)\n", entries[op].name);
        return {};
    }
    const progs::ServerVm vm;
    Dispatch              saved = dispatchNow;
    dispatchNow.actor           = actor;
    dispatchNow.depth++;
    const Result r = entries[op].serve(a);
    dispatchNow    = saved;
    if (r.ok)
    {
        counters.served[op]++;
    }
    return r;
}

// The action as a client command (false: it does not fit in `size`).
bool wireText(const Action& a, char* out, int size)
{
    float v[numberCount];
    numbers(a, v);
    int used = numberCount;
    while (used > 0 && v[used - 1] == 0.f)
    {
        used--;
    }
    za::String s;
    strings::appendf(s, "vr_toolact %s %d", entries[static_cast<int>(a.op)].name, used);
    for (int i = 0; i < used; i++)
    {
        strings::appendf(s, " %.7g", static_cast<double>(v[i]));
    }
    for (const char* t : {a.classname, a.model, a.key, a.key2})
    {
        strings::appendf(s, " \"%s\"", t);
    }
    if (a.blob[0])
    {
        strings::appendf(s, " \"%s\"", a.blob);
    }
    if (static_cast<int>(s.size()) >= size)
    {
        return false;
    }
    q_strlcpy(out, s.cStr(), static_cast<za::SizeT>(size));
    return true;
}

bool send(const Action& a)
{
    char text[blobSize + 512];
    if (!wireText(a, text, sizeof(text)) || ZA_STRLEN(a.blob) > 1000)
    {
        Con_Printf("toolact: %s too large to send\n", entries[static_cast<int>(a.op)].name);
        return false;
    }
    client::forwardCommand(text);
    counters.sent++;
    return true;
}

void copyArg(char* dst, za::SizeT size, int arg)
{
    q_strlcpy(dst, Cmd_Argc() > arg ? Cmd_Argv(arg) : "", size);
}

// vr_toolact <op> <count> <numbers...> "<classname>" "<model>" "<key>" "<key2>" ["<box>"]: a client's action (run by
// the server for host_client's player).
void toolact_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || !host_client->edict || Cmd_Argc() < 3)
    {
        return;
    }
    Action a;
    for (int i = 0; i < opCount; i++)
    {
        if (!ZA_STRCMP(Cmd_Argv(1), entries[i].name))
        {
            a.op = entries[i].op;
        }
    }
    const int used = Q_atoi(Cmd_Argv(2));
    if (a.op == Op::Count || used < 0 || used > numberCount || Cmd_Argc() < 3 + used + 4)
    {
        counters.refused++;
        return;
    }
    float v[numberCount]{};
    for (int i = 0; i < used; i++)
    {
        v[i] = Q_atof(Cmd_Argv(3 + i));
    }
    fromNumbers(a, v);
    const int t = 3 + used;
    copyArg(a.classname, sizeof(a.classname), t);
    copyArg(a.model, sizeof(a.model), t + 1);
    copyArg(a.key, sizeof(a.key), t + 2);
    copyArg(a.key2, sizeof(a.key2), t + 3);
    copyArg(a.blob, sizeof(a.blob), t + 4);
    (void)dispatch(a, host_client->edict, false);
}

void wire_f()
{
    if (Cmd_Argc() > 1)
    {
        counters.wire = Q_atoi(Cmd_Argv(1)) != 0;
    }
    Con_Printf("vr_toolact_wire %d (%s)\n",
               counters.wire ? 1 : 0,
               counters.wire ? "every seat's actions over the wire" : "a local seat's served at once");
}

void stats_f()
{
    int total = 0;
    for (int i = 0; i < opCount; i++)
    {
        total += counters.served[i];
    }
    Con_Printf("vr_toolact_stats: served %d, refused %d, sent %d, outside %d\n",
               total,
               counters.refused,
               counters.sent,
               counters.outside);
    for (int i = 0; i < opCount; i++)
    {
        if (counters.served[i])
        {
            Con_Printf("  %-13s %d\n", entries[i].name, counters.served[i]);
        }
    }
}

// vr_toolact_check: every tool lists the actions it submits and each has its serve function; the wire carries an
// action whole (each op's numbers and texts through wireText and back). "toolact_check: N passed, M failed".
QVR_DEBUG_CMD void check_f()
{
    constexpr const char* name = "toolact_check";
    testkit::Tally        v;
    for (int t = 0; t < toolgun::toolCount(); t++)
    {
        Op        ops[8];
        const int n  = toolgun::toolOps(t, ops, 8);
        bool      ok = n > 0;
        for (int i = 0; i < n; i++)
        {
            const int op = static_cast<int>(ops[i]);
            ok           = ok && op >= 0 && op < opCount && entries[op].serve != nullptr;
        }
        v.check(ok, name, va("the %s tool submits no served action", toolgun::toolName(t)));
    }
    for (int i = 0; i < opCount; i++)
    {
        Action a;
        a.op        = entries[i].op;
        a.num       = 17 + i;
        a.flags     = spawnArmed | spawnPermanent;
        a.c         = glm::vec3{-1.5f, 2.25f, 1024.125f};
        a.armour[5] = 3.f;
        q_strlcpy(a.classname, "monster_army", sizeof(a.classname));
        q_strlcpy(a.key2, "weapon2", sizeof(a.key2));
        char text[blobSize + 512];
        bool ok = wireText(a, text, sizeof(text));
        Cmd_TokenizeString(text);
        Action    b;
        float     nums[numberCount]{};
        const int used = Q_atoi(Cmd_Argv(2));
        for (int k = 0; k < used && k < numberCount; k++)
        {
            nums[k] = Q_atof(Cmd_Argv(3 + k));
        }
        fromNumbers(b, nums);
        copyArg(b.classname, sizeof(b.classname), 3 + used);
        copyArg(b.key2, sizeof(b.key2), 3 + used + 3);
        ok = ok && !ZA_STRCMP(Cmd_Argv(1), entries[i].name) && b.num == a.num && b.flags == a.flags && b.c == a.c &&
             b.armour[5] == a.armour[5] && !ZA_STRCMP(b.classname, a.classname) && !ZA_STRCMP(b.key2, a.key2) &&
             !b.model[0];
        v.check(ok, name, va("%s does not go over the wire whole", entries[i].name));
    }
    v.verdict(name);
}

} // namespace

const char* opName(Op op)
{
    const int i = static_cast<int>(op);
    return i >= 0 && i < opCount ? entries[i].name : "?";
}

bool hosting()
{
    return sv.active;
}

bool online()
{
    return cls.state == ca_connected;
}

bool serving()
{
    return dispatchNow.depth > 0;
}

edict_s* actor()
{
    return dispatchNow.actor;
}

HostScope::HostScope()
{
    dispatchNow.depth++;
    if (dispatchNow.depth == 1)
    {
        dispatchNow.actor = progs::seatPlayer();
    }
}

HostScope::~HostScope()
{
    dispatchNow.depth--;
    if (dispatchNow.depth == 0)
    {
        dispatchNow.actor = nullptr;
    }
}

void servesHere(const char* function)
{
    if (serving())
    {
        return;
    }
    counters.outside++;
    if (!counters.saidOutside)
    {
        counters.saidOutside = true;
        Con_Printf("toolact: %s changed the game outside a tool action (vr_toolact.hpp)\n", function);
    }
}

Result submit(const Action& a)
{
    if (!online())
    {
        return {};
    }
    edict_t* const own = sv.active ? progs::localPlayer() : nullptr;
    if (own && !counters.wire)
    {
        return dispatch(a, own, false);
    }
    Result r;
    r.sent = send(a);
    return r;
}

Result submitHost(const Action& a)
{
    if (!sv.active)
    {
        return {};
    }
    return dispatch(a, progs::seatPlayer(), true);
}

int served(Op op)
{
    const int i = static_cast<int>(op);
    return i >= 0 && i < opCount ? counters.served[i] : 0;
}

int refused()
{
    return counters.refused;
}

int sent()
{
    return counters.sent;
}

int outside()
{
    return counters.outside;
}

void registerCommands()
{
    Cmd_AddCommand_ClientCommand("vr_toolact", toolact_f);
    Cmd_AddCommand("vr_toolact_wire", wire_f);
    Cmd_AddCommand("vr_toolact_stats", stats_f);
    Cmd_AddCommand("vr_toolact_check", check_f);
}

} // namespace qvr::toolact
