// vr_shootlights.cpp -- shootlights: the world's lamps shot out (vr_shootlights.hpp). The lamps found from the
// textures' texels and a world's surfaces (either side's world). The server's damage, broken lamps, saves and messages:
// vr_shootlights_server.cpp; the client's side: vr_shootlights_client.cpp.

#include "vr_shootlights.hpp"
#include "vr_shootlights_internal.hpp"

#include "q_types.h"
#include <string.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/mat3x3.hpp>
#include <glm/matrix.hpp>
#include "common.h"
#include "gl_model.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_geomodtex.hpp"

namespace qvr::shootlights
{

// ---- The lamps of a world ---------------------------------------------------------------------------------------------

namespace
{

constexpr int    minTexels    = 8;     // a region this big or more is a lamp
constexpr int    mostTiles    = 4096;  // a surface's tiles looked at, at most (a region's)
constexpr double onFace       = 0.3;   // a lamp: this share of its region's box on the face, at least
constexpr double onBandFace   = 0.01;  // ... a band's: any sliver (its cluster breaks as one; none left lit)
constexpr double bandTouch    = 2.0;   // a band's lamps this near each other are one light
constexpr float  mostGlow     = 0.75f; // auto: a texture glowing over more of it is no lamp (a lava rock, a sign)
constexpr int    labelTexMost = 1024;  // a texture's side, at most

[[nodiscard]] int wrapIndex(int v, int n)
{
    const int m = v % n;
    return m < 0 ? m + n : m;
}

// The longest run of unoccupied places round a ring of `n`: the occupied ones begin after it (`start`), `len` long.
void span(const za::Vector<za::U8>& occupied, int n, int& start, int& len)
{
    int free = -1;
    for (int i = 0; i < n && free < 0; i++)
    {
        free = occupied[static_cast<za::SizeT>(i)] ? -1 : i;
    }
    if (free < 0)
    {
        start = 0;
        len   = n;
        return;
    }
    int bestStart = free, bestLen = 0, runStart = free, runLen = 0;
    for (int k = 0; k < n; k++)
    {
        const int i = (free + k) % n;
        if (!occupied[static_cast<za::SizeT>(i)])
        {
            runStart = runLen == 0 ? i : runStart;
            runLen++;
            if (runLen > bestLen)
            {
                bestLen   = runLen;
                bestStart = runStart;
            }
        }
        else
        {
            runLen = 0;
        }
    }
    start = (bestStart + bestLen) % n;
    len   = n - bestLen;
}

} // namespace

void findRegions(const texture_t* t, TexLamps& out)
{
    out     = TexLamps{};
    out.tex = t;
    if (!t || t->width == 0 || t->height == 0 || t->width > labelTexMost || t->height > labelTexMost ||
        t->name[0] == '*' || !q_strncasecmp(t->name, "sky", 3))
    {
        return;
    }
    const int          W = static_cast<int>(t->width), H = static_cast<int>(t->height);
    const za::SizeT    n  = static_cast<za::SizeT>(W) * static_cast<za::SizeT>(H);
    const za::U8*      px = reinterpret_cast<const za::U8*>(t + 1);
    za::Vector<za::U8> glow(n), dil(n), mask(n);
    int                glowing = 0;
    for (za::SizeT i = 0; i < n; i++)
    {
        glow[i] = px[i] >= 224 ? 1 : 0;
        glowing += glow[i];
    }
    if (glowing < minTexels)
    {
        return;
    }
    out.W         = W;
    out.H         = H;
    out.glow      = static_cast<float>(glowing) / static_cast<float>(n);
    const auto at = [&](const za::Vector<za::U8>& m, int x, int y)
    { return m[static_cast<za::SizeT>(wrapIndex(y, H) * W + wrapIndex(x, W))]; };
    // (closed: a lamp's darker pixels inside it are the lamp's)
    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < W; x++)
        {
            za::U8 any = 0;
            for (int dy = -1; dy <= 1 && !any; dy++)
            {
                for (int dx = -1; dx <= 1 && !any; dx++)
                {
                    any = at(glow, x + dx, y + dy);
                }
            }
            dil[static_cast<za::SizeT>(y * W + x)] = any;
        }
    }
    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < W; x++)
        {
            za::U8 all = 1;
            for (int dy = -1; dy <= 1 && all; dy++)
            {
                for (int dx = -1; dx <= 1 && all; dx++)
                {
                    all = at(dil, x + dx, y + dy);
                }
            }
            const za::SizeT i = static_cast<za::SizeT>(y * W + x);
            mask[i]           = glow[i] || all ? 1 : 0;
        }
    }
    // (joined 8-way, across the tile's edges)
    out.label.assign(n, noRegion);
    za::Vector<int> comp(n, -1), stack, cells;
    int             comps = 0;
    for (za::SizeT seed = 0; seed < n; seed++)
    {
        if (!mask[seed] || comp[seed] >= 0)
        {
            continue;
        }
        cells.clear();
        stack.clear();
        stack.pushBack(static_cast<int>(seed));
        comp[seed] = comps;
        while (!stack.empty())
        {
            const int j = stack.back();
            stack.popBack();
            cells.pushBack(j);
            const int x = j % W, y = j / W;
            for (int dy = -1; dy <= 1; dy++)
            {
                for (int dx = -1; dx <= 1; dx++)
                {
                    const za::SizeT k = static_cast<za::SizeT>(wrapIndex(y + dy, H) * W + wrapIndex(x + dx, W));
                    if (mask[k] && comp[k] < 0)
                    {
                        comp[k] = comps;
                        stack.pushBack(static_cast<int>(k));
                    }
                }
            }
        }
        comps++;
        if (static_cast<int>(cells.size()) < minTexels || out.regions.size() >= static_cast<za::SizeT>(noRegion))
        {
            continue;
        }
        const za::U8       r = static_cast<za::U8>(out.regions.size());
        za::Vector<za::U8> cols(static_cast<za::SizeT>(W), 0), rows(static_cast<za::SizeT>(H), 0);
        for (const int j : cells)
        {
            out.label[static_cast<za::SizeT>(j)] = r;
            cols[static_cast<za::SizeT>(j % W)]  = 1;
            rows[static_cast<za::SizeT>(j / W)]  = 1;
        }
        Region g;
        span(cols, W, g.x0, g.w);
        span(rows, H, g.y0, g.h);
        g.texels  = static_cast<int>(cells.size());
        g.band    = g.w == W || g.h == H;
        double cs = 0.0, ct = 0.0;
        for (const int j : cells)
        {
            cs += wrapIndex(j % W - g.x0, W) + 0.5;
            ct += wrapIndex(j / W - g.y0, H) + 0.5;
        }
        g.cs = cs / static_cast<double>(cells.size());
        g.ct = ct / static_cast<double>(cells.size());
        g.mask.assign(static_cast<za::SizeT>(g.w) * static_cast<za::SizeT>(g.h), 0);
        for (int v = 0; v < g.h; v++)
        {
            for (int u = 0; u < g.w; u++)
            {
                g.mask[static_cast<za::SizeT>(
                    v * g.w + u)] = out.label[static_cast<za::SizeT>(wrapIndex(g.y0 + v, H) * W + wrapIndex(g.x0 + u, W))] == r
                                        ? 1
                                        : 0;
            }
        }
        out.regions.pushBack(ZA_MOVE(g));
    }
}

namespace
{

// The polygon `poly` (texture space) cut to s >= a (sign 1) or s <= a (sign -1) on axis `axis`.
void clipAxis(za::Vector<glm::dvec2>& poly, int axis, double a, double sign, za::Vector<glm::dvec2>& scratch)
{
    scratch.clear();
    const za::SizeT n = poly.size();
    for (za::SizeT k = 0; k < n; k++)
    {
        const glm::dvec2& p  = poly[k];
        const glm::dvec2& q  = poly[(k + 1) % n];
        const double      dp = (p[axis] - a) * sign, dq = (q[axis] - a) * sign;
        if (dp >= 0.0)
        {
            scratch.pushBack(p);
        }
        if ((dp >= 0.0) != (dq >= 0.0))
        {
            scratch.pushBack(p + (q - p) * (dp / (dp - dq)));
        }
    }
    poly.swap(scratch);
}

[[nodiscard]] double area(const za::Vector<glm::dvec2>& poly)
{
    double a = 0.0;
    for (za::SizeT k = 0; k < poly.size(); k++)
    {
        const glm::dvec2& p = poly[k];
        const glm::dvec2& q = poly[(k + 1) % poly.size()];
        a += p.x * q.y - q.x * p.y;
    }
    return za::abs(a) * 0.5;
}

[[nodiscard]] bool insidePoly(const za::Vector<glm::dvec2>& poly, const glm::dvec2& p)
{
    int sign = 0;
    for (za::SizeT k = 0; k < poly.size(); k++)
    {
        const glm::dvec2& a = poly[k];
        const glm::dvec2& b = poly[(k + 1) % poly.size()];
        const double      c = (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
        const int         s = c > 1e-9 ? 1 : (c < -1e-9 ? -1 : 0);
        if (s != 0 && sign != 0 && s != sign)
        {
            return false;
        }
        sign = s != 0 ? s : sign;
    }
    return true;
}

int findRoot(za::Vector<int>& parent, int i)
{
    while (parent[static_cast<za::SizeT>(i)] != i)
    {
        parent[static_cast<za::SizeT>(i)] = parent[static_cast<za::SizeT>(parent[static_cast<za::SizeT>(i)])];
        i                                 = parent[static_cast<za::SizeT>(i)];
    }
    return i;
}

// The lamps of world surface `item`.
void surfaceLamps(World& w, const qmodel_t& m, int item, za::Vector<glm::dvec2>& poly, za::Vector<glm::dvec2>& scratch)
{
    const msurface_t& s = m.surfaces[m.firstmodelsurface + item];
    if (!s.texinfo || !s.plane || s.numedges < 3 || (s.flags & (SURF_DRAWSKY | SURF_DRAWTURB)) ||
        s.texinfo->texnum < 0 || s.texinfo->texnum >= static_cast<int>(w.textures.size()))
    {
        return;
    }
    const TexLamps& tl = w.textures[static_cast<za::SizeT>(s.texinfo->texnum)];
    if (tl.regions.empty())
    {
        return;
    }
    const float*     vs = s.texinfo->vecs[0];
    const float*     vt = s.texinfo->vecs[1];
    const glm::dvec3 S{vs[0], vs[1], vs[2]}, T{vt[0], vt[1], vt[2]};
    const glm::dvec3 N{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
    const double     side = (s.flags & SURF_PLANEBACK) ? -1.0 : 1.0;
    // (texture space to the plane: the rows S, T, N)
    const glm::dmat3 rows = glm::transpose(glm::dmat3{S, T, N});
    if (za::abs(glm::determinant(rows)) < 1e-9)
    {
        return;
    }
    const glm::dmat3 toWorld = glm::inverse(rows);
    const auto       world   = [&](const glm::dvec2& st)
    { return toWorld * glm::dvec3{st.x - vs[3], st.y - vt[3], static_cast<double>(s.plane->dist)}; };
    za::Vector<glm::dvec2> face;
    glm::dvec2             lo{1e30}, hi{-1e30};
    for (int k = 0; k < s.numedges; k++)
    {
        const int        e = m.surfedges[s.firstedge + k];
        const float*     v = m.vertexes[e >= 0 ? m.edges[e].v[0] : m.edges[-e].v[1]].position;
        const glm::dvec3 p{v[0], v[1], v[2]};
        const glm::dvec2 st{glm::dot(p, S) + vs[3], glm::dot(p, T) + vt[3]};
        face.pushBack(st);
        lo = glm::min(lo, st);
        hi = glm::max(hi, st);
    }
    const double W = tl.W, H = tl.H;
    for (za::SizeT r = 0; r < tl.regions.size(); r++)
    {
        const Region& g  = tl.regions[r];
        const int     i0 = static_cast<int>(za::floor((lo.x - g.x0 - g.w) / W)),
                      i1 = static_cast<int>(za::floor((hi.x - g.x0) / W));
        const int     j0 = static_cast<int>(za::floor((lo.y - g.y0 - g.h) / H)),
                      j1 = static_cast<int>(za::floor((hi.y - g.y0) / H));
        if ((i1 - i0 + 1) * (j1 - j0 + 1) > mostTiles)
        {
            continue;
        }
        for (int j = j0; j <= j1; j++)
        {
            for (int i = i0; i <= i1; i++)
            {
                const double a = i * W + g.x0, b = j * H + g.y0;
                poly = face;
                clipAxis(poly, 0, a, 1.0, scratch);
                clipAxis(poly, 0, a + g.w, -1.0, scratch);
                clipAxis(poly, 1, b, 1.0, scratch);
                clipAxis(poly, 1, b + g.h, -1.0, scratch);
                if (poly.size() < 3 || area(poly) < (g.band ? onBandFace : onFace) * g.w * g.h)
                {
                    continue;
                }
                Lamp l;
                l.surface         = item;
                l.region          = static_cast<int>(r);
                l.ti              = i;
                l.tj              = j;
                l.texture         = s.texinfo->texnum;
                l.normal          = N * side;
                glm::dvec2 middle = glm::dvec2{a + g.cs, b + g.ct};
                if (!insidePoly(poly, middle))
                {
                    middle = glm::dvec2{0.0};
                    for (const glm::dvec2& p : poly)
                    {
                        middle += p / static_cast<double>(poly.size());
                    }
                }
                l.centre = world(middle);
                l.lo     = glm::dvec3{1e30};
                l.hi     = glm::dvec3{-1e30};
                for (const glm::dvec2& p : poly)
                {
                    const glm::dvec3 q = world(p);
                    l.lo               = glm::min(l.lo, q);
                    l.hi               = glm::max(l.hi, q);
                    l.poly.pushBack(glm::vec3{q});
                    l.uv.pushBack(glm::vec2{(p.x - a) / g.w, (p.y - b) / g.h});
                }
                w.lamps.pushBack(ZA_MOVE(l));
            }
        }
    }
}

} // namespace

void buildWorld(World& w, const qmodel_t* m)
{
    w       = World{};
    w.model = m;
    if (!m)
    {
        return;
    }
    q_strlcpy(w.name, m->name, sizeof(w.name));
    w.surfaces = m->nummodelsurfaces;
    w.textures.resize(static_cast<za::SizeT>(za::max(m->numtextures, 0)));
    for (int k = 0; k < m->numtextures; k++)
    {
        findRegions(m->textures[k], w.textures[static_cast<za::SizeT>(k)]);
    }
    za::Vector<glm::dvec2> poly, scratch;
    w.first.resize(static_cast<za::SizeT>(m->nummodelsurfaces) + 1);
    for (int i = 0; i < m->nummodelsurfaces; i++)
    {
        w.first[static_cast<za::SizeT>(i)] = static_cast<int>(w.lamps.size());
        surfaceLamps(w, *m, i, poly, scratch);
    }
    w.first.back() = static_cast<int>(w.lamps.size());
    // (a band's lamps that touch: one light)
    za::Vector<int> parent(w.lamps.size());
    for (za::SizeT i = 0; i < w.lamps.size(); i++)
    {
        parent[i] = static_cast<int>(i);
    }
    for (za::SizeT i = 0; i < w.lamps.size(); i++)
    {
        const Lamp& a = w.lamps[i];
        if (!w.region(a).band)
        {
            continue;
        }
        for (za::SizeT j = i + 1; j < w.lamps.size(); j++)
        {
            const Lamp& b = w.lamps[j];
            if (b.texture != a.texture || b.region != a.region || glm::any(glm::greaterThan(a.lo - bandTouch, b.hi)) ||
                glm::any(glm::greaterThan(b.lo - bandTouch, a.hi)))
            {
                continue;
            }
            parent[static_cast<za::SizeT>(findRoot(parent, static_cast<int>(i)))] = findRoot(parent, static_cast<int>(j));
        }
    }
    for (za::SizeT i = 0; i < w.lamps.size(); i++)
    {
        w.lamps[i].cluster = findRoot(parent, static_cast<int>(i));
    }
}

const Region& World::region(const Lamp& l) const
{
    return textures[static_cast<za::SizeT>(l.texture)].regions[static_cast<za::SizeT>(l.region)];
}

bool World::current(const qmodel_t* m) const
{
    return m && model == m && surfaces == m->nummodelsurfaces && !strcmp(name, m->name);
}

int World::find(int surface, int region, int ti, int tj) const
{
    if (surface < 0 || surface >= surfaces || first.empty())
    {
        return -1;
    }
    for (int i = first[static_cast<za::SizeT>(surface)]; i < first[static_cast<za::SizeT>(surface) + 1]; i++)
    {
        const Lamp& l = lamps[static_cast<za::SizeT>(i)];
        if (l.region == region && l.ti == ti && l.tj == tj)
        {
            return i;
        }
    }
    return -1;
}

namespace
{

// Whether p (on world surface `s`'s plane) lies on the face.
[[nodiscard]] bool onSurface(const qmodel_t& m, const msurface_t& s, const glm::dvec3& p)
{
    for (int i = 0; i < 3; i++)
    {
        if (p[i] < s.mins[i] - 0.5 || p[i] > s.maxs[i] + 0.5)
        {
            return false;
        }
    }
    const glm::dvec3 n{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
    int              sign = 0;
    for (int k = 0; k < s.numedges; k++)
    {
        const int        e0 = m.surfedges[s.firstedge + k];
        const int        e1 = m.surfedges[s.firstedge + (k + 1) % s.numedges];
        const float*     a  = m.vertexes[e0 >= 0 ? m.edges[e0].v[0] : m.edges[-e0].v[1]].position;
        const float*     b  = m.vertexes[e1 >= 0 ? m.edges[e1].v[0] : m.edges[-e1].v[1]].position;
        const glm::dvec3 A{a[0], a[1], a[2]}, B{b[0], b[1], b[2]};
        const double     len = glm::length(B - A);
        if (len < 1e-6)
        {
            continue;
        }
        const double c  = glm::dot(glm::cross(B - A, p - A), n) / len;
        const int    sg = c > 0.25 ? 1 : (c < -0.25 ? -1 : 0);
        if (sg != 0 && sign != 0 && sg != sign)
        {
            return false;
        }
        sign = sg != 0 ? sg : sign;
    }
    return true;
}

// The first world surface the line a -> b crosses (its item; -1 none) and where (RecursiveLightPoint's walk).
int surfaceAlong(const qmodel_t& m, const mnode_t* node, const glm::dvec3& a, const glm::dvec3& b, glm::dvec3& hit, int depth)
{
    if (!node || node->contents < 0 || depth > 256)
    {
        return -1;
    }
    const mplane_t*  pl = node->plane;
    const glm::dvec3 n{pl->normal[0], pl->normal[1], pl->normal[2]};
    const double     fa = glm::dot(n, a) - pl->dist, fb = glm::dot(n, b) - pl->dist;
    const int        side = fa < 0.0 ? 1 : 0;
    if ((fb < 0.0) == (fa < 0.0))
    {
        return surfaceAlong(m, node->children[side], a, b, hit, depth + 1);
    }
    const glm::dvec3 mid = a + (b - a) * (fa / (fa - fb));
    const int        r   = surfaceAlong(m, node->children[side], a, mid, hit, depth + 1);
    if (r >= 0)
    {
        return r;
    }
    for (unsigned k = 0; k < node->numsurfaces; k++)
    {
        const int         idx = static_cast<int>(node->firstsurface + k);
        const msurface_t& s   = m.surfaces[idx];
        if (s.plane && s.numedges >= 3 && !(s.flags & (SURF_DRAWSKY | SURF_DRAWTURB)) && onSurface(m, s, mid))
        {
            hit = mid;
            return idx - m.firstmodelsurface;
        }
    }
    return surfaceAlong(m, node->children[side ^ 1], mid, b, hit, depth + 1);
}

} // namespace

int lampAlong(const World& w, const qmodel_t& m, const glm::dvec3& a, const glm::dvec3& b, glm::dvec3& hit)
{
    if (w.lamps.empty() || !m.nodes)
    {
        return -1;
    }
    const int item = surfaceAlong(m, m.nodes, a, b, hit, 0);
    if (item < 0 || item >= m.nummodelsurfaces)
    {
        return -1;
    }
    const msurface_t& s = m.surfaces[m.firstmodelsurface + item];
    if (!s.texinfo || s.texinfo->texnum < 0 || s.texinfo->texnum >= static_cast<int>(w.textures.size()))
    {
        return -1;
    }
    const TexLamps& tl = w.textures[static_cast<za::SizeT>(s.texinfo->texnum)];
    if (tl.regions.empty())
    {
        return -1;
    }
    const float* vs = s.texinfo->vecs[0];
    const float* vt = s.texinfo->vecs[1];
    const double st = hit.x * vs[0] + hit.y * vs[1] + hit.z * vs[2] + vs[3];
    const double tt = hit.x * vt[0] + hit.y * vt[1] + hit.z * vt[2] + vt[3];
    const int    x = static_cast<int>(za::floor(st)), y = static_cast<int>(za::floor(tt));
    const za::U8 r = tl.label[static_cast<za::SizeT>(wrapIndex(y, tl.H) * tl.W + wrapIndex(x, tl.W))];
    if (r == noRegion)
    {
        return -1; // (the lamp's frame, the wall round it)
    }
    const Region& g = tl.regions[r];
    return w.find(item, r, static_cast<int>(za::floor((st - g.x0) / tl.W)), static_cast<int>(za::floor((tt - g.y0) / tl.H)));
}

// ---- Texture marks ------------------------------------------------------------------------------------------------

bool autoShootable(const TexLamps& tl)
{
    return !tl.regions.empty() && tl.tex && tl.tex->name[0] != '+' && tl.tex->name[0] != '-' && tl.glow <= mostGlow;
}

bool markedShootable(const TexLamps& tl)
{
    if (tl.regions.empty() || !tl.tex)
    {
        return false;
    }
    const geomodtex::Marks m = geomodtex::marksOf(tl.tex->name);
    return m.lightShoot < 0 ? autoShootable(tl) : m.lightShoot != 0;
}

int lampsOf(const texture_t* t)
{
    TexLamps tl;
    findRegions(t, tl);
    return static_cast<int>(tl.regions.size());
}

bool shootable(const texture_t* t)
{
    TexLamps tl;
    findRegions(t, tl);
    return markedShootable(tl);
}

} // namespace qvr::shootlights
