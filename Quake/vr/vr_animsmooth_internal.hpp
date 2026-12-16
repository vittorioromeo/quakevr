#pragma once

// vr_animsmooth_internal.hpp -- what vr_animsmooth.cpp (see vr_animsmooth.hpp) shares with its diagnostics,
// vr_animsmooth_diag.cpp. The shared pose math is in vr_anim_geometry.hpp.

#include "vr_client_metrics.hpp"
#include "vr_anim_geometry.hpp"
#include "vr_hitreact.hpp"
#include "q_defs.h"
#include "render.h"
#include "gl_model.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "vr_mdldequant.hpp"
#include "vr_mem.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

#include <glm/fwd.hpp>


namespace qvr::animsmooth::detail
{

// vr_anim_smooth_pin: an entity drawn between two frames at a fixed blend (the comparison strips: archive/ROUND22.md),
// its spline's other two keys given or by the names. The renderer's thread.
struct Pin
{
    int   ent{-1};
    int   frame[4]{0, 0, 0, 0};
    float blend{0.f};
};

// vr_anim_smooth_trace: one entity's drawn shape followed frame by frame (in its model's space: its animation alone),
// how much each vertex's speed changes from frame to frame (the second difference, units), for r_lerpmodels 1 and 3 to
// compare (vr_fixed_frames 1: even frames). The renderer's thread.
struct Trace
{
    int                   ent{-1};
    int                   framesLeft{0};
    double                lastTime{-1.0};
    int                   filled{0};
    za::Vector<glm::vec3> now, prev, prev2;
    za::Vector<float>     accel; // per frame: the vertices' mean
    za::Vector<float>     peak;  // ... their most
    float joltLog{0.f}; // > 0: each frame one vertex's change passes, printed with the keys of it and the two before
    struct Keys
    {
        double time{0.0};
        int    frame{-1};
        int    poses[4]{-1, -1, -1, -1};
        float  blend{0.f};
        float  w[4]{0.f, 0.f, 0.f, 0.f};
    };
    Keys keys[3]; // [0] this frame's, [1] the one before, [2] ...
};
[[nodiscard]] inline za::SizeT heldBytes(const Trace& t) // (vr_mem.hpp)
{
    return mem::heldBytes(t.now) + mem::heldBytes(t.prev) + mem::heldBytes(t.prev2) + mem::heldBytes(t.accel) +
           mem::heldBytes(t.peak);
}

// animsmooth::captureDraws (vr_drawnlerp_watch): one entity's shader inputs as VR_AnimSmooth last handed them to the
// draw (the first view's), for capturedPoints: the GPU's drawing of it replayed on the CPU from what was uploaded.
struct Capture
{
    const entity_t*       ent{nullptr};
    const qmodel_t*       model{nullptr};
    double                time{-1.0}; // the client time it was drawn at (-1: none yet)
    int                   on{0};      // VR_AnimSmooth's result (0: Quake's blend of pose1 and pose2)
    int                   pose1{0}, pose2{0};
    float                 blend{0.f};
    int                   smooth[4]{0, 0, 0, 0}; // its instance's Smooth (poses 0 and 3, its rows' offsets) and SmoothW
    float                 weights[4]{0.f, 0.f, 0.f, 0.f};
    za::Vector<glm::vec4> rows; // the channel's rows as uploaded (its own at smooth[2], smooth[3])
};
[[nodiscard]] inline za::SizeT heldBytes(const Capture& c) // (vr_mem.hpp)
{
    return mem::heldBytes(c.rows);
}

// All name an entity by its number or address: off at a map change (another map's entity has it).
struct SmoothDebug
{
    Pin     pin;
    Trace   trace;
    Capture capture;
    auto    members()
    {
        return mem::list(pin, trace, capture);
    }
};
extern mem::Cache<SmoothDebug> smoothDebug;
// The splines worked out since the last vr_anim_smooth_info (an entity's each frame it is drawn mid-lerp): with a key
// before (the lerp history), a key after (a frame expected next), limbs swung. The renderer's thread.
struct Stats
{
    int    splines{0}, history{0}, ahead{0}, swung{0};
    int    rebuilt{0}; // ... instances drawn rebuilt (vr_anim_smooth_rebuild), worked out anew
    int    calls{0};   // VR_AnimSmooth's calls, and their time (s)
    double seconds{0.0};
    int    pointCalls{0}, points{0}; // drawnPoints' calls (the armour's), the vertices they read, and their time (s)
    double pointSeconds{0.0};
};
extern mem::ClientMetrics<Stats> stats;


inline constexpr float pinSpan = 0.1f; // s: a pinned spline's frames' time each


} // namespace qvr::animsmooth::detail
