// vr_limbs_wear_test.cpp -- the game code of QuakeC's vr_limbs_wear_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_limbs_wear_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Limb_WearTestAimAt = 19786;
constexpr int VR_Limb_WearTestAim = 19787;
constexpr int VR_Limb_WearTestBone = 19788;
constexpr int VR_Limb_WearTestHit = 19789;
constexpr int VR_Limb_WearTestEvery = 19790;
constexpr int VR_Limb_WearTest = 19791;
constexpr int SUB_Remove = 881;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm hp_1f_1f_gib_g_nl {71096}; // ", hp %.1f -> %.1f, gib %g\n"
constexpr game::StrImm limbtest_wear_45_joint_g_no {71089}; // "limbtest: wear 45 joint %g: no clear way in (skipped)\n"
constexpr game::StrImm limbtest_wear_45_joint_g_s {71090}; // "limbtest: wear 45 joint %g: %s after %g punches, gib %g\n"
constexpr game::StrImm limbtest_wear_45_s_on_s {71092}; // "limbtest: wear 45 %s on %s: %g pieces punched off in %g p..."
constexpr game::StrImm limbtest_wear_46_no_clear_way {71094}; // "limbtest: wear 46: no clear way into the torso FAIL\n"
constexpr game::StrImm limbtest_wear_46_s_on_s {71095}; // "limbtest: wear 46 %s on %s: %g gun swings at the torso, a..."
constexpr game::StrImm limbtest_wear_g_no_clear_way {71097}; // "limbtest: wear %g: no clear way into %s's piece %g FAIL\n"
constexpr game::StrImm limbtest_wear_g_no_ragdolled_corpse {71093}; // "limbtest: wear %g: no ragdolled corpse with limbs near FA..."
constexpr game::StrImm limbtest_wear_g_s_on_s {71098}; // "limbtest: wear %g %s on %s joint %g: %g hits, cut %g popp..."
constexpr game::StrImm not_off {71091}; // "NOT off"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm proj_bullet {67631}; // "proj_bullet"
constexpr game::StrImm rifle_laser {58107}; // "rifle_laser"
constexpr game::StrImm worn_1f_hp_1f_1f_gib {71099}; // ", worn %.1f, hp %.1f -> %.1f, gib %g, the hit's piece %g,..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_limbs_wear_test.qc:20
float VR_Limb_WearTestAimAt (Ent self, Ent m, glm::vec3 xAt, float xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearTestAimAt);
	float up = 0.0f;
	while (frame.turn () && (up < 3.0f))
	{
		float a = 0.0f;
		while (frame.turn () && (a < 16.0f))
		{
			bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * a) * 22.5f);
			glm::vec3 from = xAt + (qbi::normalize (G->v_forward + (glm::vec3 (0.0f, 0.0f, 1.0f) * up)) * 24.0f);
			glm::vec3 dir = qbi::normalize (xAt - from);
			// traceline(from, xAt + dir * 8, MOVE_HITMODEL | MOVE_HITGIBS, self);
			bi::traceline (from, xAt + (dir * 8.0f), 768.0f, self);
			bool t1 = !G->trace_startsolid;
			if ((G->trace_ent == m) && t1 && (qc::VR_Limb_WearPiece (m, G->trace_endpos) == xPiece))
			{
				G->vr_wtest_from = from;
				G->vr_wtest_dir = dir;
				G->vr_wtest_at = G->trace_endpos;
				return 1.0f;
			}
			a = a + 1.0f;
		}
		up = up + 1.0f;
	}
	return 0.0f;
}

// vr_limbs_wear_test.qc:44
float VR_Limb_WearTestAim (Ent self, Ent m, glm::vec3 xAt, float xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearTestAim);
	if (qc::VR_Limb_WearTestAimAt (self, m, xAt, xPiece) != 0.0f)
	{
		return 1.0f;
	}
	if (xPiece <= 0.0f)
	{
		return 0.0f;
	}
	glm::vec3 o = bi::limbplace (m, xPiece, 0.0f);
	float t0 = qc::VR_Limb_WearTestAimAt (self, m, o, xPiece);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Limb_WearTestAimAt (self, m, (o + xAt) * 0.5f, xPiece);
	}
	return t0 || F (OFS_RETURN);
}

// vr_limbs_wear_test.qc:62
float VR_Limb_WearTestBone (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearTestBone);
	float b = qc::VR_Limb_TestBone (m);
	bool t0 = b > 0.0f;
	if (t0)
	{
		bi::limbplace (m, b, 3.0f);
		F (OFS_RETURN) = qc::VR_Limb_WearTestAim (game::self (), m, QV (OFS_RETURN), b);
	}
	if (t0 && F (OFS_RETURN))
	{
		return b;
	}
	float top = qc::VR_Limb_TopJoints (m);
	float all = bi::ragdolllimbs (m, 0.0f);
	float pass = 0.0f;
	while (frame.turn () && (pass < 2.0f))
	{
		// for(float c = 1; c < VR_LIMB_JOINTS; c++)
		float c = 1.0f;
		while (frame.turn () && (c < 24.0f))
		{
			t0 = (c != b) && (float)((int)all & (int)qc::VR_Limb_Bit (c)) &&
			     ((pass == 1.0f) || !((float)((int)top & (int)qc::VR_Limb_Bit (c))));
			if (t0)
			{
				bi::limbplace (m, c, 3.0f);
				F (OFS_RETURN) = qc::VR_Limb_WearTestAim (game::self (), m, QV (OFS_RETURN), c);
			}
			if (t0 && F (OFS_RETURN))
			{
				return c;
			}
			c = c + 1.0f;
		}
		pass = pass + 1.0f;
	}
	return -1.0f;
}

// vr_limbs_wear_test.qc:86
void VR_Limb_WearTestHit (float xTest, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearTestHit);
	int s;
	glm::vec3 from = G->vr_wtest_from;
	glm::vec3 dir = G->vr_wtest_dir;
	glm::vec3 at = from + (dir * 24.0f);
	qc::VR_Hit_End ();
	if ((xTest == 30.0f) || (xTest == 31.0f) || (xTest == 37.0f) || (xTest == 38.0f))
	{
		float ssg = xTest == 31.0f;
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
		G->vr_decap_weapon = ssg != 0.0f ? qk::QVR_DECAP_SSG : qk::QVR_DECAP_SHOTGUN;
		game::self ().set (&qfields::damage_weapon, qk::IT_SHOTGUN);
		G->vr_pellet_damage = qbi::cvar_hget (ssg != 0.0f ? G->cvarh_vr_dmg_super_shotgun : G->cvarh_vr_dmg_shotgun);
		G->vr_tracer_hand = qk::cVR_MainHand;
		G->vr_tracer_from = from;
		qc::FireBulletsImpl (ssg != 0.0f ? 14.0f : 6.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f), from, 4096.0f, 0.0f);
		G->vr_pellet_damage = 0.0f;
		G->vr_decap_weapon = 0.0f;
	}
	else if (xTest == 32.0f)
	{
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
		G->vr_decap_weapon = qk::QVR_DECAP_LIGHTNING;
		game::self ().set (&qfields::damage_weapon, qk::IT_LIGHTNING);
		qc::LightningDamage (from, at + (dir * 40.0f), G->self, qbi::cvar_hget (G->cvarh_vr_dmg_lightning));
		G->vr_decap_weapon = 0.0f;
	}
	else
	{
		if ((xTest == 33.0f) || (xTest == 34.0f) || (xTest == 35.0f))
		{
			int os = G->self.ofs ();
			if (xTest == 33.0f)
			{
				s = qc::launch_spike (at - (dir * 4.0f), dir).ofs ();
			}
			else
			{
				s = bi::spawn ().ofs ();
				Ent (s).set (&qfields::owner, G->self);
				Ent (s).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
				Ent (s).set (&qfields::solid, qk::SOLID_BBOX);
				Ent (s).set (&qfields::velocity, dir * 1000.0f);
				Ent (s).set (&qfields::angles, bi::vectoangles (dir));
				Ent (s).set (&qfields::think, game::Fn (fnum::SUB_Remove));
				Ent (s).set (&qfields::nextthink, G->time + 0.100000001f);
				bi::setsize (Ent (s), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
				bi::setorigin (Ent (s), at - (dir * 4.0f));
				if (xTest == 34.0f)
				{
					Ent (s).set (&qfields::classname, qstr::rifle_laser);
					Ent (s).set (&qfields::vr_laser_damage, 18.0f);
					// AD support: an AD projectile pellet (vr_ad_bridge.qc VR_AD_PelletHit)
				}
				else
				{
					Ent (s).set (&qfields::classname, qstr::proj_bullet);
					Ent (s).set (&qfields::vr_ad_impactdir, dir);
					Ent (s).set (&qfields::vr_ad_launchfrom, from);
				}
			}
			if (xTest == 35.0f)
			{
				// AD support: one pellet of no blast (vr_ad_shotserial 0)
				qc::VR_AD_PelletHit (m, Ent (s), 4.0f);
				bi::remove (Ent (s));
			}
			else
			{
				G->other = m;
				G->self = Ent (s);
				if (xTest == 33.0f)
				{
					qc::spike_touch ();
				}
				else
				{
					qc::VR_RifleLaser_Touch ();
				}
				G->self = Ent (os);
			}
		}
		else if ((xTest >= 41.0f) && (xTest <= 44.0f))
		{
			// float wasWeapon = VRGetEntWeapon(self, cVR_MainHand);
			float wasWeapon = E (G->self)->weapon + (E (G->self)->weapon2 * 0.0f);
			int wasInst = qc::VRGetEntWeaponInst (G->self, qk::cVR_MainHand).ofs ();
			qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, WID_FIST);
			qc::VRSetEntWeaponInst (G->self, qk::cVR_MainHand, G->world);
			// (its 0.35 s between strikes: the test's hits come one a frame)
			m.set (&qfields::vr_corpse_struck, 0.0f);
			// (on the piece's skin, as the hand's trace meets it)
			at = G->vr_wtest_at;
			if (xTest <= 42.0f)
			{
				qc::VR_Corpse_Struck (qk::cVR_MainHand, m, at, dir, 7.0f, 0.0f);
			}
			else
			{
				int bl = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
				Ent (bl).set (&qfields::mh_thing, qk::VR_MTHING_FIST);
				Ent (bl).set (&qfields::mh_kind, qk::VR_MKIND_PUNCH);
				// (7 m/s on the melee's curve)
				Ent (bl).set (&qfields::mh_strength,
				              7.0f / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed) * qk::VR_MELEE_GOOD));
				Ent (bl).set (&qfields::mh_c_pos, at);
				Ent (bl).set (&qfields::mh_c_dir, dir);
				qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, dir);
				float t91 = qc::VRMeleeDmg (game::self (), qk::cVR_MainHand, qbi::cvar_hget (G->cvarh_vr_dmg_fist));
				qc::T_Damage_VRMelee (m, G->self, G->self, t91);
			}
			qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, wasWeapon);
			qc::VRSetEntWeaponInst (G->self, qk::cVR_MainHand, Ent (wasInst));
		}
		else if (xTest == 36.0f)
		{
			// float oldWeapon = VRGetEntWeapon(self, cVR_MainHand);
			float oldWeapon = E (G->self)->weapon + (E (G->self)->weapon2 * 0.0f);
			qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, WID_AXE);
			at = G->vr_wtest_at;
			qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, dir);
			qc::T_Damage (m, G->self, G->self, 20.0f);
			qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, oldWeapon);
		}
	}
	qc::VR_Hit_End ();
}

// vr_limbs_wear_test.qc:211
void VR_Limb_WearTestEvery (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearTestEvery);
	float t1 = F (77525); // (read before written on a path: the VM's slot)
	float t2 = F (77526); // (read before written on a path: the VM's slot)
	int ternary_77521;
	float hpBefore = E (m)->vr_corpse_hp;
	float ok = 1.0f;
	float pieces = 0.0f;
	float hitsAll = 0.0f;
	// for(float k = 0; k <= VR_LIMB_JOINTS; k++)
	float k = 0.0f;
	while (frame.turn () && (k <= 24.0f))
	{
		// float piece = (k == VR_LIMB_JOINTS) ? 0 : k; // (the head last: off, the ragdoll still lies whole)
		float piece = k == 24.0f ? 0.0f : k;
		// (not one cut off with its parent)
		float t0 = k == 0.0f;
		if (!QI (t0))
		{
			t1 = piece > 0.0f;
			if (QI (t1))
			{
				t2 = bi::ragdolllimbs (m, 0.0f);
				t2 = !((float)((int)t2 & (int)qc::VR_AgArmor_Bit (piece)));
			}
			t1 = t1 && t2;
		}
		t0 = t0 || t1;
		t1 = E (m)->vr_gib;
		if (t0 || t1)
		{
		}
		else
		{
			glm::vec3 at = piece == 0.0f ? bi::ragdollcut (m, 6.0f) : bi::limbplace (m, piece, 3.0f);
			if (!QI (qc::VR_Limb_WearTestAim (game::self (), m, at, piece)))
			{
				bi::bprint (bi::sprintf (qstr::limbtest_wear_45_joint_g_no, piece));
			}
			else
			{
				float cuts = G->vr_limb_cuts;
				float pops = G->vr_limb_pops;
				float headless = E (m)->vr_headless;
				float hits = 0.0f;
				while (frame.turn ())
				{
					t0 = hits < 60.0f && !E (m)->vr_gib && E (m)->vr_corpse && (G->vr_limb_cuts == cuts);
					t1 = G->vr_limb_pops == pops;
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = E (m)->vr_headless == headless;
					}
					if (!(t0 && t1))
						break;
					t0 = hits != 0.0f;
					if (QI (t0))
					{
						glm::vec3 ternary_77517 = piece == 0.0f ? bi::ragdollcut (m, 6.0f) : bi::limbplace (m, piece, 3.0f);
						t0 = !qc::VR_Limb_WearTestAim (game::self (), m, ternary_77517, piece);
					}
					if (hits && t0)
					{
						break;
					}
					qc::VR_Limb_WearTestHit (41.0f, m);
					hits = hits + 1.0f;
				}
				if (piece == 0.0f)
				{
					t0 = E (m)->vr_headless;
					t1 = !headless;
					ternary_77521 = QI (t0 && t1);
				}
				else
				{
					t1 = G->vr_limb_pops - pops;
					ternary_77521 = QI (((G->vr_limb_cuts - cuts) + t1) >= 1.0f);
				}
				float came = QF (ternary_77521);
				t0 = ok && came;
				if (QI (t0))
				{
					t1 = !E (m)->vr_gib;
				}
				ok = t0 && t1;
				pieces = pieces + 1.0f;
				hitsAll = hitsAll + hits;
				bi::bprint (bi::sprintf (qstr::limbtest_wear_45_joint_g_s,
				                         piece,
				                         came != 0.0f ? qstr::off.id () : qstr::not_off.id (),
				                         hits,
				                         E (m)->vr_gib));
			}
		}
		k = k + 1.0f;
	}
	ok = (ok && (pieces >= 3.0f) && (E (m)->vr_corpse_hp == hpBefore)) && !E (m)->vr_gib;
	bi::bprint (bi::sprintf (qstr::limbtest_wear_45_s_on_s,
	                         ok != 0.0f ? qstr::pass.id () : qstr::fail.id (),
	                         E (m)->classname.bits (),
	                         pieces,
	                         hitsAll,
	                         hpBefore,
	                         E (m)->vr_corpse_hp,
	                         E (m)->vr_gib));
}

// vr_limbs_wear_test.qc:256
void VR_Limb_WearTest (float xTest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearTest);
	float t3;
	float t2;
	int m = qc::VR_Limb_TestTarget (game::self (), 0.0f).ofs ();
	if ((m == G->world.ofs ()) || !bi::isragdoll (Ent (m)))
	{
		bi::bprint (bi::sprintf (qstr::limbtest_wear_g_no_ragdolled_corpse, xTest));
		return;
	}
	if (xTest == 45.0f)
	{
		qc::VR_Limb_WearTestEvery (Ent (m));
		return;
	}
	if (xTest == 46.0f)
	{
		if (!QI (qc::VR_Limb_WearTestAim (game::self (), Ent (m), bi::limbplace (Ent (m), 0.0f, 3.0f), -1.0f)))
		{
			bi::bprint (qstr::limbtest_wear_46_no_clear_way);
			return;
		}
		float hp0 = E (m)->vr_corpse_hp;
		// float wasW = VRGetEntWeapon(self, cVR_MainHand);
		float wasW = E (G->self)->weapon + (E (G->self)->weapon2 * 0.0f);
		int wasI = qc::VRGetEntWeaponInst (G->self, qk::cVR_MainHand).ofs ();
		qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, WID_SHOTGUN);
		int t90 = qc::WeaponInst_New (0.0f).ofs ();
		qc::VRSetEntWeaponInst (G->self, qk::cVR_MainHand, Ent (t90));
		float n = 0.0f;
		float most = 0.0f;
		n = 0.0f;
		while (frame.turn ())
		{
			t2 = n < 12.0f && !E (m)->vr_gib;
			t3 = E (m)->vr_corpse;
			if (!(t2 && t3))
				break;
			Ent (m).set (&qfields::vr_corpse_struck, 0.0f);
			G->vr_corpse_last_hit = 0.0f;
			qc::VR_Corpse_Struck (qk::cVR_MainHand, Ent (m), G->vr_wtest_at, G->vr_wtest_dir, 9.0f, 0.0f);
			most = qbi::max_ (most, G->vr_corpse_last_hit);
			n = n + 1.0f;
		}
		qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, wasW);
		qc::VRSetEntWeaponInst (G->self, qk::cVR_MainHand, Ent (wasI));
		int ternary = (!E (m)->vr_gib) && (n == 12.0f) ? qstr::pass.id () : qstr::fail.id ();
		float t91 = qbi::cvar_hget (G->cvarh_vr_corpse_gib_overkill);
		bi::bprint (bi::sprintf (qstr::limbtest_wear_46_s_on_s, ternary, E (m)->classname.bits (), n, most, t91));
		bi::bprint (bi::sprintf (qstr::hp_1f_1f_gib_g_nl, hp0, E (m)->vr_corpse_hp, E (m)->vr_gib));
		return;
	}
	float torso = xTest == 37.0f;
	float head = (xTest == 38.0f) || (xTest == 41.0f) || (xTest == 43.0f);
	float limb = (!head) && float (!torso);
	// (a limb: aimed already)
	float b = head != 0.0f ? 0.0f : (limb != 0.0f ? qc::VR_Limb_WearTestBone (Ent (m)) : qc::VR_Limb_TestBone (Ent (m)));
	float piece = torso != 0.0f ? -1.0f : b;
	glm::vec3 at = head != 0.0f ? bi::ragdollcut (Ent (m), 6.0f) : bi::limbplace (Ent (m), torso != 0.0f ? 0.0f : b, 3.0f);
	if (limb != 0.0f ? QI (b < 0.0f) : QI (!qc::VR_Limb_WearTestAim (game::self (), Ent (m), at, piece)))
	{
		bi::bprint (bi::sprintf (qstr::limbtest_wear_g_no_clear_way, xTest, E (m)->classname.bits (), piece));
		return;
	}
	float cuts = G->vr_limb_cuts;
	float pops = G->vr_limb_pops;
	float hpBefore = E (m)->vr_corpse_hp;
	// (the test limb's worn damage; 37: every piece's)
	float dmgBefore = 0.0f;
	// for(float j = 0; j < VR_LIMB_JOINTS; j++)
	float j = 0.0f;
	while (frame.turn () && (j < 24.0f))
	{
		if (torso || (j == b))
		{
			t2 = QCPP_LOADF (m, game::at (G->vr_limb_corpse_dmg, j));
			dmgBefore = dmgBefore + t2;
		}
		j = j + 1.0f;
	}
	float hits = 0.0f;
	float headless = E (m)->vr_headless;
	while (frame.turn ())
	{
		t2 = hits < 80.0f && !E (m)->vr_gib && E (m)->vr_corpse && (G->vr_limb_cuts == cuts);
		t3 = G->vr_limb_pops == pops;
		t2 = t2 && t3;
		if (QI (t2))
		{
			t3 = E (m)->vr_headless == headless;
		}
		if (!(t2 && t3))
			break;
		qc::VR_Limb_WearTestHit (xTest, Ent (m));
		hits = hits + 1.0f;
	}
	float off = (G->vr_limb_cuts - cuts) + (G->vr_limb_pops - pops);
	float worn = 0.0f;
	float ok = 0.0f;
	if (torso != 0.0f)
	{
		// for(float i = 0; i < VR_LIMB_JOINTS; i++)
		float i = 0.0f;
		while (frame.turn () && (i < 24.0f))
		{
			// (none worn into a piece: the torso's blasts are the whole body's)
			t2 = QCPP_LOADF (m, game::at (G->vr_limb_corpse_dmg, i));
			worn = worn + t2;
			i = i + 1.0f;
		}
		worn = worn - dmgBefore;
		if ((E (m)->vr_gib || !E (m)->vr_corpse || (E (m)->vr_corpse_hp <= 0.0f)) && (worn == 0.0f))
		{
			ok = 1.0f;
		}
	}
	else
	{
		worn = QCPP_LOADF (m, game::at (G->vr_limb_corpse_dmg, b));
		// (a head's pop is no limb's)
		int ternary_77535 = head != 0.0f ? QI (E (m)->vr_headless && (!headless) && (off == 0.0f)) : QI (off == 1.0f);
		float came = QF (ternary_77535);
		if (((!E (m)->vr_gib) && E (m)->vr_corpse && (E (m)->vr_corpse_hp == hpBefore)) && came && (worn > dmgBefore))
		{
			ok = 1.0f;
		}
	}
	bi::bprint (bi::sprintf (qstr::limbtest_wear_g_s_on_s,
	                         xTest,
	                         ok != 0.0f ? qstr::pass.id () : qstr::fail.id (),
	                         E (m)->classname.bits (),
	                         piece,
	                         hits,
	                         G->vr_limb_cuts - cuts,
	                         G->vr_limb_pops - pops));
	float t92 = qc::VR_Limb_WearPiece (Ent (m), G->vr_wtest_at);
	bi::bprint (
	    bi::sprintf (qstr::worn_1f_hp_1f_1f_gib, worn, hpBefore, E (m)->vr_corpse_hp, E (m)->vr_gib, t92, E (m)->vr_ar_mask));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
