// The actors visible to a client view. Avatar draws can replace the player
// entity in cl_visedicts with individual parts, so sample the network slots.
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Player sampling is client-only"
#endif
#pragma once

#include "vr_seat_ctx.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "Zancle/Vocabulary/Span.hpp"

namespace qvr
{
namespace mpavatar
{
struct Avatar;
}

// Valid only during a visit. Only the iterator can bind network data to a seat.
class PlayerSample final
{
    friend void forEachVisiblePlayer(const SeatCtx&, za::FunctionRef<void(const PlayerSample&)>);
    PlayerSample(int                     number,
                 int                     slot,
                 const entity_t&         ent,
                 const mpavatar::Avatar* copy,
                 const glm::vec3&        at,
                 const glm::vec3&        eye,
                 const glm::vec3&        speed) :
        entNum(number),
        localSeat(slot),
        entity(ent),
        avatar(copy),
        origin(at),
        feet(at - glm::vec3{0.f, 0.f, 24.f}),
        head(eye),
        velocity(speed)
    {
    }

public:
    PlayerSample(const PlayerSample&)                 = delete;
    PlayerSample&      operator=(const PlayerSample&) = delete;
    [[nodiscard]] bool isRemote() const
    {
        return localSeat < 0;
    }


    int                     entNum;
    int                     localSeat; // -1 for a remote player or bot
    const entity_t&         entity;
    const mpavatar::Avatar* avatar;
    glm::vec3               origin, feet, head, velocity;
    glm::vec3               handPos[2]{};
    bool                    hasHand[2]{};
    bool                    isFlat{};
};

// A network interaction consumes the same non-owning sample after isRemote().
using RemotePlayerCtx = PlayerSample;

// Each player once. The viewer comes first (even if their model is hidden).
// Other slots require an entity in this update and either a model or an avatar.
// For shared world effects use seat::forEachLocalSeat to visit seats outside this PVS too.
void forEachVisiblePlayer(const SeatCtx& view, za::FunctionRef<void(const PlayerSample&)> visit);

// Network entity slots after the world and players, including empty slots and stale updates.
// Callers choose freshness and model filters. The index is relative to view.entities().
[[nodiscard]] za::Span<const entity_t> nonPlayerEntities(const SeatCtx& view);

// The view's scoreboard, by slot: the slots nobody plays in too (an empty name). A slot's entity is its number + 1.
[[nodiscard]] za::Span<const scoreboard_t> playerScores(const SeatCtx& view);

// Record only already-posed hands. Sampling another seat never updates its rig.
void recordPlayerHands(const SeatCtx& view, bool flat, bool valid, const glm::vec3& off, const glm::vec3& main);
[[nodiscard]] bool localPlayerHands(const SeatCtx& view, glm::vec3 out[2]);
#ifndef QVR_NO_TESTS
void seatMatrix_f();
#endif
} // namespace qvr
