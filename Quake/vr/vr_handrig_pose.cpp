// Shared joint transforms and rig assets. The loader owns file validation and GPU resources.
#include "vr_handrig.hpp"
#include "vr_handrig_pose.hpp"
#include "vr_geom.hpp"
#include "vr_process.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "Zancle/Algorithm/Copy.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/gtc/quaternion.hpp>
namespace qvr::handrig
{
namespace data
{
#include "vr_handrig_data_mesh.inc"
}

namespace
{
using geom::vec;
// ----------------------------------------------------------------------------
// The compiled rig (vr_handrig_data.inc)

Rig compiledRig()
{
    Rig r;
    r.source = "compiled";
    for (int f = 0; f < FingerCount; f++)
    {
        for (int k = 0; k < jointsPerFinger; k++)
        {
            r.pivot[f][k] = vec(data::pivots[f][k]);
            for (int fr = 0; fr < data::numFrames; fr++)
            {
                const float* q    = data::turns[f][fr][k];
                r.turns[f][fr][k] = glm::quat{q[3], q[0], q[1], q[2]};
            }
        }
    }
    // The palm's vertices, then the fingers' (the fingers' first rings and the webs are in both: duplicates).
    r.vertices.reserve(data::numPalmVertices + data::numVertices);
    for (const data::PalmVertex& pv : data::palmVertices)
    {
        Vertex v;
        v.pos   = vec(pv.pos);
        v.count = pv.count;
        za::copy(pv.joint, pv.joint + 4, v.joint);
        za::copy(pv.weight, pv.weight + 4, v.weight);
        r.vertices.pushBack(v);
    }
    for (const data::Vertex& dv : data::vertices)
    {
        Vertex v;
        v.pos   = vec(dv.pos);
        v.count = dv.count;
        za::copy(dv.joint, dv.joint + 4, v.joint);
        za::copy(dv.weight, dv.weight + 4, v.weight);
        r.vertices.pushBack(v);
    }
    for (const auto& t : data::palmTriangles)
    {
        r.triangles.pushBack({t[0], t[1], t[2]});
    }
    for (const auto& t : data::fingerTriangles)
    {
        r.triangles.pushBack({data::numPalmVertices + t[0], data::numPalmVertices + t[1], data::numPalmVertices + t[2]});
    }
    for (const data::SegmentSphere& s : data::segmentSpheres)
    {
        r.segmentSpheres.pushBack({s.finger, s.bone, vec(s.c), s.r});
    }
    for (const auto& s : data::palmSpheres)
    {
        r.palmSpheres.pushBack({vec(s), s[3]});
    }
    for (const auto& s : data::thenarSpheres)
    {
        r.thenarSpheres.pushBack({vec(s), s[3]});
    }
    return r;
}

// The shipped hand: the reference edits are measured against.
// Built before main (no first-call guard): only constexpr data goes in (vr_handrig_data.inc).
const Rig referenceRig = compiledRig();


// The compiled reference can serve either shape until the loader installs an edit.
struct Rigs
{
    Rig      loaded[ShapeCount];
    bool     ready[ShapeCount]{};
    bool     triedFeminine{};
    unsigned generation{1};
};
mem::Process<Rigs> rigs;
} // namespace
const Rig& reference()
{
    return referenceRig;
}
const Rig& standardRig()
{
    return rigs.ready[StandardShape] ? rigs.loaded[StandardShape] : referenceRig;
}
Shape shapeInUse()
{
    return vr_hand_shape.value >= 0.5f && rigs.ready[FeminineShape] ? FeminineShape : StandardShape;
}
bool feminineTried()
{
    return rigs.triedFeminine;
}
void rejectFeminine()
{
    rigs.triedFeminine        = true;
    rigs.ready[FeminineShape] = false;
}
void installRig(Shape shape, Rig&& r)
{
    rigs.loaded[shape] = ZA_MOVE(r);
    rigs.ready[shape]  = true;
    if (shape == FeminineShape)
        rigs.triedFeminine = true;
    ++rigs.generation;
}
namespace
{
const Rig& current()
{
    return shapeInUse() == FeminineShape ? rigs.loaded[FeminineShape] : standardRig();
}
[[nodiscard]] glm::quat turnAt(int finger, int joint, int frame)
{
    return current().turns[finger][frame][joint];
}

[[nodiscard]] glm::quat turn(int finger, int joint, float curl)
{
    const float c = za::fmin(za::fmax(curl, 0.f), static_cast<float>(data::numFrames - 1));
    const int   a = za::min(static_cast<int>(c), data::numFrames - 2);
    return glm::slerp(turnAt(finger, joint, a), turnAt(finger, joint, a + 1), c - static_cast<float>(a));
}

// A turn about a joint's pivot.
[[nodiscard]] Rigid about(int finger, int joint, const glm::quat& q)
{
    const glm::mat3 r     = glm::mat3_cast(q);
    const glm::vec3 pivot = current().pivot[finger][joint];
    return {r, pivot - r * pivot};
}

void segments(const Pose& p,
              int         finger,
              const float curls[jointsPerFinger],
              Rigid       out[jointsPerFinger + 1],
              glm::quat   turns[jointsPerFinger])
{
    out[0] = {glm::mat3{1.f}, p.shift[finger]};
    for (int k = 0; k < jointsPerFinger; k++)
    {
        glm::quat q = turn(finger, k, curls[k]);
        if (finger == Thumb && k == 0)
        {
            q = p.metacarpal * q;
        }
        q          = glm::normalize(q);
        turns[k]   = q;
        out[k + 1] = out[k] * about(finger, k, q);
    }
}

// A vertex where its joints put it (the GPU's blend).
[[nodiscard]] glm::vec3 blend(const Posed& posed, const Vertex& v)
{
    if (v.count == 1)
    {
        return posed.joint[v.joint[0]](v.pos);
    }
    glm::vec3 out{0.f};
    for (int i = 0; i < v.count; i++)
    {
        out += v.weight[i] * posed.joint[v.joint[i]](v.pos);
    }
    return out;
}

} // namespace
const Rig& rig()
{
    return current();
}

unsigned generation()
{
    return rigs.generation * 2u + static_cast<unsigned>(shapeInUse());
}

void pose(const Pose& p, Posed& out)
{
    for (int f = 0; f < FingerCount; f++)
    {
        segments(p, f, p.curl[f], out.segment[f], out.turn[f]);
    }
    const glm::quat none{1.f, 0.f, 0.f, 0.f};
    for (int j = 0; j < data::numJoints; j++)
    {
        const data::Joint& d = data::joints[j];
        switch (d.kind)
        {
            case data::PalmJoint:
                out.joint[j] = Rigid{};
                break;
            case data::SegmentJoint:
                out.joint[j] = out.segment[d.finger][d.index];
                break;
            case data::PartJoint:
                // After the segment before the joint, the joint's turn by its share (slerped: the ring there keeps its
                // size however far the joint turns).
                out.joint[j] = out.segment[d.finger][d.index] *
                               about(d.finger,
                                     d.index,
                                     glm::normalize(glm::slerp(none, out.turn[d.finger][d.index], d.share)));
                break;
        }
    }
}

void vertices(const Posed& posed, za::Vector<glm::vec3>& out, za::SizeT stride)
{
    const Rig& r = current();
    stride       = za::max(stride, za::SizeT{1});
    out.resize(r.vertices.empty() ? 0 : 1 + (r.vertices.size() - 1) / stride);
    for (za::SizeT v = 0; v < out.size(); v++)
    {
        out[v] = blend(posed, r.vertices[v * stride]);
    }
}

void fingerSegments(const Pose& p, int finger, const float curls[jointsPerFinger], Rigid out[jointsPerFinger + 1])
{
    glm::quat turns[jointsPerFinger];
    segments(p, finger, curls, out, turns);
}

float jointRate(int finger, int joint)
{
    float rate = 0.f;
    for (int f = 0; f + 1 < data::numFrames - 1; f++) // the closing path, frames 0..4
    {
        glm::quat d = glm::normalize(glm::inverse(turnAt(finger, joint, f)) * turnAt(finger, joint, f + 1));
        if (d.w < 0.f)
        {
            d = -d;
        }
        rate = za::fmax(rate, glm::angle(d));
    }
    return rate;
}

void skin(const Posed& posed, float out[data::numJoints * 12])
{
    for (int j = 0; j < data::numJoints; j++)
    {
        const Rigid& m = posed.joint[j];
        float*       o = out + j * 12;
        for (int row = 0; row < 3; row++)
        {
            o[row * 4 + 0] = m.r[0][row];
            o[row * 4 + 1] = m.r[1][row];
            o[row * 4 + 2] = m.r[2][row];
            o[row * 4 + 3] = m.t[row];
        }
    }
}

} // namespace qvr::handrig
