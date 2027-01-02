#include "q_types.h"
#include "q_defs.h"
#include "gl_model.h"
#include "console.h"
#include "vr_leg_skin.hpp"
#include "vr_ragdoll.hpp"
#include "vr_limb_math.hpp"
#include "vr_arm_models.hpp"
#include "vr_arm_bindings.hpp"
#include "vr_asset_cache.hpp"
#include "vr_mdldequant.hpp"
#include "vr_geom.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
namespace qvr::legskin
{
namespace
{
struct LegModels
{
    za::Vector<Model> models;
};
mem::AssetCache<LegModels> legModels{"leg skins", mem::ModelReload};
} // namespace
za::Span<const Model> models()
{
    return {legModels.models.data(), legModels.models.size()};
}
using hitreact_detail::boneNamed;

using limbmath::kneeWay;
using limbmath::norm;
// One leg's vertex weights (its row's x, y) at rest place `r`.
void weigh(const LegRest& L, int side, const glm::vec3& r, glm::vec4& row)
{
    const glm::vec3 dT    = norm(L.K - L.H, glm::vec3{0.f, 0.f, -1.f});
    const glm::vec3 dS    = norm(L.A - L.K, glm::vec3{0.f, 0.f, -1.f});
    const glm::vec3 nk    = norm(dT + dS, dS);
    const float     bandK = 0.16f * L.L2 + 0.5f;
    const float     fK    = geom::smoothstep(-bandK, bandK, glm::dot(r - L.K, nk), 1e-4f);
    const float     bandA = 0.25f * (L.A.z - L.sole) + 0.3f;
    const float     fF    = geom::smoothstep(-bandA, bandA, L.A.z - r.z, 1e-4f);
    float           bone = 0.f, f = 0.f, hip = 0.f;
    if (fF > 0.0005f)
    {
        bone = fF >= 0.9995f ? 2.f : 1.f;
        f    = bone > 1.5f ? 0.f : fF;
    }
    else if (fK > 0.0005f)
    {
        bone = fK >= 0.9995f ? 1.f : 0.f;
        f    = bone > 0.5f ? 0.f : fK;
    }
    else
    {
        hip = 1.f - geom::smoothstep(-0.1f * L.L1, 0.35f * L.L1, glm::dot(r - L.H, dT), 1e-4f);
    }
    row.x = 9.f + static_cast<float>(side) * 4.f + bone + za::min(f, 0.999f);
    row.y = hip;
}

// `model`'s legs, found once a model (null: none).
const Model* modelOf(const qmodel_t* model, const aliashdr_t* hdr, const ragdoll::Rig& rig)
{
    for (Model& m : legModels.models)
    {
        if (m.model == model)
        {
            return m.ok ? &m : nullptr;
        }
    }
    if (!hdr || hdr->numverts != rig.numVerts || rig.numPoses < 1)
    {
        return nullptr;
    }
    legModels.models.pushBack(Model{});
    Model& m = legModels.models.back();
    m.model  = model;
    mdldequant::prepare(model); // (its rest places as drawn: dequantised, whether or not it was uploaded yet)
    m.pelvis                  = boneNamed(rig, "pelvis");
    const char*     thighs[2] = {"thigh_r", "thigh_l"};
    const char*     shins[2]  = {"shin_r", "shin_l"};
    const za::SizeT nv        = static_cast<za::SizeT>(hdr->numverts);
    m.rest.resize(nv);
    for (za::SizeT v = 0; v < nv; v++)
    {
        m.rest[v] = mdldequant::modelVertex(hdr, 0, 0, 0.f, static_cast<int>(v));
    }
    bool  ok   = m.pelvis >= 0 && rig.bones[m.pelvis].parent < 0;
    float hips = 0.f;
    for (int s = 0; s < 2 && ok; s++)
    {
        LegRest& L = m.side[s];
        L.thigh    = boneNamed(rig, thighs[s]);
        L.shin     = boneNamed(rig, shins[s]);
        ok = L.thigh >= 0 && L.shin >= 0 && rig.bones[L.thigh].parent == m.pelvis && rig.bones[L.shin].parent == L.thigh;
        if (!ok)
        {
            break;
        }
        L.H = rig.bones[L.thigh].pivot;
        L.K = rig.bones[L.shin].pivot;
        // (the authored rig's foot a bone of its own, on the shin: its boot the shin's here, as the derived rigs' boots are)
        const int  foot       = rig.authored ? boneNamed(rig, s == 0 ? "foot_r" : "foot_l") : -1;
        const auto onLowerLeg = [&](za::SizeT v)
        { return rig.vertBone[v] == L.shin || (foot >= 0 && rig.vertBone[v] == foot); };
        // (the ankle and the toe: the shin's vertices low down, its foot)
        float zmin = 1e9f;
        for (za::SizeT v = 0; v < nv; v++)
        {
            if (onLowerLeg(v))
            {
                zmin = za::min(zmin, m.rest[v].z);
            }
        }
        const float len = L.K.z - zmin;
        if (zmin > 1e8f || len < 2.f)
        {
            ok = false;
            break;
        }
        // (its boot: the shin's vertices low down, heel to toe along the body's forward; the ankle over its back third)
        L.sole     = zmin;
        L.fwd      = glm::vec3{1.f, 0.f, 0.f};
        float heel = 1e9f, toe = -1e9f, ys = 0.f;
        int   nf = 0;
        for (za::SizeT v = 0; v < nv; v++)
        {
            const glm::vec3& r = m.rest[v];
            if (onLowerLeg(v) && r.z < zmin + 0.35f * len)
            {
                heel = za::min(heel, r.x);
                toe  = za::max(toe, r.x);
                ys += r.y;
                nf++;
            }
        }
        if (nf == 0)
        {
            ok = false;
            break;
        }
        const float y     = ys / static_cast<float>(nf);
        L.A               = glm::vec3{heel + 0.3f * (toe - heel), y, zmin + 0.28f * len};
        L.T               = glm::vec3{toe, y, zmin};
        L.L1              = glm::length(L.K - L.H);
        L.L2              = glm::length(L.A - L.K);
        const glm::vec3 u = norm(L.A - L.H, glm::vec3{0.f, 0.f, -1.f});
        L.hinge           = norm(glm::cross(u, kneeWay(u, L.K - L.H)), glm::vec3{0.f, -1.f, 0.f});
        hips += (L.H.z - L.sole) * 0.5f;
        ok = L.L1 > 1.f && L.L2 > 1.f;
    }
    m.hipH = hips;
    m.P0   = m.pelvis >= 0 ? rig.bones[m.pelvis].pivot : glm::vec3{0.f};
    for (int b = 0; b < rig.numBones && m.pelvis >= 0; b++)
    {
        const bool leg = b == m.side[0].thigh || b == m.side[1].thigh;
        if (rig.bones[b].parent == m.pelvis && !leg && rig.bones[b].joint != ragdoll::Joint::Loose &&
            (m.waist < 0 || rig.bones[b].end.z > rig.bones[m.waist].end.z))
        {
            m.waist = b;
        }
    }
    m.row.resize(nv);
    const int  feet[2] = {rig.authored ? boneNamed(rig, "foot_r") : -1, rig.authored ? boneNamed(rig, "foot_l") : -1};
    const auto lowerOf = [&](int s, za::SizeT v)
    { return rig.vertBone[v] == m.side[s].shin || (feet[s] >= 0 && rig.vertBone[v] == feet[s]); };
    for (za::SizeT v = 0; v < nv && ok; v++)
    {
        glm::vec4 row{0.f};
        for (int s = 0; s < 2; s++)
        {
            const LegRest& L = m.side[s];
            if (rig.vertBone[v] == L.thigh || lowerOf(s, v))
            {
                weigh(L, s, m.rest[v], row);
                row.z = agarms::packedNormal(hdr, static_cast<int>(v));
                m.verts.pushBack(static_cast<int>(v));
            }
        }
        m.row[v] = row;
    }
    m.ok = ok && m.hipH > 4.f;
    if (!m.ok)
    {
        Con_DPrintf("aglegs: %s: no legs found (hips %.1f over the soles)\n", model->name, m.hipH);
    }
    return m.ok ? &m : nullptr;
}

[[nodiscard]] const Model* modelFor(const qmodel_t* model)
{
    for (const Model& m : legModels.models)
    {
        if (m.model == model && m.ok)
        {
            return &m;
        }
    }
    return nullptr;
}

} // namespace qvr::legskin
namespace qvr::aglegs
{
using namespace legskin;
bool hasSkin(const qmodel_t* model)
{
    return modelFor(model) != nullptr;
}

za::Span<const glm::vec4> restRows(const qmodel_t* model, const aliashdr_t* hdr, const ragdoll::Rig& rig)
{
    const Model* m = modelOf(model, hdr, rig);
    if (!m)
        return {};
    return {m->row.data(), m->row.size()};
}

} // namespace qvr::aglegs
