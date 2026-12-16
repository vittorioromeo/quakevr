#include "vr_impact_catalog.hpp"
#include "vr_grunts.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_p.hpp"
#include "Zancle/Math/Clamp.hpp"

namespace qvr::physsound
{
// clang-format off
const Set impactSets[materialCount][3] = {
    {{{}, 0}, {{}, 0}, {{}, 0}}, // None
    {{{"vr/phys/wood_l1.wav", "vr/phys/wood_l2.wav", "vr/phys/wood_l3.wav", "vr/phys/wood_l4.wav"}, 4},
     {{"vr/phys/wood_m1.wav", "vr/phys/wood_m2.wav", "vr/phys/wood_m3.wav", "vr/phys/wood_m4.wav"}, 4},
     {{"vr/phys/wood_h1.wav", "vr/phys/wood_h2.wav", "vr/phys/wood_h3.wav", "vr/phys/wood_h4.wav"}, 4}},
    {{{"vr/phys/metal_l1.wav", "vr/phys/metal_l2.wav", "vr/phys/metal_l3.wav", "vr/phys/metal_l4.wav"}, 4},
     {{"vr/phys/metal_m1.wav", "vr/phys/metal_m2.wav", "vr/phys/metal_m3.wav", "vr/phys/metal_m4.wav"}, 4},
     {{"vr/phys/metal_h1.wav", "vr/phys/metal_h2.wav", "vr/phys/metal_h3.wav", "vr/phys/metal_h4.wav"}, 4}},
    {{{"vr/rock1.wav", "vr/rock2.wav", "vr/rock3.wav"}, 3}, // (make_sounds.py's: QC vr_debris.qc played them before)
     {{"vr/rock1.wav", "vr/rock2.wav", "vr/rock3.wav"}, 3},
     {{"vr/rock1.wav", "vr/rock2.wav", "vr/rock3.wav"}, 3}},
    {{{"vr/brick1.wav", "vr/brick2.wav", "vr/brick3.wav"}, 3},
     {{"vr/brick1.wav", "vr/brick2.wav", "vr/brick3.wav"}, 3},
     {{"vr/brick1.wav", "vr/brick2.wav", "vr/brick3.wav"}, 3}},
    {{{"vr/phys/soft_m1.wav", "vr/phys/soft_m2.wav", "vr/phys/soft_m3.wav", "vr/phys/soft_m4.wav"}, 4},
     {{"vr/phys/soft_m1.wav", "vr/phys/soft_m2.wav", "vr/phys/soft_m3.wav", "vr/phys/soft_m4.wav"}, 4},
     {{"vr/phys/soft_h1.wav", "vr/phys/soft_h2.wav", "vr/phys/soft_h3.wav", "vr/phys/soft_h4.wav"}, 4}},
    // Flesh squishes (archive/ROUND21.md, "Small gibs": make_sounds.py's squish*.wav): a small gib's (light) only them, the gibs'
    // and heads' the punches' thuds and the squishes in turn.
    {{{"vr/squish_s1.wav", "vr/squish_s2.wav", "vr/squish_s3.wav", "vr/squish_s4.wav"}, 4},
     {{"vr/phys/flesh_m1.wav", "vr/squish1.wav", "vr/phys/flesh_m2.wav", "vr/squish2.wav", "zombie/z_miss.wav"}, 5},
     {{"vr/phys/flesh_h1.wav", "vr/squish3.wav", "vr/phys/flesh_h2.wav", "vr/squish4.wav", "zombie/z_miss.wav"}, 5}},
    // Dirt (yardmaps): a clod of earth lands as the soft things do
    {{{"vr/phys/soft_m1.wav", "vr/phys/soft_m2.wav", "vr/phys/soft_m3.wav", "vr/phys/soft_m4.wav"}, 4},
     {{"vr/phys/soft_m1.wav", "vr/phys/soft_m2.wav", "vr/phys/soft_m3.wav", "vr/phys/soft_m4.wav"}, 4},
     {{"vr/phys/soft_h1.wav", "vr/phys/soft_h2.wav", "vr/phys/soft_h3.wav", "vr/phys/soft_h4.wav"}, 4}},
};
// clang-format on

// How loud each material's recordings play (their loudness is matched by weight in make_physics_sounds.py).
const float materialGain[materialCount] = {0.f, 1.f, 0.85f, 1.f, 1.f, 0.9f, 0.9f, 0.9f};

[[nodiscard]] float master()
{
    return za::clamp(vr_physsound.value, 0.f, 1.f);
}

} // namespace qvr::physsound

const char* qvr::climb::gruntSample(float choice)
{
    const int n = static_cast<int>(za::getArraySize(mantleGrunts));
    return mantleGrunts[za::clamp(static_cast<int>(choice), 0, n - 1)];
}
