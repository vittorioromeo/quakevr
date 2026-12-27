// vr_stumppulse.h -- how a stump's blood beats (vr_decap.cpp VR_Decap_FountainThink, vr_limbs.cpp VR_Limb_EndFountainThink):
// each heartbeat a quick spurt that dies away to almost nothing before the next, the beats slower and weaker as he bleeds out.
#pragma once
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace stumppulse
{
struct Pulse
{
	float strength; // 0..1
	float beat; // which beat it is in (0 the first)
	float fade; // how strong this beat is (1 the first's, 0 the last's)
};

// At `age` seconds of `length`, the heart at `rate` beats a second at first, under half that at the end.
[[nodiscard]] inline Pulse at (float age, float length, float rate)
{
	const float len = za::max (0.1f, length);
	const float t = za::min (za::max (age, 0.0f), len);
	const float beats = rate * t * (1.0f - 0.3f * t / len) + 0.08f; // (it starts in a spurt)
	const float beat = za::floor (beats);
	const float p = beats - beat;
	const float left = 1.0f - t / len;
	const float fade = left * za::sqrt (left);
	// Up in a twelfth of a beat, then away; a small second push behind it.
	const float push = p < 0.08f ? p / 0.08f : za::exp (-(p - 0.08f) * 5.5f);
	const float second = p > 0.34f ? 0.22f * za::exp (-(p - 0.34f) * 9.0f) : 0.0f;
	return {fade * za::min (1.0f, push + second), beat, fade};
}

// The blood out of a cut-off limb's own cut end (0..1), `age` seconds of `length` after the cut: no heart behind it, so a
// burst as it comes off (`torn` off by hand: twice as strong), then what is in it runs out.
[[nodiscard]] inline float limbEnd (float age, float length, bool torn)
{
	const float t = za::min (za::max (age, 0.0f) / za::max (0.1f, length), 1.0f);
	const float left = 1.0f - t;
	const float burst = (torn ? 1.0f : 0.5f) * za::exp (-za::max (age, 0.0f) * (torn ? 2.5f : 4.0f));
	return za::min (1.0f, 0.42f * left * za::sqrt (left) + burst);
}
} // namespace stumppulse
