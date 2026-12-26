// the permanent decals' layer (vr/vr_permdecals.cpp): a face's texels in its own plane, in pages of 30 x 30, each
// page's slot in the atlas (32 x 32: a texel of its neighbours' round it; 4 mip levels) found in the page table
// (PermDecalTable: each page's slot + 1, 0 none; a face's pages from in_grimepages.x, in_grimepages.y of them across +
// 4096 down). The texel is half the factor the marks baked there multiply the texture by (10 bits: 512 / 1023 is 1).
// Read at the pixel's footprint's mip level (the narrower way: its larger side), kept inside the slot at that level.
layout(std430, binding=10) restrict readonly buffer PermDecalTableBuffer
{
	uint PermDecalTable[];
};
layout(binding=18) uniform sampler2DArray PermDecalAtlas; // (its layers: PermDecals.y squared slots each)

vec4 PermDecalsAt(vec2 g, vec2 pages, vec2 dgdx, vec2 dgdy) // w 1: a page there
{
	float across = mod(pages.y, 4096.0), down = floor(pages.y / 4096.0);
	vec2 page = clamp(floor(g * (1.0 / 30.0)), vec2(0.0), vec2(across, down) - 1.0);
	uint e = PermDecalTable[uint(pages.x + 0.5) + uint(page.y * across + page.x + 0.5)];
	if (e == 0u)
		return vec4(1.0, 1.0, 1.0, 0.0);
	uint row = uint(PermDecals.y + 0.5), perlayer = row * row;
	uint slot = (e - 1u) % perlayer, layer = (e - 1u) / perlayer;
	float lod = clamp(log2(max(max(length(dgdx), length(dgdy)), 1e-6)), 0.0, 3.0);
	float rim = 0.5 * exp2(ceil(lod));
	vec2 local = clamp(g - page * 30.0 + 1.0, vec2(rim), vec2(32.0 - rim));
	vec2 at = (vec2(float(slot % row), float(slot / row)) * 32.0 + local) * PermDecals.z;
	return vec4(textureLod(PermDecalAtlas, vec3(at, float(layer)), lod).rgb * (1023.0 / 512.0), 1.0);
}
// The layer as blocky as the texture under it: read at the middle of the texture's block or texel there, so a mark
// has the surface's blocks. Retro textures' blocks (Retro > 0, snapping: their soft edges, smooth again far off), or
// the texture's own texels where it is drawn nearest (PermDecals.x 2: Quake's own textures, their size in_retro.xy's;
// 3: every texture); smooth otherwise. tuv: where the texture is read (parallax's), at the layer's texel g; lq: its
// Quake size, tsize its own. The layer's texel at another point of the texture: both are laid along the face (affine
// maps), their screen derivatives give one from the other.
vec4 PermDecalsLook(vec2 g, vec2 pages, vec2 dgdx, vec2 dgdy, vec2 tuv, vec2 duvdx, vec2 duvdy, vec2 lq, vec2 tsize)
{
	vec4 here = PermDecalsAt(g, pages, dgdx, dgdy);
	if (here.w < 0.5) // no page here (most of the world): nothing to snap (a page's marks reach a texel into the next)
		return here;
#ifdef QVR_PROBE_PERMONE // qworld, vr_gles_define's probe: the smooth read alone (no blocky edges' 4 more)
	return here;
#endif
	vec2 grid = vec2(0.0);
	float soft = 0.0, far = 0.0;
	if (Retro > 0)
	{
		if (RetroP0.w > 0.0 && RetroFar < 1.0)
		{
			grid = RetroGrid;
			soft = RetroP0.y;
			far = RetroFar;
		}
	}
	else if (PermDecals.x > 2.5 || (PermDecals.x > 1.5 && lq.x > 0.0 && all(lessThan(abs(tsize - lq), vec2(0.5)))))
		grid = tsize;
	mat2 uvm = mat2(duvdx, duvdy);
	float det = determinant(uvm);
	vec2 span = (abs(duvdx) + abs(duvdy)) * grid; // the blocks a pixel spans: a pixel or more, the smooth read (mipmapped) the same
	if (grid.x <= 0.0 || abs(det) < 1e-14 || max(span.x, span.y) >= 1.0)
		return here;
	mat2 tog = mat2(dgdx, dgdy) * inverse(uvm);
	// the blocks as RetroBlocks has them: one read inside a block, two or four over its edges (P0.y pixels wide)
	vec2 p = tuv * grid - 0.5;
	vec2 i = floor(p), f = p - i;
	f = clamp((f - 0.5) / max(span * soft, vec2(1e-4)) + 0.5, 0.0, 1.0);
	bvec2 edge = bvec2(f.x > 0.0 && f.x < 1.0, f.y > 0.0 && f.y < 1.0);
	vec2 c = i + vec2(edge.x ? 0.0 : f.x, edge.y ? 0.0 : f.y), fe = vec2(edge.x ? f.x : 0.0, edge.y ? f.y : 0.0);
	vec4 r = vec4(0.0);
	for (int k = 0; k < 4; k++) // (a loop: one copy of the read in the program)
	{
		vec2 o = vec2(float(k & 1), float(k >> 1));
		vec2 wo = mix(1.0 - fe, fe, o);
		if (wo.x * wo.y <= 0.0)
			continue;
		r += PermDecalsAt(g + tog * ((c + o + 0.5) / grid - tuv), pages, dgdx, dgdy) * (wo.x * wo.y);
	}
	return far > 0.0 ? mix(r, here, far) : r;
}
