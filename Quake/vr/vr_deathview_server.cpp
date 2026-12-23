#include "vr_deathview.hpp"
#include "vr_fallencam.hpp"
#include "vr_progs.hpp"
#include "vr_api_content.h"
namespace qvr::deathview
{
// The ragdoll body of player `player` (a listen server's edicts; QC vr_deathdoll.qc): its edict, 0 none.
[[nodiscard]] int dollOf(int player, bool* hidden)
{
    const progs::FieldOffsets& f = progs::fields();
    if (hidden)
        *hidden = false;
    if (!sv.active || player <= 0 || player > svs.maxclients || f.vr_deathdoll_body < 0 || f.vr_deathdoll < 0)
    {
        return 0;
    }
    edict_t*  p   = progs::edictAt(player);
    const int ref = p ? progs::fieldInt(p, f.vr_deathdoll_body) : 0;
    if (hidden)
        *hidden = ref != 0;
    if (ref <= 0 || sv.qcvm.edict_size <= 0)
    {
        return 0;
    }
    const int num = ref / sv.qcvm.edict_size;
    edict_t*  b   = progs::edictAt(num);
    return b && progs::fieldInt(b, f.vr_deathdoll) == player * sv.qcvm.edict_size ? num : 0; // (its player: an entity)
}
} // namespace qvr::deathview
bool qvr::fallencam::isCamera(edict_t* player)
{
    return player->v.health <= 0.f && progs::fieldFloatOr(player, progs::fields().vr_fallen, 0.f) != 0.f;
}
// sv_main.c: whether a client's entity is kept from the other clients (a dead player whose ragdoll body lies there: QC
// vr_deathdoll.qc; the body is what they see. A co-op arena's fallen player: a camera, vr_fallencam.hpp).
extern "C" int VR_SV_HiddenFromOthers(edict_t* ent)
{
    const int ofs = qvr::progs::fields().vr_deathdoll_body;
    if (ofs < 0 || !ent)
    {
        return 0;
    }
    const int num = NUM_FOR_EDICT(ent);
    return num >= 1 && num <= svs.maxclients && (qvr::progs::fieldInt(ent, ofs) != 0 || qvr::fallencam::isCamera(ent))
               ? 1
               : 0;
}
// sv_user.c: a dead player no input moves; a co-op arena's fallen one flies a camera (vr_fallencam.hpp).
extern "C" int VR_SV_LiesDead(edict_t* player)
{
    return player->v.health <= 0.f && !qvr::fallencam::isCamera(player) ? 1 : 0;
}
