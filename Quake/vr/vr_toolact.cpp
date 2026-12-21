// vr_toolact.cpp -- the toolgun's one sync path (vr_toolact.hpp; docs/vr-port/TOOLGUN.md, "Sync: tool actions"): the
// ops' table, the dispatch (the server's), the wire (a seat's actions as "vr_toolact" client commands), the counters
// and the run-time check of the tables.

#include <stdlib.h> // strtof
#include "initializer_list"
#include "vr_toolact_local.hpp"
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
#include "net.h"
#include "vr_progs.hpp"
#include "vr_strings.hpp"
#include "vr_testkit.hpp"
#include "vr_toolgun_catalog.hpp"
#include "vr_toolgun_armed.hpp"
#include "vr_weapon_ids.h"

#include "Zancle/Base/Assert.hpp"
#include "Zancle/Base/IsFiniteBits.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strpbrk.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::toolact
{
[[nodiscard]] bool holdsToolgun(edict_t* p)
{
    if (!p || p->free || p->v.health <= 0.f)
    {
        return false;
    }
    return static_cast<int>(p->v.weapon) == toolgun::weaponId ||
           static_cast<int>(progs::fieldFloatOr(p, progs::fields().weapon2, 0.f)) == toolgun::weaponId;
}


namespace
{

using ServeFn = Result (*)(const Action&);

struct Entry
{
    Op          op;
    const char* name;
    ServeFn     serve;
    ReplyFn View::* reply; // the seat's handler of the server's answer (toolact::reply); null: the op answers nothing
};

// clang-format off
constexpr Entry entries[] = {
    {Op::Spawn,       "spawn",        &serve::spawn,       nullptr},
    {Op::Remove,      "remove",       &serve::remove,      nullptr},
    {Op::DragStart,   "drag_start",   &serve::dragStart,   &View::dragStart},
    {Op::DragMove,    "drag_move",    &serve::dragMove,    nullptr},
    {Op::DragEnd,     "drag_end",     &serve::dragEnd,     nullptr},
    {Op::Scale,       "scale",        &serve::scale,       nullptr},
    {Op::Joint,       "joint",        &serve::joint,       nullptr},
    {Op::Unjoin,      "unjoin",       &serve::unjoin,      nullptr},
    {Op::BrushCreate, "brush_create", &serve::brushCreate, nullptr},
    {Op::BrushChange, "brush_change", &serve::brushChange, nullptr},
    {Op::BrushRemove, "brush_remove", &serve::brushRemove, nullptr},
    {Op::Pick,        "pick",         &serve::pick,        &View::pick},
    {Op::UnfreezeAll, "unfreeze_all", &serve::unfreezeAll, nullptr},
    {Op::LiquidPour,  "liquid_pour",  &serve::liquidPour,  nullptr},
    {Op::Armed,       "armed",        &serve::armed,       nullptr},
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
    edict_t*  actor{nullptr};
    int       depth{0};
    client_t* client{nullptr}; // the client it came from over the wire (null: a seat here, served at once)
    int       seat{0};         // the seat that sent it (its reply's)
};
// seat-shared: the server's dispatch (one at a time)
Dispatch dispatchNow;

struct Counters
{
    int served[opCount]{};
    int refused{0};
    int sent{0};
    int outside{0};
    int replies{0}; // the server's answers handled here (sent over the wire or at once)
    // vr_toolact_wire: 1 a local seat's actions over the wire too (the wire's own test); 2 (systool) and the seat read
    // and is served as a remote client's (hosting() false: its client's copies; the server: no host's player).
    int  wire{0};
    bool saidOutside{false};
};
// seat-shared: the process's counters (the tests, vr_toolact_stats)
Counters counters;

// The numbers on the wire, in this order: numbers(): num, num2, kind, flags; a, b, c, d; value, value2, weaponFlags,
// distance, range; armour; seat; settings.
constexpr int numberCount = 4 + 4 * 3 + 5 + static_cast<int>(sizeof(Action::armour) / sizeof(float)) + 1 + settingsCount;
static_assert(numberCount == 28 + settingsCount, "the wire's numbers changed: numbers() and fromNumbers() too");

// (review C3) numbers() and fromNumbers() each return how many they wrote or read, numberCount (vr_toolact_check
// checks it): an Action field added to them and not to numberCount is caught, never written or read past the array.
int numbers(const Action& a, float (&out)[numberCount])
{
    int        n   = 0;
    const auto put = [&out, &n](float f)
    {
        if (n < numberCount)
        {
            out[n] = f;
        }
        n++;
    };
    put(static_cast<float>(a.num));
    put(static_cast<float>(a.num2));
    put(static_cast<float>(a.kind));
    put(static_cast<float>(a.flags));
    for (const glm::vec3* v : {&a.a, &a.b, &a.c, &a.d})
    {
        for (int k = 0; k < 3; k++)
        {
            put((*v)[k]);
        }
    }
    put(a.value);
    put(a.value2);
    put(a.weaponFlags);
    put(a.distance);
    put(a.range);
    for (const float f : a.armour)
    {
        put(f);
    }
    put(static_cast<float>(a.seat));
    for (const float f : a.settings)
    {
        put(f);
    }
    ZA_ASSERT(n == numberCount);
    return n;
}

int fromNumbers(Action& a, const float (&in)[numberCount])
{
    int        n   = 0;
    const auto get = [&in, &n]
    {
        const float f = n < numberCount ? in[n] : 0.f;
        n++;
        return f;
    };
    a.num   = static_cast<int>(get());
    a.num2  = static_cast<int>(get());
    a.kind  = static_cast<int>(get());
    a.flags = static_cast<int>(get());
    for (glm::vec3* v : {&a.a, &a.b, &a.c, &a.d})
    {
        for (int k = 0; k < 3; k++)
        {
            (*v)[k] = get();
        }
    }
    a.value       = get();
    a.value2      = get();
    a.weaponFlags = get();
    a.distance    = get();
    a.range       = get();
    for (float& f : a.armour)
    {
        f = get();
    }
    a.seat = static_cast<int>(get());
    for (float& f : a.settings)
    {
        f = get();
    }
    ZA_ASSERT(n == numberCount);
    return n;
}

// The one door: an action served for `actor` (trusted: the host's own, no toolgun needed).
Result dispatch(const Action& a, edict_t* actor, bool trusted, client_t* from = nullptr)
{
    const int op = static_cast<int>(a.op);
    if (!sv.active || op < 0 || op >= opCount)
    {
        counters.refused++;
        return {};
    }
    // (DragEnd needs no toolgun: a hold is let go of after the gun is put down or its holder died, else the held
    // prop stayed pinned in the air; serve::dragEnd only ever ends the actor's own hold.)
    if (!trusted && a.op != Op::DragEnd && !holdsToolgun(actor))
    {
        counters.refused++;
        Con_DPrintf("toolact: %s refused (the player holds no toolgun)\n", entries[op].name);
        return {};
    }
    const progs::ServerVm vm;
    Dispatch              saved = dispatchNow;
    dispatchNow.actor           = actor;
    dispatchNow.client          = from;
    dispatchNow.seat            = trusted ? progs::loopbackSeat(actor) : a.seat;
    dispatchNow.depth++;
    const Result r = entries[op].serve(a);
    dispatchNow    = saved;
    if (r.ok)
    {
        counters.served[op]++;
    }
    return r;
}

// (review M9) A text the wire can carry in quotes: no quote (the console's tokens have no escape: it ended the
// argument, the rest became new ones) and no line break (a reply is a stufftext: a new command on the client, `;` after
// a quote too). Refused, never altered: an entity's class or model changed would be another one.
[[nodiscard]] bool wireSafe(const char* t)
{
    return !ZA_STRPBRK(t, "\"\n\r");
}

// The action as a client command (`command`: a reply's server command; false: it does not fit in `size`, or a text the
// wire can't carry: wireSafe).
bool wireText(const Action& a, char* out, int size, const char* command = "vr_toolact")
{
    float v[numberCount];
    numbers(a, v);
    int used = numberCount;
    while (used > 0 && v[used - 1] == 0.f)
    {
        used--;
    }
    za::String s;
    strings::appendf(s, "%s %s %d", command, entries[static_cast<int>(a.op)].name, used);
    for (int i = 0; i < used; i++)
    {
        strings::appendf(s, " %.7g", static_cast<double>(v[i]));
    }
    for (const char* t : {a.classname, a.model, a.key, a.key2})
    {
        if (!wireSafe(t))
        {
            return false;
        }
        strings::appendf(s, " \"%s\"", t);
    }
    if (!wireSafe(a.blob))
    {
        return false;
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
        Con_Printf("toolact: %s too large to send (or a text with a quote or a line break)\n",
                   entries[static_cast<int>(a.op)].name);
        return false;
    }
    const auto* view = toolact::view();
    if (!view)
        return false;
    view->forwardRequest(text);
    counters.sent++;
    return true;
}

void copyArg(char* dst, za::SizeT size, int arg)
{
    q_strlcpy(dst, Cmd_Argc() > arg ? Cmd_Argv(arg) : "", size);
}

// vr_toolact <op> <count> <numbers...> "<classname>" "<model>" "<key>" "<key2>" ["<box>"]: a client's action (run by
// the server for host_client's player).
// The command's arguments (wireText's) as an action (false: no such op, or too few arguments).
[[nodiscard]] bool fromArgs(Action& a)
{
    if (Cmd_Argc() < 3)
    {
        return false;
    }
    for (int i = 0; i < opCount; i++)
    {
        if (!ZA_STRCMP(Cmd_Argv(1), entries[i].name))
        {
            a.op = entries[i].op;
        }
    }
    // (review M9) More arguments than its texts (4, a box's 5th): a text's quote broke the tokens (an older client or
    // server's, or a forged one): refused, not read shifted.
    const int used = Q_atoi(Cmd_Argv(2));
    if (a.op == Op::Count || used < 0 || used > numberCount || Cmd_Argc() < 3 + used + 4 || Cmd_Argc() > 3 + used + 5)
    {
        return false;
    }
    float v[numberCount]{};
    for (int i = 0; i < used; i++)
    {
        // (Not Q_atof: it reads no exponent, and wireText's %.7g writes one under 1e-4: -4.37e-08 came out -4.37.)
        v[i] = strtof(Cmd_Argv(3 + i), nullptr);
        if (!ZA_ISFINITE_BITS(v[i]))
        {
            return false;
        }
    }
    fromNumbers(a, v);
    const int t = 3 + used;
    copyArg(a.classname, sizeof(a.classname), t);
    copyArg(a.model, sizeof(a.model), t + 1);
    copyArg(a.key, sizeof(a.key), t + 2);
    copyArg(a.key2, sizeof(a.key2), t + 3);
    copyArg(a.blob, sizeof(a.blob), t + 4);
    return true;
}

void toolact_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || !host_client->edict)
    {
        return;
    }
    Action a;
    if (!fromArgs(a))
    {
        counters.refused++;
        return;
    }
    (void)dispatch(a, host_client->edict, false, host_client);
}

// vr_toolact_reply <op> <count> <numbers...> <texts...>: the server's answer to one of this client's actions (a server
// command: run as the server's message is parsed, never typed), handled for the seat that sent it.
void reply_f()
{
    Action a;
    if (!fromArgs(a) || !entries[static_cast<int>(a.op)].reply)
    {
        return;
    }
    if (const auto* view = toolact::view(); view && view->deliver(a, view->*entries[static_cast<int>(a.op)].reply, true))
        counters.replies++;
}

void wire_f()
{
    if (Cmd_Argc() > 1)
    {
        counters.wire = za::clamp(Q_atoi(Cmd_Argv(1)), 0, 2);
    }
    Con_Printf("vr_toolact_wire %d (%s)\n",
               counters.wire,
               counters.wire == 2   ? "every seat's actions over the wire, each seat read and served as a remote client"
               : counters.wire == 1 ? "every seat's actions over the wire"
                                    : "a local seat's served at once");
}

void stats_f()
{
    int total = 0;
    for (int i = 0; i < opCount; i++)
    {
        total += counters.served[i];
    }
    Con_Printf("vr_toolact_stats: served %d, refused %d, sent %d, outside %d, replies %d\n",
               total,
               counters.refused,
               counters.sent,
               counters.outside,
               counters.replies);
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
        a.op                          = entries[i].op;
        a.num                         = 17 + i;
        a.flags                       = spawnArmed | spawnPermanent;
        a.c                           = glm::vec3{-1.5f, 2.25f, 1024.125f};
        a.d                           = glm::vec3{-4.371139e-08f, 1.f, 3.5e-05f}; // (exponents: a beam along an axis)
        a.armour[5]                   = 3.f;
        a.seat                        = 2;    // (toolsync3: the seat, a reply's way back)
        a.settings[settingsCount - 1] = 7.5f; // (and the creator's settings: the wire's last numbers)
        q_strlcpy(a.classname, "monster_army", sizeof(a.classname));
        q_strlcpy(a.key2, "weapon2", sizeof(a.key2));
        // (a reply's server command too: the same numbers and texts)
        for (const char* command : {"vr_toolact", "vr_toolact_reply"})
        {
            char text[blobSize + 512];
            bool ok = wireText(a, text, sizeof(text), command);
            Cmd_TokenizeString(text);
            Action b;
            ok = ok && fromArgs(b) && !ZA_STRCMP(Cmd_Argv(0), command);
            ok = ok && b.op == a.op && b.num == a.num && b.flags == a.flags && b.c == a.c && b.d == a.d &&
                 b.armour[5] == a.armour[5] && b.seat == a.seat &&
                 b.settings[settingsCount - 1] == a.settings[settingsCount - 1] &&
                 !ZA_STRCMP(b.classname, a.classname) && !ZA_STRCMP(b.key2, a.key2) && !b.model[0];
            v.check(ok, name, va("%s does not go over the wire whole (%s)", entries[i].name, command));
        }
    }
    // (review C3) Every field on the wire counted: numbers() and fromNumbers() write and read numberCount, no more.
    {
        Action a;
        float  nums[numberCount]{};
        v.check(numbers(a, nums) == numberCount && fromNumbers(a, nums) == numberCount,
                name,
                "numbers()/fromNumbers() drifted from numberCount (an Action field added to one, not the count)");
    }
    // (review M9) A text with a quote or a line break is not sent (a stufftext's injection), and a command whose texts'
    // quotes broke its tokens (an argument too many) is refused.
    for (const char* bad : {"monster_army\" ; quit ; \"", "progs/a.mdl\nquit"})
    {
        Action a;
        a.op = Op::Pick;
        q_strlcpy(a.model, bad, sizeof(a.model));
        char text[blobSize + 512];
        v.check(!wireText(a, text, sizeof(text), "vr_toolact_reply"),
                name,
                va("a text with a quote or line break went on the wire (%s)", bad));
    }
    {
        Cmd_TokenizeString("vr_toolact pick 1 17 \"vr_crate\" \"\" \"\" \"\" \"box\" \"extra\"");
        Action b;
        v.check(!fromArgs(b), name, "a command with an argument too many (a broken quote) was read");
        Cmd_TokenizeString("vr_toolact pick 1 17 \"vr_crate\" \"\" \"\" \"\" \"box\"");
        v.check(fromArgs(b) && b.num == 17 && !ZA_STRCMP(b.blob, "box"), name, "a command with its box was refused");
    }
    // The ops that answer (a query) have their seat's handler; the rest change the game and answer nothing.
    v.check(entries[static_cast<int>(Op::Pick)].reply != nullptr, name, "the Pick answers no seat");
    v.verdict(name);
}

} // namespace

const char* opName(Op op)
{
    const int i = static_cast<int>(op);
    return i >= 0 && i < opCount ? entries[i].name : "?";
}

static bool locallyHosted()
{
    return sv.active && counters.wire != 2;
}

bool actorIsHost()
{
    if (!serving())
    {
        return false;
    }
    if (!dispatchNow.client)
    {
        return true; // (a seat here served at once, or the host's own: its console, a dedicated server's)
    }
    // Over the wire: a seat of this machine (the loopback's), unless vr_toolact_wire 2 plays it as a remote client.
    return counters.wire != 2 && dispatchNow.client->netconnection &&
           NET_QSocketLocalSeat(dispatchNow.client->netconnection) >= 0;
}

void onHostError()
{
    dispatchNow = {};
}

bool serving()
{
    return dispatchNow.depth > 0;
}

edict_s* actor()
{
    return dispatchNow.actor;
}

HostScope::HostScope(int localSeat)
{
    dispatchNow.depth++;
    if (dispatchNow.depth == 1)
    {
        dispatchNow.actor = progs::placementPlayer(localSeat);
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

Result submitFor(edict_s* player, const Action& a)
{
    const int slot = progs::clientSlot(player);
    if (slot < 0 || progs::playerBySlot(slot) != player || player->free)
        return {};
    return dispatch(a, player, true);
}

static Result submitFrom(const Action& a, bool host)
{
    if (static_cast<unsigned>(a.op) >= static_cast<unsigned>(Op::Count))
        return {};
    edict_t* own = host ? progs::placementPlayer(a.seat) : progs::loopbackPlayer(a.seat);
    if (host)
        return submitFor(own, a);
    if (own && !counters.wire)
        return dispatch(a, own, false);
    Result r;
    r.sent = send(a);
    return r;
}

void reply(const Action& r)
{
    const int op = static_cast<int>(r.op);
    if (!serving() || op < 0 || op >= opCount || !entries[op].reply)
    {
        return;
    }
    Action out = r;
    out.seat   = dispatchNow.seat;
    if (!dispatchNow.client)
    {
        // A seat here (or the host's own): its handler at once, in the seat's frame as it submitted.
        if (const auto* view = toolact::view(); view && view->deliver(out, view->*entries[op].reply, false))
            counters.replies++;
        return;
    }
    char text[blobSize + 512];
    if (!wireText(out, text, static_cast<int>(sizeof(text)) - 1, "vr_toolact_reply"))
    {
        return;
    }
    q_strlcat(text, "\n", sizeof(text));
    sizebuf_t& m = dispatchNow.client->message;
    if (m.cursize + static_cast<int>(ZA_STRLEN(text)) + 2 > m.maxsize)
    {
        Con_DPrintf("toolact: %s's reply not sent (the client's messages are full)\n", entries[op].name);
        return;
    }
    MSG_WriteByte(&m, svc_stufftext);
    MSG_WriteString(&m, text);
}

// Only an explicit query on a real connection gets this new reply.
// Older clients never ask, and older hosts ignore unknown tool actions.
Result serve::armed(const Action& a)
{
    TOOLACT_SERVES();
    if (!dispatchNow.client)
        return {};
    return {toolgun::armed::respond(a, dispatchNow.client->message, progs::clientSlot(dispatchNow.actor)), 0};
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

void forgetLocalEntity(int num)
{
    if (const auto* view = toolact::view())
        view->forget(num);
}
void registerCommands()
{
    installTransport({locallyHosted, submitFrom});
    Cmd_AddCommand_ClientCommand("vr_toolact", toolact_f);
    Cmd_AddCommand_ServerCommand("vr_toolact_reply", reply_f);
    Cmd_AddCommand("vr_toolact_wire", wire_f);
    Cmd_AddCommand("vr_toolact_stats", stats_f);
    Cmd_AddCommand("vr_toolact_check", check_f);
}

} // namespace qvr::toolact
