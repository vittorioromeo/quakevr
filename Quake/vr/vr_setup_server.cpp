#include "strl_fn.h"
#include "Zancle/Base/Strcspn.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "vr_shared_world.hpp"
#include "vr_setup_hosted.hpp"
#include "common.h"
#include "progs.h"
#include "server.h"
#include "gl_model.h"
#include "host.h"
#include "vr_progs.hpp"
#include "vr_geom.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/trigonometric.hpp>
namespace qvr::mapui
{
namespace
{
// The edicts whose targetname starts "vr_" (the setting and campaign buttons drawOptionScreens labels),
// listed again every half second or when the map or the edict count changes: every frame's walk of every edict's
// targetname cost 0.1-0.2 ms a frame in Arcane Dimensions' big maps (4000 edicts, thousands of targetnames). A button
// given such a name later shows its screen within half a second.
struct OptionScreenList
{
    const qmodel_t* world{nullptr};
    int             numEdicts{-1};
    double          nextScan{0.0};
    za::Vector<int> nums;
};
seat::SharedWorld<OptionScreenList, seat::Replication::Authoritative> optionScreens{"map option buttons"};

[[nodiscard]] bool vrTargetName(const edict_t* e)
{
    if (e->free || !e->v.targetname)
    {
        return false;
    }
    const char* t = PR_GetString(e->v.targetname);
    return !q_strncasecmp(t, "vr_setup_option ", 16);
}

void listOptionScreens()
{
    OptionScreenList& l = optionScreens.get();
    if (l.world == sv.worldmodel && l.numEdicts == qcvm->num_edicts && realtime < l.nextScan)
    {
        return;
    }
    l.world     = sv.worldmodel;
    l.numEdicts = qcvm->num_edicts;
    l.nextScan  = realtime + 0.5;
    l.nums.clear();
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        if (vrTargetName(EDICT_NUM(i)))
        {
            l.nums.pushBack(i);
        }
    }
}


} // namespace
int buttons(Buttons visit, int start)
{
    if (!sv.active || !sv.worldmodel)
        return -1;
    progs::ServerVm vm;
    // The button's label board's top over its top (QC buttons.qc), when it has one: a screen goes above it, 2 clear of
    // it (its half height: 0.3's characters, vr_text3d.cpp's screens), or at least `least` over the button's top.
    const int  labelTopField = qvr::progs::fields().vr_button_label_top;
    const auto overTop       = [&](edict_t* e, float least)
    {
        const eval_t* const v          = labelTopField >= 0 ? GetEdictFieldValue(e, labelTopField) : nullptr;
        constexpr float     screenHalf = 2.4f * 0.5f + 2.4f * 0.375f + 2.4f * 0.3f;
        return v ? za::max(least, v->_float + 2.f + screenHalf) : least;
    };
    // A button's box where it rests (the author, 2026-10-09: the screens rode the press into the wall): its box now,
    // less how far it has moved from its rest place (QC's pos1, where func_button starts: its origin then).
    const int  pos1Field = qvr::progs::fields().pos1;
    const auto restBox   = [&](edict_t* e, glm::vec3& lo, glm::vec3& hi)
    {
        glm::vec3           moved{0.f};
        const eval_t* const p = pos1Field >= 0 ? GetEdictFieldValue(e, pos1Field) : nullptr;
        if (p && !ZA_STRCMP(PR_GetString(e->v.classname), "func_button"))
        {
            moved = geom::vec(e->v.origin) - geom::vec(p->vector);
        }
        lo = geom::vec(e->v.absmin) - moved;
        hi = geom::vec(e->v.absmax) - moved;
    };
    listOptionScreens();
    const auto& nums  = optionScreens.get().nums;
    const int   count = static_cast<int>(nums.size());
    const int   end   = start < 0 ? count : za::min(start + page, count);
    for (int k = za::max(start, 0); k < end; k++)
    {
        const int i = nums[k];
        edict_t*  e = i < qcvm->num_edicts ? EDICT_NUM(i) : nullptr;
        if (!e || !vrTargetName(e))
            continue;
        Button b;
        q_strlcpy(b.key, PR_GetString(e->v.targetname) + 16, sizeof(b.key));
        b.key[ZA_STRCSPN(b.key, " ;\n")] = 0;
        glm::vec3 lo, hi;
        restBox(e, lo, hi);
        const glm::vec3 dir = geom::vec(e->v.movedir);
        b.at  = 0.5f * (lo + hi) + glm::vec3{0.f, 0.f, 0.5f * (hi.z - lo.z) + overTop(e, 9.f)} + dir * 2.f;
        b.yaw = glm::degrees(za::atan2(dir.y, dir.x));
        visit(b);
    }
    return end < count ? end : -1;
}
} // namespace qvr::mapui
