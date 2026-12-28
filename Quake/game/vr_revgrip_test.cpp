// vr_revgrip_test.cpp -- the game code of QuakeC's vr_revgrip_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_revgrip_test.h"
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
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RG_Dagger = 4350;
constexpr int VR_RG_Line = 4351;
constexpr int VR_RG_DaggerAt = 4352;
constexpr int VR_RG_TurnBetween = 4353;
constexpr int VR_RG_Reversed = 4355;
constexpr int VR_RG_Scene = 4356;
constexpr int VR_RG_Begin = 4357;
constexpr int VR_RG_Catch = 4358;
constexpr int VR_RG_Frame = 4359;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_revgrip_test.qc:25
float VR_RG_Dagger ()
{
	QCPP_FN (VR_RG_Dagger);
	// float() VR_RG_Dagger = { return VR_ADMelee_Flags(VR_SWORDKIND_DAGGER); };
	return qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
}

// vr_revgrip_test.qc:28
glm::vec3 VR_RG_Line (Ent self)
{
	QCPP_FN (VR_RG_Line);
	int b = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
	return qbi::normalize (E (b)->mh_far - E (b)->mh_grip);
}

// vr_revgrip_test.qc:35
Ent VR_RG_DaggerAt (Ent self, glm::vec3 xAt, glm::vec3 xLine, glm::vec3 xVel)
{
	QCPP_FN (VR_RG_DaggerAt);
	// entity t = CreateThrownWeapon(self, WID_SWORD, VR_RG_Dagger(), WeaponInst_New(0), xAt, '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
	float t0 = qc::VR_RG_Dagger ();
	int t90 = qc::WeaponInst_New (0.0f).ofs ();
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	int t = QCALLI (qc::CreateThrownWeapon,
	                self,
	                13.0f,
	                t0,
	                QF (t90),
	                xAt,
	                glm::vec3 (0.0f, 0.0f, 0.0f),
	                glm::vec3 (0.0f, 0.0f, 0.0f),
	                glm::vec3 (0.0f, 0.0f, 0.0f));
	if (t == G->world.ofs ())
	{
		return G->world;
	}
	QSETV (OFS_RETURN, qc::weaponmuzzle (Ent (t)));
	glm::vec3 m0 = qbi::normalize (QV (OFS_RETURN) - E (t)->origin);
	bi::remove (Ent (t));
	glm::vec3 k = qc::VR_Cross (m0, xLine);
	float deg = bi::atan2 (qbi::vlen (k), qdot (m0, xLine)) * 57.2957764f;
	k = qbi::vlen (k) < 0.00100000005f ? glm::vec3 (0.0f, 0.0f, 1.0f) : qbi::normalize (k);
	glm::vec3 fw = qc::VR_AxeStick_Turn (glm::vec3 (1.0f, 0.0f, 0.0f), k, deg);
	glm::vec3 up = qc::VR_AxeStick_Turn (glm::vec3 (0.0f, 0.0f, 1.0f), k, deg);
	// entity w = CreateThrownWeapon(self, WID_SWORD, VR_RG_Dagger(), WeaponInst_New(0), xAt, VR_AxeStick_Angles(fw, up), xVel, '0 0 0',
	t0 = qc::VR_RG_Dagger ();
	float t1 = qc::WeaponInst_New (0.0f).bits ();
	QSETV (OFS_RETURN, qc::VR_AxeStick_Angles (fw, up));
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	int w = QCALLI (qc::CreateThrownWeapon, self, 13.0f, t0, t1, xAt, QV (OFS_RETURN), xVel, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (w).set (&qfields::vr_wpn_from, self);
	return Ent (w);
}

// vr_revgrip_test.qc:56
float VR_RG_TurnBetween (glm::vec3 f0, glm::vec3 u0, glm::vec3 f1, glm::vec3 u1)
{
	QCPP_FN (VR_RG_TurnBetween);
	glm::vec3 l0 = qc::VR_Cross (u0, f0);
	glm::vec3 l1 = qc::VR_Cross (u1, f1);
	float t0 = qdot (f0, f1) + qdot (u0, u1);
	float tr = t0 + qdot (l0, l1);
	float c = qbi::max_ (-1.0f, qbi::min_ (1.0f, (tr - 1.0f) * 0.5f));
	return bi::atan2 (qbi::sqrt (qbi::max_ (0.0f, 1.0f - (c * c))), c) * 57.2957764f;
}

// vr_revgrip_test.qc:65
float VR_RG_Flip (Ent self)
{
	QCPP_ENTERF (4354);
	glm::vec3 v = bi::weapondrawnpose (self, qk::cVR_MainHand, 46.0f);
	QSETV (OFS_RETURN, v);
	QCPP_LEAVE ();
	return F (OFS_RETURN);
}

// vr_revgrip_test.qc:69
float VR_RG_Reversed (Ent self)
{
	QCPP_FN (VR_RG_Reversed);
	// float() VR_RG_Reversed = { return (VRGetEntWeaponFlags(self, cVR_MainHand) & QVR_WPNFLAG_REVGRIP) != 0; };
	return (float)((int)(self->weaponflags + (self->weaponflags2 * 0.0f)) & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f;
}

// vr_revgrip_test.qc:74
void VR_RG_Scene (Ent self)
{
	QCPP_FN (VR_RG_Scene);
	glm::vec3 v6;
	int p = self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	bi::makevectors (E (p)->v_viewangle);
	glm::vec3 eye = qc::VRGetHeadPos (Ent (p));
	if (G->vr_et_s == 0.0f)
	{
		bi::localcmd (QS ("+grabmain\n"));
		bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to main %v\n"),
		                           ((eye + (G->v_forward * 20.0f)) + (G->v_right * 3.0f)) + (G->v_up * 2.0f)));
		bi::localcmd (bi::sprintf (QS ("vr_mock_hand_aim main %v\n"),
		                           ((eye + (G->v_forward * 400.0f)) + (G->v_right * 200.0f)) + (G->v_up * 60.0f)));
		qc::VR_ET_To (1.0f);
		return;
	}
	if (((G->vr_et_s == 1.0f) &&
	     ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
	         ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand))) &&
	    (t > 0.300000012f))
	{
		qc::VR_EH_Give (self, WID_SWORD, qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER));
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_s == 2.0f) && (t > 0.5f))
	{
		v6 = E (qc::VR_Blow (self, h))->mh_far;
		bi::bprint (bi::sprintf (QS ("revgripshot: the tip %.2f units from the hand\n"),
		                         qbi::vlen (v6 - ((self->handpos * float (h != qk::cVR_OffHand)) +
		                                          (self->offhandpos * float (h == qk::cVR_OffHand))))));
		bi::localcmd (QS ("screenshot\n"));
		qc::VR_ET_To (3.0f);
		return;
	}
	if ((G->vr_et_s == 3.0f) && (t > 0.200000003f))
	{
		float t90 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		qc::VRSetEntWeaponFlags (Ent (p), h, (float)((int)t90 | (int)qk::QVR_WPNFLAG_REVGRIP));
		qc::VR_ET_To (4.0f);
		return;
	}
	if ((G->vr_et_s == 4.0f) && (t > 0.5f))
	{
		bi::localcmd (QS ("screenshot\n"));
		qc::VR_ET_To (5.0f);
		return;
	}
	if ((G->vr_et_s == 5.0f) && (t > 0.200000003f))
	{
		v6 = E (qc::VR_Blow (self, h))->mh_far;
		bi::bprint (bi::sprintf (QS ("revgripshot: the tip %.2f units from the hand\n"),
		                         qbi::vlen (v6 - ((self->handpos * float (h != qk::cVR_OffHand)) +
		                                          (self->offhandpos * float (h == qk::cVR_OffHand))))));
		bi::bprint (QS ("revgripshot: ready\n"));
		G->vr_et_on = 0.0f;
	}
}

// vr_revgrip_test.qc:118
void VR_RG_Begin ()
{
	QCPP_FN (VR_RG_Begin);
	qc::VR_Test_BeginFlags (QS ("revgrip"), qk::VR_TEST_LOUD);
	bi::cvar_set (QS ("vr_knockdown"), QS ("0"));
	bi::cvar_set (QS ("vr_hit_stagger"), QS ("0"));
	bi::cvar_set (QS ("vr_embed_probe"), QS (""));
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
	bi::localcmd (QS ("vr_mock_hand_to_absolute 1\n"));
	G->vr_et_on = 42.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_revgrip_test.qc:132
void VR_RG_Catch (float xDown, float xForce, float t)
{
	QCPP_FN (VR_RG_Catch);
	float t14 = F (77549); // (read before written on a path: the VM's slot)
	float t1, t10;
	int p = G->self.ofs ();
	float h = qk::cVR_MainHand;
	if (G->vr_et_s == 0.0f)
	{
		bi::localcmd (QS ("-grabmain\n"));
		qc::VRSetHandEmpty (Ent (p), h);
		qc::W_SetCurrentAmmoFor (game::self (), h);
		qc::VR_ET_To (1.0f);
		return;
	}
	if ((G->vr_et_s == 1.0f) && (t > 0.200000003f) &&
	    !(((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
	      ((!(!(float)((int)E (p)->vrbits0 & 2))) * (h == qk::cVR_OffHand))))
	{
		bi::localcmd (QS ("+grabmain\n"));
		qc::VR_ET_To (2.0f);
		return;
	}
	if (((G->vr_et_s == 2.0f) &&
	     ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
	         ((!(!(float)((int)E (p)->vrbits0 & 2))) * (h == qk::cVR_OffHand))) &&
	    xForce)
	{
		glm::vec3 v4 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		               (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
		int d = qc::VR_RG_DaggerAt (game::self (), v4, G->vr_rg_blade * -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f)).ofs ();
		G->forcegrabCatching = 1.0f;
		int t90 = qc::VRGetEntWeaponPtr (p, h);
		t1 = QF (t90);
		int t91 = qc::VRGetEntWeaponFlagsPtr (p, h);
		qc::wpnthrow_handtouch_impl (h, d, p, QI (t1), t91);
		G->forcegrabCatching = 0.0f;
		G->self = Ent (p);
		qc::VR_ET_To (3.0f);
		return;
	}
	t1 = G->vr_et_s == 2.0f;
	if (QI (t1))
	{
		float t7 = (!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand);
		t14 = t7 + ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand));
	}
	if (t1 && t14)
	{
		glm::vec3 v6 = ((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand))) +
		               glm::vec3 (0.0f, 0.0f, 5.0f);
		G->vr_et_w = qc::VR_RG_DaggerAt (game::self (),
		                                 v6,
		                                 xDown != 0.0f ? G->vr_rg_blade * -1.0f : G->vr_rg_blade,
		                                 glm::vec3 (0.0f, 0.0f, -120.0f));
		qc::VR_ET_To (3.0f);
		return;
	}
	if ((G->vr_et_s == 3.0f) &&
	    ((((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD) ||
	     (t > 1.0f)))
	{
		int how = xForce != 0.0f
		              ? QS ("a force grab's catch of a dagger lying blade down").id ()
		              : (xDown != 0.0f ? QS ("a dagger caught blade down").id () : QS ("a dagger caught blade up").id ());
		t10 = ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD;
		bi::sprintf (QS ("%s: in the hand (holds %g)"),
		             how,
		             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)));
		qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
		float want = xDown && (!xForce);
		t10 = qc::VR_RG_Reversed (game::self ()) == want;
		bi::sprintf (QS ("%s: held %s"), how, want != 0.0f ? QS ("reversed").id () : QS ("upright").id ());
		qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
		qc::VR_ET_To (4.0f);
		return;
	}
	if ((G->vr_et_s == 4.0f) && (t > 0.300000012f))
	{
		float want2 = xDown && (!xForce);
		float flip = qc::VR_RG_Flip (game::self ());
		glm::vec3 f1 = bi::weapondrawnpose (Ent (p), h, 44.0f);
		glm::vec3 u1 = bi::weapondrawnpose (Ent (p), h, 45.0f);
		float turn = qc::VR_RG_TurnBetween (G->vr_rg_f0, G->vr_rg_u0, f1, u1);
		QSETV (OFS_RETURN, qc::VR_RG_Line (game::self ()));
		float along = qdot (QV (OFS_RETURN), G->vr_rg_blade);
		if (want2 != 0.0f)
		{
			t10 = flip > 0.99000001f;
			bi::sprintf (QS ("drawn reversed at once (the engine's flip %.2f)"), flip);
			qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
			t10 = turn > 178.0f;
			bi::sprintf (QS ("the hand-to-handle turn is the upright grip's turned half round (%.1f degrees)"), turn);
			qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
			t10 = along < -0.899999976f;
			bi::sprintf (QS ("its blade's line the other way (cos %.2f)"), along);
			qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t10 = (flip < 0.00999999978f) && (turn < 2.0f) && (along > 0.949999988f);
			bi::sprintf (QS ("drawn upright (flip %.2f, %.1f degrees off the upright grip, line cos %.2f)"), flip, turn, along);
			qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
		}
		qc::VR_ET_NextCase ();
	}
}

// vr_revgrip_test.qc:196
void VR_RG_Frame ()
{
	QCPP_FN (VR_RG_Frame);
	float t0, t9;
	int ternary_77509;
	int ternary_77512;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	if (G->vr_rg_scene != 0.0f)
	{
		qc::VR_RG_Scene (game::self ());
		return;
	}
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (QS ("timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
		qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
		qc::VR_EH_NextCase (game::self ());
		return;
	}
	if (G->vr_et_case == 0.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			bi::localcmd (QS ("+grabmain\n"));
			qc::VR_ET_To (1.0f);
			return;
		}
		if (((G->vr_et_s == 1.0f) &&
		     ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
		         ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand))) &&
		    (t > 0.100000001f))
		{
			float t90 = qc::VR_RG_Dagger ();
			qc::VR_EH_Give (game::self (), WID_SWORD, t90);
			qc::VR_ET_To (2.0f);
			return;
		}
		if ((G->vr_et_s == 2.0f) && (t > 0.400000006f))
		{
			G->vr_rg_f0 = bi::weapondrawnpose (Ent (p), h, 44.0f);
			G->vr_rg_u0 = bi::weapondrawnpose (Ent (p), h, 45.0f);
			G->vr_rg_blade = qc::VR_RG_Line (game::self ());
			glm::vec3 may = bi::weapondrawnpose (Ent (p), h, 46.0f);
			t0 = (qbi::vlen (G->vr_rg_f0) > 0.899999976f) && !qc::VR_RG_Reversed (game::self ()) &&
			     (may.x < 0.00999999978f);
			bi::sprintf (QS ("the dagger given: drawn upright (flip %.2f)"), may.x);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float (may.y == 1.0f), QS ("the dagger may be held reversed (Weapon Offsets' Reverse Grip)"));
			qc::VR_Test_Print (
			    game::Str (QI (bi::sprintf (QS ("revgrip: the upright dagger's blade %v\n"), G->vr_rg_blade).bits ())));
			qc::VR_ET_NextCase ();
		}
		return;
	}
	if ((G->vr_et_case >= 1.0f) && (G->vr_et_case <= 3.0f))
	{
		qc::VR_RG_Catch (float (G->vr_et_case != 2.0f), float (G->vr_et_case == 3.0f), t);
		return;
	}
	if (G->vr_et_case == 4.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			qc::VRSetEntWeaponFlags (Ent (p), h, qc::VR_RG_Dagger ());
			qc::VR_ET_To (1.0f);
			return;
		}
		if ((G->vr_et_s == 1.0f) && (t > 0.300000012f))
		{
			G->vr_rg_flips0 = G->vr_revgrip_flips;
			G->vr_rg_frames = 0.0f;
			G->vr_rg_mid = 0.0f;
			G->vr_rg_back = 0.0f;
			G->vr_rg_last = 0.0f;
			bi::localcmd (QS ("vr_mock_button main secondary 1\n"));
			qc::VR_ET_To (2.0f);
			return;
		}
		if ((G->vr_et_s == 2.0f) || (G->vr_et_s == 4.0f))
		{
			float f = qc::VR_RG_Flip (game::self ());
			float target = G->vr_et_s == 2.0f ? 1.0f : 0.0f;
			if (G->vr_rg_frames > 0.0f)
			{
				G->vr_rg_mid = G->vr_rg_mid + ((f > 0.00999999978f) && (f < 0.99000001f));
				int ternary_77508 = target != 0.0f ? QI (f < (G->vr_rg_last - 0.00100000005f))
				                                   : QI (f > (G->vr_rg_last + 0.00100000005f));
				G->vr_rg_back = G->vr_rg_back + QF (ternary_77508);
			}
			G->vr_rg_last = f;
			G->vr_rg_frames = G->vr_rg_frames + 1.0f;
			if (G->vr_rg_frames == 4.0f)
			{
				bi::localcmd (QS ("vr_mock_button main secondary 0\n"));
			}
			t0 = G->vr_rg_frames > 6.0f;
			if (QI (t0))
			{
				ternary_77509 = target != 0.0f ? QI (f > 0.999000013f) : QI (f < 0.00100000005f);
			}
			if (!((t0 && QF (ternary_77509)) || (G->vr_rg_frames > 120.0f)))
			{
				return;
			}
			int way = target != 0.0f ? QS ("upright to reversed").id () : QS ("reversed to upright").id ();
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revgrip_flip_time);
			qc::VR_Test_Print (game::Str (QI (
			    bi::sprintf (QS ("revgrip: the flip %s drawn part way on %g frames (%g frames at 72/s for %.2f s)\n"),
			                 way,
			                 G->vr_rg_mid,
			                 G->vr_rg_frames,
			                 F (OFS_RETURN))
			        .bits ())));
			t0 = (qc::VR_RG_Reversed (game::self ()) == target) && (G->vr_revgrip_flips == (G->vr_rg_flips0 + 1.0f));
			bi::sprintf (QS ("the eject button flips the grip %s (once: %g flips)"), way, G->vr_revgrip_flips - G->vr_rg_flips0);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			t0 = (G->vr_rg_mid >= 6.0f) && (G->vr_rg_back == 0.0f);
			if (QI (t0))
			{
				ternary_77512 = target != 0.0f ? QI (f > 0.999000013f) : QI (f < 0.00100000005f);
			}
			t0 = t0 && QF (ternary_77512);
			bi::sprintf (QS ("turned over frames, smoothly: %g frames part way, %g back, ending at %.2f"),
			             G->vr_rg_mid,
			             G->vr_rg_back,
			             f);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_ET_To (G->vr_et_s + 1.0f);
			return;
		}
		if ((G->vr_et_s == 3.0f) && (t > 0.200000003f))
		{
			G->vr_rg_flips0 = G->vr_revgrip_flips;
			G->vr_rg_frames = 0.0f;
			G->vr_rg_mid = 0.0f;
			G->vr_rg_back = 0.0f;
			G->vr_rg_last = 1.0f;
			bi::localcmd (QS ("vr_mock_button main secondary 1\n"));
			qc::VR_ET_To (4.0f);
			return;
		}
		if ((G->vr_et_s == 5.0f) && (t > 0.200000003f))
		{
			qc::VR_ET_NextCase ();
		}
		return;
	}
	if (G->vr_et_case == 5.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			float t92 = qc::VR_RG_Dagger ();
			qc::VRSetEntWeaponFlags (Ent (p), h, (float)((int)t92 | (int)qk::QVR_WPNFLAG_REVGRIP));
			qc::VR_ET_To (1.0f);
			return;
		}
		if ((G->vr_et_s == 1.0f) && (t > 0.300000012f))
		{
			qc::VRHolsterHandWeapon (game::self (), Ent (p), h, qk::QVR_HS_RIGHT_HIP_HOLSTER);
			qc::VR_Test_Check (float ((((E (p)->weapon * (h != qk::cVR_OffHand)) +
			                            (E (p)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f) &&
			                          (qc::getHolsterWeapon (game::self (), qk::QVR_HS_RIGHT_HIP_HOLSTER) == WID_SWORD)),
			                   QS ("reversed, holstered at the right hip"));
			qc::VR_ET_To (2.0f);
			return;
		}
		if ((G->vr_et_s == 2.0f) && (t > 0.300000012f))
		{
			qc::VRDrawHolsterWeapon (game::self (), Ent (p), h, qk::QVR_HS_RIGHT_HIP_HOLSTER);
			qc::VR_Test_Check (float ((((E (p)->weapon * (h != qk::cVR_OffHand)) +
			                            (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD) &&
			                          qc::VR_RG_Reversed (game::self ())),
			                   QS ("drawn again: still reversed"));
			qc::VR_ET_To (3.0f);
			return;
		}
		if ((G->vr_et_s == 3.0f) && (t > 0.0500000007f))
		{
			float flip = qc::VR_RG_Flip (game::self ());
			t9 = flip > 0.99000001f;
			bi::sprintf (QS ("drawn reversed from its first frames (flip %.2f)"), flip);
			qc::VR_Test_Check (t9, game::Str (QI (F (OFS_RETURN))));
			qc::VR_EH_NextCase (game::self ());
		}
		return;
	}
	if (G->vr_et_case == 6.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			bi::cvar_set (QS ("vr_embed_probe"), QS ("reset"));
		}
		if (G->vr_et_s < 10.0f)
		{
			if ((G->vr_et_m != G->world) && (E (G->vr_et_m)->health > 0.0f))
			{
				// (the body stands where it is: as test 40's)
				QSETF (G->vr_et_m, fld::nextthink, 316046, G->time + 0.5f);
				G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			}
			G->vr_eh_flags = qk::QVR_WPNFLAG_REVGRIP;
			G->vr_eh_down = 1.20000005f;
			if (!(qc::VR_EH_Blow (WID_SWORD, 6.0f, 0.0f, 0.0f, t) != 0.0f))
			{
				return;
			}
			int w = qc::VR_EH_Blade (game::self ()).ofs ();
			float stuck = w != G->world.ofs () && qc::VR_AxeStick_InMonster (Ent (w)) &&
			              (E (w)->vr_stick_embed == qk::AXESTICK_POINT);
			bi::sprintf (QS ("a reversed sword's downward stab at 6 m/s is stuck by its point (depth %.1f units)"),
			             w != G->world.ofs () ? E (w)->vr_stick_depth : 0.0f);
			qc::VR_Test_Check (stuck, game::Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float ((w == G->world.ofs ()) ||
			                          (float)((int)E (w)->weaponflags & (int)qk::QVR_WPNFLAG_REVGRIP)),
			                   QS ("the stuck blade keeps its reversed grip"));
			t9 = G->vr_eh_fw.z < -0.5f;
			bi::sprintf (QS ("the blow went down (its way %v)"), G->vr_eh_fw);
			qc::VR_Test_Check (t9, game::Str (QI (F (OFS_RETURN))));
			G->vr_eh_down = 0.0f;
			if (w == G->world.ofs ())
			{
				qc::VR_EH_NextCase (game::self ());
				return;
			}
			qc::VR_ET_To (10.0f);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (t > 0.600000024f))
		{
			float hoff = qbi::cvar_hget (G->cvarh_vr_embed_probe_hoff);
			float hturn = qbi::cvar_hget (G->cvarh_vr_embed_probe_hturn);
			t9 = (qbi::cvar_hget (G->cvarh_vr_embed_probe_on) > 0.0f) && (hoff >= 0.0f) && (hoff < 0.300000012f) &&
			     (hturn < 2.0f);
			bi::sprintf (QS ("in the body: the hand on the reversed handle is drawn as it held the sword (%.2f cm, %.2f degrees off; under 0.3, 2)"),
			             hoff,
			             hturn);
			qc::VR_Test_Check (t9, game::Str (QI (F (OFS_RETURN))));
			bi::cvar_set (QS ("vr_embed_probe"), QS (""));
			qc::VR_EH_NextCase (game::self ());
		}
		return;
	}
	bi::localcmd (QS ("-grabmain\nvr_mock_button main secondary 0\n"));
	qc::VR_Test_Verdict ();
	G->vr_et_on = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
