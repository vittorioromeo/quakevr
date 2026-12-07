// vr_render.cpp -- hooks into Ironwail's alias renderer (r_alias.c): per-entity mirroring,
// networked model scale/offset, per-model weapon scaling, zero blending and lighting.
//
// Ironwail builds an alias entity's model matrix as
//   R_EntityMatrix(origin, angles) * T(hdr->scale_origin) * S(hdr->scale)
// VR_AliasPreTransform runs between the two factors, VR_AliasPostTransform after them:
//   R * [mirror] * [network scale about scale_origin] * S(k) * T(offset)     (pre)
//     * T(hdr->scale_origin) * S(hdr->scale)                                   (Ironwail)
//     * S(model scale) * T(network model_offset)                               (post)

#include "q_types.h"
#include "vr_hand.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_geom.hpp"
#include "vr_render.hpp"
#include "vr_mpavatar.hpp"
#include "vr_caldemo.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "protocol.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_engine_render.hpp"
#include "vr_view.hpp"
#include "vr_agarmor.hpp"
#include "vr_anchor.hpp"
#include "vr_avatar.hpp"
#include "vr_client.hpp"
#include "vr_collectfx.hpp"
#include "cvars/vr_cvars_agarmor.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "vr_dlightmap.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "vr_flatplay.hpp"
#include "vr_held.hpp"
#include "vr_shells.hpp"
#include "vr_handrig.hpp"
#include "vr_props.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rig2.hpp"
#include "vr_rigstudio.hpp"
#include "vr_strings.hpp"
#include "vr_api_fs.h"
#include "vr_dirparryviz.hpp"
#include "vr_hitreact.hpp"
#include "vr_humlook.hpp"
#include "vr_playercolour.hpp"
#include "vr_flamewobble.hpp"
#include "vr_brainjiggle.hpp"
#include "vr_toolgun.hpp"
#include "vr_hotblade.hpp"
#include "vr_main.hpp"
#include "vr_walltorch.hpp"
#include "vr_weapons.hpp"

#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Algorithm/Unique.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_render.h"


using namespace qvr;

namespace
{

[[nodiscard]] const client::EntityVr* networkData(const entity_t* e)
{
    if (e < cl_entities || e >= cl_entities + cl_max_edicts)
    {
        if (const view::ViewEntity* ve = view::find(e); ve && ve->netEntity > 0)
        {
            return client::entityVr(ve->netEntity); // (a part of a world entity: a lying gun's magazine)
        }
        if (const client::EntityVr* ghost = toolgun::ghostVr(e))
        {
            return ghost; // (the toolgun's ghost of an item: as it will be once placed)
        }
        return collectfx::entityVr(e); // (a thing put away, drawn going in: the item's own)
    }

    return client::entityVr(static_cast<int>(e - cl_entities));
}

void applyPre(const entity_t* e, bool mirrored, const glm::vec3* extra, const client::EntityVr* net, float m[16])
{
    const weapons::ModelTransform t = weapons::modelTransform(e->model);

    // A thing put away, shrinking into a holster or pouch (vr_collectfx.cpp), about its origin: all of it.
    if (const float k = collectfx::shrink(e); k != 1.f)
    {
        ApplyScale(m, k, k, k);
    }

    // A prop's Size (Held Object Offsets), about its origin: everything below grows with it.
    if (const float size = props::drawnSize(e->model); size != 1.f)
    {
        ApplyScale(m, size, size, size);
    }

    // A swung torch's flame, flattened and stretched back (vr_walltorch.cpp), about its origin.
    if (glm::vec3 k; walltorch::stretch(e, k))
    {
        ApplyScale(m, k.x, k.y, k.z);
    }

    if (mirrored)
    {
        ApplyScale(m, 1.f, -1.f, 1.f);
    }

    // (the calibration figure's controllers too: vr_caldemo.cpp, a model unit a centimetre)
    if (const view::ViewEntity* ve = view::find(e) ? view::find(e) : caldemo::find(e); ve && ve->scale != glm::vec3{1.f})
    {
        ApplyScale(m, ve->scale.x, ve->scale.y, ve->scale.z);
    }

    if (extra)
    {
        // Tuned at the default scale, like the models they attach to.
        const float s = t.active ? weapons::offsetScale() : 1.f;
        ApplyTranslation(m, extra->x * s, extra->y * s, extra->z * s);
    }

    if (net && net->scale != glm::vec3{0.f})
    {
        // The network scale is an offset from 1, applied about model_scale_origin.
        const glm::vec3& o = net->scaleOrigin;
        ApplyTranslation(m, -o.x, -o.y, -o.z);
        ApplyScale(m, net->scale.x + 1.f, net->scale.y + 1.f, net->scale.z + 1.f);
        ApplyTranslation(m, o.x, o.y, o.z);
    }

    if (t.active)
    {
        ApplyScale(m, t.k, t.k, t.k);
        ApplyTranslation(m, t.offset.x, t.offset.y, t.offset.z);
    }
}

void applyPost(const entity_t* e, const client::EntityVr* net, float m[16])
{
    if (const float k = avatar::modelScale(e); k > 0.f)
    {
        ApplyScale(m, k, k, k);
    }

    if (const weapons::ModelTransform t = weapons::modelTransform(e->model); t.active)
    {
        ApplyScale(m, t.scale.x, t.scale.y, t.scale.z);
    }

    if (net && net->offset != glm::vec3{0.f})
    {
        ApplyTranslation(m, net->offset.x, net->offset.y, net->offset.z);
    }
}

} // namespace

namespace qvr::render
{

namespace
{

void entityMatrixAt(const entity_t&         e,
                    const float*            at,
                    const float*            turn,
                    bool                    mirrored,
                    int                     scale,
                    const glm::vec3&        extra,
                    const client::EntityVr* net,
                    float                   out[16])
{
    vec3_t origin, angles; // R_EntityMatrix takes them non-const
    VectorCopy(at, origin);
    VectorCopy(turn, angles);
    R_EntityMatrix(out, origin, angles, static_cast<unsigned char>(scale));
    applyPre(&e, mirrored, &extra, net, out);

    const aliashdr_t* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e.model));
    ApplyTranslation(out, hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]);
    ApplyScale(out, hdr->scale[0], hdr->scale[1], hdr->scale[2]);

    applyPost(&e, net, out);
}

void entityMatrixWith(const entity_t& e, bool mirrored, int scale, const glm::vec3& extra, const client::EntityVr* net, float out[16])
{
    entityMatrixAt(e, e.origin, e.angles, mirrored, scale, extra, net, out);
}

} // namespace

void drawnPlace(const entity_t& e, glm::vec3& origin, glm::vec3& angles)
{
    origin = geom::vec(e.origin);
    angles = geom::vec(e.angles);
    if (!r_lerpmove.value || !(e.lerpflags & LERP_MOVESTEP) || (e.lerpflags & LERP_RESETMOVE))
    {
        return;
    }
    const glm::vec3 current{e.currentorigin[0], e.currentorigin[1], e.currentorigin[2]};
    const glm::vec3 currentAngles{e.currentangles[0], e.currentangles[1], e.currentangles[2]};
    if (current != origin || currentAngles != angles)
    {
        vec3_t startOrigin, startAngles;
        R_MoveLerpStart(&e, startOrigin, startAngles); // a move starting this frame: at its start (where the last is drawn)
        origin = geom::vec(startOrigin);
        angles = geom::vec(startAngles);
        return;
    }
    const float     blend = R_MoveLerpBlend(&e);
    const glm::vec3 previous{e.previousorigin[0], e.previousorigin[1], e.previousorigin[2]};
    const glm::vec3 previousAngles{e.previousangles[0], e.previousangles[1], e.previousangles[2]};
    origin      = previous + (current - previous) * blend;
    glm::vec3 d = currentAngles - previousAngles;
    for (int i = 0; i < 3; i++)
    {
        d[i] = d[i] > 180.f ? d[i] - 360.f : d[i] < -180.f ? d[i] + 360.f : d[i];
    }
    angles = previousAngles + d * blend;
}

void drawnEntityMatrix(const entity_t& e, int scale, float out[16])
{
    glm::vec3 origin, angles;
    drawnPlace(e, origin, angles);
    const float at[3]   = {origin.x, origin.y, origin.z};
    const float turn[3] = {angles.x, angles.y, angles.z};
    entityMatrixAt(e, at, turn, false, scale, glm::vec3{0.f}, networkData(&e), out);
}

void anchorMatrix(const view::ViewEntity& ve, const glm::vec3& extra, float out[16])
{
    // (A copy of a world entity, or a part of one, with its networked transform: ve.netEntity.)
    entityMatrixWith(ve.ent,
                     ve.mirrored,
                     ENTSCALE_DEFAULT,
                     extra,
                     ve.netEntity > 0 ? client::entityVr(ve.netEntity) : networkData(&ve.ent),
                     out);
}

void entityMatrix(const entity_t& e, bool mirrored, int scale, const glm::vec3& extra, float out[16])
{
    entityMatrixWith(e, mirrored, scale, extra, networkData(&e), out);
}

} // namespace qvr::render

extern "C" int VR_AliasMirrored(const entity_t* e)
{
    const view::ViewEntity* ve   = view::find(e);
    const view::ViewEntity* copy = ve ? nullptr : mpavatar::find(e);     // (or another player's: vr_mpavatar.cpp)
    copy                         = ve || copy ? copy : caldemo::find(e); // (or the calibration figure's)
    return ve ? ve->mirrored : copy && copy->mirrored;
}

[[nodiscard]] static bool isLeather(const entity_t* e)
{
    // ("<model>#bridge", vr_agarmor's joints' leather: where the plates' rows cross (the enforcer's and the knight's elbows
    // straight) its columns run back and lap, their cells seen from behind; culled they were his holes, 2026-11-10)
    constexpr const char* suffix    = "#bridge";
    constexpr za::SizeT   suffixLen = 7;
    const za::SizeT       len       = e && e->model ? ZA_STRLEN(e->model->name) : 0;
    return len > suffixLen && !ZA_STRCMP(e->model->name + len - suffixLen, suffix);
}

extern "C" int VR_AliasTwoSided(const entity_t* e)
{
    // (vr_debug_armour 32, questspikes5: culled as the plates are, to measure what its back faces cost)
    return isLeather(e) && (static_cast<int>(vr_debug_armour.value) & 32) == 0 ? 1 : 0;
}

extern "C" int VR_AliasCullPosedOn(const entity_t* e, int depth)
{
    // (your body's light is kept as it is drawn in an eye, for the bare hands: drawn there whatever its box)
    const int mode = CLAMP(0, static_cast<int>(vr_alias_cull_posed.value), 2);
    return mode && (!e || depth || !view::keepsBareLight(e)) ? mode : 0;
}

extern "C" int VR_WorldLitSkip()
{
    return vr_gl_world_lit_skip.value != 0.f ? 1 : 0;
}

extern "C" int VR_WorldLitReuse()
{
    return CLAMP(0, static_cast<int>(vr_gl_world_lit_reuse.value), 2);
}

extern "C" int VR_AliasBatchPosed()
{
    return vr_alias_batch_posed.value != 0.f ? 1 : 0;
}

extern "C" int VR_DrawMerge()
{
    return static_cast<int>(vr_draw_merge.value) & 3;
}

extern "C" int VR_AliasDepthPrepass(const entity_t* e)
{
    // The world's models (no morphs there: VR_AliasMorph's are view entities') (r_alias.c keeps the eligible and the
    // rest in separate batches: R_Alias_CanAddToBatch). All of them: a limit to those near the eye split the batches
    // and cost more than it saved (GPU benchmark, BENCHMARKS.md).
    if (e && !VR_IsViewEntity(e))
    {
        return vr_alias_prepass_world.value != 0.f ? 1 : 0; // (the A/B switch: 0 shaded as drawn, a draw a batch less)
    }
    const int group = VR_ViewEntityGroup(e);
    if (group == VR_DRAW_BODY || group == VR_DRAW_MIRROR)
    {
        return vr_alias_prepass_body.value != 0.f ? 1 : 0;
    }
    // Your hands and what they hold (vr_alias_prepass_own): the glove's shell over the hand and the fingers over the
    // palm shaded the hands' pixels about twice, a gun's own parts about 1.4 times (vr_model_fragments). Not while a
    // morph shows a gun only in part (its shader discards the rest, which a depth-only pass would not).
    if (vr_alias_prepass_own.value == 0.f || (group != VR_DRAW_HANDS && group != VR_DRAW_HELD))
    {
        return 0;
    }
    const view::ViewEntity* ve = view::find(e);
    return ve && ve->morph == 0.f;
}


// questperf2: the opaque pass's alias batches numbered in each eye's scene (vr_debug_alias_first/_count/_probe_at).
int debugAliasBatch = 0; // seat-shared: a debug probe's count

extern "C" void VR_DebugAliasBatchesBegin(void)
{
    debugAliasBatch = 0;
}

// The opaque batch about to be drawn is drawn (vr_debug_alias_first, vr_debug_alias_count); *probe: the LRZ probe's
// pair goes after it (vr_debug_lrz_probe 8 at vr_debug_alias_probe_at). Numbers the batches.
extern "C" int VR_DebugAliasBatchDrawn(int* probe)
{
    const int n     = debugAliasBatch++;
    const int first = static_cast<int>(vr_debug_alias_first.value);
    const int count = static_cast<int>(vr_debug_alias_count.value);
    *probe = static_cast<int>(vr_debug_lrz_probe.value) == 8 && n == static_cast<int>(vr_debug_alias_probe_at.value);
    return n >= first && (count < 0 || n < first + count) ? 1 : 0;
}

extern "C" int VR_DebugAliasLrz(void)
{
    return static_cast<int>(vr_debug_alias_lrz.value);
}

// questspikes5: an armour batch's kind by its model's name: 1 an armed humanoid's plates ("<model>#armor"), 2 a joints'
// leather ("#bridge", a humanoid's or a beast's), 4 a beast's piece (progs/vrbarmor_*); 0 not armour.
[[nodiscard]] static int armourKind(const entity_t* e)
{
    if (!e || !e->model)
    {
        return 0;
    }
    const char* name = e->model->name;
    if (isLeather(e))
    {
        return 2;
    }
    if (ZA_STRSTR(name, "#armor"))
    {
        return 1;
    }
    return q_strncasecmp(COM_SkipPath(name), "vrbarmor_", 9) == 0 ? 4 : 0;
}

extern "C" int VR_DebugArmourBatch(const entity_t* e)
{
    const int mask = static_cast<int>(vr_debug_armour.value);
    if (mask == 0)
    {
        return 0;
    }
    const int kind = armourKind(e);
    if (kind & mask & 7)
    {
        return -1;
    }
    return ((kind ? mask & 8 : mask & 16) ? 4 : 0) | (kind && (mask & 64) ? 64 : 0) | (kind && (mask & 128) ? 128 : 0);
}

// questperf2: the models' instance data kept across frames (vr_alias_frame_cache: 1 on, 2 the check).
extern "C" int VR_AliasFrameCacheMode(void)
{
    const int v = static_cast<int>(vr_alias_frame_cache.value);
    return v == 1 || v == 2 ? v : 0;
}


// qlrz: GL_SAMPLE_SHADING on as Ironwail has it, unless vr_gl_sample_shading is 0.
extern "C" int VR_GLSampleShading(void)
{
    return vr_gl_sample_shading.value != 0.f ? 1 : 0;
}

// questperf: the world's depth pre-pass (r_world.c R_DrawBrushModels_Real) on unless vr_world_prepass is 0.
extern "C" int VR_WorldPrepass(void)
{
    return vr_world_prepass.value != 0.f ? 1 : 0;
}

// qfov3: the brush models drawn without the gather's compute (r_world.c R_BModelCallsOnePass), under OpenGL ES only.
extern "C" int VR_GLOnePass(void)
{
    return VR_GLESForm(VR_GLES_FORM_GLSL) ? za::clamp(static_cast<int>(vr_gl_one_pass.value), 0, 2) : 0;
}

// Debug > Profiling > Hide Models (vr_debug_hide_models, questperf): an alias model whose name holds any of the
// comma-separated parts is not drawn in the eyes' views (the shadow maps still draw it): a cost found by leaving
// things out on the headset, where the GPU timer scopes of one render pass mean nothing (a tiler).
extern "C" int VR_AliasDebugHidden(const entity_t* e)
{
    const char* list = vr_debug_hide_models.string;
    if (!list || !*list || !e || !e->model)
    {
        return 0;
    }
    const char* name = e->model->name;
    while (*list)
    {
        const char* end = list;
        while (*end && *end != ',')
        {
            end++;
        }
        const za::SizeT len = static_cast<za::SizeT>(end - list);
        for (const char* p = name; len && *p; p++)
        {
            if (q_strncasecmp(p, list, len) == 0)
            {
                return 1;
            }
        }
        list = *end ? end + 1 : end;
    }
    return 0;
}

// C4i: the models' program without discard (glprogs.alias_opaque, made under the ES profile only): every discard of
// the models' fragment shader is a morph's (a view entity's: VR_AliasMorph) or a see-through model's behind a gate, so
// an opaque draw of anything not morphing never needs one. r_alias.c keeps a morphing entity out of others' batches.
extern "C" int VR_AliasOpaqueForm(const entity_t* e)
{
    // (no opaque form outside the ES profile: 0 there, so the batches don't split on a morph for no program's sake,
    // R_Alias_CanAddToBatch, and Auto means what its text says)
    if (vr_gl_alias_opaque.value == 0.f || !e || !VR_GLLiteForms(VR_GL_PCFORM_MODELS))
    {
        return 0;
    }
    if (!VR_IsViewEntity(e))
    {
        return 1;
    }
    const view::ViewEntity* ve = view::find(e);
    return !ve || ve->morph == 0.f ? 1 : 0;
}

// C4k: the models' plain form (glprogs.alias_plain; QUEST_OPTIMISATIONS.md 6r): the per-model features an instance's
// data turns on, as the bits of vr_gl_alias_plain_mask (gl_shaders.c GL_AliasPlainDefines; the shaders'
// QVR_ALIAS_FS_PLAIN): each the switch the fragment shader tests for it.
extern "C" int VR_AliasPlainNeeds(const vraliasinstance_t* vr)
{
    int needs = 0;
    if (vr->skintone[3] > 0.f || vr->glove[3] > 0.f || vr->nails[3] > 0.f || vr->gloveshell[0] > 0.f ||
        vr->skintint[3] != 0.f)
    {
        needs |= 1; // skin tone, gloves, nails, a glove's shell, a forearm's tint
    }
    if (vr->glow[0] != 0.f)
    {
        needs |= 2; // in_glow: hot blades and barrels, power-ups, force grab, the counter, the toolgun
    }
    if (ZA_MATH_FABSF(vr->wound[0]) >= 0.5f || (vr->gloveshell[3] > 0.5f && vr->gloveshell[2] > 0.f))
    {
        needs |= 4; // its wound mask, or the wet coat all over (WoundsAt)
    }
    if (vr->dent[1] >= 0.5f)
    {
        needs |= 8;
    }
    if (vr->stump[0] > 0.5f)
    {
        needs |= 16;
    }
    if (vr->ao[2] > 0.f)
    {
        needs |= 32; // its normal map's strength (bumpk)
    }
    if (vr->ambient[2][3] != 0.f)
    {
        needs |= 64; // in_morph
    }
    if (vr->surface[0] > 0.f || vr->surface[1] > 0.f || vr->elite[3] > 0.f)
    {
        needs |= 128; // rim light, reflections, the elite marker (ModelRimReflect)
    }
    return needs;
}

// r_alias.c: a batch whose instances need `needs` may be drawn by glprogs.alias_plain (2: every one, a probe).
extern "C" int VR_AliasPlainUse(int needs)
{
    if (vr_gl_alias_plain.value == 0.f)
    {
        return 0;
    }
    return vr_gl_alias_plain.value >= 2.f || (needs & static_cast<int>(vr_gl_alias_plain_mask.value)) == 0 ? 1 : 0;
}

// C4x (QUEST_OPTIMISATIONS.md 6zd): r_alias.c: a batch the plain form can't draw may be drawn by its gore form
// (glprogs.alias_gore) when it needs only the wounds (or the wet coat) and dents it keeps: in a live fight the monsters,
// their guns and packs (blood on them) and your hands needed the whole shader (e1m1's live fight -0.7 ms on the Quest 3).
extern "C" int VR_AliasGoreUse(int needs)
{
    if (vr_gl_alias_plain.value == 0.f || vr_gl_alias_gore.value == 0.f)
    {
        return 0;
    }
    constexpr int goreKeeps = 4 | 8; // as vr_api.h VR_ALIAS_GORE_NEEDS (gl_shaders.c's gore programs)
    return (needs & static_cast<int>(vr_gl_alias_plain_mask.value) & ~goreKeeps) == 0 ? 1 : 0;
}

// C4y (QUEST_OPTIMISATIONS.md 6ze): r_alias.c: ... else by its skin form (glprogs.alias_skin) when it needs only the
// skin tone (gloves, nails) besides those: your body, which kept the whole shader for its skin tone.
extern "C" int VR_AliasSkinUse(int needs)
{
    if (vr_gl_alias_plain.value == 0.f || vr_gl_alias_skin.value == 0.f)
    {
        return 0;
    }
    constexpr int skinKeeps = 1 | 4 | 8; // as vr_api.h VR_ALIAS_SKIN_NEEDS (gl_shaders.c's skin programs)
    return (needs & static_cast<int>(vr_gl_alias_plain_mask.value) & ~skinKeeps) == 0 ? 1 : 0;
}

// C5e (QUEST_OPTIMISATIONS.md 6zp): r_alias.c: your body's batch, drawn by the plain, gore or skin form, drawn by the body form
// instead (glprogs.alias_body: the skin form with QVR_APLAIN_VLIGHT): its light per vertex. Its pixels were ~4 times the
// world's cost, ~4 of its ~5 ms in its per-pixel light with the torso in view (6zo). Only where the vertex light leaves
// nothing out: no dynamic occlusion (QVR_ALIAS_VS_VLIGHT has none) and no shadowed lights (its loop reads no shadows).
// A probe (vr_gl_alias_body 0): measured slower on the Quest 3 (6zp: pitch 35 +3.2 ms, pitch 70 +3.5 at 0.7).
extern "C" int VR_AliasBodyLight(const entity_t* e)
{
    if (dlightmap::aliasBodyMode() == 0.f || vr_gl_alias_plain.value == 0.f || !e || VR_ViewEntityGroup(e) != VR_DRAW_BODY)
    {
        return 0;
    }
    const bool occlusion = vr_ao_dynamic.value > 0.f || vr_ao_brush.value > 0.f;
    const bool shadows   = vr_shadow_dlights.value > 0.f || vr_shadow_maplights.value > 0.f;
    return occlusion || shadows ? 0 : 1;
}

// C5f (QUEST_OPTIMISATIONS.md 6zq): r_alias.c R_AliasLightFinishBody: your body's dynamic lights added flat to its
// light on the CPU as Quake did (vr_gl_alias_body 2; the shader's loop over them was ~1.85 ms of its ~5 with the torso
// in view, 6zo). C5h (6zs): drawn by the form it takes anyway, the loop skipped for its batch (BatchDlightsFlat); C5f's
// own form for it cost ~3.3 ms more running the same code. A batch mixing it with others gets the light without them
// back. qtune (vr_gl_alias_flat; shaderreview finding 2): gibs, heads and limbs (their models' names: progs/gib*,
// progs/h_*, a monster's #limb) lit as your body under vr_gl_alias_body 2: their dynamic lights added flat on the CPU
// (small chunks: the light's angle and sheen on them hard to see), so their batches take the forms' variant without the
// lights' loop (r_alias.c ALIASVAR_FLAT). Only where the vertex light leaves nothing out, as the body.
[[nodiscard]] static bool goreFlat(const entity_t* e)
{
    if (vr_gl_alias_flat.value == 0.f || vr_gl_alias_plain.value == 0.f || !e || !e->model || VR_IsViewEntity(e))
    {
        return false;
    }
    const char* name = e->model->name;
    const char* base = COM_SkipPath(name);
    // questspikes6 (vr_agarmor_flat_lights): the monsters' armour too, the plates' pixels the armour's cost up close
    const bool armour = vr_agarmor_flat_lights.value != 0.f && armourKind(e) != 0;
    if (!armour && q_strncasecmp(base, "gib", 3) != 0 && q_strncasecmp(base, "h_", 2) != 0 && !ZA_STRSTR(name, "#limb"))
    {
        return false;
    }
    const bool occlusion = vr_ao_dynamic.value > 0.f || vr_ao_brush.value > 0.f;
    const bool shadows   = vr_shadow_dlights.value > 0.f || vr_shadow_maplights.value > 0.f;
    return !occlusion && !shadows;
}

// questspikes3 (his "looking at an enemy or model up close does not tank the framerate"): the world's models' lean form
// (glprogs.alias_lean, vr_models_lean; gl_shaders.c GL_AliasLeanDefines): two grunts filling the view cost ~6 ms of the
// Quest 3's GPU in their shading (questspikes2: 12.7 ms with them, 6.2 depth-only). The skin, its recolour, the painted
// wounds (the monsters' own coarse mask: one fetch), fullbrights and glows, the elite marker; its own light per pixel (the
// ambient cube; no bumps or dynamic occlusion; the dynamic lights flat on the CPU with Quake's lights, else the loop). Every
// opaque model but your own rig's (vr_rig_plain draws those) whose batch needs no skin tone, stump or morph.
extern "C" int VR_AliasLeanWanted(void)
{
    return vr_models_lean.value != 0.f && vr_gl_alias_plain.value != 0.f ? 1 : 0;
}

[[nodiscard]] static bool leanModel(const entity_t* e)
{
    return VR_AliasLeanWanted() && e && e->model && !VR_IsViewEntity(e);
}

extern "C" int VR_AliasLeanVertexLight(void)
{
    return vr_models_lean.value >= 2.f ? ALIASVAR_LEANVLIGHT : 0;
}

extern "C" int VR_AliasLeanUse(const entity_t* e, int needs)
{
    constexpr int leanKeepsNot = 1 | 16 | 64; // skin tone (gloves, nails), a stump, a morph: the usual forms
    return leanModel(e) && (needs & leanKeepsNot) == 0 ? 1 : 0;
}

// ... its dynamic lights added flat on the CPU, as the gore's (vr_gl_alias_flat; only where the vertex light leaves
// nothing out)
[[nodiscard]] static bool leanFlat(const entity_t* e)
{
    // (questspikes5: only when asked, vr_models_lean_flat 1: added flat, the head torch's spot lit the whole model)
    if (vr_models_lean_flat.value == 0.f || vr_gl_alias_flat.value == 0.f || !leanModel(e))
    {
        return false;
    }
    const bool occlusion = vr_ao_dynamic.value > 0.f || vr_ao_brush.value > 0.f;
    const bool shadows   = vr_shadow_dlights.value > 0.f || vr_shadow_maplights.value > 0.f;
    return !occlusion && !shadows;
}

extern "C" int VR_AliasBodyFlat(const entity_t* e)
{
    return dlightmap::aliasBodyMode() >= 2.f && (VR_AliasBodyLight(e) || goreFlat(e) || leanFlat(e)) &&
                   VR_AliasOpaqueForm(e)
               ? 1
               : 0;
}

// Your own rig's models: your hands, body, held, holstered and worn things (not the mirror's image, gear lying about).
[[nodiscard]] static bool rigModel(const entity_t* e)
{
    if (!VR_IsViewEntity(e))
    {
        return false;
    }
    const int group = VR_ViewEntityGroup(e);
    return group == VR_DRAW_HANDS || group == VR_DRAW_BODY || group == VR_DRAW_HELD || group == VR_DRAW_HOLSTERED ||
           group == VR_DRAW_WORN;
}

extern "C" void R_GetEntityBounds(const entity_t* e, vec3_t mins, vec3_t maxs); // gl_rmain.c

extern "C" int VR_AliasPlayerFirst(const entity_t* e)
{
    // Your own models stand nearest the eye: drawn (opaque) before the world, the world's depth pre-pass and shading
    // skip the pixels they cover (at 4x sample shading the world's shader is the frame's largest cost). Not the
    // mirror's image, gear lying about or the rest: they stand among the world's surfaces like any model.
    if (vr_alias_player_first.value != 0.f && rigModel(e))
    {
        return 1;
    }
    // questspikes4 (his "looking at an enemy or model up close does not tank the framerate"): a model within
    // vr_alias_near_first units of the eye stands in front of the world as yours do: drawn before it, the world's
    // shading skips the pixels it covers. An armour shell or its leather (vr_agarmor.cpp) is drawn before its wearer
    // (2): the body under the plates is not shaded. Either order is the same picture (opaque, depth-tested).
    const float near = vr_alias_near_first.value;
    if (near <= 0.f || VR_IsViewEntity(e) || !e->model)
    {
        return 0;
    }
    vec3_t mins, maxs;
    R_GetEntityBounds(e, mins, maxs);
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec3 nearest = glm::clamp(eye, glm::vec3{mins[0], mins[1], mins[2]}, glm::vec3{maxs[0], maxs[1], maxs[2]});
    if (glm::length(nearest - eye) > near)
    {
        return 0;
    }
    return agarmor::sourceOf(e) ? 2 : 1;
}

// Flatscreen play's model FOV (flatplay::modelFov): the player's own models, what moves with him. Not what lies in the
// world, the mirror's image, the ghosts or an enemy's flash, not monsters and not the world.
extern "C" void VR_FlatModelFovNumbers(float out[3], int shadowpass)
{
    const glm::vec3 numbers = shadowpass ? glm::vec3{0.f} : flatplay::modelFov().numbers;
    if (numbers.x > 0.f)
    {
        flatplay::noteModelFovBatch();
    }
    out[0] = numbers.x;
    out[1] = numbers.y;
    out[2] = numbers.z;
}

extern "C" int VR_FlatModelFovEntity(const entity_t* e)
{
    if (vr_flat_model_fov.value <= 0.f || !flatplay::active())
    {
        return 0;
    }
    const int group = view::drawGroup(e);
    if (group == VR_DRAW_HANDS || group == VR_DRAW_BODY || group == VR_DRAW_HELD || group == VR_DRAW_HOLSTERED ||
        group == VR_DRAW_WORN || shells::isCasing(e))
    {
        return 1;
    }
    for (int hand = 0; hand < HAND_COUNT; hand++)
    {
        const int prop = held::heldEntity(hand);
        if (prop > 0 && e == &cl_entities[prop])
        {
            return 1;
        }
    }
    return 0;
}

extern "C" int VR_FlatModelFovUncull(const entity_t* e)
{
    return VR_FlatModelFovEntity(e) && flatplay::modelFov().numbers.x < 1.f;
}

extern "C" int VR_IsViewEntity(const entity_t* e)
{
    return view::find(e) != nullptr;
}

// eyerepeat: whether the second eye may take e's instance data from the first (vr_alias_eye_cache): every model but
// your jointed hands, whose light with bare forearms is your body's as last drawn (the first eye draws them before the
// body, the second after: view::bareShade). r_perf_off 134217728: no view entity's, as before.
extern "C" int VR_AliasEyeShareable(const entity_t* e)
{
    return !view::find(e) || (!view::isJointedHand(e) && !(static_cast<int>(r_perf_off.value) & 134217728));
}

extern "C" int VR_ViewEntityGroup(const entity_t* e)
{
    return view::drawGroup(e);
}

// What you hold, right at the eyes (vr_nearclip_held): 1 its parts nearer than the near plane are drawn at it (depth
// clamp) rather than cut away, which showed the world through a shouldered gun; 2 also both sides of it while the eye
// is inside its bounds, so a gun pushed into the face blocks the view with its inside. In a headset and in flatscreen play.
// `matrix` maps its vertices to the world (R_DrawAliasModel's, all of VR_AliasPreTransform's and VR_AliasPostTransform's in it).
extern "C" int VR_AliasNearEye(const entity_t* e, const float matrix[16], const void* aliashdr)
{
    const int mode = static_cast<int>(vr_nearclip_held.value);
    if (mode <= 0 || (!VR_RenderingEye() && !flatplay::active()) || !VR_IsViewEntity(e))
    {
        return 0;
    }
    if (mode < 2)
    {
        return 1;
    }

    // The eye in the model's own space (the vertices' before their packing: scale and scale_origin), against its
    // bounds over every frame.
    const aliashdr_t* hdr    = static_cast<const aliashdr_t*>(aliashdr);
    const glm::vec4   v      = glm::inverse(glm::make_mat4(matrix)) *
                               glm::vec4{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2], 1.f};
    constexpr float   margin = 0.25f; // model units: an eye just outside a face
    for (int i = 0; i < 3; ++i)
    {
        const float p = v[i] * hdr->scale[i] + hdr->scale_origin[i];
        if (p < e->model->mins[i] - margin || p > e->model->maxs[i] + margin)
        {
            return 1;
        }
    }
    return 3;
}

extern "C" void VR_AliasPreTransform(const entity_t* e, float matrix[16])
{
    if (const entity_t* body = agarmor::sourceOf(e))
    {
        e = body; // an armed humanoid's armour: placed as its body is (vr_agarmor.cpp)
    }
    applyPre(e, VR_AliasMirrored(e), nullptr, networkData(e), matrix);
    hitreact::tiltModel(e, matrix);      // a living monster struck, with no rig to kick: tilted (vr_hitreact.cpp)
    flamewobble::leanModel(e, matrix);   // a map flame stirred by a fast hand (vr_flamewobble.cpp)
    brainjiggle::squashModel(e, matrix); // a brain chunk wobbling from a knock (vr_brainjiggle.cpp)
}

extern "C" void VR_AliasPostTransform(const entity_t* e, float matrix[16])
{
    if (const entity_t* body = agarmor::sourceOf(e))
    {
        e = body; // (as its body)
    }
    if (ragdoll::drawMatrix(e, matrix))
    {
        return; // a ragdoll: placed where its bones are given from (vr_ragdoll.cpp)
    }
    applyPost(e, networkData(e), matrix);
    rigstudio::drawnMatrix(e, matrix);   // (the Rig Studio's aim lines: its subject's weapons as drawn)
    dirparryviz::drawnMatrix(e, matrix); // (Show Directional Parry's line check: the weapons it reads)
}

// Brush entities (the ammo and health boxes are brush models) take the networked scale and offset
// too.
extern "C" float VR_EntityScale(const entity_t* e)
{
    return (e->scale ? ENTSCALE_DECODE(e->scale) : 1.f) * (e->model ? props::drawnSize(e->model) : 1.f);
}

extern "C" void VR_BrushTransform(const entity_t* e, float matrix[16])
{
    const client::EntityVr* net = networkData(e);
    applyPre(e, false, nullptr, net, matrix);
    applyPost(e, net, matrix);
}

// A brush entity drawn off its origin (a networked model_offset: the rerelease's func_explode as a prop, its submodel
// drawn round its middle): its bounds for culling, the sphere it turns in round its origin (R_GetEntityBounds).
extern "C" int VR_BrushOffsetBounds(const entity_t* e, float mins[3], float maxs[3])
{
    const client::EntityVr* net = e->model && e->model->type == mod_brush ? networkData(e) : nullptr;
    if (!net || net->offset == glm::vec3{0.f})
    {
        return 0;
    }
    const glm::vec3 lo = geom::vec(e->model->mins) + net->offset, hi = geom::vec(e->model->maxs) + net->offset;
    const float     r = glm::length(glm::max(glm::abs(lo), glm::abs(hi))) * VR_EntityScale(e);
    for (int i = 0; i < 3; i++)
    {
        mins[i] = e->origin[i] - r;
        maxs[i] = e->origin[i] + r;
    }
    return 1;
}

// Zero-blend data for the alias instance's spare int: zero pose (premultiplied by the vertex
// count, like Pose1/Pose2) in the low 24 bits, blend factor * 255 in the high 8 bits.
extern "C" int VR_AliasZeroBlend(const entity_t* e, const void* aliashdr, int totalverts)
{
    const aliashdr_t*       hdr = static_cast<const aliashdr_t*>(aliashdr);
    const view::ViewEntity* ve  = view::find(e);
    if (!ve || ve->zeroBlend <= 0.f || hdr->poseverttype != aliashdr_t::PV_QUAKE1)
    {
        return 0;
    }

    const int       blend = CLAMP(0, static_cast<int>(ve->zeroBlend * 255.f + 0.5f), 255);
    const long long pose  = static_cast<long long>(anchor::zeroPose(hdr)) * totalverts;
    if (blend == 0 || pose >= (1 << 24))
    {
        return 0;
    }

    return static_cast<int>(static_cast<unsigned>(blend) << 24 | static_cast<unsigned>(pose));
}

namespace
{

// The gloves' shells `e`'s model has (vr_handrig.cpp gloveShells: surfaces after its first; 0 none).
[[nodiscard]] int gloveShells(const entity_t* e)
{
    return e->model && e->model->type == mod_alias ? handrig::gloveShellSurfaces(e->model->name) : 0;
}

// The shell drawn on `e` (its surface's number: 1 the hand's fingerless, 2 its full, 1 a bare forearm's cuff), or 0:
// no gloves, vr_glove_thickness 0, or nothing of them on `e` (the bracers over the wrist).
[[nodiscard]] int gloveShellWorn(const entity_t* e)
{
    const int shells = vr_glove_thickness.value > 0.f ? gloveShells(e) : 0;
    float     glove[4], cuff[4];
    const int kind = shells ? view::gloveLook(e, glove, cuff) : 0;
    return kind == 1 && shells == 2 ? static_cast<int>(glove[3]) : kind == 2 && shells == 1 && cuff[0] > 0.f ? 1 : 0;
}

} // namespace

extern "C" void* VR_AliasSurfaceFirst(const entity_t* e, void* mainhdr)
{
    auto* hdr = static_cast<aliashdr_t*>(mainhdr);
    for (int i = gloveShells(e) ? gloveShellWorn(e) : 0; i > 0; i--)
    {
        hdr = Mod_NextSurface(hdr);
    }
    return hdr;
}

extern "C" void* VR_AliasSurfaceNext(const entity_t* e, void* mainhdr, void* hdr)
{
    auto*     main   = static_cast<aliashdr_t*>(mainhdr);
    const int shells = gloveShells(e);
    if (!shells)
    {
        return Mod_NextSurface(static_cast<aliashdr_t*>(hdr));
    }
    // The shell, then the model's own mesh, then any after the shells (a body's detailed head: vr_rangerhead.cpp).
    aliashdr_t* past = main;
    for (int i = 0; i <= shells && past; i++)
    {
        past = Mod_NextSurface(past);
    }
    if (hdr == main)
    {
        return past;
    }
    for (aliashdr_t* s = past; s; s = Mod_NextSurface(s))
    {
        if (s == hdr)
        {
            return Mod_NextSurface(s);
        }
    }
    return main; // (from the shell)
}

namespace
{

// questopt5-8 (vr_profile_detail 4): VR_AliasInstance's parts timed apart, each step ending the last (open: one is)
void instanceStep(const char* name, bool& open)
{
    if (vr_profile_render != 2)
    {
        return;
    }
    if (open)
    {
        VR_ProfileEnd();
    }
    VR_ProfileBegin(name);
    open = true;
}

} // namespace

// R_DrawAliasModel_Real: the instance's Quake VR data (vraliasinstance_t). kind 1: drawn as usual; 0: r_showtris or
// r_showbboxes' skeletons; 2: a shadow map's caster, depth only: nothing of the light, glows or surface (all zero).
extern "C" void VR_AliasInstance(const entity_t* e, const float matrix[16], const void* aliashdr, int kind, vraliasinstance_t* out)
{
    out->portalclip[0] = out->portalclip[1] = out->portalclip[2] = 0.f;
    out->portalclip[3]                                           = 1.f;
    const aliashdr_t* hdr                                        = static_cast<const aliashdr_t*>(aliashdr);
    // a glove's shell's thickness (vr_glove_thickness, mm), in the hand's model units (its casters' too)
    const float shell = gloveShellWorn(e) ? CLAMP(0.f, vr_glove_thickness.value, 4.f) *
                                                (gloveShells(e) == 2 ? handrig::rigUnitsPerMm : handrig::bodyUnitsPerMm)
                                          : 0.f;
    if (kind == 2)
    {
        ZA_MEMSET(out, 0, sizeof(*out));
        out->portalclip[3] = 1.f;
        out->gloveshell[0] = shell;
        return;
    }
    out->gloveshell[0] = shell;
    out->gloveshell[1] = out->gloveshell[2] = out->gloveshell[3] = 0.f;
    bool stepOpen                                                = false;
    instanceStep("inst stump", stepOpen); // ("inst light" in four: questopt5-9)
    ragdoll::stumpLook(e, out->stump);    // a ragdoll's stumps' flesh (the shaders' StumpFlesh)
    const bool standard = kind == 1;
    const bool lit      = standard && !r_fullbright_cheatsafe && !r_lightmap_cheatsafe;
    instanceStep("inst light dir", stepOpen);
    VR_AliasLightDir(e, out->lightdir);
    instanceStep("inst ambient", stepOpen);
    VR_AliasAmbient(e, matrix, hdr, lit, &out->ambient[0][0]); // directional ambient (vr_model_ambient_dir)
    instanceStep("inst morph glow", stepOpen);
    VR_AliasMorph(e, hdr, &out->ambient[0][0]); // a gun morphing into its other ammo's model
    out->glow[0] = VR_EntityGlow(e);
    instanceStep("inst normal", stepOpen);
    gltexture_t* skin     = hdr->gltextures[e->skinnum >= 0 && e->skinnum < hdr->numskins ? e->skinnum : 0][0];
    const int    authored = TexMgr_NormalMapAuthored(skin); // its skin's normal map is an authored file's
    // the shader's shading on a par with the world (+), its bumps (vr_normalmap_models)
    out->glow[1] = (VR_ModelLightParity() ? 1.f : -1.f) * (1.f + VR_ModelBumps(e, authored));
    out->glow[2] = VR_EntityFullbrightBoost(e); // the held weapons' sights glow (vr_weapon_glow)
    if (standard) // its parallax depth in units; an authored map's heights (vr_parallax_authored) negative: the shader
    {             // walks them in all the world's steps
        const int heights = TexMgr_NormalMapParallax(skin);
        out->glow[3]      = VR_ParallaxDepth(e, matrix, hdr->scale, heights) * (heights == 2 ? -1.f : 1.f);
    }
    else
    {
        out->glow[3] = 0.f;
    }
    instanceStep("inst surface", stepOpen);
    ZA_MEMSET(out->surface, 0, sizeof(out->surface)); // rim light and reflections (vr_rim_light, vr_weapon_reflections)
    if (lit)
    {
        VR_AliasSurface(e, out->surface);
    }
    VR_AliasAO(e, out->ao); // dynamic ambient occlusion (vr_ao.cpp)
    out->ao[2] = VR_ModelNormalMapScale(
        authored); // how much its normal map bends the normal (authored ones their own strength)
    if (vr_rig_plain.value != 0.f && out->glow[0] == 0.f && rigModel(e))
    {
        // qtune (vr_rig_plain, Standalone): your own body, hands, held guns and gear (~2.5 ms of the Quest 3's gib
        // fight, always large in the eyes) without their normal maps, parallax, reflections and rim light, so the plain
        // form (the skin form: your skin and gloves) draws them, not the whole shader. A glowing one keeps its look.
        ZA_MEMSET(out->surface, 0, sizeof(out->surface));
        out->ao[2]   = 0.f;
        out->glow[3] = 0.f;
    }
    instanceStep("inst wound", stepOpen);
    if (standard) // wounds painted on it (vr_wounds.cpp), and its wet coat
    {
        VR_AliasWound(e, out->wound, out->woundside);
        VR_AliasWetCoat(e, &out->gloveshell[2]);
    }
    else
    {
        ZA_MEMSET(out->wound, 0, sizeof(out->wound));
        ZA_MEMSET(out->woundside, 0, sizeof(out->woundside));
    }
    if (standard) // flesh dents (vr_dents.cpp)
    {
        VR_AliasDent(e, hdr, out->dent, out->dentscale);
    }
    else
    {
        ZA_MEMSET(out->dent, 0, sizeof(out->dent));
        ZA_MEMSET(out->dentscale, 0, sizeof(out->dentscale));
    }
    instanceStep("inst retro look", stepOpen);
    VR_RetroAlias(e, hdr, standard ? 1 : 0, out->retro, out->retropart); // retro textures (vr_retro.cpp): its set, its skin's Quake size
    if (standard) // bare forearms: the hands in your body's light (its direction and the light round it)
    {
        view::bareShade(e, out->lightdir, out->ambient);
    }
    if (!standard || !view::skinTint(e, out->skintint, out->skintintrange)) // bare forearms' ends to the hand's skin
    {
        ZA_MEMSET(out->skintint, 0, sizeof(out->skintint));
        ZA_MEMSET(out->skintintrange, 0, sizeof(out->skintintrange));
    }
    if (standard) // an armed humanoid's recolour by the weapon it spawned with (vr_humlook.cpp)
    {
        humlook::instanceRows(e, out->recolor);
        if (out->recolor[3][0] <= 0.f) // (none: a player's body's clothes in his colour, clothhue)
        {
            (void)playercolour::clothesRows(e, out->recolor);
        }
    }
    else
    {
        ZA_MEMSET(out->recolor, 0, sizeof(out->recolor));
    }
    // the elite marker (vr_elite_glow): an elite's body and its armour's plates and leather (lit or not: seen in the dark)
    humlook::eliteGlow(e, out->elite, lightcolor); // (weaker the darker its light: vr_elite_glow_light_adapt)
    instanceStep("inst skin", stepOpen);
    ZA_MEMSET(out->skintone, 0, sizeof(out->skintone));
    ZA_MEMSET(out->glove, 0, sizeof(out->glove));
    ZA_MEMSET(out->glovecuff, 0, sizeof(out->glovecuff));
    if (standard)
    {
        (void)view::skinTone(e, out->skintone);
        (void)view::gloveLook(e, out->glove, out->glovecuff);
        if (out->glove[3] > 0.f) // its painted leather (vr_glove_paint): Glove.w's 4s
        {
            // (a bare forearm's cuff: 1 its grain the painted leather's (vr_glove_paint on), 2 its own painted layer
            // too (make_glove_paint.py paint_cuff: the hand's palm's leather carried on up it), 3 with its relief)
            const bool cuff  = out->glovecuff[0] > 0.f;
            const int  paint = cuff ? render::cuffPaintFlags(e) : render::glovePaintFlags(e);
            out->glove[3] += 4.f * static_cast<float>(cuff ? (vr_glove_paint.value > 0.f ? 1 + paint : 0) : paint);
            out->glove[3] += vr_glove_retro.value != 0.f ? 16.f
                                                         : 0.f; // Quake's look (texel blocks, colour steps): Glove.w's 16
            out->gloveshell[1] = paint == 2 && vr_glove_paint.value > 0.f ? CLAMP(0.f, vr_glove_relief.value, 2.f)
                                                                          : 0.f; // its relief's normal map's strength
        }
    }
    ZA_MEMSET(out->nails, 0, sizeof(out->nails));
    if (standard && render::nailMask(e)) // painted nails (vr_nails; another player's: his own): their mask read
    {
        (void)view::nailLook(e, out->nails);
    }
    if (out->glow[0] > 3.5f) // an incandescent blade glows on its blade only (vr_hotblade.cpp)
    {
        hotblade::bladePlane(e, matrix, out->hotblade, out->barrel);
    }
    else
    {
        ZA_MEMSET(out->hotblade, 0, sizeof(out->hotblade));
        ZA_MEMSET(out->barrel, 0, sizeof(out->barrel));
    }
    out->retro[3] = standard ? VR_RetroLightSkinScale(e->model, hdr, e->skinnum)
                             : 0.f; // retro lighting (vr_retrolight.cpp): its Quake texels' share
    if (stepOpen)
    {
        VR_ProfileEnd();
    }
}

// Muzzle flashes and the zero blend (round 20). A view model's flash (Quake's nailguns and launchers, the shotguns'
// generated flames: improve_weapons.py flame) is triangles collapsed into one point in frame 0 that open out in the
// firing frames. The two-handed recoil damping pulls every vertex towards frame 0, which shrank the flash with the
// recoil; the alias shader moves a flash's vertices instead by the damping of the gun vertex nearest to that point
// (frame 0): the flash keeps its size, carried by the steadied gun. Found here: the vertices of triangles collapsed
// into one point in frame 0 that spread over 2 units in some frame (tiny parts rounded into a point stay under 1).
extern "C" void VR_AliasFlameRefs(const void* aliashdr, unsigned short* refs)
{
    const aliashdr_t* hdr = static_cast<const aliashdr_t*>(aliashdr);
    const int         n   = hdr->numverts_vbo;
    za::fill(refs, refs + n, static_cast<unsigned short>(0));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || hdr->numframes < 1 || hdr->numposes < 2 || n <= 0)
    {
        return;
    }

    const auto*       base    = reinterpret_cast<const byte*>(hdr);
    const auto*       desc    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto*       verts   = reinterpret_cast<const trivertx_t*>(base + hdr->vertexes);
    const auto*       indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    const trivertx_t* zero    = verts + hdr->numverts * hdr->frames[0].firstpose;
    const auto        at      = [&](const trivertx_t* pose, int v)
    {
        const byte* p = pose[desc[v].vertindex].v;
        return glm::vec3{p[0] * hdr->scale[0], p[1] * hdr->scale[1], p[2] * hdr->scale[2]};
    };
    const auto key = [&](int v)
    {
        const byte* p = zero[desc[v].vertindex].v;
        return p[0] | p[1] << 8 | p[2] << 16;
    };

    ankerl::unordered_dense::map<int, za::Vector<int>> clusters; // by their point in frame 0
    for (int t = 0; t + 2 < hdr->numindexes; t += 3)
    {
        const int a = indexes[t], b = indexes[t + 1], c = indexes[t + 2];
        if (a < n && b < n && c < n && key(a) == key(b) && key(a) == key(c))
        {
            za::Vector<int>& cluster = clusters[key(a)];
            cluster.pushBackMultiple(a, b, c);
        }
    }

    za::Vector<bool> flash(static_cast<za::SizeT>(n), false);
    za::Vector<int>  points; // a vertex of each flash
    for (auto& [k, cluster] : clusters)
    {
        za::quickSort(cluster.begin(), cluster.end());
        cluster.erase(za::unique(cluster.begin(), cluster.end()), cluster.end());
        float spread = 0.f;
        for (int p = 0; p < hdr->numposes && spread < 2.f; p++)
        {
            const trivertx_t* pose = verts + hdr->numverts * p;
            const glm::vec3   o    = at(pose, cluster[0]);
            for (int v : cluster)
            {
                spread = za::max(spread, glm::distance(at(pose, v), o));
            }
        }
        if (cluster.size() >= 3 && spread >= 2.f)
        {
            for (int v : cluster)
            {
                flash[static_cast<za::SizeT>(v)] = true;
            }
            points.pushBack(cluster[0]);
        }
    }

    for (int f : points)
    {
        // The gun vertex nearest to the flash's point in frame 0.
        const glm::vec3 p        = at(zero, f);
        int             best     = -1;
        float           bestDist = 1e30f;
        for (int v = 0; v < n; v++)
        {
            const float d = flash[static_cast<za::SizeT>(v)] ? 1e30f : glm::distance(at(zero, v), p);
            if (d < bestDist)
            {
                bestDist = d;
                best     = v;
            }
        }
        if (best < 0 || best >= 0x7FFF)
        {
            continue;
        }
        for (int v = 0; v < n; v++)
        {
            if (flash[static_cast<za::SizeT>(v)] && key(v) == key(f))
            {
                refs[v] = static_cast<unsigned short>(best + 1);
            }
        }
    }
}

// A gun morphing into its other ammo's model (vr_view.cpp, vr_weapon_morph_time): both models drawn, the one going
// out dissolving where the one coming in appears, over a noise in the model's own units (the two models share them:
// improve_weapons_alt.py), a glowing seam between. Into the instance's spare Ambient[2..5].w: the morph (+ in, - out;
// its edge's colour 2 * kind + its progress) and the model's scale (quantised steps to units).
extern "C" void VR_AliasMorph(const entity_t* e, const void* aliashdr, float ambient[24])
{
    const view::ViewEntity* own = view::find(e);
    const view::ViewEntity* ve = own ? own : mpavatar::find(e); // (another player's plates' morphs too: vr_mpavatar.cpp)
    const aliashdr_t* hdr = static_cast<const aliashdr_t*>(aliashdr);
    // (the player's armour plates too, skeletal, their noise in their rest pose: Entities::plate, vr_view_body.cpp)
    if (!ve || ve->morph == 0.f || (hdr->poseverttype != aliashdr_t::PV_QUAKE1 && hdr->poseverttype != aliashdr_t::PV_IQM))
    {
        return;
    }
    ambient[2 * 4 + 3] = ve->morph;
    ambient[3 * 4 + 3] = hdr->scale[0];
    ambient[4 * 4 + 3] = hdr->scale[1];
    ambient[5 * 4 + 3] = hdr->scale[2];
}

extern "C" void VR_AliasLightOrigin(const entity_t* e, float origin[3])
{
    const view::ViewEntity* ve = view::find(e);
    for (int i = 0; i < 3; i++)
    {
        origin[i] = e->origin[i] + (ve ? ve->lightShift[i] : 0.f);
    }
}

extern "C" void VR_AliasLightModifier(const entity_t* e, float lightcolor[3])
{
    const view::ViewEntity* ve = view::find(e);
    if (ve && ve->lightMultiply)
    {
        for (int i = 0; i < 3; i++)
        {
            lightcolor[i] *= ve->lightMod[i];
        }
    }
    view::bareLight(e, lightcolor); // bare forearms: the hands in your body's light
    if (ve)
    {
        view::noteLit(e, lightcolor); // (vr_body_light_check)
    }
    // The flare gun's flares (QC vr_flaregun.qc) burn: lit by their own fire, fading with them (its alpha), whatever
    // the room's light.
    if (e->model && modelmeta::is(e->model, modelmeta::Id::VrFlare))
    {
        const float     a       = ENTALPHA_DECODE(e->alpha);
        constexpr float glow[3] = {1.7f, 0.75f, 0.55f};
        for (int i = 0; i < 3; i++)
        {
            lightcolor[i] = za::max(lightcolor[i], glow[i] * a);
        }
    }
}

namespace
{

// The skin masks looked up so far (vr_skin_tone), per (model, kind, skin): the texture, or none (its file missing: not
// searched for again). Cleared when any texture is freed (TexMgr_FreeCount: a map change, a model flush), since a kept
// pointer may then name a freed or reused texture. The masks themselves are unowned: one copy for every body model
// (the builds, bare or with bracers) using that skin, freed at a game change.
struct SkinMaskEntry
{
    const qmodel_t* model{nullptr};
    int             kind{0};
    int             skin{0};
    gltexture_t*    texture{nullptr}; // (null: the file is missing)
};
struct SkinMaskCache
{
    unsigned int  frees{0};
    int           count{0};
    SkinMaskEntry entries[16]{};
};
SkinMaskCache skinMasks;

void skinMasksValidate()
{
    if (skinMasks.frees != TexMgr_FreeCount())
    {
        skinMasks.frees = TexMgr_FreeCount();
        skinMasks.count = 0;
    }
    if (skinMasks.count > static_cast<int>(sizeof(skinMasks.entries) / sizeof(skinMasks.entries[0])) - 3)
    {
        skinMasks.count = 0; // (full: those in use, three at most, are looked up again)
    }
}

// The entry for a model's skin mask (kind 1 a hand's, 2 the body's), or null when it is not looked up yet.
[[nodiscard]] const SkinMaskEntry* skinMaskFind(const qmodel_t* model, int kind, int skin)
{
    for (int i = 0; i < skinMasks.count; i++)
    {
        const SkinMaskEntry& c = skinMasks.entries[i];
        if (c.model == model && c.kind == kind && c.skin == skin)
        {
            return &c;
        }
    }
    return nullptr;
}

[[nodiscard]] int skinMaskSkin(const entity_t* e, int kind)
{
    return CLAMP(0, e->skinnum, kind == 1 ? 3 : 15);
}

void gloveLayersUpdate(const entity_t* const* own, int count); // (below)

// A skin mask's texture (kind 1 a hand's, 2 the body's), found by name or read from its file; null if it has none.
[[nodiscard]] gltexture_t* skinMaskTexture(int kind, int skin)
{
    char path[MAX_QPATH];
    q_snprintf(path, sizeof(path), "progs/%s_%02d_00_skinmask", kind == 1 ? "hand_rig" : "vrbody", skin);
    gltexture_t* texture = TexMgr_FindTexture(nullptr, path);
    if (!texture)
    {
        const int      mark = Hunk_LowMark();
        int            width, height;
        enum srcformat format;
        byte*          pixels = Image_LoadImage(path, &width, &height, &format);
        if (pixels)
        {
            texture = TexMgr_LoadImage(nullptr,
                                       path,
                                       width,
                                       height,
                                       format,
                                       pixels,
                                       path,
                                       0,
                                       TEXPREF_MIPMAP | TEXPREF_NOPICMIP |
                                           TEXPREF_ALPHA); // (A: the skin's shading, the gloves')
        }
        Hunk_FreeToLowMark(mark);
    }
    return texture;
}

} // namespace

// The masks are loaded before any alias batches hold pointers into the movable model cache. Drawing only
// looks up a mask: Image_LoadImage/TexMgr_LoadImage may move that cache and must not run inside a draw loop.
// Each (model, skin) is searched for once (a missing file too) until textures are freed.
void VR_PrecacheSkinMasks()
{
    entity_t* own[3]{};
    view::woundTargets(own);
    qvr::render::precacheSkinMasks(own, 3);
}

void qvr::render::precacheSkinMasks(entity_t* const* ents, int count)
{
    skinMasksValidate();
    for (int i = 0; i < count; i++)
    {
        entity_t* e = ents[i];
        if (!e || !e->model)
        {
            continue;
        }
        const int kind = view::skinMaskWanted(e);
        if (!kind)
        {
            continue;
        }
        const int skin = skinMaskSkin(e, kind);
        if (skinMaskFind(e->model, kind, skin))
        {
            continue;
        }
        skinMasks.entries[skinMasks.count++] = SkinMaskEntry{e->model, kind, skin, skinMaskTexture(kind, skin)};
    }
    gloveLayersUpdate(ents, count);
}

gltexture_t* VR_AliasSkinMask(const entity_t* e)
{
    const int kind = view::skinMaskWanted(e);
    if (!kind || !e->model || skinMasks.frees != TexMgr_FreeCount())
    {
        return blacktexture;
    }
    const SkinMaskEntry* c = skinMaskFind(e->model, kind, skinMaskSkin(e, kind));
    return c && c->texture ? c->texture : blacktexture;
}

namespace
{

// The gloves' painted leather (vr_glove_paint; make_glove_paint.py, docs/vr-port/GLOVES.md) per hand skin
// (hand_rig_0N_00): progs/hand_rig_0N_00_glove (RGB the leather's detail, A its wear) and _glove_height (its relief),
// else skin 0's. Looked up once (a missing file too) until a texture is freed; freed and read again from their files at
// every map (worldGeneration) and on vr_gloves_reload, so edits show then. Unowned: one copy for every hand model.
struct GloveLayer
{
    bool         looked{false};
    gltexture_t* paint{nullptr};  // (null: no painted layer: the shader's leather alone)
    gltexture_t* height{nullptr}; // its relief, made a normal map (gloveHeightToNormals; null: none: flat)
    // Painted nails' mask (vr_nails; make_nail_mask.py): progs/hand_rig_0N_00_nails, else skin 0's; looked up only
    // while vr_nails is on (nothing read or bound otherwise).
    bool         nailsLooked{false};
    gltexture_t* nails{nullptr};
};
struct GloveLayers
{
    unsigned int frees{0};
    int          world{-1};     // the map they were read for
    bool         reload{false}; // vr_gloves_reload
    GloveLayer   skins[4]{};
    // The bare forearms' cuff (armseams2; make_glove_paint.py paint_cuff): progs/vrbody_cuff_glove and _glove_height,
    // painted on the cuff's rows of the body's skin from the same leather as the hand's palm (one for every body skin)
    GloveLayer cuff{};
};
GloveLayers gloveLayers;

// The relief's height map (_glove_height, make_glove_paint.py): its R the height, 128 flat, 0..255 this many mm; at
// 1024 x 1024 this many texels a mm (the skin's 1.5 twice; the shipped one is 512, the skin's own: scaled by its
// width). Its slopes are steepened by gloveReliefGain, as the bracers' and pauldrons' baked relief is (normalbody.py,
// normaltiles.py: their stitches and seams deeper than real ones).
static constexpr float gloveHeightRangeMm = 2.5f;
static constexpr float gloveTexelsPerMm   = 3.f;
static constexpr float gloveReliefGain    = 2.f;
// The cuff's (vrbody_cuff_glove_height): the body skin's own grid round the forearm's end (~1.5 texels a mm, as the
// hand's 512)
static constexpr float       cuffTexelsPerMm = 1.5f;
static constexpr const char* cuffPaintPath   = "progs/vrbody_cuff_glove";
static constexpr const char* cuffHeightPath  = "progs/vrbody_cuff_glove_height";

// A glove's height map (RGBA, as read) made its normal map in place, as normalbake.py height_to_tangent bakes the
// models': tangent space, x along u, y up the image (green up), RGB the unit normal (z kept: the mips' shorter normals
// widen the sheen, SpecularAA), A 255. Mipmapped, its far look is the average of its bumps (the shader's old taps of
// the heights a texel apart lost the slopes on coarser mips). ~4 ms at 1024 x 1024, at each read only.
void gloveHeightToNormals(byte* rgba, int width, int height, float texelsPerMm)
{
    byte* h = static_cast<byte*>(Hunk_Alloc(width * height)); // (freed with the image: the caller's mark)
    for (int i = 0; i < width * height; i++)
    {
        h[i] = rgba[i * 4];
    }
    // a step of one level over the two texels of a central difference, as a slope (mm a mm)
    const float k = gloveReliefGain * gloveHeightRangeMm / 255.f * texelsPerMm * 0.5f;
    for (int y = 0; y < height; y++)
    {
        const byte* up   = h + q_max(y - 1, 0) * width;
        const byte* row  = h + y * width;
        const byte* down = h + q_min(y + 1, height - 1) * width;
        for (int x = 0; x < width; x++)
        {
            const float sx  = (row[q_min(x + 1, width - 1)] - row[q_max(x - 1, 0)]) * k; // dh/du
            const float sy  = (down[x] - up[x]) * k;                                     // dh down the image: -dh/d(up)
            const float inv = 1.f / ZA_MATH_SQRTF(sx * sx + sy * sy + 1.f);
            byte*       out = rgba + (y * width + x) * 4;
            out[0]          = static_cast<byte>((-sx * inv * 0.5f + 0.5f) * 255.f + 0.5f);
            out[1]          = static_cast<byte>((sy * inv * 0.5f + 0.5f) * 255.f + 0.5f);
            out[2]          = static_cast<byte>((inv * 0.5f + 0.5f) * 255.f + 0.5f);
            out[3]          = 255;
        }
    }
}

// The texture of the first of these files found (loaded now unless it is already), or null. The height map
// (_glove_height) is made a normal map as it loads (gloveHeightToNormals).
// The texture of this file (loaded now unless it is already), or null. relief: a height map, made a normal map as it
// uploads (VR_GloveReliefNormals); exact: uncompressed.
[[nodiscard]] gltexture_t* gloveTextureAt(const char* path, bool relief, bool exact)
{
    if (gltexture_t* found = TexMgr_FindTexture(nullptr, path))
    {
        return found;
    }
    const int      mark = Hunk_LowMark();
    int            width, height;
    enum srcformat format;
    byte*          pixels = Image_LoadImage(path, &width, &height, &format);
    if (pixels && relief && format != SRC_RGBA)
    {
        Con_Printf("glove paint: %s is not RGBA as read: no relief\n", path);
        pixels = nullptr;
    }
    // (a relief's heights made its normal map as it uploads: VR_GloveReliefNormals, at every reload too)
    gltexture_t* texture = pixels ? TexMgr_LoadImage(nullptr,
                                                     path,
                                                     width,
                                                     height,
                                                     format,
                                                     pixels,
                                                     path,
                                                     0,
                                                     TEXPREF_MIPMAP | TEXPREF_NOPICMIP | TEXPREF_ALPHA |
                                                         (exact ? TEXPREF_UNCOMPRESSED : TEXPREF_NONE))
                                  : nullptr;
    Hunk_FreeToLowMark(mark);
    if (texture)
    {
        Con_DPrintf("glove paint: %s read (%d x %d)\n", path, width, height);
    }
    return texture;
}

[[nodiscard]] gltexture_t* gloveTexture(int skin, const char* suffix)
{
    const bool relief = !q_strcasecmp(suffix, "glove_height");
    const bool exact  = relief || !q_strcasecmp(suffix, "nails"); // (uncompressed: a normal map; the nails' soft edge)
    for (const int s : {skin, 0})
    {
        char path[MAX_QPATH];
        q_snprintf(path, sizeof(path), "progs/hand_rig_%02d_00_%s", s, suffix);
        gltexture_t* texture = gloveTextureAt(path, relief, exact);
        if (texture || s == 0)
        {
            return texture;
        }
    }
    return nullptr;
}

// Outside the draw loops (VR_PrecacheSkinMasks): the layers freed for a new map or a reload, looked up again when used.
void gloveLayersUpdate(const entity_t* const* own, int count)
{
    if (gloveLayers.world != worldGeneration() || gloveLayers.reload)
    {
        gloveLayers.world  = worldGeneration();
        gloveLayers.reload = false;
        for (int skin = 0; skin < 4; skin++) // (by name: a kept pointer may be stale by now)
        {
            for (const char* suffix : {"glove", "glove_height", "nails"})
            {
                char path[MAX_QPATH];
                q_snprintf(path, sizeof(path), "progs/hand_rig_%02d_00_%s", skin, suffix);
                if (gltexture_t* t = TexMgr_FindTexture(nullptr, path))
                {
                    TexMgr_FreeTexture(t); // (read again from its file when next used: edits show)
                }
            }
        }
        for (const char* path : {cuffPaintPath, cuffHeightPath})
        {
            if (gltexture_t* t = TexMgr_FindTexture(nullptr, path))
            {
                TexMgr_FreeTexture(t);
            }
        }
        for (GloveLayer& l : gloveLayers.skins)
        {
            l = GloveLayer{};
        }
        gloveLayers.cuff = GloveLayer{};
    }
    if (gloveLayers.frees != TexMgr_FreeCount())
    {
        gloveLayers.frees = TexMgr_FreeCount();
        for (GloveLayer& l : gloveLayers.skins)
        {
            l = GloveLayer{};
        }
        gloveLayers.cuff = GloveLayer{};
    }
    for (int i = 0; i < count; i++)
    {
        const entity_t* e = own[i];
        if (!e || !e->model)
        {
            continue;
        }
        if (float glove[4], cuff[4]; !gloveLayers.cuff.looked && view::skinMaskWanted(e) == 2 &&
                                     view::gloveLook(e, glove, cuff) && cuff[0] > 0.f) // a bare forearm's cuff
        {
            gloveLayers.cuff.looked = true;
            gloveLayers.cuff.paint  = gloveTextureAt(cuffPaintPath, false, false);
            gloveLayers.cuff.height = gloveLayers.cuff.paint ? gloveTextureAt(cuffHeightPath, true, true) : nullptr;
        }
        if (view::skinMaskWanted(e) != 1)
        {
            continue;
        }
        GloveLayer& l = gloveLayers.skins[skinMaskSkin(e, 1)];
        if (!l.looked)
        {
            l.looked = true;
            l.paint  = gloveTexture(skinMaskSkin(e, 1), "glove");
            l.height = l.paint ? gloveTexture(skinMaskSkin(e, 1), "glove_height") : nullptr;
        }
        if (float nails[4]; !l.nailsLooked && view::nailLook(e, nails))
        {
            l.nailsLooked = true;
            l.nails       = gloveTexture(skinMaskSkin(e, 1), "nails");
        }
    }
    gloveLayers.frees = TexMgr_FreeCount(); // (what was loaded above freed nothing)
}

// The painted layer for `e` (a hand's, vr_glove_paint on, looked up), or null.
[[nodiscard]] const GloveLayer* gloveLayerOf(const entity_t* e)
{
    if (vr_glove_paint.value <= 0.f || !e->model || gloveLayers.frees != TexMgr_FreeCount() || view::skinMaskWanted(e) != 1)
    {
        return nullptr;
    }
    const GloveLayer& l = gloveLayers.skins[skinMaskSkin(e, 1)];
    return l.looked && l.paint ? &l : nullptr;
}

// The cuff's painted layer for `e` (the body with bare forearms and gloves, vr_glove_paint on, looked up), or null.
[[nodiscard]] const GloveLayer* cuffLayerOf(const entity_t* e)
{
    const GloveLayer& l = gloveLayers.cuff;
    if (vr_glove_paint.value <= 0.f || !e->model || !l.looked || !l.paint || gloveLayers.frees != TexMgr_FreeCount() ||
        view::skinMaskWanted(e) != 2)
    {
        return nullptr;
    }
    float glove[4], cuff[4];
    return view::gloveLook(e, glove, cuff) && cuff[0] > 0.f ? &l : nullptr;
}

} // namespace

// The prewarm's step (VR_NewMap, in the load): no view entity is set up yet, so the textures the first frame's
// VR_PrecacheSkinMasks finds by name are made now: the jointed hands' mask and glove layers (paint, relief, nails) and
// the body's mask, skin 0 (whole hands, no armour: a map's start), after the glove layers' reload for the new map
// (their files read again). They were the first frame's `view skin masks` (17-75 ms), every map for the glove layers.
void VR_PrewarmSkinMasks()
{
    gloveLayersUpdate(nullptr, 0); // (the new map's reload: their old textures freed)
    (void)skinMaskTexture(1, 0);
    (void)skinMaskTexture(2, 0);
    if (gloveTexture(0, "glove")) // (as gloveLayersUpdate looks them up)
    {
        (void)gloveTexture(0, "glove_height");
    }
    if (vr_nails.value > 0.f)
    {
        (void)gloveTexture(0, "nails");
    }
}

// His report 2026-11-15: Classic Quake on and off left the gloves' relief flat. Its vr_alpha_coverage change reloads the
// alpha-tested textures from their files (TexMgr_ReloadAlphaTested), the relief among them: its normals were made only
// in gloveTexture, so the reload uploaded the raw heights (grey, a normal pointing nowhere). Made here, as it uploads.
extern "C" void VR_GloveReliefNormals(const char* name, unsigned char* data, int width, int height)
{
    const bool cuff = data && !q_strcasecmp(name, cuffHeightPath);
    if (!data ||
        (!cuff && (!qvr::strings::startsWith(name, "progs/hand_rig_") || !qvr::strings::endsWith(name, "_glove_height"))))
    {
        return;
    }
    const double t0 = Sys_DoubleTime();
    gloveHeightToNormals(data, width, height, cuff ? cuffTexelsPerMm : gloveTexelsPerMm * (static_cast<float>(width) / 1024.f));
    Con_DPrintf("glove paint: %s's normal map made (%d x %d) in %.1f ms\n", name, width, height, (Sys_DoubleTime() - t0) * 1000.0);
}

void VR_AliasGlovePaint(const entity_t* e, gltexture_t* out[3])
{
    const GloveLayer* l = gloveLayerOf(e);
    l                   = l ? l : cuffLayerOf(e); // (a bare forearm's cuff: the body's)
    out[0]              = l ? l->paint : greytexture;
    out[1]              = l && l->height ? l->height : greytexture;
    gltexture_t* nails  = render::nailMask(e);
    out[2]              = nails ? nails : blacktexture;
}

namespace qvr::render
{

const qmodel_t* sourceModel(const entity_t* e)
{
    if (const qmodel_t* m = ragdoll::sourceModel(e))
    {
        return m;
    }
    return rig2::sourceModel(e);
}

void glovesReload_f()
{
    gloveLayers.reload = true;
    Con_Printf("vr_gloves_reload: the gloves' painted leather (progs/hand_rig_0N_00_glove*) read again at the next frame\n");
}

gltexture_t* nailMask(const entity_t* e)
{
    if (float nails[4];
        !e->model || !view::nailLook(e, nails) || gloveLayers.frees != TexMgr_FreeCount() || view::skinMaskWanted(e) != 1)
    {
        return nullptr;
    }
    const GloveLayer& l = gloveLayers.skins[skinMaskSkin(e, 1)];
    return l.nailsLooked ? l.nails : nullptr;
}

int glovePaintFlags(const entity_t* e)
{
    const GloveLayer* l = gloveLayerOf(e);
    return l ? (l->height ? 2 : 1) : 0;
}

int cuffPaintFlags(const entity_t* e)
{
    const GloveLayer* l = cuffLayerOf(e);
    return l ? (l->height ? 2 : 1) : 0;
}

} // namespace qvr::render
