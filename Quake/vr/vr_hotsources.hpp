// vr_hotsources.hpp -- what is on fire or hot in the client's world this frame, one query for everything that burns
// (cutburn, his words 2026-12-05: "any source of fire should burn grass, also the flare gunshots and the lava nails,
// everything that is firing and hot should burn grass and moss"). Its users: the grass's burn map (vr_grassburn.cpp),
// the hanging moss (vr_amb_moss.cpp), the trees' boughs (vr_treeboughs.cpp), the cobwebs (vr_amb_webs.cpp); each
// decides what a source does to it.
//
// The sources, from the entities seen (cl_visedicts) by their model (kindOf): flames (a burning body's or crate's,
// torches' and braziers', id's, MG1's and AD's flame models and sprites, fireballs, lava balls), the flamethrower's
// flames (AD's burst sprites), a taken wall torch still alight (its stick, frames 1..16: its fire's place from
// vr_walltorch.cpp), the flare gun's flares, lava nails. A torch or a flare lying still burns wider the longer it lies
// (grow: 1 to GROW_MOST over GROW_TIME). Gathered once a host frame, at the first ask; nothing sent (client-side, as
// the burns are).
#pragma once
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Visible heat sources belong to the client"
#endif

#include <glm/vec3.hpp>
#include "vr_hotmodels.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Vocabulary/Span.hpp"

namespace qvr::hot
{

inline constexpr float GROW_MOST = 2.5f;  // a torch or flare lying still burns this much wider at most
inline constexpr float GROW_TIME = 8.f;   // s lying still to get there
inline constexpr float MOVING    = 120.f; // u/s: faster is a thing in flight (taken every frame, not on a tick)

struct Source
{
    glm::vec3 at{0.f};     // its middle (a torch: its fire's)
    float     bottom{0.f}; // the world z of its foot
    float     top{0.f};    // and of its tip
    float     size{8.f};   // its half width, scaled
    float     grow{1.f};   // 1 .. GROW_MOST (a torch or flare lying still)
    Kind      kind{Kind::None};
    bool      moving{false}; // in flight: users take it every frame (a nail is gone the frame it lands)
    bool standing{false};    // a flame that has never moved (a brazier, a torch on its wall): what it burns burnt long
                             // before you saw it, so its burns are not heard (vr_burnfx.hpp)
};

inline constexpr float FLAME_BODY = 0.6f; // a flame's reach to its sides, of that over its tip

// Where `s` burns growth that hangs or stands round it (the moss, the trees' boughs), its reach over its tip `rad`:
// `fn(at, radius)` over the tip (the heat rises) and, narrower, from its foot to its tip; a thing in flight and a nail,
// round itself alone. (burnfx: only over the tip before: a torch's flame raised beside a lip burnt nothing)
template <typename Fn>
void burnPoints(const Source& s, const float rad, const Fn& fn)
{
    if (s.kind == Kind::Nail || (s.moving && s.kind != Kind::Torch))
    {
        fn(s.at, rad);
        return;
    }
    fn(glm::vec3{s.at.x, s.at.y, s.top + rad * 0.3f}, rad);
    const float body  = rad * FLAME_BODY;
    const float tall  = za::max(s.top - s.bottom, 0.f);
    const int   steps = za::clamp(static_cast<int>(za::ceil(tall / body)), 1, 4);
    for (int k = 0; k < steps; ++k)
    {
        fn(glm::vec3{s.at.x, s.at.y, s.bottom + tall * (static_cast<float>(k) + 0.5f) / static_cast<float>(steps)}, body);
    }
}

// This host frame's sources (gathered at the first ask of the frame).
[[nodiscard]] za::Span<const Source> sources();

// Tests (vr_grass_burn_test, vr_moss_test): a pretend entity of model `model` (its bounds from the model when it loads,
// else 8 units) at `origin`, frame `frame`, gathered with the seen ones until testClear; gatherAt gathers again now
// at time `now` (the lying-still growth without waiting).
void                                 testAdd(const char* model, const glm::vec3& origin, int frame = 0);
void                                 testClear();
[[nodiscard]] za::Span<const Source> gatherAt(double now);

// A new map or server: the entities' tracks forgotten.
void clientReset();

} // namespace qvr::hot
