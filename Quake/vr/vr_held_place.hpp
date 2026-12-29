// Shared held-model placement for a bot on the server and other players on the client.
#pragma once
#include <glm/vec3.hpp>

struct qmodel_s;
namespace qvr::view
{
// A hand's model (the jointed hand's, the old hand's: also the fists' weapon model, an empty holster's).
[[nodiscard]] bool handModel(const qmodel_s* model);

// The weapon `model` in another player's hand `hand` (0 off: drawn mirrored, 1 main) at `pos`, `rot` (world; the hands'
// angles), placed as setupWeapon places another's (the weapon's angle and model offsets, no reverse grip, no carry):
// its entity's origin and angles (the pitch as entities have it), its muzzle and its hotspots (world; a blade hotspot's
// middle, as weaponHotspot gives it). Pure math on the model and the Weapon Offsets: the server runs it for a bot
// (bots3: its disarm volume, its muzzle, its avatar's weapon place, one placement drawn by every client). False: no
// weapon (an empty hand, a fist, a model with no Weapon Offsets slot).
struct HeldPlace
{
    int       slot{-1};
    bool      mirrored{false};
    glm::vec3 origin{0.f}, angles{0.f};
    glm::vec3 muzzle{0.f};
    int       spotType[4]{};
    glm::vec3 spot[4]{};
    float     spotBias[4]{}, spotShare[4]{};
};
[[nodiscard]] bool placeHeld(qmodel_s* model, int hand, const glm::vec3& pos, const glm::vec3& rot, HeldPlace& out);
[[nodiscard]] int  reverseGripChoiceAt(
    qmodel_s*        model,
    const float*     origin,
    const float*     angles,
    int              hand,
    const glm::vec3& handRot,
    bool             mayReverse,
    float&           cosine);
} // namespace qvr::view
