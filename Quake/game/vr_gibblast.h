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

// A blast is hurting a victim now.
[[nodiscard]] bool active ();

// Whether a blast is throwing `self`'s gibs; if so `v` is one gib's velocity, away from it, before any scale.
[[nodiscard]] bool velocity (game::Ent self, glm::vec3& v);
} // namespace gibblast
