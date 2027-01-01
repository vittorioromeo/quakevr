// vr_geomodx_test.hpp -- the carved world's explosions' self-test (vr_blastcarve.hpp, vr_rubble.hpp;
// Misc/quakevr/geomodx_test.sh): vr_geomodx_test <phase>, vr_geomodx_dump.
#pragma once
#include <glm/fwd.hpp>

struct edict_s;

namespace qvr::geomodx
{
void registerCommands();
void breachTest();
// The world model's bounds. Carving outside them produces uncut bedrock slabs.
[[nodiscard]] bool insideMap(const glm::dvec3& p);
// A missile the player's main hand fires (`fn`: W_FireRocket, W_FireGrenade), as its trigger would; null: none
// made (the self-tests' real rockets: geomodx's, geomoddoors').
[[nodiscard]] edict_s* fireMissile(edict_s* player, const char* fn);
} // namespace qvr::geomodx

namespace qvr::carveobs
{
void registerView();
}
