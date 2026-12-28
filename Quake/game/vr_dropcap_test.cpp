// vr_dropcap_test.cpp -- the game code of QuakeC's vr_dropcap_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_dropcap_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int nextthink = 46;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DropCapTest_Count = 4069;
constexpr int VR_DropCapTest_Think = 4070;
constexpr int VR_DropCapTest_Frame = 4071;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_dropcap_test.qc:26
float VR_DropCapTest_Count (float xPrint)
{
	QCPP_FN (VR_DropCapTest_Count);
	float n = 0.0f;
	float oldest = 1000000.0f;
	float newest = -1000000.0f;
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		if (qc::VR_EnemyWeapons_Counted (Ent (e)) != 0.0f)
		{
			n = n + 1.0f;
			oldest = qbi::min_ (oldest, E (e)->vr_drop_born);
			newest = qbi::max_ (newest, E (e)->vr_drop_born);
		}
		e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	if (xPrint != 0.0f)
	{
		bi::dprint (bi::sprintf (QS ("dctest: lying %g (the most %g), oldest made at %.2f, newest at %.2f, now %.2f\n"),
		                         n,
		                         qbi::cvar_hget (G->cvarh_vr_enemy_weapon_drop_max),
		                         oldest,
		                         newest,
		                         G->time));
	}
	return n;
}

// vr_dropcap_test.qc:48
void VR_DropCapTest_Think ()
{
	QCPP_FN (VR_DropCapTest_Think);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	QSETF (G->self, fld::nextthink, 277637, G->time + 0.100000001f);
	F (OFS_RETURN) = qc::VR_DropCapTest_Count (0.0f);
	G->vr_dct_maxseen = qbi::max_ (G->vr_dct_maxseen, F (OFS_RETURN));
	if (G->vr_dct_flyer)
	{
		if (E (G->vr_dct_flyer)->vr_drop_fade && (G->vr_dct_lastspeed > qk::VR_DROPCAP_FLYING) &&
		    (E (G->vr_dct_flyer)->vr_drop_fade > (G->time - 0.100000001f)))
		{
			G->vr_dct_flyfaded = 1.0f;
		}
		if (QCPP_SNE (E (G->vr_dct_flyer)->classname, QS ("thrown_weapon")) || E (G->vr_dct_flyer)->vr_drop_fade)
		{
			bi::dprint (bi::sprintf (QS ("dctest: the thrown chainsaw went at %.2f (its speed %.0f just before)\n"),
			                         G->time,
			                         G->vr_dct_lastspeed));
			G->vr_dct_flyer = G->world;
		}
		else
		{
			G->vr_dct_lastspeed = qbi::vlen (E (G->vr_dct_flyer)->velocity);
		}
	}
	int m = bi::find (G->world, fld::classname, QS ("monster_army")).ofs ();
	while (frame.turn () && m)
	{
		if ((E (m)->health > 0.0f) && E (m)->takedamage && (float)((int)E (m)->flags & (int)qk::FL_MONSTER))
		{
			qc::T_Damage (Ent (m), Ent (p), Ent (p), E (m)->health + 1.0f);
		}
		m = bi::find (Ent (m), fld::classname, QS ("monster_army")).ofs ();
	}
	float t0 = !G->vr_dct_tookone;
	if (QI (t0))
	{
		bi::find (G->world, fld::classname, QS ("thrown_weapon"));
	}
	if (t0 && F (OFS_RETURN))
	{
		int w = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
		while (frame.turn () && w)
		{
			if ((E (w)->weapon == WID_GRUNTGUN) && (qbi::vlen (E (w)->velocity) < 5.0f) && !G->vr_dct_tookone)
			{
				{
					const SelfScope selfScope {Ent (p)};
					qc::VR_EnemyGuns_TakeNearest ();
				}
				G->vr_dct_tookone = 1.0f;
				// dprint(sprintf("dctest: took one: hands %g %g\n", VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeapon(p, cVR_OffHand)));
				bi::dprint (bi::sprintf (QS ("dctest: took one: hands %g %g\n"),
				                         E (p)->weapon + (E (p)->weapon2 * 0.0f),
				                         (E (p)->weapon * 0.0f) + E (p)->weapon2));
			}
			w = bi::find (Ent (w), fld::classname, QS ("thrown_weapon")).ofs ();
		}
	}
	if (G->vr_dct_made < G->vr_dct_total)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
		float k = G->vr_dct_made;
		glm::vec3 v0 = E (p)->origin;
		v0 = v0 + (G->v_forward * (140.0f + (40.0f * (k - (3.0f * qbi::floor (k / 3.0f))))));
		glm::vec3 at = v0 + (G->v_right * (-60.0f + (40.0f * (qbi::floor (k / 3.0f) - (4.0f * qbi::floor (k / 12.0f))))));
		int g_ = bi::spawn ().ofs ();
		bi::setorigin (Ent (g_), at);
		QSETF (g_, fld::angles_y, 277785, E (p)->v_viewangle.y + 180.0f);
		{
			const SelfScope selfScope2 {Ent (g_)};
			qc::VR_EnemyDispenser_Spawn (0.0f);
		}
		G->vr_dct_made = G->vr_dct_made + 1.0f;
		return;
	}
	if (!QI (G->vr_dct_done))
	{
		// (the last ones' deaths and drops, settled)
		G->vr_dct_done = G->time + 4.0f;
		return;
	}
	if (G->time < G->vr_dct_done)
	{
		return;
	}
	float t3 = QCPP_SEQ (E (G->vr_dct_other1)->classname, QS ("thrown_weapon")) +
	           QCPP_SEQ (E (G->vr_dct_other2)->classname, QS ("thrown_weapon"));
	float others = t3 + QCPP_SEQ (E (G->vr_dct_other3)->classname, QS ("thrown_weapon"));
	// float held = VRGetEntWeapon(p, cVR_MainHand) == WID_GRUNTGUN || VRGetEntWeapon(p, cVR_OffHand) == WID_GRUNTGUN;
	float held = ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == WID_GRUNTGUN) ||
	             (((E (p)->weapon * 0.0f) + E (p)->weapon2) == WID_GRUNTGUN);
	float most = qbi::cvar_hget (G->cvarh_vr_enemy_weapon_drop_max);
	bi::dprint (
	    bi::sprintf (QS ("dctest: grunts %g, the most lying at a tick %g (cap %g), other weapons kept %g of 3, held %g, "),
	                 G->vr_dct_made,
	                 G->vr_dct_maxseen,
	                 most,
	                 others,
	                 held));
	bi::dprint (bi::sprintf (QS ("the thrown chainsaw went in flight %g\n"), G->vr_dct_flyfaded));
	qc::VR_DropCapTest_Count (1.0f);
	bi::dprint (
	    bi::sprintf (QS ("dctest: %s\n"),
	                 (((most <= 0.0f) || (G->vr_dct_maxseen <= most)) && (others == 3.0f)) && held && (!G->vr_dct_flyfaded)
	                     ? QS ("PASS").id ()
	                     : QS ("FAIL").id ()));
	bi::remove (G->self);
	G->vr_dct_runner = G->world;
}

// vr_dropcap_test.qc:140
void VR_DropCapTest_Frame ()
{
	QCPP_FN (VR_DropCapTest_Frame);
	float request = qbi::cvar_hget (G->cvarh_vr_dropcap_test);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (QS ("vr_dropcap_test"), QS ("0"));
	if (request == 2.0f)
	{
		qc::VR_DropCapTest_Count (1.0f);
		return;
	}
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (QCPP_ENOT (p) || G->vr_dct_runner.bits ())
	{
		bi::dprint (QS ("dctest: no player, or already running\n"));
		return;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	glm::vec3 ahead = E (p)->origin + (G->v_forward * 100.0f);
	// vr_dct_other1 = CreateThrownWeapon(p, WID_SHOTGUN, 0, WeaponInst_New(0), ahead + v_right * 30, '0 0 0', '0 0 0',
	int t90 = qc::WeaponInst_New (0.0f).ofs ();
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	G->vr_dct_other1 = Ent (
	    QCALLI (qc::CreateThrownWeapon,
	            p,
	            4.0f,
	            0.0f,
	            QF (t90),
	            ahead + (G->v_right * 30.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f)));
	// vr_dct_other2 = CreateThrownWeapon(p, WID_NAILGUN, 0, WeaponInst_New(0), ahead, '0 0 0', '0 0 0', '0 0 0', FALSE,
	int t91 = qc::WeaponInst_New (0.0f).ofs ();
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	G->vr_dct_other2 = Ent (
	    QCALLI (qc::CreateThrownWeapon,
	            p,
	            6.0f,
	            0.0f,
	            QF (t91),
	            ahead,
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f)));
	// vr_dct_other3 = CreateThrownWeapon(p, WID_LASER_CANNON, 0, WeaponInst_New(0), ahead - v_right * 30, '0 0 0', '0 0 0',
	int t92 = qc::WeaponInst_New (0.0f).ofs ();
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	G->vr_dct_other3 = Ent (
	    QCALLI (qc::CreateThrownWeapon,
	            p,
	            12.0f,
	            0.0f,
	            QF (t92),
	            ahead - (G->v_right * 30.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f)));
	// vr_dct_flyer = CreateThrownWeapon(p, WID_CHAINSAW, 0, WeaponInst_New(50), ahead + '0 0 40', '0 0 0', '0 0 900',
	int t93 = qc::WeaponInst_New (50.0f).ofs ();
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	G->vr_dct_flyer = Ent (
	    QCALLI (qc::CreateThrownWeapon,
	            p,
	            14.0f,
	            0.0f,
	            QF (t93),
	            ahead + glm::vec3 (0.0f, 0.0f, 40.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 900.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f)));
	// (as an ogre's)
	Ent (E (G->vr_dct_flyer)->weaponinst).set (&qfields::vr_enemy_drop, 1.0f);
	// (the oldest of all)
	G->vr_dct_flyer.set (&qfields::vr_drop_born, -1.0f);
	// (counted from now: as an ogre's drop would be)
	qc::VR_EnemyWeapons_MakeRoom (G->vr_dct_flyer);
	G->vr_dct_lastspeed = 900.0f;
	bi::dprint (bi::sprintf (QS ("dctest: others %s %s %s, a chainsaw thrown up\n"),
	                         E (G->vr_dct_other1)->netname.bits (),
	                         E (G->vr_dct_other2)->netname.bits (),
	                         E (G->vr_dct_other3)->netname.bits ()));
	G->vr_dct_made = 0.0f;
	G->vr_dct_total = qbi::cvar_hget (G->cvarh_vr_dropcap_test_n);
	if (G->vr_dct_total <= 0.0f)
	{
		G->vr_dct_total = 60.0f;
	}
	G->vr_dct_maxseen = 0.0f;
	G->vr_dct_tookone = 0.0f;
	G->vr_dct_flyfaded = 0.0f;
	G->vr_dct_done = 0.0f;
	G->vr_dct_runner = Ent (bi::spawn ().ofs ());
	G->vr_dct_runner.set (&qfields::classname, QS ("vr_dropcap_test"));
	G->vr_dct_runner.set (&qfields::think, game::Fn (fnum::VR_DropCapTest_Think));
	G->vr_dct_runner.set (&qfields::nextthink, G->time + 0.100000001f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
