// vr_ownclash_test.cpp -- the game code of QuakeC's vr_ownclash_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_melee.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_ownclash_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int mh_pp = 6507;
constexpr int mh_cp = 6534;
} // namespace g
namespace fld
{
constexpr int mh_pp = 1184;
constexpr int mh_cp = 1211;
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Clash_TestLay = 21036;
constexpr int VR_Clash_TestCase = 21037;
constexpr int VR_Clash_TestAll = 21038;
constexpr int VR_Clash_E2EPlace = 21039;
constexpr int VR_Clash_E2EGap = 21040;
constexpr int VR_Clash_E2EFrame = 21041;
constexpr int VR_Clash_TestFrame = 21042;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ownclash_test.qc:15
void VR_Clash_TestLay (Ent self, float xMain, float xOff, float xSpeed, float xRest)
{
	QCPP_FN (VR_Clash_TestLay);
	glm::vec3 o = self->origin + glm::vec3 (0.0f, 0.0f, 20.0f);
	float t0 = qc::VR_Clash_Radius (qc::VR_Clash_MatOf (xMain));
	float r = t0 + qc::VR_Clash_Radius (qc::VR_Clash_MatOf (xOff));
	float d = (xSpeed * qc::VRMetersToUnits ()) * qk::VR_CLASH_TEST_DT;
	float z0 = xRest != 0.0f ? r * 0.5f : r + (d * 0.5f);
	int b = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
	Ent (b).set (&qfields::mh_thing, xMain);
	Ent (b).set (&qfields::mh_n, 2.0f);
	Ent (b).set (&qfields::mh_fresh, 1.0f);
	Ent (b).set (&qfields::mh_dt, qk::VR_CLASH_TEST_DT);
	QSETV3 (b, fld::mh_pp, 721887, (o + glm::vec3 (40.0f, -20.0f, 0.0f)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * z0));
	QSETV3 (b, I (g::mh_pp + 3), 721892, (o + glm::vec3 (40.0f, 20.0f, 0.0f)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * z0));
	QSETV3 (b, fld::mh_cp, 721898, (o + glm::vec3 (40.0f, -20.0f, 0.0f)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * (z0 - d)));
	QSETV3 (b, I (g::mh_cp + 3), 721904, (o + glm::vec3 (40.0f, 20.0f, 0.0f)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * (z0 - d)));
	b = qc::VR_Blow (self, qk::cVR_OffHand).ofs ();
	Ent (b).set (&qfields::mh_thing, xOff);
	Ent (b).set (&qfields::mh_n, 2.0f);
	Ent (b).set (&qfields::mh_fresh, 1.0f);
	Ent (b).set (&qfields::mh_dt, qk::VR_CLASH_TEST_DT);
	QSETV3 (b, fld::mh_pp, 721918, o + glm::vec3 (20.0f, 0.0f, 0.0f));
	QSETV3 (b, I (g::mh_pp + 3), 721921, o + glm::vec3 (60.0f, 0.0f, 0.0f));
	QSETV3 (b, fld::mh_cp, 721924, E (b)->mh_pp_0_);
	QSETV3 (b, I (g::mh_cp + 3), 721927, QCPP_LOADV3 (b, I (g::mh_pp + 3)));
	G->vr_clash_test_at = (o + glm::vec3 (40.0f, 0.0f, 0.0f)) + (glm::vec3 (0.0f, 0.0f, 0.5f) * r);
}

// vr_ownclash_test.qc:43
float VR_Clash_TestCase (Ent self, float xMain, float xOff, float xSpeed, float xRest, float xKeepCool)
{
	QCPP_FN (VR_Clash_TestCase);
	qc::VR_Clash_TestLay (self, xMain, xOff, xSpeed, xRest);
	if (!QI (xKeepCool))
	{
		self.set (&qfields::vr_clash_next, 0.0f);
	}
	float was = G->vr_clash_n;
	G->vr_clash_snd = QS ("");
	qc::VR_Clash_Frame (self);
	return G->vr_clash_n > was;
}

// vr_ownclash_test.qc:56
void VR_Clash_TestAll (Ent self)
{
	QCPP_FN (VR_Clash_TestAll);
	qc::VR_Test_Begin (QS ("clashtest"));
	float melee = qbi::cvar_hget (G->cvarh_vr_clash_melee);
	float ranged = qbi::cvar_hget (G->cvarh_vr_clash_ranged);
	float need = qbi::cvar_hget (G->cvarh_vr_clash_speed);
	bi::cvar_set (QS ("vr_clash_melee"), QS ("1"));
	bi::cvar_set (QS ("vr_clash_ranged"), QS ("1"));
	bi::cvar_set (QS ("vr_clash_speed"), QS ("1.5"));
	float sparks0 = G->vr_clash_nsparks;
	float tinks0 = G->vr_clash_ntinks;
	float hit = qc::VR_Clash_TestCase (self, qk::VR_MTHING_SWORD, qk::VR_MTHING_SWORD, 6.0f, 0.0f, 0.0f);
	bi::sprintf (QS ("swords at 6 m/s clash (%.2f m/s measured)"), G->vr_clash_spd);
	qc::VR_Test_Check (hit, Str (QI (F (OFS_RETURN))));
	float t0 = qbi::fabs (G->vr_clash_spd - 6.0f) < 0.600000024f;
	bi::sprintf (QS ("its speed measured %.2f m/s, swung 6"), G->vr_clash_spd);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (G->vr_clash_nsparks > sparks0) && (G->vr_clash_sparked > 0.0f);
	bi::sprintf (QS ("swords spark (%.0f)"), G->vr_clash_sparked);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Check (float (G->vr_clash_ntinks > tinks0), QS ("swords tink"));
	// (impactsound picks one of a set: its family's name)
	t0 = bi::strstrofs (G->vr_clash_snd, QS ("axhit"), 0.0f) >= 0.0f;
	bi::sprintf (QS ("swords ring with the blade's clang (%s)"), G->vr_clash_snd);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = qbi::vlen (G->vr_clash_x - G->vr_clash_test_at) < 2.0f;
	F (OFS_RETURN) = qbi::vlen (G->vr_clash_x - G->vr_clash_test_at);
	bi::sprintf (QS ("at the meeting point (%.2f units off)"), F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	float fastSparks = G->vr_clash_sparked;
	float fastVol = G->vr_clash_vol;
	qc::VR_Test_Check (float (!qc::VR_Clash_TestCase (self, qk::VR_MTHING_SWORD, qk::VR_MTHING_SWORD, 6.0f, 0.0f, 1.0f)),
	                   QS ("none again within the cooldown"));
	qc::VR_Clash_TestCase (self, qk::VR_MTHING_SWORD, qk::VR_MTHING_SWORD, 2.5f, 0.0f, 0.0f);
	t0 = (G->vr_clash_sparked > 0.0f) && (G->vr_clash_sparked < fastSparks) && (G->vr_clash_vol < fastVol);
	bi::sprintf (QS ("2.5 m/s: fewer sparks (%.0f, at 6 %.0f), quieter (%.2f, at 6 %.2f)"),
	             G->vr_clash_sparked,
	             fastSparks,
	             G->vr_clash_vol,
	             fastVol);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	float slow0 = G->vr_clash_slow;
	qc::VR_Test_Check (float (!qc::VR_Clash_TestCase (self, qk::VR_MTHING_SWORD, qk::VR_MTHING_SWORD, 0.800000012f, 0.0f, 0.0f)),
	                   QS ("swords at 0.8 m/s: none"));
	qc::VR_Test_Check (float (G->vr_clash_slow > slow0), QS ("... counted as a meeting too slow"));
	qc::VR_Test_Check (float (!qc::VR_Clash_TestCase (self, qk::VR_MTHING_SWORD, qk::VR_MTHING_SWORD, 6.0f, 1.0f, 0.0f)),
	                   QS ("touching already: none"));
	sparks0 = G->vr_clash_nsparks;
	tinks0 = G->vr_clash_ntinks;
	hit = qc::VR_Clash_TestCase (self, qk::VR_MTHING_GUN, qk::VR_MTHING_GUN, 6.0f, 0.0f, 0.0f);
	qc::VR_Test_Check (hit, QS ("guns at 6 m/s clash"));
	qc::VR_Test_Check (float ((G->vr_clash_nsparks == sparks0) && (G->vr_clash_sparked == 0.0f)), QS ("guns: no sparks"));
	qc::VR_Test_Check (float (G->vr_clash_ntinks == tinks0), QS ("guns: no tink"));
	t0 = bi::strstrofs (G->vr_clash_snd, QS ("metal_l"), 0.0f) >= 0.0f;
	bi::sprintf (QS ("guns: the dull light metal knock (%s)"), G->vr_clash_snd);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Clash_TestCase (self, qk::VR_MTHING_SWORD, qk::VR_MTHING_GUN, 6.0f, 0.0f, 0.0f);
	bool t1 = G->vr_clash_sparked < fastSparks;
	t0 = (G->vr_clash_sparked > 0.0f) && t1;
	bi::sprintf (QS ("sword on gun: fewer sparks (%.0f)"), G->vr_clash_sparked);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = bi::strstrofs (G->vr_clash_snd, QS ("metal_h"), 0.0f) >= 0.0f;
	bi::sprintf (QS ("sword on gun: the clank (%s)"), G->vr_clash_snd);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Clash_TestCase (self, qk::VR_MTHING_CLUB, qk::VR_MTHING_SWORD, 6.0f, 0.0f, 0.0f);
	t0 = G->vr_clash_sparked == 0.0f && bi::strstrofs (G->vr_clash_snd, QS ("wood_m"), 0.0f) >= 0.0f;
	bi::sprintf (QS ("club on sword: a thud, no sparks (%s)"), G->vr_clash_snd);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (QS ("vr_clash_melee"), QS ("0"));
	qc::VR_Test_Check (float (!qc::VR_Clash_TestCase (self, qk::VR_MTHING_SWORD, qk::VR_MTHING_SWORD, 6.0f, 0.0f, 0.0f)),
	                   QS ("melee off: swords none"));
	bi::cvar_set (QS ("vr_clash_melee"), QS ("1"));
	bi::cvar_set (QS ("vr_clash_ranged"), QS ("0"));
	qc::VR_Test_Check (float (!qc::VR_Clash_TestCase (self, qk::VR_MTHING_GUN, qk::VR_MTHING_GUN, 6.0f, 0.0f, 0.0f)),
	                   QS ("ranged off: guns none"));
	qc::VR_Test_Check (float (!qc::VR_Clash_TestCase (self, qk::VR_MTHING_SWORD, qk::VR_MTHING_GUN, 6.0f, 0.0f, 0.0f)),
	                   QS ("ranged off: sword on gun none"));
	bi::cvar_set (QS ("vr_clash_ranged"), QS ("1"));
	qc::VR_Test_Check (float (!qc::VR_Clash_TestCase (self, qk::VR_MTHING_FIST, qk::VR_MTHING_FIST, 6.0f, 0.0f, 0.0f)),
	                   QS ("fists: none"));
	t0 = qc::VR_Clash_MatOf (qk::VR_MTHING_SWORD);
	qc::VR_Clash_Row (t0, qc::VR_Clash_MatOfWid (WID_SWORD));
	qc::VR_Test_Check (float ((G->vr_clash_rsparks == 1.0f) && G->vr_clash_rtink),
	                   QS ("enemy: sword on its sword sparks and tinks"));
	t0 = qc::VR_Clash_MatOf (qk::VR_MTHING_GUN);
	qc::VR_Clash_Row (t0, qc::VR_Clash_MatOfWid (WID_AXE));
	qc::VR_Test_Check (float ((G->vr_clash_rsparks > 0.0f) && (G->vr_clash_rsparks < 1.0f) && !G->vr_clash_rtink),
	                   QS ("enemy: gun on its axe fewer sparks"));
	t0 = qc::VR_Clash_MatOf (qk::VR_MTHING_FIST);
	qc::VR_Clash_Row (t0, qc::VR_Clash_MatOfWid (WID_SWORD));
	qc::VR_Test_Check (float (G->vr_clash_rsparks == 0.0f), QS ("enemy: fist on its sword no sparks"));
	bi::cvar_set (QS ("vr_clash_melee"), Str (QI (bi::ftos (melee).bits ())));
	bi::cvar_set (QS ("vr_clash_ranged"), Str (QI (bi::ftos (ranged).bits ())));
	bi::cvar_set (QS ("vr_clash_speed"), Str (QI (bi::ftos (need).bits ())));
	self.set (&qfields::vr_clash_next, 0.0f);
	qc::VR_Test_Verdict ();
}

// vr_ownclash_test.qc:164
void VR_Clash_E2EPlace (float xAcross)
{
	QCPP_FN (VR_Clash_E2EPlace);
	bi::localcmd (bi::sprintf (QS ("vr_mock_hand main %f 1.2 -0.42 0 40 0\n"), 0.180000007f - xAcross));
	bi::localcmd (QS ("vr_mock_hand off -0.18 1.2 -0.42 0 -40 0\n"));
}

// vr_ownclash_test.qc:171
float VR_Clash_E2EGap (Ent self)
{
	QCPP_FN (VR_Clash_E2EGap);
	int b0 = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
	int b1 = qc::VR_Blow (self, qk::cVR_OffHand).ofs ();
	float t1 = F (g::mh_cp + game::arrayIndex ((E (b0)->mh_n - 1.0f) * 3.0f, 27));
	float t4 = F (g::mh_cp + game::arrayIndex ((E (b1)->mh_n - 1.0f) * 3.0f, 27));
	return qc::VR_AG_SegDist (E (b0)->mh_cp_0_, QCPP_LOADV3 (b0, QI (t1)), E (b1)->mh_cp_0_, QCPP_LOADV3 (b1, QI (t4)));
}

// vr_ownclash_test.qc:178
void VR_Clash_E2EFrame (Ent self)
{
	QCPP_FN (VR_Clash_E2EFrame);
	float t4;
	G->vr_clash_e2e_f = G->vr_clash_e2e_f + 1.0f;
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		if (((self->weapon * (h != qk::cVR_OffHand)) + (self->weapon2 * (h == qk::cVR_OffHand))) != WID_SWORD)
		{
			qc::VRGiveEntWeapon (self, h, WID_SWORD, 0.0f, 0.0f);
		}
		h = h + 1.0f;
	}
	if ((G->vr_clash_e2e == 1.0f) || (G->vr_clash_e2e == 3.0f))
	{
		float back = G->vr_clash_e2e == 3.0f
		                 ? qbi::max_ (0.0f, qk::VR_CLASH_E2E_DROP - (G->vr_clash_e2e_f * qk::VR_CLASH_E2E_SLOW))
		                 : 0.0f;
		qc::VR_Clash_E2EPlace (back);
		float t5 = G->vr_clash_e2e_f < qk::VR_CLASH_E2E_SETTLE;
		if ((back > 0.0f) || t5)
		{
			return;
		}
		t4 = E (qc::VR_Blow (self, qk::cVR_MainHand))->mh_thing;
		t4 = t4 == qk::VR_MTHING_SWORD;
		if (QI (t4))
		{
			t5 = E (qc::VR_Blow (self, qk::cVR_OffHand))->mh_thing;
			t5 = t5 == qk::VR_MTHING_SWORD;
		}
		qc::VR_Test_Check (float (t4 && t5), QS ("two swords held"));
		t4 = qc::VR_Clash_E2EGap (self) > 4.0f;
		F (OFS_RETURN) = qc::VR_Clash_E2EGap (self);
		bi::sprintf (QS ("the blades apart before the swing (%.1f units)"), F (OFS_RETURN));
		qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
		G->vr_clash_e2e = G->vr_clash_e2e + 1.0f;
		G->vr_clash_e2e_f = 0.0f;
		G->vr_clash_e2e_n = G->vr_clash_n;
		G->vr_clash_e2e_s = G->vr_clash_nsparks;
		G->vr_clash_e2e_slow = G->vr_clash_slow;
		return;
	}
	// float step = vr_clash_e2e == 4 ? VR_CLASH_E2E_STEP : VR_CLASH_E2E_SLOW;
	float step = G->vr_clash_e2e == 4.0f ? 0.0500000007f : qk::VR_CLASH_E2E_SLOW;
	float across = qbi::min_ (qk::VR_CLASH_E2E_DROP, G->vr_clash_e2e_f * step);
	qc::VR_Clash_E2EPlace (across);
	if ((across < qk::VR_CLASH_E2E_DROP) || (G->vr_clash_e2e_f < ((qk::VR_CLASH_E2E_DROP / step) + 4.0f)))
	{
		// (and a few frames more for the last pose to arrive)
		return;
	}
	if (G->vr_clash_e2e == 2.0f)
	{
		t4 = G->vr_clash_n == G->vr_clash_e2e_n;
		// VR_CLASH_E2E_SLOW * 72, vr_clash_n - vr_clash_e2e_n));
		bi::sprintf (QS ("the slow swing (%.2f m/s) made none (%g)"), 0.576000035f, G->vr_clash_n - G->vr_clash_e2e_n);
		qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
		t4 = G->vr_clash_slow > G->vr_clash_e2e_slow;
		F (OFS_RETURN) = qc::VR_Clash_E2EGap (self);
		bi::sprintf (QS ("... its meeting counted as too slow (the blades %.1f units apart now)"), F (OFS_RETURN));
		qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
		G->vr_clash_e2e = 3.0f;
		G->vr_clash_e2e_f = 0.0f;
		return;
	}
	t4 = G->vr_clash_n == (G->vr_clash_e2e_n + 1.0f);
	// VR_CLASH_E2E_STEP * 72, vr_clash_n - vr_clash_e2e_n));
	bi::sprintf (QS ("the fast swing (%.1f m/s) clashed once (%g)"), 3.60000014f, G->vr_clash_n - G->vr_clash_e2e_n);
	qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
	t4 = (G->vr_clash_nsparks > G->vr_clash_e2e_s) && (G->vr_clash_ntinks > 0.0f);
	bi::sprintf (QS ("... with sparks (%.0f) and a tink, at %v, %.2f m/s"), G->vr_clash_sparked, G->vr_clash_x, G->vr_clash_spd);
	qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
	G->vr_clash_e2e = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_ownclash_test.qc:233
void VR_Clash_TestFrame ()
{
	QCPP_FN (VR_Clash_TestFrame);
	if (G->vr_clash_e2e != 0.0f)
	{
		int was = G->self.ofs ();
		G->self = Ent (bi::find (G->world, fld::classname, QS ("player")).ofs ());
		if (G->self != G->world)
		{
			qc::VR_Clash_E2EFrame (game::self ());
		}
		G->self = Ent (was);
		return;
	}
	float ask = qbi::cvar_hget (G->cvarh_vr_clash_test);
	if (!QI (ask))
	{
		return;
	}
	int oldSelf = G->self.ofs ();
	G->self = Ent (bi::find (G->world, fld::classname, QS ("player")).ofs ());
	if (G->self == G->world || E (G->self)->health <= 0.0f)
	{
		G->self = Ent (oldSelf);
		// (asked before the map: run once the player is in it)
		return;
	}
	bi::cvar_set (QS ("vr_clash_test"), QS ("0"));
	if (ask == 1.0f)
	{
		qc::VR_Clash_TestAll (game::self ());
	}
	if (ask == 2.0f)
	{
		qc::VR_Test_Begin (QS ("clashtest2"));
		qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, WID_SWORD, 0.0f, 0.0f);
		qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_SWORD, 0.0f, 0.0f);
		game::self ().set (&qfields::vr_clash_next, 0.0f);
		G->vr_clash_e2e = 1.0f;
		G->vr_clash_e2e_f = 0.0f;
	}
	G->self = Ent (oldSelf);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
