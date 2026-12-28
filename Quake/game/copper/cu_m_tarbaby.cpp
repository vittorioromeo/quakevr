// cu_m_tarbaby.cpp -- the game code of QuakeC's copper/cu_m_tarbaby.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_tarbaby.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_tarbaby.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_tbaby_idle = 23864;
constexpr int cu_tbaby_stand1 = 23865;
constexpr int cu_tbaby_hang1 = 23866;
constexpr int cu_tbaby_walk1 = 23867;
constexpr int cu_tbaby_walk2 = 23868;
constexpr int cu_tbaby_walk3 = 23869;
constexpr int cu_tbaby_walk4 = 23870;
constexpr int cu_tbaby_walk5 = 23871;
constexpr int cu_tbaby_walk6 = 23872;
constexpr int cu_tbaby_walk7 = 23873;
constexpr int cu_tbaby_walk8 = 23874;
constexpr int cu_tbaby_walk9 = 23875;
constexpr int cu_tbaby_walk10 = 23876;
constexpr int cu_tbaby_walk11 = 23877;
constexpr int cu_tbaby_walk12 = 23878;
constexpr int cu_tbaby_walk13 = 23879;
constexpr int cu_tbaby_walk14 = 23880;
constexpr int cu_tbaby_walk15 = 23881;
constexpr int cu_tbaby_walk16 = 23882;
constexpr int cu_tbaby_walk17 = 23883;
constexpr int cu_tbaby_walk18 = 23884;
constexpr int cu_tbaby_walk19 = 23885;
constexpr int cu_tbaby_walk20 = 23886;
constexpr int cu_tbaby_walk21 = 23887;
constexpr int cu_tbaby_walk22 = 23888;
constexpr int cu_tbaby_walk23 = 23889;
constexpr int cu_tbaby_walk24 = 23890;
constexpr int cu_tbaby_walk25 = 23891;
constexpr int cu_tbaby_run1 = 23892;
constexpr int cu_tbaby_run2 = 23893;
constexpr int cu_tbaby_run3 = 23894;
constexpr int cu_tbaby_run4 = 23895;
constexpr int cu_tbaby_run5 = 23896;
constexpr int cu_tbaby_run6 = 23897;
constexpr int cu_tbaby_run7 = 23898;
constexpr int cu_tbaby_run8 = 23899;
constexpr int cu_tbaby_run9 = 23900;
constexpr int cu_tbaby_run10 = 23901;
constexpr int cu_tbaby_run11 = 23902;
constexpr int cu_tbaby_run12 = 23903;
constexpr int cu_tbaby_run13 = 23904;
constexpr int cu_tbaby_run14 = 23905;
constexpr int cu_tbaby_run15 = 23906;
constexpr int cu_tbaby_run16 = 23907;
constexpr int cu_tbaby_run17 = 23908;
constexpr int cu_tbaby_run18 = 23909;
constexpr int cu_tbaby_run19 = 23910;
constexpr int cu_tbaby_run20 = 23911;
constexpr int cu_tbaby_run21 = 23912;
constexpr int cu_tbaby_run22 = 23913;
constexpr int cu_tbaby_run23 = 23914;
constexpr int cu_tbaby_run24 = 23915;
constexpr int cu_tbaby_run25 = 23916;
constexpr int cu_tar_visible = 23917;
constexpr int cu_Tar_Max = 23918;
constexpr int cu_Tar_Forget = 23919;
constexpr int cu_Tar_JumpTouchGround = 23920;
constexpr int cu_Tar_JumpTouch = 23921;
constexpr int cu_tbaby_fly1 = 23922;
constexpr int cu_tbaby_fly2 = 23923;
constexpr int cu_tbaby_fly3 = 23924;
constexpr int cu_tbaby_fly4 = 23925;
constexpr int cu_tbaby_jump1 = 23926;
constexpr int cu_tbaby_jump2 = 23927;
constexpr int cu_tbaby_jump3 = 23928;
constexpr int cu_tbaby_jump4 = 23929;
constexpr int cu_tbaby_jump5 = 23930;
constexpr int cu_tbaby_jump6 = 23931;
constexpr int cu_tbaby_pain = 23932;
constexpr int cu_tbaby_die1 = 23933;
constexpr int cu_tbaby_die2 = 23934;
constexpr int cu_tbaby_check_attack = 23935;
constexpr int cu_monster_tarbaby_spawn = 23936;
constexpr int cu_monster_tarbaby_spawner = 23937;
constexpr int cu_monster_tarbaby = 23938;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blob_death1_wav {62050}; // "blob/death1.wav"
constexpr game::StrImm blob_hit1_wav {62045}; // "blob/hit1.wav"
constexpr game::StrImm blob_idle_wav {76081}; // "blob/idle.wav"
constexpr game::StrImm blob_land1_wav {62046}; // "blob/land1.wav"
constexpr game::StrImm blob_sight1_wav {53641}; // "blob/sight1.wav"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_tarbaby_mdl {56450}; // "progs/tarbaby.mdl"
constexpr game::StrImm was_slimed_by_a_spawn {76082}; // "was slimed by a Spawn"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_m_tarbaby.qc:34
void cu_tbaby_idle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_idle);
	bool t0;
	// if (random() < 0.4)
	t0 = qbi::random () < 0.400000006f;
	if (t0)
	{
		// sound (self, cu_CHAN_BODY, "blob/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::blob_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_tarbaby.qc:103
float cu_tar_visible (Ent self, Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tar_visible);
	float t0;
	bool t1;
	// return (cu_alive(cu_e) && cu_visible(cu_e) && !cu_has_invis(cu_e));
	t0 = qc::cu_alive (cu_e);
	t1 = t0 != 0.0f;
	if (t1)
	{
		F (OFS_RETURN) = qc::cu_visible (self, cu_e);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = !qc::cu_has_invis (cu_e);
	}
	return t0 && t1;
}

// copper/cu_m_tarbaby.qc:108
float cu_Tar_Max ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Tar_Max);
	// if (cu_skill == 0) return 3;
	if (G->cu_skill == 0.0f)
	{
		return 3.0f;
	}
	// if (cu_skill == 3) return 7;
	if (G->cu_skill == 3.0f)
	{
		return 7.0f;
	}
	// return 5;
	return 5.0f;
}

// copper/cu_m_tarbaby.qc:115
void cu_Tar_Forget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Tar_Forget);
	float t0;
	// self.cu_customflags |= cu_CFL_OMNIVISION; // gain 360 vision in case we fall asleep in a corner
	game::self ().set (&qfields::cu_customflags,
	                   (float)((int)E (G->self)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
	// if (!self.cu_rad_time) // time to be RAD
	if (!QI (E (G->self)->cu_rad_time))
	{
		// self.cu_rad_time = time + 60;
		game::self ().set (&qfields::cu_rad_time, G->time + 60.0f);
	}
	// if (time < self.cu_rad_time)
	if (G->time < E (G->self)->cu_rad_time)
	{
		// return;
		return;
	}
	// if (!cu_tar_visible(self.enemy))
	t0 = qc::cu_tar_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	if (!QI (t0))
	{
		// if (cu_tar_visible(self.cu_oldenemy))
		t0 = qc::cu_tar_visible (game::self (), Ent (QI (E (G->self)->cu_oldenemy.bits ()))) != 0.0f;
		if (QI (t0))
		{
			// self.enemy = self.cu_oldenemy;
			game::self ().set (&qfields::enemy, E (G->self)->cu_oldenemy);
			// else
			// self.enemy = world;
		}
		else
		{
			game::self ().set (&qfields::enemy, G->world);
			// self.cu_oldenemy = world;
		}
		game::self ().set (&qfields::cu_oldenemy, G->world);
	}
	// if (!self.enemy)
	if (!E (G->self)->enemy)
	{
		// self.cu_rad_time = 0; // reset the clock
		game::self ().set (&qfields::cu_rad_time, 0.0f);
		// cu_ai_stand();
		qc::cu_ai_stand ();
	}
	// }
}

// copper/cu_m_tarbaby.qc:149
void cu_Tar_JumpTouchGround (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Tar_JumpTouchGround);
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// if (!checkbottom(self))
	t0 = bi::checkbottom (self);
	if (!QI (t0))
	{
		// if (self.flags & cu_FL_ONGROUND)
		if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.think = cu_tbaby_jump1;
			self.set (&qfields::think, G->cu_tbaby_jump1);
			// self.nextthink = time + 0.1;
			self.set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// return; // not on ground yet
		return;
	}
	// self.touch = cu_SUB_Null;
	self.set (&qfields::touch, G->cu_SUB_Null);
	// if (self.cu_cnt > cu_Tar_Max() && (!cu_tar_visible(self.enemy)))
	t0 = self->cu_cnt;
	t0 = t0 > qc::cu_Tar_Max ();
	if (QI (t0))
	{
		t1 = QI (!qc::cu_tar_visible (self, self->enemy));
	}
	if (t0 && QF (t1))
	{
		// self.think = cu_tbaby_run1;
		self.set (&qfields::think, G->cu_tbaby_run1);
		// self.cu_cnt = 0;
		self.set (&qfields::cu_cnt, 0.0f);
		// if (cu_skill < 3) cu_ai_attack_finished(1);
		if (G->cu_skill < 3.0f)
		{
			qc::cu_ai_attack_finished (self, 1.0f);
		}
		// else
		// self.think = cu_tbaby_jump1;
	}
	else
	{
		self.set (&qfields::think, G->cu_tbaby_jump1);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// copper/cu_m_tarbaby.qc:177
void cu_Tar_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Tar_JumpTouch);
	float cu_ldmg, t0, t1;
	// if (other.takedamage &&
	t0 = E (G->other)->takedamage;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		// other.classname != self.classname)
		t1 = QCPP_SNE (E (G->other)->classname, E (G->self)->classname);
	}
	if (t0 && t1)
	{
		// if ( vlen(self.velocity) > 400 )
		t0 = qbi::vlen (E (G->self)->velocity) > 400.0f;
		if (QI (t0))
		{
			// if (other.classname != "player" || time > self.cu_touch_time) // fix for landing on the player's head
			t0 = QCPP_SNE (E (G->other)->classname, qstr::player);
			if (!QI (t0))
			{
				t1 = G->time > E (G->self)->cu_touch_time;
			}
			if (t0 || t1)
			{
				// if (other.classname == "player")
				if (QCPP_SEQ (E (G->other)->classname, qstr::player))
				{
					// self.cu_touch_time = time + 0.2;
					game::self ().set (&qfields::cu_touch_time, G->time + 0.200000003f);
					// self.cu_cnt = cu_max(0, self.cu_cnt - 1);
					F (OFS_RETURN) = qc::cu_max (0.0f, E (G->self)->cu_cnt - 1.0f);
					game::self ().set (&qfields::cu_cnt, F (OFS_RETURN));
				}
				// self.cu_rad_time = time + 60;
				game::self ().set (&qfields::cu_rad_time, G->time + 60.0f);
				// cu_ldmg = 10 + 10*random();
				t0 = 10.0f * qbi::random ();
				cu_ldmg = 10.0f + t0;
				// cu_T_Damage (other, self, self, cu_ldmg);
				qc::cu_T_Damage (G->other, G->self, G->self, cu_ldmg, 0.0f);
				// sound (self, cu_CHAN_WEAPON, "blob/hit1.wav", 1, cu_ATTN_NORM);
				qc::sound (G->self, G->TRUE_, qstr::blob_hit1_wav, 1.0f, G->TRUE_);
			}
			// else
			// sound (self, cu_CHAN_WEAPON, "blob/land1.wav", 1, cu_ATTN_NORM);
		}
	}
	else
	{
		qc::sound (G->self, G->TRUE_, qstr::blob_land1_wav, 1.0f, G->TRUE_);
		// cu_Tar_JumpTouchGround();
	}
	qc::cu_Tar_JumpTouchGround (game::self ());
	// }
}

// copper/cu_m_tarbaby.qc:209
static void cu_tbaby_fly4_act (Ent self)
{
	QCPP_VM ();
	// void() cu_tbaby_fly4  =[ $fly4, cu_tbaby_fly1 ]
	// self.delay = self.delay + 1;
	self.set (&qfields::delay, self->delay + 1.0f);
	// if (self.delay == 4)
	if (self->delay == 4.0f)
	{
		// cu_tbaby_jump1 ();
		game::playFrame (G->cu_tbaby_jump1, self);
	}
	// }
}

// copper/cu_m_tarbaby.qc:223
static void cu_tbaby_jump5_act (Ent self)
{
	QCPP_VM ();
	// void() cu_tbaby_jump5  =[ $jump5, cu_tbaby_jump6  ]
	float t1;
	int t0;
	// self.movetype = cu_MOVETYPE_BOUNCE;
	self.set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// self.touch = cu_Tar_JumpTouch;
	self.set (&qfields::touch, G->cu_Tar_JumpTouch);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.velocity = v_forward * 600 + '0 0 200';
	self.set (&qfields::velocity, (G->v_forward * 600.0f) + glm::vec3 (0.0f, 0.0f, 200.0f));
	// self.velocity_z = self.velocity_z + random()*150;
	t0 = QI (self->velocity.z);
	t1 = qbi::random () * 150.0f;
	t0 = QI (QF (t0) + t1);
	QSETF (self, fld::velocity_z, 823200, QF (t0));
	// if (self.flags & cu_FL_ONGROUND)
	if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.flags = self.flags - cu_FL_ONGROUND;
		self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
	}
	// if (!cu_tar_visible(self.enemy))
	t0 = QI (qc::cu_tar_visible (self, self->enemy));
	if (!t0)
	{
		// self.cu_cnt = self.cu_cnt + 1;
		self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
	}
	// self.delay = 0;
	self.set (&qfields::delay, 0.0f);
	// self.cu_rad_time = time + 60;
	self.set (&qfields::cu_rad_time, G->time + 60.0f);
	// }
}

// copper/cu_m_tarbaby.qc:247
void cu_tbaby_pain (Ent self, Ent cu_attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_pain);
	float t0;
	int t1;
	// self.cu_rad_time = time + 60;
	self.set (&qfields::cu_rad_time, G->time + 60.0f);
	// if (cu_has_invis(cu_attacker) && self.cu_pain_finished < time)
	t0 = qc::cu_has_invis (cu_attacker);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (self->cu_pain_finished < G->time);
	}
	if (t0 && QF (t1))
	{
		// self.cu_pain_finished = time + 1;
		self.set (&qfields::cu_pain_finished, G->time + 1.0f);
		// self.cu_cnt = cu_Tar_Max();
		self.set (&qfields::cu_cnt, qc::cu_Tar_Max ());
		// cu_tbaby_jump1();
		game::playFrame (G->cu_tbaby_jump1, self);
		// return;
		return;
	}
	// self.cu_cnt = 0;
	self.set (&qfields::cu_cnt, 0.0f);
	// }
}

// copper/cu_m_tarbaby.qc:265
static void cu_tbaby_die2_act (Ent)
{
	QCPP_VM ();
	// void() cu_tbaby_die2 =[ $exp,  cu_tbaby_run1 ]
	// cu_T_RadiusDamage (self, self, 120, world, cu_DMGTYPE_EXPLOSION );
	qc::cu_T_RadiusDamage (G->self, G->self, 120.0f, G->world, G->TRUE_);
	// sound (self, cu_CHAN_VOICE, "blob/death1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::blob_death1_wav, 1.0f, G->TRUE_);
	// cu_BecomeTarExplosion ();
	qc::cu_BecomeTarExplosion (game::self ());
	// }
}

// copper/cu_m_tarbaby.qc:275
float cu_tbaby_check_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_check_attack);
	float cu_chance, t0;
	// if (cu_has_invis(self.enemy)) return cu_FALSE;
	t0 = qc::cu_has_invis (self->enemy) != 0.0f;
	if (QI (t0))
	{
		return 0.0f;
	}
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
	// if (!cu_CheckClearAttack()) return cu_FALSE;
	t0 = qc::cu_CheckClearAttack (self);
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
		// cu_chance = 0.1;
		cu_chance = 0.100000001f;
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

// copper/cu_m_tarbaby.qc:309
void cu_monster_tarbaby_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_tarbaby_spawn);
	// self.classname = "monster_tarbaby";
	game::self ().set (&qfields::classname, qstr::monster_tarbaby);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/tarbaby.mdl");
	bi::setmodel (G->self, qstr::progs_tarbaby_mdl);
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// self.health = 80;
	game::self ().set (&qfields::health, 80.0f);
	// self.yaw_speed = 30;
	game::self ().set (&qfields::yaw_speed, 30.0f);
	// self.cu_customflags |= cu_CFL_MELEEONLY;
	game::self ().set (&qfields::cu_customflags,
	                   (float)((int)E (G->self)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	// self.cu_th_stand = cu_tbaby_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_tbaby_stand1);
	// self.cu_th_walk = cu_tbaby_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_tbaby_walk1);
	// self.cu_th_run = cu_tbaby_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_tbaby_run1);
	// self.cu_th_missile = cu_tbaby_jump1;
	game::self ().set (&qfields::cu_th_missile, G->cu_tbaby_jump1);
	// self.cu_th_melee = cu_tbaby_jump1;
	game::self ().set (&qfields::cu_th_melee, G->cu_tbaby_jump1);
	// self.cu_th_die = cu_tbaby_die1;
	game::self ().set (&qfields::cu_th_die, G->cu_tbaby_die1);
	// self.cu_th_checkattack = cu_tbaby_check_attack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_tbaby_check_attack);
	// self.cu_th_pain = cu_tbaby_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_tbaby_pain);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was slimed by a Spawn";
		game::self ().set (&qfields::deathtype, qstr::was_slimed_by_a_spawn);
	}
	// cu_walkmonster_start ();
	qc::cu_walkmonster_start ();
	// }
}

// copper/cu_m_tarbaby.qc:338
void cu_monster_tarbaby_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_tarbaby_spawner);
	// void() cu_monster_tarbaby_spawner = {cu_mon_spawner_use(cu_monster_tarbaby_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_tarbaby_spawn);
}

/*cu:QUAKED monster_tarbaby (1 0 0) (-16 -16 -24) (16 16 24) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Spawn (Tarbaby), 80 health points.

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
// copper/cu_m_tarbaby.qc:360
void cu_monster_tarbaby ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_tarbaby);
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
	// precache_model2 ("progs/tarbaby.mdl");
	bi::precache_model2 (qstr::progs_tarbaby_mdl);
	// precache_sound2 ("blob/death1.wav");
	bi::precache_sound2 (qstr::blob_death1_wav);
	// precache_sound2 ("blob/hit1.wav");
	bi::precache_sound2 (qstr::blob_hit1_wav);
	// precache_sound2 ("blob/land1.wav");
	bi::precache_sound2 (qstr::blob_land1_wav);
	// precache_sound2 ("blob/sight1.wav");
	bi::precache_sound2 (qstr::blob_sight1_wav);
	// precache_sound2 ("blob/idle.wav");
	bi::precache_sound2 (qstr::blob_idle_wav);
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// self.health = 80;
	game::self ().set (&qfields::health, 80.0f);
	// if ( cu_monster_spawnsetup( cu_monster_tarbaby_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_tarbaby_spawner) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster (game::self (), 1.0f);
	// cu_monster_tarbaby_spawn();
	qc::cu_monster_tarbaby_spawn ();
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_tarbaby[] = {
	// copper/cu_m_tarbaby.qc:39
	{fnum::cu_tbaby_stand1, 0, fnum::cu_tbaby_stand1, [] (Ent) { qc::cu_ai_stand (); }}, // $walk1

	// copper/cu_m_tarbaby.qc:41
	{fnum::cu_tbaby_hang1, 0, fnum::cu_tbaby_hang1, [] (Ent) { qc::cu_ai_stand (); }}, // $walk1

	// copper/cu_m_tarbaby.qc:43
	{fnum::cu_tbaby_walk1, 0, fnum::cu_tbaby_walk2, [] (Ent) { qc::cu_ai_turn (); }}, // $walk1
	{fnum::cu_tbaby_walk2, 1, fnum::cu_tbaby_walk3, [] (Ent) { qc::cu_ai_turn (); }}, // $walk2
	{fnum::cu_tbaby_walk3, 2, fnum::cu_tbaby_walk4, [] (Ent) { qc::cu_ai_turn (); }}, // $walk3
	{fnum::cu_tbaby_walk4, 3, fnum::cu_tbaby_walk5, [] (Ent) { qc::cu_ai_turn (); }}, // $walk4
	{fnum::cu_tbaby_walk5, 4, fnum::cu_tbaby_walk6, [] (Ent) { qc::cu_ai_turn (); }}, // $walk5
	{fnum::cu_tbaby_walk6, 5, fnum::cu_tbaby_walk7, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $walk6
	{fnum::cu_tbaby_walk7, 6, fnum::cu_tbaby_walk8, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $walk7
	{fnum::cu_tbaby_walk8, 7, fnum::cu_tbaby_walk9, [] (Ent) { qc::cu_ai_walk (1.5f); }}, // $walk8
	{fnum::cu_tbaby_walk9, 8, fnum::cu_tbaby_walk10, [] (Ent) { qc::cu_ai_walk (2.5f); }}, // $walk9
	{fnum::cu_tbaby_walk10, 9, fnum::cu_tbaby_walk11, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk10
	{fnum::cu_tbaby_walk11, 10, fnum::cu_tbaby_walk12, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk11
	{fnum::cu_tbaby_walk12, 11, fnum::cu_tbaby_walk13, [] (Ent) { qc::cu_ai_walk (6.0f); }}, // $walk12
	{fnum::cu_tbaby_walk13, 12, fnum::cu_tbaby_walk14, [] (Ent) { qc::cu_ai_walk (7.0f); }}, // $walk13
	{fnum::cu_tbaby_walk14, 13, fnum::cu_tbaby_walk15, [] (Ent) { qc::cu_ai_walk (6.0f); qc::cu_tbaby_idle (game::self ()); }}, // $walk14
	{fnum::cu_tbaby_walk15, 14, fnum::cu_tbaby_walk16, [] (Ent) { qc::cu_ai_walk (5.0f); }}, // $walk15
	{fnum::cu_tbaby_walk16, 15, fnum::cu_tbaby_walk17, [] (Ent) { qc::cu_ai_turn (); }}, // $walk16
	{fnum::cu_tbaby_walk17, 16, fnum::cu_tbaby_walk18, [] (Ent) { qc::cu_ai_turn (); }}, // $walk17
	{fnum::cu_tbaby_walk18, 17, fnum::cu_tbaby_walk19, [] (Ent) { qc::cu_ai_turn (); }}, // $walk18
	{fnum::cu_tbaby_walk19, 18, fnum::cu_tbaby_walk20, [] (Ent) { qc::cu_ai_turn (); }}, // $walk19
	{fnum::cu_tbaby_walk20, 19, fnum::cu_tbaby_walk21, [] (Ent) { qc::cu_ai_turn (); }}, // $walk20
	{fnum::cu_tbaby_walk21, 20, fnum::cu_tbaby_walk22, [] (Ent) { qc::cu_ai_turn (); }}, // $walk21
	{fnum::cu_tbaby_walk22, 21, fnum::cu_tbaby_walk23, [] (Ent) { qc::cu_ai_turn (); }}, // $walk22
	{fnum::cu_tbaby_walk23, 22, fnum::cu_tbaby_walk24, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk23
	{fnum::cu_tbaby_walk24, 23, fnum::cu_tbaby_walk25, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $walk24
	{fnum::cu_tbaby_walk25, 24, fnum::cu_tbaby_walk1, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $walk25

	// copper/cu_m_tarbaby.qc:69
	{fnum::cu_tbaby_run1, 25, fnum::cu_tbaby_run2, [] (Ent self) { qc::cu_ai_face (self); qc::cu_Tar_Forget (); game::self ().set (&qfields::cu_cnt, 0.0f); }}, // $run1
	{fnum::cu_tbaby_run2, 26, fnum::cu_tbaby_run3, [] (Ent self) { qc::cu_ai_face (self); }}, // $run2
	{fnum::cu_tbaby_run3, 27, fnum::cu_tbaby_run4, [] (Ent self) { qc::cu_ai_face (self); }}, // $run3
	{fnum::cu_tbaby_run4, 28, fnum::cu_tbaby_run5, [] (Ent self) { qc::cu_ai_face (self); }}, // $run4
	{fnum::cu_tbaby_run5, 29, fnum::cu_tbaby_run6, [] (Ent self) { qc::cu_ai_face (self); }}, // $run5
	{fnum::cu_tbaby_run6, 30, fnum::cu_tbaby_run7, [] (Ent self) { qc::cu_ai_face (self); }}, // $run6
	{fnum::cu_tbaby_run7, 31, fnum::cu_tbaby_run8, [] (Ent) { qc::cu_ai_run (1.0f); }}, // $run7
	{fnum::cu_tbaby_run8, 32, fnum::cu_tbaby_run9, [] (Ent) { qc::cu_ai_run (1.0f); }}, // $run8
	{fnum::cu_tbaby_run9, 33, fnum::cu_tbaby_run10, [] (Ent) { qc::cu_ai_run (1.0f); }}, // $run9
	{fnum::cu_tbaby_run10, 34, fnum::cu_tbaby_run11, [] (Ent) { qc::cu_ai_run (2.0f); }}, // $run10
	{fnum::cu_tbaby_run11, 35, fnum::cu_tbaby_run12, [] (Ent) { qc::cu_ai_run (2.0f); }}, // $run11
	{fnum::cu_tbaby_run12, 36, fnum::cu_tbaby_run13, [] (Ent) { qc::cu_ai_run (3.0f); }}, // $run12
	{fnum::cu_tbaby_run13, 37, fnum::cu_tbaby_run14, [] (Ent) { qc::cu_ai_run (3.0f); }}, // $run13
	{fnum::cu_tbaby_run14, 38, fnum::cu_tbaby_run15, [] (Ent) { qc::cu_ai_run (1.0f); }}, // $run14
	{fnum::cu_tbaby_run15, 39, fnum::cu_tbaby_run16, [] (Ent self) { qc::cu_ai_face (self); qc::cu_tbaby_idle (self); }}, // $run15
	{fnum::cu_tbaby_run16, 40, fnum::cu_tbaby_run17, [] (Ent self) { qc::cu_ai_face (self); }}, // $run16
	{fnum::cu_tbaby_run17, 41, fnum::cu_tbaby_run18, [] (Ent) { qc::cu_ai_run (2.0f); }}, // $run17
	{fnum::cu_tbaby_run18, 42, fnum::cu_tbaby_run19, [] (Ent) { qc::cu_ai_run (4.0f); }}, // $run18
	{fnum::cu_tbaby_run19, 43, fnum::cu_tbaby_run20, [] (Ent) { qc::cu_ai_run (5.0f); }}, // $run19
	{fnum::cu_tbaby_run20, 44, fnum::cu_tbaby_run21, [] (Ent) { qc::cu_ai_run (1.0f); }}, // $run20
	{fnum::cu_tbaby_run21, 45, fnum::cu_tbaby_run22, [] (Ent) { qc::cu_ai_run (4.0f); }}, // $run21
	{fnum::cu_tbaby_run22, 46, fnum::cu_tbaby_run23, [] (Ent) { qc::cu_ai_run (2.0f); }}, // $run22
	{fnum::cu_tbaby_run23, 47, fnum::cu_tbaby_run24, [] (Ent) { qc::cu_ai_run (2.0f); }}, // $run23
	{fnum::cu_tbaby_run24, 48, fnum::cu_tbaby_run25, [] (Ent) { qc::cu_ai_run (1.0f); }}, // $run24
	{fnum::cu_tbaby_run25, 49, fnum::cu_tbaby_run1, [] (Ent) { qc::cu_ai_run (1.0f); }}, // $run25

	// copper/cu_m_tarbaby.qc:206
	{fnum::cu_tbaby_fly1, 56, fnum::cu_tbaby_fly2}, // $fly1
	{fnum::cu_tbaby_fly2, 57, fnum::cu_tbaby_fly3}, // $fly2
	{fnum::cu_tbaby_fly3, 58, fnum::cu_tbaby_fly4}, // $fly3
	{fnum::cu_tbaby_fly4, 59, fnum::cu_tbaby_fly1, cu_tbaby_fly4_act}, // $fly4

	// copper/cu_m_tarbaby.qc:219
	{fnum::cu_tbaby_jump1, 50, fnum::cu_tbaby_jump2, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); }}, // $jump1
	{fnum::cu_tbaby_jump2, 51, fnum::cu_tbaby_jump3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); }}, // $jump2
	{fnum::cu_tbaby_jump3, 52, fnum::cu_tbaby_jump4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); }}, // $jump3
	{fnum::cu_tbaby_jump4, 53, fnum::cu_tbaby_jump5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); }}, // $jump4
	{fnum::cu_tbaby_jump5, 54, fnum::cu_tbaby_jump6, cu_tbaby_jump5_act}, // $jump5
	{fnum::cu_tbaby_jump6, 55, fnum::cu_tbaby_fly1}, // $jump6

	// copper/cu_m_tarbaby.qc:262
	{fnum::cu_tbaby_die1, 60, fnum::cu_tbaby_die2, [] (Ent self) { self.set (&qfields::takedamage, 0.0f); }}, // $exp
	{fnum::cu_tbaby_die2, 60, fnum::cu_tbaby_run1, cu_tbaby_die2_act}, // $exp
};
// clang-format on
extern const game::FrameTable cu_m_tarbaby_frames {frames_cu_m_tarbaby, (int)Q_COUNTOF (frames_cu_m_tarbaby)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_tbaby_idle ()
{
	float* const qg = qcvm->globals;
	qc::cu_tbaby_idle (game::self ());
	QCPP_DONEG ();
}
void cu_tar_visible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_tar_visible (game::self (), Ent (I (OFS_PARM0)));
}
void cu_Tar_Max ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_Tar_Max ();
}
void cu_Tar_Forget ()
{
	float* const qg = qcvm->globals;
	qc::cu_Tar_Forget ();
	QCPP_DONEG ();
}
void cu_Tar_JumpTouchGround ()
{
	float* const qg = qcvm->globals;
	qc::cu_Tar_JumpTouchGround (game::self ());
	QCPP_DONEG ();
}
void cu_Tar_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::cu_Tar_JumpTouch ();
	QCPP_DONEG ();
}
void cu_tbaby_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_tbaby_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_tbaby_check_attack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_tbaby_check_attack (game::self ());
}
void cu_monster_tarbaby_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_tarbaby_spawn ();
	QCPP_DONEG ();
}
void cu_monster_tarbaby_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_tarbaby_spawner ();
	QCPP_DONEG ();
}
void cu_monster_tarbaby ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_tarbaby ();
	QCPP_DONEG ();
}
} // namespace qct
