#include "cvars/vr_cvars_prop.hpp"
#include "q_types.h"
#include "mathlib.h"
#include "vr_held.hpp"
#include "vr_hands.hpp"
#include "vr_held_transform.hpp"
#include "vr_ragdoll.hpp"
#include "vr_asset_cache.hpp"
#include "vr_mem.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include <glm/common.hpp>
#include <glm/geometric.hpp>
namespace qvr::held
{
namespace
{
void transformedModelBox(const qmodel_t* model, const DrawnTransform& xf, glm::vec3& lo, glm::vec3& hi)
{
    lo = glm::vec3{1e9f};
    hi = glm::vec3{-1e9f};
    for (int i = 0; i < 8; i++)
    {
        const glm::vec3 p = xf.modelPoint(glm::vec3{(i & 1) ? model->maxs[0] : model->mins[0],
                                                    (i & 2) ? model->maxs[1] : model->mins[1],
                                                    (i & 4) ? model->maxs[2] : model->mins[2]});
        lo                = glm::min(lo, p);
        hi                = glm::max(hi, p);
    }
}

// The common unscaled prop transform is shared by hundreds of instances. Keep the last
// exact transform per model, including the resolved settings and model/header bounds.
struct ModelBoxMemo
{
    DrawnTransform transform;
    glm::vec3      modelLo, modelHi, lo, hi;
    ModelBoxMemo(const DrawnTransform& xf, const glm::vec3& a, const glm::vec3& b) :
        transform{xf},
        modelLo{a},
        modelHi{b},
        lo{0.f},
        hi{0.f}
    {
    }
};
struct ModelBoxCache
{
    ankerl::unordered_dense::map<const qmodel_t*, ModelBoxMemo> models;
    auto                                                        members()
    {
        return mem::list(models);
    }
};
// seat-shared: a cache of the shared models
mem::AssetCache<ModelBoxCache> modelBoxes{"held model boxes", mem::MapChange | mem::ModelReload};

} // namespace
glm::mat3 axesFromAngles(const float* angles, bool brush)
{
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): angles is a vec3 (3 floats)
    vec3_t a{brush ? angles[0] : -angles[0], angles[1], angles[2]}, f, r, u;
    AngleVectors(a, f, r, u);
    return glm::mat3{geom::vec(f), -geom::vec(r), geom::vec(u)};
}

void anglesFromAxes(const glm::mat3& m, float* out, bool brush)
{
    const glm::vec3 a = hands::anglesFromVectors(glm::normalize(m[0]), glm::normalize(m[2]));
    out[0]            = brush ? a.x : -a.x;
    out[1]            = a.y;
    out[2]            = a.z;
}

void modelBox(const qmodel_t*  model,
              const glm::vec3& scale,
              const glm::vec3& scaleOrigin,
              const glm::vec3& offset,
              glm::vec3&       lo,
              glm::vec3&       hi)
{
    lo = glm::vec3{0.f};
    hi = glm::vec3{0.f};
    if (!model || (model->type != mod_alias && model->type != mod_brush))
    {
        return;
    }

    const DrawnTransform xf{model, scale, scaleOrigin, offset};
    const glm::vec3      modelLo{model->mins[0], model->mins[1], model->mins[2]};
    const glm::vec3      modelHi{model->maxs[0], model->maxs[1], model->maxs[2]};
    const auto [it, inserted] = modelBoxes.models.try_emplace(model, xf, modelLo, modelHi);
    ModelBoxMemo& memo        = it->second;
    if (!inserted && memo.modelLo == modelLo && memo.modelHi == modelHi && sameTransform(memo.transform, xf))
    {
        lo = memo.lo;
        hi = memo.hi;
        if (vr_prop_query_verify.value)
        {
            glm::vec3 expectedLo, expectedHi;
            transformedModelBox(model, xf, expectedLo, expectedHi);
            if (lo != expectedLo || hi != expectedHi)
            {
                Sys_Error("model box cache changed %s", model->name);
            }
        }
        return;
    }
    transformedModelBox(model, xf, lo, hi);
    memo.transform = xf;
    memo.modelLo   = modelLo;
    memo.modelHi   = modelHi;
    memo.lo        = lo;
    memo.hi        = hi;
}

glm::vec3 drawnPoint(const qmodel_t*  model,
                     const glm::vec3& scale,
                     const glm::vec3& scaleOrigin,
                     const glm::vec3& offset,
                     const glm::vec3& point)
{
    if (!model || (model->type != mod_alias && model->type != mod_brush))
    {
        return point;
    }
    return DrawnTransform{model, scale, scaleOrigin, offset}.modelPoint(point);
}

bool modelVertices(const qmodel_t* model, bool mirrored, za::Vector<glm::vec3>& out)
{
    out.clear();
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || hdr->numframes <= 0 || hdr->numverts <= 0)
    {
        return false;
    }
    const DrawnTransform xf{model, glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}};
    const int            pose = hdr->frames[0].firstpose;
    mdldequant::prepare(model); // the vertices as drawn (dequantised), not the stored bytes
    out.reserve(static_cast<za::SizeT>(hdr->numverts));
    for (int i = 0; i < hdr->numverts; i++)
    {
        glm::vec3 p = xf.stored(mdldequant::poseVertex(hdr, pose, i));
        if (mirrored)
        {
            p.y = -p.y;
        }
        out.pushBack(p);
    }
    return true;
}

namespace
{
// modelTriangles through the drawn transform `xf`.
bool posedTriangles(const qmodel_t* model, const DrawnTransform& xf, bool mirrored, za::Vector<glm::vec3>& out);
} // namespace

bool modelTriangles(const qmodel_t* model, bool mirrored, za::Vector<glm::vec3>& out)
{
    out.clear();
    return model && model->type == mod_alias &&
           posedTriangles(model, DrawnTransform{model, glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}}, mirrored, out);
}

bool limbPartBox(const qmodel_t*        model,
                 const glm::vec3&       scale,
                 const glm::vec3&       scaleOrigin,
                 const glm::vec3&       offset,
                 int                    part,
                 Outline& out)
{
    out.clear();
    const ragdoll::Rig* rig = model && model->type == mod_alias ? ragdoll::limbRigFor(const_cast<qmodel_t*>(model)) : nullptr;
    if (!rig || part < 0 || part >= rig->numBones || rig->bones[part].points.empty())
    {
        return false;
    }
    const DrawnTransform xf{model, scale, scaleOrigin, offset};
    glm::vec3            lo{1e9f}, hi{-1e9f};
    for (const glm::vec3& v : rig->bones[part].points)
    {
        const glm::vec3 p = xf.modelPoint(v);
        lo                = glm::min(lo, p);
        hi                = glm::max(hi, p);
    }
    for (int i = 0; i < 8; i++)
    {
        out.pushBack({(i & 1) ? hi.x : lo.x, (i & 2) ? hi.y : lo.y, (i & 4) ? hi.z : lo.z});
    }
    return true;
}

bool outerPoints(const qmodel_t*        model,
                 const glm::vec3&       scale,
                 const glm::vec3&       scaleOrigin,
                 const glm::vec3&       offset,
                 Outline& out)
{
    out.clear();
    struct Vertices
    {
        za::Vector<glm::vec3> all;
        auto members() { return mem::list(all); }
    };
    static mem::Scratch<Vertices> scratch{"held outline"}; // seat-shared: filled anew on a refit
    auto& all = scratch.all;
    if (!model || model->type != mod_alias ||
        !posedTriangles(model, DrawnTransform{model, scale, scaleOrigin, offset}, false, all))
    {
        return false;
    }
    for (int i = 0; i < 27; i++)
    {
        const glm::vec3 way{static_cast<float>(i % 3 - 1), static_cast<float>(i / 3 % 3 - 1), static_cast<float>(i / 9 - 1)};
        const glm::vec3* most = nullptr;
        for (const glm::vec3& v : all)
        {
            most = i != 13 && (!most || glm::dot(v, way) > glm::dot(*most, way)) ? &v : most;
        }
        bool known = !most; // (a corner is the outermost several ways)
        for (const glm::vec3& v : out)
        {
            known = known || v == *most;
        }
        if (!known)
        {
            out.pushBack(*most);
        }
    }
    return true;
}

namespace
{
bool posedTriangles(const qmodel_t* model, const DrawnTransform& xf, bool mirrored, za::Vector<glm::vec3>& out)
{
    out.clear();
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || !hdr->indexes || !hdr->meshdesc ||
        hdr->numframes <= 0 || hdr->numverts <= 0)
    {
        return false;
    }
    const auto* base    = reinterpret_cast<const byte*>(hdr);
    const int   pose    = hdr->frames[0].firstpose;
    const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    mdldequant::prepare(model); // the vertices as drawn (dequantised), not the stored bytes
    out.reserve(static_cast<za::SizeT>(hdr->numindexes));
    for (int i = 0; i < hdr->numindexes; i++)
    {
        glm::vec3 p = xf.stored(mdldequant::poseVertex(hdr, pose, mesh[indexes[i]].vertindex));
        if (mirrored)
        {
            p.y = -p.y;
        }
        out.pushBack(p);
    }
    out.resize(out.size() - out.size() % 3);
    return out.size() >= 3;
}
} // namespace


// A seated magazine's vertices (its first pose, in its model space: the gun's) through the gun's drawn transform `xf`.
bool magazinePoints(const DrawnTransform& xf, const qmodel_t* mag, bool mirrored, za::Vector<glm::vec3>& out)
{
    out.clear();
    if (!mag || mag->type != mod_alias)
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(mag)));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || hdr->numframes <= 0 || hdr->numverts <= 0)
    {
        return false;
    }
    const int       pose = hdr->frames[0].firstpose;
    const glm::vec3 so{hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]};
    const glm::vec3 hs{hdr->scale[0], hdr->scale[1], hdr->scale[2]};
    mdldequant::prepare(mag); // the vertices as drawn (dequantised), not the stored bytes
    out.reserve(static_cast<za::SizeT>(hdr->numverts));
    for (int i = 0; i < hdr->numverts; i++)
    {
        glm::vec3 p = xf.modelPoint(so + hs * mdldequant::poseVertex(hdr, pose, i));
        if (mirrored)
        {
            p.y = -p.y;
        }
        out.pushBack(p);
    }
    return true;
}


bool magazineVertices(const qmodel_t* gun, const qmodel_t* mag, bool mirrored, za::Vector<glm::vec3>& out)
{
    out.clear();
    if (!gun || gun->type != mod_alias)
    {
        return false;
    }
    return magazinePoints(DrawnTransform{gun, glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}}, mag, mirrored, out);
}

} // namespace qvr::held
