// Tools that operate on the running local scene. Gameplay readers use the
// character snapshots. Edits and collision diagnostics require the host.
#include "vr_actor_tools.hpp"
#include "vr_agpose.hpp"
#include "vr_meleeaudit_view.hpp"
#include "vr_meleetell.hpp"
#include "vr_hitmodel_overlay.hpp"
#include "vr_disarmviz_internal.hpp"
#include "vr_closeup_stage.hpp"
#include "vr_humlook_hosted.hpp"
#include "vr_meleeroom_internal.hpp"
namespace qvr::actor
{
namespace
{
void fitKey(int subject, int code, float at)
{
    auto& fit  = agpose::swingFit();
    fit.ent    = subject;
    fit.code   = code;
    fit.at     = at;
    fit.frames = 8;
}
const agpose::SwingFit& fitStatus()
{
    return agpose::swingFit();
}
} // namespace
extern constexpr Tools tools{agpose::dumpText,
                             agpose::swingOld,
                             fitKey,
                             fitStatus,
                             meleetell::watch,
                             meleetell::noted,
                             meleeaudit::blade,
                             meleeaudit::auditFrame,
                             meleeaudit::propPose,
                             closeup::stage,
                             humlook::hostedLook,
                             humlook::hurtToDeath,
                             meleeroom::roomReport};
} // namespace qvr::actor
namespace qvr::hitmodel::detail
{
extern constexpr Tools
    tools{standingTriangles, hostedShape, recentEvents, recentZones, checkView, checkZones, watchLerp, sampleDraw, watchedFrame};
}
namespace qvr::disarmviz
{
extern constexpr Tools tools{world, fistsFor, weaponHull, handHull, limb};
}
