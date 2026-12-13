// cu_m_enforcer.cpp -- the game code of QuakeC's copper/cu_m_enforcer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
#include "decls/copper_cu_m_enforcer.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_enforcer.h"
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
constexpr int cu_enforcer_muzzle_org = 24288;
constexpr int cu_enforcer_clear_attack = 24289;
constexpr int cu_enforcer_check_attack = 24290;
constexpr int cu_enforcer_fire = 24291;
constexpr int cu_enf_stand1 = 24292;
constexpr int cu_enf_stand2 = 24293;
constexpr int cu_enf_stand3 = 24294;
constexpr int cu_enf_stand4 = 24295;
constexpr int cu_enf_stand5 = 24296;
constexpr int cu_enf_stand6 = 24297;
constexpr int cu_enf_stand7 = 24298;
constexpr int cu_enf_walk1 = 24299;
constexpr int cu_enf_walk2 = 24300;
constexpr int cu_enf_walk3 = 24301;
constexpr int cu_enf_walk4 = 24302;
constexpr int cu_enf_walk5 = 24303;
constexpr int cu_enf_walk6 = 24304;
constexpr int cu_enf_walk7 = 24305;
constexpr int cu_enf_walk8 = 24306;
constexpr int cu_enf_walk9 = 24307;
constexpr int cu_enf_walk10 = 24308;
constexpr int cu_enf_walk11 = 24309;
constexpr int cu_enf_walk12 = 24310;
constexpr int cu_enf_walk13 = 24311;
constexpr int cu_enf_walk14 = 24312;
constexpr int cu_enf_walk15 = 24313;
constexpr int cu_enf_walk16 = 24314;
constexpr int cu_enf_run1 = 24315;
constexpr int cu_enf_run2 = 24316;
constexpr int cu_enf_run3 = 24317;
constexpr int cu_enf_run4 = 24318;
constexpr int cu_enf_run5 = 24319;
constexpr int cu_enf_run6 = 24320;
constexpr int cu_enf_run7 = 24321;
constexpr int cu_enf_run8 = 24322;
constexpr int cu_enf_shouldbreak = 24323;
constexpr int cu_enf_atk1 = 24324;
constexpr int cu_enf_atk2 = 24325;
constexpr int cu_enf_atk3 = 24326;
constexpr int cu_enf_atk4 = 24327;
constexpr int cu_enf_atk5 = 24328;
constexpr int cu_enf_atk6 = 24329;
constexpr int cu_enf_atk7 = 24330;
constexpr int cu_enf_atk8 = 24331;
constexpr int cu_enf_atk9 = 24332;
constexpr int cu_enf_atk10 = 24333;
constexpr int cu_enf_atk7nm = 24334;
constexpr int cu_enf_atk8nm = 24335;
constexpr int cu_enf_paina1 = 24336;
constexpr int cu_enf_paina2 = 24337;
constexpr int cu_enf_paina3 = 24338;
constexpr int cu_enf_paina4 = 24339;
constexpr int cu_enf_painb1 = 24340;
constexpr int cu_enf_painb2 = 24341;
constexpr int cu_enf_painb3 = 24342;
constexpr int cu_enf_painb4 = 24343;
constexpr int cu_enf_painb5 = 24344;
constexpr int cu_enf_painc1 = 24345;
constexpr int cu_enf_painc2 = 24346;
constexpr int cu_enf_painc3 = 24347;
constexpr int cu_enf_painc4 = 24348;
constexpr int cu_enf_painc5 = 24349;
constexpr int cu_enf_painc6 = 24350;
constexpr int cu_enf_painc7 = 24351;
constexpr int cu_enf_painc8 = 24352;
constexpr int cu_enf_paind1 = 24353;
constexpr int cu_enf_paind2 = 24354;
constexpr int cu_enf_paind3 = 24355;
constexpr int cu_enf_paind4 = 24356;
constexpr int cu_enf_paind5 = 24357;
constexpr int cu_enf_paind6 = 24358;
constexpr int cu_enf_paind7 = 24359;
constexpr int cu_enf_paind8 = 24360;
constexpr int cu_enf_paind9 = 24361;
constexpr int cu_enf_paind10 = 24362;
constexpr int cu_enf_paind11 = 24363;
constexpr int cu_enf_paind12 = 24364;
constexpr int cu_enf_paind13 = 24365;
constexpr int cu_enf_paind14 = 24366;
constexpr int cu_enf_paind15 = 24367;
constexpr int cu_enf_paind16 = 24368;
constexpr int cu_enf_paind17 = 24369;
constexpr int cu_enf_paind18 = 24370;
constexpr int cu_enf_paind19 = 24371;
constexpr int cu_enf_pain = 24372;
constexpr int cu_enf_die1 = 24373;
constexpr int cu_enf_die2 = 24374;
constexpr int cu_enf_die3 = 24375;
constexpr int cu_enf_die4 = 24376;
constexpr int cu_enf_die5 = 24377;
constexpr int cu_enf_die6 = 24378;
constexpr int cu_enf_die7 = 24379;
constexpr int cu_enf_die8 = 24380;
constexpr int cu_enf_die9 = 24381;
constexpr int cu_enf_die10 = 24382;
constexpr int cu_enf_die11 = 24383;
constexpr int cu_enf_die12 = 24384;
constexpr int cu_enf_die13 = 24385;
constexpr int cu_enf_die14 = 24386;
constexpr int cu_enf_fdie1 = 24387;
constexpr int cu_enf_fdie2 = 24388;
constexpr int cu_enf_fdie3 = 24389;
constexpr int cu_enf_fdie4 = 24390;
constexpr int cu_enf_fdie5 = 24391;
constexpr int cu_enf_fdie6 = 24392;
constexpr int cu_enf_fdie7 = 24393;
constexpr int cu_enf_fdie8 = 24394;
constexpr int cu_enf_fdie9 = 24395;
constexpr int cu_enf_fdie10 = 24396;
constexpr int cu_enf_fdie11 = 24397;
constexpr int cu_enf_die = 24398;
constexpr int cu_monster_enforcer_spawn = 24399;
constexpr int cu_monster_enforcer_spawner = 24400;
constexpr int cu_monster_enforcer = 24401;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm enforcer_death1_wav {55588}; // "enforcer/death1.wav"
constexpr game::StrImm enforcer_enfire_wav {55589}; // "enforcer/enfire.wav"
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm enforcer_idle1_wav {55591}; // "enforcer/idle1.wav"
constexpr game::StrImm enforcer_pain1_wav {55592}; // "enforcer/pain1.wav"
constexpr game::StrImm enforcer_pain2_wav {55593}; // "enforcer/pain2.wav"
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm enforcer_sight2_wav {53648}; // "enforcer/sight2.wav"
constexpr game::StrImm enforcer_sight3_wav {53649}; // "enforcer/sight3.wav"
constexpr game::StrImm enforcer_sight4_wav {53650}; // "enforcer/sight4.wav"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm progs_enforcer_mdl {55470}; // "progs/enforcer.mdl"
constexpr game::StrImm progs_h_mega_mdl {53706}; // "progs/h_mega.mdl"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm was_blasted_by_an_enforcer {76135}; // "was blasted by an Enforcer"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_m_enforcer.qc:45
glm::vec3 cu_enforcer_muzzle_org (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enforcer_muzzle_org);
	glm::vec3 cu_vec, cu_right, v0;
	// cu_vec = normalize(cu_enemy_vispos() - self.origin);
	QSETV (OFS_RETURN, qc::cu_enemy_vispos (self));
	cu_vec = qbi::normalize (QV (OFS_RETURN) - self->origin);
	// cu_right = cu_CrossProduct(cu_vec, '0 0 1');
	cu_right = qc::cu_CrossProduct (cu_vec, glm::vec3 (0.0f, 0.0f, 1.0f));
	// return (self.origin + cu_vec * 24 + cu_right * 6 + '0 0 16');
	v0 = self->origin + (cu_vec * 24.0f);
	return (v0 + (cu_right * 6.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
}

// copper/cu_m_enforcer.qc:54
float cu_enforcer_clear_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enforcer_clear_attack);
	float t0;
	glm::vec3 cu_spot1, cu_spot2;
	// if (cu_has_invis(self.enemy)) return cu_TRUE; // blast away
	t0 = qc::cu_has_invis (self->enemy) != 0.0f;
	if (QI (t0))
	{
		return G->TRUE_;
	}
	// cu_spot1 = cu_enforcer_muzzle_org();
	cu_spot1 = qc::cu_enforcer_muzzle_org (self);
	// cu_spot2 = cu_enemy_vispos() + self.enemy.view_ofs;
	QSETV (OFS_RETURN, qc::cu_enemy_vispos (self));
	cu_spot2 = QV (OFS_RETURN) + E (self->enemy)->view_ofs;
	// cu_traceline2(cu_spot1, cu_spot2, self, cu_TRACE_WATER);
	qc::cu_traceline2 (cu_spot1, cu_spot2, self, G->VR_ATT_DAGGER_);
	// if (trace_inopen && trace_inwater) return cu_FALSE; // sight line crossed contents
	if (G->trace_inopen && G->trace_inwater)
	{
		return 0.0f;
	}
	// if (trace_ent != self.enemy) return cu_FALSE;   // don't have a clear shot
	if (G->trace_ent != self->enemy)
	{
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_m_enforcer.qc:70
float cu_enforcer_check_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enforcer_check_attack);
	float cu_chance, t0;
	// if (time < self.cu_attack_finished) return cu_FALSE;
	if (G->time < self->cu_attack_finished)
	{
		return 0.0f;
	}
	// if (cu_enemy_range >= cu_RANGE_FAR) return cu_FALSE;
	if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return 0.0f;
	}
	// if (!cu_enforcer_clear_attack()) return cu_FALSE;
	t0 = qc::cu_enforcer_clear_attack (self);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if (cu_enemy_range == cu_RANGE_MELEE)
	if (G->cu_enemy_range == G->cVR_OffHand)
	{
		// cu_chance = 0.9;
		cu_chance = 0.899999976f;
		// self.cu_attack_finished = 0;
		self.set (&qfields::cu_attack_finished, 0.0f);
		// else if (cu_enemy_range == cu_RANGE_NEAR)
	}
	else if (G->cu_enemy_range == G->TRUE_)
	{
		// cu_chance = 0.4;
		cu_chance = 0.400000006f;
		// else if (cu_enemy_range == cu_RANGE_MID)
	}
	else if (G->cu_enemy_range == G->VR_ATT_DAGGER_)
	{
		// cu_chance = 0.2;
		cu_chance = 0.200000003f;
		// else
		// cu_chance = 0;
	}
	else
	{
		cu_chance = 0.0f;
		// if (random() < cu_chance)
	}
	t0 = qbi::random () < cu_chance;
	if (QI (t0))
	{
		// self.cu_attack_state = cu_AS_MISSILE;
		self.set (&qfields::cu_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// cu_ai_attack_finished (2*random());
		qc::cu_ai_attack_finished (self, 2.0f * qbi::random ());
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_enforcer.qc:100
void cu_enforcer_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enforcer_fire);
	float t2;
	glm::vec3 cu_org, cu_vec, v0;
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, cu_CHAN_WEAPON, "enforcer/enfire.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::enforcer_enfire_wav, 1.0f, G->TRUE_);
	// cu_org = cu_enforcer_muzzle_org();
	cu_org = qc::cu_enforcer_muzzle_org (self);
	// cu_vec = normalize(cu_enemy_vispos() - cu_org + cu_enemy_aim_vertical());
	v0 = qc::cu_enemy_vispos (self) - cu_org;
	cu_vec = qbi::normalize (v0 + qc::cu_enemy_aim_vertical (self));
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// if (cu_angledif(self.ideal_yaw, self.angles_y) > 80) // no ass lasers
	t2 = qc::cu_angledif (self->ideal_yaw, self->angles.y) > 80.0f;
	if (QI (t2))
	{
		// cu_vec_x = v_forward_x;
		cu_vec.x = G->v_forward.x;
		// cu_vec_y = v_forward_y;
		cu_vec.y = G->v_forward.y;
		// cu_vec = normalize(cu_vec);
		cu_vec = qbi::normalize (cu_vec);
	}
	// cu_launch_laser(cu_org, cu_vec * 600);
	qc::cu_launch_laser (self, cu_org, cu_vec * projectile::rifleSpeed);
	// }
}

// copper/cu_m_enforcer.qc:122
void cu_enf_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_stand1);
	// void() cu_enf_stand1 =[ $stand1, cu_enf_stand2 ] {cu_ai_stand();}
	game::self ().state (0.0f, G->cu_enf_stand2);
	qc::cu_ai_stand ();
}

// copper/cu_m_enforcer.qc:123
void cu_enf_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_stand2);
	// void() cu_enf_stand2 =[ $stand2, cu_enf_stand3 ] {cu_ai_stand();}
	game::self ().state (1.0f, G->cu_enf_stand3);
	qc::cu_ai_stand ();
}

// copper/cu_m_enforcer.qc:124
void cu_enf_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_stand3);
	// void() cu_enf_stand3 =[ $stand3, cu_enf_stand4 ] {cu_ai_stand();}
	game::self ().state (2.0f, G->cu_enf_stand4);
	qc::cu_ai_stand ();
}

// copper/cu_m_enforcer.qc:125
void cu_enf_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_stand4);
	// void() cu_enf_stand4 =[ $stand4, cu_enf_stand5 ] {cu_ai_stand();}
	game::self ().state (3.0f, G->cu_enf_stand5);
	qc::cu_ai_stand ();
}

// copper/cu_m_enforcer.qc:126
void cu_enf_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_stand5);
	// void() cu_enf_stand5 =[ $stand5, cu_enf_stand6 ] {cu_ai_stand();}
	game::self ().state (4.0f, G->cu_enf_stand6);
	qc::cu_ai_stand ();
}

// copper/cu_m_enforcer.qc:127
void cu_enf_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_stand6);
	// void() cu_enf_stand6 =[ $stand6, cu_enf_stand7 ] {cu_ai_stand();}
	game::self ().state (5.0f, G->cu_enf_stand7);
	qc::cu_ai_stand ();
}

// copper/cu_m_enforcer.qc:128
void cu_enf_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_stand7);
	// void() cu_enf_stand7 =[ $stand7, cu_enf_stand1 ] {cu_ai_stand();}
	game::self ().state (6.0f, G->cu_enf_stand1);
	qc::cu_ai_stand ();
}

// copper/cu_m_enforcer.qc:130
void cu_enf_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk1);
	bool t0;
	// void() cu_enf_walk1 =[ $walk1 , cu_enf_walk2 ] {
	game::self ().state (7.0f, G->cu_enf_walk2);
	// if (random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "enforcer/idle1.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::enforcer_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_walk(2);}
	qc::cu_ai_walk (2.0f);
}

// copper/cu_m_enforcer.qc:134
void cu_enf_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk2);
	// void() cu_enf_walk2 =[ $walk2 , cu_enf_walk3 ] {cu_ai_walk(4);}
	game::self ().state (8.0f, G->cu_enf_walk3);
	qc::cu_ai_walk (4.0f);
}

// copper/cu_m_enforcer.qc:135
void cu_enf_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk3);
	// void() cu_enf_walk3 =[ $walk3 , cu_enf_walk4 ] {cu_ai_walk(4);}
	game::self ().state (9.0f, G->cu_enf_walk4);
	qc::cu_ai_walk (4.0f);
}

// copper/cu_m_enforcer.qc:136
void cu_enf_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk4);
	// void() cu_enf_walk4 =[ $walk4 , cu_enf_walk5 ] {cu_ai_walk(3);}
	game::self ().state (10.0f, G->cu_enf_walk5);
	qc::cu_ai_walk (3.0f);
}

// copper/cu_m_enforcer.qc:137
void cu_enf_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk5);
	// void() cu_enf_walk5 =[ $walk5 , cu_enf_walk6 ] {cu_ai_walk(1);}
	game::self ().state (11.0f, G->cu_enf_walk6);
	qc::cu_ai_walk (1.0f);
}

// copper/cu_m_enforcer.qc:138
void cu_enf_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk6);
	// void() cu_enf_walk6 =[ $walk6 , cu_enf_walk7 ] {cu_ai_walk(2);}
	game::self ().state (12.0f, G->cu_enf_walk7);
	qc::cu_ai_walk (2.0f);
}

// copper/cu_m_enforcer.qc:139
void cu_enf_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk7);
	// void() cu_enf_walk7 =[ $walk7 , cu_enf_walk8 ] {cu_ai_walk(2);}
	game::self ().state (13.0f, G->cu_enf_walk8);
	qc::cu_ai_walk (2.0f);
}

// copper/cu_m_enforcer.qc:140
void cu_enf_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk8);
	// void() cu_enf_walk8 =[ $walk8 , cu_enf_walk9 ] {cu_ai_walk(1);}
	game::self ().state (14.0f, G->cu_enf_walk9);
	qc::cu_ai_walk (1.0f);
}

// copper/cu_m_enforcer.qc:141
void cu_enf_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk9);
	// void() cu_enf_walk9 =[ $walk9 , cu_enf_walk10 ] {cu_ai_walk(2);}
	game::self ().state (15.0f, G->cu_enf_walk10);
	qc::cu_ai_walk (2.0f);
}

// copper/cu_m_enforcer.qc:142
void cu_enf_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk10);
	// void() cu_enf_walk10 =[ $walk10, cu_enf_walk11 ] {cu_ai_walk(4);}
	game::self ().state (16.0f, G->cu_enf_walk11);
	qc::cu_ai_walk (4.0f);
}

// copper/cu_m_enforcer.qc:143
void cu_enf_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk11);
	// void() cu_enf_walk11 =[ $walk11, cu_enf_walk12 ] {cu_ai_walk(4);}
	game::self ().state (17.0f, G->cu_enf_walk12);
	qc::cu_ai_walk (4.0f);
}

// copper/cu_m_enforcer.qc:144
void cu_enf_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk12);
	// void() cu_enf_walk12 =[ $walk12, cu_enf_walk13 ] {cu_ai_walk(1);}
	game::self ().state (18.0f, G->cu_enf_walk13);
	qc::cu_ai_walk (1.0f);
}

// copper/cu_m_enforcer.qc:145
void cu_enf_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk13);
	// void() cu_enf_walk13 =[ $walk13, cu_enf_walk14 ] {cu_ai_walk(2);}
	game::self ().state (19.0f, G->cu_enf_walk14);
	qc::cu_ai_walk (2.0f);
}

// copper/cu_m_enforcer.qc:146
void cu_enf_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk14);
	// void() cu_enf_walk14 =[ $walk14, cu_enf_walk15 ] {cu_ai_walk(3);}
	game::self ().state (20.0f, G->cu_enf_walk15);
	qc::cu_ai_walk (3.0f);
}

// copper/cu_m_enforcer.qc:147
void cu_enf_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk15);
	// void() cu_enf_walk15 =[ $walk15, cu_enf_walk16 ] {cu_ai_walk(4);}
	game::self ().state (21.0f, G->cu_enf_walk16);
	qc::cu_ai_walk (4.0f);
}

// copper/cu_m_enforcer.qc:148
void cu_enf_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_walk16);
	// void() cu_enf_walk16 =[ $walk16, cu_enf_walk1 ] {cu_ai_walk(2);}
	game::self ().state (22.0f, G->cu_enf_walk1);
	qc::cu_ai_walk (2.0f);
}

// copper/cu_m_enforcer.qc:150
void cu_enf_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_run1);
	// void() cu_enf_run1 =[ $run1  , cu_enf_run2 ] {
	game::self ().state (23.0f, G->cu_enf_run2);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random () < 0.200000003f && G->time > E (G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "enforcer/idle1.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::enforcer_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// self.yaw_speed = 20;
	game::self ().set (&qfields::yaw_speed, 20.0f);
	// cu_ai_run(18);
	qc::cu_ai_run (18.0f);
	// }
}

// copper/cu_m_enforcer.qc:156
void cu_enf_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_run2);
	// void() cu_enf_run2 =[ $run2  , cu_enf_run3 ] {cu_ai_run(14);}
	game::self ().state (24.0f, G->cu_enf_run3);
	qc::cu_ai_run (14.0f);
}

// copper/cu_m_enforcer.qc:157
void cu_enf_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_run3);
	// void() cu_enf_run3 =[ $run3  , cu_enf_run4 ] {cu_ai_run(7);}
	game::self ().state (25.0f, G->cu_enf_run4);
	qc::cu_ai_run (7.0f);
}

// copper/cu_m_enforcer.qc:158
void cu_enf_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_run4);
	// void() cu_enf_run4 =[ $run4  , cu_enf_run5 ] {cu_ai_run(12);}
	game::self ().state (26.0f, G->cu_enf_run5);
	qc::cu_ai_run (12.0f);
}

// copper/cu_m_enforcer.qc:159
void cu_enf_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_run5);
	// void() cu_enf_run5 =[ $run5  , cu_enf_run6 ] {cu_ai_run(14);}
	game::self ().state (27.0f, G->cu_enf_run6);
	qc::cu_ai_run (14.0f);
}

// copper/cu_m_enforcer.qc:160
void cu_enf_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_run6);
	// void() cu_enf_run6 =[ $run6  , cu_enf_run7 ] {cu_ai_run(14);}
	game::self ().state (28.0f, G->cu_enf_run7);
	qc::cu_ai_run (14.0f);
}

// copper/cu_m_enforcer.qc:161
void cu_enf_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_run7);
	// void() cu_enf_run7 =[ $run7  , cu_enf_run8 ] {cu_ai_run(7);}
	game::self ().state (29.0f, G->cu_enf_run8);
	qc::cu_ai_run (7.0f);
}

// copper/cu_m_enforcer.qc:162
void cu_enf_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_run8);
	// void() cu_enf_run8 =[ $run8  , cu_enf_run1 ] {cu_ai_run(11);}
	game::self ().state (30.0f, G->cu_enf_run1);
	qc::cu_ai_run (11.0f);
}

// copper/cu_m_enforcer.qc:165
float cu_enf_shouldbreak (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_shouldbreak);
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// if (!cu_alive(self.enemy) || self.enemy.cu_customflags & cu_CFL_LIMBO )
	t0 = !qc::cu_alive (self->enemy);
	if (!QI (t0))
	{
		t1 = QI ((float)((int)E (self->enemy)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
	}
	if (t0 || QF (t1))
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_enemy_range = cu_range(self.enemy);
	G->cu_enemy_range = qc::cu_range (self, self->enemy);
	// if (cu_enemy_range >= cu_RANGE_TOOFAR)
	if (G->cu_enemy_range >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (cu_angledif(self.ideal_yaw, self.angles_y) > 80) // player got behind us
	t0 = qc::cu_angledif (self->ideal_yaw, self->angles.y) > 80.0f;
	if (QI (t0))
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if ((cu_has_invis(self.enemy) || cu_enemy_range >= cu_RANGE_FAR) && random() > 0.80)
	t0 = qc::cu_has_invis (self->enemy);
	t1 = QI (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t0 = t0 || QF (t1);
	if (QI (t0))
	{
		t1 = QI (qbi::random () > 0.800000012f);
	}
	if (t0 && QF (t1))
	{
		// cu_ai_attack_finished(0.25 + random());
		qc::cu_ai_attack_finished (self, 0.25f + qbi::random ());
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (!cu_enforcer_clear_attack())
	t0 = qc::cu_enforcer_clear_attack (self);
	if (!QI (t0))
	{
		// cu_ai_attack_finished(1 + random());
		qc::cu_ai_attack_finished (self, 1.0f + qbi::random ());
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_enforcer.qc:191
void cu_enf_atk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_atk1);
	// void() cu_enf_atk1 =[ $attack1, cu_enf_atk2 ] {self.yaw_speed = 30; cu_ai_face();}
	self.state (31.0f, G->cu_enf_atk2);
	self.set (&qfields::yaw_speed, 30.0f);
	qc::cu_ai_face (self);
}

// copper/cu_m_enforcer.qc:192
void cu_enf_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_atk2);
	// void() cu_enf_atk2 =[ $attack2, cu_enf_atk3 ] {cu_ai_face();}
	self.state (32.0f, G->cu_enf_atk3);
	qc::cu_ai_face (self);
}

// copper/cu_m_enforcer.qc:193
void cu_enf_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_atk3);
	// void() cu_enf_atk3 =[ $attack3, cu_enf_atk4 ] {cu_ai_face();}
	self.state (33.0f, G->cu_enf_atk4);
	qc::cu_ai_face (self);
}

// copper/cu_m_enforcer.qc:194
void cu_enf_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_atk4);
	// void() cu_enf_atk4 =[ $attack4, cu_enf_atk5 ] {cu_ai_face();}
	self.state (34.0f, G->cu_enf_atk5);
	qc::cu_ai_face (self);
}

// copper/cu_m_enforcer.qc:195
void cu_enf_atk5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_atk5);
	// void() cu_enf_atk5 =[ $attack5, cu_enf_atk6 ] {cu_ai_face();}
	self.state (35.0f, G->cu_enf_atk6);
	qc::cu_ai_face (self);
}

// copper/cu_m_enforcer.qc:196
void cu_enf_atk6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_atk6);
	// void() cu_enf_atk6 =[ $attack6, cu_enf_atk7 ] {cu_enforcer_fire(); if (cu_skill==3) {cu_ai_face(); self.nextthink = time + 0.08; self.think = cu_enf_atk7nm;} }
	self.state (36.0f, G->cu_enf_atk7);
	qc::cu_enforcer_fire (self);
	if (G->cu_skill == 3.0f)
	{
		qc::cu_ai_face (self);
		self.set (&qfields::nextthink, G->time + 0.0799999982f);
		self.set (&qfields::think, G->cu_enf_atk7nm);
	}
}

// copper/cu_m_enforcer.qc:197
void cu_enf_atk7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_atk7);
	// void() cu_enf_atk7 =[ $attack7, cu_enf_atk8 ] {cu_ai_face(); }
	self.state (37.0f, G->cu_enf_atk8);
	qc::cu_ai_face (self);
}

// copper/cu_m_enforcer.qc:198
void cu_enf_atk8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_atk8);
	// void() cu_enf_atk8 =[ $attack8, cu_enf_atk9 ] {cu_ai_face(); }
	self.state (38.0f, G->cu_enf_atk9);
	qc::cu_ai_face (self);
}

// copper/cu_m_enforcer.qc:199
void cu_enf_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_atk9);
	float t0;
	// void() cu_enf_atk9 =[ $attack9, cu_enf_atk10 ] {cu_ai_face(); if (!cu_enf_shouldbreak()) self.think = cu_enf_atk6; }
	self.state (39.0f, G->cu_enf_atk10);
	qc::cu_ai_face (self);
	t0 = qc::cu_enf_shouldbreak (self);
	if (!QI (t0))
	{
		self.set (&qfields::think, G->cu_enf_atk6);
	}
}

// copper/cu_m_enforcer.qc:200
void cu_enf_atk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_atk10);
	// void() cu_enf_atk10 =[ $attack10, cu_enf_run1 ] {self.yaw_speed = 20; cu_ai_face();}
	self.state (40.0f, G->cu_enf_run1);
	self.set (&qfields::yaw_speed, 20.0f);
	qc::cu_ai_face (self);
}

// copper/cu_m_enforcer.qc:202
void cu_enf_atk7nm (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_atk7nm);
	// void() cu_enf_atk7nm =[ $attack7, cu_enf_atk8nm ] {cu_ai_face(); self.nextthink = time + 0.08;}
	self.state (37.0f, G->cu_enf_atk8nm);
	qc::cu_ai_face (self);
	self.set (&qfields::nextthink, G->time + 0.0799999982f);
}

// copper/cu_m_enforcer.qc:203
void cu_enf_atk8nm (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_atk8nm);
	// void() cu_enf_atk8nm =[ $attack6, cu_enf_atk7 ] {cu_ai_face(); cu_enforcer_fire(); }
	self.state (36.0f, G->cu_enf_atk7);
	qc::cu_ai_face (self);
	qc::cu_enforcer_fire (self);
}

// copper/cu_m_enforcer.qc:205
void cu_enf_paina1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paina1);
	// void() cu_enf_paina1 =[ $paina1, cu_enf_paina2 ] {cu_PainFinished(1);}
	self.state (66.0f, G->cu_enf_paina2);
	qc::cu_PainFinished (self, 1.0f);
}

// copper/cu_m_enforcer.qc:206
void cu_enf_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paina2);
	// void() cu_enf_paina2 =[ $paina2, cu_enf_paina3 ] {}
	game::self ().state (67.0f, G->cu_enf_paina3);
}

// copper/cu_m_enforcer.qc:207
void cu_enf_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paina3);
	// void() cu_enf_paina3 =[ $paina3, cu_enf_paina4 ] {}
	game::self ().state (68.0f, G->cu_enf_paina4);
}

// copper/cu_m_enforcer.qc:208
void cu_enf_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paina4);
	// void() cu_enf_paina4 =[ $paina4, cu_enf_run1 ] {}
	game::self ().state (69.0f, G->cu_enf_run1);
}

// copper/cu_m_enforcer.qc:210
void cu_enf_painb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painb1);
	// void() cu_enf_painb1 =[ $painb1, cu_enf_painb2 ] {cu_PainFinished(1);}
	self.state (70.0f, G->cu_enf_painb2);
	qc::cu_PainFinished (self, 1.0f);
}

// copper/cu_m_enforcer.qc:211
void cu_enf_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painb2);
	// void() cu_enf_painb2 =[ $painb2, cu_enf_painb3 ] {}
	game::self ().state (71.0f, G->cu_enf_painb3);
}

// copper/cu_m_enforcer.qc:212
void cu_enf_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painb3);
	// void() cu_enf_painb3 =[ $painb3, cu_enf_painb4 ] {}
	game::self ().state (72.0f, G->cu_enf_painb4);
}

// copper/cu_m_enforcer.qc:213
void cu_enf_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painb4);
	// void() cu_enf_painb4 =[ $painb4, cu_enf_painb5 ] {}
	game::self ().state (73.0f, G->cu_enf_painb5);
}

// copper/cu_m_enforcer.qc:214
void cu_enf_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painb5);
	// void() cu_enf_painb5 =[ $painb5, cu_enf_run1 ] {}
	game::self ().state (74.0f, G->cu_enf_run1);
}

// copper/cu_m_enforcer.qc:216
void cu_enf_painc1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painc1);
	// void() cu_enf_painc1 =[ $painc1, cu_enf_painc2 ] {cu_PainFinished(1);}
	self.state (75.0f, G->cu_enf_painc2);
	qc::cu_PainFinished (self, 1.0f);
}

// copper/cu_m_enforcer.qc:217
void cu_enf_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painc2);
	// void() cu_enf_painc2 =[ $painc2, cu_enf_painc3 ] {}
	game::self ().state (76.0f, G->cu_enf_painc3);
}

// copper/cu_m_enforcer.qc:218
void cu_enf_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painc3);
	// void() cu_enf_painc3 =[ $painc3, cu_enf_painc4 ] {}
	game::self ().state (77.0f, G->cu_enf_painc4);
}

// copper/cu_m_enforcer.qc:219
void cu_enf_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painc4);
	// void() cu_enf_painc4 =[ $painc4, cu_enf_painc5 ] {}
	game::self ().state (78.0f, G->cu_enf_painc5);
}

// copper/cu_m_enforcer.qc:220
void cu_enf_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painc5);
	// void() cu_enf_painc5 =[ $painc5, cu_enf_painc6 ] {}
	game::self ().state (79.0f, G->cu_enf_painc6);
}

// copper/cu_m_enforcer.qc:221
void cu_enf_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painc6);
	// void() cu_enf_painc6 =[ $painc6, cu_enf_painc7 ] {}
	game::self ().state (80.0f, G->cu_enf_painc7);
}

// copper/cu_m_enforcer.qc:222
void cu_enf_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painc7);
	// void() cu_enf_painc7 =[ $painc7, cu_enf_painc8 ] {}
	game::self ().state (81.0f, G->cu_enf_painc8);
}

// copper/cu_m_enforcer.qc:223
void cu_enf_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_painc8);
	// void() cu_enf_painc8 =[ $painc8, cu_enf_run1 ] {}
	game::self ().state (82.0f, G->cu_enf_run1);
}

// copper/cu_m_enforcer.qc:225
void cu_enf_paind1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind1);
	// void() cu_enf_paind1 =[ $paind1, cu_enf_paind2 ] {cu_PainFinished(2);}
	self.state (83.0f, G->cu_enf_paind2);
	qc::cu_PainFinished (self, 2.0f);
}

// copper/cu_m_enforcer.qc:226
void cu_enf_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind2);
	// void() cu_enf_paind2 =[ $paind2, cu_enf_paind3 ] {}
	game::self ().state (84.0f, G->cu_enf_paind3);
}

// copper/cu_m_enforcer.qc:227
void cu_enf_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind3);
	// void() cu_enf_paind3 =[ $paind3, cu_enf_paind4 ] {}
	game::self ().state (85.0f, G->cu_enf_paind4);
}

// copper/cu_m_enforcer.qc:228
void cu_enf_paind4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind4);
	// void() cu_enf_paind4 =[ $paind4, cu_enf_paind5 ] {cu_ai_painforward(2);}
	game::self ().state (86.0f, G->cu_enf_paind5);
	qc::cu_ai_painforward (game::self (), 2.0f);
}

// copper/cu_m_enforcer.qc:229
void cu_enf_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind5);
	// void() cu_enf_paind5 =[ $paind5, cu_enf_paind6 ] {cu_ai_painforward(1);}
	game::self ().state (87.0f, G->cu_enf_paind6);
	qc::cu_ai_painforward (game::self (), 1.0f);
}

// copper/cu_m_enforcer.qc:230
void cu_enf_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind6);
	// void() cu_enf_paind6 =[ $paind6, cu_enf_paind7 ] {}
	game::self ().state (88.0f, G->cu_enf_paind7);
}

// copper/cu_m_enforcer.qc:231
void cu_enf_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind7);
	// void() cu_enf_paind7 =[ $paind7, cu_enf_paind8 ] {}
	game::self ().state (89.0f, G->cu_enf_paind8);
}

// copper/cu_m_enforcer.qc:232
void cu_enf_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind8);
	// void() cu_enf_paind8 =[ $paind8, cu_enf_paind9 ] {}
	game::self ().state (90.0f, G->cu_enf_paind9);
}

// copper/cu_m_enforcer.qc:233
void cu_enf_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind9);
	// void() cu_enf_paind9 =[ $paind9, cu_enf_paind10 ] {}
	game::self ().state (91.0f, G->cu_enf_paind10);
}

// copper/cu_m_enforcer.qc:234
void cu_enf_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind10);
	// void() cu_enf_paind10 =[ $paind10, cu_enf_paind11 ] {}
	game::self ().state (92.0f, G->cu_enf_paind11);
}

// copper/cu_m_enforcer.qc:235
void cu_enf_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind11);
	// void() cu_enf_paind11 =[ $paind11, cu_enf_paind12 ] {cu_ai_painforward(1);}
	game::self ().state (93.0f, G->cu_enf_paind12);
	qc::cu_ai_painforward (game::self (), 1.0f);
}

// copper/cu_m_enforcer.qc:236
void cu_enf_paind12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind12);
	// void() cu_enf_paind12 =[ $paind12, cu_enf_paind13 ] {cu_ai_painforward(1);}
	game::self ().state (94.0f, G->cu_enf_paind13);
	qc::cu_ai_painforward (game::self (), 1.0f);
}

// copper/cu_m_enforcer.qc:237
void cu_enf_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind13);
	// void() cu_enf_paind13 =[ $paind13, cu_enf_paind14 ] {cu_ai_painforward(1);}
	game::self ().state (95.0f, G->cu_enf_paind14);
	qc::cu_ai_painforward (game::self (), 1.0f);
}

// copper/cu_m_enforcer.qc:238
void cu_enf_paind14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind14);
	// void() cu_enf_paind14 =[ $paind14, cu_enf_paind15 ] {}
	game::self ().state (96.0f, G->cu_enf_paind15);
}

// copper/cu_m_enforcer.qc:239
void cu_enf_paind15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind15);
	// void() cu_enf_paind15 =[ $paind15, cu_enf_paind16 ] {}
	game::self ().state (97.0f, G->cu_enf_paind16);
}

// copper/cu_m_enforcer.qc:240
void cu_enf_paind16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind16);
	// void() cu_enf_paind16 =[ $paind16, cu_enf_paind17 ] {cu_ai_pain(1);}
	game::self ().state (98.0f, G->cu_enf_paind17);
	qc::cu_ai_pain (game::self (), 1.0f);
}

// copper/cu_m_enforcer.qc:241
void cu_enf_paind17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind17);
	// void() cu_enf_paind17 =[ $paind17, cu_enf_paind18 ] {cu_ai_pain(1);}
	game::self ().state (99.0f, G->cu_enf_paind18);
	qc::cu_ai_pain (game::self (), 1.0f);
}

// copper/cu_m_enforcer.qc:242
void cu_enf_paind18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind18);
	// void() cu_enf_paind18 =[ $paind18, cu_enf_paind19 ] {}
	game::self ().state (100.0f, G->cu_enf_paind19);
}

// copper/cu_m_enforcer.qc:243
void cu_enf_paind19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_paind19);
	// void() cu_enf_paind19 =[ $paind19, cu_enf_run1 ] {}
	game::self ().state (101.0f, G->cu_enf_run1);
}

// copper/cu_m_enforcer.qc:246
void cu_enf_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_pain);
	float cu_r;
	// if (self.cu_pain_finished > time)
	if (self->cu_pain_finished > G->time)
	{
		// return;
		return;
	}
	// self.yaw_speed = 20;
	self.set (&qfields::yaw_speed, 20.0f);
	// cu_r = random();
	cu_r = qbi::random ();
	// if (cu_skill == 3) cu_r *= 0.75; // nightmare: longest stun is very rare
	if (G->cu_skill == 3.0f)
	{
		cu_r = cu_r * 0.75f;
	}
	// if (cu_r < 0.5)
	if (cu_r < 0.5f)
	{
		// sound (self, cu_CHAN_VOICE, "enforcer/pain1.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_pain1_wav, 1.0f, G->TRUE_);
		// else
		// sound (self, cu_CHAN_VOICE, "enforcer/pain2.wav", 1, cu_ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_pain2_wav, 1.0f, G->TRUE_);
		// if (cu_r < 0.2)
	}
	if (cu_r < 0.200000003f)
	{
		// cu_enf_paina1 ();
		qc::cu_enf_paina1 (self);
		// }
		return;
	}
	// else if (cu_r < 0.4)
	if (cu_r < 0.400000006f)
	{
		// cu_enf_painb1 ();
		qc::cu_enf_painb1 (self);
		// }
		return;
	}
	// else if (cu_r < 0.7)
	if (cu_r < 0.699999988f)
	{
		// cu_enf_painc1 ();
		qc::cu_enf_painc1 (self);
		// }
		return;
	}
	// cu_enf_paind1 ();
	qc::cu_enf_paind1 (self);
	// }
}

// copper/cu_m_enforcer.qc:276
void cu_enf_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die1);
	// void() cu_enf_die1 =[ $death1, cu_enf_die2 ] {}
	game::self ().state (41.0f, G->cu_enf_die2);
}

// copper/cu_m_enforcer.qc:277
void cu_enf_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die2);
	// void() cu_enf_die2 =[ $death2, cu_enf_die3 ] {}
	game::self ().state (42.0f, G->cu_enf_die3);
}

// copper/cu_m_enforcer.qc:278
void cu_enf_die3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die3);
	// void() cu_enf_die3 =[ $death3, cu_enf_die4 ] {
	self.state (43.0f, G->cu_enf_die4);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// }
}

// copper/cu_m_enforcer.qc:283
void cu_enf_die4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die4);
	// void() cu_enf_die4 =[ $death4, cu_enf_die5 ] {cu_ai_forward(14);}
	self.state (44.0f, G->cu_enf_die5);
	qc::cu_ai_forward (self, 14.0f);
}

// copper/cu_m_enforcer.qc:284
void cu_enf_die5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die5);
	// void() cu_enf_die5 =[ $death5, cu_enf_die6 ] {cu_ai_forward(2);}
	self.state (45.0f, G->cu_enf_die6);
	qc::cu_ai_forward (self, 2.0f);
}

// copper/cu_m_enforcer.qc:285
void cu_enf_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die6);
	// void() cu_enf_die6 =[ $death6, cu_enf_die7 ] {}
	game::self ().state (46.0f, G->cu_enf_die7);
}

// copper/cu_m_enforcer.qc:286
void cu_enf_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die7);
	// void() cu_enf_die7 =[ $death7, cu_enf_die8 ] {}
	game::self ().state (47.0f, G->cu_enf_die8);
}

// copper/cu_m_enforcer.qc:287
void cu_enf_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die8);
	// void() cu_enf_die8 =[ $death8, cu_enf_die9 ] {}
	game::self ().state (48.0f, G->cu_enf_die9);
}

// copper/cu_m_enforcer.qc:288
void cu_enf_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die9);
	// void() cu_enf_die9 =[ $death9, cu_enf_die10 ] {cu_ai_forward(3);}
	self.state (49.0f, G->cu_enf_die10);
	qc::cu_ai_forward (self, 3.0f);
}

// copper/cu_m_enforcer.qc:289
void cu_enf_die10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die10);
	// void() cu_enf_die10 =[ $death10, cu_enf_die11 ] {cu_ai_forward(5);}
	self.state (50.0f, G->cu_enf_die11);
	qc::cu_ai_forward (self, 5.0f);
}

// copper/cu_m_enforcer.qc:290
void cu_enf_die11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die11);
	// void() cu_enf_die11 =[ $death11, cu_enf_die12 ] {cu_ai_forward(5);}
	self.state (51.0f, G->cu_enf_die12);
	qc::cu_ai_forward (self, 5.0f);
}

// copper/cu_m_enforcer.qc:291
void cu_enf_die12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die12);
	// void() cu_enf_die12 =[ $death12, cu_enf_die13 ] {cu_ai_forward(5);}
	self.state (52.0f, G->cu_enf_die13);
	qc::cu_ai_forward (self, 5.0f);
}

// copper/cu_m_enforcer.qc:292
void cu_enf_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die13);
	// void() cu_enf_die13 =[ $death13, cu_enf_die14 ] {}
	game::self ().state (53.0f, G->cu_enf_die14);
}

// copper/cu_m_enforcer.qc:293
void cu_enf_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die14);
	// void() cu_enf_die14 =[ $death14, cu_SUB_Null ] {}
	game::self ().state (54.0f, G->cu_SUB_Null);
}

// copper/cu_m_enforcer.qc:295
void cu_enf_fdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_fdie1);
	// void() cu_enf_fdie1 =[ $fdeath1, cu_enf_fdie2 ] {}
	game::self ().state (55.0f, G->cu_enf_fdie2);
}

// copper/cu_m_enforcer.qc:296
void cu_enf_fdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_fdie2);
	// void() cu_enf_fdie2 =[ $fdeath2, cu_enf_fdie3 ] {}
	game::self ().state (56.0f, G->cu_enf_fdie3);
}

// copper/cu_m_enforcer.qc:297
void cu_enf_fdie3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_fdie3);
	// void() cu_enf_fdie3 =[ $fdeath3, cu_enf_fdie4 ] {
	self.state (57.0f, G->cu_enf_fdie4);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// }
}

// copper/cu_m_enforcer.qc:302
void cu_enf_fdie4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_fdie4);
	// void() cu_enf_fdie4 =[ $fdeath4, cu_enf_fdie5 ] {}
	game::self ().state (58.0f, G->cu_enf_fdie5);
}

// copper/cu_m_enforcer.qc:303
void cu_enf_fdie5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_fdie5);
	// void() cu_enf_fdie5 =[ $fdeath5, cu_enf_fdie6 ] {}
	game::self ().state (59.0f, G->cu_enf_fdie6);
}

// copper/cu_m_enforcer.qc:304
void cu_enf_fdie6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_fdie6);
	// void() cu_enf_fdie6 =[ $fdeath6, cu_enf_fdie7 ] {}
	game::self ().state (60.0f, G->cu_enf_fdie7);
}

// copper/cu_m_enforcer.qc:305
void cu_enf_fdie7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_fdie7);
	// void() cu_enf_fdie7 =[ $fdeath7, cu_enf_fdie8 ] {}
	game::self ().state (61.0f, G->cu_enf_fdie8);
}

// copper/cu_m_enforcer.qc:306
void cu_enf_fdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_fdie8);
	// void() cu_enf_fdie8 =[ $fdeath8, cu_enf_fdie9 ] {}
	game::self ().state (62.0f, G->cu_enf_fdie9);
}

// copper/cu_m_enforcer.qc:307
void cu_enf_fdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_fdie9);
	// void() cu_enf_fdie9 =[ $fdeath9, cu_enf_fdie10 ] {}
	game::self ().state (63.0f, G->cu_enf_fdie10);
}

// copper/cu_m_enforcer.qc:308
void cu_enf_fdie10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_fdie10);
	// void() cu_enf_fdie10 =[ $fdeath10, cu_enf_fdie11 ] {}
	game::self ().state (64.0f, G->cu_enf_fdie11);
}

// copper/cu_m_enforcer.qc:309
void cu_enf_fdie11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_fdie11);
	// void() cu_enf_fdie11 =[ $fdeath11, cu_SUB_Null ] {}
	game::self ().state (65.0f, G->cu_SUB_Null);
}

// copper/cu_m_enforcer.qc:313
void cu_enf_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enf_die);
	float t0;
	// if (self.health < -35)
	if (self->health < -35.0f)
	{
		// cu_Gib ("progs/h_mega.mdl", self.health);
		qc::cu_Gib (self, qstr::progs_h_mega_mdl, self->health);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "enforcer/death1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_death1_wav, 1.0f, G->TRUE_);
	// if (random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// cu_enf_die1 ();
		qc::cu_enf_die1 ();
		// }
		return;
	}
	// cu_enf_fdie1 ();
	qc::cu_enf_fdie1 ();
	// }
}

// copper/cu_m_enforcer.qc:331
void cu_monster_enforcer_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_enforcer_spawn);
	// self.classname = "monster_enforcer";
	game::self ().set (&qfields::classname, qstr::monster_enforcer);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/enforcer.mdl");
	bi::setmodel (G->self, qstr::progs_enforcer_mdl);
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// self.health = 80;
	game::self ().set (&qfields::health, 80.0f);
	// self.cu_th_stand = cu_enf_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_enf_stand1);
	// self.cu_th_walk = cu_enf_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_enf_walk1);
	// self.cu_th_run = cu_enf_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_enf_run1);
	// self.cu_th_pain = cu_enf_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_enf_pain);
	// self.cu_th_die = cu_enf_die;
	game::self ().set (&qfields::cu_th_die, G->cu_enf_die);
	// self.cu_th_missile = cu_enf_atk1;
	game::self ().set (&qfields::cu_th_missile, G->cu_enf_atk1);
	// self.cu_th_checkattack = cu_enforcer_check_attack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_enforcer_check_attack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was blasted by an Enforcer";
		game::self ().set (&qfields::deathtype, qstr::was_blasted_by_an_enforcer);
	}
	// cu_walkmonster_start();
	qc::cu_walkmonster_start ();
	// }
}

// copper/cu_m_enforcer.qc:356
void cu_monster_enforcer_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_enforcer_spawner);
	// void() cu_monster_enforcer_spawner = {cu_mon_spawner_use(cu_monster_enforcer_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_enforcer_spawn);
}

/*cu:QUAKED monster_enforcer (1 0 0) (-16 -16 -24) (16 16 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Enforcer, 80 health points.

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
// copper/cu_m_enforcer.qc:378
void cu_monster_enforcer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_enforcer);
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
	// precache_model2 ("progs/enforcer.mdl");
	bi::precache_model2 (qstr::progs_enforcer_mdl);
	// precache_model2 ("progs/h_mega.mdl");
	bi::precache_model2 (qstr::progs_h_mega_mdl);
	// precache_model2 ("progs/laser.mdl");
	bi::precache_model2 (qstr::progs_laser_mdl);
	// precache_sound2 ("enforcer/death1.wav");
	bi::precache_sound2 (qstr::enforcer_death1_wav);
	// precache_sound2 ("enforcer/enfire.wav");
	bi::precache_sound2 (qstr::enforcer_enfire_wav);
	// precache_sound2 ("enforcer/enfstop.wav");
	bi::precache_sound2 (qstr::enforcer_enfstop_wav);
	// precache_sound2 ("enforcer/idle1.wav");
	bi::precache_sound2 (qstr::enforcer_idle1_wav);
	// precache_sound2 ("enforcer/pain1.wav");
	bi::precache_sound2 (qstr::enforcer_pain1_wav);
	// precache_sound2 ("enforcer/pain2.wav");
	bi::precache_sound2 (qstr::enforcer_pain2_wav);
	// precache_sound2 ("enforcer/sight1.wav");
	bi::precache_sound2 (qstr::enforcer_sight1_wav);
	// precache_sound2 ("enforcer/sight2.wav");
	bi::precache_sound2 (qstr::enforcer_sight2_wav);
	// precache_sound2 ("enforcer/sight3.wav");
	bi::precache_sound2 (qstr::enforcer_sight3_wav);
	// precache_sound2 ("enforcer/sight4.wav");
	bi::precache_sound2 (qstr::enforcer_sight4_wav);
	// self.health = 80;
	game::self ().set (&qfields::health, 80.0f);
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_enforcer_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_enforcer_spawner) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster (game::self (), 1.0f);
	// cu_monster_enforcer_spawn();
	qc::cu_monster_enforcer_spawn ();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_enforcer_muzzle_org ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_enforcer_muzzle_org (game::self ());
	QSETV (OFS_RETURN, r);
}
void cu_enforcer_clear_attack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_enforcer_clear_attack (game::self ());
}
void cu_enforcer_check_attack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_enforcer_check_attack (game::self ());
}
void cu_enforcer_fire ()
{
	float* const qg = qcvm->globals;
	qc::cu_enforcer_fire (game::self ());
	QCPP_DONEG ();
}
void cu_enf_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_stand1 ();
	QCPP_DONEG ();
}
void cu_enf_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_stand2 ();
	QCPP_DONEG ();
}
void cu_enf_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_stand3 ();
	QCPP_DONEG ();
}
void cu_enf_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_stand4 ();
	QCPP_DONEG ();
}
void cu_enf_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_stand5 ();
	QCPP_DONEG ();
}
void cu_enf_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_stand6 ();
	QCPP_DONEG ();
}
void cu_enf_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_stand7 ();
	QCPP_DONEG ();
}
void cu_enf_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk1 ();
	QCPP_DONEG ();
}
void cu_enf_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk2 ();
	QCPP_DONEG ();
}
void cu_enf_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk3 ();
	QCPP_DONEG ();
}
void cu_enf_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk4 ();
	QCPP_DONEG ();
}
void cu_enf_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk5 ();
	QCPP_DONEG ();
}
void cu_enf_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk6 ();
	QCPP_DONEG ();
}
void cu_enf_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk7 ();
	QCPP_DONEG ();
}
void cu_enf_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk8 ();
	QCPP_DONEG ();
}
void cu_enf_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk9 ();
	QCPP_DONEG ();
}
void cu_enf_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk10 ();
	QCPP_DONEG ();
}
void cu_enf_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk11 ();
	QCPP_DONEG ();
}
void cu_enf_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk12 ();
	QCPP_DONEG ();
}
void cu_enf_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk13 ();
	QCPP_DONEG ();
}
void cu_enf_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk14 ();
	QCPP_DONEG ();
}
void cu_enf_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk15 ();
	QCPP_DONEG ();
}
void cu_enf_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_walk16 ();
	QCPP_DONEG ();
}
void cu_enf_run1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_run1 ();
	QCPP_DONEG ();
}
void cu_enf_run2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_run2 ();
	QCPP_DONEG ();
}
void cu_enf_run3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_run3 ();
	QCPP_DONEG ();
}
void cu_enf_run4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_run4 ();
	QCPP_DONEG ();
}
void cu_enf_run5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_run5 ();
	QCPP_DONEG ();
}
void cu_enf_run6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_run6 ();
	QCPP_DONEG ();
}
void cu_enf_run7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_run7 ();
	QCPP_DONEG ();
}
void cu_enf_run8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_run8 ();
	QCPP_DONEG ();
}
void cu_enf_shouldbreak ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_enf_shouldbreak (game::self ());
}
void cu_enf_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_atk1 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_atk2 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_atk3 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_atk4 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_atk5 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_atk6 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_atk7 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_atk8 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_atk9 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_atk10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_atk10 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_atk7nm ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_atk7nm (game::self ());
	QCPP_DONEG ();
}
void cu_enf_atk8nm ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_atk8nm (game::self ());
	QCPP_DONEG ();
}
void cu_enf_paina1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paina1 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_paina2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paina2 ();
	QCPP_DONEG ();
}
void cu_enf_paina3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paina3 ();
	QCPP_DONEG ();
}
void cu_enf_paina4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paina4 ();
	QCPP_DONEG ();
}
void cu_enf_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painb1 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painb2 ();
	QCPP_DONEG ();
}
void cu_enf_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painb3 ();
	QCPP_DONEG ();
}
void cu_enf_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painb4 ();
	QCPP_DONEG ();
}
void cu_enf_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painb5 ();
	QCPP_DONEG ();
}
void cu_enf_painc1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painc1 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_painc2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painc2 ();
	QCPP_DONEG ();
}
void cu_enf_painc3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painc3 ();
	QCPP_DONEG ();
}
void cu_enf_painc4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painc4 ();
	QCPP_DONEG ();
}
void cu_enf_painc5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painc5 ();
	QCPP_DONEG ();
}
void cu_enf_painc6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painc6 ();
	QCPP_DONEG ();
}
void cu_enf_painc7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painc7 ();
	QCPP_DONEG ();
}
void cu_enf_painc8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_painc8 ();
	QCPP_DONEG ();
}
void cu_enf_paind1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind1 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_paind2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind2 ();
	QCPP_DONEG ();
}
void cu_enf_paind3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind3 ();
	QCPP_DONEG ();
}
void cu_enf_paind4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind4 ();
	QCPP_DONEG ();
}
void cu_enf_paind5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind5 ();
	QCPP_DONEG ();
}
void cu_enf_paind6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind6 ();
	QCPP_DONEG ();
}
void cu_enf_paind7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind7 ();
	QCPP_DONEG ();
}
void cu_enf_paind8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind8 ();
	QCPP_DONEG ();
}
void cu_enf_paind9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind9 ();
	QCPP_DONEG ();
}
void cu_enf_paind10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind10 ();
	QCPP_DONEG ();
}
void cu_enf_paind11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind11 ();
	QCPP_DONEG ();
}
void cu_enf_paind12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind12 ();
	QCPP_DONEG ();
}
void cu_enf_paind13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind13 ();
	QCPP_DONEG ();
}
void cu_enf_paind14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind14 ();
	QCPP_DONEG ();
}
void cu_enf_paind15 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind15 ();
	QCPP_DONEG ();
}
void cu_enf_paind16 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind16 ();
	QCPP_DONEG ();
}
void cu_enf_paind17 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind17 ();
	QCPP_DONEG ();
}
void cu_enf_paind18 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind18 ();
	QCPP_DONEG ();
}
void cu_enf_paind19 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_paind19 ();
	QCPP_DONEG ();
}
void cu_enf_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_enf_die1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die1 ();
	QCPP_DONEG ();
}
void cu_enf_die2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die2 ();
	QCPP_DONEG ();
}
void cu_enf_die3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die3 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_die4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die4 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_die5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die5 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_die6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die6 ();
	QCPP_DONEG ();
}
void cu_enf_die7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die7 ();
	QCPP_DONEG ();
}
void cu_enf_die8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die8 ();
	QCPP_DONEG ();
}
void cu_enf_die9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die9 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_die10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die10 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_die11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die11 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_die12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die12 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_die13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die13 ();
	QCPP_DONEG ();
}
void cu_enf_die14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die14 ();
	QCPP_DONEG ();
}
void cu_enf_fdie1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_fdie1 ();
	QCPP_DONEG ();
}
void cu_enf_fdie2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_fdie2 ();
	QCPP_DONEG ();
}
void cu_enf_fdie3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_fdie3 (game::self ());
	QCPP_DONEG ();
}
void cu_enf_fdie4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_fdie4 ();
	QCPP_DONEG ();
}
void cu_enf_fdie5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_fdie5 ();
	QCPP_DONEG ();
}
void cu_enf_fdie6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_fdie6 ();
	QCPP_DONEG ();
}
void cu_enf_fdie7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_fdie7 ();
	QCPP_DONEG ();
}
void cu_enf_fdie8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_fdie8 ();
	QCPP_DONEG ();
}
void cu_enf_fdie9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_fdie9 ();
	QCPP_DONEG ();
}
void cu_enf_fdie10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_fdie10 ();
	QCPP_DONEG ();
}
void cu_enf_fdie11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_fdie11 ();
	QCPP_DONEG ();
}
void cu_enf_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_die (game::self ());
	QCPP_DONEG ();
}
void cu_monster_enforcer_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_enforcer_spawn ();
	QCPP_DONEG ();
}
void cu_monster_enforcer_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_enforcer_spawner ();
	QCPP_DONEG ();
}
void cu_monster_enforcer ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_enforcer ();
	QCPP_DONEG ();
}
} // namespace qct
