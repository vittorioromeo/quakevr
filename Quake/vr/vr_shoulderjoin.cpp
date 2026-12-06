// vr_shoulderjoin.cpp -- the player body's shoulder joins (vr_shoulderjoin.hpp; ROUND26.md, "shoulderjoin").
//
// Each side a tube of rings: its first inside the torso by the shoulder (carried by the chest), its last but one round
// the upper arm vr_body_shoulderjoin_reach down it (carried by the upper arm), its last a hem tucked into the arm's skin.
// Between them the rings ride a Hermite curve from the torso's end (its tangent out of the torso, halfway to the arm's
// rest direction) to the arm's (down the arm), each ring's frame slerped from the one end's to the other's (an arm's
// roll shared out along it: no candy-wrapper), its girth eased from the torso's end through the shoulder's ball to the
// arm's (kept round the ball however the arm is raised). Its vertices are each on their ring's bone: a ring's matrix
// takes the ring as made (the bind pose) onto the ring now, so the skinned path draws it (light, shadows, the mirror).
// Sized from the body model's own vertices (each build its own arms and torso); painted with the vest's quilted fabric
// (the torso block of the body's own skins: the clothes' colour shift, clothhue, dyes it as it dyes the vest).

#include "q_types.h"
#include "vr_shoulderjoin.hpp"

#include "quakedef.h"
#include "gl_model.h"
#include "glquake.h"
#include "gl_texmgr.h"
#include "zone.h"
#include "cmd.h"
#include "console.h"
#include "cvar.h"
#include "strl_fn.h"
#include "cvars/vr_cvars_body.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "vr_mem.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::shoulderjoin
{

namespace
{

constexpr const char* suffix    = "#shoulder";
constexpr const char* bodyNames = "progs/vrbody";
constexpr float       metre     = 1.f / 0.0381f;         // model units a metre (make_vrbody.py's UNITS)
constexpr int         cols      = 16;                    // round each ring
constexpr int         ringVerts = cols + 1;              // (its seam's copy)
constexpr int         domeRings = 2;                     // over the shoulder's top, before the torso's end
constexpr int curveRings = ringsPerSide - domeRings - 1; // on the curve: the torso's end .. the arm's (the hem after them)
constexpr int   sideVerts = ringsPerSide * ringVerts + 1; // (the dome's cap's middle)
constexpr float pi        = 3.14159265358979f;
constexpr float ballOver  = 1.04f; // the rings round the ball this much girthier than it (its skin inside them)

// The dome's rings: how far back up the torso end's axis (of its radius), their size (of its); its cap's middle further.
struct DomeRing
{
    float back;
    float size;
};
constexpr DomeRing dome[domeRings]{{0.65f, 0.76f}, {0.35f, 0.94f}}; // (round: a half ball)
constexpr float    capBack   = 1.f;
constexpr float    topOver   = 0.015f; // metres the dome's top is above the arm's own top (its cap) at the least
constexpr float    pinchFrom = 1.2f;   // radians the ends are bent apart before the armpit's rings are squashed...
constexpr float    pinchOver = 1.0f;   // ... in full this much further
constexpr float    pinchMost = 0.f;    // ... to this much less of their girth (0: off; any pinch showed the arm's skin)
constexpr float    ballOff   = 0.008f; // metres more round the ball besides (the arm's blended top moves under it)
constexpr float ballBulge = 0.06f; // the rings round the ball pushed out by this (of its girth) at the curve's middle

// The vest's fabric in the torso block (make_vrbody.py vest_texel): round the sleeve the back's quilting either side of
// the spine (bu, 0 the front's lacing), along it the vest's middle (bv, 0 the trousers' top .. 1 the collar).
constexpr float buFrom = 0.30f, buTo = 0.70f;
constexpr float bvFrom = 0.42f, bvTo = 0.62f;
constexpr float hemIn = 0.9f;   // the hem's girth against the arm's (tucked under its skin)
constexpr float hemOn = 0.012f; // metres the hem is further down the arm than the sleeve's end

// A ring: its middle, its axes (a, b round it, n along the tube), its two radii.
struct Ring
{
    glm::vec3 c{0.f};
    glm::vec3 a{1.f, 0.f, 0.f};
    glm::vec3 b{0.f, 1.f, 0.f};
    glm::vec3 n{0.f, 0.f, 1.f};
    float     ra{1.f};
    float     rb{1.f};
    glm::vec3 w{0.f}; // (the inside of the bend, square to n: the ring squashed along it to k of its girth)
    float     k{1.f};
};

// A row of the upper arm's vertices: how far down the arm from the shoulder, its half girth forward and the other way.
struct Row
{
    float along{0.f};
    float a{0.f};
    float b{0.f};
};
constexpr int maxRows = 24;

// One side's measures (bind pose, model units).
struct Side
{
    glm::vec3 joint{0.f};   // the shoulder (the upper arm's joint)
    glm::vec3 down{0.f};    // the upper arm's direction
    glm::vec3 out{0.f};     // the side's way out of the torso (y, signed)
    Row       row[maxRows]; // the upper arm's rows of vertices down it, as made, and their girth
    int       rows{0};
    float     ballA{0.f};     // the shoulder's ball: the arm's furthest skin from its axis round the joint, forward
    float     ballB{0.f};     // ... and the other way (out from the torso, as the arm hangs)
    float     top{0.f};       // how far up the arm's own top (its cap) is above the joint
    float     topR{0.f};      // the girth of the arm's top ring (its cap's rim), round its axis
    float     torsoHalf{0.f}; // the torso's half width at the shoulder's height
    Ring      rest[ringsPerSide];
};

struct Info
{
    char  name[MAX_QPATH]{};
    bool  ok{false};
    int   chest{-1};
    int   arm[2]{-1, -1};
    float s0{0.f}, s1{0.f}, t0{0.f}, t1{0.f}; // the torso block's texture coordinates: bu 0 and 1, bv 0 and 1
    Side  side[2];
};

za::Vector<Info> infos; // seat-shared: per body model, as first asked for (the models are every seat's)

struct Made
{
    const qmodel_t* body{nullptr};
    char            bodyName[MAX_QPATH]{};
    qmodel_t*       model{nullptr};
};
// modelFor's answers (the models are every seat's). Emptied when the models are reset: a game or campaign switch's
// Mod_ResetAll empties the joins' slot (no name) and gives it to the next new model while the body model, kept in its
// slot, still matched here; the shoulders' view entity then drew that slot: empty (drew nothing) until a map's model
// took it (scenario_check: vrfiringrange's vr_propwall.bsp), its data freed at the next map: a crash in
// R_AddBModelPassCalls (ROUND26 "relruns").
struct MadeCache
{
    za::Vector<Made> made;
    auto             members()
    {
        return mem::list(made);
    }
};
mem::Cache<MadeCache> madeCache{"shoulder joins",
                                mem::GameDirChange | mem::ModelReload}; // seat-shared: the models are every seat's

[[nodiscard]] glm::vec3 xyz(const iqmvert_t& v)
{
    return glm::vec3{v.xyz[0], v.xyz[1], v.xyz[2]};
}

// A bone's bind pose (its inverse's inverse): the joint and its axes in the model.
[[nodiscard]] glm::vec3 jointOf(const boneinfo_t& b)
{
    const float*    m = b.inverse.mat;
    const glm::mat3 r{glm::vec3{m[0], m[4], m[8]}, glm::vec3{m[1], m[5], m[9]}, glm::vec3{m[2], m[6], m[10]}};
    return -glm::inverse(r) * glm::vec3{m[3], m[7], m[11]};
}

// How much of vertex `v` is on bone `bone` (0 .. 1).
[[nodiscard]] float weightOn(const iqmvert_t& v, int bone)
{
    float w = 0.f;
    for (int q = 0; q < 4; q++)
    {
        w += v.idx[q] == bone ? static_cast<float>(v.weight[q]) / 255.f : 0.f;
    }
    return w;
}

template <typename F>
void eachVertex(const aliashdr_t* hdr, F&& f)
{
    for (const aliashdr_t* h = hdr; h;
         h = h->nextsurface ? reinterpret_cast<const aliashdr_t*>(reinterpret_cast<const byte*>(h) + h->nextsurface) : nullptr)
    {
        const auto* v = reinterpret_cast<const iqmvert_t*>(reinterpret_cast<const byte*>(h) + h->vertexes);
        for (int i = 0; i < h->numverts_vbo; i++)
        {
            f(v[i]);
        }
    }
}

[[nodiscard]] glm::vec3 across(const glm::vec3& n)
{
    // (forward, x, square to n: the rings' first axis at both ends)
    const glm::vec3 x{1.f, 0.f, 0.f};
    return glm::normalize(x - n * glm::dot(x, n));
}

// The ends now, as the tunables make them (bind pose: the rest; else carried by the chest's and the arm's matrices).
struct Ends
{
    Ring  torso, arm, hem;
    float rise{0.f};  // the torso end's middle above the joint, up the arm
    float reach{0.f}; // the arm end below it
    float off{0.f};   // the standoff off the arm's skin
};

// The arm's girth round its axis at along from the joint (between its rows; its first or last beyond them).
void girthAt(const Side& s, float along, float& a, float& b)
{
    a = along < s.row[0].along ? s.row[0].a : s.row[s.rows - 1].a;
    b = along < s.row[0].along ? s.row[0].b : s.row[s.rows - 1].b;
    for (int i = 0; i + 1 < s.rows; i++)
    {
        const Row& lo = s.row[i];
        const Row& hi = s.row[i + 1];
        if (along >= lo.along && along <= hi.along)
        {
            const float k = hi.along > lo.along ? (along - lo.along) / (hi.along - lo.along) : 0.f;
            a             = lo.a + (hi.a - lo.a) * k;
            b             = lo.b + (hi.b - lo.b) * k;
            return;
        }
    }
}

[[nodiscard]] Ends endsOf(const Side& s, bool under = false)
{
    const float size  = za::clamp(vr_body_shoulderjoin_size.value, 0.25f, 3.f);
    const float reach = za::clamp(vr_body_shoulderjoin_reach.value, 0.02f, 0.25f) * metre;
    Ends        e;
    // The torso's end: over the top of the shoulder (the arm's rest direction, up it by the rise, in towards the neck
    // by the inset), round as the shoulder's ball; the dome before it closes it over the top.
    Ring& t = e.torso;
    t.n     = s.down;
    t.a     = across(t.n);
    t.b     = glm::cross(t.n, t.a);
    t.ra    = (s.ballA * ballOver + (under ? 0.f : ballOff * metre)) * size;
    t.rb    = (s.ballB * ballOver + (under ? 0.f : ballOff * metre)) * size;
    // (up the arm by the rise, and at least so far that the dome is over the arm's own top)
    const float most = za::min(t.ra, t.rb) - topOver * metre; // (the ball's reach less the margin)
    const float lift = most > s.topR ? za::sqrt(most * most - s.topR * s.topR) : 0.f;
    // (under a pauldron: its cap over the arm's top, the dome kept down on the ball)
    const float rise = under ? vr_body_shoulderjoin_rise.value * metre
                             : za::max(vr_body_shoulderjoin_rise.value * metre,
                                       za::max(s.top + topOver * metre - za::max(t.ra, t.rb) * capBack, s.top - lift));
    if (!under && most <= s.topR) // (a ball too small to hold the rim: grown to)
    {
        t.ra += s.topR - most;
        t.rb += s.topR - most;
    }
    t.c = s.joint - s.down * rise - s.out * (vr_body_shoulderjoin_inset.value * metre);
    // The arm's end, round it a hair off its skin; the hem under its skin a little further down. (The arm's girth
    // there between its rows.)
    const float off  = za::clamp(vr_body_shoulderjoin_standoff.value, 0.f, 0.03f) * metre;
    float       armA = 0.f, armB = 0.f;
    girthAt(s, reach, armA, armB);
    e.rise   = rise;
    e.reach  = reach;
    e.off    = off;
    Ring& a  = e.arm;
    a.n      = s.down;
    a.a      = across(a.n);
    a.b      = glm::cross(a.n, a.a);
    a.c      = s.joint + s.down * reach;
    a.ra     = armA + off;
    a.rb     = armB + off;
    e.hem    = a;
    e.hem.c  = a.c + s.down * (hemOn * metre);
    e.hem.ra = armA * hemIn;
    e.hem.rb = armB * hemIn;
    return e;
}

// A ring carried by a skinning matrix (row-major 3x4).
[[nodiscard]] Ring carried(const Ring& r, const float* m)
{
    const glm::mat3 l{glm::vec3{m[0], m[4], m[8]}, glm::vec3{m[1], m[5], m[9]}, glm::vec3{m[2], m[6], m[10]}};
    Ring            o;
    o.c                = l * r.c + glm::vec3{m[3], m[7], m[11]};
    const glm::vec3 la = l * r.a, lb = l * r.b, ln = l * r.n;
    o.n  = glm::normalize(ln);
    o.a  = glm::normalize(la - o.n * glm::dot(la, o.n));
    o.b  = glm::cross(o.n, o.a);
    o.ra = r.ra * glm::length(la);
    o.rb = r.rb * glm::length(lb);
    return o;
}

// The rings between the ends: the curve, the slerped frames, the girth eased through the ball's.
void ringsOf(const Ends& e, const Side& s, float m2u, Ring out[ringsPerSide])
{
    const float     size = za::clamp(vr_body_shoulderjoin_size.value, 0.25f, 3.f);
    const float     soft = za::clamp(vr_body_shoulderjoin_soft.value, 0.f, 3.f);
    const Ring&     A    = e.torso;
    const Ring&     B    = e.arm;
    const float     len  = glm::length(B.c - A.c);
    const glm::vec3 tA = A.n * (len * soft), tB = B.n * (len * soft);
    const glm::quat qA     = glm::quat_cast(glm::mat3{A.a, A.b, A.n});
    const glm::quat qB     = glm::quat_cast(glm::mat3{B.a, B.b, B.n});
    const float     bulgeA = s.ballA * m2u * size * ballBulge; // (m2u: the body's scale now)
    const float     bulgeB = s.ballB * m2u * size * ballBulge;
    // The dome over the top: rings on the torso end's frame, back up its axis and smaller.
    for (int i = 0; i < domeRings; i++)
    {
        Ring& r = out[i];
        r       = A;
        r.c     = A.c - A.n * (A.ra * dome[i].back);
        r.ra    = A.ra * dome[i].size;
        r.rb    = A.rb * dome[i].size;
    }
    for (int i = 0; i < curveRings; i++)
    {
        const float t  = static_cast<float>(i) / static_cast<float>(curveRings - 1);
        const float t2 = t * t, t3 = t2 * t;
        Ring&       r = out[domeRings + i];
        r.c = A.c * (2.f * t3 - 3.f * t2 + 1.f) + tA * (t3 - 2.f * t2 + t) + B.c * (-2.f * t3 + 3.f * t2) + tB * (t3 - t2);
        const glm::mat3 f = glm::mat3_cast(glm::slerp(qA, qB, t));
        r.a               = f[0];
        r.b               = f[1];
        r.n               = f[2];
        const float u     = 1.f - t;
        const float k     = t2 * (3.f - 2.f * t); // (the torso end's girth eased into the arm's, pushed out between)
        const float hump  = za::sin(pi * t);
        (void)u;
        r.ra             = A.ra + (B.ra - A.ra) * k + bulgeA * hump;
        r.rb             = A.rb + (B.rb - A.rb) * k + bulgeB * hump;
        const float at   = -e.rise + (e.reach + e.rise) * t; // (about where down the arm the ring is)
        float       skin = 0.f;                              // (the arm's own girth there, off its skin)
        if (at >= s.row[0].along)
        {
            float ga = 0.f, gb = 0.f;
            girthAt(s, at, ga, gb);
            r.ra = za::max(r.ra, (ga + e.off) * m2u);
            r.rb = za::max(r.rb, (gb + e.off) * m2u);
            skin = (za::min(ga, gb) + e.off) * m2u;
        }

        // (bent past pinchFrom between the ends: the inside of the bend drawn in, the ring's middle moved out so
        // its outer side stays; no rings folding through each other in the armpit, none drawn inside the arm)
        const float     bend = za::acos(za::clamp(glm::dot(A.n, B.n), -1.f, 1.f));
        float           amt  = za::clamp((bend - pinchFrom) / pinchOver, 0.f, 1.f) * pinchMost * hump;
        const glm::vec3 in   = (B.n - A.n) - r.n * glm::dot(B.n - A.n, r.n);
        if (amt > 0.f && glm::length(in) > 1e-4f)
        {
            r.w               = glm::normalize(in);
            const float along = glm::length(glm::vec2{glm::dot(r.w, r.a) * r.ra, glm::dot(r.w, r.b) * r.rb});
            amt               = za::min(amt, za::max(0.f, (1.f - skin / za::max(along, 1e-4f)) * 0.5f));
            r.k               = 1.f - amt;
            r.c -= r.w * (along * amt);
        }
    }
    out[ringsPerSide - 1] = e.hem;
}

// Measures the body model (its arms, its torso, its texture's torso block): false if it is not one we know.
bool measure(const qmodel_t* body, Info& info)
{
    if (!body || body->type != mod_alias)
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(body)));
    if (!hdr || hdr->poseverttype != aliashdr_t::PV_IQM || hdr->numbones <= 0)
    {
        return false;
    }
    const auto* bones = reinterpret_cast<const boneinfo_t*>(reinterpret_cast<const byte*>(hdr) + hdr->boneinfo);
    int         fore[2]{-1, -1};
    for (int b = 0; b < hdr->numbones; b++)
    {
        const char* n = bones[b].name;
        info.chest    = !ZA_STRCMP(n, "chest") ? b : info.chest;
        info.arm[0]   = !ZA_STRCMP(n, "upperarm_l") ? b : info.arm[0];
        info.arm[1]   = !ZA_STRCMP(n, "upperarm_r") ? b : info.arm[1];
        fore[0]       = !ZA_STRCMP(n, "forearm_l") ? b : fore[0];
        fore[1]       = !ZA_STRCMP(n, "forearm_r") ? b : fore[1];
    }
    if (info.chest < 0 || info.arm[0] < 0 || info.arm[1] < 0 || fore[0] < 0 || fore[1] < 0)
    {
        return false;
    }
    for (int side = 0; side < 2; side++)
    {
        Side& s           = info.side[side];
        s.joint           = jointOf(bones[info.arm[side]]);
        s.down            = glm::normalize(jointOf(bones[fore[side]]) - s.joint);
        s.out             = glm::vec3{0.f, s.joint.y >= 0.f ? 1.f : -1.f, 0.f};
        const glm::vec3 a = across(s.down), b = glm::cross(s.down, a);
        eachVertex(hdr,
                   [&](const iqmvert_t& v)
        {
            const glm::vec3 p     = xyz(v);
            const float     along = glm::dot(p - s.joint, s.down);
            const glm::vec3 r     = p - s.joint - s.down * along;
            const float     onArm = weightOn(v, info.arm[side]);
            if (onArm > 0.98f && along >= 0.f && along <= 0.25f * metre)
            {
                // (the arm's rows: their girth by their place down it)
                int row = -1;
                for (int i = 0; i < s.rows; i++)
                {
                    row = za::abs(s.row[i].along - along) < 0.002f * metre ? i : row;
                }
                if (row < 0 && s.rows < maxRows)
                {
                    row              = s.rows++;
                    s.row[row].along = along;
                }
                if (row >= 0)
                {
                    s.row[row].a = za::max(s.row[row].a, za::abs(glm::dot(r, a)));
                    s.row[row].b = za::max(s.row[row].b, za::abs(glm::dot(r, b)));
                }
            }
            if (onArm > 0.f && along > -0.15f * metre && along < 0.03f * metre)
            {
                s.ballA = za::max(s.ballA, za::abs(glm::dot(r, a)));
                s.ballB = za::max(s.ballB, za::abs(glm::dot(r, b)));
                s.top   = za::max(s.top, -along);
                s.topR  = along < -0.03f * metre ? za::max(s.topR, glm::length(r)) : s.topR;
            }
            if (weightOn(v, info.chest) > 0.98f && za::abs(p.z - s.joint.z) < 0.04f * metre)
            {
                s.torsoHalf = za::max(s.torsoHalf, glm::dot(p, s.out));
            }
        });
        for (int i = 1; i < s.rows; i++) // (in order down the arm)
        {
            for (int j = i; j > 0 && s.row[j].along < s.row[j - 1].along; j--)
            {
                const Row t  = s.row[j];
                s.row[j]     = s.row[j - 1];
                s.row[j - 1] = t;
            }
        }
        if (s.rows < 2 || s.ballA <= 0.f || s.ballB <= 0.f || s.torsoHalf <= 0.f)
        {
            return false;
        }
    }
    // The torso block: the torso's own texture coordinates (pelvis .. chest, the leather block right of u 0.5), bv 0
    // where its lowest ring is.
    float lowZ = 1e9f, lowT = 0.f;
    info.s0 = info.t0 = 1e9f;
    info.s1 = info.t1 = -1e9f;
    eachVertex(hdr,
               [&](const iqmvert_t& v)
    {
        // (the torso's loft alone: on the pelvis, spine and chest; its st in the leather block)
        if (v.st[0] < 0.5f || v.st[0] > 1.f || v.idx[0] >= hdr->numbones)
        {
            return;
        }
        const char* bone = bones[v.idx[0]].name;
        if (ZA_STRCMP(bone, "pelvis") && ZA_STRCMP(bone, "spine") && ZA_STRCMP(bone, "chest"))
        {
            return;
        }
        info.s0 = za::min(info.s0, v.st[0]);
        info.s1 = za::max(info.s1, v.st[0]);
        info.t0 = za::min(info.t0, v.st[1]);
        info.t1 = za::max(info.t1, v.st[1]);
        if (v.xyz[2] < lowZ)
        {
            lowZ = v.xyz[2];
            lowT = v.st[1];
        }
    });
    if (info.s1 <= info.s0 || info.t1 <= info.t0)
    {
        return false;
    }
    if (za::abs(lowT - info.t1) < za::abs(lowT - info.t0))
    {
        const float t = info.t0; // (bv 0 at the larger t: the texture read the other way up)
        info.t0       = info.t1;
        info.t1       = t;
    }
    for (int side = 0; side < 2; side++)
    {
        Side& s = info.side[side];
        ringsOf(endsOf(s), s, 1.f, s.rest);
    }
    return true;
}

Info* infoFor(const qmodel_t* body)
{
    if (!body || ZA_STRNCMP(body->name, bodyNames, ZA_STRLEN(bodyNames)) != 0 || ZA_STRSTR(body->name, "#"))
    {
        return nullptr;
    }
    for (Info& i : infos)
    {
        if (!ZA_STRCMP(i.name, body->name))
        {
            return i.ok ? &i : nullptr;
        }
    }
    Info i;
    q_strlcpy(i.name, body->name, sizeof(i.name));
    i.ok = measure(body, i);
    infos.pushBack(i);
    return i.ok ? &infos[infos.size() - 1] : nullptr;
}

[[nodiscard]] za::I8 normalByte(float v)
{
    return static_cast<za::I8>(za::clamp(static_cast<int>(v * 127.f + (v < 0.f ? -0.5f : 0.5f)), -127, 127));
}

bool build(qmodel_t* mod, const Info& info, const aliashdr_t* kh)
{
    constexpr int numVerts   = 2 * sideVerts;
    constexpr int sideTris   = (ringsPerSide - 1) * cols * 2 + cols;
    constexpr int numIndexes = 2 * sideTris * 3;
    constexpr int numBones   = mostBones;
    aliashdr_t    skinHdr;
    ZA_MEMCPY(&skinHdr, kh, sizeof(aliashdr_t)); // (the hunk growing below may evict the body's model)
    kh                = &skinHdr;
    const int start   = Hunk_LowMark();
    auto*     hdr     = static_cast<aliashdr_t*>(Hunk_Alloc(static_cast<int>(sizeof(aliashdr_t))));
    auto*     bones   = static_cast<boneinfo_t*>(Hunk_Alloc(static_cast<int>(sizeof(boneinfo_t)) * numBones));
    auto*     bind    = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numBones));
    auto*     poses   = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numBones));
    auto*     verts   = static_cast<iqmvert_t*>(Hunk_Alloc(static_cast<int>(sizeof(iqmvert_t)) * numVerts));
    auto*     indexes = static_cast<unsigned short*>(Hunk_Alloc(static_cast<int>(sizeof(unsigned short)) * numIndexes));
    hdr->ident        = kh->ident;
    hdr->version      = kh->version;
    hdr->scale[0] = hdr->scale[1] = hdr->scale[2] = 1.f;
    hdr->boundingradius                           = 64.f;
    hdr->numskins                                 = kh->numskins;
    hdr->skinwidth                                = kh->skinwidth;
    hdr->skinheight                               = kh->skinheight;
    hdr->numverts                                 = numVerts;
    hdr->numverts_vbo                             = numVerts;
    hdr->numtris                                  = numIndexes / 3;
    hdr->numframes                                = 1;
    hdr->synctype                                 = ST_SYNC;
    hdr->numindexes                               = numIndexes;
    hdr->numposes                                 = 1;
    hdr->numbones                                 = numBones;
    hdr->poseverttype                             = aliashdr_t::PV_IQM;
    hdr->nextsurface                              = 0;
    hdr->frames[0].firstpose                      = 0;
    hdr->frames[0].numposes                       = 1;
    hdr->frames[0].interval                       = 0.1f;
    q_strlcpy(hdr->frames[0].name, "shoulder", sizeof(hdr->frames[0].name));
    ZA_MEMCPY(hdr->gltextures, kh->gltextures, sizeof(hdr->gltextures));
    ZA_MEMCPY(hdr->fbtextures, kh->fbtextures, sizeof(hdr->fbtextures));
    for (int i = 0; i < MAX_SKINS; i++) // the body's texels, as offsets from this header (they are other blocks)
        hdr->texels[i] = kh->texels[i]
                             ? reinterpret_cast<const byte*>(kh) + kh->texels[i] - reinterpret_cast<const byte*>(hdr)
                             : 0;
    for (int b = 0; b < numBones; b++)
    {
        q_snprintf(bones[b].name, sizeof(bones[b].name), "shoulder:%d", b);
        bones[b].parent = -1;
        for (int i = 0; i < 12; i++)
        {
            const float id          = i % 5 == 0 ? 1.f : 0.f;
            bones[b].inverse.mat[i] = id;
            bind[b].mat[i]          = id;
            poses[b].mat[i]         = id;
        }
    }
    int k = 0;
    for (int side = 0; side < 2; side++)
    {
        const Side& s    = info.side[side];
        const int   base = side * sideVerts;
        for (int i = 0; i < ringsPerSide; i++)
        {
            const Ring& r  = s.rest[i];
            const float bv = bvFrom + (bvTo - bvFrom) * static_cast<float>(i) / static_cast<float>(ringsPerSide - 1);
            for (int c = 0; c <= cols; c++)
            {
                const float     th = 2.f * pi * static_cast<float>(c) / static_cast<float>(cols);
                const float     co = za::cos(th), si = za::sin(th);
                const glm::vec3 p = r.c + r.a * (co * r.ra) + r.b * (si * r.rb);
                // (the dome's normals: from the torso end's middle, round as a ball)
                const glm::vec3 n  = i <= domeRings ? glm::normalize(p - s.rest[domeRings].c)
                                                    : glm::normalize(r.a * (co / r.ra) + r.b * (si / r.rb));
                const float     bu = buFrom + (buTo - buFrom) * static_cast<float>(c) / static_cast<float>(cols);
                iqmvert_t&      o  = verts[base + i * ringVerts + c];
                for (int q = 0; q < 3; q++)
                {
                    o.xyz[q]  = p[q];
                    o.norm[q] = normalByte(n[q]);
                }
                o.norm[3] = 0;
                o.st[0]   = info.s0 + (info.s1 - info.s0) * bu;
                o.st[1]   = info.t0 + (info.t1 - info.t0) * bv;
                for (int q = 0; q < 4; q++)
                {
                    o.weight[q] = 0;
                    o.idx[q]    = 0;
                }
                o.weight[0] = 255;
                o.idx[0]    = static_cast<za::U8>(side * ringsPerSide + i);
            }
        }
        // The dome's cap: its middle on the torso end's axis, capBack of its radius back (on the dome's first ring)
        iqmvert_t&      o   = verts[base + ringsPerSide * ringVerts];
        const Ring&     r0  = s.rest[0];
        const glm::vec3 tip = s.rest[domeRings].c - r0.n * (s.rest[domeRings].ra * capBack);
        for (int q = 0; q < 3; q++)
        {
            o.xyz[q]  = tip[q];
            o.norm[q] = normalByte(-r0.n[q]);
        }
        o.norm[3] = 0;
        o.st[0]   = info.s0 + (info.s1 - info.s0) * 0.5f * (buFrom + buTo);
        o.st[1]   = info.t0 + (info.t1 - info.t0) * bvFrom;
        for (int q = 0; q < 4; q++)
        {
            o.weight[q] = 0;
            o.idx[q]    = 0;
        }
        o.weight[0] = 255;
        o.idx[0]    = static_cast<za::U8>(side * ringsPerSide);
        // Triangles: wound outward (the ring's a, b, n right-handed on both sides).
        for (int i = 0; i + 1 < ringsPerSide; i++)
        {
            for (int c = 0; c < cols; c++)
            {
                const int v00 = base + i * ringVerts + c, v01 = v00 + 1, v10 = v00 + ringVerts, v11 = v10 + 1;
                const int tri[6]{v00, v11, v01, v00, v10, v11};
                for (int q = 0; q < 6; q++)
                {
                    indexes[k++] = static_cast<unsigned short>(tri[q]);
                }
            }
        }
        for (int c = 0; c < cols; c++)
        {
            indexes[k++] = static_cast<unsigned short>(base + ringsPerSide * ringVerts);
            indexes[k++] = static_cast<unsigned short>(base + c);
            indexes[k++] = static_cast<unsigned short>(base + c + 1);
        }
    }
    hdr->boneinfo     = reinterpret_cast<byte*>(bones) - reinterpret_cast<byte*>(hdr);
    hdr->bindpose     = reinterpret_cast<byte*>(bind) - reinterpret_cast<byte*>(hdr);
    hdr->boneposedata = reinterpret_cast<byte*>(poses) - reinterpret_cast<byte*>(hdr);
    hdr->vertexes     = reinterpret_cast<byte*>(verts) - reinterpret_cast<byte*>(hdr);
    hdr->indexes      = reinterpret_cast<byte*>(indexes) - reinterpret_cast<byte*>(hdr);
    if (mod->meshvbo)
    {
        GLMesh_DeleteVertexBuffer(mod);
    }
    GLMesh_LoadVertexBuffer(mod, hdr);
    mod->type      = mod_alias;
    mod->needload  = false;
    mod->numframes = 1;
    mod->synctype  = ST_SYNC;
    mod->flags     = 0;
    for (int i = 0; i < 3; i++)
    {
        mod->mins[i] = mod->ymins[i] = mod->rmins[i] = -128.f;
        mod->maxs[i] = mod->ymaxs[i] = mod->rmaxs[i] = 128.f;
    }
    Hunk_MoveToCache(start, &mod->cache, hdr, mod->name);
    Con_DPrintf("shoulderjoin: %s made (%d vertices, %d triangles)\n", mod->name, numVerts, numIndexes / 3);
    return true;
}

// The matrix taking ring `from` (as made) onto ring `to` (now), row-major 3x4.
void ringMatrix(const Ring& from, const Ring& to, float* m)
{
    const glm::mat3 lf{from.a * from.ra, from.b * from.rb, from.n};
    glm::mat3       lt{to.a * to.ra, to.b * to.rb, to.n};
    if (to.k < 1.f) // (squashed along w: the armpit's rings)
    {
        const glm::mat3 squash = glm::mat3{1.f} - glm::outerProduct(to.w, to.w) * (1.f - to.k);
        lt                     = squash * lt;
    }
    const glm::mat3 l = lt * glm::inverse(lf);
    const glm::vec3 t = to.c - l * from.c;
    for (int row = 0; row < 3; row++)
    {
        m[row * 4 + 0] = l[0][row];
        m[row * 4 + 1] = l[1][row];
        m[row * 4 + 2] = l[2][row];
        m[row * 4 + 3] = t[row];
    }
}

QVR_DEBUG_CMD void info_f()
{
    for (const Info& i : infos)
    {
        Con_Printf("%s: %s\n", i.name, i.ok ? "measured" : "not a body we know");
        for (int side = 0; i.ok && side < 2; side++)
        {
            const Side& s = i.side[side];
            Con_Printf("  %s: joint %.2f %.2f %.2f, arm end %.3f x %.3f m, %d rows, ball %.3f x %.3f m, top %.3f m, torso half %.3f m\n",
                       side ? "right" : "left",
                       s.joint.x / metre,
                       s.joint.y / metre,
                       s.joint.z / metre,
                       endsOf(s).arm.ra / metre,
                       endsOf(s).arm.rb / metre,
                       s.rows,
                       s.ballA / metre,
                       s.ballB / metre,
                       s.top / metre,
                       s.torsoHalf / metre);
        }
        if (i.ok)
        {
            Con_Printf("  torso block: s %.3f .. %.3f, t %.3f .. %.3f\n", i.s0, i.s1, i.t0, i.t1);
        }
    }
    // The cost: one body's joins posed (both sides' rings from its bones), timed over many (the body at rest).
    for (const Made& m : madeCache.made)
    {
        if (!m.model)
        {
            continue;
        }
        constexpr int runs = 2000;
        constexpr int most = 128;
        float         src[most * 12]{};
        float         out[mostBones * 12]{};
        for (int b = 0; b < most; b++)
        {
            src[b * 12 + 0] = src[b * 12 + 5] = src[b * 12 + 10] = 1.f;
        }
        const double t0 = Sys_DoubleTime();
        for (int r = 0; r < runs; r++)
        {
            (void)bones(m.body, src, most, out);
        }
        const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(m.model));
        Con_Printf("%s: %d vertices, %d triangles, %d bones; posing a body's joins %.2f us\n",
                   m.model->name,
                   hdr ? hdr->numverts : 0,
                   hdr ? hdr->numtris : 0,
                   mostBones,
                   (Sys_DoubleTime() - t0) * 1e6 / runs);
    }
}

} // namespace

bool makeModel(qmodel_t* mod)
{
    const za::SizeT len = ZA_STRLEN(mod->name), n = ZA_STRLEN(suffix);
    if (len <= n || ZA_STRCMP(mod->name + len - n, suffix) != 0)
    {
        return false;
    }
    char base[MAX_QPATH];
    q_strlcpy(base, mod->name, za::min(sizeof(base), len - n + 1));
    qmodel_t*   body = Mod_ForName(base, false);
    const Info* info = body ? infoFor(body) : nullptr;
    const auto* kh   = info ? static_cast<const aliashdr_t*>(Mod_Extradata(body)) : nullptr;
    return kh && build(mod, *info, kh);
}

qmodel_t* modelFor(const qmodel_t* body)
{
    if (!body || vr_body_shoulders.value == 0.f || ZA_STRNCMP(body->name, bodyNames, ZA_STRLEN(bodyNames)) != 0)
    {
        return nullptr;
    }
    for (const Made& m : madeCache.made)
    {
        if (m.body == body && !ZA_STRCMP(m.bodyName, body->name))
        {
            return m.model;
        }
    }
    Made m;
    m.body = body;
    q_strlcpy(m.bodyName, body->name, sizeof(m.bodyName));
    m.model = infoFor(body) ? Mod_ForName(va("%s%s", body->name, suffix), false) : nullptr;
    m.model = m.model && m.model->type == mod_alias ? m.model : nullptr;
    madeCache.made.pushBack(m);
    return m.model;
}

int bones(const qmodel_t* body, const float* src, int have, float* out, unsigned under)
{
    const Info* info = infoFor(body);
    if (!info || !src || have <= za::max(info->chest, za::max(info->arm[0], info->arm[1])))
    {
        return info ? mostBones : 0;
    }
    if (!out)
    {
        return mostBones;
    }
    for (int side = 0; side < 2; side++)
    {
        const Side&  s     = info->side[side];
        const float* chest = src + info->chest * 12;
        const float* arm   = src + info->arm[side] * 12;
        const Ends   rest  = endsOf(s, ((under >> side) & 1u) != 0u);
        Ends         now   = rest;
        now.torso          = carried(rest.torso, chest);
        now.arm            = carried(rest.arm, arm);
        {
            // (the torso's end turned vr_body_shoulderjoin_follow of the way the arm has turned from the chest, round
            // the shoulder as the arm carries it: the dome rides the deltoid, the bend between the ends less)
            const Ring      still = carried(rest.arm, chest);
            const glm::quat qs    = glm::quat_cast(glm::mat3{still.a, still.b, still.n});
            const glm::quat qn    = glm::quat_cast(glm::mat3{now.arm.a, now.arm.b, now.arm.n});
            const glm::quat part  = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f},
                                               qn * glm::inverse(qs),
                                               za::clamp(vr_body_shoulderjoin_follow.value, 0.f, 1.f));
            const glm::vec3 jc    = carried(Ring{s.joint}, chest).c;
            const glm::vec3 ja    = carried(Ring{s.joint}, arm).c;
            now.torso.c           = ja + part * (now.torso.c - jc);
            now.torso.a           = part * now.torso.a;
            now.torso.b           = part * now.torso.b;
            now.torso.n           = part * now.torso.n;
        }
        now.hem = carried(rest.hem, arm);
        // (the ball's girth as the chest's matrix scales it: the body's own size)
        const float m2u = glm::length(glm::vec3{chest[0], chest[4], chest[8]});
        Ring        rings[ringsPerSide];
        ringsOf(now, s, m2u, rings);
        for (int i = 0; i < ringsPerSide; i++)
        {
            ringMatrix(s.rest[i], rings[i], out + (side * ringsPerSide + i) * 12);
        }
    }
    return mostBones;
}

void init()
{
    Cmd_AddCommand("vr_body_shoulders_info", info_f);
}

} // namespace qvr::shoulderjoin
