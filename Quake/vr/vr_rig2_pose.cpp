// Joint transforms and skinning operate solely on the supplied pose and mesh.
#include "vr_rig2.hpp"
#include "vr_random.hpp"
#include "vr_geom_closest.hpp"
#include "common.h"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::rig2
{
using geom::deg;
using geom::pi;
namespace
{
// A ball joint's frame: its swing's zero `n`, its swings' axes (turning n toward fwd, toward side).
struct Frame
{
    glm::vec3 n{0.f, 0.f, -1.f}, f{1.f, 0.f, 0.f}, s{0.f, 1.f, 0.f};
    glm::vec3 axF{0.f}, axS{0.f};
};

[[nodiscard]] Frame frameOf(const Bone& b)
{
    Frame fr;
    fr.n                   = geom::safeNormalize(b.neutral, glm::vec3{0.f, 0.f, -1.f}, 1e-6f);
    const glm::vec3 helper = za::abs(fr.n.x) < 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f};
    fr.f   = geom::safeNormalize(b.fwd - fr.n * glm::dot(b.fwd, fr.n), glm::normalize(glm::cross(fr.n, helper)), 1e-6f);
    fr.s   = geom::safeNormalize(b.side - fr.n * glm::dot(b.side, fr.n) - fr.f * glm::dot(b.side, fr.f),
                                 glm::cross(fr.n, fr.f),
                                 1e-6f);
    fr.axF = glm::cross(fr.n, fr.f);
    fr.axS = glm::cross(fr.n, fr.s);
    return fr;
}

[[nodiscard]] glm::quat ballTurn(const Frame& fr, const glm::vec3& a)
{
    return rigpose::fromVector((fr.axF * a.x + fr.axS * a.y) * deg) * glm::angleAxis(a.z * deg, fr.n);
}

[[nodiscard]] glm::vec3 parentDir(const Rig& rig, int b)
{
    const Bone& bone = rig.bones[b];
    if (bone.parent < 0)
    {
        return glm::vec3{0.f, 0.f, 1.f};
    }
    const Bone& p = rig.bones[bone.parent];
    return geom::safeNormalize(bone.pivot - p.pivot,
                               geom::safeNormalize(p.end - p.pivot, glm::vec3{0.f, 0.f, 1.f}, 1e-6f),
                               1e-6f);
}

[[nodiscard]] glm::vec3 boneDir(const Bone& b)
{
    return geom::safeNormalize(b.end - b.pivot, glm::vec3{0.f, 0.f, 1.f}, 1e-6f);
}

// A hinge's bend of direction `d` from its parent's `pd` about `axis` (degrees; both projected on its plane).
[[nodiscard]] float bendOf(const glm::vec3& axis, const glm::vec3& pd, const glm::vec3& d)
{
    const glm::vec3 a = geom::safeNormalize(axis, glm::vec3{0.f, 1.f, 0.f}, 1e-6f);
    const glm::vec3 p = pd - a * glm::dot(pd, a);
    const glm::vec3 q = d - a * glm::dot(d, a);
    return za::atan2(glm::dot(glm::cross(p, q), a), glm::dot(p, q)) / deg;
}

} // namespace

// ---- The joints ----

int boneByName(const Rig& rig, const char* name)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        if (!q_strcasecmp(rig.bones[b].name, name))
        {
            return b;
        }
    }
    return -1;
}

glm::vec3 restAngles(const Rig& rig, int b)
{
    const Bone& bone = rig.bones[b];
    if (bone.joint == Joint::Ball)
    {
        const Frame     fr = frameOf(bone);
        const glm::vec3 d  = boneDir(bone);
        const glm::vec3 v  = glm::cross(fr.n, d);
        const float     s  = glm::length(v);
        if (s < 1e-6f)
        {
            return glm::vec3{0.f};
        }
        const glm::vec3 r = v / s * za::atan2(s, glm::dot(fr.n, d));
        return glm::vec3{glm::dot(r, fr.axF) / deg, glm::dot(r, fr.axS) / deg, 0.f};
    }
    if (bone.joint == Joint::Hinge)
    {
        return glm::vec3{bendOf(bone.axis, parentDir(rig, b), boneDir(bone)), 0.f, 0.f};
    }
    return glm::vec3{0.f};
}

Pose restPose(const Rig& rig)
{
    Pose p;
    for (int b = 0; b < rig.numBones; b++)
    {
        p.a[b] = restAngles(rig, b);
    }
    return p;
}

glm::vec3 clampAngles(const Rig& rig, int b, const glm::vec3& in)
{
    const Bone& bone = rig.bones[b];
    glm::vec3   a    = in;
    if (bone.joint == Joint::Ball)
    {
        const float lx = a.x >= 0.f ? bone.swingX.y : -bone.swingX.x;
        const float ly = a.y >= 0.f ? bone.swingY.y : -bone.swingY.x;
        a.x            = lx <= 1e-3f ? 0.f : a.x;
        a.y            = ly <= 1e-3f ? 0.f : a.y;
        const float ex = lx > 1e-3f ? a.x / lx : 0.f, ey = ly > 1e-3f ? a.y / ly : 0.f;
        const float e = ex * ex + ey * ey;
        if (e > 1.f)
        {
            const float k = 1.f / za::sqrt(e);
            a.x *= k;
            a.y *= k;
        }
        a.z = za::clamp(a.z, bone.twist.x, bone.twist.y);
        return a;
    }
    if (bone.joint == Joint::Hinge)
    {
        return glm::vec3{za::clamp(a.x, bone.range.x, bone.range.y), 0.f, 0.f};
    }
    return restAngles(rig, b);
}

bool withinLimits(const Rig& rig, int b, const glm::vec3& a, float slackDeg)
{
    const glm::vec3 c = clampAngles(rig, b, a);
    return glm::length(c - a) <= slackDeg;
}

Pose randomPose(const Rig& rig, za::U32& seed)
{
    Pose p = restPose(rig);
    for (int b = 0; b < rig.numBones; b++)
    {
        const Bone& bone = rig.bones[b];
        if (bone.joint == Joint::Ball)
        {
            const float phi = vrand::xorshift01(seed) * 2.f * pi, r = za::sqrt(vrand::xorshift01(seed));
            const float cx = za::cos(phi), cy = za::sin(phi);
            p.a[b].x = r * cx * (cx >= 0.f ? bone.swingX.y : -bone.swingX.x);
            p.a[b].y = r * cy * (cy >= 0.f ? bone.swingY.y : -bone.swingY.x);
            p.a[b].z = bone.twist.x + (bone.twist.y - bone.twist.x) * vrand::xorshift01(seed);
        }
        else if (bone.joint == Joint::Hinge)
        {
            p.a[b].x = bone.range.x + (bone.range.y - bone.range.x) * vrand::xorshift01(seed);
        }
    }
    return p;
}

void forward(const Rig& rig, const Pose& pose, rigpose::Rigid* out)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        const Bone& bone = rig.bones[b];
        glm::quat   R{1.f, 0.f, 0.f, 0.f};
        if (bone.joint == Joint::Ball)
        {
            const Frame fr = frameOf(bone);
            R              = ballTurn(fr, pose.a[b]) * glm::inverse(ballTurn(fr, restAngles(rig, b)));
        }
        else if (bone.joint == Joint::Hinge)
        {
            R = glm::angleAxis((pose.a[b].x - restAngles(rig, b).x) * deg,
                               geom::safeNormalize(bone.axis, glm::vec3{0.f, 1.f, 0.f}, 1e-6f));
        }
        rigpose::Rigid L;
        L.rot = R;
        L.pos = bone.pivot - R * bone.pivot;
        if (bone.parent >= 0 && bone.parent < b)
        {
            const rigpose::Rigid& P = out[bone.parent];
            out[b].rot              = glm::normalize(P.rot * L.rot);
            out[b].pos              = P.rot * L.pos + P.pos;
        }
        else
        {
            out[b] = L;
        }
    }
}

glm::vec3 aimAngles(const Rig& rig, int b, const rigpose::Rigid& Fparent, const glm::vec3& dir, const glm::vec3& current, bool clamp)
{
    const Bone& bone = rig.bones[b];
    const glm::vec3 d = geom::safeNormalize(glm::inverse(Fparent.rot) * dir, boneDir(bone), 1e-6f); // (in the rest pose's space)
    if (bone.joint == Joint::Ball)
    {
        const Frame     fr = frameOf(bone);
        const glm::vec3 v  = glm::cross(fr.n, d);
        const float     s  = glm::length(v);
        glm::vec3       a{0.f, 0.f, current.z};
        if (s > 1e-6f)
        {
            const glm::vec3 r = v / s * za::atan2(s, glm::dot(fr.n, d));
            a.x               = glm::dot(r, fr.axF) / deg;
            a.y               = glm::dot(r, fr.axS) / deg;
        }
        return clamp ? clampAngles(rig, b, a) : a;
    }
    if (bone.joint == Joint::Hinge)
    {
        const glm::vec3 a{bendOf(bone.axis, parentDir(rig, b), d), 0.f, 0.f};
        return clamp ? clampAngles(rig, b, a) : a;
    }
    return current;
}

glm::quat localOf(const Rig& rig, int b, const glm::vec3& angles)
{
    const Bone& bone = rig.bones[b];
    if (bone.joint == Joint::Ball)
    {
        const Frame fr = frameOf(bone);
        return glm::normalize(ballTurn(fr, angles) * glm::inverse(ballTurn(fr, restAngles(rig, b))));
    }
    if (bone.joint == Joint::Hinge)
    {
        return glm::angleAxis((angles.x - restAngles(rig, b).x) * deg,
                              geom::safeNormalize(bone.axis, glm::vec3{0.f, 1.f, 0.f}, 1e-6f));
    }
    return glm::quat{1.f, 0.f, 0.f, 0.f};
}

glm::vec3 anglesOf(const Rig& rig, int b, const glm::quat& local)
{
    const Bone& bone = rig.bones[b];
    if (bone.joint == Joint::Ball)
    {
        // ballTurn(a) = local ballTurn(rest): its twist about n (the swing-twist split), its swing's rotation vector.
        const Frame fr    = frameOf(bone);
        glm::quat   q     = glm::normalize(local * ballTurn(fr, restAngles(rig, b)));
        q                 = q.w < 0.f ? -q : q;
        const float tw    = 2.f * za::atan2(glm::dot(glm::vec3{q.x, q.y, q.z}, fr.n), q.w);
        glm::quat   swing = glm::normalize(q * glm::inverse(glm::angleAxis(tw, fr.n)));
        swing             = swing.w < 0.f ? -swing : swing;
        const glm::vec3 im{swing.x, swing.y, swing.z};
        const float     s     = glm::length(im);
        const glm::vec3 r     = s > 1e-7f ? im * (2.f * za::atan2(s, swing.w) / s) : im * 2.f;
        float           twDeg = tw / deg;
        twDeg                 = twDeg > 180.f ? twDeg - 360.f : twDeg < -180.f ? twDeg + 360.f : twDeg;
        return glm::vec3{glm::dot(r, fr.axF) / deg, glm::dot(r, fr.axS) / deg, twDeg};
    }
    if (bone.joint == Joint::Hinge)
    {
        const glm::vec3 axis = geom::safeNormalize(bone.axis, glm::vec3{0.f, 1.f, 0.f}, 1e-6f);
        glm::quat       q    = glm::normalize(local);
        q                    = q.w < 0.f ? -q : q;
        const float tw       = 2.f * za::atan2(glm::dot(glm::vec3{q.x, q.y, q.z}, axis), q.w);
        return glm::vec3{restAngles(rig, b).x + tw / deg, 0.f, 0.f};
    }
    return glm::vec3{0.f};
}

glm::mat3 keyAxes(const Rig& rig, int b)
{
    if (b < 0 || b >= rig.numBones)
    {
        return glm::mat3{1.f};
    }
    const Bone& bone = rig.bones[b];
    if (bone.joint == Joint::Ball)
    {
        const Frame fr = frameOf(bone);
        return glm::mat3{fr.axF, fr.axS, fr.n}; // (orthonormal, right-handed: s, -f, n)
    }
    if (bone.joint == Joint::Hinge)
    {
        const glm::vec3 x = geom::safeNormalize(bone.axis, glm::vec3{0.f, 1.f, 0.f}, 1e-6f);
        const glm::vec3 d = boneDir(bone);
        const glm::vec3 z = geom::safeNormalize(d - x * glm::dot(d, x),
                                                za::abs(x.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f},
                                                1e-6f);
        const glm::vec3 zz = glm::normalize(z - x * glm::dot(z, x));
        return glm::mat3{x, glm::cross(zz, x), zz};
    }
    return glm::mat3{1.f};
}

bool clampLocal(const Rig& rig, int b, glm::quat& local)
{
    if (b < 0 || b >= rig.numBones || (rig.bones[b].joint != Joint::Ball && rig.bones[b].joint != Joint::Hinge))
    {
        return false;
    }
    // (a hinge's turn off its axis is not one it makes: its bend alone)
    const glm::quat held = localOf(rig, b, clampAngles(rig, b, anglesOf(rig, b, local)));
    const float     d    = za::abs(glm::dot(glm::normalize(local), held));
    if (d >= za::cos(0.005f * deg)) // (0.01 degrees)
    {
        return false;
    }
    local = held;
    return true;
}

PhysJoint physJoint(const Rig& rig, int b)
{
    PhysJoint   j;
    const Bone& bone = rig.bones[b];
    if (bone.joint == Joint::Ball)
    {
        // Its zero's frame F0 (z the swing's zero n, x toward fwd); A: F0 turned to the swing's middle (the cone round
        // it, its axes toward fwd and side); B: F0 as the rest pose's bone carries it, less the twist's middle. Box3D's
        // B relative to A is then inverse(F0) inverse(T_mid) T(a) F0 rotZ(-twist mid): no swing nor twist at the middle.
        const Frame     fr = frameOf(bone);
        const glm::mat3 m0{fr.f, glm::cross(fr.n, fr.f), fr.n};
        const glm::quat F0 = glm::normalize(glm::quat_cast(m0));
        const glm::vec3 mid{(bone.swingX.x + bone.swingX.y) * 0.5f, (bone.swingY.x + bone.swingY.y) * 0.5f, 0.f};
        const float     twistMid = (bone.twist.x + bone.twist.y) * 0.5f;
        j.frameA                 = glm::normalize(ballTurn(fr, mid) * F0);
        const glm::vec3 rest     = restAngles(rig, b);
        j.frameB                 = glm::normalize(ballTurn(fr, glm::vec3{rest.x, rest.y, 0.f}) * F0 *
                                                  glm::angleAxis(-twistMid * deg, glm::vec3{0.f, 0.f, 1.f}));
        j.coneX                  = za::max(bone.swingX.y - bone.swingX.x, 0.f) * 0.5f * deg;
        j.coneY                  = za::max(bone.swingY.y - bone.swingY.x, 0.f) * 0.5f * deg;
        j.twist                  = za::max(bone.twist.y - bone.twist.x, 0.f) * 0.5f * deg;
    }
    else if (bone.joint == Joint::Hinge)
    {
        const glm::vec3 axis = geom::safeNormalize(bone.axis, glm::vec3{0.f, 1.f, 0.f}, 1e-6f);
        const glm::vec3 z{0.f, 0.f, 1.f};
        const float     c  = glm::dot(z, axis);
        const glm::vec3 cr = glm::cross(z, axis);
        j.frameA = c < -0.9999f ? glm::quat{0.f, 1.f, 0.f, 0.f} : glm::normalize(glm::quat{1.f + c, cr.x, cr.y, cr.z});
        j.frameB = j.frameA;
        const float rest = restAngles(rig, b).x;
        j.lower          = (bone.range.x - rest) * deg;
        j.upper          = (bone.range.y - rest) * deg;
    }
    return j;
}

void stretchChain(const Rig& rig, rigpose::Rigid* F, const Stretches& st)
{
    for (int i = 0; i < st.n; i++)
    {
        const BoneStretch& s = st.b[i];
        if (s.bone < 0 || s.bone >= rig.numBones || s.by == 1.f)
        {
            continue;
        }
        const glm::vec3 shift = F[s.bone].rot * (((s.by - 1.f) * s.length) * s.axis);
        for (int d = 0; d < rig.numBones; d++)
        {
            int p = rig.bones[d].parent;
            while (p >= 0 && p != s.bone)
            {
                p = rig.bones[p].parent;
            }
            if (p == s.bone)
            {
                F[d].pos += shift;
            }
        }
    }
}

void skin(const Rig& rig, const rigpose::Rigid* F, const glm::vec3* rest, int numVerts, glm::vec3* out, bool dq, const Stretches* st)
{
    const int  nw        = static_cast<int>(rig.weights.size());
    const auto stretchOf = [st](int bone) -> const BoneStretch*
    {
        for (int i = 0; st && i < st->n; i++)
        {
            if (st->b[i].bone == bone && st->b[i].by != 1.f)
            {
                return &st->b[i];
            }
        }
        return nullptr;
    };
    for (int v = 0; v < numVerts; v++)
    {
        const glm::vec3 p = rest[v];
        if (v >= nw || rig.weights[static_cast<za::SizeT>(v)].n == 0)
        {
            out[v] = rigpose::apply(F[0], p);
            continue;
        }
        const Weights& w = rig.weights[static_cast<za::SizeT>(v)];
        if (!dq)
        {
            glm::vec3 q{0.f};
            for (int i = 0; i < w.n; i++)
            {
                const BoneStretch* s = st ? stretchOf(w.bone[i]) : nullptr;
                q += rigpose::apply(F[w.bone[i]], s ? stretchedPlace(*s, p) : p) * w.w[i];
            }
            out[v] = q;
            continue;
        }
        // Dual quaternions (Kavan et al. 2007): the rotations blended on the same hemisphere as the heaviest.
        const glm::quat r0 = F[w.bone[0]].rot;
        glm::quat       br{0.f, 0.f, 0.f, 0.f}, bd{0.f, 0.f, 0.f, 0.f};
        for (int i = 0; i < w.n; i++)
        {
            const rigpose::Rigid& T   = F[w.bone[i]];
            const float           sgn = glm::dot(T.rot, r0) < 0.f ? -1.f : 1.f;
            const glm::quat       d   = glm::quat{0.f, T.pos.x, T.pos.y, T.pos.z} * T.rot * 0.5f;
            br                        = br + T.rot * (w.w[i] * sgn);
            bd                        = bd + d * (w.w[i] * sgn);
        }
        const float len = za::max(glm::length(br), 1e-6f);
        br              = br * (1.f / len);
        bd              = bd * (1.f / len);
        const glm::vec3 rv{br.x, br.y, br.z}, dv{bd.x, bd.y, bd.z};
        const glm::vec3 t = 2.f * (br.w * dv - bd.w * rv + glm::cross(rv, dv));
        out[v]            = br * p + t;
    }
}

float weightOn(const Rig& rig, int v, int bone)
{
    if (v < 0 || v >= static_cast<int>(rig.weights.size()))
    {
        return 0.f;
    }
    const Weights& w = rig.weights[static_cast<za::SizeT>(v)];
    for (int i = 0; i < w.n; i++)
    {
        if (w.bone[i] == bone)
        {
            return w.w[i];
        }
    }
    return 0.f;
}
} // namespace qvr::rig2
