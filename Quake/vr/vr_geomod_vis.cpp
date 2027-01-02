#include "vr_replicated_map.hpp"
// vr_geomod_vis.cpp -- the carved world's visibility, Path 3 stage B (vr_geomod.hpp; DEFORMATION.md "Path 3"): the
// map's precomputed PVS kept after a carve and opened through the carved boxes (geomodC; his words 2026-12-10: "If I
// stand inside carved geometry, some objects get culled (e.g. doors, lifts, ladders) even though I can see them").
//
// The boxes that meet (grown by a unit) make one opening. Its open leaves: the map's non-solid leaves its boxes touch
// (grown by openingReach: a carve that ends on a room's face touches the room); found when the boxes change
// (geomod::version), at the first view after it, for the new boxes alone. A leaf's own PVS, and a box's leaves' union, are
// decompressed when a view first needs them, and kept: most craters open onto nothing new, and need none. A view at `org` with the
// PVS `vis` (its leaf's, or SV_FatPVS's) sees, added:
//   - inside an opening (`org` within eyeReach of one of its boxes: the eye in a crater, in the compiled world's solid
//     or not): the opening's union -- every open leaf it touches, and what they see;
//   - else, for each opening one of whose leaves `vis` has: the opening's leaves `vis` lacks, and what each sees (room A
//     sees room B through a hole, and what B sees; a crater that opens onto nothing new adds nothing).
// Far rooms seen through no hole stay culled: HM3's "no PVS while any hole exists" is kept for the legacy blast spheres
// alone (the world holes, Path 2: removed). One level: a second opening seen only through the first is not added.
// The server's fat PVS (SV_FatPVS: the entities sent, r_showbboxes) and the monsters' sight (PF_newcheckclient) take it
// in place; the client's view (R_ChooseVis: the world's faces, the static entities) a copy. An entity with no leaf
// (wholly in the compiled world's solid: a monster or item in a crater) is sent when the view sees an opening it is in.

#include "q_types.h"
#include <glm/vec3.hpp>
#include "common.h"
#include "mathlib.h"
#include "sys.h"
#include "host.h"
#include "console.h"
#include "gl_model.h"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_api_content.h"
#include "vr_api_render.h"
#include "vr_brushes.hpp"
#include "vr_geomod.hpp"
#include "vr_hull.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_worldcells.hpp"

namespace qvr::geomod
{
namespace
{

constexpr float openingReach = 2.f; // a box grown by this finds the open leaves it touches
constexpr float eyeReach     = 8.f; // a view within this of a box is in it (SV_FatPVS's own reach)

struct Opening
{
    za::Vector<int>    boxes;  // geomod::box indices
    za::Vector<int>    leaves; // its open leaves, as PVS bits (the leaf's index less one)
    za::Vector<za::U8> all;    // what they see together (a row; empty: not asked for yet: unionOf)
};

// A box's open leaves and their PVS's union (a row; empty: not asked for yet), kept while the box stays as it was (the
// boxes before a carve's new one do).
struct BoxVis
{
    glm::vec3          lo{1e30f}, hi{-1e30f};
    za::Vector<int>    leaves;
    za::Vector<za::U8> all;
};

struct CarveVis
{
    unsigned              version  = 0; // geomod::version() they were made for (0: never)
    const qmodel_t*       world    = nullptr;
    int                   rowBytes = 0; // a PVS's bytes (the map's leaves less the solid one, 8 a byte)
    za::Vector<Opening>   openings;
    za::Vector<glm::vec3> boxes;  // lo, hi pairs (geomod::box)
    za::Vector<int>       parent; // connected components of boxes, retained across appends
    za::Vector<za::U8>    before; // SV_FatPVS's as it was (opened in place)
    za::Vector<za::U8>    view;   // the client's view's (R_ChooseVis: valid until its next call)
    za::Vector<za::U8>    none;   // an empty PVS (a view in the solid)
    double                ms     = 0.0;
    double                findMs = 0.0, rowsMs = 0.0; // (the last make: leaves found, rows copied)
    int                   leaves = 0;
    // worldcells: each leaf's PVS decompressed once for the world (not every leaf of every opening at every carve:
    // 4.8 ms of the worst frame with 7 craters on vrstart), and the leaves met by this make (once each, no search).
    const qmodel_t*     rowsWorld = nullptr;
    int                 rowsLeafs = 0;
    za::Vector<int>     rowOf; // a leaf's offset in rows, in rows (-1: not yet)
    za::Vector<za::U8>  rows;
    za::Vector<za::U32> seen; // a leaf's last make (seenStamp: met in this one)
    za::Vector<BoxVis>  boxVis;
    za::U32             seenStamp = 0;
};
void forgetLeafRows();
mem::ReplicatedMap<CarveVis, forgetLeafRows> carveVis{"carve openings' leaf rows", "carve openings' leaf rows (client)"};

// A world gone: its leaves' rows with it (the next world's model may stand at the same address).
void forgetLeafRows()
{
    carveVis.rowsWorld = nullptr;
}


[[nodiscard]] bool visBit(const za::U8* vis, int i)
{
    return ((vis[i >> 3] >> (i & 7)) & 1) != 0;
}

[[nodiscard]] bool boxesMeet(const glm::vec3& alo, const glm::vec3& ahi, const glm::vec3& blo, const glm::vec3& bhi, float grow)
{
    return alo.x - grow <= bhi.x && alo.y - grow <= bhi.y && alo.z - grow <= bhi.z && ahi.x + grow >= blo.x &&
           ahi.y + grow >= blo.y && ahi.z + grow >= blo.z;
}

// The non-solid leaves lo..hi touches (BSP descent: once each), as PVS bits, added to `out`.
void openLeavesIn(mnode_t* node, vec3_t lo, vec3_t hi, const qmodel_t* w, za::Vector<int>& out)
{
    while (node->contents >= 0)
    {
        const int side = BoxOnPlaneSide(lo, hi, node->plane);
        if (side == 3)
        {
            openLeavesIn(node->children[0], lo, hi, w, out);
            node = node->children[1];
        }
        else
        {
            node = node->children[side == 1 ? 0 : 1];
        }
    }
    if (node->contents == CONTENTS_SOLID)
    {
        return;
    }
    const int i = static_cast<int>(reinterpret_cast<mleaf_t*>(node) - w->leafs) - 1;
    if (i < 0 || i >= static_cast<int>(carveVis.seen.size()))
    {
        return;
    }
    out.pushBack(i);
}

// dst |= leaf `leaf`'s PVS with its own bit, straight from the map's compressed row (as Mod_LeafPVS reads it: no read past
// the vis data, the rest of a row cut short zeros; no row: everything seen). The zeros are stepped over, not written.
void orLeafPvs(za::U8* dst, const qmodel_t* w, int leaf, int rowBytes)
{
    const byte* in  = w->leafs[leaf + 1].compressed_vis;
    const byte* end = in && w->visdata && in >= w->visdata ? w->visdata + w->visdatasize : nullptr;
    for (int at = 0; at < rowBytes;)
    {
        if (!in)
        {
            dst[at++] = 0xff;
        }
        else if (end && (in >= end || (!*in && in + 1 >= end)))
        {
            break;
        }
        else if (*in)
        {
            dst[at++] |= *in++;
        }
        else
        {
            at += in[1];
            in += 2;
        }
    }
    dst[leaf >> 3] |= static_cast<za::U8>(1 << (leaf & 7));
}

// Leaf `leaf`'s PVS (rowBytes, its own bit set): its offset in carveVis.rows, decompressed at its first use for this
// world.
[[nodiscard]] int leafRowAt(const qmodel_t* w, int leaf)
{
    CarveVis& cv = carveVis;
    int&      at = cv.rowOf[static_cast<za::SizeT>(leaf)];
    if (at < 0)
    {
        at = static_cast<int>(cv.rows.size());
        cv.rows.resize(cv.rows.size() + static_cast<za::SizeT>(cv.rowBytes), 0);
        orLeafPvs(cv.rows.data() + at, w, leaf, cv.rowBytes);
    }
    return at;
}

void orRow(za::U8* out, const za::U8* in)
{
    for (int i = 0; i < carveVis.rowBytes; ++i)
    {
        out[i] |= in[i];
    }
}

// What the opening's leaves see together: its boxes' unions, each made the first time it is asked for.
[[nodiscard]] const za::U8* unionOf(Opening& op)
{
    CarveVis& cv = carveVis;
    if (op.all.empty())
    {
        op.all.resize(static_cast<za::SizeT>(cv.rowBytes), 0);
        for (const int b : op.boxes)
        {
            BoxVis& box = cv.boxVis[static_cast<za::SizeT>(b)];
            if (box.all.empty())
            {
                box.all.resize(static_cast<za::SizeT>(cv.rowBytes), 0);
                for (const int leaf : box.leaves)
                {
                    orLeafPvs(box.all.data(), cv.world, leaf, cv.rowBytes);
                }
            }
            orRow(op.all.data(), box.all.data());
        }
    }
    return op.all.data();
}

[[nodiscard]] int rootOf(za::Vector<int>& parent, int i)
{
    while (parent[static_cast<za::SizeT>(i)] != i)
    {
        parent[static_cast<za::SizeT>(i)] = parent[static_cast<za::SizeT>(parent[static_cast<za::SizeT>(i)])];
        i                                 = parent[static_cast<za::SizeT>(i)];
    }
    return i;
}

// A new box can join several previously separate openings. On load or replica rollback even a list of the
// same length can describe different boxes. Only extend the forest when the entire old prefix still matches.
void connectBoxes(CarveVis& cv, int n)
{
    auto& parent = cv.parent;
    int   first  = static_cast<int>(parent.size());
    if (n < first)
        first = 0;
    const auto& index   = cells::boxIndex();
    bool        indexed = n > 64 && index.world == cv.world && index.world == cells::grid().world &&
                          index.lo.size() == static_cast<za::SizeT>(n) + 1;
    cv.boxes.resize(static_cast<za::SizeT>(n) * 2);
    for (int i = 0; i < n; ++i)
    {
        const za::SizeT k = static_cast<za::SizeT>(i) * 2;
        glm::vec3       lo{}, hi{};
        box(i, lo, hi);
        if (i < first && (cv.boxes[k] != lo || cv.boxes[k + 1] != hi))
            first = 0;
        // A replica can replace the list without changing its size. Never query a stale grid.
        const za::SizeT id = static_cast<za::SizeT>(i) + 1;
        indexed            = indexed && index.lo[id] == lo && index.hi[id] == hi;
        cv.boxes[k]        = lo;
        cv.boxes[k + 1]    = hi;
    }

    parent.resize(static_cast<za::SizeT>(n));
    for (int j = first; j < n; ++j)
    {
        const za::SizeT b                 = static_cast<za::SizeT>(j) * 2;
        parent[static_cast<za::SizeT>(j)] = j;
        const auto join                   = [&](int i)
        {
            const za::SizeT a = static_cast<za::SizeT>(i) * 2;
            if (boxesMeet(cv.boxes[a], cv.boxes[a + 1], cv.boxes[b], cv.boxes[b + 1], 1.f))
                parent[static_cast<za::SizeT>(rootOf(parent, i))] = j;
        };
        if (j < 64 || !indexed)
        {
            for (int i = 0; i < j; ++i)
                join(i);
            continue;
        }
        // The exact test grows the older box. Pad the reverse query beyond one unit for float rounding.
        cells::forEachIn(index,
                         cv.boxes[b] - 2.f,
                         cv.boxes[b + 1] + 2.f,
                         [&](int id)
        {
            if (id <= j)
                join(id - 1);
        });
    }
}

void makeOpenings()
{
    QVR_PROFILE("carve openings");
    CarveVis& cv = carveVis;
    cv.version   = version();
    cv.world     = hull::carvedWorldModel(); // (a remote client: its replica, vr_geomod_net.cpp)
    cv.openings.clear();
    qmodel_t* w = hull::carvedWorldModel();
    const int n = boxCount();
    if (!cv.world || n == 0)
    {
        return;
    }
    double t0            = Sys_DoubleTime();
    cv.leaves            = 0;
    cv.findMs            = 0.0;
    cv.rowsMs            = 0.0;
    cv.rowBytes          = (w->numleafs + 7) >> 3;
    const za::SizeT size = static_cast<za::SizeT>(
        (cv.rowBytes + VIS_ALIGN_MASK) & ~VIS_ALIGN_MASK); // (as the vis buffers: R_MarkSurfaces)
    cv.view.resize(size, 0);
    cv.none.resize(size, 0);
    cv.before.resize(size, 0);
    ZA_MEMSET(cv.none.data(), 0, size);
    constexpr za::SizeT rowsCap = za::SizeT{32} << 20; // (the rows kept: past 32 MB, decompressed again from here)
    if (cv.rowsWorld != w || cv.rowsLeafs != w->numleafs || cv.rows.size() > rowsCap)
    {
        cv.rowsWorld = w;
        cv.rowsLeafs = w->numleafs;
        cv.boxVis.clear();
        cv.rows.clear();
        cv.rowOf.clear();
        cv.rowOf.resize(static_cast<za::SizeT>(w->numleafs), -1);
        cv.seen.clear();
        cv.seen.resize(static_cast<za::SizeT>(w->numleafs), 0);
        cv.seenStamp = 0;
    }
    connectBoxes(cv, n);
    za::Vector<int> openingOf;
    openingOf.resize(static_cast<za::SizeT>(n), -1);
    for (int i = 0; i < n; ++i)
    {
        int& o = openingOf[static_cast<za::SizeT>(rootOf(cv.parent, i))];
        if (o < 0)
        {
            o = static_cast<int>(cv.openings.size());
            cv.openings.pushBack(Opening{});
        }
        cv.openings[static_cast<za::SizeT>(o)].boxes.pushBack(i);
    }
    // The boxes' open leaves: kept from the last make while the box is as it was (a new carve: its box alone).
    cv.boxVis.resize(static_cast<za::SizeT>(n));
    for (int i = 0; i < n; ++i)
    {
        BoxVis&          b  = cv.boxVis[static_cast<za::SizeT>(i)];
        const glm::vec3& lo = cv.boxes[static_cast<za::SizeT>(i) * 2];
        const glm::vec3& hi = cv.boxes[static_cast<za::SizeT>(i) * 2 + 1];
        if (b.lo == lo && b.hi == hi)
        {
            continue;
        }
        b.lo = lo;
        b.hi = hi;
        b.leaves.clear();
        b.all.clear();
        vec3_t glo{lo.x - openingReach, lo.y - openingReach, lo.z - openingReach};
        vec3_t ghi{hi.x + openingReach, hi.y + openingReach, hi.z + openingReach};
        openLeavesIn(w->nodes, glo, ghi, w, b.leaves);
    }
    const double tRows = Sys_DoubleTime();
    cv.rowsMs          = (tRows - t0) * 1000.0;
    // The openings' leaves, once each.
    for (Opening& op : cv.openings)
    {
        if (++cv.seenStamp == 0) // (wrapped: every leaf unseen again)
        {
            ZA_MEMSET(cv.seen.data(), 0, cv.seen.size() * sizeof(za::U32));
            cv.seenStamp = 1;
        }
        for (const int b : op.boxes)
        {
            for (const int leaf : cv.boxVis[static_cast<za::SizeT>(b)].leaves)
            {
                za::U32& seen = cv.seen[static_cast<za::SizeT>(leaf)];
                if (seen != cv.seenStamp)
                {
                    seen = cv.seenStamp;
                    op.leaves.pushBack(leaf);
                }
            }
        }
        cv.leaves += static_cast<int>(op.leaves.size());
    }
    cv.findMs = (Sys_DoubleTime() - tRows) * 1000.0;
    cv.ms     = cv.findMs + cv.rowsMs;
    if (developer.value)
    {
        Con_Printf("carve openings: %d openings, %d leaves, rows of %d bytes: openings %.3f ms, boxes %.3f ms\n",
                   static_cast<int>(cv.openings.size()),
                   cv.leaves,
                   cv.rowBytes,
                   cv.findMs,
                   cv.rowsMs);
    }
}

// The openings, made for this world's boxes; false: none (nothing carved, or another world).
[[nodiscard]] bool openingsFor(const qmodel_t* world)
{
    if (boxCount() == 0 || !world || world != hull::carvedWorldModel())
    {
        return false;
    }
    if (carveVis.version != version() || carveVis.world != world)
    {
        makeOpenings();
    }
    return !carveVis.openings.empty();
}

[[nodiscard]] bool inOpening(const Opening& op, const glm::vec3& lo, const glm::vec3& hi, float reach)
{
    for (const int b : op.boxes)
    {
        if (boxesMeet(lo,
                      hi,
                      carveVis.boxes[static_cast<za::SizeT>(b) * 2],
                      carveVis.boxes[static_cast<za::SizeT>(b) * 2 + 1],
                      reach))
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool seesOpening(const Opening& op, const za::U8* vis)
{
    for (const int leaf : op.leaves)
    {
        if (visBit(vis, leaf))
        {
            return true;
        }
    }
    return false;
}

// `in` (a view's PVS) opened through the carve into `out` (a copy of it, or the same bits elsewhere); false: nothing added.
bool openView(const za::U8* in, za::U8* out, const glm::vec3& org)
{
    bool any = false;
    for (Opening& op : carveVis.openings)
    {
        if (op.leaves.empty())
        {
            continue;
        }
        if (inOpening(op, org, org, eyeReach))
        {
            orRow(out, unionOf(op));
            any = true;
            continue;
        }
        if (!seesOpening(op, in))
        {
            continue;
        }
        for (const int leaf : op.leaves)
        {
            if (!visBit(in, leaf))
            {
                const int at = leafRowAt(carveVis.world, leaf); // (before the row's pointer: it may grow rows)
                orRow(out, carveVis.rows.data() + at);
                any = true;
            }
        }
    }
    return any;
}

} // namespace

int openingLeafAt(const glm::vec3& p)
{
    if (openingsFor(hull::carvedWorldModel()))
    {
        // openView adds every leaf of an opening when the view sees any one of them.
        for (const Opening& op : carveVis.openings)
        {
            if (!op.leaves.empty() && inOpening(op, p, p, 1.f))
            {
                return op.leaves[0] + 1;
            }
        }
    }
    return 0;
}

int leafPvsWrong()
{
    qmodel_t* const    w     = hull::carvedWorldModel();
    const int          bytes = w ? (w->numleafs + 7) >> 3 : 0;
    int                wrong = 0;
    za::Vector<za::U8> row;
    for (int leaf = 0; w && leaf < w->numleafs; ++leaf)
    {
        row.assign(static_cast<za::SizeT>(bytes), 0);
        orLeafPvs(row.data(), w, leaf, bytes);
        const byte* const all = Mod_LeafPVS(&w->leafs[leaf + 1], w);
        bool              ok  = true;
        for (int i = 0; i < bytes; ++i)
        {
            const int own = i == leaf >> 3 ? 1 << (leaf & 7) : 0;
            ok            = ok && row[static_cast<za::SizeT>(i)] == (all[i] | own);
        }
        wrong += ok ? 0 : 1;
    }
    return wrong;
}

VisStats visStats()
{
    VisStats s;
    if (!openingsFor(hull::carvedWorldModel()))
    {
        return s;
    }
    s.openings = static_cast<int>(carveVis.openings.size());
    for (const Opening& op : carveVis.openings)
    {
        s.leaves += static_cast<int>(op.leaves.size());
    }
    s.ms = carveVis.ms;
    return s;
}

} // namespace qvr::geomod

// ---------------------------------------------------------------------------------------------------------------------
// The hooks (vr_api_content.h, vr_api_render.h). Main thread.

// SV_FatPVS, PF_newcheckclient: `fat` (`bytes`, at least a row) opened in place for a view at `org`.
extern "C" void VR_GeomodFatPVS(const float* org, byte* fat, int bytes, const struct qmodel_s* world)
{
    using namespace qvr::geomod;
    if (!fat || !openingsFor(world) || bytes < carveVis.rowBytes)
    {
        return;
    }
    ZA_MEMCPY(carveVis.before.data(), fat, static_cast<za::SizeT>(carveVis.rowBytes));
    (void)openView(carveVis.before.data(), fat, glm::vec3{org[0], org[1], org[2]});
}

// R_ChooseVis: the view's PVS `vis` (null: its leaf is solid) opened for a view at `org`: `vis` itself if nothing is
// added, else a copy (valid until the next call); null if `vis` was and no opening holds the view (the caller's
// all-visible fallback).
extern "C" const byte* VR_GeomodViewVis(const byte* vis, const float* org, const struct qmodel_s* world)
{
    using namespace qvr::geomod;
    if (!openingsFor(world))
    {
        return vis;
    }
    const za::U8*   in  = vis ? vis : carveVis.none.data();
    za::U8* const   out = carveVis.view.data();
    const za::SizeT n   = carveVis.view.size(); // (the aligned size: R_MarkSurfaces copies that much)
    ZA_MEMCPY(out, in, static_cast<za::SizeT>(carveVis.rowBytes));
    ZA_MEMSET(out + carveVis.rowBytes, 0, n - static_cast<za::SizeT>(carveVis.rowBytes));
    return openView(in, out, glm::vec3{org[0], org[1], org[2]}) ? out : vis;
}

namespace qvr::geomod
{
bool visibleInOpening(const qmodel_t* world, const byte* pvs, const glm::vec3& lo, const glm::vec3& hi)
{
    if (!openingsFor(world))
        return false;
    for (const geomod::Opening& op : geomod::carveVis.openings)
    {
        if (geomod::inOpening(op, lo, hi, 1.f) && geomod::seesOpening(op, pvs))
        {
            return true;
        }
    }
    return false;
}

// openView's bit `bit` alone: `pvs` has it, or an opening the view is in has it in its union, or one the view sees has
// it in the row of one of its leaves `pvs` lacks (no row copied or OR'd: the bit, looked up).
bool fatPvsHas(const qmodel_t* world, const byte* pvs, int bytes, const glm::vec3& org, int bit)
{
    if (visBit(pvs, bit))
    {
        return true;
    }
    if (!openingsFor(world) || bytes < carveVis.rowBytes || bit >= carveVis.rowBytes * 8)
    {
        return false;
    }
    for (Opening& op : carveVis.openings)
    {
        if (op.leaves.empty())
        {
            continue;
        }
        if (inOpening(op, org, org, eyeReach))
        {
            if (visBit(unionOf(op), bit))
            {
                return true;
            }
            continue;
        }
        if (!seesOpening(op, pvs))
        {
            continue;
        }
        for (const int leaf : op.leaves)
        {
            if (visBit(pvs, leaf))
            {
                continue;
            }
            const int at = leafRowAt(carveVis.world, leaf); // (before the row's pointer: it may grow rows)
            if (visBit(carveVis.rows.data() + at, bit))
            {
                return true;
            }
        }
    }
    return false;
}
} // namespace qvr::geomod
