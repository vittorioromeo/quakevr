// vr_move_fields.hpp -- compile-time coverage of the two move codecs.
//
// A structured binding has exactly as many names as the aggregate has data
// members, including fields added in padding. Check every bound object (and
// every element of an array) against the addresses actually consumed by the
// raw and delta visitors. No layout arithmetic, object bytes or runtime work.
// A new member must be bound here AND reached by BOTH codecs.
#pragma once

#include "vr_move.hpp"
#include "Zancle/Base/SizeT.hpp"

namespace qvr::movefields
{
struct Coverage
{
    const void* seen[768]{};
    int         count{};

    constexpr void touch(const auto& leaf)
    {
        seen[count++] = &leaf;
    }

    constexpr bool complete(const auto& leaf) const
    {
        for (int i = 0; i < count; ++i)
            if (seen[i] == &leaf)
                return true;
        return false;
    }

    template <class T, za::SizeT N>
    constexpr bool complete(const T (&array)[N]) const
    {
        for (const auto& element : array)
            if (!complete(element))
                return false;
        return true;
    }

    template <class... Ts>
    constexpr bool all(const Ts&... fields) const
    {
        return (complete(fields) && ...);
    }

#define QVR_CHECK_FIELDS(Type, ...)                   \
    constexpr bool complete(const Type& record) const \
    {                                                 \
        const auto& [__VA_ARGS__] = record;           \
        return all(__VA_ARGS__);                      \
    }

    QVR_CHECK_FIELDS(VrHandMove, pos, rot, vel, throwVel, velMag, angVel, throwFlick, throwPos, throwAge, tracked, ownVel)
    QVR_CHECK_FIELDS(VrDrawnHand, flags, handOrigin, handAngles, curl, thumb, weaponModel, weaponFrame, weaponSkin, weaponOrigin, weaponAngles)
    QVR_CHECK_FIELDS(bodyaction::State, kind, flags, since, speed, aimRel, normal, ahead)
    QVR_CHECK_FIELDS(VrKick, flags, hip, foot)
    QVR_CHECK_FIELDS(VrLegs::Part, at, rot, length)
    QVR_CHECK_FIELDS(VrLegs, shown, part, shape, revision)
    QVR_CHECK_FIELDS(VrBodyPose, valid, yaw, headHeight, standingHeight, leanHold, action)
    QVR_CHECK_FIELDS(VrDrawnHolsters, valid, at, weapons, mirrored, model, frame, skin, origin, angles)
    QVR_CHECK_FIELDS(VrDrawnGear, shown, mirrored, model, frame, skin, scale, origin, angles, pouchKind, pouchCount, pouchKind2, pouchCount2, wrist)
    QVR_CHECK_FIELDS(VrDrawnLamp, lid, size16, lighterAt, lighterRot, flags, origin, rot, range)
    QVR_CHECK_FIELDS(
        VrMove,
        headAngles,
        vrYaw,
        hands,
        headVel,
        muzzlePos,
        armStroke,
        vrBits0,
        teleportTarget,
        hotspots,
        roomscaleMove,
        buttons,
        sawCord,
        handDrop,
        handSynth,
        origin,
        headPos,
        shotRot,
        loadPort,
        loadPortAxis,
        loadPortFace,
        launchOfs,
        magBox,
        ammoPouch,
        lampLit,
        poseClock,
        lampLens,
        lampDir,
        lampRange,
        lampCos,
        light,
        drawn,
        body,
        holsters,
        lamp,
        gear,
        pressButton,
        pressHand,
        kick,
        legs)
#undef QVR_CHECK_FIELDS
};

// A fully populated move exercises every optional branch which sends fields.
// The bot-only solved hand is a strict subset of the normally drawn hand.
constexpr void populate(VrMove& m)
{
    m.kick.flags       = VrKick::active | VrKick::posed;
    m.legs.shown       = (1 << (2 * VrLegs::parts)) - 1;
    m.lampLit          = true;
    m.body.valid       = true;
    m.body.action.kind = bodyaction::Kick;
    m.holsters.valid   = true;
    m.holsters.weapons = (1 << VrDrawnHolsters::count) - 1;
    m.gear.shown       = (1 << VrDrawnGear::count) - 1;
    m.lamp.flags       = VrDrawnLamp::placedBit | VrDrawnLamp::litBit | VrDrawnLamp::lighterBit;
    for (auto& h : m.drawn)
        h.flags = VrDrawnHand::handBit | VrDrawnHand::weaponBit;
}
} // namespace qvr::movefields
