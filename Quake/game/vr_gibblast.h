// vr_gibblast.h -- the blast hurting a victim right now, for its gibs' flight: they fly away from its centre
// (player.cpp VelocityForDamage; vr_carry.cpp VR_Gore_Fling; ad_ai_gibs.cpp ad_DirectionForDamage).
#pragma once
#include "game_types_fwd.h"
#include <glm/vec3.hpp>

namespace gibblast
{
// Round one victim's damage in a radius damage: the blast's centre. Scopes nest (a victim that blows up itself).
class Scope
{
public:
	explicit Scope (const glm::vec3& centre);
	~Scope ();
	Scope (const Scope&) = delete;
	Scope& operator= (const Scope&) = delete;

private:
	glm::vec3 oldCentre;
	float oldTime;
};

// A rocket or a grenade going off on what it struck: round the damage that one takes from it (its flight, `centre` where it
// went off). Its hit counts as a blast's, at the point struck: a rocket's own damage was a nail's till 2026-12-22. More
// mist, deeper dents, small gibs always, limbs popped if it kills (vr_gore_direct_*).
class DirectScope
{
public:
	DirectScope (game::Ent targ, game::Ent inflictor, game::Ent attacker);
	~DirectScope ();
	DirectScope (const DirectScope&) = delete;
	DirectScope& operator= (const DirectScope&) = delete;

private:
	int oldTarget;
	float oldTime;
};

// Whether `targ` is being hit directly by one now.
[[nodiscard]] bool direct (game::Ent targ);

// A blast is hurting a victim now.
[[nodiscard]] bool active ();

// Whether a blast is throwing `self`'s gibs; if so `v` is one gib's velocity, away from it, before any scale.
[[nodiscard]] bool velocity (game::Ent self, glm::vec3& v);
} // namespace gibblast
