#include "vr_progs.hpp"
#include "vr_dirparry_observation.hpp"
#include "vr_dirparryviz.hpp"
#include "vr_geom.hpp"
namespace qvr::dirparryviz
{
void PF_debugdirparry()
{
    if (on())
        observe(
            Segment{static_cast<int>(G_FLOAT(OFS_PARM0)), geom::vec(G_VECTOR(OFS_PARM1)), geom::vec(G_VECTOR(OFS_PARM2))});
}
void PF_debugdirparryline()
{
    G_FLOAT(OFS_RETURN) = -1.f;
    if (!on())
        return;
    const Span span{NUM_FOR_EDICT(G_EDICT(OFS_PARM0)),
                    geom::vec(G_VECTOR(OFS_PARM1)),
                    geom::vec(G_VECTOR(OFS_PARM2)),
                    geom::vec(G_VECTOR(OFS_PARM3)),
                    geom::vec(G_VECTOR(OFS_PARM4))};
    G_FLOAT(OFS_RETURN) = observe(qcvm->time, span);
}
void PF_debugdirparrynote()
{
    const Verdict note{static_cast<int>(G_FLOAT(OFS_PARM0)),
                       geom::vec(G_VECTOR(OFS_PARM1)),
                       geom::vec(G_VECTOR(OFS_PARM2)),
                       geom::vec(G_VECTOR(OFS_PARM3)),
                       geom::vec(G_VECTOR(OFS_PARM4)),
                       geom::vec(G_VECTOR(OFS_PARM5)),
                       geom::vec(G_VECTOR(OFS_PARM6))};
    G_FLOAT(OFS_RETURN) = observe(qcvm->time, note) ? 1.f : 0.f;
}
} // namespace qvr::dirparryviz
