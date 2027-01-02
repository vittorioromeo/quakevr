#include "vr_replicated_map.hpp"
#include "vr_map_resources.hpp"
// vr_worldcells.cpp -- see vr_worldcells.hpp.

#include "q_types.h"
#include <glm/common.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "edict.h"
#include "gl_model.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_mem.hpp"
#include "vr_worldcells.hpp"

namespace qvr::cells
{

namespace
{

constexpr float   baseSize = 128.f;     // a cell's side (units)
constexpr za::U32 maxCells = 1u << 18u; // more: cells twice as big (ad_tears-sized maps)

struct SpatialIndex
{
    Grid     grid;
    DynIndex brushes, boxes;
    za::U32  serial{};
};
void                                         worldReset();
mem::ReplicatedMap<SpatialIndex, worldReset> spatial{"world cells", "world cells replica"};

void markAll()
{
    for (Subscriber* s = subscribersHead(); s; s = s->next)
    {
        s->all = true;
    }
    ++spatial.serial;
}

// A new world: the grid made for it, the dynamic indexes emptied, every subscriber told.
void makeGrid(const void* world)
{
    const za::U32 made = spatial.grid.made + 1;
    spatial.grid       = Grid{};
    spatial.grid.made  = made;
    spatial.grid.world = world;
    const qmodel_t* m  = static_cast<const qmodel_t*>(world);
    glm::vec3       lo{-4096.f}, hi{4096.f};
    if (m)
    {
        lo = glm::vec3{m->mins[0], m->mins[1], m->mins[2]} - 64.f;
        hi = glm::vec3{m->maxs[0], m->maxs[1], m->maxs[2]} + 64.f;
    }
    float size = baseSize;
    for (;;)
    {
        za::U64 total = 1;
        for (int a = 0; a < 3; ++a)
        {
            spatial.grid.n[a] = za::max(1, static_cast<int>((hi[a] - lo[a]) / size) + 1);
            total *= static_cast<za::U64>(spatial.grid.n[a]);
        }
        if (total <= maxCells)
        {
            break;
        }
        size *= 2.f;
    }
    spatial.grid.origin = lo;
    spatial.grid.size   = size;
    clear(spatial.brushes);
    clear(spatial.boxes);
    for (Subscriber* s = subscribersHead(); s; s = s->next)
    {
        s->dirty.clear();
        s->mark.clear();
    }
    markAll();
}

[[nodiscard]] int coord(float v, int a)
{
    return za::clamp(static_cast<int>(za::floor((v - spatial.grid.origin[a]) / spatial.grid.size)), 0, spatial.grid.n[a] - 1);
}

void worldReset()
{
    makeGrid(nullptr); // (made again for the next world at its first use)
}
// A cell's first cell of an item's and a query's overlap, as an index: an item is visited in that cell alone.
[[nodiscard]] za::U32 firstShared(const int (&ia)[3], const int (&qa)[3])
{
    return cellIndex(za::max(ia[0], qa[0]), za::max(ia[1], qa[1]), za::max(ia[2], qa[2]));
}

} // namespace

const Grid& grid()
{
    return spatial.grid;
}

za::U32 cellCount()
{
    return static_cast<za::U32>(spatial.grid.n[0] * spatial.grid.n[1] * spatial.grid.n[2]);
}

void ensureGrid()
{
    const void* w = mapresources::world();
    if (spatial.grid.world != w)
    {
        makeGrid(w);
    }
}

void range(const glm::vec3& lo, const glm::vec3& hi, int (&a)[3], int (&b)[3])
{
    for (int k = 0; k < 3; ++k)
    {
        a[k] = coord(lo[k], k);
        b[k] = coord(hi[k], k);
    }
}

za::U32 cellIndex(const int x, const int y, const int z)
{
    return static_cast<za::U32>(x + spatial.grid.n[0] * (y + spatial.grid.n[1] * z));
}

void cellBounds(const za::U32 cell, glm::vec3& lo, glm::vec3& hi)
{
    const int x = static_cast<int>(cell % static_cast<za::U32>(spatial.grid.n[0]));
    const int y = static_cast<int>(
        (cell / static_cast<za::U32>(spatial.grid.n[0])) % static_cast<za::U32>(spatial.grid.n[1]));
    const int z = static_cast<int>(cell / static_cast<za::U32>(spatial.grid.n[0] * spatial.grid.n[1]));
    lo          = spatial.grid.origin +
                  glm::vec3{static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)} * spatial.grid.size;
    hi          = lo + glm::vec3{spatial.grid.size};
    // (the border cells hold everything past them: open-ended)
    const int c[3]{x, y, z};
    for (int a = 0; a < 3; ++a)
    {
        if (c[a] == 0)
        {
            lo[a] = -1e30f;
        }
        if (c[a] == spatial.grid.n[a] - 1)
        {
            hi[a] = 1e30f;
        }
    }
}

// ---- Static indexes ----

za::SizeT heldBytes(const Index& index)
{
    return mem::memberBytes(index);
}

bool Index::valid() const
{
    return world && world == spatial.grid.world && made == spatial.grid.made &&
           first.size() == static_cast<za::SizeT>(cellCount()) + 1;
}

void build(Index& out, const za::Vector<glm::vec3>& lo, const za::Vector<glm::vec3>& hi)
{
    out.world = spatial.grid.world;
    out.made  = spatial.grid.made;
    out.lo    = lo;
    out.hi    = hi;
    out.first.clear();
    out.first.resize(static_cast<za::SizeT>(cellCount()) + 1, 0u);
    out.items.clear();
    int a[3], b[3];
    // (counted, then placed: CSR)
    for (za::SizeT i = 0; i < lo.size(); ++i)
    {
        range(lo[i], hi[i], a, b);
        for (int z = a[2]; z <= b[2]; ++z)
            for (int y = a[1]; y <= b[1]; ++y)
                for (int x = a[0]; x <= b[0]; ++x)
                {
                    out.first[cellIndex(x, y, z) + 1]++;
                }
    }
    for (za::SizeT c = 1; c < out.first.size(); ++c)
    {
        out.first[c] += out.first[c - 1];
    }
    out.items.resize(out.first.back());
    za::Vector<za::U32> fill(out.first.begin(), out.first.end() - 1);
    for (za::SizeT i = 0; i < lo.size(); ++i)
    {
        range(lo[i], hi[i], a, b);
        for (int z = a[2]; z <= b[2]; ++z)
            for (int y = a[1]; y <= b[1]; ++y)
                for (int x = a[0]; x <= b[0]; ++x)
                {
                    out.items[fill[cellIndex(x, y, z)]++] = static_cast<za::U32>(i);
                }
    }
}

void forEachIn(const Index& idx, const glm::vec3& lo, const glm::vec3& hi, za::FunctionRef<void(za::U32)> f)
{
    int qa[3], qb[3], ia[3], ib[3];
    range(lo, hi, qa, qb);
    for (int z = qa[2]; z <= qb[2]; ++z)
        for (int y = qa[1]; y <= qb[1]; ++y)
            for (int x = qa[0]; x <= qb[0]; ++x)
            {
                const za::U32 c = cellIndex(x, y, z);
                for (za::U32 k = idx.first[c]; k < idx.first[c + 1]; ++k)
                {
                    const za::U32    i  = idx.items[k];
                    const glm::vec3& il = idx.lo[i];
                    const glm::vec3& ih = idx.hi[i];
                    // (an item without bounds, lo past hi, meets nothing)
                    if (il.x > ih.x || il.x > hi.x || il.y > hi.y || il.z > hi.z || ih.x < lo.x || ih.y < lo.y ||
                        ih.z < lo.z)
                    {
                        continue;
                    }
                    range(il, ih, ia, ib);
                    if (firstShared(ia, qa) == c)
                    {
                        f(i);
                    }
                }
            }
}

void listIn(const Index& idx, const glm::vec3& lo, const glm::vec3& hi, za::Vector<za::U32>& out)
{
    out.clear();
    forEachIn(idx, lo, hi, [&](za::U32 i) { out.pushBack(i); });
    za::quickSort(out.begin(), out.end());
}

// ---- Dynamic indexes ----

namespace
{

void unplace(DynIndex& d, const int id)
{
    const za::SizeT k = static_cast<za::SizeT>(id);
    if (k >= d.lo.size())
    {
        return;
    }
    for (za::SizeT i = 0; i < d.always.size(); ++i)
    {
        if (d.always[i] == id)
        {
            d.always[i] = d.always.back();
            d.always.popBack();
            break;
        }
    }
    if (d.lo[k].x > d.hi[k].x)
    {
        return;
    }
    int a[3], b[3];
    range(d.lo[k], d.hi[k], a, b);
    for (int z = a[2]; z <= b[2]; ++z)
        for (int y = a[1]; y <= b[1]; ++y)
            for (int x = a[0]; x <= b[0]; ++x)
            {
                const auto it = d.cells.find(cellIndex(x, y, z));
                if (it == d.cells.end())
                {
                    continue;
                }
                za::Vector<int>& v = it->second;
                for (za::SizeT i = 0; i < v.size(); ++i)
                {
                    if (v[i] == id)
                    {
                        v[i] = v.back();
                        v.popBack();
                        break;
                    }
                }
                if (v.empty())
                {
                    d.cells.erase(it);
                }
            }
    d.lo[k] = glm::vec3{1.f};
    d.hi[k] = glm::vec3{0.f};
}

} // namespace

void place(DynIndex& d, const int id, const glm::vec3& lo, const glm::vec3& hi, const bool unbounded)
{
    if (id <= 0)
    {
        return;
    }
    ensureGrid();
    if (d.world != spatial.grid.world)
    {
        d.cells.clear();
        d.lo.clear();
        d.hi.clear();
        d.always.clear();
        d.world = spatial.grid.world;
    }
    unplace(d, id);
    if (unbounded)
    {
        d.always.pushBack(id);
        return;
    }
    if (lo.x > hi.x)
    {
        return;
    }
    const za::SizeT k = static_cast<za::SizeT>(id);
    if (k >= d.lo.size())
    {
        d.lo.resize(k + 1, glm::vec3{1.f});
        d.hi.resize(k + 1, glm::vec3{0.f});
    }
    d.lo[k] = lo;
    d.hi[k] = hi;
    int a[3], b[3];
    range(lo, hi, a, b);
    for (int z = a[2]; z <= b[2]; ++z)
        for (int y = a[1]; y <= b[1]; ++y)
            for (int x = a[0]; x <= b[0]; ++x)
            {
                d.cells[cellIndex(x, y, z)].pushBack(id);
            }
}

void clear(DynIndex& d)
{
    d.cells.clear();
    d.lo.clear();
    d.hi.clear();
    d.always.clear();
    d.world = spatial.grid.world;
}

template <class Predicate>
static bool searchIn(const DynIndex& d, const glm::vec3& lo, const glm::vec3& hi, Predicate matches)
{
    for (const int id : d.always)
    {
        if (matches(id))
        {
            return true;
        }
    }
    if (d.cells.empty() || d.world != spatial.grid.world)
    {
        return false;
    }
    int qa[3], qb[3], ia[3], ib[3];
    range(lo, hi, qa, qb);
    const bool single = qa[0] == qb[0] && qa[1] == qb[1] && qa[2] == qb[2];
    for (int z = qa[2]; z <= qb[2]; ++z)
        for (int y = qa[1]; y <= qb[1]; ++y)
            for (int x = qa[0]; x <= qb[0]; ++x)
            {
                const za::U32 c  = cellIndex(x, y, z);
                const auto    it = d.cells.find(c);
                if (it == d.cells.end())
                {
                    continue;
                }
                for (const int id : it->second)
                {
                    const glm::vec3& il = d.lo[static_cast<za::SizeT>(id)];
                    const glm::vec3& ih = d.hi[static_cast<za::SizeT>(id)];
                    if (il.x > hi.x || il.y > hi.y || il.z > hi.z || ih.x < lo.x || ih.y < lo.y || ih.z < lo.z)
                    {
                        continue;
                    }
                    // A point or short ray in one cell cannot encounter the same id twice.
                    if (!single)
                    {
                        range(il, ih, ia, ib);
                        if (firstShared(ia, qa) != c)
                        {
                            continue;
                        }
                    }
                    if (matches(id))
                    {
                        return true;
                    }
                }
            }
    return false;
}

bool anyIn(const DynIndex& d, const glm::vec3& lo, const glm::vec3& hi, za::FunctionRef<bool(int)> matches)
{
    return searchIn(d, lo, hi, matches);
}

void forEachIn(const DynIndex& d, const glm::vec3& lo, const glm::vec3& hi, za::FunctionRef<void(int)> f)
{
    searchIn(d,
             lo,
             hi,
             [&](int id)
    {
        f(id);
        return false;
    });
}

void listIn(const DynIndex& d, const glm::vec3& lo, const glm::vec3& hi, za::Vector<int>& out)
{
    out.clear();
    forEachIn(d, lo, hi, [&](int id) { out.pushBack(id); });
    za::quickSort(out.begin(), out.end());
}

DynIndex& brushIndex()
{
    return spatial.brushes;
}

DynIndex& boxIndex()
{
    return spatial.boxes;
}

// ---- Changes ----

bool Taken::meets(const glm::vec3& lo, const glm::vec3& hi) const
{
    if (all)
    {
        return true;
    }
    for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
    {
        const glm::vec3 &a = boxes[k], &b = boxes[k + 1];
        if (lo.x <= b.x && hi.x >= a.x && lo.y <= b.y && hi.y >= a.y && lo.z <= b.z && hi.z >= a.z)
        {
            return true;
        }
    }
    return false;
}

// A change's bounds into a subscriber's list: joined with the first it meets (a crater's pieces are one box), or with
// the last when the list is long.
static void addBox(za::Vector<glm::vec3>& boxes, const glm::vec3& lo, const glm::vec3& hi)
{
    constexpr za::SizeT most = 16 * 2;
    for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
    {
        glm::vec3 &a = boxes[k], &b = boxes[k + 1];
        if ((lo.x <= b.x && hi.x >= a.x && lo.y <= b.y && hi.y >= a.y && lo.z <= b.z && hi.z >= a.z) || k + 2 >= most)
        {
            a = glm::min(a, lo);
            b = glm::max(b, hi);
            return;
        }
    }
    boxes.pushBack(lo);
    boxes.pushBack(hi);
}

bool take(Subscriber& s, Taken& out)
{
    out.all = s.all;
    out.cells.clear();
    out.boxes.clear();
    if (!s.all)
    {
        out.cells = s.dirty;
        out.boxes = s.boxes;
    }
    s.boxes.clear();
    for (const za::U32 c : s.dirty)
    {
        if (c < s.mark.size())
        {
            s.mark[c] = 0;
        }
    }
    s.dirty.clear();
    s.all = false;
    if (out.any())
    {
        s.lastCells   = out.all ? -1 : static_cast<int>(out.cells.size());
        s.lastRebuilt = 0;
        ++s.takes;
    }
    return out.any();
}

void noteRebuilt(Subscriber& s, const int items)
{
    s.lastRebuilt += items;
}

void changed(const glm::vec3& lo, const glm::vec3& hi, const Kind kind)
{
    if (lo.x > hi.x)
    {
        return;
    }
    ensureGrid();
    ++spatial.serial;
    const za::U32 n = cellCount();
    int           a[3], b[3];
    for (Subscriber* s = subscribersHead(); s; s = s->next)
    {
        if (!(s->kinds & kind) || s->all)
        {
            continue;
        }
        if (s->mark.size() != n)
        {
            s->mark.clear();
            s->mark.resize(n, 0);
            s->dirty.clear();
            s->boxes.clear();
        }
        addBox(s->boxes, lo - s->margin, hi + s->margin);
        range(lo - s->margin, hi + s->margin, a, b);
        for (int z = a[2]; z <= b[2]; ++z)
            for (int y = a[1]; y <= b[1]; ++y)
                for (int x = a[0]; x <= b[0]; ++x)
                {
                    const za::U32 c = cellIndex(x, y, z);
                    if (!s->mark[c])
                    {
                        s->mark[c] = 1;
                        s->dirty.pushBack(c);
                    }
                }
    }
}

void changedAll()
{
    markAll();
}

za::U32 serial()
{
    return spatial.serial;
}


} // namespace qvr::cells
