#include "vr_hand_seat_test.hpp"
#include "vr_foegrab.hpp"
#include "vr_api_host.h"
#include "vr_protocol.hpp"
#include "vr_hands.hpp"
#include "vr_seat_dispatch.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "console.h"
#include <glm/common.hpp>
namespace qvr::foegrab
{
namespace
{
constexpr float pinInTime  = 0.05f; // s: the drawn hand settles on the spot
constexpr float pinOutTime = 0.12f; // and goes back to the tracked hand after letting go
// Client: the drawn hands' pins.
struct Pin
{
    float     weight{0.f};
    glm::vec3 at{0.f};
    double    last{-1.0};
};
struct Pins
{
    Pin hand[2];
};
seat::PerSeat<Pins, seat::Lifetime::Client, seat::Replication::Local> pins{"foe hand pins"};
} // namespace
#ifndef QVR_NO_TESTS
bool checkSeatPins(const SeatCtx& first, const SeatCtx& second)
{
    auto&     a    = pins.get(first).hand[1];
    auto&     b    = pins.get(second).hand[1];
    const Pin oldA = a, oldB = b;
    a.weight      = 1.f;
    b.weight      = 0.25f;
    const bool ok = a.weight == 1.f && b.weight == 0.25f;
    a             = oldA;
    b             = oldB;
    return ok;
}
#endif
void printPinsImpl()
{
    seat::forEachLocalSeat([](const SeatCtx& ctx)
    {
        const auto& p = pins.get(ctx);
        for (int h = 0; h < 2; ++h)
        {
            const auto& pin = p.hand[h];
            if (pin.weight > 0.f)
                Con_Printf("foegrab status: drawn %s hand %.2f on its spot (%.1f %.1f %.1f) seat %d\n",
                           h ? "main" : "off",
                           pin.weight,
                           pin.at.x,
                           pin.at.y,
                           pin.at.z,
                           ctx.index());
        }
    });
}
bool holding(int hand)
{
    return hand >= 0 && hand <= 1 && (cl.stats[protocol::STAT_QVR_FOEGRAB] & (1 << hand)) != 0;
}

float drawnHand(const hands::State& s, int hand, glm::vec3& pos, const glm::vec3& rot)
{
    using namespace protocol;
    if (hand < 0 || hand > 1)
    {
        return 0.f;
    }
    const auto  ctx = seat::currentCtx({});
    Pin&        pin = pins.get(ctx).hand[hand];
    const float dt  = pin.last >= 0.0 ? static_cast<float>(CLAMP(0.0, vr_gametime - pin.last, 0.1)) : 0.f;
    pin.last        = vr_gametime;
    if (holding(hand))
    {
        const int first = hand ? STAT_QVR_FOEGRABMAINX : STAT_QVR_FOEGRABOFFX;
        pin.at          = glm::vec3{static_cast<float>(ctx.client().stats[first]),
                                    static_cast<float>(ctx.client().stats[first + 1]),
                                    static_cast<float>(ctx.client().stats[first + 2])} /
                          statScale;
        pin.weight      = za::min(1.f, pin.weight + dt / pinInTime);
    }
    else
    {
        pin.weight = za::max(0.f, pin.weight - dt / pinOutTime);
    }
    if (pin.weight <= 0.f)
    {
        return 0.f;
    }
    const float     w    = pin.weight * pin.weight * (3.f - 2.f * pin.weight);
    const glm::vec3 palm = s.palmValid[hand] ? hands::redirect(s.palmLocal[hand], rot) : glm::vec3{0.f};
    pos                  = glm::mix(pos, pin.at - palm, w);
    return w;
}

} // namespace qvr::foegrab
