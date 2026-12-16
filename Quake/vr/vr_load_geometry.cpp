#include "q_types.h"
#include "q_defs.h"
#include "gl_model.h"
#include "modelgen.h"
#include "vr_load_geometry.hpp"
#include "vr_model_space.hpp"
#include "vr_weapon_geometry.hpp"
#include "vr_weaponvalues.hpp"
#include "vr_asset_cache.hpp"
#include "vr_model_articulation.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/geometric.hpp>

namespace view_detail
{
using namespace qvr;
namespace
{
constexpr LoadPort ports[] = {
    {modelmeta::Id::VShot,
     {13.6f, 0.f, 0.3f},
     {&vr_reload_port_shot_x, &vr_reload_port_shot_y, &vr_reload_port_shot_z},
     &vr_reload_port_shot_radius,
     false},
    // The super shotgun's breech face, between its chambers (make_ssg_open.py's barrels: ssgBreech), turned down with
    // the barrels as it is drawn open (setupWeapon): a held taped pair's middle there loads both.
    {modelmeta::Id::VShot2,
     {12.7f, 0.f, 7.f},
     {&vr_reload_port_sshot_x, &vr_reload_port_sshot_y, &vr_reload_port_sshot_z},
     &vr_reload_port_sshot_radius,
     false},
    // The magazine guns' wells: where the attached magazine's top sits when seated (make_mags.py's seats): a held
    // magazine's top (its reference point: magProps) brought there, within the two radii, seats it.
    {modelmeta::Id::VNail,
     {6.9f, 0.f, -1.45f},
     {&vr_reload_port_nail_x, &vr_reload_port_nail_y, &vr_reload_port_nail_z},
     &vr_reload_port_nail_radius,
     true},
    {modelmeta::Id::VLava,
     {6.9f, 0.f, -1.45f},
     {&vr_reload_port_nail_x, &vr_reload_port_nail_y, &vr_reload_port_nail_z},
     &vr_reload_port_nail_radius,
     true},
    // clang-format off
    {modelmeta::Id::VNail2, {7.2f, 5.17f, 1.76f},
        {&vr_reload_port_snail_x, &vr_reload_port_snail_y, &vr_reload_port_snail_z}, &vr_reload_port_snail_radius, true},
    {modelmeta::Id::VLava2, {7.2f, 5.17f, 1.76f},
        {&vr_reload_port_snail_x, &vr_reload_port_snail_y, &vr_reload_port_snail_z}, &vr_reload_port_snail_radius, true},
    {modelmeta::Id::VLight, {11.6f, 0.f, 3.f},
        {&vr_reload_port_light_x, &vr_reload_port_light_y, &vr_reload_port_light_z}, &vr_reload_port_light_radius, true},
    {modelmeta::Id::VPlasma, {11.6f, 0.f, 3.f},
        {&vr_reload_port_light_x, &vr_reload_port_light_y, &vr_reload_port_light_z}, &vr_reload_port_light_radius, true},
    // The nail pistol's: its grip's bottom, where its magazine's top goes in (make_nailpistol_mags.py: 5.25 down the grip
    // from the seated top), slapped up into the grip from there.
    // The heavy revolver's: its cylinder's back face's middle (on its axis; README: 3.764 0 5.608 home), on the crane swung
    // out (modelLoadPort): a held shell there goes into the empty chamber nearest it (QC vr_revolver.qc).
    {modelmeta::Id::VRevolver, {3.764f, 0.f, 5.608f},
        {&vr_reload_port_revolver_x, &vr_reload_port_revolver_y, &vr_reload_port_revolver_z}, &vr_reload_port_revolver_radius, false},
    {modelmeta::Id::VNailPistol, {-0.6237f, 0.f, -2.934f},
        {&vr_reload_port_npistol_x, &vr_reload_port_npistol_y, &vr_reload_port_npistol_z}, &vr_reload_port_npistol_radius, true},
    {modelmeta::Id::VNailPistolLava, {-0.6237f, 0.f, -2.934f}, // (its lava nails' look, nplava)
        {&vr_reload_port_npistol_x, &vr_reload_port_npistol_y, &vr_reload_port_npistol_z}, &vr_reload_port_npistol_radius, true},
    // clang-format on
    // AD support: AD's Plasma Gun: its cell's well on its inner side (vr_adweapons.cpp plasmaSeat; vr_magmount.cpp magMounts).
    {modelmeta::Id::AdVrPlasma,
     {11.6f, 2.1f, 4.5f},
     {&vr_reload_port_adplasma_x, &vr_reload_port_adplasma_y, &vr_reload_port_adplasma_z},
     &vr_reload_port_adplasma_radius,
     true},
    // AD support: the Widowmaker's shell port (his VR notes 2026-10-18), on its receiver's inner side by the rear handle
    // (vr_adweapons.cpp widowmakerParts: the opening's middle, on the side's face): a handful held there goes into its tube.
    {modelmeta::Id::AdVrWidowmaker,
     {6.5f, 3.6f, 5.6f},
     {&vr_reload_port_widow_x, &vr_reload_port_widow_y, &vr_reload_port_widow_z},
     &vr_reload_port_widow_radius,
     false,
     false,
     0.f,
     true},
    // Dwell support (dwellwpn3): the Rotary Shotgun as a gauntlet's shell port (vr_adweapons.cpp rotaryGauntletParts:
    // the opening's middle, on the block on its housing's inner side). The QC loads it as the Widowmaker (its tube, a
    // handful a touch, vr_reload_port_widow_radius), so the Widowmaker's Load Point offsets move it too.
    {modelmeta::Id::DwVrRotary,
     {5.f, 7.25f, 0.f},
     {&vr_reload_port_widow_x, &vr_reload_port_widow_y, &vr_reload_port_widow_z},
     &vr_reload_port_widow_radius,
     false,
     false,
     0.f,
     true},
    // The launchers' muzzles (front loaded; QC vr_reload.qc, "Front-loaded launchers"): the middle of the barrel's
    // mouth (measured on the models: the grenade launcher's hexagonal barrel ends at x 31.4, its middle 5.9 up; the
    // rocket launcher's tube at x 56.1, 4.55 up), the way in back along the barrel (-x), the opening facing forward.
    {modelmeta::Id::VRock,
     {31.4f, 0.f, 5.9f},
     {&vr_reload_port_gl_x, &vr_reload_port_gl_y, &vr_reload_port_gl_z},
     &vr_reload_port_gl_radius,
     false,
     true,
     9.f},
    {modelmeta::Id::VMulti,
     {31.45f, 0.f, 6.f},
     {&vr_reload_port_gl_x, &vr_reload_port_gl_y, &vr_reload_port_gl_z},
     &vr_reload_port_gl_radius,
     false,
     true,
     9.f},
    {modelmeta::Id::VProx,
     {31.4f, 0.f, 5.95f},
     {&vr_reload_port_prox_x, &vr_reload_port_prox_y, &vr_reload_port_prox_z},
     &vr_reload_port_prox_radius,
     false,
     true,
     8.f},
    {modelmeta::Id::VRock2,
     {56.1f, 0.f, 4.55f},
     {&vr_reload_port_rl_x, &vr_reload_port_rl_y, &vr_reload_port_rl_z},
     &vr_reload_port_rl_radius,
     false,
     true,
     16.f},
    {modelmeta::Id::VMulti2,
     {56.15f, 0.f, 4.55f},
     {&vr_reload_port_rl_x, &vr_reload_port_rl_y, &vr_reload_port_rl_z},
     &vr_reload_port_rl_radius,
     false,
     true,
     16.f},
};

struct Magazine
{
    ViewModelEntry entry{};
    MagShape       shape;
};
struct Magazines
{
    za::Array<Magazine, sizeof(magMounts) / sizeof(magMounts[0])> byMount{};
    auto                                                          members()
    {
        return mem::list(byMount);
    }
};
// A missing model is retried on the next map, just like the view's permanent-name lookup.
mem::AssetCache<Magazines> magazineAssets{"magazine shapes", mem::ModelReload | mem::MapChange};
} // namespace

za::Span<const LoadPort> loadPorts()
{
    return {ports, sizeof(ports) / sizeof(ports[0])};
}

glm::vec3 revolverCraneTurn(const glm::vec3& p, float swing)
{
    return rvPivot + rvTurnX(p - rvPivot, -swing);
}

// The box round a magazine's vertices in its well (vr_mag_on_<gun>.mdl), along the mount's length; false for a model
// without Quake vertices.
[[nodiscard]] bool magazineShape(const MagMount& mount, MagShape& out)
{
    auto& asset = magazineAssets.byMount[&mount - magMounts];
    // Map changes clear this cache, so negative lookups need no additional generation key.
    auto* model = loadedModel(asset.entry, mount.model, 0);
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    MagShape& cached = asset.shape;
    if (cached.model == model)
    {
        out = cached;
        return true;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(model));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || hdr->numverts <= 0)
    {
        return false;
    }
    MagShape shape;
    shape.model            = model;
    const glm::vec3 up     = glm::normalize(mount.seat - mount.centre);
    glm::vec3       across = glm::cross(up, glm::vec3{0.f, 1.f, 0.f});
    if (glm::length(across) < 0.3f)
    {
        across = glm::cross(up, glm::vec3{1.f, 0.f, 0.f});
    }
    across        = glm::normalize(across);
    shape.axis[0] = up;
    shape.axis[1] = across;
    shape.axis[2] = glm::cross(up, across);
    glm::vec3 lo{1e30f}, hi{-1e30f};
    // Only the stored first frame bounds matter. No animated poses or temporary vertex lists.
    const auto* verts = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes) +
                        hdr->frames[0].firstpose * hdr->numverts;
    for (int v = 0; v < hdr->numverts; ++v)
    {
        const auto&     b = verts[v].v;
        const glm::vec3 p{b[0] * hdr->scale[0] + hdr->scale_origin[0],
                          b[1] * hdr->scale[1] + hdr->scale_origin[1],
                          b[2] * hdr->scale[2] + hdr->scale_origin[2]};
        for (int i = 0; i < 3; i++)
        {
            const float t = glm::dot(p, shape.axis[i]);
            lo[i]         = za::min(lo[i], t);
            hi[i]         = za::max(hi[i], t);
        }
    }
    for (int i = 0; i < 3; i++)
    {
        shape.half[i] = (hi[i] - lo[i]) * 0.5f;
        shape.centre += shape.axis[i] * ((hi[i] + lo[i]) * 0.5f);
    }
    cached = shape;
    out    = shape;
    return true;
}
} // namespace view_detail
namespace qvr::view
{
using namespace ::view_detail;
bool modelLoadPort(const qmodel_t* model, float ssgOpen, glm::vec3& at, glm::vec3& axis, glm::vec3& face)
{
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    const auto& info = modelmeta::get(model);
    for (const LoadPort& port : loadPorts())
    {
        if (!info.is(port.model))
        {
            continue;
        }
        const bool ssg = port.model == modelmeta::Id::VShot2;
        const glm::vec3 point = port.point + glm::vec3{port.offset[0]->value, port.offset[1]->value, port.offset[2]->value};
        // The way a round lies going in: the tube's or the barrels' forward (+x), a well's seated magazine's feed end
        // (its middle to its seat: magazineShape's first axis, whether one is in or not). Its opening's outward way: a
        // well's and the breech's back along the axis, the shotgun's port down, a launcher's muzzle forward (a round
        // goes in butt first: its nose along the axis).
        glm::vec3 way{1.f, 0.f, 0.f};
        if (const MagMount* mount = port.magazine ? magMountFor(model) : nullptr)
        {
            way = glm::normalize(mount->seat - mount->centre);
        }
        const glm::vec3 out = port.side              ? glm::vec3{0.f, 1.f, 0.f}
                              : port.front           ? way
                              : port.magazine || ssg ? -way
                                                     : glm::vec3{0.f, 0.f, -1.f};
        if (port.model == modelmeta::Id::VRevolver)
        {
            // The heavy revolver's cylinder's back face, on the crane swung out `ssgOpen` degrees (about +x: its axis stays).
            at   = revolverCraneTurn(point, ssgOpen);
            axis = way;
            face = -way;
            return true;
        }
        at   = ssg ? ssgTurn(point, ssgOpen) : point;
        axis = ssg ? ssgTurn(way, ssgOpen, false) : way;
        face = ssg ? ssgTurn(out, ssgOpen, false) : out;
        return true;
    }
    return false;
}

bool lyingMagBox(qmodel_t* model, const glm::vec3& origin, const glm::vec3& angles, glm::vec3 (&box)[4])
{
    const MagMount* mount = model && model->type == mod_alias ? magMountFor(model) : nullptr;
    MagShape        shape;
    if (!mount || !magazineShape(*mount, shape))
    {
        return false;
    }
    const ModelSpace gun{model, origin, angles};
    box[0] = gun.point(shape.centre);
    for (int i = 0; i < 3; i++)
    {
        box[i + 1] = gun.point(shape.centre + shape.axis[i] * shape.half[i]) - box[0];
    }
    return true;
}

bool lyingLoadPort(qmodel_t*        model,
                   const glm::vec3& origin,
                   const glm::vec3& angles,
                   float            open,
                   glm::vec3&       at,
                   glm::vec3&       axis,
                   glm::vec3&       face)
{
    glm::vec3 p, a, f;
    if (!model || model->type != mod_alias || !modelLoadPort(model, open, p, a, f))
    {
        return false;
    }
    const ModelSpace gun{model, origin, angles};
    at                  = gun.point(p);
    const glm::vec3 way = gun.point(p + a) - at;
    const glm::vec3 out = gun.point(p + f) - at;
    axis                = glm::length(way) > 1e-4f ? glm::normalize(way) : glm::vec3{0.f};
    face                = glm::length(out) > 1e-4f ? glm::normalize(out) : glm::vec3{0.f};
    return true;
}

} // namespace qvr::view
