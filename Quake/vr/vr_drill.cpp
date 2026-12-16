// vr_drill.cpp -- the drill's bit in the world (vr_drill.hpp).

#include "cvars/vr_cvars_misc_d.hpp"
#include "vr_drill_internal.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_drill.hpp"
#include "vr_asset_cache.hpp"
#include "vr_drillfx.hpp"
#include "vr_geom.hpp"
#include "vr_hand.hpp"
#include "tunables/vr_tunables_drill.hpp"
#include "gl_model.h"
#include "vr_blastkinds.hpp"
#include "vr_weapons.hpp"
#include "vr_drill_material.hpp"
namespace qvr::drillfx
{
[[nodiscard]] Mat matOf(const char* tex, bool metalFlag)
{
    const int forced = static_cast<int>(vr_drill_fx_force.value);
    if (forced >= 0 && forced < static_cast<int>(Mat::Count))
    {
        return static_cast<Mat>(forced);
    }
    if (!tex || !tex[0])
    {
        return metalFlag ? Mat::Metal : Mat::Stone;
    }
    switch (blastcarve::materialOf(tex))
    {
        case blastcarve::Material::Metal:
            return Mat::Metal;
        case blastcarve::Material::Wood:
            return Mat::Wood;
        case blastcarve::Material::Dirt:
            return Mat::Dirt;
        default:
            return Mat::Stone; // stone, brick, rock, the unknown
    }
}

float holdSeconds(const char* tex, bool metalFlag)
{
    const float scale = za::max(0.f, vr_drill_hold_time.value);
    switch (matOf(tex, metalFlag))
    {
        case Mat::Metal:
            return scale * za::max(0.f, vr_drill_hold_metal.value);
        case Mat::Wood:
            return scale * za::max(0.f, vr_drill_hold_wood.value);
        case Mat::Dirt:
            return scale * za::max(0.f, vr_drill_hold_dirt.value);
        default:
            return scale * za::max(0.f, vr_drill_hold_stone.value);
    }
}
} // namespace qvr::drillfx
namespace qvr::drill
{
namespace
{

// The bit's radius along it as the model has it, back from its point (x 69.4), in the model's units: a spiral cone
// (drillfeel), measured in slices from progs/v_drill.mdl by Misc/quakevr/models_src/drill/drill_measure.py (--check
// holds this table to the model), each slice's widest. The bit's length and its widest radius (a foe's grind, the
// walls' hold letting it in); the hole itself is a sphere (drill6).
// clang-format off
constexpr BitStep steps[] = {
    { 0.f,  5.f, 1.92f}, // the point: x 64.4 .. 69.4
    { 5.f, 10.f, 3.17f},
    {10.f, 15.f, 4.32f},
    {15.f, 20.f, 5.27f},
    {20.f, 25.f, 5.87f}, // x 44.4 .. 49.4 (the widest: into the chuck's sleeve)
};
// clang-format on
constexpr int   stepCount   = static_cast<int>(sizeof(steps) / sizeof(steps[0]));
constexpr float modelTipLen = 69.47f; // the model's grip (its origin) to the pilot's tip (69.4, 0, -3)
struct DrillAsset
{
    const qmodel_t* model{};
    auto            members()
    {
        return mem::list(model);
    }
};
mem::AssetCache<DrillAsset> drill{"drill dimensions", mem::MapChange | mem::ModelReload};
} // namespace

const BitStep* bitSteps(int& count)
{
    count = stepCount;
    return steps;
}

float unitsPerModelUnit(float handToTip)
{
    auto& drillModel = drill.model;
    if (!drillModel)
    {
        drillModel = Mod_ForName("progs/v_drill.mdl", false);
    }
    const weapons::ModelTransform t = drillModel ? weapons::modelTransform(drillModel) : weapons::ModelTransform{};
    if (t.active && t.scale.x > 0.f && t.k > 0.f)
    {
        return t.scale.x * t.k; // (the drawn drill's: its Scale times the guns' scale, as the client draws it)
    }
    return handToTip > 0.f ? handToTip / modelTipLen : 0.38f; // (no slot: the hand to the tip as the model's)
}

float bitRadius(float handToTip)
{
    return steps[stepCount - 1].radius * unitsPerModelUnit(handToTip);
}

float bitLength(float handToTip)
{
    return za::min(steps[stepCount - 1].to * unitsPerModelUnit(handToTip), handToTip);
}
} // namespace qvr::drill
