// cu_m_ogre.cpp -- the game code of QuakeC's copper/cu_m_ogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu_m_ogre.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_ogre.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int cu_OgreGrenadeExplode = 22775;
constexpr int cu_OgreGrenadeTouch = 22776;
constexpr int cu_OgreAimGrenade = 22777;
constexpr int cu_OgreFireGrenade = 22778;
constexpr int cu_ogre_dropammo = 22779;
constexpr int cu_chainsaw = 22780;
constexpr int cu_ogre_stand1 = 22781;
constexpr int cu_ogre_stand2 = 22782;
constexpr int cu_ogre_stand3 = 22783;
constexpr int cu_ogre_stand4 = 22784;
constexpr int cu_ogre_stand5 = 22785;
constexpr int cu_ogre_stand6 = 22786;
constexpr int cu_ogre_stand7 = 22787;
constexpr int cu_ogre_stand8 = 22788;
constexpr int cu_ogre_stand9 = 22789;
constexpr int cu_ogre_walk1 = 22790;
constexpr int cu_ogre_walk2 = 22791;
constexpr int cu_ogre_walk3 = 22792;
constexpr int cu_ogre_walk4 = 22793;
constexpr int cu_ogre_walk5 = 22794;
constexpr int cu_ogre_walk6 = 22795;
constexpr int cu_ogre_walk7 = 22796;
constexpr int cu_ogre_walk8 = 22797;
constexpr int cu_ogre_walk9 = 22798;
constexpr int cu_ogre_walk10 = 22799;
constexpr int cu_ogre_walk11 = 22800;
constexpr int cu_ogre_walk12 = 22801;
constexpr int cu_ogre_walk13 = 22802;
constexpr int cu_ogre_walk14 = 22803;
constexpr int cu_ogre_walk15 = 22804;
constexpr int cu_ogre_walk16 = 22805;
constexpr int cu_ogre_run1 = 22806;
constexpr int cu_ogre_run2 = 22807;
constexpr int cu_ogre_run3 = 22808;
constexpr int cu_ogre_run4 = 22809;
constexpr int cu_ogre_run5 = 22810;
constexpr int cu_ogre_run6 = 22811;
constexpr int cu_ogre_run7 = 22812;
constexpr int cu_ogre_run8 = 22813;
constexpr int cu_ogre_swing1 = 22814;
constexpr int cu_ogre_swing2 = 22815;
constexpr int cu_ogre_swing3 = 22816;
constexpr int cu_ogre_swing4 = 22817;
constexpr int cu_ogre_swing5 = 22818;
constexpr int cu_ogre_swing6 = 22819;
constexpr int cu_ogre_swing7 = 22820;
constexpr int cu_ogre_swing8 = 22821;
constexpr int cu_ogre_swing9 = 22822;
constexpr int cu_ogre_swing10 = 22823;
constexpr int cu_ogre_swing11 = 22824;
constexpr int cu_ogre_swing12 = 22825;
constexpr int cu_ogre_swing13 = 22826;
constexpr int cu_ogre_swing14 = 22827;
constexpr int cu_ogre_smash1 = 22828;
constexpr int cu_ogre_smash2 = 22829;
constexpr int cu_ogre_smash3 = 22830;
constexpr int cu_ogre_smash4 = 22831;
constexpr int cu_ogre_smash5 = 22832;
constexpr int cu_ogre_smash6 = 22833;
constexpr int cu_ogre_smash7 = 22834;
constexpr int cu_ogre_smash8 = 22835;
constexpr int cu_ogre_smash9 = 22836;
constexpr int cu_ogre_smash10 = 22837;
constexpr int cu_ogre_smash11 = 22838;
constexpr int cu_ogre_smash12 = 22839;
constexpr int cu_ogre_smash13 = 22840;
constexpr int cu_ogre_smash14 = 22841;
constexpr int cu_ogre_nail1 = 22842;
constexpr int cu_ogre_nail2 = 22843;
constexpr int cu_ogre_nail3 = 22844;
constexpr int cu_ogre_nail4 = 22845;
constexpr int cu_ogre_nail5 = 22846;
constexpr int cu_ogre_nail6 = 22847;
constexpr int cu_ogre_nail7 = 22848;
constexpr int cu_ogre_nail6l = 22849;
constexpr int cu_OgreCheckAttack = 22850;
constexpr int cu_ogre_pain1 = 22851;
constexpr int cu_ogre_pain2 = 22852;
constexpr int cu_ogre_pain3 = 22853;
constexpr int cu_ogre_pain4 = 22854;
constexpr int cu_ogre_pain5 = 22855;
constexpr int cu_ogre_painb1 = 22856;
constexpr int cu_ogre_painb2 = 22857;
constexpr int cu_ogre_painb3 = 22858;
constexpr int cu_ogre_painc1 = 22859;
constexpr int cu_ogre_painc2 = 22860;
constexpr int cu_ogre_painc3 = 22861;
constexpr int cu_ogre_painc4 = 22862;
constexpr int cu_ogre_painc5 = 22863;
constexpr int cu_ogre_painc6 = 22864;
constexpr int cu_ogre_paind1 = 22865;
constexpr int cu_ogre_paind2 = 22866;
constexpr int cu_ogre_paind3 = 22867;
constexpr int cu_ogre_paind4 = 22868;
constexpr int cu_ogre_paind5 = 22869;
constexpr int cu_ogre_paind6 = 22870;
constexpr int cu_ogre_paind7 = 22871;
constexpr int cu_ogre_paind8 = 22872;
constexpr int cu_ogre_paind9 = 22873;
constexpr int cu_ogre_paind10 = 22874;
constexpr int cu_ogre_paind11 = 22875;
constexpr int cu_ogre_paind12 = 22876;
constexpr int cu_ogre_paind13 = 22877;
constexpr int cu_ogre_paind14 = 22878;
constexpr int cu_ogre_paind15 = 22879;
constexpr int cu_ogre_paind16 = 22880;
constexpr int cu_ogre_paine1 = 22881;
constexpr int cu_ogre_paine2 = 22882;
constexpr int cu_ogre_paine3 = 22883;
constexpr int cu_ogre_paine4 = 22884;
constexpr int cu_ogre_paine5 = 22885;
constexpr int cu_ogre_paine6 = 22886;
constexpr int cu_ogre_paine7 = 22887;
constexpr int cu_ogre_paine8 = 22888;
constexpr int cu_ogre_paine9 = 22889;
constexpr int cu_ogre_paine10 = 22890;
constexpr int cu_ogre_paine11 = 22891;
constexpr int cu_ogre_paine12 = 22892;
constexpr int cu_ogre_paine13 = 22893;
constexpr int cu_ogre_paine14 = 22894;
constexpr int cu_ogre_paine15 = 22895;
constexpr int cu_ogre_pain = 22896;
constexpr int cu_ogre_die1 = 22897;
constexpr int cu_ogre_die2 = 22898;
constexpr int cu_ogre_die3 = 22899;
constexpr int cu_ogre_die4 = 22900;
constexpr int cu_ogre_die5 = 22901;
constexpr int cu_ogre_die6 = 22902;
constexpr int cu_ogre_die7 = 22903;
constexpr int cu_ogre_die8 = 22904;
constexpr int cu_ogre_die9 = 22905;
constexpr int cu_ogre_die10 = 22906;
constexpr int cu_ogre_die11 = 22907;
constexpr int cu_ogre_die12 = 22908;
constexpr int cu_ogre_die13 = 22909;
constexpr int cu_ogre_die14 = 22910;
constexpr int cu_ogre_bdie1 = 22911;
constexpr int cu_ogre_bdie2 = 22912;
constexpr int cu_ogre_bdie3 = 22913;
constexpr int cu_ogre_bdie4 = 22914;
constexpr int cu_ogre_bdie5 = 22915;
constexpr int cu_ogre_bdie6 = 22916;
constexpr int cu_ogre_bdie7 = 22917;
constexpr int cu_ogre_bdie8 = 22918;
constexpr int cu_ogre_bdie9 = 22919;
constexpr int cu_ogre_bdie10 = 22920;
constexpr int cu_ogre_die = 22921;
constexpr int cu_ogre_melee = 22922;
constexpr int cu_monster_ogre_spawn = 22923;
constexpr int cu_monster_ogre_spawner = 22924;
constexpr int cu_monster_ogre = 22925;
constexpr int cu_monster_ogre_marksman = 22926;
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm explobox {75710}; // "explobox"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm ogre {55674}; // "ogre"
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogdth_wav {55577}; // "ogre/ogdth.wav"
constexpr game::StrImm ogre_ogidle2_wav {55579}; // "ogre/ogidle2.wav"
constexpr game::StrImm ogre_ogidle_wav {55578}; // "ogre/ogidle.wav"
constexpr game::StrImm ogre_ogpain1_wav {55580}; // "ogre/ogpain1.wav"
constexpr game::StrImm ogre_ogsawatk_wav {55581}; // "ogre/ogsawatk.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_ogre_mdl {55360}; // "progs/ogre.mdl"
constexpr game::StrImm was_destroyed_by_an_ogre {76045}; // "was destroyed by an Ogre"
constexpr game::StrImm weapons_bounce_wav {54643}; // "weapons/bounce.wav"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm zombie {55627}; // "zombie"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_m_ogre.qc:42
void cu_OgreGrenadeExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_OgreGrenadeExplode);
	// cu_T_RadiusDamage (self, self.cu_trueowner, 40, world, cu_DMGTYPE_EXPLOSION); // QVR: the parameter's default, explicit
	F (OFS_PARM1) = E (G->self)->cu_trueowner.bits ();
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM2) = 40.0f;
	I (OFS_PARM3) = G->world.ofs ();
	F (OFS_PARM4) = qk::cu_DMGTYPE_EXPLOSION;
	QCPP_CALL (815238, 5, qct::cu_T_RadiusDamage);
	// cu_T_ExplosiveTouch();
	qc::cu_T_ExplosiveTouch ();
	// }
}

// copper/cu_m_ogre.qc:52
void cu_OgreGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_OgreGrenadeTouch);
	int t0;
	// if (other == self.owner) return;  // don't explode on owner
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (cu_CheckProjectilePassthru()) return;
	t0 = QI (qc::cu_CheckProjectilePassthru (game::self ()) != 0.0f);
	if (t0)
	{
		return;
	}
	// if (other.takedamage == cu_DAMAGE_AIM)
	if (E (G->other)->takedamage == qk::DAMAGE_AIM)
	{
		// if (other.cu_type == "zombie")
		if (QCPP_SEQ (E (G->other)->cu_type, qstr::zombie))
		{
			// cu_T_Damage (other, self, self.cu_trueowner, other.health + 25);
			qc::cu_T_Damage (G->other, G->self, Ent (QI (E (G->self)->cu_trueowner.bits ())), E (G->other)->health + 25.0f, 0.0f);
			// else if (other.cu_type == "explobox")
		}
		else if (QCPP_SEQ (E (G->other)->cu_type, qstr::explobox))
		{
			// cu_T_Damage (other, self, self.cu_trueowner, 24);
			qc::cu_T_Damage (G->other, G->self, Ent (QI (E (G->self)->cu_trueowner.bits ())), 24.0f, 0.0f);
		}
		// cu_OgreGrenadeExplode();
		qc::cu_OgreGrenadeExplode ();
		// return;
		return;
	}
	// cu_GrenadeHandlePhysics();
	qc::cu_GrenadeHandlePhysics (game::self ());
	// sound (self, cu_CHAN_VOICE, "weapons/bounce.wav", 1, cu_ATTN_NORM); // bounce sound
	qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_bounce_wav, 1.0f, qk::ATTN_NORM);
	// if (self.velocity == '0 0 0')
	if (qveq (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// self.avelocity = '0 0 0';
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// }
}

// copper/cu_m_ogre.qc:86
glm::vec3 cu_OgreAimGrenade (glm::vec3 dest, float speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_OgreAimGrenade);
	float cu_theta, cu_a, t2;
	glm::vec3 cu_angs;
	// cu_theta = cu_BallisticTheta(dest,speed,18);  // stock quake ogre firing angle is 18
	cu_theta = qc::cu_BallisticTheta (dest, speed, 18.0f);
	// if (cu_theta == cu_BAD_THETA) cu_theta = 18;
	if (cu_theta == qk::cu_BAD_THETA)
	{
		cu_theta = 18.0f;
	}
	// cu_a = vectoyaw(dest);
	cu_a = bi::vectoyaw (dest);
	// cu_angs = '0 0 0';
	cu_angs = glm::vec3 (0.0f, 0.0f, 0.0f);
	// cu_angs_y = cu_a;
	cu_angs.y = cu_a;
	// if (vlen(dest) < 160)
	t2 = qbi::vlen (dest) < 160.0f;
	if (QI (t2))
	{
		// cu_theta = cu_clamp(cu_theta, -80, 70);
		cu_theta = qc::cu_clamp (cu_theta, -80.0f, 70.0f);
		// else
		// cu_theta = cu_clamp(cu_theta, -60, 60);
	}
	else
	{
		cu_theta = qc::cu_clamp (cu_theta, -60.0f, 60.0f);
		// if (cu_skill == 3)
	}
	if (G->cu_skill == 3.0f)
	{
		// cu_theta = (cu_theta + cu_theta + 18) / 3; // nightmare: 66% z-awareness
		cu_theta = ((cu_theta + cu_theta) + 18.0f) / 3.0f;
		// else
		// cu_theta = (cu_theta + 18) / 2; // copper: 50% z-awareness
	}
	else
	{
		cu_theta = (cu_theta + 18.0f) / 2.0f;
		// cu_angs_x = -cu_theta;
	}
	cu_angs.x = 0.0f - cu_theta;
	// makevectors(cu_angs);
	bi::makevectors (cu_angs);
	// return v_forward * speed;
	return G->v_forward * speed;
}

// copper/cu_m_ogre.qc:122
void cu_OgreFireGrenade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_OgreFireGrenade);
	int cu_g;
	glm::vec3 cu_gorg, cu_gvel;
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// sound (self, cu_CHAN_WEAPON, "weapons/grenade.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_grenade_wav, 1.0f, qk::ATTN_NORM);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// cu_gorg = self.origin + v_forward * 16;
	cu_gorg = self->origin + (G->v_forward * 16.0f);
	// cu_gvel = cu_OgreAimGrenade(cu_enemy_vispos() - cu_gorg, 632);
	cu_gvel = qc::cu_OgreAimGrenade (qc::cu_enemy_vispos (self) - cu_gorg, 632.0f);
	// cu_g = cu_launch_grenade(cu_gorg, cu_gvel);
	cu_g = qc::cu_launch_grenade (cu_gorg, cu_gvel).ofs ();
	// cu_g.touch = cu_OgreGrenadeTouch;
	Ent (cu_g).set (&qfields::touch, G->cu_OgreGrenadeTouch);
	// cu_g.cu_th_die = cu_OgreGrenadeExplode;
	Ent (cu_g).set (&qfields::cu_th_die, G->cu_OgreGrenadeExplode);
	// }
}

// copper/cu_m_ogre.qc:142
void cu_ogre_dropammo (Ent self)
{
	const FnFrame frame (fnum::cu_ogre_dropammo);
	// self.ammo_rockets = 1;
	self.set (&qfields::ammo_rockets, 1.0f);
	// cu_DropBackpack();
	qc::cu_DropBackpack (self);
	// }
}

// copper/cu_m_ogre.qc:160
void cu_chainsaw (float cu_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_chainsaw);
	float cu_ldmg;
	int t0;
	glm::vec3 cu_delta, v0;
	// if (!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// if (!cu_CanDamage (self.enemy, self.origin))
	t0 = QI (qc::cu_CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), E (G->self)->origin));
	if (!t0)
	{
		// return;
		return;
	}
	// cu_ai_charge(10);
	qc::cu_ai_charge (10.0f);
	// if (self.deadflag) return;
	if (E (G->self)->deadflag != 0.0f)
	{
		return;
	}
	// cu_delta = self.enemy.origin - self.origin;
	cu_delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if (vlen(cu_delta) > 100)
	t0 = QI (qbi::vlen (cu_delta) > 100.0f);
	if (t0)
	{
		// return;
		return;
	}
	// cu_ldmg = (random() + random() + random()) * 4;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	cu_ldmg = QF (t0) * 4.0f;
	// cu_T_Damage (self.enemy, self, self, cu_ldmg, cu_DMGTYPE_MELEE);
	qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, cu_ldmg, qk::cu_DMGTYPE_MELEE);
	// if (cu_side)
	if (cu_side != 0.0f)
	{
		// makevectors (self.angles);
		bi::makevectors (E (G->self)->angles);
		// if (cu_side == 1)
		if (cu_side == 1.0f)
		{
			// cu_SpawnMeatSpray (self.origin + v_forward*16, cu_crandom() * 100 * v_right);
			v0 = E (G->self)->origin + (G->v_forward * 16.0f);
			t0 = QI (qc::cu_crandom () * 100.0f);
			qc::cu_SpawnMeatSpray (v0, QF (t0) * G->v_right);
			// }
			return;
		}
		// cu_SpawnMeatSpray (self.origin + v_forward*16, cu_side * v_right);
		v0 = E (G->self)->origin + (G->v_forward * 16.0f);
		qc::cu_SpawnMeatSpray (v0, cu_side * G->v_right);
	}
	// }
}

// copper/cu_m_ogre.qc:195
static void cu_ogre_stand5_act (Ent)
{
	QCPP_VM ();
	// void() cu_ogre_stand5 =[ $stand5, cu_ogre_stand6 ] {
	bool t0;
	// if (random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogidle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::ogre_ogidle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// cu_ai_stand();
	qc::cu_ai_stand ();
	// }
}

// copper/cu_m_ogre.qc:207
static void cu_ogre_walk3_act (Ent)
{
	QCPP_VM ();
	// void() cu_ogre_walk3 =[ $walk3,  cu_ogre_walk4 ] {
	bool t0;
	// cu_ai_walk(2);
	qc::cu_ai_walk (2.0f);
	// if (random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogidle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::ogre_ogidle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// }
}

// copper/cu_m_ogre.qc:214
static void cu_ogre_walk6_act (Ent)
{
	QCPP_VM ();
	// void() cu_ogre_walk6 =[ $walk6,  cu_ogre_walk7 ] {
	bool t0;
	// cu_ai_walk(5);
	qc::cu_ai_walk (5.0f);
	// if (random() < 0.1)
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogdrag.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::ogre_ogdrag_wav, 1.0f, qk::ATTN_IDLE);
	}
	// }
}

// copper/cu_m_ogre.qc:230
static void cu_ogre_run1_act (Ent)
{
	QCPP_VM ();
	// void() cu_ogre_run1 =[ $run1,  cu_ogre_run2 ] {cu_ai_run(9);
	qc::cu_ai_run (9.0f);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random () < 0.200000003f && G->time > E (G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogidle2.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::ogre_ogidle2_wav, 1.0f, qk::ATTN_IDLE);
	}
	// }
}

// copper/cu_m_ogre.qc:272
static void cu_ogre_smash11_act (Ent)
{
	QCPP_VM ();
	// void() cu_ogre_smash11 =[ $smash11,  cu_ogre_smash12 ] {cu_ai_charge(2); cu_chainsaw(0);
	float t0, t1;
	qc::cu_ai_charge (2.0f);
	qc::cu_chainsaw (0.0f);
	// self.nextthink = self.nextthink + random()*0.2;} // slight variation
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// copper/cu_m_ogre.qc:284
static void cu_ogre_nail7_act (Ent self)
{
	// void() cu_ogre_nail7 =[ $shoot6,  cu_ogre_run1 ] {
	float t0;
	// cu_ai_face();
	qc::cu_ai_face (self);
	// cu_ai_attack_finished (1 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::cu_ai_attack_finished (self, 1.0f + t0);
	// }
}

// copper/cu_m_ogre.qc:299
float cu_OgreCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_OgreCheckAttack);
	float t0;
	// if (cu_enemy_range == cu_RANGE_MELEE && cu_z_overlap(self.enemy))
	t0 = G->cu_enemy_range == qk::RANGE_MELEE;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::cu_z_overlap (self, self->enemy);
	}
	if (t0 && F (OFS_RETURN))
	{
		// if (cu_CanDamage (self.enemy, self.origin))
		t0 = qc::cu_CanDamage (self, self->enemy, self->origin) != 0.0f;
		if (QI (t0))
		{
			// self.cu_attack_state = cu_AS_MELEE;
			self.set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return cu_TRUE;
			return 1.0f;
		}
		// if (time < self.cu_attack_finished)
	}
	if (G->time < self->cu_attack_finished)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (!cu_enemy_vis)
	if (!QI (G->cu_enemy_vis))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_has_invis(self.enemy))
	t0 = qc::cu_has_invis (self->enemy) != 0.0f;
	if (QI (t0))
	{
		// if (random() < 0.2)
		t0 = qbi::random () < 0.200000003f;
		if (QI (t0))
		{
			// self.cu_attack_state = cu_AS_MELEE;
			self.set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return cu_TRUE;
			return 1.0f;
		}
		// if (!cu_CheckClearAttack()) return cu_FALSE;
	}
	t0 = qc::cu_CheckClearAttack (self);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if (time < self.cu_attack_finished)
	if (G->time < self->cu_attack_finished)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_enemy_range == cu_RANGE_TOOFAR || cu_enemy_range == cu_RANGE_FAR)
	if ((G->cu_enemy_range == qk::cu_RANGE_TOOFAR) || (G->cu_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// return cu_FALSE; // too far for grenades
		return 0.0f;
	}
	// self.cu_attack_state = cu_AS_MISSILE;
	self.set (&qfields::cu_attack_state, qk::AS_MISSILE);
	// return cu_TRUE;
	return 1.0f;
}

// copper/cu_m_ogre.qc:392
void cu_ogre_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_pain);
	float cu_r;
	// if (self.cu_pain_finished > time)
	if (self->cu_pain_finished > G->time)
	{
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "ogre/ogpain1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::ogre_ogpain1_wav, 1.0f, qk::ATTN_NORM);
	// cu_r = random();
	cu_r = qbi::random ();
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// cu_r *= random(); // nightmare: make the long stuns rare
		cu_r = cu_r * qbi::random ();
	}
	// if (cu_r < 0.25)
	if (cu_r < 0.25f)
	{
		// cu_ogre_painb1 (); // shortest
		game::playFrame (G->cu_ogre_painb1, self);
		// }
		return;
	}
	// else if (cu_r < 0.5)
	if (cu_r < 0.5f)
	{
		// cu_ogre_pain1 ();
		game::playFrame (G->cu_ogre_pain1, self);
		// }
		return;
	}
	// else if (cu_r < 0.75)
	if (cu_r < 0.75f)
	{
		// cu_ogre_painc1 ();
		game::playFrame (G->cu_ogre_painc1, self);
		// }
		return;
	}
	// else if (cu_r < 0.88)
	if (cu_r < 0.879999995f)
	{
		// cu_ogre_paine1 ();
		game::playFrame (G->cu_ogre_paine1, self);
		// }
		return;
	}
	// cu_ogre_paind1 (); // longest
	game::playFrame (G->cu_ogre_paind1, self);
	// }
}

// copper/cu_m_ogre.qc:449
void cu_ogre_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die);
	float t0;
	// if (self.health < -80)
	if (self->health < -80.0f)
	{
		// cu_Gib ("progs/h_ogre.mdl", self.health);
		qc::cu_Gib (self, qstr::progs_h_ogre_mdl, self->health);
		// cu_ogre_dropammo();
		qc::cu_ogre_dropammo (self);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "ogre/ogdth.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::ogre_ogdth_wav, 1.0f, qk::ATTN_NORM);
	// if (random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// cu_ogre_die1 ();
		game::playFrame (G->cu_ogre_die1);
		// }
		return;
	}
	// cu_ogre_bdie1 ();
	game::playFrame (G->cu_ogre_bdie1);
	// }
}

// copper/cu_m_ogre.qc:467
void cu_ogre_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_melee);
	bool t0;
	// if (random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		// cu_ogre_smash1 ();
		game::playFrame (G->cu_ogre_smash1);
		// }
		return;
	}
	// cu_ogre_swing1 ();
	game::playFrame (G->cu_ogre_swing1);
	// }
}

// copper/cu_m_ogre.qc:482
void cu_monster_ogre_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_ogre_spawn);
	// self.classname = "monster_ogre";
	game::self ().set (&qfields::classname, qstr::monster_ogre);
	// self.cu_type = "ogre";
	game::self ().set (&qfields::cu_type, qstr::ogre);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/ogre.mdl");
	bi::setmodel (G->self, qstr::progs_ogre_mdl);
	// setsize (self, cu_VEC_HULL2_MIN, '32 32 40');
	bi::setsize (G->self, qk::VEC_HULL2_MIN, glm::vec3 (32.0f, 32.0f, 40.0f));
	// self.health = 200;
	game::self ().set (&qfields::health, 200.0f);
	// self.cu_th_stand = cu_ogre_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_ogre_stand1);
	// self.cu_th_walk = cu_ogre_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_ogre_walk1);
	// self.cu_th_run = cu_ogre_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_ogre_run1);
	// self.cu_th_die = cu_ogre_die;
	game::self ().set (&qfields::cu_th_die, G->cu_ogre_die);
	// self.cu_th_melee = cu_ogre_melee;
	game::self ().set (&qfields::cu_th_melee, G->cu_ogre_melee);
	// self.cu_th_missile = cu_ogre_nail1;
	game::self ().set (&qfields::cu_th_missile, G->cu_ogre_nail1);
	// self.cu_th_pain = cu_ogre_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_ogre_pain);
	// self.cu_th_checkattack = cu_OgreCheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_OgreCheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was destroyed by an Ogre";
		game::self ().set (&qfields::deathtype, qstr::was_destroyed_by_an_ogre);
	}
	// cu_walkmonster_start();
	qc::cu_walkmonster_start ();
	// }
}

// copper/cu_m_ogre.qc:509
void cu_monster_ogre_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_ogre_spawner);
	// void() cu_monster_ogre_spawner = {cu_mon_spawner_use(cu_monster_ogre_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_ogre_spawn);
}

/*cu:QUAKED monster_ogre (1 0 0) (-32 -32 -24) (32 32 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Ogre, 200 health points.

Flags:
"ambush" only wake up on seeing the player, not another monster getting angry

"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
"movedir" set to a velocity to make the monster jump on awakening
*/
// copper/cu_m_ogre.qc:531
void cu_monster_ogre ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_ogre);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (game::self ());
	if (!QI (t0))
	{
		return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// precache_model ("progs/ogre.mdl");
	bi::precache_model (qstr::progs_ogre_mdl);
	// precache_model ("progs/h_ogre.mdl");
	bi::precache_model (qstr::progs_h_ogre_mdl);
	// precache_model ("progs/grenade.mdl");
	bi::precache_model (qstr::progs_grenade_mdl);
	// precache_sound ("ogre/ogdrag.wav");
	bi::precache_sound (qstr::ogre_ogdrag_wav);
	// precache_sound ("ogre/ogdth.wav");
	bi::precache_sound (qstr::ogre_ogdth_wav);
	// precache_sound ("ogre/ogidle.wav");
	bi::precache_sound (qstr::ogre_ogidle_wav);
	// precache_sound ("ogre/ogidle2.wav");
	bi::precache_sound (qstr::ogre_ogidle2_wav);
	// precache_sound ("ogre/ogpain1.wav");
	bi::precache_sound (qstr::ogre_ogpain1_wav);
	// precache_sound ("ogre/ogsawatk.wav");
	bi::precache_sound (qstr::ogre_ogsawatk_wav);
	// precache_sound ("ogre/ogwake.wav");
	bi::precache_sound (qstr::ogre_ogwake_wav);
	// self.health = 200;
	game::self ().set (&qfields::health, 200.0f);
	// setsize (self, cu_VEC_HULL2_MIN, '32 32 40');
	bi::setsize (G->self, qk::VEC_HULL2_MIN, glm::vec3 (32.0f, 32.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_ogre_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_ogre_spawner) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster (game::self (), 1.0f);
	// cu_monster_ogre_spawn();
	qc::cu_monster_ogre_spawn ();
	// }
}

// copper/cu_m_ogre.qc:561
void cu_monster_ogre_marksman ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_ogre_marksman);
	// cu_monster_ogre ();
	qc::cu_monster_ogre ();
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_ogre[] = {
	// copper/cu_m_ogre.qc:191
	{fnum::cu_ogre_stand1, 0, fnum::cu_ogre_stand2, [] (Ent) { qc::cu_ai_stand (); }}, // $stand1
	{fnum::cu_ogre_stand2, 1, fnum::cu_ogre_stand3, [] (Ent) { qc::cu_ai_stand (); }}, // $stand2
	{fnum::cu_ogre_stand3, 2, fnum::cu_ogre_stand4, [] (Ent) { qc::cu_ai_stand (); }}, // $stand3
	{fnum::cu_ogre_stand4, 3, fnum::cu_ogre_stand5, [] (Ent) { qc::cu_ai_stand (); }}, // $stand4
	{fnum::cu_ogre_stand5, 4, fnum::cu_ogre_stand6, cu_ogre_stand5_act}, // $stand5
	{fnum::cu_ogre_stand6, 5, fnum::cu_ogre_stand7, [] (Ent) { qc::cu_ai_stand (); }}, // $stand6
	{fnum::cu_ogre_stand7, 6, fnum::cu_ogre_stand8, [] (Ent) { qc::cu_ai_stand (); }}, // $stand7
	{fnum::cu_ogre_stand8, 7, fnum::cu_ogre_stand9, [] (Ent) { qc::cu_ai_stand (); }}, // $stand8
	{fnum::cu_ogre_stand9, 8, fnum::cu_ogre_stand1, [] (Ent) { qc::cu_ai_stand (); }}, // $stand9

	// copper/cu_m_ogre.qc:205
	{fnum::cu_ogre_walk1, 9, fnum::cu_ogre_walk2, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk1
	{fnum::cu_ogre_walk2, 10, fnum::cu_ogre_walk3, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk2
	{fnum::cu_ogre_walk3, 11, fnum::cu_ogre_walk4, cu_ogre_walk3_act}, // $walk3
	{fnum::cu_ogre_walk4, 12, fnum::cu_ogre_walk5, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk4
	{fnum::cu_ogre_walk5, 13, fnum::cu_ogre_walk6, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk5
	{fnum::cu_ogre_walk6, 14, fnum::cu_ogre_walk7, cu_ogre_walk6_act}, // $walk6
	{fnum::cu_ogre_walk7, 15, fnum::cu_ogre_walk8, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk7
	{fnum::cu_ogre_walk8, 16, fnum::cu_ogre_walk9, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk8
	{fnum::cu_ogre_walk9, 17, fnum::cu_ogre_walk10, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk9
	{fnum::cu_ogre_walk10, 18, fnum::cu_ogre_walk11, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $walk10
	{fnum::cu_ogre_walk11, 19, fnum::cu_ogre_walk12, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk11
	{fnum::cu_ogre_walk12, 20, fnum::cu_ogre_walk13, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk12
	{fnum::cu_ogre_walk13, 21, fnum::cu_ogre_walk14, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk13
	{fnum::cu_ogre_walk14, 22, fnum::cu_ogre_walk15, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk14
	{fnum::cu_ogre_walk15, 23, fnum::cu_ogre_walk16, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk15
	{fnum::cu_ogre_walk16, 24, fnum::cu_ogre_walk1, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk16

	// copper/cu_m_ogre.qc:230
	{fnum::cu_ogre_run1, 25, fnum::cu_ogre_run2, cu_ogre_run1_act}, // $run1
	{fnum::cu_ogre_run2, 26, fnum::cu_ogre_run3, [] (Ent) { qc::cu_ai_run (12.0f); }}, // $run2
	{fnum::cu_ogre_run3, 27, fnum::cu_ogre_run4, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $run3
	{fnum::cu_ogre_run4, 28, fnum::cu_ogre_run5, [] (Ent) { qc::cu_ai_run (22.0f); }}, // $run4
	{fnum::cu_ogre_run5, 29, fnum::cu_ogre_run6, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $run5
	{fnum::cu_ogre_run6, 30, fnum::cu_ogre_run7, [] (Ent) { qc::cu_ai_run (4.0f); }}, // $run6
	{fnum::cu_ogre_run7, 31, fnum::cu_ogre_run8, [] (Ent) { qc::cu_ai_run (13.0f); }}, // $run7
	{fnum::cu_ogre_run8, 32, fnum::cu_ogre_run1, [] (Ent) { qc::cu_ai_run (24.0f); }}, // $run8

	// copper/cu_m_ogre.qc:242
	{fnum::cu_ogre_swing1, 33, fnum::cu_ogre_swing2, [] (Ent) { QCPP_VM (); qc::cu_ai_charge (11.0f); qc::sound (G->self, qk::CHAN_WEAPON, qstr::ogre_ogsawatk_wav, 1.0f, qk::ATTN_NORM); }}, // $swing1
	{fnum::cu_ogre_swing2, 34, fnum::cu_ogre_swing3, [] (Ent) { qc::cu_ai_charge (1.0f); }}, // $swing2
	{fnum::cu_ogre_swing3, 35, fnum::cu_ogre_swing4, [] (Ent) { qc::cu_ai_charge (4.0f); }}, // $swing3
	{fnum::cu_ogre_swing4, 36, fnum::cu_ogre_swing5, [] (Ent) { qc::cu_ai_charge (13.0f); }}, // $swing4
	{fnum::cu_ogre_swing5, 37, fnum::cu_ogre_swing6, [] (Ent) { qc::cu_ai_charge (9.0f); qc::cu_chainsaw (0.0f); }}, // $swing5
	{fnum::cu_ogre_swing6, 38, fnum::cu_ogre_swing7, [] (Ent) { qc::cu_chainsaw (200.0f); }}, // $swing6
	{fnum::cu_ogre_swing7, 39, fnum::cu_ogre_swing8, [] (Ent) { qc::cu_chainsaw (0.0f); }}, // $swing7
	{fnum::cu_ogre_swing8, 40, fnum::cu_ogre_swing9, [] (Ent) { qc::cu_chainsaw (0.0f); }}, // $swing8
	{fnum::cu_ogre_swing9, 41, fnum::cu_ogre_swing10, [] (Ent) { qc::cu_chainsaw (0.0f); }}, // $swing9
	{fnum::cu_ogre_swing10, 42, fnum::cu_ogre_swing11, [] (Ent) { qc::cu_chainsaw (-200.0f); }}, // $swing10
	{fnum::cu_ogre_swing11, 43, fnum::cu_ogre_swing12, [] (Ent) { qc::cu_chainsaw (0.0f); }}, // $swing11
	{fnum::cu_ogre_swing12, 44, fnum::cu_ogre_swing13, [] (Ent) { qc::cu_ai_charge (3.0f); }}, // $swing12
	{fnum::cu_ogre_swing13, 45, fnum::cu_ogre_swing14, [] (Ent) { qc::cu_ai_charge (8.0f); }}, // $swing13
	{fnum::cu_ogre_swing14, 46, fnum::cu_ogre_run1, [] (Ent) { qc::cu_ai_charge (9.0f); }}, // $swing14

	// copper/cu_m_ogre.qc:260
	{fnum::cu_ogre_smash1, 47, fnum::cu_ogre_smash2, [] (Ent) { QCPP_VM (); qc::cu_ai_charge (6.0f); qc::sound (G->self, qk::CHAN_WEAPON, qstr::ogre_ogsawatk_wav, 1.0f, qk::ATTN_NORM); }}, // $smash1
	{fnum::cu_ogre_smash2, 48, fnum::cu_ogre_smash3, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $smash2
	{fnum::cu_ogre_smash3, 49, fnum::cu_ogre_smash4, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $smash3
	{fnum::cu_ogre_smash4, 50, fnum::cu_ogre_smash5, [] (Ent) { qc::cu_ai_charge (1.0f); }}, // $smash4
	{fnum::cu_ogre_smash5, 51, fnum::cu_ogre_smash6, [] (Ent) { qc::cu_ai_charge (4.0f); }}, // $smash5
	{fnum::cu_ogre_smash6, 52, fnum::cu_ogre_smash7, [] (Ent) { qc::cu_ai_charge (4.0f); qc::cu_chainsaw (0.0f); }}, // $smash6
	{fnum::cu_ogre_smash7, 53, fnum::cu_ogre_smash8, [] (Ent) { qc::cu_ai_charge (4.0f); qc::cu_chainsaw (0.0f); }}, // $smash7
	{fnum::cu_ogre_smash8, 54, fnum::cu_ogre_smash9, [] (Ent) { qc::cu_ai_charge (10.0f); qc::cu_chainsaw (0.0f); }}, // $smash8
	{fnum::cu_ogre_smash9, 55, fnum::cu_ogre_smash10, [] (Ent) { qc::cu_ai_charge (13.0f); qc::cu_chainsaw (0.0f); }}, // $smash9
	{fnum::cu_ogre_smash10, 56, fnum::cu_ogre_smash11, [] (Ent) { qc::cu_chainsaw (1.0f); }}, // $smash10
	{fnum::cu_ogre_smash11, 57, fnum::cu_ogre_smash12, cu_ogre_smash11_act}, // $smash11
	{fnum::cu_ogre_smash12, 58, fnum::cu_ogre_smash13, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $smash12
	{fnum::cu_ogre_smash13, 59, fnum::cu_ogre_smash14, [] (Ent) { qc::cu_ai_charge (4.0f); }}, // $smash13
	{fnum::cu_ogre_smash14, 60, fnum::cu_ogre_run1, [] (Ent) { qc::cu_ai_charge (12.0f); }}, // $smash14

	// copper/cu_m_ogre.qc:278
	{fnum::cu_ogre_nail1, 61, fnum::cu_ogre_nail2, [] (Ent self) { qc::cu_ai_face (self); }}, // $shoot1
	{fnum::cu_ogre_nail2, 62, fnum::cu_ogre_nail3, [] (Ent self) { qc::cu_ai_face (self); }}, // $shoot2
	{fnum::cu_ogre_nail3, 62, fnum::cu_ogre_nail4, [] (Ent self) { qc::cu_ai_face (self); }}, // $shoot2
	{fnum::cu_ogre_nail4, 63, fnum::cu_ogre_nail5, [] (Ent self) { qc::cu_ai_face (self); qc::cu_OgreFireGrenade (self); }}, // $shoot3
	{fnum::cu_ogre_nail5, 64, fnum::cu_ogre_nail6, [] (Ent self) { QCPP_VM (); qc::cu_ai_face (self); qc::cu_ai_check_refire (self, G->cu_ogre_nail6l); }}, // $shoot4
	{fnum::cu_ogre_nail6, 65, fnum::cu_ogre_nail7, [] (Ent self) { qc::cu_ai_face (self); }}, // $shoot5
	{fnum::cu_ogre_nail7, 66, fnum::cu_ogre_run1, cu_ogre_nail7_act}, // $shoot6

	// copper/cu_m_ogre.qc:288
	{fnum::cu_ogre_nail6l, 66, fnum::cu_ogre_nail2, [] (Ent self) { qc::cu_ai_face (self); }}, // $shoot6

	// copper/cu_m_ogre.qc:340
	{fnum::cu_ogre_pain1, 67, fnum::cu_ogre_pain2, [] (Ent self) { qc::cu_PainFinished (self, 1.0f); }}, // $pain1
	{fnum::cu_ogre_pain2, 68, fnum::cu_ogre_pain3}, // $pain2
	{fnum::cu_ogre_pain3, 69, fnum::cu_ogre_pain4}, // $pain3
	{fnum::cu_ogre_pain4, 70, fnum::cu_ogre_pain5}, // $pain4
	{fnum::cu_ogre_pain5, 71, fnum::cu_ogre_run1}, // $pain5

	// copper/cu_m_ogre.qc:346
	{fnum::cu_ogre_painb1, 72, fnum::cu_ogre_painb2, [] (Ent self) { qc::cu_PainFinished (self, 1.0f); }}, // $painb1
	{fnum::cu_ogre_painb2, 73, fnum::cu_ogre_painb3}, // $painb2
	{fnum::cu_ogre_painb3, 74, fnum::cu_ogre_run1}, // $painb3

	// copper/cu_m_ogre.qc:350
	{fnum::cu_ogre_painc1, 75, fnum::cu_ogre_painc2, [] (Ent self) { qc::cu_PainFinished (self, 1.0f); }}, // $painc1
	{fnum::cu_ogre_painc2, 76, fnum::cu_ogre_painc3}, // $painc2
	{fnum::cu_ogre_painc3, 77, fnum::cu_ogre_painc4}, // $painc3
	{fnum::cu_ogre_painc4, 78, fnum::cu_ogre_painc5}, // $painc4
	{fnum::cu_ogre_painc5, 79, fnum::cu_ogre_painc6}, // $painc5
	{fnum::cu_ogre_painc6, 80, fnum::cu_ogre_run1}, // $painc6

	// copper/cu_m_ogre.qc:357
	{fnum::cu_ogre_paind1, 81, fnum::cu_ogre_paind2, [] (Ent self) { qc::cu_PainFinished (self, 2.0f); }}, // $paind1
	{fnum::cu_ogre_paind2, 82, fnum::cu_ogre_paind3, [] (Ent self) { qc::cu_ai_pain (self, 10.0f); }}, // $paind2
	{fnum::cu_ogre_paind3, 83, fnum::cu_ogre_paind4, [] (Ent self) { qc::cu_ai_pain (self, 9.0f); }}, // $paind3
	{fnum::cu_ogre_paind4, 84, fnum::cu_ogre_paind5, [] (Ent self) { qc::cu_ai_pain (self, 4.0f); }}, // $paind4
	{fnum::cu_ogre_paind5, 85, fnum::cu_ogre_paind6}, // $paind5
	{fnum::cu_ogre_paind6, 86, fnum::cu_ogre_paind7}, // $paind6
	{fnum::cu_ogre_paind7, 87, fnum::cu_ogre_paind8}, // $paind7
	{fnum::cu_ogre_paind8, 88, fnum::cu_ogre_paind9}, // $paind8
	{fnum::cu_ogre_paind9, 89, fnum::cu_ogre_paind10}, // $paind9
	{fnum::cu_ogre_paind10, 90, fnum::cu_ogre_paind11}, // $paind10
	{fnum::cu_ogre_paind11, 91, fnum::cu_ogre_paind12}, // $paind11
	{fnum::cu_ogre_paind12, 92, fnum::cu_ogre_paind13}, // $paind12
	{fnum::cu_ogre_paind13, 93, fnum::cu_ogre_paind14}, // $paind13
	{fnum::cu_ogre_paind14, 94, fnum::cu_ogre_paind15}, // $paind14
	{fnum::cu_ogre_paind15, 95, fnum::cu_ogre_paind16}, // $paind15
	{fnum::cu_ogre_paind16, 96, fnum::cu_ogre_run1}, // $paind16

	// copper/cu_m_ogre.qc:374
	{fnum::cu_ogre_paine1, 97, fnum::cu_ogre_paine2, [] (Ent self) { qc::cu_PainFinished (self, 2.0f); }}, // $paine1
	{fnum::cu_ogre_paine2, 98, fnum::cu_ogre_paine3, [] (Ent self) { qc::cu_ai_pain (self, 10.0f); }}, // $paine2
	{fnum::cu_ogre_paine3, 99, fnum::cu_ogre_paine4, [] (Ent self) { qc::cu_ai_pain (self, 9.0f); }}, // $paine3
	{fnum::cu_ogre_paine4, 100, fnum::cu_ogre_paine5, [] (Ent self) { qc::cu_ai_pain (self, 4.0f); }}, // $paine4
	{fnum::cu_ogre_paine5, 101, fnum::cu_ogre_paine6}, // $paine5
	{fnum::cu_ogre_paine6, 102, fnum::cu_ogre_paine7}, // $paine6
	{fnum::cu_ogre_paine7, 103, fnum::cu_ogre_paine8}, // $paine7
	{fnum::cu_ogre_paine8, 104, fnum::cu_ogre_paine9}, // $paine8
	{fnum::cu_ogre_paine9, 105, fnum::cu_ogre_paine10}, // $paine9
	{fnum::cu_ogre_paine10, 106, fnum::cu_ogre_paine11}, // $paine10
	{fnum::cu_ogre_paine11, 107, fnum::cu_ogre_paine12}, // $paine11
	{fnum::cu_ogre_paine12, 108, fnum::cu_ogre_paine13}, // $paine12
	{fnum::cu_ogre_paine13, 109, fnum::cu_ogre_paine14}, // $paine13
	{fnum::cu_ogre_paine14, 110, fnum::cu_ogre_paine15}, // $paine14
	{fnum::cu_ogre_paine15, 111, fnum::cu_ogre_run1}, // $paine15

	// copper/cu_m_ogre.qc:416
	{fnum::cu_ogre_die1, 112, fnum::cu_ogre_die2}, // $death1
	{fnum::cu_ogre_die2, 113, fnum::cu_ogre_die3}, // $death2
	{fnum::cu_ogre_die3, 114, fnum::cu_ogre_die4, [] (Ent self) { self.set (&qfields::solid, 0.0f); qc::cu_ogre_dropammo (self); }}, // $death3
	{fnum::cu_ogre_die4, 115, fnum::cu_ogre_die5}, // $death4
	{fnum::cu_ogre_die5, 116, fnum::cu_ogre_die6}, // $death5
	{fnum::cu_ogre_die6, 117, fnum::cu_ogre_die7}, // $death6
	{fnum::cu_ogre_die7, 118, fnum::cu_ogre_die8}, // $death7
	{fnum::cu_ogre_die8, 119, fnum::cu_ogre_die9}, // $death8
	{fnum::cu_ogre_die9, 120, fnum::cu_ogre_die10}, // $death9
	{fnum::cu_ogre_die10, 121, fnum::cu_ogre_die11}, // $death10
	{fnum::cu_ogre_die11, 122, fnum::cu_ogre_die12}, // $death11
	{fnum::cu_ogre_die12, 123, fnum::cu_ogre_die13}, // $death12
	{fnum::cu_ogre_die13, 124, fnum::cu_ogre_die14}, // $death13
	{fnum::cu_ogre_die14, 125, fnum::cu_SUB_Null}, // $death14

	// copper/cu_m_ogre.qc:434
	{fnum::cu_ogre_bdie1, 126, fnum::cu_ogre_bdie2}, // $bdeath1
	{fnum::cu_ogre_bdie2, 127, fnum::cu_ogre_bdie3, [] (Ent self) { qc::cu_ai_forward (self, 5.0f); }}, // $bdeath2
	{fnum::cu_ogre_bdie3, 128, fnum::cu_ogre_bdie4, [] (Ent self) { self.set (&qfields::solid, 0.0f); qc::cu_ogre_dropammo (self); }}, // $bdeath3
	{fnum::cu_ogre_bdie4, 129, fnum::cu_ogre_bdie5, [] (Ent self) { qc::cu_ai_forward (self, 1.0f); }}, // $bdeath4
	{fnum::cu_ogre_bdie5, 130, fnum::cu_ogre_bdie6, [] (Ent self) { qc::cu_ai_forward (self, 3.0f); }}, // $bdeath5
	{fnum::cu_ogre_bdie6, 131, fnum::cu_ogre_bdie7, [] (Ent self) { qc::cu_ai_forward (self, 7.0f); }}, // $bdeath6
	{fnum::cu_ogre_bdie7, 132, fnum::cu_ogre_bdie8, [] (Ent self) { qc::cu_ai_forward (self, 25.0f); }}, // $bdeath7
	{fnum::cu_ogre_bdie8, 133, fnum::cu_ogre_bdie9}, // $bdeath8
	{fnum::cu_ogre_bdie9, 134, fnum::cu_ogre_bdie10}, // $bdeath9
	{fnum::cu_ogre_bdie10, 135, fnum::cu_SUB_Null}, // $bdeath10
};
// clang-format on
extern const game::FrameTable cu_m_ogre_frames {frames_cu_m_ogre, (int)Q_COUNTOF (frames_cu_m_ogre)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_OgreGrenadeExplode ()
{
	float* const qg = qcvm->globals;
	qc::cu_OgreGrenadeExplode ();
	QCPP_DONEG ();
}
void cu_OgreGrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::cu_OgreGrenadeTouch ();
	QCPP_DONEG ();
}
void cu_OgreAimGrenade ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_OgreAimGrenade (QV (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void cu_OgreFireGrenade ()
{
	float* const qg = qcvm->globals;
	qc::cu_OgreFireGrenade (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_dropammo ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_dropammo (game::self ());
	QCPP_DONEG ();
}
void cu_chainsaw ()
{
	float* const qg = qcvm->globals;
	qc::cu_chainsaw (F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_OgreCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_OgreCheckAttack (game::self ());
}
void cu_ogre_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_ogre_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_melee ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_melee ();
	QCPP_DONEG ();
}
void cu_monster_ogre_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_ogre_spawn ();
	QCPP_DONEG ();
}
void cu_monster_ogre_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_ogre_spawner ();
	QCPP_DONEG ();
}
void cu_monster_ogre ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_ogre ();
	QCPP_DONEG ();
}
void cu_monster_ogre_marksman ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_ogre_marksman ();
	QCPP_DONEG ();
}
} // namespace qct
