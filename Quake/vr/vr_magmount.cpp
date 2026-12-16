#include "vr_pouch_capacity.hpp"
#include "tunables/vr_tunables_misc_n.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "zone.h"
#include "gl_model.h"
#include "vr_magmount.hpp"
#include "vr_weaponvalues.hpp"
#include "Zancle/Base/Strcmp.hpp"

namespace qvr
{
#define QVR_WELL_OFFSETS(k)       \
    {&vr_reload_well_##k##_x,     \
     &vr_reload_well_##k##_y,     \
     &vr_reload_well_##k##_z,     \
     &vr_reload_well_##k##_pitch, \
     &vr_reload_well_##k##_yaw,   \
     &vr_reload_well_##k##_roll}
constexpr MagMount magMounts[] = {
    // clang-format off
    {modelmeta::Id::VNail, "progs/vr_mag_on_v_nail.mdl", "8.8071 1.7302 -0.3806", "progs/vr_magwell_on_v_nail.mdl", {6.9f, 0.f, -1.45f},
        {7.36f, 0.f, -4.72f}, QVR_WELL_OFFSETS(nail), 0},
    {modelmeta::Id::VLava, "progs/vr_mag_on_v_lava.mdl", "8.8071 1.7302 -0.3806", "progs/vr_magwell_on_v_lava.mdl", {6.9f, 0.f, -1.45f},
        {7.36f, 0.f, -4.72f}, QVR_WELL_OFFSETS(nail), 0},
    {modelmeta::Id::VNail2, "progs/vr_mag_on_v_nail2.mdl", "4.7417 4.8402 0.2747", "progs/vr_magwell_on_v_nail2.mdl", {7.2f, 5.17f, 1.76f},
        {7.2f, 9.56f, 3.45f}, QVR_WELL_OFFSETS(snail), 1},
    {modelmeta::Id::VLava2, "progs/vr_mag_on_v_lava2.mdl", "4.7417 4.8402 0.2747", "progs/vr_magwell_on_v_lava2.mdl", {7.2f, 5.17f, 1.76f},
        {7.2f, 9.56f, 3.45f}, QVR_WELL_OFFSETS(snail), 1},
    {modelmeta::Id::VLight, "progs/vr_mag_on_v_light.mdl", "7.0097 0.5622 3.9392", "progs/vr_magwell_on_v_light.mdl", {11.6f, 0.f, 3.f},
        {11.6f, 0.f, -0.6f}, QVR_WELL_OFFSETS(light), 2},
    {modelmeta::Id::VPlasma, "progs/vr_mag_on_v_light_plasma.mdl", "7.0097 0.5622 3.9392", "progs/vr_magwell_on_v_light_plasma.mdl", {11.6f, 0.f, 3.f},
        {11.6f, 0.f, -0.6f}, QVR_WELL_OFFSETS(light), 2},
    // clang-format on
    // AD support: AD's Plasma Gun (vr_adweapons.cpp): the lightning gun's cell and well turned out of its inner side (+y),
    // into the receiver made there; it pops out sideways (QC VR_Reload_MagOutWay: the way the well faces). Seated 0.6 further
    // out than the lightning gun's would be (his VR notes 2026-10-18: it shows a little more; vr_adweapons.cpp plasmaSeat).
    {modelmeta::Id::AdVrPlasma,
     "progs/vr_mag_on_v_plasma.mdl#vr",
     "11.6 1.5 4.5",
     "progs/vr_magwell_on_v_plasma.mdl#vr",
     {11.6f, 2.1f, 4.5f},
     {11.6f, 5.7f, 4.5f},
     QVR_WELL_OFFSETS(adplasma),
     2},
    // The nail pistol's, up its grip (make_nailpistol_mags.py: its top 0.468 0 2.201 in the Body's frame, out along the
    // grip's lean, 12 degrees back): no receiver drawn (the grip is its well: `well` none).
    {modelmeta::Id::VNailPistol,
     "progs/vr_mag_on_v_nailpistol.mdl",
     "0.4678 0 2.2008",
     nullptr,
     {0.4678f, 0.f, 2.2008f},
     {-0.0669f, 0.f, -0.5072f},
     QVR_WELL_OFFSETS(npistol),
     3},
    // (Its lava nails' look, nplava: the same gun in its lava skin, its seated magazine the lava one.)
    {modelmeta::Id::VNailPistolLava,
     "progs/vr_mag_on_v_nailpistol_lava.mdl",
     "0.4678 0 2.2008",
     nullptr,
     {0.4678f, 0.f, 2.2008f},
     {-0.0669f, 0.f, -0.5072f},
     QVR_WELL_OFFSETS(npistol),
     3},
};
#undef QVR_WELL_OFFSETS

[[nodiscard]] const MagMount* magMountFor(const qmodel_t* gun)
{
    if (!gun || gun->type != mod_alias)
    {
        return nullptr;
    }
    const auto& info = modelmeta::get(gun);
    for (const MagMount& m : magMounts)
    {
        if (info.is(m.gun))
        {
            return &m;
        }
    }
    return nullptr;
}

qmodel_t* loadedModel(ViewModelEntry& e, const char* name, int generation)
{
    if (e.name == name)
    {
        qmodel_t* m = e.model;
        if (!m && e.generation == generation)
        {
            return nullptr;
        }
        if (m && !m->needload && (m->type != mod_alias || Cache_Check(&m->cache)) && !ZA_STRCMP(m->name, name))
        {
            return m;
        }
    }
    qmodel_t* m = Mod_ForName(name, false);
    e           = {name, m, generation};
    return m;
}
} // namespace qvr

namespace qvr::pouchitems
{
// A full magazine's rounds, for kinds 2..4 (QC VR_Reload_PouchMagCount: the weapon's clip size,
// WeaponIdToBaseClipSize). The client has no weapons table: the nailgun's, the super nailgun's and the lightning gun's
// clips (QC VR_WEAPONS[].clip) as constants; vr_systems_test 58 checks them against the server's (roundsPerMag).
constexpr int nailgunClip = 24, superNailgunClip = 36, lightningClip = 36;
int           roundsPerMag(int kind)
{
    // (sysauditB2: the nail pistol's from its magazine size, as QC's VR_NailPistol_MagSize)
    if (kind & 16)
    {
        return za::max(1, static_cast<int>(vr_nailpistol_mag.value + 0.5f));
    }
    return (kind & 7) == 2 ? nailgunClip : (kind & 7) == 3 ? superNailgunClip : lightningClip;
}
} // namespace qvr::pouchitems
