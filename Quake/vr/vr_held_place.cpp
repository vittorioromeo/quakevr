#include "q_types.h"
#include "q_defs.h"
#include "mathlib.h"
#include "protocol.h"
#include "gl_model.h"
#include "vr_held_place.hpp"
#include "vr_held_geometry.hpp"
#include "vr_hands.hpp"
#include "vr_geom.hpp"
#include "vr_grip_geometry.hpp"
#include "vr_weapon_geometry.hpp"
#include "vr_model_space.hpp"
#include "vr_hand_angles.hpp"
#include "vr_hand.hpp"
#include "vr_weapons.hpp"
#include "vr_modelmetadata.hpp"
#include <glm/geometric.hpp>
#include <glm/common.hpp>
#include <glm/vec4.hpp>

using namespace qvr;
using weapons::Key;
namespace view_detail
{
[[nodiscard]] bool isHandModel(const qmodel_t* model)
{
    if (!model)
    {
        return false;
    }

    const auto& info = modelmeta::get(model);
    return info.is(modelmeta::Id::Hand) || info.is(modelmeta::Id::HandRig) || info.is(modelmeta::Id::HandRigF);
}
[[nodiscard]] glm::vec3 weaponAngleOffsets(int slot, bool mirrored)
{
    glm::vec3 o = weapons::vec(slot, Key::Pitch, Key::Yaw, Key::Roll);
    o.x += weapons::gunModelPitchBase; // (what the player sets past it turns the hand too: hands::wholeOffset)
    if (mirrored)
    {
        o.y = -o.y;
        o.z = -o.z;
    }
    return o;
}

// Where a hotspot's point is drawn: the weapon entity's frame, as its model's vertices before their own scaling.
[[nodiscard]] glm::mat4 hotspotTransform(const qmodel_t* model, const float* origin, const float* angles, bool mirrored)
{
    float m[16];
    R_EntityMatrix(m, origin, angles, ENTSCALE_DEFAULT);
    if (mirrored)
    {
        ApplyScale(m, 1.f, -1.f, 1.f);
    }
    modelspace::applySlot(model, nullptr, nullptr, nullptr, m);
    glm::mat4 r;
    for (int c = 0; c < 4; c++)
    {
        for (int row = 0; row < 4; row++)
        {
            r[c][row] = m[c * 4 + row];
        }
    }
    return r;
}

glm::vec3 composeWeaponTurn(const glm::vec3& rot, const glm::vec3& o, const glm::mat3& reverse)
{
    const auto b = hands::basisOf(rot) * reverse * hands::basisOf({-o.x, o.y, o.z});
    return hands::anglesFromVectors(glm::normalize(b[0]), glm::normalize(b[2]));
}
} // namespace view_detail
using namespace view_detail;
static glm::vec3 uprightWeaponTurn(const glm::vec3& rot, int slot, bool mirrored)
{
    return composeWeaponTurn(rot, weaponAngleOffsets(slot, mirrored), glm::mat3{1.f});
}
glm::vec3 hands::palmPoint(const State& s, int hand)
{
    return s.palmValid[hand] ? s.pos[hand] + redirect(s.palmLocal[hand], s.rot[hand]) : s.pos[hand];
}

glm::mat3 view::weaponTurnInHand(int slot)
{
    const glm::vec3 o = view_detail::weaponAngleOffsets(slot, false);
    return hands::basisOf(glm::vec3{-o.x, o.y, o.z});
}

int view::reverseGripChoiceAt(qmodel_s*        model,
                              const float*     position,
                              const float*     angles,
                              int              hand,
                              const glm::vec3& handRot,
                              bool             mayReverse,
                              float&           cosine)
{
    cosine         = 1.f;
    const int slot = model && model->type == mod_alias ? weapons::slotForModel(model) : -1;
    // (reverseGripAllowed's, with his vr_revgrip as `mayReverse`)
    if (hand < 0 || hand > 1 || !mayReverse || slot < 0 || slot == weapons::fistSlot() ||
        weapons::value(slot, Key::RevGrip) < 0.5f)
    {
        return -1;
    }
    // Its blade's way (the handle at its origin, to its tip) and where the normal grip at the hand's turn now would put it.
    const glm::vec3 origin{position[0], position[1], position[2]};
    const glm::vec3 tip     = modelspace::muzzle(model, slot, origin, {angles[0], angles[1], angles[2]});
    const glm::mat3 lying   = hands::basisOf({-angles[0], angles[1], angles[2]});
    const glm::mat3 upright = hands::basisOf(uprightWeaponTurn(handRot, slot, hand == HAND_OFF));
    const glm::vec3 blade   = tip - origin;
    const glm::vec3 thumb   = upright * (glm::transpose(lying) * blade);
    const float     len     = glm::length(blade) * glm::length(thumb);
    cosine                  = len > 1e-4f ? glm::dot(blade, thumb) / len : 1.f;
    return cosine < 0.f ? 1 : 0;
}

bool view::placeHeld(qmodel_t* model, int hand, const glm::vec3& pos, const glm::vec3& rot, HeldPlace& out)
{
    using namespace view_detail;
    static_assert(weapons::maxHotspots == 4);
    out            = HeldPlace{};
    const int slot = model && model->type == mod_alias ? weapons::slotForModel(model) : -1;
    if (slot < 0 || slot == weapons::fistSlot() || isHandModel(model))
    {
        return false;
    }
    // (setupWeapon's for another's: drawn as held by `hand` at its controller, the off hand's mirrored)
    out.slot           = slot;
    out.mirrored       = hand == HAND_OFF;
    const glm::vec3 wt = uprightWeaponTurn(rot, slot, out.mirrored);
    out.origin         = pos;
    out.angles         = glm::vec3{-wt.x, wt.y, wt.z};
    out.muzzle         = modelspace::muzzle(model, slot, pos, out.angles, out.mirrored);
    // (placeHotspots' and weaponHotspot's, upright: a grip's point on the weapon as drawn, a blade's middle along
    // the hand to the muzzle)
    const glm::mat4 frame = hotspotTransform(model, &pos.x, &out.angles.x, out.mirrored);
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        const weapons::Hotspot h = weapons::hotspot(slot, i);
        if (weapons::isGripType(h.type))
        {
            out.spot[i] = glm::vec3{frame * glm::vec4{h.pos, 1.f}};
        }
        else if (h.type == weapons::HotspotType::Blade)
        {
            const glm::vec3 toTip = out.muzzle - pos;
            out.spot[i]      = glm::mix(pos + toTip * weapons::bladeFrom(h), pos + toTip * weapons::bladeTo(h), 0.5f);
            out.spotShare[i] = h.pos.x;
        }
        else
        {
            continue;
        }
        out.spotType[i] = static_cast<int>(h.type);
        out.spotBias[i] = h.bias;
    }
    return true;
}

namespace
{
// A Two-Handed Hand Anchor this far ahead of the handle (along the weapon's forward, units) is a
// handle of its own (the Widowmaker's front handle: 11.7); the pistols' anchors sit at their grips (-2.4..0).
constexpr float cupHandleAhead = 8.f;

// Whether a two-handed grip point (weapons.txt's space) lies on the weapon: in its model's box, or this near it. Every
// weapon's do but the drill's first, posed 6 units under it (a hand low in the air): a humanoid's off hand hung there,
// and its arms drew the whole drill after it.
constexpr float gripOffModel = 2.f;

[[nodiscard]] bool gripOnModel(qmodel_t* model, const glm::vec3& at)
{
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(model));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1)
    {
        return true; // (no box in its header)
    }
    const glm::vec3 own = weapons::modelTransform(model).scale;
    for (int i = 0; i < 3; i++)
    {
        const float lo = hdr->scale_origin[i];
        const float hi = lo + hdr->scale[i] * 255.f * own[i];
        if (at[i] < lo - gripOffModel || at[i] > hi + gripOffModel)
        {
            return false;
        }
    }
    return true;
}
} // namespace

bool qvr::modelgrip::secondGrip(qmodel_t* model, glm::vec3& second, int& type)
{
    return view::secondGripAt(model, 1, second, type, nullptr);
}

bool view::secondGripAt(qmodel_t* model, int nth, glm::vec3& second, int& type, int* hotspot)
{
    second = glm::vec3{0.f};
    type   = 0;
    if (nth <= 0)
    {
        return false;
    }
    const int slot = model && model->type == mod_alias ? weapons::slotForModel(model) : -1;
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return false;
    }
    int seen = 0; // (the two-handed hotspots before this one: the first is Auto's)
    // (the grips on the weapon in the hotspots' order, then any off it: gripOnModel)
    for (int n = 0; n < 2 * weapons::maxHotspots && type == 0; n++)
    {
        const int              i   = n % weapons::maxHotspots;
        const weapons::Hotspot h   = weapons::hotspot(slot, i);
        const bool             off = h.type == weapons::HotspotType::Grip && !gripOnModel(model, h.pos);
        if (off != (n >= weapons::maxHotspots))
        {
            continue;
        }
        glm::vec3 at{0.f};
        int       t = 0;
        if (h.type == weapons::HotspotType::Grip)
        {
            constexpr float zero[3]{};
            at = glm::vec3{hotspotTransform(model, zero, zero, false) * glm::vec4{h.pos, 1.f}};
            t  = 1;
        }
        else if (h.type == weapons::HotspotType::Cup)
        {
            t                  = 2;
            const char* anchor = weapons::anchor(slot, Key::TwoHHandAnchor);
            if (anchor && anchor[0])
            {
                const glm::vec3
                    front = modelspace::restAnchor(model, anchor, glm::vec3{0.f}, glm::vec3{0.f}, false, glm::vec3{0.f});
                if (front.x >= cupHandleAhead)
                {
                    at = front; // (a front handle: the off hand there, not cupping the hand on the rear one)
                    t  = 1;
                }
            }
        }
        if (t != 0 && ++seen == nth)
        {
            second = at;
            type   = t;
            if (hotspot)
            {
                *hotspot = i;
            }
        }
    }
    return type != 0;
}

int view::secondGripCount(qmodel_t* model)
{
    const int slot = model && model->type == mod_alias ? weapons::slotForModel(model) : -1;
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return 0;
    }
    int n = 0;
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        const weapons::Hotspot h = weapons::hotspot(slot, i);
        if (h.type == weapons::HotspotType::Cup || h.type == weapons::HotspotType::Grip)
        {
            n++;
        }
    }
    return n;
}
