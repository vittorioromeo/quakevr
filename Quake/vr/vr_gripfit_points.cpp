// vr_gripfit_points.cpp -- see vr_gripfit_points.hpp.

#include "vr_gripfit_points.hpp"
#include "vr_grasp.hpp"
#include "vr_handfit.hpp"
#include "vr_handrig.hpp"
#include "vr_process.hpp"
#include "q_types.h"
#include "console.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_g.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"

#include <glm/geometric.hpp>
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

namespace qvr::gripfit
{

namespace
{

constexpr int   fingers = handrig::FingerCount;
constexpr float none    = handfit::none;

// Chosen once per rig model (a cache).
mem::Process<RigPoints> rigPoints;

// The `most` of `from` (vertex indices) spread over them: each the furthest from those chosen before, from the one
// furthest from their middle (once per rig).
void farthest(const za::Vector<int>& from, int most, za::Vector<int>& out)
{
    out.clear();
    const za::Vector<handrig::Vertex>& vs = handrig::rig().vertices;
    if (from.empty())
    {
        return;
    }
    glm::vec3 mid{0.f};
    for (const int i : from)
    {
        mid += vs[static_cast<za::SizeT>(i)].pos;
    }
    mid /= static_cast<float>(from.size());
    za::Vector<float> dist; // (squared: from the middle, then from the nearest chosen)
    for (const int i : from)
    {
        const glm::vec3 d = vs[static_cast<za::SizeT>(i)].pos - mid;
        dist.pushBack(glm::dot(d, d));
    }
    for (int n = 0; n < most && n < static_cast<int>(from.size()); n++)
    {
        za::SizeT pick = 0;
        for (za::SizeT k = 1; k < dist.size(); k++)
        {
            pick = dist[k] > dist[pick] ? k : pick;
        }
        if (n > 0 && dist[pick] <= 0.f)
        {
            break; // (every vertex already chosen)
        }
        const glm::vec3 c = vs[static_cast<za::SizeT>(from[pick])].pos;
        out.pushBack(from[pick]);
        for (za::SizeT k = 0; k < dist.size(); k++)
        {
            const glm::vec3 d = vs[static_cast<za::SizeT>(from[k])].pos - c;
            dist[k]           = n == 0 ? glm::dot(d, d) : za::fmin(dist[k], glm::dot(d, d));
        }
    }
}

} // namespace

const RigPoints& rigPointsNow()
{
    RigPoints& r = rigPoints;
    if (r.made && r.generation == handrig::generation())
    {
        return r;
    }
    r.made                  = true;
    r.generation            = handrig::generation();
    const handrig::Rig& rig = handrig::rig();
    za::Vector<int>     groups[1 + fingers];
    float               lo = none, hi = -none;
    for (za::SizeT i = 0; i < rig.vertices.size(); i++)
    {
        const handrig::Vertex& v    = rig.vertices[i];
        int                    best = 0;
        for (int k = 1; k < v.count && k < 4; k++)
        {
            best = v.weight[k] > v.weight[best] ? k : best;
        }
        const int  joint = v.joint[best];
        const bool palm  = joint < 0 || joint >= handrig::data::numJoints ||
                           handrig::data::joints[joint].kind == handrig::data::PalmJoint;
        const int finger = palm ? -1 : za::clamp(static_cast<int>(handrig::data::joints[joint].finger), 0, fingers - 1);
        groups[palm ? 0 : 1 + finger].pushBack(static_cast<int>(i));
        lo = za::fmin(lo, v.pos.x);
        hi = za::fmax(hi, v.pos.x);
    }
    r.length = hi > lo ? hi - lo : 0.f;
    farthest(groups[0], bodyMost, r.body);
    for (int f = 0; f < fingers; f++)
    {
        farthest(groups[1 + f], fingerMost, r.finger[f]);
    }
    // seat's: the vertices on the palm's side (+y) of each part's middle; of the palm's, the wrist's third left out.
    for (int g = 0; g <= fingers; g++)
    {
        float x0 = none, x1 = -none, mid = 0.f;
        for (const int i : groups[g])
        {
            const glm::vec3& p = rig.vertices[static_cast<za::SizeT>(i)].pos;
            x0                 = za::fmin(x0, p.x);
            x1                 = za::fmax(x1, p.x);
            mid += p.y / static_cast<float>(groups[g].size());
        }
        const float     from = g == 0 ? x0 + (x1 - x0) * 0.33f : x0;
        za::Vector<int> side;
        for (const int i : groups[g])
        {
            const glm::vec3& p = rig.vertices[static_cast<za::SizeT>(i)].pos;
            if (p.y > mid && p.x >= from)
            {
                side.pushBack(i);
            }
        }
        farthest(side, g == 0 ? palmSkinMost : padMost, g == 0 ? r.palmSkin : r.pads[g - 1]);
    }
    return r;
}

bool palmLaid(const grasp::Shape& shape, const glm::mat4& inRig, float cm)
{
    if (!vr_grip_fit.value || vr_grip_seat_reach.value <= 0.f)
    {
        return false;
    }
    constexpr float            in = 0.6f, off = backMost + 0.35f; // cm (its points are sparse)
    const RigPoints&           r = rigPointsNow();
    const grasp::DistanceQuery query{shape, inRig};
    float                      least = none;
    int                        on = 0, deep = 0;
    for (const int i : r.palmSkin)
    {
        float     d;
        glm::vec3 at, n;
        if (query.sample(handrig::rig().vertices[static_cast<za::SizeT>(i)].pos, (off + 0.1f) * cm, d, at, n))
        {
            least = za::fmin(least, d / cm);
            on += d > -in * cm && d < off * cm ? 1 : 0;
            deep += d <= -in * cm ? 1 : 0;
        }
    }
    // (a few points deep in it are its hollow or open side's, where inside and outside are told apart wrongly: an armour
    // plate, a limb's torn end. A thing not laid on the palm has most of the palm in it, or none of the palm near)
    const bool laid = on > 0 && deep <= on;
    if (vr_debug_carry.value)
    {
        Con_Printf("gripseat: client: %s, %d of the palm's points on it, %d deep, the nearest %.2f cm\n",
                   laid ? "laid" : "not laid",
                   on,
                   deep,
                   least);
    }
    return laid;
}

} // namespace qvr::gripfit
