// vr_ogre_friends_test.cpp -- the game code of QuakeC's vr_ogre_friends_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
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
constexpr int vr_ogft_winding = 40828;
constexpr int vr_ogft_cross = 40831;
constexpr int vr_ogft_was = 40843;
constexpr int vr_ogft_home = 40834;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_OGFT_KindName = 21185;
constexpr int VR_OGFT_Spawn = 21186;
constexpr int VR_OGFT_Remove = 21187;
constexpr int VR_OGFT_End = 21188;
constexpr int VR_OGFT_Frame = 21189;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm always_in_the_way {73722}; // "always in the way"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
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

// vr_ogre_friends_test.qc:30
void ArrayGet_vr_ogft_ogre (float __indexg)
{
	QCPP_ENTERF (25124);
	// entity vr_ogft_ogre[3];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_ogft_ogre);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_ogft_ogre + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_ogft_ogre + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::vr_ogft_ogre + 2);
	return;
}

// vr_ogre_friends_test.qc:31
void ArrayGet_vr_ogft_friend (float __indexg)
{
	QCPP_ENTERF (25125);
	// entity vr_ogft_friend[3];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_ogft_friend);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_ogft_friend + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_ogft_friend + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::vr_ogft_friend + 2);
	return;
}

// vr_ogre_friends_test.qc:30
void ArraySet_vr_ogft_ogre (float indexs___, int value___)
{
	QCPP_ENTERF (25126);
	// entity vr_ogft_ogre[3];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_ogft_ogre[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_ogft_ogre[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_ogft_ogre[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ogre_friends_test.qc:31
void ArraySet_vr_ogft_friend (float indexs___, int value___)
{
	QCPP_ENTERF (25127);
	// entity vr_ogft_friend[3];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_ogft_friend[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_ogft_friend[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_ogft_friend[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ogre_friends_test.qc:34
void ArraySet_vr_ogft_home (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (25128);
	// vector vr_ogft_home[3];      // where it began
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_ogft_home[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_ogft_home[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_ogft_home[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ogre_friends_test.qc:32
void ArraySet_vr_ogft_winding (float indexs___, float value___)
{
	QCPP_ENTERF (25129);
	// float vr_ogft_winding[3];    // its wind-up under way
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_ogft_winding[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_ogft_winding[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_ogft_winding[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ogre_friends_test.qc:33
void ArraySet_vr_ogft_cross (float indexs___, float value___)
{
	QCPP_ENTERF (25130);
	// float vr_ogft_cross[3];      // ... its friend walks in this time
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_ogft_cross[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_ogft_cross[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_ogft_cross[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ogre_friends_test.qc:32
void ArrayGet_vr_ogft_winding (float __indexg)
{
	QCPP_ENTERF (25131);
	// float vr_ogft_winding[3];    // its wind-up under way
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_ogft_winding);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_ogft_winding + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_ogft_winding + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::vr_ogft_winding + 2);
	return;
}

// vr_ogre_friends_test.qc:33
void ArrayGet_vr_ogft_cross (float __indexg)
{
	QCPP_ENTERF (25132);
	// float vr_ogft_cross[3];      // ... its friend walks in this time
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_ogft_cross);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_ogft_cross + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_ogft_cross + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::vr_ogft_cross + 2);
	return;
}

// vr_ogre_friends_test.qc:35
void ArrayGet_vr_ogft_was (float __indexg)
{
	QCPP_ENTERF (25133);
	// vector vr_ogft_was[3];       // ... last frame
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_ogft_was);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_ogft_was + 3);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_ogft_was + 6);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::vr_ogft_was + 6);
	return;
}

// vr_ogre_friends_test.qc:35
void ArraySet_vr_ogft_was (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (25134);
	// vector vr_ogft_was[3];       // ... last frame
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_ogft_was[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_ogft_was[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_ogft_was[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ogre_friends_test.qc:34
void ArrayGet_vr_ogft_home (float __indexg)
{
	QCPP_ENTERF (25135);
	// vector vr_ogft_home[3];      // where it began
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_ogft_home);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_ogft_home + 3);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_ogft_home + 6);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::vr_ogft_home + 6);
	return;
}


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
	int was, o;
	// entity was = self;
	was = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(vr_agt_player.origin - at);
	bi::vectoyaw (E (G->vr_agt_player)->origin - at);
	QSETF (G->self, fld::angles_y, 737238, F (OFS_RETURN));
	// if(rocket)
	if (rocket != 0.0f)
	{
		// monster_ogre_rocket();
		qc::monster_ogre_rocket (game::self ());
		// else
		// monster_ogre();
	}
	else
	{
		qc::VR_AGR_StockOgre (game::self ());
		// entity o = self;
	}
	o = G->self.ofs ();
	// self = was;
	G->self = Ent (was);
	// return o;
	return Ent (o);
}

// vr_ogre_friends_test.qc:61
void VR_OGFT_Remove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_OGFT_Remove);
	float k, t0;
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	int e, n;
	// for(k = 0; k < 3; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 3.0f))
			break;
		// if(vr_ogft_ogre[k]) { remove(vr_ogft_ogre[k]); }
		t0 = (qc::ArrayGet_vr_ogft_ogre (k), F (OFS_RETURN));
		if (QI (t0))
		{
			bi::remove (Ent (QI ((qc::ArrayGet_vr_ogft_ogre (k), F (OFS_RETURN)))));
		}
		// if(vr_ogft_friend[k]) { remove(vr_ogft_friend[k]); }
		t0 = (qc::ArrayGet_vr_ogft_friend (k), F (OFS_RETURN));
		if (QI (t0))
		{
			bi::remove (Ent (QI ((qc::ArrayGet_vr_ogft_friend (k), F (OFS_RETURN)))));
		}
		// vr_ogft_ogre[k] = world;
		qc::ArraySet_vr_ogft_ogre (k, G->world.ofs ());
		// vr_ogft_friend[k] = world;
		qc::ArraySet_vr_ogft_friend (k, G->world.ofs ());
		// }
		k = k + 1.0f;
	}
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity n = nextent(e);
		n = bi::nextent (Ent (e)).ofs ();
		// if(e.classname == "ogre_grenade" || e.classname == "ogre_missile")
		t0 = QCPP_SEQ (E (e)->classname, qstr::ogre_grenade);
		if (!QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (e)->classname, qstr::ogre_missile));
		}
		if (t0 || QF (t1))
		{
			// remove(e);
			bi::remove (Ent (e));
		}
		// e = n;
		e = n;
	}
	// }
	// };
}

// vr_ogre_friends_test.qc:83
void VR_OGFT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_OGFT_End);
	float t0;
	int p;
	// localcmd(sprintf("tune vr_ogre_friendly_care %g\n", vr_ogft_care));
	bi::localcmd (bi::sprintf (qstr::tune_vr_ogre_friendly_care_g, G->vr_ogft_care));
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// p.flags = p.flags - (p.flags & FL_GODMODE);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	Ent (p).set (&qfields::flags, t0);
	// VR_Test_VerdictPart("test 204 over:");
	qc::VR_Test_VerdictPart (qstr::test_204_over);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_ogre_friends_test.qc:92
void VR_OGFT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_OGFT_Frame);
	float k, ternary, winding, ternary_77517, shots, held, share, ternary_77524, ternary_77525, t0;
	int t3 = I (87718); // (read before written on a path: the VM's slot)
	int p, f, og, was, ternary_77522, ternary_77523, t2;
	glm::vec3 fw, side, o, b, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// p.flags = p.flags | FL_GODMODE;
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// if(vr_agt_step > 0 || vr_ogft_run > 0 || vr_ogft_kind > 0)
	t0 = (G->vr_agt_step > 0.0f) || (G->vr_ogft_run > 0.0f);
	if (t0 || (G->vr_ogft_kind > 0.0f))
	{
		// setorigin(p, vr_ogft_at);
		bi::setorigin (Ent (p), G->vr_ogft_at);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_ogft_run == 0 && vr_ogft_kind == 0)
		t2 = QI (G->vr_ogft_kind == 0.0f);
		if ((G->vr_ogft_run == 0.0f) && QF (t2))
		{
			// vr_ogft_care = cvar_hget(cvarh_vr_ogre_friendly_care);
			G->vr_ogft_care = qbi::cvar_hget (G->cvarh_vr_ogre_friendly_care);
			// vr_ogft_at = p.origin;
			G->vr_ogft_at = E (p)->origin;
		}
		// if(vr_ogft_kind == 1 && !MG3_RocketOgre_Available())
		t0 = G->vr_ogft_kind == 1.0f;
		if (QI (t0))
		{
			t2 = QI (!qc::MG3_RocketOgre_Available ());
		}
		if (t0 && QF (t2))
		{
			// VR_AGT_Print("ogre friends: rocket ogre: SKIP (no Dawn of the Machine data)");
			qc::VR_AGT_Print (qstr::ogre_friends_rocket_ogre_skip_no);
			// VR_OGFT_End();
			qc::VR_OGFT_End ();
			// return;
			return;
		}
		// localcmd(sprintf("tune vr_ogre_friendly_care %g\n", vr_ogft_run == 0 ? 0 : 1));
		if (G->vr_ogft_run == 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		bi::localcmd (bi::sprintf (qstr::tune_vr_ogre_friendly_care_g, ternary));
		// makevectors('0 1 0' * p.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		// vector fw = v_forward;
		fw = G->v_forward;
		// vector side = v_right;
		side = G->v_right;
		// for(k = 0; k < 3; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 3.0f))
				break;
			// vector o = p.origin + fw * 420 + side * ((k - 1) * 140);
			v0 = E (p)->origin + (fw * 420.0f);
			o = v0 + (side * ((k - 1.0f) * 140.0f));
			// vr_ogft_ogre[k] = VR_OGFT_Spawn(o, vr_ogft_kind);
			I (OFS_RETURN) = qc::VR_OGFT_Spawn (o, G->vr_ogft_kind).ofs ();
			qc::ArraySet_vr_ogft_ogre (k, QI (F (OFS_RETURN)));
			// vr_ogft_friend[k] = VR_OGFT_Spawn(o + fw * 200, 0);
			I (OFS_RETURN) = qc::VR_OGFT_Spawn (o + (fw * 200.0f), 0.0f).ofs ();
			qc::ArraySet_vr_ogft_friend (k, QI (F (OFS_RETURN)));
			// vr_ogft_home[k] = o;
			qc::ArraySet_vr_ogft_home ((k * 3.0f) / 3.0f, o);
			// vr_ogft_winding[k] = 0;
			qc::ArraySet_vr_ogft_winding (k, 0.0f);
			// vr_ogft_cross[k] = 0;
			qc::ArraySet_vr_ogft_cross (k, 0.0f);
			// }
			k = k + 1.0f;
		}
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_ogft_until = time + 1; // (they start, on the floor)
		G->vr_ogft_until = G->time + 1.0f;
		// return;
		return;
	}
	// for(k = 0; k < 3; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 3.0f))
			break;
		// entity f = vr_ogft_friend[k];
		f = (qc::ArrayGet_vr_ogft_friend (k), I (OFS_RETURN));
		// f.nextthink = time + 0.5;
		t2 = QCPP_ADDRESS (f, fld::nextthink, 737410);
		QCPP_STOREP (t2, QI (G->time + 0.5f));
		// f.enemy = world;
		Ent (f).set (&qfields::enemy, G->world);
		// f.velocity = '0 0 0';
		Ent (f).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(vr_agt_step == 2 && f.health < 1000)
		t0 = G->vr_agt_step == 2.0f;
		if (QI (t0))
		{
			t2 = QI (E (f)->health < 1000.0f);
		}
		if (t0 && QF (t2))
		{
			// vr_ogft_hits = vr_ogft_hits + 1;
			G->vr_ogft_hits = G->vr_ogft_hits + 1.0f;
			// vr_ogft_dmg = vr_ogft_dmg + 1000 - f.health;
			t2 = QI (E (f)->health);
			G->vr_ogft_dmg = (G->vr_ogft_dmg + 1000.0f) - QF (t2);
		}
		// f.health = 1000;
		Ent (f).set (&qfields::health, 1000.0f);
		// entity og = vr_ogft_ogre[k];
		og = (qc::ArrayGet_vr_ogft_ogre (k), I (OFS_RETURN));
		// if(vr_agt_step == 2)
		if (G->vr_agt_step == 2.0f)
		{
			// og.enemy = p;
			Ent (og).set (&qfields::enemy, Ent (p));
			// og.oldenemy = world;
			Ent (og).set (&qfields::oldenemy, G->world);
			// og.health = max(og.health, 200);
			F (OFS_RETURN) = qbi::max_ (E (og)->health, 200.0f);
			Ent (og).set (&qfields::health, F (OFS_RETURN));
		}
		// float winding = ((vr_agt_step == 2) && ((og.think == ogre_nail2) || (og.think == ogre_nail3) || (og.think == ogre_nail4) ||
		t0 = G->vr_agt_step == 2.0f;
		if (QI (t0))
		{
			t2 = QI (E (og)->think == G->ogre_nail2);
			if (!t2)
			{
				t3 = QI (E (og)->think == G->ogre_nail3);
			}
			t2 = QI (QF (t2) || QF (t3));
			if (!t2)
			{
				t3 = QI (E (og)->think == G->ogre_nail4);
			}
			t2 = QI (QF (t2) || QF (t3));
			if (!t2)
			{
				// (og.think == ogre_nail5) || (og.think == ogre_nail6) || (og.think == ogre_nail7)));
				t3 = QI (E (og)->think == G->ogre_nail5);
			}
			t2 = QI (QF (t2) || QF (t3));
			if (!t2)
			{
				t3 = QI (E (og)->think == G->ogre_nail6);
			}
			t2 = QI (QF (t2) || QF (t3));
			if (!t2)
			{
				t3 = QI (E (og)->think == G->ogre_nail7);
			}
			t2 = QI (QF (t2) || QF (t3));
		}
		winding = t0 && QF (t2);
		// if(winding && !vr_ogft_winding[k])
		t0 = winding != 0.0f;
		if (QI (t0))
		{
			t0 = !(qc::ArrayGet_vr_ogft_winding (k), F (OFS_RETURN));
		}
		if (winding && t0)
		{
			// vr_ogft_cross[k] = ((vr_ogft_run == 2) || (random() < 0.5));
			t0 = G->vr_ogft_run == 2.0f;
			if (!QI (t0))
			{
				t2 = QI (qbi::random () < 0.5f);
			}
			qc::ArraySet_vr_ogft_cross (k, float (t0 || QF (t2)));
			// vr_ogft_crossed = vr_ogft_crossed + vr_ogft_cross[k];
			qc::ArrayGet_vr_ogft_cross (k);
			G->vr_ogft_crossed = G->vr_ogft_crossed + F (OFS_RETURN);
		}
		// vr_ogft_winding[k] = winding;
		qc::ArraySet_vr_ogft_winding (k, winding);
		// if(og.attack_state == AS_SLIDING && vr_agt_step == 2)
		if ((E (og)->attack_state == G->VR_ATT_DAGGER_) && (G->vr_agt_step == 2.0f))
		{
			// vr_ogft_slid = vr_ogft_slid + vlen(og.origin - vr_ogft_was[k]);
			v0 = E (og)->origin;
			F (OFS_RETURN) = qbi::vlen (v0 - (qc::ArrayGet_vr_ogft_was ((k * 3.0f) / 3.0f), QV (OFS_RETURN)));
			G->vr_ogft_slid = G->vr_ogft_slid + F (OFS_RETURN);
		}
		// vr_ogft_was[k] = og.origin;
		qc::ArraySet_vr_ogft_was ((k * 3.0f) / 3.0f, E (og)->origin);
		// if(vlen(p.origin - og.origin) < 300)
		t0 = qbi::vlen (E (p)->origin - E (og)->origin) < 300.0f;
		if (QI (t0))
		{
			// setorigin(og, vr_ogft_home[k]); // (kept far off: up close it would swing, not shoot)
			qc::ArrayGet_vr_ogft_home ((k * 3.0f) / 3.0f);
			bi::setorigin (Ent (og), QV (OFS_RETURN));
		}
		// vector b = p.origin - og.origin;
		b = E (p)->origin - E (og)->origin;
		// b_z = 0;
		b.z = 0.0f;
		// b = normalize(b);
		b = qbi::normalize (b);
		// setorigin(f, og.origin + b * ((winding && vr_ogft_cross[k]) ? 110 : -200));
		v0 = E (og)->origin;
		if (winding != 0.0f)
		{
			qc::ArrayGet_vr_ogft_cross (k);
		}
		if (winding && F (OFS_RETURN))
		{
			ternary_77517 = 110.0f;
		}
		else
		{
			ternary_77517 = -200.0f;
		}
		bi::setorigin (Ent (f), v0 + (b * ternary_77517));
		// }
		k = k + 1.0f;
	}
	// if(time < vr_ogft_until)
	if (G->time < G->vr_ogft_until)
	{
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// for(k = 0; k < 3; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 3.0f))
				break;
			// entity was = self;
			was = G->self.ofs ();
			// self = vr_ogft_ogre[k];
			G->self = Ent ((qc::ArrayGet_vr_ogft_ogre (k), I (OFS_RETURN)));
			// self.enemy = p;
			game::self ().set (&qfields::enemy, Ent (p));
			// FoundTarget();
			qc::FoundTarget (game::self ());
			// self = was;
			G->self = Ent (was);
			// }
			k = k + 1.0f;
		}
		// vr_ogft_hits = 0;
		G->vr_ogft_hits = 0.0f;
		// vr_ogft_dmg = 0;
		G->vr_ogft_dmg = 0.0f;
		// vr_ogft_slid = 0;
		G->vr_ogft_slid = 0.0f;
		// vr_ogft_crossed = 0;
		G->vr_ogft_crossed = 0.0f;
		// vr_ogft_shots0 = vr_ogre_ff_shots;
		G->vr_ogft_shots0 = G->vr_ogre_ff_shots;
		// vr_ogft_held0 = vr_ogre_ff_held;
		G->vr_ogft_held0 = G->vr_ogre_ff_held;
		// vr_ogft_until = time + VR_OGFT_TIME;
		G->vr_ogft_until = G->time + G->IID_LAVA_NAILGUN_;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// float shots = vr_ogre_ff_shots - vr_ogft_shots0;
	shots = G->vr_ogre_ff_shots - G->vr_ogft_shots0;
	// float held = vr_ogre_ff_held - vr_ogft_held0;
	held = G->vr_ogre_ff_held - G->vr_ogft_held0;
	// float share = vr_ogft_hits / max(1, vr_ogft_crossed);
	share = G->vr_ogft_hits / qbi::max_ (1.0f, G->vr_ogft_crossed);
	// VR_AGT_Print(sprintf("ogre friends %s %s: %g friendly hits (%g damage; %.2f per the %g wind-ups it walked into)", VR_OGFT_KindName(),
	I (OFS_RETURN) = qc::VR_OGFT_KindName ().id ();
	// vr_ogft_run == 0 ? "careless" : vr_ogft_run == 1 ? "careful" : "always in the way", vr_ogft_hits, vr_ogft_dmg, share, vr_ogft_crossed));
	t2 = QI (F (OFS_RETURN));
	if (G->vr_ogft_run == 0.0f)
	{
		ternary_77522 = qstr::careless.id ();
	}
	else
	{
		if (G->vr_ogft_run == 1.0f)
		{
			ternary_77523 = qstr::careful.id ();
		}
		else
		{
			ternary_77523 = qstr::always_in_the_way.id ();
		}
		ternary_77522 = ternary_77523;
	}
	qc::VR_AGT_Print (game::Str (QI (
	    bi::sprintf (qstr::ogre_friends_s_s_g_friendly, t2, ternary_77522, G->vr_ogft_hits, G->vr_ogft_dmg, share, G->vr_ogft_crossed)
	        .bits ())));
	// VR_AGT_Print(sprintf("ogre friends %s: %g shots (%.1f a minute an ogre), %g held", VR_OGFT_KindName(), shots, shots * 60 / (VR_OGFT_TIME * 3), held));
	I (OFS_RETURN) = qc::VR_OGFT_KindName ().id ();
	qc::VR_AGT_Print (game::Str (QI (
	    bi::sprintf (qstr::ogre_friends_s_g_shots_1f, F (OFS_RETURN), shots, (shots * 60.0f) / 90.0f, held).bits ())));
	// if(vr_ogft_run == 0)
	if (G->vr_ogft_run == 0.0f)
	{
		// vr_ogft_careless_hits = vr_ogft_hits;
		G->vr_ogft_careless_hits = G->vr_ogft_hits;
		// vr_ogft_careless_share = share;
		G->vr_ogft_careless_share = share;
		// vr_ogft_careless_shots = shots;
		G->vr_ogft_careless_shots = shots;
		// VR_AGT_Check(sprintf("ogre friends %s careless: its shots go into them (%g hits, %g held)", VR_OGFT_KindName(), vr_ogft_hits, held),
		I (OFS_RETURN) = qc::VR_OGFT_KindName ().id ();
		bi::sprintf (qstr::ogre_friends_s_careless_its_shots, F (OFS_RETURN), G->vr_ogft_hits, held);
		// vr_ogft_hits > 0 && held == 0);
		qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float ((G->vr_ogft_hits > 0.0f) && (held == 0.0f)));
		// else if(vr_ogft_run == 1)
	}
	else if (G->vr_ogft_run == 1.0f)
	{
		// VR_AGT_Check(sprintf("ogre friends %s careful: %g hits against %g, %g shots + %g held against %g shots, strafed %.0f units", VR_OGFT_KindName(),
		I (OFS_RETURN) = qc::VR_OGFT_KindName ().id ();
		// vr_ogft_hits, vr_ogft_careless_hits, shots, held, vr_ogft_careless_shots, vr_ogft_slid),
		bi::sprintf (qstr::ogre_friends_s_careful_g_hits,
		             F (OFS_RETURN),
		             G->vr_ogft_hits,
		             G->vr_ogft_careless_hits,
		             shots,
		             held,
		             G->vr_ogft_careless_shots,
		             G->vr_ogft_slid);
		// share * 2 <= vr_ogft_careless_share && shots >= vr_ogft_careless_shots * VR_OGFT_RATE &&
		t0 = (share * 2.0f) <= G->vr_ogft_careless_share;
		t2 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t3 = QI (shots >= (G->vr_ogft_careless_shots * G->VR_COUNTER_PULSE_EVERY_));
		}
		t0 = t0 && QF (t3);
		if (QI (t0))
		{
			// shots / (vr_ogft_kind ? 2 : 1) + held >= (vr_ogft_careless_shots / (vr_ogft_kind ? 2 : 1)) * VR_OGFT_TRIES && held > 0 && vr_ogft_slid > 0);
			if (G->vr_ogft_kind != 0.0f)
			{
				ternary_77524 = 2.0f;
			}
			else
			{
				ternary_77524 = 1.0f;
			}
			t3 = QI ((shots / ternary_77524) + held);
			if (G->vr_ogft_kind != 0.0f)
			{
				ternary_77525 = 2.0f;
			}
			else
			{
				ternary_77525 = 1.0f;
			}
			t3 = QI (QF (t3) >= ((G->vr_ogft_careless_shots / ternary_77525) * G->VR_SLAP_RADIAL_));
		}
		t0 = t0 && QF (t3);
		t0 = t0 && (held > 0.0f);
		qc::VR_AGT_Check (game::Str (t2), float (t0 && (G->vr_ogft_slid > 0.0f)));
		// else
		// VR_AGT_Check(sprintf("ogre friends %s always in the way: still fires (%g shots against %g careless), %g held", VR_OGFT_KindName(),
	}
	else
	{
		I (OFS_RETURN) = qc::VR_OGFT_KindName ().id ();
		// shots, vr_ogft_careless_shots, held), shots >= 3 && held > 0);
		bi::sprintf (qstr::ogre_friends_s_always_in_the, F (OFS_RETURN), shots, G->vr_ogft_careless_shots, held);
		qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float ((shots >= 3.0f) && (held > 0.0f)));
		// VR_OGFT_Remove();
	}
	qc::VR_OGFT_Remove ();
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// vr_ogft_run = vr_ogft_run + 1;
	G->vr_ogft_run = G->vr_ogft_run + 1.0f;
	// if(vr_ogft_run > 2)
	if (G->vr_ogft_run > 2.0f)
	{
		// vr_ogft_run = 0;
		G->vr_ogft_run = 0.0f;
		// vr_ogft_kind = vr_ogft_kind + 1;
		G->vr_ogft_kind = G->vr_ogft_kind + 1.0f;
		// if(vr_ogft_kind > 1)
		if (G->vr_ogft_kind > 1.0f)
		{
			// vr_ogft_kind = 0;
			G->vr_ogft_kind = 0.0f;
			// VR_OGFT_End();
			qc::VR_OGFT_End ();
		}
		// };
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_ogft_ogre ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ogft_ogre (F (OFS_PARM0));
}
void ArrayGet_vr_ogft_friend ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ogft_friend (F (OFS_PARM0));
}
void ArraySet_vr_ogft_ogre ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ogft_ogre (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_ogft_friend ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ogft_friend (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_ogft_home ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ogft_home (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_ogft_winding ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ogft_winding (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_ogft_cross ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ogft_cross (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_ogft_winding ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ogft_winding (F (OFS_PARM0));
}
void ArrayGet_vr_ogft_cross ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ogft_cross (F (OFS_PARM0));
}
void ArrayGet_vr_ogft_was ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ogft_was (F (OFS_PARM0));
}
void ArraySet_vr_ogft_was ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ogft_was (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_ogft_home ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ogft_home (F (OFS_PARM0));
}
void VR_OGFT_KindName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_OGFT_KindName ().id ();
}
void VR_OGFT_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_OGFT_Spawn (QV (OFS_PARM0), F (OFS_PARM1)).ofs ();
}
void VR_OGFT_Remove ()
{
	float* const qg = qcvm->globals;
	qc::VR_OGFT_Remove ();
	QCPP_DONEG ();
}
void VR_OGFT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_OGFT_End ();
	QCPP_DONEG ();
}
void VR_OGFT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_OGFT_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
