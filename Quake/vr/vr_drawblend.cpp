// vr_drawblend.cpp -- a gun drawn from a holster eases from its holstered pose into the hand, and one holstered eases
// from the hand into the holster (archive/ROUND21.md, "Holster draw blend; holster defaults; body calibration kept"). A weapon
// caught from a force grab eases in the same way from where it flew (QVR_SVC_CATCHBLEND, vr_forcegrab_catch_blend), and
// one passed from the other hand from where that hand held it (the hand switch, vr_weapon_pass_blend).
//
// The server swaps the models at once (the hand's STAT_WEAPON / STAT_QVR_WEAPONMODEL2, the holster's
// STAT_QVR_HOLSTERWEAPONMODEL*): the view sees a gun appear in a hand and, a frame either side, go from a holster (or
// the other way), and eases the drawn gun between the two places. Visual only: the aim, the muzzle, the shots, the
// two-handed grips and the melee use the gun's real place in the hand from the first frame (it can be fired at once).
//
// The start pose is kept in the frame of where the gun is going (the hand's gun, or the holster's), so the gun follows
// the hand (or the body) as it comes: drawn = target * blend(offset, k), k from 1 to 0 on an ease-out. The turn is a
// quaternion slerp from the identity to the offset's turn taken the short way (its sign flipped when its w < 0): the
// gun turns by at most 180 degrees, straight to where it is going, and the angle left shrinks monotonically.

#include "vr_drawblend.hpp"
#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_items.h"
#include "common.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "vr_hands.hpp"
#include "vr_protocol.hpp"
#include "vr_body.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_holster.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "tunables/vr_tunables_misc_w.hpp"
#include "vr_flatfgrab.hpp"
#include "vr_geom.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_view.hpp"
#include "vr_view_internal.hpp"

#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "vr_api_host.h"


namespace qvr::drawblend
{
namespace
{

// A model change and the other end of it (the holster it came from or went to, the hand at it) are at most this far
// apart (seconds): the stats of the hand and the holster come in the same update, but a hand may leave a holster's
// reach the frame it takes the gun.
constexpr double pairing = 0.25;

struct DrawblendPose
{
    glm::vec3 pos{0.f};
    glm::quat rot{1.f, 0.f, 0.f, 0.f};
};

// An alias entity's pose, from its origin and angles (their pitch is the other way).
[[nodiscard]] DrawblendPose poseOf(const float origin[3], const float angles[3])
{
    glm::vec3 f, r, u;
    hands::angleVectors({-angles[0], angles[1], angles[2]}, f, r, u);
    return {{origin[0], origin[1], origin[2]}, glm::normalize(glm::quat_cast(glm::mat3{f, -r, u}))};
}

[[nodiscard]] DrawblendPose poseOf(const entity_t& e)
{
    return poseOf(e.origin, e.angles);
}

void setPose(entity_t& e, const DrawblendPose& p)
{
    const glm::mat3 m = glm::mat3_cast(p.rot);
    const glm::vec3 a = hands::anglesFromVectors(glm::normalize(m[0]), glm::normalize(m[2]));
    const glm::vec3 angles{-a.x, a.y, a.z};
    for (int i = 0; i < 3; i++)
    {
        e.origin[i] = p.pos[i];
        e.angles[i] = angles[i];
    }
}

struct Blend
{
    bool          on{false};
    double        start{0.0};
    float         time{0.f};
    DrawblendPose offset; // where it started, in the frame of where it is going
};

// A force grab's catch (QVR_SVC_CATCHBLEND), until the hand shows the gun (at most `pairing` apart).
struct Catch
{
    bool          on{false};
    DrawblendPose from; // where the weapon was drawn, flying
    double        at{-1e9};
};

// Starts `b`: from `from` (a world pose) to `to` (this frame's), over `time` seconds.
void start(Blend& b, const DrawblendPose& from, const DrawblendPose& to, float time)
{
    const glm::quat inv = glm::inverse(to.rot);
    b.offset.pos        = inv * (from.pos - to.pos);
    b.offset.rot        = glm::normalize(inv * from.rot);
    if (b.offset.rot.w < 0.f)
    {
        b.offset.rot = -b.offset.rot; // the same turn, the short way round
    }
    b.on    = true;
    b.start = vr_gametime;
    b.time  = time;
}

// The share of the offset left (1 at the start, 0 at the end: an ease-out cubic, quick at first, settling in); turns
// `b` off once done.
[[nodiscard]] float remaining(Blend& b)
{
    if (!b.on)
    {
        return 0.f;
    }
    const double u = b.time > 0.f ? (vr_gametime - b.start) / b.time : 1.0;
    if (u >= 1.0 || u < 0.0)
    {
        b.on = false;
        return 0.f;
    }
    const float left = 1.f - static_cast<float>(u);
    return left * left * left;
}

// `to` moved and turned by the share `k` of the offset (the turn from the identity, the short way).
[[nodiscard]] DrawblendPose blended(const DrawblendPose& to, const Blend& b, float k)
{
    const glm::quat identity{1.f, 0.f, 0.f, 0.f};
    return {to.pos + to.rot * (b.offset.pos * k), glm::normalize(to.rot * glm::slerp(identity, b.offset.rot, k))};
}

struct HandState
{
    const qmodel_t* model{nullptr}; // the gun it held last frame (null: none)
    double          gainedAt{-1e9}; // when it last took one
    DrawblendPose   drawn;          // where it was drawn
    int             hovered{-1};    // the holster it was last at, and when
    double          hoveredAt{-1e9};
    const qmodel_t* lost{nullptr}; // the gun it last let go of: where, when, at which holster
    DrawblendPose   lostPose;
    double          lostAt{-1e9};
    int             lostHolster{-1};
    Blend           blend;
};

struct HolsterState
{
    const qmodel_t* model{nullptr}; // the gun it showed last frame
    DrawblendPose   drawn;          // where it was drawn, and when last with a gun
    double          shownAt{-1e9};
    double          changedAt{-1e9}; // when its gun last changed (put in, taken out)
    Blend           blend;
};


// split18: each seat's (seat::Part::DrawBlend): its hands' and holsters' draws, the guns its hands caught. One set had
// a seat with no gun in a hand restart the other seat's draw into that hand every frame, from its own holster: the gun
// drawn far from the hand holding it (at the other player), out of its own view
struct SeatBlends
{
    Catch        catches[2];
    HandState    handStates[2];
    HolsterState holsterStates[body::HolsterCount];
};
[[nodiscard]] SeatBlends& blends()
{
    return seat::part<SeatBlends>(seat::current(), seat::Part::DrawBlend);
}

[[nodiscard]] bool sameGun(const qmodel_t* a, const qmodel_t* b)
{
    return a && b && view::sameGun(a, b);
}

// The holster a hand is at this frame, -1 if none.
[[nodiscard]] int holsterAt(const hands::State& s, int hand)
{
    for (int h = 0; h < body::HolsterCount; h++)
    {
        if (s.hotspot[hand] == body::holsterHotspot(static_cast<body::Holster>(h)))
        {
            return h;
        }
    }
    return -1;
}

// Where the other hand last drew `model` if it let go of it in this very update: `model` has just appeared in `hand`,
// so it was passed across (the hand switch, QC VRSwitchWeaponHands); null otherwise. Both stats change in one update,
// but the view places the main hand first: the other hand may have let go already this frame, or be about to (its stat
// says, its state not yet). Two guns of one kind, one in each hand, stay apart: the other must have lost its own.
[[nodiscard]] const DrawblendPose* passedFrom(int hand, const qmodel_t* model)
{
    const int        other = hand == HAND_MAIN ? HAND_OFF : HAND_MAIN;
    const HandState& o     = blends().handStates[other];
    if (o.lostAt == vr_gametime && sameGun(o.lost, model))
    {
        return &o.lostPose;
    }
    const int stat = other == HAND_MAIN ? int{STAT_WEAPON} : int{STAT_QVR_WEAPONMODEL2};
    return sameGun(o.model, model) && !sameGun(view_detail::precachedModel(cl.stats[stat]), model) ? &o.drawn : nullptr;
}

} // namespace

void hand(const hands::State& s, int hand, entity_t& e, bool gun)
{
    HandState&            st    = blends().handStates[hand];
    const qmodel_t* const model = gun ? e.model : nullptr;
    if (const int h = holsterAt(s, hand); h >= 0)
    {
        st.hovered   = h;
        st.hoveredAt = vr_gametime;
    }
    const int recent = vr_gametime - st.hoveredAt <= pairing ? st.hovered : -1;

    if (model != st.model && !sameGun(model, st.model)) // (a morph to the other ammo's model is the same gun)
    {
        st.blend.on = false;
        if (model)
        {
            st.gainedAt = vr_gametime;
        }
        if (st.model)
        {
            // Let go of (holstered, thrown, passed): a holster that takes it at once eases it in from here.
            st.lost        = st.model;
            st.lostPose    = st.drawn;
            st.lostAt      = vr_gametime;
            st.lostHolster = recent;
        }
        // Passed from the other hand, which let go of it in this very update: first, whatever holster this hand is at.
        // (Before 2026-11-12 the holster came first: flat play's swap key passes a melee weapon held alone with the
        // free hand at its guard, by the hip holster, and the axe was eased in from the holster, turned 177 degrees,
        // 25 units off, out of sight under the view for 9 frames; vr_flatswap_test 3.)
        const float                passTime = vr_weapon_pass_blend.value;
        const DrawblendPose* const passed   = model ? passedFrom(hand, model) : nullptr;
        if (passed && passTime > 0.f)
        {
            start(st.blend, *passed, poseOf(e), passTime);
        }
        const float time = vr_weapon_draw_blend.value;
        if (model && !passed && recent >= 0 && time > 0.f)
        {
            // Taken from the holster the hand is at, which showed this gun a moment ago.
            const HolsterState& from = blends().holsterStates[recent];
            if (sameGun(from.model, model) && vr_gametime - from.shownAt <= pairing)
            {
                start(st.blend, from.drawn, poseOf(e), time);
            }
        }
    }
    // Taken by H's hand where it lay: turned about the hand from how it lay, the grip in the fingers all the way.
    if (glm::quat lay; model && !st.blend.on && st.gainedAt == vr_gametime && model != st.model &&
                       vr_forcegrab_catch_blend.value > 0.f && flatfgrab::layTurn(hand, lay))
    {
        const DrawblendPose to   = poseOf(e);
        const glm::quat     turn = lay * glm::inverse(to.rot);
        start(st.blend, {s.pos[hand] + turn * (to.pos - s.pos[hand]), lay}, to, vr_forcegrab_catch_blend.value);
        blends().catches[hand].on = false;
    }
    st.model = model;

    // Caught from a force grab (the catch and the gun's stats come in the same update, either first): eased in from
    // where the weapon flew.
    Catch& c = blends().catches[hand];
    if (c.on && za::fabs(vr_gametime - c.at) > pairing)
    {
        c.on = false;
    }
    if (c.on && model && !st.blend.on && vr_gametime - st.gainedAt <= pairing)
    {
        if (const float time = vr_forcegrab_catch_blend.value; time > 0.f)
        {
            start(st.blend, c.from, poseOf(e), time);
        }
        c.on = false;
    }

    if (const float k = remaining(st.blend); k > 0.f && model)
    {
        const DrawblendPose to    = poseOf(e);
        const DrawblendPose drawn = blended(to, st.blend, k);
        setPose(e, drawn);
        if (vr_debug_draw_blend.value != 0.f)
        {
            // (Debug > Tests; the first line of a blend is its start: k 1.)
            const float turnLeft = 2.f * za::acos(za::clamp(za::fabs(glm::dot(drawn.rot, to.rot)), 0.f, 1.f)) * 57.29578f;
            Con_Printf("draw blend: %s hand k %.3f, %.2f units and %.1f deg left, at %.2f %.2f %.2f, its place %.2f %.2f %.2f\n",
                       hand == HAND_MAIN ? "main" : "off",
                       k,
                       glm::distance(drawn.pos, to.pos),
                       turnLeft,
                       drawn.pos.x,
                       drawn.pos.y,
                       drawn.pos.z,
                       to.pos.x,
                       to.pos.y,
                       to.pos.z);
        }
    }
    if (model)
    {
        st.drawn = poseOf(e);
    }
}

void holster(const hands::State& s, int holster, entity_t* e, bool live)
{
    (void)s;
    HolsterState&         st    = blends().holsterStates[holster];
    const qmodel_t* const model = live && e ? e->model : nullptr;
    if (model != st.model)
    {
        st.changedAt = vr_gametime;
        st.blend.on  = false;
    }

    // A gun let go of at this holster a moment ago, and in it now (as it changed): eased in from where the hand held it.
    const float time = vr_weapon_holster_blend.value;
    for (int hand = 0; hand < 2 && model && time > 0.f && !st.blend.on; hand++)
    {
        HandState& h = blends().handStates[hand];
        if (h.lostHolster == holster && sameGun(h.lost, model) && vr_gametime - h.lostAt <= pairing &&
            vr_gametime - st.changedAt <= pairing)
        {
            start(st.blend, h.lostPose, poseOf(*e), time);
            h.lost = nullptr; // once
        }
    }
    st.model = model;

    if (const float k = remaining(st.blend); k > 0.f && model)
    {
        const DrawblendPose to    = poseOf(*e);
        const DrawblendPose drawn = blended(to, st.blend, k);
        setPose(*e, drawn);
    }
    if (model)
    {
        st.drawn   = poseOf(*e);
        st.shownAt = vr_gametime;
    }
}

void parseCatch()
{
    const int hand = MSG_ReadByte();
    const int ent  = MSG_ReadShort();
    float     origin[3], angles[3];
    for (float& v : origin)
    {
        v = MSG_ReadFloat();
    }
    for (float& v : angles)
    {
        v = MSG_ReadFloat();
    }
    if (hand != HAND_OFF && hand != HAND_MAIN)
    {
        return;
    }

    // Where this client drew it last (its interpolated pose; still there: its removal comes with this update), else
    // where the server had it.
    Catch&     c     = blends().catches[hand];
    const bool drawn = ent > 0 && ent < cl.num_entities && cl_entities[ent].model &&
                       glm::distance(glm::vec3{cl_entities[ent].origin[0],
                                               cl_entities[ent].origin[1],
                                               cl_entities[ent].origin[2]},
                                     geom::vec(origin)) < 48.f;
    c.from           = drawn ? poseOf(cl_entities[ent]) : poseOf(origin, angles);
    c.at             = vr_gametime;
    c.on             = true;
}

void reset(const SeatCtx& ctx)
{
    seat::resetPart<SeatBlends>(ctx.mutableSeat(), seat::Part::DrawBlend);
}

} // namespace qvr::drawblend
