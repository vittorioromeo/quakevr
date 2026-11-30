// ad_mon_xmas_santa.cpp -- the game code of QuakeC's ad/ad_mon_xmas_santa.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_xmas.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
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
constexpr int waitmin = 537;
constexpr int use = 43;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ltime = 7;
constexpr int health = 48;
constexpr int ad_attack_chance = 3421;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attack_timer = 3424;
constexpr int ad_attack_track = 3412;
constexpr int ad_pain_finished = 3035;
constexpr int solid = 9;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib1sound = 3794;
constexpr int ad_gib2sound = 3795;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_sound = 3512;
constexpr int noise2 = 103;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_idle_soundcom = 3509;
constexpr int ad_idle_soundcom2 = 3510;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_death_sound = 3497;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int flags = 76;
constexpr int ad_bossflag = 3374;
constexpr int ad_gibhealth = 3231;
constexpr int ad_blockudeath = 3820;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_infightextra = 3529;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_steptype = 3559;
constexpr int ad_poisonous = 3098;
constexpr int ad_attack_offset = 3428;
constexpr int ad_attack_rage = 3440;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_reflectlightning = 3407;
constexpr int ad_reflectplasma = 3408;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int noise = 101;
constexpr int message = 99;
constexpr int ad_nomonstercount = 3531;
constexpr int max_health = 79;
constexpr int ad_exactskin = 3383;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int dprint = 22;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_xmas_santa.qc:67
void ad_santa_seatA1 ()
{
	QCPP_ENTERF(18288, 2);
	// void() ad_santa_seatA1 = [ $sitA1, ad_santa_seatA2 ] {};
	QCPP_STATE(72.0f, G->ad_santa_seatA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:68
void ad_santa_seatA2 ()
{
	QCPP_ENTERF(18289, 2);
	// void() ad_santa_seatA2 = [ $sitA2, ad_santa_seatA3 ] {};
	QCPP_STATE(73.0f, G->ad_santa_seatA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:69
void ad_santa_seatA3 ()
{
	QCPP_ENTERF(18290, 2);
	// void() ad_santa_seatA3 = [ $sitA3, ad_santa_seatA4 ] {};
	QCPP_STATE(74.0f, G->ad_santa_seatA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:70
void ad_santa_seatA4 ()
{
	QCPP_ENTERF(18291, 2);
	// void() ad_santa_seatA4 = [ $sitA4, ad_santa_seatA5 ] {};
	QCPP_STATE(75.0f, G->ad_santa_seatA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:71
void ad_santa_seatA5 ()
{
	QCPP_ENTERF(18292, 2);
	// void() ad_santa_seatA5 = [ $sitA5, ad_santa_seatA6 ] {};
	QCPP_STATE(76.0f, G->ad_santa_seatA6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:72
void ad_santa_seatA6 ()
{
	QCPP_ENTERF(18293, 2);
	// void() ad_santa_seatA6 = [ $sitA6, ad_santa_seatA7 ] {};
	QCPP_STATE(77.0f, G->ad_santa_seatA7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:73
void ad_santa_seatA7 ()
{
	QCPP_ENTERF(18294, 3);
	// void() ad_santa_seatA7 = [ $sitA7, ad_santa_seatA1 ] {self.ad_th_stand();};
	QCPP_STATE(78.0f, G->ad_santa_seatA1);
	QCALLD(E(G->self)->ad_th_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:76
void ad_santa_seatB1 ()
{
	QCPP_ENTERF(18295, 2);
	// void() ad_santa_seatB1 = [ $sitB1, ad_santa_seatB2 ] {};
	QCPP_STATE(79.0f, G->ad_santa_seatB2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:77
void ad_santa_seatB2 ()
{
	QCPP_ENTERF(18296, 2);
	// void() ad_santa_seatB2 = [ $sitB2, ad_santa_seatB3 ] {};
	QCPP_STATE(80.0f, G->ad_santa_seatB3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:78
void ad_santa_seatB3 ()
{
	QCPP_ENTERF(18297, 2);
	// void() ad_santa_seatB3 = [ $sitB3, ad_santa_seatB4 ] {};
	QCPP_STATE(81.0f, G->ad_santa_seatB4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:79
void ad_santa_seatB4 ()
{
	QCPP_ENTERF(18298, 2);
	// void() ad_santa_seatB4 = [ $sitB4, ad_santa_seatB5 ] {};
	QCPP_STATE(82.0f, G->ad_santa_seatB5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:80
void ad_santa_seatB5 ()
{
	QCPP_ENTERF(18299, 2);
	// void() ad_santa_seatB5 = [ $sitB5, ad_santa_seatB6 ] {};
	QCPP_STATE(83.0f, G->ad_santa_seatB6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:81
void ad_santa_seatB6 ()
{
	QCPP_ENTERF(18300, 3);
	// void() ad_santa_seatB6 = [ $sitB6, ad_santa_seatB1 ] {self.ad_th_stand();};
	QCPP_STATE(84.0f, G->ad_santa_seatB1);
	QCALLD(E(G->self)->ad_th_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:85
void ad_santa_trigger ()
{
	QCPP_ENTERF(18301, 3);
	float t0;
	// if (self.waitmin > time) return;
	if (E(G->self)->waitmin > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.waitmin = ad_LARGE_TIMER;
	QSETF(G->self, fld::waitmin, 593279, G->ad_LARGE_TIMER);
	// self.use = ad_SUB_Null;
	QSETI(G->self, fld::use, 593281, G->ad_SUB_Null);
	// sound(self, ad_CHAN_WEAPON, self.noise2, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// self.think = ad_model_fade;
	QSETI(G->self, fld::think, 593290, G->ad_model_fade);
	// self.nextthink = time + 2 + random();
	t0 = G->time + 2.0f;
	t0 = t0 + qbi::random();
	QSETF(G->self, fld::nextthink, 593295, t0);
	// self.ltime = self.nextthink;
	QSETF(G->self, fld::ltime, 593298, E(G->self)->nextthink);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:105
void ad_santa_seated ()
{
	QCPP_ENTERF(18302, 6);
	float t0;
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 593302, E(G->self)->max_health);
	// self.use = ad_santa_trigger;
	QSETI(G->self, fld::use, 593304, G->ad_santa_trigger);
	// if (random() < 0.5) ad_santa_seatA1();
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		qc::ad_santa_seatA1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_santa_seatB1();
	qc::ad_santa_seatB1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:114
void ad_santa_stand1 ()
{
	QCPP_ENTERF(18303, 2);
	// void() ad_santa_stand1 = [ $stand1, ad_santa_stand2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_santa_stand2);
	QCPP_CALL(593314, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(593315, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:115
void ad_santa_stand2 ()
{
	QCPP_ENTERF(18304, 2);
	// void() ad_santa_stand2 = [ $stand2, ad_santa_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_santa_stand3);
	QCPP_CALL(593318, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:116
void ad_santa_stand3 ()
{
	QCPP_ENTERF(18305, 2);
	// void() ad_santa_stand3 = [ $stand3, ad_santa_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_santa_stand4);
	QCPP_CALL(593321, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:117
void ad_santa_stand4 ()
{
	QCPP_ENTERF(18306, 2);
	// void() ad_santa_stand4 = [ $stand4, ad_santa_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_santa_stand5);
	QCPP_CALL(593324, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:118
void ad_santa_stand5 ()
{
	QCPP_ENTERF(18307, 2);
	// void() ad_santa_stand5 = [ $stand5, ad_santa_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_santa_stand6);
	QCPP_CALL(593327, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:119
void ad_santa_stand6 ()
{
	QCPP_ENTERF(18308, 2);
	// void() ad_santa_stand6 = [ $stand6, ad_santa_stand1 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_santa_stand1);
	QCPP_CALL(593330, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:122
void ad_santa_walk1 ()
{
	QCPP_ENTERF(18309, 2);
	// void() ad_santa_walk1 = [ $run1, ad_santa_walk2 ] {ad_monster_idle_sound();ad_ai_walk(15);}
	QCPP_STATE(6.0f, G->ad_santa_walk2);
	QCPP_CALL(593333, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(593335, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:123
void ad_santa_walk2 ()
{
	QCPP_ENTERF(18310, 3);
	// void() ad_santa_walk2 = [ $run2, ad_santa_walk3 ] {ad_ai_walk(17);};
	QCPP_STATE(7.0f, G->ad_santa_walk3);
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(593339, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:124
void ad_santa_walk3 ()
{
	QCPP_ENTERF(18311, 3);
	// void() ad_santa_walk3 = [ $run3, ad_santa_walk4 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(15);};
	QCPP_STATE(8.0f, G->ad_santa_walk4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(593343, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(593345, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:125
void ad_santa_walk4 ()
{
	QCPP_ENTERF(18312, 3);
	// void() ad_santa_walk4 = [ $run4, ad_santa_walk5 ] {ad_ai_walk(15);};
	QCPP_STATE(9.0f, G->ad_santa_walk5);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(593349, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:126
void ad_santa_walk5 ()
{
	QCPP_ENTERF(18313, 3);
	// void() ad_santa_walk5 = [ $run5, ad_santa_walk6 ] {ad_ai_walk(17);};
	QCPP_STATE(10.0f, G->ad_santa_walk6);
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(593353, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:127
void ad_santa_walk6 ()
{
	QCPP_ENTERF(18314, 3);
	// void() ad_santa_walk6 = [ $run6, ad_santa_walk1 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(15);};
	QCPP_STATE(11.0f, G->ad_santa_walk1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(593357, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(593359, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:130
void ad_santa_run1 ()
{
	QCPP_ENTERF(18315, 2);
	// void() ad_santa_run1 = [ $run1, ad_santa_run2 ] {ad_monster_idle_sound();ad_ai_run(20);}
	QCPP_STATE(6.0f, G->ad_santa_run2);
	QCPP_CALL(593362, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(593364, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:131
void ad_santa_run2 ()
{
	QCPP_ENTERF(18316, 3);
	// void() ad_santa_run2 = [ $run2, ad_santa_run3 ] {ad_ai_run(24);};
	QCPP_STATE(7.0f, G->ad_santa_run3);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(593368, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:132
void ad_santa_run3 ()
{
	QCPP_ENTERF(18317, 3);
	// void() ad_santa_run3 = [ $run3, ad_santa_run4 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(20);};
	QCPP_STATE(8.0f, G->ad_santa_run4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(593372, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(593374, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:133
void ad_santa_run4 ()
{
	QCPP_ENTERF(18318, 3);
	// void() ad_santa_run4 = [ $run4, ad_santa_run5 ] {ad_ai_run(20);};
	QCPP_STATE(9.0f, G->ad_santa_run5);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(593378, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:134
void ad_santa_run5 ()
{
	QCPP_ENTERF(18319, 3);
	// void() ad_santa_run5 = [ $run5, ad_santa_run6 ] {ad_ai_run(24);};
	QCPP_STATE(10.0f, G->ad_santa_run6);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(593382, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:135
void ad_santa_run6 ()
{
	QCPP_ENTERF(18320, 3);
	// void() ad_santa_run6 = [ $run6, ad_santa_run1 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(20);};
	QCPP_STATE(11.0f, G->ad_santa_run1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(593386, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(593388, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:141
void ad_SantaMelee ()
{
	QCPP_ENTERF(18321, 2);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_charge(10); // + ai_face()
	qc::ad_ai_charge(10.0f);
	// ad_ai_damagebreakable(50);
	qc::ad_ai_damagebreakable(50.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESANTA,ad_FALSE), ad_FALSE, ad_FALSE)) return; // AD support: reach and melee arc (fight.qc VR_MeleeBlow)
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(593407, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		QCPP_LEAVE(); return;
	}
	// sound(self, ad_CHAN_WEAPON, "xmas/santa/sack_hit.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69753, "xmas/santa/sack_hit.wav"), 1.0f, G->TRUE_);
	// ad_ldmg = (random() + random() + random()) * 20;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 20.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood(G->self, QI(QF(E(G->self)->enemy)), ad_ldmg * 3.0f);
	// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
	t0 = QI(qc::ad_crandom() * 100.0f);
	qc::ad_SpawnMeatSpray(G->self, QI(QF(E(G->self)->enemy)), QF(t0));
	// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
	t0 = QI(qc::ad_crandom() * 100.0f);
	qc::ad_SpawnMeatSpray(G->self, QI(QF(E(G->self)->enemy)), QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:169
void ad_santa_sack1 ()
{
	QCPP_ENTERF(18322, 2);
	// void() ad_santa_sack1 = [ $sack1, ad_santa_sack2 ] {ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_santa_sack2);
	QCPP_CALL(593456, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:170
void ad_santa_sack2 ()
{
	QCPP_ENTERF(18323, 2);
	// void() ad_santa_sack2 = [ $sack2, ad_santa_sack3 ] {};
	QCPP_STATE(33.0f, G->ad_santa_sack3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:171
void ad_santa_sack3 ()
{
	QCPP_ENTERF(18324, 2);
	// void() ad_santa_sack3 = [ $sack3, ad_santa_sack4 ] {ad_ai_face();};
	QCPP_STATE(34.0f, G->ad_santa_sack4);
	QCPP_CALL(593461, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:172
void ad_santa_sack4 ()
{
	QCPP_ENTERF(18325, 2);
	// void() ad_santa_sack4 = [ $sack4, ad_santa_sack5 ] {ad_ai_face();
	QCPP_STATE(35.0f, G->ad_santa_sack5);
	QCPP_CALL(593464, 0, qct::ad_ai_face);
	// sound(self, ad_CHAN_WEAPON, "xmas/santa/sack_swing.wav", 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(69754, "xmas/santa/sack_swing.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(593470, 5, qct::sound);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:176
void ad_santa_sack5 ()
{
	QCPP_ENTERF(18326, 3);
	// void() ad_santa_sack5 = [ $sack5, ad_santa_sack6 ] {ad_ai_charge(10);};
	QCPP_STATE(36.0f, G->ad_santa_sack6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(593474, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:177
void ad_santa_sack6 ()
{
	QCPP_ENTERF(18327, 3);
	// void() ad_santa_sack6 = [ $sack6, ad_santa_sack7 ] {ad_ai_charge(10);};
	QCPP_STATE(37.0f, G->ad_santa_sack7);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(593478, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:178
void ad_santa_sack7 ()
{
	QCPP_ENTERF(18328, 3);
	// void() ad_santa_sack7 = [ $sack7, ad_santa_sack8 ] {ad_ai_charge(10);};
	QCPP_STATE(38.0f, G->ad_santa_sack8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(593482, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:179
void ad_santa_sack8 ()
{
	QCPP_ENTERF(18329, 2);
	// void() ad_santa_sack8 = [ $sack8, ad_santa_sack9 ] {ad_SantaMelee();};
	QCPP_STATE(39.0f, G->ad_santa_sack9);
	QCPP_CALL(593485, 0, qct::ad_SantaMelee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:180
void ad_santa_sack9 ()
{
	QCPP_ENTERF(18330, 2);
	// void() ad_santa_sack9 = [ $sack9, ad_santa_sack10 ] {};
	QCPP_STATE(40.0f, G->ad_santa_sack10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:181
void ad_santa_sack10 ()
{
	QCPP_ENTERF(18331, 4);
	float t0, t1;
	// void() ad_santa_sack10 = [ $sack10, ad_santa_run1 ] {
	QCPP_STATE(41.0f, G->ad_santa_run1);
	// if (ad_ai_checkmelee(ad_MONAI_MELEESANTA,ad_FALSE) && self.enemy.health > 0) {
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(E(G->self)->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.health > 0) self.think = ad_santa_sack3;
		if (E(G->self)->health > 0.0f)
		{
			QSETI(G->self, fld::think, 593504, G->ad_santa_sack3);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:192
void ad_Santa_FireSnow ()
{
	QCPP_ENTERF(18332, 18);
	[[maybe_unused]] glm::vec3 ad_dir;
	glm::vec3 ad_org, ad_spot1, ad_spot2, v0;
	// self.ad_attack_chance = self.ad_attack_chance + 1;
	QSETF(G->self, fld::ad_attack_chance, 593509, E(G->self)->ad_attack_chance + 1.0f);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 593513, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_SANTAPROJ + (ad_skill * ad_SPEED_SANTASKILL);
	QSETF(G->self, fld::ad_attack_speed, 593517, G->VR_TRAILER_CLEAN_RADIUS_ + (G->ad_skill * G->MAX_CHARMER_DISTANCE_));
	// sound (self, ad_CHAN_WEAPON, "xmas/santa/fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69755, "xmas/santa/fire.wav"), 1.0f, G->TRUE_);
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_dir = normalize(self.ad_attack_track - ad_org);
	ad_dir = qbi::normalize(E(G->self)->ad_attack_track - ad_org);
	// ad_spot1 = ad_org + v_right*6;
	ad_spot1 = ad_org + (G->v_right * 6.0f);
	// ad_spot2 = normalize((self.ad_attack_track+v_right*6) - ad_spot1);
	ad_spot2 = qbi::normalize((E(G->self)->ad_attack_track + (G->v_right * 6.0f)) - ad_spot1);
	// ad_launch_projectile (ad_spot1, ad_spot2, ad_CT_PROJ_SANTA, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_spot1, ad_spot2, G->ad_CT_PROJ_SANTA, E(G->self)->ad_attack_speed);
	// ad_spot1 = ad_org - v_right*6;
	ad_spot1 = ad_org - (G->v_right * 6.0f);
	// ad_spot2 = normalize((self.ad_attack_track-v_right*6) - ad_spot1);
	ad_spot2 = qbi::normalize((E(G->self)->ad_attack_track - (G->v_right * 6.0f)) - ad_spot1);
	// ad_launch_projectile (ad_spot1, ad_spot2, ad_CT_PROJ_SANTA, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_spot1, ad_spot2, G->ad_CT_PROJ_SANTA, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:224
void ad_santa_snow1 ()
{
	QCPP_ENTERF(18333, 2);
	// void() ad_santa_snow1 = [ $attack1, ad_santa_snow2 ] {ad_ai_trackenemy();
	QCPP_STATE(28.0f, G->ad_santa_snow2);
	QCPP_CALL(593564, 0, qct::ad_ai_trackenemy);
	// sound(self, ad_CHAN_WEAPON, "xmas/santa/fire.wav", 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(69755, "xmas/santa/fire.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(593570, 5, qct::sound);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:228
void ad_santa_snow2 ()
{
	QCPP_ENTERF(18334, 2);
	// void() ad_santa_snow2 = [ $attack2, ad_santa_snow3 ] {ad_ai_trackenemy();};
	QCPP_STATE(29.0f, G->ad_santa_snow3);
	QCPP_CALL(593573, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:229
void ad_santa_snow3 ()
{
	QCPP_ENTERF(18335, 2);
	// void() ad_santa_snow3 = [ $attack3, ad_santa_snow4 ] {ad_Santa_FireSnow();};
	QCPP_STATE(30.0f, G->ad_santa_snow4);
	QCPP_CALL(593576, 0, qct::ad_Santa_FireSnow);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:230
void ad_santa_snow4 ()
{
	QCPP_ENTERF(18336, 2);
	float t0;
	// void() ad_santa_snow4 = [ $attack4, ad_santa_run1 ] {ad_ai_trackenemy();
	QCPP_STATE(31.0f, G->ad_santa_run1);
	qc::ad_ai_trackenemy();
	// if (self.ad_attack_chance < ad_MONAI_SANTAMAX) {
	if (E(G->self)->ad_attack_chance < G->IID_LAVA_NAILGUN_)
	{
		// if ( ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE) ) {
		t0 = qc::ad_visxray(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand) != 0.0f;
		if (QI(t0))
		{
			// self.ad_attack_timer = time + 0.8;
			QSETF(G->self, fld::ad_attack_timer, 593591, G->time + 0.800000012f);
		}
		// if (self.ad_attack_timer > time) self.think = ad_santa_snow1;
		if (E(G->self)->ad_attack_timer > G->time)
		{
			QSETI(G->self, fld::think, 593596, G->ad_santa_snow1);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:243
void ad_santa_snowstart ()
{
	QCPP_ENTERF(18337, 9);
	glm::vec3 v0;
	// self.ad_attack_track = self.enemy.origin;
	v0 = E(E(G->self)->enemy)->origin;
	QSETV3(G->self, fld::ad_attack_track, 593601, v0);
	// self.ad_attack_chance = self.ad_attack_timer = 0;
	QSETF(G->self, fld::ad_attack_timer, 593603, 0.0f);
	QSETF(G->self, fld::ad_attack_chance, 593605, 0.0f);
	// ad_santa_snow1();
	qc::ad_santa_snow1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:252
void ad_santa_painA1 ()
{
	QCPP_ENTERF(18338, 2);
	// void() ad_santa_painA1 = [ $painA1, ad_santa_painA2 ] {};
	QCPP_STATE(42.0f, G->ad_santa_painA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:253
void ad_santa_painA2 ()
{
	QCPP_ENTERF(18339, 2);
	// void() ad_santa_painA2 = [ $painA2, ad_santa_painA3 ] {};
	QCPP_STATE(43.0f, G->ad_santa_painA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:254
void ad_santa_painA3 ()
{
	QCPP_ENTERF(18340, 2);
	// void() ad_santa_painA3 = [ $painA3, ad_santa_painA4 ] {};
	QCPP_STATE(44.0f, G->ad_santa_painA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:255
void ad_santa_painA4 ()
{
	QCPP_ENTERF(18341, 2);
	// void() ad_santa_painA4 = [ $painA4, ad_santa_painA5 ] {};
	QCPP_STATE(45.0f, G->ad_santa_painA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:256
void ad_santa_painA5 ()
{
	QCPP_ENTERF(18342, 2);
	// void() ad_santa_painA5 = [ $painA5, ad_santa_run1 ] {};
	QCPP_STATE(46.0f, G->ad_santa_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:259
void ad_santa_painB1 ()
{
	QCPP_ENTERF(18343, 2);
	// void() ad_santa_painB1 = [ $painB1, ad_santa_painB2 ] {};
	QCPP_STATE(47.0f, G->ad_santa_painB2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:260
void ad_santa_painB2 ()
{
	QCPP_ENTERF(18344, 2);
	// void() ad_santa_painB2 = [ $painB2, ad_santa_painB3 ] {};
	QCPP_STATE(48.0f, G->ad_santa_painB3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:261
void ad_santa_painB3 ()
{
	QCPP_ENTERF(18345, 2);
	// void() ad_santa_painB3 = [ $painB3, ad_santa_painB4 ] {};
	QCPP_STATE(49.0f, G->ad_santa_painB4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:262
void ad_santa_painB4 ()
{
	QCPP_ENTERF(18346, 2);
	// void() ad_santa_painB4 = [ $painB4, ad_santa_painB5 ] {};
	QCPP_STATE(50.0f, G->ad_santa_painB5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:263
void ad_santa_painB5 ()
{
	QCPP_ENTERF(18347, 2);
	// void() ad_santa_painB5 = [ $painB5, ad_santa_run1 ] {};
	QCPP_STATE(51.0f, G->ad_santa_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:267
void ad_santa_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(18348, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.spawnflags & ad_MON_SANTA_GOOD) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound2)), 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		}
		t0 = E(G->self)->ad_pain_check == 1.0f;
		if (!QI(t0))
		{
			t1 = E(G->self)->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() < 0.8) ad_santa_painA1 ();
			t0 = qbi::random() < 0.800000012f;
			if (QI(t0))
			{
				qc::ad_santa_painA1();
				// };
				QCPP_LEAVE(); return;
			}
			// ad_santa_painB1 ();
			qc::ad_santa_painB1();
			// self.ad_pain_finished = time + 2;
			QSETF(G->self, fld::ad_pain_finished, 593670, G->time + 2.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:292
void ad_santa_die1 ()
{
	QCPP_ENTERF(18349, 2);
	// void() ad_santa_die1 =[ $death1, ad_santa_die2] {};
	QCPP_STATE(52.0f, G->ad_santa_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:293
void ad_santa_die2 ()
{
	QCPP_ENTERF(18350, 2);
	// void() ad_santa_die2 =[ $death2, ad_santa_die3] {ad_monster_check_gib();};
	QCPP_STATE(53.0f, G->ad_santa_die3);
	QCPP_CALL(593676, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:294
void ad_santa_die3 ()
{
	QCPP_ENTERF(18351, 2);
	// void() ad_santa_die3 =[ $death3, ad_santa_die4] {ad_monster_check_gib();
	QCPP_STATE(54.0f, G->ad_santa_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 593680, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:296
void ad_santa_die4 ()
{
	QCPP_ENTERF(18352, 2);
	// void() ad_santa_die4 =[ $death4, ad_santa_die5] {};
	QCPP_STATE(55.0f, G->ad_santa_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:297
void ad_santa_die5 ()
{
	QCPP_ENTERF(18353, 2);
	// void() ad_santa_die5 =[ $death5, ad_santa_die6] {};
	QCPP_STATE(56.0f, G->ad_santa_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:298
void ad_santa_die6 ()
{
	QCPP_ENTERF(18354, 2);
	// void() ad_santa_die6 =[ $death6, ad_santa_die7] {};
	QCPP_STATE(57.0f, G->ad_santa_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:299
void ad_santa_die7 ()
{
	QCPP_ENTERF(18355, 2);
	// void() ad_santa_die7 =[ $death7, ad_santa_die8] {};
	QCPP_STATE(58.0f, G->ad_santa_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:300
void ad_santa_die8 ()
{
	QCPP_ENTERF(18356, 2);
	// void() ad_santa_die8 =[ $death8, ad_santa_die9] {};
	QCPP_STATE(59.0f, G->ad_santa_die9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:301
void ad_santa_die9 ()
{
	QCPP_ENTERF(18357, 2);
	// void() ad_santa_die9 =[ $death9, ad_santa_die10] {ad_monster_death_postcheck();};
	QCPP_STATE(60.0f, G->ad_santa_die10);
	QCPP_CALL(593694, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:302
void ad_santa_die10 ()
{
	QCPP_ENTERF(18358, 2);
	// void() ad_santa_die10 =[ $death10, ad_santa_die10] {ad_monster_deadbody_check();};
	QCPP_STATE(61.0f, G->ad_santa_die10);
	QCPP_CALL(593697, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:305
void ad_santa_dieb1 ()
{
	QCPP_ENTERF(18359, 2);
	// void() ad_santa_dieb1 =[ $bdeath1, ad_santa_dieb2] {};
	QCPP_STATE(62.0f, G->ad_santa_dieb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:306
void ad_santa_dieb2 ()
{
	QCPP_ENTERF(18360, 2);
	// void() ad_santa_dieb2 =[ $bdeath2, ad_santa_dieb3] {ad_monster_check_gib();};
	QCPP_STATE(63.0f, G->ad_santa_dieb3);
	QCPP_CALL(593702, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:307
void ad_santa_dieb3 ()
{
	QCPP_ENTERF(18361, 2);
	// void() ad_santa_dieb3 =[ $bdeath3, ad_santa_dieb4] {ad_monster_check_gib();
	QCPP_STATE(64.0f, G->ad_santa_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 593706, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:309
void ad_santa_dieb4 ()
{
	QCPP_ENTERF(18362, 2);
	// void() ad_santa_dieb4 =[ $bdeath4, ad_santa_dieb5] {};
	QCPP_STATE(65.0f, G->ad_santa_dieb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:310
void ad_santa_dieb5 ()
{
	QCPP_ENTERF(18363, 2);
	// void() ad_santa_dieb5 =[ $bdeath5, ad_santa_dieb6] {};
	QCPP_STATE(66.0f, G->ad_santa_dieb6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:311
void ad_santa_dieb6 ()
{
	QCPP_ENTERF(18364, 2);
	// void() ad_santa_dieb6 =[ $bdeath6, ad_santa_dieb7] {};
	QCPP_STATE(67.0f, G->ad_santa_dieb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:312
void ad_santa_dieb7 ()
{
	QCPP_ENTERF(18365, 2);
	// void() ad_santa_dieb7 =[ $bdeath7, ad_santa_dieb8] {};
	QCPP_STATE(68.0f, G->ad_santa_dieb8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:313
void ad_santa_dieb8 ()
{
	QCPP_ENTERF(18366, 3);
	// void() ad_santa_dieb8 =[ $bdeath8, ad_santa_dieb9] {ad_ai_back(4);ad_monster_death_postcheck();};
	QCPP_STATE(69.0f, G->ad_santa_dieb9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(593719, 1, qct::ad_ai_back);
	QCPP_CALL(593720, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:314
void ad_santa_dieb9 ()
{
	QCPP_ENTERF(18367, 2);
	// void() ad_santa_dieb9 =[ $bdeath9, ad_santa_dieb9] {ad_monster_deadbody_check();};
	QCPP_STATE(70.0f, G->ad_santa_dieb9);
	QCPP_CALL(593723, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:318
void ad_santa_die ()
{
	QCPP_ENTERF(18368, 4);
	float t0;
	// if (self.spawnflags & ad_MON_SANTA_GOOD) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_santa_die1 ();
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_santa_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_santa_dieb1 ();
		qc::ad_santa_dieb1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_santa.qc:339
void ad_monster_xmas_santa ()
{
	QCPP_ENTERF(18369, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/xmas/mon_santa.mdl";  // Big Sack Man!
	QSETI(G->self, fld::mdl, 593750, QSTR(69756, "progs/xmas/mon_santa.mdl"));
	// self.ad_headmdl = "progs/xmas/h_santa.mdl"; // Pointy Face
	QSETI(G->self, fld::ad_headmdl, 593752, QSTR(58026, "progs/xmas/h_santa.mdl"));
	// self.ad_gib1mdl = "progs/xmas/gib_santagun.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 593754, QSTR(69757, "progs/xmas/gib_santagun.mdl"));
	// self.ad_gib2mdl = "progs/xmas/gib_santasack.mdl";
	QSETI(G->self, fld::ad_gib2mdl, 593756, QSTR(69758, "progs/xmas/gib_santasack.mdl"));
	// self.ad_gib3mdl = "progs/xmas/gib_snowball.mdl"; // Snowballs
	QSETI(G->self, fld::ad_gib3mdl, 593758, QSTR(69744, "progs/xmas/gib_snowball.mdl"));
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	QSETF(G->self, fld::ad_gib1sound, 593760, G->VR_MELEE_JUMP_);
	// self.ad_gib2sound = ad_GIB_IMPACT_WOOD;
	QSETF(G->self, fld::ad_gib2sound, 593762, G->VR_MELEE_JUMP_);
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (ad_MODEL_PROJ_SNOWBALL);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SNOWBALL);
	// if (self.spawnflags & ad_MON_SANTA_GOOD) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_idle_sound = "xmas/santa/good_hohoho.wav";
		QSETI(G->self, fld::ad_idle_sound, 593778, QSTR(69759, "xmas/santa/good_hohoho.wav"));
		// precache_sound (self.ad_idle_sound);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
		// self.ad_sight_sound = "xmas/santa/good_hohoho.wav";
		QSETI(G->self, fld::ad_sight_sound, 593782, QSTR(69759, "xmas/santa/good_hohoho.wav"));
		// precache_sound (self.ad_sight_sound);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
		// self.noise2 = "xmas/santa/good_saved.wav";
		QSETI(G->self, fld::noise2, 593786, QSTR(69760, "xmas/santa/good_saved.wav"));
		// precache_sound (self.noise2);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
		// else {
		// self.ad_idle_sound = "xmas/santa/hohoho.wav"; // Slow ho-ho-ho
	}
	else
	{
		QSETI(G->self, fld::ad_idle_sound, 593791, QSTR(69761, "xmas/santa/hohoho.wav"));
		// self.ad_idle_sound2 = "xmas/santa/laugh1.wav"; // long laugh
		QSETI(G->self, fld::ad_idle_sound2, 593793, QSTR(69762, "xmas/santa/laugh1.wav"));
		// precache_sound (self.ad_idle_sound);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
		// precache_sound (self.ad_idle_sound2);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
		// self.ad_idle_soundcom = "xmas/santa/laugh3_com.wav";
		QSETI(G->self, fld::ad_idle_soundcom, 593799, QSTR(69763, "xmas/santa/laugh3_com.wav"));
		// self.ad_idle_soundcom2 = "xmas/santa/hohoho.wav";
		QSETI(G->self, fld::ad_idle_soundcom2, 593801, QSTR(69761, "xmas/santa/hohoho.wav"));
		// precache_sound (self.ad_idle_soundcom);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_soundcom));
		// precache_sound (self.ad_idle_soundcom2);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_soundcom2));
		// self.ad_sight_sound = "xmas/santa/sight.wav";
		QSETI(G->self, fld::ad_sight_sound, 593807, QSTR(69764, "xmas/santa/sight.wav"));
		// precache_sound (self.ad_sight_sound);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
		// precache_sound ("xmas/santa/sack_swing.wav");
	}
	QBUILTIN(qb::precache_sound, QSTR(69754, "xmas/santa/sack_swing.wav"));
	// precache_sound ("xmas/santa/sack_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(69753, "xmas/santa/sack_hit.wav"));
	// precache_sound ("xmas/santa/fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(69755, "xmas/santa/fire.wav"));
	// self.ad_pain_sound = "xmas/santa/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 593817, QSTR(69765, "xmas/santa/pain1.wav"));
	// self.ad_pain_sound2 = "xmas/santa/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 593819, QSTR(69766, "xmas/santa/pain2.wav"));
	// self.ad_death_sound = "xmas/santa/death2.wav";
	QSETI(G->self, fld::ad_death_sound, 593821, QSTR(69767, "xmas/santa/death2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 593829, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 593831, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 593836, G->AID_LAVA_NAILS_);
	}
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 593838, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	QSETF(G->self, fld::ad_bossflag, 593840, G->TRUE_);
	// if (self.health < 1) self.health = 1200;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 593845, 1200.0f);
	}
	// self.ad_gibhealth = -60;   // Difficult to gib
	QSETF(G->self, fld::ad_gibhealth, 593847, -60.0f);
	// self.ad_blockudeath = ad_TRUE;  // no humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 593849, G->TRUE_);
	// self.ad_gibbed = ad_FALSE;   // Still in one peice
	QSETF(G->self, fld::ad_gibbed, 593851, 0.0f);
	// self.ad_pain_flinch = 200;   // Strong pain threshold
	QSETF(G->self, fld::ad_pain_flinch, 593853, 200.0f);
	// self.ad_pain_timeout = 2;   // Stop constant pain
	QSETF(G->self, fld::ad_pain_timeout, 593855, 2.0f);
	// self.ad_infightextra = 8;   // Does not like infighting
	QSETF(G->self, fld::ad_infightextra, 593857, 8.0f);
	// self.ad_pain_longanim = ad_FALSE;  // No long pain animation
	QSETF(G->self, fld::ad_pain_longanim, 593859, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	QSETF(G->self, fld::ad_no_liquiddmg, 593861, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEHEAVY; // Giant boots!
	QSETF(G->self, fld::ad_steptype, 593863, G->AID_LAVA_NAILS_);
	// self.ad_poisonous = ad_FALSE;   // Not Supported
	QSETF(G->self, fld::ad_poisonous, 593865, 0.0f);
	// self.ad_attack_offset = '28 22 26';// End of gun
	QSETV3(G->self, fld::ad_attack_offset, 593867, glm::vec3(28.0f, 22.0f, 26.0f));
	// self.ad_attack_rage = ad_TRUE;  // Not in combat yet
	QSETF(G->self, fld::ad_attack_rage, 593869, G->TRUE_);
	// self.ad_deathstring = " was wrapped up by Santa\n";
	QSETI(G->self, fld::ad_deathstring, 593871, QSTR(69771, " was wrapped up by Santa\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 593873, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 593875, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0.5;
	QSETF(G->self, fld::ad_resist_cells, 593877, 0.5f);
	QSETF(G->self, fld::ad_resist_rockets, 593879, 0.5f);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	QSETF(G->self, fld::ad_reflectlightning, 593881, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	QSETF(G->self, fld::ad_reflectplasma, 593883, G->TRUE_);
	// self.ad_th_pain = ad_santa_pain;
	QSETI(G->self, fld::ad_th_pain, 593885, G->ad_santa_pain);
	// self.ad_th_die = ad_santa_die;
	QSETI(G->self, fld::ad_th_die, 593887, G->ad_santa_die);
	// if (self.spawnflags & ad_MON_SANTA_GOOD) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.targetname == "") {
		if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
		{
			// dprint("\b[GOOD SANTA]\b Missing targetname name!\n");
			QBUILTIN(qb::dprint, QSTR(69772, "............ Missing targetname name!\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.noise = ad_SOUND_EMPTY;
		QSETI(G->self, fld::noise, 593902, G->ad_SOUND_EMPTY);
		// if (self.message == "")
		if (QCPP_SEQ(E(G->self)->message, QSTR(53425, "")))
		{
			// self.message = "You have rescued Santa!\nfrom the claws of hell!\n";
			QSETI(G->self, fld::message, 593907, QSTR(69773, "You have rescued Santa!\nfrom the claws of hell!\n"));
		}
		// self.ad_resist_shells = self.ad_resist_nails = 1.0;
		QSETF(G->self, fld::ad_resist_nails, 593909, 1.0f);
		QSETF(G->self, fld::ad_resist_shells, 593911, 1.0f);
		// self.ad_resist_rockets = self.ad_resist_cells = 1.0;
		QSETF(G->self, fld::ad_resist_cells, 593913, 1.0f);
		QSETF(G->self, fld::ad_resist_rockets, 593915, 1.0f);
		// self.ad_nomonstercount = ad_TRUE;
		QSETF(G->self, fld::ad_nomonstercount, 593917, G->TRUE_);
		// self.health = self.max_health = ad_MEGADEATH;
		QSETF(G->self, fld::max_health, 593919, G->ad_MEGADEATH);
		QSETF(G->self, fld::health, 593921, G->ad_MEGADEATH);
		// self.ad_gibhealth = ad_MON_NEVERGIB;
		QSETF(G->self, fld::ad_gibhealth, 593923, G->ad_MON_NEVERGIB);
		// self.ad_exactskin = 1;
		QSETF(G->self, fld::ad_exactskin, 593925, 1.0f);
		// self.ad_th_stand = ad_santa_seated;
		QSETI(G->self, fld::ad_th_stand, 593927, G->ad_santa_seated);
		// self.ad_th_walk = ad_santa_seated;
		QSETI(G->self, fld::ad_th_walk, 593929, G->ad_santa_seated);
		// self.ad_th_run = ad_santa_seated;
		QSETI(G->self, fld::ad_th_run, 593931, G->ad_santa_seated);
		// self.waitmin = 0;
		QSETF(G->self, fld::waitmin, 593933, 0.0f);
		// else {
		// self.ad_th_checkattack = ad_SantaCheckAttack;
	}
	else
	{
		QSETI(G->self, fld::ad_th_checkattack, 593936, G->ad_SantaCheckAttack);
		// self.ad_th_stand = ad_santa_stand1;
		QSETI(G->self, fld::ad_th_stand, 593938, G->ad_santa_stand1);
		// self.ad_th_walk = ad_santa_walk1;
		QSETI(G->self, fld::ad_th_walk, 593940, G->ad_santa_walk1);
		// self.ad_th_run = ad_santa_run1;
		QSETI(G->self, fld::ad_th_run, 593942, G->ad_santa_run1);
		// self.ad_th_melee = ad_santa_sack1;
		QSETI(G->self, fld::ad_th_melee, 593944, G->ad_santa_sack1);
		// self.ad_th_missile = ad_santa_snowstart;
		QSETI(G->self, fld::ad_th_missile, 593946, G->ad_santa_snowstart);
		// self.ad_classtype = ad_CT_MONSANTA;
	}
	QSETF(G->self, fld::ad_classtype, 593948, G->ad_CT_MONSANTA);
	// self.ad_classgroup = ad_CG_XMAS;
	QSETF(G->self, fld::ad_classgroup, 593950, G->ad_CG_XMAS);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 593952, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_santa_seatA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatA1 ();
	QCPP_DONEG();
}
void ad_santa_seatA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatA2 ();
	QCPP_DONEG();
}
void ad_santa_seatA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatA3 ();
	QCPP_DONEG();
}
void ad_santa_seatA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatA4 ();
	QCPP_DONEG();
}
void ad_santa_seatA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatA5 ();
	QCPP_DONEG();
}
void ad_santa_seatA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatA6 ();
	QCPP_DONEG();
}
void ad_santa_seatA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatA7 ();
	QCPP_DONEG();
}
void ad_santa_seatB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatB1 ();
	QCPP_DONEG();
}
void ad_santa_seatB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatB2 ();
	QCPP_DONEG();
}
void ad_santa_seatB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatB3 ();
	QCPP_DONEG();
}
void ad_santa_seatB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatB4 ();
	QCPP_DONEG();
}
void ad_santa_seatB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatB5 ();
	QCPP_DONEG();
}
void ad_santa_seatB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seatB6 ();
	QCPP_DONEG();
}
void ad_santa_trigger ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_trigger ();
	QCPP_DONEG();
}
void ad_santa_seated ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_seated ();
	QCPP_DONEG();
}
void ad_santa_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_stand1 ();
	QCPP_DONEG();
}
void ad_santa_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_stand2 ();
	QCPP_DONEG();
}
void ad_santa_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_stand3 ();
	QCPP_DONEG();
}
void ad_santa_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_stand4 ();
	QCPP_DONEG();
}
void ad_santa_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_stand5 ();
	QCPP_DONEG();
}
void ad_santa_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_stand6 ();
	QCPP_DONEG();
}
void ad_santa_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_walk1 ();
	QCPP_DONEG();
}
void ad_santa_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_walk2 ();
	QCPP_DONEG();
}
void ad_santa_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_walk3 ();
	QCPP_DONEG();
}
void ad_santa_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_walk4 ();
	QCPP_DONEG();
}
void ad_santa_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_walk5 ();
	QCPP_DONEG();
}
void ad_santa_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_walk6 ();
	QCPP_DONEG();
}
void ad_santa_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_run1 ();
	QCPP_DONEG();
}
void ad_santa_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_run2 ();
	QCPP_DONEG();
}
void ad_santa_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_run3 ();
	QCPP_DONEG();
}
void ad_santa_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_run4 ();
	QCPP_DONEG();
}
void ad_santa_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_run5 ();
	QCPP_DONEG();
}
void ad_santa_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_run6 ();
	QCPP_DONEG();
}
void ad_SantaMelee ()
{
	float *const qg = qcvm->globals;
	qc::ad_SantaMelee ();
	QCPP_DONEG();
}
void ad_santa_sack1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_sack1 ();
	QCPP_DONEG();
}
void ad_santa_sack2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_sack2 ();
	QCPP_DONEG();
}
void ad_santa_sack3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_sack3 ();
	QCPP_DONEG();
}
void ad_santa_sack4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_sack4 ();
	QCPP_DONEG();
}
void ad_santa_sack5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_sack5 ();
	QCPP_DONEG();
}
void ad_santa_sack6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_sack6 ();
	QCPP_DONEG();
}
void ad_santa_sack7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_sack7 ();
	QCPP_DONEG();
}
void ad_santa_sack8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_sack8 ();
	QCPP_DONEG();
}
void ad_santa_sack9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_sack9 ();
	QCPP_DONEG();
}
void ad_santa_sack10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_sack10 ();
	QCPP_DONEG();
}
void ad_Santa_FireSnow ()
{
	float *const qg = qcvm->globals;
	qc::ad_Santa_FireSnow ();
	QCPP_DONEG();
}
void ad_santa_snow1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_snow1 ();
	QCPP_DONEG();
}
void ad_santa_snow2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_snow2 ();
	QCPP_DONEG();
}
void ad_santa_snow3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_snow3 ();
	QCPP_DONEG();
}
void ad_santa_snow4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_snow4 ();
	QCPP_DONEG();
}
void ad_santa_snowstart ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_snowstart ();
	QCPP_DONEG();
}
void ad_santa_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_painA1 ();
	QCPP_DONEG();
}
void ad_santa_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_painA2 ();
	QCPP_DONEG();
}
void ad_santa_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_painA3 ();
	QCPP_DONEG();
}
void ad_santa_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_painA4 ();
	QCPP_DONEG();
}
void ad_santa_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_painA5 ();
	QCPP_DONEG();
}
void ad_santa_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_painB1 ();
	QCPP_DONEG();
}
void ad_santa_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_painB2 ();
	QCPP_DONEG();
}
void ad_santa_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_painB3 ();
	QCPP_DONEG();
}
void ad_santa_painB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_painB4 ();
	QCPP_DONEG();
}
void ad_santa_painB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_painB5 ();
	QCPP_DONEG();
}
void ad_santa_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_santa_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_die1 ();
	QCPP_DONEG();
}
void ad_santa_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_die2 ();
	QCPP_DONEG();
}
void ad_santa_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_die3 ();
	QCPP_DONEG();
}
void ad_santa_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_die4 ();
	QCPP_DONEG();
}
void ad_santa_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_die5 ();
	QCPP_DONEG();
}
void ad_santa_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_die6 ();
	QCPP_DONEG();
}
void ad_santa_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_die7 ();
	QCPP_DONEG();
}
void ad_santa_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_die8 ();
	QCPP_DONEG();
}
void ad_santa_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_die9 ();
	QCPP_DONEG();
}
void ad_santa_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_die10 ();
	QCPP_DONEG();
}
void ad_santa_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_dieb1 ();
	QCPP_DONEG();
}
void ad_santa_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_dieb2 ();
	QCPP_DONEG();
}
void ad_santa_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_dieb3 ();
	QCPP_DONEG();
}
void ad_santa_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_dieb4 ();
	QCPP_DONEG();
}
void ad_santa_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_dieb5 ();
	QCPP_DONEG();
}
void ad_santa_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_dieb6 ();
	QCPP_DONEG();
}
void ad_santa_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_dieb7 ();
	QCPP_DONEG();
}
void ad_santa_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_dieb8 ();
	QCPP_DONEG();
}
void ad_santa_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_dieb9 ();
	QCPP_DONEG();
}
void ad_santa_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_santa_die ();
	QCPP_DONEG();
}
void ad_monster_xmas_santa ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_xmas_santa ();
	QCPP_DONEG();
}
} // namespace qct
