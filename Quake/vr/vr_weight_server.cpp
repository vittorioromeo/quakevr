#include "vr_weight_internal.hpp"
#include "vr_weight_hosted.hpp"
#include "vr_hand.hpp"
#include "vr_box3d.hpp"
#include "vr_progs.hpp"
#include "common.h"
#include "edict.h"
#include "server.h"
#include "gl_model.h"
#include "Zancle/Base/Strcmp.hpp"

namespace qvr::weight
{
float hostedMass(int entity, const char* modelName)
{
    edict_t* e = progs::edictAt(entity);
    if (!e)
        return 0.f;
    const int model = static_cast<int>(e->v.modelindex);
    if (model < 0 || model >= MAX_MODELS || (sv.models[model] && ZA_STRCMP(sv.models[model]->name, modelName)))
        return 0.f;
    progs::ServerVm vm;
    return box3d::propMass(e);
}
glm::vec3 skeweredGibs(int seat, int h)
{
    auto* player = progs::loopbackPlayer(seat);
    if (!player)
        return {};
    progs::ServerVm vm;
    const int       field = h == HAND_MAIN ? progs::fields().vr_skewer_load_main : progs::fields().vr_skewer_load_off;

    return field >= 0 ? progs::fieldVec(player, field) : glm::vec3{0.f};
}
extern constexpr Host operations{.mass = hostedMass, .skeweredGibs = skeweredGibs, .printWeightTable = detail::printWeightTable};
} // namespace qvr::weight
