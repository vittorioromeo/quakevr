// pixel depth offset (vr_parallax_depth_write, Parallax2.w): in the programs made with PDO 1 (the opaque world's
// glprogs.world_pdo and its pre-pass glprogs.world_depth_pdo, used only while it is on: a shader that writes
// gl_FragDepth writes it for every pixel, and under foveated rendering's coarse shading one value for each block of
// pixels, so the others keep the fixed-function depth), QVR_PDO is 1 and the shader writes gl_FragDepth on every
// path: the surface's own (gl_FragCoord.z), or a parallax hit's (ParallaxFragDepth): further, or nearer where
// the world's ParallaxPlane raises the relief over the surface, so depth_any (it was depth_less with reversed depth,
// depth_greater without, before the plane, round 22). The driver measured here (NVIDIA, 2026-10) shades every fragment
// of such a shader either way (depth_any, less and greater timed alike): the cost of vr_parallax_depth_write (archive/ROUND21.md).
// Declaring the depth never nearer (depth_less/depth_greater) where nothing is raised was tried in round 22 and removed:
// this NVIDIA driver shaded the same fragments either way (vr_world_fragments; archive/ROUND22.md, "Conservative depth for the
// parallax depth write", and "Removed perf attempts"). What it costs now: only the textures with relief, nearer than
// the parallax's reach, are drawn by these programs (r_world.c R_DrawSolidSplit; "Parallax depth write's cost").
#ifndef PDO
	#define PDO 0
#endif
#if PDO
	#define QVR_PDO 1
	#ifndef GL_ES // (ES: no layout on gl_FragDepth; depth_any is its default)
	layout(depth_any) out float gl_FragDepth;
	#endif
#else
	#define QVR_PDO 0
#endif
