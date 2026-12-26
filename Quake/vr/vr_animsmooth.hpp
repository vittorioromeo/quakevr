// vr_animsmooth.hpp -- smoother monster animations (r_lerpmodels 3): see vr_animsmooth.cpp. The renderer's side is
// vr_api_render.h's VR_AnimSmooth, VR_AnimSmoothBuffers and VR_AnimSmoothPinned.

#pragma once

#include <glm/fwd.hpp>
#include "Zancle/Container/Vector.hpp"

struct entity_s;
struct qmodel_s; // (declared here, at global scope: an elaborated `struct qmodel_s*` below would name a new type in
                 // the namespace in a file that doesn't include gl_model.h first, a no-PCH build: check_nopch.sh)

namespace qvr::animsmooth
{

// vr_anim_smooth_pin, vr_anim_smooth_info, vr_anim_smooth_check, vr_anim_smooth_trace (Debug > Reports).
void registerCommands();
void registerDiagCommands(); // (vr_animsmooth_diag.cpp)

// Whether `e`'s model is drawn through its rig's bones (an alias model with a ragdoll rig that fits it): its hit
// reactions are its bones' (vr_hitreact.cpp), else its whole model's tilt.
[[nodiscard]] bool rigged(const entity_s* e);

// The map's load (VR_NewMap's prewarm): each precached Quake model's frame links and rig data made
// now, as its first smooth draw would (6-27 ms a model, in the frame it first came into view or into a shadow map; kept
// for the session: archive/ROUND22.md "Frame spikes").
void prepare();
// ... for a model list (MAX_MODELS, from 1, ending at a null): a dedicated server's (sv.models: hitmodel::afterLoad),
// whose hit model draws the shape (serverPoints) with no client to have prepared them.
void prepareModels(struct qmodel_s* const* models);

// r_lerpmodels 3 for an entity drawn on its bones elsewhere (the live grunts and enforcers: vr_rig2_game.cpp): the
// spline's four poses and its weights for its lerp (pose1 -> pose2 at blend), as its own drawing would take them.
// False: no spline now (another r_lerpmodels, at a pose itself): Quake's blend.
bool splineOf(const entity_s* e, const void* aliashdr, int pose1, int pose2, float blend, int poses[4], float w[4], float rot[3]);

// Client entity `e`'s .mdl vertices `verts` as the shader draws them at its lerp pose1 -> pose2 (blend:
// R_SetupAliasFrame's, VR_AliasLerpNow): the spline through its four poses, its limbs' swing, its rebuild from its
// skeleton (the renderer's own rows for it this frame: made here if the draw has not yet, and the draw then reuses
// them), on the dequantised poses, in the poses' byte units (times the header's scale plus scale_origin: model units).
// Not a hit reaction's kick (RigKick). The beasts' armour (hitmodel::drawnVertexPoints with a client lerp;
// archive/ROUND26.md "armourrebuild"). False: not a Quake .mdl, a pose or a vertex out of range.
// `once`: the .mdl itself is not drawn now (an armed humanoid's: drawn on its authored rig): where no rows are at hand
// only those the vertices need are made, and not kept.
bool drawnPoints(const entity_s* e, int pose1, int pose2, float blend, const int* verts, int n, glm::vec3* out, bool once = false);

// The server's lerp of a monster (hitmodel's track: the client's lerp copied, vr_hitmodel.cpp): pose1 -> pose2 at `blend`
// over `span1` seconds, the lerp before it from `pose0` over `span0` (-1 / 0: none, as R_AnimHistoryPush decides).
struct ServerLerp
{
    int   pose0{-1}, pose1{0}, pose2{0};
    float blend{0.f};
    float span0{0.f}, span1{0.1f};
};
// drawnPoints for the server (the hit model: shots, the beasts' armour on the server, the debris' start; archive/ROUND26.md
// "drawnhits"): every .mdl vertex of `model` (n: its numverts) at that lerp, drawn as this machine's settings draw it (the
// spline, the swing, the rebuild), from the model and the server's own state alone: the spline's key after by the frames'
// names (not what a client learnt), no kick. Byte units, as drawnPoints. False: drawn as Quake's blend of the stored bytes
// (no spline nor rebuild now, not a Quake .mdl, a pose out of range): `out` untouched. `verts` given: only those n
// vertices (the .mdl's order), the same values bit for bit (hitmodel::drawnVertexPoints: 3 anchors, not the whole body).
bool serverPoints(struct qmodel_s* model, const ServerLerp& lerp, glm::vec3* out, int n, const int* verts = nullptr);
// (hitbox9) A box sure to hold every vertex serverPoints makes at that lerp (byte units, as its points), from the bones'
// rows and the poses' boxes alone, not the vertices: the poses' boxes blended by the spline's weights (interval
// arithmetic: a negative weight takes the other side), plus the swing's rows over each bone's range of rest places times
// the most swing share (or none), its hull with the rebuild's rows over each bone's range of rebuild places (the mix's
// share 0..1). True: serverPoints would return true too, and its rows are kept: the next serverPoints of this lerp (all
// its vertices) makes only the vertices. False: no box (serverPoints would draw Quake's blend, or a share past 0..1).
bool serverBox(struct qmodel_s* model, const ServerLerp& lerp, glm::vec3& lo, glm::vec3& hi);
// How many times any model's rebuild data was made (a model's first use, a rig edited): with the settings
// (cvar_changes) all that serverPoints and serverBox read beside the model and the lerp: the same, the same points.
[[nodiscard]] unsigned serverMakings();

// vr_drawnlerp_watch: `e`'s shader inputs kept from each frame's first draw of it (VR_AnimSmooth: its poses, weights,
// rows, a kick's), null none; capturedPoints replays that draw on the CPU for its vertices `verts` (byte units, as
// drawnPoints) if it was drawn at client time `time`.
void captureDraws(const entity_s* e);
bool capturedPoints(double time, const int* verts, int n, glm::vec3* out);
// The swing rows of the batch being filled (vr_alias_rows_hash).
[[nodiscard]] const za::Vector<glm::vec4>& batchSwings();

} // namespace qvr::animsmooth
