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
constexpr int vectoyaw = 12;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_m_ogre.qc:42
void cu_OgreGrenadeExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_OgreGrenadeExplode, 6);
	// cu_T_RadiusDamage (self, self.cu_trueowner, 40, world, cu_DMGTYPE_EXPLOSION); // QVR: the parameter's default, explicit
	F(OFS_PARM1) = E(G->self)->cu_trueowner.bits ();
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM2) = 40.0f;
	I(OFS_PARM3) = G->world.ofs ();
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(815238, 5, qct::cu_T_RadiusDamage);
	// cu_T_ExplosiveTouch();
	QCPP_CALL(815239, 0, qct::cu_T_ExplosiveTouch);
	// }
}

// copper/cu_m_ogre.qc:52
void cu_OgreGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_OgreGrenadeTouch, 3);
	int t0;
	// if (other == self.owner) return;  // don't explode on owner
	if (G->other == E(G->self)->owner)
	{
		return;
	}
	// if (cu_CheckProjectilePassthru()) return;
	t0 = QI(qc::cu_CheckProjectilePassthru() != 0.0f);
	if (t0)
	{
		return;
	}
	// if (other.takedamage == cu_DAMAGE_AIM)
	if (E(G->other)->takedamage == G->VR_ATT_DAGGER_)
	{
		// if (other.cu_type == "zombie")
		if (QCPP_SEQ(E(G->other)->cu_type, QSTR(55627, "zombie")))
		{
			// cu_T_Damage (other, self, self.cu_trueowner, other.health + 25);
			qc::cu_T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->cu_trueowner.bits ()), E(G->other)->health + 25.0f, 0.0f);
			// else if (other.cu_type == "explobox")
		}
		else if (QCPP_SEQ(E(G->other)->cu_type, QSTR(75710, "explobox")))
		{
			// cu_T_Damage (other, self, self.cu_trueowner, 24);
			qc::cu_T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->cu_trueowner.bits ()), 24.0f, 0.0f);
		}
		// cu_OgreGrenadeExplode();
		qc::cu_OgreGrenadeExplode();
		// return;
		return;
	}
	// cu_GrenadeHandlePhysics();
	qc::cu_GrenadeHandlePhysics();
	// sound (self, cu_CHAN_VOICE, "weapons/bounce.wav", 1, cu_ATTN_NORM); // bounce sound
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(54643, "weapons/bounce.wav"), 1.0f, G->TRUE_);
	// if (self.velocity == '0 0 0')
	if (qveq(E(G->self)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.avelocity = '0 0 0';
		game::self ().set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// }
}

// copper/cu_m_ogre.qc:86
glm::vec3 cu_OgreAimGrenade (glm::vec3 dest, float speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_OgreAimGrenade, 4);
	float cu_theta, cu_a, t2;
	glm::vec3 cu_angs;
	// cu_theta = cu_BallisticTheta(dest,speed,18);  // stock quake ogre firing angle is 18
	cu_theta = qc::cu_BallisticTheta(dest, speed, 18.0f);
	// if (cu_theta == cu_BAD_THETA) cu_theta = 18;
	if (cu_theta == G->cu_BAD_THETA)
	{
		cu_theta = 18.0f;
	}
	// cu_a = vectoyaw(dest);
	cu_a = QBUILTINF(qb::vectoyaw, dest);
	// cu_angs = '0 0 0';
	cu_angs = glm::vec3(0.0f, 0.0f, 0.0f);
	// cu_angs_y = cu_a;
	cu_angs.y = cu_a;
	// if (vlen(dest) < 160)
	t2 = qbi::vlen(dest) < 160.0f;
	if (QI(t2))
	{
		// cu_theta = cu_clamp(cu_theta, -80, 70);
		cu_theta = qc::cu_clamp(cu_theta, -80.0f, 70.0f);
		// else
		// cu_theta = cu_clamp(cu_theta, -60, 60);
	}
	else
	{
		cu_theta = qc::cu_clamp(cu_theta, -60.0f, 60.0f);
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
	QBUILTIN(qb::makevectors, cu_angs);
	// return v_forward * speed;
	return G->v_forward * speed;
}

// copper/cu_m_ogre.qc:122
void cu_OgreFireGrenade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_OgreFireGrenade, 10);
	const Ent self = game::self ();
	int cu_g;
	glm::vec3 cu_gorg, cu_gvel;
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, cu_CHAN_WEAPON, "weapons/grenade.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(56878, "weapons/grenade.wav"), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// cu_gorg = self.origin + v_forward * 16;
	cu_gorg = self->origin + (G->v_forward * 16.0f);
	// cu_gvel = cu_OgreAimGrenade(cu_enemy_vispos() - cu_gorg, 632);
	cu_gvel = qc::cu_OgreAimGrenade(qc::cu_enemy_vispos() - cu_gorg, 632.0f);
	// cu_g = cu_launch_grenade(cu_gorg, cu_gvel);
	cu_g = qc::cu_launch_grenade(cu_gorg, cu_gvel);
	// cu_g.touch = cu_OgreGrenadeTouch;
	Ent (cu_g).set (&qfields::touch, G->cu_OgreGrenadeTouch);
	// cu_g.cu_th_die = cu_OgreGrenadeExplode;
	Ent (cu_g).set (&qfields::cu_th_die, G->cu_OgreGrenadeExplode);
	// }
}

// copper/cu_m_ogre.qc:142
void cu_ogre_dropammo ()
{
	const FnFrame frame (fnum::cu_ogre_dropammo, 3);
	const Ent self = game::self ();
	// self.ammo_rockets = 1;
	self.set (&qfields::ammo_rockets, 1.0f);
	// cu_DropBackpack();
	qc::cu_DropBackpack();
	// }
}

// copper/cu_m_ogre.qc:160
void cu_chainsaw (float cu_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_chainsaw, 2);
	float cu_ldmg;
	int t0;
	glm::vec3 cu_delta, v0;
	// if (!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		return;
	}
	// if (!cu_CanDamage (self.enemy, self.origin))
	t0 = QI(qc::cu_CanDamage(QI(E(G->self)->enemy.bits ()), E(G->self)->origin));
	if (!t0)
	{
		// return;
		return;
	}
	// cu_ai_charge(10);
	qc::cu_ai_charge(10.0f);
	// if (self.deadflag) return;
	if (E(G->self)->deadflag != 0.0f)
	{
		return;
	}
	// cu_delta = self.enemy.origin - self.origin;
	cu_delta = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// if (vlen(cu_delta) > 100)
	t0 = QI(qbi::vlen(cu_delta) > 100.0f);
	if (t0)
	{
		// return;
		return;
	}
	// cu_ldmg = (random() + random() + random()) * 4;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	cu_ldmg = QF(t0) * 4.0f;
	// cu_T_Damage (self.enemy, self, self, cu_ldmg, cu_DMGTYPE_MELEE);
	qc::cu_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), cu_ldmg, G->FL_CLIENT_);
	// if (cu_side)
	if (cu_side != 0.0f)
	{
		// makevectors (self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// if (cu_side == 1)
		if (cu_side == 1.0f)
		{
			// cu_SpawnMeatSpray (self.origin + v_forward*16, cu_crandom() * 100 * v_right);
			v0 = E(G->self)->origin + (G->v_forward * 16.0f);
			t0 = QI(qc::cu_crandom() * 100.0f);
			qc::cu_SpawnMeatSpray(v0, QF(t0) * G->v_right);
			// }
			return;
		}
		// cu_SpawnMeatSpray (self.origin + v_forward*16, cu_side * v_right);
		v0 = E(G->self)->origin + (G->v_forward * 16.0f);
		qc::cu_SpawnMeatSpray(v0, cu_side * G->v_right);
	}
	// }
}

// copper/cu_m_ogre.qc:191
void cu_ogre_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand1, 2);
	// void() cu_ogre_stand1 =[ $stand1, cu_ogre_stand2 ] {cu_ai_stand();}
	QCPP_STATE(0.0f, G->cu_ogre_stand2);
	QCPP_CALL(815424, 0, qct::cu_ai_stand);
}

// copper/cu_m_ogre.qc:192
void cu_ogre_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand2, 2);
	// void() cu_ogre_stand2 =[ $stand2, cu_ogre_stand3 ] {cu_ai_stand();}
	QCPP_STATE(1.0f, G->cu_ogre_stand3);
	QCPP_CALL(815427, 0, qct::cu_ai_stand);
}

// copper/cu_m_ogre.qc:193
void cu_ogre_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand3, 2);
	// void() cu_ogre_stand3 =[ $stand3, cu_ogre_stand4 ] {cu_ai_stand();}
	QCPP_STATE(2.0f, G->cu_ogre_stand4);
	QCPP_CALL(815430, 0, qct::cu_ai_stand);
}

// copper/cu_m_ogre.qc:194
void cu_ogre_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand4, 2);
	// void() cu_ogre_stand4 =[ $stand4, cu_ogre_stand5 ] {cu_ai_stand();}
	QCPP_STATE(3.0f, G->cu_ogre_stand5);
	QCPP_CALL(815433, 0, qct::cu_ai_stand);
}

// copper/cu_m_ogre.qc:195
void cu_ogre_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand5, 2);
	bool t0;
	// void() cu_ogre_stand5 =[ $stand5, cu_ogre_stand6 ] {
	QCPP_STATE(4.0f, G->cu_ogre_stand6);
	// if (random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogidle.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55578, "ogre/ogidle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_stand();
	qc::cu_ai_stand();
	// }
}

// copper/cu_m_ogre.qc:200
void cu_ogre_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand6, 2);
	// void() cu_ogre_stand6 =[ $stand6, cu_ogre_stand7 ] {cu_ai_stand();}
	QCPP_STATE(5.0f, G->cu_ogre_stand7);
	QCPP_CALL(815448, 0, qct::cu_ai_stand);
}

// copper/cu_m_ogre.qc:201
void cu_ogre_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand7, 2);
	// void() cu_ogre_stand7 =[ $stand7, cu_ogre_stand8 ] {cu_ai_stand();}
	QCPP_STATE(6.0f, G->cu_ogre_stand8);
	QCPP_CALL(815451, 0, qct::cu_ai_stand);
}

// copper/cu_m_ogre.qc:202
void cu_ogre_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand8, 2);
	// void() cu_ogre_stand8 =[ $stand8, cu_ogre_stand9 ] {cu_ai_stand();}
	QCPP_STATE(7.0f, G->cu_ogre_stand9);
	QCPP_CALL(815454, 0, qct::cu_ai_stand);
}

// copper/cu_m_ogre.qc:203
void cu_ogre_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_stand9, 2);
	// void() cu_ogre_stand9 =[ $stand9, cu_ogre_stand1 ] {cu_ai_stand();}
	QCPP_STATE(8.0f, G->cu_ogre_stand1);
	QCPP_CALL(815457, 0, qct::cu_ai_stand);
}

// copper/cu_m_ogre.qc:205
void cu_ogre_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk1, 3);
	// void() cu_ogre_walk1 =[ $walk1,  cu_ogre_walk2 ] {cu_ai_walk(3);}
	QCPP_STATE(9.0f, G->cu_ogre_walk2);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(815461, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:206
void cu_ogre_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk2, 3);
	// void() cu_ogre_walk2 =[ $walk2,  cu_ogre_walk3 ] {cu_ai_walk(2);}
	QCPP_STATE(10.0f, G->cu_ogre_walk3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(815465, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:207
void cu_ogre_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk3, 3);
	bool t0;
	// void() cu_ogre_walk3 =[ $walk3,  cu_ogre_walk4 ] {
	QCPP_STATE(11.0f, G->cu_ogre_walk4);
	// cu_ai_walk(2);
	qc::cu_ai_walk(2.0f);
	// if (random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogidle.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55578, "ogre/ogidle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_ogre.qc:212
void cu_ogre_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk4, 3);
	// void() cu_ogre_walk4 =[ $walk4,  cu_ogre_walk5 ] {cu_ai_walk(2);}
	QCPP_STATE(12.0f, G->cu_ogre_walk5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(815482, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:213
void cu_ogre_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk5, 3);
	// void() cu_ogre_walk5 =[ $walk5,  cu_ogre_walk6 ] {cu_ai_walk(2);}
	QCPP_STATE(13.0f, G->cu_ogre_walk6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(815486, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:214
void cu_ogre_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk6, 3);
	bool t0;
	// void() cu_ogre_walk6 =[ $walk6,  cu_ogre_walk7 ] {
	QCPP_STATE(14.0f, G->cu_ogre_walk7);
	// cu_ai_walk(5);
	qc::cu_ai_walk(5.0f);
	// if (random() < 0.1)
	t0 = qbi::random() < 0.100000001f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogdrag.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53625, "ogre/ogdrag.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_ogre.qc:219
void cu_ogre_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk7, 3);
	// void() cu_ogre_walk7 =[ $walk7,  cu_ogre_walk8 ] {cu_ai_walk(3);}
	QCPP_STATE(15.0f, G->cu_ogre_walk8);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(815503, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:220
void cu_ogre_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk8, 3);
	// void() cu_ogre_walk8 =[ $walk8,  cu_ogre_walk9 ] {cu_ai_walk(2);}
	QCPP_STATE(16.0f, G->cu_ogre_walk9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(815507, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:221
void cu_ogre_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk9, 3);
	// void() cu_ogre_walk9 =[ $walk9,  cu_ogre_walk10 ] {cu_ai_walk(3);}
	QCPP_STATE(17.0f, G->cu_ogre_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(815511, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:222
void cu_ogre_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk10, 3);
	// void() cu_ogre_walk10 =[ $walk10, cu_ogre_walk11 ] {cu_ai_walk(1);}
	QCPP_STATE(18.0f, G->cu_ogre_walk11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(815515, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:223
void cu_ogre_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk11, 3);
	// void() cu_ogre_walk11 =[ $walk11, cu_ogre_walk12 ] {cu_ai_walk(2);}
	QCPP_STATE(19.0f, G->cu_ogre_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(815519, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:224
void cu_ogre_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk12, 3);
	// void() cu_ogre_walk12 =[ $walk12, cu_ogre_walk13 ] {cu_ai_walk(3);}
	QCPP_STATE(20.0f, G->cu_ogre_walk13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(815523, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:225
void cu_ogre_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk13, 3);
	// void() cu_ogre_walk13 =[ $walk13, cu_ogre_walk14 ] {cu_ai_walk(3);}
	QCPP_STATE(21.0f, G->cu_ogre_walk14);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(815527, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:226
void cu_ogre_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk14, 3);
	// void() cu_ogre_walk14 =[ $walk14, cu_ogre_walk15 ] {cu_ai_walk(3);}
	QCPP_STATE(22.0f, G->cu_ogre_walk15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(815531, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:227
void cu_ogre_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk15, 3);
	// void() cu_ogre_walk15 =[ $walk15, cu_ogre_walk16 ] {cu_ai_walk(3);}
	QCPP_STATE(23.0f, G->cu_ogre_walk16);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(815535, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:228
void cu_ogre_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_walk16, 3);
	// void() cu_ogre_walk16 =[ $walk16, cu_ogre_walk1 ] {cu_ai_walk(4);}
	QCPP_STATE(24.0f, G->cu_ogre_walk1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(815539, 1, qct::cu_ai_walk);
}

// copper/cu_m_ogre.qc:230
void cu_ogre_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run1, 3);
	// void() cu_ogre_run1 =[ $run1,  cu_ogre_run2 ] {cu_ai_run(9);
	QCPP_STATE(25.0f, G->cu_ogre_run2);
	qc::cu_ai_run(9.0f);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random() < 0.200000003f && G->time > E(G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogidle2.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55579, "ogre/ogidle2.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_ogre.qc:234
void cu_ogre_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run2, 3);
	// void() cu_ogre_run2 =[ $run2,  cu_ogre_run3 ] {cu_ai_run(12);}
	QCPP_STATE(26.0f, G->cu_ogre_run3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(815560, 1, qct::cu_ai_run);
}

// copper/cu_m_ogre.qc:235
void cu_ogre_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run3, 3);
	// void() cu_ogre_run3 =[ $run3,  cu_ogre_run4 ] {cu_ai_run(8);}
	QCPP_STATE(27.0f, G->cu_ogre_run4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(815564, 1, qct::cu_ai_run);
}

// copper/cu_m_ogre.qc:236
void cu_ogre_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run4, 3);
	// void() cu_ogre_run4 =[ $run4,  cu_ogre_run5 ] {cu_ai_run(22);}
	QCPP_STATE(28.0f, G->cu_ogre_run5);
	F(OFS_PARM0) = 22.0f;
	QCPP_CALL(815568, 1, qct::cu_ai_run);
}

// copper/cu_m_ogre.qc:237
void cu_ogre_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run5, 3);
	// void() cu_ogre_run5 =[ $run5,  cu_ogre_run6 ] {cu_ai_run(16);}
	QCPP_STATE(29.0f, G->cu_ogre_run6);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(815572, 1, qct::cu_ai_run);
}

// copper/cu_m_ogre.qc:238
void cu_ogre_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run6, 3);
	// void() cu_ogre_run6 =[ $run6,  cu_ogre_run7 ] {cu_ai_run(4);}
	QCPP_STATE(30.0f, G->cu_ogre_run7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(815576, 1, qct::cu_ai_run);
}

// copper/cu_m_ogre.qc:239
void cu_ogre_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run7, 3);
	// void() cu_ogre_run7 =[ $run7,  cu_ogre_run8 ] {cu_ai_run(13);}
	QCPP_STATE(31.0f, G->cu_ogre_run8);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(815580, 1, qct::cu_ai_run);
}

// copper/cu_m_ogre.qc:240
void cu_ogre_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_run8, 3);
	// void() cu_ogre_run8 =[ $run8,  cu_ogre_run1 ] {cu_ai_run(24);}
	QCPP_STATE(32.0f, G->cu_ogre_run1);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(815584, 1, qct::cu_ai_run);
}

// copper/cu_m_ogre.qc:242
void cu_ogre_swing1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing1, 3);
	// void() cu_ogre_swing1 =[ $swing1,  cu_ogre_swing2 ] {cu_ai_charge(11);
	QCPP_STATE(33.0f, G->cu_ogre_swing2);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(815588, 1, qct::cu_ai_charge);
	// sound (self, cu_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, cu_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(55581, "ogre/ogsawatk.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(815594, 5, qct::sound);
	// }
}

// copper/cu_m_ogre.qc:245
void cu_ogre_swing2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing2, 3);
	// void() cu_ogre_swing2 =[ $swing2,  cu_ogre_swing3 ] {cu_ai_charge(1);  }
	QCPP_STATE(34.0f, G->cu_ogre_swing3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(815598, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:246
void cu_ogre_swing3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing3, 3);
	// void() cu_ogre_swing3 =[ $swing3,  cu_ogre_swing4 ] {cu_ai_charge(4);}
	QCPP_STATE(35.0f, G->cu_ogre_swing4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(815602, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:247
void cu_ogre_swing4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing4, 3);
	// void() cu_ogre_swing4 =[ $swing4,  cu_ogre_swing5 ] {cu_ai_charge(13);}
	QCPP_STATE(36.0f, G->cu_ogre_swing5);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(815606, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:248
void cu_ogre_swing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing5, 3);
	// void() cu_ogre_swing5 =[ $swing5,  cu_ogre_swing6 ] {cu_ai_charge(9); cu_chainsaw(0);}
	QCPP_STATE(37.0f, G->cu_ogre_swing6);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(815610, 1, qct::cu_ai_charge);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(815612, 1, qct::cu_chainsaw);
}

// copper/cu_m_ogre.qc:249
void cu_ogre_swing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing6, 3);
	// void() cu_ogre_swing6 =[ $swing6,  cu_ogre_swing7 ] {cu_chainsaw(200);}
	QCPP_STATE(38.0f, G->cu_ogre_swing7);
	F(OFS_PARM0) = 200.0f;
	QCPP_CALL(815616, 1, qct::cu_chainsaw);
}

// copper/cu_m_ogre.qc:250
void cu_ogre_swing7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing7, 3);
	// void() cu_ogre_swing7 =[ $swing7,  cu_ogre_swing8 ] {cu_chainsaw(0);}
	QCPP_STATE(39.0f, G->cu_ogre_swing8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(815620, 1, qct::cu_chainsaw);
}

// copper/cu_m_ogre.qc:251
void cu_ogre_swing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing8, 3);
	// void() cu_ogre_swing8 =[ $swing8,  cu_ogre_swing9 ] {cu_chainsaw(0);}
	QCPP_STATE(40.0f, G->cu_ogre_swing9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(815624, 1, qct::cu_chainsaw);
}

// copper/cu_m_ogre.qc:252
void cu_ogre_swing9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing9, 3);
	// void() cu_ogre_swing9 =[ $swing9,  cu_ogre_swing10 ] {cu_chainsaw(0);}
	QCPP_STATE(41.0f, G->cu_ogre_swing10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(815628, 1, qct::cu_chainsaw);
}

// copper/cu_m_ogre.qc:253
void cu_ogre_swing10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing10, 3);
	// void() cu_ogre_swing10 =[ $swing10,  cu_ogre_swing11 ] {cu_chainsaw(-200);}
	QCPP_STATE(42.0f, G->cu_ogre_swing11);
	F(OFS_PARM0) = -200.0f;
	QCPP_CALL(815632, 1, qct::cu_chainsaw);
}

// copper/cu_m_ogre.qc:254
void cu_ogre_swing11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing11, 3);
	// void() cu_ogre_swing11 =[ $swing11,  cu_ogre_swing12 ] {cu_chainsaw(0);}
	QCPP_STATE(43.0f, G->cu_ogre_swing12);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(815636, 1, qct::cu_chainsaw);
}

// copper/cu_m_ogre.qc:256
void cu_ogre_swing12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing12, 3);
	// void() cu_ogre_swing12 =[ $swing12,  cu_ogre_swing13 ] {cu_ai_charge(3);  }
	QCPP_STATE(44.0f, G->cu_ogre_swing13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(815640, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:257
void cu_ogre_swing13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing13, 3);
	// void() cu_ogre_swing13 =[ $swing13,  cu_ogre_swing14 ] {cu_ai_charge(8);}
	QCPP_STATE(45.0f, G->cu_ogre_swing14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(815644, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:258
void cu_ogre_swing14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_swing14, 3);
	// void() cu_ogre_swing14 =[ $swing14,  cu_ogre_run1 ] {cu_ai_charge(9);}
	QCPP_STATE(46.0f, G->cu_ogre_run1);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(815648, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:260
void cu_ogre_smash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash1, 3);
	// void() cu_ogre_smash1 =[ $smash1,  cu_ogre_smash2 ] {cu_ai_charge(6);
	QCPP_STATE(47.0f, G->cu_ogre_smash2);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(815652, 1, qct::cu_ai_charge);
	// sound (self, cu_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, cu_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(55581, "ogre/ogsawatk.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(815658, 5, qct::sound);
	// }
}

// copper/cu_m_ogre.qc:263
void cu_ogre_smash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash2, 3);
	// void() cu_ogre_smash2 =[ $smash2,  cu_ogre_smash3 ] {cu_ai_charge(0);}
	QCPP_STATE(48.0f, G->cu_ogre_smash3);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(815662, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:264
void cu_ogre_smash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash3, 3);
	// void() cu_ogre_smash3 =[ $smash3,  cu_ogre_smash4 ] {cu_ai_charge(0);  }
	QCPP_STATE(49.0f, G->cu_ogre_smash4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(815666, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:265
void cu_ogre_smash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash4, 3);
	// void() cu_ogre_smash4 =[ $smash4,  cu_ogre_smash5 ] {cu_ai_charge(1);}
	QCPP_STATE(50.0f, G->cu_ogre_smash5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(815670, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:266
void cu_ogre_smash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash5, 3);
	// void() cu_ogre_smash5 =[ $smash5,  cu_ogre_smash6 ] {cu_ai_charge(4);}
	QCPP_STATE(51.0f, G->cu_ogre_smash6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(815674, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:267
void cu_ogre_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash6, 3);
	// void() cu_ogre_smash6 =[ $smash6,  cu_ogre_smash7 ] {cu_ai_charge(4); cu_chainsaw(0);}
	QCPP_STATE(52.0f, G->cu_ogre_smash7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(815678, 1, qct::cu_ai_charge);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(815680, 1, qct::cu_chainsaw);
}

// copper/cu_m_ogre.qc:268
void cu_ogre_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash7, 3);
	// void() cu_ogre_smash7 =[ $smash7,  cu_ogre_smash8 ] {cu_ai_charge(4); cu_chainsaw(0);}
	QCPP_STATE(53.0f, G->cu_ogre_smash8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(815684, 1, qct::cu_ai_charge);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(815686, 1, qct::cu_chainsaw);
}

// copper/cu_m_ogre.qc:269
void cu_ogre_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash8, 3);
	// void() cu_ogre_smash8 =[ $smash8,  cu_ogre_smash9 ] {cu_ai_charge(10); cu_chainsaw(0);}
	QCPP_STATE(54.0f, G->cu_ogre_smash9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(815690, 1, qct::cu_ai_charge);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(815692, 1, qct::cu_chainsaw);
}

// copper/cu_m_ogre.qc:270
void cu_ogre_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash9, 3);
	// void() cu_ogre_smash9 =[ $smash9,  cu_ogre_smash10 ] {cu_ai_charge(13); cu_chainsaw(0);}
	QCPP_STATE(55.0f, G->cu_ogre_smash10);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(815696, 1, qct::cu_ai_charge);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(815698, 1, qct::cu_chainsaw);
}

// copper/cu_m_ogre.qc:271
void cu_ogre_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash10, 3);
	// void() cu_ogre_smash10 =[ $smash10,  cu_ogre_smash11 ] {cu_chainsaw(1);}
	QCPP_STATE(56.0f, G->cu_ogre_smash11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(815702, 1, qct::cu_chainsaw);
}

// copper/cu_m_ogre.qc:272
void cu_ogre_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash11, 3);
	float t0, t1;
	// void() cu_ogre_smash11 =[ $smash11,  cu_ogre_smash12 ] {cu_ai_charge(2); cu_chainsaw(0);
	QCPP_STATE(57.0f, G->cu_ogre_smash12);
	qc::cu_ai_charge(2.0f);
	qc::cu_chainsaw(0.0f);
	// self.nextthink = self.nextthink + random()*0.2;} // slight variation
	t0 = E(G->self)->nextthink;
	t1 = qbi::random() * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// copper/cu_m_ogre.qc:274
void cu_ogre_smash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash12, 3);
	// void() cu_ogre_smash12 =[ $smash12,  cu_ogre_smash13 ] {cu_ai_charge(0);  }
	QCPP_STATE(58.0f, G->cu_ogre_smash13);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(815718, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:275
void cu_ogre_smash13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash13, 3);
	// void() cu_ogre_smash13 =[ $smash13,  cu_ogre_smash14 ] {cu_ai_charge(4);}
	QCPP_STATE(59.0f, G->cu_ogre_smash14);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(815722, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:276
void cu_ogre_smash14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_smash14, 3);
	// void() cu_ogre_smash14 =[ $smash14,  cu_ogre_run1 ] {cu_ai_charge(12);}
	QCPP_STATE(60.0f, G->cu_ogre_run1);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(815726, 1, qct::cu_ai_charge);
}

// copper/cu_m_ogre.qc:278
void cu_ogre_nail1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail1, 2);
	// void() cu_ogre_nail1 =[ $shoot1,  cu_ogre_nail2 ] {cu_ai_face();}
	QCPP_STATE(61.0f, G->cu_ogre_nail2);
	QCPP_CALL(815729, 0, qct::cu_ai_face);
}

// copper/cu_m_ogre.qc:279
void cu_ogre_nail2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail2, 2);
	// void() cu_ogre_nail2 =[ $shoot2,  cu_ogre_nail3 ] {cu_ai_face();}
	QCPP_STATE(62.0f, G->cu_ogre_nail3);
	QCPP_CALL(815732, 0, qct::cu_ai_face);
}

// copper/cu_m_ogre.qc:280
void cu_ogre_nail3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail3, 2);
	// void() cu_ogre_nail3 =[ $shoot2,  cu_ogre_nail4 ] {cu_ai_face();}
	QCPP_STATE(62.0f, G->cu_ogre_nail4);
	QCPP_CALL(815735, 0, qct::cu_ai_face);
}

// copper/cu_m_ogre.qc:281
void cu_ogre_nail4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail4, 2);
	// void() cu_ogre_nail4 =[ $shoot3,  cu_ogre_nail5 ] {cu_ai_face(); cu_OgreFireGrenade();}
	QCPP_STATE(63.0f, G->cu_ogre_nail5);
	QCPP_CALL(815738, 0, qct::cu_ai_face);
	QCPP_CALL(815739, 0, qct::cu_OgreFireGrenade);
}

// copper/cu_m_ogre.qc:282
void cu_ogre_nail5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail5, 2);
	// void() cu_ogre_nail5 =[ $shoot4,  cu_ogre_nail6 ] {cu_ai_face(); cu_ai_check_refire(cu_ogre_nail6l);}
	QCPP_STATE(64.0f, G->cu_ogre_nail6);
	QCPP_CALL(815742, 0, qct::cu_ai_face);
	I(OFS_PARM0) = G->cu_ogre_nail6l.num ();
	QCPP_CALL(815744, 1, qct::cu_ai_check_refire);
}

// copper/cu_m_ogre.qc:283
void cu_ogre_nail6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail6, 2);
	// void() cu_ogre_nail6 =[ $shoot5,  cu_ogre_nail7 ] {cu_ai_face();}
	QCPP_STATE(65.0f, G->cu_ogre_nail7);
	QCPP_CALL(815747, 0, qct::cu_ai_face);
}

// copper/cu_m_ogre.qc:284
void cu_ogre_nail7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail7, 2);
	float t0;
	// void() cu_ogre_nail7 =[ $shoot6,  cu_ogre_run1 ] {
	QCPP_STATE(66.0f, G->cu_ogre_run1);
	// cu_ai_face();
	qc::cu_ai_face();
	// cu_ai_attack_finished (1 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::cu_ai_attack_finished(1.0f + t0);
	// }
}

// copper/cu_m_ogre.qc:288
void cu_ogre_nail6l ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_nail6l, 2);
	// void() cu_ogre_nail6l =[ $shoot6,  cu_ogre_nail2 ] {cu_ai_face();}
	QCPP_STATE(66.0f, G->cu_ogre_nail2);
	QCPP_CALL(815757, 0, qct::cu_ai_face);
}

// copper/cu_m_ogre.qc:299
float cu_OgreCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_OgreCheckAttack, 2);
	const Ent self = game::self ();
	float t0;
	// if (cu_enemy_range == cu_RANGE_MELEE && cu_z_overlap(self.enemy))
	t0 = G->cu_enemy_range == G->cVR_OffHand;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::cu_z_overlap(QI(self->enemy.bits ()));
	}
	if (t0 && F(OFS_RETURN))
	{
		// if (cu_CanDamage (self.enemy, self.origin))
		t0 = qc::cu_CanDamage(QI(self->enemy.bits ()), self->origin) != 0.0f;
		if (QI(t0))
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
	if (!QI(G->cu_enemy_vis))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_has_invis(self.enemy))
	t0 = qc::cu_has_invis(QI(self->enemy.bits ())) != 0.0f;
	if (QI(t0))
	{
		// if (random() < 0.2)
		t0 = qbi::random() < 0.200000003f;
		if (QI(t0))
		{
			// self.cu_attack_state = cu_AS_MELEE;
			self.set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return cu_TRUE;
			return G->TRUE_;
		}
		// if (!cu_CheckClearAttack()) return cu_FALSE;
	}
	t0 = qc::cu_CheckClearAttack();
	if (!QI(t0))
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
void cu_ogre_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_pain1, 3);
	// void() cu_ogre_pain1 =[ $pain1,  cu_ogre_pain2 ] {cu_PainFinished(1); }
	QCPP_STATE(67.0f, G->cu_ogre_pain2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(815807, 1, qct::cu_PainFinished);
}

// copper/cu_m_ogre.qc:341
void cu_ogre_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_pain2, 2);
	// void() cu_ogre_pain2 =[ $pain2,  cu_ogre_pain3 ] {}
	QCPP_STATE(68.0f, G->cu_ogre_pain3);
}

// copper/cu_m_ogre.qc:342
void cu_ogre_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_pain3, 2);
	// void() cu_ogre_pain3 =[ $pain3,  cu_ogre_pain4 ] {}
	QCPP_STATE(69.0f, G->cu_ogre_pain4);
}

// copper/cu_m_ogre.qc:343
void cu_ogre_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_pain4, 2);
	// void() cu_ogre_pain4 =[ $pain4,  cu_ogre_pain5 ] {}
	QCPP_STATE(70.0f, G->cu_ogre_pain5);
}

// copper/cu_m_ogre.qc:344
void cu_ogre_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_pain5, 2);
	// void() cu_ogre_pain5 =[ $pain5,  cu_ogre_run1 ] {}
	QCPP_STATE(71.0f, G->cu_ogre_run1);
}

// copper/cu_m_ogre.qc:346
void cu_ogre_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painb1, 3);
	// void() cu_ogre_painb1 =[ $painb1, cu_ogre_painb2 ] {cu_PainFinished(1); }
	QCPP_STATE(72.0f, G->cu_ogre_painb2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(815819, 1, qct::cu_PainFinished);
}

// copper/cu_m_ogre.qc:347
void cu_ogre_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painb2, 2);
	// void() cu_ogre_painb2 =[ $painb2, cu_ogre_painb3 ] {}
	QCPP_STATE(73.0f, G->cu_ogre_painb3);
}

// copper/cu_m_ogre.qc:348
void cu_ogre_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painb3, 2);
	// void() cu_ogre_painb3 =[ $painb3, cu_ogre_run1 ] {}
	QCPP_STATE(74.0f, G->cu_ogre_run1);
}

// copper/cu_m_ogre.qc:350
void cu_ogre_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painc1, 3);
	// void() cu_ogre_painc1 =[ $painc1, cu_ogre_painc2 ] { cu_PainFinished(1);}
	QCPP_STATE(75.0f, G->cu_ogre_painc2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(815827, 1, qct::cu_PainFinished);
}

// copper/cu_m_ogre.qc:351
void cu_ogre_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painc2, 2);
	// void() cu_ogre_painc2 =[ $painc2, cu_ogre_painc3 ] {}
	QCPP_STATE(76.0f, G->cu_ogre_painc3);
}

// copper/cu_m_ogre.qc:352
void cu_ogre_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painc3, 2);
	// void() cu_ogre_painc3 =[ $painc3, cu_ogre_painc4 ] {}
	QCPP_STATE(77.0f, G->cu_ogre_painc4);
}

// copper/cu_m_ogre.qc:353
void cu_ogre_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painc4, 2);
	// void() cu_ogre_painc4 =[ $painc4, cu_ogre_painc5 ] {}
	QCPP_STATE(78.0f, G->cu_ogre_painc5);
}

// copper/cu_m_ogre.qc:354
void cu_ogre_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painc5, 2);
	// void() cu_ogre_painc5 =[ $painc5, cu_ogre_painc6 ] {}
	QCPP_STATE(79.0f, G->cu_ogre_painc6);
}

// copper/cu_m_ogre.qc:355
void cu_ogre_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_painc6, 2);
	// void() cu_ogre_painc6 =[ $painc6, cu_ogre_run1 ] {}
	QCPP_STATE(80.0f, G->cu_ogre_run1);
}

// copper/cu_m_ogre.qc:357
void cu_ogre_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind1, 3);
	// void() cu_ogre_paind1 =[ $paind1, cu_ogre_paind2 ] { cu_PainFinished(2);}
	QCPP_STATE(81.0f, G->cu_ogre_paind2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(815841, 1, qct::cu_PainFinished);
}

// copper/cu_m_ogre.qc:358
void cu_ogre_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind2, 3);
	// void() cu_ogre_paind2 =[ $paind2, cu_ogre_paind3 ] {cu_ai_pain(10);}
	QCPP_STATE(82.0f, G->cu_ogre_paind3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(815845, 1, qct::cu_ai_pain);
}

// copper/cu_m_ogre.qc:359
void cu_ogre_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind3, 3);
	// void() cu_ogre_paind3 =[ $paind3, cu_ogre_paind4 ] {cu_ai_pain(9);}
	QCPP_STATE(83.0f, G->cu_ogre_paind4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(815849, 1, qct::cu_ai_pain);
}

// copper/cu_m_ogre.qc:360
void cu_ogre_paind4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind4, 3);
	// void() cu_ogre_paind4 =[ $paind4, cu_ogre_paind5 ] {cu_ai_pain(4);}
	QCPP_STATE(84.0f, G->cu_ogre_paind5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(815853, 1, qct::cu_ai_pain);
}

// copper/cu_m_ogre.qc:361
void cu_ogre_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind5, 2);
	// void() cu_ogre_paind5 =[ $paind5, cu_ogre_paind6 ] {}
	QCPP_STATE(85.0f, G->cu_ogre_paind6);
}

// copper/cu_m_ogre.qc:362
void cu_ogre_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind6, 2);
	// void() cu_ogre_paind6 =[ $paind6, cu_ogre_paind7 ] {}
	QCPP_STATE(86.0f, G->cu_ogre_paind7);
}

// copper/cu_m_ogre.qc:363
void cu_ogre_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind7, 2);
	// void() cu_ogre_paind7 =[ $paind7, cu_ogre_paind8 ] {}
	QCPP_STATE(87.0f, G->cu_ogre_paind8);
}

// copper/cu_m_ogre.qc:364
void cu_ogre_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind8, 2);
	// void() cu_ogre_paind8 =[ $paind8, cu_ogre_paind9 ] {}
	QCPP_STATE(88.0f, G->cu_ogre_paind9);
}

// copper/cu_m_ogre.qc:365
void cu_ogre_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind9, 2);
	// void() cu_ogre_paind9 =[ $paind9, cu_ogre_paind10] {}
	QCPP_STATE(89.0f, G->cu_ogre_paind10);
}

// copper/cu_m_ogre.qc:366
void cu_ogre_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind10, 2);
	// void() cu_ogre_paind10=[ $paind10, cu_ogre_paind11] {}
	QCPP_STATE(90.0f, G->cu_ogre_paind11);
}

// copper/cu_m_ogre.qc:367
void cu_ogre_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind11, 2);
	// void() cu_ogre_paind11=[ $paind11, cu_ogre_paind12] {}
	QCPP_STATE(91.0f, G->cu_ogre_paind12);
}

// copper/cu_m_ogre.qc:368
void cu_ogre_paind12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind12, 2);
	// void() cu_ogre_paind12=[ $paind12, cu_ogre_paind13] {}
	QCPP_STATE(92.0f, G->cu_ogre_paind13);
}

// copper/cu_m_ogre.qc:369
void cu_ogre_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind13, 2);
	// void() cu_ogre_paind13=[ $paind13, cu_ogre_paind14] {}
	QCPP_STATE(93.0f, G->cu_ogre_paind14);
}

// copper/cu_m_ogre.qc:370
void cu_ogre_paind14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind14, 2);
	// void() cu_ogre_paind14=[ $paind14, cu_ogre_paind15] {}
	QCPP_STATE(94.0f, G->cu_ogre_paind15);
}

// copper/cu_m_ogre.qc:371
void cu_ogre_paind15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind15, 2);
	// void() cu_ogre_paind15=[ $paind15, cu_ogre_paind16] {}
	QCPP_STATE(95.0f, G->cu_ogre_paind16);
}

// copper/cu_m_ogre.qc:372
void cu_ogre_paind16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paind16, 2);
	// void() cu_ogre_paind16=[ $paind16, cu_ogre_run1 ] {}
	QCPP_STATE(96.0f, G->cu_ogre_run1);
}

// copper/cu_m_ogre.qc:374
void cu_ogre_paine1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine1, 3);
	// void() cu_ogre_paine1 =[ $paine1, cu_ogre_paine2 ] {cu_PainFinished(2); }
	QCPP_STATE(97.0f, G->cu_ogre_paine2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(815881, 1, qct::cu_PainFinished);
}

// copper/cu_m_ogre.qc:375
void cu_ogre_paine2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine2, 3);
	// void() cu_ogre_paine2 =[ $paine2, cu_ogre_paine3 ] {cu_ai_pain(10);}
	QCPP_STATE(98.0f, G->cu_ogre_paine3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(815885, 1, qct::cu_ai_pain);
}

// copper/cu_m_ogre.qc:376
void cu_ogre_paine3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine3, 3);
	// void() cu_ogre_paine3 =[ $paine3, cu_ogre_paine4 ] {cu_ai_pain(9);}
	QCPP_STATE(99.0f, G->cu_ogre_paine4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(815889, 1, qct::cu_ai_pain);
}

// copper/cu_m_ogre.qc:377
void cu_ogre_paine4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine4, 3);
	// void() cu_ogre_paine4 =[ $paine4, cu_ogre_paine5 ] {cu_ai_pain(4);}
	QCPP_STATE(100.0f, G->cu_ogre_paine5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(815893, 1, qct::cu_ai_pain);
}

// copper/cu_m_ogre.qc:378
void cu_ogre_paine5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine5, 2);
	// void() cu_ogre_paine5 =[ $paine5, cu_ogre_paine6 ] {}
	QCPP_STATE(101.0f, G->cu_ogre_paine6);
}

// copper/cu_m_ogre.qc:379
void cu_ogre_paine6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine6, 2);
	// void() cu_ogre_paine6 =[ $paine6, cu_ogre_paine7 ] {}
	QCPP_STATE(102.0f, G->cu_ogre_paine7);
}

// copper/cu_m_ogre.qc:380
void cu_ogre_paine7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine7, 2);
	// void() cu_ogre_paine7 =[ $paine7, cu_ogre_paine8 ] {}
	QCPP_STATE(103.0f, G->cu_ogre_paine8);
}

// copper/cu_m_ogre.qc:381
void cu_ogre_paine8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine8, 2);
	// void() cu_ogre_paine8 =[ $paine8, cu_ogre_paine9 ] {}
	QCPP_STATE(104.0f, G->cu_ogre_paine9);
}

// copper/cu_m_ogre.qc:382
void cu_ogre_paine9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine9, 2);
	// void() cu_ogre_paine9 =[ $paine9, cu_ogre_paine10] {}
	QCPP_STATE(105.0f, G->cu_ogre_paine10);
}

// copper/cu_m_ogre.qc:383
void cu_ogre_paine10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine10, 2);
	// void() cu_ogre_paine10=[ $paine10, cu_ogre_paine11] {}
	QCPP_STATE(106.0f, G->cu_ogre_paine11);
}

// copper/cu_m_ogre.qc:384
void cu_ogre_paine11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine11, 2);
	// void() cu_ogre_paine11=[ $paine11, cu_ogre_paine12] {}
	QCPP_STATE(107.0f, G->cu_ogre_paine12);
}

// copper/cu_m_ogre.qc:385
void cu_ogre_paine12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine12, 2);
	// void() cu_ogre_paine12=[ $paine12, cu_ogre_paine13] {}
	QCPP_STATE(108.0f, G->cu_ogre_paine13);
}

// copper/cu_m_ogre.qc:386
void cu_ogre_paine13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine13, 2);
	// void() cu_ogre_paine13=[ $paine13, cu_ogre_paine14] {}
	QCPP_STATE(109.0f, G->cu_ogre_paine14);
}

// copper/cu_m_ogre.qc:387
void cu_ogre_paine14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine14, 2);
	// void() cu_ogre_paine14=[ $paine14, cu_ogre_paine15] {}
	QCPP_STATE(110.0f, G->cu_ogre_paine15);
}

// copper/cu_m_ogre.qc:388
void cu_ogre_paine15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_paine15, 2);
	// void() cu_ogre_paine15=[ $paine15, cu_ogre_run1 ] {}
	QCPP_STATE(111.0f, G->cu_ogre_run1);
}

// copper/cu_m_ogre.qc:392
void cu_ogre_pain (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_pain, 3);
	const Ent self = game::self ();
	float cu_r;
	// if (self.cu_pain_finished > time)
	if (self->cu_pain_finished > G->time)
	{
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "ogre/ogpain1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55580, "ogre/ogpain1.wav"), 1.0f, G->TRUE_);
	// cu_r = random();
	cu_r = qbi::random();
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// cu_r *= random(); // nightmare: make the long stuns rare
		cu_r = cu_r * qbi::random();
	}
	// if (cu_r < 0.25)
	if (cu_r < 0.25f)
	{
		// cu_ogre_painb1 (); // shortest
		qc::cu_ogre_painb1();
		// }
		return;
	}
	// else if (cu_r < 0.5)
	if (cu_r < 0.5f)
	{
		// cu_ogre_pain1 ();
		qc::cu_ogre_pain1();
		// }
		return;
	}
	// else if (cu_r < 0.75)
	if (cu_r < 0.75f)
	{
		// cu_ogre_painc1 ();
		qc::cu_ogre_painc1();
		// }
		return;
	}
	// else if (cu_r < 0.88)
	if (cu_r < 0.879999995f)
	{
		// cu_ogre_paine1 ();
		qc::cu_ogre_paine1();
		// }
		return;
	}
	// cu_ogre_paind1 (); // longest
	qc::cu_ogre_paind1();
	// }
}

// copper/cu_m_ogre.qc:416
void cu_ogre_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die1, 2);
	// void() cu_ogre_die1 =[ $death1, cu_ogre_die2 ] {}
	QCPP_STATE(112.0f, G->cu_ogre_die2);
}

// copper/cu_m_ogre.qc:417
void cu_ogre_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die2, 2);
	// void() cu_ogre_die2 =[ $death2, cu_ogre_die3 ] {}
	QCPP_STATE(113.0f, G->cu_ogre_die3);
}

// copper/cu_m_ogre.qc:418
void cu_ogre_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die3, 4);
	const Ent self = game::self ();
	// void() cu_ogre_die3 =[ $death3, cu_ogre_die4 ] {
	QCPP_STATE(114.0f, G->cu_ogre_die4);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// cu_ogre_dropammo();
	qc::cu_ogre_dropammo();
	// }
}

// copper/cu_m_ogre.qc:422
void cu_ogre_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die4, 2);
	// void() cu_ogre_die4 =[ $death4, cu_ogre_die5 ] {}
	QCPP_STATE(115.0f, G->cu_ogre_die5);
}

// copper/cu_m_ogre.qc:423
void cu_ogre_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die5, 2);
	// void() cu_ogre_die5 =[ $death5, cu_ogre_die6 ] {}
	QCPP_STATE(116.0f, G->cu_ogre_die6);
}

// copper/cu_m_ogre.qc:424
void cu_ogre_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die6, 2);
	// void() cu_ogre_die6 =[ $death6, cu_ogre_die7 ] {}
	QCPP_STATE(117.0f, G->cu_ogre_die7);
}

// copper/cu_m_ogre.qc:425
void cu_ogre_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die7, 2);
	// void() cu_ogre_die7 =[ $death7, cu_ogre_die8 ] {}
	QCPP_STATE(118.0f, G->cu_ogre_die8);
}

// copper/cu_m_ogre.qc:426
void cu_ogre_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die8, 2);
	// void() cu_ogre_die8 =[ $death8, cu_ogre_die9 ] {}
	QCPP_STATE(119.0f, G->cu_ogre_die9);
}

// copper/cu_m_ogre.qc:427
void cu_ogre_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die9, 2);
	// void() cu_ogre_die9 =[ $death9, cu_ogre_die10 ] {}
	QCPP_STATE(120.0f, G->cu_ogre_die10);
}

// copper/cu_m_ogre.qc:428
void cu_ogre_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die10, 2);
	// void() cu_ogre_die10 =[ $death10, cu_ogre_die11 ] {}
	QCPP_STATE(121.0f, G->cu_ogre_die11);
}

// copper/cu_m_ogre.qc:429
void cu_ogre_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die11, 2);
	// void() cu_ogre_die11 =[ $death11, cu_ogre_die12 ] {}
	QCPP_STATE(122.0f, G->cu_ogre_die12);
}

// copper/cu_m_ogre.qc:430
void cu_ogre_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die12, 2);
	// void() cu_ogre_die12 =[ $death12, cu_ogre_die13 ] {}
	QCPP_STATE(123.0f, G->cu_ogre_die13);
}

// copper/cu_m_ogre.qc:431
void cu_ogre_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die13, 2);
	// void() cu_ogre_die13 =[ $death13, cu_ogre_die14 ] {}
	QCPP_STATE(124.0f, G->cu_ogre_die14);
}

// copper/cu_m_ogre.qc:432
void cu_ogre_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die14, 2);
	// void() cu_ogre_die14 =[ $death14, cu_SUB_Null ] {}
	QCPP_STATE(125.0f, G->cu_SUB_Null);
}

// copper/cu_m_ogre.qc:434
void cu_ogre_bdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie1, 2);
	// void() cu_ogre_bdie1 =[ $bdeath1, cu_ogre_bdie2 ] {}
	QCPP_STATE(126.0f, G->cu_ogre_bdie2);
}

// copper/cu_m_ogre.qc:435
void cu_ogre_bdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie2, 3);
	// void() cu_ogre_bdie2 =[ $bdeath2, cu_ogre_bdie3 ] {cu_ai_forward(5);}
	QCPP_STATE(127.0f, G->cu_ogre_bdie3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(815986, 1, qct::cu_ai_forward);
}

// copper/cu_m_ogre.qc:436
void cu_ogre_bdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie3, 4);
	const Ent self = game::self ();
	// void() cu_ogre_bdie3 =[ $bdeath3, cu_ogre_bdie4 ] {
	QCPP_STATE(128.0f, G->cu_ogre_bdie4);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// cu_ogre_dropammo();
	qc::cu_ogre_dropammo();
	// }
}

// copper/cu_m_ogre.qc:440
void cu_ogre_bdie4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie4, 3);
	// void() cu_ogre_bdie4 =[ $bdeath4, cu_ogre_bdie5 ] {cu_ai_forward(1);}
	QCPP_STATE(129.0f, G->cu_ogre_bdie5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(815995, 1, qct::cu_ai_forward);
}

// copper/cu_m_ogre.qc:441
void cu_ogre_bdie5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie5, 3);
	// void() cu_ogre_bdie5 =[ $bdeath5, cu_ogre_bdie6 ] {cu_ai_forward(3);}
	QCPP_STATE(130.0f, G->cu_ogre_bdie6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(815999, 1, qct::cu_ai_forward);
}

// copper/cu_m_ogre.qc:442
void cu_ogre_bdie6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie6, 3);
	// void() cu_ogre_bdie6 =[ $bdeath6, cu_ogre_bdie7 ] {cu_ai_forward(7);}
	QCPP_STATE(131.0f, G->cu_ogre_bdie7);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(816003, 1, qct::cu_ai_forward);
}

// copper/cu_m_ogre.qc:443
void cu_ogre_bdie7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie7, 3);
	// void() cu_ogre_bdie7 =[ $bdeath7, cu_ogre_bdie8 ] {cu_ai_forward(25);}
	QCPP_STATE(132.0f, G->cu_ogre_bdie8);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(816007, 1, qct::cu_ai_forward);
}

// copper/cu_m_ogre.qc:444
void cu_ogre_bdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie8, 2);
	// void() cu_ogre_bdie8 =[ $bdeath8, cu_ogre_bdie9 ] {}
	QCPP_STATE(133.0f, G->cu_ogre_bdie9);
}

// copper/cu_m_ogre.qc:445
void cu_ogre_bdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie9, 2);
	// void() cu_ogre_bdie9 =[ $bdeath9, cu_ogre_bdie10 ] {}
	QCPP_STATE(134.0f, G->cu_ogre_bdie10);
}

// copper/cu_m_ogre.qc:446
void cu_ogre_bdie10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_bdie10, 2);
	// void() cu_ogre_bdie10 =[ $bdeath10, cu_SUB_Null ] {}
	QCPP_STATE(135.0f, G->cu_SUB_Null);
}

// copper/cu_m_ogre.qc:449
void cu_ogre_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ogre_die, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < -80)
	if (self->health < -80.0f)
	{
		// cu_Gib ("progs/h_ogre.mdl", self.health);
		qc::cu_Gib(QSTR(53709, "progs/h_ogre.mdl"), self->health);
		// cu_ogre_dropammo();
		qc::cu_ogre_dropammo();
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "ogre/ogdth.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55577, "ogre/ogdth.wav"), 1.0f, G->TRUE_);
	// if (random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// cu_ogre_die1 ();
		qc::cu_ogre_die1();
		// }
		return;
	}
	// cu_ogre_bdie1 ();
	qc::cu_ogre_bdie1();
	// }
}

// copper/cu_m_ogre.qc:467
void cu_ogre_melee ()
{
	const FnFrame frame (fnum::cu_ogre_melee, 1);
	bool t0;
	// if (random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (t0)
	{
		// cu_ogre_smash1 ();
		qc::cu_ogre_smash1();
		// }
		return;
	}
	// cu_ogre_swing1 ();
	qc::cu_ogre_swing1();
	// }
}

// copper/cu_m_ogre.qc:482
void cu_monster_ogre_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_ogre_spawn, 9);
	// self.classname = "monster_ogre";
	game::self ().set (&qfields::classname, game::Str (QSTR(53624, "monster_ogre")));
	// self.cu_type = "ogre";
	game::self ().set (&qfields::cu_type, game::Str (QSTR(55674, "ogre")));
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/ogre.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55360, "progs/ogre.mdl"));
	// setsize (self, cu_VEC_HULL2_MIN, '32 32 40');
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL2_MIN_, glm::vec3(32.0f, 32.0f, 40.0f));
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
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was destroyed by an Ogre";
		game::self ().set (&qfields::deathtype, game::Str (QSTR(76045, "was destroyed by an Ogre")));
	}
	// cu_walkmonster_start();
	qc::cu_walkmonster_start();
	// }
}

// copper/cu_m_ogre.qc:509
void cu_monster_ogre_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_ogre_spawner, 2);
	// void() cu_monster_ogre_spawner = {cu_mon_spawner_use(cu_monster_ogre_spawn);}
	I(OFS_PARM0) = G->cu_monster_ogre_spawn.num ();
	QCPP_CALL(816082, 1, qct::cu_mon_spawner_use);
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
	const FnFrame frame (fnum::cu_monster_ogre, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model ("progs/ogre.mdl");
	QBUILTIN(qb::precache_model, QSTR(55360, "progs/ogre.mdl"));
	// precache_model ("progs/h_ogre.mdl");
	QBUILTIN(qb::precache_model, QSTR(53709, "progs/h_ogre.mdl"));
	// precache_model ("progs/grenade.mdl");
	QBUILTIN(qb::precache_model, QSTR(54214, "progs/grenade.mdl"));
	// precache_sound ("ogre/ogdrag.wav");
	QBUILTIN(qb::precache_sound, QSTR(53625, "ogre/ogdrag.wav"));
	// precache_sound ("ogre/ogdth.wav");
	QBUILTIN(qb::precache_sound, QSTR(55577, "ogre/ogdth.wav"));
	// precache_sound ("ogre/ogidle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55578, "ogre/ogidle.wav"));
	// precache_sound ("ogre/ogidle2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55579, "ogre/ogidle2.wav"));
	// precache_sound ("ogre/ogpain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55580, "ogre/ogpain1.wav"));
	// precache_sound ("ogre/ogsawatk.wav");
	QBUILTIN(qb::precache_sound, QSTR(55581, "ogre/ogsawatk.wav"));
	// precache_sound ("ogre/ogwake.wav");
	QBUILTIN(qb::precache_sound, QSTR(53628, "ogre/ogwake.wav"));
	// self.health = 200;
	game::self ().set (&qfields::health, 200.0f);
	// setsize (self, cu_VEC_HULL2_MIN, '32 32 40');
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL2_MIN_, glm::vec3(32.0f, 32.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_ogre_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup(G->cu_monster_ogre_spawner.num ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster(1.0f);
	// cu_monster_ogre_spawn();
	qc::cu_monster_ogre_spawn();
	// }
}

// copper/cu_m_ogre.qc:561
void cu_monster_ogre_marksman ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_ogre_marksman, 1);
	// cu_monster_ogre ();
	QCPP_CALL(816132, 0, qct::cu_monster_ogre);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_OgreGrenadeExplode ()
{
	float *const qg = qcvm->globals;
	qc::cu_OgreGrenadeExplode ();
	QCPP_DONEG();
}
void cu_OgreGrenadeTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_OgreGrenadeTouch ();
	QCPP_DONEG();
}
void cu_OgreAimGrenade ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_OgreAimGrenade (QV(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void cu_OgreFireGrenade ()
{
	float *const qg = qcvm->globals;
	qc::cu_OgreFireGrenade ();
	QCPP_DONEG();
}
void cu_ogre_dropammo ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_dropammo ();
	QCPP_DONEG();
}
void cu_chainsaw ()
{
	float *const qg = qcvm->globals;
	qc::cu_chainsaw (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ogre_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_stand1 ();
	QCPP_DONEG();
}
void cu_ogre_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_stand2 ();
	QCPP_DONEG();
}
void cu_ogre_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_stand3 ();
	QCPP_DONEG();
}
void cu_ogre_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_stand4 ();
	QCPP_DONEG();
}
void cu_ogre_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_stand5 ();
	QCPP_DONEG();
}
void cu_ogre_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_stand6 ();
	QCPP_DONEG();
}
void cu_ogre_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_stand7 ();
	QCPP_DONEG();
}
void cu_ogre_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_stand8 ();
	QCPP_DONEG();
}
void cu_ogre_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_stand9 ();
	QCPP_DONEG();
}
void cu_ogre_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk1 ();
	QCPP_DONEG();
}
void cu_ogre_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk2 ();
	QCPP_DONEG();
}
void cu_ogre_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk3 ();
	QCPP_DONEG();
}
void cu_ogre_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk4 ();
	QCPP_DONEG();
}
void cu_ogre_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk5 ();
	QCPP_DONEG();
}
void cu_ogre_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk6 ();
	QCPP_DONEG();
}
void cu_ogre_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk7 ();
	QCPP_DONEG();
}
void cu_ogre_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk8 ();
	QCPP_DONEG();
}
void cu_ogre_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk9 ();
	QCPP_DONEG();
}
void cu_ogre_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk10 ();
	QCPP_DONEG();
}
void cu_ogre_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk11 ();
	QCPP_DONEG();
}
void cu_ogre_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk12 ();
	QCPP_DONEG();
}
void cu_ogre_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk13 ();
	QCPP_DONEG();
}
void cu_ogre_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk14 ();
	QCPP_DONEG();
}
void cu_ogre_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk15 ();
	QCPP_DONEG();
}
void cu_ogre_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_walk16 ();
	QCPP_DONEG();
}
void cu_ogre_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_run1 ();
	QCPP_DONEG();
}
void cu_ogre_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_run2 ();
	QCPP_DONEG();
}
void cu_ogre_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_run3 ();
	QCPP_DONEG();
}
void cu_ogre_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_run4 ();
	QCPP_DONEG();
}
void cu_ogre_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_run5 ();
	QCPP_DONEG();
}
void cu_ogre_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_run6 ();
	QCPP_DONEG();
}
void cu_ogre_run7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_run7 ();
	QCPP_DONEG();
}
void cu_ogre_run8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_run8 ();
	QCPP_DONEG();
}
void cu_ogre_swing1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing1 ();
	QCPP_DONEG();
}
void cu_ogre_swing2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing2 ();
	QCPP_DONEG();
}
void cu_ogre_swing3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing3 ();
	QCPP_DONEG();
}
void cu_ogre_swing4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing4 ();
	QCPP_DONEG();
}
void cu_ogre_swing5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing5 ();
	QCPP_DONEG();
}
void cu_ogre_swing6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing6 ();
	QCPP_DONEG();
}
void cu_ogre_swing7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing7 ();
	QCPP_DONEG();
}
void cu_ogre_swing8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing8 ();
	QCPP_DONEG();
}
void cu_ogre_swing9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing9 ();
	QCPP_DONEG();
}
void cu_ogre_swing10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing10 ();
	QCPP_DONEG();
}
void cu_ogre_swing11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing11 ();
	QCPP_DONEG();
}
void cu_ogre_swing12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing12 ();
	QCPP_DONEG();
}
void cu_ogre_swing13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing13 ();
	QCPP_DONEG();
}
void cu_ogre_swing14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_swing14 ();
	QCPP_DONEG();
}
void cu_ogre_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash1 ();
	QCPP_DONEG();
}
void cu_ogre_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash2 ();
	QCPP_DONEG();
}
void cu_ogre_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash3 ();
	QCPP_DONEG();
}
void cu_ogre_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash4 ();
	QCPP_DONEG();
}
void cu_ogre_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash5 ();
	QCPP_DONEG();
}
void cu_ogre_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash6 ();
	QCPP_DONEG();
}
void cu_ogre_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash7 ();
	QCPP_DONEG();
}
void cu_ogre_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash8 ();
	QCPP_DONEG();
}
void cu_ogre_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash9 ();
	QCPP_DONEG();
}
void cu_ogre_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash10 ();
	QCPP_DONEG();
}
void cu_ogre_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash11 ();
	QCPP_DONEG();
}
void cu_ogre_smash12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash12 ();
	QCPP_DONEG();
}
void cu_ogre_smash13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash13 ();
	QCPP_DONEG();
}
void cu_ogre_smash14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_smash14 ();
	QCPP_DONEG();
}
void cu_ogre_nail1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_nail1 ();
	QCPP_DONEG();
}
void cu_ogre_nail2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_nail2 ();
	QCPP_DONEG();
}
void cu_ogre_nail3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_nail3 ();
	QCPP_DONEG();
}
void cu_ogre_nail4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_nail4 ();
	QCPP_DONEG();
}
void cu_ogre_nail5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_nail5 ();
	QCPP_DONEG();
}
void cu_ogre_nail6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_nail6 ();
	QCPP_DONEG();
}
void cu_ogre_nail7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_nail7 ();
	QCPP_DONEG();
}
void cu_ogre_nail6l ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_nail6l ();
	QCPP_DONEG();
}
void cu_OgreCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_OgreCheckAttack ();
}
void cu_ogre_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_pain1 ();
	QCPP_DONEG();
}
void cu_ogre_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_pain2 ();
	QCPP_DONEG();
}
void cu_ogre_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_pain3 ();
	QCPP_DONEG();
}
void cu_ogre_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_pain4 ();
	QCPP_DONEG();
}
void cu_ogre_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_pain5 ();
	QCPP_DONEG();
}
void cu_ogre_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_painb1 ();
	QCPP_DONEG();
}
void cu_ogre_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_painb2 ();
	QCPP_DONEG();
}
void cu_ogre_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_painb3 ();
	QCPP_DONEG();
}
void cu_ogre_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_painc1 ();
	QCPP_DONEG();
}
void cu_ogre_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_painc2 ();
	QCPP_DONEG();
}
void cu_ogre_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_painc3 ();
	QCPP_DONEG();
}
void cu_ogre_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_painc4 ();
	QCPP_DONEG();
}
void cu_ogre_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_painc5 ();
	QCPP_DONEG();
}
void cu_ogre_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_painc6 ();
	QCPP_DONEG();
}
void cu_ogre_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind1 ();
	QCPP_DONEG();
}
void cu_ogre_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind2 ();
	QCPP_DONEG();
}
void cu_ogre_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind3 ();
	QCPP_DONEG();
}
void cu_ogre_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind4 ();
	QCPP_DONEG();
}
void cu_ogre_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind5 ();
	QCPP_DONEG();
}
void cu_ogre_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind6 ();
	QCPP_DONEG();
}
void cu_ogre_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind7 ();
	QCPP_DONEG();
}
void cu_ogre_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind8 ();
	QCPP_DONEG();
}
void cu_ogre_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind9 ();
	QCPP_DONEG();
}
void cu_ogre_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind10 ();
	QCPP_DONEG();
}
void cu_ogre_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind11 ();
	QCPP_DONEG();
}
void cu_ogre_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind12 ();
	QCPP_DONEG();
}
void cu_ogre_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind13 ();
	QCPP_DONEG();
}
void cu_ogre_paind14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind14 ();
	QCPP_DONEG();
}
void cu_ogre_paind15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind15 ();
	QCPP_DONEG();
}
void cu_ogre_paind16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paind16 ();
	QCPP_DONEG();
}
void cu_ogre_paine1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine1 ();
	QCPP_DONEG();
}
void cu_ogre_paine2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine2 ();
	QCPP_DONEG();
}
void cu_ogre_paine3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine3 ();
	QCPP_DONEG();
}
void cu_ogre_paine4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine4 ();
	QCPP_DONEG();
}
void cu_ogre_paine5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine5 ();
	QCPP_DONEG();
}
void cu_ogre_paine6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine6 ();
	QCPP_DONEG();
}
void cu_ogre_paine7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine7 ();
	QCPP_DONEG();
}
void cu_ogre_paine8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine8 ();
	QCPP_DONEG();
}
void cu_ogre_paine9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine9 ();
	QCPP_DONEG();
}
void cu_ogre_paine10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine10 ();
	QCPP_DONEG();
}
void cu_ogre_paine11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine11 ();
	QCPP_DONEG();
}
void cu_ogre_paine12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine12 ();
	QCPP_DONEG();
}
void cu_ogre_paine13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine13 ();
	QCPP_DONEG();
}
void cu_ogre_paine14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine14 ();
	QCPP_DONEG();
}
void cu_ogre_paine15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_paine15 ();
	QCPP_DONEG();
}
void cu_ogre_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_ogre_die1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die1 ();
	QCPP_DONEG();
}
void cu_ogre_die2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die2 ();
	QCPP_DONEG();
}
void cu_ogre_die3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die3 ();
	QCPP_DONEG();
}
void cu_ogre_die4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die4 ();
	QCPP_DONEG();
}
void cu_ogre_die5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die5 ();
	QCPP_DONEG();
}
void cu_ogre_die6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die6 ();
	QCPP_DONEG();
}
void cu_ogre_die7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die7 ();
	QCPP_DONEG();
}
void cu_ogre_die8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die8 ();
	QCPP_DONEG();
}
void cu_ogre_die9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die9 ();
	QCPP_DONEG();
}
void cu_ogre_die10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die10 ();
	QCPP_DONEG();
}
void cu_ogre_die11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die11 ();
	QCPP_DONEG();
}
void cu_ogre_die12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die12 ();
	QCPP_DONEG();
}
void cu_ogre_die13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die13 ();
	QCPP_DONEG();
}
void cu_ogre_die14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die14 ();
	QCPP_DONEG();
}
void cu_ogre_bdie1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_bdie1 ();
	QCPP_DONEG();
}
void cu_ogre_bdie2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_bdie2 ();
	QCPP_DONEG();
}
void cu_ogre_bdie3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_bdie3 ();
	QCPP_DONEG();
}
void cu_ogre_bdie4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_bdie4 ();
	QCPP_DONEG();
}
void cu_ogre_bdie5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_bdie5 ();
	QCPP_DONEG();
}
void cu_ogre_bdie6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_bdie6 ();
	QCPP_DONEG();
}
void cu_ogre_bdie7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_bdie7 ();
	QCPP_DONEG();
}
void cu_ogre_bdie8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_bdie8 ();
	QCPP_DONEG();
}
void cu_ogre_bdie9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_bdie9 ();
	QCPP_DONEG();
}
void cu_ogre_bdie10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_bdie10 ();
	QCPP_DONEG();
}
void cu_ogre_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_die ();
	QCPP_DONEG();
}
void cu_ogre_melee ()
{
	float *const qg = qcvm->globals;
	qc::cu_ogre_melee ();
	QCPP_DONEG();
}
void cu_monster_ogre_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_ogre_spawn ();
	QCPP_DONEG();
}
void cu_monster_ogre_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_ogre_spawner ();
	QCPP_DONEG();
}
void cu_monster_ogre ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_ogre ();
	QCPP_DONEG();
}
void cu_monster_ogre_marksman ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_ogre_marksman ();
	QCPP_DONEG();
}
} // namespace qct
