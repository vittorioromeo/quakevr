// vr_moveguard.cpp -- see vr_moveguard.hpp.

#include "vr_moveguard.hpp"
#include "vr_connection.hpp"

#include "cvars/vr_cvars_mp.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "vr_engine_server.hpp"
#include "vr_move.hpp"
#include "vr_move_impulses.hpp"
#include "vr_heldpose_wire.hpp"
#include "vr_hand_angles.hpp"
#include "vr_mpavatar.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Base/Limits.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::moveguard
{
namespace
{

// The server's per client counts and room-scale budgets (the main thread's: the server's frame).
struct Slot
{
    Counts counts;
    float  walkLeft{-1.f}; // metres of room-scale walk saved up (-1: full, a new player)
};
seat::PerConnection<Slot, seat::Replication::Authoritative> slots{"movement limits"};

// Place `p` (world) within `most` of `base`; a place at the world's origin is none (a hand the client had no pose for,
// a lamp unlit, a magazine absent: kept as it is).
void moveguardPlace(glm::vec3& p, const glm::vec3& base, float most, int& held)
{
    if (p != glm::vec3{0.f})
    {
        p = base + within(p - base, most, held);
    }
}

[[nodiscard]] float sizeOf(const glm::vec3& v)
{
    return glm::length(v);
}

[[nodiscard]] float sizeOf(float v)
{
    return za::abs(v);
}

// Legs a body can have: each joint in reach, a true rotation, no part longer or fatter than a leg.
[[nodiscard]] bool legsHold(const VrLegs& legs, float upm)
{
    if (legs.shown >= 2 * VrLegs::striking)
    {
        return false;
    }
    for (const auto& side : legs.part)
    {
        for (const VrLegs::Part& part : side)
        {
            const float turn = glm::dot(part.rot, part.rot);
            if (!(glm::length(part.at) <= legReachMetres * upm) || !(turn > 0.9f && turn < 1.1f) ||
                !(part.length >= 0.5f && part.length <= 2.f))
            {
                return false;
            }
        }
    }
    for (const auto& part : legs.shape)
    {
        for (const glm::vec3& c : part)
        {
            if (!(za::abs(c.x) <= legWideMetres * upm && za::abs(c.y) <= legWideMetres * upm &&
                  za::abs(c.z) <= legLongMetres * upm))
            {
                return false;
            }
        }
    }
    return true;
}

} // namespace

Held guard(VrMove& m, const glm::vec3& base, float upm, int slot)
{
    Held        h;
    const float reach = reachMetres * upm;
    // (vr_mp_guard_debug: each held value named, its size and its bound; under 1, also each over that share of it)
    const float share = vr_mp_guard_debug.value;
    const auto  told  = [&](const char* what, int i, int before, int now, float size, float most)
    {
        if (share > 0.f && (now != before || size > most * share))
        {
            Con_Printf("mp_guard_%s: slot=%d %s[%d] %.3f of %.3f\n", now != before ? "held" : "near", slot, what, i, size, most);
        }
    };
    const auto spot = [&](glm::vec3& p, const char* what, int i)
    {
        const int   before = h.places;
        const float size   = p == glm::vec3{0.f} ? 0.f : glm::length(p - base);
        moveguardPlace(p, base, reach, h.places);
        told(what, i, before, h.places, size, reach);
    };
    const auto fast = [&](auto& v, float most, const char* what, int i)
    {
        const int   before = h.speeds;
        const float size   = sizeOf(v);
        v                  = within(v, most, h.speeds);
        told(what, i, before, h.speeds, size, most);
    };
    for (int i = 0; i < 2; i++)
    {
        VrHandMove& hand = m.hands[i];
        spot(hand.pos, "pos", i);
        spot(hand.tracked, "tracked", i);
        fast(hand.vel, speedMost, "vel", i);
        fast(hand.ownVel, speedMost, "ownVel", i);
        fast(hand.throwVel, speedMost, "throwVel", i);
        fast(hand.throwFlick, speedMost, "throwFlick", i);
        fast(hand.velMag, speedMost, "velMag", i);
        fast(hand.angVel, spinMost, "angVel", i);
        // Where a throw left the hand: QC's back-projection starts it there (at most 0.3 s ago: vr_carry.qc
        // VR_Throw_BackProject), so within reach and as far as he can have moved since. Held, not counted: it comes
        // from the hand's history, which an honest player's spawn or teleport leaves far behind him for a moment.
        const float age       = ZA_ISFINITE(hand.throwAge) ? za::clamp(hand.throwAge, 0.f, 0.3f) : 0.3f;
        int         uncounted = 0;
        moveguardPlace(hand.throwPos, base, reach + age * za::max(sv_maxvelocity.value, 0.f), uncounted);
    }
    fast(m.headVel, speedMost, "headVel", 0);
    spot(m.headPos, "headPos", 0);
    spot(m.lampLens, "lampLens", 0);
    for (int i = 0; i < 2; i++)
    {
        spot(m.muzzlePos[i], "muzzlePos", i);
        spot(m.loadPort[i], "loadPort", i);
        m.launchOfs[i] = within(m.launchOfs[i], launchMetres * upm, h.places);
        if (m.magBox[i][1] != glm::vec3{0.f}) // (none: all zero)
        {
            moveguardPlace(m.magBox[i][0], base, reach, h.places);
            for (int k = 1; k < 4; k++)
            {
                m.magBox[i][k] = within(m.magBox[i][k], boxMetres * upm, h.places);
            }
        }
    }
    // A reported leg must start inside the player's box and end within reach.
    // Reject the whole path on a bad sample so the server uses its own estimate.
    if (m.kick.kind() == VrKick::Kind::Invalid)
    {
        m.kick = {};
        h.places++;
    }
    else if (m.kick.tracked())
    {
        const auto& k     = m.kick;
        const float power = glm::dot(k.hip, k.hip);
        if ((k.flags & VrKick::jump) || !(power > 0.f && power <= 13.f * 13.f && VrKick::inReach(k.foot)))
        {
            m.kick = {};
            h.places++;
        }
    }
    else if (m.kick.kind() == VrKick::Kind::Posed)
    {
        const auto& hip     = m.kick.hip;
        const auto& foot    = m.kick.foot;
        const auto  forward = hands::forward({0.f, m.headAngles.y, 0.f});
        if (!(m.kick.flags & VrKick::active) || !(glm::dot(foot - hip, forward) > 0.f) ||
            !(glm::dot(hip, hip) <= 16.f * 16.f && glm::dot(foot, foot) <= 48.f * 48.f &&
              glm::dot(foot - hip, foot - hip) <= 48.f * 48.f))
        {
            m.kick = {};
            h.places++;
        }
    }
    if (m.legs.shown && !legsHold(m.legs, upm)) // (written to be false for a value not a number)
    {
        m.legs = {};
        h.places++;
    }
    // (Not the hands and holsters as drawn, nor the ammo pouch: the other players' drawing of him, and places no hand
    // reaches past its own bound -- the last frame's view, a frame behind his origin at a spawn or a teleport.)
    return h;
}

float slotScale(int slot)
{
    float scale = 0.f;
    return mpavatar::serverWorldScale(slot, scale) ? scale : scaleFloor;
}

void roomscale(int slot, float v[3], double dt, float upm)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD || !(dt > 0.0))
    {
        return;
    }
    Slot& s = slots.get(slot);
    if (budget(s.walkLeft, v, dt, upm))
    {
        s.counts.walks++;
    }
}

float walkLeft(int slot)
{
    return slot >= 0 && slot < MAX_SCOREBOARD ? slots.get(slot).walkLeft : -1.f;
}

void count(int slot, const Held& h)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        Counts& c = slots.get(slot).counts;
        c.moves++;
        c.places += h.places;
        c.speeds += h.speeds;
    }
}

void countFist(int slot, int n)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        slots.get(slot).counts.fists += n;
    }
}

void countSpot(int slot)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        slots.get(slot).counts.spots++;
    }
}

void countRewind(int slot)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        slots.get(slot).counts.rewinds++;
    }
}

Counts counts(int slot)
{
    return slot >= 0 && slot < MAX_SCOREBOARD ? slots.get(slot).counts : Counts{};
}

namespace
{

// A pair of legs as drawn, about a real body's size.
[[nodiscard]] VrLegs testLegs(float upm)
{
    VrLegs legs;
    legs.shown = (1 << (2 * VrLegs::parts)) - 1;
    for (int side = 0; side < 2; side++)
    {
        for (int part = 0; part < VrLegs::parts; part++)
        {
            legs.part[side][part].at = glm::vec3{0.f, side ? -0.1f : 0.1f, -0.1f - 0.45f * static_cast<float>(part)} * upm;
        }
    }
    for (auto& part : legs.shape)
    {
        for (int i = 0; i < VrLegs::corners; i++)
        {
            part[i] = glm::vec3{i & 1 ? 0.1f : -0.1f, i & 2 ? 0.1f : -0.1f, i & 4 ? 0.f : -0.45f} * upm;
        }
    }
    return legs;
}

// vr_moveguard_selftest: made-up moves through the bounds -- an honest one (a tall player's hands up, a long two-handed
// weapon's muzzle at arm's length, a fast real throw) untouched; a cheat's (a hand, a muzzle across the map, a
// supersonic throw, NaNs) held at the bounds, counted; the room-scale budget: a walk at a walking head's pace never
// cut, a speed hack's cut to it.
void selftest_f()
{
    testkit::Tally t;
    const auto     check = [&t](bool ok, const char* what) { t.check(ok, "moveguard", what); };
    const float    upm   = unitsPerMetre(1.2f);
    check(za::abs(upm - units::perMetre * scaleFloor) < 1e-3f, "a world scale under the floor: the floor's units");
    check(za::abs(unitsPerMetre(3.f) - units::perMetre * 3.f) < 1e-3f, "a giant's (world scale 3): his own");
    const glm::vec3 base{100.f, 200.f, 24.f};
    const float     m = units::perMetre * 1.2f; // (his places: at the default world scale)

    VrMove honest;
    honest.origin            = base;
    honest.headPos           = base + glm::vec3{8.f, 0.f, 1.2f * m};           // a 2.1 m player's eyes, leaning
    honest.hands[1].pos      = honest.headPos + glm::vec3{0.f, 0.f, 0.8f * m}; // his arm straight up
    honest.hands[1].tracked  = honest.hands[1].pos;
    honest.muzzlePos[1]      = honest.hands[1].pos + glm::vec3{0.f, 0.f, 1.2f * m}; // a rifle pointed up from it
    honest.loadPort[1]       = honest.hands[1].pos + glm::vec3{0.f, 0.f, 0.3f * m};
    honest.hands[0].pos      = base + glm::vec3{0.9f * m, 0.f, 0.f};
    honest.hands[1].vel      = glm::vec3{25.f, 0.f, 0.f}; // a hard real throw
    honest.hands[1].throwVel = glm::vec3{0.f, 28.f, 3.f};
    honest.hands[1].velMag   = 25.f;
    honest.hands[1].angVel   = glm::vec3{0.f, 0.f, 60.f};
    honest.hands[1].throwPos = honest.hands[1].pos;
    honest.hands[1].throwAge = 0.05f;
    honest.magBox[1][0]      = honest.hands[1].pos;
    honest.magBox[1][1]      = glm::vec3{0.1f * m, 0.f, 0.f};
    VrMove h                 = honest;
    Held   held              = guard(h, base, upm);
    check(held.places == 0 && held.speeds == 0, "an honest move: nothing held");
    check(h.muzzlePos[1] == honest.muzzlePos[1] && h.hands[1].pos == honest.hands[1].pos &&
              h.hands[1].throwVel == honest.hands[1].throwVel,
          "an honest move: its places and speeds as sent");

    h.kick.flags = VrKick::active | VrKick::posed;
    h.kick.hip   = {1.f, 2.f, -4.f};
    h.kick.foot  = {39.f, 2.f, 4.f};
    check(guard(h, base, upm).places == 0 && (h.kick.flags & VrKick::posed), "kick within reach kept");
    VrMove behind      = h;
    behind.kick.foot.x = -38.f;
    check(guard(behind, base, upm).places == 1 && !behind.kick.flags, "remote kick behind the player ignored");
    h.kick.foot.x = 100.f;
    check(guard(h, base, upm).places == 1 && !h.kick.flags, "remote kick beyond reach falls back to server path");

    h.kick.flags = 0x80 | VrKick::active | VrKick::posed;
    h.kick.foot  = {0.f, 36.f, 6.f};
    h.kick.hip   = {0.f, 12.f, 0.f};
    check(guard(h, base, upm).places == 0 && h.kick.tracked(), "tracked side kick kept");
    MoveImpulses queue;
    queue.add(7);
    queue.add(113);
    h.headAngles.y = 72.f;
    queue.attach(h);
    const auto strike = h.kick;
    h.kick            = {};
    queue.add(0);
    queue.attach(h);
    check(queue.take() == 7 && !queue.delivered.pose.tracked(), "earlier impulse cannot consume a strike");
    check(queue.take() == 113 && queue.delivered.pose.tracked() && queue.delivered.yaw == 72.f &&
              queue.delivered.pose.foot == strike.foot,
          "a merged move without a kick preserves queued sweep and facing");
    check(!queue.take() && !queue.delivered.pose.tracked(), "strike released when consumed");
    h.kick               = strike;
    const int backlogs[] = {16, 17, netmove::pressesMost};
    for (const int pending : backlogs)
    {
        for (int j = 0; j < netmove::pressesMost; ++j)
            queue.add(7);
        check(queue.canAcknowledge(0) && !queue.canAcknowledge(1), "buffered press reserves gameplay capacity");
        for (int j = 0; j < pending; ++j)
        {
            queue.add(j == 0 ? 113 : j);
            queue.attach(h);
        }
        check(!queue.canAcknowledge(0), "backlog closes the press window");
        for (int j = 0; j < netmove::pressesMost; ++j)
            check(queue.take() == 7, "recovery keeps prior backlog");
        check(queue.take() == 113 && queue.delivered.pose.tracked() && queue.delivered.yaw == 72.f,
              "first recovered strike keeps its pose");
        for (int j = 1; j < pending; ++j)
            check(queue.take() == j, "recovery preserves impulse order");
        check(!queue.take() && queue.canAcknowledge(0), "draining reopens the press window");
    }
    for (int j = 0; j < MoveImpulses::capacity; ++j)
        queue.add(1);
    queue.add(19);
    queue.attach(h);
    queue.keepNewest();
    check(queue.take() == 19 && queue.delivered.pose.tracked() && !queue.take(),
          "overflow and respawn preserve newest metadata");
    h.kick.hip.x = 100.f;
    check(guard(h, base, upm).places == 1 && !h.kick.flags, "excessive tracked kick power rejected");
    h.kick.flags  = 0x80 | VrKick::posed;
    h.kick.hip    = {1.f, 0.f, 0.f};
    h.kick.foot.y = ZA_FLOAT_NAN;
    check(guard(h, base, upm).places == 1 && !h.kick.flags, "invalid foot contact rejected");

    h      = honest;
    h.legs = testLegs(upm);
    check(guard(h, base, upm).places == 0 && h.legs.shown == 63, "legs as drawn kept");
    h.legs.shown |= VrLegs::striking;
    check(guard(h, base, upm).places == 0 && h.legs.own(0) && h.legs.own(1), "legs in a strike kept");
    h.legs.shown |= 2 * VrLegs::striking;
    check(guard(h, base, upm).places == 1 && !h.legs.shown, "a seventh leg part: no legs");
    h.legs                 = testLegs(upm);
    h.legs.part[1][2].at.x = 3.f * upm;
    check(guard(h, base, upm).places == 1 && !h.legs.shown, "a foot out of reach: no legs");
    h.legs               = testLegs(upm);
    h.legs.shape[2][5].x = 2.f * upm;
    check(guard(h, base, upm).places == 1 && !h.legs.shown, "a foot two metres long: no legs");
    h.legs                 = testLegs(upm);
    h.legs.part[0][1].at.z = ZA_FLOAT_NAN;
    check(guard(h, base, upm).places == 1 && !h.legs.shown, "a knee nowhere: no legs");
    h.legs                = testLegs(upm);
    h.legs.part[0][1].rot = glm::quat{0.f, 0.f, 0.f, 0.f};
    check(guard(h, base, upm).places == 1 && !h.legs.shown, "a shin turned by no rotation: no legs");
    h.legs                   = testLegs(upm);
    h.legs.part[1][0].length = 9.f;
    check(guard(h, base, upm).places == 1 && !h.legs.shown, "a thigh stretched ninefold: no legs");

    VrMove cheat            = honest;
    cheat.hands[1].pos      = base + glm::vec3{5000.f, 0.f, 0.f};
    cheat.muzzlePos[1]      = base + glm::vec3{0.f, -3000.f, 0.f};
    cheat.loadPort[0]       = base + glm::vec3{0.f, 0.f, 900.f};
    cheat.hands[1].throwVel = glm::vec3{1000.f, 0.f, 0.f};
    cheat.hands[1].velMag   = 1e6f;
    cheat.hands[0].vel      = glm::vec3{ZA_FLOAT_NAN, 0.f, 0.f};
    cheat.launchOfs[1]      = glm::vec3{4000.f, 0.f, 0.f};
    cheat.magBox[1][1]      = glm::vec3{500.f, 0.f, 0.f};
    held                    = guard(cheat, base, upm);
    const float reach       = reachMetres * upm;
    check(held.places == 5 && held.speeds == 3,
          va("a cheat's move: 5 places and 3 speeds held (%d, %d)", held.places, held.speeds));
    check(za::abs(glm::length(cheat.hands[1].pos - base) - reach) < 1e-2f, "a hand across the map: at the reach");
    check(za::abs(glm::length(cheat.muzzlePos[1] - base) - reach) < 1e-2f && cheat.muzzlePos[1].y < base.y,
          "a muzzle across the map: at the reach, the way it was sent");
    check(za::abs(glm::length(cheat.hands[1].throwVel) - speedMost) < 1e-3f, "a supersonic throw: a real arm's");
    check(cheat.hands[1].velMag == speedMost && cheat.hands[0].vel == glm::vec3{0.f}, "a speed's size held, a NaN zero");
    check(za::abs(glm::length(cheat.launchOfs[1]) - launchMetres * upm) < 1e-2f, "a launch offset held");
    check(za::abs(glm::length(cheat.magBox[1][1]) - boxMetres * upm) < 1e-2f, "a magazine's half-axis held");

    VrMove none; // (no pose yet: all zero)
    held = guard(none, base, upm);
    check(held.places == 0 && held.speeds == 0 && none.hands[0].pos == glm::vec3{0.f}, "a move with no pose: untouched");

    VrMove late = honest; // (a throw's place far off: held to his reach and 0.3 s of his fastest, not counted)
    late.hands[1].throwPos = base + glm::vec3{5000.f, 0.f, 0.f};
    late.hands[1].throwAge = 6.f;
    held                   = guard(late, base, upm);
    check(held.places == 0 &&
              za::abs(glm::length(late.hands[1].throwPos - base) - (reach + 0.3f * sv_maxvelocity.value)) < 0.1f,
          "a throw's place far off: held, not counted");

    {
        VrMove far               = honest;
        far.hands[1].pos         = base + glm::vec3{0.f, 0.f, 10000.f};
        const glm::vec3 replayed = relative(far.hands[1].pos, base, upm);
        (void)guard(far, base, upm);
        // (the server's field from its base: the same place to a float's rounding; the walk's input is inputOf's on both)
        check(glm::length(replayed - (far.hands[1].pos - base)) < 1e-3f &&
                  relative(honest.hands[0].pos, base, upm) == honest.hands[0].pos - base,
              "the prediction's place: the server's, held or not");
    }
    check(speed(glm::vec3{0.f, 100.f, 0.f}) == glm::vec3{0.f, speedMost, 0.f}, "the prediction's speed: as the server's");

    // The room-scale budget (a slot of its own, put back after).
    const int  slot  = MAX_SCOREBOARD - 1;
    const Slot kept  = slots.get(slot);
    slots.get(slot)  = Slot{};
    const double dt  = 1.0 / 72.0;
    bool         cut = false;
    for (int i = 0; i < 72 * 10; i++) // 10 s at 3 m/s, a recentring's 14 units every second
    {
        float v[3]{3.f * upm, 0.f, 0.f};
        if (i % 72 == 0)
        {
            v[0] += 14.f / static_cast<float>(dt);
        }
        const float was = v[0];
        roomscale(slot, v, dt, upm);
        cut = cut || v[0] != was;
    }
    check(!cut && slots.get(slot).counts.walks == 0, "a walk at a walking head's pace, recentred: never cut");
    float gone = 0.f;
    for (int i = 0; i < 72; i++) // 1 s of a 100 m/s hack
    {
        float v[3]{100.f * upm, 0.f, 0.f};
        roomscale(slot, v, dt, upm);
        gone += v[0] * static_cast<float>(dt);
    }
    check(gone <= (walkMost + walkBurst) * upm + 1.f && slots.get(slot).counts.walks > 0,
          va("a speed hack: cut to the budget (%.0f units in 1 s)", gone));
    slots.get(slot) = kept;

    // A held prop's edict number shares the wire record with small hand offsets.
    heldpose::Hand pose;
    pose.outOfEnt       = 573;
    pose.carriedAxes[2] = pose.carriedAxes[0];
    float fields[heldpose::valueCount];
    heldpose::encode(pose, fields);
    bool valid = true;
    for (int i = 0; i < heldpose::valueCount; ++i)
        valid = valid && heldpose::validField(i, fields[i], 1024);
    const auto decoded = heldpose::decode(fields);
    check(valid && decoded.outOfEnt == pose.outOfEnt, "held prop above edict 256 survives the wire");
    check(!heldpose::validField(heldpose::outOfEntityField, 1024.f, 1024) &&
              !heldpose::validField(heldpose::outOfEntityField, -1.f, 1024) && !heldpose::validField(59, 573.f, 1024),
          "held prop and displacement use their own bounds");
    check(decoded.carriedAxes == glm::mat3{1.f}, "parallel carried axes keep a finite fallback frame");

    t.verdict("moveguard");
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_moveguard_selftest", selftest_f);
}

} // namespace qvr::moveguard
