// ad_mon_invsword.cpp -- the game code of QuakeC's ad/ad_mon_invsword.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int lip = 528;
constexpr int state = 529;
constexpr int ad_attack_timer = 3424;
constexpr int delay = 512;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int frame = 30;
constexpr int ad_walkframe = 3033;
constexpr int solid = 9;
constexpr int mdl = 496;
constexpr int ad_gib1sound = 3794;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_sound = 3512;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_blockudeath = 3820;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_bleedcolour = 3243;
constexpr int ad_steptype = 3559;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classtype = 3226;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_invsword.qc:35
void ad_invsword_sword_sound ()
{
	QCPP_ENTERF(16549, 1);
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 573830, F(OFS_RETURN));
	// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (E(G->self)->lip < 0.25f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(68693, "weapons/sword1a.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (E(G->self)->lip < 0.5f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(68716, "weapons/sword2a.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (E(G->self)->lip < 0.75f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(68694, "weapons/sword1b.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68717, "weapons/sword2b.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:44
void ad_invsword_stand1 ()
{
	QCPP_ENTERF(16550, 2);
	// void() ad_invsword_stand1 = [ $stand1, ad_invsword_stand1] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_invsword_stand1);
	QCPP_CALL(573870, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:45
void ad_invsword_stand ()
{
	QCPP_ENTERF(16551, 3);
	// void() ad_invsword_stand = { self.state = ad_SWORD_STAND; ad_invsword_stand1(); };
	QSETF(G->self, fld::state, 573872, G->TRUE_);
	qc::ad_invsword_stand1();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:51
void ad_invsword_runframe ()
{
	QCPP_ENTERF(16552, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_timer = ad_FALSE;
	QSETF(G->self, fld::ad_attack_timer, 573880, 0.0f);
	// self.delay = 0;
	QSETF(G->self, fld::delay, 573882, 0.0f);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 573885);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_invsword_runframe;
	QSETI(G->self, fld::think, 573887, G->ad_invsword_runframe);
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
	QSETF(G->self, fld::frame, 573903, 1.0f + E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 573907, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 7) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 7.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 573912, 0.0f);
	}
	// if (self.state == ad_SWORD_WALK) ad_ai_walk(7);
	if (E(G->self)->state == G->AID_LAVA_NAILS_)
	{
		qc::ad_ai_walk(7.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_run(14);
	qc::ad_ai_run(14.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:81
void ad_invsword_walk ()
{
	QCPP_ENTERF(16553, 5);
	// self.ad_walkframe = 0; self.state = ad_SWORD_WALK;
	QSETF(G->self, fld::ad_walkframe, 573923, 0.0f);
	QSETF(G->self, fld::state, 573925, G->AID_LAVA_NAILS_);
	// ad_invsword_runframe();
	qc::ad_invsword_runframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:87
void ad_invsword_run ()
{
	QCPP_ENTERF(16554, 7);
	// self.ad_walkframe = 0; self.state = ad_SWORD_RUN;
	QSETF(G->self, fld::ad_walkframe, 573929, 0.0f);
	QSETF(G->self, fld::state, 573931, G->MOVETYPE_BOUNCE_);
	// if (self.delay == 0) ad_invsword_runframe();
	if (E(G->self)->delay == 0.0f)
	{
		qc::ad_invsword_runframe();
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ad_invsword_runframe;
	QSETI(G->self, fld::think, 573938, G->ad_invsword_runframe);
	// self.nextthink = time + self.delay;
	QSETF(G->self, fld::nextthink, 573942, G->time + E(G->self)->delay);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:100
void ad_invsword_atk1 ()
{
	QCPP_ENTERF(16555, 2);
	// void() ad_invsword_atk1 =[ $melee1, ad_invsword_atk2] {
	QCPP_STATE(9.0f, G->ad_invsword_atk2);
	// ad_invsword_sword_sound(); ad_ai_charge(14);};
	QCPP_CALL(573946, 0, qct::ad_invsword_sword_sound);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573948, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:102
void ad_invsword_atk2 ()
{
	QCPP_ENTERF(16556, 3);
	// void() ad_invsword_atk2 =[ $melee2, ad_invsword_atk3] {ad_ai_charge(14);};
	QCPP_STATE(10.0f, G->ad_invsword_atk3);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573952, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:103
void ad_invsword_atk3 ()
{
	QCPP_ENTERF(16557, 3);
	// void() ad_invsword_atk3 =[ $melee3, ad_invsword_atk4] {ad_ai_charge(14);};
	QCPP_STATE(11.0f, G->ad_invsword_atk4);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573956, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:104
void ad_invsword_atk4 ()
{
	QCPP_ENTERF(16558, 3);
	// void() ad_invsword_atk4 =[ $melee4, ad_invsword_atk5] {ad_ai_charge(14);};
	QCPP_STATE(12.0f, G->ad_invsword_atk5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573960, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:105
void ad_invsword_atk5 ()
{
	QCPP_ENTERF(16559, 2);
	// void() ad_invsword_atk5 =[ $melee5, ad_invsword_atk6] {
	QCPP_STATE(13.0f, G->ad_invsword_atk6);
	// ad_invsword_sword_sound(); ad_ai_melee();};
	QCPP_CALL(573963, 0, qct::ad_invsword_sword_sound);
	QCPP_CALL(573964, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:107
void ad_invsword_atk6 ()
{
	QCPP_ENTERF(16560, 2);
	// void() ad_invsword_atk6 =[ $melee6, ad_invsword_atk7] {ad_ai_melee();};
	QCPP_STATE(14.0f, G->ad_invsword_atk7);
	QCPP_CALL(573967, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:108
void ad_invsword_atk7 ()
{
	QCPP_ENTERF(16561, 2);
	// void() ad_invsword_atk7 =[ $melee7, ad_invsword_atk8] {ad_ai_melee();};
	QCPP_STATE(15.0f, G->ad_invsword_atk8);
	QCPP_CALL(573970, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:109
void ad_invsword_atk8 ()
{
	QCPP_ENTERF(16562, 2);
	// void() ad_invsword_atk8 =[ $melee8, ad_invsword_atk9] {
	QCPP_STATE(16.0f, G->ad_invsword_atk9);
	// ad_invsword_sword_sound(); ad_ai_charge(14);};
	QCPP_CALL(573973, 0, qct::ad_invsword_sword_sound);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573975, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:111
void ad_invsword_atk9 ()
{
	QCPP_ENTERF(16563, 3);
	// void() ad_invsword_atk9 =[ $melee9, ad_invsword_atk10] {ad_ai_charge(14);};
	QCPP_STATE(17.0f, G->ad_invsword_atk10);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573979, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:112
void ad_invsword_atk10 ()
{
	QCPP_ENTERF(16564, 3);
	// void() ad_invsword_atk10 =[ $melee10,ad_invsword_run] {ad_ai_charge(14);};
	QCPP_STATE(18.0f, G->ad_invsword_run);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573983, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:115
void ad_invsword_pain1 ()
{
	QCPP_ENTERF(16565, 3);
	// void() ad_invsword_pain1 =[ $melee2, ad_invsword_pain2] {ad_ai_back(3);}
	QCPP_STATE(10.0f, G->ad_invsword_pain2);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(573987, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:116
void ad_invsword_pain2 ()
{
	QCPP_ENTERF(16566, 3);
	// void() ad_invsword_pain2 =[ $melee3, ad_invsword_pain3] {ad_ai_back(3);}
	QCPP_STATE(11.0f, G->ad_invsword_pain3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(573991, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:117
void ad_invsword_pain3 ()
{
	QCPP_ENTERF(16567, 3);
	// void() ad_invsword_pain3 =[ $melee4, ad_invsword_pain4] {ad_ai_back(2);}
	QCPP_STATE(12.0f, G->ad_invsword_pain4);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(573995, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:118
void ad_invsword_pain4 ()
{
	QCPP_ENTERF(16568, 2);
	// void() ad_invsword_pain4 =[ $melee5, ad_invsword_run] {}
	QCPP_STATE(13.0f, G->ad_invsword_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:122
void ad_invsword_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(16569, 3);
	// if (self.ad_attack_timer == ad_TRUE) return;
	if (E(G->self)->ad_attack_timer == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2)
		if (E(G->self)->ad_pain_check == 1.0f || E(G->self)->ad_pain_check == 2.0f)
		{
			// ad_invsword_pain1();
			qc::ad_invsword_pain1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:138
void ad_invsword_die1 ()
{
	QCPP_ENTERF(16570, 2);
	// void() ad_invsword_die1 =[ $death1, ad_invsword_die2] {};
	QCPP_STATE(19.0f, G->ad_invsword_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:139
void ad_invsword_die2 ()
{
	QCPP_ENTERF(16571, 2);
	// void() ad_invsword_die2 =[ $death2, ad_invsword_die3] {ad_monster_check_gib();};
	QCPP_STATE(20.0f, G->ad_invsword_die3);
	QCPP_CALL(574027, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:140
void ad_invsword_die3 ()
{
	QCPP_ENTERF(16572, 2);
	// void() ad_invsword_die3 =[ $death3, ad_invsword_die4] {ad_monster_check_gib();
	QCPP_STATE(21.0f, G->ad_invsword_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 574031, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:142
void ad_invsword_die4 ()
{
	QCPP_ENTERF(16573, 2);
	// void() ad_invsword_die4 =[ $death4, ad_invsword_die5] {};
	QCPP_STATE(22.0f, G->ad_invsword_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:143
void ad_invsword_die5 ()
{
	QCPP_ENTERF(16574, 2);
	// void() ad_invsword_die5 =[ $death5, ad_invsword_die6] {};
	QCPP_STATE(23.0f, G->ad_invsword_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:144
void ad_invsword_die6 ()
{
	QCPP_ENTERF(16575, 2);
	// void() ad_invsword_die6 =[ $death6, ad_invsword_die7] {};
	QCPP_STATE(24.0f, G->ad_invsword_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:145
void ad_invsword_die7 ()
{
	QCPP_ENTERF(16576, 7);
	// void() ad_invsword_die7 =[ $death7, ad_invsword_die8] {
	QCPP_STATE(25.0f, G->ad_invsword_die8);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALB, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALB;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(574046, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:147
void ad_invsword_die8 ()
{
	QCPP_ENTERF(16577, 2);
	// void() ad_invsword_die8 =[ $death8, ad_invsword_die9] {};
	QCPP_STATE(26.0f, G->ad_invsword_die9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:148
void ad_invsword_die9 ()
{
	QCPP_ENTERF(16578, 2);
	// void() ad_invsword_die9 =[ $death9, ad_invsword_die10] {ad_monster_death_postcheck();};
	QCPP_STATE(27.0f, G->ad_invsword_die10);
	QCPP_CALL(574051, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:149
void ad_invsword_die10 ()
{
	QCPP_ENTERF(16579, 2);
	// void() ad_invsword_die10 =[ $death10, ad_invsword_die10] {ad_monster_deadbody_check();};
	QCPP_STATE(28.0f, G->ad_invsword_die10);
	QCPP_CALL(574054, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:152
void ad_invsword_dieb1 ()
{
	QCPP_ENTERF(16580, 2);
	// void() ad_invsword_dieb1 =[ $deathb1, ad_invsword_dieb2] {};
	QCPP_STATE(29.0f, G->ad_invsword_dieb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:153
void ad_invsword_dieb2 ()
{
	QCPP_ENTERF(16581, 2);
	// void() ad_invsword_dieb2 =[ $deathb2, ad_invsword_dieb3] {ad_monster_check_gib();};
	QCPP_STATE(30.0f, G->ad_invsword_dieb3);
	QCPP_CALL(574059, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:154
void ad_invsword_dieb3 ()
{
	QCPP_ENTERF(16582, 2);
	// void() ad_invsword_dieb3 =[ $deathb3, ad_invsword_dieb4] {ad_monster_check_gib();
	QCPP_STATE(31.0f, G->ad_invsword_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 574063, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:156
void ad_invsword_dieb4 ()
{
	QCPP_ENTERF(16583, 2);
	// void() ad_invsword_dieb4 =[ $deathb4, ad_invsword_dieb5] {};
	QCPP_STATE(32.0f, G->ad_invsword_dieb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:157
void ad_invsword_dieb5 ()
{
	QCPP_ENTERF(16584, 2);
	// void() ad_invsword_dieb5 =[ $deathb5, ad_invsword_dieb6] {};
	QCPP_STATE(33.0f, G->ad_invsword_dieb6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:158
void ad_invsword_dieb6 ()
{
	QCPP_ENTERF(16585, 2);
	// void() ad_invsword_dieb6 =[ $deathb6, ad_invsword_dieb7] {};
	QCPP_STATE(34.0f, G->ad_invsword_dieb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:159
void ad_invsword_dieb7 ()
{
	QCPP_ENTERF(16586, 7);
	// void() ad_invsword_dieb7 =[ $deathb7, ad_invsword_dieb8] {
	QCPP_STATE(35.0f, G->ad_invsword_dieb8);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALB, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALB;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(574078, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:161
void ad_invsword_dieb8 ()
{
	QCPP_ENTERF(16587, 2);
	// void() ad_invsword_dieb8 =[ $deathb8, ad_invsword_dieb9] {};
	QCPP_STATE(36.0f, G->ad_invsword_dieb9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:162
void ad_invsword_dieb9 ()
{
	QCPP_ENTERF(16588, 2);
	// void() ad_invsword_dieb9 =[ $deathb9, ad_invsword_dieb10] {};
	QCPP_STATE(37.0f, G->ad_invsword_dieb10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:163
void ad_invsword_dieb10 ()
{
	QCPP_ENTERF(16589, 2);
	// void() ad_invsword_dieb10 =[ $deathb10, ad_invsword_dieb11] {ad_monster_death_postcheck();};
	QCPP_STATE(38.0f, G->ad_invsword_dieb11);
	QCPP_CALL(574085, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:164
void ad_invsword_dieb11 ()
{
	QCPP_ENTERF(16590, 2);
	// void() ad_invsword_dieb11 =[ $deathb11, ad_invsword_dieb11] {ad_monster_deadbody_check();};
	QCPP_STATE(39.0f, G->ad_invsword_dieb11);
	QCPP_CALL(574088, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:168
void ad_invsword_die ()
{
	QCPP_ENTERF(16591, 1);
	bool t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
	// if (random() > 0.5) ad_invsword_die1 (); // Forward
	t0 = qbi::random() > 0.5f;
	if (t0)
	{
		qc::ad_invsword_die1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_invsword_dieb1 ();     // Backward
	qc::ad_invsword_dieb1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_invsword.qc:181
void ad_monster_sword ()
{
	QCPP_ENTERF(16592, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_sword.mdl";
	QSETI(G->self, fld::mdl, 574108, QSTR(69234, "progs/mon_sword.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	QSETF(G->self, fld::ad_gib1sound, 574112, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = "";
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib2mdl, 574117, QSTR(53425, ""));
	}
	// if (random() < 0.5) self.ad_gib3mdl = "";
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib3mdl, 574122, QSTR(53425, ""));
	}
	// self.ad_idle_sound = ad_SOUND_EMPTY;
	QSETI(G->self, fld::ad_idle_sound, 574124, G->ad_SOUND_EMPTY);
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_sight_sound = "knight/ksight.wav";
	QSETI(G->self, fld::ad_sight_sound, 574128, QSTR(53629, "knight/ksight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.ad_pain_sound = ad_SOUND_IMP_METAL2;
	QSETI(G->self, fld::ad_pain_sound, 574132, G->ad_SOUND_IMP_METAL2);
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_death_sound = ad_SOUND_BRK_METAL;
	QSETI(G->self, fld::ad_death_sound, 574136, G->ad_SOUND_BRK_METAL);
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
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
	QSETF(G->self, fld::solid, 574150, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 574152, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 574157, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 75;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 574162, 75.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	QSETF(G->self, fld::ad_gibhealth, 574164, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;    // Still in one peice
	QSETF(G->self, fld::ad_gibbed, 574166, 0.0f);
	// self.ad_pain_flinch = 30;    // Low pain threshold
	QSETF(G->self, fld::ad_pain_flinch, 574168, 30.0f);
	// self.ad_attack_timer = ad_TRUE;   // Pain blocked on wakeup
	QSETF(G->self, fld::ad_attack_timer, 574170, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 574172, G->TRUE_);
	// self.ad_pain_longanim = ad_FALSE;   // No long stagger animation
	QSETF(G->self, fld::ad_pain_longanim, 574174, 0.0f);
	// self.ad_bleedcolour = ad_MON_BCOLOR_WHITE; // Grey dust
	QSETF(G->self, fld::ad_bleedcolour, 574176, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_steptype = ad_FS_FLYING;   // Where's the tiny swordfeet!
	QSETF(G->self, fld::ad_steptype, 574178, G->MOVETYPE_BOUNCE_);
	// self.ad_deathstring = " was slit open by a Phantom Swordsman\n";
	QSETI(G->self, fld::ad_deathstring, 574180, QSTR(56604, " was slit open by a Phantom Swordsman\n"));
	// if (self.delay <= 0) self.delay = 0.1;
	if (E(G->self)->delay <= 0.0f)
	{
		QSETF(G->self, fld::delay, 574185, 0.100000001f);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 574187, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 574189, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 574191, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 574193, 0.0f);
	// self.ad_th_stand = ad_invsword_stand;  // Standing upright
	QSETI(G->self, fld::ad_th_stand, 574195, G->ad_invsword_stand);
	// self.ad_th_walk = ad_invsword_walk;  // There is no walk
	QSETI(G->self, fld::ad_th_walk, 574197, G->ad_invsword_walk);
	// self.ad_th_run = ad_invsword_run;   // Running
	QSETI(G->self, fld::ad_th_run, 574199, G->ad_invsword_run);
	// self.ad_th_melee = ad_invsword_atk1;  // Sword attack
	QSETI(G->self, fld::ad_th_melee, 574201, G->ad_invsword_atk1);
	// self.ad_th_pain = ad_invsword_pain;  // No pain, just sound
	QSETI(G->self, fld::ad_th_pain, 574203, G->ad_invsword_pain);
	// self.ad_th_die = ad_invsword_die;   // fall to floor
	QSETI(G->self, fld::ad_th_die, 574205, G->ad_invsword_die);
	// self.ad_classtype = ad_CT_MONINVSWORD;
	QSETF(G->self, fld::ad_classtype, 574207, G->ad_CT_MONINVSWORD);
	// self.ad_classtype = ad_CT_MONKNIGHT;
	QSETF(G->self, fld::ad_classtype, 574209, G->ad_CT_MONKNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 574211, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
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
