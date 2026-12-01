// vr_render.hpp -- Quake VR additions to Ironwail's alias model rendering.

#pragma once

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "render.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "vr_view.hpp"

namespace qvr::render
{

// The model matrix of a view entity as the renderer builds it (entity transform, mirroring,
// per-model weapon scaling), with `extra` offsets inserted after mirroring; used to locate
// anchor vertices consistently with what is drawn.
void anchorMatrix(const view::ViewEntity& ve, const glm::vec3& extra, float out[16]);

// The same for any alias entity (a weapon lying in the world: its networked scale and offset too), drawn mirrored
// or not, at `scale` (ENTSCALE_*).
void entityMatrix(const entity_t& e, bool mirrored, int scale, const glm::vec3& extra, float out[16]);

// Where an entity is drawn now, and turned how: a stepping monster's place and angles along its move (r_lerpmove, as
// R_SetupEntityTransform draws it), not the last message's (e.origin, which jumps 10-15 units a step as it runs).
void drawnPlace(const entity_t& e, glm::vec3& origin, glm::vec3& angles);

// entityMatrix (not mirrored, no extra) at the place drawnPlace gives.
void drawnEntityMatrix(const entity_t& e, int scale, float out[16]);

// The .mdl an entity is drawn in place of now as a skeletal copy of it (a ragdoll's "<model>#rag", the Rig Studio's
// subject on the authored rig "<model>#rig2"), else nullptr: what it is shaded as, the live monster's look (its
// occlusion group and occluder: vr_ao.cpp). The copies' names: modelmeta::sourceName.
[[nodiscard]] const qmodel_t* sourceModel(const entity_t* e);

// The gloves' painted leather (vr_glove_paint, vr_render.cpp): read again from its files (vr_gloves_reload); and what a
// hand has of it (0 none, 1 its detail and wear, 2 its relief too: added to its instance's Glove.w times 4).
void              glovesReload_f();
[[nodiscard]] int glovePaintFlags(const entity_t* e);
// The same for the body's bare forearms' cuff (its own painted layer, vrbody_cuff_glove*: armseams2).
[[nodiscard]] int cuffPaintFlags(const entity_t* e);
// A jointed hand's painted nails' mask (vr_nails on, looked up: make_nail_mask.py), or null (none drawn).
[[nodiscard]] gltexture_t* nailMask(const entity_t* e);
// VR_PrecacheSkinMasks' for `ents` (outside the draw loops): your hands and body, and other players' (vr_mpavatar.cpp).
void precacheSkinMasks(entity_t* const* ents, int count);

} // namespace qvr::render
