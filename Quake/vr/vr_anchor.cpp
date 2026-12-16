// View animation timing and interpolation.
#include "q_types.h"
#include "vr_anchor.hpp"
#include "vr_anchor_mesh.hpp"
#include "vr_engine_render.hpp"
#include "client.h"
#include "glquake.h"
namespace qvr::anchor
{
namespace
{

// Pose index for the entity's current frame (animated for frame groups).
[[nodiscard]] int currentPose(const entity_t& ent, const aliashdr_t* hdr)
{
    const maliasframedesc_t& frame = hdr->frames[ent.frame >= 0 && ent.frame < hdr->numframes ? ent.frame : 0];
    if (frame.numposes <= 1)
    {
        return frame.firstpose;
    }

    const float interval = frame.interval > 0.f ? frame.interval : 0.1f;
    return frame.firstpose + static_cast<int>(cl.time / interval) % frame.numposes;
}

} // namespace

// R_SetupAliasFrame blends from .previouspose to .currentpose over .lerptime, and a frame change only starts a new
// blend (from the pose shown so far) when the entity is drawn. Reads the entity without changing it.
DrawnPoses drawnPoses(const entity_t& e, const aliashdr_t* hdr)
{
    const int  pose    = currentPose(e, hdr);
    const bool lerping = r_lerpmodels.value && !(e.model->flags & MOD_NOLERP && r_lerpmodels.value != 2);
    if (!lerping || (e.lerpflags & (LERP_RESETANIM | LERP_RESETANIM2)))
    {
        return {pose, pose, 1.f};
    }

    if (pose != e.currentpose)
    {
        return {e.currentpose, e.currentpose, 1.f}; // a new blend starts from here
    }

    float blend = 1.f;
    if (e.lerpflags & LERP_FINISH && R_FrameLerpFinish(&e) > e.lerpstart)
    {
        blend = static_cast<float>((cl.time - e.lerpstart) / (R_FrameLerpFinish(&e) - e.lerpstart));
    }
    else if (e.lerptime > 0.f)
    {
        blend = static_cast<float>((cl.time - e.lerpstart) / e.lerptime);
    }
    blend = CLAMP(0.f, blend, 1.f);
    return {blend >= 1.f ? e.currentpose : e.previouspose, e.currentpose, blend};
}

int zeroPose(const aliashdr_t* hdr)
{
    const maliasframedesc_t& frame = hdr->frames[0];
    if (frame.numposes <= 1)
    {
        return frame.firstpose;
    }

    // The old engine animated zero-pose groups at a fixed 10 fps.
    return frame.firstpose + static_cast<int>(cl.time / 0.1) % frame.numposes;
}

glm::vec3 posedAnchor(const entity_t& ent, const char* anchor, float zeroBlend)
{
    const aliashdr_t* hdr = quakeHeader(ent.model);
    if (!hdr)
    {
        return glm::vec3{0.f};
    }
    const auto poses = drawnPoses(ent, hdr);
    return sample(ent.model, hdr, anchor, poses, zeroBlend > 0.f ? zeroPose(hdr) : 0, zeroBlend);
}

glm::vec3 posedVertex(const entity_t& ent, int vertex, float zeroBlend)
{
    const aliashdr_t* hdr = quakeHeader(ent.model);
    if (!hdr)
    {
        return glm::vec3{0.f};
    }
    return sampleVertex(hdr,
                        drawnPoses(ent, hdr),
                        CLAMP(0, vertex, hdr->numverts - 1),
                        zeroBlend > 0.f ? zeroPose(hdr) : 0,
                        zeroBlend);
}

bool posedVertices(const entity_t& ent, float zeroBlend, za::Vector<glm::vec3>& rest, za::Vector<glm::vec3>& now)
{
    rest.clear();
    now.clear();
    const aliashdr_t* hdr = quakeHeader(ent.model);
    if (!hdr)
    {
        return false;
    }
    sampleVertices(hdr, drawnPoses(ent, hdr), zeroPose(hdr), CLAMP(0.f, zeroBlend, 1.f), rest, now);
    return true;
}

} // namespace qvr::anchor
