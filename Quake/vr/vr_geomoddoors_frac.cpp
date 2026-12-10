// vr_geomoddoors_frac.cpp -- a door's pieces when it breaks (geomoddoors2): see vr_geomoddoors_frac.hpp.

#include "q_types.h"
#include <stdlib.h>
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "modelgen.h"
#include "gl_model.h"
#include "client.h"
#include "server.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Cbrt.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_alloccount.h"
#include "vr_mdlbuild.hpp"
#include "vr_random.hpp"
#include "vr_geomoddoors_frac.hpp"

namespace qvr::geomoddoors::frac
{
namespace
{

constexpr int    skinMost = 256;   // the skin's sides at most (texels)
constexpr int    patchPad = 1;     // texels round each face's patch (the filter's bleed)
constexpr int    samples  = 160;   // points spread through a region to place its sites
constexpr double jitter   = 0.12;  // a site moved this share of the pieces' spacing at random
constexpr double minArea  = 0.05;  // a face smaller than this (square units) is left out
constexpr double onPlane  = 0.125; // a door face on a piece's plane: its distance within this

// A plane of a convex part: dot(n, x) <= d inside. `cut`: 1 a break's bisector, 0 the door's own, -1 its bounds.
struct Plane
{
    glm::dvec3 n{0.0, 0.0, 1.0};
    double     d{0.0};
    int        cut{0};
};

struct Poly
{
    za::Vector<glm::dvec3> pts; // clockwise seen from outside
    glm::dvec3             n{0.0};
    double                 d{0.0};
    int                    cut{0};
};

struct Part
{
    za::Vector<Plane> planes;
};

// A piece's solid: its convex parts (the door's parts cut by its cells), their faces, measures.
struct Region
{
    za::Vector<Part> parts;
    za::Vector<Poly> polys;
    glm::dvec3       lo{1e30}, hi{-1e30};
    double           volume{0.0};
    glm::dvec3       centroid{0.0};
};

// FNV-1a.
[[nodiscard]] za::U32 hashStr(const char* s)
{
    za::U32 h = 2166136261u;
    for (; *s; ++s)
    {
        h ^= static_cast<za::U8>(*s);
        h *= 16777619u;
    }
    return h;
}

// The seed of the break after `depth` breaks of `r` (its path so far).
[[nodiscard]] za::U32 levelSeed(const Recipe& r, int depth)
{
    za::U32 h = r.seed ^ 0x6a09e667u;
    for (int k = 0; k < depth; ++k)
    {
        h = (h ^ static_cast<za::U32>(r.index[k] + 1) * 2654435761u) * 16777619u;
        h = (h ^ static_cast<za::U32>(r.count[k])) * 16777619u;
    }
    h ^= static_cast<za::U32>(depth + 1) * 0x85ebca6bu;
    return h ? h : 1u;
}

// The solid leaves of a brush model's hull 0 (its brushes, split by its BSP), each a convex part.
void solidLeaves(const hull_t& hull, int num, za::Vector<Plane>& path, za::Vector<Part>& out, int depth)
{
    if (num < 0)
    {
        if (num == CONTENTS_SOLID)
        {
            out.pushBack(Part{path});
        }
        return;
    }
    if (depth > 100 || num > hull.lastclipnode)
    {
        return;
    }
    const mclipnode_t& node  = hull.clipnodes[num];
    const mplane_t&    plane = hull.planes[node.planenum];
    const glm::dvec3   n{plane.normal[0], plane.normal[1], plane.normal[2]};
    path.pushBack(Plane{-n, -static_cast<double>(plane.dist), 0}); // in front: dot(n, p) >= dist
    solidLeaves(hull, node.children[0], path, out, depth + 1);
    path.back() = Plane{n, static_cast<double>(plane.dist), 0}; // behind
    solidLeaves(hull, node.children[1], path, out, depth + 1);
    path.popBack();
}

// `poly` less what lies in front of `p` (Sutherland-Hodgman).
void clip(za::Vector<glm::dvec3>& poly, const Plane& p, za::Vector<glm::dvec3>& tmp)
{
    constexpr double eps = 1e-7;
    tmp.clear();
    const za::SizeT count = poly.size();
    for (za::SizeT k = 0; k < count; ++k)
    {
        const glm::dvec3& a  = poly[k];
        const glm::dvec3& b  = poly[(k + 1) % count];
        const double      da = glm::dot(p.n, a) - p.d, db = glm::dot(p.n, b) - p.d;
        if (da <= eps)
        {
            tmp.pushBack(a);
        }
        if ((da < -eps && db > eps) || (da > eps && db < -eps))
        {
            tmp.pushBack(a + (b - a) * (da / (da - db)));
        }
    }
    poly.swap(tmp);
}

// The face of `planes[i]` on their convex part (clockwise seen from outside); empty if it has none.
void facePoly(const za::Vector<Plane>& planes, za::SizeT i, za::Vector<glm::dvec3>& poly, za::Vector<glm::dvec3>& tmp)
{
    const glm::dvec3 n   = planes[i].n;
    const glm::dvec3 a   = za::abs(n.z) < 0.9 ? glm::dvec3{0.0, 0.0, 1.0} : glm::dvec3{1.0, 0.0, 0.0};
    const glm::dvec3 u   = glm::normalize(glm::cross(a, n));
    const glm::dvec3 v   = glm::cross(n, u); // (u, v, n right-handed: u, v counter-clockwise seen from outside)
    const glm::dvec3 c   = n * planes[i].d;
    constexpr double big = 65536.0;
    poly.clear();
    // clockwise seen from outside (looking down -n): u then -v
    poly.pushBack(c - u * big - v * big);
    poly.pushBack(c - u * big + v * big);
    poly.pushBack(c + u * big + v * big);
    poly.pushBack(c + u * big - v * big);
    for (za::SizeT j = 0; j < planes.size() && poly.size() >= 3; ++j)
    {
        if (j != i)
        {
            clip(poly, planes[j], tmp);
        }
    }
}

[[nodiscard]] double polyArea(const za::Vector<glm::dvec3>& pts)
{
    glm::dvec3 a{0.0};
    for (za::SizeT k = 2; k < pts.size(); ++k)
    {
        a += glm::cross(pts[k - 1] - pts[0], pts[k] - pts[0]);
    }
    return glm::length(a) * 0.5;
}

// The door model's convex parts (closed by its bounds, a unit out).
void doorParts(const qmodel_t* door, za::Vector<Part>& out)
{
    out.clear();
    const hull_t& hull = door->hulls[0];
    if (!hull.clipnodes || !hull.planes)
    {
        return;
    }
    za::Vector<Plane> path;
    for (int i = 0; i < 3; i++)
    {
        glm::dvec3 n{0.0};
        n[i] = 1.0;
        path.pushBack(Plane{n, static_cast<double>(door->maxs[i]) + 1.0, -1});
        path.pushBack(Plane{-n, -static_cast<double>(door->mins[i]) + 1.0, -1});
    }
    solidLeaves(hull, hull.firstclipnode, path, out, 0);
}

// The region of the door's parts inside `cells`: its parts, faces and measures; false if empty.
bool build(const za::Vector<Part>& door, const za::Vector<Plane>& cells, Region& out)
{
    out = Region{};
    za::Vector<glm::dvec3> poly, tmp;
    double                 vol = 0.0;
    glm::dvec3             moment{0.0};
    for (const Part& dp : door)
    {
        Part part{dp.planes};
        for (const Plane& c : cells)
        {
            part.planes.pushBack(c);
        }
        const za::SizeT first = out.polys.size();
        for (za::SizeT i = 0; i < part.planes.size(); ++i)
        {
            facePoly(part.planes, i, poly, tmp);
            if (poly.size() < 3 || polyArea(poly) < minArea)
            {
                continue;
            }
            Poly p;
            p.pts = poly;
            p.n   = part.planes[i].n;
            p.d   = part.planes[i].d;
            p.cut = part.planes[i].cut;
            out.polys.pushBack(ZA_MOVE(p));
        }
        if (out.polys.size() - first < 4)
        {
            out.polys.resize(first);
            continue;
        }
        // Its volume and centroid: tetrahedra from a point inside to each face's fan.
        glm::dvec3 r{0.0};
        int        n = 0;
        for (za::SizeT k = first; k < out.polys.size(); ++k)
        {
            for (const glm::dvec3& q : out.polys[k].pts)
            {
                r += q;
                n++;
                out.lo = glm::min(out.lo, q);
                out.hi = glm::max(out.hi, q);
            }
        }
        r /= static_cast<double>(za::max(n, 1));
        for (za::SizeT k = first; k < out.polys.size(); ++k)
        {
            const za::Vector<glm::dvec3>& q = out.polys[k].pts;
            for (za::SizeT t = 2; t < q.size(); ++t)
            {
                const double v = za::abs(glm::dot(q[0] - r, glm::cross(q[t - 1] - r, q[t] - r))) / 6.0;
                vol += v;
                moment += (r + q[0] + q[t - 1] + q[t]) * (v * 0.25);
            }
        }
        out.parts.pushBack(ZA_MOVE(part));
    }
    out.volume   = vol;
    out.centroid = vol > 1e-9 ? moment / vol : (out.lo + out.hi) * 0.5;
    return !out.parts.empty() && vol > 1e-3;
}

[[nodiscard]] bool inside(const Region& r, const glm::dvec3& p)
{
    for (const Part& part : r.parts)
    {
        bool in = true;
        for (const Plane& pl : part.planes)
        {
            if (glm::dot(pl.n, p) > pl.d)
            {
                in = false;
                break;
            }
        }
        if (in)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] double range(za::U32& s, double lo, double hi)
{
    return lo + (hi - lo) * static_cast<double>(vrand::xorshift01(s));
}

// `n` sites spread evenly through region `r` (seeded by `s`); false if it has no room for them.
bool sitesFor(const Region& r, za::U32 s, int n, za::Vector<glm::dvec3>& sites)
{
    za::Vector<glm::dvec3> pts;
    for (int tries = 0; tries < samples * 6 && static_cast<int>(pts.size()) < samples; ++tries)
    {
        const glm::dvec3 p{range(s, r.lo.x, r.hi.x), range(s, r.lo.y, r.hi.y), range(s, r.lo.z, r.hi.z)};
        if (inside(r, p))
        {
            pts.pushBack(p);
        }
    }
    if (static_cast<int>(pts.size()) < n * 2)
    {
        return false;
    }
    // The farthest-point pick, from a seeded first.
    sites.clear();
    sites.pushBack(pts[vrand::xorshift32(s) % pts.size()]);
    za::Vector<double> nearest;
    nearest.resize(pts.size());
    for (za::SizeT i = 0; i < pts.size(); ++i)
    {
        nearest[i] = glm::distance(pts[i], sites[0]);
    }
    while (static_cast<int>(sites.size()) < n)
    {
        za::SizeT best = 0;
        for (za::SizeT i = 1; i < pts.size(); ++i)
        {
            best = nearest[i] > nearest[best] ? i : best;
        }
        sites.pushBack(pts[best]);
        for (za::SizeT i = 0; i < pts.size(); ++i)
        {
            nearest[i] = za::min(nearest[i], glm::distance(pts[i], pts[best]));
        }
    }
    // Two Lloyd steps: each site to the middle of the samples nearest it (even pieces).
    za::Vector<glm::dvec3> sums;
    za::Vector<int>        counts;
    for (int step = 0; step < 2; ++step)
    {
        sums.clear();
        counts.clear();
        sums.resize(sites.size(), glm::dvec3{0.0});
        counts.resize(sites.size(), 0);
        for (const glm::dvec3& p : pts)
        {
            za::SizeT best = 0;
            double    bd   = 1e30;
            for (za::SizeT k = 0; k < sites.size(); ++k)
            {
                const double d = glm::distance(p, sites[k]);
                if (d < bd)
                {
                    bd   = d;
                    best = k;
                }
            }
            sums[best] += p;
            counts[best]++;
        }
        for (za::SizeT k = 0; k < sites.size(); ++k)
        {
            if (counts[k] > 0)
            {
                sites[k] = sums[k] / static_cast<double>(counts[k]);
            }
        }
    }
    // A little uneven, as a real break is.
    const double spacing = za::cbrt(r.volume / static_cast<double>(n));
    for (glm::dvec3& site : sites)
    {
        site += glm::dvec3{range(s, -jitter, jitter), range(s, -jitter, jitter), range(s, -jitter, jitter)} * spacing;
    }
    return true;
}

// The door model a recipe is of: its submodel *sub of the map loaded here.
[[nodiscard]] const qmodel_t* doorModel(int sub)
{
    const qmodel_t* world = sv.active && sv.worldmodel ? sv.worldmodel : cl.worldmodel;
    if (!world || sub <= 0 || sub >= world->numsubmodels)
    {
        return nullptr;
    }
    char n[16];
    q_snprintf(n, sizeof(n), "*%d", sub);
    const qmodel_t* m = Mod_ForName(n, false);
    return m && m->type == mod_brush ? m : nullptr;
}

// Site i's cell among `sites`: its bisector planes with each other site, added to `cells`.
void addCell(za::Vector<Plane>& cells, const za::Vector<glm::dvec3>& sites, int i)
{
    const glm::dvec3& si = sites[static_cast<za::SizeT>(i)];
    for (za::SizeT j = 0; j < sites.size(); ++j)
    {
        const glm::dvec3 d   = sites[j] - si;
        const double     len = glm::length(d);
        if (static_cast<int>(j) == i || len < 1e-6)
        {
            continue;
        }
        const glm::dvec3 nrm = d / len;
        cells.pushBack(Plane{nrm, glm::dot(nrm, (sites[j] + si) * 0.5), 1});
    }
}

// The region of recipe `r` (its breaks one after the other: each cell's planes from its region's sites), the door's
// parts and the cells' planes with it.
bool regionOf(const Recipe& r, const qmodel_t* door, Region& out, za::Vector<Part>& parts, za::Vector<Plane>& cells)
{
    doorParts(door, parts);
    cells.clear();
    if (!build(parts, cells, out))
    {
        return false;
    }
    za::Vector<glm::dvec3> sites;
    for (int level = 0; level < r.depth; ++level)
    {
        const int n = r.count[level], i = r.index[level];
        if (n < 2 || i < 0 || i >= n || !sitesFor(out, levelSeed(r, level), n, sites))
        {
            return false;
        }
        addCell(cells, sites, i);
        if (!build(parts, cells, out))
        {
            return false;
        }
    }
    return true;
}

bool regionOf(const Recipe& r, const qmodel_t* door, Region& out)
{
    za::Vector<Part>  parts;
    za::Vector<Plane> cells;
    return regionOf(r, door, out, parts, cells);
}

[[nodiscard]] bool sameRecipe(const Recipe& a, const Recipe& b)
{
    if (a.sub != b.sub || a.seed != b.seed || a.depth != b.depth)
    {
        return false;
    }
    for (int k = 0; k < a.depth; ++k)
    {
        if (a.index[k] != b.index[k] || a.count[k] != b.count[k])
        {
            return false;
        }
    }
    return true;
}

// The last break's pieces' regions (children's): their models are made on the same frame (derivedFile's).
struct Cached
{
    Recipe r;
    Region region;
};
za::Vector<Cached> cache; // seat-shared: the server's last break (a remote client makes its own)

// A surface's texture (its texinfo's number in the model's list, the world's; null: none).
[[nodiscard]] const texture_t* texOf(const qmodel_t* m, const msurface_t& s)
{
    const int t = s.texinfo ? s.texinfo->texnum : -1;
    return t >= 0 && t < m->numtextures && m->textures ? m->textures[t] : nullptr;
}

// The door's surface lying on plane (n, d) at `c` (null: none: a face inside the door, between its leaves).
[[nodiscard]] const msurface_t* surfaceOn(const qmodel_t* door, const glm::dvec3& n, double d, const glm::dvec3& c)
{
    for (int i = 0; i < door->nummodelsurfaces; ++i)
    {
        const msurface_t& s = door->surfaces[door->firstmodelsurface + i];
        if (!s.plane || !s.texinfo || !texOf(door, s))
        {
            continue;
        }
        glm::dvec3 sn{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
        double     sd = s.plane->dist;
        if (s.flags & SURF_PLANEBACK)
        {
            sn = -sn;
            sd = -sd;
        }
        if (glm::dot(sn, n) < 0.999 || za::abs(sd - d) > onPlane)
        {
            continue;
        }
        bool in = true;
        for (int k = 0; k < 3 && in; ++k)
        {
            in = c[k] >= s.mins[k] - 1.0 && c[k] <= s.maxs[k] + 1.0;
        }
        if (in)
        {
            return &s;
        }
    }
    return nullptr;
}

// The door's main texture: its biggest face's.
[[nodiscard]] const texture_t* mainTexture(const qmodel_t* door)
{
    const texture_t* best = nullptr;
    double           most = -1.0;
    for (int i = 0; i < door->nummodelsurfaces; ++i)
    {
        const msurface_t& s = door->surfaces[door->firstmodelsurface + i];
        if (!s.texinfo || !texOf(door, s) || !texOf(door, s)->width)
        {
            continue;
        }
        const double area = static_cast<double>(s.extents[0]) * static_cast<double>(s.extents[1]);
        if (area > most)
        {
            most = area;
            best = texOf(door, s);
        }
    }
    return best;
}

// A face's patch of the skin: its texture, its mapping (texels: s = dot(vecs[0].xyz, p) + vecs[0].w), where it lies.
struct Patch
{
    za::SizeT        poly{0};
    const texture_t* tex{nullptr};
    double           vecs[2][4]{};
    double           smin{0.0}, tmin{0.0}, sw{0.0}, th{0.0}; // its texels' span
    int              w{0}, h{0}, x{0}, y{0};
};

[[nodiscard]] double texel(const Patch& p, int k, const glm::dvec3& v)
{
    return p.vecs[k][0] * v.x + p.vecs[k][1] * v.y + p.vecs[k][2] * v.z + p.vecs[k][3];
}

// The patches laid out in a skin `width` wide at `scale` texels a texel; its height, or -1 past skinMost.
[[nodiscard]] int pack(za::Vector<Patch>& patches, double scale, int width)
{
    int x = 0, y = 0, shelf = 0;
    for (Patch& p : patches)
    {
        p.w = za::max(1, static_cast<int>(za::ceil(p.sw * scale))) + 2 * patchPad;
        p.h = za::max(1, static_cast<int>(za::ceil(p.th * scale))) + 2 * patchPad;
        if (p.w > width)
        {
            return -1;
        }
        if (x + p.w > width)
        {
            x = 0;
            y += shelf;
            shelf = 0;
        }
        p.x = x;
        p.y = y;
        x += p.w;
        shelf = za::max(shelf, p.h);
    }
    const int h = y + shelf;
    return h <= skinMost ? h : -1;
}

void put(za::Vector<byte>& out, int v)
{
    for (int i = 0; i < 4; ++i)
    {
        out.pushBack(static_cast<byte>((static_cast<za::U32>(v) >> (i * 8)) & 0xffu));
    }
}

void putf(za::Vector<byte>& out, float v)
{
    za::U32 u = 0;
    ZA_MEMCPY(&u, &v, sizeof(u));
    put(out, static_cast<int>(u));
}

// The model file of the piece `r` (an alias model: one skin, one frame, its origin its centroid).
[[nodiscard]] byte* buildFile(const Recipe& r, unsigned int* path_id)
{
    const qmodel_t* door = doorModel(r.sub);
    Region          region;
    bool            found = false;
    for (Cached& c : cache)
    {
        if (!found && sameRecipe(c.r, r))
        {
            region = ZA_MOVE(c.region); // (made by children() this frame: taken)
            c.r    = Recipe{};
            found  = true;
        }
    }
    if (!door || (!found && !regionOf(r, door, region)))
    {
        return nullptr;
    }
    const texture_t* main = mainTexture(door);
    // The faces drawn: the door's own where a surface of it lies, every cut; their patches.
    za::Vector<Patch> patches;
    for (za::SizeT i = 0; i < region.polys.size(); ++i)
    {
        const Poly& poly = region.polys[i];
        if (poly.cut < 0)
        {
            continue;
        }
        glm::dvec3 c{0.0};
        for (const glm::dvec3& q : poly.pts)
        {
            c += q;
        }
        c /= static_cast<double>(poly.pts.size());
        Patch p;
        p.poly = i;
        if (poly.cut == 0)
        {
            const msurface_t* s = surfaceOn(door, poly.n, poly.d, c);
            if (!s)
            {
                continue; // (inside the door: between two of its parts)
            }
            p.tex = texOf(door, *s);
            for (int k = 0; k < 2; ++k)
            {
                for (int m = 0; m < 4; ++m)
                {
                    p.vecs[k][m] = s->texinfo->vecs[k][m];
                }
            }
        }
        else
        {
            // A cut: the main texture at the world's alignment (Quake's default axes for its plane).
            p.tex                 = main;
            const glm::dvec3 an   = glm::abs(poly.n);
            const int        axis = an.z >= an.x && an.z >= an.y ? 2 : (an.x >= an.y ? 0 : 1);
            const int        su = axis == 0 ? 1 : 0, tv = axis == 2 ? 1 : 2;
            p.vecs[0][su] = 1.0;
            p.vecs[1][tv] = -1.0;
        }
        if (!p.tex || !p.tex->width || !p.tex->height)
        {
            continue;
        }
        double smin = 1e30, smax = -1e30, tmin = 1e30, tmax = -1e30;
        for (const glm::dvec3& q : poly.pts)
        {
            smin = za::min(smin, texel(p, 0, q));
            smax = za::max(smax, texel(p, 0, q));
            tmin = za::min(tmin, texel(p, 1, q));
            tmax = za::max(tmax, texel(p, 1, q));
        }
        p.smin = za::floor(smin);
        p.tmin = za::floor(tmin);
        p.sw   = za::max(za::ceil(smax) - p.smin, 1.0);
        p.th   = za::max(za::ceil(tmax) - p.tmin, 1.0);
        patches.pushBack(p);
    }
    if (patches.empty())
    {
        return nullptr;
    }
    // The skin: as wide as the widest patch (a multiple of 4, 32 .. skinMost); halved texels until it fits.
    double widest = 0.0;
    for (const Patch& p : patches)
    {
        widest = za::max(widest, p.sw);
    }
    double scale  = 1.0;
    int    width  = 0;
    int    height = -1;
    for (int tries = 0; tries < 8 && height < 0; ++tries, scale *= 0.5)
    {
        width  = za::clamp((static_cast<int>(za::ceil(widest * scale)) + 2 * patchPad + 3) & ~3, 32, skinMost);
        width  = za::max(width, za::min(skinMost, 128));
        height = pack(patches, scale, width);
        if (height >= 0)
        {
            break;
        }
    }
    if (height < 0)
    {
        return nullptr;
    }
    height = za::max(height, 4);
    za::Vector<byte> skin;
    skin.resize(static_cast<za::SizeT>(width * height), static_cast<byte>(0));
    for (const Patch& p : patches)
    {
        const byte* px = reinterpret_cast<const byte*>(p.tex + 1);
        const int   tw = static_cast<int>(p.tex->width), tht = static_cast<int>(p.tex->height);
        for (int y = 0; y < p.h; ++y)
        {
            const double tt = p.tmin + (static_cast<double>(y - patchPad) + 0.5) / scale;
            const int    ty = ((static_cast<int>(za::floor(tt)) % tht) + tht) % tht;
            for (int x = 0; x < p.w; ++x)
            {
                const double ss = p.smin + (static_cast<double>(x - patchPad) + 0.5) / scale;
                const int    tx = ((static_cast<int>(za::floor(ss)) % tw) + tw) % tw;
                skin[static_cast<za::SizeT>((p.y + y) * width + p.x + x)] = px[ty * tw + tx];
            }
        }
    }
    // The vertices: each face's corners its own (its texels, its normal), round the centroid.
    int numVerts = 0, numTris = 0;
    for (const Patch& p : patches)
    {
        const int n = static_cast<int>(region.polys[p.poly].pts.size());
        numVerts += n;
        numTris += n - 2;
    }
    if (numVerts > MAXALIASVERTS || numTris > MAXALIASTRIS_QS)
    {
        return nullptr;
    }
    glm::vec3 lo{1e9f}, hi{-1e9f};
    float     radius = 0.f;
    for (const Patch& p : patches)
    {
        for (const glm::dvec3& q : region.polys[p.poly].pts)
        {
            const glm::vec3 v{q - region.centroid};
            lo     = glm::min(lo, v);
            hi     = glm::max(hi, v);
            radius = za::max(radius, glm::length(v));
        }
    }
    const glm::vec3  scaleV = glm::max((hi - lo) / 255.f, glm::vec3{1e-4f});
    za::Vector<byte> f;
    f.reserve(static_cast<za::SizeT>(84 + 4 + width * height + numVerts * 16 + numTris * 16 + 64));
    put(f, IDPOLYHEADER);
    put(f, ALIAS_VERSION);
    putf(f, scaleV.x);
    putf(f, scaleV.y);
    putf(f, scaleV.z);
    putf(f, lo.x);
    putf(f, lo.y);
    putf(f, lo.z);
    putf(f, radius);
    putf(f, 0.f);
    putf(f, 0.f);
    putf(f, 0.f);
    put(f, 1); // skins
    put(f, width);
    put(f, height);
    put(f, numVerts);
    put(f, numTris);
    put(f, 1); // frames
    put(f, 0); // ST_SYNC
    put(f, 0); // flags
    putf(f, static_cast<float>(za::cbrt(region.volume)));
    put(f, 0); // ALIAS_SKIN_SINGLE
    for (const byte b : skin)
    {
        f.pushBack(b);
    }
    for (const Patch& p : patches)
    {
        for (const glm::dvec3& q : region.polys[p.poly].pts)
        {
            const int s = p.x + patchPad + static_cast<int>((texel(p, 0, q) - p.smin) * scale + 0.5);
            const int t = p.y + patchPad + static_cast<int>((texel(p, 1, q) - p.tmin) * scale + 0.5);
            put(f, 0); // onseam
            put(f, za::clamp(s, 0, width - 1));
            put(f, za::clamp(t, 0, height - 1));
        }
    }
    int base = 0;
    for (const Patch& p : patches)
    {
        const int n = static_cast<int>(region.polys[p.poly].pts.size());
        for (int k = 2; k < n; ++k)
        {
            put(f, 1); // facesfront
            put(f, base);
            put(f, base + k - 1);
            put(f, base + k);
        }
        base += n;
    }
    const auto quant = [&](const glm::vec3& v, int i)
    { return static_cast<byte>(za::clamp(static_cast<int>((v[i] - lo[i]) / scaleV[i] + 0.5f), 0, 255)); };
    put(f, 0); // ALIAS_SINGLE
    for (const glm::vec3& b : {lo, hi})
    {
        f.pushBack(quant(b, 0));
        f.pushBack(quant(b, 1));
        f.pushBack(quant(b, 2));
        f.pushBack(0);
    }
    char frameName[16]{};
    q_strlcpy(frameName, "doorbit", sizeof(frameName));
    for (const char c : frameName)
    {
        f.pushBack(static_cast<byte>(c));
    }
    for (const Patch& p : patches)
    {
        const Poly& poly = region.polys[p.poly];
        const byte  ni   = mdlbuild::nearestNormal(glm::vec3{poly.n});
        for (const glm::dvec3& q : poly.pts)
        {
            const glm::vec3 v{q - region.centroid};
            f.pushBack(quant(v, 0));
            f.pushBack(quant(v, 1));
            f.pushBack(quant(v, 2));
            f.pushBack(ni);
        }
    }
    byte* out = static_cast<byte*>(VR_HeapMalloc(f.size() + 1));
    ZA_MEMCPY(out, f.data(), f.size());
    out[f.size()] = 0;
    com_filesize  = static_cast<int>(f.size());
    if (path_id)
    {
        *path_id = 0;
    }
    return out;
}

void fill(const Region& region, const qmodel_t* door, Info& out)
{
    out.centroid = glm::vec3{region.centroid};
    out.volume   = static_cast<float>(region.volume);
    out.lo       = glm::vec3{region.lo};
    out.hi       = glm::vec3{region.hi};
    out.size     = static_cast<float>(za::cbrt(region.volume));
    if (const texture_t* t = mainTexture(door))
    {
        q_strlcpy(out.texture, t->name, sizeof(out.texture));
    }
}

} // namespace

za::U32 seedFor(const char* map, int sub)
{
    const za::U32 h = hashStr(map ? map : "") ^ (static_cast<za::U32>(sub) * 0x9e3779b1u);
    return h ? h : 1u;
}

bool name(const Recipe& r, char (&out)[MAX_QPATH])
{
    int n = q_snprintf(out, sizeof(out), "%s%d_%08x", prefix, r.sub, static_cast<unsigned>(r.seed));
    for (int k = 0; k < r.depth && n > 0 && n < MAX_QPATH; ++k)
    {
        n += q_snprintf(out + n, sizeof(out) - static_cast<za::SizeT>(n), "%s%do%d", k ? "-" : "_", r.index[k], r.count[k]);
    }
    return n > 0 && n < MAX_QPATH;
}

bool parse(const char* nm, Recipe& out)
{
    const za::SizeT pl = ZA_STRLEN(prefix);
    if (!nm || ZA_STRNCMP(nm, prefix, pl) != 0)
    {
        return false;
    }
    out             = Recipe{};
    const char* p   = nm + pl;
    char*       end = nullptr;
    out.sub         = static_cast<int>(strtol(p, &end, 10));
    if (end == p || *end != '_')
    {
        return false;
    }
    p        = end + 1;
    out.seed = static_cast<za::U32>(strtoul(p, &end, 16));
    if (end == p)
    {
        return false;
    }
    p = end;
    while (*p == '_' || *p == '-')
    {
        if (out.depth >= maxDepth)
        {
            return false;
        }
        ++p;
        const int i = static_cast<int>(strtol(p, &end, 10));
        if (end == p || *end != 'o')
        {
            return false;
        }
        p           = end + 1;
        const int n = static_cast<int>(strtol(p, &end, 10));
        if (end == p || n < 2 || n > maxCount || i < 0 || i >= n)
        {
            return false;
        }
        out.index[out.depth] = i;
        out.count[out.depth] = n;
        out.depth++;
        p = end;
    }
    return *p == '\0' && out.sub > 0;
}

Recipe child(const Recipe& r, int i, int n)
{
    Recipe c = r;
    if (c.depth < maxDepth)
    {
        c.index[c.depth] = i;
        c.count[c.depth] = n;
        c.depth++;
    }
    return c;
}

int countFor(const Recipe& parent, int lo, int hi)
{
    lo        = za::clamp(lo, 2, maxCount);
    hi        = za::clamp(hi, lo, maxCount);
    za::U32 s = levelSeed(parent, parent.depth) ^ 0x3c6ef372u;
    s         = s ? s : 1u;
    return lo + static_cast<int>(vrand::xorshift32(s) % static_cast<za::U32>(hi - lo + 1));
}

bool info(const Recipe& r, Info& out)
{
    out                  = Info{};
    const qmodel_t* door = doorModel(r.sub);
    Region          region;
    if (!door || !regionOf(r, door, region))
    {
        return false;
    }
    fill(region, door, out);
    return true;
}

int children(const Recipe& parent, int n, Info* out, bool* ok)
{
    cache.clear();
    const qmodel_t*   door = doorModel(parent.sub);
    Region            region;
    za::Vector<Part>  parts;
    za::Vector<Plane> cells;
    if (!door || n < 2 || n > maxCount || !regionOf(parent, door, region, parts, cells))
    {
        return 0;
    }
    za::Vector<glm::dvec3> sites;
    if (!sitesFor(region, levelSeed(parent, parent.depth), n, sites))
    {
        return 0;
    }
    const za::SizeT   base = cells.size();
    za::Vector<Plane> mine = cells;
    int               made = 0;
    for (int i = 0; i < n; ++i)
    {
        mine.resize(base);
        addCell(mine, sites, i);
        Cached c{child(parent, i, n), Region{}};
        ok[i]  = build(parts, mine, c.region);
        out[i] = Info{};
        if (ok[i])
        {
            fill(c.region, door, out[i]);
            cache.pushBack(ZA_MOVE(c));
            made++;
        }
    }
    return made;
}

bool mainTextureOf(int sub, char (&out)[16])
{
    const qmodel_t*  door = doorModel(sub);
    const texture_t* t    = door ? mainTexture(door) : nullptr;
    out[0]                = '\0';
    if (t)
    {
        q_strlcpy(out, t->name, sizeof(out));
    }
    return t != nullptr;
}

byte* derivedFile(const char* nm, unsigned int* path_id)
{
    Recipe r;
    return parse(nm, r) ? buildFile(r, path_id) : nullptr;
}

bool isModel(const char* nm)
{
    return nm && ZA_STRNCMP(nm, prefix, ZA_STRLEN(prefix)) == 0;
}

} // namespace qvr::geomoddoors::frac
