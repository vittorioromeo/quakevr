#pragma once
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
struct qmodel_s;
namespace qvr::weapons
{
struct ModelTransform;
}
namespace view_detail
{
[[nodiscard]] glm::mat3 anglesBasis(const glm::vec3& a);
[[nodiscard]] glm::vec3 basisAngles(const glm::mat3& b);
// `flip`: the share of the reverse grip's half turn (0 the normal grip, 1 reversed: gripFlip; reverseTurn).
[[nodiscard]] glm::vec3 weaponTurn(const glm::vec3& rot, int slot, bool mirrored, float flip = 0.f);
// The reverse ("blade down") grip (archive/ROUND25.md, "revgrip"): the weapon turned half round in the hand, about the
// palm's normal square to its handle (its handle where it was, its blade to the little finger's side), plus its Reverse
// Grip offsets (Key::RevPitch.., in the hand's frame), `flip` of the way (eased); its move in the hand's frame
// (Key::RevX.., turned by the hand's angles `rot`). The identity and nothing at 0.
[[nodiscard]] glm::mat3 reverseTurn(int slot, bool mirrored, float flip);
// The half turn's pivot and handle line of slot `slot`'s weapon, from its model `model` (kept per slot; again when the weapon settings
// change): called by whatever has the model at hand (the held weapon, a blade in a body, one to be taken).
void                    reverseLearn(const qmodel_s* model, int slot);
[[nodiscard]] glm::vec3 reverseShift(int slot, bool mirrored, float flip, const glm::vec3& rot);
// The reverse grip's share eased as drawn (smoothstep of `flip`), and its per-weapon move alone (Key::RevX.., the hand's frame).
[[nodiscard]] float     reverseEased(float flip);
[[nodiscard]] glm::vec3 reverseTweak(int slot, bool mirrored, float flip);
// Whether the flip grip's two-handed hold is the mirrored one (vr_revgrip_2h_mirror) for slot `slot` held reversed `flip`.
[[nodiscard]] bool flipMirrored(int slot, float flip);
// A held hotspot's Held Hand move (`p`, the holding main hand's frame) with its part along slot `slot`'s handle
// mirrored, `flip` of the way (the hold mirrored along the handle).
[[nodiscard]] glm::vec3 flipVisualPos(int slot, float flip, const glm::vec3& p);
// Its handle's line (`axis`, through `pivot`, its middle) in the model's own frame, as learnt (reverseLearn); false: not yet.
[[nodiscard]] bool handleLine(int slot, glm::vec3& axis, glm::vec3& pivot);
// Whether weapon slot `slot` may be held reversed (Key::RevGrip, with vr_revgrip on).
[[nodiscard]] bool reverseGripAllowed(int slot);
// Where the point of a hand holding the weapon `model` (slot `slot`, lying at `origin`) reversed is, its upright
// holder's angles being `upright` (a weapon lying about's own, the pitch as a view's; a drawn weapon's
// handTurnOfWeapon): the reverse grip's handle (its butt where the guard was). False for a weapon that may not be held
// reversed.
[[nodiscard]] bool reversedHandPoint(
    const qmodel_s*  model,
    int              slot,
    bool             mirrored,
    const glm::vec3& origin,
    const glm::vec3& upright,
    glm::vec3&       point);
glm::vec3 fingerBaseOffset(int hand);
glm::vec3 fingerRoot(int hand);
glm::vec3 rigBase(int hand, const qvr::weapons::ModelTransform& t);
bool      isHandModel(const qmodel_s* model);
glm::vec3 weaponAngleOffsets(int slot, bool mirrored);
glm::vec3 composeWeaponTurn(const glm::vec3& rot, const glm::vec3& offsets, const glm::mat3& reverse);
glm::mat4 hotspotTransform(const qmodel_s* model, const float* origin, const float* angles, bool mirrored);
} // namespace view_detail
namespace qvr::view
{
bool secondGripAt(qmodel_s* model, int nth, glm::vec3& second, int& type, int* hotspot);
}
