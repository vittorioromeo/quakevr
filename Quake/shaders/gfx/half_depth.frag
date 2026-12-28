// The same, depth-aware (a bilateral blend): a half-size texel holds the particles in
// front of the nearest of its four pixels (their distances, SceneDistances); a pixel blends the four texels round it
// by their bilinear weights, each only if its distance is the pixel's own (the scene's full-size depth), within 10% and
// 8 units of the nearest one's. On one surface: all four, as before. Where a crate's edge crosses a texel, the pixels
// of the wall behind take the wall's texels beside them (not the crate's, whose particles stop at the crate), and the
// crate's pixels the crate's (no smoke or fire in front of the wall bled onto the crate's edge: no halo). Drawn into
// the scene's colour alone (halfCompositeFbo): its depth is read.
QVR_BLOCK
{
	vec4 Proj; // clip z = x * w + y; z 1: depth is clip z (reversed Z), 0: (clip z + 1) / 2; w: tolerance
	vec2 HalfLast; // the drawn part's last texel (Half's whole but under dynamic resolution)
	int Show;   // vr_particle_halfres_upsample 2: the pixels taking a texel by its distance in green
	QVR_TEX Half_;
	QVR_TEX Depth_;     // the scene's, full size
};
#define Half QVR_ARRAY(Half_)
#define Depth QVR_ARRAY(Depth_)
QVR_VIEW_IMAGE(QVR_VI_DISTANCES) sampler2DArray Distances; // half the size: the nearest of each texel's four pixels
layout(location = 0) out vec4 result;
void main()
{
    vec2 pixel = QVR_FRAGCOORD.xy;
    vec2 t = pixel * 0.5 - 0.5; // in the half texels' centres
    ivec2 b = ivec2(floor(t));
    vec2 f = t - vec2(b);
    ivec2 last = ivec2(HalfLast);
    ivec2 q0 = clamp(b, ivec2(0), last), q1 = clamp(b + ivec2(1, 0), ivec2(0), last);
    ivec2 q2 = clamp(b + ivec2(0, 1), ivec2(0), last), q3 = clamp(b + ivec2(1, 1), ivec2(0), last);
    vec4 c0 = texelFetch(Half, ivec3(q0, QVR_VIEW), 0), c1 = texelFetch(Half, ivec3(q1, QVR_VIEW), 0), c2 = texelFetch(Half, ivec3(q2, QVR_VIEW), 0), c3 = texelFetch(Half, ivec3(q3, QVR_VIEW), 0);
    if(c0 + c1 + c2 + c3 == vec4(0.0))
        discard; // (no particles here: the depth not read)
    float z = texelFetch(Depth, ivec3(ivec2(pixel), QVR_VIEW), 0).r;
    float d = Proj.y / ((Proj.z > 0.5 ? z : z * 2.0 - 1.0) - Proj.x);
    vec4 e = abs(vec4(texelFetch(Distances, ivec3(q0, QVR_VIEW), 0).r, texelFetch(Distances, ivec3(q1, QVR_VIEW), 0).r, texelFetch(Distances, ivec3(q2, QVR_VIEW), 0).r,
                      texelFetch(Distances, ivec3(q3, QVR_VIEW), 0).r) - d);
    // The texels at the pixel's distance (within the tolerance of the nearest one), blended by their bilinear weights:
    // all four where the scene is one surface; across an edge, the side the pixel is on.
    float m = min(min(e.x, e.y), min(e.z, e.w));
    vec4 bilinear = vec4((1.0 - f.x) * (1.0 - f.y), f.x * (1.0 - f.y), (1.0 - f.x) * f.y, f.x * f.y);
    vec4 w = bilinear * vec4(lessThanEqual(e, vec4(m + Proj.w * d + 8.0)));
    float total = w.x + w.y + w.z + w.w;
    if(!(total > 0.0)) // (no distance to compare: the sky's, infinitely far)
    {
        w = bilinear;
        total = 1.0;
    }
    result = (c0 * w.x + c1 * w.y + c2 * w.z + c3 * w.w) / total;
    if(Show != 0 && min(min(w.x, w.y), min(w.z, w.w)) == 0.0)
        result = vec4(0.0, 1.0, 0.0, 1.0);
    if(result == vec4(0.0))
        discard;
}
