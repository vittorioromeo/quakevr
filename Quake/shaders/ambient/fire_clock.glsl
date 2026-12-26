// burnall: the one fire of the grass's blades, the hanging moss's strands and the cobwebs' threads (his words
// 2026-12-13: "The new grass burning effects are awesome, can you make the moss and cobweb also use that same
// effect?"). Its timing on the CPU: vr_burnfx.hpp (fireSpeed, fireTime, frontWait).
// QvrFireClock: a piece's own moment within its fire's time. `phase`: the time since the fire's front reached it over
// the fire's time, 0..1; `seed`: its own, 0..1. x: its burn 0..1 (the fire's line crossing it), y: its embers 1..0
// (dying out after that).
vec2 QvrFireClock(float phase, float seed)
{
	float starts = 0.2 * fract(seed * 13.17);
	float takes = 0.34 + 0.16 * fract(seed * 29.41);
	return vec2(clamp((phase - starts) / takes, 0.0, 1.0),
	            1.0 - clamp((phase - starts - takes) / (1.0 - starts - takes), 0.0, 1.0));
}
