#pragma once
#include "client.h"

namespace qvr::playercolour
{
// A corpse can outlive its owner or be outside the player's visibility set.
// Check the translation against this receiving view, including on scoreboard replacement.
[[nodiscard]] int ownerEntity(const client_state_t& client, const entity_t& body);
} // namespace qvr::playercolour
