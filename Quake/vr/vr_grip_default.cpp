#include "vr_geom_closest.hpp"
#include "vr_units.hpp"
#include "vr_props.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/common.hpp>
#include <glm/matrix.hpp>
#include "vr_grip.hpp"
#include <glm/geometric.hpp>
namespace qvr::grip
{
// The default hand's frame (the right hand; the left mirrored), for a hand not measured: the jointed hand at the
// shipped settings (vr_world_scale 1.25, vr_gunmodelscale 0.7, the shipped hand calibration), measured with
// vr_grip_frame (2026-09-29; the same at any hand pose: it is in the hand's frame).
HandFrame defaultFrame(bool left)
{
    HandFrame f;
    f.palm          = {-3.54f, -0.05f, -2.08f};
    f.palmNormal    = {0.f, 1.f, 0.f};
    f.channelPoint  = {-1.17f, 0.03f, -1.98f};
    f.channelDir    = glm::normalize(glm::vec3{0.06f, 0.1f, 0.99f});
    f.channelRadius = 0.28f;
    if (left)
    {
        f.palm.y         = -f.palm.y;
        f.palmNormal.y   = -f.palmNormal.y;
        f.channelPoint.y = -f.channelPoint.y;
        f.channelDir.y   = -f.channelDir.y;
    }
    return f;
}


int longAxis(const Prop& prop)
{
    const glm::vec3 size = prop.hi - prop.lo;
    return size.x >= size.y && size.x >= size.z ? 0 : size.y >= size.z ? 1 : 2;
}

bool freeGrip(const Prop& prop)
{
    if (props::value(prop.slot, props::Key::FingerManual) >= 0.5f)
        return false;
    const auto      mode = static_cast<Mode>(za::lround(props::value(prop.slot, props::Key::GripMode)));
    const glm::vec3 size = prop.hi - prop.lo;
    const float     span = za::max(size.x, za::max(size.y, size.z)) / units::metresToUnits();
    // A wide, independently supported load needs the existing two-hand
    // surface fit. A hand on its far side need not face the other hand.
    return mode != Mode::Fixed && span >= 0.05f &&
           (mode != Mode::WhereTaken || za::min(size.x, za::min(size.y, size.z)) < 0.40f * units::metresToUnits());
}

// Take the surface in front of the curling fingers, keeping the orientation and the point
// along the prop. Ease a grazing grip just inside the edge to give two fingers purchase.
// Sample only the local patch: the far end of a tilted stick must not push the hand away.
glm::vec3 surfacePlace(const Prop& prop, const HandFrame& frame, const Place& taken)
{
    const float cm     = 0.01f * units::metresToUnits();
    const auto  toProp = glm::transpose(taken.rot);
    const auto  palmN  = glm::normalize(frame.palmNormal);
    const auto  n      = toProp * palmN;
    const auto  pad    = glm::min((prop.hi - prop.lo) * 0.5f, glm::vec3{1.8f * cm});
    const auto  cp     = frame.channelPoint;
    const auto  at     = glm::clamp(toProp * (cp - taken.pos), prop.lo + pad, prop.hi - pad);
    // Find the palm-facing surface closest to the chosen point. Prefer a nearby face to a
    // remote protrusion (the wide head of a torch above a hand wrapped around its shaft).
    glm::vec3   best  = at;
    float       score = 1e30f;
    const auto& v     = prop.vertices; // (a jointed limb: all of it, a part over the held one is what the hand meets)
    if (v.empty())
    {
        float distance = 1e30f;
        for (int i = 0; i < 3; ++i)
            if (za::fabs(n[i]) > 1e-5f)
                distance = za::min(distance, (at[i] - (n[i] > 0.f ? prop.lo[i] : prop.hi[i])) / n[i]);
        best = at - n * distance;
    }
    // On a shaft, include the full width of the palm: an adjacent flared
    // head can cut across several fingers of a tilted hand.
    float width = 2.f * cm;
    if (za::lround(props::value(prop.slot, props::Key::GripMode)) == static_cast<int>(Mode::Handle))
    {
        const auto axis = longAxis(prop);
        width += 4.f * cm * geom::smoothstep(0.4f, 0.7f, za::fabs(n[axis]));
    }
    const auto probe = at - n * za::max(width, 4.f * cm);
    for (za::SizeT i = 0; i + 2 < v.size(); i += 3)
    {
        const auto  q     = geom::closestOnTriangle(probe, v[i], v[i + 1], v[i + 2]);
        const float depth = glm::dot(q - at, n);
        const auto  side  = q - at - n * depth;
        const float cost  = depth + glm::dot(side, side) / width;
        if (cost < score)
        {
            best  = q;
            score = cost;
        }
    }
    const auto over = cp + palmN * glm::dot(frame.palm - cp, palmN);
    return glm::mix(over, frame.palm, 0.18f) + palmN * (0.25f * cm) - taken.rot * best;
}

} // namespace qvr::grip
