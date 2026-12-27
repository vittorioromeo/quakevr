// Shared elbow and knee geometry for the bind pose and posed armour.
#include "q_types.h"
#include "vr_agarmor_internal.hpp"
#include "vr_geom_closest.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Tan.hpp"

#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/quaternion.hpp>


namespace qvr::agarmor::detail
{

namespace
{

using geom::pi;

constexpr float bridgeSkinGap = 0.2f; // units: the leather at least this far off the skin it keeps under it
constexpr float bridgePushMost = 5.f; // units: a corner pushed out at most this far for it (an enforcer's elbow: 4 at rest)
constexpr float bridgePushSpread = 0.6f; // a push shared with the corners next to it round the ring and along the tube (a lump eased)
constexpr int   bridgePushPasses = 3; // the skin measured and the corners pushed this many times (each over the last's)
constexpr float bridgeBendFull   = 1.5f;  // radians: a bend this far or further has every fold on its inside
constexpr float bridgeInsideDeep = 1.25f; // the folds on the inside of a full bend: this many times their depth
constexpr float bridgeEnvelope = 0.35f; // armour.txt's taper and stand-off at full this far in from each end (of the length)
constexpr float bridgeArcMost    = 2.9f;  // radians: the turn the curve's tangents are sized for at most
constexpr float bridgeCrease     = 0.5f;  // the skin this far round to the inside of a bend (cosine) is the crease's
constexpr float bridgeCreaseFade = 0.3f;  // ... its push faded out over this much further in (cosine)...
constexpr float bridgeCreaseFrom = 0.3f;  // ... and in the bend from this (of bridgeBendFull: 26 degrees)...
constexpr float bridgeCreaseBend = 0.75f; // ... over this much more (to 90 degrees; to 52 before)
constexpr float bridgeSoftMax = 0.2f; // the round tangent and the arc's eased into each other over this (of the chord)
constexpr float bridgeForwardLeast = 0.05f; // the curve's middle leg: at least this far forward along each row (of the chord)
constexpr float bridgeBackFrom = -0.5f; // the curve's tangent against its rings' frames (cosine): the tangents a half chord's here...
constexpr float bridgeBackTo = 0.f; // ... their own from here
constexpr float bridgeTangentTurn = 0.35f; // the middle rings turned this share of the way from their slerped frames onto the curve (1 before)...
constexpr float bridgeTurnBend = 0.7f;   // ... in full from this bend (radians, 40 degrees), none straight
constexpr float bridgePushShare = 0.25f; // a sample's corners' weights' squares summed: at least this (a cell's middle's)

[[nodiscard]] glm::mat3 turnOf(const float* bones, int b)
{
    const float* m = bones + b * 12;
    return glm::mat3{glm::vec3{m[0], m[4], m[8]}, glm::vec3{m[1], m[5], m[9]}, glm::vec3{m[2], m[6], m[10]}};
}

// The turn taking unit `a` to unit `b` (the shortest).
[[nodiscard]] glm::quat turnBetween(const glm::vec3& a, const glm::vec3& b)
{
    const float d = glm::dot(a, b);
    if (d < -0.9999f)
    {
        const glm::vec3 side = za::abs(a.x) < 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f};
        return glm::angleAxis(pi, glm::normalize(glm::cross(a, side)));
    }
    return glm::normalize(glm::quat{1.f + d, glm::cross(a, b)});
}

using geom::smooth01;

} // namespace

// Where a ray from the ring's middle along `dir` (its plane, local) leaves its polygon `corner` (6, local xy); 0 none.
[[nodiscard]] float polygonReach(const glm::vec2* corner, const glm::vec2& dir, int& edge, float& along)
{
    const auto cross2 = [](const glm::vec2& a, const glm::vec2& b) { return a.x * b.y - a.y * b.x; };
    float      best   = 0.f;
    for (int k = 0; k < bridgeCols; k++)
    {
        const glm::vec2 a = corner[k], e = corner[(k + 1) % bridgeCols] - a;
        const float     den = cross2(dir, e);
        if (za::abs(den) < 1e-8f)
        {
            continue;
        }
        // (the edge's share first: most edges miss the ray, and their reach is not wanted; questopt5-11)
        const float s = cross2(a, dir) / den;
        if (s < -1e-4f || s > 1.0001f)
        {
            continue;
        }
        const float r = cross2(a, e) / den;
        if (r > best)
        {
            edge  = k;
            along = za::clamp(s, 0.f, 1.f);
            best  = r;
        }
    }
    return best;
}

// A joint's posed rings (its curve's), before their corners.
namespace
{
struct Rings
{
    int       n{0};
    glm::vec3 centre[bridgeMostRings]{};
    glm::quat turn[bridgeMostRings]{};
    glm::vec3 along[bridgeMostRings]{};              // the curve's direction there
    glm::vec3 inside[bridgeMostRings]{};             // towards the inside of the bend, square to `along` (none: zero)
    glm::vec2 corner[bridgeMostRings][bridgeCols]{}; // local xy (the ring's frame), folds and pushes on
    float     z[bridgeMostRings][bridgeCols]{};
};

} // namespace

Skinned skinnedOf(const glm::vec3& p, const W& w)
{
    // (as makeModel quantises a vertex's weights: the first four bones weighing on it in order, each in 255ths, the last the rest)
    Skinned s;
    s.p          = p;
    int order[4] = {-1, -1, -1, -1};
    int k        = 0;
    for (int b = 0; b < rig2::maxBones && k < 4; b++)
    {
        if (w.w[b] > 0.f)
        {
            order[k++] = b;
        }
    }
    int left = 255;
    for (int i = 0; i < k; i++)
    {
        const int bone = order[i];
        const int wb   = i + 1 < k ? static_cast<int>(w.w[bone] * 255.f + 0.5f) : left;
        const int q    = za::clamp(za::min(wb, left), 0, 255);
        s.bone[i]      = bone;
        s.w[i]         = static_cast<float>(q) / 255.f;
        left -= q;
    }
    s.n = k;
    return s;
}

bool posedOf(const Skinned& s, const float* bones, int have, glm::vec3& out)
{
    glm::vec3 o{0.f};
    for (int i = 0; i < s.n; i++)
    {
        const int b = s.bone[i];
        if (b < 0 || b >= have)
        {
            return false;
        }
        const float*     m = bones + b * 12;
        const glm::vec3& p = s.p;
        o += s.w[i] * glm::vec3{m[0] * p.x + m[1] * p.y + m[2] * p.z + m[3],
                                m[4] * p.x + m[5] * p.y + m[6] * p.z + m[7],
                                m[8] * p.x + m[9] * p.y + m[10] * p.z + m[11]};
    }
    out = o;
    return s.n > 0;
}

bool evalBridge(const Shell& s,
                int          j,
                const float* bones,
                int          have,
                bool         upperWorn,
                bool         lowerWorn,
                glm::vec3*   outP,
                glm::vec3*   outN,
                BridgeDiag*  diag,
                bool         everyPass)
{
    const Bridge& br = s.bridges[j];
    if (!br.ok || br.rings < 2 || br.rings > bridgeMostRings)
    {
        return false;
    }
    // The two ends: the plates' rows worn, else the skin's rings there; each ring posed, its middle, its frame turned
    // with its part's bone, its corners in that frame.
    const BridgeEnd* ends[2] = {upperWorn ? &br.plates[0] : &br.skin[0], lowerWorn ? &br.plates[1] : &br.skin[1]};
    glm::vec3        mid[2], axis[2];
    glm::quat        frameTurn[2];
    glm::vec3        local[2][bridgeCols];
    for (int e = 0; e < 2; e++)
    {
        const BridgeEnd& E = *ends[e];
        if (!E.ok || E.bone < 0 || E.bone >= have)
        {
            return false;
        }
        glm::vec3 q[bridgeCols];
        mid[e] = glm::vec3{0.f};
        for (int c = 0; c < bridgeCols; c++)
        {
            if (!posedOf(E.ring[c], bones, have, q[c]))
            {
                return false;
            }
            mid[e] += q[c] / static_cast<float>(bridgeCols);
        }
        const glm::mat3 R  = turnOf(bones, E.bone);
        const glm::vec3 z  = geom::safeNormalize(R * E.z, E.z, 1e-8f);
        const glm::vec3 rx = R * E.x;
        const glm::vec3 x  = geom::safeNormalize(rx - z * glm::dot(rx, z), E.x, 1e-8f);
        const glm::mat3 F{x, glm::cross(z, x), z};
        frameTurn[e]       = glm::normalize(glm::quat_cast(F));
        axis[e]            = z;
        const glm::mat3 Ft = glm::transpose(F);
        for (int c = 0; c < bridgeCols; c++)
        {
            local[e][c] = Ft * (q[c] - mid[e]);
        }
    }

    // The curve: Hermite from the one row's middle to the other's, along each row's direction, round the joint: its
    // tangents reach the joint's place along each row's line (a Bezier's inner points there), so it turns close round
    // the elbow's or the knee's point rather than cutting the corner as a circle's arc would (the skin's point showed
    // through); a joint behind a row (a part moved by armour.txt): the circle's arc's.
    const float chord = glm::distance(mid[0], mid[1]);
    const float theta = za::acos(za::clamp(glm::dot(axis[0], axis[1]), -1.f, 1.f));
    const float th    = za::min(theta, bridgeArcMost);
    const float arc   = th < 1e-3f ? chord : chord * 2.f * za::tan(th * 0.25f) / za::sin(th * 0.5f);
    Skinned     pivot;
    pivot.p       = br.pivot;
    pivot.bone[0] = ends[1]->bone;
    pivot.w[0]    = 1.f;
    pivot.n       = 1;
    glm::vec3 joint;
    (void)posedOf(pivot, bones, have, joint);
    const float a0 = glm::dot(joint - mid[0], axis[0]), a1 = glm::dot(mid[1] - joint, axis[1]);
    // (each end's tangent the larger of the round one and the arc's, eased into each other where they meet: a switch
    // from the one to the other at a tenth of the chord, where they differ by most of a chord, changed a tangent by a
    // chord in a few degrees of the joint, the middle rings turning 20 degrees in a step: the grunt's left elbow, the
    // knight's right knee, the enforcer's left elbow)
    const float soft = bridgeSoftMax * chord;
    const auto softMax = [soft](float a, float b) { return 0.5f * (a + b + za::sqrt((a - b) * (a - b) + soft * soft)); };
    float m0 = softMax(arc, 3.f * a0), m1 = softMax(arc, 3.f * a1);
    // (both scaled down together as far as needed for the curve's middle leg, its Bezier's two inner points apart, to
    // run forwards along the middle ring's frame (the rows' directions halved): the round tangent four chords long on
    // the knight's sword arm, the joint off the upper row's line and the forearm's row before the corner, took the
    // curve past the forearm's row and back, its tangent against its rings' frames, the rings spinning; eased there by
    // how far back it turned, its tangents went from a half chord to four chords in a few degrees, the rings turning 36
    // degrees in a step. The fit is smooth in the pose: the chord's reach along the middle direction over the inner
    // points' (never nothing over a bend short of straight back), the leg kept a little forward.)
    const glm::vec3 midDir = geom::safeNormalize(axis[0] + axis[1], axis[1], 1e-8f);
    const float     least = bridgeForwardLeast * chord, halfCos = glm::dot(axis[0], midDir);
    const float inner = (m0 + m1) / 3.f * halfCos, reach = za::max(glm::dot(mid[1] - mid[0], midDir) - least, least);
    const float fit = inner > 1e-6f ? za::min(1.f, reach / inner) : 1.f;
    m0 *= fit;
    m1 *= fit;
    const float     bend    = za::clamp(theta / bridgeBendFull, 0.f, 1.f);
    const glm::vec3 turnDir = axis[1] - axis[0];

    Rings rg;
    rg.n           = br.rings;
    const int last = rg.n - 1;
    float     tOf[bridgeMostRings]{}, foldOf[bridgeMostRings]{}, scaleOf[bridgeMostRings]{}, offOf[bridgeMostRings]{};
    glm::quat frameOf[bridgeMostRings];
    for (int i = 0; i < rg.n; i++)
    {
        tOf[i]     = static_cast<float>(i) / static_cast<float>(last);
        frameOf[i] = glm::slerp(frameTurn[0], frameTurn[1], tOf[i]);
    }
    const auto speedOf = [&](float t, float k0, float k1)
    {
        const float t2 = t * t;
        return (6.f * t2 - 6.f * t) * mid[0] + (3.f * t2 - 4.f * t + 1.f) * k0 * axis[0] +
               (-6.f * t2 + 6.f * t) * mid[1] + (3.f * t2 - 2.f * t) * k1 * axis[1];
    };
    // A curve whose tangent turns back against its rings' frames (a ring's frame turned onto it by the shortest turn:
    // none is defined for a tangent pointing back, and the rings spun from step to step): its tangents shortened, eased
    // by how far back it turns, towards a half chord's, which hug the chord. The knight's right elbow: its sword arm's
    // forearm row sits before the corner of the two rows' lines, and the joint, off the upper row's line, sized the
    // round tangents at four times the chord: the curve looped round (281 degrees of turn for a 79 degree bend), its
    // tangent at -0.998 to the frame. (A net now: the fit above keeps the middle forward; no checked model's curve
    // turns back in its joints' sweeps.)
    float back = 1.f;
    for (int i = 1; i < last; i++)
    {
        const glm::vec3 zq = frameOf[i] * glm::vec3{0.f, 0.f, 1.f};
        back               = za::min(back, glm::dot(zq, geom::safeNormalize(speedOf(tOf[i], m0, m1), zq, 1e-8f)));
    }
    const float keep = smooth01((back - bridgeBackFrom) / (bridgeBackTo - bridgeBackFrom)), hug = 0.5f * chord;
    m0                 = hug + (m0 - hug) * keep;
    m1                 = hug + (m1 - hug) * keep;
    const glm::vec3 t0 = axis[0] * m0, t1 = axis[1] * m1;
    const auto      curveAt = [&](float t)
    {
        const float t2 = t * t, t3 = t2 * t;
        return (2.f * t3 - 3.f * t2 + 1.f) * mid[0] + (t3 - 2.f * t2 + t) * t0 + (-2.f * t3 + 3.f * t2) * mid[1] +
               (t3 - t2) * t1;
    };
    // (the rings even along the curve: the curve's parameter for each ring's share of its length. At the curve's own parameter
    // the rings bunched where its tangent is short (the enforcer's forearm row: 1.75 against 3.9 at the upper row) while the
    // rows' shapes are lerped evenly by ring: the forearm row's tilt, straightened, then drew a column back faster than the
    // curve carried it forward, and the cells there turned in (his holes, the enforcer's right elbow straight))
    float curveT[bridgeMostRings]{};
    {
        constexpr int samples = 48;
        float         len[samples + 1]{};
        glm::vec3     was = mid[0];
        for (int k = 1; k <= samples; k++)
        {
            const glm::vec3 p = curveAt(static_cast<float>(k) / static_cast<float>(samples));
            len[k]            = len[k - 1] + glm::distance(p, was);
            was               = p;
        }
        int k = 0;
        for (int i = 0; i < rg.n; i++)
        {
            const float want = tOf[i] * len[samples];
            while (k < samples - 1 && len[k + 1] < want)
            {
                k++;
            }
            const float span = len[k + 1] - len[k];
            const float f    = span > 1e-6f ? za::clamp((want - len[k]) / span, 0.f, 1.f) : 0.f;
            curveT[i] = i == 0 ? 0.f : i == last ? 1.f : (static_cast<float>(k) + f) / static_cast<float>(samples);
        }
    }
    // (each middle ring turned only part way from its slerped frame onto the curve's tangent: turned fully, a short
    // sheared tube (the rows offset across the limb, the curve an S) tilted its rings by more than their spacing
    // allows, they cut through each other and the cells between faced in: holes in every elbow and knee with the limb
    // straight, worst the enforcer's (his notes, 2026-11-09; archive/ROUND24.md, "Elbow leather at rest"). Not at all:
    // the enforcer's and the knight's elbows bent folded in more than before; bridgeTangentTurn is the share that does
    // neither. And none with the limb straight: the axes parallel, the rings evenly spaced, the rows' shapes lerped,
    // each column then runs forward wherever its rows do not cross; turned, the S's tilt drew the grunt's and the
    // knees' columns back, 2026-11-10)
    const float ringTurn = bridgeTangentTurn * smooth01(theta / bridgeTurnBend);
    // (armour.txt's bulge: the middle rings pushed, as the beasts' sag, the way the rest pose's axes are turned by each
    // end's bone, blended along; nothing at the ends)
    const bool      bulged = br.bulge != glm::vec3{0.f};
    const glm::vec3 bulge0 = bulged ? turnOf(bones, ends[0]->bone) * br.bulge : glm::vec3{0.f};
    const glm::vec3 bulge1 = bulged ? turnOf(bones, ends[1]->bone) * br.bulge : glm::vec3{0.f};
    for (int i = 0; i < rg.n; i++)
    {
        const float t = tOf[i];
        rg.centre[i]  = curveAt(curveT[i]);
        if (bulged)
        {
            rg.centre[i] += (bulge0 + (bulge1 - bulge0) * t) * (4.f * t * (1.f - t));
        }
        const glm::vec3 d  = speedOf(curveT[i], m0, m1);
        const glm::quat q  = frameOf[i];
        const glm::vec3 zq = q * glm::vec3{0.f, 0.f, 1.f};
        const glm::vec3 zt = geom::safeNormalize(d, zq, 1e-8f);
        rg.turn[i]         = i == 0      ? frameTurn[0]
                             : i == last ? frameTurn[1]
                                         : glm::normalize(glm::slerp(q, turnBetween(zq, zt) * q, ringTurn));
        rg.along[i]        = rg.turn[i] * glm::vec3{0.f, 0.f, 1.f};
        const glm::vec3 in = turnDir - rg.along[i] * glm::dot(turnDir, rg.along[i]);
        rg.inside[i]       = glm::length(in) > 1e-4f ? glm::normalize(in) : glm::vec3{0.f};
        // (the bellows: a fold's top on every other ring, none at the ends; armour.txt's taper and stand-off, none at the ends)
        const float wave = za::sin(pi * static_cast<float>(br.folds) * t);
        foldOf[i]        = i == 0 || i == last ? 0.f : br.depth * wave * wave;
        const float env  = smooth01(t / bridgeEnvelope) * smooth01((1.f - t) / bridgeEnvelope);
        const float k    = t < 0.5f ? br.taper[0] + (br.taper[1] - br.taper[0]) * (2.f * t)
                                    : br.taper[2] + (br.taper[3] - br.taper[2]) * (2.f * t - 1.f);
        scaleOf[i]       = 1.f + (k * br.scale - 1.f) * env;
        offOf[i]         = br.standoff * env;
    }
    float push[bridgeMostRings][bridgeCols]{}, pushedBefore[bridgeMostRings][bridgeCols]{};
    // questopt5-11: each corner's direction and its reach before its push found once (the passes change only the
    // pushes); r_perf_off 524288: found again in each lay, as before
    glm::vec2  dirOf[bridgeMostRings][bridgeCols];
    float      baseOf[bridgeMostRings][bridgeCols];
    bool       laid = false;
    const auto lay  = [&]
    {
        if (laid && !everyPass)
        {
            for (int i = 0; i < rg.n; i++)
            {
                for (int c = 0; c < bridgeCols; c++)
                {
                    rg.corner[i][c] = dirOf[i][c] * (baseOf[i][c] + push[i][c]);
                }
            }
            return;
        }
        for (int i = 0; i < rg.n; i++)
        {
            const float t = tOf[i];
            for (int c = 0; c < bridgeCols; c++)
            {
                const glm::vec3 L   = local[0][c] + (local[1][c] - local[0][c]) * t;
                const glm::vec2 xy  = glm::vec2{L.x, L.y} * scaleOf[i];
                const float     r   = glm::length(xy);
                const glm::vec2 dir = r > 1e-5f ? xy / r : glm::vec2{1.f, 0.f};
                // (the folds deep on the inside of the bend, flat on its outside; all round on a straight limb)
                const glm::vec3 radial = rg.turn[i] * glm::vec3{dir.x, dir.y, 0.f};
                const float     cosIn  = glm::dot(radial, rg.inside[i]);
                const float fold = foldOf[i] * ((1.f - bend) + bend * bridgeInsideDeep * smooth01((cosIn + 0.3f) / 1.1f));
                const float base = r + offOf[i] + fold;
                dirOf[i][c]      = dir;
                baseOf[i][c]     = base;
                rg.corner[i][c]  = dir * (base + push[i][c]);
                rg.z[i][c]       = L.z;
            }
        }
        laid = true;
    };
    lay();

    // The skin between kept under it: each of its vertices posed, at its rest place between two rings, its reach out from
    // the curve there against the leather's polygon in that direction; short, the corners round it pushed out (not the end
    // rings: the rows'). Twice, the second over the first's pushes. Not on the inside of a bend: the limbs overlap there.
    float firstNeed = 0.f, firstCrease = 0.f; // (the first pass's most asked, and its crease share: diag)
    int   passNow = -1;
    // questopt5-11: each skin sample's place in the leather's cross-section and its crease share, found once: the
    // passes change only the corners (lay), not the curve, the rings' turns or the bones (the same sums, the same
    // results); r_perf_off 524288: found again in each pass, as before
    struct Sample
    {
        int       seg{-1}; // (-1: skipped: not posed, or on the curve)
        float     f{0.f}, ru{0.f}, creaseOf{0.f};
        glm::vec2 xy{0.f};
    };
    Sample sampleOf[bridgeMostUnder];
    // (legknee, elbowbend) A corner's skin outside the bend is not where it lies at rest along an arc: its place there is the one
    // whose ring's plane it is in, where the planes fan out and never cross (the inside, where they do, keeps the rest's).
    const auto fannedPlace = [&](const glm::vec3& u, float atRest)
    {
        const auto ahead    = [&](int i) { return glm::dot(rg.turn[i] * glm::vec3{0.f, 0.f, 1.f}, u - rg.centre[i]); };
        const int  mid      = last / 2;
        const glm::vec3 off = u - rg.centre[mid];
        const float     outer  = smooth01(-3.f * glm::dot(off, rg.inside[mid]) / za::max(glm::length(off), 1e-4f));
        float           before = ahead(0), place = before < 0.f ? 0.f : static_cast<float>(last);
        for (int i = 1; i <= last && before >= 0.f; i++)
        {
            const float here = ahead(i);
            if (here < 0.f)
            {
                place = static_cast<float>(i - 1) + before / (before - here);
            }
            before = here;
        }
        return glm::mix(atRest, place, outer);
    };
    const auto sampleAt = [&](int k, Sample& o)
    {
        o.seg = -1;
        glm::vec3 u;
        if (!posedOf(br.under[k], bones, have, u))
        {
            return;
        }
        // (measured in the leather's cross-section at its own place along it, from where it lies at rest: found between
        // the posed rings' planes, it went from one stretch to another far along as a bend's crossed planes swept by,
        // or came into one from none, and its push jumped with it, the corners flung out and back)
        const float     atRest = za::clamp(br.underAlong[k], 0.f, 1.f) * static_cast<float>(last);
        const float     where  = br.corner ? glm::mix(atRest, fannedPlace(u, atRest), smooth01(3.f * bend)) : atRest;
        const int       seg    = za::min(static_cast<int>(where), last - 1);
        const float     f      = where - static_cast<float>(seg);
        const glm::vec3 c      = rg.centre[seg] + (rg.centre[seg + 1] - rg.centre[seg]) * f;
        const glm::quat q      = glm::slerp(rg.turn[seg], rg.turn[seg + 1], f);
        const glm::vec3 l      = glm::inverse(q) * (u - c);
        const glm::vec2 xy{l.x, l.y};
        const float     ru = glm::length(xy);
        if (ru < 1e-4f)
        {
            return;
        }
        const glm::vec3 inside = rg.inside[seg] + (rg.inside[seg + 1] - rg.inside[seg]) * f;
        // (the crease's skin not pushed: faded in past the crease's edge, in the bend and round the ring, so a sample
        // crossing it as the joint moves changes the push smoothly; a hard edge snapped the leather by the push. In the
        // bend from 26 to 90 degrees: faded in by 52, the enforcer's inner elbow's lump of skin let its push go 2 units in
        // 8 degrees, the leather moving 8 times as far as its rows, pumping in and out as his arms swung through it.)
        const float cosIn = glm::dot(q * glm::vec3{xy.x / ru, xy.y / ru, 0.f}, inside);
        o.creaseOf        = smooth01((bend - bridgeCreaseFrom) / bridgeCreaseBend) *
                            smooth01((cosIn - bridgeCrease) / bridgeCreaseFade);
        o.seg             = seg;
        o.f               = f;
        o.ru              = ru;
        o.xy              = xy;
    };
    if (!everyPass)
    {
        for (int k = 0; k < br.numUnder; k++)
        {
            sampleAt(k, sampleOf[k]);
        }
    }
    const auto measure = [&](bool pushing, BridgeDiag* d)
    {
        for (int k = 0; k < br.numUnder; k++)
        {
            if (everyPass)
            {
                sampleAt(k, sampleOf[k]);
            }
            const Sample& sm = sampleOf[k];
            if (sm.seg < 0)
            {
                continue;
            }
            const int       seg = sm.seg;
            const float     f = sm.f, ru = sm.ru, creaseOf = sm.creaseOf;
            const glm::vec2 xy = sm.xy;
            glm::vec2       poly[bridgeCols];
            for (int col = 0; col < bridgeCols; col++)
            {
                poly[col] = rg.corner[seg][col] + (rg.corner[seg + 1][col] - rg.corner[seg][col]) * f;
            }
            int         edge  = 0;
            float       s     = 0.f;
            const float reach = polygonReach(poly, xy / ru, edge, s);
            if (reach <= 0.f)
            {
                continue;
            }
            const bool crease = creaseOf > 0.f;
            if (d)
            {
                d->under++;
                const float where = static_cast<float>(seg) + f;
                if (ru > reach + 0.01f && (where < 0.5f || where > static_cast<float>(last) - 0.5f))
                {
                    d->atRows++; // (at a row: under its plates' own fit, the upper's lapping edge)
                }
                else if (ru > reach + 0.01f)
                {
                    d->outside += crease ? 0 : 1;
                    d->outsideInner += crease ? 1 : 0;
                    d->worstAt = !crease && ru - reach > d->worst ? static_cast<float>(seg) + f : d->worstAt;
                    d->worst   = crease ? d->worst : za::max(d->worst, ru - reach);
                }
            }
            const float need = (ru + bridgeSkinGap - reach) * (1.f - creaseOf);
            if (pushing && passNow == 0 && ru + bridgeSkinGap - reach > firstNeed)
            {
                firstNeed   = ru + bridgeSkinGap - reach;
                firstCrease = creaseOf;
            }
            if (d)
            {
                d->creaseCut = za::max(d->creaseCut, (ru + bridgeSkinGap - reach) * creaseOf);
                d->needMost  = za::max(d->needMost, ru + bridgeSkinGap - reach);
            }
            if (!pushing || need <= 0.f)
            {
                continue;
            }
            const int e1        = (edge + 1) % bridgeCols;
            const int ringOf[4] = {seg, seg, seg + 1, seg + 1}, colOf[4] = {edge, e1, edge, e1};
            float     w[4] = {(1.f - f) * (1.f - s), (1.f - f) * s, f * (1.f - s), f * s};
            float     sum2 = 0.f;
            for (int i = 0; i < 4; i++)
            {
                w[i] = ringOf[i] == 0 || ringOf[i] == last ? 0.f : w[i];
                sum2 += w[i] * w[i];
            }
            // (on top of the pushes the polygon was measured with: each sample's own, the corners keeping the most
            // asked; the least push of the corners that moves the leather there by `need`, its share no less than a
            // cell's middle: near an end ring, whose corners stay on the plates' row, the free corners' weights go to
            // nothing, and `need / sum2` grew without bound there: a sample sliding towards the row flung its corners
            // out to the cap and back, up to 5 units in a frame on every model, vr_agarmor_bridge_check's continuity)
            const float kk = za::min(need, bridgePushMost) / za::max(sum2, bridgePushShare);
            for (int i = 0; i < 4; i++)
            {
                float& p = push[ringOf[i]][colOf[i]];
                p        = za::min(za::max(p, pushedBefore[ringOf[i]][colOf[i]] + w[i] * kk), bridgePushMost);
            }
        }
    };
    for (int pass = 0; pass < bridgePushPasses && br.numUnder > 0; pass++)
    {
        ZA_MEMCPY(pushedBefore, push, sizeof(push));
        passNow = pass;
        measure(true, nullptr);
        // (eased: each corner at least a share of its neighbours' pushes, so a pushed corner is a swell, not a spike)
        float eased[bridgeMostRings][bridgeCols]{};
        for (int i = 1; i < last; i++)
        {
            for (int c = 0; c < bridgeCols; c++)
            {
                const float near = za::max(za::max(push[i][(c + 1) % bridgeCols], push[i][(c + bridgeCols - 1) % bridgeCols]),
                                           za::max(push[i - 1][c], push[i + 1][c]));
                eased[i][c] = za::max(push[i][c], near * bridgePushSpread);
            }
        }
        ZA_MEMCPY(push, eased, sizeof(push));
        lay();
    }
    if (diag)
    {
        *diag = BridgeDiag{};
        measure(false, diag);
        diag->theta       = theta;
        diag->a0          = a0;
        diag->a1          = a1;
        diag->chord       = chord;
        diag->fit         = fit;
        diag->firstNeed   = firstNeed;
        diag->firstCrease = firstCrease;
        diag->keep        = keep;
        diag->back        = back;
        diag->m0          = m0;
        diag->m1          = m1;
        diag->rings       = rg.n;
        for (int i = 0; i < rg.n; i++)
        {
            diag->ringX[i] = rg.turn[i] * glm::vec3{1.f, 0.f, 0.f};
            diag->ringZ[i] = rg.turn[i] * glm::vec3{0.f, 0.f, 1.f};
            for (int c = 0; c < bridgeCols; c++)
            {
                diag->pushMost = za::max(diag->pushMost, push[i][c]);
            }
        }
    }

    // The places, a ring at a time (its seam's copy last), and their normals across the grid.
    for (int i = 0; i < rg.n; i++)
    {
        for (int c = 0; c <= bridgeCols; c++)
        {
            const int cc            = c % bridgeCols;
            outP[i * ringVerts + c] = rg.centre[i] +
                                      rg.turn[i] * glm::vec3{rg.corner[i][cc].x, rg.corner[i][cc].y, rg.z[i][cc]};
        }
    }
    for (int i = 0; i < rg.n; i++)
    {
        for (int c = 0; c <= bridgeCols; c++)
        {
            const int        cc    = c % bridgeCols;
            const glm::vec3& p     = outP[i * ringVerts + cc];
            const glm::vec3  round = outP[i * ringVerts + (cc + 1) % bridgeCols] -
                                     outP[i * ringVerts + (cc + bridgeCols - 1) % bridgeCols];
            const glm::vec3 down = outP[za::min(i + 1, last) * ringVerts + cc] - outP[za::max(i - 1, 0) * ringVerts + cc];
            glm::vec3 n             = geom::safeNormalize(glm::cross(down, round), p - rg.centre[i], 1e-10f);
            n                       = glm::dot(n, p - rg.centre[i]) < 0.f ? -n : n;
            outN[i * ringVerts + c] = geom::safeNormalize(n, glm::vec3{0.f, 0.f, 1.f}, 1e-10f);
        }
    }
    return true;
}

void bridgeRest(Shell& s)
{
    s.bridgeRestP.clear();
    s.bridgeRestN.clear();
    s.bridgeTris.clear();
    if (s.bridgeVerts <= 0 || s.bridgeVerts > bridgeMostVerts)
    {
        s.bridgeVerts = 0;
        return;
    }
    s.bridgeRestP.resize(static_cast<za::SizeT>(s.bridgeVerts), glm::vec3{0.f});
    s.bridgeRestN.resize(static_cast<za::SizeT>(s.bridgeVerts), glm::vec3{0.f, 0.f, 1.f});
    float identity[rig2::maxBones * 12]{};
    for (int b = 0; b < rig2::maxBones; b++)
    {
        identity[b * 12 + 0] = identity[b * 12 + 5] = identity[b * 12 + 10] = 1.f;
    }
    for (int j = 0; j < NumJoints; j++)
    {
        const Bridge& br = s.bridges[j];
        if (!br.ok)
        {
            continue;
        }
        glm::vec3 P[bridgeMostRings * ringVerts], N[bridgeMostRings * ringVerts];
        if (!evalBridge(s, j, identity, rig2::maxBones, true, true, P, N, nullptr))
        {
            continue;
        }
        const int n = br.rings * ringVerts;
        for (int v = 0; v < n; v++)
        {
            at(s.bridgeRestP, br.first + v) = P[v];
            at(s.bridgeRestN, br.first + v) = N[v];
        }
        // (wound outward: the way most of its quads face out)
        float facing = 0.f;
        for (int i = 0; i + 1 < br.rings; i++)
        {
            for (int c = 0; c < bridgeCols; c++)
            {
                const int a = i * ringVerts + c;
                facing += glm::dot(glm::cross(P[a + 1] - P[a], P[a + ringVerts + 1] - P[a]), N[a] + N[a + ringVerts + 1]);
            }
        }
        const bool flip = facing < 0.f;
        for (int i = 0; i + 1 < br.rings; i++)
        {
            for (int c = 0; c < bridgeCols; c++)
            {
                const int a = br.first + i * ringVerts + c, b = a + 1, cc = a + ringVerts + 1, d = a + ringVerts;
                for (const int x : {a, flip ? cc : b, flip ? b : cc, a, flip ? d : cc, flip ? cc : d})
                {
                    s.bridgeTris.pushBack(x);
                }
            }
        }
    }
}

int solveBridgeBones(const Shell& s, int pieces, const float* bones, int have, float* out, int& joints, bool everyPass)
{
    joints = 0;
    for (int j = 0; j < NumJoints; j++)
    {
        const Bridge& br = s.bridges[j];
        if (!br.ok)
        {
            continue;
        }
        const int  n         = br.rings * ringVerts;
        float*     o         = out + br.first * 12;
        const bool upperWorn = ((pieces >> br.upper) & 1) != 0, lowerWorn = ((pieces >> br.lower) & 1) != 0;
        glm::vec3  P[bridgeMostRings * ringVerts], N[bridgeMostRings * ringVerts];
        if (!bones || (!upperWorn && !lowerWorn) ||
            !evalBridge(s, j, bones, have, upperWorn, lowerWorn, P, N, nullptr, everyPass))
        {
            ZA_MEMSET(o, 0, sizeof(float) * 12u * static_cast<za::SizeT>(n)); // (not drawn: collapsed)
            continue;
        }
        joints++;
        // Each vertex's bone: its rest normal turned onto its normal now, its rest place carried onto its place now.
        for (int v = 0; v < n; v++)
        {
            const glm::vec3& rp = at(s.bridgeRestP, br.first + v);
            const glm::mat3  R  = glm::mat3_cast(turnBetween(at(s.bridgeRestN, br.first + v), N[v]));
            const glm::vec3  t  = P[v] - R * rp;
            float*           m  = o + v * 12;
            for (int row = 0; row < 3; row++)
            {
                m[row * 4 + 0] = R[0][row];
                m[row * 4 + 1] = R[1][row];
                m[row * 4 + 2] = R[2][row];
                m[row * 4 + 3] = t[row];
            }
        }
    }
    return s.bridgeVerts;
}
} // namespace qvr::agarmor::detail
