#pragma once
#include <glm/vec3.hpp>
namespace qvr::mpavatar
{
// All three distances in world units. The host publishes the unquantized values before processing moves.
struct Standing
{
    float unitsPerMetre;
    float eyeHeight;
    float floorOffset;
};
[[nodiscard]] Standing standing(int slot);
// Metres and model-relative shoulder displacement from the same bounded fields as the drawn avatar.
// Independent of avatar visibility. A player can still climb with the body disabled.
struct PlayerDimensions
{
    float     metresToUnits;
    float     bodyScale;
    float     armMetres;
    glm::vec3 shoulderShift;
};
[[nodiscard]] float            serverMetresToUnits(int slot);
[[nodiscard]] PlayerDimensions serverDimensions(int slot, bool flat);
} // namespace qvr::mpavatar
