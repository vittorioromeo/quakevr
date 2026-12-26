// ALU-only 16x16 Bayer matrix
float bayer01(ivec2 coord)
{
	coord &= 15;
	coord.y ^= coord.x;
	uint v = uint(coord.y | (coord.x << 8));	// 0  0  0  0 | x3 x2 x1 x0 |  0  0  0  0 | y3 y2 y1 y0
// GLSL ES: no implicit int to uint conversion
	v = (v ^ (v << 2)) & 0x3333u;				// 0  0 x3 x2 |  0  0 x1 x0 |  0  0 y3 y2 |  0  0 y1 y0
	v = (v ^ (v << 1)) & 0x5555u;				// 0 x3  0 x2 |  0 x1  0 x0 |  0 y3  0 y2 |  0 y1  0 y0
	v |= v >> 7;								// 0 x3  0 x2 |  0 x1  0 x0 | x3 y3 x2 y2 | x1 y1 x0 y0
	v = bitfieldReverse(v) >> 24;				// 0  0  0  0 |  0  0  0  0 | y0 x0 y1 x1 | y2 x2 y3 x3
	return float(v) * (1.0/256.0);
}

float bayer(ivec2 coord)
{
	return bayer01(coord) - 0.5;
}

// Hash without Sine
// https://www.shadertoy.com/view/4djSRW
// Copyright (c)2014 David Hoskins.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
float whitenoise01(vec2 p)
{
	vec3 p3 = fract(vec3(p.xyx) * .1031);
	p3 += dot(p3, p3.yzx + 33.33);
	return fract((p3.x + p3.y) * p3.z);
}

float whitenoise(vec2 p)
{
	return whitenoise01(p) - 0.5;
}

// Convert uniform distribution to triangle-shaped distribution
// Input in [0..1], output in [-1..1]
// Based on https://www.shadertoy.com/view/4t2SDh
float tri(float x)
{
	float orig = x * 2.0 - 1.0;
	uint signbit = floatBitsToUint(orig) & 0x80000000u;
	x = sqrt(abs(orig)) - 1.;
	x = uintBitsToFloat(floatBitsToUint(x) ^ signbit);
	return x;
}

#define DITHER_NOISE(uv) tri(bayer01(ivec2(uv)))
// QVR: functions, not macros without parameters: the Quest's Adreno compiler refuses those (QUEST_OPTIMISATIONS.md, C4b)
float SCREEN_SPACE_NOISE() { return DITHER_NOISE(floor(QVR_FRAGCOORD.xy)+0.5); }
float SUPPRESS_BANDING() { return bayer(ivec2(QVR_FRAGCOORD.xy)); }
// QVR: the screen dither added to c: Ironwail's ordered one (sd > 0, its amplitude), or (sd < 0) the eyes' last one drawn by
// the scene's shaders straight into an eye's 8-bit image (vr/vr_tonemap.cpp VR_SceneDither; qeye): QVR_POSTPROCESS_GRADE_DITHER's
// triangular white noise, 1/255 either way, less on black; sd = -1 - (1: the right eye's own noise, 2: the second's of a pass of both + 4 x the frame's offset)
vec3 QvrScreenDither(vec3 c, float sd)
{
	if (sd > 0.)
		return vec3(SUPPRESS_BANDING() * sd);
	float seed = -sd - 1.;
	float own = mod(seed, 4.);
	vec2 p = floor(QVR_FRAGCOORD.xy) + (own == 2. ? float(QVR_VIEW) : own) * vec2(1733.0, 911.0) + floor(seed * 0.25) * vec2(193.0, 97.0);
	float n = whitenoise01(p) + whitenoise01(p + vec2(57.0, 113.0)) - 1.0;
	return vec3(n * (1.0 / 255.0) * clamp(max(c.r, max(c.g, c.b)) * 255.0, 0.0, 1.0));
}
