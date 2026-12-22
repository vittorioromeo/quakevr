// Fitting and inspecting hands on the drawn rigs is local to the interactive client.
#include "vr_aggrip.hpp"
#include "vr_aggrip_internal.hpp"
#include "vr_agholds.hpp"
#include "vr_agarms.hpp"
#include "vr_agpose.hpp"
#include "vr_weapons.hpp"
#include "vr_testkit.hpp"
#include "vr_cvars_util.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include <glm/gtc/quaternion.hpp>

namespace qvr::aggrip
{
namespace
{
// vr_agrunt_grip_fit: gripFits' rows from the hands at rest of every kind drawn so far (each kind that ships another's
// poses, against that kind): the turn that keeps the weapon where it is on the hand (`aggrip fit: <kind> <hand>:
// <row>`; a kind not drawn yet: `... not drawn`).
void fit_f()
{
    for (int kind = 0; kind < aggrip::numKinds; kind++)
    {
        const int from = isAdKind(kind) ? kind : agpose::shippedKind(kind); // (AD's: no fit, defaultOf)
        for (int hand = aggrip::Main; hand <= aggrip::Off && from != kind; hand++)
        {
            glm::quat aK, gK, aF, gF;
            if (!agarms::restHand(kind, hand, aK, gK) || !agarms::restHand(from, hand, aF, gF))
            {
                Con_Printf("aggrip fit: %d %s: kind %d or %d not drawn\n", kind, handName(hand), kind, from);
                continue;
            }
            const glm::quat      fit = glm::normalize(glm::inverse(gK) * aK * glm::inverse(aF) * gF);
            const aggrip::Offset o   = aggrip::fromRigid(rigpose::Rigid{fit, glm::vec3{0.f}});
            Con_Printf("aggrip fit: %d %s:     {%d, aggrip::%s, %.1ff, %.1ff, %.1ff},\n",
                       kind,
                       handName(hand),
                       kind,
                       handName(hand),
                       o.angles.x,
                       o.angles.y,
                       o.angles.z);
        }
    }
}

// The weapon's frame in each hand's fist frame (as a weapon held is to your controller: x its barrel, z up; its place in
// hand lengths from the fist's middle): the mean of his All Weapons rows over the kinds he tuned (the grunt, the
// enforcer, the knight, the death knight, AD's death guard; the crossbow knight's are the death guard's), each carried
// into its kind's fist (vr_agrunt_grip_handframe_report prints these rows and how far each kind's row is from them).
struct FistRow
{
    int   kind; // (-1: every kind without its own)
    int   hand;
    float x, y, z, pitch, yaw, roll;
};
// clang-format off
constexpr FistRow fistGrips[] = {
    // (the ogre's, off id's own fists: the hole through each runs fore and aft on a hanging arm, its launcher's bar in it)
    {agpose::ogre, aggrip::Main, 0.f, -0.24f, 0.3f, -8.0f, 0.f, 0.f},
    {agpose::ogre, aggrip::Off, 0.f, -0.24f, 0.3f, -8.0f, 0.f, 0.f},
    {-1, aggrip::Main, 0.026f, 0.267f, -0.600f, -4.8f, 33.5f, -152.8f},
    {-1, aggrip::Off, 0.073f, -0.456f, 0.389f, -13.7f, -0.5f, 73.2f},
    {-1, aggrip::Second, 0.036f, 0.109f, -0.151f, -1.1f, -69.8f, -87.0f}, // (the fist's frame in the second grip's, his Second rows')
};
// clang-format on

[[nodiscard]] rigpose::Rigid rigidMul(const rigpose::Rigid& a, const rigpose::Rigid& b)
{
    return rigpose::Rigid{glm::normalize(a.rot * b.rot), a.pos + a.rot * b.pos};
}

[[nodiscard]] rigpose::Rigid rigidInv(const rigpose::Rigid& a)
{
    const glm::quat r = glm::inverse(a.rot);
    return rigpose::Rigid{r, -(r * a.pos)};
}

[[nodiscard]] rigpose::Rigid fistGrip(int kind, int hand, float handLen)
{
    for (const FistRow& f : fistGrips)
    {
        if (f.hand == hand && (f.kind == kind || f.kind < 0))
        {
            return aggrip::toRigid(aggrip::Offset{glm::vec3{f.x, f.y, f.z} * handLen, glm::vec3{f.pitch, f.yaw, f.roll}});
        }
    }
    return rigpose::Rigid{};
}

// A weapon's first Grip hotspot's turn (the helping hand's there, in the weapon's frame; none: unturned).
[[nodiscard]] glm::quat hotspotTurn(int slot)
{
    for (int i = 0; slot >= 0 && i < weapons::maxHotspots; i++)
    {
        const weapons::Hotspot h = weapons::hotspot(slot, i);
        if (h.type == weapons::HotspotType::Grip)
        {
            return aggrip::toRigid(aggrip::Offset{glm::vec3{0.f}, h.angles}).rot;
        }
    }
    return glm::quat{1.f, 0.f, 0.f, 0.f};
}

} // namespace

rigpose::Rigid autoGrip(int kind, int hand, int slot, const rigpose::Rigid& gripInFist, float handLen)
{
    if (hand == Second)
    {
        // The off hand's grip frame in the second grip's (its point added by the caller): its fist turned as the
        // hotspot's helping hand is, held as its own weapon would be (the Off row's).
        return rigidMul(rigpose::Rigid{hotspotTurn(slot), glm::vec3{0.f}},
                        rigidMul(fistGrip(kind, Second, handLen), gripInFist));
    }
    return rigidMul(rigidInv(gripInFist), fistGrip(kind, hand, handLen));
}

bool autoOffset(int kind, int slot, int hand, Offset& out)
{
    rigpose::Rigid gif;
    float          len = 1.f;
    if (!agarms::restFist(kind, hand == Main ? 0 : 1, gif, len))
    {
        return false;
    }
    rigpose::Rigid a = autoGrip(kind, hand, slot, gif, len);
    if (slot != allWeapons)
    {
        a = rigidMul(rigidInv(toRigid(global(kind, hand))), a); // (a weapon's own entry: on top of the kind's)
    }
    out = fromRigid(a);
    return true;
}

namespace
{
[[nodiscard]] bool sameKey(const agpose::Key& a, const agpose::Key& b)
{
    for (int i = 0; i < agpose::NumParts; i++)
    {
        if (a.v[i] != b.v[i])
        {
            return false;
        }
    }
    return true;
}

[[nodiscard]] bool sameOffset(const Offset& a, const Offset& b)
{
    return glm::length(a.pos - b.pos) < 0.001f && glm::length(a.angles - b.angles) < 0.01f;
}

constexpr int adKinds[2] = {agpose::adKnight, agpose::adCrossbow};
static_assert(aggrip::numKinds == agpose::numKinds, "every pose kind its own grips (unsharead)");

// The pose keys, IK stretch and grips of kind `a` tweaked (as the Rig Studio's Poses and Grips tabs set them): kind
// `b`'s must stay as they were.
void adUnshareTweak(testkit::Tally& t, int a, int b)
{
    const int ca = agpose::code(a, agpose::Gun, agpose::Aim, 0), cb = agpose::code(b, agpose::Gun, agpose::Aim, 0);
    const agpose::Key ka = agpose::value(ca), kb = agpose::value(cb);
    agpose::Key       k = ka;
    k.v[agpose::RPos].x += 3.f;
    agpose::set(ca, k);
    t.check(za::abs(agpose::value(ca).v[agpose::RPos].x - ka.v[agpose::RPos].x - 3.f) < 0.02f,
            "adunshare",
            va("%s's Aim key (rifle) took the tweak", agpose::kindTitle(a)));
    t.check(sameKey(agpose::value(cb), kb),
            "adunshare",
            va("%s's Aim key (rifle) unchanged by %s's tweak", agpose::kindTitle(b), agpose::kindTitle(a)));
    const float sb = agpose::stretch(b, agpose::Gun);
    agpose::setStretch(a, agpose::Gun, agpose::stretch(a, agpose::Gun) + 0.1f);
    t.check(agpose::stretch(b, agpose::Gun) == sb,
            "adunshare",
            va("%s's IK stretch unchanged by %s's", agpose::kindTitle(b), agpose::kindTitle(a)));
    const Offset gb = global(b, Main);
    Offset       g  = global(a, Main);
    g.pos.x += 3.f;
    set(a, allWeapons, Main, g);
    t.check(sameOffset(global(a, Main), g), "adunshare", va("%s's main grip took the tweak", agpose::kindTitle(a)));
    t.check(sameOffset(global(b, Main), gb),
            "adunshare",
            va("%s's main grip unchanged by %s's", agpose::kindTitle(b), agpose::kindTitle(a)));
}

// vr_adunshare_test (unsharead, 2026-12-03; no map needed): AD's death guard and crossbow knight are two pose kinds
// with nothing shared: distinct kinds and names, neither following the other's shipped keys nor the knight's (each
// value its own row: unsharead2); the shipped keys there (the crossbow knight's keys, IK stretch and grips that differ
// from the death guard's printed: equal at unsharead's copy, his own tuning since, bugsweep); a
// tweak of either's key, stretch or grip leaves the other's as it is (both ways); an old vr_agrunt_grips text (no
// adsplit mark) has its death guard entries copied to the crossbow knight once. Puts the three cvars back; ends on
// "adunshare: N passed, M failed".
QVR_DEBUG_CMD void adUnshareTest_f()
{
    testkit::Tally t;
    const int      dg = agpose::adKnight, xb = agpose::adCrossbow;
    t.check(dg != xb && ZA_STRCMP(agpose::kindTitle(dg), agpose::kindTitle(xb)) != 0, "adunshare", "two kinds, two names");
    t.check(!ZA_STRCMP(agpose::kindTitle(dg), "AD Death Guard") && !ZA_STRCMP(agpose::kindTitle(xb), "AD Crossbow Knight"),
            "adunshare",
            va("the names: %s, %s", agpose::kindTitle(dg), agpose::kindTitle(xb)));
    t.check(agpose::shippedKind(xb) != dg && agpose::shippedKind(dg) != xb,
            "adunshare",
            va("neither follows the other's keys (%d follows %d, %d follows %d)",
               dg,
               agpose::shippedKind(dg),
               xb,
               agpose::shippedKind(xb)));
    // (unsharead2: neither follows the knight (kind 2); every key and stretch of each its own row, so a change of the
    // knight's rows moves neither; the knight still follows the grunt's)
    constexpr int knight = 2;
    t.check(agpose::shippedKind(dg) == dg && agpose::shippedKind(xb) == xb,
            "adunshare",
            va("each AD knight its own shipped kind (%d follows %d, %d follows %d)",
               dg,
               agpose::shippedKind(dg),
               xb,
               agpose::shippedKind(xb)));
    const int bdg = agpose::shippedBorrowed(dg), bxb = agpose::shippedBorrowed(xb), bkn = agpose::shippedBorrowed(knight);
    Con_Printf("adunshare: shipped values from no row of their own: death guard %d, crossbow knight %d, knight %d\n",
               bdg,
               bxb,
               bkn);
    t.check(bdg == 0 && bxb == 0 && bkn > 0,
            "adunshare",
            va("an AD knight's shipped value from another's rows (death guard %d, crossbow knight %d; knight %d)", bdg, bxb, bkn));
    // (both start out equal: every code's shipped key)
    int codes = 0, keyed = 0, differ = 0;
    for (int klass = 0; klass < agpose::NumClasses; klass++)
    {
        for (int pose = 0; pose < 22 && agpose::isClass(klass); pose++)
        {
            for (int phase = 0; phase < agpose::maxStrikeKeys; phase++)
            {
                const agpose::Key a = agpose::shippedValue(agpose::code(dg, klass, pose, phase));
                const agpose::Key b = agpose::shippedValue(agpose::code(xb, klass, pose, phase));
                codes++;
                keyed += sameKey(a, agpose::Key{}) ? 0 : 1;
                if (!sameKey(a, b) && differ++ < 5)
                {
                    Con_Printf("adunshare: code %d: the crossbow knight's shipped key differs from the death guard's\n",
                               agpose::code(xb, klass, pose, phase));
                }
            }
        }
    }
    // (bugsweep: "both start out equal" held for unsharead's copied rows only; he has tuned the crossbow knight on its
    // own since (his promoted rows), so the differences are his, printed, not failed)
    t.check(keyed > 0, "adunshare", va("the death guard's shipped keys: %d of %d codes keyed", keyed, codes));
    int sdiff = 0, gdiff = 0;
    for (int klass = 0; klass < agpose::NumClasses; klass++)
    {
        sdiff += agpose::isClass(klass) && agpose::shippedStretch(dg, klass) != agpose::shippedStretch(xb, klass) ? 1 : 0;
    }
    for (int hand = 0; hand < NumHands; hand++)
    {
        gdiff += sameOffset(shipped(dg, allWeapons, hand), shipped(xb, allWeapons, hand)) ? 0 : 1;
        for (int slot = 0; slot < weapons::numSlots; slot++)
        {
            gdiff += sameOffset(shipped(dg, slot, hand), shipped(xb, slot, hand)) ? 0 : 1;
        }
    }
    Con_Printf(
        "adunshare: %d codes, %d keyed; the crossbow knight's own (his tuning): %d keys, %d classes' IK stretch, %d "
        "grips differ from the death guard's\n",
        codes,
        keyed,
        differ,
        sdiff,
        gdiff);
    // (a tweak of one leaves the other: both ways)
    const za::String poses{vr_agrunt_poses.string}, grips{vr_agrunt_grips.string}, stretch{vr_agrunt_ik_stretch.string};
    for (int i = 0; i < 2; i++)
    {
        adUnshareTweak(t, adKinds[i], adKinds[1 - i]);
        Cvar_Set("vr_agrunt_poses", poses.cStr());
        Cvar_Set("vr_agrunt_ik_stretch", stretch.cStr());
        Cvar_Set("vr_agrunt_grips", grips.cStr());
    }
    // (an old text: its death guard grip copied to the crossbow knight once, the text marked; a marked one never again)
    Cvar_Set("vr_agrunt_grips", "4 * 0 1 2 3 4 5 6;");
    t.check(sameOffset(global(xb, Main), Offset{glm::vec3{1.f, 2.f, 3.f}, glm::vec3{4.f, 5.f, 6.f}}),
            "adunshare",
            "an old death guard grip copied to the crossbow knight");
    t.check(ZA_STRSTR(vr_agrunt_grips.string, "adsplit;") == vr_agrunt_grips.string &&
                ZA_STRSTR(vr_agrunt_grips.string, "5 * 0 1 2 3 4 5 6;"),
            "adunshare",
            va("the old text written back marked: \"%s\"", vr_agrunt_grips.string));
    Cvar_Set("vr_agrunt_grips", "adsplit;4 * 0 1 2 3 4 5 6;");
    t.check(sameOffset(global(xb, Main), shipped(xb, allWeapons, Main)),
            "adunshare",
            "a marked text's death guard grip stays his own");
    Cvar_Set("vr_agrunt_grips", grips.cStr());
    t.check(!ZA_STRCMP(vr_agrunt_poses.string, poses.cStr()) && !ZA_STRCMP(vr_agrunt_grips.string, grips.cStr()) &&
                !ZA_STRCMP(vr_agrunt_ik_stretch.string, stretch.cStr()),
            "adunshare",
            "the cvars put back");
    t.verdict("adunshare");
}

// vr_agrunt_grip_handframe_report (rigauto4): his shipped All Weapons Main and Off rows against the grips carried into
// each kind's hand frames, for every kind drawn so far. Each row is carried into the kind's fist frame (restFist) and
// into the old hinge frame (restHand: the wrist to the middle, the elbow's hinge), places in hand lengths; per kind:
// how far (degrees / units) his row is from no row (the rest weapon's frame), from the mean of the other tuned kinds'
// rows carried back (hinge, fist: the transfer to a kind he has not tuned), from the grunt's row carried (hinge: the
// gripFits way; fist), and from the shipped carried grip (fistGrips, what a kind with no row draws); then the
// mean row to paste into fistGrips. Ends with "handframe report: done".
struct FrameSample
{
    bool           ok{false};
    rigpose::Rigid fist, hinge; // his row's weapon frame in the fist's, the hinge frame's (places in hand lengths)
    rigpose::Rigid inFist, inHinge;
    float          len{1.f};
};

constexpr int tunedKinds = 5; // (the crossbow knight's rows are the death guard's)

[[nodiscard]] float turnApartDeg(const glm::quat& a, const glm::quat& b)
{
    const float w = za::clamp(za::abs(glm::dot(glm::normalize(a), glm::normalize(b))), 0.f, 1.f);
    return 2.f * za::acos(w) * (180.f / 3.14159265f);
}

[[nodiscard]] rigpose::Rigid meanOf(const FrameSample* s, bool fist, int skip)
{
    glm::quat q{0.f, 0.f, 0.f, 0.f};
    glm::vec3 p{0.f};
    int       n = 0;
    glm::quat ref{1.f, 0.f, 0.f, 0.f};
    for (int k = 0; k < tunedKinds; k++)
    {
        if (!s[k].ok || k == skip)
        {
            continue;
        }
        const rigpose::Rigid& r = fist ? s[k].fist : s[k].hinge;
        ref                     = n == 0 ? r.rot : ref;
        const glm::quat a       = glm::dot(ref, r.rot) < 0.f ? -r.rot : r.rot;
        q                       = glm::quat{q.w + a.w, q.x + a.x, q.y + a.y, q.z + a.z};
        p += r.pos;
        n++;
    }
    return n == 0 ? rigpose::Rigid{} : rigpose::Rigid{glm::normalize(q), p / static_cast<float>(n)};
}

[[nodiscard]] rigpose::Rigid scaled(rigpose::Rigid r, float len)
{
    r.pos *= len;
    return r;
}

void handframeReport_f()
{
    for (int hand = aggrip::Main; hand <= aggrip::Second; hand++)
    {
        FrameSample s[aggrip::numKinds];
        for (int k = 0; k < aggrip::numKinds; k++)
        {
            glm::quat hn, g;
            if (!agarms::restFist(k, hand == aggrip::Main ? 0 : 1, s[k].inFist, s[k].len) ||
                !agarms::restHand(k, hand == aggrip::Main ? 0 : 1, hn, g))
            {
                continue;
            }
            const rigpose::Rigid row = aggrip::toRigid(aggrip::shipped(k, aggrip::allWeapons, hand));
            s[k].ok                  = true;
            s[k].inHinge             = rigpose::Rigid{glm::normalize(glm::inverse(hn) * g), glm::vec3{0.f}};
            // (Second: the fist's frame in the second grip's, row = that x the grip frame in the fist's)
            s[k].fist = scaled(hand == aggrip::Second ? rigidMul(row, rigidInv(s[k].inFist)) : rigidMul(s[k].inFist, row),
                               1.f / s[k].len);
            s[k].hinge = scaled(hand == aggrip::Second ? rigidMul(row, rigidInv(s[k].inHinge)) : rigidMul(s[k].inHinge, row),
                                1.f / s[k].len);
        }
        for (int k = 0; k < aggrip::numKinds; k++)
        {
            if (!s[k].ok)
            {
                Con_Printf("handframe %s %d: not drawn\n", handName(hand), k);
                continue;
            }
            const rigpose::Rigid row = aggrip::toRigid(aggrip::shipped(k, aggrip::allWeapons, hand));
            const float          L   = s[k].len;
            const auto           off = [&](const rigpose::Rigid& p, float& deg, float& u)
            {
                deg = turnApartDeg(row.rot, p.rot);
                u   = glm::distance(row.pos, p.pos);
            };
            const auto back = [&](const rigpose::Rigid& in, const rigpose::Rigid& c)
            { return hand == aggrip::Second ? rigidMul(scaled(c, L), in) : rigidMul(rigidInv(in), scaled(c, L)); };
            float d[6], u[6];
            off(rigpose::Rigid{}, d[0], u[0]);
            off(back(s[k].inHinge, meanOf(s, false, k)), d[1], u[1]);
            off(back(s[k].inFist, meanOf(s, true, k)), d[2], u[2]);
            off(back(s[k].inHinge, s[0].ok ? s[0].hinge : rigpose::Rigid{}), d[3], u[3]);
            off(back(s[k].inFist, s[0].ok ? s[0].fist : rigpose::Rigid{}), d[4], u[4]);
            off(aggrip::autoGrip(k, hand, -1, s[k].inFist, L), d[5], u[5]);
            const aggrip::Offset f = aggrip::fromRigid(s[k].fist);
            Con_Printf(
                "handframe %s %d: none %.0f/%.1f hingeMean %.0f/%.1f fistMean %.0f/%.1f hingeGrunt %.0f/%.1f "
                "fistGrunt %.0f/%.1f auto %.0f/%.1f | inFist %.2f %.2f %.2f %.1f %.1f %.1f len %.2f\n",
                handName(hand),
                k,
                d[0],
                u[0],
                d[1],
                u[1],
                d[2],
                u[2],
                d[3],
                u[3],
                d[4],
                u[4],
                d[5],
                u[5],
                f.pos.x,
                f.pos.y,
                f.pos.z,
                f.angles.x,
                f.angles.y,
                f.angles.z,
                L);
        }
        const aggrip::Offset m = aggrip::fromRigid(meanOf(s, true, -1));
        Con_Printf("handframe %s mean:     {aggrip::%s, %.3ff, %.3ff, %.3ff, %.1ff, %.1ff, %.1ff},\n",
                   handName(hand),
                   handName(hand),
                   m.pos.x,
                   m.pos.y,
                   m.pos.z,
                   m.angles.x,
                   m.angles.y,
                   m.angles.z);
    }
    Con_Printf("handframe report: done\n");
}

// vr_agrunt_grip_handframe_test (rigauto4): on every kind drawn so far, its hands' carried grips: the Seed from Hotspot
// offset (autoOffset) lays the carried grip back (an All Weapons entry on its own; a weapon's own on its kind's row);
// his rows win (every kind ships All Weapons rows for its hands: none carried). Leaves his rows as they were. Ends
// "handframe test: N passed,
// M failed" (none drawn: a failure).
void handframeTest_f()
{
    testkit::Tally t;
    int            drawn = 0;
    int            shot  = -1; // (the shotgun's slot: a weapon with a Grip hotspot)
    for (int s = 0; s < weapons::numSlots && shot < 0; s++)
    {
        shot = ZA_STRCMP(slotId(s), "progs/v_shot.mdl") == 0 ? s : -1;
    }
    const auto near = [](const rigpose::Rigid& a, const rigpose::Rigid& b)
    { return glm::distance(a.pos, b.pos) < 0.01f && turnApartDeg(a.rot, b.rot) < 0.1f; };
    for (int k = 0; k < aggrip::numKinds; k++)
    {
        for (int hand = aggrip::Main; hand <= aggrip::Second; hand++)
        {
            rigpose::Rigid gif;
            float          len = 1.f;
            if (!agarms::restFist(k, hand == aggrip::Main ? 0 : 1, gif, len))
            {
                continue;
            }
            drawn++;
            const rigpose::Rigid want = aggrip::autoGrip(k, hand, -1, gif, len);
            aggrip::Offset       o;
            t.check(aggrip::autoOffset(k, aggrip::allWeapons, hand, o) && near(aggrip::toRigid(o), want),
                    "handframe test",
                    va("kind %d hand %d: the seeded All Weapons entry is not the carried grip", k, hand));
            if (shot >= 0)
            {
                const rigpose::Rigid wantShot = aggrip::autoGrip(k, hand, shot, gif, len);
                t.check(aggrip::autoOffset(k, shot, hand, o) &&
                            near(rigidMul(aggrip::toRigid(aggrip::global(k, hand)), aggrip::toRigid(o)), wantShot),
                        "handframe test",
                        va("kind %d hand %d: the seeded shotgun entry on the kind's row is not the carried grip", k, hand));
            }
            t.check(!aggrip::autoUsed(k, shot, hand), "handframe test", va("kind %d hand %d: carried over his row", k, hand));
        }
    }
    t.check(drawn > 0, "handframe test", "no armed kind drawn yet");
    t.verdict("handframe test");
}

// vr_agrunt_grip_sliders_test (twoarms; no map needed): the Grip Editor's sliders show the grunt's main grip; all of
// them reset at once (resetall, Reset All, a batch's next case) leave it as it was and are shown again, one moved
// changes it. (Taken for an edit, the reset wrote a zero grip: the grunt's drawn arm rested in one of two places by map
// load.) Puts the cvars back; ends on "grip sliders: N passed, M failed".
QVR_DEBUG_CMD void slidersTest_f()
{
    constexpr int         owner = -2; // (no seat's: the editor's next frame loads its own subject again)
    testkit::Tally        t;
    const za::String      grips{vr_agrunt_grips.string};
    const cvars::Override hand{vr_agrunt_grip_hand, 0.f}, scope{vr_agrunt_grip_scope, 0.f};
    cvar_t* const         sliders[] = {&vr_agrunt_grip_x,
                                       &vr_agrunt_grip_y,
                                       &vr_agrunt_grip_z,
                                       &vr_agrunt_grip_pitch,
                                       &vr_agrunt_grip_yaw,
                                       &vr_agrunt_grip_roll};
    Cvar_SetQuick(&vr_agrunt_grips, "");
    const Offset ships = shipped(0, allWeapons, Main);
    const auto   shown = [&]
    {
        return sameOffset(Offset{glm::vec3{sliders[0]->value, sliders[1]->value, sliders[2]->value},
                                 glm::vec3{sliders[3]->value, sliders[4]->value, sliders[5]->value}},
                          global(0, Main));
    };
    frame(owner, 0, 0, -1);
    t.check(shown() && sameOffset(global(0, Main), ships), "grip sliders", "the grunt's shipped main grip shown");
    for (cvar_t* c : sliders)
    {
        Cvar_SetQuick(c, c->default_string);
    }
    frame(owner, 0, 0, -1);
    t.check(!*vr_agrunt_grips.string && sameOffset(global(0, Main), ships),
            "grip sliders",
            va("the sliders reset: the grip as it was (\"%s\")", vr_agrunt_grips.string));
    t.check(shown(), "grip sliders", "... and shown again");
    Cvar_SetValueQuick(sliders[0], ships.pos.x + 1.f);
    frame(owner, 0, 0, -1);
    t.check(za::abs(global(0, Main).pos.x - ships.pos.x - 1.f) < 0.001f, "grip sliders", "one slider moved: the grip changed");
    // (Reset This Page: the sliders at their defaults, then the grip they showed)
    frame(owner, 0, 0, -1);
    for (cvar_t* c : sliders)
    {
        Cvar_SetQuick(c, c->default_string);
    }
    resetShown();
    frame(owner, 0, 0, -1);
    t.check(sameOffset(global(0, Main), ships) && shown(), "grip sliders", "its page reset: the shipped grip again, shown");
    // (a config from before configVersion 233 with the zero grip the reset wrote: only that entry dropped)
    Cvar_SetQuick(&vr_agrunt_grips, "adsplit;0 * 0 0 0 0 0 0 0;0 * 2 0 0 0 0 0 0;1 * 0 0 0 0 0 0 1;");
    t.check(dropZeroed() == 1 && !ZA_STRCMP(vr_agrunt_grips.string, "adsplit;0 * 2 0 0 0 0 0 0;1 * 0 0 0 0 0 0 1;"),
            "grip sliders",
            va("an old config's zero main grip dropped, the others kept (\"%s\")", vr_agrunt_grips.string));
    Cvar_SetQuick(&vr_agrunt_grips, grips.cStr());
    t.verdict("grip sliders");
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_agrunt_grip_sliders_test", slidersTest_f);
    Cmd_AddCommand("vr_agrunt_grip_handframe_report", handframeReport_f);
    Cmd_AddCommand("vr_agrunt_grip_handframe_test", handframeTest_f);
    Cmd_AddCommand("vr_adunshare_test", adUnshareTest_f);
    registerSettingsCommands();
    Cmd_AddCommand("vr_agrunt_grip_fit", fit_f);
    agholds::registerCommands();
}

} // namespace qvr::aggrip
