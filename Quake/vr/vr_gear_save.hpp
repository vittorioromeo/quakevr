// Shared by the equipment owners and the compile-time player snapshot budget.
#pragma once
#include "vr_save_fields.hpp"
#include "vr_magholster.hpp"

namespace qvr::flashlight
{
enum class Mode : za::U8
{
    Mounted,
    Held,
    Returning,
    OnGun, // clipped under the barrel of the gun in st().gunHand
    OnHead // round 21: clipped at a temple (st().headSide), a head torch
};

struct LampPersistent
{
    bool               on{};
    Mode               mode{Mode::Mounted};
    int                holder{-1}, gunHand{-1}, gunSlot{-1};
    float              headSide{-1.f};
    za::Array<bool, 2> overhead{};
    int                releasedBy{-1};
};
} // namespace qvr::flashlight

namespace qvr::lighter
{
// Both trips use the same reach. At the clip, change ownership once and
// let the normal hand pose (including a newly selected weapon) take over.
struct TripPayload
{
    bool  stow{}, returning{};
    float reach{};
    int   impulse{}, wheelHand{-1}, key{};
};
struct Trip final : TripPayload
{
    savefx::SignedIndex hand{-1};
};

// A stowed lighter has no trip payload on disk. Both directions visit
// exactly the same fields, including any future members of TripPayload.
template <class Stream>
constexpr void fields(Stream& io, Trip& trip)
{
    savefx::fields(io, trip.hand);
    if (__is_same(Stream, savefx::MaxBytes) || trip.hand >= 0)
        savefx::fields(io, static_cast<TripPayload&>(trip));
}

struct LighterPersistent
{
    savefx::SignedIndex hand{-1};
    bool                open{}, fire{}, strike{};
    float               lid{}, wait{};
    Trip                trip;
    bool                loose{};
};
} // namespace qvr::lighter

namespace qvr::gearNet
{
// A version byte, the equipment record and at most one flight.
template <class Record, za::U64 Expected>
inline constexpr int maxPayload = 1 + savefx::checkedBytes<Record, Expected>() +
                                  savefx::checkedBytes<magholster::SavedFlight, 0x2c786676f2f96488ull>();
} // namespace qvr::gearNet
