// MenuRecolor (vr/vr_menubrand.cpp): while the menus draw, their browns, tans, oranges
// and yellows (Oklab hues 40 to 115 degrees, fading out to 10 and 150) have their hue turned towards a target hue,
// in Oklab's lightness, chroma and hue: the lightness kept as it is (highlights stay bright, shadows dark, the
// contrast the same), the chroma times z (less only where the target's hue has no such colour in sRGB). Greys stay
// grey; blues, purples and greens stay as they are; colours near the target hardly move.
layout(binding=0) uniform sampler2D Tex;

layout(location=0) uniform vec4 MenuRecolor; // QVR: x strength (0: off), y target hue (Oklab, radians), z chroma scale

layout(location=0) centroid in vec2 in_uv;
layout(location=1) centroid in vec4 in_color;

layout(location=0) out vec4 out_fragcolor;

// Oklab conversions for VR's colour grading
vec3 LinearToOklab(vec3 c)
{
	vec3 lms = mat3(0.4122214708, 0.2119034982, 0.0883024619,
	                0.5363325363, 0.6806995451, 0.2817188376,
	                0.0514459929, 0.1073969566, 0.6299787005) * c;
	lms = sign(lms) * pow(abs(lms), vec3(1.0/3.0));
	return mat3(0.2104542553, 1.9779984951, 0.0259040371,
	            0.7936177850, -2.4285922050, 0.7827717662,
	            -0.0040720468, 0.4505937099, -0.8086757660) * lms;
}

vec3 OklabToLinear(vec3 lab)
{
	vec3 lms = mat3(1.0, 1.0, 1.0,
	                0.3963377774, -0.1055613458, -0.0894841775,
	                0.2158037573, -0.0638541728, -1.2914855480) * lab;
	lms = lms * lms * lms;
	return mat3(4.0767416621, -1.2684380046, -0.0041960863,
	            -3.3077115913, 2.6097574011, -0.7034186147,
	            0.2309699292, -0.3413193965, 1.7076147010) * lms;
}

bool InGamut(vec3 c)
{
	return all(greaterThanEqual(c, vec3(-1e-4))) && all(lessThanEqual(c, vec3(1.0001)));
}

vec3 Recolor(vec3 c)
{
	vec3 lab = LinearToOklab(pow(max(c, vec3(0.0)), vec3(2.2)));
	float chroma = length(lab.yz);
	if (chroma < 1e-5)
		return c;
	float hue = degrees(atan(lab.z, lab.y));
	float w = MenuRecolor.x * smoothstep(10.0, 40.0, hue) * (1.0 - smoothstep(115.0, 150.0, hue));
	if (w <= 0.0)
		return c;
	float delta = mod(degrees(MenuRecolor.y) - hue + 540.0, 360.0) - 180.0;
	float h = radians(hue + delta * w);
	vec2 dir = vec2(cos(h), sin(h));
	float l = lab.x;
	float target = chroma * mix(1.0, MenuRecolor.z, w);
	vec3 rgb = OklabToLinear(vec3(l, target * dir));
	if (!InGamut(rgb))
	{
		float lo = 0.0, hi = target;
		for (int i = 0; i < 8; i++)
		{
			float mid = 0.5 * (lo + hi);
			if (InGamut(OklabToLinear(vec3(l, mid * dir))))
				lo = mid;
			else
				hi = mid;
		}
		rgb = OklabToLinear(vec3(l, lo * dir));
	}
	return pow(clamp(rgb, vec3(0.0), vec3(1.0)), vec3(1.0/2.2));
}

void main()
{
	out_fragcolor = texture(Tex, in_uv) * in_color;
	if (MenuRecolor.x > 0.0) // QVR
		out_fragcolor.rgb = Recolor(out_fragcolor.rgb);
}
