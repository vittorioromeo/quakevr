// vr_worldcells.hpp -- the world's cells (worldcells; DEFORMATION.md "World cells"): one spatial index for the map,
// shared by the modules that used to walk every world surface, brush, runtime brush or carved box. The map's box is
// cut into cubes of `cellSize` units (128; 256 on a map that would have over 2^18 of them), a point or box outside it
// clamped to its border cells, so every query and every item meet in the same clamped cells.
//
// - Static indexes (Index): any list of items with bounds, made once (a module's own table: geomod's usable surfaces,
//   the world's solid brushes), read-only after, from any thread.
// - Dynamic indexes (DynIndex): items by id that come, move and go (the runtime brushes, the carved boxes), main thread.
// - Changes: every change to the carved world (a box made, a runtime brush made, changed or removed) names the cells
//   its old and new bounds touch; each Subscriber has its own dirty cells (grown by its margin) and takes them when it
//   updates (the grass, moss and webs over the carve, the map lights' cached shadows). A new world, or the boxes taken
//   away all at once (a load, a replica's rollback), marks every cell.
// With no carve (vr_geomod 0, no runtime brushes) nothing is built and no change comes: no cost.
#pragma once

#include <glm/vec3.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"

namespace qvr::cells
{

// The grid of the current world (the server's, else the client's): made at the first use on a world.
struct Grid
{
    const void* world{nullptr};
    glm::vec3   origin{0.f};
    float       size{128.f};
    int         n[3]{1, 1, 1};
    za::U32     made{0}; // grids made so far (an index made on another, at the same address, is stale)
};
[[nodiscard]] const Grid& grid();
[[nodiscard]] za::U32     cellCount();
// The clamped cell range lo..hi meets (inclusive).
void                  range(const glm::vec3& lo, const glm::vec3& hi, int (&a)[3], int (&b)[3]);
[[nodiscard]] za::U32 cellIndex(int x, int y, int z);
void                  cellBounds(za::U32 cell, glm::vec3& lo, glm::vec3& hi);

// A static index: items 0..n-1 with their bounds, in the cells their bounds meet (CSR).
struct Index
{
    const void*           world{nullptr}; // the grid's world it was made on
    za::U32               made{0};        // ... and that grid's Grid::made
    za::Vector<za::U32>   first;          // per cell, its first item in `items`; one more at the end
    za::Vector<za::U32>   items;
    za::Vector<glm::vec3> lo, hi; // per item
    [[nodiscard]] bool    valid() const;
};
[[nodiscard]] za::SizeT heldBytes(const Index& index);
// Made from the items' bounds (any thread, the grid made first on the main thread: ensureGrid).
void build(Index& out, const za::Vector<glm::vec3>& lo, const za::Vector<glm::vec3>& hi);
// Each item whose bounds meet lo..hi, once (in no particular order).
void forEachIn(const Index& idx, const glm::vec3& lo, const glm::vec3& hi, za::FunctionRef<void(za::U32)> f);
// The same, as a sorted list (the items' own order: results that depend on the order stay the same).
void listIn(const Index& idx, const glm::vec3& lo, const glm::vec3& hi, za::Vector<za::U32>& out);
// The grid made for the current world, if not yet (main thread).
void ensureGrid();

// A dynamic index: items by id (> 0) with bounds, each in the cells they meet. Main thread.
struct DynIndex
{
    ankerl::unordered_dense::map<za::U32, za::Vector<int>> cells;  // cell -> ids
    za::Vector<glm::vec3>                                  lo, hi; // by id (lo.x > hi.x: not in)
    za::Vector<int>                                        always; // ids with no bounds (met by every query)
    const void*                                            world{nullptr};
};
// Item `id` now at lo..hi (lo.x > hi.x: gone; `unbounded`: met everywhere).
void place(DynIndex& d, int id, const glm::vec3& lo, const glm::vec3& hi, bool unbounded = false);
void clear(DynIndex& d);
// Each id whose bounds meet lo..hi, once (unordered).
void forEachIn(const DynIndex& d, const glm::vec3& lo, const glm::vec3& hi, za::FunctionRef<void(int)> f);
// Same candidates, stopping as soon as one matches (e.g. a brush blocks a light ray).
[[nodiscard]] bool anyIn(const DynIndex& d, const glm::vec3& lo, const glm::vec3& hi, za::FunctionRef<bool(int)> matches);
// The same, sorted ascending (the registry's order).
void listIn(const DynIndex& d, const glm::vec3& lo, const glm::vec3& hi, za::Vector<int>& out);

// The runtime brushes (vr_brushes.cpp keeps it) and the carved boxes (vr_geomod.cpp, by box number + 1).
[[nodiscard]] DynIndex& brushIndex();
[[nodiscard]] DynIndex& boxIndex();

// What changed.
enum Kind : za::U32
{
    KindBox   = 1u << 0, // a carved box made
    KindBrush = 1u << 1, // a runtime brush made, changed or removed
};

// A module's view of the changes: the cells that changed since it last took them, grown by `margin` units.
struct Subscriber
{
    Subscriber(const char* name, za::U32 kinds, float margin);
    Subscriber(const Subscriber&)            = delete;
    Subscriber& operator=(const Subscriber&) = delete;

    const char*         name;
    za::U32             kinds;
    float               margin;
    Subscriber*         next{nullptr};
    za::Vector<za::U32> dirty; // the cells (unsorted, each once)
    za::Vector<za::U8>  mark;  // per cell: in `dirty`
    // ... and the changes' own bounds (lo, hi pairs, grown by `margin`), those that meet joined: a change is often far
    // smaller than its cells.
    za::Vector<glm::vec3> boxes;
    bool                  all{false};
    // vr_cells_dump: the last take's cells (all: -1) and the items its module rebuilt for them.
    int lastCells{0}, lastRebuilt{0}, takes{0};
};

// The cells a subscriber takes (and clears): `all` (every cell) or the list.
struct Taken
{
    bool                  all{false};
    za::Vector<za::U32>   cells;
    za::Vector<glm::vec3> boxes; // Subscriber::boxes
    [[nodiscard]] bool    any() const
    {
        return all || !cells.empty();
    }
    // Whether lo..hi meets one of the changes (`boxes`).
    [[nodiscard]] bool meets(const glm::vec3& lo, const glm::vec3& hi) const;
};
bool take(Subscriber& s, Taken& out);
// The module's own count of the items it rebuilt for its last take (vr_cells_dump, the cells test).
void noteRebuilt(Subscriber& s, int items);

// A change at lo..hi (its old and new places: call for each), every subscriber of `kind` told.
void changed(const glm::vec3& lo, const glm::vec3& hi, Kind kind);
// Every cell changed (a world's boxes set at once: a load, a replica's rollback, a reset).
void changedAll();
// Counts every change (the subscribers' cheap "anything?" test).
[[nodiscard]] za::U32 serial();

// The subscribers (newest first; vr_cells_dump, the test).
[[nodiscard]] Subscriber* subscribersHead();

// vr_cells_dump, vr_cells_test (vr_worldcells_test.cpp).
void registerCommands();

} // namespace qvr::cells
