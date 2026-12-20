// vr_worldrelight.hpp -- the world's own light round a carve made again in the game (geomodrelight; DEFORMATION.md
// "M2"): the map's compiled lightmap on the surfaces near a crater changed by what the carve changed. Each surface's
// luxels get the map's lights' and the sun's direct light through the carved world (and the runtime brushes) less the
// same through the compiled world (brushlight::carveDelta: the bake's own lights, falloffs and luxel placement), added
// to its compiled samples -- light through a blasted wall into a dark room, a shadow gone or new -- while the rest of
// the compiled light (bounce, glowing textures, a relit map's extras) stays as it was.
//
// - Which surfaces: the cells a carve changed (cells::Subscriber, grown by vr_brush_bake_reach), their world surfaces
//   (brushlight::worldSurfaces) within that reach of a carved box, sorted by their distance to the nearest box: the
//   crater's own walls first, outwards after.
// - Work: small jobs on the pool (vr_brush_bake_world_faces surfaces each, up to vr_brush_bake_workers at once, each a
//   slice of vr_brush_bake_ms a frame), stopped with the bake (brushlight::sync) before anything they read changes;
//   started after the frame's bake queueing (vr_brushes.cpp frame) and left running beside the bake's own slices
//   (brushlight::run stops only those).
// - Shown: a finished surface's samples written (models and the brush bake's fill read them), its lightmap rectangle
//   faded from what it showed to the new light over vr_brush_bake_world_fade seconds (vr_brush_bake_world_steps
//   uploads, at most vr_brush_bake_world_uploads rectangles a frame).
// - Each side lights its own copy (a remote client its replica's craters: the same inputs, the same light); a loaded
//   game's craters (every cell changed) relight the same way. A surface no longer near a crater, or vr_brush_bake_world
//   0, goes back to its compiled light (faded).
#pragma once

#include <glm/vec3.hpp>

#include "Zancle/Base/IntTypes.hpp"

namespace qvr::worldrelight
{

// Once a frame, the bake stopped (vr_brushes.cpp frame, after brushlight::sync): the carve's changes taken, the
// surfaces near them queued nearest first, the finished jobs' light written and faded in, the next slices started.
void frame();
// The pool's slices stopped and waited for (brushlight::sync calls it: before anything they read changes).
void sync();
// carvefast5: ... within a bound (jobs::deadlineIn's nanoseconds; brushlight::trySync's half): false if a slice is
// still running then, its stop left asked.
[[nodiscard]] bool trySync(za::I64 deadlineNs);
// carvefast3: the changes of surfaces' samples so far (a count), the count at surface `item`'s last change (0: as
// compiled since the map began), and whether no surface is queued or being lit -- what a brush's bake that read a
// surface's light is held against (vr_brushes.cpp frame: a surface changed after the bake was queued: baked again).
[[nodiscard]] za::U32 changes();
[[nodiscard]] za::U32 changedAt(int item);
[[nodiscard]] bool    settled();

struct Stats
{
    int    queued{0}, batches{0}, fading{0}, relit{0};  // now: queued surfaces, jobs, fading, changed from compiled
    int    faces{0}, changed{0}, traces{0}, uploads{0}; // since the reset: surfaces done, of them changed; traces
    double poolMs{0.0};                                 // ... the slices' time
    double mainMsWorst{0.0}, mainMsLast{0.0};           // the main thread's frame() (its worst since the reset)
    double partMsWorst[7]{}; // ... each part's worst: the wait for the slices, the lights switched, gather, the rebakes
                             // asked for, hand-over, fades, the starts
    int     frames{0}, overBudget{0};      // ... the frames it worked in, those over 0.5 ms (the budget)
    double  firstAt{-1.0}, doneAt{-1.0};   // realtime: the first request, the last surface shown whole
    int     firstFrame{-1}, doneFrame{-1}; // ... their host frames
    za::U32 requests{0};
    double  lastChangeAt{-1.0};  // realtime: the last changed surface's light computed (its fade begun)
    int     lastChangeFrame{-1}; // ... its host frame
};
[[nodiscard]] const Stats& stats();
void                       resetStats();
// Nothing queued, running or fading.
[[nodiscard]] bool idle();
// perfnight_pc2: the fading surfaces' lightmap rectangles (x, y, w, h; up to `cap` written): their count.
int fadingRects(int* rects, int cap);
// A hash of the changed surfaces' samples (the tests: the same light after a load, on another side).
[[nodiscard]] za::U64 hash();
// The world surface holding p (within 1 unit, facing `normal`): its first style's light there now and as compiled
// (lightmap bytes, its nearest luxel) and what the lightmap texture shows there (`style`, given: that first style);
// false: none.
bool probe(const glm::vec3& p, const glm::vec3& normal, glm::vec3& now, glm::vec3& compiled, glm::vec3& shown, int* style = nullptr);

// vr_brush_bake_world_info, vr_worldrelight_test (vr_worldrelight_test.cpp: registerTestCommands).
void registerCommands();
void registerTestCommands();

} // namespace qvr::worldrelight
