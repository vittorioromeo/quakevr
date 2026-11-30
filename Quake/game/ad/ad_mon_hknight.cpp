// ad_mon_hknight.cpp -- the game code of QuakeC's ad/ad_mon_hknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hknight.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_meleeattack = 3453;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int mdl = 496;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int t_width = 501;
constexpr int frame = 30;
constexpr int ideal_yaw = 85;
constexpr int angles = 19;
constexpr int alpha = 662;
constexpr int lip = 528;
constexpr int skin = 31;
constexpr int targetname = 91;
constexpr int ad_movetarget = 3064;
constexpr int ad_finaldest_x = 3068;
constexpr int ad_finaldest_y = 3069;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_ignore = 3494;
constexpr int ad_pain_finished = 3035;
constexpr int ad_noinfighting = 3530;
constexpr int ad_infightextra = 3529;
constexpr int flags = 76;
constexpr int enemy = 75;
constexpr int ad_axhitme = 3046;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_charge = 3387;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int use = 43;
constexpr int takedamage = 59;
constexpr int ad_spawnstatue = 3472;
constexpr int max_health = 79;
constexpr int health = 48;
constexpr int ad_target2 = 3220;
constexpr int ad_resist_nails = 3622;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib1sound = 3794;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_idle_soundcom = 3509;
constexpr int ad_sight_sound = 3512;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int ad_gib1skin = 3786;
constexpr int ad_gibtype = 3819;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_steptype = 3559;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_weaponglow = 3464;
constexpr int ad_classgroup = 3227;
constexpr int ad_exactskin = 3383;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_think1 = 3067;
constexpr int ad_reset_health = 3124;
constexpr int t_length = 500;
constexpr int dmg = 518;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int ad_pos3 = 3075;
constexpr int ad_poisonous = 3098;
constexpr int ad_reflectnails = 3409;
constexpr int spawnflags = 89;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int vectoyaw = 12;
constexpr int ChangeYaw = 43;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_hknight.qc:71
void ad_hknight_stand1 ()
{
	QCPP_ENTERF(11704, 2);
	// void() ad_hknight_stand1 =[ $stand1, ad_hknight_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_hknight_stand2);
	QCPP_CALL(539451, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(539452, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:72
void ad_hknight_stand2 ()
{
	QCPP_ENTERF(11705, 2);
	// void() ad_hknight_stand2 =[ $stand2, ad_hknight_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_hknight_stand3);
	QCPP_CALL(539455, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:73
void ad_hknight_stand3 ()
{
	QCPP_ENTERF(11706, 2);
	// void() ad_hknight_stand3 =[ $stand3, ad_hknight_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_hknight_stand4);
	QCPP_CALL(539458, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:74
void ad_hknight_stand4 ()
{
	QCPP_ENTERF(11707, 2);
	// void() ad_hknight_stand4 =[ $stand4, ad_hknight_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_hknight_stand5);
	QCPP_CALL(539461, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:75
void ad_hknight_stand5 ()
{
	QCPP_ENTERF(11708, 2);
	// void() ad_hknight_stand5 =[ $stand5, ad_hknight_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_hknight_stand6);
	QCPP_CALL(539464, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:76
void ad_hknight_stand6 ()
{
	QCPP_ENTERF(11709, 2);
	// void() ad_hknight_stand6 =[ $stand6, ad_hknight_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_hknight_stand7);
	QCPP_CALL(539467, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:77
void ad_hknight_stand7 ()
{
	QCPP_ENTERF(11710, 2);
	// void() ad_hknight_stand7 =[ $stand7, ad_hknight_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_hknight_stand8);
	QCPP_CALL(539470, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:78
void ad_hknight_stand8 ()
{
	QCPP_ENTERF(11711, 2);
	// void() ad_hknight_stand8 =[ $stand8, ad_hknight_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_hknight_stand9);
	QCPP_CALL(539473, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:79
void ad_hknight_stand9 ()
{
	QCPP_ENTERF(11712, 2);
	// void() ad_hknight_stand9 =[ $stand9, ad_hknight_stand1 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_hknight_stand1);
	QCPP_CALL(539476, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:82
void ad_hknight_walk1 ()
{
	QCPP_ENTERF(11713, 2);
	// void() ad_hknight_walk1 =[ $walk1,  ad_hknight_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(2);};
	QCPP_STATE(9.0f, G->ad_hknight_walk2);
	QCPP_CALL(539479, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539481, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:83
void ad_hknight_walk2 ()
{
	QCPP_ENTERF(11714, 3);
	// void() ad_hknight_walk2 =[ $walk2,  ad_hknight_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	QCPP_STATE(10.0f, G->ad_hknight_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539485, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(539487, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:84
void ad_hknight_walk3 ()
{
	QCPP_ENTERF(11715, 3);
	// void() ad_hknight_walk3 =[ $walk3,  ad_hknight_walk4 ] {ad_ai_walk(5);};
	QCPP_STATE(11.0f, G->ad_hknight_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(539491, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:85
void ad_hknight_walk4 ()
{
	QCPP_ENTERF(11716, 3);
	// void() ad_hknight_walk4 =[ $walk4,  ad_hknight_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(12.0f, G->ad_hknight_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539495, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:86
void ad_hknight_walk5 ()
{
	QCPP_ENTERF(11717, 3);
	// void() ad_hknight_walk5 =[ $walk5,  ad_hknight_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(13.0f, G->ad_hknight_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539499, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:87
void ad_hknight_walk6 ()
{
	QCPP_ENTERF(11718, 3);
	// void() ad_hknight_walk6 =[ $walk6,  ad_hknight_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(14.0f, G->ad_hknight_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539503, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:88
void ad_hknight_walk7 ()
{
	QCPP_ENTERF(11719, 3);
	// void() ad_hknight_walk7 =[ $walk7,  ad_hknight_walk8 ] {ad_ai_walk(2);};
	QCPP_STATE(15.0f, G->ad_hknight_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539507, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:89
void ad_hknight_walk8 ()
{
	QCPP_ENTERF(11720, 3);
	// void() ad_hknight_walk8 =[ $walk8,  ad_hknight_walk9 ] {ad_ai_walk(3);};
	QCPP_STATE(16.0f, G->ad_hknight_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539511, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:90
void ad_hknight_walk9 ()
{
	QCPP_ENTERF(11721, 3);
	// void() ad_hknight_walk9 =[ $walk9,  ad_hknight_walk10 ] {ad_ai_walk(3);};
	QCPP_STATE(17.0f, G->ad_hknight_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539515, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:91
void ad_hknight_walk10 ()
{
	QCPP_ENTERF(11722, 3);
	// void() ad_hknight_walk10 =[ $walk10, ad_hknight_walk11 ] {ad_ai_walk(4);};
	QCPP_STATE(18.0f, G->ad_hknight_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539519, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:92
void ad_hknight_walk11 ()
{
	QCPP_ENTERF(11723, 3);
	// void() ad_hknight_walk11 =[ $walk11, ad_hknight_walk12 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(19.0f, G->ad_hknight_walk12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539523, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539525, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:93
void ad_hknight_walk12 ()
{
	QCPP_ENTERF(11724, 3);
	// void() ad_hknight_walk12 =[ $walk12, ad_hknight_walk13 ] {ad_ai_walk(4);};
	QCPP_STATE(20.0f, G->ad_hknight_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539529, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:94
void ad_hknight_walk13 ()
{
	QCPP_ENTERF(11725, 3);
	// void() ad_hknight_walk13 =[ $walk13, ad_hknight_walk14 ] {ad_ai_walk(6);};
	QCPP_STATE(21.0f, G->ad_hknight_walk14);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(539533, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:95
void ad_hknight_walk14 ()
{
	QCPP_ENTERF(11726, 3);
	// void() ad_hknight_walk14 =[ $walk14, ad_hknight_walk15 ] {ad_ai_walk(2);};
	QCPP_STATE(22.0f, G->ad_hknight_walk15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539537, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:96
void ad_hknight_walk15 ()
{
	QCPP_ENTERF(11727, 3);
	// void() ad_hknight_walk15 =[ $walk15, ad_hknight_walk16 ] {ad_ai_walk(2);};
	QCPP_STATE(23.0f, G->ad_hknight_walk16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539541, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:97
void ad_hknight_walk16 ()
{
	QCPP_ENTERF(11728, 3);
	// void() ad_hknight_walk16 =[ $walk16, ad_hknight_walk17 ] {ad_ai_walk(4);};
	QCPP_STATE(24.0f, G->ad_hknight_walk17);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539545, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:98
void ad_hknight_walk17 ()
{
	QCPP_ENTERF(11729, 3);
	// void() ad_hknight_walk17 =[ $walk17, ad_hknight_walk18 ] {ad_ai_walk(3);};
	QCPP_STATE(25.0f, G->ad_hknight_walk18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539549, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:99
void ad_hknight_walk18 ()
{
	QCPP_ENTERF(11730, 3);
	// void() ad_hknight_walk18 =[ $walk18, ad_hknight_walk19 ] {ad_ai_walk(3);};
	QCPP_STATE(26.0f, G->ad_hknight_walk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539553, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:100
void ad_hknight_walk19 ()
{
	QCPP_ENTERF(11731, 3);
	// void() ad_hknight_walk19 =[ $walk19, ad_hknight_walk20 ] {ad_ai_walk(3);};
	QCPP_STATE(27.0f, G->ad_hknight_walk20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539557, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:101
void ad_hknight_walk20 ()
{
	QCPP_ENTERF(11732, 3);
	// void() ad_hknight_walk20 =[ $walk20, ad_hknight_walk1 ] {ad_ai_walk(2);};
	QCPP_STATE(28.0f, G->ad_hknight_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539561, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:105
void ad_CheckForCharge ()
{
	QCPP_ENTERF(11733, 2);
	float t0;
	// ad_enemy_vis = ad_visible(self.enemy);
	G->ad_enemy_vis = qc::ad_visible(QI(QF(E(G->self)->enemy)));
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) return;
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_tetherlock) return;
	if (E(G->self)->ad_tetherlock != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( fabs(self.origin_z - self.enemy.origin_z) > ad_MONAI_CHARGEZAXIS) return;
	if (qbi::fabs(E(G->self)->origin.z - E(E(G->self)->enemy)->origin.z) > G->VR_MELEE_JUMP_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) return;
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_SUB_AttackFinished (2);
	qc::ad_SUB_AttackFinished(2.0f);
	// if (self.ad_th_charge) self.ad_th_charge();
	if (E(G->self)->ad_th_charge)
	{
		QCALLD(E(G->self)->ad_th_charge);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_th_run();
	QCALLD(E(G->self)->ad_th_run);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:127
void ad_hknight_run1 ()
{
	QCPP_ENTERF(11734, 2);
	// void() ad_hknight_run1 =[ $run1,  ad_hknight_run2 ] {ad_monster_idle_sound();
	QCPP_STATE(29.0f, G->ad_hknight_run2);
	QCPP_CALL(539605, 0, qct::ad_monster_idle_sound);
	// ad_ai_run (20); ad_CheckForCharge(); };
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(539607, 1, qct::ad_ai_run);
	QCPP_CALL(539608, 0, qct::ad_CheckForCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:129
void ad_hknight_run2 ()
{
	QCPP_ENTERF(11735, 3);
	// void() ad_hknight_run2 =[ $run2,  ad_hknight_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	QCPP_STATE(30.0f, G->ad_hknight_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539612, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(539614, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:130
void ad_hknight_run3 ()
{
	QCPP_ENTERF(11736, 3);
	// void() ad_hknight_run3 =[ $run3,  ad_hknight_run4 ] {ad_ai_run(18);};
	QCPP_STATE(31.0f, G->ad_hknight_run4);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(539618, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:131
void ad_hknight_run4 ()
{
	QCPP_ENTERF(11737, 3);
	// void() ad_hknight_run4 =[ $run4,  ad_hknight_run5 ] {ad_ai_run(16);};
	QCPP_STATE(32.0f, G->ad_hknight_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(539622, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:132
void ad_hknight_run5 ()
{
	QCPP_ENTERF(11738, 3);
	// void() ad_hknight_run5 =[ $run5,  ad_hknight_run6 ] {ad_ai_run(14);};
	QCPP_STATE(33.0f, G->ad_hknight_run6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(539626, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:133
void ad_hknight_run6 ()
{
	QCPP_ENTERF(11739, 3);
	// void() ad_hknight_run6 =[ $run6,  ad_hknight_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	QCPP_STATE(34.0f, G->ad_hknight_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539630, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(539632, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:134
void ad_hknight_run7 ()
{
	QCPP_ENTERF(11740, 3);
	// void() ad_hknight_run7 =[ $run7,  ad_hknight_run8 ] {ad_ai_run(21);};
	QCPP_STATE(35.0f, G->ad_hknight_run8);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(539636, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:135
void ad_hknight_run8 ()
{
	QCPP_ENTERF(11741, 3);
	// void() ad_hknight_run8 =[ $run8,  ad_hknight_run1 ] {ad_ai_run(13);};
	QCPP_STATE(36.0f, G->ad_hknight_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(539640, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:138
void ad_hknight_char_a1 ()
{
	QCPP_ENTERF(11742, 3);
	// void() ad_hknight_char_a1 =[ $char_a1, ad_hknight_char_a2 ] {ad_ai_charge(20);};
	QCPP_STATE(63.0f, G->ad_hknight_char_a2);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(539644, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:139
void ad_hknight_char_a2 ()
{
	QCPP_ENTERF(11743, 3);
	// void() ad_hknight_char_a2 =[ $char_a2, ad_hknight_char_a3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(25);};
	QCPP_STATE(64.0f, G->ad_hknight_char_a3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539648, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(539650, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:140
void ad_hknight_char_a3 ()
{
	QCPP_ENTERF(11744, 3);
	// void() ad_hknight_char_a3 =[ $char_a3, ad_hknight_char_a4 ] {ad_ai_charge(18);};
	QCPP_STATE(65.0f, G->ad_hknight_char_a4);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(539654, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:141
void ad_hknight_char_a4 ()
{
	QCPP_ENTERF(11745, 3);
	// void() ad_hknight_char_a4 =[ $char_a4, ad_hknight_char_a5 ] {ad_ai_charge(16);ad_hknight_sword_sound();};
	QCPP_STATE(66.0f, G->ad_hknight_char_a5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(539658, 1, qct::ad_ai_charge);
	QCPP_CALL(539659, 0, qct::ad_hknight_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:142
void ad_hknight_char_a5 ()
{
	QCPP_ENTERF(11746, 3);
	// void() ad_hknight_char_a5 =[ $char_a5, ad_hknight_char_a6 ] {ad_ai_charge(14);};
	QCPP_STATE(67.0f, G->ad_hknight_char_a6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(539663, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:143
void ad_hknight_char_a6 ()
{
	QCPP_ENTERF(11747, 3);
	// void() ad_hknight_char_a6 =[ $char_a6, ad_hknight_char_a7 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	QCPP_STATE(68.0f, G->ad_hknight_char_a7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539667, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(539669, 1, qct::ad_ai_charge);
	QCPP_CALL(539670, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:144
void ad_hknight_char_a7 ()
{
	QCPP_ENTERF(11748, 3);
	// void() ad_hknight_char_a7 =[ $char_a7, ad_hknight_char_a8 ] {ad_ai_charge(21); ad_ai_melee();};
	QCPP_STATE(69.0f, G->ad_hknight_char_a8);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(539674, 1, qct::ad_ai_charge);
	QCPP_CALL(539675, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:145
void ad_hknight_char_a8 ()
{
	QCPP_ENTERF(11749, 3);
	// void() ad_hknight_char_a8 =[ $char_a8, ad_hknight_char_a9 ] {ad_ai_charge(13); ad_ai_melee();};
	QCPP_STATE(70.0f, G->ad_hknight_char_a9);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(539679, 1, qct::ad_ai_charge);
	QCPP_CALL(539680, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:146
void ad_hknight_char_a9 ()
{
	QCPP_ENTERF(11750, 3);
	// void() ad_hknight_char_a9 =[ $char_a9, ad_hknight_char_a10 ] {ad_ai_charge(20); ad_ai_melee();};
	QCPP_STATE(71.0f, G->ad_hknight_char_a10);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(539684, 1, qct::ad_ai_charge);
	QCPP_CALL(539685, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:147
void ad_hknight_char_a10 ()
{
	QCPP_ENTERF(11751, 3);
	// void() ad_hknight_char_a10=[ $char_a10, ad_hknight_char_a11 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	QCPP_STATE(72.0f, G->ad_hknight_char_a11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539689, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(539691, 1, qct::ad_ai_charge);
	QCPP_CALL(539692, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:148
void ad_hknight_char_a11 ()
{
	QCPP_ENTERF(11752, 3);
	// void() ad_hknight_char_a11=[ $char_a11, ad_hknight_char_a12 ] {ad_ai_charge(18); ad_ai_melee();};
	QCPP_STATE(73.0f, G->ad_hknight_char_a12);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(539696, 1, qct::ad_ai_charge);
	QCPP_CALL(539697, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:149
void ad_hknight_char_a12 ()
{
	QCPP_ENTERF(11753, 3);
	// void() ad_hknight_char_a12=[ $char_a12, ad_hknight_char_a13 ] {ad_ai_charge(16);};
	QCPP_STATE(74.0f, G->ad_hknight_char_a13);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(539701, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:150
void ad_hknight_char_a13 ()
{
	QCPP_ENTERF(11754, 3);
	// void() ad_hknight_char_a13=[ $char_a13, ad_hknight_char_a14 ] {ad_ai_charge(14);};
	QCPP_STATE(75.0f, G->ad_hknight_char_a14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(539705, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:151
void ad_hknight_char_a14 ()
{
	QCPP_ENTERF(11755, 3);
	// void() ad_hknight_char_a14=[ $char_a14, ad_hknight_char_a15 ] {ad_monster_footstep(ad_FALSE);ad_ai_charge(25);};
	QCPP_STATE(76.0f, G->ad_hknight_char_a15);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539709, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(539711, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:152
void ad_hknight_char_a15 ()
{
	QCPP_ENTERF(11756, 3);
	// void() ad_hknight_char_a15=[ $char_a15, ad_hknight_char_a16 ] {ad_ai_charge(21);};
	QCPP_STATE(77.0f, G->ad_hknight_char_a16);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(539715, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:153
void ad_hknight_char_a16 ()
{
	QCPP_ENTERF(11757, 3);
	// void() ad_hknight_char_a16=[ $char_a16, ad_hknight_run1 ] {ad_ai_charge(13);};
	QCPP_STATE(78.0f, G->ad_hknight_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(539719, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:159
void ad_CheckContinueCharge ()
{
	QCPP_ENTERF(11758, 3);
	// if (time > self.ad_attack_finished) {
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// ad_SUB_AttackFinished (3);
		qc::ad_SUB_AttackFinished(3.0f);
		// self.ad_th_run();
		QCALLD(E(G->self)->ad_th_run);
		// return;  // done charging
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:167
void ad_hknight_char_b1 ()
{
	QCPP_ENTERF(11759, 2);
	// void() ad_hknight_char_b1 =[ $char_b1, ad_hknight_char_b2 ]
	QCPP_STATE(106.0f, G->ad_hknight_char_b2);
	// {ad_CheckContinueCharge (); ad_ai_charge(23); ad_ai_melee();};
	QCPP_CALL(539731, 0, qct::ad_CheckContinueCharge);
	F(OFS_PARM0) = 23.0f;
	QCPP_CALL(539733, 1, qct::ad_ai_charge);
	QCPP_CALL(539734, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:169
void ad_hknight_char_b2 ()
{
	QCPP_ENTERF(11760, 2);
	// void() ad_hknight_char_b2 =[ $char_b2, ad_hknight_char_b3 ] {ad_hknight_sword_sound(); ad_ai_charge(17); ad_ai_melee();};
	QCPP_STATE(107.0f, G->ad_hknight_char_b3);
	QCPP_CALL(539737, 0, qct::ad_hknight_sword_sound);
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(539739, 1, qct::ad_ai_charge);
	QCPP_CALL(539740, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:170
void ad_hknight_char_b3 ()
{
	QCPP_ENTERF(11761, 3);
	// void() ad_hknight_char_b3 =[ $char_b3, ad_hknight_char_b4 ] {ad_ai_charge(12); ad_ai_melee();};
	QCPP_STATE(108.0f, G->ad_hknight_char_b4);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(539744, 1, qct::ad_ai_charge);
	QCPP_CALL(539745, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:171
void ad_hknight_char_b4 ()
{
	QCPP_ENTERF(11762, 3);
	// void() ad_hknight_char_b4 =[ $char_b4, ad_hknight_char_b5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(22); ad_ai_melee();};
	QCPP_STATE(109.0f, G->ad_hknight_char_b5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539749, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 22.0f;
	QCPP_CALL(539751, 1, qct::ad_ai_charge);
	QCPP_CALL(539752, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:172
void ad_hknight_char_b5 ()
{
	QCPP_ENTERF(11763, 3);
	// void() ad_hknight_char_b5 =[ $char_b5, ad_hknight_char_b6 ] {ad_ai_charge(18); ad_ai_melee();};
	QCPP_STATE(110.0f, G->ad_hknight_char_b6);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(539756, 1, qct::ad_ai_charge);
	QCPP_CALL(539757, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:173
void ad_hknight_char_b6 ()
{
	QCPP_ENTERF(11764, 3);
	// void() ad_hknight_char_b6 =[ $char_b6, ad_hknight_char_b1 ] {ad_ai_charge(8); ad_ai_melee();};
	QCPP_STATE(111.0f, G->ad_hknight_char_b1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(539761, 1, qct::ad_ai_charge);
	QCPP_CALL(539762, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:176
void ad_hknight_slice1 ()
{
	QCPP_ENTERF(11765, 3);
	// void() ad_hknight_slice1 =[ $slice1, ad_hknight_slice2 ] {ad_ai_charge(9);};
	QCPP_STATE(112.0f, G->ad_hknight_slice2);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(539766, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:177
void ad_hknight_slice2 ()
{
	QCPP_ENTERF(11766, 3);
	// void() ad_hknight_slice2 =[ $slice2, ad_hknight_slice3 ] {ad_ai_charge(6);};
	QCPP_STATE(113.0f, G->ad_hknight_slice3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(539770, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:178
void ad_hknight_slice3 ()
{
	QCPP_ENTERF(11767, 3);
	// void() ad_hknight_slice3 =[ $slice3, ad_hknight_slice4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(13);};
	QCPP_STATE(114.0f, G->ad_hknight_slice4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539774, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(539776, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:179
void ad_hknight_slice4 ()
{
	QCPP_ENTERF(11768, 2);
	// void() ad_hknight_slice4 =[ $slice4, ad_hknight_slice5 ] {ad_hknight_sword_sound(); ad_ai_charge(4);};
	QCPP_STATE(115.0f, G->ad_hknight_slice5);
	QCPP_CALL(539779, 0, qct::ad_hknight_sword_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539781, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:180
void ad_hknight_slice5 ()
{
	QCPP_ENTERF(11769, 3);
	// void() ad_hknight_slice5 =[ $slice5, ad_hknight_slice6 ] {ad_ai_charge(7); ad_ai_melee();};
	QCPP_STATE(116.0f, G->ad_hknight_slice6);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(539785, 1, qct::ad_ai_charge);
	QCPP_CALL(539786, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:181
void ad_hknight_slice6 ()
{
	QCPP_ENTERF(11770, 3);
	// void() ad_hknight_slice6 =[ $slice6, ad_hknight_slice7 ] {ad_ai_charge(15); ad_ai_melee();};
	QCPP_STATE(117.0f, G->ad_hknight_slice7);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(539790, 1, qct::ad_ai_charge);
	QCPP_CALL(539791, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:182
void ad_hknight_slice7 ()
{
	QCPP_ENTERF(11771, 3);
	// void() ad_hknight_slice7 =[ $slice7, ad_hknight_slice8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(8); ad_ai_melee();};
	QCPP_STATE(118.0f, G->ad_hknight_slice8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539795, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(539797, 1, qct::ad_ai_charge);
	QCPP_CALL(539798, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:183
void ad_hknight_slice8 ()
{
	QCPP_ENTERF(11772, 3);
	// void() ad_hknight_slice8 =[ $slice8, ad_hknight_slice9 ] {ad_ai_charge(2); ad_ai_melee();};
	QCPP_STATE(119.0f, G->ad_hknight_slice9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539802, 1, qct::ad_ai_charge);
	QCPP_CALL(539803, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:184
void ad_hknight_slice9 ()
{
	QCPP_ENTERF(11773, 2);
	// void() ad_hknight_slice9 =[ $slice9, ad_hknight_slice10 ] {ad_ai_melee();};
	QCPP_STATE(120.0f, G->ad_hknight_slice10);
	QCPP_CALL(539806, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:185
void ad_hknight_slice10 ()
{
	QCPP_ENTERF(11774, 3);
	// void() ad_hknight_slice10 =[ $slice10, ad_hknight_run1 ] {ad_ai_charge(3);};
	QCPP_STATE(121.0f, G->ad_hknight_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539810, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:188
void ad_hknight_smash1 ()
{
	QCPP_ENTERF(11775, 3);
	// void() ad_hknight_smash1 =[ $smash1, ad_hknight_smash2 ] {ad_ai_charge(1);};
	QCPP_STATE(122.0f, G->ad_hknight_smash2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(539814, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:189
void ad_hknight_smash2 ()
{
	QCPP_ENTERF(11776, 3);
	// void() ad_hknight_smash2 =[ $smash2, ad_hknight_smash3 ] {ad_ai_charge(13);};
	QCPP_STATE(123.0f, G->ad_hknight_smash3);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(539818, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:190
void ad_hknight_smash3 ()
{
	QCPP_ENTERF(11777, 2);
	// void() ad_hknight_smash3 =[ $smash3, ad_hknight_smash4 ] {ad_hknight_sword_sound(); ad_ai_charge(9);};
	QCPP_STATE(124.0f, G->ad_hknight_smash4);
	QCPP_CALL(539821, 0, qct::ad_hknight_sword_sound);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(539823, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:191
void ad_hknight_smash4 ()
{
	QCPP_ENTERF(11778, 3);
	// void() ad_hknight_smash4 =[ $smash4, ad_hknight_smash5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(11);};
	QCPP_STATE(125.0f, G->ad_hknight_smash5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539827, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(539829, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:192
void ad_hknight_smash5 ()
{
	QCPP_ENTERF(11779, 3);
	// void() ad_hknight_smash5 =[ $smash5, ad_hknight_smash6 ] {ad_ai_charge(10); ad_ai_melee();};
	QCPP_STATE(126.0f, G->ad_hknight_smash6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(539833, 1, qct::ad_ai_charge);
	QCPP_CALL(539834, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:193
void ad_hknight_smash6 ()
{
	QCPP_ENTERF(11780, 3);
	// void() ad_hknight_smash6 =[ $smash6, ad_hknight_smash7 ] {ad_ai_charge(7); ad_ai_melee();};
	QCPP_STATE(127.0f, G->ad_hknight_smash7);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(539838, 1, qct::ad_ai_charge);
	QCPP_CALL(539839, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:194
void ad_hknight_smash7 ()
{
	QCPP_ENTERF(11781, 3);
	// void() ad_hknight_smash7 =[ $smash7, ad_hknight_smash8 ] {ad_ai_charge(12); ad_ai_melee();};
	QCPP_STATE(128.0f, G->ad_hknight_smash8);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(539843, 1, qct::ad_ai_charge);
	QCPP_CALL(539844, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:195
void ad_hknight_smash8 ()
{
	QCPP_ENTERF(11782, 3);
	// void() ad_hknight_smash8 =[ $smash8, ad_hknight_smash9 ] {ad_ai_charge(2); ad_ai_melee();};
	QCPP_STATE(129.0f, G->ad_hknight_smash9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539848, 1, qct::ad_ai_charge);
	QCPP_CALL(539849, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:196
void ad_hknight_smash9 ()
{
	QCPP_ENTERF(11783, 3);
	// void() ad_hknight_smash9 =[ $smash9, ad_hknight_smash10 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(3); ad_ai_melee();};
	QCPP_STATE(130.0f, G->ad_hknight_smash10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539853, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539855, 1, qct::ad_ai_charge);
	QCPP_CALL(539856, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:197
void ad_hknight_smash10 ()
{
	QCPP_ENTERF(11784, 3);
	// void() ad_hknight_smash10 =[ $smash10, ad_hknight_smash11 ] {ad_ai_charge(0);};
	QCPP_STATE(131.0f, G->ad_hknight_smash11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539860, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:198
void ad_hknight_smash11 ()
{
	QCPP_ENTERF(11785, 3);
	// void() ad_hknight_smash11 =[ $smash11, ad_hknight_run1 ] {ad_ai_charge(0);};
	QCPP_STATE(132.0f, G->ad_hknight_run1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539864, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:201
void ad_hknight_watk1 ()
{
	QCPP_ENTERF(11786, 3);
	// void() ad_hknight_watk1 =[ $w_attack1, ad_hknight_watk2 ] {ad_ai_charge(2);};
	QCPP_STATE(133.0f, G->ad_hknight_watk2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539868, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:202
void ad_hknight_watk2 ()
{
	QCPP_ENTERF(11787, 3);
	// void() ad_hknight_watk2 =[ $w_attack2, ad_hknight_watk3 ] {ad_ai_charge(0);};
	QCPP_STATE(134.0f, G->ad_hknight_watk3);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539872, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:203
void ad_hknight_watk3 ()
{
	QCPP_ENTERF(11788, 3);
	// void() ad_hknight_watk3 =[ $w_attack3, ad_hknight_watk4 ] {ad_ai_charge(0);};
	QCPP_STATE(135.0f, G->ad_hknight_watk4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539876, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:204
void ad_hknight_watk4 ()
{
	QCPP_ENTERF(11789, 2);
	// void() ad_hknight_watk4 =[ $w_attack4, ad_hknight_watk5 ] {ad_hknight_sword_sound(); ad_ai_melee();};
	QCPP_STATE(136.0f, G->ad_hknight_watk5);
	QCPP_CALL(539879, 0, qct::ad_hknight_sword_sound);
	QCPP_CALL(539880, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:205
void ad_hknight_watk5 ()
{
	QCPP_ENTERF(11790, 2);
	// void() ad_hknight_watk5 =[ $w_attack5, ad_hknight_watk6 ] {ad_ai_melee();};
	QCPP_STATE(137.0f, G->ad_hknight_watk6);
	QCPP_CALL(539883, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:206
void ad_hknight_watk6 ()
{
	QCPP_ENTERF(11791, 2);
	// void() ad_hknight_watk6 =[ $w_attack6, ad_hknight_watk7 ] {ad_ai_melee();};
	QCPP_STATE(138.0f, G->ad_hknight_watk7);
	QCPP_CALL(539886, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:207
void ad_hknight_watk7 ()
{
	QCPP_ENTERF(11792, 3);
	// void() ad_hknight_watk7 =[ $w_attack7, ad_hknight_watk8 ] {ad_ai_charge(1);};
	QCPP_STATE(139.0f, G->ad_hknight_watk8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(539890, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:208
void ad_hknight_watk8 ()
{
	QCPP_ENTERF(11793, 3);
	// void() ad_hknight_watk8 =[ $w_attack8, ad_hknight_watk9 ] {ad_ai_charge(4);};
	QCPP_STATE(140.0f, G->ad_hknight_watk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539894, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:209
void ad_hknight_watk9 ()
{
	QCPP_ENTERF(11794, 3);
	// void() ad_hknight_watk9 =[ $w_attack9, ad_hknight_watk10 ] {ad_ai_charge(5);};
	QCPP_STATE(141.0f, G->ad_hknight_watk10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(539898, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:210
void ad_hknight_watk10 ()
{
	QCPP_ENTERF(11795, 3);
	// void() ad_hknight_watk10 =[ $w_attack10, ad_hknight_watk11 ] {ad_ai_charge(3); ad_ai_melee();};
	QCPP_STATE(142.0f, G->ad_hknight_watk11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539902, 1, qct::ad_ai_charge);
	QCPP_CALL(539903, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:211
void ad_hknight_watk11 ()
{
	QCPP_ENTERF(11796, 3);
	// void() ad_hknight_watk11 =[ $w_attack11, ad_hknight_watk12 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(2); ad_ai_melee();};
	QCPP_STATE(143.0f, G->ad_hknight_watk12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539907, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539909, 1, qct::ad_ai_charge);
	QCPP_CALL(539910, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:212
void ad_hknight_watk12 ()
{
	QCPP_ENTERF(11797, 3);
	// void() ad_hknight_watk12 =[ $w_attack12, ad_hknight_watk13 ] {ad_ai_charge(2); ad_ai_melee();};
	QCPP_STATE(144.0f, G->ad_hknight_watk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539914, 1, qct::ad_ai_charge);
	QCPP_CALL(539915, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:213
void ad_hknight_watk13 ()
{
	QCPP_ENTERF(11798, 3);
	// void() ad_hknight_watk13 =[ $w_attack13, ad_hknight_watk14 ] {ad_ai_charge(0);};
	QCPP_STATE(145.0f, G->ad_hknight_watk14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539919, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:214
void ad_hknight_watk14 ()
{
	QCPP_ENTERF(11799, 2);
	// void() ad_hknight_watk14 =[ $w_attack14, ad_hknight_watk15 ] {ad_hknight_sword_sound(); ad_ai_charge(0);};
	QCPP_STATE(146.0f, G->ad_hknight_watk15);
	QCPP_CALL(539922, 0, qct::ad_hknight_sword_sound);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539924, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:215
void ad_hknight_watk15 ()
{
	QCPP_ENTERF(11800, 3);
	// void() ad_hknight_watk15 =[ $w_attack15, ad_hknight_watk16 ] {ad_ai_charge(0);};
	QCPP_STATE(147.0f, G->ad_hknight_watk16);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539928, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:216
void ad_hknight_watk16 ()
{
	QCPP_ENTERF(11801, 3);
	// void() ad_hknight_watk16 =[ $w_attack16, ad_hknight_watk17 ] {ad_ai_charge(1);};
	QCPP_STATE(148.0f, G->ad_hknight_watk17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(539932, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:217
void ad_hknight_watk17 ()
{
	QCPP_ENTERF(11802, 3);
	// void() ad_hknight_watk17 =[ $w_attack17, ad_hknight_watk18 ] {ad_ai_charge(1); ad_ai_melee();};
	QCPP_STATE(149.0f, G->ad_hknight_watk18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(539936, 1, qct::ad_ai_charge);
	QCPP_CALL(539937, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:218
void ad_hknight_watk18 ()
{
	QCPP_ENTERF(11803, 3);
	// void() ad_hknight_watk18 =[ $w_attack18, ad_hknight_watk19 ] {ad_ai_charge(3); ad_ai_melee();};
	QCPP_STATE(150.0f, G->ad_hknight_watk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539941, 1, qct::ad_ai_charge);
	QCPP_CALL(539942, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:219
void ad_hknight_watk19 ()
{
	QCPP_ENTERF(11804, 3);
	// void() ad_hknight_watk19 =[ $w_attack19, ad_hknight_watk20 ] {ad_ai_charge(4); ad_ai_melee();};
	QCPP_STATE(151.0f, G->ad_hknight_watk20);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539946, 1, qct::ad_ai_charge);
	QCPP_CALL(539947, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:220
void ad_hknight_watk20 ()
{
	QCPP_ENTERF(11805, 3);
	// void() ad_hknight_watk20 =[ $w_attack20, ad_hknight_watk21 ] {ad_ai_charge(6);};
	QCPP_STATE(152.0f, G->ad_hknight_watk21);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(539951, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:221
void ad_hknight_watk21 ()
{
	QCPP_ENTERF(11806, 3);
	// void() ad_hknight_watk21 =[ $w_attack21, ad_hknight_watk22 ] {ad_ai_charge(7);};
	QCPP_STATE(153.0f, G->ad_hknight_watk22);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(539955, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:222
void ad_hknight_watk22 ()
{
	QCPP_ENTERF(11807, 3);
	// void() ad_hknight_watk22 =[ $w_attack22, ad_hknight_run1 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(3);};
	QCPP_STATE(154.0f, G->ad_hknight_run1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539959, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539961, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:232
void ad_hknight_melee ()
{
	QCPP_ENTERF(11808, 7);
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	QSETF(G->self, fld::ad_meleeattack, 539965, E(G->self)->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack == 1) ad_hknight_slice1 ();
	if (E(G->self)->ad_meleeattack == 1.0f)
	{
		qc::ad_hknight_slice1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_meleeattack == 2) ad_hknight_smash1 ();
	if (E(G->self)->ad_meleeattack == 2.0f)
	{
		qc::ad_hknight_smash1();
		// };
		QCPP_LEAVE(); return;
	}
	// ad_hknight_watk1 ();
	qc::ad_hknight_watk1();
	// self.ad_meleeattack = 0;
	QSETF(G->self, fld::ad_meleeattack, 539978, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:245
void ad_hknight_shot (float ad_offset)
{
	QCPP_ENTERF(11809, 2);
	int t2, t3;
	glm::vec3 ad_offang, ad_org, ad_dir, v0;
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
	// sound (self, ad_CHAN_WEAPON, "hknight/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55561, "hknight/attack1.wav"), 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_HKSPIKE + ( ad_skill * ad_SPEED_HKSKILL);
	QSETF(G->self, fld::ad_attack_speed, 539996, G->MAX_CHARMER_DISTANCE_ + (G->ad_skill * G->MG3_BASE_HEALTH_));
	// ad_offang = vectoangles (self.enemy.origin - self.origin);
	ad_offang = QBUILTINV(qb::vectoangles, E(E(G->self)->enemy)->origin - E(G->self)->origin);
	// ad_offang_y = ad_offang_y + ad_offset * 6;
	ad_offang.y = ad_offang.y + (ad_offset * 6.0f);
	// makevectors (ad_offang);
	QBUILTIN(qb::makevectors, ad_offang);
	// ad_org = self.origin + self.mins + self.size*0.5 + v_forward * 20;
	v0 = E(G->self)->origin + E(G->self)->mins;
	v0 = v0 + (E(G->self)->size * 0.5f);
	ad_org = v0 + (G->v_forward * 20.0f);
	// ad_dir = normalize (v_forward);
	ad_dir = qbi::normalize(G->v_forward);
	// ad_dir_z = 0 - ad_dir_z + (random() - 0.5)*0.1;
	t2 = QI(0.0f - ad_dir.z);
	t3 = QI(qbi::random() - 0.5f);
	ad_dir.z = QF(t2) + (QF(t3) * 0.100000001f);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_HKN, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_HKN, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:267
void ad_hknight_magica1 ()
{
	QCPP_ENTERF(11810, 2);
	// void() ad_hknight_magica1 =[ $magica1, ad_hknight_magica2 ] {ad_ai_face();};
	QCPP_STATE(79.0f, G->ad_hknight_magica2);
	QCPP_CALL(540031, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:268
void ad_hknight_magica2 ()
{
	QCPP_ENTERF(11811, 2);
	// void() ad_hknight_magica2 =[ $magica2, ad_hknight_magica3 ] {ad_ai_face();};
	QCPP_STATE(80.0f, G->ad_hknight_magica3);
	QCPP_CALL(540034, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:269
void ad_hknight_magica3 ()
{
	QCPP_ENTERF(11812, 2);
	// void() ad_hknight_magica3 =[ $magica3, ad_hknight_magica4 ] {ad_ai_face();};
	QCPP_STATE(81.0f, G->ad_hknight_magica4);
	QCPP_CALL(540037, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:270
void ad_hknight_magica4 ()
{
	QCPP_ENTERF(11813, 2);
	// void() ad_hknight_magica4 =[ $magica4, ad_hknight_magica5 ] {ad_ai_face();};
	QCPP_STATE(82.0f, G->ad_hknight_magica5);
	QCPP_CALL(540040, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:271
void ad_hknight_magica5 ()
{
	QCPP_ENTERF(11814, 2);
	// void() ad_hknight_magica5 =[ $magica5, ad_hknight_magica6 ] {ad_ai_face();};
	QCPP_STATE(83.0f, G->ad_hknight_magica6);
	QCPP_CALL(540043, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:272
void ad_hknight_magica6 ()
{
	QCPP_ENTERF(11815, 2);
	// void() ad_hknight_magica6 =[ $magica6, ad_hknight_magica7 ] {ad_ai_face();};
	QCPP_STATE(84.0f, G->ad_hknight_magica7);
	QCPP_CALL(540046, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:273
void ad_hknight_magica7 ()
{
	QCPP_ENTERF(11816, 4);
	bool t0;
	// void() ad_hknight_magica7 =[ $magica7, ad_hknight_magica8 ] {
	QCPP_STATE(85.0f, G->ad_hknight_magica8);
	// if (VR_AimCone_Wait(ad_hknight_magica7, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_hknight_magica7, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot(-2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:276
void ad_hknight_magica8 ()
{
	QCPP_ENTERF(11817, 3);
	// void() ad_hknight_magica8 =[ $magica8, ad_hknight_magica9 ] {ad_hknight_shot(-1);};
	QCPP_STATE(86.0f, G->ad_hknight_magica9);
	F(OFS_PARM0) = -1.0f;
	QCPP_CALL(540060, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:277
void ad_hknight_magica9 ()
{
	QCPP_ENTERF(11818, 3);
	// void() ad_hknight_magica9 =[ $magica9, ad_hknight_magica10] {ad_hknight_shot(0);};
	QCPP_STATE(87.0f, G->ad_hknight_magica10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(540064, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:278
void ad_hknight_magica10 ()
{
	QCPP_ENTERF(11819, 3);
	// void() ad_hknight_magica10 =[ $magica10, ad_hknight_magica11] {ad_hknight_shot(1);};
	QCPP_STATE(88.0f, G->ad_hknight_magica11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(540068, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:279
void ad_hknight_magica11 ()
{
	QCPP_ENTERF(11820, 3);
	// void() ad_hknight_magica11 =[ $magica11, ad_hknight_magica12] {ad_hknight_shot(2);};
	QCPP_STATE(89.0f, G->ad_hknight_magica12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(540072, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:280
void ad_hknight_magica12 ()
{
	QCPP_ENTERF(11821, 3);
	// void() ad_hknight_magica12 =[ $magica12, ad_hknight_magica13] {ad_hknight_shot(3);};
	QCPP_STATE(90.0f, G->ad_hknight_magica13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(540076, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:281
void ad_hknight_magica13 ()
{
	QCPP_ENTERF(11822, 2);
	// void() ad_hknight_magica13 =[ $magica13, ad_hknight_magica14] {ad_ai_face();};
	QCPP_STATE(91.0f, G->ad_hknight_magica14);
	QCPP_CALL(540079, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:282
void ad_hknight_magica14 ()
{
	QCPP_ENTERF(11823, 2);
	// void() ad_hknight_magica14 =[ $magica14, ad_hknight_run1 ] {ad_ai_face();};
	QCPP_STATE(92.0f, G->ad_hknight_run1);
	QCPP_CALL(540082, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:286
void ad_hknight_magicb1 ()
{
	QCPP_ENTERF(11824, 2);
	// void() ad_hknight_magicb1 =[ $magicb1, ad_hknight_magicb2 ] {ad_ai_face();};
	QCPP_STATE(93.0f, G->ad_hknight_magicb2);
	QCPP_CALL(540085, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:287
void ad_hknight_magicb2 ()
{
	QCPP_ENTERF(11825, 2);
	// void() ad_hknight_magicb2 =[ $magicb2, ad_hknight_magicb3 ] {ad_ai_face();};
	QCPP_STATE(94.0f, G->ad_hknight_magicb3);
	QCPP_CALL(540088, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:288
void ad_hknight_magicb3 ()
{
	QCPP_ENTERF(11826, 2);
	// void() ad_hknight_magicb3 =[ $magicb3, ad_hknight_magicb4 ] {ad_ai_face();};
	QCPP_STATE(95.0f, G->ad_hknight_magicb4);
	QCPP_CALL(540091, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:289
void ad_hknight_magicb4 ()
{
	QCPP_ENTERF(11827, 2);
	// void() ad_hknight_magicb4 =[ $magicb4, ad_hknight_magicb5 ] {ad_ai_face();};
	QCPP_STATE(96.0f, G->ad_hknight_magicb5);
	QCPP_CALL(540094, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:290
void ad_hknight_magicb5 ()
{
	QCPP_ENTERF(11828, 2);
	// void() ad_hknight_magicb5 =[ $magicb5, ad_hknight_magicb6 ] {ad_ai_face();};
	QCPP_STATE(97.0f, G->ad_hknight_magicb6);
	QCPP_CALL(540097, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:291
void ad_hknight_magicb6 ()
{
	QCPP_ENTERF(11829, 2);
	// void() ad_hknight_magicb6 =[ $magicb6, ad_hknight_magicb7 ] {ad_ai_face();};
	QCPP_STATE(98.0f, G->ad_hknight_magicb7);
	QCPP_CALL(540100, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:292
void ad_hknight_magicb7 ()
{
	QCPP_ENTERF(11830, 4);
	bool t0;
	// void() ad_hknight_magicb7 =[ $magicb7, ad_hknight_magicb8 ] {
	QCPP_STATE(99.0f, G->ad_hknight_magicb8);
	// if (VR_AimCone_Wait(ad_hknight_magicb7, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_hknight_magicb7, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot(-2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:295
void ad_hknight_magicb8 ()
{
	QCPP_ENTERF(11831, 3);
	// void() ad_hknight_magicb8 =[ $magicb8, ad_hknight_magicb9 ] {ad_hknight_shot(-1);};
	QCPP_STATE(100.0f, G->ad_hknight_magicb9);
	F(OFS_PARM0) = -1.0f;
	QCPP_CALL(540114, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:296
void ad_hknight_magicb9 ()
{
	QCPP_ENTERF(11832, 3);
	// void() ad_hknight_magicb9 =[ $magicb9, ad_hknight_magicb10] {ad_hknight_shot(0);};
	QCPP_STATE(101.0f, G->ad_hknight_magicb10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(540118, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:297
void ad_hknight_magicb10 ()
{
	QCPP_ENTERF(11833, 3);
	// void() ad_hknight_magicb10 =[ $magicb10, ad_hknight_magicb11] {ad_hknight_shot(1);};
	QCPP_STATE(102.0f, G->ad_hknight_magicb11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(540122, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:298
void ad_hknight_magicb11 ()
{
	QCPP_ENTERF(11834, 3);
	// void() ad_hknight_magicb11 =[ $magicb11, ad_hknight_magicb12] {ad_hknight_shot(2);};
	QCPP_STATE(103.0f, G->ad_hknight_magicb12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(540126, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:299
void ad_hknight_magicb12 ()
{
	QCPP_ENTERF(11835, 3);
	// void() ad_hknight_magicb12 =[ $magicb12, ad_hknight_magicb13] {ad_hknight_shot(3);};
	QCPP_STATE(104.0f, G->ad_hknight_magicb13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(540130, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:300
void ad_hknight_magicb13 ()
{
	QCPP_ENTERF(11836, 2);
	// void() ad_hknight_magicb13 =[ $magicb13, ad_hknight_run1] {ad_ai_face();};
	QCPP_STATE(105.0f, G->ad_hknight_run1);
	QCPP_CALL(540133, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:304
void ad_hknight_magicc1 ()
{
	QCPP_ENTERF(11837, 2);
	// void() ad_hknight_magicc1 =[ $magicc1, ad_hknight_magicc2 ] {ad_ai_face();};
	QCPP_STATE(155.0f, G->ad_hknight_magicc2);
	QCPP_CALL(540136, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:305
void ad_hknight_magicc2 ()
{
	QCPP_ENTERF(11838, 2);
	// void() ad_hknight_magicc2 =[ $magicc2, ad_hknight_magicc3 ] {ad_ai_face();};
	QCPP_STATE(156.0f, G->ad_hknight_magicc3);
	QCPP_CALL(540139, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:306
void ad_hknight_magicc3 ()
{
	QCPP_ENTERF(11839, 2);
	// void() ad_hknight_magicc3 =[ $magicc3, ad_hknight_magicc4 ] {ad_ai_face();};
	QCPP_STATE(157.0f, G->ad_hknight_magicc4);
	QCPP_CALL(540142, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:307
void ad_hknight_magicc4 ()
{
	QCPP_ENTERF(11840, 2);
	// void() ad_hknight_magicc4 =[ $magicc4, ad_hknight_magicc5 ] {ad_ai_face();};
	QCPP_STATE(158.0f, G->ad_hknight_magicc5);
	QCPP_CALL(540145, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:308
void ad_hknight_magicc5 ()
{
	QCPP_ENTERF(11841, 2);
	// void() ad_hknight_magicc5 =[ $magicc5, ad_hknight_magicc6 ] {ad_ai_face();};
	QCPP_STATE(159.0f, G->ad_hknight_magicc6);
	QCPP_CALL(540148, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:309
void ad_hknight_magicc6 ()
{
	QCPP_ENTERF(11842, 4);
	bool t0;
	// void() ad_hknight_magicc6 =[ $magicc6, ad_hknight_magicc7 ] {
	QCPP_STATE(160.0f, G->ad_hknight_magicc7);
	// if (VR_AimCone_Wait(ad_hknight_magicc6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_hknight_magicc6, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot(-2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:312
void ad_hknight_magicc7 ()
{
	QCPP_ENTERF(11843, 3);
	// void() ad_hknight_magicc7 =[ $magicc7, ad_hknight_magicc8 ] {ad_hknight_shot(-1);};
	QCPP_STATE(161.0f, G->ad_hknight_magicc8);
	F(OFS_PARM0) = -1.0f;
	QCPP_CALL(540162, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:313
void ad_hknight_magicc8 ()
{
	QCPP_ENTERF(11844, 3);
	// void() ad_hknight_magicc8 =[ $magicc8, ad_hknight_magicc9 ] {ad_hknight_shot(0);};
	QCPP_STATE(162.0f, G->ad_hknight_magicc9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(540166, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:314
void ad_hknight_magicc9 ()
{
	QCPP_ENTERF(11845, 3);
	// void() ad_hknight_magicc9 =[ $magicc9, ad_hknight_magicc10] {ad_hknight_shot(1);};
	QCPP_STATE(163.0f, G->ad_hknight_magicc10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(540170, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:315
void ad_hknight_magicc10 ()
{
	QCPP_ENTERF(11846, 3);
	// void() ad_hknight_magicc10 =[ $magicc10, ad_hknight_magicc11] {ad_hknight_shot(2);};
	QCPP_STATE(164.0f, G->ad_hknight_magicc11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(540174, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:316
void ad_hknight_magicc11 ()
{
	QCPP_ENTERF(11847, 3);
	// void() ad_hknight_magicc11 =[ $magicc11, ad_hknight_run1] {ad_hknight_shot(3);};
	QCPP_STATE(165.0f, G->ad_hknight_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(540178, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:322
void ad_hknight_create_attachment ()
{
	QCPP_ENTERF(11848, 2);
	// if (!self.ad_attachment) {
	if (!E(G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 540183, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 540186, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 540189, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = self.ad_weaponglow;
		QSETI(E(G->self)->ad_attachment, fld::mdl, 540193, E(G->self)->ad_weaponglow);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(E(G->self)->ad_attachment)->mdl));
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 540204, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 540207, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:338
void ad_hknight_remove_attachment ()
{
	QCPP_ENTERF(11849, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment, fld::think, 540213, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 540217, G->time + 0.100000001f);
	}
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:347
void ad_hknight_pointfire ()
{
	QCPP_ENTERF(11850, 3);
	float t6;
	int t7;
	glm::vec3 ad_hkp_start, ad_hkp_rand, ad_hkp_end, v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.t_width < time) {
	if (E(G->self)->t_width < G->time)
	{
		// sound (self, ad_CHAN_WEAPON, "weapons/lhit.wav", 0.75, ad_ATTN_IDLE);
		qc::sound(G->self, G->TRUE_, QSTR(57012, "weapons/lhit.wav"), 0.75f, G->VR_ATT_DAGGER_);
		// self.t_width = time + 0.6;
		QSETF(G->self, fld::t_width, 540234, G->time + 0.600000024f);
	}
	// self.frame = self.frame + self.ad_pos3_z;
	t6 = E(G->self)->frame + E(G->self)->ad_pos3.z;
	QSETF(G->self, fld::frame, 540239, t6);
	// if (self.frame < self.ad_pos3_x) self.frame = self.ad_pos3_y;
	if (E(G->self)->frame < E(G->self)->ad_pos3.x)
	{
		QSETF(G->self, fld::frame, 540246, E(G->self)->ad_pos3.y);
	}
	// if (self.frame > self.ad_pos3_y) self.frame = self.ad_pos3_x;
	if (E(G->self)->frame > E(G->self)->ad_pos3.y)
	{
		QSETF(G->self, fld::frame, 540253, E(G->self)->ad_pos3.x);
	}
	// self.ideal_yaw = vectoyaw(self.ad_movetarget.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(E(G->self)->ad_movetarget)->origin - E(G->self)->origin);
	QSETF(G->self, fld::ideal_yaw, 540260, F(OFS_RETURN));
	// ChangeYaw ();
	QBUILTIN(qb::ChangeYaw);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_hkp_start = v_forward*self.pos1_x + v_right*self.pos1_y + v_up*self.pos1_z;
	v0 = G->v_forward * E(G->self)->pos1.x;
	v0 = v0 + (G->v_right * E(G->self)->pos1.y);
	ad_hkp_start = v0 + (G->v_up * E(G->self)->pos1.z);
	// ad_hkp_rand = v_forward * (self.pos2_x * random());
	t6 = E(G->self)->pos2.x;
	t6 = t6 * qbi::random();
	ad_hkp_rand = G->v_forward * t6;
	// ad_hkp_rand = ad_hkp_rand + v_right * (self.pos2_y * random());
	t6 = E(G->self)->pos2.y;
	t6 = t6 * qbi::random();
	ad_hkp_rand = ad_hkp_rand + (G->v_right * t6);
	// ad_hkp_rand = ad_hkp_rand + v_up * (self.pos2_z * random());
	t6 = E(G->self)->pos2.z;
	t6 = t6 * qbi::random();
	ad_hkp_rand = ad_hkp_rand + (G->v_up * t6);
	// ad_hkp_start = ad_hkp_start + self.origin + ad_hkp_rand;
	ad_hkp_start = (ad_hkp_start + E(G->self)->origin) + ad_hkp_rand;
	// if (self.t_length > 0) {
	if (E(G->self)->t_length > 0.0f)
	{
		// ad_hkp_end = ad_vecrand(0,self.t_length,1);
		ad_hkp_end = qc::ad_vecrand(0.0f, E(G->self)->t_length, 1.0f);
		// ad_hkp_end = ad_hkp_end + self.ad_movetarget.origin;
		ad_hkp_end = ad_hkp_end + E(E(G->self)->ad_movetarget)->origin;
		// else ad_hkp_end = self.ad_movetarget.origin;
	}
	else
	{
		ad_hkp_end = E(E(G->self)->ad_movetarget)->origin;
		// if (self.ad_attachment) {
	}
	if (E(G->self)->ad_attachment)
	{
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
		// self.ad_attachment.frame = self.frame;
		QSETF(E(G->self)->ad_attachment, fld::frame, 540311, E(G->self)->frame);
		// self.ad_attachment.angles = self.angles;
		QSETV3(E(G->self)->ad_attachment, fld::angles, 540315, E(G->self)->angles);
		// self.ad_attachment.alpha = self.ad_attachment.alpha + random();
		t6 = QF(E(G->self)->ad_attachment);
		t7 = QI(E(E(G->self)->ad_attachment)->alpha);
		t7 = QI(QF(t7) + qbi::random());
		QSETF(QI(t6), fld::alpha, 540322, QF(t7));
		// if (self.ad_attachment.alpha > 1) self.ad_attachment.alpha = 0.01;
		if (E(E(G->self)->ad_attachment)->alpha > 1.0f)
		{
			QSETF(E(G->self)->ad_attachment, fld::alpha, 540329, 0.00999999978f);
		}
		// self.lip = self.ad_attachment.skin + 1;
		QSETF(G->self, fld::lip, 540334, E(E(G->self)->ad_attachment)->skin + 1.0f);
		// if (self.lip > 3) self.lip = 0;
		if (E(G->self)->lip > 3.0f)
		{
			QSETF(G->self, fld::lip, 540339, 0.0f);
		}
		// self.ad_attachment.skin = self.lip;
		QSETF(E(G->self)->ad_attachment, fld::skin, 540343, E(G->self)->lip);
		// ad_particle_explode(ad_hkp_start, 2, 1, ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_LOSTUP);
		qc::ad_particle_explode(ad_hkp_start, 2.0f, 1.0f, G->FL_CLIENT_, G->QVR_VRBITS0_HANDSTRACKED_);
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity(G->cVR_OffHand, G->self);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_start_x);
	qc::WriteCoord(G->cVR_OffHand, ad_hkp_start.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_start_y);
	qc::WriteCoord(G->cVR_OffHand, ad_hkp_start.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_start_z);
	qc::WriteCoord(G->cVR_OffHand, ad_hkp_start.z);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_end_x);
	qc::WriteCoord(G->cVR_OffHand, ad_hkp_end.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_end_y);
	qc::WriteCoord(G->cVR_OffHand, ad_hkp_end.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_end_z);
	qc::WriteCoord(G->cVR_OffHand, ad_hkp_end.z);
	// if (self.dmg > 0)
	if (E(G->self)->dmg > 0.0f)
	{
		// ad_LightningDamage (ad_hkp_start, ad_hkp_end, self, self.dmg);
		qc::ad_LightningDamage(ad_hkp_start, ad_hkp_end, G->self, E(G->self)->dmg);
	}
	// self.think = self.ad_th_run;
	QSETI(G->self, fld::think, 540390, E(G->self)->ad_th_run);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 540393, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:425
void ad_hknight_pointsetup ()
{
	QCPP_ENTERF(11851, 4);
	int t0;
	// self.ad_movetarget = find(world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::ad_movetarget, 540400, I(OFS_RETURN));
	// if (!self.ad_movetarget) {
	if (!E(G->self)->ad_movetarget)
	{
		// dprint("\b[HKNIGHT]\b Pointing knight invalid target!\n");
		QBUILTIN(qb::dprint, QSTR(68715, "......... Pointing knight invalid target!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ad_finaldest_x = self.ad_pain_flinch;
	QSETF(G->self, fld::ad_finaldest_x, 540413, E(G->self)->ad_pain_flinch);
	// self.ad_finaldest_y = self.ad_pain_timeout;
	QSETF(G->self, fld::ad_finaldest_y, 540416, E(G->self)->ad_pain_timeout);
	// self.ad_pain_flinch = self.ad_pain_timeout = 0;
	QSETF(G->self, fld::ad_pain_timeout, 540418, 0.0f);
	QSETF(G->self, fld::ad_pain_flinch, 540420, 0.0f);
	// self.ad_pain_finished = self.ad_pain_ignore = 0;
	QSETF(G->self, fld::ad_pain_ignore, 540422, 0.0f);
	QSETF(G->self, fld::ad_pain_finished, 540424, 0.0f);
	// self.ad_infightextra = self.ad_noinfighting = 0;
	QSETF(G->self, fld::ad_noinfighting, 540426, 0.0f);
	QSETF(G->self, fld::ad_infightextra, 540428, 0.0f);
	// self.flags = self.flags - (self.flags & ad_FL_MONSTER);
	t0 = QI(E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_));
	QSETF(G->self, fld::flags, 540434, QF(t0));
	// self.enemy = world;
	QSETI(G->self, fld::enemy, 540436, G->world);
	// ad_hknight_create_attachment();
	qc::ad_hknight_create_attachment();
	// self.ad_th_run();
	QCALLD(E(G->self)->ad_th_run);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:453
void ad_hknight_pain1 ()
{
	QCPP_ENTERF(11852, 2);
	// void() ad_hknight_pain1 =[ $pain1,  ad_hknight_pain2 ] {};
	QCPP_STATE(37.0f, G->ad_hknight_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:454
void ad_hknight_pain2 ()
{
	QCPP_ENTERF(11853, 2);
	// void() ad_hknight_pain2 =[ $pain2,  ad_hknight_pain3 ] {};
	QCPP_STATE(38.0f, G->ad_hknight_pain3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:455
void ad_hknight_pain3 ()
{
	QCPP_ENTERF(11854, 2);
	// void() ad_hknight_pain3 =[ $pain3,  ad_hknight_pain4 ] {};
	QCPP_STATE(39.0f, G->ad_hknight_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:456
void ad_hknight_pain4 ()
{
	QCPP_ENTERF(11855, 2);
	// void() ad_hknight_pain4 =[ $pain4,  ad_hknight_pain5 ] {};
	QCPP_STATE(40.0f, G->ad_hknight_pain5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:457
void ad_hknight_pain5 ()
{
	QCPP_ENTERF(11856, 2);
	// void() ad_hknight_pain5 =[ $pain5,  ad_hknight_run1 ] {};
	QCPP_STATE(41.0f, G->ad_hknight_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:461
void ad_hknight_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(11857, 3);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_hknight_pain1 ();
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			qc::ad_hknight_pain1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.5;
			QSETF(G->self, fld::ad_pain_finished, 540473, G->time + 0.5f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 540475, 0.0f);
			// ad_hknight_pain1 ();
			qc::ad_hknight_pain1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:479
void ad_hknight_die1 ()
{
	QCPP_ENTERF(11858, 3);
	// void() ad_hknight_die1 =[ $death1, ad_hknight_die2 ] {ad_ai_forward(10);};
	QCPP_STATE(42.0f, G->ad_hknight_die2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(540481, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:480
void ad_hknight_die2 ()
{
	QCPP_ENTERF(11859, 2);
	// void() ad_hknight_die2 =[ $death2, ad_hknight_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	QCPP_STATE(43.0f, G->ad_hknight_die3);
	QCPP_CALL(540484, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(540486, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:481
void ad_hknight_die3 ()
{
	QCPP_ENTERF(11860, 2);
	// void() ad_hknight_die3 =[ $death3, ad_hknight_die4 ] {ad_monster_check_gib();
	QCPP_STATE(44.0f, G->ad_hknight_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	QSETF(G->self, fld::solid, 540490, 0.0f);
	qc::ad_ai_forward(7.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:483
void ad_hknight_die4 ()
{
	QCPP_ENTERF(11861, 2);
	// void() ad_hknight_die4 =[ $death4, ad_hknight_die5 ] {};
	QCPP_STATE(45.0f, G->ad_hknight_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:484
void ad_hknight_die5 ()
{
	QCPP_ENTERF(11862, 2);
	// void() ad_hknight_die5 =[ $death5, ad_hknight_die6 ] {};
	QCPP_STATE(46.0f, G->ad_hknight_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:485
void ad_hknight_die6 ()
{
	QCPP_ENTERF(11863, 2);
	// void() ad_hknight_die6 =[ $death6, ad_hknight_die7 ] {};
	QCPP_STATE(47.0f, G->ad_hknight_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:486
void ad_hknight_die7 ()
{
	QCPP_ENTERF(11864, 2);
	// void() ad_hknight_die7 =[ $death7, ad_hknight_die8 ] {};
	QCPP_STATE(48.0f, G->ad_hknight_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:487
void ad_hknight_die8 ()
{
	QCPP_ENTERF(11865, 3);
	// void() ad_hknight_die8 =[ $death8, ad_hknight_die9 ] {ad_ai_forward(10);};
	QCPP_STATE(49.0f, G->ad_hknight_die9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(540505, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:488
void ad_hknight_die9 ()
{
	QCPP_ENTERF(11866, 3);
	// void() ad_hknight_die9 =[ $death9, ad_hknight_die10 ] {ad_ai_forward(11);};
	QCPP_STATE(50.0f, G->ad_hknight_die10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(540509, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:489
void ad_hknight_die10 ()
{
	QCPP_ENTERF(11867, 2);
	// void() ad_hknight_die10 =[ $death10, ad_hknight_die11 ] {};
	QCPP_STATE(51.0f, G->ad_hknight_die11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:490
void ad_hknight_die11 ()
{
	QCPP_ENTERF(11868, 2);
	// void() ad_hknight_die11 =[ $death11, ad_hknight_die12 ] {ad_monster_death_postcheck();};
	QCPP_STATE(52.0f, G->ad_hknight_die12);
	QCPP_CALL(540514, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:491
void ad_hknight_die12 ()
{
	QCPP_ENTERF(11869, 2);
	// void() ad_hknight_die12 =[ $death12, ad_hknight_die12 ] {ad_monster_deadbody_check();};
	QCPP_STATE(53.0f, G->ad_hknight_die12);
	QCPP_CALL(540517, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:494
void ad_hknight_dieb1 ()
{
	QCPP_ENTERF(11870, 2);
	// void() ad_hknight_dieb1 =[ $deathb1, ad_hknight_dieb2 ] {};
	QCPP_STATE(54.0f, G->ad_hknight_dieb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:495
void ad_hknight_dieb2 ()
{
	QCPP_ENTERF(11871, 2);
	// void() ad_hknight_dieb2 =[ $deathb2, ad_hknight_dieb3 ] {ad_monster_check_gib();};
	QCPP_STATE(55.0f, G->ad_hknight_dieb3);
	QCPP_CALL(540522, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:496
void ad_hknight_dieb3 ()
{
	QCPP_ENTERF(11872, 2);
	// void() ad_hknight_dieb3 =[ $deathb3, ad_hknight_dieb4 ] {ad_monster_check_gib();
	QCPP_STATE(56.0f, G->ad_hknight_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 540526, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:498
void ad_hknight_dieb4 ()
{
	QCPP_ENTERF(11873, 2);
	// void() ad_hknight_dieb4 =[ $deathb4, ad_hknight_dieb5 ] {};
	QCPP_STATE(57.0f, G->ad_hknight_dieb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:499
void ad_hknight_dieb5 ()
{
	QCPP_ENTERF(11874, 2);
	// void() ad_hknight_dieb5 =[ $deathb5, ad_hknight_dieb6 ] {};
	QCPP_STATE(58.0f, G->ad_hknight_dieb6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:500
void ad_hknight_dieb6 ()
{
	QCPP_ENTERF(11875, 2);
	// void() ad_hknight_dieb6 =[ $deathb6, ad_hknight_dieb7 ] {};
	QCPP_STATE(59.0f, G->ad_hknight_dieb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:501
void ad_hknight_dieb7 ()
{
	QCPP_ENTERF(11876, 2);
	// void() ad_hknight_dieb7 =[ $deathb7, ad_hknight_dieb8 ] {};
	QCPP_STATE(60.0f, G->ad_hknight_dieb8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:502
void ad_hknight_dieb8 ()
{
	QCPP_ENTERF(11877, 2);
	// void() ad_hknight_dieb8 =[ $deathb8, ad_hknight_dieb9 ] {ad_monster_death_postcheck();};
	QCPP_STATE(61.0f, G->ad_hknight_dieb9);
	QCPP_CALL(540538, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:503
void ad_hknight_dieb9 ()
{
	QCPP_ENTERF(11878, 2);
	// void() ad_hknight_dieb9 =[ $deathb9, ad_hknight_dieb9 ] {ad_monster_deadbody_check();};
	QCPP_STATE(62.0f, G->ad_hknight_dieb9);
	QCPP_CALL(540541, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:507
void ad_hknight_die ()
{
	QCPP_ENTERF(11879, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// ad_hknight_remove_attachment();
	qc::ad_hknight_remove_attachment();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_hknight_die1 (); // Forward - standard
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_hknight_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_hknight_dieb1 ();     // Backward - standard
		qc::ad_hknight_dieb1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:523
void ad_hknight_sword_sound ()
{
	QCPP_ENTERF(11880, 1);
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 540561, F(OFS_RETURN));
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

// ad/ad_mon_hknight.qc:535
void ad_hknight_aistates ()
{
	QCPP_ENTERF(11881, 17);
	// self.ad_th_stand = ad_hknight_stand1;  // Idling on feet
	QSETI(G->self, fld::ad_th_stand, 540600, G->ad_hknight_stand1);
	// self.ad_th_walk = ad_hknight_walk1;  // Walking
	QSETI(G->self, fld::ad_th_walk, 540602, G->ad_hknight_walk1);
	// self.ad_th_run = ad_hknight_run1;   // Running
	QSETI(G->self, fld::ad_th_run, 540604, G->ad_hknight_run1);
	// self.ad_th_melee = ad_hknight_melee;  // Sword attack
	QSETI(G->self, fld::ad_th_melee, 540606, G->ad_hknight_melee);
	// self.ad_th_missile = ad_hknight_magicc1; // Fire spikes
	QSETI(G->self, fld::ad_th_missile, 540608, G->ad_hknight_magicc1);
	// self.ad_th_charge = ad_hknight_char_a1; // Run + melee
	QSETI(G->self, fld::ad_th_charge, 540610, G->ad_hknight_char_a1);
	// self.ad_th_pain = ad_hknight_pain;  // Stumble and pain
	QSETI(G->self, fld::ad_th_pain, 540612, G->ad_hknight_pain);
	// self.ad_th_die = ad_hknight_die;   // Face meets floor
	QSETI(G->self, fld::ad_th_die, 540614, G->ad_hknight_die);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:548
void ad_hknight_wakeup ()
{
	QCPP_ENTERF(11882, 3);
	// if (self.health < 0) return;  // Check for sudden death!
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.use = ad_SUB_Null;    // no re-trigger
	QSETI(G->self, fld::use, 540621, G->ad_SUB_Null);
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	QSETF(G->self, fld::takedamage, 540623, G->VR_ATT_DAGGER_);
	// self.ad_spawnstatue = ad_FALSE;   // No longer stationary
	QSETF(G->self, fld::ad_spawnstatue, 540625, 0.0f);
	// ad_hknight_aistates();     // Restore AI state functions
	qc::ad_hknight_aistates();
	// ad_monster_targets();     // Check for targets
	qc::ad_monster_targets();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:563
void ad_hknight_pointwakeup ()
{
	QCPP_ENTERF(11883, 3);
	float t0;
	// if (self.health < 0) return;
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.health = self.max_health = self.ad_reset_health;
	t0 = E(G->self)->ad_reset_health;
	QSETF(G->self, fld::max_health, 540635, t0);
	QSETF(G->self, fld::health, 540637, t0);
	// if (self.ad_target2 != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.ad_target2, self.enemy);
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), QI(QF(E(G->self)->enemy)));
		// self.ad_target2 = "";  // Trigger once
		QSETI(G->self, fld::ad_target2, 540645, QSTR(53425, ""));
	}
	// self.ad_pain_flinch = self.ad_finaldest_x;
	QSETF(G->self, fld::ad_pain_flinch, 540648, E(G->self)->ad_finaldest.x);
	// self.ad_pain_timeout = self.ad_finaldest_y;
	QSETF(G->self, fld::ad_pain_timeout, 540651, E(G->self)->ad_finaldest.y);
	// self.ad_pain_finished = time + 2;
	QSETF(G->self, fld::ad_pain_finished, 540654, G->time + 2.0f);
	// self.flags = self.flags | ad_FL_MONSTER;
	QSETF(G->self, fld::flags, 540658, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// if (self.spawnflags & ad_MON_STATUE) self.ad_resist_nails = 0.2;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_resist_nails, 540664, 0.200000003f);
	}
	// ad_hknight_remove_attachment();  // Remove glowing sword
	qc::ad_hknight_remove_attachment();
	// ad_hknight_aistates();     // Restore AI state functions
	qc::ad_hknight_aistates();
	// if (self.enemy) {
	if (E(G->self)->enemy)
	{
		// ad_monster_sightsound();   // Sword sounds!
		qc::ad_monster_sightsound();
		// ad_FoundHuntTarget(ad_TRUE);   // Setup goals and targets
		qc::ad_FoundHuntTarget(G->TRUE_);
		// self.think = self.ad_th_run;  // Move to running
		QSETI(G->self, fld::think, 540674, E(G->self)->ad_th_run);
		// else self.think = self.ad_th_stand; // Stand around
	}
	else
	{
		QSETI(G->self, fld::think, 540678, E(G->self)->ad_th_stand);
		// self.nextthink = time + 0.1;
	}
	QSETF(G->self, fld::nextthink, 540681, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:599
void ad_hknight_pointpain (int, int ad_attacker, float)
{
	QCPP_ENTERF(11884, 5);
	// self.ad_pain_finished = 0;
	QSETF(G->self, fld::ad_pain_finished, 540684, 0.0f);
	// if (!(ad_attacker.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(ad_attacker)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = ad_attacker;
	QSETI(G->self, fld::enemy, 540690, ad_attacker);
	// ad_hknight_pointwakeup();
	qc::ad_hknight_pointwakeup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:610
void ad_hknight_pointuse ()
{
	QCPP_ENTERF(11885, 2);
	// if (self.enemy) return;
	if (E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_activator.items & ad_IT_INVISIBILITY) return;
	if ((float)((int)E(G->ad_activator)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_activator.flags & ad_FL_NOTARGET) return;
	if ((float)((int)E(G->ad_activator)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.use = ad_SUB_Null;
	QSETI(G->self, fld::use, 540711, G->ad_SUB_Null);
	// if (ad_activator.flags & ad_FL_CLIENT) self.enemy = ad_activator;
	if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETI(G->self, fld::enemy, 540717, G->ad_activator);
		// else self.enemy = world;
	}
	else
	{
		QSETI(G->self, fld::enemy, 540720, G->world);
		// ad_hknight_pointwakeup();
	}
	qc::ad_hknight_pointwakeup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:629
void ad_monster_hell_knight ()
{
	QCPP_ENTERF(11886, 1);
	float t0;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_hknight.mdl";   // Original ID Knight + extra skins
	QSETI(G->self, fld::mdl, 540732, QSTR(68581, "progs/mon_hknight.mdl"));
	// self.ad_headmdl = "progs/h_hellkn.mdl";
	QSETI(G->self, fld::ad_headmdl, 540734, QSTR(53710, "progs/h_hellkn.mdl"));
	// self.ad_gib1mdl = "progs/w_hknightsword.mdl"; // Unique sword
	QSETI(G->self, fld::ad_gib1mdl, 540736, QSTR(68718, "progs/w_hknightsword.mdl"));
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	QSETI(G->self, fld::ad_gib2mdl, 540738, QSTR(68455, "progs/gib_knfoot_l.mdl"));
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	QSETI(G->self, fld::ad_gib3mdl, 540740, QSTR(68456, "progs/gib_knfoot_r.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_HKN);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_HKN);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	QSETF(G->self, fld::ad_gib1sound, 540754, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib2mdl, 540759, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib3mdl, 540764, G->ad_string_null);
	}
	// precache_sound ("hknight/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55561, "hknight/attack1.wav"));
	// precache_sound ("hknight/hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55564, "hknight/hit.wav"));
	// if (self.spawnflags & ad_MON_STATUE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_idle_sound = "statue/idle1.wav";
		QSETI(G->self, fld::ad_idle_sound, 540774, QSTR(68719, "statue/idle1.wav"));
		// self.ad_idle_sound2 = "statue/idle2.wav";
		QSETI(G->self, fld::ad_idle_sound2, 540776, QSTR(68720, "statue/idle2.wav"));
		// self.ad_idle_soundcom = "statue/comidle.wav";
		QSETI(G->self, fld::ad_idle_soundcom, 540778, QSTR(68721, "statue/comidle.wav"));
		// precache_sound (self.ad_idle_sound);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
		// precache_sound (self.ad_idle_sound2);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
		// precache_sound (self.ad_idle_soundcom);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_soundcom));
		// self.ad_sight_sound = "statue/sight.wav";
		QSETI(G->self, fld::ad_sight_sound, 540786, QSTR(68722, "statue/sight.wav"));
		// self.ad_pain_sound = "statue/hurt.wav";
		QSETI(G->self, fld::ad_pain_sound, 540788, QSTR(68723, "statue/hurt.wav"));
		// self.ad_death_sound = "statue/death.wav";
		QSETI(G->self, fld::ad_death_sound, 540790, QSTR(61969, "statue/death.wav"));
		// self.ad_gib1skin = 1;     // Stoney sword
		QSETF(G->self, fld::ad_gib1skin, 540792, 1.0f);
		// ad_precache_stonegibs();    // Cache gib models
		qc::ad_precache_stonegibs();
		// self.ad_gibtype = ad_GIBTYPE_STONE;  // Stoney gibs!
		QSETF(G->self, fld::ad_gibtype, 540795, G->TRUE_);
		// self.ad_gib2mdl = self.ad_gib3mdl = ad_string_null;
		QSETI(G->self, fld::ad_gib3mdl, 540797, G->ad_string_null);
		QSETI(G->self, fld::ad_gib2mdl, 540799, G->ad_string_null);
		// else {
		// self.ad_idle_sound = "hknight/idle.wav";
	}
	else
	{
		QSETI(G->self, fld::ad_idle_sound, 540802, QSTR(55566, "hknight/idle.wav"));
		// precache_sound (self.ad_idle_sound);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
		// self.ad_sight_sound = "hknight/sight1.wav";
		QSETI(G->self, fld::ad_sight_sound, 540806, QSTR(53639, "hknight/sight1.wav"));
		// self.ad_pain_sound = "hknight/pain1.wav";
		QSETI(G->self, fld::ad_pain_sound, 540808, QSTR(55563, "hknight/pain1.wav"));
		// self.ad_death_sound = "hknight/death1.wav";
		QSETI(G->self, fld::ad_death_sound, 540810, QSTR(55562, "hknight/death1.wav"));
		// if (self.ad_poisonous) {
		if (E(G->self)->ad_poisonous != 0.0f)
		{
			// ad_precache_poisongibs();   // precache gibs
			qc::ad_precache_poisongibs();
			// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
			QSETF(G->self, fld::ad_gibtype, 540816, G->MOVETYPE_BOUNCE_);
			// precache_model (ad_MODEL_PROJ_HKNGRN);
			QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_HKNGRN);
		}
		// precache_sound (self.ad_sight_sound);
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound ("weapons/sword1a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68693, "weapons/sword1a.wav"));
	// precache_sound ("weapons/sword1b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68694, "weapons/sword1b.wav"));
	// precache_sound ("weapons/sword2a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68716, "weapons/sword2a.wav"));
	// precache_sound ("weapons/sword2b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68717, "weapons/sword2b.wav"));
	// self.solid = ad_SOLID_NOT;     // No interaction with world
	QSETF(G->self, fld::solid, 540834, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;   // Static item, no movement
	QSETF(G->self, fld::movetype, 540836, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 540841, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = ad_HP_MONHELLK;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 540846, G->VR_THROW_MISSILE_SPEED_);
	}
	// self.ad_gibhealth = -40;     // Not easy to gib
	QSETF(G->self, fld::ad_gibhealth, 540848, -40.0f);
	// self.ad_gibbed = ad_FALSE;     // Still in one piece
	QSETF(G->self, fld::ad_gibbed, 540850, 0.0f);
	// self.ad_pain_flinch = 40;     // Medium pain threshold
	QSETF(G->self, fld::ad_pain_flinch, 540852, 40.0f);
	// self.ad_pain_timeout = 1.5;    // Higher than a knight
	QSETF(G->self, fld::ad_pain_timeout, 540854, 1.5f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;   // Heavy player
	QSETF(G->self, fld::ad_steptype, 540856, G->AID_LAVA_NAILS_);
	// self.ad_meleeattack = rint(random()*3); // randomize last melee attack
	F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
	QSETF(G->self, fld::ad_meleeattack, 540861, F(OFS_RETURN));
	// self.ad_th_die = ad_hknight_die;    // Face meets floor
	QSETI(G->self, fld::ad_th_die, 540863, G->ad_hknight_die);
	// self.ad_deathstring = " was slain by a Hell Knight\n";
	QSETI(G->self, fld::ad_deathstring, 540865, QSTR(68724, " was slain by a Hell Knight\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 540867, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 540869, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 540871, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 540873, 0.0f);
	// if (self.spawnflags & ad_MON_POINT_KNIGHT) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// self.ad_weaponglow = "progs/mon_hknight_glow.mdl";
		QSETI(G->self, fld::ad_weaponglow, 540879, QSTR(68725, "progs/mon_hknight_glow.mdl"));
		// precache_model (self.ad_weaponglow); // Glowing magical swords
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_weaponglow));
		// if (self.spawnflags & ad_MON_STATUE) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.ad_classgroup = ad_CG_STONE;  // Stone hates metal!
			QSETF(G->self, fld::ad_classgroup, 540887, G->ad_CG_STONE);
			// self.skin = self.ad_exactskin = 1; // Stone skin
			QSETF(G->self, fld::ad_exactskin, 540889, 1.0f);
			QSETF(G->self, fld::skin, 540891, 1.0f);
			// self.ad_pain_flinch = 60;   // Higher resistance
			QSETF(G->self, fld::ad_pain_flinch, 540893, 60.0f);
			// self.ad_pain_longanim = ad_FALSE;  // resistant to shadow axe
			QSETF(G->self, fld::ad_pain_longanim, 540895, 0.0f);
			// self.ad_pain_timeout = 2;   // high pain threshold
			QSETF(G->self, fld::ad_pain_timeout, 540897, 2.0f);
			// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
			QSETF(G->self, fld::ad_no_liquiddmg, 540899, G->TRUE_);
		}
		// self.ad_th_stand = ad_hknight_pointsetup; // Find target before shoot
		QSETI(G->self, fld::ad_th_stand, 540901, G->ad_hknight_pointsetup);
		// self.ad_th_run = ad_hknight_pointfire; // Keep Looping
		QSETI(G->self, fld::ad_th_run, 540903, G->ad_hknight_pointfire);
		// self.ad_th_pain = ad_hknight_pointpain; // Release from pointing
		QSETI(G->self, fld::ad_th_pain, 540905, G->ad_hknight_pointpain);
		// self.ad_think1 = ad_hknight_pointuse;  // Special trigger event
		QSETI(G->self, fld::ad_think1, 540907, G->ad_hknight_pointuse);
		// self.ad_reset_health = self.health; // Save for later
		QSETF(G->self, fld::ad_reset_health, 540910, E(G->self)->health);
		// self.health = ad_MEGADEATH;   // Should be impossible to kill
		QSETF(G->self, fld::health, 540912, G->ad_MEGADEATH);
		// if (self.t_length < 0) self.t_length = 5; // Random target factor
		if (E(G->self)->t_length < 0.0f)
		{
			QSETF(G->self, fld::t_length, 540917, 5.0f);
		}
		// if (self.dmg < 0) self.dmg = 5;    // Contact damage
		if (E(G->self)->dmg < 0.0f)
		{
			QSETF(G->self, fld::dmg, 540922, 5.0f);
		}
		// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '20 0 24';
		t0 = qc::ad_CheckZeroVector(E(G->self)->pos1) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::pos1, 540928, glm::vec3(20.0f, 0.0f, 24.0f));
		}
		// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '30 0 2';
		t0 = qc::ad_CheckZeroVector(E(G->self)->pos2) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::pos2, 540934, glm::vec3(30.0f, 0.0f, 2.0f));
		}
		// if (ad_CheckZeroVector(self.ad_pos3)) self.ad_pos3 = '98 103 1';
		t0 = qc::ad_CheckZeroVector(E(G->self)->ad_pos3) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::ad_pos3, 540940, glm::vec3(98.0f, 103.0f, 1.0f));
		}
		// else if (self.spawnflags & ad_MON_STATUE) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_classgroup = ad_CG_STONE;  // Stone hates metal!
		QSETF(G->self, fld::ad_classgroup, 540947, G->ad_CG_STONE);
		// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous and stone!
		QSETF(G->self, fld::ad_poisonous, 540949, 0.0f);
		// self.ad_resist_nails = 0.5;  // Tough skin for nails
		QSETF(G->self, fld::ad_resist_nails, 540951, 0.5f);
		// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
		QSETF(G->self, fld::ad_reflectnails, 540953, G->TRUE_);
		// self.skin = self.ad_exactskin = 1; // Stone skin
		QSETF(G->self, fld::ad_exactskin, 540955, 1.0f);
		QSETF(G->self, fld::skin, 540957, 1.0f);
		// self.ad_pain_flinch = 60;   // Higher resistance
		QSETF(G->self, fld::ad_pain_flinch, 540959, 60.0f);
		// self.ad_pain_longanim = ad_FALSE;  // resistant to shadow axe
		QSETF(G->self, fld::ad_pain_longanim, 540961, 0.0f);
		// self.ad_pain_timeout = 2;   // high pain threshold
		QSETF(G->self, fld::ad_pain_timeout, 540963, 2.0f);
		// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
		QSETF(G->self, fld::ad_no_liquiddmg, 540965, G->TRUE_);
		// self.ad_deathstring = " was smashed by a Stone Hell Knight\n";
		QSETI(G->self, fld::ad_deathstring, 540967, QSTR(68735, " was smashed by a Stone Hell Knight\n"));
		// if (self.spawnflags & ad_MON_NOTFROZEN) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.spawnflags = self.spawnflags - ad_MON_STATUE;
			QSETF(G->self, fld::spawnflags, 540975, E(G->self)->spawnflags - G->VR_ATT_DAGGER_);
			// ad_hknight_aistates();   // setup AI state functions
			qc::ad_hknight_aistates();
			// else {
			// self.ad_spawnstatue = ad_TRUE;  // Start as a statue
		}
		else
		{
			QSETF(G->self, fld::ad_spawnstatue, 540979, G->TRUE_);
			// self.ad_th_stand = ad_knight_statue; // Stone idle sound
			QSETI(G->self, fld::ad_th_stand, 540981, G->ad_knight_statue);
			// self.ad_think1 = ad_hknight_wakeup; // Wakeup function when triggered
			QSETI(G->self, fld::ad_think1, 540983, G->ad_hknight_wakeup);
			// if (!self.pos1_x) {
			if (!QI(E(G->self)->pos1.x))
			{
				// self.pos1_x = $w_attack1;  // Default pose (attacking)
				QSETF(G->self, fld::pos1, 540987, 133.0f);
				// self.pos1_y = $w_attack15;
				QSETF(G->self, fld::pos1_y, 540989, 147.0f);
			}
			// if (self.frame > 0) {
			if (E(G->self)->frame > 0.0f)
			{
				// self.pos1_x = self.pos1_y = self.frame;
				t0 = E(G->self)->frame;
				QSETF(G->self, fld::pos1_y, 540995, t0);
				QSETF(G->self, fld::pos1, 540997, t0);
			}
			// self.pos1_z = fabs(self.pos1_y - self.pos1_x);
			F(OFS_RETURN) = qbi::fabs(E(G->self)->pos1.y - E(G->self)->pos1.x);
			QSETF(G->self, fld::pos1_z, 541003, F(OFS_RETURN));
			// self.frame = self.pos1_x;  // Setup frame / pose
			QSETF(G->self, fld::frame, 541006, E(G->self)->pos1.x);
			// else {
			// self.ad_pain_longanim = ad_TRUE;  // can be chopped with shadow axe
		}
	}
	else
	{
		QSETF(G->self, fld::ad_pain_longanim, 541009, G->TRUE_);
		// self.ad_classgroup = ad_CG_DKNIGHT; // Classic tincan!
		QSETF(G->self, fld::ad_classgroup, 541011, G->ad_CG_DKNIGHT);
		// ad_hknight_aistates();    // setup AI state functions
		qc::ad_hknight_aistates();
		// self.ad_classtype = ad_CT_MONHELLK;
	}
	QSETF(G->self, fld::ad_classtype, 541014, G->VR_ESHOVE_DECEL_);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 541016, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hknight.qc:836
void ad_monster_hell_pointknight ()
{
	QCPP_ENTERF(11887, 21);
	float t0;
	// self.spawnflags = self.spawnflags | ad_MON_POINT_KNIGHT;
	QSETF(G->self, fld::spawnflags, 541022, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_NOTFROZEN);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QSETF(G->self, fld::spawnflags, 541028, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SPAWN_ANGRY);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
	QSETF(G->self, fld::spawnflags, 541034, t0);
	// self.ad_poisonous = ad_FALSE;   // Never poisonous
	QSETF(G->self, fld::ad_poisonous, 541036, 0.0f);
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[HKNIGHT]\b Pointing knight needs target!\n");
		QBUILTIN(qb::dprint, QSTR(68736, "......... Pointing knight needs target!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// else ad_monster_hell_knight();
	qc::ad_monster_hell_knight();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_hknight_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand1 ();
	QCPP_DONEG();
}
void ad_hknight_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand2 ();
	QCPP_DONEG();
}
void ad_hknight_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand3 ();
	QCPP_DONEG();
}
void ad_hknight_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand4 ();
	QCPP_DONEG();
}
void ad_hknight_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand5 ();
	QCPP_DONEG();
}
void ad_hknight_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand6 ();
	QCPP_DONEG();
}
void ad_hknight_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand7 ();
	QCPP_DONEG();
}
void ad_hknight_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand8 ();
	QCPP_DONEG();
}
void ad_hknight_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand9 ();
	QCPP_DONEG();
}
void ad_hknight_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk1 ();
	QCPP_DONEG();
}
void ad_hknight_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk2 ();
	QCPP_DONEG();
}
void ad_hknight_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk3 ();
	QCPP_DONEG();
}
void ad_hknight_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk4 ();
	QCPP_DONEG();
}
void ad_hknight_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk5 ();
	QCPP_DONEG();
}
void ad_hknight_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk6 ();
	QCPP_DONEG();
}
void ad_hknight_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk7 ();
	QCPP_DONEG();
}
void ad_hknight_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk8 ();
	QCPP_DONEG();
}
void ad_hknight_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk9 ();
	QCPP_DONEG();
}
void ad_hknight_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk10 ();
	QCPP_DONEG();
}
void ad_hknight_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk11 ();
	QCPP_DONEG();
}
void ad_hknight_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk12 ();
	QCPP_DONEG();
}
void ad_hknight_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk13 ();
	QCPP_DONEG();
}
void ad_hknight_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk14 ();
	QCPP_DONEG();
}
void ad_hknight_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk15 ();
	QCPP_DONEG();
}
void ad_hknight_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk16 ();
	QCPP_DONEG();
}
void ad_hknight_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk17 ();
	QCPP_DONEG();
}
void ad_hknight_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk18 ();
	QCPP_DONEG();
}
void ad_hknight_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk19 ();
	QCPP_DONEG();
}
void ad_hknight_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk20 ();
	QCPP_DONEG();
}
void ad_CheckForCharge ()
{
	float *const qg = qcvm->globals;
	qc::ad_CheckForCharge ();
	QCPP_DONEG();
}
void ad_hknight_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run1 ();
	QCPP_DONEG();
}
void ad_hknight_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run2 ();
	QCPP_DONEG();
}
void ad_hknight_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run3 ();
	QCPP_DONEG();
}
void ad_hknight_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run4 ();
	QCPP_DONEG();
}
void ad_hknight_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run5 ();
	QCPP_DONEG();
}
void ad_hknight_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run6 ();
	QCPP_DONEG();
}
void ad_hknight_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run7 ();
	QCPP_DONEG();
}
void ad_hknight_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run8 ();
	QCPP_DONEG();
}
void ad_hknight_char_a1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a1 ();
	QCPP_DONEG();
}
void ad_hknight_char_a2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a2 ();
	QCPP_DONEG();
}
void ad_hknight_char_a3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a3 ();
	QCPP_DONEG();
}
void ad_hknight_char_a4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a4 ();
	QCPP_DONEG();
}
void ad_hknight_char_a5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a5 ();
	QCPP_DONEG();
}
void ad_hknight_char_a6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a6 ();
	QCPP_DONEG();
}
void ad_hknight_char_a7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a7 ();
	QCPP_DONEG();
}
void ad_hknight_char_a8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a8 ();
	QCPP_DONEG();
}
void ad_hknight_char_a9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a9 ();
	QCPP_DONEG();
}
void ad_hknight_char_a10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a10 ();
	QCPP_DONEG();
}
void ad_hknight_char_a11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a11 ();
	QCPP_DONEG();
}
void ad_hknight_char_a12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a12 ();
	QCPP_DONEG();
}
void ad_hknight_char_a13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a13 ();
	QCPP_DONEG();
}
void ad_hknight_char_a14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a14 ();
	QCPP_DONEG();
}
void ad_hknight_char_a15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a15 ();
	QCPP_DONEG();
}
void ad_hknight_char_a16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a16 ();
	QCPP_DONEG();
}
void ad_CheckContinueCharge ()
{
	float *const qg = qcvm->globals;
	qc::ad_CheckContinueCharge ();
	QCPP_DONEG();
}
void ad_hknight_char_b1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_b1 ();
	QCPP_DONEG();
}
void ad_hknight_char_b2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_b2 ();
	QCPP_DONEG();
}
void ad_hknight_char_b3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_b3 ();
	QCPP_DONEG();
}
void ad_hknight_char_b4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_b4 ();
	QCPP_DONEG();
}
void ad_hknight_char_b5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_b5 ();
	QCPP_DONEG();
}
void ad_hknight_char_b6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_b6 ();
	QCPP_DONEG();
}
void ad_hknight_slice1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice1 ();
	QCPP_DONEG();
}
void ad_hknight_slice2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice2 ();
	QCPP_DONEG();
}
void ad_hknight_slice3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice3 ();
	QCPP_DONEG();
}
void ad_hknight_slice4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice4 ();
	QCPP_DONEG();
}
void ad_hknight_slice5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice5 ();
	QCPP_DONEG();
}
void ad_hknight_slice6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice6 ();
	QCPP_DONEG();
}
void ad_hknight_slice7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice7 ();
	QCPP_DONEG();
}
void ad_hknight_slice8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice8 ();
	QCPP_DONEG();
}
void ad_hknight_slice9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice9 ();
	QCPP_DONEG();
}
void ad_hknight_slice10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice10 ();
	QCPP_DONEG();
}
void ad_hknight_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash1 ();
	QCPP_DONEG();
}
void ad_hknight_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash2 ();
	QCPP_DONEG();
}
void ad_hknight_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash3 ();
	QCPP_DONEG();
}
void ad_hknight_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash4 ();
	QCPP_DONEG();
}
void ad_hknight_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash5 ();
	QCPP_DONEG();
}
void ad_hknight_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash6 ();
	QCPP_DONEG();
}
void ad_hknight_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash7 ();
	QCPP_DONEG();
}
void ad_hknight_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash8 ();
	QCPP_DONEG();
}
void ad_hknight_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash9 ();
	QCPP_DONEG();
}
void ad_hknight_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash10 ();
	QCPP_DONEG();
}
void ad_hknight_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash11 ();
	QCPP_DONEG();
}
void ad_hknight_watk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk1 ();
	QCPP_DONEG();
}
void ad_hknight_watk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk2 ();
	QCPP_DONEG();
}
void ad_hknight_watk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk3 ();
	QCPP_DONEG();
}
void ad_hknight_watk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk4 ();
	QCPP_DONEG();
}
void ad_hknight_watk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk5 ();
	QCPP_DONEG();
}
void ad_hknight_watk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk6 ();
	QCPP_DONEG();
}
void ad_hknight_watk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk7 ();
	QCPP_DONEG();
}
void ad_hknight_watk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk8 ();
	QCPP_DONEG();
}
void ad_hknight_watk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk9 ();
	QCPP_DONEG();
}
void ad_hknight_watk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk10 ();
	QCPP_DONEG();
}
void ad_hknight_watk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk11 ();
	QCPP_DONEG();
}
void ad_hknight_watk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk12 ();
	QCPP_DONEG();
}
void ad_hknight_watk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk13 ();
	QCPP_DONEG();
}
void ad_hknight_watk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk14 ();
	QCPP_DONEG();
}
void ad_hknight_watk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk15 ();
	QCPP_DONEG();
}
void ad_hknight_watk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk16 ();
	QCPP_DONEG();
}
void ad_hknight_watk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk17 ();
	QCPP_DONEG();
}
void ad_hknight_watk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk18 ();
	QCPP_DONEG();
}
void ad_hknight_watk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk19 ();
	QCPP_DONEG();
}
void ad_hknight_watk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk20 ();
	QCPP_DONEG();
}
void ad_hknight_watk21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk21 ();
	QCPP_DONEG();
}
void ad_hknight_watk22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk22 ();
	QCPP_DONEG();
}
void ad_hknight_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_melee ();
	QCPP_DONEG();
}
void ad_hknight_shot ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_shot (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_hknight_magica1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica1 ();
	QCPP_DONEG();
}
void ad_hknight_magica2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica2 ();
	QCPP_DONEG();
}
void ad_hknight_magica3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica3 ();
	QCPP_DONEG();
}
void ad_hknight_magica4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica4 ();
	QCPP_DONEG();
}
void ad_hknight_magica5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica5 ();
	QCPP_DONEG();
}
void ad_hknight_magica6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica6 ();
	QCPP_DONEG();
}
void ad_hknight_magica7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica7 ();
	QCPP_DONEG();
}
void ad_hknight_magica8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica8 ();
	QCPP_DONEG();
}
void ad_hknight_magica9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica9 ();
	QCPP_DONEG();
}
void ad_hknight_magica10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica10 ();
	QCPP_DONEG();
}
void ad_hknight_magica11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica11 ();
	QCPP_DONEG();
}
void ad_hknight_magica12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica12 ();
	QCPP_DONEG();
}
void ad_hknight_magica13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica13 ();
	QCPP_DONEG();
}
void ad_hknight_magica14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica14 ();
	QCPP_DONEG();
}
void ad_hknight_magicb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb1 ();
	QCPP_DONEG();
}
void ad_hknight_magicb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb2 ();
	QCPP_DONEG();
}
void ad_hknight_magicb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb3 ();
	QCPP_DONEG();
}
void ad_hknight_magicb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb4 ();
	QCPP_DONEG();
}
void ad_hknight_magicb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb5 ();
	QCPP_DONEG();
}
void ad_hknight_magicb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb6 ();
	QCPP_DONEG();
}
void ad_hknight_magicb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb7 ();
	QCPP_DONEG();
}
void ad_hknight_magicb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb8 ();
	QCPP_DONEG();
}
void ad_hknight_magicb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb9 ();
	QCPP_DONEG();
}
void ad_hknight_magicb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb10 ();
	QCPP_DONEG();
}
void ad_hknight_magicb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb11 ();
	QCPP_DONEG();
}
void ad_hknight_magicb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb12 ();
	QCPP_DONEG();
}
void ad_hknight_magicb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb13 ();
	QCPP_DONEG();
}
void ad_hknight_magicc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc1 ();
	QCPP_DONEG();
}
void ad_hknight_magicc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc2 ();
	QCPP_DONEG();
}
void ad_hknight_magicc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc3 ();
	QCPP_DONEG();
}
void ad_hknight_magicc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc4 ();
	QCPP_DONEG();
}
void ad_hknight_magicc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc5 ();
	QCPP_DONEG();
}
void ad_hknight_magicc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc6 ();
	QCPP_DONEG();
}
void ad_hknight_magicc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc7 ();
	QCPP_DONEG();
}
void ad_hknight_magicc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc8 ();
	QCPP_DONEG();
}
void ad_hknight_magicc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc9 ();
	QCPP_DONEG();
}
void ad_hknight_magicc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc10 ();
	QCPP_DONEG();
}
void ad_hknight_magicc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc11 ();
	QCPP_DONEG();
}
void ad_hknight_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_create_attachment ();
	QCPP_DONEG();
}
void ad_hknight_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_remove_attachment ();
	QCPP_DONEG();
}
void ad_hknight_pointfire ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pointfire ();
	QCPP_DONEG();
}
void ad_hknight_pointsetup ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pointsetup ();
	QCPP_DONEG();
}
void ad_hknight_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pain1 ();
	QCPP_DONEG();
}
void ad_hknight_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pain2 ();
	QCPP_DONEG();
}
void ad_hknight_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pain3 ();
	QCPP_DONEG();
}
void ad_hknight_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pain4 ();
	QCPP_DONEG();
}
void ad_hknight_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pain5 ();
	QCPP_DONEG();
}
void ad_hknight_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_hknight_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die1 ();
	QCPP_DONEG();
}
void ad_hknight_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die2 ();
	QCPP_DONEG();
}
void ad_hknight_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die3 ();
	QCPP_DONEG();
}
void ad_hknight_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die4 ();
	QCPP_DONEG();
}
void ad_hknight_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die5 ();
	QCPP_DONEG();
}
void ad_hknight_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die6 ();
	QCPP_DONEG();
}
void ad_hknight_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die7 ();
	QCPP_DONEG();
}
void ad_hknight_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die8 ();
	QCPP_DONEG();
}
void ad_hknight_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die9 ();
	QCPP_DONEG();
}
void ad_hknight_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die10 ();
	QCPP_DONEG();
}
void ad_hknight_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die11 ();
	QCPP_DONEG();
}
void ad_hknight_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die12 ();
	QCPP_DONEG();
}
void ad_hknight_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb1 ();
	QCPP_DONEG();
}
void ad_hknight_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb2 ();
	QCPP_DONEG();
}
void ad_hknight_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb3 ();
	QCPP_DONEG();
}
void ad_hknight_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb4 ();
	QCPP_DONEG();
}
void ad_hknight_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb5 ();
	QCPP_DONEG();
}
void ad_hknight_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb6 ();
	QCPP_DONEG();
}
void ad_hknight_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb7 ();
	QCPP_DONEG();
}
void ad_hknight_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb8 ();
	QCPP_DONEG();
}
void ad_hknight_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb9 ();
	QCPP_DONEG();
}
void ad_hknight_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die ();
	QCPP_DONEG();
}
void ad_hknight_sword_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_sword_sound ();
	QCPP_DONEG();
}
void ad_hknight_aistates ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_aistates ();
	QCPP_DONEG();
}
void ad_hknight_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_wakeup ();
	QCPP_DONEG();
}
void ad_hknight_pointwakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pointwakeup ();
	QCPP_DONEG();
}
void ad_hknight_pointpain ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pointpain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_hknight_pointuse ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pointuse ();
	QCPP_DONEG();
}
void ad_monster_hell_knight ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_hell_knight ();
	QCPP_DONEG();
}
void ad_monster_hell_pointknight ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_hell_pointknight ();
	QCPP_DONEG();
}
} // namespace qct
