// vr_glsl_alias.h -- Quake VR's GLSL, the model (alias) shaders' pieces: dents, skinning, wound paint, light, glow:
// part of vr_glsl.h (included there, in this order; macros only, spliced into gl_shaders.h's shaders by name).

#pragma once

// the recoil steadied (ZeroBlend), the poses' occlusion
// flesh dents (vr/vr_dents.cpp): a body's dents, 3 rows each from its instance's Dent.x: the centre in the model's rest
// pose (units) and the radius; the struck surface's rest normal and the depth; a blade's long axis and how drawn out
// along it (1 round). Each pushes in as a smooth bowl (1 - t^2)^2 (t its distance in radii, squashed along the axis),
// only where the surface faces its own (an arm lying on the chest in the rest pose isn't dented with it); the deepest
// counts. Read by the alias vertex shader (the vertices pushed in) and fragment shader (the crater, its bowl's light).
#define QVR_DENT_FUNCTIONS "" // Quake/shaders/alias/dents.glsl

// flesh dents (vr/vr_dents.cpp): each vertex measured in the rest pose (a .mdl's pose 0 in units; a skeletal model's
// bind pose: a ragdoll's is that same pose 0) and pushed in along its normal as drawn, after every pose, smoothing,
// rebuild and kick: the dents go with the body however it moves. Times the vertex's flesh (its model's table, from the
// body's header row before its dents: 0 a weapon, never dented or painted; out_restnor.w for the fragment shader).
#define QVR_ALIAS_VS_DENTS "" // in the files of the texts that name it

#define QVR_ALIAS_VS_FUNCTIONS "" // Quake/shaders/alias/vertex_functions.glsl

// r_lerpmodels 3 (vr/vr_animsmooth.cpp): the vertex along a spline through four poses (the lerp's two, the one before and
// the one expected after: weights SmoothW, all on one pose at a pose itself), plus its bone's swing (a rigged monster's:
// limbs keep their length mid-frame); the normal along the same spline, given to both poses for the shading after.
#define QVR_ALIAS_VS_SMOOTH "" // in the files of the texts that name it

// the alias vertex shader's Quake VR outputs
#define QVR_ALIAS_VS_OUTPUTS "" // in the files of the texts that name it

// which side's wound mask a vertex reads (vr/vr_wounds.cpp): your body's arms and legs share their skin's texels,
// mirrored, so its mask is two layers, the left side's (with the middle's) and the right side's; a vertex's side is its
// heaviest bone's (InstanceData's WoundSide.xy: the right side's bones). A triangle's corners are all on one side.
#define QVR_ALIAS_VS_WOUNDSIDE "" // in the files of the texts that name it

// the retro textures' set of a vertex (vr/vr_retro.h): the instance's; your body's (RetroPart set) the first of its
// parts' sets (Hands, Arms, Torso, Legs) plus its heaviest bone's part (2 bits: RetroPart.xy the low, .zw the high).
#define QVR_ALIAS_VS_RETRO "" // in the files of the texts that name it

// C4y (QUEST_OPTIMISATIONS.md 6ze): the models' plain forms lit at their vertices (QVR_APLAIN_VLIGHT,
// vr_gl_alias_vlight; the ES profile only, with no shadows or dynamic occlusion; retro lighting keeps its levels, not
// its blocks): the model's own light times its ambient cube and its occlusion, plus the dynamic lights (the plain
// loop's falloff and angle, every light tested by its reach; no sheen), worked out per vertex as Quake lit its models,
// not per pixel. A probe (vr_gl_alias_vlight 0): the early-return probes put ~1.8 ms of a fight's 3.3 ms of the models'
// shading in the per-pixel light, but this cut gained nothing (the same 8.37 ms with every solid model plain). The
// declarations (after the instance buffer).
#define QVR_ALIAS_VS_VLIGHT_DECL "" // in the files of the texts that name it

// ... and the light (in main, once out_color and out_vao are set): ModelAmbient's cube (no bumps in these forms), the
// occlusion, the dynamic lights (QVR_ALIAS_FS_LIGHT reads it as the whole light)
#define QVR_ALIAS_VS_VLIGHT "" // in the files of the texts that name it

// the model's light direction and shade (vr_model_light_parity), its outputs
#define QVR_ALIAS_VS_SHADE "" // in the files of the texts that name it

// wounds painted on models (vr/vr_wounds.cpp)
#define QVR_WOUND_PAINT_FS "" // in the files of the texts that name it

// the frame data, lights and functions the alias fragment shader uses
#define QVR_ALIAS_FS_HEADER "" // in the files of the texts that name it

// the alias fragment shader's Quake VR inputs
#define QVR_ALIAS_FS_INPUTS "" // in the files of the texts that name it

// per-pixel lights, normal maps, ambient, wounds, morphs
#define QVR_ALIAS_FS_FUNCTIONS "" // Quake/shaders/alias/functions.glsl

// a jointed hand on a bare forearm (vr/vr_view.cpp skinTint: SkinTint.w < 0): its end inside the arm (bind x below
// SkinTintRange.x) folded onto the wrist's middle line (SkinTintRange.yz), a cone within the arm however the wrist
// bends, never through its skin
#define QVR_ALIAS_VS_HANDFOLD "" // in the files of the texts that name it

// the wrist's shared look (armseams; vr/vr_view.cpp skinTint): a bare forearm's skin block's rows towards the wrist
// (SkinTint.w > 0: SkinTintRange x below this u, from v y to v z, below v w) turn into SkinTint's colour, the hand's
// clean skin round its wrist, all of it over the lip on the base of the hand; its jointed hand (SkinTint.w < 0) fades
// out of the same colour by its rest pose's x (in_stump.xyz: QVR_ALIAS_VS_WOUNDSIDE sets it; from SkinTintRange.w, all of it, to
// -w - 1 further, none: every island alike, the thumb's base too), so that the two are alike wherever either shows
// (the hand pokes out through the lip here and there as the wrist bends) and no edge shows where the lip ends.
// seamFlat: how much of it (the skin's relief fades with it: QVR_ALIAS_FS_LIGHT; a glove's leather does not: its
// painted layer on the cuff is the hand's own leather carried on, armseams2)
#define QVR_ALIAS_FS_SKINTINT "" // in the files of the texts that name it

// The ES lite form (GL_AliasLiteDefines, C4j; QUEST_OPTIMISATIONS.md 6q): retro lighting (vr_retrolight 0: its frame data all
// 0, so RetroLight[5].z 0) taken out of main() as constants, as the world's QVR_WORLD_FS_LITE; after every function.
#define QVR_ALIAS_FS_LITE "" // in the files of the texts that name it

// The models' plain form (glprogs.alias_plain, C4k; QUEST_OPTIMISATIONS.md 6r): a batch whose every instance leaves a
// feature off (vr_render.cpp VR_AliasPlainNeeds: its instance data's switch 0) is drawn by a program without that
// feature's code, as the lite form does for the settings; Adreno pays for an untaken branch's registers. Each
// QVR_APLAIN_* one feature: NOSKIN skin tone, gloves, nails, glove shells, forearm tint; NOGLOW hot blades and barrels,
// power-up and force grab glows; NOWOUNDS painted wounds and the wet coat; NODENTS flesh dents; NOSTUMP stumps; NOBUMP
// the normal map; NOMORPH morphs; NORIM rim light and reflections. Probes only (vr_gl_alias_plain_mask): NOAO the
// dynamic occlusion, NODLIGHTS the dynamic lights.
#define QVR_ALIAS_FS_PLAIN "" // in the files of the texts that name it

// an armed humanoid's recolour by the weapon it spawned with (vr/vr_humlook.cpp, quakevr/humlook.txt): its skin's mask
// (2 bits a Quake texel: 0 left, 1 clothes, 2 pack; built from the skin's palette rows and our painted texels) and the
// dye that keeps the texel's shading: its luminance in the row's colour (pure: a red stays red, never pink), or its own
// colour times the row's (tint), by the row's strength
#define QVR_ALIAS_FS_RECOLOR_FUNCTIONS "" // in the files of the texts that name it

// the skin's masked texels dyed (Recolor: vr/vr_humlook.cpp instanceRows; [3].x 0: none); [3].w the mask shown (the
// Texture Studio's overlay: clothes green, pack blue, the rest dark red)
#define QVR_ALIAS_FS_RECOLOR "" // in the files of the texts that name it

// parallax occlusion mapping on the skin's heights (none in the ES lite form without parallax: every in_pdepth 0)
#define QVR_ALIAS_FS_PARALLAX "" // in the files of the texts that name it

// wounds, normal maps, occlusion, the model's light
#define QVR_ALIAS_FS_LIGHT "" // Quake/shaders/alias/light.glsl

// fullbrights, wounds' glow, force grab's glow, morphs
#define QVR_ALIAS_FS_GLOW "" // in the files of the texts that name it
