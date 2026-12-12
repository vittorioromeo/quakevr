// vr_carveislands.hpp -- carved pieces left hanging in the air (carveislands; his flat test 2026-12-12: "Destroying
// geometry can sometimes leave tiny floating brushes, especially when drilling ... detected and destroyed or turned
// into physical debris, within reason -- it needs to be efficient and performant").
//
// A crater's or a bore's cut (vr_blastcarve.cpp's settled cut) looks at what it leaves before it is made: the world
// pieces round the cut are in memory already (the merge's list: every world piece meeting the cut's bounds and 16
// units), so nothing else of the map is read. From each piece the cut made (a seed: it touches the hole) the pieces
// are followed through their faces' contact (two faces on one plane, facing each other, their common part with area)
// until one is held:
//   - a piece that is not the breakable world's (the bedrock, a reinforced core, a static brush entity's);
//   - a piece reaching the list's box's border (its neighbours may not be listed: the budget -- nothing wider than
//     the cut and 32 units is ever taken for an island);
//   - a piece against the world not promoted: a point just out of one of its axial faces (a promoted box's side) that
//     is solid in the map as compiled and in no promoted box (or the sky's).
// A group that ends without one is an island: it hangs in the air. It goes when the carve made it so and its volume
// is within vr_geomod_island_max: its pieces are never made (the cut's own) or removed with the cut's chunks (the
// others), in the cut's one commit. The carve made it so when, before the cut, it held to something held: the world
// before the cut is the pieces and the parts the cut took (each chunk's part inside the shape), and through those
// parts the island reaches a held piece, or an island too big to go. Something that hung in the air before the carve
// (the map author's floating boards: vrstart's bridge planks) is left as it is, and so is an island past the size; a
// sliver (under a unit cubed) goes either way (a flake a cut left, held by less than a contact: no author's board).
//
// Pure data, any thread (the cut's pool job) from `World`, which the main thread takes at the gather. The same on a
// server and on a remote client replaying the cut (the same list, the same boxes, the same map): no record of its own.
#pragma once

#include <glm/vec3.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"

struct qmodel_s; // (gl_model.h)

namespace qvr::carveislands
{

// What the solve reads of the world beside the pieces: the box whose world pieces are all listed, the map as compiled
// and the promoted boxes that meet the box (lo, hi pairs).
struct World
{
    ::qmodel_s*            model{nullptr};
    glm::dvec3             lo{0.0}, hi{0.0};
    za::Vector<glm::dvec3> boxes;
};
// Main thread: `out` for the world pieces meeting lo..hi (the map carved here: hull::carvedWorldModel).
void snapshot(const glm::dvec3& lo, const glm::dvec3& hi, World& out);

struct Piece
{
    const brushes::Brush* brush{nullptr};
    glm::dvec3            lo{0.0}, hi{0.0}; // its bounds
    bool                  seed{false};      // one of the cut's own, or grown from one: it touches the hole
    // ... the chunk it is a part of (its index; -1: none): before the cut it was one with it. A piece merged of
    // several chunks' parts names one, and find's `chunkPairs` the others with it.
    int chunk{-1};
    // find's: the island that goes it is part of (Found::volumes' index; -1: none); then its own volume, its middle
    // and its biggest face's texture (its debris)
    int        island{-1};
    double     volume{0.0};
    glm::dvec3 centre{0.0};
    char       texture[16]{};
};

struct Found
{
    za::Vector<double> volumes;   // the islands that go: each one's volume
    int                pieces{0}; // ... their pieces
    int                left{0};   // islands left: past the size, or hanging before the carve
    // every island found, taken or left: its volume, pieces and first piece's middle (the test's, `developer`'s lines)
    struct Note
    {
        double     volume{0.0};
        int        pieces{0};
        bool       taken{false};
        glm::dvec3 at{0.0};
    };
    za::Vector<Note> notes;
};

// The islands among `pieces` (every world piece meeting w.lo..w.hi, as the cut leaves them), each piece of one that
// goes marked; none past `maxVolume` (units cubed). `chunks`: the brushes the cut reached as they were, `facets` its
// shape (what it took of each: read only when there is an island); `chunkPairs`: chunks, two by two, with a part each
// in one piece.
Found find(za::Vector<Piece>&                    pieces,
           const za::Vector<brushes::Brush>&     chunks,
           const za::Vector<deform::FacetPlane>& facets,
           const za::Vector<int>&                chunkPairs,
           const World&                          w,
           double                                maxVolume);

} // namespace qvr::carveislands
