#pragma once
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
struct qmodel_s;
namespace qvr::view
{
// wpnany: the box of the magazine seated in weapon model `model` lying at `origin`, `angles` (a prop, a gun stuck in a
// body: not in a hand), as a held gun's (hands::State::magBox): box[0] its middle, box[1..3] its half axes (the first
// along its well). False: the model takes no magazine. The server's knock-out of a lying gun's magazine (QC
// weapondrawnpose 65..68, VR_Reload_FreeHitFrame).
[[nodiscard]] bool lyingMagBox(qmodel_s* model, const glm::vec3& origin, const glm::vec3& angles, glm::vec3 (&box)[4]);
// The load port of weapon `model` lying at `origin`, `angles` (its first frame; `open` its super shotgun's break or
// heavy revolver's crane swing, degrees): its place, its axis (in), its face (world). False: the model has none. The
// server's rounds into a lying shotgun or revolver (QC weapondrawnpose 66, reloadFreeRound).
[[nodiscard]] bool lyingLoadPort(
    qmodel_s*        model,
    const glm::vec3& origin,
    const glm::vec3& angles,
    float            open,
    glm::vec3&       at,
    glm::vec3&       axis,
    glm::vec3&       face);

// The point `p` of weapon `model` (its model's space) lying at `origin`, `angles`, in the world (lyingLoadPort's frame).
[[nodiscard]] glm::vec3 lyingModelPoint(qmodel_s* model, const glm::vec3& origin, const glm::vec3& angles, const glm::vec3& p);
// A gun model's loading port in its model space (frame 0; +x forward, +y left, +z up), moved by its Load Point offsets:
// its point, the way a round goes in (a unit vector) and its opening's outward way (one), the super shotgun's turned
// down with its barrels `ssgOpen` degrees. False if the model has none. Static data and settings only: the held guns'
// ports (setupWeapon) and the guns lying about (QC loadportof, the server's).
[[nodiscard]] bool modelLoadPort(const qmodel_s* model, float ssgOpen, glm::vec3& at, glm::vec3& axis, glm::vec3& face);
// The turn of a weapon's model from the hand holding it (its Weapon Offsets Pitch, Yaw, Roll; unmirrored) as axes
// (forward, left, up): a point in the gun's axes as the hand's (the server's attachment points: QC attachinfo).
[[nodiscard]] glm::mat3 weaponTurnInHand(int slot);
// Hotspot `index` of the weapon in `hand` as drawn this frame: its type (weapons::HotspotType, 0 none), where (a grip's
// point, a blade grip's middle), its bias, and a blade's share of the way from the hand to the tip.
struct WeaponHotspot
{
    int       type{0};
    glm::vec3 pos{0.f};
    float     bias{0.f};
    float     share{0.f};
};
[[nodiscard]] int secondGripCount(qmodel_s* model);
// A weapon of `slot` leaving a player's hand (`mirrored`: his off hand) held with `flip` of the reverse grip
// (leavingFlip: as his view drew it; a drop, a throw: QC weapondrawnpose 49, 50): the angles (a view's, as MakeThrown
// takes them, the pitch negated) that the weapon lying about keeps the way it is drawn by (the reverse grip's and
// weapon's angle offsets baked in: weaponTurn), and the move of its origin from the hand's point (reverseShift).
// `handRot` and nothing for a weapon held upright.
[[nodiscard]] glm::vec3 leavingTurn(
    const qmodel_s*  model,
    int              slot,
    bool             mirrored,
    float            flip,
    const glm::vec3& handRot,
    glm::vec3&       shift);
} // namespace qvr::view
