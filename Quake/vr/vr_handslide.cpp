// vr_handslide.cpp -- see vr_handslide.hpp.

#include "vr_handslide.hpp"
#include "vr_ragpose.hpp"
#include "vr_units.hpp"

#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::handslide
{

namespace
{

constexpr float edgeCm     = 5.f;   // the palm's middle keeps this far from a side's edges
constexpr float roundCost  = 0.15f; // metres: round an edge costs as much as sliding this far
constexpr float hiddenCost = 0.5f;  // metres: a side that faces away from the shoulder, the arm through the thing
constexpr float hiddenOver = 0.15f; // metres: all of that once it is this far off the arm (a little: it stays on its side)
constexpr float bendMost   = 35.f;  // degrees: slid, the hand is turned on the side until its wrist bends less
constexpr float turnOver   = 0.2f;  // metres: all of that once it has slid this far along the side it was on
constexpr float easeTime   = 0.06f; // seconds, to a third of the way left
constexpr float leastPace  = 0.5f;  // metres a second, so that it gets there; and at most (2 cm a frame at 72 Hz):
constexpr float mostPace   = 1.4f;
constexpr float turnPace   = 4.f; // radians a second for each metre a second
constexpr int   narrowings = 12;  // a place on both the side and the arm's reach: from one to the other and back

// A side of a box about the origin: across its axis `axis`, the way `sign`.
struct Side
{
    int   axis;
    float sign;
};

[[nodiscard]] glm::vec3 normalOf(const Side& s)
{
    glm::vec3 n{0.f};
    n[s.axis] = s.sign;
    return n;
}

} // namespace

Place reach(const Box& box, const Arm& arm, const Place& at, glm::vec3& into)
{
    into = glm::vec3{0.f};
    // All in the box's frame, about its middle.
    const float     metre    = units::metresToUnits();
    const glm::mat3 to       = glm::transpose(box.axes);
    const glm::vec3 shoulder = to * (arm.shoulder - box.centre);
    const glm::mat3 rot      = to * at.rot;
    const glm::vec3 pos      = to * (at.pos - box.centre);
    const float     over0    = glm::distance(pos + rot * arm.wrist, shoulder) - arm.most;
    if (over0 <= 0.f)
    {
        return at;
    }
    const glm::vec3 palm = pos + rot * arm.palm;

    // The side it is on: the one the palm is furthest out of; and how far.
    Side  held{0, 1.f};
    float off = -1e9f;
    for (int a = 0; a < 3; a++)
    {
        if (const float out = za::fabs(palm[a]) - box.half[a]; out > off)
        {
            off  = out;
            held = {a, palm[a] >= 0.f ? 1.f : -1.f};
        }
    }

    const glm::vec3 surface = palm - normalOf(held) * off; // (the place of that side it is at)

    Place best{pos, rot};
    float least = 1e9f;
    for (int k = 0; k < 6; k++)
    {
        const Side side{k / 2, k % 2 ? -1.f : 1.f};
        const bool same = side.axis == held.axis && side.sign == held.sign;
        if (side.axis == held.axis && !same)
        {
            continue; // (the far side of it from where it is held)
        }
        const glm::vec3 n     = normalOf(side);
        const glm::mat3 first = glm::mat3_cast(ragpose::between(rot * arm.normal, -n)) * rot; // (its palm flat on it)
        glm::mat3       turn  = first;
        // On both that side and the arm's reach, the nearest to where the palm is: from one to the other in turn.
        const glm::vec3 margin = glm::min(box.half * 0.5f, glm::vec3{edgeCm * 0.01f * metre});
        const auto      onSide = [&](const glm::vec3& p)
        {
            glm::vec3 q  = glm::clamp(p, -box.half + margin, box.half - margin);
            q[side.axis] = side.sign * box.half[side.axis];
            return q;
        };
        glm::vec3 q = onSide(palm), from{0.f};
        for (int i = 0; i < narrowings; i++)
        {
            // Its fingers away from the shoulder, no further than its wrist bends.
            glm::vec3 out = q - shoulder, along = first * (arm.palm - arm.wrist);
            out -= n * glm::dot(out, n);
            along -= n * glm::dot(along, n);
            const float bend     = glm::degrees(za::atan2(glm::dot(glm::cross(along, out), n), glm::dot(along, out)));
            const float over     = bend - za::clamp(bend, -bendMost, bendMost);
            const float all      = same ? za::min(1.f, glm::distance(q, surface) / (turnOver * metre)) : 1.f;
            turn                 = glm::mat3_cast(glm::angleAxis(glm::radians(over * all), n)) * first;
            from                 = n * off - turn * arm.palm + turn * arm.wrist; // (the wrist from the palm's place)
            const glm::vec3 d    = q + from - shoulder;
            const float     away = glm::length(d);
            if (away <= arm.most)
            {
                break;
            }
            // (along the side: straight to the ring its reach cuts out of it, or to that ring's middle)
            const float up = glm::dot(d, n);
            const float in = arm.most * arm.most - up * up;
            const float w  = za::sqrt(za::max(away * away - up * up, 1e-6f));
            q              = onSide(q - (d - n * up) * (1.f - za::min(1.f, za::sqrt(za::max(in, 0.f)) * 0.999f / w)));
        }
        const float past   = za::max(0.f, glm::distance(q + from, shoulder) - arm.most * 1.001f);
        const bool  hidden = glm::dot(shoulder, n) < box.half[side.axis];
        const float cost   = glm::distance(q, surface) + (same ? 0.f : roundCost * metre) +
                             (hidden ? hiddenCost * za::min(metre, over0 / hiddenOver) : 0.f) + 10.f * past;
        if (cost < least)
        {
            least    = cost;
            into     = -n;
            best.rot = turn;
            best.pos = q + n * off - turn * arm.palm;
        }
    }
    const glm::vec3 d    = best.pos + best.rot * arm.wrist - shoulder;
    const float     away = glm::length(d);
    if (away > arm.most)
    {
        best.pos -= d * (1.f - arm.most / away);
    }
    into = box.axes * into;
    return {box.centre + box.axes * best.pos, box.axes * best.rot};
}

bool step(Slide& slide, int ent, const Box& box, const Place& goal, const glm::vec3& palm, double now, Place& at)
{
    const glm::mat3 to    = glm::transpose(box.axes);
    const glm::vec3 pos   = to * (goal.pos - box.centre);
    const glm::quat rot   = glm::normalize(glm::quat_cast(to * goal.rot));
    const bool      going = goal.pos != at.pos || goal.rot != at.rot;
    if (slide.ent != ent || now < slide.last || now > slide.last + 0.5)
    {
        slide.ent = 0;
        if (!going)
        {
            return false;
        }
        slide = {ent, now, to * (at.pos - box.centre), glm::normalize(glm::quat_cast(to * at.rot))};
    }
    const float metre = units::metresToUnits();
    const float dt    = static_cast<float>(now - slide.last);
    const float share = 1.f - za::exp(-dt / easeTime);
    const float left  = glm::distance(slide.pos, pos);
    const float turn  = 2.f * glm::acos(za::clamp(za::fabs(glm::dot(slide.rot, rot)), 0.f, 1.f));
    const auto  part  = [&](float all, float unit) // (how much of what is left it does now)
    {
        return all > 1e-4f * unit
                   ? za::min(1.f, za::clamp(share * all, leastPace * unit * dt, mostPace * unit * dt) / all)
                   : 1.f;
    };
    const float moves = part(left, metre);
    const float turns = part(turn, turnPace);
    slide.last        = now;
    slide.pos         = glm::mix(slide.pos, pos, moves);
    slide.rot         = glm::normalize(glm::slerp(slide.rot, rot, turns));
    if (!going && moves >= 1.f && turns >= 1.f)
    {
        slide.ent = 0; // back where it holds it
        return false;
    }
    // (round an edge, not through it: its palm out by the nearest side)
    glm::vec3       out{0.f};
    const glm::vec3 in   = slide.pos + slide.rot * palm;
    const glm::vec3 deep = box.half - glm::abs(in);
    if (deep.x > 0.f && deep.y > 0.f && deep.z > 0.f && !(moves >= 1.f && turns >= 1.f))
    {
        const int a = deep.x <= deep.y && deep.x <= deep.z ? 0 : deep.y <= deep.z ? 1 : 2;
        out[a]      = in[a] >= 0.f ? deep[a] : -deep[a];
    }
    at = {box.centre + box.axes * (slide.pos + out), box.axes * glm::mat3_cast(slide.rot)};
    return true;
}

} // namespace qvr::handslide
