// vr_carveislands.hpp -- carved pieces left hanging in the air (carveislands; his flat test 2026-12-12: "Destroying
// geometry can sometimes leave tiny floating brushes, especially when drilling ... detected and destroyed or turned
// into physical debris, within reason -- it needs to be efficient and performant").
//
// A crater's or a bore's cut (vr_blastcarve.cpp's settled cut) looks at what it leaves before it is made: the world
// pieces round the cut are in memory already (the merge's list: every world piece meeting the cut's bounds and 16
// units, and for this search alone those 32 units past there: carvebits), so nothing else of the map is read.
// What stands is followed through the pieces' contacts (two faces on one plane, facing each other, their common part
// with area) from those held:
//   - a piece that is not the breakable world's (the bedrock, a reinforced core, a static brush entity's);
//   - a piece whose neighbours are not all listed (Piece::open: one reaching 48 units past the cut's bounds: the budget
//     -- something much wider than the cut is never taken for an island);
//   - a piece against the world not promoted: a point just out of one of its axial faces (a promoted box's side) that
//     is solid in the map as compiled and in no promoted box (or the sky's).
// A contact of a square unit carries whatever is on it; less (a hair) only what it is big enough for (carvebits: a
// twentieth of a cube's face of the same volume), so a piece on a sliver's edge is loose. What nothing carries is an
// island: it hangs in the air. Every piece of the list is asked, not only the cut's own (carvebits, his save of
// 2026-12-12: a piece whose neighbours a cut took whole touches none of the cut's pieces, and was left hanging).
//
// An island goes when its volume is within vr_geomod_island_max and the map's author did not hang it there: the map as
// compiled had at least four times its volume in one there (followed through the compiled brushes from the island, a
// brush or two as a rule). His floating boards (vrstart's bridge planks) stay, a bite out of one too; the crumbs of one
// go. It asks nothing of how the island came to hang, so what an earlier carve missed goes with the next one near it,
// and what a saved game holds when it is loaded (dropLoaded). Its pieces are never made (the cut's own) or removed with
// the cut's chunks (the others), in the cut's one commit.
//
// Pure data, any thread (the cut's pool job) from `World`, which the main thread takes at the gather. The same on a
// server and on a remote client replaying the cut (the same list, the same boxes, the same map): no record of its own.
#pragma once

#include <glm/vec3.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_brushes.hpp"

struct qmodel_s; // (gl_model.h)

namespace qvr::carveislands
{

// What the solve reads of the world beside the pieces: the map as compiled and the promoted boxes near them (lo, hi
// pairs).
struct World
{
    ::qmodel_s*            model{nullptr};
    za::Vector<glm::dvec3> boxes;
};
// Main thread: `out` for pieces in lo..hi (the map carved here: hull::carvedWorldModel).
void snapshot(const glm::dvec3& lo, const glm::dvec3& hi, World& out);

struct Piece
{
    const brushes::Brush* brush{nullptr};
    glm::dvec3            lo{0.0}, hi{0.0}; // its bounds
    bool                  open{false};      // a neighbour of it may not be listed: taken for held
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
    int                left{0};   // islands left: past the size, or the map author's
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

// The islands among `pieces` (the world's pieces as the cut leaves them), each piece of one that goes marked; none past
// `maxVolume` (units cubed).
Found find(za::Vector<Piece>& pieces, const World& w, double maxVolume);

// The islands in all of the carved world as it is (no cut's box), and the ids of the pieces that go. Main thread.
Found findAll(double maxVolume, za::Vector<int>& gone);
// A saved game's carved world, its pieces and boxes back (geomod::restoreAfterLoad): the islands in all of it (the same
// rule) removed, how many pieces. Main thread, a server's, before any client has the pieces: a remote client gets them
// as they are then.
int dropLoaded(double maxVolume);

// What holds every piece (the test's audit of a whole map's pieces, and nothing else's: every pair is asked): two
// pieces and their contact's area, or (b -1) a piece's with the world not promoted. Each piece measured.
struct Contact
{
    int    a{0}, b{-1};
    double area{0.0};
};
void contacts(za::Vector<Piece>& pieces, const World& w, za::Vector<Contact>& out);

} // namespace qvr::carveislands
