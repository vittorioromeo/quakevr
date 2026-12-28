// orig_mon_demon.cpp -- the game code of QuakeC's orig_mon_demon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_demon.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/orig_mon_demon.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int demon1_stand1 = 4938;
constexpr int demon1_stand2 = 4939;
constexpr int demon1_stand3 = 4940;
constexpr int demon1_stand4 = 4941;
constexpr int demon1_stand5 = 4942;
constexpr int demon1_stand6 = 4943;
constexpr int demon1_stand7 = 4944;
constexpr int demon1_stand8 = 4945;
constexpr int demon1_stand9 = 4946;
constexpr int demon1_stand10 = 4947;
constexpr int demon1_stand11 = 4948;
constexpr int demon1_stand12 = 4949;
constexpr int demon1_stand13 = 4950;
constexpr int demon1_walk1 = 4951;
constexpr int demon1_walk2 = 4952;
constexpr int demon1_walk3 = 4953;
constexpr int demon1_walk4 = 4954;
constexpr int demon1_walk5 = 4955;
constexpr int demon1_walk6 = 4956;
constexpr int demon1_walk7 = 4957;
constexpr int demon1_walk8 = 4958;
constexpr int demon1_run1 = 4959;
constexpr int demon1_run2 = 4960;
constexpr int demon1_run3 = 4961;
constexpr int demon1_run4 = 4962;
constexpr int demon1_run5 = 4963;
constexpr int demon1_run6 = 4964;
constexpr int demon1_jump1 = 4965;
constexpr int demon1_jump2 = 4966;
constexpr int demon1_jump3 = 4967;
constexpr int demon1_jump4 = 4968;
constexpr int demon1_jump5 = 4969;
constexpr int demon1_jump6 = 4970;
constexpr int demon1_jump7 = 4971;
constexpr int demon1_jump8 = 4972;
constexpr int demon1_jump9 = 4973;
constexpr int demon1_jump10 = 4974;
constexpr int demon1_jump11 = 4975;
constexpr int demon1_jump12 = 4976;
constexpr int demon1_atta1 = 4977;
constexpr int demon1_atta2 = 4978;
constexpr int demon1_atta3 = 4979;
constexpr int demon1_atta4 = 4980;
constexpr int demon1_atta5 = 4981;
constexpr int demon1_atta6 = 4982;
constexpr int demon1_atta7 = 4983;
constexpr int demon1_atta8 = 4984;
constexpr int demon1_atta9 = 4985;
constexpr int demon1_atta10 = 4986;
constexpr int demon1_atta11 = 4987;
constexpr int demon1_atta12 = 4988;
constexpr int demon1_atta13 = 4989;
constexpr int demon1_atta14 = 4990;
constexpr int demon1_atta15 = 4991;
constexpr int demon1_pain1 = 4992;
constexpr int demon1_pain2 = 4993;
constexpr int demon1_pain3 = 4994;
constexpr int demon1_pain4 = 4995;
constexpr int demon1_pain5 = 4996;
constexpr int demon1_pain6 = 4997;
constexpr int demon1_pain = 4998;
constexpr int demon1_die1 = 4999;
constexpr int demon1_die2 = 5000;
constexpr int demon1_die3 = 5001;
constexpr int demon1_die4 = 5002;
constexpr int demon1_die5 = 5003;
constexpr int demon1_die6 = 5004;
constexpr int demon1_die7 = 5005;
constexpr int demon1_die8 = 5006;
constexpr int demon1_die9 = 5007;
constexpr int demon_die = 5008;
constexpr int Demon_MeleeAttack = 5009;
constexpr int monster_demon1 = 5010;
constexpr int CheckDemonMelee = 5011;
constexpr int CheckDemonJump = 5012;
constexpr int DemonCheckAttack = 5013;
constexpr int Demon_Melee = 5014;
constexpr int Demon_JumpTouch = 5015;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm demon_ddeath_wav {55572}; // "demon/ddeath.wav"
constexpr game::StrImm demon_dhit2_wav {55573}; // "demon/dhit2.wav"
constexpr game::StrImm demon_djump_wav {55574}; // "demon/djump.wav"
constexpr game::StrImm demon_dpain1_wav {55575}; // "demon/dpain1.wav"
constexpr game::StrImm demon_idle1_wav {55576}; // "demon/idle1.wav"
constexpr game::StrImm demon_sight2_wav {53632}; // "demon/sight2.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_demon_mdl {55468}; // "progs/demon.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_h_demon_mdl {53708}; // "progs/h_demon.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_demon.qc:48
static void demon1_walk1_act (Ent)
{
	QCPP_VM ();
	// void()    demon1_walk1    =[    $walk1,        demon1_walk2    ] {
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "demon/idle1.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::demon_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_walk(8);
	qc::ai_walk (8.0f);
	// };
}

// orig_mon_demon.qc:61
static void demon1_run1_act (Ent)
{
	QCPP_VM ();
	// void()    demon1_run1    =[    $run1,        demon1_run2    ] {
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "demon/idle1.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::demon_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_run(20);};
	qc::ai_run (20.0f);
}

// orig_mon_demon.qc:74
static void demon1_jump4_act (Ent self)
{
	QCPP_VM ();
	// void()    demon1_jump4    =[    $leap4,        demon1_jump5    ]
	// ai_face();
	qc::ai_face (self);
	// self.touch = Demon_JumpTouch;
	self.set (&qfields::touch, G->Demon_JumpTouch);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.origin_z = self.origin_z + 1;
	QSETF (self, fld::origin_z, 354883, self->origin.z + 1.0f);
	// self.velocity = v_forward * 600 + '0 0 250';
	self.set (&qfields::velocity, (G->v_forward * 600.0f) + glm::vec3 (0.0f, 0.0f, 250.0f));
	// if(self.flags & FL_ONGROUND)
	if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.flags = self.flags - FL_ONGROUND;
		self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
	}
	// };
}

// orig_mon_demon.qc:123
void demon1_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_pain);
	int t0;
	// if(self.touch == Demon_JumpTouch)
	if (self->touch == G->Demon_JumpTouch)
	{
		// return;
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// self.pain_finished = time + 1;
	self.set (&qfields::pain_finished, G->time + 1.0f);
	// sound(self, CHAN_VOICE, "demon/dpain1.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::demon_dpain1_wav, 1.0f, G->TRUE_);
	// if(random()*200 > damage)
	t0 = QI (qbi::random () * 200.0f);
	if (QF (t0) > damage)
	{
		// return;        // didn't flinch
		return;
	}
	// demon1_pain1();
	game::playFrame (G->demon1_pain1);
	// };
}

// orig_mon_demon.qc:152
void demon_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon_die);
	// if(self.health < -80)
	if (self->health < -80.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_demon.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_demon_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// return;
		return;
	}
	// demon1_die1();
	game::playFrame (G->demon1_die1, self);
	// };
}

// orig_mon_demon.qc:170
void Demon_MeleeAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Demon_MeleeAttack);
	// demon1_atta1();
	game::playFrame (G->demon1_atta1);
	// };
}

/*QUAKED monster_demon1 (1 0 0) (-32 -32 -24) (32 32 64) Ambush

*/
// orig_mon_demon.qc:179
void monster_demon1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_demon1);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_demon, $death9, $death1, -1, -1); // VR: knocked down (vr_knockdown.qc): its death backwards
	qc::VR_Knockdown_SetupReverse (self, G->cvarh_vr_knockdown_chance_demon, 53.0f, 45.0f, -1.0f, -1.0f);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(VR_SF_SpawnInhibited()) return; // (the ruleset's coop bits, as every other monster's: it had none)
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// precache_model("progs/demon.mdl");
	bi::precache_model (qstr::progs_demon_mdl);
	// precache_model("progs/h_demon.mdl");
	bi::precache_model (qstr::progs_h_demon_mdl);
	// precache_sound("demon/ddeath.wav");
	bi::precache_sound (qstr::demon_ddeath_wav);
	// precache_sound("demon/dhit2.wav");
	bi::precache_sound (qstr::demon_dhit2_wav);
	// precache_sound("demon/djump.wav");
	bi::precache_sound (qstr::demon_djump_wav);
	// precache_sound("demon/dpain1.wav");
	bi::precache_sound (qstr::demon_dpain1_wav);
	// precache_sound("demon/idle1.wav");
	bi::precache_sound (qstr::demon_idle1_wav);
	// precache_sound("demon/sight2.wav");
	bi::precache_sound (qstr::demon_sight2_wav);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !self->cnt)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// self.health = 300;
	self.set (&qfields::health, 300.0f);
	// self.th_stand = demon1_stand1;
	self.set (&qfields::th_stand, G->demon1_stand1);
	// self.th_walk = demon1_walk1;
	self.set (&qfields::th_walk, G->demon1_walk1);
	// self.th_run = demon1_run1;
	self.set (&qfields::th_run, G->demon1_run1);
	// self.th_die = demon_die;
	self.set (&qfields::th_die, G->demon_die);
	// self.th_melee = Demon_MeleeAttack;        // one of two attacks
	self.set (&qfields::th_melee, G->Demon_MeleeAttack);
	// self.th_missile = demon1_jump1;            // jump attack
	self.set (&qfields::th_missile, G->demon1_jump1);
	// self.th_pain = demon1_pain;
	self.set (&qfields::th_pain, G->demon1_pain);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = demon1_start;
		self.set (&qfields::use, G->demon1_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/demon.mdl");
	bi::setmodel (self, qstr::progs_demon_mdl);
	// setsize(self, '-16 -16 -24', '16 16 24');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 24.0f));
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}

// orig_mon_demon.qc:247
float CheckDemonMelee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckDemonMelee);
	// if(enemy_range == RANGE_MELEE && !VR_NAV_MeleeOff()) // QVR: not at a foe on another level it can walk to
	if (G->enemy_range == G->cVR_OffHand && !qc::VR_NAV_MeleeOff (self))
	{
		// self.attack_state = AS_MELEE;
		self.set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// orig_mon_demon.qc:263
float CheckDemonJump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckDemonJump);
	float d, t1, t2;
	glm::vec3 dist;
	// if(self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
	t1 = self->origin.z + self->mins.z;
	t2 = E (self->enemy)->origin.z + E (self->enemy)->mins.z;
	// + 0.75 * self.enemy.size_z)
	if (t1 > (t2 + (0.75f * E (self->enemy)->size.z)))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
	t1 = self->origin.z + self->maxs.z;
	t2 = E (self->enemy)->origin.z + E (self->enemy)->mins.z;
	// + 0.25 * self.enemy.size_z)
	if (t1 < (t2 + (0.25f * E (self->enemy)->size.z)))
	{
		// return FALSE;
		return 0.0f;
	}
	// dist = self.enemy.origin - self.origin;
	dist = E (self->enemy)->origin - self->origin;
	// dist_z = 0;
	dist.z = 0.0f;
	// d = vlen(dist);
	d = qbi::vlen (dist);
	// if(d < 100)
	if (d < 100.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(d > 200)
	if (d > 200.0f)
	{
		// if(random() < 0.9)
		t1 = qbi::random () < 0.899999976f;
		if (QI (t1))
		{
			// return FALSE;
			return 0.0f;
		}
		// return TRUE;
	}
	return G->TRUE_;
}

// orig_mon_demon.qc:293
float DemonCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DemonCheckAttack);
	float t0;
	// if(CheckDemonMelee ())
	t0 = qc::CheckDemonMelee (self) != 0.0f;
	if (QI (t0))
	{
		// self.attack_state = AS_MELEE;
		self.set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return TRUE;
		return G->TRUE_;
	}
	// if(CheckDemonJump ())
	t0 = qc::CheckDemonJump (self) != 0.0f;
	if (QI (t0))
	{
		// self.attack_state = AS_MISSILE;
		self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// sound(self, CHAN_VOICE, "demon/djump.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::demon_djump_wav, 1.0f, G->TRUE_);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// orig_mon_demon.qc:315
void Demon_Melee (float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Demon_Melee);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// VR_MeleeArc_Face(); // QVR: (melee arc: fight.qc)
	qc::VR_MeleeArc_Face (game::self ());
	// walkmove(self.ideal_yaw, 12);    // allow a little closing
	bi::walkmove (E (G->self)->ideal_yaw, 12.0f);
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, TRUE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, G->cVR_OffHand, G->TRUE_));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc, CanDamage: fight.qc VR_MeleeBlow)
		return;
	}
	// sound(self, CHAN_WEAPON, "demon/dhit2.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::demon_dhit2_wav, 1.0f, G->TRUE_);
	// ldmg = 10 + 5*random();
	t0 = QI (5.0f * qbi::random ());
	ldmg = 10.0f + QF (t0);
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// SpawnMeatSpray (self.origin + v_forward*16, side * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	qc::SpawnMeatSpray (game::self (), v0, side * G->v_right);
	// };
}

// orig_mon_demon.qc:337
void Demon_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Demon_JumpTouch);
	float ldmg, t0;
	// if(self.health <= 0)
	if (E (G->self)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// if(vlen(self.velocity) > 400)
		t0 = qbi::vlen (E (G->self)->velocity) > 400.0f;
		if (QI (t0))
		{
			// ldmg = 40 + 10*random();
			t0 = 10.0f * qbi::random ();
			ldmg = 40.0f + t0;
			// VR_MeleeBlow_Leap(); // QVR: (printed: vr_enemy_melee_arc_debug)
			qc::VR_MeleeBlow_Leap (game::self ());
			// T_Damage(other, self, self, ldmg);
			qc::T_Damage (G->other, G->self, G->self, ldmg);
			// if(VR_Leap_BlowEnded())
			t0 = qc::VR_Leap_BlowEnded (game::self ()) != 0.0f;
			if (QI (t0))
			{
				// return; // a parry owns the recovery think, its death its dying (VR_Leap_BlowEnded)
				return;
			}
			// if(!checkbottom(self))
		}
	}
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if(self.flags & FL_ONGROUND)
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.touch = SUB_Null;
			game::self ().set (&qfields::touch, G->SUB_Null);
			// self.think = demon1_jump1;
			game::self ().set (&qfields::think, G->demon1_jump1);
			// self.nextthink = time + 0.1;
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// return;    // not on ground yet
		return;
	}
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// self.think = demon1_jump11;
	game::self ().set (&qfields::think, G->demon1_jump11);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_demon[] = {
	// orig_mon_demon.qc:34
	{fnum::demon1_stand1, 0, fnum::demon1_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::demon1_stand2, 1, fnum::demon1_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::demon1_stand3, 2, fnum::demon1_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::demon1_stand4, 3, fnum::demon1_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::demon1_stand5, 4, fnum::demon1_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::demon1_stand6, 5, fnum::demon1_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::demon1_stand7, 6, fnum::demon1_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::demon1_stand8, 7, fnum::demon1_stand9, [] (Ent) { qc::ai_stand (); }}, // $stand8
	{fnum::demon1_stand9, 8, fnum::demon1_stand10, [] (Ent) { qc::ai_stand (); }}, // $stand9
	{fnum::demon1_stand10, 9, fnum::demon1_stand11, [] (Ent) { qc::ai_stand (); }}, // $stand10
	{fnum::demon1_stand11, 10, fnum::demon1_stand12, [] (Ent) { qc::ai_stand (); }}, // $stand11
	{fnum::demon1_stand12, 11, fnum::demon1_stand13, [] (Ent) { qc::ai_stand (); }}, // $stand12
	{fnum::demon1_stand13, 12, fnum::demon1_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand13

	// orig_mon_demon.qc:48
	{fnum::demon1_walk1, 13, fnum::demon1_walk2, demon1_walk1_act}, // $walk1
	{fnum::demon1_walk2, 14, fnum::demon1_walk3, [] (Ent) { qc::ai_walk (6.0f); }}, // $walk2
	{fnum::demon1_walk3, 15, fnum::demon1_walk4, [] (Ent) { qc::ai_walk (6.0f); }}, // $walk3
	{fnum::demon1_walk4, 16, fnum::demon1_walk5, [] (Ent) { qc::ai_walk (7.0f); }}, // $walk4
	{fnum::demon1_walk5, 17, fnum::demon1_walk6, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk5
	{fnum::demon1_walk6, 18, fnum::demon1_walk7, [] (Ent) { qc::ai_walk (6.0f); }}, // $walk6
	{fnum::demon1_walk7, 19, fnum::demon1_walk8, [] (Ent) { qc::ai_walk (10.0f); }}, // $walk7
	{fnum::demon1_walk8, 20, fnum::demon1_walk1, [] (Ent) { qc::ai_walk (10.0f); }}, // $walk8

	// orig_mon_demon.qc:61
	{fnum::demon1_run1, 21, fnum::demon1_run2, demon1_run1_act}, // $run1
	{fnum::demon1_run2, 22, fnum::demon1_run3, [] (Ent) { qc::ai_run (15.0f); }}, // $run2
	{fnum::demon1_run3, 23, fnum::demon1_run4, [] (Ent) { qc::ai_run (36.0f); }}, // $run3
	{fnum::demon1_run4, 24, fnum::demon1_run5, [] (Ent) { qc::ai_run (20.0f); }}, // $run4
	{fnum::demon1_run5, 25, fnum::demon1_run6, [] (Ent) { qc::ai_run (15.0f); }}, // $run5
	{fnum::demon1_run6, 26, fnum::demon1_run1, [] (Ent) { qc::ai_run (36.0f); }}, // $run6

	// orig_mon_demon.qc:71
	{fnum::demon1_jump1, 27, fnum::demon1_jump2, [] (Ent self) { qc::ai_face (self); }}, // $leap1
	{fnum::demon1_jump2, 28, fnum::demon1_jump3, [] (Ent self) { qc::ai_face (self); }}, // $leap2
	{fnum::demon1_jump3, 29, fnum::demon1_jump4, [] (Ent self) { qc::ai_face (self); }}, // $leap3
	{fnum::demon1_jump4, 30, fnum::demon1_jump5, demon1_jump4_act}, // $leap4
	{fnum::demon1_jump5, 31, fnum::demon1_jump6}, // $leap5
	{fnum::demon1_jump6, 32, fnum::demon1_jump7}, // $leap6
	{fnum::demon1_jump7, 33, fnum::demon1_jump8}, // $leap7
	{fnum::demon1_jump8, 34, fnum::demon1_jump9}, // $leap8
	{fnum::demon1_jump9, 35, fnum::demon1_jump10}, // $leap9
	{fnum::demon1_jump10, 36, fnum::demon1_jump1, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 3.0f); }}, // $leap10
	{fnum::demon1_jump11, 37, fnum::demon1_jump12}, // $leap11
	{fnum::demon1_jump12, 38, fnum::demon1_run1}, // $leap12

	// orig_mon_demon.qc:99
	{fnum::demon1_atta1, 54, fnum::demon1_atta2, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $attacka1
	{fnum::demon1_atta2, 55, fnum::demon1_atta3, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attacka2
	{fnum::demon1_atta3, 56, fnum::demon1_atta4, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attacka3
	{fnum::demon1_atta4, 57, fnum::demon1_atta5, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $attacka4
	{fnum::demon1_atta5, 58, fnum::demon1_atta6, [] (Ent self) { qc::ai_charge (self, 2.0f); qc::Demon_Melee (200.0f); }}, // $attacka5
	{fnum::demon1_atta6, 59, fnum::demon1_atta7, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $attacka6
	{fnum::demon1_atta7, 60, fnum::demon1_atta8, [] (Ent self) { qc::ai_charge (self, 6.0f); }}, // $attacka7
	{fnum::demon1_atta8, 61, fnum::demon1_atta9, [] (Ent self) { qc::ai_charge (self, 8.0f); }}, // $attacka8
	{fnum::demon1_atta9, 62, fnum::demon1_atta10, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $attacka9
	{fnum::demon1_atta10, 63, fnum::demon1_atta11, [] (Ent self) { qc::ai_charge (self, 2.0f); }}, // $attacka10
	{fnum::demon1_atta11, 64, fnum::demon1_atta12, [] (Ent) { qc::Demon_Melee (-200.0f); }}, // $attacka11
	{fnum::demon1_atta12, 65, fnum::demon1_atta13, [] (Ent self) { qc::ai_charge (self, 5.0f); }}, // $attacka12
	{fnum::demon1_atta13, 66, fnum::demon1_atta14, [] (Ent self) { qc::ai_charge (self, 8.0f); }}, // $attacka13
	{fnum::demon1_atta14, 67, fnum::demon1_atta15, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $attacka14
	{fnum::demon1_atta15, 68, fnum::demon1_run1, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $attacka15

	// orig_mon_demon.qc:115
	{fnum::demon1_pain1, 39, fnum::demon1_pain2}, // $pain1
	{fnum::demon1_pain2, 40, fnum::demon1_pain3}, // $pain2
	{fnum::demon1_pain3, 41, fnum::demon1_pain4}, // $pain3
	{fnum::demon1_pain4, 42, fnum::demon1_pain5}, // $pain4
	{fnum::demon1_pain5, 43, fnum::demon1_pain6}, // $pain5
	{fnum::demon1_pain6, 44, fnum::demon1_run1}, // $pain6

	// orig_mon_demon.qc:139
	{fnum::demon1_die1, 45, fnum::demon1_die2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::demon_ddeath_wav, 1.0f, G->TRUE_); }}, // $death1
	{fnum::demon1_die2, 46, fnum::demon1_die3}, // $death2
	{fnum::demon1_die3, 47, fnum::demon1_die4}, // $death3
	{fnum::demon1_die4, 48, fnum::demon1_die5}, // $death4
	{fnum::demon1_die5, 49, fnum::demon1_die6}, // $death5
	{fnum::demon1_die6, 50, fnum::demon1_die7, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death6
	{fnum::demon1_die7, 51, fnum::demon1_die8}, // $death7
	{fnum::demon1_die8, 52, fnum::demon1_die9}, // $death8
	{fnum::demon1_die9, 53, fnum::demon1_die9, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death9
};
// clang-format on
extern const game::FrameTable orig_mon_demon_frames {frames_orig_mon_demon, (int)Q_COUNTOF (frames_orig_mon_demon)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void demon1_pain ()
{
	float* const qg = qcvm->globals;
	qc::demon1_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void demon_die ()
{
	float* const qg = qcvm->globals;
	qc::demon_die (game::self ());
	QCPP_DONEG ();
}
void Demon_MeleeAttack ()
{
	float* const qg = qcvm->globals;
	qc::Demon_MeleeAttack ();
	QCPP_DONEG ();
}
void monster_demon1 ()
{
	float* const qg = qcvm->globals;
	qc::monster_demon1 (game::self ());
	QCPP_DONEG ();
}
void CheckDemonMelee ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::CheckDemonMelee (game::self ());
}
void CheckDemonJump ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::CheckDemonJump (game::self ());
}
void DemonCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DemonCheckAttack (game::self ());
}
void Demon_Melee ()
{
	float* const qg = qcvm->globals;
	qc::Demon_Melee (F (OFS_PARM0));
	QCPP_DONEG ();
}
void Demon_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::Demon_JumpTouch ();
	QCPP_DONEG ();
}
} // namespace qct
