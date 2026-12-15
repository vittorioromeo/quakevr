#include "common.h"
#include "q_types.h"
#include "gl_model.h"
#include "vr_model_parts.hpp"
#include "vr_model_articulation.hpp"
#include "vr_modelmetadata.hpp"
#include "cvars/vr_cvars_reload.hpp"
#include "mathlib.h"
namespace qvr::view
{
using namespace view_detail;
float gunOpenAngle(const qmodel_t* gun)
{
    if (!gun || gun->type != mod_alias)
    {
        return 0.f;
    }
    if (modelmeta::is(gun, modelmeta::Id::VShot2))
    {
        return CLAMP(0.f, vr_reload_ssg_open_angle.value, 80.f); // (setupWorldSsgs' and the hands' angle)
    }
    return modelmeta::is(gun, modelmeta::Id::VRevolver) ? rvSwingOut : 0.f;
}

int gunParts(const qmodel_t* gun, float open, GunPart (&out)[maxGunParts])
{
    if (!gun || gun->type != mod_alias || open <= 0.f)
    {
        return 0;
    }
    // (As drawn: ssgTurn's turn about the hinge; setRevolverPart's, a part's origin at its point turned about +x.)
    const auto aboutX = [](float deg)
    {
        const float a = glm::radians(deg);
        return glm::mat3{{1.f, 0.f, 0.f}, {0.f, za::cos(a), za::sin(a)}, {0.f, -za::sin(a), za::cos(a)}};
    };
    if (modelmeta::is(gun, modelmeta::Id::VShot2))
    {
        const glm::mat3 turn{ssgTurn({1.f, 0.f, 0.f}, open, false),
                             ssgTurn({0.f, 1.f, 0.f}, open, false),
                             ssgTurn({0.f, 0.f, 1.f}, open, false)};
        out[0] = GunPart{ssgFrameModel, glm::mat3{1.f}, glm::vec3{0.f}, false};
        out[1] = GunPart{ssgBarrelsModel, turn, ssgHinge - turn * ssgHinge, true};
        return 2;
    }
    if (modelmeta::is(gun, modelmeta::Id::VRevolver))
    {
        const float swing = -open; // (setupRevolverParts' roll)
        out[0]            = GunPart{rvFrameModel, glm::mat3{1.f}, glm::vec3{0.f}, false};
        out[1]            = GunPart{rvCraneModel, aboutX(swing), rvPivot, false};
        out[2]            = GunPart{rvCylModel, aboutX(swing), rvPivot + rvTurnX(rvCylInCrane, swing), false};
        return 3;
    }
    return 0;
}

} // namespace qvr::view
