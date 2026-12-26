/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
Copyright (C) 2010-2014 QuakeSpasm developers

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/

////////////////////////////////////////////////////////////////
//
// Compile-time options
//
////////////////////////////////////////////////////////////////

#define LINEAR_SPACE_OIT			0
#define SHOW_ACTIVE_LIGHT_CLUSTERS	0
#define SHOW_WORLD_NORMALS			0

#include "vr/vr_glsl.h" // QVR: Quake VR's GLSL, spliced into the shaders below by name

////////////////////////////////////////////////////////////////
//
// GUI
//
////////////////////////////////////////////////////////////////

// QVR BEGIN: the texts are in Quake/shaders, by its moved.txt
static const char gui_vertex_shader[] = ""; // Quake/shaders/common/gui.vert

////////////////////////////////////////////////////////////////

// QVR: MenuRecolor (vr/vr_menubrand.cpp): while the menus draw, their browns, tans, oranges
// and yellows (Oklab hues 40 to 115 degrees, fading out to 10 and 150) have their hue turned towards a target hue,
// in Oklab's lightness, chroma and hue: the lightness kept as it is (highlights stay bright, shadows dark, the
// contrast the same), the chroma times z (less only where the target's hue has no such colour in sRGB). Greys stay
// grey; blues, purples and greens stay as they are; colours near the target hardly move.
static const char gui_fragment_shader[] = ""; // Quake/shaders/common/gui.frag

////////////////////////////////////////////////////////////////
//
// View blend
//
////////////////////////////////////////////////////////////////

static const char viewblend_vertex_shader[] = ""; // Quake/shaders/post/viewblend.vert

////////////////////////////////////////////////////////////////

static const char viewblend_fragment_shader[] = ""; // Quake/shaders/post/viewblend.frag

////////////////////////////////////////////////////////////////
//
// View warp/scale
//
////////////////////////////////////////////////////////////////

static const char warpscale_vertex_shader[] = ""; // Quake/shaders/post/warpscale.vert

////////////////////////////////////////////////////////////////

static const char warpscale_fragment_shader[] = ""; // Quake/shaders/post/warpscale.frag

////////////////////////////////////////////////////////////////
//
// Postprocess (dithering, palettization, gamma/contrast)
//
////////////////////////////////////////////////////////////////

#define PALETTE_BUFFER "" // Quake/shaders/common/palette.glsl

////////////////////////////////////////////////////////////////

#define NOISE_FUNCTIONS "" // Quake/shaders/common/noise.glsl

////////////////////////////////////////////////////////////////

static const char postprocess_vertex_shader[] = ""; // Quake/shaders/post/postprocess.vert

////////////////////////////////////////////////////////////////

static const char postprocess_fragment_shader[] = ""; // Quake/shaders/post/postprocess.frag

////////////////////////////////////////////////////////////////
//
// Common shader snippets
//
////////////////////////////////////////////////////////////////

#define FRAMEDATA_BUFFER "" // Quake/shaders/common/framedata.glsl

////////////////////////////////////////////////////////////////

#define LIGHT_BUFFER "" // Quake/shaders/lighting/lights.glsl

////////////////////////////////////////////////////////////////

#define LIGHT_CLUSTER_IMAGE(mode) "" // Quake/shaders/lighting/cluster_image.glsl

////////////////////////////////////////////////////////////////

#define DRAW_ELEMENTS_INDIRECT_COMMAND "" // Quake/shaders/common/draw_command.glsl

////////////////////////////////////////////////////////////////

#define WORLD_DRAW_BUFFER "" // in the files of the texts that name it

////////////////////////////////////////////////////////////////

#define WORLD_CALLDATA_BUFFER "" // Quake/shaders/world/calls.glsl

////////////////////////////////////////////////////////////////

#define WORLD_INSTANCEDATA_BUFFER "" // Quake/shaders/world/instances.glsl

////////////////////////////////////////////////////////////////

#define WORLD_VERTEX_BUFFER "" // Quake/shaders/world/vertex.glsl

////////////////////////////////////////////////////////////////

#define BINDLESS_VERTEX_HEADER "" // Quake/shaders/world/bindless.glsl

////////////////////////////////////////////////////////////////

#define OIT_OUTPUT(output_name) "" // Quake/shaders/common/oit_output.glsl

////////////////////////////////////////////////////////////////
//
// World
//
////////////////////////////////////////////////////////////////

static const char world_vertex_shader[] = ""; // Quake/shaders/world/world.vert

////////////////////////////////////////////////////////////////

// QVR: the opaque world's depth pre-pass with pixel depth offset (vr_parallax_depth_write; r_world.c): each pixel's
// depth as far as its parallax hit can be (QVR_WORLD_DEPTH_FS_MAIN)
static const char world_depth_fragment_shader[] = ""; // Quake/shaders/world/depth.frag

// QVR: the opaque world's depth pre-pass while the carved world has boxes (glprogs.world_depth_holes,
// r_world.c; vr/vr_geomod_draw.cpp): the vertex-only glprogs.world_depth kept for when none are (its depthonly form is
// the bound path's fast one, r_world_arrays.c) -- the pre-pass must discard the world's own fragments in a box too,
// else their depth keeps the crater occluded. No gl_FragDepth of its own (the vertex shader's depths, as the vertex-only pass
// gave: the invariant depth matching holds); the one output is written and masked off (the pre-pass draws with the
// colour mask off, r_world.c).
static const char world_depth_holes_fragment_shader[] = ""; // Quake/shaders/world/depth_holes.frag

static const char world_fragment_shader[] = ""; // Quake/shaders/world/world.frag

////////////////////////////////////////////////////////////////
//
// Water
//
////////////////////////////////////////////////////////////////

static const char water_vertex_shader[] = ""; // Quake/shaders/world/water.vert

////////////////////////////////////////////////////////////////

static const char water_fragment_shader[] = ""; // Quake/shaders/world/water.frag

////////////////////////////////////////////////////////////////
//
// Sky stencil mark
//
////////////////////////////////////////////////////////////////

static const char skystencil_vertex_shader[] = ""; // Quake/shaders/sky/stencil.vert

////////////////////////////////////////////////////////////////
//
// Sky layers
//
////////////////////////////////////////////////////////////////

static const char sky_layers_vertex_shader[] = ""; // Quake/shaders/sky/layers.vert

////////////////////////////////////////////////////////////////

static const char sky_layers_fragment_shader[] = ""; // Quake/shaders/sky/layers.frag

////////////////////////////////////////////////////////////////
//
// Skybox cubemap
//
////////////////////////////////////////////////////////////////

static const char sky_cubemap_vertex_shader[] = ""; // Quake/shaders/sky/cubemap.vert

////////////////////////////////////////////////////////////////

static const char sky_cubemap_fragment_shader[] = ""; // Quake/shaders/sky/cubemap.frag

////////////////////////////////////////////////////////////////
//
// Skybox side
//
////////////////////////////////////////////////////////////////

static const char sky_boxside_vertex_shader[] = ""; // Quake/shaders/sky/boxside.vert

////////////////////////////////////////////////////////////////

static const char sky_boxside_fragment_shader[] = ""; // Quake/shaders/sky/boxside.frag

////////////////////////////////////////////////////////////////
//
// Alias models
//
////////////////////////////////////////////////////////////////

#define ALIAS_INSTANCE_BUFFER "" // Quake/shaders/alias/instances.glsl

////////////////////////////////////////////////////////////////

static const char alias_vertex_shader[] = ""; // Quake/shaders/alias/alias.vert

////////////////////////////////////////////////////////////////

// QVR: wounds painted on models (vr/vr_wounds.cpp)
static const char wound_paint_fragment_shader[] = ""; // Quake/shaders/alias/wound_paint.frag

static const char wound_paint_box_vertex_shader[] = ""; // Quake/shaders/alias/wound_paint_box.vert

////////////////////////////////////////////////////////////////

static const char alias_fragment_shader[] = ""; // Quake/shaders/alias/alias.frag

////////////////////////////////////////////////////////////////
//
// Sprites
//
////////////////////////////////////////////////////////////////

static const char sprites_vertex_shader[] = ""; // Quake/shaders/alias/sprites.vert

////////////////////////////////////////////////////////////////

static const char sprites_fragment_shader[] = ""; // Quake/shaders/alias/sprites.frag

////////////////////////////////////////////////////////////////
//
// Particles
//
////////////////////////////////////////////////////////////////

static const char particles_vertex_shader[] = ""; // Quake/shaders/particles/engine.vert

////////////////////////////////////////////////////////////////

static const char particles_fragment_shader[] = ""; // Quake/shaders/particles/engine.frag

////////////////////////////////////////////////////////////////
//
// Debug 3D
//
////////////////////////////////////////////////////////////////

static const char debug3d_vertex_shader[] = ""; // Quake/shaders/common/debug3d.vert

////////////////////////////////////////////////////////////////

static const char debug3d_fragment_shader[] = ""; // Quake/shaders/common/debug3d.frag

// QVR: the ambient effects' cobwebs and flies (vr/vr_amb_webs.cpp, vr/vr_amb_flies.cpp; ambwebs)
// Vertices built on the CPU each frame (a web's small grid, a fly's speck): world position, a uv in the 256 x 64
// atlas, the light on it (rgb, 0.5: Quake's full light) and its alpha; blended, fogged, toned as the scene.
// burnall: a burning web's vertices carry the seconds since the fire's front passed them (in_fire; under 0: still to
// come, far under: nothing burns), and its threads burn as the grass's blades do (QvrFireClock, QvrFireLight): the
// front uneven by patch and by texel, each texel of thread catching at its own moment, bright as the fire's line
// crosses it and gone behind it, a few left as embers that fall and die out.
static const char ambwebs_vertex_shader[] = ""; // Quake/shaders/ambient/webs.vert

static const char ambwebs_fragment_shader[] = ""; // Quake/shaders/ambient/webs.frag

// QVR: letters cut into signs (vr/vr_carvedtext.cpp): their squares on the surface, multiplying what is drawn there
static const char carvedtext_vertex_shader[] = ""; // Quake/shaders/ambient/carvedtext.vert

static const char carvedtext_fragment_shader[] = ""; // Quake/shaders/ambient/carvedtext.frag

// QVR: procedural 3D grass (vr/vr_grass.cpp)
////////////////////////////////////////////////////////////////
//
// QVR: Procedural 3D Grass (vr/vr_grass.cpp)
//
////////////////////////////////////////////////////////////////

// The grass's uniform block (vr_grass.cpp GrassUbo), in both stages.
#define GRASS_UBO "" // Quake/shaders/ambient/grass.glsl

// The far grass (vr_grass.cpp, "Far grass"): a blade's size at `dist` (0: not there), from its rank (0..1, in its seed:
// seedWithRank): past GrassThin.x fewer and fewer ranks stand, each blade shrinking into the ground at its own
// distance, always the same one; `wide`: how much wider the ones left are, to cover the ground as the near ones do. The
// last of them end one by one too, over the outer fifth of the reach.
#define GRASS_THIN_GLSL "" // Quake/shaders/ambient/grass_thin.glsl

static const char grass_vertex_shader[] = ""; // Quake/shaders/ambient/grass.vert

// grassshade: contact shading (vr_grass_contact, a cheap fake beside the flashlight's grass shadows): a soft dark disc
// on the floor round each land blade's root, multiplied over the floor; the discs overlap, so dense grass darkens the
// floor more. vr_grass.cpp drawContact (GLS_BLEND_MULTIPLY, no depth write), the blades' own instanced attributes.
static const char grass_contact_vertex_shader[] = ""; // Quake/shaders/ambient/grass_contact.vert

static const char grass_contact_fragment_shader[] = ""; // Quake/shaders/ambient/grass_contact.frag

static const char grass_fragment_shader[] = ""; // Quake/shaders/ambient/grass.frag
////////////////////////////////////////////////////////////////
//
// ambmoss: hanging moss and roots under ledges, ceilings, arch lips and beams (vr/vr_amb_moss.cpp)
//
////////////////////////////////////////////////////////////////

#define MOSS_MAX_PUSHERS 24
#define MOSS_MAX_DLIGHTS 8

#define MOSS_UBO "" // Quake/shaders/ambient/moss.glsl

static const char moss_vertex_shader[] = ""; // Quake/shaders/ambient/moss.vert

static const char moss_fragment_shader[] = ""; // Quake/shaders/ambient/moss.frag

// QVR: ambient light shafts and dust motes (vr/vr_amb_shafts.cpp, vr/vr_amb_motes.cpp; ambshafts): drawn in
// each eye's translucent pass (the frame data's ViewProj and EyePos); multiview twins made and checked.
static const char amb_shafts_vertex_shader[] = ""; // Quake/shaders/ambient/shafts.vert

// The shafts' dust (amb_shafts, amb_sunvol): a 3D hash and its value noise.
#define AMB_NOISE_GLSL "" // Quake/shaders/ambient/noise.glsl

static const char amb_shafts_fragment_shader[] = ""; // Quake/shaders/ambient/shafts.frag

// shafts3: the sky's shafts as a baked sun volume (vr/vr_amb_sunvol.cpp), one full-screen ray march an eye: the view ray
// from the eye to the opaque scene (its distances, half size), clipped to the volume's box, sampled in dithered steps.
static const char amb_sunvol_vertex_shader[] = ""; // Quake/shaders/ambient/sunvol.vert

// questcrash: SUNVOL_FETCH (the ES profile's eyes drawn straight into their swapchain: a depth renderbuffer, no scene
// distances) reads the scene's depth where the pixel is, in the tile (GL_ARM_shader_framebuffer_fetch_depth_stencil).
static const char amb_sunvol_fragment_shader[] = ""; // Quake/shaders/ambient/sunvol.frag

// QVR: half-resolution sun volume additive composite (vr/vr_amb_sunvol.cpp)
static const char amb_sunvol_composite_vertex_shader[] = ""; // Quake/shaders/ambient/sunvol_composite.vert

static const char amb_sunvol_composite_fragment_shader[] = ""; // Quake/shaders/ambient/sunvol_composite.frag

static const char amb_motes_vertex_shader[] = ""; // Quake/shaders/ambient/motes.vert

static const char amb_motes_fragment_shader[] = ""; // Quake/shaders/ambient/motes.frag

// QVR: the rain (vr/vr_rain.cpp): drawn per eye in the translucent pass, as the dust motes
static const char rain_vertex_shader[] = ""; // Quake/shaders/ambient/rain.vert

static const char rain_fragment_shader[] = ""; // Quake/shaders/ambient/rain.frag

////////////////////////////////////////////////////////////////
//
// OIT resolve
//
////////////////////////////////////////////////////////////////

static const char oit_resove_vertex_shader[] = ""; // Quake/shaders/post/oit_resolve.vert

static const char oit_resove_fragment_shader[] = ""; // Quake/shaders/post/oit_resolve.frag

////////////////////////////////////////////////////////////////
//
// COMPUTE SHADERS
//
////////////////////////////////////////////////////////////////
//
// Clear indirect draws
//
////////////////////////////////////////////////////////////////

static const char clear_indirect_compute_shader[] = ""; // Quake/shaders/world/clear_indirect.comp

////////////////////////////////////////////////////////////////
//
// Gather indirect draws
//
////////////////////////////////////////////////////////////////

static const char gather_indirect_compute_shader[] = ""; // Quake/shaders/world/gather_indirect.comp

// QVR: the bound path's array twins (vr/vr_worldarrays.cpp): the calls drawn as one, their gathered indices copied
////////////////////////////////////////////////////////////////
//
// QVR: the bound path's array twins (vr/vr_worldarrays.cpp): the calls drawn as one, their gathered indices copied
// one after another (a workgroup a call, in their order), each group's draw command written by its last
//
////////////////////////////////////////////////////////////////

static const char world_arrays_merge_compute_shader[] = ""; // Quake/shaders/world/arrays_merge.comp


////////////////////////////////////////////////////////////////
//
// Cull/mark: leaf vis/frustum culling, surface backface culling,
// index buffer + draw indirect buffer updates
//
////////////////////////////////////////////////////////////////

static const char cull_mark_compute_shader[] = ""; // Quake/shaders/world/cull_mark.comp

////////////////////////////////////////////////////////////////
//
// Light clustering
//
////////////////////////////////////////////////////////////////

static const char cluster_lights_compute_shader[] = ""; // Quake/shaders/lighting/clusters.comp

////////////////////////////////////////////////////////////////
//
// Palette initialization
//
////////////////////////////////////////////////////////////////

static const char palette_init_compute_shader[] = ""; // Quake/shaders/post/palette_init.comp

////////////////////////////////////////////////////////////////
//
// Palette postprocess (color blending, gamma, contrast)
//
////////////////////////////////////////////////////////////////

static const char palette_postprocess_compute_shader[] = ""; // Quake/shaders/post/palette_postprocess.comp
// QVR END
