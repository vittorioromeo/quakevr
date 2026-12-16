#pragma once
#include "game_types.h"

namespace qc::dynamite
{
void supply (glm::vec3 at, bool many);
bool touchesFire (game::Ent e, game::Ent torches, game::Ent fires, glm::vec3 a, glm::vec3 b);
game::Ent otherFires (bool includeBurning);
void ignite (game::Ent e, game::Ent by);
float hit (game::Ent e, game::Ent inflictor, game::Ent by, bool melee);
float carveDamage (game::Ent e);
} // namespace qc::dynamite
