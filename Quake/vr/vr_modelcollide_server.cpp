#include "vr_modelcollide_hosted.hpp"
#include "vr_box3d.hpp"
#include "vr_progs.hpp"
#include "mathlib.h"
namespace qvr::modelcollide
{
constexpr float fastObject = 150.f; // units a second: a thing moving faster (thrown, flying) is not in the way

namespace
{
ModelcollideKind classify(edict_t* ed, bool brush, bool small)
{
    // On a blade (QC vr_skewer.qc): it rides it, in nothing's way, its own blade's least of all.
    if (const int on = progs::fields().vr_skewer_p; on >= 0 && progs::fieldInt(ed, on) != 0)
    {
        return ModelcollideKind::None;
    }
    const int flags = static_cast<int>(ed->v.flags);
    if (flags & (FL_MONSTER | FL_CLIENT))
    {
        return ModelcollideKind::Monster;
    }
    const int movetype = static_cast<int>(ed->v.movetype);
    if (movetype == MOVETYPE_FLYMISSILE || movetype == MOVETYPE_NOCLIP || VectorLength(ed->v.velocity) > fastObject)
    {
        return ModelcollideKind::None;
    }
    if (brush && (static_cast<int>(ed->v.solid) == SOLID_BSP || !small))
    {
        return ModelcollideKind::None;
    }
    return ModelcollideKind::Object;
}
} // namespace
bool living(const edict_t* ed)
{
    return ed && (static_cast<int>(ed->v.flags) & FL_MONSTER) && ed->v.health > 0.f;
}

bool hostedKind(int num, bool brush, bool small, ModelcollideKind& out, bool* alive)
{
    if (num <= 0 || num >= sv.qcvm.num_edicts)
        return false;
    auto* ed = progs::edictAt(num);
    if (alive)
        *alive = living(ed);
    out = ed ? classify(ed, brush, small) : ModelcollideKind::None;
    return true;
}
Contact contactFor(const edict_t* player, int hand)
{
    const int seat = progs::loopbackSeat(player);
    if (seat < 0)
        return {};
    return localContact(seat, hand);
}
bool liveMonster(int num)
{
    return living(progs::edictAt(num));
}
bool restsOnHand(int seat, int num, int hand)
{
    const int slot = progs::clientSlot(progs::loopbackPlayer(seat));
    return slot >= 0 && box3d::restsOnHand(num, slot + 1, hand);
}
extern constexpr Host operations{.kind = hostedKind, .liveMonster = liveMonster, .restsOnHand = restsOnHand};
} // namespace qvr::modelcollide
