// The sky's light shafts as a baked sun volume (shafts3): see vr_amb_sunvol.hpp and docs/vr-port/archive/ROUND26.md "shafts3".

#include "vr_amb_sunvol.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vector_relational.hpp>

#include "glquake.h"
#include "gl_model.h"
#include "sys.h"
#include "SDL_video.h"

#include "tunables/vr_tunables_amb.hpp"
#include "vr_engine_render.hpp"
#include "vr_glutil.hpp"
#include "vr_jobs.hpp"
#include "vr_profile.hpp"
#include "vr_reflex.hpp"

namespace qvr::ambshafts::sunvol
{

namespace
{

constexpr float PI        = 3.14159265f;
constexpr int   MOST_U    = 256; // cells across (each way)
constexpr int   MOST_W    = 160; // cells along the sun
constexpr int   MOST_AGE  = 255; // slices below its opening a cell's light remembers
constexpr float SOLID_MIN = 2.f; // units: less solid in a cell than this does not block it (a plane's rounding)

// A cell's kind in its column, from the BSP's leaves crossing it (the last that is not air wins: the state at its bottom).
enum CellKind : za::U8
{
    Air       = 0, // lit by what comes down from above
    Sky       = 1, // the sun gets in here (sky last in the cell)
    FloorCell = 2, // air then solid: shows what comes down, passes none on
    Solid     = 3, // solid last: none
};

struct Leaf
{
    float t0, t1;
    int   contents;
    bool  skyIn; // air entered from solid through a sky face (id's sky brushes are solid leaves: the face says sky)
};

struct Baked
{
    Stats                  stats;
    glm::vec3              u{1.f, 0.f, 0.f}, v{0.f, 1.f, 0.f}, w{0.f, 0.f, -1.f}; // the grid's ways (w: the sun's)
    glm::vec3              origin{0.f}; // (u, v, w) of the grid's corner, in units
    za::Vector<za::U8>     texels;      // nu x nv x nw (u fastest)
    za::Vector<glm::ivec3> bricks;      // the motes' (moteBricks)
    // questdefaults (the march clipped, vr_amb_shafts_clip): the box in the texture's 0..1 where a filtered sample can
    // be above 0 (the lit cells' box and the half cell round it the filter reaches; lo > hi: no light anywhere).
    glm::vec3         litLo{0.f}, litHi{1.f};
    GLuint            tex{0}, dust{0};
    gfx::RenderTarget halfTarget;
    bool              uploaded{false};
};
Baked baked; // seat-shared: the map's sun volume

// The bake's working rows (freed after each bake: a map's load allocates them, ~14 MB at most, not kept).
struct Work
{
    za::Vector<za::U8> kinds; // nu x nv x nw
    za::Vector<float>  light, age, lightIn, ageIn, tmpA, tmpB, display, colSum, bestRun, bestEnd;
    za::Vector<double> sat, satAir; // summed-area tables (nu+1) x (nv+1): the light, the open air
    za::Vector<za::U8> brickLit;    // the world's mote bricks, 1 lit (shaftsold)
    const qmodel_t*    model{nullptr};
};
Work work; // seat-shared: the bake's working rows (one bake at a time, at the map's load)

jobs::Site columnsSite{"sun volume columns"}; // seat-shared: the bake's column walks' job site (vr_jobs_sites)

[[nodiscard]] glm::vec3 edgeStart(const qmodel_t* m, const int se)
{
    const int    e = m->surfedges[se];
    const float* p = e >= 0 ? m->vertexes[m->edges[e].v[0]].position : m->vertexes[m->edges[-e].v[1]].position;
    return glm::vec3{p[0], p[1], p[2]};
}

// Whether p (on the node's plane) is inside one of its sky faces.
[[nodiscard]] bool skyFaceAt(const qmodel_t* m, const mnode_t* node, const glm::vec3& p)
{
    const glm::vec3 n{node->plane->normal[0], node->plane->normal[1], node->plane->normal[2]};
    for (unsigned s = 0; s < node->numsurfaces; ++s)
    {
        const msurface_t* f = m->surfaces + node->firstsurface + s;
        if (!(f->flags & SURF_DRAWSKY) || f->numedges < 3)
        {
            continue;
        }
        int pos = 0, neg = 0;
        for (int k = 0; k < f->numedges; ++k)
        {
            const glm::vec3 v0 = edgeStart(m, f->firstedge + k);
            const glm::vec3 v1 = edgeStart(m, f->firstedge + (k + 1) % f->numedges);
            const float     c  = glm::dot(glm::cross(v1 - v0, p - v0), n) / za::max(0.001f, glm::length(v1 - v0));
            pos += c > 0.5f ? 1 : 0; // (half a unit of slack: a point on a shared edge counts for both)
            neg += c < -0.5f ? 1 : 0;
        }
        if (pos == 0 || neg == 0)
        {
            return true;
        }
    }
    return false;
}

// The leaves along a + d t, t0..t1, in order, into `out`; `enter` the node whose plane begins this piece. (Each
// column its own: the bake walks the columns on the job pool, pcprof.)
void walk(za::Vector<Leaf>& out,
          const mnode_t*    node,
          const glm::vec3&  a,
          const glm::vec3&  d,
          const float       t0,
          const float       t1,
          const mnode_t*    enter)
{
    if (node->contents < 0)
    {
        if (t1 > t0)
        {
            const bool fromSolid = !out.empty() && out.back().contents == CONTENTS_SOLID;
            const bool sky       = node->contents != CONTENTS_SOLID && fromSolid && enter &&
                                   skyFaceAt(work.model, enter, a + d * t0);
            out.pushBack(Leaf{t0, t1, node->contents, sky});
        }
        return;
    }
    const mplane_t* p = node->plane;
    const glm::vec3 n{p->normal[0], p->normal[1], p->normal[2]};
    const float     d0 = glm::dot(n, a + d * t0) - p->dist;
    const float     d1 = glm::dot(n, a + d * t1) - p->dist;
    if (d0 >= 0.f && d1 >= 0.f)
    {
        walk(out, node->children[0], a, d, t0, t1, enter);
        return;
    }
    if (d0 < 0.f && d1 < 0.f)
    {
        walk(out, node->children[1], a, d, t0, t1, enter);
        return;
    }
    const float tm   = t0 + (t1 - t0) * (d0 / (d0 - d1));
    const int   side = d0 < 0.f ? 1 : 0;
    walk(out, node->children[side], a, d, t0, tm, enter);
    walk(out, node->children[side ^ 1], a, d, tm, t1, node);
}

// A [a, 1-2a, a] pass along one way of the slice, `a` per cell (k * variance share).
void blurPass(const float* in, float* out, const float* a, const int nu, const int nv, const bool alongU)
{
    for (int j = 0; j < nv; ++j)
    {
        for (int i = 0; i < nu; ++i)
        {
            const int   c  = j * nu + i;
            const float ai = a[c];
            float       l = 0.f, r = 0.f;
            if (alongU)
            {
                l = i > 0 ? in[c - 1] : 0.f;
                r = i + 1 < nu ? in[c + 1] : 0.f;
            }
            else
            {
                l = j > 0 ? in[c - nu] : 0.f;
                r = j + 1 < nv ? in[c + nu] : 0.f;
            }
            out[c] = in[c] * (1.f - 2.f * ai) + (l + r) * ai;
        }
    }
}

void hashBytes(za::U64& h, const void* data, const za::SizeT n)
{
    const auto* b = static_cast<const za::U8*>(data);
    for (za::SizeT i = 0; i < n; ++i)
    {
        h = (h ^ b[i]) * 1099511628211ull;
    }
}

[[nodiscard]] za::SizeT workBytes()
{
    za::SizeT                      n = work.kinds.capacity() + work.brickLit.capacity() +
                                       (work.sat.capacity() + work.satAir.capacity()) * sizeof(double);
    const za::Vector<float>* const rows[] =
        {&work.light,
         &work.age,
         &work.lightIn,
         &work.ageIn,
         &work.tmpA,
         &work.tmpB,
         &work.display,
         &work.colSum,
         &work.bestRun,
         &work.bestEnd};
    for (const za::Vector<float>* f : rows)
    {
        n += f->capacity() * sizeof(float);
    }
    return n;
}

} // namespace

const Stats& stats()
{
    return baked.stats;
}

za::SizeT workKeptBytes()
{
    return workBytes();
}

bool ready()
{
    return !baked.texels.empty();
}

void release()
{
    if (baked.tex)
    {
        GL_DeleteNativeTexture(baked.tex);
        baked.tex = 0;
    }
    if (baked.dust)
    {
        GL_DeleteNativeTexture(baked.dust);
        baked.dust = 0;
    }
    baked.halfTarget.destroy();
    baked.uploaded = false;
    baked.texels.clear();
    baked.bricks.clear();
    baked.stats = Stats{};
}

za::Span<const glm::ivec3> moteBricks()
{
    return {baked.bricks.data(), baked.bricks.size()};
}

// The cached shader is faster on the GPU. With Reflex the driver can instead add long waits
// at simulation start. Keep its original timing by default. The depth-fetch path is unchanged.
static bool useDustCache()
{
    const float mode = vr_amb_shafts_dust_cache.value;
    return mode < 0.f ? !reflex::active() : mode > 0.f;
}

// Evaluate AmbHash at integer lattice points once. Wrap signed cells around zero so the region
// [-64, 63] on each axis uses the original hash. GL_REPEAT interpolates across the tile edges.
// Reuse the column scratch bytes after the bake. The two eyes share the texture.
static void bakeDust(za::Vector<za::U8>& bytes)
{
    constexpr int side = 128;
    float         axis[side];
    for (int i = 0; i < side; ++i)
    {
        axis[i] = glm::fract(static_cast<float>(i < side / 2 ? i : i - side) * 0.1031f);
    }
    bytes.resize(side * side * side);
    for (int z = 0; z < side; ++z)
    {
        for (int y = 0; y < side; ++y)
        {
            za::U8* row = bytes.data() + (z * side + y) * side;
            for (int x = 0; x < side; ++x)
            {
                const glm::vec3 p{axis[x], axis[y], axis[z]};
                const glm::vec3 h = p + glm::dot(p, glm::vec3{p.z, p.y, p.x} + 31.32f);
                row[x]            = static_cast<za::U8>(glm::fract((h.x + h.y) * h.z) * 255.f + 0.5f);
            }
        }
    }
    glGenTextures(1, &baked.dust);
    GL_BindNative(GL_TEXTURE6, GL_TEXTURE_3D, baked.dust);
    GL_TexImage3DFunc(GL_TEXTURE_3D, 0, GL_R8, side, side, side, 0, GL_RED, GL_UNSIGNED_BYTE, bytes.data());
    GL_ObjectLabelFunc(GL_TEXTURE, baked.dust, -1, "vr sun dust");
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_REPEAT);
}

void bake(const qmodel_s* m, const glm::vec3& sun)
{
    release();
    if (!m || !m->nodes)
    {
        return;
    }
    const double t0 = Sys_DoubleTime();
    work.model      = m;

    // The sun's space: w along the light, u and v across it.
    const glm::vec3 w = glm::normalize(sun);
    const glm::vec3 u = glm::normalize(
        glm::cross(za::fabs(w.z) > 0.99f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 0.f, 1.f}, w));
    const glm::vec3 v = glm::cross(w, u);
    glm::vec3       lo{1e30f}, hi{-1e30f};
    for (int c = 0; c < 8; ++c)
    {
        const glm::vec3 p{(c & 1) ? m->maxs[0] : m->mins[0],
                          (c & 2) ? m->maxs[1] : m->mins[1],
                          (c & 4) ? m->maxs[2] : m->mins[2]};
        const glm::vec3 q{glm::dot(p, u), glm::dot(p, v), glm::dot(p, w)};
        lo = glm::min(lo, q);
        hi = glm::max(hi, q);
    }
    const float     detail = za::clamp(vr_amb_shafts_vol_cell.value, 4.f, 128.f);
    const float     cellU  = za::max(detail, za::max(hi.x - lo.x, hi.y - lo.y) / static_cast<float>(MOST_U - 2));
    const float     cellW  = za::max(detail * 1.5f, (hi.z - lo.z) / static_cast<float>(MOST_W - 2));
    const int       nu     = za::min(MOST_U, static_cast<int>(za::ceil((hi.x - lo.x) / cellU)) + 2);
    const int       nv     = za::min(MOST_U, static_cast<int>(za::ceil((hi.y - lo.y) / cellU)) + 2);
    const int       nw     = za::min(MOST_W, static_cast<int>(za::ceil((hi.z - lo.z) / cellW)) + 2);
    const glm::vec3 origin{lo.x - cellU, lo.y - cellU, lo.z - cellW};
    const za::SizeT slice = static_cast<za::SizeT>(nu) * static_cast<za::SizeT>(nv);
    const za::SizeT cells = slice * static_cast<za::SizeT>(nw);

    // 1. Each column's cells, from the BSP's leaves along it.
    work.kinds.resize(cells);
    const float wLen = static_cast<float>(nw) * cellW;
    // (pcprof: the columns' walks, two thirds of the bake, on the job pool by rows; each column writes only its own
    // cells, so the result is the same bytes as one thread's: the hash says so)
    jobs::parallelFor(columnsSite,
                      static_cast<za::SizeT>(nv),
                      4,
                      [&](const za::SizeT j0, const za::SizeT j1)
    {
        za::Vector<Leaf> leaves;
        for (int j = static_cast<int>(j0); j < static_cast<int>(j1); ++j)
        {
            for (int i = 0; i < nu; ++i)
            {
                const float     cu = origin.x + (static_cast<float>(i) + 0.5f) * cellU;
                const float     cv = origin.y + (static_cast<float>(j) + 0.5f) * cellU;
                const glm::vec3 a  = u * cu + v * cv + w * origin.z;
                leaves.clear();
                walk(leaves, m->nodes, a, w, 0.f, wLen, nullptr);
                za::SizeT li = 0;
                for (int k = 0; k < nw; ++k)
                {
                    const float k0   = static_cast<float>(k) * cellW;
                    const float k1   = k0 + cellW;
                    CellKind    kind = Air;
                    bool        air  = false;
                    while (li < leaves.size() && leaves[li].t1 <= k0)
                    {
                        ++li;
                    }
                    for (za::SizeT q = li; q < leaves.size() && leaves[q].t0 < k1; ++q)
                    {
                        const Leaf& l    = leaves[q];
                        const float over = za::min(l.t1, k1) - za::max(l.t0, k0);
                        if (l.contents == CONTENTS_SKY || (l.skyIn && l.t0 >= k0))
                        {
                            if (over > 0.25f || l.skyIn)
                            {
                                kind = Sky;
                                air  = false;
                            }
                        }
                        else if (l.contents == CONTENTS_SOLID)
                        {
                            if (over > SOLID_MIN && kind != Solid && kind != FloorCell)
                            {
                                kind = air ? FloorCell : Solid; // (air lit above it in the cell: it shows, passes none on)
                            }
                        }
                        else if (over > 0.25f && (kind == Air || kind == Sky))
                        {
                            air = true; // (air below solid in the cell stays dark: the solid's)
                        }
                    }
                    work.kinds[static_cast<za::SizeT>(k) * slice + static_cast<za::SizeT>(j) * nu +
                               static_cast<za::SizeT>(i)] = kind;
                }
            }
        }
    });

    const double tColumns = Sys_DoubleTime();
    // 2. The light down the columns, slice by slice, spread by the sun's size: a shaft widens below its opening as a
    // penumbra does, linearly with the depth below it (each cell remembers its light's age: slices since the sky).
    const float tanSun = za::tan(za::clamp(vr_amb_shafts_sun_size.value, 0.f, 20.f) * (PI / 180.f));
    const float d      = cellW * tanSun / cellU; // cells of widening a slice
    work.light.assign(slice, 0.f);
    work.age.assign(slice, 0.f);
    work.lightIn.resize(slice);
    work.ageIn.resize(slice);
    work.tmpA.resize(slice);
    work.tmpB.resize(slice);
    work.display.resize(slice);
    work.sat.resize(static_cast<za::SizeT>(nu + 1) * static_cast<za::SizeT>(nv + 1));
    work.satAir.resize(work.sat.size());
    baked.texels.resize(cells);
    const int openR = za::max(1, static_cast<int>(za::clamp(vr_amb_shafts_open_radius.value, 16.f, 2048.f) / cellU + 0.5f));
    const float        openHaze = za::clamp(vr_amb_shafts_open_fade.value, 0.f, 1.f);
    za::Vector<float>& aCell    = work.display; // (a per-cell kernel weight first, the shown light after)
    double             bestSum  = 0.0;
    work.colSum.assign(slice, 0.f);
    work.bestRun.assign(slice, 0.f);
    work.bestEnd.assign(slice, 0.f);
    za::Vector<float>& colSum = work.colSum;
    for (int k = 0; k < nw; ++k)
    {
        const za::U8* kinds = work.kinds.data() + static_cast<za::SizeT>(k) * slice;
        // The incoming light: the slice above's, blurred by each cell's age.
        float mostVar = 0.f;
        for (za::SizeT c = 0; c < slice; ++c)
        {
            const float var = d * d * (2.f * work.age[c] + 1.f);
            mostVar         = za::max(mostVar, var);
            work.tmpA[c]    = work.light[c] * work.age[c]; // (the age weighted by the light, blurred alike)
        }
        const int passes = za::clamp(static_cast<int>(za::ceil(mostVar / 0.5f)), 1, 8);
        for (za::SizeT c = 0; c < slice; ++c)
        {
            aCell[c] = za::min(0.25f, d * d * (2.f * work.age[c] + 1.f) / (2.f * static_cast<float>(passes)));
        }
        work.lightIn = work.light;
        work.ageIn   = work.tmpA;
        if (d > 0.f)
        {
            for (int p = 0; p < passes; ++p)
            {
                blurPass(work.lightIn.data(), work.tmpB.data(), aCell.data(), nu, nv, true);
                blurPass(work.tmpB.data(), work.lightIn.data(), aCell.data(), nu, nv, false);
                blurPass(work.ageIn.data(), work.tmpB.data(), aCell.data(), nu, nv, true);
                blurPass(work.tmpB.data(), work.ageIn.data(), aCell.data(), nu, nv, false);
            }
        }
        // This slice's light and what it shows.
        for (za::SizeT c = 0; c < slice; ++c)
        {
            const float in    = za::min(1.f, work.lightIn[c]);
            const float inAge = in > 1e-4f ? work.ageIn[c] / work.lightIn[c] + 1.f : 0.f;
            switch (kinds[c])
            {
                case Sky:
                    work.light[c] = 1.f;
                    work.age[c]   = 0.f;
                    aCell[c]      = 1.f;
                    break;
                case Air:
                    work.light[c] = in;
                    work.age[c]   = za::min(static_cast<float>(MOST_AGE), inAge);
                    aCell[c]      = in;
                    break;
                case FloorCell:
                    work.light[c] = 0.f;
                    work.age[c]   = 0.f;
                    aCell[c]      = in;
                    break;
                default:
                    work.light[c] = 0.f;
                    work.age[c]   = 0.f;
                    aCell[c]      = 0.f;
                    break;
            }
        }
        // The open sky's fade: a cell's share of lit cells round it (a courtyard near 1, a shaft under a hole low).
        // Of the open air round it (not the walls): a room open to the sky all over is lit all over, a shaft is not.
        double* sat    = work.sat.data();
        double* satAir = work.satAir.data();
        for (int i = 0; i <= nu; ++i)
        {
            sat[i]    = 0.0;
            satAir[i] = 0.0;
        }
        for (int j = 0; j < nv; ++j)
        {
            double          row = 0.0, rowAir = 0.0;
            const za::SizeT r0 = static_cast<za::SizeT>(j) * (nu + 1), r1 = static_cast<za::SizeT>(j + 1) * (nu + 1);
            sat[r1]    = 0.0;
            satAir[r1] = 0.0;
            for (int i = 0; i < nu; ++i)
            {
                const za::SizeT c = static_cast<za::SizeT>(j) * nu + i;
                row += aCell[c];
                rowAir += kinds[c] != Solid ? 1.0 : 0.0;
                sat[r1 + i + 1]    = sat[r0 + i + 1] + row;
                satAir[r1 + i + 1] = satAir[r0 + i + 1] + rowAir;
            }
        }
        za::U8* out = baked.texels.data() + static_cast<za::SizeT>(k) * slice;
        for (int j = 0; j < nv; ++j)
        {
            const int j0 = za::max(0, j - openR), j1 = za::min(nv, j + openR + 1);
            for (int i = 0; i < nu; ++i)
            {
                const za::SizeT c      = static_cast<za::SizeT>(j) * nu + i;
                float           s      = aCell[c];
                bool            narrow = false; // (a shaft's, not the open sky's)
                if (s > 0.f)
                {
                    const int    i0 = za::max(0, i - openR), i1 = za::min(nu, i + openR + 1);
                    const double sum  = sat[static_cast<za::SizeT>(j1) * (nu + 1) + i1] -
                                        sat[static_cast<za::SizeT>(j0) * (nu + 1) + i1] -
                                        sat[static_cast<za::SizeT>(j1) * (nu + 1) + i0] +
                                        sat[static_cast<za::SizeT>(j0) * (nu + 1) + i0];
                    const double air  = satAir[static_cast<za::SizeT>(j1) * (nu + 1) + i1] -
                                        satAir[static_cast<za::SizeT>(j0) * (nu + 1) + i1] -
                                        satAir[static_cast<za::SizeT>(j1) * (nu + 1) + i0] +
                                        satAir[static_cast<za::SizeT>(j0) * (nu + 1) + i0];
                    const float  open = static_cast<float>(sum / za::max(1.0, air));
                    const float  t    = za::clamp((open - 0.3f) / 0.45f, 0.f, 1.f);
                    s *= 1.f - (1.f - openHaze) * (t * t * (3.f - 2.f * t));
                    narrow = kinds[c] != Sky && t < 0.1f && s > 0.25f;
                }
                // The longest run of a shaft's light down each column (Go to a Sun Shaft).
                colSum[c] = narrow ? colSum[c] + 1.f : 0.f;
                if (colSum[c] > work.bestRun[c])
                {
                    work.bestRun[c] = colSum[c];
                    work.bestEnd[c] = static_cast<float>(k);
                }
                out[c] = static_cast<za::U8>(za::clamp(s * 255.f + 0.5f, 0.f, 255.f));
            }
        }
    }
    const double tLight = Sys_DoubleTime();
    // The strongest shaft: the column with the longest run of a shaft's light (not open sky), its middle.
    za::SizeT bestC = 0;
    for (za::SizeT c = 0; c < slice; ++c)
    {
        if (work.bestRun[c] > bestSum)
        {
            bestSum = work.bestRun[c];
            bestC   = c;
        }
    }
    Stats& st    = baked.stats;
    st.nu        = nu;
    st.nv        = nv;
    st.nw        = nw;
    st.cellU     = cellU;
    st.cellW     = cellW;
    st.megabytes = static_cast<float>(cells) / (1024.f * 1024.f);
    if (bestSum > 0.0)
    {
        const int i = static_cast<int>(bestC % static_cast<za::SizeT>(nu));
        const int j = static_cast<int>(bestC / static_cast<za::SizeT>(nu));
        // The run's middle (two thirds down it: where it is seen side-on from the floor).
        const float kMid = work.bestEnd[bestC] + 1.f - work.bestRun[bestC] * (2.f / 3.f);
        st.hasBest       = true;
        st.best          = u * (origin.x + (static_cast<float>(i) + 0.5f) * cellU) +
                           v * (origin.y + (static_cast<float>(j) + 0.5f) * cellU) + w * (origin.z + kMid * cellW);
        st.bestLength    = static_cast<float>(bestSum) * cellW;
    }
    // The motes' bricks (shaftsold): the world's MOTE_BRICK cubes the middle of a cell with a shaft's light is in.
    const glm::ivec3 bLo{glm::floor(glm::vec3{m->mins[0], m->mins[1], m->mins[2]} / MOTE_BRICK)};
    const glm::ivec3 bDim = glm::ivec3{glm::floor(glm::vec3{m->maxs[0], m->maxs[1], m->maxs[2]} / MOTE_BRICK)} - bLo + 1;
    work.brickLit.assign(static_cast<za::SizeT>(bDim.x) * static_cast<za::SizeT>(bDim.y) * static_cast<za::SizeT>(bDim.z), 0);
    const za::U8 moteMin = static_cast<za::U8>(MOTE_LIGHT_MIN * 255.f + 0.5f);
    glm::ivec3 litMin{nu, nv, nw}, litMax{-1, -1, -1}; // (questdefaults: the cells with any light, for the march's clip)
    for (int k = 0; k < nw; ++k)
    {
        for (int j = 0; j < nv; ++j)
        {
            for (int i = 0; i < nu; ++i)
            {
                const za::U8 t = baked.texels[(static_cast<za::SizeT>(k) * nv + j) * nu + i];
                st.litCells += t > 2 ? 1 : 0;
                if (t > 0)
                {
                    litMin = glm::min(litMin, glm::ivec3{i, j, k});
                    litMax = glm::max(litMax, glm::ivec3{i, j, k});
                }
                if (t < moteMin)
                {
                    continue;
                }
                const glm::vec3  p = u * (origin.x + (static_cast<float>(i) + 0.5f) * cellU) +
                                     v * (origin.y + (static_cast<float>(j) + 0.5f) * cellU) +
                                     w * (origin.z + (static_cast<float>(k) + 0.5f) * cellW);
                const glm::ivec3 b = glm::ivec3{glm::floor(p / MOTE_BRICK)} - bLo;
                if (glm::all(glm::greaterThanEqual(b, glm::ivec3{0})) && glm::all(glm::lessThan(b, bDim)))
                {
                    work.brickLit[(static_cast<za::SizeT>(b.z) * bDim.y + b.y) * bDim.x + b.x] = 1;
                }
            }
        }
    }
    for (int z = 0; z < bDim.z; ++z)
    {
        for (int y = 0; y < bDim.y; ++y)
        {
            for (int x = 0; x < bDim.x; ++x)
            {
                if (work.brickLit[(static_cast<za::SizeT>(z) * bDim.y + y) * bDim.x + x])
                {
                    baked.bricks.pushBack(bLo + glm::ivec3{x, y, z});
                }
            }
        }
    }
    st.moteBricks = static_cast<int>(baked.bricks.size());
    // The march's clip (questdefaults): a linear sample at texture coordinate x reads cells floor(x n - 0.5) and the next,
    // so it is above 0 only inside ((lo - 0.5) / n, (hi + 1.5) / n): outside it every sample the march takes adds 0.
    {
        const glm::vec3 n{static_cast<float>(nu), static_cast<float>(nv), static_cast<float>(nw)};
        if (litMax.x >= 0)
        {
            baked.litLo = glm::max(glm::vec3{0.f}, (glm::vec3{litMin} - 0.5f) / n);
            baked.litHi = glm::min(glm::vec3{1.f}, (glm::vec3{litMax} + 1.5f) / n);
        }
        else
        {
            baked.litLo = glm::vec3{1.f};
            baked.litHi = glm::vec3{0.f};
        }
        st.litBoxShare = litMax.x >= 0 ? (baked.litHi.x - baked.litLo.x) * (baked.litHi.y - baked.litLo.y) *
                                             (baked.litHi.z - baked.litLo.z)
                                       : 0.f;
    }
    for (int l = 0; l < m->numleafs; ++l)
    {
        st.skyLeaves += m->leafs[l + 1].contents == CONTENTS_SKY ? 1 : 0;
    }
    for (const za::U8 kd : work.kinds)
    {
        st.skyCells += kd == Sky ? 1 : 0;
        st.airCells += kd == Air ? 1 : 0;
    }
    st.hash = 1469598103934665603ull;
    hashBytes(st.hash, baked.texels.data(), baked.texels.size());
    baked.u          = u;
    baked.v          = v;
    baked.w          = w;
    baked.origin     = origin;
    st.workMegabytes = static_cast<float>(workBytes()) / (1024.f * 1024.f);
    if (useDustCache() && baked.litLo.x <= baked.litHi.x)
    {
        bakeDust(work.kinds);
    }
    work         = Work{}; // (gemrev2 perf 1: its rows freed, up to ~14 MB; the next map's bake allocates its own)
    st.bakeMs    = (Sys_DoubleTime() - t0) * 1000.0;
    st.columnsMs = (tColumns - t0) * 1000.0;
    st.lightMs   = (tLight - tColumns) * 1000.0;
}

float sample(const glm::vec3& p)
{
    const Stats& st = baked.stats;
    if (baked.texels.empty())
    {
        return 0.f;
    }
    const float fu = (glm::dot(p, baked.u) - baked.origin.x) / st.cellU - 0.5f;
    const float fv = (glm::dot(p, baked.v) - baked.origin.y) / st.cellU - 0.5f;
    const float fw = (glm::dot(p, baked.w) - baked.origin.z) / st.cellW - 0.5f;
    const int   i = static_cast<int>(za::floor(fu + 0.5f)), j = static_cast<int>(za::floor(fv + 0.5f)),
                k = static_cast<int>(za::floor(fw + 0.5f));
    if (i < 0 || j < 0 || k < 0 || i >= st.nu || j >= st.nv || k >= st.nw)
    {
        return 0.f;
    }
    const za::SizeT c = (static_cast<za::SizeT>(k) * st.nv + j) * st.nu + i;
    return static_cast<float>(baked.texels[c]) / 255.f;
}

bool bindTexture(glm::vec4 rows[3])
{
    if (baked.texels.empty())
    {
        return false;
    }
    const Stats& st = baked.stats;
    if (!baked.uploaded)
    {
        if (!baked.tex)
        {
            glGenTextures(1, &baked.tex);
        }
        GL_BindNative(GL_TEXTURE9, GL_TEXTURE_3D, baked.tex);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        GL_TexImage3DFunc(GL_TEXTURE_3D, 0, GL_R8, st.nu, st.nv, st.nw, 0, GL_RED, GL_UNSIGNED_BYTE, baked.texels.data());
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        GL_ObjectLabelFunc(GL_TEXTURE, baked.tex, -1, "vr sun volume (light shafts)"); // (vr_vram_report)
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
        baked.uploaded = true;
    }
    GL_BindNative(GL_TEXTURE9, GL_TEXTURE_3D, baked.tex);
    // World to the texture's 0..1: a row each (u, v, w over the grid's size).
    const float su = 1.f / (static_cast<float>(st.nu) * st.cellU), sv = 1.f / (static_cast<float>(st.nv) * st.cellU),
                sw = 1.f / (static_cast<float>(st.nw) * st.cellW);
    rows[0]        = glm::vec4{baked.u * su, -baked.origin.x * su};
    rows[1]        = glm::vec4{baked.v * sv, -baked.origin.y * sv};
    rows[2]        = glm::vec4{baked.w * sw, -baked.origin.z * sw};
    return true;
}

bool draw(const glm::vec3& color, const float far, const unsigned distances, const float noise, const float drift, const float clock)
{
    // No distances (the Quest's eyes, drawn straight into their swapchain with a depth renderbuffer): the variant that
    // reads the scene's depth where the pixel is, in the tile (questcrash), if the driver has it.
    const bool   cached  = distances && useDustCache() && glprogs.amb_sunvol_cached;
    const GLuint program = !distances ? glprogs.amb_sunvol_fetch
                           : cached   ? glprogs.amb_sunvol_cached
                                      : glprogs.amb_sunvol;
    // The march's box in the texture's 0..1 (questdefaults, his call 2026-12-07): the lit cells' (vr_amb_shafts_clip
    // 1), or the whole volume's (0, as before); no light anywhere in it: nothing bound or drawn (gemrev4 4.3).
    const bool clip = vr_amb_shafts_clip.value != 0.f;
    if (baked.texels.empty() || !program || (clip && baked.litLo.x > baked.litHi.x))
    {
        return false;
    }
    QVR_GPU_PROFILE("amb sun volume");
    glm::vec4 rows[3];
    bindTexture(rows);
    if (cached)
    {
        if (!baked.dust) // switched modes after map load
        {
            za::Vector<za::U8> bytes;
            bakeDust(bytes);
        }
        GL_BindNative(GL_TEXTURE6, GL_TEXTURE_3D, baked.dust);
    }

    // Desktop/PCVR (where Distances is already half-res): raymarch at half resolution into a half-res RGBA16F FBO
    // (1/4 the pixels!) and composite onto the scene FBO with bilinear filtering.
    bool      useHalf     = false;
    GLint     prevFbo     = 0;
    GLint     prevVp[4]   = {0, 0, 0, 0};
    GLboolean prevScissor = GL_FALSE;
    if (distances && glprogs.amb_sunvol_composite)
    {
        glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &prevFbo);
        glGetIntegerv(GL_VIEWPORT, prevVp);
        const int               hw = za::max(1, (prevVp[2] + 1) / 2);
        const int               hh = za::max(1, (prevVp[3] + 1) / 2);
        gfx::RenderTargetFormat fmt{};
        fmt.internalFormat = GL_RGBA16F;
        fmt.clampToEdge    = true;
        fmt.maxLevel0      = true;
        fmt.fboName        = "vr sun volume half fbo";
        if (prevVp[2] >= 4 && prevVp[3] >= 4 && baked.halfTarget.ensure(hw, hh, fmt, "vr sun volume half"))
        {
            prevScissor = glIsEnabled(GL_SCISSOR_TEST);
            if (prevScissor)
            {
                glDisable(GL_SCISSOR_TEST);
            }
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, baked.halfTarget.fbo);
            glViewport(0, 0, hw, hh);
            glClearColor(0.f, 0.f, 0.f, 0.f);
            glClear(GL_COLOR_BUFFER_BIT);
            useHalf = true;
        }
        else
        {
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, static_cast<GLuint>(prevFbo));
        }
    }

    GL_UseProgram(program);
    if (distances)
    {
        GL_BindNative(GL_TEXTURE8, GL_TEXTURE_2D, distances);
    }
    GL_Uniform4fFunc(1, color.x, color.y, color.z, far);
    GL_Uniform4fFunc(2,
                     static_cast<float>(za::clamp(static_cast<int>(vr_amb_shafts_steps.value), 4, 64)),
                     za::clamp(vr_amb_shafts_dither.value, 0.f, 2.f),
                     useHalf ? 1.f : 0.f,
                     0.f);
    for (int i = 0; i < 3; ++i)
    {
        GL_Uniform4fFunc(3 + i, rows[i].x, rows[i].y, rows[i].z, rows[i].w);
    }
    // Dust drifting through the light (Dust Noise, shaftsold): the shafts' 3D value noise, on the volume's samples.
    GL_Uniform4fFunc(6, za::clamp(noise, 0.f, 1.f), za::max(0.f, drift), clock, 0.f);
    const glm::vec3 lo = clip ? baked.litLo : glm::vec3{0.f};
    const glm::vec3 hi = clip ? baked.litHi : glm::vec3{1.f};
    GL_Uniform4fFunc(7, lo.x, lo.y, lo.z, 0.f);
    GL_Uniform4fFunc(8, hi.x, hi.y, hi.z, 0.f);

    if (useHalf)
    {
        GL_SetState(GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
        glDrawArrays(GL_TRIANGLES, 0, 3);

        GL_BindFramebufferFunc(GL_FRAMEBUFFER, static_cast<GLuint>(prevFbo));
        glViewport(prevVp[0], prevVp[1], prevVp[2], prevVp[3]);
        if (prevScissor)
        {
            glEnable(GL_SCISSOR_TEST);
        }
        GL_UseProgram(glprogs.amb_sunvol_composite);
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, baked.halfTarget.tex);
        GL_Uniform4fFunc(0,
                         static_cast<float>(prevVp[0]),
                         static_cast<float>(prevVp[1]),
                         1.f / static_cast<float>(prevVp[2]),
                         1.f / static_cast<float>(prevVp[3]));
        GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
        glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // (what GLS_BLEND_ALPHA expects)
    }
    else
    {
        GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
        glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // (what GLS_BLEND_ALPHA expects)
    }
    return true;
}

} // namespace qvr::ambshafts::sunvol

// gl_shaders.c: whether the sun volume's depth-fetch variant (SUNVOL_FETCH) can be made: an ES driver that reads the
// depth in the tile (the Quest's Adreno). The desktop's eyes have the scene's distances.
extern "C" int VR_SunVolumeFetchAble(void)
{
    return SDL_GL_ExtensionSupported("GL_ARM_shader_framebuffer_fetch_depth_stencil") ? 1 : 0;
}
