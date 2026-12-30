#include "vr_humlook_hosted.hpp"
#include "vr_shared_world.hpp"
#include "vr_humlook.hpp"
#include "q_types.h"
#include "vr_api_host.h"
#include "q_defs.h"
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "vr_edictindex.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_server.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <cstdlib>

extern "C" byte* VR_AdArmedModelFile(const char* name, unsigned int* path_id); // (vr_monstermods.cpp)

namespace qvr::humlook
{
namespace
{

struct Published
{
    za::Vector<unsigned short> sent;
    za::Vector<int>            sentKept, sentVisit;
};
seat::SharedWorld<Published, seat::Replication::Replicated> published{"humanoid appearances"};
[[nodiscard]] int                                           ownLook(edict_t* e, int ofs)
{
    return e->free ? 0 : za::clamp(static_cast<int>(progs::fieldFloat(e, ofs)), 0, 65535);
}

// Its look: its own (.vr_hum_look), or a worn backpack's, its wearer's body's with partPack (whenever the pack was
// made: a refit, a deferred spawn). The server's VM current.
[[nodiscard]] unsigned short stateOf(edict_t* e)
{
    const progs::FieldOffsets& f = progs::fields();
    if (e->free || f.vr_hum_look < 0)
    {
        return 0;
    }
    int      look = ownLook(e, f.vr_hum_look) & ~deadBit;
    edict_t* body = e; // (whose life the dead bit tells: its own, a worn pack's wearer's)
    if (look == 0 && f.vr_wp_wearer >= 0 && f.vr_wp_state >= 0 && progs::fieldFloat(e, f.vr_wp_state) > 0.f)
    {
        const int w        = progs::fieldInt(e, f.vr_wp_wearer);
        body               = w > 0 ? PROG_TO_EDICT(w) : nullptr;
        const int bodyLook = body ? ownLook(body, f.vr_hum_look) & ~deadBit : 0;
        look               = bodyLook > 0 && !(bodyLook & partPack) ? bodyLook + partPack : 0;
    }
    // An elite dead (his note 2026-11-30: its glow and marker fade out once it dies): the client fades them (eliteFade).
    if ((look & eliteBit) && body && !body->free && (body->v.health <= 0.f || body->v.deadflag != 0.f))
    {
        look |= deadBit;
    }
    return static_cast<unsigned short>(look);
}

void writeState(sizebuf_t* msg, int num, unsigned short look)
{
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_HUMLOOK);
    MSG_WriteShort(msg, num);
    MSG_WriteShort(msg, look);
}


} // namespace
bool hostedLook(int seat, int requested, HostedLook& out)
{
    if (!sv.active)
    {
        return false;
    }
    const progs::ServerVm vm;
    edict_t*              player = progs::loopbackPlayer(seat);
    int                   best   = requested;
    if (best < 0 && player)
    {
        float bestD = 1e30f;
        for (int i = svs.maxclients + 1; i < sv.qcvm.num_edicts; i++)
        {
            edict_t* e = EDICT_NUM(i);
            if (e->free || e->v.health <= 0.f)
            {
                continue;
            }
            const auto look = stateOf(e);
            if ((look & partPack) || (!look && mouthKind(PR_GetString(e->v.model)) < 0))
            {
                continue;
            }
            vec3_t d;
            VectorSubtract(e->v.origin, player->v.origin, d);
            const float dist = VectorLength(d);
            if (dist < bestD)
            {
                bestD = dist;
                best  = i;
            }
        }
    }
    edict_t* e = progs::edictAt(best);
    if (!e)
    {
        Con_Printf("  no humanoid found for preview\n");
        return false;
    }

    out.num  = best;
    out.look = stateOf(e);
    q_strlcpy(out.name, PR_GetString(e->v.classname), sizeof(out.name));
    return true;
}
// Server: T_Damage on entity `num` from the world until it is dead (its armour may take the first hits), and `after`
// more hits on its corpse (an overkill); its health.
float hurtToDeath(int num, float damage, int after)
{
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction("T_Damage");
    if (!fn || num <= 0 || num >= qcvm->num_edicts)
    {
        return 1.f;
    }
    edict_t* e = EDICT_NUM(num);
    for (int i = 0; i < 20 && !e->free && (e->v.health > 0.f || after-- > 0); i++)
    {
        pr_global_struct->time = qcvm->time;
        pr_global_struct->self = EDICT_TO_PROG(e);
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
        G_INT(OFS_PARM1)       = EDICT_TO_PROG(qcvm->edicts);
        G_INT(OFS_PARM2)       = EDICT_TO_PROG(qcvm->edicts);
        G_FLOAT(OFS_PARM3)     = damage > 0.f ? damage : e->v.health + 5.f;
        server::commandBroadcastBegin();
        PR_ExecuteProgram(fn);
        server::commandBroadcastEnd();
    }
    return e->free ? 0.f : e->v.health;
}

void serverFrame()
{
    auto& [sent, sentKept, sentVisit] = published.get();
    if (!sv.active || progs::fields().vr_hum_look < 0)
    {
        return;
    }
    const progs::ServerVm vm; // (a pack's wearer: PROG_TO_EDICT)
    const int             n = sv.qcvm.num_edicts;
    if (static_cast<int>(sent.size()) < n)
    {
        sent.resize(static_cast<za::SizeT>(n), 0);
    }
    const auto check = [&](int i)
    {
        const unsigned short now = i < n ? stateOf(EDICT_NUM(i)) : 0;
        unsigned short&      was = sent[static_cast<za::SizeT>(i)];
        if (now != was && sv.reliable_datagram.cursize + 8 < sv.reliable_datagram.maxsize)
        {
            writeState(&sv.reliable_datagram, i, now);
            was = now;
        }
        if (was)
            sentKept.pushBack(i);
    };
    if (static_cast<int>(sv_perf_off.value) & 4096)
    {
        sentKept.clear();
        for (int i = svs.maxclients + 1; i < static_cast<int>(sent.size()); i++)
        {
            check(i);
        }
        return;
    }
    // (questopt5-17: only the edicts whose state can be other than 0 or was last sent other than 0, in the same order:
    // stateOf is 0 unless its .vr_hum_look is not 0 or it is a pack (.vr_wp_state not 0: the edict index's); the walk
    // of every edict was 0.16 ms a server tick on the PC in ad_sepulcher)
    const progs::FieldOffsets& f          = progs::fields();
    const int                  fieldsOf[] = {f.vr_hum_look, f.vr_wp_state};
    edictindex::nonzeroOrKept(svs.maxclients, fieldsOf, 2, sentKept, sentVisit);
    sentKept.clear();
    for (const int i : sentVisit)
    {
        check(i);
    }
}

void serverWriteAll(sizebuf_t* msg)
{

    if (!sv.active || progs::fields().vr_hum_look < 0)
    {
        return;
    }
    writeState(msg, -1, 0);

    // A join takes the last broadcast snapshot. A pending change must still reach existing players.
    const auto& state = published.get();
    for (int i : state.sentKept)
        if (msg->cursize + 8 < msg->maxsize)
            writeState(msg, i, state.sent[i]);
}
// vr_attr_set <attribute> <0|1> [entity]: an enemy attribute (QC vr_attrs.qc's table: infected, elite, or its bit)
// given or taken on that entity, or on the monster nearest the first player (Debug > Tools > Enemy Attributes).
namespace
{
void attrSet_f()
{
    if (Cmd_Argc() < 3)
    {
        Con_Printf(
            "vr_attr_set <attribute> <0|1> [entity]: infected, elite (QC vr_attrs.qc), on the nearest monster or that one\n");
        return;
    }
    if (!sv.active)
    {
        Con_Printf("vr_attr_set: no game running here\n");
        return;
    }
    const progs::ServerVm vm;
    const func_t          count = progs::findFunction("VR_Attr_UiCount"), name = progs::findFunction("VR_Attr_UiName"),
                          cmd = progs::findFunction("VR_Attr_Cmd");
    if (!count || !name || !cmd)
    {
        Con_Printf("vr_attr_set: not in this game's QC\n");
        return;
    }
    int       bit = 0;
    const int n   = static_cast<int>(progs::qcFloat(count));
    for (int i = 0; i < n && i < 16 && !bit; i++)
    {
        char text[32];
        progs::qcText(text, sizeof(text), name, static_cast<float>(i));
        bit = !q_strcasecmp(text, Cmd_Argv(1)) ? 1 << i : 0;
    }
    bit = bit ? bit : atoi(Cmd_Argv(1));
    if (bit <= 0)
    {
        Con_Printf("vr_attr_set: no attribute \"%s\"\n", Cmd_Argv(1));
        return;
    }
    edict_t* e             = Cmd_Argc() > 3 ? progs::edictAt(atoi(Cmd_Argv(3))) : nullptr;
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(qcvm->edicts);
    G_FLOAT(OFS_PARM0)     = static_cast<float>(bit);
    G_FLOAT(OFS_PARM1)     = atof(Cmd_Argv(2)) != 0.0 ? 1.f : 0.f;
    G_INT(OFS_PARM2)       = e ? EDICT_TO_PROG(e) : 0;
    PR_ExecuteProgram(cmd);
}
} // namespace


void registerAttributes()
{
    Cmd_AddCommand("vr_attr_set", attrSet_f);
}
} // namespace qvr::humlook
