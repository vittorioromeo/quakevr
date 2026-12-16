#include <glm/vec2.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "gl_model.h"
#include "vr_anchor_mesh.hpp"
#include "vr_grip_mode.hpp"
#include "vr_model_space.hpp"
#include "tunables/vr_tunables_misc_d.hpp"
#include "vr_mem.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_weapons.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include "vr_legsweep_profile.hpp"
namespace qvr::legsweep
{
namespace
{
struct MeasureScratch
{
    za::Vector<glm::vec3> projected;
    auto                  members()
    {
        return mem::list(projected);
    }
};
mem::Scratch<MeasureScratch> measureScratch{"leg sweep"};
// The sharp part of a weapon (the QC melee layout's edge: vr_melee.qc VR_Melee_PartAt; the hot blades' too,
// vr_hotblade.cpp bladeShare): from this share of the grip-to-tip way; -1 for none (a gun, the crowbar's bar, Mjolnir).
// A pole weapon (the spear, Dwell's Crystal Lance; spearblunt, docs/vr-port/POLEWEAPONS.md "The shaft"): its head from
// where the QC has it (vr_poleweapon.qc VR_PoleHeadFrom: its slot's Blade Start, else vr_dw_lance_head): its shaft
// sweeps as a staff's, its head cuts.
[[nodiscard]] float edgeShare(const qmodel_t* model, int slot)
{
    using modelmeta::Id;
    if (twohand::poleWeapon(slot))
    {
        const float from = weapons::value(slot, weapons::Key::BladeFrom);
        return from > 0.f ? from : vr_dw_lance_head.value;
    }
    if (modelmeta::is(model, Id::VAxe) || modelmeta::is(model, Id::Mg3SuperAxe) ||
        modelmeta::is(model, Id::AdVrAxe)) // (AD support)
    {
        return 0.6f; // the head
    }
    if (modelmeta::is(model, Id::VKsword) || modelmeta::is(model, Id::VHksword))
    {
        return 0.2f; // the blade past the guard
    }
    if (modelmeta::is(model, Id::VDagger))
    {
        return 0.43f; // the dagger's blade past its guard
    }
    if (modelmeta::is(model, Id::VChainsaw))
    {
        return 0.45f; // the bar past the engine block
    }
    return -1.f;
}
} // namespace
void modelProfile(qmodel_t* model, Measure& out)
{
    const int slot = weapons::slotForModel(model);
    if (model->type != mod_alias || slot < 0 || slot == weapons::fistSlot())
    {
        return;
    }
    const auto* hdr = anchor::quakeHeader(model);
    if (!hdr)
        return;

    // Model dimensions are cached by model name. Use the same rest pose as the shared muzzle,
    // independent of the client's animation clock when this model was first encountered.
    const glm::vec3 zero{0.f};
    const glm::vec3 tip   = modelspace::muzzle(model, slot, zero, zero);
    const float     reach = glm::length(tip);
    if (reach < 1.f)
        return;
    glm::mat4 toWorld;
    modelspace::baseMatrix(model, zero, zero, false, nullptr, &toWorld[0][0]);
    const glm::vec3 axis  = tip / reach;
    const glm::vec3 side0 = za::fabs(axis.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 u     = glm::normalize(side0 - axis * glm::dot(side0, axis));
    const glm::vec3 w     = glm::cross(axis, u);
    glm::vec3       lo{1e9f}, hi{-1e9f};
    auto&           projected = measureScratch.projected;
    anchor::restVertices(hdr, hdr->frames[0].firstpose, projected);
    for (auto& v : projected)
    {
        const glm::vec3 p{toWorld * glm::vec4{v, 1.f}};
        const glm::vec3 q{glm::dot(p, axis), glm::dot(p, u), glm::dot(p, w)};
        v  = q;
        lo = glm::min(lo, q);
        hi = glm::max(hi, q);
    }
    out.length = hi.x - lo.x;
    if (out.length <= 1e-3f)
        return;
    out.cross  = za::max(hi.y - lo.y, hi.z - lo.z);
    out.reach  = reach;
    out.behind = -lo.x;
    out.along0 = lo.x;
    out.along1 = hi.x;
    {
        constexpr int bins = 8;
        glm::vec2     blo[bins], bhi[bins];
        for (int k = 0; k < bins; k++)
        {
            blo[k] = glm::vec2{1e9f};
            bhi[k] = glm::vec2{-1e9f};
        }
        for (const auto& p : projected)
        {
            const int       k = za::clamp(static_cast<int>((p.x - lo.x) / out.length * bins), 0, bins - 1);
            const glm::vec2 q{p.y, p.z};
            blo[k] = glm::min(blo[k], q);
            bhi[k] = glm::max(bhi[k], q);
        }
        // Its typical cross-section: the median of its slices' (those with vertices in them; sorted).
        float sorted[bins];
        int   n = 0;
        for (int k = 0; k < bins; k++)
        {
            out.profile[k] = bhi[k].x >= blo[k].x ? za::max(bhi[k].x - blo[k].x, bhi[k].y - blo[k].y) : 0.f;
            if (out.profile[k] > 0.f)
            {
                int j = n++;
                for (; j > 0 && sorted[j - 1] > out.profile[k]; j--)
                {
                    sorted[j] = sorted[j - 1];
                }
                sorted[j] = out.profile[k];
            }
        }
        out.thickest = out.cross;
        if (n > 0)
        {
            out.cross = n % 2 ? sorted[n / 2] : 0.5f * (sorted[n / 2 - 1] + sorted[n / 2]);
        }
    }
    const float edge = edgeShare(model, slot);
    out.edge = edge < 0.f || out.length < 1e-3f ? -1.f : za::clamp((edge * reach - lo.x) / out.length, 0.f, 1.f);
    out.ok   = out.length > 1e-3f && out.cross > 1e-3f;
    return;
}
} // namespace qvr::legsweep
