// vr_ogre_friends_test.cpp -- the game code of QuakeC's vr_ogre_friends_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_mg3.h"
#include "gview/vr_ogre_friends_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_ogft_ogre = 40822;
constexpr int vr_ogft_friend = 40825;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int nextthink = 46;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_OGFT_KindName = 21185;
constexpr int VR_OGFT_Spawn = 21186;
constexpr int VR_OGFT_Remove = 21187;
constexpr int VR_OGFT_End = 21188;
constexpr int VR_OGFT_Frame = 21189;
constexpr int ogre_nail2 = 5672;
constexpr int ogre_nail3 = 5673;
constexpr int ogre_nail4 = 5674;
constexpr int ogre_nail5 = 5675;
constexpr int ogre_nail6 = 5676;
constexpr int ogre_nail7 = 5677;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm always_in_the_way {73722}; // "always in the way"
constexpr game::StrImm careful {73721}; // "careful"
constexpr game::StrImm careless {73720}; // "careless"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm ogre {55674}; // "ogre"
constexpr game::StrImm ogre_friends_rocket_ogre_skip_no {73710}; // "ogre friends: rocket ogre: SKIP (no Dawn of the Machine d..."
constexpr game::StrImm ogre_friends_s_always_in_the {73726}; // "ogre friends %s always in the way: still fires (%g shots ..."
constexpr game::StrImm ogre_friends_s_careful_g_hits {73725}; // "ogre friends %s careful: %g hits against %g, %g shots + %..."
constexpr game::StrImm ogre_friends_s_careless_its_shots {73724}; // "ogre friends %s careless: its shots go into them (%g hits..."
constexpr game::StrImm ogre_friends_s_g_shots_1f {73723}; // "ogre friends %s: %g shots (%.1f a minute an ogre), %g held"
constexpr game::StrImm ogre_friends_s_s_g_friendly {73719}; // "ogre friends %s %s: %g friendly hits (%g damage; %.2f per..."
constexpr game::StrImm ogre_grenade {56879}; // "ogre_grenade"
constexpr game::StrImm ogre_missile {63000}; // "ogre_missile"
constexpr game::StrImm rocket_ogre {73703}; // "rocket ogre"
constexpr game::StrImm test_204_over {73709}; // "test 204 over:"
constexpr game::StrImm tune_vr_ogre_friendly_care_g {73708}; // "tune vr_ogre_friendly_care %g\n"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_ogre_friends_test.qc:38
game::Str VR_OGFT_KindName ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_OGFT_KindName);
	int ternary;
	// string() VR_OGFT_KindName = { return vr_ogft_kind ? "rocket ogre" : "ogre"; };
	if (G->vr_ogft_kind != 0.0f)
	{
		ternary = qstr::rocket_ogre.id ();
		return game::Str (ternary);
	}
	ternary = qstr::ogre.id ();
	return game::Str (ternary);
}

// vr_ogre_friends_test.qc:42
Ent VR_OGFT_Spawn (glm::vec3 at, float rocket)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_OGFT_Spawn);
	int was = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at);
	bi::vectoyaw (E (G->vr_agt_player)->origin - at);
	QSETF (G->self, fld::angles_y, 737238, F (OFS_RETURN));
	if (rocket != 0.0f)
	{
		qc::monster_ogre_rocket (game::self ());
	}
	else
	{
		qc::VR_AGR_StockOgre (game::self ());
	}
	int o = G->self.ofs ();
	G->self = Ent (was);
	return Ent (o);
}

// vr_ogre_friends_test.qc:61
void VR_OGFT_Remove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_OGFT_Remove);
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	float k = 0.0f;
	while (frame.turn () && (k < 3.0f))
	{
		if (QI (F (g::vr_ogft_ogre + game::arrayIndex (k, 3))))
		{
			bi::remove (Ent (QI (F (g::vr_ogft_ogre + game::arrayIndex (k, 3)))));
		}
		if (QI (F (g::vr_ogft_friend + game::arrayIndex (k, 3))))
		{
			bi::remove (Ent (QI (F (g::vr_ogft_friend + game::arrayIndex (k, 3)))));
		}
		game::ref (G->vr_ogft_ogre, k) = G->world.ofs ();
		game::ref (G->vr_ogft_friend, k) = G->world.ofs ();
		k = k + 1.0f;
	}
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int n = bi::nextent (Ent (e)).ofs ();
		float t0 = QCPP_SEQ (E (e)->classname, qstr::ogre_grenade);
		if (!QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (e)->classname, qstr::ogre_missile));
		}
		if (t0 || QF (t1))
		{
			bi::remove (Ent (e));
		}
		e = n;
	}
}

// vr_ogre_friends_test.qc:83
void VR_OGFT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_OGFT_End);
	bi::localcmd (bi::sprintf (qstr::tune_vr_ogre_friendly_care_g, G->vr_ogft_care));
	int p = G->vr_agt_player.ofs ();
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
	qc::VR_Test_VerdictPart (qstr::test_204_over);
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}

// vr_ogre_friends_test.qc:92
void VR_OGFT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_OGFT_Frame);
	float k, t0;
	int t3 = I (87718); // (read before written on a path: the VM's slot)
	int t2;
	glm::vec3 v0;
	int p = G->vr_agt_player.ofs ();
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	if ((G->vr_agt_step > 0.0f) || (G->vr_ogft_run > 0.0f) || (G->vr_ogft_kind > 0.0f))
	{
		bi::setorigin (Ent (p), G->vr_ogft_at);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (G->vr_agt_step == 0.0f)
	{
		if ((G->vr_ogft_run == 0.0f) && (G->vr_ogft_kind == 0.0f))
		{
			G->vr_ogft_care = qbi::cvar_hget (G->cvarh_vr_ogre_friendly_care);
			G->vr_ogft_at = E (p)->origin;
		}
		if ((G->vr_ogft_kind == 1.0f) && !qc::MG3_RocketOgre_Available ())
		{
			qc::VR_AGT_Print (qstr::ogre_friends_rocket_ogre_skip_no);
			qc::VR_OGFT_End ();
			return;
		}
		bi::localcmd (bi::sprintf (qstr::tune_vr_ogre_friendly_care_g, G->vr_ogft_run == 0.0f ? 0.0f : 1.0f));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		glm::vec3 fw = G->v_forward;
		glm::vec3 side = G->v_right;
		k = 0.0f;
		while (frame.turn () && (k < 3.0f))
		{
			glm::vec3 o = (E (p)->origin + (fw * 420.0f)) + (side * ((k - 1.0f) * 140.0f));
			I (OFS_RETURN) = qc::VR_OGFT_Spawn (o, G->vr_ogft_kind).ofs ();
			game::ref (G->vr_ogft_ogre, k) = QI (F (OFS_RETURN));
			I (OFS_RETURN) = qc::VR_OGFT_Spawn (o + (fw * 200.0f), 0.0f).ofs ();
			game::ref (G->vr_ogft_friend, k) = QI (F (OFS_RETURN));
			game::ref (G->vr_ogft_home, (k * 3.0f) / 3.0f) = o;
			game::ref (G->vr_ogft_winding, k) = 0.0f;
			game::ref (G->vr_ogft_cross, k) = 0.0f;
			k = k + 1.0f;
		}
		G->vr_agt_step = 1.0f;
		// (they start, on the floor)
		G->vr_ogft_until = G->time + 1.0f;
		return;
	}
	k = 0.0f;
	while (frame.turn () && (k < 3.0f))
	{
		int f = game::at (G->vr_ogft_friend, k);
		t2 = QCPP_ADDRESS (f, fld::nextthink, 737410);
		QCPP_STOREP (t2, QI (G->time + 0.5f));
		Ent (f).set (&qfields::enemy, G->world);
		Ent (f).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		t0 = G->vr_agt_step == 2.0f;
		if (QI (t0))
		{
			t2 = QI (E (f)->health < 1000.0f);
		}
		if (t0 && QF (t2))
		{
			G->vr_ogft_hits = G->vr_ogft_hits + 1.0f;
			t2 = QI (E (f)->health);
			G->vr_ogft_dmg = (G->vr_ogft_dmg + 1000.0f) - QF (t2);
		}
		Ent (f).set (&qfields::health, 1000.0f);
		int og = (I (OFS_RETURN) = game::at (G->vr_ogft_ogre, k));
		if (G->vr_agt_step == 2.0f)
		{
			Ent (og).set (&qfields::enemy, Ent (p));
			Ent (og).set (&qfields::oldenemy, G->world);
			F (OFS_RETURN) = qbi::max_ (E (og)->health, 200.0f);
			Ent (og).set (&qfields::health, F (OFS_RETURN));
		}
		t0 = G->vr_agt_step == 2.0f;
		if (QI (t0))
		{
			t2 = QI (E (og)->think == game::Fn (fnum::ogre_nail2));
			if (!t2)
			{
				t3 = QI (E (og)->think == game::Fn (fnum::ogre_nail3));
			}
			t2 = QI (QF (t2) || QF (t3));
			if (!t2)
			{
				t3 = QI (E (og)->think == game::Fn (fnum::ogre_nail4));
			}
			t2 = QI (QF (t2) || QF (t3));
			if (!t2)
			{
				t3 = QI (E (og)->think == game::Fn (fnum::ogre_nail5));
			}
			t2 = QI (QF (t2) || QF (t3));
			if (!t2)
			{
				t3 = QI (E (og)->think == game::Fn (fnum::ogre_nail6));
			}
			t2 = QI (QF (t2) || QF (t3));
			if (!t2)
			{
				t3 = QI (E (og)->think == game::Fn (fnum::ogre_nail7));
			}
			t2 = QI (QF (t2) || QF (t3));
		}
		float winding = t0 && QF (t2);
		if (winding && !(F (OFS_RETURN) = game::at (G->vr_ogft_winding, k)))
		{
			t0 = G->vr_ogft_run == 2.0f;
			if (!QI (t0))
			{
				t2 = QI (qbi::random () < 0.5f);
			}
			game::ref (G->vr_ogft_cross, k) = float (t0 || QF (t2));
			F (OFS_RETURN) = game::at (G->vr_ogft_cross, k);
			G->vr_ogft_crossed = G->vr_ogft_crossed + F (OFS_RETURN);
		}
		game::ref (G->vr_ogft_winding, k) = winding;
		if ((E (og)->attack_state == qk::AS_SLIDING) && (G->vr_agt_step == 2.0f))
		{
			v0 = E (og)->origin;
			F (OFS_RETURN) = qbi::vlen (v0 - qcpp_slotv (qg, game::at (G->vr_ogft_was, (k * 3.0f) / 3.0f)));
			G->vr_ogft_slid = G->vr_ogft_slid + F (OFS_RETURN);
		}
		game::ref (G->vr_ogft_was, (k * 3.0f) / 3.0f) = E (og)->origin;
		if (qbi::vlen (E (p)->origin - E (og)->origin) < 300.0f)
		{
			// (kept far off: up close it would swing, not shoot)
			QSETV (OFS_RETURN, game::at (G->vr_ogft_home, (k * 3.0f) / 3.0f));
			bi::setorigin (Ent (og), QV (OFS_RETURN));
		}
		glm::vec3 b = E (p)->origin - E (og)->origin;
		b.z = 0.0f;
		b = qbi::normalize (b);
		v0 = E (og)->origin;
		if (winding != 0.0f)
		{
			F (OFS_RETURN) = game::at (G->vr_ogft_cross, k);
		}
		bi::setorigin (Ent (f), v0 + (b * (winding && F (OFS_RETURN) ? 110.0f : -200.0f)));
		k = k + 1.0f;
	}
	if (G->time < G->vr_ogft_until)
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		k = 0.0f;
		while (frame.turn () && (k < 3.0f))
		{
			int was = G->self.ofs ();
			G->self = Ent (game::at (G->vr_ogft_ogre, k));
			game::self ().set (&qfields::enemy, Ent (p));
			qc::FoundTarget (game::self ());
			G->self = Ent (was);
			k = k + 1.0f;
		}
		G->vr_ogft_hits = 0.0f;
		G->vr_ogft_dmg = 0.0f;
		G->vr_ogft_slid = 0.0f;
		G->vr_ogft_crossed = 0.0f;
		G->vr_ogft_shots0 = G->vr_ogre_ff_shots;
		G->vr_ogft_held0 = G->vr_ogre_ff_held;
		G->vr_ogft_until = G->time + qk::VR_OGFT_TIME;
		G->vr_agt_step = 2.0f;
		return;
	}
	float shots = G->vr_ogre_ff_shots - G->vr_ogft_shots0;
	float held = G->vr_ogre_ff_held - G->vr_ogft_held0;
	float share = G->vr_ogft_hits / qbi::max_ (1.0f, G->vr_ogft_crossed);
	t2 = qc::VR_OGFT_KindName ().id ();
	int ternary_77522 = G->vr_ogft_run == 0.0f
	                        ? qstr::careless.id ()
	                        : (G->vr_ogft_run == 1.0f ? qstr::careful.id () : qstr::always_in_the_way.id ());
	qc::VR_AGT_Print (game::Str (QI (
	    bi::sprintf (qstr::ogre_friends_s_s_g_friendly, t2, ternary_77522, G->vr_ogft_hits, G->vr_ogft_dmg, share, G->vr_ogft_crossed)
	        .bits ())));
	// VR_AGT_Print(sprintf("ogre friends %s: %g shots (%.1f a minute an ogre), %g held", VR_OGFT_KindName(), shots, shots * 60 / (VR_OGFT_TIME * 3), held));
	int t91 = qc::VR_OGFT_KindName ().id ();
	qc::VR_AGT_Print (game::Str (
	    QI (bi::sprintf (qstr::ogre_friends_s_g_shots_1f, QF (t91), shots, (shots * 60.0f) / 90.0f, held).bits ())));
	if (G->vr_ogft_run == 0.0f)
	{
		G->vr_ogft_careless_hits = G->vr_ogft_hits;
		G->vr_ogft_careless_share = share;
		G->vr_ogft_careless_shots = shots;
		I (OFS_RETURN) = qc::VR_OGFT_KindName ().id ();
		bi::sprintf (qstr::ogre_friends_s_careless_its_shots, F (OFS_RETURN), G->vr_ogft_hits, held);
		qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float ((G->vr_ogft_hits > 0.0f) && (held == 0.0f)));
	}
	else if (G->vr_ogft_run == 1.0f)
	{
		I (OFS_RETURN) = qc::VR_OGFT_KindName ().id ();
		bi::sprintf (qstr::ogre_friends_s_careful_g_hits,
		             F (OFS_RETURN),
		             G->vr_ogft_hits,
		             G->vr_ogft_careless_hits,
		             shots,
		             held,
		             G->vr_ogft_careless_shots,
		             G->vr_ogft_slid);
		t0 = (share * 2.0f) <= G->vr_ogft_careless_share;
		t2 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t3 = QI (shots >= (G->vr_ogft_careless_shots * qk::VR_OGFT_RATE));
		}
		t0 = t0 && QF (t3);
		if (QI (t0))
		{
			t3 = QI ((shots / (G->vr_ogft_kind != 0.0f ? 2.0f : 1.0f)) + held);
			t3 = QI (QF (t3) >= ((G->vr_ogft_careless_shots / (G->vr_ogft_kind != 0.0f ? 2.0f : 1.0f)) * qk::VR_OGFT_TRIES));
		}
		qc::VR_AGT_Check (game::Str (t2), float (t0 && QF (t3) && (held > 0.0f) && (G->vr_ogft_slid > 0.0f)));
	}
	else
	{
		I (OFS_RETURN) = qc::VR_OGFT_KindName ().id ();
		bi::sprintf (qstr::ogre_friends_s_always_in_the, F (OFS_RETURN), shots, G->vr_ogft_careless_shots, held);
		qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float ((shots >= 3.0f) && (held > 0.0f)));
	}
	qc::VR_OGFT_Remove ();
	G->vr_agt_step = 0.0f;
	G->vr_ogft_run = G->vr_ogft_run + 1.0f;
	if (G->vr_ogft_run > 2.0f)
	{
		G->vr_ogft_run = 0.0f;
		G->vr_ogft_kind = G->vr_ogft_kind + 1.0f;
		if (G->vr_ogft_kind > 1.0f)
		{
			G->vr_ogft_kind = 0.0f;
			qc::VR_OGFT_End ();
		}
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
