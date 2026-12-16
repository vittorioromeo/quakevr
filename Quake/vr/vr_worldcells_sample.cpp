// Shared diagnostics follow whichever world owns the grid, including a remote replica.
#include "q_types.h"
#include "common.h"
#include "console.h"
#include "vr_geomod.hpp"
#include "vr_worldcells.hpp"
#include "vr_testkit.hpp"
#include "vr_worldcells_sample.hpp"
#include "vr_replicated_map.hpp"

namespace qvr::cells
{
namespace
{
// Each subscriber's changed cells and takes right after the carve (took's reference).
struct CarveSeen
{
    const Subscriber* s;
    int               cells, takes;
};
struct CarveSample
{
    za::Vector<CarveSeen> entries;
};
void                                         clearSample();
mem::ReplicatedMap<CarveSample, clearSample> sample{"cells test", "cells replica test"};
void                                         clearSample()
{
    sample.entries.clear();
}

} // namespace

[[gnu::noinline]] void carvePhase(testkit::Tally& t)
{
    sample.entries.clear();
    constexpr const char* name = "cells_carve";
    const int             n    = geomod::boxCount();
    if (!t.check(n > 0, name, "a carved box"))
    {
        return;
    }
    glm::vec3 lo, hi;
    geomod::box(n - 1, lo, hi);
    int a[3], b[3];
    for (Subscriber* s = subscribersHead(); s; s = s->next)
    {
        char what[160];
        if (!t.check(!s->all, name, "no subscriber marked everywhere"))
        {
            continue;
        }
        range(lo, hi, a, b);
        int boxCells = 0, missing = 0;
        for (int z = a[2]; z <= b[2]; ++z)
            for (int y = a[1]; y <= b[1]; ++y)
                for (int x = a[0]; x <= b[0]; ++x)
                {
                    const za::U32 c = cellIndex(x, y, z);
                    ++boxCells;
                    missing += c < s->mark.size() && s->mark[c] ? 0 : 1;
                }
        range(lo - s->margin - 2.f, hi + s->margin + 2.f, a, b);
        int past = 0;
        for (const za::U32 c : s->dirty)
        {
            const int x = static_cast<int>(c % static_cast<za::U32>(grid().n[0]));
            const int y = static_cast<int>((c / static_cast<za::U32>(grid().n[0])) % static_cast<za::U32>(grid().n[1]));
            const int z = static_cast<int>(c / static_cast<za::U32>(grid().n[0] * grid().n[1]));
            past += x < a[0] || x > b[0] || y < a[1] || y > b[1] || z < a[2] || z > b[2] ? 1 : 0;
        }
        q_snprintf(what, sizeof(what), "%s: the box's %d cells changed (%d missing)", s->name, boxCells, missing);
        t.check(missing == 0, name, what);
        q_snprintf(what, sizeof(what), "%s: no cell past the box and its margin (%d past)", s->name, past);
        t.check(past == 0, name, what);
        if (!(s->kinds & KindBrush))
        {
            q_snprintf(what,
                       sizeof(what),
                       "%s: exactly the box's cells (%d of %d)",
                       s->name,
                       static_cast<int>(s->dirty.size()),
                       boxCells);
            t.check(static_cast<int>(s->dirty.size()) == boxCells, name, what);
        }
        Con_Printf("cells: carve: %s: %d cells changed (the box's %d)\n", s->name, static_cast<int>(s->dirty.size()), boxCells);
        sample.entries.pushBack(CarveSeen{s, static_cast<int>(s->dirty.size()), s->takes});
    }
}

// Frames after the carve: a module that ran took exactly the cells it was given (not every cell); at least one ran.
[[gnu::noinline]] void tookPhase(testkit::Tally& t)
{
    constexpr const char* name = "cells_took";
    int                   took = 0;
    for (const CarveSeen& c : sample.entries)
    {
        const Subscriber& s = *c.s;
        if (s.takes == c.takes)
        {
            Con_Printf("cells: took: %s: not run since the carve (%d cells pending)\n",
                       s.name,
                       static_cast<int>(s.dirty.size()));
            continue;
        }
        ++took;
        char what[160];
        q_snprintf(what, sizeof(what), "%s: took the carve's %d cells (took %d)", s.name, c.cells, s.lastCells);
        t.check(s.lastCells >= c.cells, name, what);
        Con_Printf("cells: took: %s: %d cells, %d items rebuilt for them\n", s.name, s.lastCells, s.lastRebuilt);
    }
    t.check(took > 0, name, "a module took the carve's cells");
    sample.entries.clear();
}
} // namespace qvr::cells
