// vr_hitreact.cpp -- the game code of QuakeC's vr_hitreact.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_melee.h"
#include "gview/vr_hitreact.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_dmgflags.h"

namespace
{
namespace g
{
} // namespace g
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
constexpr game::StrImm vr_burn {55234}; // "vr_burn"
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
	// if(e == multi_ent) // (AddMultiDamage made it the blast's target)
	if (e == G->multi_ent)
	{
		// hit_pelhits = hit_pelhits + 1;
		G->hit_pelhits = G->hit_pelhits + 1.0f;
		// hit_pelsum = hit_pelsum + at;
		G->hit_pelsum = G->hit_pelsum + at;
		// hit_peldir = hit_peldir + dir;
		G->hit_peldir = G->hit_peldir + dir;
	}
	// };
}

// vr_hitreact.qc:29
glm::vec3 VR_Hit_PelletAt (Ent xTarg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_PelletAt);
	glm::vec3 ternary;
	// return (hit_blast && hit_pelhits > 0 && multi_ent == xTarg) ? hit_pelsum * (1 / hit_pelhits) : '0 0 0';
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
	float f;
	// if(m.vr_hr_until <= time || m.vr_hr_until <= m.vr_hr_start)
	if (E (m)->vr_hr_until <= G->time || E (m)->vr_hr_until <= E (m)->vr_hr_start)
	{
		// return 1;
		return 1.0f;
	}
	// float f = (time - m.vr_hr_start) / (m.vr_hr_until - m.vr_hr_start);
	f = (G->time - E (m)->vr_hr_start) / (E (m)->vr_hr_until - E (m)->vr_hr_start);
	// return m.vr_hr_slow + (1 - m.vr_hr_slow) * f;
	return E (m)->vr_hr_slow + ((1.0f - E (m)->vr_hr_slow) * f);
}

// vr_hitreact.qc:46
float VR_HitReact_Dist (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitReact_Dist);
	float moved, scale, t0, t1;
	int ternary;
	glm::vec3 hitch;
	// if(self.vr_hr_until <= time)
	if (self->vr_hr_until <= G->time)
	{
		// self.vr_hr_hitch = '0 0 0'; // (its window over: a hitch not taken in it is stale)
		self.set (&qfields::vr_hr_hitch, glm::vec3 (0.0f, 0.0f, 0.0f));
		// return dist;
		return dist;
	}
	// if(self.vr_hr_hitch != '0 0 0')
	if (qvne (self->vr_hr_hitch, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// vector hitch = self.vr_hr_hitch;
		hitch = self->vr_hr_hitch;
		// self.vr_hr_hitch = '0 0 0';
		self.set (&qfields::vr_hr_hitch, glm::vec3 (0.0f, 0.0f, 0.0f));
		// float moved = walkmove(vectoyaw(hitch), vlen(hitch));
		t0 = bi::vectoyaw (hitch);
		moved = bi::walkmove (t0, qbi::vlen (hitch));
		// if(cvar_hget(cvarh_vr_hit_react_debug))
		t0 = qbi::cvar_hget (G->cvarh_vr_hit_react_debug) != 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("hitslow: %s hitch %.1f units %s\n", self.classname, vlen(hitch), moved ? "taken" : "blocked"));
			t1 = qbi::vlen (hitch);
			if (moved != 0.0f)
			{
				ternary = qstr::taken.id ();
			}
			else
			{
				ternary = qstr::blocked.id ();
			}
			bi::dprint (bi::sprintf (qstr::hitslow_s_hitch_1f_units_s, self->classname.bits (), t1, ternary));
		}
		// float scale = VR_HitReact_Scale(self);
	}
	scale = qc::VR_HitReact_Scale (self);
	// if(cvar_hget(cvarh_vr_hit_react_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_hit_react_debug) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("hitslow: %s step %.2f x %.2f\n", self.classname, dist, scale));
		bi::dprint (bi::sprintf (qstr::hitslow_s_step_2f_x_2f, self->classname.bits (), dist, scale));
	}
	// return dist * scale;
	return dist * scale;
}

// vr_hitreact.qc:79
void VR_HitReact_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitReact_Hit);
	float t1 = F (83838); // (read before written on a path: the VM's slot)
	float part, share;
	glm::vec3 at, dir;
	bool t0;
	// if(take <= 0 || !(targ.flags & FL_MONSTER) || targ.health <= 0 || targ.vr_knockdown || !cvar_hget(cvarh_vr_hit_react))
	t0 = take <= 0.0f;
	if (!t0)
	{
		t1 = !(float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	}
	t0 = (t0 || t1) || E (targ)->health <= 0.0f;
	t1 = E (targ)->vr_knockdown;
	if ((t0 || t1) || !qbi::cvar_hget (G->cvarh_vr_hit_react))
	{
		// return;
		return;
	}
	// if(hit_kind == QVR_HITKIND_BLEED || inflictor.classname == "vr_burn" || inflictor == world)
	// (sysdmg: by the hit's flags: VR_Hit_NoImpulse: a bleed, the world's, a burn's tick, AD's flame)
	if (qc::VR_Hit_NoImpulse (inflictor))
	{
		// return;
		return;
	}
	// VR_HitReact_Where(targ, inflictor, attacker);
	qc::VR_HitReact_Where (targ, inflictor, attacker);
	// vector at = vr_hr_at;
	at = G->vr_hr_at;
	// vector dir = vr_hr_dir;
	dir = G->vr_hr_dir;
	// float part = vr_hr_part;
	part = G->vr_hr_part;
	// float share = take / max(targ.max_health, 1);
	share = take / qbi::max_ (E (targ)->max_health, 1.0f);
	// share = min(max(share, 0), 1);
	share = qbi::min_ (qbi::max_ (share, 0.0f), 1.0f);
	// hitreact(targ, at, dir, part, min(255, take), share);
	bi::hitreact (targ, at, dir, part, qbi::min_ (255.0f, take), share);
	// VR_HitReact_Slow(targ, at, dir, part, share);
	qc::VR_HitReact_Slow (targ, at, dir, part, share);
	// };
}

// vr_hitreact.qc:102
void VR_HitReact_Slow (Ent targ, glm::vec3 at, glm::vec3 dir, float part, float share)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitReact_Slow);
	float s, slow, dur, now;
	int t0;
	glm::vec3 side, flat, v0;
	// targ.vr_hr_hitch = '0 0 0';
	targ.set (&qfields::vr_hr_hitch, glm::vec3 (0.0f, 0.0f, 0.0f));
	// float s = min(1, 1.4 * sqrt(share)) * cvar_hget(cvarh_vr_hit_react_slow);
	t0 = QI (1.39999998f * qbi::sqrt (share));
	t0 = QI (qbi::min_ (1.0f, QF (t0)));
	s = QF (t0) * qbi::cvar_hget (G->cvarh_vr_hit_react_slow);
	// if(s <= 0)
	if (s <= 0.0f)
	{
		// return;
		return;
	}
	// float slow = 1 - 0.35 * s;
	slow = 1.0f - (0.349999994f * s);
	// float dur = 0.3;
	dur = 0.300000012f;
	// if(part == 3)
	if (part == 3.0f)
	{
		// slow = 1 - 0.6 * s;
		slow = 1.0f - (0.600000024f * s);
		// dur = 0.5;
		dur = 0.5f;
		// vector side = at - targ.origin;
		side = at - E (targ)->origin;
		// vector flat = dir;
		flat = dir;
		// flat_z = 0;
		flat.z = 0.0f;
		// side_z = 0;
		side.z = 0.0f;
		// if(flat != '0 0 0')
		if (qvne (flat, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// flat = normalize(flat);
			flat = qbi::normalize (flat);
			// side = side - flat * (side * flat);
			side = side - (flat * qdot (side, flat));
		}
		// if(side != '0 0 0')
		if (qvne (side, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// targ.vr_hr_hitch = normalize(side) * (4 * s) + flat * (2 * s);
			v0 = qbi::normalize (side) * (4.0f * s);
			v0 = v0 + (flat * (2.0f * s));
			targ.set (&qfields::vr_hr_hitch, v0);
		}
		// else if(part == 2)
	}
	else if (part == 2.0f)
	{
		// slow = 1 - 0.15 * s;
		slow = 1.0f - (0.150000006f * s);
		// dur = 0.25;
		dur = 0.25f;
	}
	// float now = VR_HitReact_Scale(targ);
	now = qc::VR_HitReact_Scale (targ);
	// targ.vr_hr_slow = min(now, slow);
	targ.set (&qfields::vr_hr_slow, qbi::min_ (now, slow));
	// targ.vr_hr_start = time;
	targ.set (&qfields::vr_hr_start, G->time);
	// targ.vr_hr_until = time + dur;
	targ.set (&qfields::vr_hr_until, G->time + dur);
	// if(cvar_hget(cvarh_vr_hit_react_debug))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_hit_react_debug) != 0.0f);
	if (t0)
	{
		// targ.vr_hr_slow, dur));
		bi::dprint (
		    bi::sprintf (qstr::hitslow_s_part_g_share_2f, E (targ)->classname.bits (), part, share, E (targ)->vr_hr_slow, dur));
	}
	// };
}

// vr_hitreact.qc:151
void VR_HitReact_Where (Ent targ, Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitReact_Where);
	float part;
	glm::vec3 mid, at, dir, pelAt;
	bool t0;
	// vector mid = (targ.absmin + targ.absmax) * 0.5;
	mid = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
	// VR_Hit_Where(targ, inflictor, attacker, hit_dir); // (the one rule: the wounds' and the gore's too)
	qc::VR_Hit_Where (targ, inflictor, attacker, G->hit_dir);
	// vector at = hit_where;
	at = G->hit_where;
	// vector dir = hit_whereway;
	dir = G->hit_whereway;
	// float part = -1;
	part = -1.0f;
	// if(VR_Hit_On(targ))
	t0 = qc::VR_Hit_On (targ) != 0.0f;
	if (t0)
	{
		// part = hit_zone;
		part = G->hit_zone;
	}
	// if(VR_Hit_Pellets() > 0)
	t0 = qc::VR_Hit_Pellets () > 0.0f;
	if (t0)
	{
		// part = VR_Hit_PelletPart(TRUE);
		part = qc::VR_Hit_PelletPart (G->TRUE_);
		// vector pelAt = VR_Hit_PelletAt(targ);
		pelAt = qc::VR_Hit_PelletAt (targ);
		// if(pelAt != '0 0 0')
		if (qvne (pelAt, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// at = pelAt;
			at = pelAt;
			// dir = hit_peldir;
			dir = G->hit_peldir;
		}
		// if(VR_Hit_Blast(inflictor, attacker))
	}
	t0 = qc::VR_Hit_Blast (inflictor, attacker) != 0.0f;
	if (t0)
	{
		// part = -1; // (a blast: VR_Hit_Where's nearest point of its box, pushed away from it)
		part = -1.0f;
	}
	// if(dir == '0 0 0')
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// dir = mid - (attacker.absmin + attacker.absmax) * 0.5;
		dir = mid - ((E (attacker)->absmin + E (attacker)->absmax) * 0.5f);
	}
	// vr_hr_at = at;
	G->vr_hr_at = at;
	// vr_hr_dir = normalize(dir);
	G->vr_hr_dir = qbi::normalize (dir);
	// vr_hr_part = part;
	G->vr_hr_part = part;
	// };
}

// vr_hitreact.qc:216
glm::vec3 VR_Guard_Head (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Guard_Head);
	float ternary, t0;
	glm::vec3 v0;
	// if(isragdoll(m))
	t0 = bi::isragdoll (m) != 0.0f;
	if (QI (t0))
	{
		// return ragdollcut(m, 6);
		return bi::ragdollcut (m, 6.0f);
	}
	// return m.origin + '0 0 1' * (m.view_ofs_z > 0 ? m.view_ofs_z : m.maxs_z * 0.8);
	v0 = E (m)->origin;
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
	// if(isragdoll(m))
	t0 = bi::isragdoll (m) != 0.0f;
	if (QI (t0))
	{
		// if(!ragdollguard(m, at, VR_GUARD_HOLD))
		t0 = bi::ragdollguard (m, at, G->VR_MELEE_POMMEL_SWORD_);
		if (QI (t0))
			goto s262206;
		// return;
		return;
	}
	// hitreact(m, at, dir, VR_GUARD_PART, VR_GUARD_HOLD * 100, 1);
	bi::hitreact (m, at, dir, G->QVR_HS_RIGHT_UPPER_HOLSTER_, 60.0000038f, 1.0f);
	// if(cvar_hget(cvarh_vr_hit_react_debug))
s262206:
	t0 = qbi::cvar_hget (G->cvarh_vr_hit_react_debug) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("guard: %s %s guards its head (a hand at %v)\n", m.classname, isragdoll(m) ? "(a ragdoll)" : "standing",
		t0 = bi::isragdoll (m) != 0.0f;
		if (QI (t0))
		{
			ternary = qstr::a_ragdoll.id ();
		}
		else
		{
			ternary = qstr::standing.id ();
			// at));
		}
		bi::dprint (bi::sprintf (qstr::guard_s_s_guards_its_head, E (m)->classname.bits (), ternary, at));
	}
	// };
}

// vr_hitreact.qc:249
float VR_Guard_Aware (Ent m, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Guard_Aware);
	int t2;
	glm::vec3 d, f;
	// if(m.enemy != pl)
	if (E (m)->enemy != pl)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector d = pl.origin - m.origin;
	d = E (pl)->origin - E (m)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// if(vlen(d) < 1)
	t2 = QI (qbi::vlen (d) < 1.0f);
	if (t2)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// vector f = m.angles;
	f = E (m)->angles;
	// f_x = 0;
	f.x = 0.0f;
	// makevectors(f);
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
	float speed, chance, len2, f, ternary, t1, t3;
	int m;
	glm::vec3 hv, hp, ahead, head, seg;
	// vector hv = VRGetHandVel(xHand);
	hv = (self->handvel * float (xHand != G->cVR_OffHand)) + (self->offhandvel * float (xHand == G->cVR_OffHand));
	// float speed = vlen(hv);
	speed = qbi::vlen (hv);
	// if(speed < VR_Melee_MinSpeed() || VR_Melee_Thing(pl, xHand) == VR_MTHING_NONE)
	t1 = speed < qc::VR_Melee_MinSpeed ();
	if (!QI (t1))
	{
		F (OFS_RETURN) = qc::VR_Melee_Thing (pl, xHand);
		t2 = F (OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (t1 || t2)
	{
		// return;
		return;
	}
	// vector hp = VRGetHandPos(xHand);
	hp = (self->handpos * float (xHand != G->cVR_OffHand)) + (self->offhandpos * float (xHand == G->cVR_OffHand));
	// vector ahead = hp + hv * (VR_GUARD_UPM * VR_GUARD_AHEAD);
	ahead = hp + (hv * 6.4000001f);
	// float chance = cvar_hget(cvarh_vr_ragdoll_active_guard);
	chance = qbi::cvar_hget (G->cvarh_vr_ragdoll_active_guard);
	// entity m = findradius(hp, VR_GUARD_NEAR + speed * VR_GUARD_UPM * VR_GUARD_AHEAD + 48);
	m = bi::findradius (hp, (G->VR_GUARD_NEAR_ + ((speed * G->FL_MONSTER_) * G->VR_CARRY_GRIP_WINDOW_)) + 48.0f).ofs ();
	// while(m)
	for (;;)
	{
		frame.loop ();
		if (!m)
			break;
		// if((m.flags & FL_MONSTER) && m.health > 0 && time >= m.vr_guard_next && !VR_IsDummy(m) && canragdoll(m) &&
		t2 = (float)((int)E (m)->flags & (int)G->FL_MONSTER_);
		t3 = t2 != 0.0f;
		if (QI (t3))
		{
			t3 = E (m)->health > 0.0f;
		}
		t2 = t2 && t3;
		if (QI (t2))
		{
			t3 = G->time >= E (m)->vr_guard_next;
		}
		t2 = t2 && t3;
		if (QI (t2))
		{
			t3 = !qc::VR_IsDummy (Ent (m));
		}
		t2 = t2 && t3;
		if (QI (t2))
		{
			bi::canragdoll (Ent (m));
		}
		t2 = t2 && F (OFS_RETURN);
		if (QI (t2))
		{
			// VR_Guard_Aware(m, pl) && !VR_AGPar_Guards(m))
			F (OFS_RETURN) = qc::VR_Guard_Aware (Ent (m), pl);
		}
		t2 = t2 && F (OFS_RETURN);
		if (QI (t2))
		{
			t3 = !qc::VR_AGPar_Guards (Ent (m));
		}
		if (t2 && t3)
		{
			// vector head = VR_Guard_Head(m);
			head = qc::VR_Guard_Head (Ent (m));
			// vector seg = ahead - hp;
			seg = ahead - hp;
			// float len2 = seg * seg;
			len2 = qdot (seg, seg);
			// float f = len2 > 0.01 ? min(1, max(0, ((head - hp) * seg) / len2)) : 0;
			if (len2 > 0.00999999978f)
			{
				t2 = qbi::min_ (1.0f, qbi::max_ (0.0f, qdot (head - hp, seg) / len2));
				ternary = t2;
			}
			else
			{
				ternary = 0.0f;
			}
			f = ternary;
			// if(vlen(head - (hp + seg * f)) < VR_GUARD_NEAR && (head - hp) * hv > 0)
			F (OFS_RETURN) = qbi::vlen (head - (hp + (seg * f)));
			t2 = F (OFS_RETURN) < G->VR_GUARD_NEAR_;
			if (QI (t2))
			{
				t3 = qdot (head - hp, hv) > 0.0f;
			}
			if (t2 && t3)
			{
				// m.vr_guard_next = time + VR_GUARD_HOLD;
				Ent (m).set (&qfields::vr_guard_next, G->time + G->VR_MELEE_POMMEL_SWORD_);
				// if(random() < chance)
				t2 = qbi::random () < chance;
				if (QI (t2))
				{
					// VR_Guard_Raise(m, hp, normalize(hv));
					QSETV (OFS_RETURN, qbi::normalize (hv));
					qc::VR_Guard_Raise (Ent (m), hp, QV (OFS_RETURN));
				}
				// m = m.chain;
			}
		}
		m = E (m)->chain.ofs ();
	}
	// }
	// };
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
	// float want = cvar_hget(cvarh_vr_test_guard);
	want = qbi::cvar_hget (G->cvarh_vr_test_guard);
	// if(want >= 1)
	if (want >= 1.0f)
	{
		// cvar_set("vr_test_guard", "0");
		bi::cvar_set (qstr::vr_test_guard, qstr::n0);
		// entity pl1 = VR_Player();
		pl1 = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// entity best = world;
		best = G->world.ofs ();
		// float bestD = 100000;
		bestD = 100000.0f;
		// entity e = nextent(world);
		e = bi::nextent (G->world).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if((e.flags & FL_MONSTER) && e.health > 0 && !VR_IsDummy(e) && !VR_TestSkips(e) && vlen(e.origin - pl1.origin) < bestD)
			t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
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
				// bestD = vlen(e.origin - pl1.origin);
				bestD = qbi::vlen (E (e)->origin - E (pl1)->origin);
				// best = e;
				best = e;
			}
			// e = nextent(e);
			e = bi::nextent (Ent (e)).ofs ();
		}
		// }
		// if(best != world)
		if (best != G->world.ofs ())
		{
			// VR_Guard_Raise(best, pl1.origin + pl1.view_ofs, normalize(VR_Guard_Head(best) - pl1.origin - pl1.view_ofs));
			v0 = E (pl1)->origin + E (pl1)->view_ofs;
			QSETV (OFS_RETURN, qc::VR_Guard_Head (Ent (best)));
			QSETV (OFS_RETURN, qbi::normalize ((QV (OFS_RETURN) - E (pl1)->origin) - E (pl1)->view_ofs));
			qc::VR_Guard_Raise (Ent (best), v0, QV (OFS_RETURN));
		}
	}
#endif
	// if(cvar_hget(cvarh_vr_ragdoll_active_guard) <= 0)
	t0 = qbi::cvar_hget (G->cvarh_vr_ragdoll_active_guard) <= 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(pl)
	for (;;)
	{
		frame.loop ();
		if (!pl)
			break;
		// if(pl.health > 0 && VRHandsTracked(pl))
		t0 = E (pl)->health > 0.0f;
		if (QI (t0))
		{
			t4 = !(!(float)((int)E (pl)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
		}
		if (t0 && t4)
		{
			// self = pl;
			G->self = Ent (pl);
			// VR_Guard_Hand(pl, cVR_MainHand);
			qc::VR_Guard_Hand (game::self (), Ent (pl), G->TRUE_);
			// VR_Guard_Hand(pl, cVR_OffHand);
			qc::VR_Guard_Hand (game::self (), Ent (pl), G->cVR_OffHand);
		}
		// pl = VR_NextPlayer(pl);
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	// }
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HitReact_Pellet ()
{
	float* const qg = qcvm->globals;
	qc::VR_HitReact_Pellet (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Hit_PelletAt ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Hit_PelletAt (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_HitReact_Scale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HitReact_Scale (Ent (I (OFS_PARM0)));
}
void VR_HitReact_Dist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HitReact_Dist (game::self (), F (OFS_PARM0));
}
void VR_HitReact_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_HitReact_Hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_HitReact_Slow ()
{
	float* const qg = qcvm->globals;
	qc::VR_HitReact_Slow (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_HitReact_Where ()
{
	float* const qg = qcvm->globals;
	qc::VR_HitReact_Where (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Guard_Head ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Guard_Head (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_Guard_Raise ()
{
	float* const qg = qcvm->globals;
	qc::VR_Guard_Raise (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Guard_Aware ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Guard_Aware (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Guard_Hand ()
{
	float* const qg = qcvm->globals;
	qc::VR_Guard_Hand (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Guard_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Guard_Frame ();
	QCPP_DONEG ();
}
} // namespace qct
