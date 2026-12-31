// QVR_SVC_PREDICT. Both endpoints walk these runs of floats in wire
// order. Flags, conditional blocks and time conversions stay explicit.
// The counts pin each run, including the lengths of its array members.
#pragma once

namespace qvr::predict::wire
{
template <int Count>
constexpr void floats(auto field, auto&... values)
{
    static_assert((sizeof(values) + ...) == Count * sizeof(float));
    const auto visit = [&]<class T>(T& v)
    {
        if constexpr (__is_same(T, float) || __is_same(T, const float))
            field(v);
        else
            for (auto& f : v)
                field(f);
    };
    (visit(values), ...);
}

constexpr void slide(auto field, auto& t)
{
    floats<10>(field, t.least, t.top, t.boost, t.end, t.slope, t.steer, t.friction, t.cooldown, t.staminaPart, t.staminaStep);
}

constexpr void wallJump(auto field, auto& w)
{
    floats<9>(field, w.pressAgo, w.wallAgo, w.cooldown, w.normal, w.inVel, w.lastNormal);
}

constexpr void mantle(auto field, auto& m)
{
    floats<16>(field, m.from, m.mid, m.to, m.at, m.time, m.zoneFrom, m.zoneTo, m.zoneShare, m.hold, m.easeIn);
}

constexpr void grip(auto field, auto& g)
{
    floats<15>(field, g.hold, g.lastRel, g.top, g.out, g.relAtGrabZ, g.depth);
    if (g.missed)
        floats<8>(field, g.missAge, g.missOrigin, g.missHold, g.missTop);
}

constexpr void hang(auto field, auto& h)
{
    floats<9>(field, h.owed, h.minsZ, h.maxsXY, h.mantleTime, h.mantleHeight, h.mantleSlope);
}

constexpr void take(auto field, auto& memory, auto& t)
{
    floats<15>(field,
               memory.missAge,
               t.noGrabLeft,
               t.airGrabTime,
               t.leniency,
               t.leniencyAir,
               t.minHeight,
               t.propMinHeight,
               t.minsZ,
               t.maxsX,
               t.maxsY,
               t.mantleTime,
               t.mantleHeight,
               t.mantleSlope,
               t.pushStrict);
}

constexpr void grapple(auto field, auto& g)
{
    floats<9>(field, g.at, g.beyond, g.len, g.speed, g.reelAge, g.shortest, g.payout);
}

constexpr void rules(auto field, auto& r)
{
    floats<27>(field,
               r.maxspeed,
               r.stickScale,
               r.accelerate,
               r.friction,
               r.stopspeed,
               r.edgefriction,
               r.gravity,
               r.maxvelocity,
               r.stepsize,
               r.roomscaleScale,
               r.jumpSpeed,
               r.boxHeight,
               r.feetZ,
               r.waistZ,
               r.eyeZ,
               r.shallowStick,
               r.wadeStick,
               r.swimStick,
               r.swimMax,
               r.glide,
               r.swimMost,
               r.maxsZ,
               r.crawlTop,
               r.crawlFriction,
               r.crawlMost,
               r.minsZ,
               r.crouchStick);
}
} // namespace qvr::predict::wire
