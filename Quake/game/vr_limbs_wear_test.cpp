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

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Limb_WearTestAimAt = 19786;
constexpr int VR_Limb_WearTestAim = 19787;
constexpr int VR_Limb_WearTestBone = 19788;
constexpr int VR_Limb_WearTestHit = 19789;
constexpr int VR_Limb_WearTestEvery = 19790;
constexpr int VR_Limb_WearTest = 19791;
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
	float up, a;
	glm::vec3 from, dir, v0;
	bool t0, t1;
	// for(float up = 0; up < 3; up++)
	up = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(up < 3.0f))
			break;
		// for(float a = 0; a < 16; a++)
		a = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(a < 16.0f))
				break;
			// makevectors('0 1 0' * a * 22.5);
			bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * a) * 22.5f);
			// vector from = xAt + normalize(v_forward + '0 0 1' * up) * 24;
			v0 = qbi::normalize (G->v_forward + (glm::vec3 (0.0f, 0.0f, 1.0f) * up)) * 24.0f;
			from = xAt + v0;
			// vector dir = normalize(xAt - from);
			dir = qbi::normalize (xAt - from);
			// traceline(from, xAt + dir * 8, MOVE_HITMODEL | MOVE_HITGIBS, self);
			bi::traceline (from, xAt + (dir * 8.0f), 768.0f, self);
			// if(trace_ent == m && !trace_startsolid && VR_Limb_WearPiece(m, trace_endpos) == xPiece)
			t1 = !G->trace_startsolid;
			t0 = (G->trace_ent == m) && t1;
			if (t0)
			{
				t1 = qc::VR_Limb_WearPiece (m, G->trace_endpos) == xPiece;
			}
			if (t0 && t1)
			{
				// vr_wtest_from = from;
				G->vr_wtest_from = from;
				// vr_wtest_dir = dir;
				G->vr_wtest_dir = dir;
				// vr_wtest_at = trace_endpos;
				G->vr_wtest_at = G->trace_endpos;
				// return TRUE;
				return 1.0f;
			}
			// }
			a = a + 1.0f;
		}
		// }
		up = up + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_limbs_wear_test.qc:44
float VR_Limb_WearTestAim (Ent self, Ent m, glm::vec3 xAt, float xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearTestAim);
	float t0;
	glm::vec3 o;
	// if(VR_Limb_WearTestAimAt(m, xAt, xPiece))
	t0 = qc::VR_Limb_WearTestAimAt (self, m, xAt, xPiece) != 0.0f;
	if (QI (t0))
	{
		// return TRUE;
		return 1.0f;
	}
	// if(xPiece <= 0)
	if (xPiece <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector o = limbplace(m, xPiece, 0);
	o = bi::limbplace (m, xPiece, 0.0f);
	// return VR_Limb_WearTestAimAt(m, o, xPiece) || VR_Limb_WearTestAimAt(m, (o + xAt) * 0.5, xPiece);
	t0 = qc::VR_Limb_WearTestAimAt (self, m, o, xPiece);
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
	float t1 = F (77506); // (read before written on a path: the VM's slot)
	float t2 = F (86966); // (read before written on a path: the VM's slot)
	float b, top, all, pass, c;
	bool t0;
	// float b = VR_Limb_TestBone(m);
	b = qc::VR_Limb_TestBone (m);
	// if((b > 0) && VR_Limb_WearTestAim(m, limbplace(m, b, 3), b))
	t0 = b > 0.0f;
	if (t0)
	{
		bi::limbplace (m, b, 3.0f);
		F (OFS_RETURN) = qc::VR_Limb_WearTestAim (game::self (), m, QV (OFS_RETURN), b);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return b;
		return b;
	}
	// float top = VR_Limb_TopJoints(m);
	top = qc::VR_Limb_TopJoints (m);
	// float all = ragdolllimbs(m, 0);
	all = bi::ragdolllimbs (m, 0.0f);
	// for(float pass = 0; pass < 2; pass++)
	pass = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(pass < 2.0f))
			break;
		// for(float c = 1; c < VR_LIMB_JOINTS; c++)
		c = 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!(c < 24.0f))
				break;
			// if((c != b) && (all & VR_Limb_Bit(c)) && ((pass == 1) || !(top & VR_Limb_Bit(c)))
			t0 = c != b;
			if (t0)
			{
				t1 = (float)((int)all & (int)qc::VR_Limb_Bit (c));
			}
			t0 = t0 && t1;
			if (t0)
			{
				t1 = pass == 1.0f;
				if (!QI (t1))
				{
					t2 = (float)((int)top & (int)qc::VR_Limb_Bit (c));
					t2 = !t2;
				}
				t1 = t1 || t2;
			}
			t0 = t0 && t1;
			// && VR_Limb_WearTestAim(m, limbplace(m, c, 3), c))
			if (t0)
			{
				bi::limbplace (m, c, 3.0f);
				F (OFS_RETURN) = qc::VR_Limb_WearTestAim (game::self (), m, QV (OFS_RETURN), c);
			}
			if (t0 && F (OFS_RETURN))
			{
				// return c;
				return c;
			}
			// }
			c = c + 1.0f;
		}
		// }
		pass = pass + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_limbs_wear_test.qc:86
void VR_Limb_WearTestHit (float xTest, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearTestHit);
	float ssg, ternary, ternary_77512, ternary_77513, wasWeapon, oldWeapon, t0, t2;
	int os, s, wasInst, bl;
	glm::vec3 from, dir, at, v0;
	// vector from = vr_wtest_from;
	from = G->vr_wtest_from;
	// vector dir = vr_wtest_dir;
	dir = G->vr_wtest_dir;
	// vector at = from + dir * 24;
	at = from + (dir * 24.0f);
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// if(xTest == 30 || xTest == 31 || xTest == 37 || xTest == 38)
	t0 = (xTest == 30.0f) || (xTest == 31.0f);
	t0 = t0 || (xTest == 37.0f);
	if (t0 || (xTest == 38.0f))
	{
		// float ssg = xTest == 31;
		ssg = xTest == 31.0f;
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
		// vr_decap_weapon = ssg ? QVR_DECAP_SSG : QVR_DECAP_SHOTGUN;
		if (ssg != 0.0f)
		{
			ternary = qk::QVR_DECAP_SSG;
		}
		else
		{
			ternary = qk::QVR_DECAP_SHOTGUN;
		}
		G->vr_decap_weapon = ternary;
		// self.damage_weapon = IT_SHOTGUN;
		game::self ().set (&qfields::damage_weapon, qk::IT_SHOTGUN);
		// vr_pellet_damage = cvar_hget(ssg ? cvarh_vr_dmg_super_shotgun : cvarh_vr_dmg_shotgun);
		if (ssg != 0.0f)
		{
			ternary_77512 = G->cvarh_vr_dmg_super_shotgun;
		}
		else
		{
			ternary_77512 = G->cvarh_vr_dmg_shotgun;
		}
		G->vr_pellet_damage = qbi::cvar_hget (ternary_77512);
		// vr_tracer_hand = cVR_MainHand;
		G->vr_tracer_hand = qk::cVR_MainHand;
		// vr_tracer_from = from;
		G->vr_tracer_from = from;
		// FireBulletsImpl(ssg ? 14 : 6, dir, '0 0 0', from, 4096, FALSE);
		if (ssg != 0.0f)
		{
			ternary_77513 = 14.0f;
		}
		else
		{
			ternary_77513 = 6.0f;
		}
		qc::FireBulletsImpl (ternary_77513, dir, glm::vec3 (0.0f, 0.0f, 0.0f), from, 4096.0f, 0.0f);
		// vr_pellet_damage = 0;
		G->vr_pellet_damage = 0.0f;
		// vr_decap_weapon = 0;
		G->vr_decap_weapon = 0.0f;
		// else if(xTest == 32)
	}
	else if (xTest == 32.0f)
	{
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
		// vr_decap_weapon = QVR_DECAP_LIGHTNING;
		G->vr_decap_weapon = qk::QVR_DECAP_LIGHTNING;
		// self.damage_weapon = IT_LIGHTNING;
		game::self ().set (&qfields::damage_weapon, qk::IT_LIGHTNING);
		// LightningDamage(from, at + dir * 40, self, cvar_hget(cvarh_vr_dmg_lightning));
		v0 = at + (dir * 40.0f);
		qc::LightningDamage (from, v0, G->self, qbi::cvar_hget (G->cvarh_vr_dmg_lightning));
		// vr_decap_weapon = 0;
		G->vr_decap_weapon = 0.0f;
		// else if(xTest == 33 || xTest == 34 || xTest == 35)
	}
	else
	{
		t0 = (xTest == 33.0f) || (xTest == 34.0f);
		if (t0 || (xTest == 35.0f))
		{
			// entity os = self;
			os = G->self.ofs ();
			// if(xTest == 33)
			if (xTest == 33.0f)
			{
				// s = launch_spike(at - dir * 4, dir);
				s = qc::launch_spike (at - (dir * 4.0f), dir).ofs ();
				// else
				// s = spawn();
			}
			else
			{
				s = bi::spawn ().ofs ();
				// s.owner = self;
				Ent (s).set (&qfields::owner, G->self);
				// s.movetype = MOVETYPE_FLYMISSILE;
				Ent (s).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
				// s.solid = SOLID_BBOX;
				Ent (s).set (&qfields::solid, qk::SOLID_BBOX);
				// s.velocity = dir * 1000;
				Ent (s).set (&qfields::velocity, dir * 1000.0f);
				// s.angles = vectoangles(dir);
				Ent (s).set (&qfields::angles, bi::vectoangles (dir));
				// s.think = SUB_Remove;
				Ent (s).set (&qfields::think, G->SUB_Remove);
				// s.nextthink = time + 0.1;
				Ent (s).set (&qfields::nextthink, G->time + 0.100000001f);
				// setsize(s, '0 0 0', '0 0 0');
				bi::setsize (Ent (s), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
				// setorigin(s, at - dir * 4);
				bi::setorigin (Ent (s), at - (dir * 4.0f));
				// if(xTest == 34)
				if (xTest == 34.0f)
				{
					// s.classname = "rifle_laser";
					Ent (s).set (&qfields::classname, qstr::rifle_laser);
					// s.vr_laser_damage = 18;
					Ent (s).set (&qfields::vr_laser_damage, 18.0f);
					// else
					// s.classname = "proj_bullet"; // AD support: an AD projectile pellet (vr_ad_bridge.qc VR_AD_PelletHit)
				}
				else
				{
					Ent (s).set (&qfields::classname, qstr::proj_bullet);
					// s.vr_ad_impactdir = dir;
					Ent (s).set (&qfields::vr_ad_impactdir, dir);
					// s.vr_ad_launchfrom = from;
					Ent (s).set (&qfields::vr_ad_launchfrom, from);
					// if(xTest == 35)
				}
			}
			if (xTest == 35.0f)
			{
				// VR_AD_PelletHit(m, s, 4); // AD support: one pellet of no blast (vr_ad_shotserial 0)
				qc::VR_AD_PelletHit (m, Ent (s), 4.0f);
				// remove(s);
				bi::remove (Ent (s));
				// else
				// other = m;
			}
			else
			{
				G->other = m;
				// self = s;
				G->self = Ent (s);
				// if(xTest == 33)
				if (xTest == 33.0f)
				{
					// spike_touch();
					qc::spike_touch ();
					// else
					// VR_RifleLaser_Touch();
				}
				else
				{
					qc::VR_RifleLaser_Touch ();
					// self = os;
				}
				G->self = Ent (os);
				// else if(xTest >= 41 && xTest <= 44)
			}
		}
		else if ((xTest >= 41.0f) && (xTest <= 44.0f))
		{
			// float wasWeapon = VRGetEntWeapon(self, cVR_MainHand);
			t0 = E (G->self)->weapon;
			wasWeapon = t0 + (E (G->self)->weapon2 * 0.0f);
			// entity wasInst = VRGetEntWeaponInst(self, cVR_MainHand);
			wasInst = qc::VRGetEntWeaponInst (G->self, qk::cVR_MainHand).ofs ();
			// VRSetEntWeapon(self, cVR_MainHand, WID_FIST);
			qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, 0.0f);
			// VRSetEntWeaponInst(self, cVR_MainHand, world);
			qc::VRSetEntWeaponInst (G->self, qk::cVR_MainHand, G->world);
			// m.vr_corpse_struck = 0; // (its 0.35 s between strikes: the test's hits come one a frame)
			m.set (&qfields::vr_corpse_struck, 0.0f);
			// at = vr_wtest_at; // (on the piece's skin, as the hand's trace meets it)
			at = G->vr_wtest_at;
			// if(xTest <= 42)
			if (xTest <= 42.0f)
			{
				// VR_Corpse_Struck(cVR_MainHand, m, at, dir, 7, FALSE);
				qc::VR_Corpse_Struck (qk::cVR_MainHand, m, at, dir, 7.0f, 0.0f);
				// else
				// entity bl = VR_Blow(cVR_MainHand);
			}
			else
			{
				bl = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
				// bl.mh_thing = VR_MTHING_FIST;
				Ent (bl).set (&qfields::mh_thing, 0.0f);
				// bl.mh_kind = VR_MKIND_PUNCH;
				Ent (bl).set (&qfields::mh_kind, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// bl.mh_strength = 7 / max(0.1, cvar_hget(cvarh_vr_melee_speed) * VR_MELEE_GOOD); // (7 m/s on the melee's curve)
				t2 = 7.0f / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed) * qk::VR_MELEE_GOOD);
				Ent (bl).set (&qfields::mh_strength, t2);
				// bl.mh_c_pos = at;
				Ent (bl).set (&qfields::mh_c_pos, at);
				// bl.mh_c_dir = dir;
				Ent (bl).set (&qfields::mh_c_dir, dir);
				// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, dir);
				qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, dir);
				// T_Damage_VRMelee(m, self, self, VRMeleeDmg(cVR_MainHand, cvar_hget(cvarh_vr_dmg_fist)));
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dmg_fist);
				F (OFS_RETURN) = qc::VRMeleeDmg (game::self (), qk::cVR_MainHand, F (OFS_RETURN));
				qc::T_Damage_VRMelee (m, G->self, G->self, F (OFS_RETURN));
				// VRSetEntWeapon(self, cVR_MainHand, wasWeapon);
			}
			qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, wasWeapon);
			// VRSetEntWeaponInst(self, cVR_MainHand, wasInst);
			qc::VRSetEntWeaponInst (G->self, qk::cVR_MainHand, Ent (wasInst));
			// else if(xTest == 36)
		}
		else if (xTest == 36.0f)
		{
			// float oldWeapon = VRGetEntWeapon(self, cVR_MainHand);
			t2 = E (G->self)->weapon;
			oldWeapon = t2 + (E (G->self)->weapon2 * 0.0f);
			// VRSetEntWeapon(self, cVR_MainHand, WID_AXE);
			qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, 2.0f);
			// at = vr_wtest_at;
			at = G->vr_wtest_at;
			// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, dir);
			qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, dir);
			// T_Damage(m, self, self, 20);
			qc::T_Damage (m, G->self, G->self, 20.0f);
			// VRSetEntWeapon(self, cVR_MainHand, oldWeapon);
			qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, oldWeapon);
		}
		// VR_Hit_End();
	}
	qc::VR_Hit_End ();
	// };
}

// vr_limbs_wear_test.qc:211
void VR_Limb_WearTestEvery (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearTestEvery);
	float t1 = F (77525); // (read before written on a path: the VM's slot)
	float t2 = F (77526); // (read before written on a path: the VM's slot)
	float hpBefore, ok, pieces, hitsAll, k, piece, ternary, cuts, pops, headless, hits, came, t0;
	int ternary_77521, ternary_77522, ternary_77523;
	glm::vec3 at, ternary_77510, ternary_77517, v0;
	// float hpBefore = m.vr_corpse_hp;
	hpBefore = E (m)->vr_corpse_hp;
	// float ok = TRUE;
	ok = 1.0f;
	// float pieces = 0;
	pieces = 0.0f;
	// float hitsAll = 0;
	hitsAll = 0.0f;
	// for(float k = 0; k <= VR_LIMB_JOINTS; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k <= 24.0f))
			break;
		// float piece = (k == VR_LIMB_JOINTS) ? 0 : k; // (the head last: off, the ragdoll still lies whole)
		if (k == 24.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = k;
		}
		piece = ternary;
		// if((k == 0) || ((piece > 0) && !(ragdolllimbs(m, 0) & VR_AgArmor_Bit(piece))) || m.vr_gib) // (not one cut off with its parent)
		t0 = k == 0.0f;
		if (!QI (t0))
		{
			t1 = piece > 0.0f;
			if (QI (t1))
			{
				t2 = bi::ragdolllimbs (m, 0.0f);
				t2 = (float)((int)t2 & (int)qc::VR_AgArmor_Bit (piece));
				t2 = !t2;
			}
			t1 = t1 && t2;
		}
		t0 = t0 || t1;
		t1 = E (m)->vr_gib;
		if (t0 || t1)
		{
			// continue;
			// vector at = (piece == 0) ? ragdollcut(m, 6) : limbplace(m, piece, 3);
		}
		else
		{
			if (piece == 0.0f)
			{
				v0 = bi::ragdollcut (m, 6.0f);
				ternary_77510 = v0;
			}
			else
			{
				ternary_77510 = bi::limbplace (m, piece, 3.0f);
			}
			at = ternary_77510;
			// if(!VR_Limb_WearTestAim(m, at, piece))
			t0 = qc::VR_Limb_WearTestAim (game::self (), m, at, piece);
			if (!QI (t0))
			{
				// bprint(sprintf("limbtest: wear 45 joint %g: no clear way in (skipped)\n", piece));
				bi::bprint (bi::sprintf (qstr::limbtest_wear_45_joint_g_no, piece));
				// continue;
				// float cuts = vr_limb_cuts;
			}
			else
			{
				cuts = G->vr_limb_cuts;
				// float pops = vr_limb_pops;
				pops = G->vr_limb_pops;
				// float headless = m.vr_headless;
				headless = E (m)->vr_headless;
				// float hits = 0;
				hits = 0.0f;
				// while((hits < 60) && !m.vr_gib && m.vr_corpse && (vr_limb_cuts == cuts) && (vr_limb_pops == pops) && (m.vr_headless == headless))
				for (;;)
				{
					frame.loop ();
					t0 = hits < 60.0f && !E (m)->vr_gib;
					t0 = t0 && E (m)->vr_corpse;
					t0 = t0 && (G->vr_limb_cuts == cuts);
					t1 = G->vr_limb_pops == pops;
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = E (m)->vr_headless == headless;
					}
					if (!(t0 && t1))
						break;
					// if(hits && !VR_Limb_WearTestAim(m, (piece == 0) ? ragdollcut(m, 6) : limbplace(m, piece, 3), piece))
					t0 = hits != 0.0f;
					if (QI (t0))
					{
						if (piece == 0.0f)
						{
							v0 = bi::ragdollcut (m, 6.0f);
							ternary_77517 = v0;
						}
						else
						{
							ternary_77517 = bi::limbplace (m, piece, 3.0f);
						}
						t0 = !qc::VR_Limb_WearTestAim (game::self (), m, ternary_77517, piece);
					}
					if (hits && t0)
					{
						// break;
						break;
					}
					// VR_Limb_WearTestHit(41, m);
					qc::VR_Limb_WearTestHit (41.0f, m);
					// hits++;
					hits = hits + 1.0f;
				}
				// }
				// float came = (piece == 0) ? (m.vr_headless && !headless) : (((vr_limb_cuts - cuts) + (vr_limb_pops - pops)) >= 1);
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
				came = QF (ternary_77521);
				// ok = (ok && came && !m.vr_gib);
				t0 = ok && came;
				if (QI (t0))
				{
					t1 = !E (m)->vr_gib;
				}
				ok = t0 && t1;
				// pieces++;
				pieces = pieces + 1.0f;
				// hitsAll = hitsAll + hits;
				hitsAll = hitsAll + hits;
				// bprint(sprintf("limbtest: wear 45 joint %g: %s after %g punches, gib %g\n", piece, came ? "off" : "NOT off", hits, m.vr_gib));
				if (came != 0.0f)
				{
					ternary_77522 = qstr::off.id ();
				}
				else
				{
					ternary_77522 = qstr::not_off.id ();
				}
				bi::bprint (bi::sprintf (qstr::limbtest_wear_45_joint_g_s, piece, ternary_77522, hits, E (m)->vr_gib));
				// }
			}
		}
		k = k + 1.0f;
	}
	// ok = (ok && (pieces >= 3) && (m.vr_corpse_hp == hpBefore) && !m.vr_gib);
	t0 = ok && (pieces >= 3.0f);
	if (QI (t0))
	{
		t1 = E (m)->vr_corpse_hp == hpBefore;
	}
	ok = (t0 && t1) && !E (m)->vr_gib;
	// bprint(sprintf("limbtest: wear 45 %s on %s: %g pieces punched off in %g punches, hp %.1f -> %.1f, gib %g\n", ok ? "PASS" : "FAIL",
	if (ok != 0.0f)
	{
		ternary_77523 = qstr::pass.id ();
	}
	else
	{
		ternary_77523 = qstr::fail.id ();
		// m.classname, pieces, hitsAll, hpBefore, m.vr_corpse_hp, m.vr_gib));
	}
	bi::bprint (bi::sprintf (qstr::limbtest_wear_45_s_on_s,
	                         ternary_77523,
	                         E (m)->classname.bits (),
	                         pieces,
	                         hitsAll,
	                         hpBefore,
	                         E (m)->vr_corpse_hp,
	                         E (m)->vr_gib));
	// };
}

// vr_limbs_wear_test.qc:256
void VR_Limb_WearTest (float xTest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearTest);
	float t1 = F (77538); // (read before written on a path: the VM's slot)
	float t3 = F (86980); // (read before written on a path: the VM's slot)
	float hp0, wasW, n, most, torso, head, limb, b, ternary_77511, ternary_77512, piece, ternary_77514, ternary_77521,
	    cuts, pops, hpBefore, dmgBefore, j, hits, headless, off, worn, ok, i, came, t0, t2;
	int m, wasI, ternary, ternary_77522, ternary_77535, ternary_77536;
	glm::vec3 at, ternary_77518, v0;
	// entity m = VR_Limb_TestTarget(0);
	m = qc::VR_Limb_TestTarget (game::self (), 0.0f).ofs ();
	// if(m == world || !isragdoll(m))
	t0 = m == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = !bi::isragdoll (Ent (m));
	}
	if (t0 || t1)
	{
		// bprint(sprintf("limbtest: wear %g: no ragdolled corpse with limbs near FAIL\n", xTest));
		bi::bprint (bi::sprintf (qstr::limbtest_wear_g_no_ragdolled_corpse, xTest));
		// return;
		return;
	}
	// if(xTest == 45)
	if (xTest == 45.0f)
	{
		// VR_Limb_WearTestEvery(m);
		qc::VR_Limb_WearTestEvery (Ent (m));
		// return;
		return;
	}
	// if(xTest == 46)
	if (xTest == 46.0f)
	{
		// if(!VR_Limb_WearTestAim(m, limbplace(m, 0, 3), -1))
		t0 = qc::VR_Limb_WearTestAim (game::self (), Ent (m), bi::limbplace (Ent (m), 0.0f, 3.0f), -1.0f);
		if (!QI (t0))
		{
			// bprint("limbtest: wear 46: no clear way into the torso FAIL\n");
			bi::bprint (qstr::limbtest_wear_46_no_clear_way);
			// return;
			return;
		}
		// float hp0 = m.vr_corpse_hp;
		hp0 = E (m)->vr_corpse_hp;
		// float wasW = VRGetEntWeapon(self, cVR_MainHand);
		t0 = E (G->self)->weapon;
		wasW = t0 + (E (G->self)->weapon2 * 0.0f);
		// entity wasI = VRGetEntWeaponInst(self, cVR_MainHand);
		wasI = qc::VRGetEntWeaponInst (G->self, qk::cVR_MainHand).ofs ();
		// VRSetEntWeapon(self, cVR_MainHand, WID_SHOTGUN);
		qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, 4.0f);
		// VRSetEntWeaponInst(self, cVR_MainHand, WeaponInst_New(0));
		I (OFS_RETURN) = qc::WeaponInst_New (0.0f).ofs ();
		qc::VRSetEntWeaponInst (G->self, qk::cVR_MainHand, Ent (QI (F (OFS_RETURN))));
		// float n = 0;
		n = 0.0f;
		// float most = 0;
		most = 0.0f;
		// for(n = 0; (n < 12) && !m.vr_gib && m.vr_corpse; n++)
		n = 0.0f;
		for (;;)
		{
			frame.loop ();
			t2 = n < 12.0f && !E (m)->vr_gib;
			t3 = E (m)->vr_corpse;
			if (!(t2 && t3))
				break;
			// m.vr_corpse_struck = 0;
			Ent (m).set (&qfields::vr_corpse_struck, 0.0f);
			// vr_corpse_last_hit = 0;
			G->vr_corpse_last_hit = 0.0f;
			// VR_Corpse_Struck(cVR_MainHand, m, vr_wtest_at, vr_wtest_dir, 9, FALSE);
			qc::VR_Corpse_Struck (qk::cVR_MainHand, Ent (m), G->vr_wtest_at, G->vr_wtest_dir, 9.0f, 0.0f);
			// most = max(most, vr_corpse_last_hit);
			most = qbi::max_ (most, G->vr_corpse_last_hit);
			// }
			n = n + 1.0f;
		}
		// VRSetEntWeapon(self, cVR_MainHand, wasW);
		qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, wasW);
		// VRSetEntWeaponInst(self, cVR_MainHand, wasI);
		qc::VRSetEntWeaponInst (G->self, qk::cVR_MainHand, Ent (wasI));
		// (!m.vr_gib && (n == 12)) ? "PASS" : "FAIL", m.classname, n, most, cvar_hget(cvarh_vr_corpse_gib_overkill)));
		if ((!E (m)->vr_gib) && (n == 12.0f))
		{
			ternary = qstr::pass.id ();
		}
		else
		{
			ternary = qstr::fail.id ();
		}
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_corpse_gib_overkill);
		bi::bprint (bi::sprintf (qstr::limbtest_wear_46_s_on_s, ternary, E (m)->classname.bits (), n, most, F (OFS_RETURN)));
		// bprint(sprintf(", hp %.1f -> %.1f, gib %g\n", hp0, m.vr_corpse_hp, m.vr_gib));
		bi::bprint (bi::sprintf (qstr::hp_1f_1f_gib_g_nl, hp0, E (m)->vr_corpse_hp, E (m)->vr_gib));
		// return;
		return;
	}
	// float torso = xTest == 37;
	torso = xTest == 37.0f;
	// float head = xTest == 38 || xTest == 41 || xTest == 43;
	t2 = (xTest == 38.0f) || (xTest == 41.0f);
	head = t2 || (xTest == 43.0f);
	// float limb = !head && !torso;
	t3 = !torso;
	limb = (!head) && t3;
	// float b = head ? 0 : (limb ? VR_Limb_WearTestBone(m) : VR_Limb_TestBone(m)); // (a limb: aimed already)
	if (head != 0.0f)
	{
		ternary_77511 = 0.0f;
	}
	else
	{
		if (limb != 0.0f)
		{
			t2 = qc::VR_Limb_WearTestBone (Ent (m));
			ternary_77512 = t2;
		}
		else
		{
			ternary_77512 = qc::VR_Limb_TestBone (Ent (m));
		}
		ternary_77511 = ternary_77512;
	}
	b = ternary_77511;
	// float piece = torso ? -1 : b;
	if (torso != 0.0f)
	{
		ternary_77514 = -1.0f;
	}
	else
	{
		ternary_77514 = b;
	}
	piece = ternary_77514;
	// vector at = head ? ragdollcut(m, 6) : limbplace(m, torso ? 0 : b, 3);
	if (head != 0.0f)
	{
		v0 = bi::ragdollcut (Ent (m), 6.0f);
		ternary_77518 = v0;
	}
	else
	{
		if (torso != 0.0f)
		{
			ternary_77521 = 0.0f;
		}
		else
		{
			ternary_77521 = b;
		}
		ternary_77518 = bi::limbplace (Ent (m), ternary_77521, 3.0f);
	}
	at = ternary_77518;
	// if(limb ? (b < 0) : !VR_Limb_WearTestAim(m, at, piece))
	if (limb != 0.0f)
	{
		ternary_77522 = QI (b < 0.0f);
	}
	else
	{
		ternary_77522 = QI (!qc::VR_Limb_WearTestAim (game::self (), Ent (m), at, piece));
	}
	if (ternary_77522)
	{
		// bprint(sprintf("limbtest: wear %g: no clear way into %s's piece %g FAIL\n", xTest, m.classname, piece));
		bi::bprint (bi::sprintf (qstr::limbtest_wear_g_no_clear_way, xTest, E (m)->classname.bits (), piece));
		// return;
		return;
	}
	// float cuts = vr_limb_cuts;
	cuts = G->vr_limb_cuts;
	// float pops = vr_limb_pops;
	pops = G->vr_limb_pops;
	// float hpBefore = m.vr_corpse_hp;
	hpBefore = E (m)->vr_corpse_hp;
	// float dmgBefore = 0; // (the test limb's worn damage; 37: every piece's)
	dmgBefore = 0.0f;
	// for(float j = 0; j < VR_LIMB_JOINTS; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(j < 24.0f))
			break;
		// if(torso || j == b)
		if (torso || (j == b))
		{
			// dmgBefore = dmgBefore + m.vr_limb_corpse_dmg[j];
			t2 = QCPP_LOADF (m, game::at (G->vr_limb_corpse_dmg, j));
			dmgBefore = dmgBefore + t2;
		}
		// }
		j = j + 1.0f;
	}
	// float hits = 0;
	hits = 0.0f;
	// float headless = m.vr_headless;
	headless = E (m)->vr_headless;
	// while((hits < 80) && !m.vr_gib && m.vr_corpse && (vr_limb_cuts == cuts) && (vr_limb_pops == pops) &&
	for (;;)
	{
		frame.loop ();
		t2 = hits < 80.0f && !E (m)->vr_gib;
		t2 = t2 && E (m)->vr_corpse;
		t2 = t2 && (G->vr_limb_cuts == cuts);
		t3 = G->vr_limb_pops == pops;
		t2 = t2 && t3;
		if (QI (t2))
		{
			// (m.vr_headless == headless))
			t3 = E (m)->vr_headless == headless;
		}
		if (!(t2 && t3))
			break;
		// VR_Limb_WearTestHit(xTest, m);
		qc::VR_Limb_WearTestHit (xTest, Ent (m));
		// hits++;
		hits = hits + 1.0f;
	}
	// }
	// float off = (vr_limb_cuts - cuts) + (vr_limb_pops - pops);
	off = (G->vr_limb_cuts - cuts) + (G->vr_limb_pops - pops);
	// float worn = 0;
	worn = 0.0f;
	// float ok = FALSE;
	ok = 0.0f;
	// if(torso)
	if (torso != 0.0f)
	{
		// for(float i = 0; i < VR_LIMB_JOINTS; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 24.0f))
				break;
			// worn = worn + m.vr_limb_corpse_dmg[i]; // (none worn into a piece: the torso's blasts are the whole body's)
			t2 = QCPP_LOADF (m, game::at (G->vr_limb_corpse_dmg, i));
			worn = worn + t2;
			// }
			i = i + 1.0f;
		}
		// worn = worn - dmgBefore;
		worn = worn - dmgBefore;
		// if((m.vr_gib || !m.vr_corpse || (m.vr_corpse_hp <= 0)) && (worn == 0))
		t2 = E (m)->vr_gib;
		t3 = t2 != 0.0f;
		if (!QI (t3))
		{
			t3 = !E (m)->vr_corpse;
		}
		t2 = t2 || t3;
		if (!QI (t2))
		{
			t3 = E (m)->vr_corpse_hp <= 0.0f;
		}
		t2 = t2 || t3;
		if (t2 && (worn == 0.0f))
		{
			// ok = TRUE;
			ok = 1.0f;
		}
		// else
		// worn = m.vr_limb_corpse_dmg[b];
	}
	else
	{
		worn = QCPP_LOADF (m, game::at (G->vr_limb_corpse_dmg, b));
		// float came = head ? (m.vr_headless && !headless && (off == 0)) : (off == 1); // (a head's pop is no limb's)
		if (head != 0.0f)
		{
			t2 = E (m)->vr_headless;
			t2 = t2 && (!headless);
			ternary_77535 = QI (t2 && (off == 0.0f));
		}
		else
		{
			ternary_77535 = QI (off == 1.0f);
		}
		came = QF (ternary_77535);
		// if(!m.vr_gib && m.vr_corpse && (m.vr_corpse_hp == hpBefore) && came && (worn > dmgBefore))
		t3 = E (m)->vr_corpse;
		t2 = (!E (m)->vr_gib) && t3;
		if (QI (t2))
		{
			t3 = E (m)->vr_corpse_hp == hpBefore;
		}
		t2 = (t2 && t3) && came;
		if (t2 && (worn > dmgBefore))
		{
			// ok = TRUE;
			ok = 1.0f;
		}
		// bprint(sprintf("limbtest: wear %g %s on %s joint %g: %g hits, cut %g popped %g", xTest, ok ? "PASS" : "FAIL",
	}
	if (ok != 0.0f)
	{
		ternary_77536 = qstr::pass.id ();
	}
	else
	{
		ternary_77536 = qstr::fail.id ();
		// m.classname, piece, hits, vr_limb_cuts - cuts, vr_limb_pops - pops));
	}
	bi::bprint (bi::sprintf (qstr::limbtest_wear_g_s_on_s,
	                         xTest,
	                         ternary_77536,
	                         E (m)->classname.bits (),
	                         piece,
	                         hits,
	                         G->vr_limb_cuts - cuts,
	                         G->vr_limb_pops - pops));
	// m.vr_gib, VR_Limb_WearPiece(m, vr_wtest_at), m.vr_ar_mask));
	F (OFS_RETURN) = qc::VR_Limb_WearPiece (Ent (m), G->vr_wtest_at);
	bi::bprint (bi::sprintf (qstr::worn_1f_hp_1f_1f_gib,
	                         worn,
	                         hpBefore,
	                         E (m)->vr_corpse_hp,
	                         E (m)->vr_gib,
	                         F (OFS_RETURN),
	                         E (m)->vr_ar_mask));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Limb_WearTestAimAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_WearTestAimAt (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
}
void VR_Limb_WearTestAim ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_WearTestAim (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
}
void VR_Limb_WearTestBone ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_WearTestBone (Ent (I (OFS_PARM0)));
}
void VR_Limb_WearTestHit ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_WearTestHit (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Limb_WearTestEvery ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_WearTestEvery (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Limb_WearTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_WearTest (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
