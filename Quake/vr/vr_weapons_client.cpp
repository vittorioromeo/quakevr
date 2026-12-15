#include "q_types.h"
#include "q_limits.h"
#include "q_items.h"
#include "client.h"
#include "vr_weapons.hpp"
#include "vr_protocol.hpp"
#include "vr_seat_dispatch.hpp"
namespace qvr::weapons
{
qmodel_t* heldModel(int hand)
{
    const auto ctx  = seat::currentCtx(glm::vec3{0.f});
    const int index = hand == 1 ? ctx.client().stats[STAT_WEAPON] : ctx.client().stats[protocol::STAT_QVR_WEAPONMODEL2];
    return index > 0 && index < MAX_MODELS ? ctx.client().model_precache[index] : nullptr;
}

int heldSlot(int hand)
{
    return slotForModel(heldModel(hand));
}

} // namespace qvr::weapons
