// parallax occlusion mapping (vr_parallax): the texture coordinates where the ray from the eye through this
// pixel (ray: from the eye to it; n: the surface's normal, facing the eye) meets the height field under the surface
// (tex's alpha: 1 the surface, 0 `depth` units deep; the instance's: the world's, an item box's or a model's).
// The ray is walked in steps (`steps` at most looking straight on times a half, at grazing angles times 2, where its
// run along the surface is long; no more than 1.5 for each texel of the height field it crosses at the mip level the
// reads use, 1 when refined; 4 at least: small boxes and models cross few), then the step it crossed the height field
// in is refined (Parallax2.x times: regula falsi, Illinois: relief mapping's binary search's sureness, the secant's
// speed), so the hit slides smoothly as the eye moves instead of jumping a layer at a time. The texture's axes on the
// surface are the gradients of its coordinates, from the derivatives the bumps' frame is made from: exact on flat faces
// and a model's triangles; each eye walks its own ray. It fades out over the last quarter of Parallax.y units away, and
// at grazing angles (vr_parallax_grazing: from Parallax2.y to Parallax2.z, cosines; none when both are 0); the shift
// along the surface is at most PARALLAX_STRETCH times the depth (the ray steeper beyond: the relief stays, the smear
// doesn't grow without bound). None where the whole shift is under a third of a pixel. `uvclamp` (an item box's
// texture_t): the rays stay in the part of the texture the face shows, the shift shrinking towards its edges, instead
// of reading past them (the texture's unused rest, or its other side).
#include "common/zfix.glsl"
#define PARALLAX_STRETCH 8.0
// How far along the eye's ray (dist from it to the surface; cosa its cosine to the surface's normal) the ray walks
// below the surface, to the height field's bottom (0: none). Also the world's depth pre-pass's bound on it.
float ParallaxReach(float dist, float cosa, float depth)
{
	if (dist >= Parallax.y || depth <= 0.)
		return 0.;
	float fade = 1.0 - smoothstep(Parallax.y * 0.75, Parallax.y, dist);
	if (Parallax2.y > 0.)
		fade *= smoothstep(Parallax2.z, Parallax2.y, cosa);
	return depth * fade * min(1.0 / max(cosa, 1e-3), PARALLAX_STRETCH);
}
// pixel depth offset (vr_parallax_depth_write): ParallaxUV's hit, how far past the surface along the eye's ray (0:
// none); ParallaxFragDepth the depth of the point that far along it (dir, a unit) from p, as the view's matrix puts
// it (zfix: with the vertex shader's polygon offset, QVR_ZFixDepth), never nearer than the surface's own for a hit
// below it (s > 0); s < 0: a raised hit, over the surface (ParallaxPlane), nearer
float ParallaxDist = 0.;
float ParallaxFragDepth(mat4 viewproj, vec3 p, vec3 dir, float s, bool zfix)
{
	vec4 clip = viewproj * vec4(p + dir * s, 1.0);
	float ndc = (zfix ? QVR_ZFixDepth(clip.z, clip.w) : clip.z) / clip.w;
	float d = ndc;
	return s > 0. ? min(d, QVR_FRAGCOORD.z) : d;
}
// Where the surface's polygon sits in the relief, 0..1 (0: at its top, the relief carved down from it; 1 its bottom,
// the relief raised over it), at most at the texture's average height. Set before ParallaxUV (0 unless the world's
// shader sets it: 1, Parallax3.x): the ray is walked from where it crosses the relief's top, that share of the depth
// over the surface
float ParallaxPlane = 0.;
#include "common/texture_form.glsl"
#include "common/parallax_uv.glsl"
