#include "vr_geomod_diag.hpp"
#include "vr_geomod.hpp"
#include "vr_blastcarve.hpp"
#include "vr_brushes.hpp"
#include "vr_hull.hpp"
#include "vr_testkit.hpp"
#include "q_types.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "gl_model.h"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

namespace qvr::geomod
{
// geomodsquares: the texture of the map's own surface (the world model's) whose polygon holds point c, on the plane
// (n, dist) facing its way; "-" when none does.
[[nodiscard]] const char* surfaceTextureAt(const glm::dvec3& c, const glm::dvec3& normal, double dist)
{
    const qmodel_t* m = hull::carvedWorldModel();
    if (!m)
        return "-";
    const char* under = "-";
    for (int s = m->firstmodelsurface; s < m->firstmodelsurface + m->nummodelsurfaces; ++s)
    {
        const msurface_t& sf = m->surfaces[s];
        const double      sg = (sf.flags & SURF_PLANEBACK) ? -1.0 : 1.0;
        const glm::dvec3  n{sg * sf.plane->normal[0], sg * sf.plane->normal[1], sg * sf.plane->normal[2]};
        if (glm::dot(n, normal) < 0.999 || za::abs(sg * sf.plane->dist - dist) > 0.1)
        {
            continue;
        }
        bool in = true;
        for (int k = 0; k < sf.numedges && in; ++k)
        {
            const int        e0 = m->surfedges[sf.firstedge + k];
            const int        e1 = m->surfedges[sf.firstedge + (k + 1) % sf.numedges];
            const float*     va = m->vertexes[e0 >= 0 ? m->edges[e0].v[0] : m->edges[-e0].v[1]].position;
            const float*     vb = m->vertexes[e1 >= 0 ? m->edges[e1].v[0] : m->edges[-e1].v[1]].position;
            const glm::dvec3 a{va[0], va[1], va[2]}, bb{vb[0], vb[1], vb[2]};
            in = glm::dot(glm::cross(bb - a, c - a), n) <= 0.01; // (Quake's windings: clockwise)
        }
        if (in)
        {
            const int t = sf.texinfo->texnum;
            under       = t >= 0 && t < m->numtextures && m->textures[t] ? m->textures[t]->name : "?";
        }
    }
    return under;
}

QVR_DEBUG_CMD void dump(void (*lightAt)())
{
    Con_Printf("geomod dump: boxes=%d world brushes=%d\n", boxCount(), hull::worldSolidCount());
    for (int i = 0; i < boxCount(); ++i)
    {
        glm::vec3 lo{}, hi{};
        box(i, lo, hi);
        Con_Printf("geomod dump: box %d = (%.0f %.0f %.0f) .. (%.0f %.0f %.0f)\n", i, lo.x, lo.y, lo.z, hi.x, hi.y, hi.z);
    }
    int n[3]{};
    for (int i = 0; i < hull::worldSolidCount(); ++i)
    {
        const int k = kindOf(i);
        if (k >= 0 && k < 3)
        {
            ++n[k];
        }
    }
    int world = 0, locked = 0, cores = 0;
    brushes::forEach([&](const brushes::Brush& b)
    {
        world += b.group == worldGroup ? 1 : 0;
        locked += b.group == bedrockGroup ? 1 : 0;
        cores += b.group == coreGroup ? 1 : 0;
    });
    Con_Printf("geomod dump: breakable=%d unbreakable=%d sky=%d; pieces breakable=%d unbreakable=%d core=%d\n",
               n[0],
               n[1],
               n[2],
               world,
               locked,
               cores);
    if (Cmd_Argc() > 4 && !ZA_STRCMP(Cmd_Argv(1), "brushat"))
    {
        // geomodsquares: the world brush at a point, its kind, its faces and what lies just outside each face's middle
        const glm::dvec3 p{Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
        int              cc = 0;
        const int        i  = hull::worldSolidAt(p, cc);
        glm::dvec3       lo{}, hi{};
        int              contents = 0;
        Con_Printf("geomod dump: brush at (%.0f %.0f %.0f): %d, contents %d, kind %d\n", p.x, p.y, p.z, i, cc, kindOf(i));
        (void)hull::worldSolid(i,
                               contents,
                               lo,
                               hi,
                               [&](const glm::dvec3& n, double d, const glm::dvec3* pts, int cnt)
        {
            glm::dvec3 ctr{0.0};
            for (int k = 0; k < cnt; ++k)
            {
                ctr += pts[k];
            }
            ctr /= static_cast<double>(cnt);
            int                    c2 = 0;
            const int              j  = hull::worldSolidAt(ctr + n * 0.25, c2);
            za::Vector<glm::dvec3> off;
            for (int k = 0; k < cnt; ++k)
            {
                off.pushBack(pts[k] + n * 0.25);
            }
            int parts = 0, open = 0;
            hull::worldLeavesOn(off.data(),
                                cnt,
                                [&](int contents, int, const glm::dvec3* q, int qc)
            {
                ++parts;
                if (contents != CONTENTS_SOLID && contents != CONTENTS_SKY)
                {
                    ++open;
                    glm::dvec3 qlo = q[0], qhi = q[0];
                    for (int k = 1; k < qc; ++k)
                    {
                        qlo = glm::min(qlo, q[k]);
                        qhi = glm::max(qhi, q[k]);
                    }
                    Con_Printf("geomod dump:     open part, contents %d, (%.1f %.1f %.1f)..(%.1f %.1f %.1f), %d points\n",
                               contents,
                               qlo.x,
                               qlo.y,
                               qlo.z,
                               qhi.x,
                               qhi.y,
                               qhi.z,
                               qc);
                }
            });
            Con_Printf("geomod dump:   walk: %d parts, %d open\n", parts, open);
            Con_Printf("geomod dump:   face (%.2f %.2f %.2f) %.1f, %d points, middle (%.0f %.0f %.0f): out %d contents %d\n",
                       n.x,
                       n.y,
                       n.z,
                       d,
                       cnt,
                       ctr.x,
                       ctr.y,
                       ctr.z,
                       j,
                       c2);
        });
        Con_Printf("geomod dump:   bounds (%.0f %.0f %.0f)..(%.0f %.0f %.0f)\n", lo.x, lo.y, lo.z, hi.x, hi.y, hi.z);
    }
    if (lightAt)
        lightAt();
    if (const auto* m = hull::carvedWorldModel(); m && Cmd_Argc() > 5 && !ZA_STRCMP(Cmd_Argv(1), "surfs"))
    {
        // geomodsquares: the world's surfaces near a point (within r): texture, plane, box
        const glm::dvec3 p{Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
        const double     r = Q_atof(Cmd_Argv(5));
        for (int k = 0; k < m->numsurfaces; ++k)
        {
            const msurface_t& s = m->surfaces[k];
            const glm::dvec3  lo{s.mins[0], s.mins[1], s.mins[2]}, hi{s.maxs[0], s.maxs[1], s.maxs[2]};
            if (glm::length(glm::clamp(p, lo, hi) - p) > r)
            {
                continue;
            }
            const float sg = (s.flags & SURF_PLANEBACK) ? -1.f : 1.f;
            Con_Printf("geomod dump: surf %d %s n(%.0f %.0f %.0f) d %.0f (%.0f %.0f %.0f)..(%.0f %.0f %.0f) flags %x\n",
                       k,
                       (s.texinfo->texnum >= 0 && s.texinfo->texnum < m->numtextures && m->textures[s.texinfo->texnum])
                           ? m->textures[s.texinfo->texnum]->name
                           : "?",
                       sg * s.plane->normal[0],
                       sg * s.plane->normal[1],
                       sg * s.plane->normal[2],
                       sg * s.plane->dist,
                       lo.x,
                       lo.y,
                       lo.z,
                       hi.x,
                       hi.y,
                       hi.z,
                       s.flags);
        }
    }
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "pieces"))
    {
        // geomodsquares: each world piece, its group, box and faces' textures (and normals)
        brushes::forEach([&](const brushes::Brush& b)
        {
            glm::dvec3 lo{}, hi{};
            if (b.group != worldGroup && b.group != bedrockGroup && b.group != coreGroup && !isEntityPiece(b.group))
            {
                return;
            }
            (void)brushes::bounds(b, lo, hi);
            Con_Printf("geomod dump: piece #%d %s (%.0f %.0f %.0f)..(%.0f %.0f %.0f):",
                       b.id,
                       b.group == worldGroup     ? "world"
                       : b.group == coreGroup    ? "core"
                       : b.group == bedrockGroup ? "rock"
                                                 : "entity",
                       lo.x,
                       lo.y,
                       lo.z,
                       hi.x,
                       hi.y,
                       hi.z);
            brushes::forEachPolygon(b,
                                    [&](int face, const glm::dvec3* pts, int cnt)
            {
                const brushes::Face& f = b.faces[static_cast<za::SizeT>(face)];
                glm::dvec3           c{0.0};
                for (int k = 0; k < cnt; ++k)
                {
                    c += pts[k];
                }
                c /= double(za::max(cnt, 1));
                Con_Printf(" %s/%s(%.0f %.0f %.0f)",
                           f.texture,
                           surfaceTextureAt(c, f.normal, f.dist),
                           f.normal.x,
                           f.normal.y,
                           f.normal.z);
            });
            Con_Printf("\n");
        });
    }
    for (const ProtectZone& z : protectedZones())
    {
        Con_Printf("geomod dump: protected %s *%d = (%.0f %.0f %.0f) .. (%.0f %.0f %.0f)\n",
                   protectKindName(z.kind),
                   z.model,
                   z.lo.x,
                   z.lo.y,
                   z.lo.z,
                   z.hi.x,
                   z.hi.y,
                   z.hi.z);
    }
}

void dumpBlasts(int liveRubble)
{
    const blastcarve::Stats& st = blastcarve::stats();
    Con_Printf("geomodx: %d carved, %d refused; outcomes:", st.carved, st.refused);
    for (int i = 0; i < static_cast<int>(blastcarve::Outcome::Count); ++i)
    {
        Con_Printf(" %s %d", blastcarve::outcomeName(static_cast<blastcarve::Outcome>(i)), st.outcomes[i]);
    }
    Con_Printf(
        "; last: %d pieces, promote %.2f ms, cut %.2f ms; worst step %.2f ms; brushes %d of %d, boxes %d; "
        "%s\n",
        st.pieces,
        st.promoteMs,
        st.cutMs,
        st.worstMs,
        brushes::count(),
        brushes::capacity(),
        geomod::boxCount(),
        liveRubble >= 0 ? va("rubble %d live", liveRubble) : "dedicated");
}
} // namespace qvr::geomod
