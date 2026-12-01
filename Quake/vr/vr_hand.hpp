// vr_hand.hpp -- includes-5: the controllers' Hand (vr_backend.hpp's), alone: no glm, no backend.

#pragma once

namespace qvr
{

// The physical controllers: HAND_OFF the left, HAND_MAIN the right, whatever the side settings say (it only picks the
// player's off hand, hands::moveHand).
enum Hand : int
{
    HAND_OFF   = 0,
    HAND_MAIN  = 1,
    HAND_COUNT = 2
};

} // namespace qvr
