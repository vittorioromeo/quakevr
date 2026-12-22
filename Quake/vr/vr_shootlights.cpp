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
#include <glm/trigonometric.hpp>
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
#include "vr_lightfixtures.hpp"
#include "vr_palette.h"
#include "tunables/vr_tunables_shootlights.hpp"

namespace qvr::shootlights
{

// ---- The lamps of a world ---------------------------------------------------------------------------------------------

namespace
{

constexpr int minTexels = 8;    // a region this big or more is a lamp (on a small texture: minTexelsOf)
constexpr int mostTiles = 4096; // a surface's tiles looked at, at most (a region's)
// a lamp: this share of its region's box on the face, at least, or this many texels of it (lampverdicts2: was 0.3 of
// boxes that reached to the texture's edge; on the local games' maps 14 of 29000 faces with a lamp that show some of
// its glow lost it, 1600 that had none have one, and 4700 faces that show none of its glow no longer have one)
constexpr double onFace       = 0.15;
constexpr double onFaceTexels = 32.0;
// lampverdicts: on a face of a light so marked (lightshoot 1), also a part of a lamp that is this share of the face and
// this many texels: a small face cut out of its lamp (Arcane Dimensions' +0fieldmod)
constexpr double litFace       = 0.4;
constexpr double litFaceTexels = 16.0;
constexpr double onBandFace    = 0.01;  // ... a band's: any sliver (its cluster breaks as one; none left lit)
constexpr double bandTouch     = 2.0;   // a band's lamps this near each other are one light
constexpr float  mostGlow      = 0.75f; // auto: a texture glowing over more of it is no lamp (a lava rock, a sign)
constexpr int    labelTexMost  = 1024;  // a texture's side, at most
// shootlights2: a light texture painted without fullbrights (id's tlight10, tlight08): its texels this bright (the
// brightest channel) are its lamps; every lamp grown this many texels (tlight02's lit yellow rim, tlight11's edges)
constexpr int autoCut  = 200;
constexpr int autoGrow = 2;
// shootlights5: a light panel painted without fullbrights whose name says nothing (Dawn of the Machine's mg_tech04_8g,
// mg_cwall1_1b; Dimension of the Machine's ceil1_17, ceil1_7): its texels at autoCut or brighter are its lamps when
// they are that bright over the texture's median this many times and no more than panelMost of it (a pale stone, a
// white tile, a sign: no lamp)
constexpr double panelLift = 2.2;
constexpr double panelMost = 0.30;
// ... and a glowing texture of these names is no lamp unmarked (Dimension of the Machine's TF_Lava: a blast by it
// broke hundreds of "lamps")
constexpr const char* notLamps[] = {"lava", "magma", "fire", "flame"};
constexpr int         mostFrames = 10; // an animation's frames, at most (+0 to +9, +a to +j)

// A lamp's least texels: 8, on a small texture (Dimension of the Machine's 16x16 ceil1_4: lamps of 4-6) a 64th of it,
// 4 at least.
[[nodiscard]] int minTexelsOf(za::SizeT n)
{
    return za::max(4, za::min(minTexels, static_cast<int>(n / 64)));
}

[[nodiscard]] int wrapIndex(int v, int n)
{
    const int m = v % n;
    return m < 0 ? m + n : m;
}

// The longest run of unoccupied places round a ring of `n`: the occupied ones begin after it (`start`), `len` long.
void span(const za::Vector<za::U8>& occupied, int n, int& start, int& len)
{
    // (from a free place right after an occupied one: the run that wraps round the ring's end is counted whole.
    // lampverdicts2: from the first free place, most lamps' boxes reached to the texture's edge, and a face cut close
    // round one, Quoth's ceil_nu5, held too little of it to have a lamp)
    int free = -1;
    for (int i = 0; i < n && free < 0; i++)
    {
        const bool before = occupied[static_cast<za::SizeT>(i > 0 ? i - 1 : n - 1)] != 0;
        free              = before && !occupied[static_cast<za::SizeT>(i)] ? i : -1;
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

// A palette entry's brightest channel (0-255): of the base palette, which a dedicated server has too (the renderer's
// d_8to24table is black there: its lamps would not be the clients').
[[nodiscard]] int brightness(za::U8 index)
{
    const byte* c = VR_BasePalette() + 3 * index;
    return za::max(static_cast<int>(c[0]), za::max(static_cast<int>(c[1]), static_cast<int>(c[2])));
}

// The brightness cut of a texture without (enough) fullbrights (0: none): autoCut for a light texture by name, or
// for a light panel (panelLift, panelMost).
[[nodiscard]] int panelCut(const char* name, const za::U8* px, za::SizeT n, int least)
{
    if (lightfixtures::lightTexture(name))
    {
        return autoCut;
    }
    int counts[256]{};
    for (za::SizeT i = 0; i < n; i++)
    {
        counts[brightness(px[i])]++;
    }
    za::SizeT seen   = 0;
    int       median = 0;
    while (median < 255 && (seen += static_cast<za::SizeT>(counts[median])) * 2 < n)
    {
        median++;
    }
    za::SizeT hot = 0;
    double    sum = 0.0;
    for (int b = autoCut; b < 256; b++)
    {
        hot += static_cast<za::SizeT>(counts[b]);
        sum += static_cast<double>(b) * counts[b];
    }
    const bool panel = hot >= static_cast<za::SizeT>(least) &&
                       static_cast<double>(hot) <= panelMost * static_cast<double>(n) &&
                       sum / static_cast<double>(za::max<za::SizeT>(hot, 1)) >= panelLift * za::max(median, 1);
    return panel ? autoCut : 0;
}

// A texture that is never a lamp, marked or painted: a liquid (*), the sky, a map editor's (lampverdicts: skip, clip,
// hint, trigger..., a "...skip").
[[nodiscard]] bool neverLamp(const char* name)
{
    if (name[0] == '*')
    {
        return true;
    }
    for (const char* start : {"sky", "skip", "clip", "hint", "trigger", "notexture"})
    {
        if (!q_strncasecmp(name, start, strlen(start)))
        {
            return true;
        }
    }
    const za::SizeT n = strlen(name);
    return n > 4 && !q_strcasecmp(name + n - 4, "skip");
}

// Region `r` of `out`'s labels: its texels `own`.
[[nodiscard]] Region regionOf(const TexLamps& out, int r, const za::Vector<int>& own)
{
    const int          W = out.W, H = out.H;
    za::Vector<za::U8> cols(static_cast<za::SizeT>(W), 0), rows(static_cast<za::SizeT>(H), 0);
    for (const int j : own)
    {
        cols[static_cast<za::SizeT>(j % W)] = 1;
        rows[static_cast<za::SizeT>(j / W)] = 1;
    }
    Region g;
    span(cols, W, g.x0, g.w);
    span(rows, H, g.y0, g.h);
    g.texels  = static_cast<int>(own.size());
    g.band    = g.w == W || g.h == H;
    double cs = 0.0, ct = 0.0;
    for (const int j : own)
    {
        cs += wrapIndex(j % W - g.x0, W) + 0.5;
        ct += wrapIndex(j / W - g.y0, H) + 0.5;
    }
    g.cs = cs / static_cast<double>(own.size());
    g.ct = ct / static_cast<double>(own.size());
    g.mask.assign(static_cast<za::SizeT>(g.w) * static_cast<za::SizeT>(g.h), 0);
    for (int v = 0; v < g.h; v++)
    {
        for (int u = 0; u < g.w; u++)
        {
            const za::U8 l = out.label[static_cast<za::SizeT>(wrapIndex(g.y0 + v, H) * W + wrapIndex(g.x0 + u, W))];
            g.mask[static_cast<za::SizeT>(v * g.w + u)] = l == static_cast<za::U8>(r) ? 1 : 0;
        }
    }
    return g;
}

// `t`'s own regions (findRegions: those of its animation too).
void ownRegions(const texture_t* t, TexLamps& out, bool usePaint)
{
    out     = TexLamps{};
    out.tex = t;
    if (!t || t->width == 0 || t->height == 0 || t->width > labelTexMost || t->height > labelTexMost || neverLamp(t->name))
    {
        return;
    }
    const int              W = static_cast<int>(t->width), H = static_cast<int>(t->height);
    const za::SizeT        n     = static_cast<za::SizeT>(W) * static_cast<za::SizeT>(H);
    const za::U8*          px    = reinterpret_cast<const za::U8*>(t + 1);
    const geomodtex::Marks marks = geomodtex::marksOf(t->name);
    za::Vector<za::U8>     glow(n), dil(n), mask(n);
    // shootlights5: a see-through texture's index 255 (a grate's holes: {mgrate2) is no lamp
    const bool seeThrough = t->name[0] == '{';
    const auto lit        = [&](za::SizeT i) { return px[i] >= 224 && !(seeThrough && px[i] == 255); };
    const int  least      = minTexelsOf(n);
    int        fullbright = 0;
    for (za::SizeT i = 0; i < n; i++)
    {
        fullbright += lit(i) ? 1 : 0;
    }
    // shootlights5: painted by hand (Texture Tweaks > Paint Lamps): its texels exactly, nothing closed or grown
    int                paintW = 0, paintH = 0;
    za::Vector<za::U8> painted;
    const bool paint = usePaint && geomodtex::paintOf(t->name, paintW, paintH, painted) && paintW == W && paintH == H &&
                       painted.size() == n;
    // (what counts as lamp: its fullbrights; a light texture or a light panel without them, its brightest texels; or
    // as marked)
    out.cut     = marks.lightCut >= 0 ? za::min(marks.lightCut, 255)
                                      : (fullbright < least ? panelCut(t->name, px, n, least) : 0);
    out.grow    = paint ? 0 : (marks.lightGrow >= 0 ? za::min(marks.lightGrow, 2) : autoGrow);
    out.painted = paint;
    int glowing = 0;
    for (za::SizeT i = 0; i < n; i++)
    {
        glow[i] = paint ? (painted[i] ? 1 : 0)
                        : (lit(i) || (out.cut > 0 && brightness(px[i]) >= out.cut && !(seeThrough && px[i] == 255)) ? 1 : 0);
        glowing += glow[i];
    }
    if (glowing < (paint ? 1 : least))
    {
        return;
    }
    out.W         = W;
    out.H         = H;
    out.glow      = static_cast<float>(glowing) / static_cast<float>(n);
    const auto at = [&](const za::Vector<za::U8>& m, int x, int y)
    { return m[static_cast<za::SizeT>(wrapIndex(y, H) * W + wrapIndex(x, W))]; };
    // (closed: a lamp's darker pixels inside it are the lamp's; painted masks are already exact)
    if (paint)
    {
        mask = glow;
    }
    else
    {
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
    }
    // (joined 8-way, across the tile's edges; a region of enough texels a lamp)
    out.label.assign(n, noRegion);
    za::Vector<int> comp(n, -1), stack, cells;
    int             comps = 0, regions = 0;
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
        if (static_cast<int>(cells.size()) < (paint ? 1 : least) || regions >= static_cast<int>(noRegion))
        {
            continue;
        }
        for (const int j : cells)
        {
            out.label[static_cast<za::SizeT>(j)] = static_cast<za::U8>(regions);
        }
        regions++;
    }
    // shootlights2: each lamp grown by its rim (a texel next to one lamp only joins it: lamps never merge)
    for (int pass = 0; pass < out.grow; pass++)
    {
        za::Vector<za::U8> was = out.label;
        for (int y = 0; y < H; y++)
        {
            for (int x = 0; x < W; x++)
            {
                const za::SizeT i = static_cast<za::SizeT>(y * W + x);
                if (was[i] != noRegion)
                {
                    continue;
                }
                za::U8 joined = noRegion;
                bool   two    = false;
                for (int dy = -1; dy <= 1; dy++)
                {
                    for (int dx = -1; dx <= 1; dx++)
                    {
                        const za::U8 r = at(was, x + dx, y + dy);
                        two            = two || (r != noRegion && joined != noRegion && r != joined);
                        joined         = r != noRegion ? r : joined;
                    }
                }
                out.label[i] = two ? noRegion : joined;
            }
        }
    }
    za::Vector<za::Vector<int>> each(static_cast<za::SizeT>(regions));
    for (za::SizeT j = 0; j < n; j++)
    {
        if (out.label[j] != noRegion)
        {
            each[out.label[j]].pushBack(static_cast<int>(j));
        }
    }
    for (int r = 0; r < regions; r++)
    {
        out.regions.pushBack(regionOf(out, r, each[static_cast<za::SizeT>(r)]));
    }
}

// The lamps of `t`: its own, or its animation's.
void lampRegions(const texture_t* t, TexLamps& out, bool usePaint)
{
    ownRegions(t, out, usePaint);
    if (!t || !out.regions.empty() || !t->anim_next || neverLamp(t->name) || geomodtex::marksOf(t->name).lightShoot != 1)
    {
        return;
    }
    // lampverdicts: a light by its mark, this frame unlit (the maps' faces carry the frame before it is switched on:
    // Arcane Dimensions' +0bmk_pnl07a, Dawn of the Machine's +0tech03_lght; lit, +a...): its lamps the first lit
    // frame's of its size
    for (const texture_t* first : {static_cast<const texture_t*>(t), static_cast<const texture_t*>(t->alternate_anims)})
    {
        const texture_t* f = first;
        for (int k = 0; f && k < mostFrames; k++, f = f->anim_next)
        {
            TexLamps lit;
            if (f != t && f->width == t->width && f->height == t->height)
            {
                ownRegions(f, lit, usePaint);
            }
            if (!lit.regions.empty())
            {
                out     = ZA_MOVE(lit);
                out.tex = t;
                return;
            }
            if (f->anim_next == first)
            {
                break;
            }
        }
    }
}

// screens: the computer screens of `t` (screens.txt) after its lamps in `out`, each one region, exactly its area: none
// grown, closed or joined to the next. Its lamps stay if a shot breaks them, but one mostly under a screen is the
// screen's (emptied: the others keep their numbers, a saved game's keys).
void addScreens(const texture_t* t, TexLamps& out)
{
    if (!t || t->width == 0 || t->height == 0 || t->width > labelTexMost || t->height > labelTexMost || neverLamp(t->name))
    {
        return;
    }
    const int                         W = static_cast<int>(t->width), H = static_cast<int>(t->height);
    const za::SizeT                   n = static_cast<za::SizeT>(W) * static_cast<za::SizeT>(H);
    za::Vector<geomodtex::ScreenArea> areas;
    if (!geomodtex::screensOf(t->name, W, H, reinterpret_cast<const za::U8*>(t + 1), areas))
    {
        return;
    }
    if (!markedShootable(out) || out.label.size() != n)
    {
        out.label.assign(n, noRegion);
        out.regions.clear();
    }
    out.W                 = W;
    out.H                 = H;
    const za::SizeT lamps = out.regions.size();
    if (lamps + areas.size() >= noRegion)
    {
        return;
    }
    za::Vector<int> under(lamps, 0);
    for (za::SizeT k = 0; k < areas.size(); k++)
    {
        const geomodtex::ScreenArea& a = areas[k];
        Region                       g;
        g.x0     = a.x0;
        g.y0     = a.y0;
        g.w      = a.x1 - a.x0;
        g.h      = a.y1 - a.y0;
        g.cs     = g.w * 0.5;
        g.ct     = g.h * 0.5;
        g.screen = true;
        g.mask.assign(static_cast<za::SizeT>(g.w) * static_cast<za::SizeT>(g.h), 0);
        for (int v = 0; v < g.h; v++)
        {
            for (int u = 0; u < g.w; u++)
            {
                za::U8& label = out.label[static_cast<za::SizeT>((a.y0 + v) * W + a.x0 + u)];
                if (za::min(u, g.w - 1 - u) + za::min(v, g.h - 1 - v) < a.corner || (label != noRegion && label >= lamps))
                {
                    continue; // (a cut corner; another screen's)
                }
                if (label != noRegion)
                {
                    under[label]++;
                }
                label                                       = static_cast<za::U8>(lamps + k);
                g.mask[static_cast<za::SizeT>(v * g.w + u)] = 1;
                g.texels++;
            }
        }
        out.regions.pushBack(ZA_MOVE(g));
    }
    for (za::SizeT r = 0; r < lamps; r++)
    {
        if (under[r] == 0)
        {
            continue;
        }
        const bool      gone = under[r] * 2 >= out.regions[r].texels;
        za::Vector<int> own;
        for (za::SizeT i = 0; i < n; i++)
        {
            if (out.label[i] == r)
            {
                out.label[i] = gone ? noRegion : out.label[i];
                own.pushBack(static_cast<int>(i));
            }
        }
        out.regions[r] = gone || own.empty() ? Region{} : regionOf(out, static_cast<int>(r), own);
    }
    out.screens = true;
}

} // namespace

void findRegions(const texture_t* t, TexLamps& out, bool usePaint, bool screens)
{
    lampRegions(t, out, usePaint);
    if (screens)
    {
        addScreens(t, out);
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

// The lamps of surface `item` (the bsp's) on brush model `sub`.
void surfaceLamps(World& w, const qmodel_t& m, int item, int sub, za::Vector<glm::dvec2>& poly, za::Vector<glm::dvec2>& scratch)
{
    const msurface_t& s = m.surfaces[item];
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
    const double enough = geomodtex::marksOf(tl.tex->name).lightShoot == 1
                              ? za::min(za::max(area(face) * litFace, litFaceTexels), onFaceTexels)
                              : onFaceTexels;
    for (za::SizeT r = 0; r < tl.regions.size(); r++)
    {
        const Region& g = tl.regions[r];
        if (g.texels == 0)
        {
            continue; // (a lamp under a screen: addScreens)
        }
        const int i0 = static_cast<int>(za::floor((lo.x - g.x0 - g.w) / W)),
                  i1 = static_cast<int>(za::floor((hi.x - g.x0) / W));
        const int j0 = static_cast<int>(za::floor((lo.y - g.y0 - g.h) / H)),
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
                const double on = poly.size() < 3 ? 0.0 : area(poly);
                if (poly.size() < 3 || (on < (g.band || g.screen ? onBandFace : onFace) * g.w * g.h && on < enough))
                {
                    continue;
                }
                Lamp l;
                l.surface         = item;
                l.sub             = sub;
                l.region          = static_cast<int>(r);
                l.ti              = i;
                l.tj              = j;
                l.texture         = s.texinfo->texnum;
                l.normal          = N * side;
                l.weight          = g.texels * za::min(on / (g.w * g.h), 1.0); // (its texels on the face)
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
    w.marks = geomodtex::generation();
    if (!m)
    {
        return;
    }
    q_strlcpy(w.name, m->name, sizeof(w.name));
    w.surfaces = m->numsurfaces;
    w.textures.resize(static_cast<za::SizeT>(za::max(m->numtextures, 0)));
    for (int k = 0; k < m->numtextures; k++)
    {
        findRegions(m->textures[k], w.textures[static_cast<za::SizeT>(k)]);
    }
    // (shootlights2: the brush models' surfaces too -- doors, lifts, rising pillars -- after the world's)
    za::Vector<int> subOf(static_cast<za::SizeT>(za::max(m->numsurfaces, 0)), 0);
    w.numSubmodels = za::max(m->numsubmodels, 1);
    w.hasSubLamps  = false;
    for (int k = 0; k < m->numsubmodels; k++)
    {
        const dmodel_t& d = m->submodels[k];
        for (int f = d.firstface; f < d.firstface + d.numfaces && f < m->numsurfaces; f++)
        {
            subOf[static_cast<za::SizeT>(f)] = k;
        }
    }
    za::Vector<glm::dvec2> poly, scratch;
    w.first.resize(static_cast<za::SizeT>(m->numsurfaces) + 1);
    for (int i = 0; i < m->numsurfaces; i++)
    {
        w.first[static_cast<za::SizeT>(i)] = static_cast<int>(w.lamps.size());
        const za::SizeT before             = w.lamps.size();
        surfaceLamps(w, *m, i, subOf[static_cast<za::SizeT>(i)], poly, scratch);
        if (subOf[static_cast<za::SizeT>(i)] > 0 && w.lamps.size() > before)
        {
            w.hasSubLamps = true;
        }
    }
    w.first.back() = static_cast<int>(w.lamps.size());
    // (shootlights6: the world's lamps with nothing solid a unit behind them)
    for (Lamp& l : w.lamps)
    {
        if (l.sub != 0 || !m->nodes)
        {
            continue;
        }
        const glm::vec3 back{l.centre - l.normal};
        vec3_t          p{back.x, back.y, back.z};
        const int       contents = Mod_PointInLeaf(p, const_cast<qmodel_t*>(m))->contents;
        l.loose                  = contents != CONTENTS_SOLID && contents != CONTENTS_SKY;
        if (l.loose && (w.looseFaces.empty() || w.looseFaces.back() != l.surface))
        {
            w.looseFaces.pushBack(l.surface);
        }
    }
    // (a band's lamps that touch: one light; on one model. screens: one screen's parts on a wall split in faces: one)
    za::Vector<int> parent(w.lamps.size());
    for (za::SizeT i = 0; i < w.lamps.size(); i++)
    {
        parent[i] = static_cast<int>(i);
    }
    for (za::SizeT i = 0; i < w.lamps.size(); i++)
    {
        const Lamp& a      = w.lamps[i];
        const bool  screen = w.region(a).screen;
        if (!w.region(a).band && !screen)
        {
            continue;
        }
        for (za::SizeT j = i + 1; j < w.lamps.size(); j++)
        {
            const Lamp& b = w.lamps[j];
            if (b.texture != a.texture || b.region != a.region || b.sub != a.sub ||
                glm::any(glm::greaterThan(a.lo - bandTouch, b.hi)) || glm::any(glm::greaterThan(b.lo - bandTouch, a.hi)))
            {
                continue;
            }
            if (screen && (b.ti != a.ti || b.tj != a.tj || glm::dot(a.normal, b.normal) < 0.999 ||
                           m->surfaces[b.surface].texinfo != m->surfaces[a.surface].texinfo))
            {
                continue; // (the next screen)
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
    return m && model == m && surfaces == m->numsurfaces && !strcmp(name, m->name) && marks == geomodtex::generation();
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

Place placeOf(const float* origin, const float* angles)
{
    // (as a brush model is drawn, R_BModelMatrix, and met, AngleVectors: yaw about z, pitch about y, roll about x)
    Place            p;
    const double     y = glm::radians(static_cast<double>(angles[1]));
    const double     x = glm::radians(static_cast<double>(angles[0]));
    const double     r = glm::radians(static_cast<double>(angles[2]));
    const glm::dmat3 yaw{glm::cos(y), glm::sin(y), 0.0, -glm::sin(y), glm::cos(y), 0.0, 0.0, 0.0, 1.0};
    const glm::dmat3 pitch{glm::cos(x), 0.0, -glm::sin(x), 0.0, 1.0, 0.0, glm::sin(x), 0.0, glm::cos(x)};
    const glm::dmat3 roll{1.0, 0.0, 0.0, 0.0, glm::cos(r), glm::sin(r), 0.0, -glm::sin(r), glm::cos(r)};
    p.turn   = yaw * pitch * roll;
    p.origin = glm::dvec3{origin[0], origin[1], origin[2]};
    p.found  = true;
    return p;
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

// The lamp of surface `item` (the bsp's) at `hit` (on its plane): its glowing texels there; -1 none.
[[nodiscard]] int lampAt(const World& w, const qmodel_t& m, int item, const glm::dvec3& hit)
{
    const msurface_t& s = m.surfaces[item];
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
    // (the lamp of texel x, y on this face; -1 none: the lamp's frame, the wall round it, or its tile not on the face)
    const auto lampOf = [&](int tx, int ty, double ps, double pt, bool near)
    {
        const za::U8 r = tl.label[static_cast<za::SizeT>(wrapIndex(ty, tl.H) * tl.W + wrapIndex(tx, tl.W))];
        if (r == noRegion)
        {
            return -1;
        }
        const Region& g = tl.regions[r];
        if (near && g.screen)
        {
            return -1; // (a screen's frame is no screen)
        }
        return w.find(item,
                      r,
                      static_cast<int>(za::floor((ps - g.x0) / tl.W)),
                      static_cast<int>(za::floor((pt - g.y0) / tl.H)));
    };
    const int on = lampOf(x, y, st, tt, false);
    // shootlights4: a near miss (between tlight10's bulbs, by a strip's lamp) hits the nearest lamp on the face within
    // vr_shootlights_near texels (ring by ring outwards; the nearest texel's centre in a ring wins)
    const int reach = za::clamp(static_cast<int>(vr_shootlights_near.value), 0, 64);
    for (int ring = 1; on < 0 && ring <= reach; ring++)
    {
        int    best  = -1;
        double bestD = static_cast<double>(reach) * reach + 1.0;
        for (int dy = -ring; dy <= ring; dy++)
        {
            for (int dx = -ring; dx <= ring; dx += (dy == -ring || dy == ring) ? 1 : 2 * ring)
            {
                const double ps = x + dx + 0.5, pt = y + dy + 0.5;
                const double d = (ps - st) * (ps - st) + (pt - tt) * (pt - tt);
                if (d < bestD)
                {
                    const int l = lampOf(x + dx, y + dy, ps, pt, true);
                    if (l >= 0)
                    {
                        best  = l;
                        bestD = d;
                    }
                }
            }
        }
        if (best >= 0 && bestD <= static_cast<double>(reach) * reach)
        {
            return best;
        }
    }
    return on;
}

} // namespace

int surfaceOn(const World& w, const qmodel_t& m, int sub, const glm::dvec3& a, const glm::dvec3& b, glm::dvec3& hit, bool lampsOnly)
{
    if (sub == 0)
    {
        const int item = m.nodes ? surfaceAlong(m, m.nodes, a, b, hit, 0) : -1;
        return item < 0 || item >= m.nummodelsurfaces ? -1 : m.firstmodelsurface + item;
    }
    if (sub < 0 || sub >= m.numsubmodels)
    {
        return -1;
    }
    // (a brush model's few faces each asked: the nearest the line crosses on its face)
    const dmodel_t& d    = m.submodels[sub];
    const int       end  = za::min(d.firstface + d.numfaces, m.numsurfaces);
    double          best = 2.0;
    int             item = -1;
    for (int f = d.firstface; f < end; f++)
    {
        const msurface_t& s = m.surfaces[f];
        if (!s.plane || s.numedges < 3 || (s.flags & (SURF_DRAWSKY | SURF_DRAWTURB)) ||
            (lampsOnly && w.first[static_cast<za::SizeT>(f)] == w.first[static_cast<za::SizeT>(f) + 1]))
        {
            continue;
        }
        const glm::dvec3 n{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
        const double     fa = glm::dot(n, a) - s.plane->dist, fb = glm::dot(n, b) - s.plane->dist;
        if ((fa < 0.0) == (fb < 0.0) || za::abs(fa - fb) < 1e-9)
        {
            continue;
        }
        const double     t   = fa / (fa - fb);
        const glm::dvec3 mid = a + (b - a) * t;
        if (t < best && onSurface(m, s, mid))
        {
            best = t;
            item = f;
            hit  = mid;
        }
    }
    return item;
}

int lampAlong(const World& w, const qmodel_t& m, const glm::dvec3& a, const glm::dvec3& b, glm::dvec3& hit)
{
    const int item = w.lamps.empty() ? -1 : surfaceOn(w, m, 0, a, b, hit, true);
    return item < 0 ? -1 : lampAt(w, m, item, hit);
}

int lampOnSub(const World& w, const qmodel_t& m, int sub, const glm::dvec3& a, const glm::dvec3& b, glm::dvec3& hit)
{
    const int item = w.lamps.empty() || sub <= 0 ? -1 : surfaceOn(w, m, sub, a, b, hit, true);
    return item < 0 ? -1 : lampAt(w, m, item, hit);
}

int looseAlong(const World&               w,
               const qmodel_t&            m,
               int                        sub,
               const glm::dvec3&          a,
               const glm::dvec3&          b,
               za::FunctionRef<bool(int)> takes,
               double&                    t,
               glm::dvec3&                hit)
{
    if (w.lamps.empty() || sub < 0 || sub >= m.numsubmodels)
    {
        return -1;
    }
    int        found = -1;
    const auto face  = [&](int f)
    {
        const msurface_t& s = m.surfaces[f];
        if (w.first[static_cast<za::SizeT>(f)] == w.first[static_cast<za::SizeT>(f) + 1])
        {
            return;
        }
        const double     side = (s.flags & SURF_PLANEBACK) ? -1.0 : 1.0;
        const glm::dvec3 n{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
        const double     fa = (glm::dot(n, a) - s.plane->dist) * side, fb = (glm::dot(n, b) - s.plane->dist) * side;
        if (fa <= 0.0 || fb > 0.0) // (through its front only)
        {
            return;
        }
        const double     at  = fa / (fa - fb);
        const glm::dvec3 mid = a + (b - a) * at;
        if ((found >= 0 && at >= t) || !onSurface(m, s, mid))
        {
            return;
        }
        const int l = lampAt(w, m, f, mid);
        if (l >= 0 && (sub > 0 || w.lamps[static_cast<za::SizeT>(l)].loose) && takes(l))
        {
            found = l;
            t     = at;
            hit   = mid;
        }
    };
    if (sub == 0)
    {
        for (const int f : w.looseFaces)
        {
            face(f);
        }
        return found;
    }
    const dmodel_t& d = m.submodels[sub];
    for (int f = d.firstface; f < za::min(d.firstface + d.numfaces, m.numsurfaces); f++)
    {
        face(f);
    }
    return found;
}

// ---- Texture marks ------------------------------------------------------------------------------------------------

bool autoShootable(const TexLamps& tl)
{
    // (shootlights2: an animated light texture too -- its lamps the first frame's, dark in every frame)
    const bool animated = tl.tex && (tl.tex->name[0] == '+' || tl.tex->name[0] == '-');
    bool       named    = false; // (shootlights5: lava, fire: no lamps unmarked)
    for (const char* w : notLamps)
    {
        named = named || (tl.tex && q_strcasestr(tl.tex->name, w));
    }
    return !tl.regions.empty() && tl.tex &&
           (!animated || (tl.tex->name[1] != '\0' && lightfixtures::lightTexture(tl.tex->name + 2))) &&
           tl.glow <= mostGlow && (tl.painted || !named || lightfixtures::lightTexture(tl.tex->name));
}

bool markedShootable(const TexLamps& tl)
{
    if (tl.regions.empty() || !tl.tex)
    {
        return false;
    }
    if (tl.screens)
    {
        return true; // (its lamps are in the regions only if they are shot out too: addScreens)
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

namespace
{
void regionMask(const texture_t* t, za::Vector<za::U8>& out, bool usePaint)
{
    TexLamps tl;
    findRegions(t, tl, usePaint, false);
    out.assign(t ? static_cast<za::SizeT>(t->width) * static_cast<za::SizeT>(t->height) : 0, 0);
    for (za::SizeT i = 0; i < tl.label.size() && i < out.size(); i++)
    {
        out[i] = tl.label[i] != noRegion ? 1 : 0;
    }
}
} // namespace

void lampMask(const texture_t* t, za::Vector<za::U8>& out)
{
    regionMask(t, out, true);
}

void foundMask(const texture_t* t, za::Vector<za::U8>& out)
{
    regionMask(t, out, false);
}

void screenMask(const texture_t* t, za::Vector<za::U8>& out)
{
    TexLamps tl;
    findRegions(t, tl);
    out.assign(t ? static_cast<za::SizeT>(t->width) * static_cast<za::SizeT>(t->height) : 0, noRegion);
    za::U8 lamps = 0;
    for (const Region& g : tl.regions)
    {
        lamps += g.screen ? 0 : 1;
    }
    for (za::SizeT i = 0; i < tl.label.size() && i < out.size(); i++)
    {
        out[i] = tl.label[i] != noRegion && tl.label[i] >= lamps ? static_cast<za::U8>(tl.label[i] - lamps) : noRegion;
    }
}

bool shootable(const texture_t* t, bool screens)
{
    TexLamps tl;
    findRegions(t, tl, true, screens);
    return markedShootable(tl);
}

} // namespace qvr::shootlights
