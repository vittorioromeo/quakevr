#include "vr_model_space.hpp"
#include "q_types.h"
#include "q_defs.h"
#include "mathlib.h"
#include "protocol.h"
#include "gl_model.h"
#include "vr_anchor.hpp"
#include "vr_anchor_mesh.hpp"
#include "vr_props.hpp"
#include "vr_weapons.hpp"

namespace qvr::modelspace
{
// Model settings apply after mirroring and before the alias header's scale and origin.
void applySlot(const qmodel_s* model, const glm::vec3* extra, const glm::vec3* scale, const glm::vec3* pivot, float m[16])
{
    const weapons::ModelTransform t = weapons::modelTransform(model);
    if (extra)
    {
        // Tuned at the default scale, like the models they attach to.
        const float s = t.active ? weapons::offsetScale() : 1.f;
        ApplyTranslation(m, extra->x * s, extra->y * s, extra->z * s);
    }

    if (scale && *scale != glm::vec3{0.f})
    {
        // The network scale is an offset from 1, applied about model_scale_origin.
        const glm::vec3& o = *pivot;
        ApplyTranslation(m, -o.x, -o.y, -o.z);
        ApplyScale(m, scale->x + 1.f, scale->y + 1.f, scale->z + 1.f);
        ApplyTranslation(m, o.x, o.y, o.z);
    }

    if (t.active)
    {
        ApplyScale(m, t.k, t.k, t.k);
        ApplyTranslation(m, t.offset.x, t.offset.y, t.offset.z);
    }
}

// World entities use the same authored transform without view, collection or network animation.
const aliashdr_t* baseMatrix(qmodel_s*        model,
                             const glm::vec3& origin,
                             const glm::vec3& angles,
                             bool             mirrored,
                             const glm::vec3* extra,
                             float            m[16])
{
    R_EntityMatrix(m, &origin.x, &angles.x, ENTSCALE_DEFAULT);
    if (const float size = props::drawnSize(model); size != 1.f)
        ApplyScale(m, size, size, size);
    if (mirrored)
        ApplyScale(m, 1.f, -1.f, 1.f);
    applySlot(model, extra, nullptr, nullptr, m);
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(model));
    ApplyTranslation(m, hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]);
    ApplyScale(m, hdr->scale[0], hdr->scale[1], hdr->scale[2]);
    if (const auto t = weapons::modelTransform(model); t.active)
        ApplyScale(m, t.scale.x, t.scale.y, t.scale.z);
    return hdr;
}

glm::vec3 muzzle(qmodel_s* model, int slot, const glm::vec3& origin, const glm::vec3& angles, bool mirrored)
{
    using weapons::Key;
    const auto extra = weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ);
    return restAnchor(model, weapons::anchor(slot, Key::MuzzleAnchor), origin, angles, mirrored, extra);
}

glm::vec3 restAnchor(qmodel_t*        model,
                     const char*      text,
                     const glm::vec3& origin,
                     const glm::vec3& angles,
                     bool             mirrored,
                     const glm::vec3& extra)
{
    float       m[16];
    const auto* hdr = baseMatrix(model, origin, angles, mirrored, &extra, m);
    glm::vec3   v{0.f};
    if (hdr->poseverttype == aliashdr_t::PV_QUAKE1 && hdr->vertexes && hdr->numverts > 0)
    {
        const int rest = hdr->frames[0].firstpose;
        v              = anchor::sample(model, hdr, text, {rest, rest, 1.f}, rest, 0.f);
    }
    return {m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12],
            m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13],
            m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]};
}
} // namespace qvr::modelspace
namespace qvr::view
{
ModelSpace::ModelSpace(qmodel_s* model, const glm::vec3& origin, const glm::vec3& angles) : origin_{origin}
{
    alias_ = model && model->type == mod_alias;
    if (!alias_)
        return;
    const auto* hdr = modelspace::baseMatrix(model, origin, angles, false, nullptr, m_);
    scaleOrigin_    = {hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]};
    scale_          = {hdr->scale[0], hdr->scale[1], hdr->scale[2]};
}

glm::vec3 ModelSpace::point(const glm::vec3& p) const
{
    if (!alias_)
    {
        return origin_;
    }
    const float*    m = m_;
    const glm::vec3 v{(p.x - scaleOrigin_.x) / scale_.x,
                      (p.y - scaleOrigin_.y) / scale_.y,
                      (p.z - scaleOrigin_.z) / scale_.z};
    return {m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12],
            m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13],
            m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]};
}

glm::vec3 lyingModelPoint(qmodel_t* model, const glm::vec3& origin, const glm::vec3& angles, const glm::vec3& p)
{
    return ModelSpace{model, origin, angles}.point(p);
}
} // namespace qvr::view
