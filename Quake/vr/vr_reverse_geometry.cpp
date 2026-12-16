#include "q_types.h"
#include "q_defs.h"
#include "gl_model.h"
#include "console.h"
#include "vr_held_geometry.hpp"
#include "vr_grip_geometry.hpp"
#include "vr_weapon_geometry.hpp"
#include "vr_hand_angles.hpp"
#include "vr_hand.hpp"
#include "host.h"
#include "vr_grasp.hpp"
#include "vr_weapons.hpp"
#include "vr_asset_cache.hpp"
#include "Zancle/Container/Array.hpp"
#include "vr_geom.hpp"
#include "vr_cvars.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "tunables/vr_tunables_misc_r.hpp"
#include <glm/gtc/quaternion.hpp>
#include <glm/vec4.hpp>
using namespace qvr;
using weapons::Key;
namespace view_detail
{
glm::vec3 fingerRoot(int hand)
{
    glm::vec3 result{vr_fingers_and_base_x.value, vr_fingers_and_base_y.value, vr_fingers_and_base_z.value};

    if (hand == HAND_OFF)
    {
        result += glm::vec3{vr_fingers_and_base_offhand_x.value,
                            vr_fingers_and_base_offhand_y.value,
                            vr_fingers_and_base_offhand_z.value};
    }

    return result;
}
glm::vec3 fingerBaseOffset(int hand)
{
    const auto offset = fingerRoot(hand) + glm::vec3{vr_finger_base_x.value, vr_finger_base_y.value, vr_finger_base_z.value};
    return glm::vec3{offset.x, -offset.y, offset.z} * weapons::offsetScale();
}
glm::vec3 rigBase(int hand, const weapons::ModelTransform& t)
{
    return fingerBaseOffset(hand) + t.k * (glm::vec3{1.f} - t.scale) * grasp::baseScaleOrigin();
}
[[nodiscard]] glm::mat3 anglesBasis(const glm::vec3& a)
{
    return hands::basisOf(a);
}
[[nodiscard]] glm::vec3 basisAngles(const glm::mat3& b)
{
    return hands::anglesFromVectors(glm::normalize(b[0]), glm::normalize(b[2]));
}

// A held weapon's turn at the holding hand's angles `rot`, as the hands' angles (setupWeapon draws its entity at
// these, the pitch negated). The angle offsets turn it in the hand's own frame (pitched up by o.x, yawed left by o.y
// about the hand's up, rolled by o.z), composed with `rot`: rigid with the hand. (They were added to `rot`'s Euler
// angles, which only agrees with the hand level: rolled, the barrel and sights drifted off the shots, Shot Pitch and
// Yaw being turned in the hand's frame; 2026-11-06, his Show Controller Laser's red and green apart as he rolled.)
[[nodiscard]] glm::vec3 weaponTurn(const glm::vec3& rot, int slot, bool mirrored, float flip)
{
    const glm::vec3 o = weaponAngleOffsets(slot, mirrored);
    return composeWeaponTurn(rot, o, reverseTurn(slot, mirrored, flip));
}

// The reverse grip (his request 2026-11-13: "daggers and swords can be held 'upside down' easily, while maintaining a
// nice hand pose"; archive/ROUND25.md "revgrip"). One extra turn between the hand and the weapon's angle offsets, so
// everything that goes by the weapon as drawn (its muzzle and blade line for the stabs and swings, its Box3D body, the
// hotspots, an embedded blade's handle hold through handTurnOfWeapon) follows it. The half turn is about the palm's
// normal (the hand's left) made square to the handle (the weapon's forward as its angle offsets lay it): the handle
// stays on its line through the hand's point, the blade goes from the thumb's side to the little finger's, its edges
// swap (edge in, as a reverse grip is held).
namespace
{
// Per slot: its weapon's handle's line in its own frame (x forward, y left, z up, units off its origin:
// modelgrip::weaponLocalGeometry's butt to its muzzle) and the point of it nearest the origin (the hand's point): the
// half turn's pivot, so that the handle stays in the fist (turned about the hand's point itself, a handle off it by a
// little went to the other side of it). Learnt from the model whenever a hand holds one or takes one (reverseLearn),
// again when the weapon settings change; until then the weapon's forward through its origin.
struct ReverseGeometry
{
    const qmodel_t* model{nullptr};
    unsigned        generation{0};
    glm::vec3       axis{1.f, 0.f, 0.f};
    glm::vec3       pivot{0.f};
    glm::vec3       middle{0.f}; // the handle's middle (the pivot before flipgrip2; vr_revgrip_pivot 0)
    float           mode{-1.f};  // vr_revgrip_pivot it was learnt with
    float           shift{0.f};  // ... and vr_revgrip_pivot_shift
    bool            palm{false}; // the pivot is the drawn hand's (the jointed hand was there to learn it from)
};
struct ReverseModels
{
    za::Array<ReverseGeometry, weapons::numSlots> slots{};
    auto                                          members()
    {
        return mem::list(slots);
    }
};
mem::AssetCache<ReverseModels>       geometry{"reverse grips", mem::ModelReload};
[[nodiscard]] const ReverseGeometry* reverseGeometryOf(int slot)
{
    if (slot < 0 || slot >= weapons::numSlots)
        return nullptr;
    const auto& g = geometry.slots[static_cast<za::SizeT>(slot)];
    return g.model ? &g : nullptr;
}

// The canonical rig uses identity MD5 scale and origin. Rotation from Hand Only is around
// the palm itself, so only its translation can move this point. No view model is required.
[[nodiscard]] glm::vec3 palmOnWeapon(int slot)
{
    const int  fist = weapons::fistSlot();
    const auto t    = weapons::slotTransform(fist);
    const auto p    = grasp::palmCentre();
    const auto palm = rigBase(HAND_MAIN, t) + t.k * (t.offset + t.scale * p);
    const auto at   = hands::basisOf(weaponAngleOffsets(fist, false)) * palm +
                      weapons::vec(slot, Key::HandOnlyX, Key::HandOnlyY, Key::HandOnlyZ);
    const auto o    = weaponAngleOffsets(slot, false);
    return glm::transpose(hands::basisOf({-o.x, o.y, o.z})) * at;
}
} // namespace

static void learnModel(const qmodel_t* model, int slot)
{
    if (!model || slot < 0 || slot >= weapons::numSlots || slot == weapons::fistSlot() ||
        weapons::value(slot, Key::RevGrip) < 0.5f)
    {
        return;
    }
    ReverseGeometry& g      = geometry.slots[static_cast<za::SizeT>(slot)];
    const bool       byPalm = vr_revgrip_pivot.value != 0.f;
    if (g.model == model && g.generation == weapons::settingsGeneration() && g.mode == vr_revgrip_pivot.value &&
        g.shift == vr_revgrip_pivot_shift.value)
    {
        return;
    }
    g       = ReverseGeometry{model, weapons::settingsGeneration()};
    g.mode  = vr_revgrip_pivot.value;
    g.shift = vr_revgrip_pivot_shift.value;
    glm::vec3 muzzle{0.f}, butt{0.f}, second;
    int       type = 0;
    if (modelgrip::weaponLocalGeometry(const_cast<qmodel_t*>(model), muzzle, butt, second, type) &&
        glm::distance(muzzle, butt) > 1e-3f)
    {
        // The handle from its butt to its guard (the blade's start: Blade From's share of the way from the hand to the
        // tip; a sword's own, -1: some 0.15), turned about its middle: it lies in the fist as it did, its butt where
        // its guard was (at the top of the fist, under the thumb: over the pommel), its guard under the little finger.
        g.axis                  = glm::normalize(muzzle - butt);
        const glm::vec3 nearest = butt - g.axis * glm::dot(butt, g.axis);
        const float     from    = weapons::value(slot, Key::BladeFrom);
        const float     guard   = (from > 0.f ? from : 0.15f) * glm::dot(muzzle - nearest, g.axis);
        g.pivot = g.middle = nearest + g.axis * (0.5f * (glm::dot(butt - nearest, g.axis) + guard));
        // flipgrip2 (his note 2026-11-15: the dagger "a little bit off" reversed until he moved it, Reversed X -0.15, Z
        // +1.1): the half turn about the fist's own middle on the handle (the point of the handle's line abreast of the
        // drawn hand's palm), not the handle's: the fist stays where it is on the handle, the guard as far from it on
        // the little finger's side as it was on the thumb's. About the handle's middle a fist off it by d along the
        // handle took the weapon 2d along its line.
        if (byPalm)
        {
            const auto palm = palmOnWeapon(slot);
            g.pivot         = nearest + g.axis * (glm::dot(palm - nearest, g.axis) + vr_revgrip_pivot_shift.value);
            g.palm          = true;
        }
    }
    Con_DPrintf(
        "revgrip: slot %d's handle line (%.2f %.2f %.2f), pivot (%.2f %.2f %.2f)%s, %.2f from its middle; its butt %.2f and "
        "tip %.2f along it\n",
        slot,
        g.axis.x,
        g.axis.y,
        g.axis.z,
        g.pivot.x,
        g.pivot.y,
        g.pivot.z,
        g.palm ? " (the palm's)" : "",
        glm::dot(g.pivot - g.middle, g.axis),
        glm::dot(butt - g.pivot, g.axis),
        glm::dot(muzzle - g.pivot, g.axis));
    if (g.palm && developer.value)
    {
        // What the palm's pivot does as the Reversed X/Y/Z did (the main hand's frame: x forward, y left, z up).
        const glm::vec3 o  = weaponAngleOffsets(slot, false);
        const glm::mat3 O  = anglesBasis(glm::vec3{-o.x, o.y, o.z});
        const glm::vec3 d  = O * (g.pivot - g.middle);
        const glm::vec3 as = d - reverseTurn(slot, false, 1.f) * d;
        Con_DPrintf(
            "revgrip: slot %d: the palm's pivot moves the reversed weapon by (%.2f %.2f %.2f) in the hand's frame; the handle "
            "(%.2f %.2f %.2f) there\n",
            slot,
            as.x,
            as.y,
            as.z,
            (O * g.axis).x,
            (O * g.axis).y,
            (O * g.axis).z);
        const float zero[3]{};
        const auto  hs = hotspotTransform(model, zero, zero, false);
        for (int i = 0; i < weapons::maxHotspots; i++)
        {
            if (const weapons::Hotspot h = weapons::hotspot(slot, i); weapons::isGripType(h.type))
            {
                const glm::vec3 p     = glm::vec3{hs * glm::vec4{h.pos, 1.f}} - g.pivot;
                const float     along = glm::dot(p, g.axis);
                Con_DPrintf("revgrip: slot %d's hotspot %d: %.2f along the handle from the pivot, %.2f off it\n",
                            slot,
                            i + 1,
                            along,
                            glm::length(p - g.axis * along));
            }
        }
    }
}

void reverseLearn(const qmodel_t* model, int slot)
{
    if (vr_revgrip.value != 0.f)
        learnModel(model, slot);
}

bool handleLine(int slot, glm::vec3& axis, glm::vec3& pivot)
{
    const ReverseGeometry* g = reverseGeometryOf(slot);
    if (!g)
    {
        return false;
    }
    axis  = g->axis;
    pivot = g->pivot;
    return true;
}

[[nodiscard]] glm::mat3 reverseTurn(int slot, bool mirrored, float flip)
{
    if (flip <= 0.f || slot < 0)
    {
        return glm::mat3{1.f};
    }
    const float     eased = geom::smooth01(flip);
    const glm::vec3 o     = weaponAngleOffsets(slot, mirrored);
    glm::vec3       along{1.f, 0.f, 0.f};
    if (const ReverseGeometry* g = reverseGeometryOf(slot))
    {
        along = glm::vec3{g->axis.x, mirrored ? -g->axis.y : g->axis.y, g->axis.z};
    }
    const glm::vec3 handle = glm::normalize(anglesBasis(glm::vec3{-o.x, o.y, o.z}) * along);
    glm::vec3       axis   = glm::vec3{0.f, 1.f, 0.f} - handle * handle.y;
    axis                   = glm::length(axis) > 1e-4f ? glm::normalize(axis) : glm::vec3{0.f, 0.f, 1.f};
    const glm::mat3 spin   = glm::mat3_cast(glm::angleAxis(glm::radians(180.f * eased), axis));
    glm::vec3       a      = weapons::vec(slot, Key::RevPitch, Key::RevYaw, Key::RevRoll) * eased;
    if (mirrored)
    {
        a.y = -a.y;
        a.z = -a.z;
    }
    return anglesBasis(glm::vec3{-a.x, a.y, a.z}) * spin;
}

[[nodiscard]] float reverseEased(float flip)
{
    return geom::smooth01(flip);
}

[[nodiscard]] glm::vec3 reverseTweak(int slot, bool mirrored, float flip)
{
    if (flip <= 0.f || slot < 0)
    {
        return glm::vec3{0.f};
    }
    glm::vec3 p = weapons::vec(slot, Key::RevX, Key::RevY, Key::RevZ) * reverseEased(flip);
    if (mirrored)
    {
        p.y = -p.y;
    }
    return p;
}

[[nodiscard]] glm::vec3 reverseShift(int slot, bool mirrored, float flip, const glm::vec3& rot)
{
    if (flip <= 0.f || slot < 0)
    {
        return glm::vec3{0.f};
    }
    glm::vec3 p = reverseTweak(slot, mirrored, flip);
    // Turned about the handle's pivot, not the hand's point (the weapon's origin): the origin moves by (I - G) C, C the
    // pivot in the hand's frame (the weapon's angle offsets lay it there).
    if (const ReverseGeometry* g = reverseGeometryOf(slot))
    {
        const glm::vec3 o = weaponAngleOffsets(slot, mirrored);
        const glm::vec3 pivot{g->pivot.x, mirrored ? -g->pivot.y : g->pivot.y, g->pivot.z};
        const glm::vec3 c = anglesBasis(glm::vec3{-o.x, o.y, o.z}) * pivot;
        p += c - reverseTurn(slot, mirrored, flip) * c;
    }
    return anglesBasis(rot) * p; // (the hand's forward, left, up)
}

[[nodiscard]] bool flipMirrored(int slot, float flip)
{
    return flip > 0.f && slot >= 0 && vr_revgrip_2h_mirror.value != 0.f && reverseGeometryOf(slot) != nullptr;
}

[[nodiscard]] glm::vec3 flipVisualPos(int slot, float flip, const glm::vec3& p)
{
    const ReverseGeometry* g = reverseGeometryOf(slot);
    if (!flipMirrored(slot, flip) || !g || p == glm::vec3{0.f})
    {
        return p;
    }
    const glm::vec3 o = weaponAngleOffsets(slot, false);
    const glm::vec3 a = glm::normalize(anglesBasis(glm::vec3{-o.x, o.y, o.z}) * g->axis);
    return p - (2.f * reverseEased(flip) * glm::dot(p, a)) * a;
}

[[nodiscard]] bool reverseGripAllowed(int slot)
{
    return vr_revgrip.value != 0.f && slot >= 0 && slot != weapons::fistSlot() && weapons::value(slot, Key::RevGrip) >= 0.5f;
}

bool reversedHandPoint(const qmodel_t*  model,
                       int              slot,
                       bool             mirrored,
                       const glm::vec3& origin,
                       const glm::vec3& upright,
                       glm::vec3&       point)
{
    if (!model || !reverseGripAllowed(slot))
    {
        return false;
    }
    reverseLearn(model, slot);
    // The hand holding it reversed: R1 Rev = R0 (its upright hand's turn), its point the weapon's origin less the reverse grip's move.
    const glm::vec3 r1 = basisAngles(anglesBasis(upright) * glm::transpose(reverseTurn(slot, mirrored, 1.f)));
    point              = origin - reverseShift(slot, mirrored, 1.f, r1);
    return true;
}

} // namespace view_detail
using namespace view_detail;
bool qvr::modelgrip::reversed(const qmodel_s* model, const glm::vec3& origin, const glm::vec3& angles, glm::vec3& point)
{
    const int slot = model && model->type == mod_alias ? weapons::slotForModel(model) : -1;
    return slot >= 0 && view_detail::reversedHandPoint(model, slot, false, origin, {-angles.x, angles.y, angles.z}, point);
}
glm::vec3 view::leavingTurn(const qmodel_t* model, int slot, bool mirrored, float flip, const glm::vec3& handRot, glm::vec3& shift)
{

    shift = glm::vec3{0.f};
    if (flip <= 0.f || !model || slot < 0 || slot >= weapons::numSlots || weapons::slotForModel(model) != slot ||
        slot == weapons::fistSlot() || weapons::value(slot, Key::RevGrip) < 0.5f)
    {
        return handRot;
    }
    learnModel(model, slot);
    shift = reverseShift(slot, mirrored, flip, handRot);
    return weaponTurn(handRot, slot, mirrored, flip);
}
