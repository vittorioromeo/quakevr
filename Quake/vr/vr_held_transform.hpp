#pragma once
#include "vr_weapons.hpp"
#include "vr_mdldequant.hpp"
#include "vr_props.hpp"
#include "vr_geom.hpp"
namespace qvr::held
{
// How vr_render.cpp draws a model's vertices, in its axes relative to the entity's origin: the
// networked scale about model_scale_origin, the weapon scaling, then the model's own, the post
// scale and the networked offset on raw vertices (brush models: the offset, then the scale).
struct DrawnTransform
{
    bool                    alias{false};
    weapons::ModelTransform t{};
    glm::vec3               so{0.f}, hs{1.f};
    glm::vec3               netScale{1.f}, scaleOrigin{0.f}, offset{0.f};
    float size{1.f}; // a prop's Size (Held Object Offsets), about its origin: vr_render.cpp's applyPre

    DrawnTransform(const qmodel_t* model, const glm::vec3& scale, const glm::vec3& origin, const glm::vec3& off) :
        alias{model->type == mod_alias},
        netScale{glm::vec3{1.f} + scale},
        scaleOrigin{origin},
        offset{off},
        size{props::drawnSize(model)}
    {
        if (alias)
        {
            const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
            t               = weapons::modelTransform(model);
            so              = geom::vec(hdr->scale_origin);
            hs              = geom::vec(hdr->scale);
        }
    }

    // A vertex as stored: an alias model's raw one (0..255 an axis), a brush model's in its space.
    [[nodiscard]] glm::vec3 stored(const glm::vec3& v) const
    {
        glm::vec3 p;
        if (!alias)
        {
            p = v + offset;
        }
        else if (t.active)
        {
            p = so + hs * ((v + offset) * t.scale);
            p = (t.offset + p) * t.k;
        }
        else
        {
            p = so + hs * (v + offset);
        }
        return size * (scaleOrigin + (p - scaleOrigin) * netScale);
    }

    // A point in the model's own space (its bounds).
    [[nodiscard]] glm::vec3 modelPoint(const glm::vec3& v) const
    {
        return stored(alias ? (v - so) / hs : v);
    }
};
// Use the same posed triangles for the server and a remote player's joining
// wrist. Neither side needs the other side's entity or transform state.
template <class Emit>
void visitDrawnTriangles(const qmodel_t* model, const DrawnTransform& xf, int frame, Emit emit)
{
    if (model->type == mod_brush)
    {
        for (int i = 0; i < model->nummodelsurfaces; i++)
        {
            const msurface_t& surf   = model->surfaces[model->firstmodelsurface + i];
            const auto        vertex = [&](int k)
            {
                const int        e = model->surfedges[surf.firstedge + k];
                const mvertex_t& v = model->vertexes[e >= 0 ? model->edges[e].v[0] : model->edges[-e].v[1]];
                return xf.stored(geom::vec(v.position));
            };
            for (int k = 2; k < surf.numedges; k++)
            {
                emit(vertex(0), vertex(k - 1), vertex(k));
            }
        }
        return;
    }

    if (model->type != mod_alias)
    {
        return;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || !hdr->indexes || !hdr->meshdesc ||
        hdr->numframes <= 0)
    {
        return;
    }
    const int   pose    = hdr->frames[frame >= 0 && frame < hdr->numframes ? frame : 0].firstpose;
    const auto* base    = reinterpret_cast<const byte*>(hdr);
    const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    mdldequant::prepare(model); // the vertices as drawn (dequantised), not the stored bytes
    const auto vertex = [&](int i) { return xf.stored(mdldequant::poseVertex(hdr, pose, mesh[indexes[i]].vertindex)); };
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        emit(vertex(i), vertex(i + 1), vertex(i + 2));
    }
}
[[nodiscard]] inline bool sameTransform(const DrawnTransform& a, const DrawnTransform& b)
{
    return a.alias == b.alias && a.so == b.so && a.hs == b.hs && a.netScale == b.netScale &&
           a.scaleOrigin == b.scaleOrigin && a.offset == b.offset && a.size == b.size && a.t.active == b.t.active &&
           a.t.k == b.t.k && a.t.scale == b.t.scale && a.t.offset == b.t.offset;
}


bool magazinePoints(const DrawnTransform& xf, const qmodel_t* mag, bool mirrored, za::Vector<glm::vec3>& out);
} // namespace qvr::held
