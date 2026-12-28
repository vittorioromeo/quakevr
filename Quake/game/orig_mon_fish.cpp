// orig_mon_fish.cpp -- the game code of QuakeC's orig_mon_fish.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_fish.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "gview/orig_mon_fish.h"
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
constexpr int f_stand1 = 5229;
constexpr int f_stand2 = 5230;
constexpr int f_stand3 = 5231;
constexpr int f_stand4 = 5232;
constexpr int f_stand5 = 5233;
constexpr int f_stand6 = 5234;
constexpr int f_stand7 = 5235;
constexpr int f_stand8 = 5236;
constexpr int f_stand9 = 5237;
constexpr int f_stand10 = 5238;
constexpr int f_stand11 = 5239;
constexpr int f_stand12 = 5240;
constexpr int f_stand13 = 5241;
constexpr int f_stand14 = 5242;
constexpr int f_stand15 = 5243;
constexpr int f_stand16 = 5244;
constexpr int f_stand17 = 5245;
constexpr int f_stand18 = 5246;
constexpr int f_walk1 = 5247;
constexpr int f_walk2 = 5248;
constexpr int f_walk3 = 5249;
constexpr int f_walk4 = 5250;
constexpr int f_walk5 = 5251;
constexpr int f_walk6 = 5252;
constexpr int f_walk7 = 5253;
constexpr int f_walk8 = 5254;
constexpr int f_walk9 = 5255;
constexpr int f_walk10 = 5256;
constexpr int f_walk11 = 5257;
constexpr int f_walk12 = 5258;
constexpr int f_walk13 = 5259;
constexpr int f_walk14 = 5260;
constexpr int f_walk15 = 5261;
constexpr int f_walk16 = 5262;
constexpr int f_walk17 = 5263;
constexpr int f_walk18 = 5264;
constexpr int f_run1 = 5265;
constexpr int f_run2 = 5266;
constexpr int f_run3 = 5267;
constexpr int f_run4 = 5268;
constexpr int f_run5 = 5269;
constexpr int f_run6 = 5270;
constexpr int f_run7 = 5271;
constexpr int f_run8 = 5272;
constexpr int f_run9 = 5273;
constexpr int fish_melee = 5274;
constexpr int f_attack1 = 5275;
constexpr int f_attack2 = 5276;
constexpr int f_attack3 = 5277;
constexpr int f_attack4 = 5278;
constexpr int f_attack5 = 5279;
constexpr int f_attack6 = 5280;
constexpr int f_attack7 = 5281;
constexpr int f_attack8 = 5282;
constexpr int f_attack9 = 5283;
constexpr int f_attack10 = 5284;
constexpr int f_attack11 = 5285;
constexpr int f_attack12 = 5286;
constexpr int f_attack13 = 5287;
constexpr int f_attack14 = 5288;
constexpr int f_attack15 = 5289;
constexpr int f_attack16 = 5290;
constexpr int f_attack17 = 5291;
constexpr int f_attack18 = 5292;
constexpr int f_death1 = 5293;
constexpr int f_death2 = 5294;
constexpr int f_death3 = 5295;
constexpr int f_death4 = 5296;
constexpr int f_death5 = 5297;
constexpr int f_death6 = 5298;
constexpr int f_death7 = 5299;
constexpr int f_death8 = 5300;
constexpr int f_death9 = 5301;
constexpr int f_death10 = 5302;
constexpr int f_death11 = 5303;
constexpr int f_death12 = 5304;
constexpr int f_death13 = 5305;
constexpr int f_death14 = 5306;
constexpr int f_death15 = 5307;
constexpr int f_death16 = 5308;
constexpr int f_death17 = 5309;
constexpr int f_death18 = 5310;
constexpr int f_death19 = 5311;
constexpr int f_death20 = 5312;
constexpr int f_death21 = 5313;
constexpr int fish_die = 5314;
constexpr int f_pain1 = 5315;
constexpr int f_pain2 = 5316;
constexpr int f_pain3 = 5317;
constexpr int f_pain4 = 5318;
constexpr int f_pain5 = 5319;
constexpr int f_pain6 = 5320;
constexpr int f_pain7 = 5321;
constexpr int f_pain8 = 5322;
constexpr int f_pain9 = 5323;
constexpr int fish_pain = 5324;
constexpr int monster_fish = 5325;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm fish_bite_wav {61966}; // "fish/bite.wav"
constexpr game::StrImm fish_death_wav {61967}; // "fish/death.wav"
constexpr game::StrImm fish_idle_wav {61965}; // "fish/idle.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_fish_mdl {55471}; // "progs/fish.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_fish.qc:59
static void f_run1_act (Ent)
{
	QCPP_VM ();
	// void() f_run1  =[      $swim1, f_run2 ] {ai_run(12);
	bool t0;
	qc::ai_run (12.0f);
	// if(random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "fish/idle.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::fish_idle_wav, 1.0f, G->TRUE_);
	}
	// };
}

// orig_mon_fish.qc:73
void fish_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fish_melee);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;        // removed before stroke
		return;
	}
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(60, FALSE, FALSE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 60.0f, G->cVR_OffHand, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		return;
	}
	// sound(self, CHAN_VOICE, "fish/bite.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::fish_bite_wav, 1.0f, G->TRUE_);
	// ldmg = (random() + random()) * 3;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ldmg = QF (t0) * 3.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// };
}

// orig_mon_fish.qc:138
void fish_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fish_die);
	// if(self.health < -20)
	if (self->health < -20.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// self.think = SUB_Remove;
		self.set (&qfields::think, G->SUB_Remove);
		// self.nextthink= time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// f_death1();
	game::playFrame (G->f_death1, self);
	// };
}

// orig_mon_fish.qc:166
void fish_pain (Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fish_pain);
	// f_pain1();
	game::playFrame (G->f_pain1);
	// };
}

/*QUAKED monster_fish (1 0 0) (-16 -16 -24) (16 16 24) Ambush
*/
// orig_mon_fish.qc:177
void monster_fish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_fish);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model2("progs/fish.mdl");
	bi::precache_model2 (qstr::progs_fish_mdl);
	// precache_sound2("fish/death.wav");
	bi::precache_sound2 (qstr::fish_death_wav);
	// precache_sound2("fish/bite.wav");
	bi::precache_sound2 (qstr::fish_bite_wav);
	// precache_sound2("fish/idle.wav");
	bi::precache_sound2 (qstr::fish_idle_wav);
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
	// self.health = 25;
	self.set (&qfields::health, 25.0f);
	// self.th_stand = f_stand1;
	self.set (&qfields::th_stand, G->f_stand1);
	// self.th_walk = f_walk1;
	self.set (&qfields::th_walk, G->f_walk1);
	// self.th_run = f_run1;
	self.set (&qfields::th_run, G->f_run1);
	// self.th_die = fish_die;
	self.set (&qfields::th_die, G->fish_die);
	// self.th_pain = fish_pain;
	self.set (&qfields::th_pain, G->fish_pain);
	// self.th_melee = f_attack1;
	self.set (&qfields::th_melee, G->f_attack1);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = fish_start;
		self.set (&qfields::use, G->fish_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/fish.mdl");
	bi::setmodel (self, qstr::progs_fish_mdl);
	// setsize(self, '-16 -16 -24', '16 16 24');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 24.0f));
	// swimmonster_start();
	qc::swimmonster_start (self);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_fish[] = {
	// orig_mon_fish.qc:21
	{fnum::f_stand1, 39, fnum::f_stand2, [] (Ent) { qc::ai_stand (); }}, // $swim1
	{fnum::f_stand2, 40, fnum::f_stand3, [] (Ent) { qc::ai_stand (); }}, // $swim2
	{fnum::f_stand3, 41, fnum::f_stand4, [] (Ent) { qc::ai_stand (); }}, // $swim3
	{fnum::f_stand4, 42, fnum::f_stand5, [] (Ent) { qc::ai_stand (); }}, // $swim4
	{fnum::f_stand5, 43, fnum::f_stand6, [] (Ent) { qc::ai_stand (); }}, // $swim5
	{fnum::f_stand6, 44, fnum::f_stand7, [] (Ent) { qc::ai_stand (); }}, // $swim6
	{fnum::f_stand7, 45, fnum::f_stand8, [] (Ent) { qc::ai_stand (); }}, // $swim7
	{fnum::f_stand8, 46, fnum::f_stand9, [] (Ent) { qc::ai_stand (); }}, // $swim8
	{fnum::f_stand9, 47, fnum::f_stand10, [] (Ent) { qc::ai_stand (); }}, // $swim9
	{fnum::f_stand10, 48, fnum::f_stand11, [] (Ent) { qc::ai_stand (); }}, // $swim10
	{fnum::f_stand11, 49, fnum::f_stand12, [] (Ent) { qc::ai_stand (); }}, // $swim11
	{fnum::f_stand12, 50, fnum::f_stand13, [] (Ent) { qc::ai_stand (); }}, // $swim12
	{fnum::f_stand13, 51, fnum::f_stand14, [] (Ent) { qc::ai_stand (); }}, // $swim13
	{fnum::f_stand14, 52, fnum::f_stand15, [] (Ent) { qc::ai_stand (); }}, // $swim14
	{fnum::f_stand15, 53, fnum::f_stand16, [] (Ent) { qc::ai_stand (); }}, // $swim15
	{fnum::f_stand16, 54, fnum::f_stand17, [] (Ent) { qc::ai_stand (); }}, // $swim16
	{fnum::f_stand17, 55, fnum::f_stand18, [] (Ent) { qc::ai_stand (); }}, // $swim17
	{fnum::f_stand18, 56, fnum::f_stand1, [] (Ent) { qc::ai_stand (); }}, // $swim18

	// orig_mon_fish.qc:40
	{fnum::f_walk1, 39, fnum::f_walk2, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim1
	{fnum::f_walk2, 40, fnum::f_walk3, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim2
	{fnum::f_walk3, 41, fnum::f_walk4, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim3
	{fnum::f_walk4, 42, fnum::f_walk5, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim4
	{fnum::f_walk5, 43, fnum::f_walk6, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim5
	{fnum::f_walk6, 44, fnum::f_walk7, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim6
	{fnum::f_walk7, 45, fnum::f_walk8, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim7
	{fnum::f_walk8, 46, fnum::f_walk9, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim8
	{fnum::f_walk9, 47, fnum::f_walk10, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim9
	{fnum::f_walk10, 48, fnum::f_walk11, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim10
	{fnum::f_walk11, 49, fnum::f_walk12, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim11
	{fnum::f_walk12, 50, fnum::f_walk13, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim12
	{fnum::f_walk13, 51, fnum::f_walk14, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim13
	{fnum::f_walk14, 52, fnum::f_walk15, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim14
	{fnum::f_walk15, 53, fnum::f_walk16, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim15
	{fnum::f_walk16, 54, fnum::f_walk17, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim16
	{fnum::f_walk17, 55, fnum::f_walk18, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim17
	{fnum::f_walk18, 56, fnum::f_walk1, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim18

	// orig_mon_fish.qc:59
	{fnum::f_run1, 39, fnum::f_run2, f_run1_act}, // $swim1
	{fnum::f_run2, 41, fnum::f_run3, [] (Ent) { qc::ai_run (12.0f); }}, // $swim3
	{fnum::f_run3, 43, fnum::f_run4, [] (Ent) { qc::ai_run (12.0f); }}, // $swim5
	{fnum::f_run4, 45, fnum::f_run5, [] (Ent) { qc::ai_run (12.0f); }}, // $swim7
	{fnum::f_run5, 47, fnum::f_run6, [] (Ent) { qc::ai_run (12.0f); }}, // $swim9
	{fnum::f_run6, 49, fnum::f_run7, [] (Ent) { qc::ai_run (12.0f); }}, // $swim11
	{fnum::f_run7, 51, fnum::f_run8, [] (Ent) { qc::ai_run (12.0f); }}, // $swim13
	{fnum::f_run8, 53, fnum::f_run9, [] (Ent) { qc::ai_run (12.0f); }}, // $swim15
	{fnum::f_run9, 55, fnum::f_run1, [] (Ent) { qc::ai_run (12.0f); }}, // $swim17

	// orig_mon_fish.qc:90
	{fnum::f_attack1, 0, fnum::f_attack2, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack1
	{fnum::f_attack2, 1, fnum::f_attack3, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack2
	{fnum::f_attack3, 2, fnum::f_attack4, [] (Ent) { qc::fish_melee (); }}, // $attack3
	{fnum::f_attack4, 3, fnum::f_attack5, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack4
	{fnum::f_attack5, 4, fnum::f_attack6, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack5
	{fnum::f_attack6, 5, fnum::f_attack7, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack6
	{fnum::f_attack7, 6, fnum::f_attack8, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack7
	{fnum::f_attack8, 7, fnum::f_attack9, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack8
	{fnum::f_attack9, 8, fnum::f_attack10, [] (Ent) { qc::fish_melee (); }}, // $attack9
	{fnum::f_attack10, 9, fnum::f_attack11, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack10
	{fnum::f_attack11, 10, fnum::f_attack12, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack11
	{fnum::f_attack12, 11, fnum::f_attack13, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack12
	{fnum::f_attack13, 12, fnum::f_attack14, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack13
	{fnum::f_attack14, 13, fnum::f_attack15, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack14
	{fnum::f_attack15, 14, fnum::f_attack16, [] (Ent) { qc::fish_melee (); }}, // $attack15
	{fnum::f_attack16, 15, fnum::f_attack17, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack16
	{fnum::f_attack17, 16, fnum::f_attack18, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack17
	{fnum::f_attack18, 17, fnum::f_run1, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack18

	// orig_mon_fish.qc:109
	{fnum::f_death1, 18, fnum::f_death2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::fish_death_wav, 1.0f, G->TRUE_); }}, // $death1
	{fnum::f_death2, 19, fnum::f_death3}, // $death2
	{fnum::f_death3, 20, fnum::f_death4}, // $death3
	{fnum::f_death4, 21, fnum::f_death5}, // $death4
	{fnum::f_death5, 22, fnum::f_death6, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death5
	{fnum::f_death6, 23, fnum::f_death7}, // $death6
	{fnum::f_death7, 24, fnum::f_death8}, // $death7
	{fnum::f_death8, 25, fnum::f_death9}, // $death8
	{fnum::f_death9, 26, fnum::f_death10}, // $death9
	{fnum::f_death10, 27, fnum::f_death11}, // $death10
	{fnum::f_death11, 28, fnum::f_death12}, // $death11
	{fnum::f_death12, 29, fnum::f_death13}, // $death12
	{fnum::f_death13, 30, fnum::f_death14}, // $death13
	{fnum::f_death14, 31, fnum::f_death15}, // $death14
	{fnum::f_death15, 32, fnum::f_death16}, // $death15
	{fnum::f_death16, 33, fnum::f_death17}, // $death16
	{fnum::f_death17, 34, fnum::f_death18}, // $death17
	{fnum::f_death18, 35, fnum::f_death19}, // $death18
	{fnum::f_death19, 36, fnum::f_death20}, // $death19
	{fnum::f_death20, 37, fnum::f_death21}, // $death20
	{fnum::f_death21, 38, fnum::f_death21, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death21

	// orig_mon_fish.qc:155
	{fnum::f_pain1, 57, fnum::f_pain2}, // $pain1
	{fnum::f_pain2, 58, fnum::f_pain3, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain2
	{fnum::f_pain3, 59, fnum::f_pain4, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain3
	{fnum::f_pain4, 60, fnum::f_pain5, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain4
	{fnum::f_pain5, 61, fnum::f_pain6, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain5
	{fnum::f_pain6, 62, fnum::f_pain7, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain6
	{fnum::f_pain7, 63, fnum::f_pain8, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain7
	{fnum::f_pain8, 64, fnum::f_pain9, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain8
	{fnum::f_pain9, 65, fnum::f_run1, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain9
};
// clang-format on
extern const game::FrameTable orig_mon_fish_frames {frames_orig_mon_fish, (int)Q_COUNTOF (frames_orig_mon_fish)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void fish_melee ()
{
	float* const qg = qcvm->globals;
	qc::fish_melee ();
	QCPP_DONEG ();
}
void fish_die ()
{
	float* const qg = qcvm->globals;
	qc::fish_die (game::self ());
	QCPP_DONEG ();
}
void fish_pain ()
{
	float* const qg = qcvm->globals;
	qc::fish_pain (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void monster_fish ()
{
	float* const qg = qcvm->globals;
	qc::monster_fish (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
