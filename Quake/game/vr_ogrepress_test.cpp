// vr_ogrepress_test.cpp -- ogrepress's tests, hand-written C++. Each ends on `agtest: test N over`.
//   298 handonly (his words 2026-12-24: "any part of the arm below the elbow sort of counts as the hand. [...] the actual
//       hand only and the actual weapon only"): every armed kind with a shotgun and a chainsaw, held still: points from the
//       middle of the hand holding it along its drawn forearm to the elbow; how far past the wrist a punch, a body blow and
//       a shot there still count as on the hand, and (staggering, a ragdoll) a grab there as one on its weapon. Drawn runs
//       only (run.sh -Draw): the hand is the drawn body's.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "decls/vr_melee.h"
#include "gview/vr_ogrepress_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr_armedkinds.h"
#include "../vr/vr_box3d.hpp"
#include "../vr/vr_held.hpp"
#include "../vr/vr_physics.hpp"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kMsgs = 8;

// Checks' words (the engine's strings keep the pointer).
struct Words
{
	char text[kMsgs][400];
	int next;
};
Words words;

template <typename... Args>
void Check (bool ok, const char* format, Args... args)
{
	char* const text = words.text[words.next++ % kMsgs];
	snprintf (text, sizeof words.text[0], format, args...);
	qc::VR_AGT_Check (Str (PR_SetEngineString (text)), ok ? 1.0f : 0.0f);
}

// ---- 298 handonly

constexpr float kHandWids[] = {4.0f, armed::chainsaw}; // (WID_SHOTGUN)
constexpr const char* kHandWidNames[] = {"shotgun", "chainsaw"};
constexpr int kHandWidCount = 2;
constexpr int kHandCases = (int)armed::rows * kHandWidCount;
constexpr float kHandStep = 0.5f; // units between two points
constexpr float kFistOut = 2.5f; // units a fist's middle is off the forearm's middle line, away from the weapon
constexpr float kHandTimeout = 8.0f;

enum HandWay
{
	WayPunch = 0,
	WayBlow,
	WayShot,
	WayGrab,
	HandWays
};

struct HandOnly
{
	int cs;
	int bad;
	float t0;
	float still; // frames its drawn weapon has stood still
	glm::vec3 last;
	float reach[HandWays]; // units past the hand's middle the way still counts
	bool onHand[HandWays]; // it counts at the hand's middle (on it or on its weapon)
	float hand, elbow; // units the hand and the forearm reach
	float grabHand; // ... the hand, as it staggers
	float kindWas, freezeWas;
};
HandOnly ho;

// The arm holding `g`'s weapon as drawn: its hand's middle, the way to the elbow, how far each reaches; false: not drawn.
bool ArmLine (Ent g, Ent w, glm::vec3& at, glm::vec3& way, float& hand, float& elbow)
{
	const float side = E (w)->vr_ag_left != 0.0f ? 1.0f : 0.0f;
	const glm::vec3 none (0.0f);
	const glm::vec3 far = bi::disarmhull (g, 27.0f + side, none, none, 0.0f);
	if (far.z <= 0.0f)
		return false;
	at = bi::disarmhull (g, 21.0f + side, none, none, 0.0f);
	way = qbi::normalize (glm::vec3 (bi::disarmhull (g, 25.0f + side, none, none, 0.0f)) - at);
	hand = far.x;
	elbow = far.y;
	return true;
}

// The way out of the forearm at `x` (its line `way`), away from the weapon's line.
glm::vec3 OffWeapon (QG_VIEW* G, Ent w, const glm::vec3& x, const glm::vec3& way)
{
	qc::VR_AG_WeaponLine (w);
	const glm::vec3 wd = G->vr_ag_wb - G->vr_ag_wa;
	const float len2 = qdot (wd, wd);
	const float f = len2 > 0.01f ? qc::clamp (qdot (x - G->vr_ag_wa, wd) / len2, 0.0f, 1.0f) : 0.0f;
	glm::vec3 out = x - (G->vr_ag_wa + wd * f);
	out = out - way * qdot (out, way);
	if (qbi::vlen (out) < 0.5f)
		out = glm::vec3 (0.0f, 0.0f, 1.0f) - way * way.z;
	return qbi::normalize (out);
}

void MeasureStanding (QG_VIEW* G, Ent g, Ent w)
{
	glm::vec3 at, way;
	if (!ArmLine (g, w, at, way, ho.hand, ho.elbow))
		return;
	G->vr_ag_strike_g = g;
	G->vr_ag_strike_p = w;
	for (float s = 0.0f; s <= ho.elbow; s += kHandStep)
	{
		const glm::vec3 x = at + way * s;
		const glm::vec3 out = OffWeapon (G, w, x, way);
		const glm::vec3 fist = x + out * kFistOut;
		const bool struck = qc::VR_AG_StrikeGap (fist, fist, 5.0f, 0.0f) <= 0.0f;
		if (struck && G->vr_ag_strike_part == 2.0f)
			ho.reach[WayPunch] = s;
		const float side = E (w)->vr_ag_left != 0.0f ? 2.0f : 1.0f;
		if (qc::VR_AG_BlowGap (g, w, x) <= 0.0f && bi::disarmhull (w, 0.0f, x, x, 0.0f).x > 0.0f &&
		    bi::disarmhull (g, side, x, x, 0.0f).z > 0.0f)
			ho.reach[WayBlow] = s;
		const glm::vec3 across = qbi::normalize (qc::VR_Cross (way, out)) * 30.0f;
		G->vr_ags_mp = G->world;
		G->vr_ags_ms = 2.0f;
		qc::VR_AGS_MeetOne (g, w, x - across, x + across);
		if (G->vr_ags_mp == w && G->vr_ags_mpart == 2.0f)
			ho.reach[WayShot] = s;
		if (s == 0.0f)
		{
			ho.onHand[WayPunch] = struck;
			ho.onHand[WayBlow] = qc::VR_AG_BlowGap (g, w, x) <= 0.0f;
			ho.onHand[WayShot] = G->vr_ags_mp == w;
		}
	}
}

// its fist the main hand's, closed at each point along the arm of the staggering one
bool MeasureGrab (QG_VIEW* G, Ent p, Ent g, Ent w)
{
	glm::vec3 at, way;
	float hand = 0.0f, elbow = 0.0f;
	if (!ArmLine (g, w, at, way, hand, elbow))
		return false;
	const glm::vec3 was = E (p)->handpos;
	// (the middle of the fist put there, not the hand's point: that is its wrist's end)
	za::Vector<glm::vec4> fist4;
	qvr::held::fistInWorld (p.ed (), 1, glm::vec3 (0.0f), E (p)->handrot, fist4);
	glm::vec3 middle (0.0f);
	for (const glm::vec4& ball : fist4)
		middle += glm::vec3 (ball) / (float)fist4.size ();
	for (float s = 0.0f; s <= elbow; s += kHandStep)
	{
		const glm::vec3 x = at + way * s;
		const glm::vec3 fist = x + OffWeapon (G, w, x, way) * kFistOut;
		p.set (&qfields::handpos, fist - middle);
		const int part = qvr::box3d::ragdollBone (NUM_FOR_EDICT (g.ed ()), fist - middle, 6.0f);
		// (a fist closer to the weapon than to the arm is on the weapon)
		const float gun = bi::disarmhull (w, 0.0f, fist, fist, 0.0f).x;
		const bool taken = qvr::physics::armedWeaponOver (g.ed (), p.ed (), 1, part) != nullptr;
		if (gun > kFistOut + 1.0f && taken)
			ho.reach[WayGrab] = s;
		if (s == 0.0f)
			ho.onHand[WayGrab] = taken;
	}
	p.set (&qfields::handpos, was);
	ho.grabHand = hand;
	return true;
}
} // namespace

namespace qc
{

void VR_AGHO_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Ent g = G->vr_agt_grunt;
	const int kind = ho.cs / kHandWidCount;
	const int weapon = ho.cs % kHandWidCount;
	E (p)->health = 100.0f;
	if (G->vr_agt_step == 0.0f)
	{
		if (ho.cs == 0)
		{
			ho = HandOnly {};
			ho.kindWas = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
			ho.freezeWas = (float)Cvar_VariableValue ("vr_agrunt_freeze");
		}
		if (ho.cs >= kHandCases)
		{
			Check (ho.bad == 0, "handonly: %d of %d arms counted past their wrist", ho.bad, kHandCases);
			Cvar_SetValue ("vr_agrunt_test_kind", ho.kindWas);
			Cvar_SetValue ("vr_agrunt_freeze", ho.freezeWas);
			G->vr_agk_test_hold = 0.0f;
			ho = HandOnly {};
			Cvar_SetValue ("vr_agrunt_test", 0.0f);
			return;
		}
		Cvar_SetValue ("vr_agrunt_test_kind", (float)kind);
		Cvar_SetValue ("vr_agrunt_freeze", 1.0f);
		G->vr_agk_test_hold = 2.0f;
		G->vr_agt_grunt = qc::VR_AGT_Spawn (kHandWids[weapon], 60.0f);
		ho.t0 = G->time;
		ho.still = 0.0f;
		ho.last = glm::vec3 (0.0f);
		ho.hand = ho.elbow = 0.0f;
		for (int way = 0; way < HandWays; way++)
		{
			ho.reach[way] = -1.0f;
			ho.onHand[way] = false;
		}
		G->vr_agt_step = 1.0f;
		return;
	}
	const Ent w = E (g)->vr_ag_prop;
	const bool late = G->time > ho.t0 + kHandTimeout;
	if (!late && !w)
		return;
	if (!late && G->vr_agt_step == 1.0f)
	{
		const glm::vec3 o = bi::weapondrawnpose (w, 0.0f, 30.0f);
		ho.still = qbi::vlen (o) > 0.0f && qbi::vlen (o - ho.last) < 0.05f ? ho.still + 1.0f : 0.0f;
		ho.last = o;
		if (ho.still < 10.0f)
			return;
		MeasureStanding (G, g, w);
		Cvar_SetValue ("vr_agrunt_freeze", 0.0f);
		const game::SelfScope selfScope (p);
		qc::VR_Knockdown_Stagger (g, qbi::normalize (E (g)->origin - E (p)->origin), 0.6f, 1.0f);
		G->vr_agt_step = 2.0f;
		return;
	}
	if (!late && !(bi::isragdoll (g) != 0.0f && G->time > ho.t0 + 0.3f && MeasureGrab (G, p, g, w)))
		return;
	// (a few cm: a unit of growth, half a step and the wrist's slack)
	const float cm = 100.0f / qc::VRMetersToUnits ();
	bool ok = !late && ho.elbow > ho.hand;
	for (int way = 0; way < HandWays; way++)
		ok = ok && ho.onHand[way] && (ho.reach[way] - (way == WayGrab ? ho.grabHand : ho.hand)) * cm <= 5.0f;
	ho.bad += ok ? 0 : 1;
	qc::VR_AM_Row ((float)kind);
	Check (ok,
	       "handonly: %d %s, %s: %s its wrist %.1f, its elbow %.1f units from its hand's middle; past the wrist a punch counts "
	       "%.0f cm, a blow %.0f cm, a shot %.0f cm, a grab %.0f cm (forearm %.0f cm); on the hand itself %d %d %d %d",
	       kind,
	       G->vr_am_name.c_str (),
	       kHandWidNames[weapon],
	       late ? "TIMED OUT," : "",
	       ho.hand,
	       ho.elbow,
	       (ho.reach[WayPunch] - ho.hand) * cm,
	       (ho.reach[WayBlow] - ho.hand) * cm,
	       (ho.reach[WayShot] - ho.hand) * cm,
	       (ho.reach[WayGrab] - ho.grabHand) * cm,
	       (ho.elbow - ho.hand) * cm,
	       ho.onHand[WayPunch],
	       ho.onHand[WayBlow],
	       ho.onHand[WayShot],
	       ho.onHand[WayGrab]);
	qc::VR_AGT_Remove (g);
	qc::VR_AGT_ClearWeapons ();
	G->vr_agt_grunt = G->world;
	ho.cs++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
