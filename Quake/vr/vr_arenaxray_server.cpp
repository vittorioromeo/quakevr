// vr_arenaxray.cpp -- see vr_arenaxray.hpp.

#include "vr_shared_world.hpp"
#include "vr_arenaxray.hpp"
#include "q_types.h"

#include "vr_api_content.h"
#include "cvars/vr_cvars_arena.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "gl_model.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_edictindex.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::arenaxray
{
namespace
{
struct Marks
{
    za::Vector<unsigned char> sent;
    za::Vector<int>           kept, visit;
};
seat::SharedWorld<Marks, seat::Replication::Replicated> marks{"arena highlights"};

[[nodiscard]] unsigned char stateOf(edict_t* e)
{
    const int ofs = progs::fields().vr_xray;
    return !e->free && ofs >= 0 && progs::fieldFloat(e, ofs) > 0.f && e->v.health > 0.f ? 1 : 0;
}

void writeState(sizebuf_t* msg, int num, unsigned char on)
{
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_XRAY);
    MSG_WriteShort(msg, num);
    MSG_WriteByte(msg, on);
}

} // namespace

void serverFrame()
{
    auto& [sent, kept, visit] = marks.get();
    if (!sv.active || progs::fields().vr_xray < 0)
    {
        return;
    }
    const int n = sv.qcvm.num_edicts;
    if (static_cast<int>(sent.size()) < n)
    {
        sent.resize(static_cast<za::SizeT>(n), 0);
    }
    const auto check = [&](int i)
    {
        const unsigned char now = i < n ? stateOf(EDICT_NUM(i)) : 0;
        unsigned char&      was = sent[static_cast<za::SizeT>(i)];
        if (now != was && sv.reliable_datagram.cursize + 8 < sv.reliable_datagram.maxsize)
        {
            writeState(&sv.reliable_datagram, i, now);
            was = now;
        }
        if (was)
            kept.pushBack(i);
    };
    if (static_cast<int>(sv_perf_off.value) & 4096)
    {
        kept.clear();
        for (int i = svs.maxclients + 1; i < static_cast<int>(sent.size()); i++)
        {
            check(i);
        }
        return;
    }
    // (questopt5-17: only the edicts whose state can be 1 (.vr_xray not 0: the edict index's) or was last sent 1, in
    // the same order; the walk of every edict was 0.1 ms a server tick on the PC in ad_sepulcher, no arena)
    const int field = progs::fields().vr_xray;
    edictindex::nonzeroOrKept(svs.maxclients, &field, 1, kept, visit);
    kept.clear();
    for (const int i : visit)
    {
        check(i);
    }
}

void serverWriteAll(sizebuf_t* msg)
{
    if (!sv.active || progs::fields().vr_xray < 0)
    {
        return;
    }
    writeState(msg, -1, 0);
    // A joining client's snapshot must not advance the broadcast baseline.
    // Send the last published set. Any pending changes follow on the reliable stream.
    for (const int i : marks.get().kept)
    {
        if (msg->cursize + 8 < msg->maxsize)
            writeState(msg, i, 1);
    }
}
} // namespace qvr::arenaxray
// sv_main.c SV_WriteEntitiesToClient: by the edict index (no entity is read: the field is far into each).
extern "C" int VR_SV_AnyPastPVS(void)
{
    const int ofs = qvr::progs::fields().vr_xray;
    return (ofs >= 0 && qvr::edictindex::nextNonzero(0, ofs) > 0) || qvr::vr_agcam.value != 0.f ? 1 : 0;
}
// sv_main.c SV_WriteEntitiesToClient: a marked foe goes to the clients wherever it stands (its outline is the point).
extern "C" int VR_SV_SendPastPVS(edict_t* ent)
{
    // (and the one the debug camera looks at: vr_agcam_ent)
    return ent && (qvr::arenaxray::stateOf(ent) != 0 ||
                   (qvr::vr_agcam.value != 0.f && qvr::vr_agcam_ent.value == static_cast<float>(NUM_FOR_EDICT(ent))))
               ? 1
               : 0;
}
