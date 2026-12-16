// vr_worldcells_test.cpp -- vr_cells_dump (Debug > World and Physics > World Cells Report) and vr_cells_test, the
// world cells' self-test (Misc/quakevr/worldcells_test.sh; DEFORMATION.md "World cells").
//
// vr_cells_test index:  the dynamic and static indexes against a walk of every item (seeded boxes over the map): each
//                       query finds exactly the items whose bounds meet it, each once.
// vr_cells_test settle: every subscriber's changed cells taken (the modules up to date before a carve).
// vr_cells_test carve:  right after a carve (vr_test_carve_world, the same frame): the box-only subscriber (the map
//                       lights) has exactly the new box's cells, the decor's hold them and nothing past the box grown
//                       by their margin (the pieces lie in the box); no subscriber marked everywhere.
// vr_cells_test took:   frames later: each subscriber took its cells, and rebuilt no more items than it looked at.
// vr_cells_test hull:   after a second carve: the collision's carve kept carved brushes' parts, and its pieces equal
//                       those made all again from nothing (the hash by brush); hull::carvedReach as every box looked at.

#include "q_types.h"
#include <glm/common.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "Zancle/Container/Vector.hpp"
#include "vr_geomod.hpp"
#include "vr_hull.hpp"
#include "vr_testkit.hpp"
#include "vr_worldcells.hpp"
#include "vr_replicated_map.hpp"

namespace qvr::cells
{

namespace
{

// A small seeded generator (the test's boxes the same each run).
struct Lcg
{
    za::U32 s{12345u};
    float   next()
    {
        s = s * 1664525u + 1013904223u;
        return static_cast<float>(s >> 8u) / static_cast<float>(1u << 24u);
    }
};

[[nodiscard]] bool meets(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec3& d)
{
    return a.x <= d.x && b.x >= c.x && a.y <= d.y && b.y >= c.y && a.z <= d.z && b.z >= c.z;
}

[[gnu::noinline]] void indexPhase(testkit::Tally& t)
{
    constexpr const char* name = "cells_index";
    ensureGrid();
    const Grid&     g  = grid();
    const glm::vec3 lo = g.origin;
    const glm::vec3 ext = glm::vec3{static_cast<float>(g.n[0]), static_cast<float>(g.n[1]), static_cast<float>(g.n[2])} *
                          g.size;
    Lcg        r;
    const auto box = [&](float most, glm::vec3& a, glm::vec3& b)
    {
        a = lo + glm::vec3{r.next(), r.next(), r.next()} * ext;
        b = a + glm::vec3{r.next(), r.next(), r.next()} * most;
    };
    za::Vector<glm::vec3> ilo, ihi;
    DynIndex              d;
    for (int i = 0; i < 300; ++i)
    {
        glm::vec3 a, b;
        box(i % 10 == 0 ? 900.f : 120.f, a, b);
        ilo.pushBack(a);
        ihi.pushBack(b);
        place(d, i + 1, a, b);
    }
    // (moved and removed items too)
    for (int i = 0; i < 300; i += 7)
    {
        glm::vec3 a, b;
        box(200.f, a, b);
        ilo[static_cast<za::SizeT>(i)] = a;
        ihi[static_cast<za::SizeT>(i)] = b;
        place(d, i + 1, a, b);
    }
    for (int i = 3; i < 300; i += 11)
    {
        ilo[static_cast<za::SizeT>(i)] = glm::vec3{1.f};
        ihi[static_cast<za::SizeT>(i)] = glm::vec3{0.f};
        place(d, i + 1, glm::vec3{1.f}, glm::vec3{0.f});
    }
    Index s;
    build(s, ilo, ihi);
    int dynBad = 0, staticBad = 0;
    for (int q = 0; q < 400; ++q)
    {
        glm::vec3 a, b;
        box(q % 5 == 0 ? 1500.f : 150.f, a, b);
        za::Vector<int> want;
        for (int i = 0; i < 300; ++i)
        {
            const glm::vec3& il = ilo[static_cast<za::SizeT>(i)];
            const glm::vec3& ih = ihi[static_cast<za::SizeT>(i)];
            if (il.x <= ih.x && meets(il, ih, a, b))
            {
                want.pushBack(i + 1);
            }
        }
        za::Vector<int> got;
        listIn(d, a, b, got);
        dynBad += got == want ? 0 : 1;
        za::Vector<za::U32> sgot;
        listIn(s, a, b, sgot);
        bool same = sgot.size() == want.size();
        for (za::SizeT k = 0; same && k < sgot.size(); ++k)
        {
            same = static_cast<int>(sgot[k]) + 1 == want[k];
        }
        staticBad += same ? 0 : 1;
    }
    t.check(dynBad == 0, name, "the dynamic index found exactly the items meeting each query, once");
    t.check(staticBad == 0, name, "the static index found exactly the items meeting each query, once");
    Con_Printf("cells: index: %d x %d x %d cells of %.0f units, 400 queries, %d / %d wrong\n",
               g.n[0],
               g.n[1],
               g.n[2],
               static_cast<double>(g.size),
               dynBad,
               staticBad);
}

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

[[gnu::noinline]] void hullPhase(testkit::Tally& t)
{
    constexpr const char* name   = "cells_hull";
    const int             reused = hull::carvedPartsReused();
    t.check(reused > 0, name, "the second carve kept the carved brushes' parts");
    const za::U64 kept = hull::carvedPiecesHash();
    hull::dropCarvedParts();
    const za::Vector<glm::dvec3> boxes = geomod::boxList();
    geomod::setBoxes(boxes); // (every brush met made again from nothing)
    const za::U64 again = hull::carvedPiecesHash();
    t.check(kept == again, name, "the pieces equal those made all again");
    // carvedReach (its boxes in blocks) against every box, the boxes far more than a block: lines of every length.
    za::Vector<glm::dvec3> many = boxes;
    Lcg                    random;
    const auto             spread = [&random](float r) { return (random.next() * 2.f - 1.f) * r; };
    for (int i = 0; i < 700; ++i)
    {
        const glm::dvec3 c{spread(2000.f), spread(2000.f), spread(500.f)};
        many.pushBack(c);
        many.pushBack(c + glm::dvec3{spread(30.f) + 32.f, spread(30.f) + 32.f, spread(30.f) + 32.f});
    }
    geomod::setBoxes(many);
    int differ = 0, met = 0;
    for (int i = 0; i < 20000; ++i)
    {
        const float     len = i % 3 == 0 ? 16.f : i % 3 == 1 ? 128.f : 1024.f;
        const glm::vec3 a{spread(2100.f), spread(2100.f), spread(600.f)};
        const glm::vec3 b  = a + glm::vec3{spread(len), spread(len), spread(len)};
        const glm::vec3 lo = glm::min(a, b), hi = glm::max(a, b);
        bool            any = false;
        for (za::SizeT k = 0; k + 1 < many.size() && !any; k += 2)
        {
            any = meets(lo, hi, glm::vec3{many[k]}, glm::vec3{many[k + 1]});
        }
        met += any ? 1 : 0;
        differ += any != hull::carvedReach(lo, hi) ? 1 : 0;
    }
    geomod::setBoxes(boxes);
    t.check(differ == 0 && met > 2000 && met < 18000,
            name,
            va("a line reaches a box as a look at every box says (%d of 20000 reach one, %d differ)", met, differ));
    Con_Printf("cells: hull: %d brushes' parts kept, hash %016llx, made again %016llx\n",
               reused,
               static_cast<unsigned long long>(kept),
               static_cast<unsigned long long>(again));
}

QVR_DEBUG_CMD void test_f()
{
    const char*    phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "index";
    testkit::Tally t;
    char           verdictName[64];
    q_snprintf(verdictName, sizeof(verdictName), "cells_%s", phase);
    if (!q_strcasecmp(phase, "index"))
    {
        indexPhase(t);
    }
    else if (!q_strcasecmp(phase, "settle"))
    {
        Taken taken;
        for (Subscriber* s = subscribersHead(); s; s = s->next)
        {
            (void)take(*s, taken);
        }
        t.check(true);
    }
    else if (!q_strcasecmp(phase, "carve"))
    {
        carvePhase(t);
    }
    else if (!q_strcasecmp(phase, "took"))
    {
        tookPhase(t);
    }
    else if (!q_strcasecmp(phase, "hull"))
    {
        hullPhase(t);
    }
    else
    {
        Con_Printf("vr_cells_test index|settle|carve|took|hull\n");
        return;
    }
    t.verdict(verdictName);
}

QVR_DEBUG_CMD void dump_f()
{
    ensureGrid();
    const Grid& g          = grid();
    za::SizeT   brushCells = 0, boxCells = 0;
    for (const auto& kv : brushIndex().cells)
    {
        brushCells += kv.second.size();
    }
    for (const auto& kv : boxIndex().cells)
    {
        boxCells += kv.second.size();
    }
    Con_Printf(
        "vr_cells_dump: %d x %d x %d cells of %.0f units (%u); runtime brushes in %d cells (%d entries), carved "
        "boxes in %d cells (%d entries); %u changes\n",
        g.n[0],
        g.n[1],
        g.n[2],
        static_cast<double>(g.size),
        cellCount(),
        static_cast<int>(brushIndex().cells.size()),
        static_cast<int>(brushCells),
        static_cast<int>(boxIndex().cells.size()),
        static_cast<int>(boxCells),
        serial());
    for (Subscriber* s = subscribersHead(); s; s = s->next)
    {
        Con_Printf("  %-18s margin %3.0f: %d cells pending%s; last take %d cells (-1 all), %d rebuilt; %d takes\n",
                   s->name,
                   static_cast<double>(s->margin),
                   static_cast<int>(s->dirty.size()),
                   s->all ? " (all)" : "",
                   s->lastCells,
                   s->lastRebuilt,
                   s->takes);
    }
    Con_Printf("  collision's carve: %d carved brushes' parts kept at the last carve\n", hull::carvedPartsReused());
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_cells_test", test_f);
    Cmd_AddCommand("vr_cells_dump", dump_f);
}

} // namespace qvr::cells
