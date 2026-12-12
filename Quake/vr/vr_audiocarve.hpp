// vr_audiocarve.hpp -- the carved world in the acoustics' scene (geomodaudio; vr_geomod.hpp, vr_audiosim.hpp): a sound
// heard through a blown wall, and the room's response (the reverb) the opened room's. The scene's world is the map's
// faces as compiled (one mesh, made at the map's load); a carve promotes the world in a box to runtime brushes (the
// pieces, with the crater cut in them), which the scene left out, and its faces there stayed. From a map's first carve
// on, the world is in cells (cubes of `cellSize` units, the map's faces cut along them): the cells a carve's boxes or
// pieces touch are taken out of the rest (the base, in regions of regionCells^3 cells: a part each) and each made as a
// part of its own (its faces less the boxes, and the pieces' faces in it); a later carve makes again only the cells it
// touches (a region of the base again only when one of its cells is taken out of it the first time). The parts are made
// on the job pool (Simulation::buildParts) and put in the scene at a frame's update with no simulation running. Main
// thread. The carved static brush entities (func_wall, geomodents) stay as compiled here (their submodels' instances).
#pragma once

#include <glm/vec3.hpp>
#include "gl_model.h"
#include "vr_audiosim.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::audio
{

class CarvedWorld
{
public:
    static constexpr double cellSize = 256.0; // units
    // A base region: this many cells each way (16384 units: one on most maps; Phonon's scene tests its meshes in turn,
    // 40 regions on e1m1 cost the room's response 10x, so few and big; a region made again is the pool's ~20 ms).
    static constexpr int regionCells = 64;

    CarvedWorld()                              = default;
    CarvedWorld(const CarvedWorld&)            = delete;
    CarvedWorld& operator=(const CarvedWorld&) = delete;

    // Each frame, after the scene's own check (a new map): when the carved world changed (its boxes, its pieces), the
    // cells it touched made again (one build at a time: a change during one is taken at the next frame after it). No
    // carve on the map: nothing (the map's own world mesh, as ever).
    void frame(Simulation& sim, const qmodel_t* world, float unitsPerMetre);
    // A new map or units, or the scene dropped: the pending build waited for, everything forgotten.
    void reset(Simulation& sim);
    // At a map's start, when its world can be carved (vr_geomod on): the map's faces copied for the cells' split
    // (after reset). In the first carve's frame the copy was that frame's hitch (questr29b: vrstart's 147456
    // triangles, 6 ms on a PC, 9-20 ms on a Quest 3 in every first rocket or grenade). Not called (carving turned on
    // later, a saved game's boxes): the first carve's frame copies, as before.
    void prepare(const qmodel_t* world);
    // The carved cells in the base's mesh (every change makes all of it again: more of the pool's time, a mesh less
    // for each ray to test). vr_geomodaudio_test's A/B: off in the game.
    bool oneMesh{false};

    struct Stats
    {
        int    cells{0};       // the grid's
        int    detached{0};    // taken out of the base: parts of their own
        int    worldTris{0};   // the map's faces' triangles, cut along the cells
        int    lastCells{0};   // the last change's cells made again
        int    lastRegions{0}; // ... and the base's regions
        double gatherMs{0.0};  // ... its main thread's part (the boxes and pieces looked at, the pieces' faces taken)
        int    changes{0};     // the changes built since the map's first carve
    };
    [[nodiscard]] const Stats& stats() const
    {
        return st;
    }

private:
    struct Tri
    {
        glm::vec3 p[3]; // Quake's units, wound to face the level
        za::U8    material{0};
    };
    struct PiecePoly // a piece's face (Quake's units), wound to face out
    {
        int       first{0}, count{0};
        za::U8    material{0};
        glm::vec3 lo{0.f}, hi{0.f};
    };
    // What a build reads (the pool's): written by the main thread only while no build is pending.
    struct Request
    {
        bool                   split{false}; // the map's faces cut into the cells first (the first carve's)
        za::Vector<za::U8>     regions;      // the base's made again (by region)
        za::Vector<int>        cells;        // made again
        za::Vector<glm::dvec3> boxes;        // all of them (lo, hi pairs)
        za::Vector<za::U8>     detached;
        za::Vector<glm::vec3>  piecePoints;
        za::Vector<PiecePoly>  piecePolys;
        float                  upm{1.f};
        bool                   oneMesh{false};
    };

    static void make(void* user, za::Vector<Simulation::Part>& out);
    // The base's regions: a cell's, their count, a region's part's key (the cells' are 1 + the cell's number).
    [[nodiscard]] int regionDim(int k) const
    {
        return (dims[k] + regionCells - 1) / regionCells;
    }
    [[nodiscard]] int regionOf(int c) const
    {
        const int x = c % dims[0], y = (c / dims[0]) % dims[1], z = c / (dims[0] * dims[1]);
        return x / regionCells + regionDim(0) * (y / regionCells + regionDim(1) * (z / regionCells));
    }
    [[nodiscard]] int regionCount() const
    {
        return regionDim(0) * regionDim(1) * regionDim(2);
    }
    [[nodiscard]] static int regionKey(int g)
    {
        return -(g + 1);
    }
    static constexpr int cellsKey = 1; // the carved cells' part: all of them in one mesh
    void                 splitWorld();
    void                 cellBounds(int c, glm::dvec3& lo, glm::dvec3& hi) const;
    void                 cellRange(const glm::dvec3& lo, const glm::dvec3& hi, int (&a)[3], int (&b)[3]) const;
    void                 copyWorld(const qmodel_t* world);
    void                 copyOnce(const qmodel_t* world);
    void                 restart(Simulation& sim); // (reset, the map's copied faces kept)

    const qmodel_t* world{nullptr};
    float           upm{0.f};
    unsigned        epoch{0}; // the scene's (Simulation::epoch) the parts are for
    unsigned        geoVersion{0};
    za::U32         editSerial{0};
    bool            started{false};  // the map's first carve seen (the cells' state set, the split asked for)
    const qmodel_t* copied{nullptr}; // the map whose faces and grid are below (prepare)

    // The map's faces (Quake's units), copied at its start (prepare); cut into the cells by the first build.
    za::Vector<glm::vec3>       facePoints;
    za::Vector<PiecePoly>       faces;
    za::Vector<za::Vector<Tri>> cellTris; // the map's triangles cut along the cells (a carved cell's)
    struct WholeTri
    {
        Tri     t;
        za::I16 lo[3], hi[3]; // the cells it is in
    };
    za::Vector<WholeTri> wholeTris; // the map's triangles as they are (the base's)
    za::Vector<Mesh>     cellMade;  // the pool's: each carved cell's faces as last made (less the boxes, the
                                    // pieces' in it), in the Steam Audio frame
    int        splitTris{0};        // (the build's: read by the main thread only with none pending)
    glm::dvec3 origin{0.0};
    int        dims[3]{0, 0, 0};

    za::Vector<za::U8>     detached;  // by cell
    za::Vector<za::U64>    pieceHash; // by cell: its pieces' ids and revisions
    za::Vector<glm::dvec3> boxesSeen; // the boxes built for
    Request                req;
    Stats                  st;
};

// vr_geomodaudio_test (vr_audiocarve_test.cpp; Misc/quakevr/geomodaudio_test.sh).
void carveTest_f();

} // namespace qvr::audio
