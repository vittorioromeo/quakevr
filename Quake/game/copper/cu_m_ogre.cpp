// cu_m_ogre.cpp -- the game code of QuakeC's copper/cu_m_ogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
	F (OFS_PARM4) = G->TRUE_;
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
	if (E (G->other)->takedamage == G->VR_ATT_DAGGER_)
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
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::weapons_bounce_wav, 1.0f, G->TRUE_);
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
	if (cu_theta == G->cu_BAD_THETA)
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
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, cu_CHAN_WEAPON, "weapons/grenade.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_grenade_wav, 1.0f, G->TRUE_);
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
	qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, cu_ldmg, G->FL_CLIENT_);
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

// copper/cu_m_ogre.qc:191
void cu_ogre_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand1);
	// void() cu_ogre_stand1 =[ $stand1, cu_ogre_stand2 ] {cu_ai_stand();}
	game::self ().state (0.0f, G->cu_ogre_stand2);
	qc::cu_ai_stand ();
}

// copper/cu_m_ogre.qc:192
void cu_ogre_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand2);
	// void() cu_ogre_stand2 =[ $stand2, cu_ogre_stand3 ] {cu_ai_stand();}
	game::self ().state (1.0f, G->cu_ogre_stand3);
	qc::cu_ai_stand ();
}

// copper/cu_m_ogre.qc:193
void cu_ogre_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand3);
	// void() cu_ogre_stand3 =[ $stand3, cu_ogre_stand4 ] {cu_ai_stand();}
	game::self ().state (2.0f, G->cu_ogre_stand4);
	qc::cu_ai_stand ();
}

// copper/cu_m_ogre.qc:194
void cu_ogre_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand4);
	// void() cu_ogre_stand4 =[ $stand4, cu_ogre_stand5 ] {cu_ai_stand();}
	game::self ().state (3.0f, G->cu_ogre_stand5);
	qc::cu_ai_stand ();
}

// copper/cu_m_ogre.qc:195
void cu_ogre_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand5);
	bool t0;
	// void() cu_ogre_stand5 =[ $stand5, cu_ogre_stand6 ] {
	game::self ().state (4.0f, G->cu_ogre_stand6);
	// if (random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogidle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::ogre_ogidle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_stand();
	qc::cu_ai_stand ();
	// }
}

// copper/cu_m_ogre.qc:200
void cu_ogre_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand6);
	// void() cu_ogre_stand6 =[ $stand6, cu_ogre_stand7 ] {cu_ai_stand();}
	game::self ().state (5.0f, G->cu_ogre_stand7);
	qc::cu_ai_stand ();
}

// copper/cu_m_ogre.qc:201
void cu_ogre_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand7);
	// void() cu_ogre_stand7 =[ $stand7, cu_ogre_stand8 ] {cu_ai_stand();}
	game::self ().state (6.0f, G->cu_ogre_stand8);
	qc::cu_ai_stand ();
}

// copper/cu_m_ogre.qc:202
void cu_ogre_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand8);
	// void() cu_ogre_stand8 =[ $stand8, cu_ogre_stand9 ] {cu_ai_stand();}
	game::self ().state (7.0f, G->cu_ogre_stand9);
	qc::cu_ai_stand ();
}

// copper/cu_m_ogre.qc:203
void cu_ogre_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand9);
	// void() cu_ogre_stand9 =[ $stand9, cu_ogre_stand1 ] {cu_ai_stand();}
	game::self ().state (8.0f, G->cu_ogre_stand1);
	qc::cu_ai_stand ();
}

// copper/cu_m_ogre.qc:205
void cu_ogre_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk1);
	// void() cu_ogre_walk1 =[ $walk1,  cu_ogre_walk2 ] {cu_ai_walk(3);}
	game::self ().state (9.0f, G->cu_ogre_walk2);
	qc::cu_ai_walk (3.0f);
}

// copper/cu_m_ogre.qc:206
void cu_ogre_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk2);
	// void() cu_ogre_walk2 =[ $walk2,  cu_ogre_walk3 ] {cu_ai_walk(2);}
	game::self ().state (10.0f, G->cu_ogre_walk3);
	qc::cu_ai_walk (2.0f);
}

// copper/cu_m_ogre.qc:207
void cu_ogre_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk3);
	bool t0;
	// void() cu_ogre_walk3 =[ $walk3,  cu_ogre_walk4 ] {
	game::self ().state (11.0f, G->cu_ogre_walk4);
	// cu_ai_walk(2);
	qc::cu_ai_walk (2.0f);
	// if (random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogidle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::ogre_ogidle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_ogre.qc:212
void cu_ogre_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk4);
	// void() cu_ogre_walk4 =[ $walk4,  cu_ogre_walk5 ] {cu_ai_walk(2);}
	game::self ().state (12.0f, G->cu_ogre_walk5);
	qc::cu_ai_walk (2.0f);
}

// copper/cu_m_ogre.qc:213
void cu_ogre_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk5);
	// void() cu_ogre_walk5 =[ $walk5,  cu_ogre_walk6 ] {cu_ai_walk(2);}
	game::self ().state (13.0f, G->cu_ogre_walk6);
	qc::cu_ai_walk (2.0f);
}

// copper/cu_m_ogre.qc:214
void cu_ogre_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk6);
	bool t0;
	// void() cu_ogre_walk6 =[ $walk6,  cu_ogre_walk7 ] {
	game::self ().state (14.0f, G->cu_ogre_walk7);
	// cu_ai_walk(5);
	qc::cu_ai_walk (5.0f);
	// if (random() < 0.1)
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogdrag.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::ogre_ogdrag_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_ogre.qc:219
void cu_ogre_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk7);
	// void() cu_ogre_walk7 =[ $walk7,  cu_ogre_walk8 ] {cu_ai_walk(3);}
	game::self ().state (15.0f, G->cu_ogre_walk8);
	qc::cu_ai_walk (3.0f);
}

// copper/cu_m_ogre.qc:220
void cu_ogre_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk8);
	// void() cu_ogre_walk8 =[ $walk8,  cu_ogre_walk9 ] {cu_ai_walk(2);}
	game::self ().state (16.0f, G->cu_ogre_walk9);
	qc::cu_ai_walk (2.0f);
}

// copper/cu_m_ogre.qc:221
void cu_ogre_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk9);
	// void() cu_ogre_walk9 =[ $walk9,  cu_ogre_walk10 ] {cu_ai_walk(3);}
	game::self ().state (17.0f, G->cu_ogre_walk10);
	qc::cu_ai_walk (3.0f);
}

// copper/cu_m_ogre.qc:222
void cu_ogre_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk10);
	// void() cu_ogre_walk10 =[ $walk10, cu_ogre_walk11 ] {cu_ai_walk(1);}
	game::self ().state (18.0f, G->cu_ogre_walk11);
	qc::cu_ai_walk (1.0f);
}

// copper/cu_m_ogre.qc:223
void cu_ogre_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk11);
	// void() cu_ogre_walk11 =[ $walk11, cu_ogre_walk12 ] {cu_ai_walk(2);}
	game::self ().state (19.0f, G->cu_ogre_walk12);
	qc::cu_ai_walk (2.0f);
}

// copper/cu_m_ogre.qc:224
void cu_ogre_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk12);
	// void() cu_ogre_walk12 =[ $walk12, cu_ogre_walk13 ] {cu_ai_walk(3);}
	game::self ().state (20.0f, G->cu_ogre_walk13);
	qc::cu_ai_walk (3.0f);
}

// copper/cu_m_ogre.qc:225
void cu_ogre_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk13);
	// void() cu_ogre_walk13 =[ $walk13, cu_ogre_walk14 ] {cu_ai_walk(3);}
	game::self ().state (21.0f, G->cu_ogre_walk14);
	qc::cu_ai_walk (3.0f);
}

// copper/cu_m_ogre.qc:226
void cu_ogre_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk14);
	// void() cu_ogre_walk14 =[ $walk14, cu_ogre_walk15 ] {cu_ai_walk(3);}
	game::self ().state (22.0f, G->cu_ogre_walk15);
	qc::cu_ai_walk (3.0f);
}

// copper/cu_m_ogre.qc:227
void cu_ogre_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk15);
	// void() cu_ogre_walk15 =[ $walk15, cu_ogre_walk16 ] {cu_ai_walk(3);}
	game::self ().state (23.0f, G->cu_ogre_walk16);
	qc::cu_ai_walk (3.0f);
}

// copper/cu_m_ogre.qc:228
void cu_ogre_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk16);
	// void() cu_ogre_walk16 =[ $walk16, cu_ogre_walk1 ] {cu_ai_walk(4);}
	game::self ().state (24.0f, G->cu_ogre_walk1);
	qc::cu_ai_walk (4.0f);
}

// copper/cu_m_ogre.qc:230
void cu_ogre_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run1);
	// void() cu_ogre_run1 =[ $run1,  cu_ogre_run2 ] {cu_ai_run(9);
	game::self ().state (25.0f, G->cu_ogre_run2);
	qc::cu_ai_run (9.0f);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random () < 0.200000003f && G->time > E (G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogidle2.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::ogre_ogidle2_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_ogre.qc:234
void cu_ogre_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run2);
	// void() cu_ogre_run2 =[ $run2,  cu_ogre_run3 ] {cu_ai_run(12);}
	game::self ().state (26.0f, G->cu_ogre_run3);
	qc::cu_ai_run (12.0f);
}

// copper/cu_m_ogre.qc:235
void cu_ogre_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run3);
	// void() cu_ogre_run3 =[ $run3,  cu_ogre_run4 ] {cu_ai_run(8);}
	game::self ().state (27.0f, G->cu_ogre_run4);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_ogre.qc:236
void cu_ogre_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run4);
	// void() cu_ogre_run4 =[ $run4,  cu_ogre_run5 ] {cu_ai_run(22);}
	game::self ().state (28.0f, G->cu_ogre_run5);
	qc::cu_ai_run (22.0f);
}

// copper/cu_m_ogre.qc:237
void cu_ogre_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run5);
	// void() cu_ogre_run5 =[ $run5,  cu_ogre_run6 ] {cu_ai_run(16);}
	game::self ().state (29.0f, G->cu_ogre_run6);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_ogre.qc:238
void cu_ogre_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run6);
	// void() cu_ogre_run6 =[ $run6,  cu_ogre_run7 ] {cu_ai_run(4);}
	game::self ().state (30.0f, G->cu_ogre_run7);
	qc::cu_ai_run (4.0f);
}

// copper/cu_m_ogre.qc:239
void cu_ogre_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run7);
	// void() cu_ogre_run7 =[ $run7,  cu_ogre_run8 ] {cu_ai_run(13);}
	game::self ().state (31.0f, G->cu_ogre_run8);
	qc::cu_ai_run (13.0f);
}

// copper/cu_m_ogre.qc:240
void cu_ogre_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run8);
	// void() cu_ogre_run8 =[ $run8,  cu_ogre_run1 ] {cu_ai_run(24);}
	game::self ().state (32.0f, G->cu_ogre_run1);
	qc::cu_ai_run (24.0f);
}

// copper/cu_m_ogre.qc:242
void cu_ogre_swing1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing1);
	// void() cu_ogre_swing1 =[ $swing1,  cu_ogre_swing2 ] {cu_ai_charge(11);
	game::self ().state (33.0f, G->cu_ogre_swing2);
	qc::cu_ai_charge (11.0f);
	// sound (self, cu_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::ogre_ogsawatk_wav, 1.0f, G->TRUE_);
	// }
}

// copper/cu_m_ogre.qc:245
void cu_ogre_swing2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing2);
	// void() cu_ogre_swing2 =[ $swing2,  cu_ogre_swing3 ] {cu_ai_charge(1);  }
	game::self ().state (34.0f, G->cu_ogre_swing3);
	qc::cu_ai_charge (1.0f);
}

// copper/cu_m_ogre.qc:246
void cu_ogre_swing3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing3);
	// void() cu_ogre_swing3 =[ $swing3,  cu_ogre_swing4 ] {cu_ai_charge(4);}
	game::self ().state (35.0f, G->cu_ogre_swing4);
	qc::cu_ai_charge (4.0f);
}

// copper/cu_m_ogre.qc:247
void cu_ogre_swing4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing4);
	// void() cu_ogre_swing4 =[ $swing4,  cu_ogre_swing5 ] {cu_ai_charge(13);}
	game::self ().state (36.0f, G->cu_ogre_swing5);
	qc::cu_ai_charge (13.0f);
}

// copper/cu_m_ogre.qc:248
void cu_ogre_swing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing5);
	// void() cu_ogre_swing5 =[ $swing5,  cu_ogre_swing6 ] {cu_ai_charge(9); cu_chainsaw(0);}
	game::self ().state (37.0f, G->cu_ogre_swing6);
	qc::cu_ai_charge (9.0f);
	qc::cu_chainsaw (0.0f);
}

// copper/cu_m_ogre.qc:249
void cu_ogre_swing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing6);
	// void() cu_ogre_swing6 =[ $swing6,  cu_ogre_swing7 ] {cu_chainsaw(200);}
	game::self ().state (38.0f, G->cu_ogre_swing7);
	qc::cu_chainsaw (200.0f);
}

// copper/cu_m_ogre.qc:250
void cu_ogre_swing7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing7);
	// void() cu_ogre_swing7 =[ $swing7,  cu_ogre_swing8 ] {cu_chainsaw(0);}
	game::self ().state (39.0f, G->cu_ogre_swing8);
	qc::cu_chainsaw (0.0f);
}

// copper/cu_m_ogre.qc:251
void cu_ogre_swing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing8);
	// void() cu_ogre_swing8 =[ $swing8,  cu_ogre_swing9 ] {cu_chainsaw(0);}
	game::self ().state (40.0f, G->cu_ogre_swing9);
	qc::cu_chainsaw (0.0f);
}

// copper/cu_m_ogre.qc:252
void cu_ogre_swing9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing9);
	// void() cu_ogre_swing9 =[ $swing9,  cu_ogre_swing10 ] {cu_chainsaw(0);}
	game::self ().state (41.0f, G->cu_ogre_swing10);
	qc::cu_chainsaw (0.0f);
}

// copper/cu_m_ogre.qc:253
void cu_ogre_swing10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing10);
	// void() cu_ogre_swing10 =[ $swing10,  cu_ogre_swing11 ] {cu_chainsaw(-200);}
	game::self ().state (42.0f, G->cu_ogre_swing11);
	qc::cu_chainsaw (-200.0f);
}

// copper/cu_m_ogre.qc:254
void cu_ogre_swing11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing11);
	// void() cu_ogre_swing11 =[ $swing11,  cu_ogre_swing12 ] {cu_chainsaw(0);}
	game::self ().state (43.0f, G->cu_ogre_swing12);
	qc::cu_chainsaw (0.0f);
}

// copper/cu_m_ogre.qc:256
void cu_ogre_swing12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing12);
	// void() cu_ogre_swing12 =[ $swing12,  cu_ogre_swing13 ] {cu_ai_charge(3);  }
	game::self ().state (44.0f, G->cu_ogre_swing13);
	qc::cu_ai_charge (3.0f);
}

// copper/cu_m_ogre.qc:257
void cu_ogre_swing13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing13);
	// void() cu_ogre_swing13 =[ $swing13,  cu_ogre_swing14 ] {cu_ai_charge(8);}
	game::self ().state (45.0f, G->cu_ogre_swing14);
	qc::cu_ai_charge (8.0f);
}

// copper/cu_m_ogre.qc:258
void cu_ogre_swing14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing14);
	// void() cu_ogre_swing14 =[ $swing14,  cu_ogre_run1 ] {cu_ai_charge(9);}
	game::self ().state (46.0f, G->cu_ogre_run1);
	qc::cu_ai_charge (9.0f);
}

// copper/cu_m_ogre.qc:260
void cu_ogre_smash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash1);
	// void() cu_ogre_smash1 =[ $smash1,  cu_ogre_smash2 ] {cu_ai_charge(6);
	game::self ().state (47.0f, G->cu_ogre_smash2);
	qc::cu_ai_charge (6.0f);
	// sound (self, cu_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::ogre_ogsawatk_wav, 1.0f, G->TRUE_);
	// }
}

// copper/cu_m_ogre.qc:263
void cu_ogre_smash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash2);
	// void() cu_ogre_smash2 =[ $smash2,  cu_ogre_smash3 ] {cu_ai_charge(0);}
	game::self ().state (48.0f, G->cu_ogre_smash3);
	qc::cu_ai_charge (0.0f);
}

// copper/cu_m_ogre.qc:264
void cu_ogre_smash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash3);
	// void() cu_ogre_smash3 =[ $smash3,  cu_ogre_smash4 ] {cu_ai_charge(0);  }
	game::self ().state (49.0f, G->cu_ogre_smash4);
	qc::cu_ai_charge (0.0f);
}

// copper/cu_m_ogre.qc:265
void cu_ogre_smash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash4);
	// void() cu_ogre_smash4 =[ $smash4,  cu_ogre_smash5 ] {cu_ai_charge(1);}
	game::self ().state (50.0f, G->cu_ogre_smash5);
	qc::cu_ai_charge (1.0f);
}

// copper/cu_m_ogre.qc:266
void cu_ogre_smash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash5);
	// void() cu_ogre_smash5 =[ $smash5,  cu_ogre_smash6 ] {cu_ai_charge(4);}
	game::self ().state (51.0f, G->cu_ogre_smash6);
	qc::cu_ai_charge (4.0f);
}

// copper/cu_m_ogre.qc:267
void cu_ogre_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash6);
	// void() cu_ogre_smash6 =[ $smash6,  cu_ogre_smash7 ] {cu_ai_charge(4); cu_chainsaw(0);}
	game::self ().state (52.0f, G->cu_ogre_smash7);
	qc::cu_ai_charge (4.0f);
	qc::cu_chainsaw (0.0f);
}

// copper/cu_m_ogre.qc:268
void cu_ogre_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash7);
	// void() cu_ogre_smash7 =[ $smash7,  cu_ogre_smash8 ] {cu_ai_charge(4); cu_chainsaw(0);}
	game::self ().state (53.0f, G->cu_ogre_smash8);
	qc::cu_ai_charge (4.0f);
	qc::cu_chainsaw (0.0f);
}

// copper/cu_m_ogre.qc:269
void cu_ogre_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash8);
	// void() cu_ogre_smash8 =[ $smash8,  cu_ogre_smash9 ] {cu_ai_charge(10); cu_chainsaw(0);}
	game::self ().state (54.0f, G->cu_ogre_smash9);
	qc::cu_ai_charge (10.0f);
	qc::cu_chainsaw (0.0f);
}

// copper/cu_m_ogre.qc:270
void cu_ogre_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash9);
	// void() cu_ogre_smash9 =[ $smash9,  cu_ogre_smash10 ] {cu_ai_charge(13); cu_chainsaw(0);}
	game::self ().state (55.0f, G->cu_ogre_smash10);
	qc::cu_ai_charge (13.0f);
	qc::cu_chainsaw (0.0f);
}

// copper/cu_m_ogre.qc:271
void cu_ogre_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash10);
	// void() cu_ogre_smash10 =[ $smash10,  cu_ogre_smash11 ] {cu_chainsaw(1);}
	game::self ().state (56.0f, G->cu_ogre_smash11);
	qc::cu_chainsaw (1.0f);
}

// copper/cu_m_ogre.qc:272
void cu_ogre_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash11);
	float t0, t1;
	// void() cu_ogre_smash11 =[ $smash11,  cu_ogre_smash12 ] {cu_ai_charge(2); cu_chainsaw(0);
	game::self ().state (57.0f, G->cu_ogre_smash12);
	qc::cu_ai_charge (2.0f);
	qc::cu_chainsaw (0.0f);
	// self.nextthink = self.nextthink + random()*0.2;} // slight variation
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// copper/cu_m_ogre.qc:274
void cu_ogre_smash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash12);
	// void() cu_ogre_smash12 =[ $smash12,  cu_ogre_smash13 ] {cu_ai_charge(0);  }
	game::self ().state (58.0f, G->cu_ogre_smash13);
	qc::cu_ai_charge (0.0f);
}

// copper/cu_m_ogre.qc:275
void cu_ogre_smash13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash13);
	// void() cu_ogre_smash13 =[ $smash13,  cu_ogre_smash14 ] {cu_ai_charge(4);}
	game::self ().state (59.0f, G->cu_ogre_smash14);
	qc::cu_ai_charge (4.0f);
}

// copper/cu_m_ogre.qc:276
void cu_ogre_smash14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash14);
	// void() cu_ogre_smash14 =[ $smash14,  cu_ogre_run1 ] {cu_ai_charge(12);}
	game::self ().state (60.0f, G->cu_ogre_run1);
	qc::cu_ai_charge (12.0f);
}

// copper/cu_m_ogre.qc:278
void cu_ogre_nail1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail1);
	// void() cu_ogre_nail1 =[ $shoot1,  cu_ogre_nail2 ] {cu_ai_face();}
	self.state (61.0f, G->cu_ogre_nail2);
	qc::cu_ai_face (self);
}

// copper/cu_m_ogre.qc:279
void cu_ogre_nail2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail2);
	// void() cu_ogre_nail2 =[ $shoot2,  cu_ogre_nail3 ] {cu_ai_face();}
	self.state (62.0f, G->cu_ogre_nail3);
	qc::cu_ai_face (self);
}

// copper/cu_m_ogre.qc:280
void cu_ogre_nail3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail3);
	// void() cu_ogre_nail3 =[ $shoot2,  cu_ogre_nail4 ] {cu_ai_face();}
	self.state (62.0f, G->cu_ogre_nail4);
	qc::cu_ai_face (self);
}

// copper/cu_m_ogre.qc:281
void cu_ogre_nail4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail4);
	// void() cu_ogre_nail4 =[ $shoot3,  cu_ogre_nail5 ] {cu_ai_face(); cu_OgreFireGrenade();}
	self.state (63.0f, G->cu_ogre_nail5);
	qc::cu_ai_face (self);
	qc::cu_OgreFireGrenade (self);
}

// copper/cu_m_ogre.qc:282
void cu_ogre_nail5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail5);
	// void() cu_ogre_nail5 =[ $shoot4,  cu_ogre_nail6 ] {cu_ai_face(); cu_ai_check_refire(cu_ogre_nail6l);}
	self.state (64.0f, G->cu_ogre_nail6);
	qc::cu_ai_face (self);
	qc::cu_ai_check_refire (self, G->cu_ogre_nail6l);
}

// copper/cu_m_ogre.qc:283
void cu_ogre_nail6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail6);
	// void() cu_ogre_nail6 =[ $shoot5,  cu_ogre_nail7 ] {cu_ai_face();}
	self.state (65.0f, G->cu_ogre_nail7);
	qc::cu_ai_face (self);
}

// copper/cu_m_ogre.qc:284
void cu_ogre_nail7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail7);
	float t0;
	// void() cu_ogre_nail7 =[ $shoot6,  cu_ogre_run1 ] {
	self.state (66.0f, G->cu_ogre_run1);
	// cu_ai_face();
	qc::cu_ai_face (self);
	// cu_ai_attack_finished (1 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::cu_ai_attack_finished (self, 1.0f + t0);
	// }
}

// copper/cu_m_ogre.qc:288
void cu_ogre_nail6l (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail6l);
	// void() cu_ogre_nail6l =[ $shoot6,  cu_ogre_nail2 ] {cu_ai_face();}
	self.state (66.0f, G->cu_ogre_nail2);
	qc::cu_ai_face (self);
}

// copper/cu_m_ogre.qc:299
float cu_OgreCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_OgreCheckAttack);
	float t0;
	// if (cu_enemy_range == cu_RANGE_MELEE && cu_z_overlap(self.enemy))
	t0 = G->cu_enemy_range == G->cVR_OffHand;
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
			return G->TRUE_;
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
			return G->TRUE_;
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
	if ((G->cu_enemy_range == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->cu_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// return cu_FALSE; // too far for grenades
		return 0.0f;
	}
	// self.cu_attack_state = cu_AS_MISSILE;
	self.set (&qfields::cu_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_m_ogre.qc:340
void cu_ogre_pain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_pain1);
	// void() cu_ogre_pain1 =[ $pain1,  cu_ogre_pain2 ] {cu_PainFinished(1); }
	self.state (67.0f, G->cu_ogre_pain2);
	qc::cu_PainFinished (self, 1.0f);
}

// copper/cu_m_ogre.qc:341
void cu_ogre_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_pain2);
	// void() cu_ogre_pain2 =[ $pain2,  cu_ogre_pain3 ] {}
	game::self ().state (68.0f, G->cu_ogre_pain3);
}

// copper/cu_m_ogre.qc:342
void cu_ogre_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_pain3);
	// void() cu_ogre_pain3 =[ $pain3,  cu_ogre_pain4 ] {}
	game::self ().state (69.0f, G->cu_ogre_pain4);
}

// copper/cu_m_ogre.qc:343
void cu_ogre_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_pain4);
	// void() cu_ogre_pain4 =[ $pain4,  cu_ogre_pain5 ] {}
	game::self ().state (70.0f, G->cu_ogre_pain5);
}

// copper/cu_m_ogre.qc:344
void cu_ogre_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_pain5);
	// void() cu_ogre_pain5 =[ $pain5,  cu_ogre_run1 ] {}
	game::self ().state (71.0f, G->cu_ogre_run1);
}

// copper/cu_m_ogre.qc:346
void cu_ogre_painb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painb1);
	// void() cu_ogre_painb1 =[ $painb1, cu_ogre_painb2 ] {cu_PainFinished(1); }
	self.state (72.0f, G->cu_ogre_painb2);
	qc::cu_PainFinished (self, 1.0f);
}

// copper/cu_m_ogre.qc:347
void cu_ogre_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painb2);
	// void() cu_ogre_painb2 =[ $painb2, cu_ogre_painb3 ] {}
	game::self ().state (73.0f, G->cu_ogre_painb3);
}

// copper/cu_m_ogre.qc:348
void cu_ogre_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painb3);
	// void() cu_ogre_painb3 =[ $painb3, cu_ogre_run1 ] {}
	game::self ().state (74.0f, G->cu_ogre_run1);
}

// copper/cu_m_ogre.qc:350
void cu_ogre_painc1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painc1);
	// void() cu_ogre_painc1 =[ $painc1, cu_ogre_painc2 ] { cu_PainFinished(1);}
	self.state (75.0f, G->cu_ogre_painc2);
	qc::cu_PainFinished (self, 1.0f);
}

// copper/cu_m_ogre.qc:351
void cu_ogre_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painc2);
	// void() cu_ogre_painc2 =[ $painc2, cu_ogre_painc3 ] {}
	game::self ().state (76.0f, G->cu_ogre_painc3);
}

// copper/cu_m_ogre.qc:352
void cu_ogre_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painc3);
	// void() cu_ogre_painc3 =[ $painc3, cu_ogre_painc4 ] {}
	game::self ().state (77.0f, G->cu_ogre_painc4);
}

// copper/cu_m_ogre.qc:353
void cu_ogre_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painc4);
	// void() cu_ogre_painc4 =[ $painc4, cu_ogre_painc5 ] {}
	game::self ().state (78.0f, G->cu_ogre_painc5);
}

// copper/cu_m_ogre.qc:354
void cu_ogre_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painc5);
	// void() cu_ogre_painc5 =[ $painc5, cu_ogre_painc6 ] {}
	game::self ().state (79.0f, G->cu_ogre_painc6);
}

// copper/cu_m_ogre.qc:355
void cu_ogre_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painc6);
	// void() cu_ogre_painc6 =[ $painc6, cu_ogre_run1 ] {}
	game::self ().state (80.0f, G->cu_ogre_run1);
}

// copper/cu_m_ogre.qc:357
void cu_ogre_paind1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind1);
	// void() cu_ogre_paind1 =[ $paind1, cu_ogre_paind2 ] { cu_PainFinished(2);}
	self.state (81.0f, G->cu_ogre_paind2);
	qc::cu_PainFinished (self, 2.0f);
}

// copper/cu_m_ogre.qc:358
void cu_ogre_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind2);
	// void() cu_ogre_paind2 =[ $paind2, cu_ogre_paind3 ] {cu_ai_pain(10);}
	game::self ().state (82.0f, G->cu_ogre_paind3);
	qc::cu_ai_pain (game::self (), 10.0f);
}

// copper/cu_m_ogre.qc:359
void cu_ogre_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind3);
	// void() cu_ogre_paind3 =[ $paind3, cu_ogre_paind4 ] {cu_ai_pain(9);}
	game::self ().state (83.0f, G->cu_ogre_paind4);
	qc::cu_ai_pain (game::self (), 9.0f);
}

// copper/cu_m_ogre.qc:360
void cu_ogre_paind4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind4);
	// void() cu_ogre_paind4 =[ $paind4, cu_ogre_paind5 ] {cu_ai_pain(4);}
	game::self ().state (84.0f, G->cu_ogre_paind5);
	qc::cu_ai_pain (game::self (), 4.0f);
}

// copper/cu_m_ogre.qc:361
void cu_ogre_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind5);
	// void() cu_ogre_paind5 =[ $paind5, cu_ogre_paind6 ] {}
	game::self ().state (85.0f, G->cu_ogre_paind6);
}

// copper/cu_m_ogre.qc:362
void cu_ogre_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind6);
	// void() cu_ogre_paind6 =[ $paind6, cu_ogre_paind7 ] {}
	game::self ().state (86.0f, G->cu_ogre_paind7);
}

// copper/cu_m_ogre.qc:363
void cu_ogre_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind7);
	// void() cu_ogre_paind7 =[ $paind7, cu_ogre_paind8 ] {}
	game::self ().state (87.0f, G->cu_ogre_paind8);
}

// copper/cu_m_ogre.qc:364
void cu_ogre_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind8);
	// void() cu_ogre_paind8 =[ $paind8, cu_ogre_paind9 ] {}
	game::self ().state (88.0f, G->cu_ogre_paind9);
}

// copper/cu_m_ogre.qc:365
void cu_ogre_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind9);
	// void() cu_ogre_paind9 =[ $paind9, cu_ogre_paind10] {}
	game::self ().state (89.0f, G->cu_ogre_paind10);
}

// copper/cu_m_ogre.qc:366
void cu_ogre_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind10);
	// void() cu_ogre_paind10=[ $paind10, cu_ogre_paind11] {}
	game::self ().state (90.0f, G->cu_ogre_paind11);
}

// copper/cu_m_ogre.qc:367
void cu_ogre_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind11);
	// void() cu_ogre_paind11=[ $paind11, cu_ogre_paind12] {}
	game::self ().state (91.0f, G->cu_ogre_paind12);
}

// copper/cu_m_ogre.qc:368
void cu_ogre_paind12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind12);
	// void() cu_ogre_paind12=[ $paind12, cu_ogre_paind13] {}
	game::self ().state (92.0f, G->cu_ogre_paind13);
}

// copper/cu_m_ogre.qc:369
void cu_ogre_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind13);
	// void() cu_ogre_paind13=[ $paind13, cu_ogre_paind14] {}
	game::self ().state (93.0f, G->cu_ogre_paind14);
}

// copper/cu_m_ogre.qc:370
void cu_ogre_paind14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind14);
	// void() cu_ogre_paind14=[ $paind14, cu_ogre_paind15] {}
	game::self ().state (94.0f, G->cu_ogre_paind15);
}

// copper/cu_m_ogre.qc:371
void cu_ogre_paind15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind15);
	// void() cu_ogre_paind15=[ $paind15, cu_ogre_paind16] {}
	game::self ().state (95.0f, G->cu_ogre_paind16);
}

// copper/cu_m_ogre.qc:372
void cu_ogre_paind16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind16);
	// void() cu_ogre_paind16=[ $paind16, cu_ogre_run1 ] {}
	game::self ().state (96.0f, G->cu_ogre_run1);
}

// copper/cu_m_ogre.qc:374
void cu_ogre_paine1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine1);
	// void() cu_ogre_paine1 =[ $paine1, cu_ogre_paine2 ] {cu_PainFinished(2); }
	self.state (97.0f, G->cu_ogre_paine2);
	qc::cu_PainFinished (self, 2.0f);
}

// copper/cu_m_ogre.qc:375
void cu_ogre_paine2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine2);
	// void() cu_ogre_paine2 =[ $paine2, cu_ogre_paine3 ] {cu_ai_pain(10);}
	game::self ().state (98.0f, G->cu_ogre_paine3);
	qc::cu_ai_pain (game::self (), 10.0f);
}

// copper/cu_m_ogre.qc:376
void cu_ogre_paine3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine3);
	// void() cu_ogre_paine3 =[ $paine3, cu_ogre_paine4 ] {cu_ai_pain(9);}
	game::self ().state (99.0f, G->cu_ogre_paine4);
	qc::cu_ai_pain (game::self (), 9.0f);
}

// copper/cu_m_ogre.qc:377
void cu_ogre_paine4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine4);
	// void() cu_ogre_paine4 =[ $paine4, cu_ogre_paine5 ] {cu_ai_pain(4);}
	game::self ().state (100.0f, G->cu_ogre_paine5);
	qc::cu_ai_pain (game::self (), 4.0f);
}

// copper/cu_m_ogre.qc:378
void cu_ogre_paine5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine5);
	// void() cu_ogre_paine5 =[ $paine5, cu_ogre_paine6 ] {}
	game::self ().state (101.0f, G->cu_ogre_paine6);
}

// copper/cu_m_ogre.qc:379
void cu_ogre_paine6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine6);
	// void() cu_ogre_paine6 =[ $paine6, cu_ogre_paine7 ] {}
	game::self ().state (102.0f, G->cu_ogre_paine7);
}

// copper/cu_m_ogre.qc:380
void cu_ogre_paine7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine7);
	// void() cu_ogre_paine7 =[ $paine7, cu_ogre_paine8 ] {}
	game::self ().state (103.0f, G->cu_ogre_paine8);
}

// copper/cu_m_ogre.qc:381
void cu_ogre_paine8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine8);
	// void() cu_ogre_paine8 =[ $paine8, cu_ogre_paine9 ] {}
	game::self ().state (104.0f, G->cu_ogre_paine9);
}

// copper/cu_m_ogre.qc:382
void cu_ogre_paine9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine9);
	// void() cu_ogre_paine9 =[ $paine9, cu_ogre_paine10] {}
	game::self ().state (105.0f, G->cu_ogre_paine10);
}

// copper/cu_m_ogre.qc:383
void cu_ogre_paine10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine10);
	// void() cu_ogre_paine10=[ $paine10, cu_ogre_paine11] {}
	game::self ().state (106.0f, G->cu_ogre_paine11);
}

// copper/cu_m_ogre.qc:384
void cu_ogre_paine11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine11);
	// void() cu_ogre_paine11=[ $paine11, cu_ogre_paine12] {}
	game::self ().state (107.0f, G->cu_ogre_paine12);
}

// copper/cu_m_ogre.qc:385
void cu_ogre_paine12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine12);
	// void() cu_ogre_paine12=[ $paine12, cu_ogre_paine13] {}
	game::self ().state (108.0f, G->cu_ogre_paine13);
}

// copper/cu_m_ogre.qc:386
void cu_ogre_paine13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine13);
	// void() cu_ogre_paine13=[ $paine13, cu_ogre_paine14] {}
	game::self ().state (109.0f, G->cu_ogre_paine14);
}

// copper/cu_m_ogre.qc:387
void cu_ogre_paine14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine14);
	// void() cu_ogre_paine14=[ $paine14, cu_ogre_paine15] {}
	game::self ().state (110.0f, G->cu_ogre_paine15);
}

// copper/cu_m_ogre.qc:388
void cu_ogre_paine15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine15);
	// void() cu_ogre_paine15=[ $paine15, cu_ogre_run1 ] {}
	game::self ().state (111.0f, G->cu_ogre_run1);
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
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ogpain1_wav, 1.0f, G->TRUE_);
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
		qc::cu_ogre_painb1 (self);
		// }
		return;
	}
	// else if (cu_r < 0.5)
	if (cu_r < 0.5f)
	{
		// cu_ogre_pain1 ();
		qc::cu_ogre_pain1 (self);
		// }
		return;
	}
	// else if (cu_r < 0.75)
	if (cu_r < 0.75f)
	{
		// cu_ogre_painc1 ();
		qc::cu_ogre_painc1 (self);
		// }
		return;
	}
	// else if (cu_r < 0.88)
	if (cu_r < 0.879999995f)
	{
		// cu_ogre_paine1 ();
		qc::cu_ogre_paine1 (self);
		// }
		return;
	}
	// cu_ogre_paind1 (); // longest
	qc::cu_ogre_paind1 (self);
	// }
}

// copper/cu_m_ogre.qc:416
void cu_ogre_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die1);
	// void() cu_ogre_die1 =[ $death1, cu_ogre_die2 ] {}
	game::self ().state (112.0f, G->cu_ogre_die2);
}

// copper/cu_m_ogre.qc:417
void cu_ogre_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die2);
	// void() cu_ogre_die2 =[ $death2, cu_ogre_die3 ] {}
	game::self ().state (113.0f, G->cu_ogre_die3);
}

// copper/cu_m_ogre.qc:418
void cu_ogre_die3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die3);
	// void() cu_ogre_die3 =[ $death3, cu_ogre_die4 ] {
	self.state (114.0f, G->cu_ogre_die4);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// cu_ogre_dropammo();
	qc::cu_ogre_dropammo (self);
	// }
}

// copper/cu_m_ogre.qc:422
void cu_ogre_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die4);
	// void() cu_ogre_die4 =[ $death4, cu_ogre_die5 ] {}
	game::self ().state (115.0f, G->cu_ogre_die5);
}

// copper/cu_m_ogre.qc:423
void cu_ogre_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die5);
	// void() cu_ogre_die5 =[ $death5, cu_ogre_die6 ] {}
	game::self ().state (116.0f, G->cu_ogre_die6);
}

// copper/cu_m_ogre.qc:424
void cu_ogre_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die6);
	// void() cu_ogre_die6 =[ $death6, cu_ogre_die7 ] {}
	game::self ().state (117.0f, G->cu_ogre_die7);
}

// copper/cu_m_ogre.qc:425
void cu_ogre_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die7);
	// void() cu_ogre_die7 =[ $death7, cu_ogre_die8 ] {}
	game::self ().state (118.0f, G->cu_ogre_die8);
}

// copper/cu_m_ogre.qc:426
void cu_ogre_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die8);
	// void() cu_ogre_die8 =[ $death8, cu_ogre_die9 ] {}
	game::self ().state (119.0f, G->cu_ogre_die9);
}

// copper/cu_m_ogre.qc:427
void cu_ogre_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die9);
	// void() cu_ogre_die9 =[ $death9, cu_ogre_die10 ] {}
	game::self ().state (120.0f, G->cu_ogre_die10);
}

// copper/cu_m_ogre.qc:428
void cu_ogre_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die10);
	// void() cu_ogre_die10 =[ $death10, cu_ogre_die11 ] {}
	game::self ().state (121.0f, G->cu_ogre_die11);
}

// copper/cu_m_ogre.qc:429
void cu_ogre_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die11);
	// void() cu_ogre_die11 =[ $death11, cu_ogre_die12 ] {}
	game::self ().state (122.0f, G->cu_ogre_die12);
}

// copper/cu_m_ogre.qc:430
void cu_ogre_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die12);
	// void() cu_ogre_die12 =[ $death12, cu_ogre_die13 ] {}
	game::self ().state (123.0f, G->cu_ogre_die13);
}

// copper/cu_m_ogre.qc:431
void cu_ogre_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die13);
	// void() cu_ogre_die13 =[ $death13, cu_ogre_die14 ] {}
	game::self ().state (124.0f, G->cu_ogre_die14);
}

// copper/cu_m_ogre.qc:432
void cu_ogre_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die14);
	// void() cu_ogre_die14 =[ $death14, cu_SUB_Null ] {}
	game::self ().state (125.0f, G->cu_SUB_Null);
}

// copper/cu_m_ogre.qc:434
void cu_ogre_bdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie1);
	// void() cu_ogre_bdie1 =[ $bdeath1, cu_ogre_bdie2 ] {}
	game::self ().state (126.0f, G->cu_ogre_bdie2);
}

// copper/cu_m_ogre.qc:435
void cu_ogre_bdie2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie2);
	// void() cu_ogre_bdie2 =[ $bdeath2, cu_ogre_bdie3 ] {cu_ai_forward(5);}
	self.state (127.0f, G->cu_ogre_bdie3);
	qc::cu_ai_forward (self, 5.0f);
}

// copper/cu_m_ogre.qc:436
void cu_ogre_bdie3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie3);
	// void() cu_ogre_bdie3 =[ $bdeath3, cu_ogre_bdie4 ] {
	self.state (128.0f, G->cu_ogre_bdie4);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// cu_ogre_dropammo();
	qc::cu_ogre_dropammo (self);
	// }
}

// copper/cu_m_ogre.qc:440
void cu_ogre_bdie4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie4);
	// void() cu_ogre_bdie4 =[ $bdeath4, cu_ogre_bdie5 ] {cu_ai_forward(1);}
	self.state (129.0f, G->cu_ogre_bdie5);
	qc::cu_ai_forward (self, 1.0f);
}

// copper/cu_m_ogre.qc:441
void cu_ogre_bdie5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie5);
	// void() cu_ogre_bdie5 =[ $bdeath5, cu_ogre_bdie6 ] {cu_ai_forward(3);}
	self.state (130.0f, G->cu_ogre_bdie6);
	qc::cu_ai_forward (self, 3.0f);
}

// copper/cu_m_ogre.qc:442
void cu_ogre_bdie6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie6);
	// void() cu_ogre_bdie6 =[ $bdeath6, cu_ogre_bdie7 ] {cu_ai_forward(7);}
	self.state (131.0f, G->cu_ogre_bdie7);
	qc::cu_ai_forward (self, 7.0f);
}

// copper/cu_m_ogre.qc:443
void cu_ogre_bdie7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie7);
	// void() cu_ogre_bdie7 =[ $bdeath7, cu_ogre_bdie8 ] {cu_ai_forward(25);}
	self.state (132.0f, G->cu_ogre_bdie8);
	qc::cu_ai_forward (self, 25.0f);
}

// copper/cu_m_ogre.qc:444
void cu_ogre_bdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie8);
	// void() cu_ogre_bdie8 =[ $bdeath8, cu_ogre_bdie9 ] {}
	game::self ().state (133.0f, G->cu_ogre_bdie9);
}

// copper/cu_m_ogre.qc:445
void cu_ogre_bdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie9);
	// void() cu_ogre_bdie9 =[ $bdeath9, cu_ogre_bdie10 ] {}
	game::self ().state (134.0f, G->cu_ogre_bdie10);
}

// copper/cu_m_ogre.qc:446
void cu_ogre_bdie10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie10);
	// void() cu_ogre_bdie10 =[ $bdeath10, cu_SUB_Null ] {}
	game::self ().state (135.0f, G->cu_SUB_Null);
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
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ogdth_wav, 1.0f, G->TRUE_);
	// if (random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// cu_ogre_die1 ();
		qc::cu_ogre_die1 ();
		// }
		return;
	}
	// cu_ogre_bdie1 ();
	qc::cu_ogre_bdie1 ();
	// }
}

// copper/cu_m_ogre.qc:467
void cu_ogre_melee ()
{
	const FnFrame frame (fnum::cu_ogre_melee);
	bool t0;
	// if (random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		// cu_ogre_smash1 ();
		qc::cu_ogre_smash1 ();
		// }
		return;
	}
	// cu_ogre_swing1 ();
	qc::cu_ogre_swing1 ();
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
	bi::setsize (G->self, G->VEC_HULL2_MIN_, glm::vec3 (32.0f, 32.0f, 40.0f));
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
	bi::setsize (G->self, G->VEC_HULL2_MIN_, glm::vec3 (32.0f, 32.0f, 40.0f));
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
void cu_ogre_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_stand1 ();
	QCPP_DONEG ();
}
void cu_ogre_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_stand2 ();
	QCPP_DONEG ();
}
void cu_ogre_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_stand3 ();
	QCPP_DONEG ();
}
void cu_ogre_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_stand4 ();
	QCPP_DONEG ();
}
void cu_ogre_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_stand5 ();
	QCPP_DONEG ();
}
void cu_ogre_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_stand6 ();
	QCPP_DONEG ();
}
void cu_ogre_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_stand7 ();
	QCPP_DONEG ();
}
void cu_ogre_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_stand8 ();
	QCPP_DONEG ();
}
void cu_ogre_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_stand9 ();
	QCPP_DONEG ();
}
void cu_ogre_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk1 ();
	QCPP_DONEG ();
}
void cu_ogre_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk2 ();
	QCPP_DONEG ();
}
void cu_ogre_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk3 ();
	QCPP_DONEG ();
}
void cu_ogre_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk4 ();
	QCPP_DONEG ();
}
void cu_ogre_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk5 ();
	QCPP_DONEG ();
}
void cu_ogre_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk6 ();
	QCPP_DONEG ();
}
void cu_ogre_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk7 ();
	QCPP_DONEG ();
}
void cu_ogre_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk8 ();
	QCPP_DONEG ();
}
void cu_ogre_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk9 ();
	QCPP_DONEG ();
}
void cu_ogre_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk10 ();
	QCPP_DONEG ();
}
void cu_ogre_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk11 ();
	QCPP_DONEG ();
}
void cu_ogre_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk12 ();
	QCPP_DONEG ();
}
void cu_ogre_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk13 ();
	QCPP_DONEG ();
}
void cu_ogre_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk14 ();
	QCPP_DONEG ();
}
void cu_ogre_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk15 ();
	QCPP_DONEG ();
}
void cu_ogre_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_walk16 ();
	QCPP_DONEG ();
}
void cu_ogre_run1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_run1 ();
	QCPP_DONEG ();
}
void cu_ogre_run2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_run2 ();
	QCPP_DONEG ();
}
void cu_ogre_run3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_run3 ();
	QCPP_DONEG ();
}
void cu_ogre_run4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_run4 ();
	QCPP_DONEG ();
}
void cu_ogre_run5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_run5 ();
	QCPP_DONEG ();
}
void cu_ogre_run6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_run6 ();
	QCPP_DONEG ();
}
void cu_ogre_run7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_run7 ();
	QCPP_DONEG ();
}
void cu_ogre_run8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_run8 ();
	QCPP_DONEG ();
}
void cu_ogre_swing1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing1 ();
	QCPP_DONEG ();
}
void cu_ogre_swing2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing2 ();
	QCPP_DONEG ();
}
void cu_ogre_swing3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing3 ();
	QCPP_DONEG ();
}
void cu_ogre_swing4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing4 ();
	QCPP_DONEG ();
}
void cu_ogre_swing5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing5 ();
	QCPP_DONEG ();
}
void cu_ogre_swing6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing6 ();
	QCPP_DONEG ();
}
void cu_ogre_swing7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing7 ();
	QCPP_DONEG ();
}
void cu_ogre_swing8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing8 ();
	QCPP_DONEG ();
}
void cu_ogre_swing9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing9 ();
	QCPP_DONEG ();
}
void cu_ogre_swing10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing10 ();
	QCPP_DONEG ();
}
void cu_ogre_swing11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing11 ();
	QCPP_DONEG ();
}
void cu_ogre_swing12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing12 ();
	QCPP_DONEG ();
}
void cu_ogre_swing13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing13 ();
	QCPP_DONEG ();
}
void cu_ogre_swing14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_swing14 ();
	QCPP_DONEG ();
}
void cu_ogre_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash1 ();
	QCPP_DONEG ();
}
void cu_ogre_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash2 ();
	QCPP_DONEG ();
}
void cu_ogre_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash3 ();
	QCPP_DONEG ();
}
void cu_ogre_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash4 ();
	QCPP_DONEG ();
}
void cu_ogre_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash5 ();
	QCPP_DONEG ();
}
void cu_ogre_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash6 ();
	QCPP_DONEG ();
}
void cu_ogre_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash7 ();
	QCPP_DONEG ();
}
void cu_ogre_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash8 ();
	QCPP_DONEG ();
}
void cu_ogre_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash9 ();
	QCPP_DONEG ();
}
void cu_ogre_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash10 ();
	QCPP_DONEG ();
}
void cu_ogre_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash11 ();
	QCPP_DONEG ();
}
void cu_ogre_smash12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash12 ();
	QCPP_DONEG ();
}
void cu_ogre_smash13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash13 ();
	QCPP_DONEG ();
}
void cu_ogre_smash14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_smash14 ();
	QCPP_DONEG ();
}
void cu_ogre_nail1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_nail1 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_nail2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_nail2 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_nail3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_nail3 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_nail4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_nail4 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_nail5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_nail5 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_nail6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_nail6 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_nail7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_nail7 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_nail6l ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_nail6l (game::self ());
	QCPP_DONEG ();
}
void cu_OgreCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_OgreCheckAttack (game::self ());
}
void cu_ogre_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_pain1 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_pain2 ();
	QCPP_DONEG ();
}
void cu_ogre_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_pain3 ();
	QCPP_DONEG ();
}
void cu_ogre_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_pain4 ();
	QCPP_DONEG ();
}
void cu_ogre_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_pain5 ();
	QCPP_DONEG ();
}
void cu_ogre_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_painb1 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_painb2 ();
	QCPP_DONEG ();
}
void cu_ogre_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_painb3 ();
	QCPP_DONEG ();
}
void cu_ogre_painc1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_painc1 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_painc2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_painc2 ();
	QCPP_DONEG ();
}
void cu_ogre_painc3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_painc3 ();
	QCPP_DONEG ();
}
void cu_ogre_painc4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_painc4 ();
	QCPP_DONEG ();
}
void cu_ogre_painc5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_painc5 ();
	QCPP_DONEG ();
}
void cu_ogre_painc6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_painc6 ();
	QCPP_DONEG ();
}
void cu_ogre_paind1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind1 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_paind2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind2 ();
	QCPP_DONEG ();
}
void cu_ogre_paind3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind3 ();
	QCPP_DONEG ();
}
void cu_ogre_paind4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind4 ();
	QCPP_DONEG ();
}
void cu_ogre_paind5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind5 ();
	QCPP_DONEG ();
}
void cu_ogre_paind6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind6 ();
	QCPP_DONEG ();
}
void cu_ogre_paind7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind7 ();
	QCPP_DONEG ();
}
void cu_ogre_paind8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind8 ();
	QCPP_DONEG ();
}
void cu_ogre_paind9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind9 ();
	QCPP_DONEG ();
}
void cu_ogre_paind10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind10 ();
	QCPP_DONEG ();
}
void cu_ogre_paind11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind11 ();
	QCPP_DONEG ();
}
void cu_ogre_paind12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind12 ();
	QCPP_DONEG ();
}
void cu_ogre_paind13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind13 ();
	QCPP_DONEG ();
}
void cu_ogre_paind14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind14 ();
	QCPP_DONEG ();
}
void cu_ogre_paind15 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind15 ();
	QCPP_DONEG ();
}
void cu_ogre_paind16 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paind16 ();
	QCPP_DONEG ();
}
void cu_ogre_paine1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine1 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_paine2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine2 ();
	QCPP_DONEG ();
}
void cu_ogre_paine3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine3 ();
	QCPP_DONEG ();
}
void cu_ogre_paine4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine4 ();
	QCPP_DONEG ();
}
void cu_ogre_paine5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine5 ();
	QCPP_DONEG ();
}
void cu_ogre_paine6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine6 ();
	QCPP_DONEG ();
}
void cu_ogre_paine7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine7 ();
	QCPP_DONEG ();
}
void cu_ogre_paine8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine8 ();
	QCPP_DONEG ();
}
void cu_ogre_paine9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine9 ();
	QCPP_DONEG ();
}
void cu_ogre_paine10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine10 ();
	QCPP_DONEG ();
}
void cu_ogre_paine11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine11 ();
	QCPP_DONEG ();
}
void cu_ogre_paine12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine12 ();
	QCPP_DONEG ();
}
void cu_ogre_paine13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine13 ();
	QCPP_DONEG ();
}
void cu_ogre_paine14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine14 ();
	QCPP_DONEG ();
}
void cu_ogre_paine15 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_paine15 ();
	QCPP_DONEG ();
}
void cu_ogre_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_ogre_die1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die1 ();
	QCPP_DONEG ();
}
void cu_ogre_die2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die2 ();
	QCPP_DONEG ();
}
void cu_ogre_die3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die3 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_die4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die4 ();
	QCPP_DONEG ();
}
void cu_ogre_die5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die5 ();
	QCPP_DONEG ();
}
void cu_ogre_die6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die6 ();
	QCPP_DONEG ();
}
void cu_ogre_die7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die7 ();
	QCPP_DONEG ();
}
void cu_ogre_die8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die8 ();
	QCPP_DONEG ();
}
void cu_ogre_die9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die9 ();
	QCPP_DONEG ();
}
void cu_ogre_die10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die10 ();
	QCPP_DONEG ();
}
void cu_ogre_die11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die11 ();
	QCPP_DONEG ();
}
void cu_ogre_die12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die12 ();
	QCPP_DONEG ();
}
void cu_ogre_die13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die13 ();
	QCPP_DONEG ();
}
void cu_ogre_die14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_die14 ();
	QCPP_DONEG ();
}
void cu_ogre_bdie1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_bdie1 ();
	QCPP_DONEG ();
}
void cu_ogre_bdie2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_bdie2 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_bdie3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_bdie3 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_bdie4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_bdie4 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_bdie5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_bdie5 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_bdie6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_bdie6 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_bdie7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_bdie7 (game::self ());
	QCPP_DONEG ();
}
void cu_ogre_bdie8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_bdie8 ();
	QCPP_DONEG ();
}
void cu_ogre_bdie9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_bdie9 ();
	QCPP_DONEG ();
}
void cu_ogre_bdie10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ogre_bdie10 ();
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
