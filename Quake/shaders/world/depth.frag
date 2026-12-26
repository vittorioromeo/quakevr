// the opaque world's depth pre-pass with pixel depth offset (vr_parallax_depth_write; r_world.c): each pixel's
// depth as far as its parallax hit can be (QVR_WORLD_DEPTH_FS_MAIN)
#include "common/framedata.glsl"
#include "world/calls.glsl"
#include "world/holes.glsl" // the carved world's boxes (vr/vr_geomod_draw.cpp): the discard in QVR_WORLD_DEPTH_FS_MAIN
#include "common/parallax.glsl"
#include "common/parallax_depth_out.glsl" // PDO 1

layout(location=7) flat in uint in_flags;
layout(location=0) in vec3 in_pos;
layout(location=15, component=3) flat in float in_pdepth;

// the opaque world's depth pre-pass with pixel depth offset (glprogs.world_depth_pdo, r_world.c): the shading pass
// then passes only where its depth is as far as the pre-pass's or nearer, so the pre-pass writes how far the
// parallax mapping's hits can be at most (ParallaxReach, a little more; the shading pass's hit is never further), not
// the walk itself; the surface's own depth where there is no parallax. Pixels whose hit is nearer than that bound
// shade again under nearer surfaces there (a few units), and the shading pass writes the hits' real depth.
void main()
{
#include "world/holes_discard.glsl"
	gl_FragDepth = QVR_FRAGCOORD.z;
	if (in_pdepth > 0. && Parallax2.w > 0.)
	{
		vec3 dpdx = dFdx(in_pos), dpdy = QVR_DFDY(in_pos); // the shading pass's normal and ray (ParallaxUV's)
		vec3 n = normalize(cross(dpdx, dpdy));
		n = dot(n, EyePos - in_pos) < 0. ? -n : n;
		vec3 ray = in_pos - EyePos;
		float dist = length(ray);
		ray /= max(dist, 1e-3);
		float reach = ParallaxReach(dist, -dot(ray, n), in_pdepth); // (also with ParallaxPlane: its texture's cap unknown here)
		if (reach > 0.)
			gl_FragDepth = ParallaxFragDepth(ViewProj, in_pos, ray, reach * 1.01 + 0.01,
				(in_flags & CF_USE_POLYGON_OFFSET) != 0u);
	}
}
