// vr_dents_test.cpp -- the game code of QuakeC's vr_dents_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_dents_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int flags = 76;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DentsTest_Find = 4030;
constexpr int VR_DentsTest_SwordLine = 4031;
constexpr int VR_DentsTest_Frame = 4032;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_hand_s_blow {58753}; // "a hand's blow"
constexpr game::StrImm a_pommel_strike {57833}; // "a pommel strike"
constexpr game::StrImm a_sword_by_its_blade_pommel {58755}; // "a sword by its blade, pommel first"
constexpr game::StrImm a_sword_by_its_handle_blade {58756}; // "a sword by its handle, blade first"
constexpr game::StrImm a_thrown_brick {58746}; // "a thrown brick"
constexpr game::StrImm alive {56219}; // "alive"
constexpr game::StrImm blunt {58760}; // " blunt"
constexpr game::StrImm corpse {58764}; // "corpse"
constexpr game::StrImm corpse_hp {58766}; // "corpse hp"
constexpr game::StrImm dentstest_d_s_on_s_s {58763}; // "dentstest: %d %s on %s (%s; main hand weapon %d): "
constexpr game::StrImm dentstest_d_s_on_s_the {58757}; // "dentstest: %d (%s) on %s: the line struck no corpse%s\n"
constexpr game::StrImm dentstest_no_monster_near_nl {58745}; // "dentstest: no monster near\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm five_shotgun_pellets {58754}; // "five shotgun pellets"
constexpr game::StrImm health {58767}; // "health"
constexpr game::StrImm it_lives_the_living_s_melee {58758}; // " (it lives: the living's melee is vr_melee.qc's)"
constexpr game::StrImm melee_a_cut {58762}; // "melee, a cut"
constexpr game::StrImm melee_blunt {58761}; // "melee, blunt"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm nail {57641}; // "nail"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_vr_brick1_mdl {55058}; // "progs/vr_brick1.mdl"
constexpr game::StrImm s_struck_s_2f_of_the {58759}; // "%s (struck%s, %.2f of the way from its handle to its tip)"
constexpr game::StrImm vr_dents_test {51884}; // "vr_dents_test"
constexpr game::StrImm wound_events_d_s_s_0f {58765}; // "wound events +%d (%s), %s %.0f -> %.0f\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_dents_test.qc:21
float VR_DentsTest_Find (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DentsTest_Find);
	float bestD, d, t0, t1;
	int best, e;
	glm::vec3 eye, mid, ternary, v0;
	// entity best = world;
	best = G->world.ofs ();
	// float bestD = 512;
	bestD = 512.0f;
	// for(entity e = findflags(world, flags, FL_MONSTER); e; e = findflags(e, flags, FL_MONSTER))
	e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float d = vlen((e.absmin + e.absmax) * 0.5 - p.origin);
		v0 = (E (e)->absmin + E (e)->absmax) * 0.5f;
		d = qbi::vlen (v0 - E (p)->origin);
		// if(e.takedamage && !e.vr_gib && d < bestD)
		t0 = E (e)->takedamage;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !E (e)->vr_gib;
		}
		t0 = t0 && t1;
		if (t0 && (d < bestD))
		{
			// best = e;
			best = e;
			// bestD = d;
			bestD = d;
		}
		// }
		e = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// vector eye = p.origin + p.view_ofs;
	eye = E (p)->origin + E (p)->view_ofs;
	// vector mid = (best.absmin + best.absmax) * 0.5;
	mid = (E (best)->absmin + E (best)->absmax) * 0.5f;
	// vr_dtest_dir = normalize(mid - eye);
	G->vr_dtest_dir = qbi::normalize (mid - eye);
	// traceline(eye, mid + vr_dtest_dir * 64, MOVE_HITMODEL_MELEE, p);
	bi::traceline (eye, mid + (G->vr_dtest_dir * 64.0f), qk::MOVE_HITMODEL_MELEE, p);
	// vr_dtest_at = trace_ent == best ? trace_endpos : mid;
	if (G->trace_ent.ofs () == best)
	{
		ternary = G->trace_endpos;
	}
	else
	{
		ternary = mid;
	}
	G->vr_dtest_at = ternary;
	// vr_dtest_target = best;
	G->vr_dtest_target = Ent (best);
	// return TRUE;
	return 1.0f;
}

// vr_dents_test.qc:49
void VR_DentsTest_SwordLine (Ent self, glm::vec3 xFrom, float xByBlade)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DentsTest_SwordLine);
	float len, back;
	glm::vec3 u, e1, h, t;
	// vector u = normalize(xFrom - vr_dtest_at);
	u = qbi::normalize (xFrom - G->vr_dtest_at);
	// traceline(vr_dtest_at + u * 80, vr_dtest_at, MOVE_HITGIBS | MOVE_HITMODEL_MELEE, self);
	bi::traceline (G->vr_dtest_at + (u * 80.0f), G->vr_dtest_at, 2816.0f, self);
	// if(trace_ent == vr_dtest_target)
	if (G->trace_ent == G->vr_dtest_target)
	{
		// vr_dtest_at = trace_endpos;
		G->vr_dtest_at = G->trace_endpos;
	}
	// float len = 40;
	len = 40.0f;
	// float back = VR_Melee_NearBack(VR_MTHING_SWORD);
	back = qc::VR_Melee_NearBack (qk::VR_MTHING_SWORD);
	// if(xByBlade)
	if (xByBlade != 0.0f)
	{
		// vector e1 = vr_dtest_at - u * 2;
		e1 = G->vr_dtest_at - (u * 2.0f);
		// vector h = e1 + u * len * back;
		h = e1 + ((u * len) * back);
		// vector t = h + u * len;
		t = h + (u * len);
		// vr_mline_free = TRUE;
		G->vr_mline_free = 1.0f;
		// vr_mline_back = back;
		G->vr_mline_back = back;
		// vr_mline_hs = 0.9;
		G->vr_mline_hs = 0.899999976f;
		// vr_mline_tip = FALSE;
		G->vr_mline_tip = 0.0f;
		// vr_mline_grip = e1 + (t - e1) * 0.9;
		G->vr_mline_grip = e1 + ((t - e1) * 0.899999976f);
		// vr_mline_far = e1;
		G->vr_mline_far = e1;
		// vr_mline_near = t;
		G->vr_mline_near = t;
		// };
		return;
	}
	// vr_mline_free = FALSE;
	G->vr_mline_free = 0.0f;
	// vr_mline_far = vr_dtest_at - u * 4;
	G->vr_mline_far = G->vr_dtest_at - (u * 4.0f);
	// vr_mline_grip = vr_mline_far + u * len;
	G->vr_mline_grip = G->vr_mline_far + (u * len);
	// vr_mline_near = vr_mline_grip + u * len * back;
	G->vr_mline_near = G->vr_mline_grip + ((u * len) * back);
	// };
}

// vr_dents_test.qc:82
void VR_DentsTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DentsTest_Frame);
	float t1 = F (77532); // (read before written on a path: the VM's slot)
	float n, corpse, sent, hp, ternary, i, k, ternary_77530, t0, t4;
	int p, m, what, oldSelf, oldOther, b, ternary_77510, ternary_77518, c, ternary_77520, ternary_77521, kn,
	    ternary_77524, ternary_77525, ternary_77526, ternary_77527, ternary_77528, ternary_77529;
	glm::vec3 side, off, v0;
	// float n = cvar_hget(cvarh_vr_dents_test);
	n = qbi::cvar_hget (G->cvarh_vr_dents_test);
	// if(!n)
	if (!QI (n))
	{
		// return;
		return;
	}
	// cvar_set("vr_dents_test", "0");
	bi::cvar_set (qstr::vr_dents_test, qstr::n0);
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world || !VR_DentsTest_Find(p))
	t0 = p == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = !qc::VR_DentsTest_Find (Ent (p));
	}
	if (t0 || t1)
	{
		// bprint("dentstest: no monster near\n");
		bi::bprint (qstr::dentstest_no_monster_near_nl);
		// return;
		return;
	}
	// entity m = vr_dtest_target;
	m = G->vr_dtest_target.ofs ();
	// float corpse = m.vr_corpse == 2 || m.vr_corpse_dying;
	corpse = (E (m)->vr_corpse == 2.0f) || E (m)->vr_corpse_dying;
	// float sent = vr_wound_sent;
	sent = G->vr_wound_sent;
	// float hp = corpse ? m.vr_corpse_hp : m.health;
	if (corpse != 0.0f)
	{
		ternary = E (m)->vr_corpse_hp;
	}
	else
	{
		ternary = E (m)->health;
	}
	hp = ternary;
	// vr_wound_lastkind = 0;
	G->vr_wound_lastkind = 0.0f;
	// string what = "";
	what = qstr::empty.id ();
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// self = p;
	G->self = Ent (p);
	// if(n == 1)
	if (n == 1.0f)
	{
		// what = "a thrown brick";
		what = qstr::a_thrown_brick.id ();
		// entity b = spawn();
		b = bi::spawn ().ofs ();
		// setmodel(b, "progs/vr_brick1.mdl");
		bi::setmodel (Ent (b), qstr::progs_vr_brick1_mdl);
		// setsize(b, '-3 -3 -2', '3 3 2');
		bi::setsize (Ent (b), glm::vec3 (-3.0f, -3.0f, -2.0f), glm::vec3 (3.0f, 3.0f, 2.0f));
		// setorigin(b, vr_dtest_at - vr_dtest_dir * 4);
		bi::setorigin (Ent (b), G->vr_dtest_at - (G->vr_dtest_dir * 4.0f));
		// VR_Debris_Setup(b, 2);
		qc::VR_Debris_Setup (Ent (b), 2.0f);
		// VR_Carry_Throw(b, vr_dtest_dir * 700);
		qc::VR_Carry_Throw (game::self (), Ent (b), G->vr_dtest_dir * 700.0f);
		// self = b;
		G->self = Ent (b);
		// other = m;
		G->other = Ent (m);
		// forcegrabbable_touch();
		qc::forcegrabbable_touch ();
		// else if(n == 2 || n == 3)
	}
	else if ((n == 2.0f) || (n == 3.0f))
	{
		// what = n == 2 ? "a hand's blow" : "a pommel strike";
		if (n == 2.0f)
		{
			ternary_77510 = qstr::a_hand_s_blow.id ();
		}
		else
		{
			ternary_77510 = qstr::a_pommel_strike.id ();
		}
		what = ternary_77510;
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, vr_dtest_at, vr_dtest_dir);
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, G->vr_dtest_at, G->vr_dtest_dir);
		// vr_melee_blunt = n == 3;
		G->vr_melee_blunt = n == 3.0f;
		// if(corpse)
		if (corpse != 0.0f)
		{
			// T_Damage(m, p, p, 25); // (VR_Corpse_Struck's)
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 25.0f);
			// else
			// T_Damage_VRMelee(m, p, p, 25);
		}
		else
		{
			qc::T_Damage_VRMelee (Ent (m), Ent (p), Ent (p), 25.0f);
			// vr_melee_blunt = FALSE;
		}
		G->vr_melee_blunt = 0.0f;
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// else if(n == 6)
	}
	else
	{
		if (n == 6.0f)
		{
			// what = "five shotgun pellets";
			what = qstr::five_shotgun_pellets.id ();
			// vector side = '0 0 0';
			side = glm::vec3 (0.0f, 0.0f, 0.0f);
			// side_x = vr_dtest_dir_y;
			side.x = G->vr_dtest_dir.y;
			// side_y = -vr_dtest_dir_x;
			side.y = 0.0f - G->vr_dtest_dir.x;
			// side = normalize(side);
			side = qbi::normalize (side);
			// for(float i = 0; i < 5; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < 5.0f))
					goto s273294;
				// vector off = side * ((i - 2) * 3) + '0 0 1' * (i * 1.5 - 3);
				v0 = side * ((i - 2.0f) * 3.0f);
				off = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ((i * 1.5f) - 3.0f));
				// VR_Wound_Pellet(m, vr_dtest_at + off, vr_dtest_dir, 4);
				qc::VR_Wound_Pellet (Ent (m), G->vr_dtest_at + off, G->vr_dtest_dir, 4.0f);
				// }
				i = i + 1.0f;
			}
		}
		// else if(n == 4 || n == 5)
		if ((n == 4.0f) || (n == 5.0f))
		{
			// what = n == 4 ? "a sword by its blade, pommel first" : "a sword by its handle, blade first";
			if (n == 4.0f)
			{
				ternary_77518 = qstr::a_sword_by_its_blade_pommel.id ();
			}
			else
			{
				ternary_77518 = qstr::a_sword_by_its_handle_blade.id ();
			}
			what = ternary_77518;
			// VR_DentsTest_SwordLine(p.origin + p.view_ofs, n == 4);
			qc::VR_DentsTest_SwordLine (game::self (), E (p)->origin + E (p)->view_ofs, float (n == 4.0f));
			// entity c = VR_Corpse_StrikeAlong(p, VR_MTHING_SWORD, vr_dtest_dir);
			c = qc::VR_Corpse_StrikeAlong (Ent (p), qk::VR_MTHING_SWORD, G->vr_dtest_dir).ofs ();
			// if(c == world)
			if (c == G->world.ofs ())
			{
				// corpse ? "" : " (it lives: the living's melee is vr_melee.qc's)"));
				if (corpse != 0.0f)
				{
					ternary_77520 = qstr::empty.id ();
				}
				else
				{
					ternary_77520 = qstr::it_lives_the_living_s_melee.id ();
				}
				bi::bprint (bi::sprintf (qstr::dentstest_d_s_on_s_the, n, what, E (m)->classname.bits (), ternary_77520));
				// else
				// m.vr_corpse_struck = 0;
			}
			else
			{
				Ent (m).set (&qfields::vr_corpse_struck, 0.0f);
				// VR_Corpse_Struck(cVR_MainHand, c, vr_cstrike_at, vr_dtest_dir, 400, vr_cstrike_blunt);
				qc::VR_Corpse_Struck (qk::cVR_MainHand, Ent (c), G->vr_cstrike_at, G->vr_dtest_dir, 400.0f, G->vr_cstrike_blunt);
				// what = sprintf("%s (struck%s, %.2f of the way from its handle to its tip)", what, vr_cstrike_blunt ? " blunt" : "",
				if (G->vr_cstrike_blunt != 0.0f)
				{
					ternary_77521 = qstr::blunt.id ();
				}
				else
				{
					ternary_77521 = qstr::empty.id ();
					// vr_cstrike_fh);
				}
				what = bi::sprintf (qstr::s_struck_s_2f_of_the, what, ternary_77521, G->vr_cstrike_fh).id ();
				// self = oldSelf;
			}
		}
	}
s273294:
	G->self = Ent (oldSelf);
	// other = oldOther;
	G->other = Ent (oldOther);
	// float k = vr_wound_lastkind;
	k = G->vr_wound_lastkind;
	// string kn = k == 0 ? "none" : (floor(k) == QVR_WOUND_MELEE ? (k != floor(k) ? "melee, blunt" : "melee, a cut") :
	if (k == 0.0f)
	{
		ternary_77524 = qstr::none.id ();
	}
	else
	{
		if (qbi::floor (k) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			t0 = k != qbi::floor (k);
			if (QI (t0))
			{
				ternary_77525 = qstr::melee_blunt.id ();
			}
			else
			{
				ternary_77525 = qstr::melee_a_cut.id ();
			}
			ternary_77526 = ternary_77525;
			// (floor(k) == QVR_WOUND_NAIL ? "nail" : ftos(k)));
		}
		else
		{
			if (qbi::floor (k) == qk::QVR_WOUND_NAIL)
			{
				ternary_77527 = qstr::nail.id ();
			}
			else
			{
				ternary_77527 = bi::ftos (k).id ();
			}
			ternary_77526 = ternary_77527;
		}
		ternary_77524 = ternary_77526;
	}
	kn = ternary_77524;
	// bprint(sprintf("dentstest: %d %s on %s (%s; main hand weapon %d): ", n, what, m.classname, corpse ? "corpse" : "alive",
	if (corpse != 0.0f)
	{
		ternary_77528 = qstr::corpse.id ();
	}
	else
	{
		ternary_77528 = qstr::alive.id ();
		// VRGetEntWeapon(p, cVR_MainHand)));
	}
	t0 = E (p)->weapon;
	bi::bprint (
	    bi::sprintf (qstr::dentstest_d_s_on_s_s, n, what, E (m)->classname.bits (), ternary_77528, t0 + (E (p)->weapon2 * 0.0f)));
	// bprint(sprintf("wound events +%d (%s), %s %.0f -> %.0f\n", vr_wound_sent - sent, kn, corpse ? "corpse hp" : "health",
	t4 = G->vr_wound_sent - sent;
	if (corpse != 0.0f)
	{
		ternary_77529 = qstr::corpse_hp.id ();
	}
	else
	{
		ternary_77529 = qstr::health.id ();
		// hp, corpse ? m.vr_corpse_hp : m.health));
	}
	if (corpse != 0.0f)
	{
		ternary_77530 = E (m)->vr_corpse_hp;
	}
	else
	{
		ternary_77530 = E (m)->health;
	}
	bi::bprint (bi::sprintf (qstr::wound_events_d_s_s_0f, t4, kn, ternary_77529, hp, ternary_77530));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DentsTest_Find ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DentsTest_Find (Ent (I (OFS_PARM0)));
}
void VR_DentsTest_SwordLine ()
{
	float* const qg = qcvm->globals;
	qc::VR_DentsTest_SwordLine (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_DentsTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DentsTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
