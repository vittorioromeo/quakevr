// vr_geomod_net.hpp -- the carved world in multiplayer (Path 3 stage D, docs/vr-port/DEFORMATION.md): each edit of the
// carved world on a server (a promote, a cut, a crater's merge: vr_geomod.cpp, vr_deform.cpp, vr_blastcarve.cpp) is
// recorded with what makes it -- its box, its polyhedron's facets, its region -- the ids of the world pieces it made
// and a checksum of them (and of those it removed). Each remote client that replays (it asks at its signon:
// "vr_geomod_replica") gets every record in order, reliable (QVR_SVC_GEOMOD; a late joiner the map's whole history
// first) and makes the same edit on its own copy of the map: its own pieces (runtime brushes without entities, drawn
// here), the renderer's discard boxes, the openings' PVS and the carved collision its prediction meets. The server sends
// it no world piece as an entity (each was sent every frame). A replay whose checksum is not the server's is undone, said
// on the console, and that edit's pieces asked for and taken as they are (the edits after it wait); a saved game's pieces
// (no record made them) are sent as they are. A crater's rubble is thrown by each client from its cut's record.

#pragma once

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "q_types.h"
#include "progs.h"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"

namespace qvr::geomodnet
{

#if !defined(QVR_CLIENT_TU) && !defined(QVR_SHARED_TU)
// Around one edit of the carved world on a server with room for others: the brushes it makes and removes kept
// (brushes::Journal); promote / cut / merge record it, when it changed the world's pieces (a promote always: its box).
// Off on a remote client (its replay keeps its own journal), in single player and inside another.
class Recorder
{
public:
    Recorder();
    ~Recorder();
    Recorder(const Recorder&)            = delete;
    Recorder& operator=(const Recorder&) = delete;
    // The brushes made before, over frames (geomodperf3: geomod::advance), in `made`.
    void promote(const glm::dvec3& lo, const glm::dvec3& hi, const brushes::Journal& made);
    void cut(const deform::Carve& s, const za::Vector<deform::FacetPlane>& facets);
    // carvefast6: a crater's cut whose pieces were merged with it (blastcarve's settled cut): one record, one replay.
    void cutMerge(const deform::Carve& s, const za::Vector<deform::FacetPlane>& facets);
    void merge(const glm::dvec3& lo, const glm::dvec3& hi);
    // floodsync: world pieces made by no edit of the carved world (the obsidian a flood sets): sent as they are.
    void pieces();

private:
    brushes::Journal j;
    bool             on{false};
};

// The rubble a crater's cut throws (vr_rubble.cpp's spawn's), kept with the last cut recorded: each remote client
// throws it (its own settings: amount, on or off). `drill`: a drill's hole's piece (drillfx): its burst instead
// (vr_drillfx.hpp carved, at the sphere's centre `at`).
void noteRubble(const char* texture, const glm::vec3& at, const glm::vec3& normal, float radius, za::U32 seed, bool drill = false);
// A saved game's carved world back (vr_geomod.cpp restoreAfterLoad): its boxes and pieces recorded as they are.
void noteLoaded();

// Once a server frame (VR_ServerFrameEnd): the records each replaying client has not had written to its reliable
// message (as much as fits; a late joiner's history over a few frames).
void serverFrame();
// The brushes a carve on this server may leave the map with: its own room, or the least of the clients' that replay
// (a Quest's budget is smaller than a PC's).
[[nodiscard]] int carveRoom();
// Whether entity `ent` is a world piece not sent to client slot `slot` (it replays the carves).
[[nodiscard]] bool hiddenFrom(const edict_t* ent, int slot);

#endif
#if !defined(QVR_SERVER_TU) && !defined(QVR_SHARED_TU)
// Client: QVR_SVC_GEOMOD; the ask at the signon; the replica's pieces drawn (each frame, with the scene's entities).
void parse();
void ask();
void addToScene();
// Client prediction (vr_predict.cpp): a remote client's box (`mins`..`maxs`; zero: a point) from `start` to `end` in
// its replica of the carved world -- the map less the promoted brushes inside the boxes, and the pieces -- into
// `trace`; false (trace untouched) when it reaches no carved box (or this is the server: SV_Move has it).
bool clientTrace(const float* start, const float* mins, const float* maxs, const float* end, trace_t& trace);
#endif
// The same on either side (geomodcltrace: the client's own traces, vr_trace.cpp): the carved world as this game has it,
// the server's on the host, a remote client's replica (not with `vr_geomod_net predict 0`: the test's red run). One
// test without a carve. Main thread, or the pool while the main thread waits (a parallelFor's lines).
bool worldTrace(const float* start, const float* mins, const float* maxs, const float* end, trace_t& trace);
// (questbugs) Whether worldTrace meets the world's pieces (their groups' entities need no trace of their own): not with
// `vr_geomod_net predict 0` on a remote client.
[[nodiscard]] bool worldTraceMeetsPieces();

// slopegrip: whether a player may stand on the steep face his box met (`origin` where it stopped, `normal` the
// face's), or climb it as a step: VR_GRIP_* (vr_api_phys.h). Only a face a carve made: just out of it the map as
// compiled (`world`'s hull 0) is solid, and a promoted box holds the place. The map's own slopes never: just out of
// those the map was open. The same answer on the server and in a client's prediction. One test without a carve.
[[nodiscard]] int carvedGround(const ::qmodel_s* world, const float* origin, const float* mins, const float* maxs, const float* normal);

// ... A step up that came down on a carved face too steep to stand on (`now`; the step began at `from`, moving along
// `vel`): kept if ground he can stand on lies within carvedReach ahead, no higher than a step over `from`. In a crease
// between a hole's faces he has lost his speed: a step takes him half a unit on, never past the face to its top. Not a
// ladder: each step needs that ground, so a wall higher than a step stays one. `trace(start, end)` is his box's,
// `stands(trace)` whether he may stand on what it met.
inline constexpr float carvedReach = 12.f;
template <typename TTrace, typename TStands>
[[nodiscard]] bool carvedStepKept(const float* from, const float* now, const float* vel, float stepsize, TTrace&& trace, TStands&& stands)
{
    const glm::vec2 way{vel[0], vel[1]};
    const float     speed = glm::length(way);
    if (speed < 1.f || now[2] <= from[2])
    {
        return false;
    }
    const glm::vec2 on = way * (carvedReach / speed);
    const float     top[3]{now[0], now[1], from[2] + stepsize}, ahead[3]{now[0] + on.x, now[1] + on.y, top[2]};
    const trace_t   level = trace(top, ahead);
    if (level.startsolid || level.fraction <= 0.f)
    {
        return false;
    }
    const float   under[3]{level.endpos[0], level.endpos[1], from[2]};
    const trace_t floor = trace(level.endpos, under);
    return floor.fraction < 1.f && floor.endpos[2] > now[2] && stands(floor);
}
// ... Whether a move got nowhere (held between a hole's faces, off the ground): he may step up from there.
[[nodiscard]] inline bool carvedWedged(const float* from, const float* now, const float* vel)
{
    return vel[2] <= 0.f && glm::distance(glm::vec3{from[0], from[1], from[2]}, glm::vec3{now[0], now[1], now[2]}) < 0.1f;
}

void registerCommands(); // vr_geomod_net (hash, stats, mismatch: the multiplayer test's), vr_geomod_replica, vr_geomod_resend

} // namespace qvr::geomodnet
