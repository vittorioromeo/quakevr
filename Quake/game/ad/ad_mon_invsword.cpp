// ad_mon_invsword.cpp -- the game code of QuakeC's ad/ad_mon_invsword.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_invsword.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_invsword_sword_sound = 16549;
constexpr int ad_invsword_stand1 = 16550;
constexpr int ad_invsword_stand = 16551;
constexpr int ad_invsword_runframe = 16552;
constexpr int ad_invsword_walk = 16553;
constexpr int ad_invsword_run = 16554;
constexpr int ad_invsword_atk1 = 16555;
constexpr int ad_invsword_atk2 = 16556;
constexpr int ad_invsword_atk3 = 16557;
constexpr int ad_invsword_atk4 = 16558;
constexpr int ad_invsword_atk5 = 16559;
constexpr int ad_invsword_atk6 = 16560;
constexpr int ad_invsword_atk7 = 16561;
constexpr int ad_invsword_atk8 = 16562;
constexpr int ad_invsword_atk9 = 16563;
constexpr int ad_invsword_atk10 = 16564;
constexpr int ad_invsword_pain1 = 16565;
constexpr int ad_invsword_pain2 = 16566;
constexpr int ad_invsword_pain3 = 16567;
constexpr int ad_invsword_pain4 = 16568;
constexpr int ad_invsword_pain = 16569;
constexpr int ad_invsword_die1 = 16570;
constexpr int ad_invsword_die2 = 16571;
constexpr int ad_invsword_die3 = 16572;
constexpr int ad_invsword_die4 = 16573;
constexpr int ad_invsword_die5 = 16574;
constexpr int ad_invsword_die6 = 16575;
constexpr int ad_invsword_die7 = 16576;
constexpr int ad_invsword_die8 = 16577;
constexpr int ad_invsword_die9 = 16578;
constexpr int ad_invsword_die10 = 16579;
constexpr int ad_invsword_dieb1 = 16580;
constexpr int ad_invsword_dieb2 = 16581;
constexpr int ad_invsword_dieb3 = 16582;
constexpr int ad_invsword_dieb4 = 16583;
constexpr int ad_invsword_dieb5 = 16584;
constexpr int ad_invsword_dieb6 = 16585;
constexpr int ad_invsword_dieb7 = 16586;
constexpr int ad_invsword_dieb8 = 16587;
constexpr int ad_invsword_dieb9 = 16588;
constexpr int ad_invsword_dieb10 = 16589;
constexpr int ad_invsword_dieb11 = 16590;
constexpr int ad_invsword_die = 16591;
constexpr int ad_monster_sword = 16592;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm progs_mon_sword_mdl {69234}; // "progs/mon_sword.mdl"
constexpr game::StrImm was_slit_open_by_a_phantom {56604}; // " was slit open by a Phantom Swordsman\n"
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
constexpr game::StrImm weapons_sword2a_wav {68716}; // "weapons/sword2a.wav"
constexpr game::StrImm weapons_sword2b_wav {68717}; // "weapons/sword2b.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_invsword.qc:35
void ad_invsword_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_sword_sound);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.25f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword1a_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.5f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword2a_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.75f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword1b_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword2b_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// ad/ad_mon_invsword.qc:45
void ad_invsword_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_stand);
	// void() ad_invsword_stand = { self.state = ad_SWORD_STAND; ad_invsword_stand1(); };
	game::self ().set (&qfields::state, qk::ad_SWORD_STAND);
	game::playFrame (G->ad_invsword_stand1);
}

// ad/ad_mon_invsword.qc:51
void ad_invsword_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_runframe);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// self.ad_attack_timer = ad_FALSE;
	game::self ().set (&qfields::ad_attack_timer, 0.0f);
	// self.delay = 0;
	game::self ().set (&qfields::delay, 0.0f);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 573885);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_invsword_runframe;
	game::self ().set (&qfields::think, G->ad_invsword_runframe);
	// if (self.ad_walkframe == 0) ad_invsword_sword_sound();
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_invsword_sword_sound (game::self ());
	}
	// if (self.ad_walkframe == 4 && self.state == ad_SWORD_RUN)
	t0 = E (G->self)->ad_walkframe == 4.0f;
	if (QI (t0))
	{
		t1 = QI (E (G->self)->state == qk::ad_SWORD_RUN);
	}
	if (t0 && QF (t1))
	{
		// ad_invsword_sword_sound();
		qc::ad_invsword_sword_sound (game::self ());
	}
	// self.frame = $run1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 1.0f + E (G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 7) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 7.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// if (self.state == ad_SWORD_WALK) ad_ai_walk(7);
	if (E (G->self)->state == qk::ad_SWORD_WALK)
	{
		qc::ad_ai_walk (7.0f);
		// };
		return;
	}
	// else ad_ai_run(14);
	qc::ad_ai_run (14.0f);
	// };
}

// ad/ad_mon_invsword.qc:81
void ad_invsword_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_walk);
	// self.ad_walkframe = 0; self.state = ad_SWORD_WALK;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::state, qk::ad_SWORD_WALK);
	// ad_invsword_runframe();
	qc::ad_invsword_runframe ();
	// };
}

// ad/ad_mon_invsword.qc:87
void ad_invsword_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_run);
	// self.ad_walkframe = 0; self.state = ad_SWORD_RUN;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::state, qk::ad_SWORD_RUN);
	// if (self.delay == 0) ad_invsword_runframe();
	if (E (G->self)->delay == 0.0f)
	{
		qc::ad_invsword_runframe ();
		// };
		return;
	}
	// self.think = ad_invsword_runframe;
	game::self ().set (&qfields::think, G->ad_invsword_runframe);
	// self.nextthink = time + self.delay;
	game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
	// };
}

// ad/ad_mon_invsword.qc:122
void ad_invsword_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_pain);
	// if (self.ad_attack_timer == ad_TRUE) return;
	if (self->ad_attack_timer == 1.0f)
	{
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2)
		if (self->ad_pain_check == 1.0f || self->ad_pain_check == 2.0f)
		{
			// ad_invsword_pain1();
			game::playFrame (G->ad_invsword_pain1, self);
		}
		// };
	}
}

// ad/ad_mon_invsword.qc:168
void ad_invsword_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_die);
	bool t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, qk::ATTN_NORM);
	// if (random() > 0.5) ad_invsword_die1 (); // Forward
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		game::playFrame (G->ad_invsword_die1);
		// };
		return;
	}
	// else ad_invsword_dieb1 ();     // Backward
	game::playFrame (G->ad_invsword_dieb1);
	// };
}

// ad/ad_mon_invsword.qc:181
void ad_monster_sword ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_sword);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// self.mdl = "progs/mon_sword.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_sword_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib1sound, qk::ad_GIB_IMPACT_METALA);
	// if (random() < 0.5) self.ad_gib2mdl = "";
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib2mdl, qstr::empty);
	}
	// if (random() < 0.5) self.ad_gib3mdl = "";
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib3mdl, qstr::empty);
	}
	// self.ad_idle_sound = ad_SOUND_EMPTY;
	self.set (&qfields::ad_idle_sound, game::Str (G->ad_SOUND_EMPTY));
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_sight_sound = "knight/ksight.wav";
	self.set (&qfields::ad_sight_sound, qstr::knight_ksight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_pain_sound = ad_SOUND_IMP_METAL2;
	self.set (&qfields::ad_pain_sound, game::Str (G->ad_SOUND_IMP_METAL2));
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_death_sound = ad_SOUND_BRK_METAL;
	self.set (&qfields::ad_death_sound, game::Str (G->ad_SOUND_BRK_METAL));
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound (ad_GIB_SOUND_METALB);
	bi::precache_sound (Str (G->ad_GIB_SOUND_METALB));
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_SHORT);
	}
	// if (self.health < 1) self.health = 75;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 75.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;    // Still in one peice
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;    // Low pain threshold
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_attack_timer = ad_TRUE;   // Pain blocked on wakeup
	self.set (&qfields::ad_attack_timer, 1.0f);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// self.ad_pain_longanim = ad_FALSE;   // No long stagger animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_bleedcolour = ad_MON_BCOLOR_WHITE; // Grey dust
	self.set (&qfields::ad_bleedcolour, qk::ad_MON_BCOLOR_WHITE);
	// self.ad_steptype = ad_FS_FLYING;   // Where's the tiny swordfeet!
	self.set (&qfields::ad_steptype, qk::ad_FS_FLYING);
	// self.ad_deathstring = " was slit open by a Phantom Swordsman\n";
	self.set (&qfields::ad_deathstring, qstr::was_slit_open_by_a_phantom);
	// if (self.delay <= 0) self.delay = 0.1;
	if (self->delay <= 0.0f)
	{
		self.set (&qfields::delay, 0.100000001f);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_stand = ad_invsword_stand;  // Standing upright
	self.set (&qfields::ad_th_stand, G->ad_invsword_stand);
	// self.ad_th_walk = ad_invsword_walk;  // There is no walk
	self.set (&qfields::ad_th_walk, G->ad_invsword_walk);
	// self.ad_th_run = ad_invsword_run;   // Running
	self.set (&qfields::ad_th_run, G->ad_invsword_run);
	// self.ad_th_melee = ad_invsword_atk1;  // Sword attack
	self.set (&qfields::ad_th_melee, G->ad_invsword_atk1);
	// self.ad_th_pain = ad_invsword_pain;  // No pain, just sound
	self.set (&qfields::ad_th_pain, G->ad_invsword_pain);
	// self.ad_th_die = ad_invsword_die;   // fall to floor
	self.set (&qfields::ad_th_die, G->ad_invsword_die);
	// self.ad_classtype = ad_CT_MONINVSWORD;
	self.set (&qfields::ad_classtype, qk::ad_CT_MONINVSWORD);
	// self.ad_classtype = ad_CT_MONKNIGHT;
	self.set (&qfields::ad_classtype, qk::ad_CT_MONKNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_invsword[] = {
	// ad/ad_mon_invsword.qc:44
	{fnum::ad_invsword_stand1, 0, fnum::ad_invsword_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand1

	// ad/ad_mon_invsword.qc:100
	{fnum::ad_invsword_atk1, 9, fnum::ad_invsword_atk2, [] (Ent self) { qc::ad_invsword_sword_sound (self); qc::ad_ai_charge (self, 14.0f); }}, // $melee1
	{fnum::ad_invsword_atk2, 10, fnum::ad_invsword_atk3, [] (Ent self) { qc::ad_ai_charge (self, 14.0f); }}, // $melee2
	{fnum::ad_invsword_atk3, 11, fnum::ad_invsword_atk4, [] (Ent self) { qc::ad_ai_charge (self, 14.0f); }}, // $melee3
	{fnum::ad_invsword_atk4, 12, fnum::ad_invsword_atk5, [] (Ent self) { qc::ad_ai_charge (self, 14.0f); }}, // $melee4
	{fnum::ad_invsword_atk5, 13, fnum::ad_invsword_atk6, [] (Ent self) { qc::ad_invsword_sword_sound (self); qc::ad_ai_melee (); }}, // $melee5
	{fnum::ad_invsword_atk6, 14, fnum::ad_invsword_atk7, [] (Ent) { qc::ad_ai_melee (); }}, // $melee6
	{fnum::ad_invsword_atk7, 15, fnum::ad_invsword_atk8, [] (Ent) { qc::ad_ai_melee (); }}, // $melee7
	{fnum::ad_invsword_atk8, 16, fnum::ad_invsword_atk9, [] (Ent self) { qc::ad_invsword_sword_sound (self); qc::ad_ai_charge (self, 14.0f); }}, // $melee8
	{fnum::ad_invsword_atk9, 17, fnum::ad_invsword_atk10, [] (Ent self) { qc::ad_ai_charge (self, 14.0f); }}, // $melee9
	{fnum::ad_invsword_atk10, 18, fnum::ad_invsword_run, [] (Ent self) { qc::ad_ai_charge (self, 14.0f); }}, // $melee10

	// ad/ad_mon_invsword.qc:115
	{fnum::ad_invsword_pain1, 10, fnum::ad_invsword_pain2, [] (Ent self) { qc::ad_ai_back (self, 3.0f); }}, // $melee2
	{fnum::ad_invsword_pain2, 11, fnum::ad_invsword_pain3, [] (Ent self) { qc::ad_ai_back (self, 3.0f); }}, // $melee3
	{fnum::ad_invsword_pain3, 12, fnum::ad_invsword_pain4, [] (Ent self) { qc::ad_ai_back (self, 2.0f); }}, // $melee4
	{fnum::ad_invsword_pain4, 13, fnum::ad_invsword_run}, // $melee5

	// ad/ad_mon_invsword.qc:138
	{fnum::ad_invsword_die1, 19, fnum::ad_invsword_die2}, // $death1
	{fnum::ad_invsword_die2, 20, fnum::ad_invsword_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_invsword_die3, 21, fnum::ad_invsword_die4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_invsword_die4, 22, fnum::ad_invsword_die5}, // $death4
	{fnum::ad_invsword_die5, 23, fnum::ad_invsword_die6}, // $death5
	{fnum::ad_invsword_die6, 24, fnum::ad_invsword_die7}, // $death6
	{fnum::ad_invsword_die7, 25, fnum::ad_invsword_die8, [] (Ent self) { QCPP_VM (); qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_GIB_SOUND_METALB), 1.0f, qk::ATTN_NORM); }}, // $death7
	{fnum::ad_invsword_die8, 26, fnum::ad_invsword_die9}, // $death8
	{fnum::ad_invsword_die9, 27, fnum::ad_invsword_die10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death9
	{fnum::ad_invsword_die10, 28, fnum::ad_invsword_die10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death10

	// ad/ad_mon_invsword.qc:152
	{fnum::ad_invsword_dieb1, 29, fnum::ad_invsword_dieb2}, // $deathb1
	{fnum::ad_invsword_dieb2, 30, fnum::ad_invsword_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathb2
	{fnum::ad_invsword_dieb3, 31, fnum::ad_invsword_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::ad_invsword_dieb4, 32, fnum::ad_invsword_dieb5}, // $deathb4
	{fnum::ad_invsword_dieb5, 33, fnum::ad_invsword_dieb6}, // $deathb5
	{fnum::ad_invsword_dieb6, 34, fnum::ad_invsword_dieb7}, // $deathb6
	{fnum::ad_invsword_dieb7, 35, fnum::ad_invsword_dieb8, [] (Ent self) { QCPP_VM (); qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_GIB_SOUND_METALB), 1.0f, qk::ATTN_NORM); }}, // $deathb7
	{fnum::ad_invsword_dieb8, 36, fnum::ad_invsword_dieb9}, // $deathb8
	{fnum::ad_invsword_dieb9, 37, fnum::ad_invsword_dieb10}, // $deathb9
	{fnum::ad_invsword_dieb10, 38, fnum::ad_invsword_dieb11, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathb10
	{fnum::ad_invsword_dieb11, 39, fnum::ad_invsword_dieb11, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathb11
};
// clang-format on
extern const game::FrameTable ad_mon_invsword_frames {frames_ad_mon_invsword, (int)Q_COUNTOF (frames_ad_mon_invsword)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_invsword_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_invsword_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_invsword_stand ()
{
	float* const qg = qcvm->globals;
	qc::ad_invsword_stand ();
	QCPP_DONEG ();
}
void ad_invsword_runframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_invsword_runframe ();
	QCPP_DONEG ();
}
void ad_invsword_walk ()
{
	float* const qg = qcvm->globals;
	qc::ad_invsword_walk ();
	QCPP_DONEG ();
}
void ad_invsword_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_invsword_run ();
	QCPP_DONEG ();
}
void ad_invsword_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_invsword_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_invsword_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_invsword_die ();
	QCPP_DONEG ();
}
void ad_monster_sword ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_sword ();
	QCPP_DONEG ();
}
} // namespace qct
