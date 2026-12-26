#include "common/framedata.glsl"

#include "ambient/moss.glsl"

layout(location=0) in vec3 in_color;
layout(location=1) in vec3 in_viewVec;
layout(location=2) in vec4 in_strand; // x: across (units), y: along (units), z: its length, w: its seed
layout(location=3) in vec4 in_fire;   // burnall, as the grass's: x: its burn 0..1, y: its embers 1..0, z: the glow (0: not alight), w: across, -1..1
layout(location=4) in vec3 in_front;  // the fire's two lines along it (0 root..1 tip): x the one going up, y the one going down; z: the far look's share (0 near)

layout(location=0) out vec4 out_fragcolor;

#define QVR_HASH12_NAME MossHash
#include "common/hash12.glsl"

#include "ambient/fire_light.glsl"

void main()
{
	// Quake's chunky look: texels MossParams2.z units square along the strand, each one mottled step, a few dark
	vec3 col = in_color;
	float texel = MossParams2.z;
	bool pixels = texel > 0.001;
	vec2 texelAt = pixels ? floor(in_strand.xy / texel) : vec2(0.0);
	if (pixels)
	{
		vec2 cell = texelAt + vec2(in_strand.w * 613.0, in_strand.w * 377.0);
		float n = MossHash(cell);
		col *= 0.75 + 0.5 * floor(n * 4.0) / 3.0;
		if (MossHash(cell + vec2(17.1, 59.3)) < 0.12)
			col *= 0.5;
	}
	// burnall: alight, as a blade of grass (the grass's fragment shader): the fire's lines bright and uneven by texel,
	// behind them the charred strand glowing on its edges and its tip, then the embers left, each out at its own moment
	if (in_fire.z > 0.001)
	{
		// (the fire's own texels a third of the moss's, about the grass's: a strand is a clump some texels wide, and held
		// to the eye a whole moss texel alight is a flat yellow block; the strand's seed floored: steady across a texel)
		float ft = pixels ? texel / 3.0 : 0.4;
		vec2 fireAt = floor(in_strand.xy / ft);
		vec2 fc = fireAt + floor(vec2(in_strand.w * 317.0, in_strand.w * 733.0));
		float f1 = MossHash(fc + vec2(13.1, 57.9));
		float f2 = MossHash(fc + vec2(91.7, 3.3));
		float along = (fireAt.y + 0.5) * ft;
		float tq = clamp(along / max(in_strand.z, 0.01), 0.0, 1.0);
		float across = in_fire.w;
		if (abs(in_strand.x) > 0.0001)
			across = clamp(across * (fireAt.x + 0.5) * ft / in_strand.x, -1.0, 1.0); // (at the texel's middle)
		float flick = 0.7 + 0.3 * sin(MossParams0.x * 23.0 + in_strand.w * 41.0 + fc.y * 2.3);
		float above = min(tq - in_front.x, in_front.y - tq);
		vec3 fireLight = QvrFireLight(above, QvrFireRim(across, tq), in_fire.xy, f1, f2, flick, in_fire.z);
		// small1213: seen from far off (in_front.z) the strand alight along its whole length between the fire's two lines
		// and a little ahead of them, one orange light flickering by strand, uneven by texel, dying with its embers: from across a room the
		// line, the edges and the ember texels are a thin dotted line, and this is what reads (the fire before burnall lit
		// the whole strand). The more of the two: near (the share 0) the look is as it was.
		if (in_front.z > 0.001)
		{
			float flickS = 0.75 + 0.25 * sin(MossParams0.x * 23.0 + in_strand.w * 41.0);
			float whole = smoothstep(-0.35, 0.05, above) * smoothstep(0.0, 0.06, in_fire.x) * in_fire.y * flickS * (0.7 + 0.6 * f1);
			vec3 hot = mix(vec3(1.0, 0.42, 0.06), vec3(1.0, 0.8, 0.34), smoothstep(0.8, 1.2, whole));
			fireLight = max(fireLight, hot * (whole * in_fire.z * 1.5 * in_front.z));
		}
		col += fireLight;
	}
	col = ApplyFog(col, in_viewVec);
	out_fragcolor = vec4(QvrSceneTone(col), 1.0);
}
