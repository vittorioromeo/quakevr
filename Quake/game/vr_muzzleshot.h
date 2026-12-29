#pragma once

#include "game_types.h"
#include "vr/vr_protocol.hpp"

namespace game
{
// A shot with gun smoke. A nailgun also names its firing frame for remote players.
void muzzleShot (Ent self, float hand, int puffs = 1);
void muzzleShot (Ent self, float hand, int puffs, glm::vec3 origin, int nailFrame = 0);
void nailShot (Ent self, float hand, glm::vec3 offset = {});
} // namespace game
