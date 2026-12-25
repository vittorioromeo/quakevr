// The exact same two-hand placement solve drives authoritative movement and frame-rate drawing.
#include "vr_carry2h.hpp"
#include "vr_held.hpp"
#include "vr_units.hpp"
#include "Zancle/Math/Fabs.hpp"
#include <glm/ext/scalar_constants.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>

namespace qvr::carry2h
{
namespace
{
// Below this far apart (metres) the line between the hands (or the grips) says nothing of the object's turn; above
// twice it, it says everything.
constexpr float noLine = 0.03f;

[[nodiscard]] float lineWeight(float distance)
{
    const float lo = noLine * units::metresToUnits();
    const float t  = glm::clamp((distance - lo) / lo, 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}

// The least turn taking the unit vector `from` to `to`; opposite, half a turn about `across` (made perpendicular).
[[nodiscard]] glm::quat leastTurn(const glm::vec3& from, const glm::vec3& to, const glm::vec3& across)
{
    const float c = glm::dot(from, to);
    if (c < -0.9999f)
    {
        glm::vec3 axis = across - from * glm::dot(across, from);
        if (glm::length(axis) < 1e-4f)
        {
            axis = za::fabs(from.x) < 0.9f ? glm::cross(from, glm::vec3{1.f, 0.f, 0.f})
                                           : glm::cross(from, glm::vec3{0.f, 1.f, 0.f});
        }
        return glm::angleAxis(glm::pi<float>(), glm::normalize(axis));
    }
    const glm::vec3 axis = glm::cross(from, to);
    return glm::normalize(glm::quat{1.f + c, axis.x, axis.y, axis.z});
}

} // namespace

Hold record(const Frame& object, const Frame hands[2])
{
    Hold            h;
    const glm::quat toObject = glm::inverse(object.rot);
    for (int i = 0; i < 2; i++)
    {
        h.inHand[i] = glm::normalize(glm::inverse(hands[i].rot) * object.rot);
        h.grip[i]   = toObject * (hands[i].pos - object.pos);
    }
    const glm::vec3 d = hands[1].pos - hands[0].pos;
    h.span            = glm::length(d);
    h.axis            = h.span > 1e-4f ? toObject * (d / h.span) : glm::vec3{1.f, 0.f, 0.f};
    return h;
}

Frame reached(const Hold& hold, const Frame& at, int hand)
{
    if (hold.reach[hand] == glm::vec3{0.f})
    {
        return at;
    }
    return {at.pos + at.rot * hold.reach[hand], at.rot};
}

Frame solve(const Hold& hold, const Frame controllers[2])
{
    // (Each hand where it holds it from: its reach.)
    const Frame hands[2]{reached(hold, controllers[0], 0), reached(hold, controllers[1], 1)};
    if (hold.lead >= 0)
    {
        const glm::quat rot = glm::normalize(hands[hold.lead].rot * hold.inHand[hold.lead]);
        return {hands[hold.lead].pos - rot * hold.grip[hold.lead], rot};
    }
    // The turn each hand alone would give it, averaged.
    const glm::quat a = hands[0].rot * hold.inHand[0];
    glm::quat       b = hands[1].rot * hold.inHand[1];
    if (glm::dot(a, b) < 0.f)
    {
        b = -b;
    }
    glm::quat rot = glm::normalize(a + b); // |a + b| >= sqrt(2)

    // Swung onto the line between the hands.
    const glm::vec3 d        = hands[1].pos - hands[0].pos;
    const float     distance = glm::length(d);
    const float     k        = lineWeight(distance) * lineWeight(hold.span);
    if (k > 0.f)
    {
        const glm::vec3 have = rot * hold.axis;
        // Opposite (the hands swapped over): half a turn about the object's up (or forward) across the line.
        const glm::vec3 across = rot * (za::fabs(hold.axis.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f});
        const glm::quat swing = leastTurn(have, d / distance, across);
        rot                   = glm::normalize(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, swing, k) * rot);
    }

    // The middle of the grips on the middle of the hands.
    const glm::vec3 grips  = (hold.grip[0] + hold.grip[1]) * 0.5f;
    const glm::vec3 middle = (hands[0].pos + hands[1].pos) * 0.5f;
    return {middle - rot * grips, rot};
}

Frame onGrip(const Hold& hold, const Frame& object, int hand)
{
    return {object.pos + object.rot * hold.grip[hand], glm::normalize(object.rot * glm::inverse(hold.inHand[hand]))};
}

glm::quat drawnTurn(const glm::quat& grip, const glm::quat& controller)
{
    constexpr float mostHandTurn = glm::radians(40.f);
    glm::quat       turn         = glm::normalize(grip * glm::inverse(controller));
    if (turn.w < 0.f)
    {
        turn = -turn; // (the short way round)
    }
    const float angle = glm::angle(turn);
    const float share = angle > mostHandTurn ? mostHandTurn / angle : 1.f;
    return glm::normalize(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, turn, share) * controller);
}

glm::quat fromAngles(const float* angles, bool brush)
{
    return glm::normalize(glm::quat_cast(held::axesFromAngles(angles, brush)));
}

void toAngles(const glm::quat& q, float* out, bool brush)
{
    held::anglesFromAxes(glm::mat3_cast(q), out, brush);
}

} // namespace qvr::carry2h
