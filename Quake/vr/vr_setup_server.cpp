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
namespace qvr::setup
{
namespace
{
// The edicts whose targetname starts "vr_" (the setting, campaign and Continue buttons drawOptionScreens labels),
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
OptionScreenList optionScreens;

[[nodiscard]] bool vrTargetName(const edict_t* e)
{
    if (e->free || !e->v.targetname)
    {
        return false;
    }
    const char* t = PR_GetString(e->v.targetname);
    return (t[0] == 'v' || t[0] == 'V') && (t[1] == 'r' || t[1] == 'R') && t[2] == '_';
}

void listOptionScreens()
{
    OptionScreenList& l = optionScreens;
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
void visitButtons(void* context, void (*visit)(void*, const Button&))
{
    if (!sv.active || !sv.worldmodel)
        return;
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
    for (const int i : optionScreens.nums)
    {
        edict_t* e = i < qcvm->num_edicts ? EDICT_NUM(i) : nullptr;
        if (!e || !vrTargetName(e)) // (freed, or named otherwise, since the list was made)
        {
            continue;
        }
        const char* target = PR_GetString(e->v.targetname);

        Button b{target, {}, {}, geom::vec(e->v.movedir), overTop(e, 0.f)};
        restBox(e, b.lo, b.hi);
        visit(context, b);
    }
}
} // namespace qvr::setup
