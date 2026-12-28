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
constexpr int cu_SUB_Null = 21828;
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

// copper/cu_m_enforcer.qc:130
static void cu_enf_walk1_act (Ent)
{
	QCPP_VM ();
	// void() cu_enf_walk1 =[ $walk1 , cu_enf_walk2 ] {
	bool t0;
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

// copper/cu_m_enforcer.qc:150
static void cu_enf_run1_act (Ent)
{
	QCPP_VM ();
	// void() cu_enf_run1 =[ $run1  , cu_enf_run2 ] {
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

// copper/cu_m_enforcer.qc:196
static void cu_enf_atk6_act (Ent self)
{
	QCPP_VM ();
	// void() cu_enf_atk6 =[ $attack6, cu_enf_atk7 ] {cu_enforcer_fire(); if (cu_skill==3) {cu_ai_face(); self.nextthink = time + 0.08; self.think = cu_enf_atk7nm;} }
	qc::cu_enforcer_fire (self);
	if (G->cu_skill == 3.0f)
	{
		qc::cu_ai_face (self);
		self.set (&qfields::nextthink, G->time + 0.0799999982f);
		self.set (&qfields::think, G->cu_enf_atk7nm);
	}
}

// copper/cu_m_enforcer.qc:199
static void cu_enf_atk9_act (Ent self)
{
	QCPP_VM ();
	// void() cu_enf_atk9 =[ $attack9, cu_enf_atk10 ] {cu_ai_face(); if (!cu_enf_shouldbreak()) self.think = cu_enf_atk6; }
	float t0;
	qc::cu_ai_face (self);
	t0 = qc::cu_enf_shouldbreak (self);
	if (!QI (t0))
	{
		self.set (&qfields::think, G->cu_enf_atk6);
	}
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
		game::playFrame (G->cu_enf_paina1, self);
		// }
		return;
	}
	// else if (cu_r < 0.4)
	if (cu_r < 0.400000006f)
	{
		// cu_enf_painb1 ();
		game::playFrame (G->cu_enf_painb1, self);
		// }
		return;
	}
	// else if (cu_r < 0.7)
	if (cu_r < 0.699999988f)
	{
		// cu_enf_painc1 ();
		game::playFrame (G->cu_enf_painc1, self);
		// }
		return;
	}
	// cu_enf_paind1 ();
	game::playFrame (G->cu_enf_paind1, self);
	// }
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
		game::playFrame (G->cu_enf_die1);
		// }
		return;
	}
	// cu_enf_fdie1 ();
	game::playFrame (G->cu_enf_fdie1);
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

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_enforcer[] = {
	// copper/cu_m_enforcer.qc:122
	{fnum::cu_enf_stand1, 0, fnum::cu_enf_stand2, [] (Ent) { qc::cu_ai_stand (); }}, // $stand1
	{fnum::cu_enf_stand2, 1, fnum::cu_enf_stand3, [] (Ent) { qc::cu_ai_stand (); }}, // $stand2
	{fnum::cu_enf_stand3, 2, fnum::cu_enf_stand4, [] (Ent) { qc::cu_ai_stand (); }}, // $stand3
	{fnum::cu_enf_stand4, 3, fnum::cu_enf_stand5, [] (Ent) { qc::cu_ai_stand (); }}, // $stand4
	{fnum::cu_enf_stand5, 4, fnum::cu_enf_stand6, [] (Ent) { qc::cu_ai_stand (); }}, // $stand5
	{fnum::cu_enf_stand6, 5, fnum::cu_enf_stand7, [] (Ent) { qc::cu_ai_stand (); }}, // $stand6
	{fnum::cu_enf_stand7, 6, fnum::cu_enf_stand1, [] (Ent) { qc::cu_ai_stand (); }}, // $stand7

	// copper/cu_m_enforcer.qc:130
	{fnum::cu_enf_walk1, 7, fnum::cu_enf_walk2, cu_enf_walk1_act}, // $walk1
	{fnum::cu_enf_walk2, 8, fnum::cu_enf_walk3, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk2
	{fnum::cu_enf_walk3, 9, fnum::cu_enf_walk4, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk3
	{fnum::cu_enf_walk4, 10, fnum::cu_enf_walk5, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk4
	{fnum::cu_enf_walk5, 11, fnum::cu_enf_walk6, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $walk5
	{fnum::cu_enf_walk6, 12, fnum::cu_enf_walk7, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk6
	{fnum::cu_enf_walk7, 13, fnum::cu_enf_walk8, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk7
	{fnum::cu_enf_walk8, 14, fnum::cu_enf_walk9, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $walk8
	{fnum::cu_enf_walk9, 15, fnum::cu_enf_walk10, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk9
	{fnum::cu_enf_walk10, 16, fnum::cu_enf_walk11, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk10
	{fnum::cu_enf_walk11, 17, fnum::cu_enf_walk12, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk11
	{fnum::cu_enf_walk12, 18, fnum::cu_enf_walk13, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $walk12
	{fnum::cu_enf_walk13, 19, fnum::cu_enf_walk14, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk13
	{fnum::cu_enf_walk14, 20, fnum::cu_enf_walk15, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk14
	{fnum::cu_enf_walk15, 21, fnum::cu_enf_walk16, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk15
	{fnum::cu_enf_walk16, 22, fnum::cu_enf_walk1, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk16

	// copper/cu_m_enforcer.qc:150
	{fnum::cu_enf_run1, 23, fnum::cu_enf_run2, cu_enf_run1_act}, // $run1
	{fnum::cu_enf_run2, 24, fnum::cu_enf_run3, [] (Ent) { qc::cu_ai_run (14.0f); }}, // $run2
	{fnum::cu_enf_run3, 25, fnum::cu_enf_run4, [] (Ent) { qc::cu_ai_run (7.0f); }}, // $run3
	{fnum::cu_enf_run4, 26, fnum::cu_enf_run5, [] (Ent) { qc::cu_ai_run (12.0f); }}, // $run4
	{fnum::cu_enf_run5, 27, fnum::cu_enf_run6, [] (Ent) { qc::cu_ai_run (14.0f); }}, // $run5
	{fnum::cu_enf_run6, 28, fnum::cu_enf_run7, [] (Ent) { qc::cu_ai_run (14.0f); }}, // $run6
	{fnum::cu_enf_run7, 29, fnum::cu_enf_run8, [] (Ent) { qc::cu_ai_run (7.0f); }}, // $run7
	{fnum::cu_enf_run8, 30, fnum::cu_enf_run1, [] (Ent) { qc::cu_ai_run (11.0f); }}, // $run8

	// copper/cu_m_enforcer.qc:191
	{fnum::cu_enf_atk1, 31, fnum::cu_enf_atk2, [] (Ent self) { self.set (&qfields::yaw_speed, 30.0f); qc::cu_ai_face (self); }}, // $attack1
	{fnum::cu_enf_atk2, 32, fnum::cu_enf_atk3, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack2
	{fnum::cu_enf_atk3, 33, fnum::cu_enf_atk4, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack3
	{fnum::cu_enf_atk4, 34, fnum::cu_enf_atk5, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack4
	{fnum::cu_enf_atk5, 35, fnum::cu_enf_atk6, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack5
	{fnum::cu_enf_atk6, 36, fnum::cu_enf_atk7, cu_enf_atk6_act}, // $attack6
	{fnum::cu_enf_atk7, 37, fnum::cu_enf_atk8, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack7
	{fnum::cu_enf_atk8, 38, fnum::cu_enf_atk9, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack8
	{fnum::cu_enf_atk9, 39, fnum::cu_enf_atk10, cu_enf_atk9_act}, // $attack9
	{fnum::cu_enf_atk10, 40, fnum::cu_enf_run1, [] (Ent self) { self.set (&qfields::yaw_speed, 20.0f); qc::cu_ai_face (self); }}, // $attack10

	// copper/cu_m_enforcer.qc:202
	{fnum::cu_enf_atk7nm, 37, fnum::cu_enf_atk8nm, [] (Ent self) { QCPP_VM (); qc::cu_ai_face (self); self.set (&qfields::nextthink, G->time + 0.0799999982f); }}, // $attack7

	// copper/cu_m_enforcer.qc:203
	{fnum::cu_enf_atk8nm, 36, fnum::cu_enf_atk7, [] (Ent self) { qc::cu_ai_face (self); qc::cu_enforcer_fire (self); }}, // $attack6

	// copper/cu_m_enforcer.qc:205
	{fnum::cu_enf_paina1, 66, fnum::cu_enf_paina2, [] (Ent self) { qc::cu_PainFinished (self, 1.0f); }}, // $paina1
	{fnum::cu_enf_paina2, 67, fnum::cu_enf_paina3}, // $paina2
	{fnum::cu_enf_paina3, 68, fnum::cu_enf_paina4}, // $paina3
	{fnum::cu_enf_paina4, 69, fnum::cu_enf_run1}, // $paina4

	// copper/cu_m_enforcer.qc:210
	{fnum::cu_enf_painb1, 70, fnum::cu_enf_painb2, [] (Ent self) { qc::cu_PainFinished (self, 1.0f); }}, // $painb1
	{fnum::cu_enf_painb2, 71, fnum::cu_enf_painb3}, // $painb2
	{fnum::cu_enf_painb3, 72, fnum::cu_enf_painb4}, // $painb3
	{fnum::cu_enf_painb4, 73, fnum::cu_enf_painb5}, // $painb4
	{fnum::cu_enf_painb5, 74, fnum::cu_enf_run1}, // $painb5

	// copper/cu_m_enforcer.qc:216
	{fnum::cu_enf_painc1, 75, fnum::cu_enf_painc2, [] (Ent self) { qc::cu_PainFinished (self, 1.0f); }}, // $painc1
	{fnum::cu_enf_painc2, 76, fnum::cu_enf_painc3}, // $painc2
	{fnum::cu_enf_painc3, 77, fnum::cu_enf_painc4}, // $painc3
	{fnum::cu_enf_painc4, 78, fnum::cu_enf_painc5}, // $painc4
	{fnum::cu_enf_painc5, 79, fnum::cu_enf_painc6}, // $painc5
	{fnum::cu_enf_painc6, 80, fnum::cu_enf_painc7}, // $painc6
	{fnum::cu_enf_painc7, 81, fnum::cu_enf_painc8}, // $painc7
	{fnum::cu_enf_painc8, 82, fnum::cu_enf_run1}, // $painc8

	// copper/cu_m_enforcer.qc:225
	{fnum::cu_enf_paind1, 83, fnum::cu_enf_paind2, [] (Ent self) { qc::cu_PainFinished (self, 2.0f); }}, // $paind1
	{fnum::cu_enf_paind2, 84, fnum::cu_enf_paind3}, // $paind2
	{fnum::cu_enf_paind3, 85, fnum::cu_enf_paind4}, // $paind3
	{fnum::cu_enf_paind4, 86, fnum::cu_enf_paind5, [] (Ent self) { qc::cu_ai_painforward (self, 2.0f); }}, // $paind4
	{fnum::cu_enf_paind5, 87, fnum::cu_enf_paind6, [] (Ent self) { qc::cu_ai_painforward (self, 1.0f); }}, // $paind5
	{fnum::cu_enf_paind6, 88, fnum::cu_enf_paind7}, // $paind6
	{fnum::cu_enf_paind7, 89, fnum::cu_enf_paind8}, // $paind7
	{fnum::cu_enf_paind8, 90, fnum::cu_enf_paind9}, // $paind8
	{fnum::cu_enf_paind9, 91, fnum::cu_enf_paind10}, // $paind9
	{fnum::cu_enf_paind10, 92, fnum::cu_enf_paind11}, // $paind10
	{fnum::cu_enf_paind11, 93, fnum::cu_enf_paind12, [] (Ent self) { qc::cu_ai_painforward (self, 1.0f); }}, // $paind11
	{fnum::cu_enf_paind12, 94, fnum::cu_enf_paind13, [] (Ent self) { qc::cu_ai_painforward (self, 1.0f); }}, // $paind12
	{fnum::cu_enf_paind13, 95, fnum::cu_enf_paind14, [] (Ent self) { qc::cu_ai_painforward (self, 1.0f); }}, // $paind13
	{fnum::cu_enf_paind14, 96, fnum::cu_enf_paind15}, // $paind14
	{fnum::cu_enf_paind15, 97, fnum::cu_enf_paind16}, // $paind15
	{fnum::cu_enf_paind16, 98, fnum::cu_enf_paind17, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); }}, // $paind16
	{fnum::cu_enf_paind17, 99, fnum::cu_enf_paind18, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); }}, // $paind17
	{fnum::cu_enf_paind18, 100, fnum::cu_enf_paind19}, // $paind18
	{fnum::cu_enf_paind19, 101, fnum::cu_enf_run1}, // $paind19

	// copper/cu_m_enforcer.qc:276
	{fnum::cu_enf_die1, 41, fnum::cu_enf_die2}, // $death1
	{fnum::cu_enf_die2, 42, fnum::cu_enf_die3}, // $death2
	{fnum::cu_enf_die3, 43, fnum::cu_enf_die4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::cu_enf_die4, 44, fnum::cu_enf_die5, [] (Ent self) { qc::cu_ai_forward (self, 14.0f); }}, // $death4
	{fnum::cu_enf_die5, 45, fnum::cu_enf_die6, [] (Ent self) { qc::cu_ai_forward (self, 2.0f); }}, // $death5
	{fnum::cu_enf_die6, 46, fnum::cu_enf_die7}, // $death6
	{fnum::cu_enf_die7, 47, fnum::cu_enf_die8}, // $death7
	{fnum::cu_enf_die8, 48, fnum::cu_enf_die9}, // $death8
	{fnum::cu_enf_die9, 49, fnum::cu_enf_die10, [] (Ent self) { qc::cu_ai_forward (self, 3.0f); }}, // $death9
	{fnum::cu_enf_die10, 50, fnum::cu_enf_die11, [] (Ent self) { qc::cu_ai_forward (self, 5.0f); }}, // $death10
	{fnum::cu_enf_die11, 51, fnum::cu_enf_die12, [] (Ent self) { qc::cu_ai_forward (self, 5.0f); }}, // $death11
	{fnum::cu_enf_die12, 52, fnum::cu_enf_die13, [] (Ent self) { qc::cu_ai_forward (self, 5.0f); }}, // $death12
	{fnum::cu_enf_die13, 53, fnum::cu_enf_die14}, // $death13
	{fnum::cu_enf_die14, 54, fnum::cu_SUB_Null}, // $death14

	// copper/cu_m_enforcer.qc:295
	{fnum::cu_enf_fdie1, 55, fnum::cu_enf_fdie2}, // $fdeath1
	{fnum::cu_enf_fdie2, 56, fnum::cu_enf_fdie3}, // $fdeath2
	{fnum::cu_enf_fdie3, 57, fnum::cu_enf_fdie4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $fdeath3
	{fnum::cu_enf_fdie4, 58, fnum::cu_enf_fdie5}, // $fdeath4
	{fnum::cu_enf_fdie5, 59, fnum::cu_enf_fdie6}, // $fdeath5
	{fnum::cu_enf_fdie6, 60, fnum::cu_enf_fdie7}, // $fdeath6
	{fnum::cu_enf_fdie7, 61, fnum::cu_enf_fdie8}, // $fdeath7
	{fnum::cu_enf_fdie8, 62, fnum::cu_enf_fdie9}, // $fdeath8
	{fnum::cu_enf_fdie9, 63, fnum::cu_enf_fdie10}, // $fdeath9
	{fnum::cu_enf_fdie10, 64, fnum::cu_enf_fdie11}, // $fdeath10
	{fnum::cu_enf_fdie11, 65, fnum::cu_SUB_Null}, // $fdeath11
};
// clang-format on
extern const game::FrameTable cu_m_enforcer_frames {frames_cu_m_enforcer, (int)Q_COUNTOF (frames_cu_m_enforcer)};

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
void cu_enf_shouldbreak ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_enf_shouldbreak (game::self ());
}
void cu_enf_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_enf_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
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
