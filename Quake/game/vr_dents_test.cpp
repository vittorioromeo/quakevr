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
namespace fld
{
constexpr int flags = 76;
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DentsTest_Find = 4030;
constexpr int VR_DentsTest_SwordLine = 4031;
constexpr int VR_DentsTest_Frame = 4032;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_dents_test.qc:21
float VR_DentsTest_Find (Ent p)
{
	QCPP_FN (VR_DentsTest_Find);
	glm::vec3 ternary;
	int best = G->world.ofs ();
	float bestD = 512.0f;
	int e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
	while (frame.turn () && e)
	{
		glm::vec3 v0 = (E (e)->absmin + E (e)->absmax) * 0.5f;
		float d = qbi::vlen (v0 - E (p)->origin);
		if (E (e)->takedamage && !E (e)->vr_gib && (d < bestD))
		{
			best = e;
			bestD = d;
		}
		e = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
	}
	if (best == G->world.ofs ())
	{
		return 0.0f;
	}
	glm::vec3 eye = E (p)->origin + E (p)->view_ofs;
	glm::vec3 mid = (E (best)->absmin + E (best)->absmax) * 0.5f;
	G->vr_dtest_dir = qbi::normalize (mid - eye);
	bi::traceline (eye, mid + (G->vr_dtest_dir * 64.0f), qk::MOVE_HITMODEL_MELEE, p);
	if (G->trace_ent.ofs () == best)
	{
		ternary = G->trace_endpos;
	}
	else
	{
		ternary = mid;
	}
	G->vr_dtest_at = ternary;
	G->vr_dtest_target = Ent (best);
	return 1.0f;
}

// vr_dents_test.qc:49
void VR_DentsTest_SwordLine (Ent self, glm::vec3 xFrom, float xByBlade)
{
	QCPP_FN (VR_DentsTest_SwordLine);
	glm::vec3 u = qbi::normalize (xFrom - G->vr_dtest_at);
	// traceline(vr_dtest_at + u * 80, vr_dtest_at, MOVE_HITGIBS | MOVE_HITMODEL_MELEE, self);
	bi::traceline (G->vr_dtest_at + (u * 80.0f), G->vr_dtest_at, 2816.0f, self);
	if (G->trace_ent == G->vr_dtest_target)
	{
		G->vr_dtest_at = G->trace_endpos;
	}
	float len = 40.0f;
	float back = qc::VR_Melee_NearBack (qk::VR_MTHING_SWORD);
	if (xByBlade != 0.0f)
	{
		glm::vec3 e1 = G->vr_dtest_at - (u * 2.0f);
		glm::vec3 h = e1 + ((u * len) * back);
		glm::vec3 t = h + (u * len);
		G->vr_mline_free = 1.0f;
		G->vr_mline_back = back;
		G->vr_mline_hs = 0.899999976f;
		G->vr_mline_tip = 0.0f;
		G->vr_mline_grip = e1 + ((t - e1) * 0.899999976f);
		G->vr_mline_far = e1;
		G->vr_mline_near = t;
		return;
	}
	G->vr_mline_free = 0.0f;
	G->vr_mline_far = G->vr_dtest_at - (u * 4.0f);
	G->vr_mline_grip = G->vr_mline_far + (u * len);
	G->vr_mline_near = G->vr_mline_grip + ((u * len) * back);
}

// vr_dents_test.qc:82
void VR_DentsTest_Frame ()
{
	QCPP_FN (VR_DentsTest_Frame);
	float t1 = F (77532); // (read before written on a path: the VM's slot)
	float n, corpse, sent, hp, ternary, i, k, ternary_77530, t0, t4;
	int p, m, what, oldSelf, oldOther, b, ternary_77510, ternary_77518, c, ternary_77520, ternary_77521, kn,
	    ternary_77524, ternary_77525, ternary_77526, ternary_77527, ternary_77528, ternary_77529;
	glm::vec3 side, off, v0;
	n = qbi::cvar_hget (G->cvarh_vr_dents_test);
	if (!QI (n))
	{
		return;
	}
	bi::cvar_set (QS ("vr_dents_test"), QS ("0"));
	p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	t0 = p == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = !qc::VR_DentsTest_Find (Ent (p));
	}
	if (t0 || t1)
	{
		bi::bprint (QS ("dentstest: no monster near\n"));
		return;
	}
	m = G->vr_dtest_target.ofs ();
	corpse = (E (m)->vr_corpse == 2.0f) || E (m)->vr_corpse_dying;
	sent = G->vr_wound_sent;
	if (corpse != 0.0f)
	{
		ternary = E (m)->vr_corpse_hp;
	}
	else
	{
		ternary = E (m)->health;
	}
	hp = ternary;
	G->vr_wound_lastkind = 0.0f;
	what = QS ("").id ();
	oldSelf = G->self.ofs ();
	oldOther = G->other.ofs ();
	G->self = Ent (p);
	if (n == 1.0f)
	{
		what = QS ("a thrown brick").id ();
		b = bi::spawn ().ofs ();
		bi::setmodel (Ent (b), QS ("progs/vr_brick1.mdl"));
		bi::setsize (Ent (b), glm::vec3 (-3.0f, -3.0f, -2.0f), glm::vec3 (3.0f, 3.0f, 2.0f));
		bi::setorigin (Ent (b), G->vr_dtest_at - (G->vr_dtest_dir * 4.0f));
		qc::VR_Debris_Setup (Ent (b), 2.0f);
		qc::VR_Carry_Throw (game::self (), Ent (b), G->vr_dtest_dir * 700.0f);
		G->self = Ent (b);
		G->other = Ent (m);
		qc::forcegrabbable_touch ();
	}
	else if ((n == 2.0f) || (n == 3.0f))
	{
		if (n == 2.0f)
		{
			ternary_77510 = QS ("a hand's blow").id ();
		}
		else
		{
			ternary_77510 = QS ("a pommel strike").id ();
		}
		what = ternary_77510;
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, G->vr_dtest_at, G->vr_dtest_dir);
		G->vr_melee_blunt = n == 3.0f;
		if (corpse != 0.0f)
		{
			// (VR_Corpse_Struck's)
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 25.0f);
		}
		else
		{
			qc::T_Damage_VRMelee (Ent (m), Ent (p), Ent (p), 25.0f);
		}
		G->vr_melee_blunt = 0.0f;
		qc::VR_Hit_End ();
	}
	else
	{
		if (n == 6.0f)
		{
			what = QS ("five shotgun pellets").id ();
			side = glm::vec3 (0.0f, 0.0f, 0.0f);
			side.x = G->vr_dtest_dir.y;
			side.y = 0.0f - G->vr_dtest_dir.x;
			side = qbi::normalize (side);
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < 5.0f))
					goto s273294;
				v0 = side * ((i - 2.0f) * 3.0f);
				off = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ((i * 1.5f) - 3.0f));
				qc::VR_Wound_Pellet (Ent (m), G->vr_dtest_at + off, G->vr_dtest_dir, 4.0f);
				i = i + 1.0f;
			}
		}
		if ((n == 4.0f) || (n == 5.0f))
		{
			if (n == 4.0f)
			{
				ternary_77518 = QS ("a sword by its blade, pommel first").id ();
			}
			else
			{
				ternary_77518 = QS ("a sword by its handle, blade first").id ();
			}
			what = ternary_77518;
			qc::VR_DentsTest_SwordLine (game::self (), E (p)->origin + E (p)->view_ofs, float (n == 4.0f));
			c = qc::VR_Corpse_StrikeAlong (Ent (p), qk::VR_MTHING_SWORD, G->vr_dtest_dir).ofs ();
			if (c == G->world.ofs ())
			{
				if (corpse != 0.0f)
				{
					ternary_77520 = QS ("").id ();
				}
				else
				{
					ternary_77520 = QS (" (it lives: the living's melee is vr_melee.qc's)").id ();
				}
				bi::bprint (bi::sprintf (QS ("dentstest: %d (%s) on %s: the line struck no corpse%s\n"),
				                         n,
				                         what,
				                         E (m)->classname.bits (),
				                         ternary_77520));
			}
			else
			{
				Ent (m).set (&qfields::vr_corpse_struck, 0.0f);
				qc::VR_Corpse_Struck (qk::cVR_MainHand, Ent (c), G->vr_cstrike_at, G->vr_dtest_dir, 400.0f, G->vr_cstrike_blunt);
				if (G->vr_cstrike_blunt != 0.0f)
				{
					ternary_77521 = QS (" blunt").id ();
				}
				else
				{
					ternary_77521 = QS ("").id ();
				}
				what = bi::sprintf (QS ("%s (struck%s, %.2f of the way from its handle to its tip)"),
				                    what,
				                    ternary_77521,
				                    G->vr_cstrike_fh)
				           .id ();
			}
		}
	}
s273294:
	G->self = Ent (oldSelf);
	G->other = Ent (oldOther);
	k = G->vr_wound_lastkind;
	if (k == 0.0f)
	{
		ternary_77524 = QS ("none").id ();
	}
	else
	{
		if (qbi::floor (k) == qk::QVR_WOUND_MELEE)
		{
			t0 = k != qbi::floor (k);
			if (QI (t0))
			{
				ternary_77525 = QS ("melee, blunt").id ();
			}
			else
			{
				ternary_77525 = QS ("melee, a cut").id ();
			}
			ternary_77526 = ternary_77525;
		}
		else
		{
			if (qbi::floor (k) == qk::QVR_WOUND_NAIL)
			{
				ternary_77527 = QS ("nail").id ();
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
	if (corpse != 0.0f)
	{
		ternary_77528 = QS ("corpse").id ();
	}
	else
	{
		ternary_77528 = QS ("alive").id ();
		// VRGetEntWeapon(p, cVR_MainHand)));
	}
	t0 = E (p)->weapon;
	bi::bprint (bi::sprintf (QS ("dentstest: %d %s on %s (%s; main hand weapon %d): "),
	                         n,
	                         what,
	                         E (m)->classname.bits (),
	                         ternary_77528,
	                         t0 + (E (p)->weapon2 * 0.0f)));
	t4 = G->vr_wound_sent - sent;
	if (corpse != 0.0f)
	{
		ternary_77529 = QS ("corpse hp").id ();
	}
	else
	{
		ternary_77529 = QS ("health").id ();
	}
	if (corpse != 0.0f)
	{
		ternary_77530 = E (m)->vr_corpse_hp;
	}
	else
	{
		ternary_77530 = E (m)->health;
	}
	bi::bprint (bi::sprintf (QS ("wound events +%d (%s), %s %.0f -> %.0f\n"), t4, kn, ternary_77529, hp, ternary_77530));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
