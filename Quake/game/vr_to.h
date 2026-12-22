// vr_to.h -- who a message is for (docs/vr-port/ARCHITECTURE_GUARDS.md, "Who is told").
//
// QuakeC wrote a message byte by byte to a destination number, and "one player" (MSG_ONE) meant whoever the global
// msg_entity held: set by hand before, put back after, and wrong when either was forgotten. Each write says it now, and
// nothing else does:
//
//     const to::Whom them = to::one (player);
//     qc::WriteByte (them, 41.0f);
//
// The three QuakeC names, for the comments above the converted code: MSG_ONE is one (), MSG_ALL everyone (),
// MSG_BROADCAST everyoneLossy (). (MSG_INIT, what a player who joins later is told, was written by nothing.)
//
// How a write finds its buffer: vr_to.cpp. A temporary entity's writes follow one another with nothing else between.

#pragma once

#include "game_ent.h"

namespace to
{
class Whom
{
public:
	// Where a write of at most `len` bytes goes; nullptr: nowhere (a bot has no screen).
	[[nodiscard]] sizebuf_t* buffer (int len) const;

private:
	enum class Kind
	{
		One,
		Everyone,
		EveryoneLossy,
	};
	constexpr Whom (Kind kind, game::Ent player) : kind_ (kind), player_ (player)
	{
	}
	friend constexpr Whom one (game::Ent player);
	friend constexpr Whom everyone ();
	friend constexpr Whom everyoneLossy ();

	Kind kind_;
	game::Ent player_ {};
};

// This player alone: it arrives, in order. (Not a player: an error.)
[[nodiscard]] constexpr Whom one (game::Ent player)
{
	return Whom (Whom::Kind::One, player);
}
// Every player in the game: it arrives, in order.
[[nodiscard]] constexpr Whom everyone ()
{
	return Whom (Whom::Kind::Everyone, game::Ent ());
}
// Every player in the game, with this frame's positions: lost if their packet is, or if the frame's room is full. For
// effects.
[[nodiscard]] constexpr Whom everyoneLossy ()
{
	return Whom (Whom::Kind::EveryoneLossy, game::Ent ());
}
} // namespace to

namespace qc
{
void WriteByte (to::Whom whom, float v);
void WriteChar (to::Whom whom, float v);
void WriteShort (to::Whom whom, float v);
void WriteLong (to::Whom whom, float v);
void WriteCoord (to::Whom whom, float v);
void WriteAngle (to::Whom whom, float v);
void WriteString (to::Whom whom, game::Str s);
void WriteEntity (to::Whom whom, game::Ent e);
void WriteVec3 (to::Whom whom, const glm::vec3& v);
} // namespace qc
