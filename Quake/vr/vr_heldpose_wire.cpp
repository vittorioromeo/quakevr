#include "vr_heldpose_wire.hpp"
#include "console.h"
#include <glm/vec4.hpp>
#include "vr_weapons.hpp"
#include "Zancle/Math/Clamp.hpp"
#include <glm/geometric.hpp>
namespace qvr::heldpose
{

enum Flag : int
{
    flagDrawn       = 1,
    flagMirrored    = 2,
    flagCarrying    = 4,
    flagAxes        = 8,
    flagMayReverse  = 16,
    flagFlippable   = 32,
    flagMag         = 64,
    flagFlipBlocked = 128
};

void put3(float* v, int at, const glm::vec3& p)
{
    v[at]     = p.x;
    v[at + 1] = p.y;
    v[at + 2] = p.z;
}

[[nodiscard]] glm::vec3 get3(const float* v, int at)
{
    return {v[at], v[at + 1], v[at + 2]};
}

void encode(const Hand& h, float v[valueCount])
{
    v[0] = static_cast<float>(
        (h.drawn ? flagDrawn : 0) | (h.mirrored ? flagMirrored : 0) | (h.carrying ? flagCarrying : 0) |
        (h.axesKnown ? flagAxes : 0) | (h.mayReverse ? flagMayReverse : 0) | (h.flippable ? flagFlippable : 0) |
        (h.mag ? flagMag : 0) | (h.flipBlocked ? flagFlipBlocked : 0));
    v[1] = static_cast<float>(h.slot);
    v[2] = static_cast<float>(h.helpKind);
    v[3] = h.flip;
    for (int c = 0; c < 4; c++)
    {
        put3(v, 4 + c * 3, glm::vec3{h.inHand[c]});
    }
    for (int i = 0; i < maxSpots; i++)
    {
        v[16 + i * 6] = static_cast<float>(h.spotType[i]);
        put3(v, 17 + i * 6, h.spotPos[i]);
        v[20 + i * 6] = h.spotBias[i];
        v[21 + i * 6] = h.spotShare[i];
    }
    put3(v, 40, h.carriedHandle);
    put3(v, 43, h.carriedTip);
    put3(v, 46, h.carriedAxes[0]);
    put3(v, 49, h.carriedAxes[2]);
    put3(v, 52, h.axesForward);
    put3(v, 55, h.axesUp);
    v[outOfEntityField] = static_cast<float>(h.outOfEnt);
    put3(v, 59, h.outOf);
    v[62] = static_cast<float>(h.carriedGrip);
    v[63] = h.carriedGripCos;
    v[64] = h.leaveFlip;
    v[65] = static_cast<float>(h.leaveSlot);
}

// An integer field of a record (checked by validField), clamped to [lo, hi].
[[nodiscard]] int intIn(float v, int lo, int hi)
{
    return za::clamp(static_cast<int>(v), lo, hi);
}

[[nodiscard]] Hand decode(const float v[valueCount])
{
    Hand      h;
    const int flags = static_cast<int>(v[0]);
    h.drawn         = (flags & flagDrawn) != 0;
    h.mirrored      = (flags & flagMirrored) != 0;
    h.carrying      = (flags & flagCarrying) != 0;
    h.axesKnown     = (flags & flagAxes) != 0;
    h.mayReverse    = (flags & flagMayReverse) != 0;
    h.flippable     = (flags & flagFlippable) != 0;
    h.mag           = (flags & flagMag) != 0;
    h.flipBlocked   = (flags & flagFlipBlocked) != 0;
    // (The integers clamped to their domains: a guest's record indexes the host's tables, e.g. leaveSlot the weapon
    // cvars through view::leavingTurn; mpfix C1.)
    h.slot     = intIn(v[1], -1, weapons::numSlots - 1);
    h.helpKind = intIn(v[2], 0, 2);
    h.flip     = v[3];
    for (int c = 0; c < 4; c++)
    {
        h.inHand[c] = glm::vec4{get3(v, 4 + c * 3), c == 3 ? 1.f : 0.f};
    }
    for (int i = 0; i < maxSpots; i++)
    {
        h.spotType[i]  = intIn(v[16 + i * 6], 0, static_cast<int>(weapons::HotspotType::Cup));
        h.spotPos[i]   = get3(v, 17 + i * 6);
        h.spotBias[i]  = v[20 + i * 6];
        h.spotShare[i] = v[21 + i * 6];
    }
    h.carriedHandle    = get3(v, 40);
    h.carriedTip       = get3(v, 43);
    const glm::vec3 fw = get3(v, 46), up = get3(v, 49);
    if (glm::length(fw) > 0.5f && glm::length(up) > 0.5f)
    {
        const glm::vec3 f    = glm::normalize(fw);
        const glm::vec3 left = glm::cross(up, f);
        if (glm::dot(left, left) > 1e-8f)
        {
            const glm::vec3 l = glm::normalize(left);
            h.carriedAxes     = glm::mat3{f, l, glm::cross(f, l)};
        }
    }
    h.axesForward    = get3(v, 52);
    h.axesUp         = get3(v, 55);
    h.outOfEnt       = static_cast<int>(v[outOfEntityField]);
    h.outOf          = get3(v, 59);
    h.carriedGrip    = intIn(v[62], -1, 1);
    h.carriedGripCos = v[63];
    h.leaveFlip      = za::clamp(v[64], 0.f, 1.f);
    h.leaveSlot      = intIn(v[65], -1, weapons::numSlots - 1);
    return h;
}

// vr_mp_drawn's B3f parts of a hand: its ground spot, the weapon lying nearest it and how it would take it (the reverse
// grip's choice and cosine), and the hand's place and angles.
void printGround(const Spot& spot, int nearest, int choice, float cosine, const glm::vec3& hand, const glm::vec3& rot)
{
    Con_Printf(" gs=%d,%d rev=%d,%d,%.2f at=%.2f,%.2f,%.2f rot=%.1f,%.1f,%.1f",
               spot.entity,
               spot.index,
               nearest,
               choice,
               cosine,
               hand.x,
               hand.y,
               hand.z,
               rot.x,
               rot.y,
               rot.z);
}

// vr_mp_drawn: the held weapons' hotspots as this client draws them ("mp_drawn_own:", world) and, hosting, as the
// server places each player's ("mp_drawn_sv:"): the multiplayer harness compares them.
void printHand(const char* prefix, int ent, int hand, const Hand& h, const glm::vec3* spots)
{
    Con_Printf("%s: ent=%d hand=%d drawn=%d slot=%d mirrored=%d help=%d carrying=%d axes=%d flip=%.2f outof=%d",
               prefix,
               ent,
               hand,
               h.drawn ? 1 : 0,
               h.slot,
               h.mirrored ? 1 : 0,
               h.helpKind,
               h.carrying ? 1 : 0,
               h.axesKnown ? 1 : 0,
               h.flip,
               h.outOfEnt);
    for (int i = 0; i < maxSpots; i++)
    {
        if (h.spotType[i] != 0)
        {
            Con_Printf(" hs%d=%d,%.2f,%.2f,%.2f", i, h.spotType[i], spots[i].x, spots[i].y, spots[i].z);
        }
    }
}

} // namespace qvr::heldpose
