// vr_permdecals.cpp -- see vr_permdecals.hpp.

#include "vr_permdecals.hpp"
#include "vr_geom.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "vr_decals.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_entlists.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include "q_gltypes.h"
#include "vr_api_render.h"


#include <stdio.h>
#include <stdlib.h>

namespace qvr::permdecals
{
namespace
{

// A page's own texels across, its slot's (a texel of its neighbours' round it: the bilinear filter's), the mip levels
// baked (32 to 4 texels a slot). QVR_PERMDECAL_FUNCTIONS (vr_glsl.h) has them too.
constexpr int pageTexels = 30;
constexpr int slotTexels = 32;
constexpr int levels     = 4;
// A face's pages: across + down * pagesDown (in a float: both under 4096).
constexpr int pagesDown = 4096;
// The page table's length at most: its offsets go to the shader as floats (exact up to 2^24).
constexpr za::SizeT tableMax = za::SizeT{1} << 24;
// Stamps kept for the saves at most (the oldest forgotten first: by then their pages have likely given their slots up).
constexpr za::SizeT stampsMax = 65536;
// (An empty texel: no change: the stored value is half the factor, in 10 bits: 512 / 1023 is 1 exactly when read back;
// the bake program's emptied slots.)

// A face's layout: its plane's axes, its pages.
struct Layout
{
    glm::vec3 origin{0.f};          // the point of its plane at texel (0, 0)
    glm::vec3 t{0.f}, b{0.f};       // its axes along it (unit length)
    float     t0 = 0.f, b0 = 0.f;   // where its texels start along them
    za::U32   table  = 0;           // its first page in the table
    za::U16   across = 0, down = 0; // its pages (0: none)
};

// A face of the carved world's pieces with pages of its own (pieceFace), in world space.
struct PieceFace
{
    int slot = -1, k = 0; // the GPU slot that holds it (vr_brush_upload.cpp), which of its faces
    za::SmallVector<glm::vec3, 4> poly;
    glm::vec3                     normal{0.f}, middle{0.f}, lo{0.f}, hi{0.f};
    Layout                        l;
};
// Pages of the table in a row.
struct PageRange
{
    za::U32 first = 0, count = 0;
};
// The table's pages kept for them after the world's (a fight's craters: a few thousand; past it their marks stay live).
constexpr za::U32 piecePages = 65536;

// Boxes by the cells they reach (hashed), to look through only those near a place: a box is in each of its cells' lists;
// forNear visits it once (in the lowest cell it and the place share). `loOf(i)`: the low corner it was added with.
struct BoxGrid
{
    static constexpr float     cell = 128.f;
    static constexpr za::SizeT size = 1024; // lists (a power of two)
    za::Vector<za::U32>        lists[size];

    [[nodiscard]] static glm::ivec3 cellOf(const glm::vec3& p)
    {
        return glm::ivec3{glm::floor(p / cell)};
    }
    [[nodiscard]] za::Vector<za::U32>& at(const glm::ivec3& c)
    {
        return lists[(static_cast<za::U32>(c.x) * 73856093u ^ static_cast<za::U32>(c.y) * 19349663u ^
                      static_cast<za::U32>(c.z) * 83492791u) &
                     (size - 1)];
    }
    template <class Fn>
    void cells(const glm::vec3& lo, const glm::vec3& hi, Fn&& fn)
    {
        const glm::ivec3 a = cellOf(lo), b = cellOf(hi);
        for (int z = a.z; z <= b.z; z++)
        {
            for (int y = a.y; y <= b.y; y++)
            {
                for (int x = a.x; x <= b.x; x++)
                {
                    fn(glm::ivec3{x, y, z});
                }
            }
        }
    }
    void add(za::U32 i, const glm::vec3& lo, const glm::vec3& hi)
    {
        cells(lo,
              hi,
              [&](const glm::ivec3& c)
        {
            za::Vector<za::U32>& l = at(c);
            if (l.empty() || l.back() != i) // (two of its cells in one list)
            {
                l.pushBack(i);
            }
        });
    }
    void remove(za::U32 i, const glm::vec3& lo, const glm::vec3& hi)
    {
        cells(lo,
              hi,
              [&](const glm::ivec3& c)
        {
            za::Vector<za::U32>& l = at(c);
            for (za::SizeT k = 0; k < l.size(); k++)
            {
                if (l[k] == i)
                {
                    l.eraseAt(k);
                    break;
                }
            }
        });
    }
    template <class LoOf, class Fn>
    void forNear(const glm::vec3& lo, const glm::vec3& hi, LoOf&& loOf, Fn&& fn)
    {
        const glm::ivec3 first = cellOf(lo);
        cells(lo,
              hi,
              [&](const glm::ivec3& c)
        {
            for (const za::U32 i : at(c))
            {
                if (c == glm::max(first, cellOf(loOf(i))))
                {
                    fn(i);
                }
            }
        });
    }
    void clear()
    {
        for (za::Vector<za::U32>& l : lists)
        {
            l.clear();
        }
    }
};

// The map laid out (the main thread's): made with the brush models' vertex buffer (VR_PermDecalsLayout), kept while
// the same map is loaded again with the same density.
struct MapLayout
{
    const qmodel_t*                     model           = nullptr;
    char                                name[MAX_QPATH] = {};
    int                                 surfaces        = 0;
    float                               density         = 1.f;
    za::Vector<Layout>                  faces;     // by the world model's surface index (its brush models' too)
    za::Vector<za::U32>                 laid;      // the surfaces laid out, in their pages' order (pageHeld)
    za::Vector<za::U32>                 held;      // by surface: its pages with a slot
    za::Vector<za::U32>                 marked;    // a bit a surface: those with one (markedFaces)
    za::Vector<za::U32>                 table;     // each page's slot + 1 (0: none)
    za::Vector<const qmodel_t*>         submodels; // by number (*n)
    za::Vector<PieceFace>               pieces;    // (slot -1: free, in piecesFree)
    za::Vector<za::U32>                 piecesFree;
    za::Vector<za::SmallVector<int, 8>> bySlot;    // a GPU slot's pieces, by its faces (-1: none)
    BoxGrid                             pieceGrid; // the pieces in use
    BoxGrid                             stampGrid; // the kept marks (stamps) on the world, by their boxes
    za::Vector<PageRange>               pieceFree; // of the pieces' pages, in order, never two that touch
};
MapLayout map;

// A slot of the atlas: the page in it (its table index + 1; 0: free), the flush it was last baked for, its neighbours
// in the order the slots in use were last baked (none: noSlot).
constexpr za::U32 noSlot = 0xFFFFFFFFu;
struct Slot
{
    za::U32 page  = 0;
    za::U32 used  = 0;
    za::U32 older = noSlot, newer = noSlot;
};

// The atlas (the main thread's): a 2D array texture of `size` square layers, `perRow` slots a row; slot n is in layer
// n / perLayer. Its slots (on the CPU) grow a few layers at a time when full, up to vr_permdecal_atlas_max MB; the
// texture is made (and made larger, the layers baked so far copied over) by the next flush. GL objects made at the
// first flush with pages (the bake program at the map's load).
struct Atlas
{
    GLuint              texture = 0, fbo = 0, readFbo = 0, program = 0;
    bool                programFailed = false;
    int                 size = 0, perRow = 0, layers = 0;   // the slots' (the CPU's)
    int                 textureSize = 0, textureLayers = 0; // the texture's
    za::SizeT           perLayer = 0;
    za::Vector<Slot>    slots;
    za::Vector<za::U32> free;  // free slots, the last taken first
    za::Vector<za::U32> freed; // given back since the last flush (what is queued for them drawn first): free after it
    za::U32             oldest = noSlot, newest = noSlot; // the slots in use, baked least and most recently
    za::U32             serial = 1; // flushes so far: a slot baked since the last is not given up (its bake is pending)
};
Atlas              atlas;
gfx::StorageBuffer tableBuffer; // the page table, vr_permdecal_table_ring 0: changed in place (runs of entries)

// decalring (vr_permdecal_table_ring 1, qeyeprof E1): the page table in a ring of buffers. A frame that changes it
// writes the next one, which the GPU finished reading frames ago (glBufferSubData into the buffer the frames in flight
// still read made the Quest's driver wait or copy: 3.6 ms a frame, 19 ms spikes, in fight48): each buffer keeps the
// entries changed since it was last written ([lo, hi), or `all`), sent as one range when its turn comes (all of it,
// orphaned, when that range is large). `drawn`: the mode the last upload was in, the buffers bind() binds.
constexpr int tableRingSize = 3;
struct TableRing
{
    gfx::StorageBuffer buffers[tableRingSize];
    za::U32            lo[tableRingSize] = {}, hi[tableRingSize] = {};
    bool               all[tableRingSize] = {true, true, true};
    int                current            = 0;
    int                drawn              = -1; // 0 tableBuffer, 1 the ring, -1 none yet
};
TableRing tableRing; // seat-shared: the world's baked layer's GL buffers (every view's), as tableBuffer

// What the next flush draws (the main thread's): by layer, the bakes' quads (6 vertices each, in every level), the
// slots emptied first (drawn as quads too, without blending: one draw a layer and level); the page table's entries
// changed (all of it: `tableAll`).
struct BakeVertex
{
    glm::vec4 posSt; // the slot's corner in the level's clip space, the mark's coordinates there
    glm::vec4 cell;  // its cell in the marks' atlas (-1: the slot emptied), its colour's share
};
struct Pending
{
    za::Vector<za::Vector<BakeVertex>> quads, bloodQuads, clears; // by layer
    za::SizeT                          quadCount = 0;
    za::Vector<za::U32>                table; // entries changed
    bool                               tableAll = false;
};

Pending pending;
bool    bloodBaked = false; // anyBlood

// What was baked, for the saves (in its model's space); the newest last (map.stampGrid: the world's).
za::Vector<Stamp> stamps;

// Marks on brush models (doors, lifts) that show later (the gore's flying blood: vr_decals.cpp's delay), in their
// model's space as they were laid: baked when they show (bakeDue), as the static world's live marks show then.
struct Waiting
{
    Stamp  stamp;
    double due; // cl.time it shows at
};
za::Vector<Waiting> waiting;

// vr_permdecal_info's counts since the map's start.
struct Counts
{
    long long stamps = 0, faces = 0, pages = 0, evicted = 0, dropped = 0;
    // The flushes': how many drew, their quads (a page a mark), the most in one, the most slots emptied in one, the
    // page table's bytes uploaded.
    long long flushes = 0, quads = 0, worstQuads = 0, worstClears = 0, tableBytes = 0;
    long long grown       = 0; // the atlas's growths (a layer or more each)
    double    worstMs     = 0.0;
    long long slowFlushes = 0; // the flushes' CPU time: the most, how many over 0.5 ms
};
Counts counts;

// A face's polygon cut to a mark (bakeFace).
struct PermScratch
{
    za::Vector<glm::vec3> poly, clipped;
    auto                  members()
    {
        return qvr::mem::list(poly, clipped);
    }
};
mem::Scratch<PermScratch> permdecalsScratch{"permdecals"};

// A mark's frame, worked out once for every face it is tried on.
struct Frame
{
    glm::vec3 U{0.f}, V{0.f};
    float     hu = 0.f, hv = 0.f;
    glm::vec3 lo{0.f}, hi{0.f};
    glm::vec3 sideNormal[4]{};
    float     sideDist[4]{};
};

[[nodiscard]] bool frameOf(const Stamp& s, Frame& f)
{
    f.hu = glm::length(s.u);
    f.hv = glm::length(s.v);
    if (f.hu <= 1e-4f || f.hv <= 1e-4f)
    {
        return false;
    }
    f.U                    = s.u / f.hu;
    f.V                    = s.v / f.hv;
    const glm::vec3 extent = glm::abs(s.u) + glm::abs(s.v) + glm::abs(s.normal) * s.depth;
    f.lo                   = s.centre - extent;
    f.hi                   = s.centre + extent;
    f.sideNormal[0]        = f.U;
    f.sideNormal[1]        = -f.U;
    f.sideNormal[2]        = f.V;
    f.sideNormal[3]        = -f.V;
    f.sideDist[0]          = glm::dot(s.centre, f.U) + f.hu;
    f.sideDist[1]          = glm::dot(s.centre, -f.U) + f.hu;
    f.sideDist[2]          = glm::dot(s.centre, f.V) + f.hv;
    f.sideDist[3]          = glm::dot(s.centre, -f.V) + f.hv;
    return true;
}

// Keeps the part of `poly` on the inner side of the plane (dot(p, normal) <= dist) into `out` (as vr_decals.cpp's).
void clipPolygon(const za::Vector<glm::vec3>& poly, const glm::vec3& normal, float dist, za::Vector<glm::vec3>& out)
{
    out.clear();
    const za::SizeT n = poly.size();
    for (za::SizeT i = 0; i < n; i++)
    {
        const glm::vec3& a  = poly[i];
        const glm::vec3& b  = poly[(i + 1) % n];
        const float      da = glm::dot(a, normal) - dist, db = glm::dot(b, normal) - dist;
        if (da <= 0.f)
        {
            out.pushBack(a);
        }
        if ((da < 0.f && db > 0.f) || (da > 0.f && db < 0.f))
        {
            out.pushBack(a + (b - a) * (da / (da - db)));
        }
    }
}

[[nodiscard]] bool laidOut()
{
    return map.model && map.model == cl.worldmodel && !map.faces.empty();
}

[[nodiscard]] int atlasSizeWanted()
{
    int size = 1024;
    while (size < 8192 && size < static_cast<int>(vr_permdecal_atlas.value))
    {
        size <<= 1;
    }
    return size;
}

// A layer's bytes, its mip levels with it.
[[nodiscard]] double layerBytes(int size)
{
    double bytes = 0.0;
    for (int level = 0; level < levels; level++)
    {
        const double side = static_cast<double>(size >> level);
        bytes += side * side * 4.0;
    }
    return bytes;
}

// The atlas's layers at most: vr_permdecal_atlas_max MB, no more than the map's pages fill (one at least).
[[nodiscard]] int layersMax()
{
    if (atlas.perLayer == 0)
    {
        return 1;
    }
    const double    mb       = za::max(1.0, static_cast<double>(vr_permdecal_atlas_max.value));
    const za::SizeT need     = (map.table.size() + atlas.perLayer - 1) / atlas.perLayer;
    const int       byMemory = static_cast<int>(mb * 1024.0 * 1024.0 / layerBytes(atlas.size));
    return za::clamp(za::min(byMemory, static_cast<int>(za::min(need, za::SizeT{256}))), 1, 256);
}

// Slot `s` out of the order the slots in use were baked in.
void unlink(za::U32 s)
{
    Slot& x                                                         = atlas.slots[s];
    (x.older != noSlot ? atlas.slots[x.older].newer : atlas.oldest) = x.newer;
    (x.newer != noSlot ? atlas.slots[x.newer].older : atlas.newest) = x.older;
    x.older = x.newer = noSlot;
}

// ... into it, the newest.
void linkNewest(za::U32 s)
{
    Slot& x                                                                   = atlas.slots[s];
    x.older                                                                   = atlas.newest;
    x.newer                                                                   = noSlot;
    (atlas.newest != noSlot ? atlas.slots[atlas.newest].newer : atlas.oldest) = s;
    atlas.newest                                                              = s;
}

// Page `page` got a slot, or lost it: its face marked while any of its pages has one (the pieces' pages: no face's).
void pageHeld(za::U32 page, bool on)
{
    za::SizeT lo = 0, hi = map.laid.size(); // (the last face starting at or before the page)
    while (lo < hi)
    {
        const za::SizeT mid                                = (lo + hi) / 2;
        (map.faces[map.laid[mid]].table <= page ? lo : hi) = map.faces[map.laid[mid]].table <= page ? mid + 1 : mid;
    }
    if (lo == 0)
    {
        return;
    }
    const za::U32 face = map.laid[lo - 1];
    const Layout& l    = map.faces[face];
    if (page - l.table >= static_cast<za::U32>(l.across) * l.down)
    {
        return;
    }
    map.held[face] += on ? 1u : ~0u;
    const za::U32 bit     = 1u << (face & 31u);
    map.marked[face >> 5] = map.held[face] != 0 ? map.marked[face >> 5] | bit : map.marked[face >> 5] & ~bit;
}

void tableChanged(za::U32 page)
{
    if (!pending.tableAll)
    {
        pending.table.pushBack(page);
    }
}

// The atlas's slots, `layers` layers of them, all free, and the page table empty (all of it to upload).
void freeAllSlots(int layers)
{
    atlas.layers = layers;
    atlas.slots.assign(atlas.perLayer * static_cast<za::SizeT>(layers), Slot{});
    atlas.free.clear();
    atlas.freed.clear();
    for (za::SizeT i = atlas.slots.size(); i-- > 0;)
    {
        atlas.free.pushBack(static_cast<za::U32>(i));
    }
    atlas.oldest = atlas.newest = noSlot;
    for (za::U32& e : map.table)
    {
        e = 0;
    }
    map.held.assign(map.faces.size(), 0u);
    map.marked.assign((map.faces.size() + 31) / 32, 0u);
    pending.quads.clear();
    pending.bloodQuads.clear();
    pending.clears.clear();
    pending.quadCount = 0;
    pending.table.clear();
    pending.tableAll = true;
}

// Full: a few layers more (half as many again: few copies of the texture), if vr_permdecal_atlas_max has room.
[[nodiscard]] bool grow()
{
    const int max = layersMax();
    if (atlas.layers >= max)
    {
        return false;
    }
    const int       more  = za::min(max - atlas.layers, za::max(1, atlas.layers / 2));
    const za::SizeT first = atlas.slots.size();
    atlas.slots.resize(first + atlas.perLayer * static_cast<za::SizeT>(more), Slot{});
    for (za::SizeT i = atlas.slots.size(); i-- > first;)
    {
        atlas.free.pushBack(static_cast<za::U32>(i));
    }
    atlas.layers += more;
    counts.grown++;
    return true;
}

void bakeStamp(const Stamp& s);

// The atlas's slots made (or made again at another size: empty, what was baked baked again; the texture at the next
// flush).
[[nodiscard]] bool ensureAtlas()
{
    const int size = atlasSizeWanted();
    if (atlas.layers > 0 && atlas.size == size)
    {
        return true;
    }
    atlas.size     = size;
    atlas.perRow   = size / slotTexels;
    atlas.perLayer = static_cast<za::SizeT>(atlas.perRow) * static_cast<za::SizeT>(atlas.perRow);
    freeAllSlots(1);
    if (laidOut())
    {
        for (const Stamp& s : stamps)
        {
            bakeStamp(s);
        }
    }
    return true;
}

// Slot `slot`'s corners in its layer's clip space; its layer.
int corners(za::U32 slot, float& x0, float& x1, float& y0, float& y1)
{
    const za::SizeT local = slot % atlas.perLayer;
    const int       ox    = static_cast<int>(local % static_cast<za::SizeT>(atlas.perRow)) * slotTexels;
    const int       oy    = static_cast<int>(local / static_cast<za::SizeT>(atlas.perRow)) * slotTexels;
    const float     scale = 2.f / static_cast<float>(atlas.size);
    x0                    = static_cast<float>(ox) * scale - 1.f;
    x1                    = static_cast<float>(ox + slotTexels) * scale - 1.f;
    y0                    = static_cast<float>(oy) * scale - 1.f;
    y1                    = static_cast<float>(oy + slotTexels) * scale - 1.f;
    return static_cast<int>(slot / atlas.perLayer);
}

[[nodiscard]] za::Vector<BakeVertex>& layerList(za::Vector<za::Vector<BakeVertex>>& lists, int layer)
{
    if (lists.size() <= static_cast<za::SizeT>(layer))
    {
        lists.resize(static_cast<za::SizeT>(layer) + 1);
    }
    return lists[static_cast<za::SizeT>(layer)];
}

// The slot of page `page` (a table index), taken if it has none (emptied first: queued): a free one, the atlas grown
// if it has none, else the page baked least recently gives its slot up; -1 if the atlas is full of pages baked since
// the last flush.
[[nodiscard]] int takeSlot(za::U32 page)
{
    if (const za::U32 e = map.table[page]; e != 0)
    {
        if (atlas.slots[e - 1].used != atlas.serial)
        {
            atlas.slots[e - 1].used = atlas.serial;
            unlink(e - 1);
            linkNewest(e - 1);
        }
        return static_cast<int>(e - 1);
    }
    if (atlas.free.empty())
    {
        (void)grow();
    }
    za::U32 slot = 0;
    if (!atlas.free.empty())
    {
        slot = atlas.free.back();
        atlas.free.popBack();
    }
    else
    {
        slot = atlas.oldest;
        if (slot == noSlot || atlas.slots[slot].used == atlas.serial)
        {
            return -1;
        }
        unlink(slot);
        map.table[atlas.slots[slot].page - 1] = 0;
        tableChanged(atlas.slots[slot].page - 1);
        pageHeld(atlas.slots[slot].page - 1, false);
        counts.evicted++;
    }
    atlas.slots[slot].page = page + 1;
    atlas.slots[slot].used = atlas.serial;
    linkNewest(slot);
    map.table[page] = slot + 1;
    tableChanged(page);
    pageHeld(page, true);
    float                   x0, x1, y0, y1;
    za::Vector<BakeVertex>& v = layerList(pending.clears, corners(slot, x0, x1, y0, y1));
    const glm::vec4         cell{-1.f, 0.f, 0.f, 0.f};
    v.pushBack({{x0, y0, 0.5f, 0.5f}, cell});
    v.pushBack({{x1, y0, 0.5f, 0.5f}, cell});
    v.pushBack({{x1, y1, 0.5f, 0.5f}, cell});
    v.pushBack({{x0, y0, 0.5f, 0.5f}, cell});
    v.pushBack({{x1, y1, 0.5f, 0.5f}, cell});
    v.pushBack({{x0, y1, 0.5f, 0.5f}, cell});
    counts.pages++;
    return static_cast<int>(slot);
}

// The quad that bakes mark `s` (frame `f`) into page (px, py) of face `l`, in slot `slot`.
void quad(int slot, int px, int py, const Layout& l, const Stamp& s, const Frame& f)
{
    const float density = map.density;
    float       x0, x1, y0, y1;
    const bool  blood           = isBloodCell(s.cell);
    auto&       dst             = blood ? pending.bloodQuads : pending.quads;
    bloodBaked                  = bloodBaked || blood;
    za::Vector<BakeVertex>& out = layerList(dst, corners(static_cast<za::U32>(slot), x0, x1, y0, y1));
    pending.quadCount++;
    // The slot's corners on the face: its page's texels, a texel of the neighbours' before.
    const float g0x = static_cast<float>(px * pageTexels - 1), g0y = static_cast<float>(py * pageTexels - 1);
    const auto  st = [&](float gx, float gy)
    {
        const glm::vec3 p = l.origin + l.t * (gx * density) + l.b * (gy * density);
        const glm::vec3 r = p - s.centre;
        return glm::vec2{glm::dot(r, f.U) / f.hu * 0.5f + 0.5f, glm::dot(r, f.V) / f.hv * 0.5f + 0.5f};
    };
    const glm::vec2 s00 = st(g0x, g0y), s10 = st(g0x + slotTexels, g0y);
    const glm::vec2 s11 = st(g0x + slotTexels, g0y + slotTexels), s01 = st(g0x, g0y + slotTexels);
    const glm::vec4 cell{static_cast<float>(s.cell), s.dark, 0.f, 0.f};
    out.pushBack({{x0, y0, s00}, cell});
    out.pushBack({{x1, y0, s10}, cell});
    out.pushBack({{x1, y1, s11}, cell});
    out.pushBack({{x0, y0, s00}, cell});
    out.pushBack({{x1, y1, s11}, cell});
    out.pushBack({{x0, y1, s01}, cell});
}

// Mark `s` (frame `f`, in model `m`'s space) baked on face `index` if it lies on it (facing about its way, its middle
// near the face's plane, its rectangle over the face: as vr_decals.cpp's clipToWorld lays the live marks). True if it
// lies on it, even with its pages' slots all dropped (the atlas full: the stamp still kept, for the saves). `dry`: only
// whether it lies on it, nothing baked.
bool bakePolygon(const Layout& l, const Stamp& s, const Frame& f, bool dry);
bool bakeFace(const qmodel_t* m, int index, const Stamp& s, const Frame& f, bool dry)
{
    if (index < 0 || index >= static_cast<int>(map.faces.size()))
    {
        return false;
    }
    const Layout& l = map.faces[static_cast<za::SizeT>(index)];
    if (l.across == 0)
    {
        return false;
    }
    const msurface_t& surf = m->surfaces[index];
    if (surf.maxs[0] < f.lo.x || surf.mins[0] > f.hi.x || surf.maxs[1] < f.lo.y || surf.mins[1] > f.hi.y ||
        surf.maxs[2] < f.lo.z || surf.mins[2] > f.hi.z)
    {
        return false;
    }
    const float     flip = (surf.flags & SURF_PLANEBACK) ? -1.f : 1.f;
    const glm::vec3 sn   = geom::vec(surf.plane->normal) * flip;
    const float     off  = glm::dot(s.centre, sn) - surf.plane->dist * flip;
    if (glm::dot(sn, s.normal) < 0.5f || za::fabs(off) > s.depth)
    {
        return false;
    }
    za::Vector<glm::vec3>& poly = permdecalsScratch.poly;
    poly.clear();
    for (int e = 0; e < surf.numedges; e++)
    {
        const int          se = m->surfedges[surf.firstedge + e];
        const unsigned int vi = se >= 0 ? m->edges[se].v[0] : m->edges[-se].v[1];
        const float*       p  = m->vertexes[vi].position;
        poly.pushBack({p[0], p[1], p[2]});
    }
    return bakePolygon(l, s, f, dry);
}

// ... on a carved piece's face with pages of its own.
bool bakePiece(const PieceFace& p, const Stamp& s, const Frame& f)
{
    if (glm::any(glm::lessThan(p.hi, f.lo)) || glm::any(glm::greaterThan(p.lo, f.hi)) ||
        glm::dot(p.normal, s.normal) < 0.5f || za::fabs(glm::dot(s.centre - p.middle, p.normal)) > s.depth)
    {
        return false;
    }
    permdecalsScratch.poly.clear();
    permdecalsScratch.poly.emplaceBackRange(p.poly.data(), p.poly.size());
    return bakePolygon(p.l, s, f, false);
}

// The scratch polygon (the face laid out as `l`) cut to mark `s` and baked into the pages it reaches.
bool bakePolygon(const Layout& l, const Stamp& s, const Frame& f, bool dry)
{
    za::Vector<glm::vec3>& poly    = permdecalsScratch.poly;
    za::Vector<glm::vec3>& clipped = permdecalsScratch.clipped;
    for (int k = 0; k < 4 && poly.size() >= 3; k++)
    {
        clipPolygon(poly, f.sideNormal[k], f.sideDist[k], clipped);
        poly.swap(clipped);
    }
    if (poly.size() < 3)
    {
        return false;
    }
    if (dry)
    {
        return true;
    }
    // The pages its part on the face reaches (and a texel round: their neighbours' texels in a slot's rim).
    glm::vec2 lo{1e30f}, hi{-1e30f};
    for (const glm::vec3& p : poly)
    {
        const glm::vec2 g{(glm::dot(p, l.t) - l.t0) / map.density, (glm::dot(p, l.b) - l.b0) / map.density};
        lo = glm::min(lo, g);
        hi = glm::max(hi, g);
    }
    const auto page = [](float g, int count)
    { return za::clamp(static_cast<int>(za::floor(g / static_cast<float>(pageTexels))), 0, count - 1); };
    const int px0 = page(lo.x - 1.f, l.across), px1 = page(hi.x + 1.f, l.across);
    const int py0 = page(lo.y - 1.f, l.down), py1 = page(hi.y + 1.f, l.down);
    bool      baked = false;
    for (int py = py0; py <= py1; py++)
    {
        for (int px = px0; px <= px1; px++)
        {
            const int slot = takeSlot(l.table + static_cast<za::U32>(py * l.across + px));
            if (slot < 0)
            {
                counts.dropped++;
                continue;
            }
            quad(slot, px, py, l, s, f);
            baked = true;
        }
    }
    counts.faces += baked;
    return true;
}

// Stamp `s` baked on its model's faces (the world's: those its box reaches down the BSP tree; a brush model's: all of
// its own); how many it lies on (`dry`: only those counted, nothing baked).
int bakeOn(const Stamp& s, bool dry = false)
{
    Frame f;
    if (!laidOut() || !frameOf(s, f) || !ensureAtlas())
    {
        return 0;
    }
    const qmodel_t* world = map.model;
    int             faces = 0;
    if (s.model == 0)
    {
        const mnode_t* stack[256];
        int            top     = 0;
        stack[top++]           = world->nodes + world->hulls[0].firstclipnode;
        const glm::vec3 extent = (f.hi - f.lo) * 0.5f;
        const glm::vec3 centre = (f.hi + f.lo) * 0.5f;
        while (top > 0)
        {
            const mnode_t* node = stack[--top];
            if (node->contents < 0)
            {
                continue; // a leaf
            }
            const mplane_t* plane = node->plane;
            const glm::vec3 pn{plane->normal[0], plane->normal[1], plane->normal[2]};
            const float     side  = glm::dot(centre, pn) - plane->dist;
            const float     reach = glm::dot(extent, glm::abs(pn));
            if (side > reach)
            {
                stack[top++] = node->children[0];
                continue;
            }
            if (side < -reach)
            {
                stack[top++] = node->children[1];
                continue;
            }
            if (top + 2 <= 256)
            {
                stack[top++] = node->children[0];
                stack[top++] = node->children[1];
            }
            for (unsigned int i = 0; i < node->numsurfaces; i++)
            {
                faces += bakeFace(world, static_cast<int>(node->firstsurface + i), s, f, dry);
            }
        }
        if (!dry)
        {
            map.pieceGrid.forNear(f.lo, f.hi, [](za::U32 i) { return map.pieces[i].lo; }, [&](za::U32 i) {
                faces += bakePiece(map.pieces[i], s, f);
            });
        }
        return faces;
    }
    if (s.model < 0 || s.model >= static_cast<int>(map.submodels.size()) || !map.submodels[static_cast<za::SizeT>(s.model)])
    {
        return 0;
    }
    const qmodel_t* sub = map.submodels[static_cast<za::SizeT>(s.model)];
    for (int i = 0; i < sub->nummodelsurfaces; i++)
    {
        faces += bakeFace(world, sub->firstmodelsurface + i, s, f, dry);
    }
    return faces;
}

void bakeStamp(const Stamp& s)
{
    (void)bakeOn(s);
}

[[nodiscard]] glm::vec3 reachOf(const Stamp& s)
{
    return glm::abs(s.u) + glm::abs(s.v) + glm::abs(s.normal) * s.depth;
}

void gridStamp(za::SizeT i)
{
    if (const Stamp& s = stamps[i]; s.model == 0)
    {
        map.stampGrid.add(static_cast<za::U32>(i), s.centre - reachOf(s), s.centre + reachOf(s));
    }
}

void keep(const Stamp& s)
{
    if (stamps.size() >= stampsMax)
    {
        stamps.erase(stamps.begin(), stamps.begin() + stampsMax / 8);
        map.stampGrid.clear();
        for (za::SizeT i = 0; i < stamps.size(); i++)
        {
            gridStamp(i);
        }
    }
    stamps.pushBack(s);
    gridStamp(stamps.size() - 1);
    counts.stamps++;
}

// ---- Saves -------------------------------------------------------------------------------------------------------
//
// The stamps go into the saved game as comment lines (COM_Parse skips them): "// qvrdecals 1 map <model> n <count>",
// then "// qvrd <base64>" lines of 35-byte records (the middle in 1/8 units, the half extents in 1/64, the normal in
// 1/32767, the depth in 1/4 units, the darkness, the cell, the model), baked again once the saved game's map has loaded.

constexpr int       recordBytes = 35;
constexpr za::SizeT lineChars   = 4000; // base64 characters a line (a multiple of 4)

// What the saves read and write (the main thread's): the lines of the last save (valid until the next: the save's
// thread writes them), the records of the save being loaded, and the map loads seen (a record set waits for the next).
struct SaveState
{
    za::String         lines;
    za::Vector<za::U8> pending;
    char               pendingMap[MAX_QPATH] = {};
    int                pendingAfterLoad      = -1; // the map load it waits for (-1: none)
    int                mapLoads              = 0;
    za::Vector<Stamp>  live; // the live ring's marks for the save being written
};
SaveState saves;

constexpr const char* base64Chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

[[nodiscard]] int base64Value(char c)
{
    return c >= 'A' && c <= 'Z'   ? c - 'A'
           : c >= 'a' && c <= 'z' ? c - 'a' + 26
           : c >= '0' && c <= '9' ? c - '0' + 52
           : c == '+'             ? 62
           : c == '/'             ? 63
                                  : -1;
}

void putInt(za::U8*& p, long long v, int bytes)
{
    for (int i = 0; i < bytes; i++)
    {
        *p++ = static_cast<za::U8>((static_cast<unsigned long long>(v) >> (8 * i)) & 0xFF);
    }
}

[[nodiscard]] long long getInt(const za::U8*& p, int bytes)
{
    unsigned long long v = 0;
    for (int i = 0; i < bytes; i++)
    {
        v |= static_cast<unsigned long long>(*p++) << (8 * i);
    }
    const unsigned long long sign = 1ull << (8 * bytes - 1);
    return static_cast<long long>((v ^ sign) - sign); // (sign-extended)
}

[[nodiscard]] long long quantise(float v, float scale, long long lo, long long hi)
{
    return za::clamp(static_cast<long long>(za::floor(v * scale + 0.5f)), lo, hi);
}

void encode(const Stamp& s, za::U8* p)
{
    for (int k = 0; k < 3; k++)
    {
        putInt(p, quantise(s.centre[k], 8.f, -2147483647ll, 2147483647ll), 4);
    }
    for (int k = 0; k < 3; k++)
    {
        putInt(p, quantise(s.u[k], 64.f, -32767, 32767), 2);
    }
    for (int k = 0; k < 3; k++)
    {
        putInt(p, quantise(s.v[k], 64.f, -32767, 32767), 2);
    }
    for (int k = 0; k < 3; k++)
    {
        putInt(p, quantise(s.normal[k], 32767.f, -32767, 32767), 2);
    }
    putInt(p, quantise(s.depth, 4.f, 0, 127), 1);
    putInt(p, quantise(s.dark, 127.f, 0, 127), 1);
    putInt(p, za::clamp(s.cell, 0, 127), 1);
    putInt(p, za::clamp(s.model, 0, 32767), 2);
}

[[nodiscard]] Stamp decode(const za::U8* p)
{
    Stamp s{};
    for (int k = 0; k < 3; k++)
    {
        s.centre[k] = static_cast<float>(getInt(p, 4)) / 8.f;
    }
    for (int k = 0; k < 3; k++)
    {
        s.u[k] = static_cast<float>(getInt(p, 2)) / 64.f;
    }
    for (int k = 0; k < 3; k++)
    {
        s.v[k] = static_cast<float>(getInt(p, 2)) / 64.f;
    }
    for (int k = 0; k < 3; k++)
    {
        s.normal[k] = static_cast<float>(getInt(p, 2)) / 32767.f;
    }
    s.depth = static_cast<float>(getInt(p, 1)) / 4.f;
    s.dark  = static_cast<float>(getInt(p, 1)) / 127.f;
    s.cell  = static_cast<int>(getInt(p, 1));
    s.model = static_cast<int>(getInt(p, 2));
    return s;
}

// The flushes' program: a slot's quad, the mark's texel read as the live marks read it, its factor halved (the blend
// doubles it: GL_DST_COLOR, GL_SRC_COLOR multiplies the slot by it, in 0..2).
constexpr const char* bakeVertexSource = R"(#version 430
layout(location=0) in vec4 in_posst;
layout(location=1) in vec4 in_cell;
layout(location=0) out vec2 out_st;
layout(location=1) flat out vec2 out_cell;
void main()
{
	gl_Position = vec4(in_posst.xy, 0.0, 1.0);
	out_st = in_posst.zw;
	out_cell = in_cell.xy;
}
)";

constexpr const char* bakeFragmentSource = R"(#version 430
layout(binding=0) uniform sampler2D DecalAtlas;
layout(location=0) in vec2 in_st;
layout(location=1) flat in vec2 in_cell;
layout(location=0) out vec4 out_color;
void main()
{
	if (in_cell.x < -0.5) // (a slot emptied: drawn without blending)
	{
		out_color = vec4(vec3(512.0 / 1023.0), 1.0);
		return;
	}
	if (any(lessThan(in_st, vec2(0.0))) || any(greaterThan(in_st, vec2(1.0))))
		discard;
	const vec2 inset = vec2(0.5 / 2048.0, 0.5 / 1280.0);
	const vec2 cellsize = vec2(1.0 / 8.0, 1.0 / 5.0);
	int cell = int(in_cell.x + 0.5);
	vec2 at = vec2(float(cell % 8), float(cell / 8)) * cellsize + inset + in_st * (cellsize - 2.0 * inset);
	vec4 t = texture(DecalAtlas, at);
	if (t.a < 1.0 / 255.0)
		discard; // (nothing of the mark's here: the blood's min would take a scuff's lighter dust under it to no change)
	out_color = vec4((t.rgb * in_cell.y + (1.0 - t.a)) * 0.5, 0.5);
}
)";

} // namespace

bool on()
{
    return vr_decals.value != 0.f && cl.worldmodel && laidOut();
}


int pendingPages()
{
    return static_cast<int>(pending.quadCount);
}

int bakeWorld(const Stamp& s)
{
    if (!on())
    {
        return 0;
    }
    Stamp w         = s;
    w.model         = 0;
    const int faces = bakeOn(w);
    if (faces > 0)
    {
        keep(w);
    }
    return faces;
}

int bakeEntities(const Stamp& s, double due)
{
    if (!on())
    {
        return 0;
    }
    const bool later = due > cl.time; // (shown later: kept waiting, in the model's space as it is now)
    int        faces = 0;
    for (const int i : entlists::here(ENTLIST_BRUSH))
    {
        entity_t*       e = &cl_entities[i];
        const qmodel_t* m = e->model;
        if (!Mod_IsBspSubmodel(m))
        {
            continue;
        }
        const int number = m->brush_id;
        if (number <= 0 || number >= static_cast<int>(map.submodels.size()) ||
            map.submodels[static_cast<za::SizeT>(number)] != m)
        {
            continue;
        }
        // Far from it (its box's middle where drawn, roughly: its origin's offset), not looked at further.
        const glm::vec3 middle = geom::vec(e->origin) + (geom::vec(m->mins) + geom::vec(m->maxs)) * 0.5f;
        const float     half   = glm::length(geom::vec(m->maxs) - geom::vec(m->mins)) * 0.5f;
        if (glm::distance(middle, s.centre) >
            half * za::max(1.f, e->scale > 0 ? static_cast<float>(e->scale) / 16.f : 1.f) + glm::length(s.u) +
                glm::length(s.v) + s.depth + 64.f)
        {
            continue;
        }
        float mat[16];
        VR_BModelMatrix(e, mat);
        const glm::mat4 toWorld = glm::make_mat4(mat);
        const glm::mat4 toModel = glm::inverse(toWorld);
        const glm::mat3 turn{toModel};
        Stamp           ms = s;
        ms.centre          = glm::vec3{toModel * glm::vec4{s.centre, 1.f}};
        ms.u               = turn * s.u;
        ms.v               = turn * s.v;
        ms.normal          = glm::normalize(turn * s.normal);
        ms.model           = number;
        // Its box near the model's?
        const float reach = glm::length(ms.u) + glm::length(ms.v) + ms.depth;
        if (ms.centre.x + reach < m->mins[0] || ms.centre.x - reach > m->maxs[0] || ms.centre.y + reach < m->mins[1] ||
            ms.centre.y - reach > m->maxs[1] || ms.centre.z + reach < m->mins[2] || ms.centre.z - reach > m->maxs[2])
        {
            continue;
        }
        const int n = bakeOn(ms, later);
        if (n > 0)
        {
            if (later)
            {
                waiting.pushBack({ms, due});
            }
            else
            {
                keep(ms);
            }
            faces += n;
        }
    }
    return faces;
}

int bakeDue()
{
    if (waiting.empty() || !on())
    {
        return 0;
    }
    int       baked = 0;
    za::SizeT left  = 0;
    for (za::SizeT i = 0; i < waiting.size(); i++)
    {
        // (due over a minute ahead: the clock went back, a load or a new map's: baked now)
        if (const Waiting& w = waiting[i]; w.due > cl.time && w.due < cl.time + 60.0)
        {
            waiting[left++] = w;
            continue;
        }
        if (bakeOn(waiting[i].stamp) > 0)
        {
            keep(waiting[i].stamp);
            baked++;
        }
    }
    waiting.resize(left);
    return baked;
}

void waitingStamps(za::Vector<Stamp>& out)
{
    for (const Waiting& w : waiting)
    {
        out.pushBack(w.stamp);
    }
}

namespace
{

// The texture made for the atlas's slots (made larger: the layers baked so far copied over; made at another size:
// empty, every slot in use emptied by this flush since they were all taken again).
void syncTexture()
{
    if (atlas.texture && atlas.textureSize == atlas.size && atlas.textureLayers == atlas.layers)
    {
        return;
    }
    QVR_GPU_PROFILE("permdecal atlas grown");
    GLuint texture = 0;
    glGenTextures(1, &texture);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D_ARRAY, texture);
    GL_TexStorage3DFunc(GL_TEXTURE_2D_ARRAY, levels, GL_RGB10_A2, atlas.size, atlas.size, atlas.layers);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_LEVEL, levels - 1);
    GL_ObjectLabelFunc(GL_TEXTURE, texture, -1, "vr permanent decals");
    if (!atlas.fbo)
    {
        GL_GenFramebuffersFunc(1, &atlas.fbo);
        GL_GenFramebuffersFunc(1, &atlas.readFbo);
        GL_LabelNewFramebuffer(atlas.readFbo, "vr permanent decals read");
    }
    if (atlas.texture && atlas.textureSize == atlas.size)
    {
        // (No glGet to restore what was bound, and 0 bound after: flush's.)
        glDisable(GL_SCISSOR_TEST);
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, atlas.readFbo);
        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, atlas.fbo);
        const int copy = za::min(atlas.textureLayers, atlas.layers);
        for (int level = 0; level < levels; level++)
        {
            const int side = atlas.size >> level;
            for (int layer = 0; layer < copy; layer++)
            {
                GL_FramebufferTextureLayerFunc(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, atlas.texture, level, layer);
                GL_FramebufferTextureLayerFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, texture, level, layer);
                GL_BlitFramebufferFunc(0, 0, side, side, 0, 0, side, side, GL_COLOR_BUFFER_BIT, GL_NEAREST);
            }
        }
        GL_FramebufferTextureLayerFunc(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, 0, 0, 0);
        GL_FramebufferTextureLayerFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, 0, 0, 0);
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, 0);
        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, 0);
    }
    if (atlas.texture)
    {
        GL_DeleteNativeTexture(atlas.texture);
    }
    atlas.texture       = texture;
    atlas.textureSize   = atlas.size;
    atlas.textureLayers = atlas.layers;
}

// decalring: the frame's changes (one range: its lowest to its highest entry) added to every ring buffer's, the next
// buffer brought up to date and made the one bound.
void uploadTableRing()
{
    TableRing&      r     = tableRing;
    const za::U32   count = static_cast<za::U32>(map.table.size());
    const za::SizeT bytes = map.table.size() * sizeof(za::U32);
    if (r.drawn != 1)
    {
        for (bool& a : r.all)
        {
            a = true; // (the ring not written while vr_permdecal_table_ring was 0)
        }
    }
    bool changed = pending.tableAll || r.drawn != 1 || r.buffers[r.current].size != bytes;
    if (pending.tableAll)
    {
        for (bool& a : r.all)
        {
            a = true;
        }
    }
    else if (!pending.table.empty())
    {
        za::U32 lo = pending.table[0], hi = pending.table[0];
        for (const za::U32 e : pending.table)
        {
            lo = za::min(lo, e);
            hi = za::max(hi, e);
        }
        hi++;
        for (int k = 0; k < tableRingSize; k++)
        {
            const bool had = r.hi[k] > r.lo[k];
            r.lo[k]        = had ? za::min(r.lo[k], lo) : lo;
            r.hi[k]        = had ? za::max(r.hi[k], hi) : hi;
        }
        changed = true;
    }
    if (!changed)
    {
        return;
    }
    QVR_GPU_PROFILE("permdecal table");
    r.current                  = (r.current + 1) % tableRingSize;
    const int           k      = r.current;
    gfx::StorageBuffer& b      = r.buffers[k];
    const za::U32       hi     = za::min(r.hi[k], count);
    const za::U32       lo     = za::min(r.lo[k], hi);
    const bool          wholly = r.all[k] || b.size != bytes || (hi - lo) * 2 > count;
    if (wholly)
    {
        gfx::upload(b, map.table.data(), bytes); // (orphaned: nothing waits)
        counts.tableBytes += static_cast<long long>(bytes);
    }
    else if (hi > lo)
    {
        const za::SizeT n = hi - lo;
        gfx::update(b, map.table.data() + lo, lo * sizeof(za::U32), n * sizeof(za::U32));
        counts.tableBytes += static_cast<long long>(n * sizeof(za::U32));
    }
    r.all[k] = false;
    r.lo[k] = r.hi[k] = 0;
    r.drawn           = 1;
}

// The page table's changed entries uploaded (runs of them; all of it if most changed or it was made again).
void uploadTable()
{
    if (vr_permdecal_table_ring.value != 0.f)
    {
        uploadTableRing();
        pending.table.clear();
        pending.tableAll = false;
        return;
    }
    const za::SizeT bytes = map.table.size() * sizeof(za::U32);
    if (tableRing.drawn != 0)
    {
        pending.tableAll = true; // (tableBuffer not written while the ring was on)
    }
    tableRing.drawn = 0;
    if (pending.tableAll || tableBuffer.size != bytes || pending.table.size() * 8 > map.table.size())
    {
        QVR_GPU_PROFILE("permdecal table");
        gfx::upload(tableBuffer, map.table.data(), bytes);
        counts.tableBytes += static_cast<long long>(bytes);
    }
    else if (!pending.table.empty())
    {
        QVR_GPU_PROFILE("permdecal table");
        za::quickSort(pending.table.begin(), pending.table.end());
        constexpr za::U32 gap = 64; // entries between two changed that are sent along rather than split in two
        za::SizeT         i   = 0;
        while (i < pending.table.size())
        {
            const za::U32 first = pending.table[i];
            za::U32       last  = first;
            while (++i < pending.table.size() && pending.table[i] <= last + gap)
            {
                last = pending.table[i];
            }
            const za::SizeT n = static_cast<za::SizeT>(last - first) + 1;
            gfx::update(tableBuffer, map.table.data() + first, first * sizeof(za::U32), n * sizeof(za::U32));
            counts.tableBytes += static_cast<long long>(n * sizeof(za::U32));
        }
    }
    pending.table.clear();
    pending.tableAll = false;
}

void drawList(const za::Vector<BakeVertex>& v)
{
    constexpr za::SizeT chunk = 6 * 8192; // vertices an upload
    for (za::SizeT first = 0; first < v.size(); first += chunk)
    {
        const za::SizeT n = za::min(chunk, v.size() - first);
        GLuint          buf;
        GLbyte*         ofs;
        GL_Upload(GL_ARRAY_BUFFER, v.data() + first, n * sizeof(BakeVertex), &buf, &ofs);
        GL_BindBuffer(GL_ARRAY_BUFFER, buf);
        GL_VertexAttribPointerFunc(0, 4, GL_FLOAT, GL_FALSE, sizeof(BakeVertex), ofs);
        GL_VertexAttribPointerFunc(1, 4, GL_FLOAT, GL_FALSE, sizeof(BakeVertex), ofs + sizeof(glm::vec4));
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(n));
    }
}

// The pixels of a level `side` texels square that layer k's pending clears and quads cover (their clip-space corners'
// rectangle, a pixel more round it), as glScissor takes them: x, y, width, height.
glm::ivec4 scissorOf(za::SizeT k, int side)
{
    glm::vec2  lo{1.f}, hi{-1.f};
    const auto add = [&](const za::Vector<za::Vector<BakeVertex>>& lists)
    {
        if (k >= lists.size())
        {
            return;
        }
        for (const BakeVertex& v : lists[k])
        {
            lo = glm::min(lo, glm::vec2{v.posSt});
            hi = glm::max(hi, glm::vec2{v.posSt});
        }
    };
    add(pending.clears);
    add(pending.quads);
    add(pending.bloodQuads);
    if (hi.x < lo.x || hi.y < lo.y)
    {
        return {0, 0, side, side};
    }
    const float s  = static_cast<float>(side);
    const int   x0 = za::clamp(static_cast<int>(za::floor((lo.x * 0.5f + 0.5f) * s)) - 1, 0, side);
    const int   y0 = za::clamp(static_cast<int>(za::floor((lo.y * 0.5f + 0.5f) * s)) - 1, 0, side);
    const int   x1 = za::clamp(static_cast<int>(za::ceil((hi.x * 0.5f + 0.5f) * s)) + 1, 0, side);
    const int   y1 = za::clamp(static_cast<int>(za::ceil((hi.y * 0.5f + 0.5f) * s)) + 1, 0, side);
    return {x0, y0, za::max(0, x1 - x0), za::max(0, y1 - y0)};
}

// The texture made now, its first layer emptied and the bake program drawn with once (the memory taken and the program
// readied by the driver now: the map's load, not the first mark's frame).
void prepareTexture()
{
    syncTexture();
    if (!atlas.texture)
    {
        return;
    }
    GLint framebuffer = 0, viewport[4];
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &framebuffer);
    glGetIntegerv(GL_VIEWPORT, viewport);
    const GLboolean scissorOn = glIsEnabled(GL_SCISSOR_TEST);
    glDisable(GL_SCISSOR_TEST);
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, atlas.fbo);
    const GLfloat empty[4] = {512.f / 1023.f, 512.f / 1023.f, 512.f / 1023.f, 1.f};
    for (int level = 0; level < levels; level++)
    {
        GL_FramebufferTextureLayerFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, atlas.texture, level, 0);
        GL_ClearBufferfvFunc(GL_COLOR, 0, empty);
    }
    if (atlas.program)
    {
        float x0, x1, y0, y1;
        (void)corners(0, x0, x1, y0, y1);
        const glm::vec4              cell{-1.f, 0.f, 0.f, 0.f};
        const za::Vector<BakeVertex> quad{{{x0, y0, 0.5f, 0.5f}, cell},
                                          {{x1, y0, 0.5f, 0.5f}, cell},
                                          {{x1, y1, 0.5f, 0.5f}, cell},
                                          {{x0, y0, 0.5f, 0.5f}, cell},
                                          {{x1, y1, 0.5f, 0.5f}, cell},
                                          {{x0, y1, 0.5f, 0.5f}, cell}};
        glViewport(0, 0, atlas.size, atlas.size);
        GL_UseProgram(atlas.program);
        GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(2));
        GL_FramebufferTextureLayerFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, atlas.texture, 0, 0);
        drawList(quad);
    }
    GL_FramebufferTextureLayerFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, 0, 0, 0);
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, static_cast<GLuint>(framebuffer));
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    if (scissorOn)
    {
        glEnable(GL_SCISSOR_TEST);
    }
}

[[nodiscard]] bool anyIn(const za::Vector<za::Vector<BakeVertex>>& lists)
{
    for (const za::Vector<BakeVertex>& v : lists)
    {
        if (!v.empty())
        {
            return true;
        }
    }
    return false;
}

} // namespace

void flush(unsigned decalAtlas)
{
    if (atlas.layers > 0 && atlas.size != atlasSizeWanted() && laidOut())
    {
        (void)ensureAtlas(); // (vr_permdecal_atlas changed: made again at its size, what was baked baked again)
    }
    const bool draws = anyIn(pending.quads) || anyIn(pending.bloodQuads) || anyIn(pending.clears);
    const bool textureOld = atlas.layers > 0 && (atlas.textureSize != atlas.size || atlas.textureLayers != atlas.layers);
    const auto drawn = [] // (nothing queued any more for the slots given back)
    {
        for (const za::U32 slot : atlas.freed)
        {
            atlas.free.pushBack(slot);
        }
        atlas.freed.clear();
        atlas.serial++;
    };
    if (atlas.layers == 0 || (!draws && !textureOld && pending.table.empty() && !pending.tableAll))
    {
        drawn();
        return;
    }
    QVR_GPU_PROFILE("permanent decals bake");
    const za::I64 started = za::Clock::nowNanoseconds();
    za::SizeT     clears  = 0;
    for (const za::Vector<BakeVertex>& v : pending.clears)
    {
        clears += v.size() / 6;
    }
    counts.flushes++;
    counts.quads += static_cast<long long>(pending.quadCount);
    counts.worstQuads  = za::max(counts.worstQuads, static_cast<long long>(pending.quadCount));
    counts.worstClears = za::max(counts.worstClears, static_cast<long long>(clears));
    if (!atlas.program && !atlas.programFailed)
    {
        atlas.program       = gfx::glProgram(bakeVertexSource, bakeFragmentSource, "vr permanent decals bake");
        atlas.programFailed = !atlas.program;
    }
    syncTexture();
    uploadTable();
    if (atlas.program && draws)
    {
        // (Nothing asked of GL to restore after: a glGet waits for the driver and the GPU, 54 ms measured with the GPU
        // busy. R_SetupView calls this before R_SetupGL binds the scene's framebuffer and viewport, as
        // VR_RenderShadowMaps after it leaves framebuffer 0 bound; no scissor is on in the 3D view.)
        glDisable(GL_SCISSOR_TEST);

        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, atlas.fbo);
        GL_UseProgram(atlas.program);
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, decalAtlas);
        constexpr unsigned state = GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(2);
        for (int level = 0; level < levels; level++)
        {
            const int side = atlas.size >> level;
            glViewport(0, 0, side, side);
            for (int layer = 0; layer < atlas.layers; layer++)
            {
                const za::SizeT k          = static_cast<za::SizeT>(layer);
                const bool      clearsHere = k < pending.clears.size() && !pending.clears[k].empty();
                const bool      quadsHere  = k < pending.quads.size() && !pending.quads[k].empty();
                const bool      bloodHere  = k < pending.bloodQuads.size() && !pending.bloodQuads[k].empty();
                if (!clearsHere && !quadsHere && !bloodHere)
                {
                    continue;
                }
                GL_FramebufferTextureLayerFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, atlas.texture, level, layer);
                // A tiler (the Quest) loads and stores every bin of the layer's level for a few small quads unless the
                // scissor bounds them: their slots' rectangle, a pixel round it (the same picture: nothing is drawn
                // outside it). C4i, QUEST_OPTIMISATIONS.md 6p: the fight's bakes.
                const glm::ivec4 box = scissorOf(k, side);
                glEnable(GL_SCISSOR_TEST);
                glScissor(box.x, box.y, box.z, box.w);
                if (clearsHere)
                {
                    QVR_GPU_PROFILE("permdecal clears");
                    GL_SetState(GLS_BLEND_OPAQUE | state);
                    drawList(pending.clears[k]);
                }
                if (quadsHere)
                {
                    QVR_GPU_PROFILE("permdecal quads");
                    GL_SetState(GLS_BLEND_MULTIPLY | state);
                    glBlendFunc(GL_DST_COLOR, GL_SRC_COLOR);
                    drawList(pending.quads[k]);
                    glBlendFunc(GL_ZERO, GL_SRC_COLOR); // (what GLS_BLEND_MULTIPLY set: the state cache's)
                }
                if (bloodHere)
                {
                    // Liquid union blending (GL_MIN): overlapping blood pools/flows/smears merge seamlessly
                    // into one cohesive liquid mass instead of double-darkening at overlap seams.
                    QVR_GPU_PROFILE("permdecal blood");
                    GL_SetState(GLS_BLEND_MULTIPLY | state);
                    GL_BlendEquationFunc(GL_MIN);
                    drawList(pending.bloodQuads[k]);
                    GL_BlendEquationFunc(GL_FUNC_ADD);
                }
            }
        }
        glDisable(GL_SCISSOR_TEST); // (none in the 3D view)
        GL_FramebufferTextureLayerFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, 0, 0, 0);
        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, 0);
    }
    for (za::Vector<BakeVertex>& v : pending.quads)
    {
        v.clear();
    }
    for (za::Vector<BakeVertex>& v : pending.bloodQuads)
    {
        v.clear();
    }
    for (za::Vector<BakeVertex>& v : pending.clears)
    {
        v.clear();
    }
    pending.quadCount = 0;
    drawn();
    const double ms = static_cast<double>(za::Clock::nowNanoseconds() - started) / 1e6;
    counts.worstMs  = za::max(counts.worstMs, ms);
    counts.slowFlushes += ms > 0.5;
}

void bind()
{
    if (!on() || !atlas.texture || atlas.free.size() == atlas.slots.size())
    {
        return;
    }
    GL_BindNative(GL_TEXTURE0 + 18, GL_TEXTURE_2D_ARRAY, atlas.texture);
    gfx::bindStorage(10, tableRing.drawn == 1 ? tableRing.buffers[tableRing.current] : tableBuffer);
}

void clear()
{
    stamps.clear();
    map.stampGrid.clear();
    waiting.clear();
    counts     = Counts{};
    bloodBaked = false;
    freeAllSlots(atlas.layers > 0 ? 1 : 0); // (a new map: the atlas one layer again, at the next flush)
}

bool anyBlood()
{
    return bloodBaked;
}

int worldSurfaceForFace(const glm::vec3& worldCentre, const glm::vec3& normal)
{
    if (!laidOut() || !map.model || map.faces.empty())
    {
        return -1;
    }
    const qmodel_t* m     = map.model;
    const int       first = m->firstmodelsurface;
    const int       end   = za::min(first + m->nummodelsurfaces, static_cast<int>(map.faces.size()));
    int             best  = -1;
    const auto      faces = [&](const mnode_t& node)
    {
        for (unsigned k = 0; k < node.numsurfaces; k++)
        {
            const int idx = static_cast<int>(node.firstsurface + k);
            if (idx < first || idx >= end || (best >= 0 && idx >= best) ||
                map.faces[static_cast<za::SizeT>(idx)].across == 0)
            {
                continue;
            }
            const msurface_t& surf = m->surfaces[idx];
            if (worldCentre.x < surf.mins[0] - 2.f || worldCentre.x > surf.maxs[0] + 2.f ||
                worldCentre.y < surf.mins[1] - 2.f || worldCentre.y > surf.maxs[1] + 2.f ||
                worldCentre.z < surf.mins[2] - 2.f || worldCentre.z > surf.maxs[2] + 2.f)
            {
                continue;
            }
            const float     flip = (surf.flags & SURF_PLANEBACK) ? -1.f : 1.f;
            const glm::vec3 sn   = geom::vec(surf.plane->normal) * flip;
            if (glm::dot(sn, normal) < 0.98f)
            {
                continue;
            }
            const float dist = glm::dot(worldCentre, sn) - surf.plane->dist * flip;
            if (za::fabs(dist) <= 1.5f)
            {
                best = idx;
            }
        }
    };
    // Down the BSP to the nodes whose planes the point is on (a face lies on its node's plane), not through every face
    // of the map: a carved brush asks for each of its faces. Both sides of a plane it is near.
    const mnode_t* stack[256];
    int            depth = 0;
    if (m->nodes && m->numnodes > 0)
    {
        stack[depth++] = m->nodes + za::max(0, m->hulls[0].firstclipnode);
    }
    while (depth > 0)
    {
        const mnode_t* node = stack[--depth];
        if (!node || node->contents < 0) // (a leaf)
        {
            continue;
        }
        const float d = glm::dot(worldCentre, geom::vec(node->plane->normal)) - node->plane->dist;
        if (za::fabs(d) <= 2.f)
        {
            faces(*node);
        }
        if (d >= -2.f && depth < 256)
        {
            stack[depth++] = node->children[0];
        }
        if (d <= 2.f && depth < 256)
        {
            stack[depth++] = node->children[1];
        }
    }
    return best;
}

namespace
{

// Whether `poly` (on its plane) lies within world surface `worldSurf`.
[[nodiscard]] bool worldSurfaceHolds(int worldSurf, const za::Vector<glm::vec3>& poly)
{
    if (!laidOut() || worldSurf < 0 || worldSurf >= static_cast<int>(map.faces.size()))
    {
        return false;
    }
    const qmodel_t*   m      = map.model;
    const msurface_t& surf   = m->surfaces[worldSurf];
    const glm::vec3   n      = geom::vec(surf.plane->normal);
    const auto        corner = [&](int e)
    {
        const int se = m->surfedges[surf.firstedge + e % surf.numedges];
        return geom::vec(m->vertexes[se >= 0 ? m->edges[se].v[0] : m->edges[-se].v[1]].position);
    };
    glm::vec3 middle{0.f};
    for (int e = 0; e < surf.numedges; e++)
    {
        middle += corner(e) / static_cast<float>(surf.numedges);
    }
    for (int e = 0; e < surf.numedges; e++)
    {
        const glm::vec3 a    = corner(e);
        glm::vec3       side = glm::cross(n, corner(e + 1) - a); // in the plane, across the edge
        const float     len  = glm::length(side);
        if (len < 1e-3f)
        {
            continue;
        }
        side *= (glm::dot(middle - a, side) < 0.f ? -1.f : 1.f) / len; // (inwards)
        for (const glm::vec3& p : poly)
        {
            if (glm::dot(p - a, side) < -0.25f)
            {
                return false;
            }
        }
    }
    return true;
}

[[nodiscard]] glm::vec3 middleOf(const za::Vector<glm::vec3>& poly)
{
    glm::vec3 middle{0.f};
    for (const glm::vec3& p : poly)
    {
        middle += p / static_cast<float>(poly.size());
    }
    return middle;
}

// `count` of the pieces' pages in a row; false: none left so long.
[[nodiscard]] bool takePages(za::U32 count, za::U32& first)
{
    for (za::SizeT i = 0; i < map.pieceFree.size(); i++)
    {
        PageRange& r = map.pieceFree[i];
        if (r.count < count)
        {
            continue;
        }
        first = r.first;
        r.first += count;
        r.count -= count;
        if (r.count == 0)
        {
            map.pieceFree.eraseAt(i);
        }
        return true;
    }
    return false;
}

// ... given back, their slots with them.
void givePages(za::U32 first, za::U32 count)
{
    for (za::U32 page = first; page < first + count; page++)
    {
        const za::U32 e = map.table[page];
        if (e == 0)
        {
            continue;
        }
        unlink(e - 1);
        atlas.slots[e - 1] = Slot{};
        atlas.freed.pushBack(e - 1);
        map.table[page] = 0;
        tableChanged(page);
    }
    za::SizeT i = 0;
    while (i < map.pieceFree.size() && map.pieceFree[i].first < first)
    {
        i++;
    }
    const bool before = i > 0 && map.pieceFree[i - 1].first + map.pieceFree[i - 1].count == first;
    const bool after  = i < map.pieceFree.size() && first + count == map.pieceFree[i].first;
    if (before)
    {
        map.pieceFree[i - 1].count += count + (after ? map.pieceFree[i].count : 0u);
        if (after)
        {
            map.pieceFree.eraseAt(i);
        }
    }
    else if (after)
    {
        map.pieceFree[i].first = first;
        map.pieceFree[i].count += count;
    }
    else
    {
        map.pieceFree.pushBack({});
        for (za::SizeT j = map.pieceFree.size() - 1; j > i; j--)
        {
            map.pieceFree[j] = map.pieceFree[j - 1];
        }
        map.pieceFree[i] = {first, count};
    }
}

void releaseFace(int i)
{
    PieceFace& p = map.pieces[static_cast<za::SizeT>(i)];
    givePages(p.l.table, static_cast<za::U32>(p.l.across) * p.l.down);
    map.pieceGrid.remove(static_cast<za::U32>(i), p.lo, p.hi);
    map.bySlot[static_cast<za::SizeT>(p.slot)][static_cast<za::SizeT>(p.k)] = -1;
    p.slot                                                                  = -1;
    map.piecesFree.pushBack(static_cast<za::U32>(i));
}

void vertexOn(const Layout& l, const glm::vec3& p, float out[4])
{
    out[0] = (glm::dot(p, l.t) - l.t0) / map.density;
    out[1] = (glm::dot(p, l.b) - l.b0) / map.density;
    out[2] = static_cast<float>(l.table);
    out[3] = static_cast<float>(l.across) + static_cast<float>(l.down) * static_cast<float>(pagesDown);
}

} // namespace

int pieceFace(int slot, int k, const za::Vector<glm::vec3>& poly, const glm::vec3& normal, int worldSurf)
{
    if (!laidOut() || poly.size() < 3 || slot < 0 || k < 0 || !ensureAtlas())
    {
        return -1;
    }
    if (map.bySlot.size() <= static_cast<za::SizeT>(slot))
    {
        map.bySlot.resize(static_cast<za::SizeT>(slot) + 1);
    }
    auto& faces = map.bySlot[static_cast<za::SizeT>(slot)];
    if (faces.size() <= static_cast<za::SizeT>(k))
    {
        faces.resize(static_cast<za::SizeT>(k) + 1, -1);
    }
    const bool held = worldSurfaceHolds(worldSurf, poly);
    if (const int i = faces[static_cast<za::SizeT>(k)]; i >= 0)
    {
        const PieceFace& p    = map.pieces[static_cast<za::SizeT>(i)];
        bool             same = !held && p.poly.size() == poly.size();
        for (za::SizeT c = 0; same && c < poly.size(); c++)
        {
            same = p.poly[c] == poly[c];
        }
        if (same)
        {
            return i; // (uploaded again as it was: its light)
        }
        releaseFace(i);
    }
    if (held)
    {
        return -1;
    }
    PieceFace p;
    p.slot = slot;
    p.k    = k;
    p.poly.reserve(poly.size());
    for (const auto& v : poly)
        p.poly.pushBack(v);
    p.normal = normal;
    p.middle = middleOf(poly);
    p.lo = p.hi = poly[0];
    Layout& l   = p.l;
    l.t         = glm::normalize(
        glm::cross(normal, za::fabs(normal.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{0.f, 1.f, 0.f}));
    l.b      = glm::cross(normal, l.t);
    float t1 = -1e30f, b1 = -1e30f;
    l.t0 = l.b0 = 1e30f;
    for (const glm::vec3& c : poly)
    {
        p.lo = glm::min(p.lo, c);
        p.hi = glm::max(p.hi, c);
        l.t0 = za::min(l.t0, glm::dot(c, l.t));
        t1   = za::max(t1, glm::dot(c, l.t));
        l.b0 = za::min(l.b0, glm::dot(c, l.b));
        b1   = za::max(b1, glm::dot(c, l.b));
    }
    const int across = za::max(1, static_cast<int>(za::ceil((t1 - l.t0) / map.density / pageTexels - 1e-4f)));
    const int down   = za::max(1, static_cast<int>(za::ceil((b1 - l.b0) / map.density / pageTexels - 1e-4f)));
    if (across >= pagesDown || down >= pagesDown ||
        !takePages(static_cast<za::U32>(across) * static_cast<za::U32>(down), l.table))
    {
        return -1;
    }
    l.origin   = normal * glm::dot(poly[0], normal) + l.t * l.t0 + l.b * l.b0;
    l.across   = static_cast<za::U16>(across);
    l.down     = static_cast<za::U16>(down);
    za::U32 at = 0;
    if (map.piecesFree.empty())
    {
        at = static_cast<za::U32>(map.pieces.size());
        map.pieces.pushBack(ZA_MOVE(p));
    }
    else
    {
        at = map.piecesFree.back();
        map.piecesFree.popBack();
        map.pieces[at] = ZA_MOVE(p);
    }
    const PieceFace& made            = map.pieces[at];
    faces[static_cast<za::SizeT>(k)] = static_cast<int>(at);
    map.pieceGrid.add(at, made.lo, made.hi);
    // The marks kept that lie in its plane, as they lay on what it was cut from (not old blood on fresh rock).
    map.stampGrid.forNear(made.lo,
                          made.hi,
                          [](za::U32 i) { return stamps[i].centre - reachOf(stamps[i]); },
                          [&](za::U32 i)
    {
        const Stamp& st = stamps[i];
        Frame        f;
        if (za::fabs(glm::dot(st.centre - made.middle, made.normal)) < 1.f &&
            glm::dot(st.normal, made.normal) > 0.98f && frameOf(st, f))
        {
            (void)bakePiece(made, st, f);
        }
    });
    return static_cast<int>(at);
}

void vertexForPieceFace(int face, const glm::vec3& worldPos, float out[4])
{
    vertexOn(map.pieces[static_cast<za::SizeT>(face)].l, worldPos, out);
}

void releasePiece(int slot, int first)
{
    if (slot < 0 || static_cast<za::SizeT>(slot) >= map.bySlot.size())
    {
        return;
    }
    const auto& faces = map.bySlot[static_cast<za::SizeT>(slot)];
    for (za::SizeT k = static_cast<za::SizeT>(first); k < faces.size(); k++)
    {
        if (faces[k] >= 0)
        {
            releaseFace(faces[k]);
        }
    }
}

bool pieceFaceShows(const za::Vector<glm::vec3>& poly, const glm::vec3& normal)
{
    const glm::vec3 middle = middleOf(poly);
    bool            own    = false;
    map.pieceGrid.forNear(middle - glm::vec3{0.05f},
                          middle + glm::vec3{0.05f},
                          [](za::U32 i) { return map.pieces[i].lo; },
                          [&](za::U32 i)
    {
        const PieceFace& p = map.pieces[i];
        own                = own || (glm::dot(p.normal, normal) > 0.999f &&
                                     glm::all(glm::lessThan(glm::abs(p.middle - middle), glm::vec3{0.05f})));
    });
    return own || worldSurfaceHolds(worldSurfaceForFace(middle, normal), poly);
}

void vertexForWorldSurface(int worldSurf, const glm::vec3& worldPos, float out[4])
{
    out[0] = out[1] = out[2] = out[3] = 0.f;
    if (!laidOut() || worldSurf < 0 || worldSurf >= static_cast<int>(map.faces.size()))
    {
        return;
    }
    const Layout& l = map.faces[static_cast<za::SizeT>(worldSurf)];
    if (l.across == 0)
    {
        return;
    }
    vertexOn(l, worldPos, out);
}

// decalring: the page table buffer bind() binds read back (waiting for the GPU) and compared with the CPU's table, as
// of the last flush: "same" or how many entries differ (an upload left out or misplaced). Nothing before the first one.
namespace
{
void verifyTable()
{
    const bool                ring  = tableRing.drawn == 1;
    const gfx::StorageBuffer& b     = ring ? tableRing.buffers[tableRing.current] : tableBuffer;
    const za::SizeT           count = map.table.size();
    if (tableRing.drawn < 0 || !b.buffer || count == 0 || !pending.table.empty() || pending.tableAll)
    {
        Con_Printf("permdecals: table buffer not checked (none uploaded, or changes waiting for the next flush)\n");
        return;
    }
    if (b.size != count * sizeof(za::U32))
    {
        Con_Printf("permdecals: table buffer (%s) differs: %d bytes, the table %d\n",
                   ring ? "ring" : "in place",
                   static_cast<int>(b.size),
                   static_cast<int>(count * sizeof(za::U32)));
        return;
    }
    za::Vector<za::U32> back(count, 0u);
    GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, b.buffer);
    const bool read = gfx::readBuffer(GL_SHADER_STORAGE_BUFFER, 0, static_cast<GLsizeiptr>(b.size), back.data());
    GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    if (!read)
    {
        Con_Printf("permdecals: table buffer not checked (no read-back here)\n");
        return;
    }
    int differ = 0;
    for (za::SizeT i = 0; i < count; i++)
    {
        differ += back[i] != map.table[i];
    }
    if (differ == 0)
    {
        Con_Printf("permdecals: table buffer (%s %d) same as the table\n",
                   ring ? "ring" : "in place",
                   ring ? tableRing.current : 0);
    }
    else
    {
        Con_Printf("permdecals: table buffer (%s) differs: %d of %d entries\n",
                   ring ? "ring" : "in place",
                   differ,
                   static_cast<int>(count));
    }
}
} // namespace

void info_f()
{
    const za::SizeT used = atlas.slots.size() - atlas.free.size();
    za::SizeT       laid = 0;
    for (const Layout& l : map.faces)
    {
        laid += l.across != 0;
    }
    Con_Printf("permdecals: %s, %.2f units/texel; %d faces laid out, %d pages in the table\n",
               on() ? "on" : "off (no map)",
               map.density,
               static_cast<int>(laid),
               static_cast<int>(map.table.size()));
    Con_Printf("permdecals: atlas %d^2 x %d layers (%.1f MB with mips; %d at most), %d of %d slots used, grown %lld times\n",
               atlas.size,
               atlas.layers,
               layerBytes(atlas.size) * atlas.layers / (1024.0 * 1024.0),
               layersMax(),
               static_cast<int>(used),
               static_cast<int>(atlas.slots.size()),
               counts.grown);
    int onModels = 0;
    for (const Stamp& s : stamps)
    {
        onModels += s.model != 0;
    }
    Con_Printf(
        "permdecals: %d stamps kept (%d on brush models); baked %lld stamps on %lld faces, %lld pages taken, %lld "
        "given up, %lld dropped\n",
        static_cast<int>(stamps.size()),
        onModels,
        counts.stamps,
        counts.faces,
        counts.pages,
        counts.evicted,
        counts.dropped);
    if (!waiting.empty())
    {
        Con_Printf("permdecals: %d marks on brush models waiting to show\n", static_cast<int>(waiting.size()));
    }
    Con_Printf(
        "permdecals: %lld flushes drew %lld quads (%lld the most in one, %lld slots emptied the most in one), "
        "%.1f KB of page table uploaded\n",
        counts.flushes,
        counts.quads,
        counts.worstQuads,
        counts.worstClears,
        static_cast<double>(counts.tableBytes) / 1024.0);
    Con_Printf("permdecals: flush CPU %.3f ms at most, %lld over 0.5 ms\n", counts.worstMs, counts.slowFlushes);
    verifyTable();
}

const char* saveLines(const za::Vector<Stamp>& live)
{
    SaveState& s = saves;
    s.lines.clear();
    if (!laidOut() || (stamps.empty() && live.empty()))
    {
        return "";
    }
    const za::SizeT    count = stamps.size() + live.size();
    za::Vector<za::U8> bytes; // (a save's: no scratch kept for it)
    bytes.resize(count * recordBytes);
    for (za::SizeT i = 0; i < count; i++)
    {
        encode(i < stamps.size() ? stamps[i] : live[i - stamps.size()], bytes.data() + i * recordBytes);
    }
    s.lines += va("// qvrdecals 1 map %s n %d\n", map.name, static_cast<int>(count));
    za::SizeT column = 0;
    for (za::SizeT i = 0; i < bytes.size(); i += 3)
    {
        if (column == 0)
        {
            s.lines += "// qvrd ";
        }
        const za::SizeT left = bytes.size() - i;
        const unsigned  v    = (static_cast<unsigned>(bytes[i]) << 16) |
                               (left > 1 ? static_cast<unsigned>(bytes[i + 1]) << 8 : 0u) |
                               (left > 2 ? static_cast<unsigned>(bytes[i + 2]) : 0u);
        s.lines += base64Chars[(v >> 18) & 63];
        s.lines += base64Chars[(v >> 12) & 63];
        s.lines += left > 1 ? base64Chars[(v >> 6) & 63] : '=';
        s.lines += left > 2 ? base64Chars[v & 63] : '=';
        column += 4;
        if (column >= lineChars || i + 3 >= bytes.size())
        {
            s.lines += '\n';
            column = 0;
        }
    }
    return s.lines.cStr();
}

void readSaveLines(const char* text)
{
    SaveState& s = saves;
    s.pending.clear();
    s.pendingAfterLoad = -1;
    const char* header = text ? ZA_STRSTR(text, "\n// qvrdecals 1 map ") : nullptr;
    int         count  = 0;
    if (!header || sscanf(header + 1, "// qvrdecals 1 map %63s n %d", s.pendingMap, &count) != 2 || count <= 0)
    {
        return;
    }
    unsigned v    = 0;
    int      bits = 0;
    for (const char* p = ZA_STRSTR(text, "\n// qvrd "); p; p = ZA_STRSTR(p + 1, "\n// qvrd "))
    {
        for (const char* c = p + 9; *c && *c != '\r' && *c != '\n' && *c != '='; c++)
        {
            const int x = base64Value(*c);
            if (x < 0)
            {
                continue;
            }
            v = (v << 6) | static_cast<unsigned>(x);
            bits += 6;
            if (bits >= 8)
            {
                bits -= 8;
                s.pending.pushBack(static_cast<za::U8>((v >> bits) & 0xFF));
            }
        }
    }
    if (s.pending.size() < static_cast<za::SizeT>(count) * recordBytes)
    {
        Con_Printf("permdecals: the saved game's marks are cut short (%d of %d): not baked again\n",
                   static_cast<int>(s.pending.size() / recordBytes),
                   count);
        s.pending.clear();
        return;
    }
    s.pending.resize(static_cast<za::SizeT>(count) * recordBytes);
    s.pendingAfterLoad = s.mapLoads + 1;
}

int restore()
{
    SaveState& s = saves;
    if (s.pendingAfterLoad < 0 || s.mapLoads < s.pendingAfterLoad || !laidOut())
    {
        return 0;
    }
    s.pendingAfterLoad = -1;
    int       result   = 0;
    const int count    = static_cast<int>(s.pending.size() / recordBytes);
    if (on() && !ZA_STRCMP(s.pendingMap, map.name))
    {
        int baked = 0;
        for (int i = 0; i < count; i++)
        {
            const Stamp st = decode(s.pending.data() + static_cast<za::SizeT>(i) * recordBytes);
            if (bakeOn(st) > 0)
            {
                keep(st);
                baked++;
                result = 1;
            }
        }
        Con_DPrintf("permdecals: %d of the saved game's %d marks baked again\n", baked, count);
    }
    s.pending.clear();
    return result;
}

} // namespace qvr::permdecals

using namespace qvr;

// SaveData_Fill: the permanent decals as the save's "// qvrdecals" and "// qvrd" lines ("" none; valid until the next).
extern "C" const char* VR_SaveDecalLines(void)
{
    qvr::decals::liveStamps(qvr::permdecals::saves.live);        // (the live ring's marks not baked yet: kept too)
    qvr::permdecals::waitingStamps(qvr::permdecals::saves.live); // (and the brush models' not shown yet)
    return qvr::permdecals::saveLines(qvr::permdecals::saves.live);
}

// GL_BuildBModelVertexBuffer: the world model's faces laid out (kept if the same map is loaded again at the same
// density: what was baked stays).
extern "C" void VR_PermDecalsLayout(void)
{
    using namespace qvr::permdecals;
    const qmodel_t* m       = cl.worldmodel;
    const float     density = za::clamp(vr_permdecal_density.value, 0.25f, 8.f);
    if (!m)
    {
        return;
    }
    saves.mapLoads++; // (a saved game's marks wait for its map: restore)
    if (map.model == m && map.surfaces == m->numsurfaces && map.density == density && !ZA_STRCMP(map.name, m->name))
    {
        for (za::SizeT slot = 0; slot < map.bySlot.size(); slot++)
        {
            releasePiece(static_cast<int>(slot)); // (the world whole again: the pieces' slots are written anew)
        }
        return;
    }
    map.pieces.clear();
    map.piecesFree.clear();
    map.bySlot.clear();
    map.pieceGrid.clear();
    map.pieceFree.clear();
    q_strlcpy(map.name, m->name, sizeof(map.name));
    map.model    = m;
    map.surfaces = m->numsurfaces;
    map.density  = density;
    map.faces.assign(static_cast<za::SizeT>(m->numsurfaces), Layout{});
    map.laid.clear();
    map.table.clear();
    map.submodels.assign(MAX_MODELS, nullptr);
    for (int j = 1; j < MAX_MODELS; j++)
    {
        const qmodel_t* sub = cl.model_precache[j];
        if (Mod_IsBspSubmodel(sub))
        {
            const int n = sub->brush_id;
            if (n > 0 && n < MAX_MODELS)
            {
                map.submodels[static_cast<za::SizeT>(n)] = sub;
            }
        }
    }
    for (int i = 0; i < m->numsurfaces; i++)
    {
        const msurface_t& s = m->surfaces[i];
        if (s.flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWFENCE | SURF_NOTEXTURE | SURF_DRAWTILED) || s.numedges < 3)
        {
            continue;
        }
        const glm::vec3 n{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
        const float*    sv = s.texinfo->vecs[0];
        glm::vec3       t  = geom::vec(sv);
        t -= n * glm::dot(t, n);
        if (glm::length(t) < 1e-4f)
        {
            t = glm::cross(n, za::fabs(n.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f});
        }
        t                  = glm::normalize(t);
        const glm::vec3 b  = glm::cross(n, t);
        float           t0 = 1e30f, t1 = -1e30f, b0 = 1e30f, b1 = -1e30f;
        for (int e = 0; e < s.numedges; e++)
        {
            const int          se = m->surfedges[s.firstedge + e];
            const unsigned int vi = se >= 0 ? m->edges[se].v[0] : m->edges[-se].v[1];
            const glm::vec3    p{m->vertexes[vi].position[0], m->vertexes[vi].position[1], m->vertexes[vi].position[2]};
            t0 = za::min(t0, glm::dot(p, t));
            t1 = za::max(t1, glm::dot(p, t));
            b0 = za::min(b0, glm::dot(p, b));
            b1 = za::max(b1, glm::dot(p, b));
        }
        const int across = za::max(1, static_cast<int>(za::ceil((t1 - t0) / density / pageTexels - 1e-4f)));
        const int down   = za::max(1, static_cast<int>(za::ceil((b1 - b0) / density / pageTexels - 1e-4f)));
        if (across >= pagesDown || down >= pagesDown ||
            map.table.size() + static_cast<za::SizeT>(across) * static_cast<za::SizeT>(down) > tableMax)
        {
            continue;
        }
        Layout& l = map.faces[static_cast<za::SizeT>(i)];
        l.t       = t;
        l.b       = b;
        l.t0      = t0;
        l.b0      = b0;
        l.origin  = n * s.plane->dist + t * t0 + b * b0;
        l.table   = static_cast<za::U32>(map.table.size());
        l.across  = static_cast<za::U16>(across);
        l.down    = static_cast<za::U16>(down);
        map.laid.pushBack(static_cast<za::U32>(i));
        map.table.resize(map.table.size() + static_cast<za::SizeT>(across) * static_cast<za::SizeT>(down), 0u);
    }
    if (map.table.size() + piecePages <= tableMax)
    {
        map.pieceFree.pushBack({static_cast<za::U32>(map.table.size()), piecePages});
        map.table.resize(map.table.size() + piecePages, 0u);
    }
    stamps.clear();
    map.stampGrid.clear();
    waiting.clear();
    counts     = Counts{};
    bloodBaked = false;
    freeAllSlots(atlas.layers > 0 ? 1 : 0);
    // The bake program and the atlas's first layer made now, in the load (with the layer on): not at the first mark (a
    // hitch of 5 ms there: the texture's memory taken at its first draw).
    if (!atlas.program && !atlas.programFailed)
    {
        atlas.program       = gfx::glProgram(bakeVertexSource, bakeFragmentSource, "vr permanent decals bake");
        atlas.programFailed = !atlas.program;
    }
    if (ensureAtlas())
    {
        prepareTexture();
    }
}

// GL_BuildBModelVertexBuffer: a vertex's coordinates in the layer (QVR_WORLD_VS_PERMDECALS): its texel on face
// `surface` of model `m`, the face's first page and its pages (across + 4096 down); zero: none.
extern "C" void VR_PermDecalsVertex(const qmodel_t* m, int surface, const float* pos, float out[4])
{
    using namespace qvr::permdecals;
    out[0] = out[1] = out[2] = out[3] = 0.f;
    if (m != map.model || surface < 0 || surface >= static_cast<int>(map.faces.size()))
    {
        return;
    }
    const Layout& l = map.faces[static_cast<za::SizeT>(surface)];
    if (l.across == 0)
    {
        return;
    }
    const glm::vec3 p{pos[0], pos[1], pos[2]};
    out[0] = (glm::dot(p, l.t) - l.t0) / map.density;
    out[1] = (glm::dot(p, l.b) - l.b0) / map.density;
    out[2] = static_cast<float>(l.table);
    out[3] = static_cast<float>(l.across) + static_cast<float>(l.down) * static_cast<float>(pagesDown);
}

// VR_WorldMarkedSurfaces: the faces with a page baked, a bit a surface.
void qvr::permdecals::markedFaces(unsigned* bits, int words)
{
    const bool fits = laidOut() && map.marked.size() == static_cast<za::SizeT>(words); // (else: every face)
    for (int i = 0; i < words; i++)
    {
        bits[i] |= fits ? map.marked[static_cast<za::SizeT>(i)] : ~0u;
    }
}

extern "C" int VR_WorldModelMarked(const qmodel_t* m)
{
    using namespace qvr::permdecals;
    if (r_framedata.permdecals[0] <= 0.f)
    {
        return 0;
    }
    if (!laidOut())
    {
        return 1;
    }
    if (m->surfaces != map.model->surfaces) // (not one of the map's: none laid out)
    {
        return 0;
    }
    for (int i = m->firstmodelsurface; i < m->firstmodelsurface + m->nummodelsurfaces; i++)
    {
        if (i >= 0 && i < static_cast<int>(map.held.size()) && map.held[static_cast<za::SizeT>(i)] != 0)
        {
            return 1;
        }
    }
    return 0;
}

// R_DrawBrushModels_Real: the layer read this frame (vertex attribute 6 enabled for the solid pass).
extern "C" int VR_PermDecalsOn(void)
{
    using namespace qvr::permdecals;
    return on() && atlas.texture && atlas.free.size() != atlas.slots.size();
}

// R_SetupView: the shader's settings (PermDecals: x 1 on, y slots a row, z one over the atlas's side, w 1: the pages
// shown, vr_permdecal_show).
extern "C" void VR_PermDecalsFrame(float out[4])
{
    using namespace qvr::permdecals;
    out[0] = out[1] = out[2] = out[3] = 0.f;
    // questopt5-14 (r_perf_off 8388608, a measure: the baked marks not drawn): the world shader's layer skipped.
    if (!VR_PermDecalsOn() || (r_perf_mask & 8388608))
    {
        return;
    }
    out[0] = 1.f + static_cast<float>(TexMgr_NearestKind()); // (2, 3: read on the texels of the textures drawn nearest)
    out[1] = static_cast<float>(atlas.perRow);
    out[2] = 1.f / static_cast<float>(atlas.size);
    out[3] = vr_permdecal_show.value != 0.f ? 1.f : 0.f;
}
