// The flat client's belt lighter travels with a swap. It shares the engine's
// hand-busy bit with other gear, so require a held lighter on that very hand.
#pragma once

#include "game_ent.h"
#include "../vr/vr_move.hpp"
#include "../vr/vr_server.hpp"

namespace qc
{
inline bool flatLighterIn (game::Ent player, float hand)
{
	if (!player->vr_flatscreen)
		return false;
	const auto* move = qvr::server::clientMove (player.ed ());
	if (!move)
		return false;
	using Lamp = qvr::VrDrawnLamp;
	const auto& lamp = move->lamp;
	return (lamp.flags & Lamp::lighterBit) && !(lamp.lid & Lamp::loose) && ((lamp.lid & Lamp::main) != 0) == (hand != 0);
}
} // namespace qc
