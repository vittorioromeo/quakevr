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

inline constexpr Hand bothHands[]{HAND_OFF, HAND_MAIN}; // for (const Hand h : bothHands)

[[nodiscard]] constexpr Hand otherHand(const Hand h)
{
    return h == HAND_MAIN ? HAND_OFF : HAND_MAIN;
}

// A number that is a hand's (0 or 1, checked by the caller: a message's, an older function's) as the Hand it is.
[[nodiscard]] constexpr Hand toHand(const int hand)
{
    return hand == HAND_MAIN ? HAND_MAIN : HAND_OFF;
}

// One T for each of a player's hands, found by the Hand and nothing else: an int (a seat, a weapon's slot, a holster) or
// a bool (`main`) doesn't compile. With seat::PerSeat or a seat's part round it, whose hand is said too
// (ARCHITECTURE_GUARDS.md, "One a hand").
template <class T>
class PerHand
{
    T values_[HAND_COUNT]{};

public:
    [[nodiscard]] constexpr T& operator[](const Hand h)
    {
        return values_[h];
    }
    [[nodiscard]] constexpr const T& operator[](const Hand h) const
    {
        return values_[h];
    }
    [[nodiscard]] constexpr T* begin()
    {
        return values_;
    }
    [[nodiscard]] constexpr T* end()
    {
        return values_ + HAND_COUNT;
    }
    [[nodiscard]] constexpr const T* begin() const
    {
        return values_;
    }
    [[nodiscard]] constexpr const T* end() const
    {
        return values_ + HAND_COUNT;
    }
};

template <class Index>
concept IndexesPerHand = requires(PerHand<float>& each, const Index i) { each[i]; };
static_assert(IndexesPerHand<Hand> && !IndexesPerHand<int> && !IndexesPerHand<bool> && !IndexesPerHand<unsigned>,
              "PerHand is indexed by Hand only");

} // namespace qvr
