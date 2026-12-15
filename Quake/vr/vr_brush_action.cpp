#include "vr_brush_action.hpp"
#include "vr_toolact.hpp"
#include "vr_progs.hpp"
#include "vr_brushes.hpp"
#include "console.h"
#include <glm/vector_relational.hpp>
namespace qvr::toolact
{
// The player or a monster (anything with a box that moves by itself) that a box lo..hi would hold inside; 0: none.
bool wouldTrap(const glm::vec3& lo, const glm::vec3& hi, bool report)
{
    if (!sv.active)
        return false;
    const progs::ServerVm vm;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t*  e     = EDICT_NUM(i);
        const int solid = static_cast<int>(e->v.solid);
        if (e->free || (solid != SOLID_SLIDEBOX && solid != SOLID_BBOX) ||
            !(static_cast<int>(e->v.flags) & (FL_CLIENT | FL_MONSTER)) || e->v.health <= 0.f)
        {
            continue;
        }
        const glm::vec3 elo{e->v.absmin[0] + 1.f, e->v.absmin[1] + 1.f, e->v.absmin[2] + 1.f};
        const glm::vec3 ehi{e->v.absmax[0] - 1.f, e->v.absmax[1] - 1.f, e->v.absmax[2] - 1.f};
        if (glm::all(glm::lessThan(lo, ehi)) && glm::all(glm::greaterThan(hi, elo)))
        {
            if (report)
                Con_Printf("toolgun: no box there: it would hold %s inside\n", PR_GetString(e->v.classname));
            return true;
        }
    }
    return false;
}

} // namespace qvr::toolact
namespace
{
// The box an action carries (its text), or false with the error said.
[[nodiscard]] bool actionBrush(const qvr::toolact::Action& a, qvr::brushes::Brush& b)
{
    za::String error;
    if (!qvr::brushes::fromText(za::StringView{a.blob}, b, error))
    {
        Con_Printf("toolgun: a box action's box is not one (%s)\n", error.cStr());
        return false;
    }
    return true;
}
} // namespace

// BrushCreate served: the box made (its id the one wanted, if free).
qvr::toolact::Result qvr::toolact::serve::brushCreate(const Action& a)
{
    TOOLACT_SERVES();
    brushes::Brush b;
    if (!actionBrush(a, b))
    {
        return {};
    }
    const int id = brushes::create(b, a.num);
    return {id != 0, id};
}

// BrushChange served: the box changed (moved, resized, turned, painted).
qvr::toolact::Result qvr::toolact::serve::brushChange(const Action& a)
{
    TOOLACT_SERVES();
    brushes::Brush b;
    if (!brushes::find(a.num) || !actionBrush(a, b))
    {
        return {};
    }
    const bool ok = brushes::change(a.num, b);
    return {ok, a.num};
}

// BrushRemove served: the box removed.
qvr::toolact::Result qvr::toolact::serve::brushRemove(const Action& a)
{
    TOOLACT_SERVES();
    const bool ok = brushes::find(a.num) && brushes::remove(a.num);
    return {ok, a.num};
}
