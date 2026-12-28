// vr_hitreact.cpp -- the game code of QuakeC's vr_hitreact.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_melee.h"
#include "gview/vr_hitreact.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "vr_dmgflags.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
#ifdef QVR_TESTS // (VR_Guard_Frame's vr_test_guard)
#endif
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_HitReact_Pellet = 3874;
constexpr int VR_Hit_PelletAt = 3875;
constexpr int VR_HitReact_Scale = 3876;
constexpr int VR_HitReact_Dist = 3877;
constexpr int VR_HitReact_Hit = 3878;
constexpr int VR_HitReact_Slow = 3879;
constexpr int VR_HitReact_Where = 3880;
constexpr int VR_Guard_Head = 3881;
constexpr int VR_Guard_Raise = 3882;
constexpr int VR_Guard_Aware = 3883;
constexpr int VR_Guard_Hand = 3884;
constexpr int VR_Guard_Frame = 3885;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_ragdoll {58498}; // "(a ragdoll)"
constexpr game::StrImm blocked {58493}; // "blocked"
constexpr game::StrImm guard_s_s_guards_its_head {58497}; // "guard: %s %s guards its head (a hand at %v)\n"
constexpr game::StrImm hitslow_s_hitch_1f_units_s {58492}; // "hitslow: %s hitch %.1f units %s\n"
constexpr game::StrImm hitslow_s_part_g_share_2f {58495}; // "hitslow: %s part %g share %.2f: steps x %.2f for %.2f s\n"
constexpr game::StrImm hitslow_s_step_2f_x_2f {58494}; // "hitslow: %s step %.2f x %.2f\n"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm standing {58499}; // "standing"
constexpr game::StrImm taken {57365}; // "taken"
constexpr game::StrImm vr_test_guard {53299}; // "vr_test_guard"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_hitreact.qc:18
void VR_HitReact_Pellet (Ent e, glm::vec3 at, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitReact_Pellet);
	// (AddMultiDamage made it the blast's target)
	if (e == G->multi_ent)
	{
		G->hit_pelhits = G->hit_pelhits + 1.0f;
		G->hit_pelsum = G->hit_pelsum + at;
		G->hit_peldir = G->hit_peldir + dir;
	}
}

// vr_hitreact.qc:29
glm::vec3 VR_Hit_PelletAt (Ent xTarg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_PelletAt);
	glm::vec3 ternary;
	if ((G->hit_blast && (G->hit_pelhits > 0.0f)) && (G->multi_ent == xTarg))
	{
		ternary = G->hit_pelsum * (1.0f / G->hit_pelhits);
		return ternary;
	}
	ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	return ternary;
}

// vr_hitreact.qc:35
float VR_HitReact_Scale (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitReact_Scale);
	if (E (m)->vr_hr_until <= G->time || E (m)->vr_hr_until <= E (m)->vr_hr_start)
	{
		return 1.0f;
	}
	float f = (G->time - E (m)->vr_hr_start) / (E (m)->vr_hr_until - E (m)->vr_hr_start);
	return E (m)->vr_hr_slow + ((1.0f - E (m)->vr_hr_slow) * f);
}

// vr_hitreact.qc:46
float VR_HitReact_Dist (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitReact_Dist);
	if (self->vr_hr_until <= G->time)
	{
		// (its window over: a hitch not taken in it is stale)
		self.set (&qfields::vr_hr_hitch, glm::vec3 (0.0f, 0.0f, 0.0f));
		return dist;
	}
	if (qvne (self->vr_hr_hitch, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		glm::vec3 hitch = self->vr_hr_hitch;
		self.set (&qfields::vr_hr_hitch, glm::vec3 (0.0f, 0.0f, 0.0f));
		float t0 = bi::vectoyaw (hitch);
		float moved = bi::walkmove (t0, qbi::vlen (hitch));
		if (qbi::cvar_hget (G->cvarh_vr_hit_react_debug) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::hitslow_s_hitch_1f_units_s,
			                         self->classname.bits (),
			                         qbi::vlen (hitch),
			                         moved != 0.0f ? qstr::taken.id () : qstr::blocked.id ()));
		}
	}
	float scale = qc::VR_HitReact_Scale (self);
	if (qbi::cvar_hget (G->cvarh_vr_hit_react_debug) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::hitslow_s_step_2f_x_2f, self->classname.bits (), dist, scale));
	}
	return dist * scale;
}

// vr_hitreact.qc:79
void VR_HitReact_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitReact_Hit);
	if ((((take <= 0.0f) || !(float)((int)E (targ)->flags & (int)qk::FL_MONSTER)) || E (targ)->health <= 0.0f ||
	     E (targ)->vr_knockdown) ||
	    !qbi::cvar_hget (G->cvarh_vr_hit_react))
	{
		return;
	}
	// if(hit_kind == QVR_HITKIND_BLEED || inflictor.classname == "vr_burn" || inflictor == world)
	// (sysdmg: by the hit's flags: VR_Hit_NoImpulse: a bleed, the world's, a burn's tick, AD's flame)
	if (qc::VR_Hit_NoImpulse (inflictor))
	{
		return;
	}
	qc::VR_HitReact_Where (targ, inflictor, attacker);
	glm::vec3 at = G->vr_hr_at;
	glm::vec3 dir = G->vr_hr_dir;
	float part = G->vr_hr_part;
	float share = take / qbi::max_ (E (targ)->max_health, 1.0f);
	share = qbi::min_ (qbi::max_ (share, 0.0f), 1.0f);
	bi::hitreact (targ, at, dir, part, qbi::min_ (255.0f, take), share);
	qc::VR_HitReact_Slow (targ, at, dir, part, share);
}

// vr_hitreact.qc:102
void VR_HitReact_Slow (Ent targ, glm::vec3 at, glm::vec3 dir, float part, float share)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitReact_Slow);
	targ.set (&qfields::vr_hr_hitch, glm::vec3 (0.0f, 0.0f, 0.0f));
	float s = qbi::min_ (1.0f, 1.39999998f * qbi::sqrt (share)) * qbi::cvar_hget (G->cvarh_vr_hit_react_slow);
	if (s <= 0.0f)
	{
		return;
	}
	float slow = 1.0f - (0.349999994f * s);
	float dur = 0.300000012f;
	if (part == 3.0f)
	{
		slow = 1.0f - (0.600000024f * s);
		dur = 0.5f;
		glm::vec3 side = at - E (targ)->origin;
		glm::vec3 flat = dir;
		flat.z = 0.0f;
		side.z = 0.0f;
		if (qvne (flat, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			flat = qbi::normalize (flat);
			side = side - (flat * qdot (side, flat));
		}
		if (qvne (side, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			targ.set (&qfields::vr_hr_hitch, (qbi::normalize (side) * (4.0f * s)) + (flat * (2.0f * s)));
		}
	}
	else if (part == 2.0f)
	{
		slow = 1.0f - (0.150000006f * s);
		dur = 0.25f;
	}
	float now = qc::VR_HitReact_Scale (targ);
	targ.set (&qfields::vr_hr_slow, qbi::min_ (now, slow));
	targ.set (&qfields::vr_hr_start, G->time);
	targ.set (&qfields::vr_hr_until, G->time + dur);
	if (qbi::cvar_hget (G->cvarh_vr_hit_react_debug) != 0.0f)
	{
		bi::dprint (
		    bi::sprintf (qstr::hitslow_s_part_g_share_2f, E (targ)->classname.bits (), part, share, E (targ)->vr_hr_slow, dur));
	}
}

// vr_hitreact.qc:151
void VR_HitReact_Where (Ent targ, Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitReact_Where);
	glm::vec3 mid = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
	// (the one rule: the wounds' and the gore's too)
	qc::VR_Hit_Where (targ, inflictor, attacker, G->hit_dir);
	glm::vec3 at = G->hit_where;
	glm::vec3 dir = G->hit_whereway;
	float part = -1.0f;
	if (qc::VR_Hit_On (targ) != 0.0f)
	{
		part = G->hit_zone;
	}
	if (qc::VR_Hit_Pellets () > 0.0f)
	{
		part = qc::VR_Hit_PelletPart (1.0f);
		glm::vec3 pelAt = qc::VR_Hit_PelletAt (targ);
		if (qvne (pelAt, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			at = pelAt;
			dir = G->hit_peldir;
		}
	}
	if (qc::VR_Hit_Blast (inflictor, attacker) != 0.0f)
	{
		// (a blast: VR_Hit_Where's nearest point of its box, pushed away from it)
		part = -1.0f;
	}
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		dir = mid - ((E (attacker)->absmin + E (attacker)->absmax) * 0.5f);
	}
	G->vr_hr_at = at;
	G->vr_hr_dir = qbi::normalize (dir);
	G->vr_hr_part = part;
}

// vr_hitreact.qc:216
glm::vec3 VR_Guard_Head (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Guard_Head);
	float ternary;
	if (bi::isragdoll (m) != 0.0f)
	{
		return bi::ragdollcut (m, 6.0f);
	}
	glm::vec3 v0 = E (m)->origin;
	if (E (m)->view_ofs.z > 0.0f)
	{
		ternary = E (m)->view_ofs.z;
	}
	else
	{
		ternary = E (m)->maxs.z * 0.800000012f;
	}
	return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ternary);
}

// vr_hitreact.qc:226
void VR_Guard_Raise (Ent m, glm::vec3 at, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Guard_Raise);
	float t0;
	int ternary;
	t0 = bi::isragdoll (m) != 0.0f;
	if (QI (t0))
	{
		t0 = bi::ragdollguard (m, at, qk::VR_GUARD_HOLD);
		if (QI (t0))
			goto s262206;
		return;
	}
	// hitreact(m, at, dir, VR_GUARD_PART, VR_GUARD_HOLD * 100, 1);
	bi::hitreact (m, at, dir, qk::VR_GUARD_PART, 60.0000038f, 1.0f);
s262206:
	t0 = qbi::cvar_hget (G->cvarh_vr_hit_react_debug) != 0.0f;
	if (QI (t0))
	{
		t0 = bi::isragdoll (m) != 0.0f;
		if (QI (t0))
		{
			ternary = qstr::a_ragdoll.id ();
		}
		else
		{
			ternary = qstr::standing.id ();
		}
		bi::dprint (bi::sprintf (qstr::guard_s_s_guards_its_head, E (m)->classname.bits (), ternary, at));
	}
}

// vr_hitreact.qc:249
float VR_Guard_Aware (Ent m, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Guard_Aware);
	if (E (m)->enemy != pl)
	{
		return 0.0f;
	}
	glm::vec3 d = E (pl)->origin - E (m)->origin;
	d.z = 0.0f;
	if (qbi::vlen (d) < 1.0f)
	{
		return 1.0f;
	}
	glm::vec3 f = E (m)->angles;
	f.x = 0.0f;
	bi::makevectors (f);
	// return normalize(d) * v_forward >= cos(VR_GUARD_FOV * 0.017453292);
	return qdot (qbi::normalize (d), G->v_forward) >= -0.258819044f;
}

// vr_hitreact.qc:268
void VR_Guard_Hand (Ent self, Ent pl, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Guard_Hand);
	float t2 = F (77536); // (read before written on a path: the VM's slot)
	glm::vec3 hv = (self->handvel * float (xHand != qk::cVR_OffHand)) +
	               (self->offhandvel * float (xHand == qk::cVR_OffHand));
	float speed = qbi::vlen (hv);
	float t1 = speed < qc::VR_Melee_MinSpeed ();
	if (!QI (t1))
	{
		F (OFS_RETURN) = qc::VR_Melee_Thing (pl, xHand);
		t2 = F (OFS_RETURN) == qk::VR_MTHING_NONE;
	}
	if (t1 || t2)
	{
		return;
	}
	glm::vec3 hp = (self->handpos * float (xHand != qk::cVR_OffHand)) +
	               (self->offhandpos * float (xHand == qk::cVR_OffHand));
	// vector ahead = hp + hv * (VR_GUARD_UPM * VR_GUARD_AHEAD);
	glm::vec3 ahead = hp + (hv * 6.4000001f);
	float chance = qbi::cvar_hget (G->cvarh_vr_ragdoll_active_guard);
	RadiusList inRange (hp, (qk::VR_GUARD_NEAR + ((speed * qk::VR_GUARD_UPM) * qk::VR_GUARD_AHEAD)) + 48.0f);
	int m = inRange.next ();
	while (frame.turn () && m)
	{
		t2 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
		float t3 = (t2 != 0.0f) && (E (m)->health > 0.0f);
		t2 = t2 && t3 && (G->time >= E (m)->vr_guard_next) && !qc::VR_IsDummy (Ent (m));
		if (QI (t2))
		{
			bi::canragdoll (Ent (m));
		}
		t2 = t2 && F (OFS_RETURN);
		if (QI (t2))
		{
			F (OFS_RETURN) = qc::VR_Guard_Aware (Ent (m), pl);
		}
		if (t2 && F (OFS_RETURN) && !qc::VR_AGPar_Guards (Ent (m)))
		{
			glm::vec3 head = qc::VR_Guard_Head (Ent (m));
			glm::vec3 seg = ahead - hp;
			float len2 = qdot (seg, seg);
			float f = len2 > 0.00999999978f ? qbi::min_ (1.0f, qbi::max_ (0.0f, qdot (head - hp, seg) / len2)) : 0.0f;
			F (OFS_RETURN) = qbi::vlen (head - (hp + (seg * f)));
			if ((F (OFS_RETURN) < qk::VR_GUARD_NEAR) && (qdot (head - hp, hv) > 0.0f))
			{
				Ent (m).set (&qfields::vr_guard_next, G->time + qk::VR_GUARD_HOLD);
				if (qbi::random () < chance)
				{
					QSETV (OFS_RETURN, qbi::normalize (hv));
					qc::VR_Guard_Raise (Ent (m), hp, QV (OFS_RETURN));
				}
			}
		}
		m = inRange.next ();
	}
}

// vr_hitreact.qc:306
void VR_Guard_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Guard_Frame);
	float t4 = F (83858); // (read before written on a path: the VM's slot)
	float t0;
	int oldSelf, pl;
#ifdef QVR_TESTS
	float want, bestD, t1;
	int pl1, best, e;
	glm::vec3 v0;
	want = qbi::cvar_hget (G->cvarh_vr_test_guard);
	if (want >= 1.0f)
	{
		bi::cvar_set (qstr::vr_test_guard, qstr::n0);
		pl1 = bi::find (G->world, fld::classname, qstr::player).ofs ();
		best = G->world.ofs ();
		bestD = 100000.0f;
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (e)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = !qc::VR_IsDummy (Ent (e));
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = !qc::VR_TestSkips (Ent (e));
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = qbi::vlen (E (e)->origin - E (pl1)->origin) < bestD;
			}
			if (t0 && t1)
			{
				bestD = qbi::vlen (E (e)->origin - E (pl1)->origin);
				best = e;
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		if (best != G->world.ofs ())
		{
			v0 = E (pl1)->origin + E (pl1)->view_ofs;
			QSETV (OFS_RETURN, qc::VR_Guard_Head (Ent (best)));
			QSETV (OFS_RETURN, qbi::normalize ((QV (OFS_RETURN) - E (pl1)->origin) - E (pl1)->view_ofs));
			qc::VR_Guard_Raise (Ent (best), v0, QV (OFS_RETURN));
		}
	}
#endif
	t0 = qbi::cvar_hget (G->cvarh_vr_ragdoll_active_guard) <= 0.0f;
	if (QI (t0))
	{
		return;
	}
	oldSelf = G->self.ofs ();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!pl)
			break;
		t0 = E (pl)->health > 0.0f;
		if (QI (t0))
		{
			t4 = !(!(float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED));
		}
		if (t0 && t4)
		{
			G->self = Ent (pl);
			qc::VR_Guard_Hand (game::self (), Ent (pl), qk::cVR_MainHand);
			qc::VR_Guard_Hand (game::self (), Ent (pl), qk::cVR_OffHand);
		}
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	G->self = Ent (oldSelf);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
