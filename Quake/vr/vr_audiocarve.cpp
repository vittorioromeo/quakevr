// vr_audiocarve.cpp -- see vr_audiocarve.hpp.

#include "cvars/vr_cvars_misc_f.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "bspfile.h"
#include "gl_model.h"
#include "sys.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_audiocarve.hpp"
#include "vr_audiosim.hpp"
#include "vr_brushes.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_polyclip.hpp"
#include "vr_profile.hpp"

namespace qvr::audio
{

namespace
{

constexpr double margin = 512.0; // units round the world model's bounds (the bedrock past them is carved world too)
constexpr int    maxPolyPoints = 64;

// The carve's pieces that stand in for the world (not a static brush entity's: its submodel is the scene's as compiled).
[[nodiscard]] bool worldPieceGroup(int group)
{
    return group == geomod::worldGroup || group == geomod::bedrockGroup || group == geomod::coreGroup;
}

[[nodiscard]] za::U64 mix(za::U64 h, int id, za::U32 rev)
{
    h ^= static_cast<za::U64>(static_cast<za::U32>(id)) * 0x9E3779B97F4A7C15ull + rev;
    return ((h << 7) | (h >> 57)) * 0xFF51AFD7ED558CCDull;
}

// A convex polygon's points into the mesh (its winding faces the level: the normal is its own).
void addPoly(Mesh& m, const polyclip::Poly& poly, za::U8 material, float upm)
{
    if (poly.n < 3)
    {
        return;
    }
    glm::vec3 pts[16];
    for (int i = 0; i < poly.n; i++)
    {
        pts[i] = glm::vec3{poly.p[static_cast<za::SizeT>(i)]};
    }
    glm::vec3 n{0.f};
    for (int k = 1; k + 1 < poly.n && glm::dot(n, n) < 1e-8f; k++)
    {
        n = glm::cross(pts[k] - pts[0], pts[k + 1] - pts[0]);
    }
    if (glm::dot(n, n) < 1e-8f)
    {
        return; // (a sliver)
    }
    m.addPolygon(pts, poly.n, n, static_cast<SurfaceMaterial>(material), upm);
}

[[nodiscard]] polyclip::Poly polyOf(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
{
    polyclip::Poly p;
    p.p[0] = glm::dvec3{a};
    p.p[1] = glm::dvec3{b};
    p.p[2] = glm::dvec3{c};
    p.n    = 3;
    return p;
}

} // namespace

void CarvedWorld::cellBounds(int c, glm::dvec3& lo, glm::dvec3& hi) const
{
    const int x = c % dims[0], y = (c / dims[0]) % dims[1], z = c / (dims[0] * dims[1]);
    lo = origin + glm::dvec3{static_cast<double>(x), static_cast<double>(y), static_cast<double>(z)} * cellSize;
    hi = lo + glm::dvec3{cellSize};
}

void CarvedWorld::cellRange(const glm::dvec3& lo, const glm::dvec3& hi, int (&a)[3], int (&b)[3]) const
{
    for (int k = 0; k < 3; k++)
    {
        a[k] = za::clamp(static_cast<int>(za::floor((lo[k] - origin[k]) / cellSize)), 0, dims[k] - 1);
        b[k] = za::clamp(static_cast<int>(za::floor((hi[k] - origin[k]) / cellSize)), 0, dims[k] - 1);
    }
}

void CarvedWorld::copyWorld(const qmodel_t* model)
{
    facePoints.clear();
    faces.clear();
    for (int s = 0; s < model->nummodelsurfaces; s++)
    {
        const msurface_t* surf = model->surfaces + model->firstmodelsurface + s;
        if (surf->flags & (SURF_DRAWSKY | SURF_DRAWTURB))
        {
            continue; // (appendBrushModel's: the sky is open, a liquid's surface no wall)
        }
        const int count = za::min<int>(surf->numedges, maxPolyPoints);
        glm::vec3 pts[maxPolyPoints];
        for (int e = 0; e < count; e++)
        {
            const int    edge = model->surfedges[surf->firstedge + e];
            const float* v    = edge >= 0 ? model->vertexes[model->edges[edge].v[0]].position
                                          : model->vertexes[model->edges[-edge].v[1]].position;
            pts[e]            = geom::vec(v);
        }
        glm::vec3 normal{surf->plane->normal[0], surf->plane->normal[1], surf->plane->normal[2]};
        if (surf->flags & SURF_PLANEBACK)
        {
            normal = -normal;
        }
        glm::vec3 n{0.f};
        for (int k = 1; k + 1 < count && glm::dot(n, n) < 1e-6f; k++)
        {
            n = glm::cross(pts[k] - pts[0], pts[k + 1] - pts[0]);
        }
        const bool       flip   = glm::dot(n, normal) < 0.f;
        const int        texnum = surf->texinfo ? surf->texinfo->texnum : -1;
        const texture_t* tex    = texnum >= 0 && texnum < model->numtextures ? model->textures[texnum] : nullptr;
        PiecePoly        f;
        f.first    = static_cast<int>(facePoints.size());
        f.count    = count;
        f.material = static_cast<za::U8>(materialOf(tex ? tex->name : "", (surf->flags & SURF_DRAWFENCE) != 0));
        for (int k = 0; k < count; k++)
        {
            facePoints.pushBack(pts[flip ? count - 1 - k : k]);
        }
        faces.pushBack(f);
    }
    // The grid: the world model's bounds and a margin, its planes off the map's whole units (a face on a cell's side
    // would be in both).
    origin = glm::dvec3{geom::vec(model->mins)} - glm::dvec3{margin + 0.37};
    const glm::dvec3 hi{glm::dvec3{geom::vec(model->maxs)} + glm::dvec3{margin}};
    for (int k = 0; k < 3; k++)
    {
        dims[k] = za::max(1, static_cast<int>(za::floor((hi[k] - origin[k]) / cellSize)) + 1);
    }
}

void CarvedWorld::splitWorld()
{
    const int n = dims[0] * dims[1] * dims[2];
    cellTris.clear();
    cellTris.resize(static_cast<za::SizeT>(n));
    wholeTris.clear();
    int total = 0;
    for (const PiecePoly& f : faces)
    {
        const glm::vec3* p = facePoints.data() + f.first;
        for (int k = 1; k + 1 < f.count; k++)
        {
            const glm::vec3 a = p[0], b = p[k], c = p[k + 1];
            int             lo[3], hi[3];
            cellRange(glm::dvec3{glm::min(glm::min(a, b), c)}, glm::dvec3{glm::max(glm::max(a, b), c)}, lo, hi);
            WholeTri whole{Tri{{a, b, c}, f.material}, {}, {}};
            for (int k = 0; k < 3; k++)
            {
                whole.lo[k] = static_cast<za::I16>(lo[k]);
                whole.hi[k] = static_cast<za::I16>(hi[k]);
            }
            wholeTris.pushBack(whole);
            for (int z = lo[2]; z <= hi[2]; z++)
            {
                for (int y = lo[1]; y <= hi[1]; y++)
                {
                    for (int x = lo[0]; x <= hi[0]; x++)
                    {
                        const int cell = x + dims[0] * (y + dims[1] * z);
                        auto&     out  = cellTris[static_cast<za::SizeT>(cell)];
                        if (lo[0] == hi[0] && lo[1] == hi[1] && lo[2] == hi[2])
                        {
                            out.pushBack(Tri{{a, b, c}, f.material});
                            total++;
                            continue;
                        }
                        glm::dvec3 cellLo, cellHi;
                        cellBounds(cell, cellLo, cellHi);
                        polyclip::Poly in = polyOf(a, b, c), part;
                        polyclip::clipToBox(in, cellLo, cellHi, part);
                        for (int t = 1; t + 1 < part.n; t++)
                        {
                            out.pushBack(Tri{{glm::vec3{part.p[0]},
                                              glm::vec3{part.p[static_cast<za::SizeT>(t)]},
                                              glm::vec3{part.p[static_cast<za::SizeT>(t + 1)]}},
                                             f.material});
                            total++;
                        }
                    }
                }
            }
        }
    }
    splitTris = total; // (the main thread's stats take it once the build is done)
}

void CarvedWorld::make(void* user, za::Vector<Simulation::Part>& out)
{
    CarvedWorld&   w = *static_cast<CarvedWorld*>(user);
    const Request& r = w.req;
    if (r.split)
    {
        w.splitWorld();
    }
    // The base's regions made again: the map's triangles (a region's: those its first cell is in) whole where none of
    // their cells is carved (the BVH as the map's own), and near a carve their parts in the cells still the map's.
    // Also mark any region that owns a cross-region triangle overlapping a newly touched cell, and build all dirty
    // regions in a single pass over wholeTris.
    za::Vector<za::U8> dirtyRegions = r.regions;
    if (!r.split && !r.cells.empty())
    {
        za::Vector<za::U8> touchedCell(w.cellTris.size(), za::U8{0});
        for (const int c : r.cells)
        {
            if (c >= 0 && static_cast<za::SizeT>(c) < touchedCell.size())
            {
                touchedCell[static_cast<za::SizeT>(c)] = 1;
            }
        }
        for (const WholeTri& wt : w.wholeTris)
        {
            const int first = wt.lo[0] + w.dims[0] * (wt.lo[1] + w.dims[1] * wt.lo[2]);
            const int g     = w.regionOf(first);
            if (dirtyRegions[static_cast<za::SizeT>(g)])
            {
                continue;
            }
            for (int z = wt.lo[2]; z <= wt.hi[2] && !dirtyRegions[static_cast<za::SizeT>(g)]; z++)
            {
                for (int y = wt.lo[1]; y <= wt.hi[1] && !dirtyRegions[static_cast<za::SizeT>(g)]; y++)
                {
                    for (int x = wt.lo[0]; x <= wt.hi[0]; x++)
                    {
                        if (touchedCell[static_cast<za::SizeT>(x + w.dims[0] * (y + w.dims[1] * z))])
                        {
                            dirtyRegions[static_cast<za::SizeT>(g)] = 1;
                            break;
                        }
                    }
                }
            }
        }
    }
    za::Vector<int> partIndex(dirtyRegions.size(), -1);
    for (za::SizeT g = 0; g < dirtyRegions.size(); g++)
    {
        if (!dirtyRegions[g])
        {
            continue;
        }
        partIndex[g] = static_cast<int>(out.size());
        Simulation::Part part;
        part.key = regionKey(static_cast<int>(g));
        out.pushBack(ZA_MOVE(part));
    }
    if (!out.empty())
    {
        for (const WholeTri& wt : w.wholeTris)
        {
            const int first = wt.lo[0] + w.dims[0] * (wt.lo[1] + w.dims[1] * wt.lo[2]);
            const int pi    = partIndex[static_cast<za::SizeT>(w.regionOf(first))];
            if (pi < 0)
            {
                continue;
            }
            Simulation::Part& part   = out[static_cast<za::SizeT>(pi)];
            bool              carved = false;
            for (int z = wt.lo[2]; z <= wt.hi[2] && !carved; z++)
            {
                for (int y = wt.lo[1]; y <= wt.hi[1] && !carved; y++)
                {
                    for (int x = wt.lo[0]; x <= wt.hi[0] && !carved; x++)
                    {
                        carved = r.detached[static_cast<za::SizeT>(x + w.dims[0] * (y + w.dims[1] * z))] != 0;
                    }
                }
            }
            const Tri& t = wt.t;
            if (!carved)
            {
                part.mesh.addPolygon(t.p,
                                     3,
                                     glm::cross(t.p[1] - t.p[0], t.p[2] - t.p[0]),
                                     static_cast<SurfaceMaterial>(t.material),
                                     r.upm);
                continue;
            }
            for (int z = wt.lo[2]; z <= wt.hi[2]; z++)
            {
                for (int y = wt.lo[1]; y <= wt.hi[1]; y++)
                {
                    for (int x = wt.lo[0]; x <= wt.hi[0]; x++)
                    {
                        const int cell = x + w.dims[0] * (y + w.dims[1] * z);
                        if (r.detached[static_cast<za::SizeT>(cell)])
                        {
                            continue;
                        }
                        glm::dvec3 cellLo, cellHi;
                        w.cellBounds(cell, cellLo, cellHi);
                        polyclip::Poly in = polyOf(t.p[0], t.p[1], t.p[2]), piece;
                        polyclip::clipToBox(in, cellLo, cellHi, piece);
                        addPoly(part.mesh, piece, t.material, r.upm);
                    }
                }
            }
        }
    }
    // The cells made again (each kept: the carved cells' part is all of them, the others as last made).
    if (w.cellMade.size() != w.cellTris.size())
    {
        w.cellMade.clear();
        w.cellMade.resize(w.cellTris.size());
    }
    // Polygonize dirty runtime brushes on the worker thread (keeps brushes::forEachPolygon off the main thread).
    za::Vector<glm::vec3> piecePoints;
    za::Vector<PiecePoly> piecePolys;
    for (const brushes::Brush& b : r.pieceBrushes)
    {
        brushes::forEachPolygon(b,
                                [&](int face, const glm::dvec3* points, int count)
        {
            if (count < 3 || face < 0 || static_cast<za::SizeT>(face) >= b.faces.size())
            {
                return;
            }
            const brushes::Face& f = b.faces[static_cast<za::SizeT>(face)];
            glm::dvec3           nrm{0.0};
            for (int k = 1; k + 1 < count && glm::dot(nrm, nrm) < 1e-12; k++)
            {
                nrm = glm::cross(points[k] - points[0], points[k + 1] - points[0]);
            }
            const bool flip = glm::dot(nrm, f.normal) < 0.0;
            PiecePoly  pp;
            pp.first    = static_cast<int>(piecePoints.size());
            pp.count    = count;
            pp.material = static_cast<za::U8>(materialOf(f.texture, f.texture[0] == '{'));
            pp.lo       = glm::vec3{1e30f};
            pp.hi       = glm::vec3{-1e30f};
            for (int k = 0; k < count; k++)
            {
                const glm::vec3 p = glm::vec3{points[flip ? count - 1 - k : k]};
                piecePoints.pushBack(p);
                pp.lo = glm::min(pp.lo, p);
                pp.hi = glm::max(pp.hi, p);
            }
            piecePolys.pushBack(pp);
        });
    }
    za::Vector<polyclip::Poly> parts, next;
    za::Vector<int>            near;
    for (const int c : r.cells)
    {
        Mesh& made = w.cellMade[static_cast<za::SizeT>(c)];
        made.clear();
        glm::dvec3 cellLo, cellHi;
        w.cellBounds(c, cellLo, cellHi);
        near.clear();
        for (za::SizeT b = 0; b + 1 < r.boxes.size(); b += 2)
        {
            const glm::dvec3& lo = r.boxes[b];
            const glm::dvec3& hi = r.boxes[b + 1];
            if (lo.x <= cellHi.x && hi.x >= cellLo.x && lo.y <= cellHi.y && hi.y >= cellLo.y && lo.z <= cellHi.z &&
                hi.z >= cellLo.z)
            {
                near.pushBack(static_cast<int>(b));
            }
        }
        // The map's faces in it, less the boxes (their parts inside are the pieces').
        for (const Tri& t : w.cellTris[static_cast<za::SizeT>(c)])
        {
            parts.clear();
            parts.pushBack(polyOf(t.p[0], t.p[1], t.p[2]));
            for (const int b : near)
            {
                next.clear();
                for (const polyclip::Poly& p : parts)
                {
                    if (polyclip::meets(p, r.boxes[static_cast<za::SizeT>(b)], r.boxes[static_cast<za::SizeT>(b + 1)]))
                    {
                        polyclip::subtractBox(p, r.boxes[static_cast<za::SizeT>(b)], r.boxes[static_cast<za::SizeT>(b + 1)], next);
                    }
                    else
                    {
                        next.pushBack(p);
                    }
                }
                parts.swap(next);
            }
            for (const polyclip::Poly& p : parts)
            {
                addPoly(made, p, t.material, r.upm);
            }
        }
        // The pieces' faces in it.
        for (const PiecePoly& pp : piecePolys)
        {
            if (pp.lo.x > cellHi.x || pp.hi.x < cellLo.x || pp.lo.y > cellHi.y || pp.hi.y < cellLo.y ||
                pp.lo.z > cellHi.z || pp.hi.z < cellLo.z)
            {
                continue;
            }
            const glm::vec3* p = piecePoints.data() + pp.first;
            for (int k = 1; k + 1 < pp.count; k++)
            {
                polyclip::Poly clipped;
                polyclip::clipToBox(polyOf(p[0], p[k], p[k + 1]), cellLo, cellHi, clipped);
                addPoly(made, clipped, pp.material, r.upm);
            }
        }
    }
    Simulation::Part carvedCells;
    carvedCells.key = cellsKey;
    Mesh& m         = carvedCells.mesh;
    for (za::SizeT c = 0; c < w.cellMade.size(); c++)
    {
        const Mesh& made = w.cellMade[c];
        if (!r.detached[c] || made.triangles.empty())
        {
            continue;
        }
        const IPLint32 base = static_cast<IPLint32>(m.vertices.size());
        for (const IPLVector3& v : made.vertices)
        {
            m.vertices.pushBack(v);
        }
        for (const IPLTriangle& t : made.triangles)
        {
            m.triangles.pushBack(IPLTriangle{{t.indices[0] + base, t.indices[1] + base, t.indices[2] + base}});
        }
        for (const IPLint32 mat : made.materials)
        {
            m.materials.pushBack(mat);
        }
    }
    out.pushBack(ZA_MOVE(carvedCells));
}

void CarvedWorld::reset(Simulation& sim)
{
    restart(sim);
    copied = nullptr;
    facePoints.clear();
    faces.clear();
}

void CarvedWorld::prepare(const qmodel_t* model)
{
    if (geomod::enabled())
    {
        copyOnce(model);
    }
}

void CarvedWorld::copyOnce(const qmodel_t* model)
{
    if (!model || model->type != mod_brush || copied == model)
    {
        return;
    }
    QVR_PROFILE("audio carve world copy");
    copyWorld(model); // (no build reads the faces now: reset waited for it, and none starts before a carve)
    copied = model;
}

void CarvedWorld::restart(Simulation& sim)
{
    sim.waitParts();
    world       = nullptr;
    upm         = 0.f;
    geoVersion  = 0;
    editSerial  = 0;
    lastBuildAt = 0.0;
    started     = false;
    cellTris.clear();
    cellMade.clear();
    wholeTris.clear();
    splitTris = 0;
    detached.clear();
    pieceHash.clear();
    boxesSeen.clear();
    req = Request{};
    st  = Stats{};
}

void CarvedWorld::frame(Simulation& sim, const qmodel_t* model, float unitsPerMetre)
{
    if (!model || model->type != mod_brush || !sim.hasScene())
    {
        return;
    }
    if (model != world || unitsPerMetre != upm || sim.epoch() != epoch)
    {
        restart(sim); // (another map, units, or scene: the map's own world in it again; a new map's reset, the
                      // listener's, has dropped the last one's faces)
        world = model;
        upm   = unitsPerMetre;
        epoch = sim.epoch();
    }
    if (sim.partsPending())
    {
        return; // (one build at a time: what changed meanwhile is taken after it)
    }
    st.worldTris           = splitTris;
    const unsigned version = geomod::version();
    const za::U32  serial  = brushes::editSerial();
    if (started ? version == geoVersion && serial == editSerial : geomod::boxCount() == 0)
    {
        return;
    }
    const double start = Sys_DoubleTime();
    // Coalesce rapid explosion bursts in live play so Steam Audio's Embree BVH isn't rebuilt/committed on every
    // intermediate promote/merge/cut step. Keep the first carve and vr_fixed_frames tests immediate.
    if (started && vr_fixed_frames.value == 0.f && lastBuildAt > 0.0 && start - lastBuildAt < 0.25)
    {
        return;
    }
    geoVersion = version;
    editSerial = serial;
    req        = Request{};
    req.upm    = upm;
    if (!started)
    {
        started = true;
        copyOnce(model); // (copied at the map's start when carving was on then: nothing)
        const za::SizeT n = static_cast<za::SizeT>(dims[0] * dims[1] * dims[2]);
        detached.assign(n, za::U8{0});
        pieceHash.assign(n, za::U64{0});
        req.split = true;
    }
    const za::SizeT n       = detached.size();
    const za::SizeT regions = static_cast<za::SizeT>(regionCount());
    req.regions.assign(regions, za::U8{req.split ? za::U8{1} : za::U8{0}}); // (the first: all of the map's world)
    za::Vector<za::U8> dirty(n, za::U8{0});
    const auto         touch = [&](const glm::dvec3& lo, const glm::dvec3& hi)
    {
        int a[3], b[3];
        cellRange(lo, hi, a, b);
        for (int z = a[2]; z <= b[2]; z++)
        {
            for (int y = a[1]; y <= b[1]; y++)
            {
                for (int x = a[0]; x <= b[0]; x++)
                {
                    const za::SizeT c = static_cast<za::SizeT>(x + dims[0] * (y + dims[1] * z));
                    dirty[c]          = 1;
                    if (!detached[c])
                    {
                        detached[c]                                                        = 1;
                        req.regions[static_cast<za::SizeT>(regionOf(static_cast<int>(c)))] = 1;
                    }
                }
            }
        }
    };
    // The boxes added since the last build (a box gone, a load's new set: every cell from the start).
    const za::Vector<glm::dvec3>& boxes  = geomod::boxList();
    bool                          prefix = boxesSeen.size() <= boxes.size();
    for (za::SizeT i = 0; prefix && i < boxesSeen.size(); i++)
    {
        prefix = boxesSeen[i] == boxes[i];
    }
    if (!prefix)
    {
        detached.assign(n, za::U8{0});
        pieceHash.assign(n, za::U64{0});
        boxesSeen.clear();
        req.regions.assign(regions, za::U8{1});
    }
    for (za::SizeT i = boxesSeen.size(); i + 1 < boxes.size(); i += 2)
    {
        touch(boxes[i] - glm::dvec3{1.0}, boxes[i + 1] + glm::dvec3{1.0});
    }
    boxesSeen = boxes;
    // The pieces: a cell whose pieces changed (made, cut, gone) is made again.
    struct Seen
    {
        int        id{0};
        glm::dvec3 lo{0.0}, hi{0.0};
    };
    za::Vector<Seen>    seen;
    za::Vector<za::U64> hash(n, za::U64{0});
    brushes::forEach([&](const brushes::Brush& b)
    {
        if (!worldPieceGroup(b.group))
        {
            return;
        }
        Seen      s;
        qmodel_t* m = nullptr;
        glm::vec3 o{0.f};
        if (brushes::modelOf(b.id, m, o) && m)
        {
            s.lo = glm::dvec3{o + geom::vec(m->mins)};
            s.hi = glm::dvec3{o + geom::vec(m->maxs)};
        }
        else if (!brushes::bounds(b, s.lo, s.hi))
        {
            return;
        }
        s.id = b.id;
        seen.pushBack(s);
        int a[3], e[3];
        cellRange(s.lo, s.hi, a, e);
        for (int z = a[2]; z <= e[2]; z++)
        {
            for (int y = a[1]; y <= e[1]; y++)
            {
                for (int x = a[0]; x <= e[0]; x++)
                {
                    const za::SizeT c = static_cast<za::SizeT>(x + dims[0] * (y + dims[1] * z));
                    hash[c]           = mix(hash[c], b.id, b.rev);
                }
            }
        }
    });
    for (za::SizeT c = 0; c < n; c++)
    {
        if (hash[c] != pieceHash[c])
        {
            dirty[c] = 1;
            if (!detached[c])
            {
                detached[c]                                                        = 1;
                req.regions[static_cast<za::SizeT>(regionOf(static_cast<int>(c)))] = 1;
            }
        }
    }
    pieceHash = ZA_MOVE(hash);
    for (za::SizeT c = 0; c < n; c++)
    {
        if (dirty[c])
        {
            req.cells.pushBack(static_cast<int>(c));
        }
    }
    int remade = 0;
    for (const za::U8 g : req.regions)
    {
        remade += g;
    }
    if (req.cells.empty() && remade == 0)
    {
        return;
    }
    // The pieces' faces where a cell is made again.
    for (const Seen& s : seen)
    {
        int  a[3], e[3];
        bool wanted = false;
        cellRange(s.lo, s.hi, a, e);
        for (int z = a[2]; z <= e[2] && !wanted; z++)
        {
            for (int y = a[1]; y <= e[1] && !wanted; y++)
            {
                for (int x = a[0]; x <= e[0] && !wanted; x++)
                {
                    wanted = dirty[static_cast<za::SizeT>(x + dims[0] * (y + dims[1] * z))] != 0;
                }
            }
        }
        const brushes::Brush* b = wanted ? brushes::find(s.id) : nullptr;
        if (!b)
        {
            continue;
        }
        req.pieceBrushes.pushBack(*b);
    }
    req.boxes    = boxes;
    req.detached = detached;
    za::Vector<int> keep;
    for (za::SizeT g = 0; g < regions; g++)
    {
        keep.pushBack(regionKey(static_cast<int>(g)));
    }
    keep.pushBack(cellsKey);
    int apart = 0;
    for (za::SizeT c = 0; c < n; c++)
    {
        apart += detached[c];
    }
    st.cells    = static_cast<int>(n);
    st.detached = apart;
    lastBuildAt = start;
    (void)sim.buildParts(make, this, ZA_MOVE(keep));
    st.lastCells   = static_cast<int>(req.cells.size());
    st.lastRegions = remade;
    st.gatherMs    = (Sys_DoubleTime() - start) * 1000.0;
    st.changes++;
}

} // namespace qvr::audio
