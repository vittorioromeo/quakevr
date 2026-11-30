// ad_mon_invsword.cpp -- the game code of QuakeC's ad/ad_mon_invsword.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_invsword.qc:35
void ad_invsword_sword_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_sword_sound, 1);
	const Ent self = game::self ();
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::lip, F(OFS_RETURN));
	// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.25f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68693, "weapons/sword1a.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.5f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68716, "weapons/sword2a.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.75f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68694, "weapons/sword1b.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(68717, "weapons/sword2b.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_invsword.qc:44
void ad_invsword_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_stand1, 2);
	// void() ad_invsword_stand1 = [ $stand1, ad_invsword_stand1] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_invsword_stand1);
	QCPP_CALL(573870, 0, qct::ad_ai_stand);
}

// ad/ad_mon_invsword.qc:45
void ad_invsword_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_stand, 3);
	// void() ad_invsword_stand = { self.state = ad_SWORD_STAND; ad_invsword_stand1(); };
	game::self ().set (&qfields::state, G->TRUE_);
	qc::ad_invsword_stand1();
}

// ad/ad_mon_invsword.qc:51
void ad_invsword_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_runframe, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// self.ad_attack_timer = ad_FALSE;
	game::self ().set (&qfields::ad_attack_timer, 0.0f);
	// self.delay = 0;
	game::self ().set (&qfields::delay, 0.0f);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 573885);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_invsword_runframe;
	game::self ().set (&qfields::think, G->ad_invsword_runframe);
	// if (self.ad_walkframe == 0) ad_invsword_sword_sound();
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_invsword_sword_sound();
	}
	// if (self.ad_walkframe == 4 && self.state == ad_SWORD_RUN)
	t0 = E(G->self)->ad_walkframe == 4.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->state == G->MOVETYPE_BOUNCE_);
	}
	if (t0 && QF(t1))
	{
		// ad_invsword_sword_sound();
		qc::ad_invsword_sword_sound();
	}
	// self.frame = $run1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 1.0f + E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 7) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 7.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// if (self.state == ad_SWORD_WALK) ad_ai_walk(7);
	if (E(G->self)->state == G->AID_LAVA_NAILS_)
	{
		qc::ad_ai_walk(7.0f);
		// };
		return;
	}
	// else ad_ai_run(14);
	qc::ad_ai_run(14.0f);
	// };
}

// ad/ad_mon_invsword.qc:81
void ad_invsword_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_walk, 5);
	// self.ad_walkframe = 0; self.state = ad_SWORD_WALK;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::state, G->AID_LAVA_NAILS_);
	// ad_invsword_runframe();
	qc::ad_invsword_runframe();
	// };
}

// ad/ad_mon_invsword.qc:87
void ad_invsword_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_run, 7);
	// self.ad_walkframe = 0; self.state = ad_SWORD_RUN;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::state, G->MOVETYPE_BOUNCE_);
	// if (self.delay == 0) ad_invsword_runframe();
	if (E(G->self)->delay == 0.0f)
	{
		qc::ad_invsword_runframe();
		// };
		return;
	}
	// self.think = ad_invsword_runframe;
	game::self ().set (&qfields::think, G->ad_invsword_runframe);
	// self.nextthink = time + self.delay;
	game::self ().set (&qfields::nextthink, G->time + E(G->self)->delay);
	// };
}

// ad/ad_mon_invsword.qc:100
void ad_invsword_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_atk1, 2);
	// void() ad_invsword_atk1 =[ $melee1, ad_invsword_atk2] {
	QCPP_STATE(9.0f, G->ad_invsword_atk2);
	// ad_invsword_sword_sound(); ad_ai_charge(14);};
	QCPP_CALL(573946, 0, qct::ad_invsword_sword_sound);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573948, 1, qct::ad_ai_charge);
}

// ad/ad_mon_invsword.qc:102
void ad_invsword_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_atk2, 3);
	// void() ad_invsword_atk2 =[ $melee2, ad_invsword_atk3] {ad_ai_charge(14);};
	QCPP_STATE(10.0f, G->ad_invsword_atk3);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573952, 1, qct::ad_ai_charge);
}

// ad/ad_mon_invsword.qc:103
void ad_invsword_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_atk3, 3);
	// void() ad_invsword_atk3 =[ $melee3, ad_invsword_atk4] {ad_ai_charge(14);};
	QCPP_STATE(11.0f, G->ad_invsword_atk4);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573956, 1, qct::ad_ai_charge);
}

// ad/ad_mon_invsword.qc:104
void ad_invsword_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_atk4, 3);
	// void() ad_invsword_atk4 =[ $melee4, ad_invsword_atk5] {ad_ai_charge(14);};
	QCPP_STATE(12.0f, G->ad_invsword_atk5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573960, 1, qct::ad_ai_charge);
}

// ad/ad_mon_invsword.qc:105
void ad_invsword_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_atk5, 2);
	// void() ad_invsword_atk5 =[ $melee5, ad_invsword_atk6] {
	QCPP_STATE(13.0f, G->ad_invsword_atk6);
	// ad_invsword_sword_sound(); ad_ai_melee();};
	QCPP_CALL(573963, 0, qct::ad_invsword_sword_sound);
	QCPP_CALL(573964, 0, qct::ad_ai_melee);
}

// ad/ad_mon_invsword.qc:107
void ad_invsword_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_atk6, 2);
	// void() ad_invsword_atk6 =[ $melee6, ad_invsword_atk7] {ad_ai_melee();};
	QCPP_STATE(14.0f, G->ad_invsword_atk7);
	QCPP_CALL(573967, 0, qct::ad_ai_melee);
}

// ad/ad_mon_invsword.qc:108
void ad_invsword_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_atk7, 2);
	// void() ad_invsword_atk7 =[ $melee7, ad_invsword_atk8] {ad_ai_melee();};
	QCPP_STATE(15.0f, G->ad_invsword_atk8);
	QCPP_CALL(573970, 0, qct::ad_ai_melee);
}

// ad/ad_mon_invsword.qc:109
void ad_invsword_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_atk8, 2);
	// void() ad_invsword_atk8 =[ $melee8, ad_invsword_atk9] {
	QCPP_STATE(16.0f, G->ad_invsword_atk9);
	// ad_invsword_sword_sound(); ad_ai_charge(14);};
	QCPP_CALL(573973, 0, qct::ad_invsword_sword_sound);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573975, 1, qct::ad_ai_charge);
}

// ad/ad_mon_invsword.qc:111
void ad_invsword_atk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_atk9, 3);
	// void() ad_invsword_atk9 =[ $melee9, ad_invsword_atk10] {ad_ai_charge(14);};
	QCPP_STATE(17.0f, G->ad_invsword_atk10);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573979, 1, qct::ad_ai_charge);
}

// ad/ad_mon_invsword.qc:112
void ad_invsword_atk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_atk10, 3);
	// void() ad_invsword_atk10 =[ $melee10,ad_invsword_run] {ad_ai_charge(14);};
	QCPP_STATE(18.0f, G->ad_invsword_run);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573983, 1, qct::ad_ai_charge);
}

// ad/ad_mon_invsword.qc:115
void ad_invsword_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_pain1, 3);
	// void() ad_invsword_pain1 =[ $melee2, ad_invsword_pain2] {ad_ai_back(3);}
	QCPP_STATE(10.0f, G->ad_invsword_pain2);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(573987, 1, qct::ad_ai_back);
}

// ad/ad_mon_invsword.qc:116
void ad_invsword_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_pain2, 3);
	// void() ad_invsword_pain2 =[ $melee3, ad_invsword_pain3] {ad_ai_back(3);}
	QCPP_STATE(11.0f, G->ad_invsword_pain3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(573991, 1, qct::ad_ai_back);
}

// ad/ad_mon_invsword.qc:117
void ad_invsword_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_pain3, 3);
	// void() ad_invsword_pain3 =[ $melee4, ad_invsword_pain4] {ad_ai_back(2);}
	QCPP_STATE(12.0f, G->ad_invsword_pain4);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(573995, 1, qct::ad_ai_back);
}

// ad/ad_mon_invsword.qc:118
void ad_invsword_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_pain4, 2);
	// void() ad_invsword_pain4 =[ $melee5, ad_invsword_run] {}
	QCPP_STATE(13.0f, G->ad_invsword_run);
}

// ad/ad_mon_invsword.qc:122
void ad_invsword_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_pain, 3);
	const Ent self = game::self ();
	// if (self.ad_attack_timer == ad_TRUE) return;
	if (self->ad_attack_timer == G->TRUE_)
	{
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2)
		if (self->ad_pain_check == 1.0f || self->ad_pain_check == 2.0f)
		{
			// ad_invsword_pain1();
			qc::ad_invsword_pain1();
		}
		// };
	}
}

// ad/ad_mon_invsword.qc:138
void ad_invsword_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_die1, 2);
	// void() ad_invsword_die1 =[ $death1, ad_invsword_die2] {};
	QCPP_STATE(19.0f, G->ad_invsword_die2);
}

// ad/ad_mon_invsword.qc:139
void ad_invsword_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_die2, 2);
	// void() ad_invsword_die2 =[ $death2, ad_invsword_die3] {ad_monster_check_gib();};
	QCPP_STATE(20.0f, G->ad_invsword_die3);
	QCPP_CALL(574027, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_invsword.qc:140
void ad_invsword_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_die3, 2);
	// void() ad_invsword_die3 =[ $death3, ad_invsword_die4] {ad_monster_check_gib();
	QCPP_STATE(21.0f, G->ad_invsword_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_invsword.qc:142
void ad_invsword_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_die4, 2);
	// void() ad_invsword_die4 =[ $death4, ad_invsword_die5] {};
	QCPP_STATE(22.0f, G->ad_invsword_die5);
}

// ad/ad_mon_invsword.qc:143
void ad_invsword_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_die5, 2);
	// void() ad_invsword_die5 =[ $death5, ad_invsword_die6] {};
	QCPP_STATE(23.0f, G->ad_invsword_die6);
}

// ad/ad_mon_invsword.qc:144
void ad_invsword_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_die6, 2);
	// void() ad_invsword_die6 =[ $death6, ad_invsword_die7] {};
	QCPP_STATE(24.0f, G->ad_invsword_die7);
}

// ad/ad_mon_invsword.qc:145
void ad_invsword_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_die7, 7);
	// void() ad_invsword_die7 =[ $death7, ad_invsword_die8] {
	QCPP_STATE(25.0f, G->ad_invsword_die8);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALB, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALB;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(574046, 5, qct::sound);
}

// ad/ad_mon_invsword.qc:147
void ad_invsword_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_die8, 2);
	// void() ad_invsword_die8 =[ $death8, ad_invsword_die9] {};
	QCPP_STATE(26.0f, G->ad_invsword_die9);
}

// ad/ad_mon_invsword.qc:148
void ad_invsword_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_die9, 2);
	// void() ad_invsword_die9 =[ $death9, ad_invsword_die10] {ad_monster_death_postcheck();};
	QCPP_STATE(27.0f, G->ad_invsword_die10);
	QCPP_CALL(574051, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_invsword.qc:149
void ad_invsword_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_die10, 2);
	// void() ad_invsword_die10 =[ $death10, ad_invsword_die10] {ad_monster_deadbody_check();};
	QCPP_STATE(28.0f, G->ad_invsword_die10);
	QCPP_CALL(574054, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_invsword.qc:152
void ad_invsword_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_dieb1, 2);
	// void() ad_invsword_dieb1 =[ $deathb1, ad_invsword_dieb2] {};
	QCPP_STATE(29.0f, G->ad_invsword_dieb2);
}

// ad/ad_mon_invsword.qc:153
void ad_invsword_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_dieb2, 2);
	// void() ad_invsword_dieb2 =[ $deathb2, ad_invsword_dieb3] {ad_monster_check_gib();};
	QCPP_STATE(30.0f, G->ad_invsword_dieb3);
	QCPP_CALL(574059, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_invsword.qc:154
void ad_invsword_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_dieb3, 2);
	// void() ad_invsword_dieb3 =[ $deathb3, ad_invsword_dieb4] {ad_monster_check_gib();
	QCPP_STATE(31.0f, G->ad_invsword_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_invsword.qc:156
void ad_invsword_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_dieb4, 2);
	// void() ad_invsword_dieb4 =[ $deathb4, ad_invsword_dieb5] {};
	QCPP_STATE(32.0f, G->ad_invsword_dieb5);
}

// ad/ad_mon_invsword.qc:157
void ad_invsword_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_dieb5, 2);
	// void() ad_invsword_dieb5 =[ $deathb5, ad_invsword_dieb6] {};
	QCPP_STATE(33.0f, G->ad_invsword_dieb6);
}

// ad/ad_mon_invsword.qc:158
void ad_invsword_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_dieb6, 2);
	// void() ad_invsword_dieb6 =[ $deathb6, ad_invsword_dieb7] {};
	QCPP_STATE(34.0f, G->ad_invsword_dieb7);
}

// ad/ad_mon_invsword.qc:159
void ad_invsword_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_dieb7, 7);
	// void() ad_invsword_dieb7 =[ $deathb7, ad_invsword_dieb8] {
	QCPP_STATE(35.0f, G->ad_invsword_dieb8);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALB, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALB;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(574078, 5, qct::sound);
}

// ad/ad_mon_invsword.qc:161
void ad_invsword_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_dieb8, 2);
	// void() ad_invsword_dieb8 =[ $deathb8, ad_invsword_dieb9] {};
	QCPP_STATE(36.0f, G->ad_invsword_dieb9);
}

// ad/ad_mon_invsword.qc:162
void ad_invsword_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_dieb9, 2);
	// void() ad_invsword_dieb9 =[ $deathb9, ad_invsword_dieb10] {};
	QCPP_STATE(37.0f, G->ad_invsword_dieb10);
}

// ad/ad_mon_invsword.qc:163
void ad_invsword_dieb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_dieb10, 2);
	// void() ad_invsword_dieb10 =[ $deathb10, ad_invsword_dieb11] {ad_monster_death_postcheck();};
	QCPP_STATE(38.0f, G->ad_invsword_dieb11);
	QCPP_CALL(574085, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_invsword.qc:164
void ad_invsword_dieb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_dieb11, 2);
	// void() ad_invsword_dieb11 =[ $deathb11, ad_invsword_dieb11] {ad_monster_deadbody_check();};
	QCPP_STATE(39.0f, G->ad_invsword_dieb11);
	QCPP_CALL(574088, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_invsword.qc:168
void ad_invsword_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_invsword_die, 1);
	bool t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_death_sound.bits ()), 1.0f, G->TRUE_);
	// if (random() > 0.5) ad_invsword_die1 (); // Forward
	t0 = qbi::random() > 0.5f;
	if (t0)
	{
		qc::ad_invsword_die1();
		// };
		return;
	}
	// else ad_invsword_dieb1 ();     // Backward
	qc::ad_invsword_dieb1();
	// };
}

// ad/ad_mon_invsword.qc:181
void ad_monster_sword ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_sword, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_sword.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(69234, "progs/mon_sword.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = "";
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		self.set (&qfields::ad_gib2mdl, game::Str (QSTR(53425, "")));
	}
	// if (random() < 0.5) self.ad_gib3mdl = "";
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		self.set (&qfields::ad_gib3mdl, game::Str (QSTR(53425, "")));
	}
	// self.ad_idle_sound = ad_SOUND_EMPTY;
	self.set (&qfields::ad_idle_sound, game::Str (G->ad_SOUND_EMPTY));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// self.ad_sight_sound = "knight/ksight.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(53629, "knight/ksight.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// self.ad_pain_sound = ad_SOUND_IMP_METAL2;
	self.set (&qfields::ad_pain_sound, game::Str (G->ad_SOUND_IMP_METAL2));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// self.ad_death_sound = ad_SOUND_BRK_METAL;
	self.set (&qfields::ad_death_sound, game::Str (G->ad_SOUND_BRK_METAL));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, self->ad_death_sound.bits ());
	// precache_sound (ad_GIB_SOUND_METALB);
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_METALB);
	// precache_sound ("weapons/sword1a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68693, "weapons/sword1a.wav"));
	// precache_sound ("weapons/sword1b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68694, "weapons/sword1b.wav"));
	// precache_sound ("weapons/sword2a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68716, "weapons/sword2a.wav"));
	// precache_sound ("weapons/sword2b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68717, "weapons/sword2b.wav"));
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 75;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 75.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;    // Still in one peice
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;    // Low pain threshold
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_attack_timer = ad_TRUE;   // Pain blocked on wakeup
	self.set (&qfields::ad_attack_timer, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_pain_longanim = ad_FALSE;   // No long stagger animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_bleedcolour = ad_MON_BCOLOR_WHITE; // Grey dust
	self.set (&qfields::ad_bleedcolour, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_steptype = ad_FS_FLYING;   // Where's the tiny swordfeet!
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// self.ad_deathstring = " was slit open by a Phantom Swordsman\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(56604, " was slit open by a Phantom Swordsman\n")));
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
	self.set (&qfields::ad_classtype, G->ad_CT_MONINVSWORD);
	// self.ad_classtype = ad_CT_MONKNIGHT;
	self.set (&qfields::ad_classtype, G->ad_CT_MONKNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_invsword_sword_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_sword_sound ();
	QCPP_DONEG();
}
void ad_invsword_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_stand1 ();
	QCPP_DONEG();
}
void ad_invsword_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_stand ();
	QCPP_DONEG();
}
void ad_invsword_runframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_runframe ();
	QCPP_DONEG();
}
void ad_invsword_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_walk ();
	QCPP_DONEG();
}
void ad_invsword_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_run ();
	QCPP_DONEG();
}
void ad_invsword_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_atk1 ();
	QCPP_DONEG();
}
void ad_invsword_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_atk2 ();
	QCPP_DONEG();
}
void ad_invsword_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_atk3 ();
	QCPP_DONEG();
}
void ad_invsword_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_atk4 ();
	QCPP_DONEG();
}
void ad_invsword_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_atk5 ();
	QCPP_DONEG();
}
void ad_invsword_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_atk6 ();
	QCPP_DONEG();
}
void ad_invsword_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_atk7 ();
	QCPP_DONEG();
}
void ad_invsword_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_atk8 ();
	QCPP_DONEG();
}
void ad_invsword_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_atk9 ();
	QCPP_DONEG();
}
void ad_invsword_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_atk10 ();
	QCPP_DONEG();
}
void ad_invsword_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_pain1 ();
	QCPP_DONEG();
}
void ad_invsword_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_pain2 ();
	QCPP_DONEG();
}
void ad_invsword_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_pain3 ();
	QCPP_DONEG();
}
void ad_invsword_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_pain4 ();
	QCPP_DONEG();
}
void ad_invsword_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_invsword_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_die1 ();
	QCPP_DONEG();
}
void ad_invsword_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_die2 ();
	QCPP_DONEG();
}
void ad_invsword_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_die3 ();
	QCPP_DONEG();
}
void ad_invsword_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_die4 ();
	QCPP_DONEG();
}
void ad_invsword_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_die5 ();
	QCPP_DONEG();
}
void ad_invsword_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_die6 ();
	QCPP_DONEG();
}
void ad_invsword_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_die7 ();
	QCPP_DONEG();
}
void ad_invsword_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_die8 ();
	QCPP_DONEG();
}
void ad_invsword_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_die9 ();
	QCPP_DONEG();
}
void ad_invsword_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_die10 ();
	QCPP_DONEG();
}
void ad_invsword_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_dieb1 ();
	QCPP_DONEG();
}
void ad_invsword_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_dieb2 ();
	QCPP_DONEG();
}
void ad_invsword_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_dieb3 ();
	QCPP_DONEG();
}
void ad_invsword_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_dieb4 ();
	QCPP_DONEG();
}
void ad_invsword_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_dieb5 ();
	QCPP_DONEG();
}
void ad_invsword_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_dieb6 ();
	QCPP_DONEG();
}
void ad_invsword_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_dieb7 ();
	QCPP_DONEG();
}
void ad_invsword_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_dieb8 ();
	QCPP_DONEG();
}
void ad_invsword_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_dieb9 ();
	QCPP_DONEG();
}
void ad_invsword_dieb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_dieb10 ();
	QCPP_DONEG();
}
void ad_invsword_dieb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_dieb11 ();
	QCPP_DONEG();
}
void ad_invsword_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_invsword_die ();
	QCPP_DONEG();
}
void ad_monster_sword ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_sword ();
	QCPP_DONEG();
}
} // namespace qct
