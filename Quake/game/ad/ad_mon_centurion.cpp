// ad_mon_centurion.cpp -- the game code of QuakeC's ad/ad_mon_centurion.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_centurion.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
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
constexpr int waitmin = 537;
constexpr int ad_meleeattack = 3453;
constexpr int lefty = 471;
constexpr int effects = 32;
constexpr int lip = 528;
constexpr int oldorigin = 13;
constexpr int state = 529;
constexpr int solid = 9;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int flags = 76;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int yaw_speed = 86;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_steptype = 3559;
constexpr int height = 536;
constexpr int ad_randomskin = 3382;
constexpr int ammo_cells = 57;
constexpr int ad_attack_offset = 3428;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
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
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_centurion.qc:35
void ad_centurionhover ()
{
	QCPP_ENTERF(13099, 3);
	float t0, t1;
	// if (self.waitmin < time) {
	if (E(G->self)->waitmin < G->time)
	{
		// self.waitmin = time + 4 + random()*4;
		t0 = G->time + 4.0f;
		t1 = qbi::random() * 4.0f;
		t0 = t0 + t1;
		QSETF(G->self, fld::waitmin, 551090, t0);
		// sound(self, ad_CHAN_ITEM, "enforcer/cent_hover.wav", 1, ad_ATTN_IDLE);
		qc::sound(G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(68882, "enforcer/cent_hover.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:43
void ad_cent_stand1 ()
{
	QCPP_ENTERF(13100, 2);
	// void() ad_cent_stand1 =[ $stand1, ad_cent_stand2 ] {
	QCPP_STATE(0.0f, G->ad_cent_stand2);
	// ad_centurionhover();ad_monster_idle_sound();ad_ai_stand();};
	QCPP_CALL(551100, 0, qct::ad_centurionhover);
	QCPP_CALL(551101, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(551102, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:45
void ad_cent_stand2 ()
{
	QCPP_ENTERF(13101, 2);
	// void() ad_cent_stand2 =[ $stand2, ad_cent_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_cent_stand3);
	QCPP_CALL(551105, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:46
void ad_cent_stand3 ()
{
	QCPP_ENTERF(13102, 2);
	// void() ad_cent_stand3 =[ $stand3, ad_cent_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_cent_stand4);
	QCPP_CALL(551108, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:47
void ad_cent_stand4 ()
{
	QCPP_ENTERF(13103, 2);
	// void() ad_cent_stand4 =[ $stand4, ad_cent_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_cent_stand5);
	QCPP_CALL(551111, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:48
void ad_cent_stand5 ()
{
	QCPP_ENTERF(13104, 2);
	// void() ad_cent_stand5 =[ $stand5, ad_cent_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_cent_stand6);
	QCPP_CALL(551114, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:49
void ad_cent_stand6 ()
{
	QCPP_ENTERF(13105, 2);
	// void() ad_cent_stand6 =[ $stand6, ad_cent_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_cent_stand7);
	QCPP_CALL(551117, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:50
void ad_cent_stand7 ()
{
	QCPP_ENTERF(13106, 2);
	// void() ad_cent_stand7 =[ $stand7, ad_cent_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_cent_stand8);
	QCPP_CALL(551120, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:51
void ad_cent_stand8 ()
{
	QCPP_ENTERF(13107, 2);
	// void() ad_cent_stand8 =[ $stand8, ad_cent_stand1 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_cent_stand1);
	QCPP_CALL(551123, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:54
void ad_cent_walk1 ()
{
	QCPP_ENTERF(13108, 2);
	// void() ad_cent_walk1 =[ $stand1, ad_cent_walk2 ] {
	QCPP_STATE(0.0f, G->ad_cent_walk2);
	// ad_centurionhover();ad_monster_idle_sound();ad_ai_walk(4);};
	QCPP_CALL(551126, 0, qct::ad_centurionhover);
	QCPP_CALL(551127, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551129, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:56
void ad_cent_walk2 ()
{
	QCPP_ENTERF(13109, 3);
	// void() ad_cent_walk2 =[ $stand2, ad_cent_walk3 ] {ad_ai_walk(4);};
	QCPP_STATE(1.0f, G->ad_cent_walk3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551133, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:57
void ad_cent_walk3 ()
{
	QCPP_ENTERF(13110, 3);
	// void() ad_cent_walk3 =[ $stand3, ad_cent_walk4 ] {ad_ai_walk(4);};
	QCPP_STATE(2.0f, G->ad_cent_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551137, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:58
void ad_cent_walk4 ()
{
	QCPP_ENTERF(13111, 3);
	// void() ad_cent_walk4 =[ $stand4, ad_cent_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(3.0f, G->ad_cent_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551141, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:59
void ad_cent_walk5 ()
{
	QCPP_ENTERF(13112, 3);
	// void() ad_cent_walk5 =[ $stand5, ad_cent_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(4.0f, G->ad_cent_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551145, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:60
void ad_cent_walk6 ()
{
	QCPP_ENTERF(13113, 3);
	// void() ad_cent_walk6 =[ $stand6, ad_cent_walk7 ] {ad_ai_walk(4);};
	QCPP_STATE(5.0f, G->ad_cent_walk7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551149, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:61
void ad_cent_walk7 ()
{
	QCPP_ENTERF(13114, 3);
	// void() ad_cent_walk7 =[ $stand7, ad_cent_walk8 ] {ad_ai_walk(4);};
	QCPP_STATE(6.0f, G->ad_cent_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551153, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:62
void ad_cent_walk8 ()
{
	QCPP_ENTERF(13115, 3);
	// void() ad_cent_walk8 =[ $stand8, ad_cent_walk1 ] {ad_ai_walk(4);};
	QCPP_STATE(7.0f, G->ad_cent_walk1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551157, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:65
void ad_cent_run1 ()
{
	QCPP_ENTERF(13116, 2);
	float t0, t1;
	// void() ad_cent_run1 =[ $stand1, ad_cent_run2 ] {
	QCPP_STATE(0.0f, G->ad_cent_run2);
	// ad_centurionhover();ad_monster_idle_sound();
	qc::ad_centurionhover();
	qc::ad_monster_idle_sound();
	// if (self.ad_meleeattack < time) {
	if (E(G->self)->ad_meleeattack < G->time)
	{
		// self.ad_meleeattack = time + 4 + (random() * 4);
		t0 = G->time + 4.0f;
		t1 = qbi::random() * 4.0f;
		t0 = t0 + t1;
		QSETF(G->self, fld::ad_meleeattack, 551169, t0);
		// self.lefty = rint(1 - self.lefty);
		F(OFS_RETURN) = qbi::rint(1.0f - E(G->self)->lefty);
		QSETF(G->self, fld::lefty, 551174, F(OFS_RETURN));
	}
	// ad_ai_run(8);};
	qc::ad_ai_run(8.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:72
void ad_cent_run2 ()
{
	QCPP_ENTERF(13117, 3);
	// void() ad_cent_run2 =[ $stand2, ad_cent_run3 ] {ad_ai_run(8);};
	QCPP_STATE(1.0f, G->ad_cent_run3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551181, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:73
void ad_cent_run3 ()
{
	QCPP_ENTERF(13118, 3);
	// void() ad_cent_run3 =[ $stand3, ad_cent_run4 ] {ad_ai_run(8);};
	QCPP_STATE(2.0f, G->ad_cent_run4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551185, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:74
void ad_cent_run4 ()
{
	QCPP_ENTERF(13119, 3);
	// void() ad_cent_run4 =[ $stand4,  ad_cent_run5 ] {ad_ai_run(8);};
	QCPP_STATE(3.0f, G->ad_cent_run5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551189, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:75
void ad_cent_run5 ()
{
	QCPP_ENTERF(13120, 3);
	// void() ad_cent_run5 =[ $stand5, ad_cent_run6 ] {ad_ai_run(8);};
	QCPP_STATE(4.0f, G->ad_cent_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551193, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:76
void ad_cent_run6 ()
{
	QCPP_ENTERF(13121, 3);
	// void() ad_cent_run6 =[ $stand6, ad_cent_run7 ] {ad_ai_run(8);};
	QCPP_STATE(5.0f, G->ad_cent_run7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551197, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:77
void ad_cent_run7 ()
{
	QCPP_ENTERF(13122, 3);
	// void() ad_cent_run7 =[ $stand7, ad_cent_run8 ] {ad_ai_run(8);};
	QCPP_STATE(6.0f, G->ad_cent_run8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551201, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:78
void ad_cent_run8 ()
{
	QCPP_ENTERF(13123, 3);
	// void() ad_cent_run8 =[ $stand8, ad_cent_run1 ] {ad_ai_run(8);};
	QCPP_STATE(7.0f, G->ad_cent_run1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551205, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:82
void ad_cent_fire ()
{
	QCPP_ENTERF(13124, 3);
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_cent_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_cent_fire, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 551215, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_PLASMA_FIRE, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_vec = ad_SUB_orgEnemyTarget() - '0 0 12';
	ad_vec = qc::ad_SUB_orgEnemyTarget() - glm::vec3(0.0f, 0.0f, 12.0f);
	// ad_vec = normalize(ad_vec - self.origin);
	ad_vec = qbi::normalize(ad_vec - E(G->self)->origin);
	// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONCENTURION, ad_SPEED_PLASMA);
	qc::ad_launch_plasma(ad_org, ad_vec, G->ad_CT_MONCENTURION, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:100
void ad_cent_atk1 ()
{
	QCPP_ENTERF(13125, 7);
	// void() ad_cent_atk1 =[ $attack1, ad_cent_atk2 ] {
	QCPP_STATE(8.0f, G->ad_cent_atk2);
	// sound (self, ad_CHAN_WEAPON, "enforcer/elim_pg_load.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(68759, "enforcer/elim_pg_load.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(551247, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:102
void ad_cent_atk2 ()
{
	QCPP_ENTERF(13126, 2);
	// void() ad_cent_atk2 =[ $attack2, ad_cent_atk3 ] {ad_ai_face();};
	QCPP_STATE(9.0f, G->ad_cent_atk3);
	QCPP_CALL(551250, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:103
void ad_cent_atk3 ()
{
	QCPP_ENTERF(13127, 2);
	// void() ad_cent_atk3 =[ $attack3, ad_cent_atk4 ] {ad_ai_face();};
	QCPP_STATE(10.0f, G->ad_cent_atk4);
	QCPP_CALL(551253, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:104
void ad_cent_atk4 ()
{
	QCPP_ENTERF(13128, 2);
	// void() ad_cent_atk4 =[ $attack4, ad_cent_atk5 ] {ad_ai_face();};
	QCPP_STATE(11.0f, G->ad_cent_atk5);
	QCPP_CALL(551256, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:105
void ad_cent_atk5 ()
{
	QCPP_ENTERF(13129, 2);
	// void() ad_cent_atk5 =[ $attack5, ad_cent_atk6 ] {ad_ai_face();};
	QCPP_STATE(12.0f, G->ad_cent_atk6);
	QCPP_CALL(551259, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:106
void ad_cent_atk6 ()
{
	QCPP_ENTERF(13130, 2);
	// void() ad_cent_atk6 =[ $attack6, ad_cent_atk7 ] {ad_ai_face();
	QCPP_STATE(13.0f, G->ad_cent_atk7);
	qc::ad_ai_face();
	// if (self.health > 1) ad_cent_fire();};
	if (E(G->self)->health > 1.0f)
	{
		qc::ad_cent_fire();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:108
void ad_cent_atk7 ()
{
	QCPP_ENTERF(13131, 2);
	// void() ad_cent_atk7 =[ $attack7, ad_cent_atk8 ] {};
	QCPP_STATE(14.0f, G->ad_cent_atk8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:109
void ad_cent_atk8 ()
{
	QCPP_ENTERF(13132, 2);
	// void() ad_cent_atk8 =[ $attack8, ad_cent_atk9 ] {};
	QCPP_STATE(15.0f, G->ad_cent_atk9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:110
void ad_cent_atk9 ()
{
	QCPP_ENTERF(13133, 2);
	// void() ad_cent_atk9 =[ $attack5, ad_cent_atk10 ] {ad_ai_face();};
	QCPP_STATE(12.0f, G->ad_cent_atk10);
	QCPP_CALL(551273, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:111
void ad_cent_atk10 ()
{
	QCPP_ENTERF(13134, 2);
	// void() ad_cent_atk10 =[ $attack6, ad_cent_atk11 ] {ad_ai_face();
	QCPP_STATE(13.0f, G->ad_cent_atk11);
	qc::ad_ai_face();
	// if (self.health > 1) ad_cent_fire();};
	if (E(G->self)->health > 1.0f)
	{
		qc::ad_cent_fire();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:113
void ad_cent_atk11 ()
{
	QCPP_ENTERF(13135, 2);
	// void() ad_cent_atk11 =[ $attack7, ad_cent_atk12 ] {};
	QCPP_STATE(14.0f, G->ad_cent_atk12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:114
void ad_cent_atk12 ()
{
	QCPP_ENTERF(13136, 2);
	// void() ad_cent_atk12 =[ $attack8, ad_cent_atk13 ] {};
	QCPP_STATE(15.0f, G->ad_cent_atk13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:115
void ad_cent_atk13 ()
{
	QCPP_ENTERF(13137, 2);
	// void() ad_cent_atk13 =[ $attack9, ad_cent_atk14 ] {ad_ai_face();};
	QCPP_STATE(16.0f, G->ad_cent_atk14);
	QCPP_CALL(551287, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:116
void ad_cent_atk14 ()
{
	QCPP_ENTERF(13138, 2);
	// void() ad_cent_atk14 =[ $attack10, ad_cent_run1 ] {ad_ai_face();ad_SUB_CheckRefire (ad_cent_atk1);};
	QCPP_STATE(17.0f, G->ad_cent_run1);
	QCPP_CALL(551290, 0, qct::ad_ai_face);
	I(OFS_PARM0) = G->ad_cent_atk1;
	QCPP_CALL(551292, 1, qct::ad_SUB_CheckRefire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:119
void ad_cent_paina1 ()
{
	QCPP_ENTERF(13139, 2);
	// void() ad_cent_paina1 =[ $paina1, ad_cent_paina2 ] {};
	QCPP_STATE(43.0f, G->ad_cent_paina2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:120
void ad_cent_paina2 ()
{
	QCPP_ENTERF(13140, 2);
	// void() ad_cent_paina2 =[ $paina2, ad_cent_paina3 ] {};
	QCPP_STATE(44.0f, G->ad_cent_paina3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:121
void ad_cent_paina3 ()
{
	QCPP_ENTERF(13141, 2);
	// void() ad_cent_paina3 =[ $paina3, ad_cent_paina4 ] {};
	QCPP_STATE(45.0f, G->ad_cent_paina4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:122
void ad_cent_paina4 ()
{
	QCPP_ENTERF(13142, 2);
	// void() ad_cent_paina4 =[ $paina4, ad_cent_run1 ] {};
	QCPP_STATE(46.0f, G->ad_cent_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:125
void ad_cent_painb1 ()
{
	QCPP_ENTERF(13143, 2);
	// void() ad_cent_painb1 =[ $painb1, ad_cent_painb2 ] {};
	QCPP_STATE(47.0f, G->ad_cent_painb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:126
void ad_cent_painb2 ()
{
	QCPP_ENTERF(13144, 2);
	// void() ad_cent_painb2 =[ $painb2, ad_cent_painb3 ] {};
	QCPP_STATE(48.0f, G->ad_cent_painb3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:127
void ad_cent_painb3 ()
{
	QCPP_ENTERF(13145, 2);
	// void() ad_cent_painb3 =[ $painb3, ad_cent_painb4 ] {};
	QCPP_STATE(49.0f, G->ad_cent_painb4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:128
void ad_cent_painb4 ()
{
	QCPP_ENTERF(13146, 2);
	// void() ad_cent_painb4 =[ $painb4, ad_cent_painb5 ] {};
	QCPP_STATE(50.0f, G->ad_cent_painb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:129
void ad_cent_painb5 ()
{
	QCPP_ENTERF(13147, 2);
	// void() ad_cent_painb5 =[ $painb5, ad_cent_run1 ] {};
	QCPP_STATE(51.0f, G->ad_cent_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:132
void ad_cent_painc1 ()
{
	QCPP_ENTERF(13148, 2);
	// void() ad_cent_painc1 =[ $painc1, ad_cent_painc2 ] {};
	QCPP_STATE(52.0f, G->ad_cent_painc2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:133
void ad_cent_painc2 ()
{
	QCPP_ENTERF(13149, 2);
	// void() ad_cent_painc2 =[ $painc2, ad_cent_painc3 ] {};
	QCPP_STATE(53.0f, G->ad_cent_painc3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:134
void ad_cent_painc3 ()
{
	QCPP_ENTERF(13150, 2);
	// void() ad_cent_painc3 =[ $painc3, ad_cent_painc4 ] {};
	QCPP_STATE(54.0f, G->ad_cent_painc4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:135
void ad_cent_painc4 ()
{
	QCPP_ENTERF(13151, 2);
	// void() ad_cent_painc4 =[ $painc4, ad_cent_painc5 ] {};
	QCPP_STATE(55.0f, G->ad_cent_painc5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:136
void ad_cent_painc5 ()
{
	QCPP_ENTERF(13152, 2);
	// void() ad_cent_painc5 =[ $painc5, ad_cent_painc6 ] {};
	QCPP_STATE(56.0f, G->ad_cent_painc6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:137
void ad_cent_painc6 ()
{
	QCPP_ENTERF(13153, 2);
	// void() ad_cent_painc6 =[ $painc6, ad_cent_painc7 ] {};
	QCPP_STATE(57.0f, G->ad_cent_painc7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:138
void ad_cent_painc7 ()
{
	QCPP_ENTERF(13154, 2);
	// void() ad_cent_painc7 =[ $painc7, ad_cent_painc8 ] {};
	QCPP_STATE(58.0f, G->ad_cent_painc8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:139
void ad_cent_painc8 ()
{
	QCPP_ENTERF(13155, 2);
	// void() ad_cent_painc8 =[ $painc8, ad_cent_run1 ] {};
	QCPP_STATE(59.0f, G->ad_cent_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:142
void ad_cent_paind1 ()
{
	QCPP_ENTERF(13156, 2);
	// void() ad_cent_paind1 =[ $paind1, ad_cent_paind2 ] {};
	QCPP_STATE(60.0f, G->ad_cent_paind2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:143
void ad_cent_paind2 ()
{
	QCPP_ENTERF(13157, 2);
	// void() ad_cent_paind2 =[ $paind2, ad_cent_paind3 ] {};
	QCPP_STATE(61.0f, G->ad_cent_paind3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:144
void ad_cent_paind3 ()
{
	QCPP_ENTERF(13158, 2);
	// void() ad_cent_paind3 =[ $paind3, ad_cent_paind4 ] {};
	QCPP_STATE(62.0f, G->ad_cent_paind4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:145
void ad_cent_paind4 ()
{
	QCPP_ENTERF(13159, 3);
	// void() ad_cent_paind4 =[ $paind4, ad_cent_paind5 ] {ad_ai_painforward(2);};
	QCPP_STATE(63.0f, G->ad_cent_paind5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(551336, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:146
void ad_cent_paind5 ()
{
	QCPP_ENTERF(13160, 3);
	// void() ad_cent_paind5 =[ $paind5, ad_cent_paind6 ] {ad_ai_painforward(1);};
	QCPP_STATE(64.0f, G->ad_cent_paind6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(551340, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:147
void ad_cent_paind6 ()
{
	QCPP_ENTERF(13161, 2);
	// void() ad_cent_paind6 =[ $paind6, ad_cent_paind7 ] {};
	QCPP_STATE(65.0f, G->ad_cent_paind7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:148
void ad_cent_paind7 ()
{
	QCPP_ENTERF(13162, 2);
	// void() ad_cent_paind7 =[ $paind7, ad_cent_paind8 ] {};
	QCPP_STATE(66.0f, G->ad_cent_paind8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:149
void ad_cent_paind8 ()
{
	QCPP_ENTERF(13163, 2);
	// void() ad_cent_paind8 =[ $paind8, ad_cent_paind9 ] {};
	QCPP_STATE(67.0f, G->ad_cent_paind9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:150
void ad_cent_paind9 ()
{
	QCPP_ENTERF(13164, 2);
	// void() ad_cent_paind9 =[ $paind9, ad_cent_paind10 ] {};
	QCPP_STATE(68.0f, G->ad_cent_paind10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:151
void ad_cent_paind10 ()
{
	QCPP_ENTERF(13165, 2);
	// void() ad_cent_paind10=[ $paind10, ad_cent_paind11 ] {};
	QCPP_STATE(69.0f, G->ad_cent_paind11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:152
void ad_cent_paind11 ()
{
	QCPP_ENTERF(13166, 3);
	// void() ad_cent_paind11=[ $paind11, ad_cent_paind12 ] {ad_ai_painforward(1);};
	QCPP_STATE(70.0f, G->ad_cent_paind12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(551354, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:153
void ad_cent_paind12 ()
{
	QCPP_ENTERF(13167, 3);
	// void() ad_cent_paind12=[ $paind12, ad_cent_paind13 ] {ad_ai_painforward(1);};
	QCPP_STATE(71.0f, G->ad_cent_paind13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(551358, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:154
void ad_cent_paind13 ()
{
	QCPP_ENTERF(13168, 3);
	// void() ad_cent_paind13=[ $paind13, ad_cent_paind14 ] {ad_ai_painforward(1);};
	QCPP_STATE(72.0f, G->ad_cent_paind14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(551362, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:155
void ad_cent_paind14 ()
{
	QCPP_ENTERF(13169, 2);
	// void() ad_cent_paind14=[ $paind14, ad_cent_paind15 ] {};
	QCPP_STATE(73.0f, G->ad_cent_paind15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:156
void ad_cent_paind15 ()
{
	QCPP_ENTERF(13170, 2);
	// void() ad_cent_paind15=[ $paind15, ad_cent_paind16 ] {};
	QCPP_STATE(74.0f, G->ad_cent_paind16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:157
void ad_cent_paind16 ()
{
	QCPP_ENTERF(13171, 3);
	// void() ad_cent_paind16=[ $paind16, ad_cent_paind17 ] {ad_ai_pain(1);};
	QCPP_STATE(75.0f, G->ad_cent_paind17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(551370, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:158
void ad_cent_paind17 ()
{
	QCPP_ENTERF(13172, 3);
	// void() ad_cent_paind17=[ $paind17, ad_cent_paind18 ] {ad_ai_pain(1);};
	QCPP_STATE(76.0f, G->ad_cent_paind18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(551374, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:159
void ad_cent_paind18 ()
{
	QCPP_ENTERF(13173, 2);
	// void() ad_cent_paind18=[ $paind18, ad_cent_paind19 ] {};
	QCPP_STATE(77.0f, G->ad_cent_paind19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:160
void ad_cent_paind19 ()
{
	QCPP_ENTERF(13174, 2);
	// void() ad_cent_paind19=[ $paind19, ad_cent_run1  ] {};
	QCPP_STATE(78.0f, G->ad_cent_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:164
void ad_cent_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(13175, 3);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// self.lip = random ();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::lip, 551387, F(OFS_RETURN));
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (E(G->self)->lip < 0.5f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound2)), 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		}
		if (E(G->self)->ad_pain_check == 1.0f || E(G->self)->ad_pain_check == 2.0f)
		{
			// if (self.lip < 0.3) ad_cent_paina1 ();
			if (E(G->self)->lip < 0.300000012f)
			{
				qc::ad_cent_paina1();
				// };
				QCPP_LEAVE(); return;
			}
			// else if (self.lip < 0.6) ad_cent_painb1 ();
			if (E(G->self)->lip < 0.600000024f)
			{
				qc::ad_cent_painb1();
				// };
				QCPP_LEAVE(); return;
			}
			// else ad_cent_painc1 ();
			qc::ad_cent_painc1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:187
void ad_cent_crash ()
{
	QCPP_ENTERF(13176, 3);
	float t0;
	glm::vec3 v0;
	// if (self.state) {
	if (E(G->self)->state != 0.0f)
	{
		// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 50.0f, 150.0f);
			// else {
			// self.oldorigin = self.origin + ad_vecrand(0,32,ad_TRUE);
		}
		else
		{
			v0 = E(G->self)->origin;
			v0 = v0 + qc::ad_vecrand(0.0f, 32.0f, G->TRUE_);
			QSETV3(G->self, fld::oldorigin, 551442, v0);
			// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.oldorigin, "");
			qc::ad_SpawnExplosion(G->IID_EARTHQUAKE_, E(G->self)->oldorigin, QSTR(53425, ""));
			// if (self.flags & ad_FL_ONGROUND) {
		}
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);
			qc::sound(G->self, G->TRUE_, G->ad_GIB_SOUND_WOOD, 1.0f, G->TRUE_);
			// self.state = ad_FALSE;
			QSETF(G->self, fld::state, 551458, 0.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:204
void ad_cent_die1 ()
{
	QCPP_ENTERF(13177, 2);
	// void() ad_cent_die1 =[ $death1, ad_cent_die2 ] {ad_cent_crash();};
	QCPP_STATE(18.0f, G->ad_cent_die2);
	QCPP_CALL(551462, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:205
void ad_cent_die2 ()
{
	QCPP_ENTERF(13178, 2);
	// void() ad_cent_die2 =[ $death2, ad_cent_die3 ] {ad_monster_check_gib();ad_cent_crash();};
	QCPP_STATE(19.0f, G->ad_cent_die3);
	QCPP_CALL(551465, 0, qct::ad_monster_check_gib);
	QCPP_CALL(551466, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:206
void ad_cent_die3 ()
{
	QCPP_ENTERF(13179, 2);
	// void() ad_cent_die3 =[ $death3, ad_cent_die4 ] {ad_monster_check_gib();
	QCPP_STATE(20.0f, G->ad_cent_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();ad_cent_crash();};
	QSETF(G->self, fld::solid, 551470, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	qc::ad_cent_crash();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:208
void ad_cent_die4 ()
{
	QCPP_ENTERF(13180, 2);
	// void() ad_cent_die4 =[ $death4, ad_cent_die5 ] {ad_cent_crash();};
	QCPP_STATE(21.0f, G->ad_cent_die5);
	QCPP_CALL(551478, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:209
void ad_cent_die5 ()
{
	QCPP_ENTERF(13181, 2);
	// void() ad_cent_die5 =[ $death5, ad_cent_die6 ] {ad_cent_crash();};
	QCPP_STATE(22.0f, G->ad_cent_die6);
	QCPP_CALL(551481, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:210
void ad_cent_die6 ()
{
	QCPP_ENTERF(13182, 2);
	// void() ad_cent_die6 =[ $death6, ad_cent_die7 ] {ad_cent_crash();};
	QCPP_STATE(23.0f, G->ad_cent_die7);
	QCPP_CALL(551484, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:211
void ad_cent_die7 ()
{
	QCPP_ENTERF(13183, 2);
	// void() ad_cent_die7 =[ $death7, ad_cent_die8 ] {ad_cent_crash();};
	QCPP_STATE(24.0f, G->ad_cent_die8);
	QCPP_CALL(551487, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:212
void ad_cent_die8 ()
{
	QCPP_ENTERF(13184, 2);
	// void() ad_cent_die8 =[ $death8, ad_cent_die9 ] {ad_cent_crash();};
	QCPP_STATE(25.0f, G->ad_cent_die9);
	QCPP_CALL(551490, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:213
void ad_cent_die9 ()
{
	QCPP_ENTERF(13185, 2);
	// void() ad_cent_die9 =[ $death9, ad_cent_die10 ] {ad_cent_crash();};
	QCPP_STATE(26.0f, G->ad_cent_die10);
	QCPP_CALL(551493, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:214
void ad_cent_die10 ()
{
	QCPP_ENTERF(13186, 2);
	// void() ad_cent_die10 =[ $death10, ad_cent_die11 ] {ad_cent_crash();};
	QCPP_STATE(27.0f, G->ad_cent_die11);
	QCPP_CALL(551496, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:215
void ad_cent_die11 ()
{
	QCPP_ENTERF(13187, 2);
	// void() ad_cent_die11 =[ $death11, ad_cent_die12 ] {ad_cent_crash();};
	QCPP_STATE(28.0f, G->ad_cent_die12);
	QCPP_CALL(551499, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:216
void ad_cent_die12 ()
{
	QCPP_ENTERF(13188, 2);
	// void() ad_cent_die12 =[ $death12, ad_cent_die13 ] {ad_cent_crash();};
	QCPP_STATE(29.0f, G->ad_cent_die13);
	QCPP_CALL(551502, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:217
void ad_cent_die13 ()
{
	QCPP_ENTERF(13189, 2);
	// void() ad_cent_die13 =[ $death13, ad_cent_die14 ] {ad_monster_death_postcheck();ad_cent_crash();};
	QCPP_STATE(30.0f, G->ad_cent_die14);
	QCPP_CALL(551505, 0, qct::ad_monster_death_postcheck);
	QCPP_CALL(551506, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:218
void ad_cent_die14 ()
{
	QCPP_ENTERF(13190, 2);
	// void() ad_cent_die14 =[ $death14, ad_cent_die14 ] {ad_monster_deadbody_check();};
	QCPP_STATE(31.0f, G->ad_cent_die14);
	QCPP_CALL(551509, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:221
void ad_cent_fdie1 ()
{
	QCPP_ENTERF(13191, 2);
	// void() ad_cent_fdie1 =[ $fdeath1, ad_cent_fdie2 ] {ad_cent_crash();};
	QCPP_STATE(32.0f, G->ad_cent_fdie2);
	QCPP_CALL(551512, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:222
void ad_cent_fdie2 ()
{
	QCPP_ENTERF(13192, 2);
	// void() ad_cent_fdie2 =[ $fdeath2, ad_cent_fdie3 ] {ad_monster_check_gib();ad_cent_crash();};
	QCPP_STATE(33.0f, G->ad_cent_fdie3);
	QCPP_CALL(551515, 0, qct::ad_monster_check_gib);
	QCPP_CALL(551516, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:223
void ad_cent_fdie3 ()
{
	QCPP_ENTERF(13193, 2);
	// void() ad_cent_fdie3 =[ $fdeath3, ad_cent_fdie4 ] {ad_monster_check_gib();
	QCPP_STATE(34.0f, G->ad_cent_fdie4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();ad_cent_crash();};
	QSETF(G->self, fld::solid, 551520, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	qc::ad_cent_crash();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:225
void ad_cent_fdie4 ()
{
	QCPP_ENTERF(13194, 2);
	// void() ad_cent_fdie4 =[ $fdeath4, ad_cent_fdie5 ] {ad_cent_crash();};
	QCPP_STATE(35.0f, G->ad_cent_fdie5);
	QCPP_CALL(551528, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:226
void ad_cent_fdie5 ()
{
	QCPP_ENTERF(13195, 2);
	// void() ad_cent_fdie5 =[ $fdeath5, ad_cent_fdie6 ] {ad_cent_crash();};
	QCPP_STATE(36.0f, G->ad_cent_fdie6);
	QCPP_CALL(551531, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:227
void ad_cent_fdie6 ()
{
	QCPP_ENTERF(13196, 2);
	// void() ad_cent_fdie6 =[ $fdeath6, ad_cent_fdie7 ] {ad_cent_crash();};
	QCPP_STATE(37.0f, G->ad_cent_fdie7);
	QCPP_CALL(551534, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:228
void ad_cent_fdie7 ()
{
	QCPP_ENTERF(13197, 2);
	// void() ad_cent_fdie7 =[ $fdeath7, ad_cent_fdie8 ] {ad_cent_crash();};
	QCPP_STATE(38.0f, G->ad_cent_fdie8);
	QCPP_CALL(551537, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:229
void ad_cent_fdie8 ()
{
	QCPP_ENTERF(13198, 2);
	// void() ad_cent_fdie8 =[ $fdeath8, ad_cent_fdie9 ] {ad_cent_crash();};
	QCPP_STATE(39.0f, G->ad_cent_fdie9);
	QCPP_CALL(551540, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:230
void ad_cent_fdie9 ()
{
	QCPP_ENTERF(13199, 2);
	// void() ad_cent_fdie9 =[ $fdeath9, ad_cent_fdie10 ] {ad_cent_crash();};
	QCPP_STATE(40.0f, G->ad_cent_fdie10);
	QCPP_CALL(551543, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:231
void ad_cent_fdie10 ()
{
	QCPP_ENTERF(13200, 2);
	// void() ad_cent_fdie10 =[ $fdeath10, ad_cent_fdie11 ] {ad_monster_death_postcheck();ad_cent_crash();};
	QCPP_STATE(41.0f, G->ad_cent_fdie11);
	QCPP_CALL(551546, 0, qct::ad_monster_death_postcheck);
	QCPP_CALL(551547, 0, qct::ad_cent_crash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:232
void ad_cent_fdie11 ()
{
	QCPP_ENTERF(13201, 2);
	// void() ad_cent_fdie11 =[ $fdeath11, ad_cent_fdie11 ] {ad_monster_deadbody_check();};
	QCPP_STATE(42.0f, G->ad_cent_fdie11);
	QCPP_CALL(551550, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:236
void ad_cent_die ()
{
	QCPP_ENTERF(13202, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// sound(self, ad_CHAN_ITEM, ad_SOUND_EMPTY, 1, ad_ATTN_IDLE);
	qc::sound(G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_EMPTY, 1.0f, G->VR_ATT_DAGGER_);
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// self.state = ad_TRUE;
		QSETF(G->self, fld::state, 551561, G->TRUE_);
		// sound (self, ad_CHAN_VOICE, "enforcer/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55588, "enforcer/death1.wav"), 1.0f, G->TRUE_);
		// self.velocity_x = -200 + 400*random();
		t0 = 400.0f * qbi::random();
		QSETF(G->self, fld::velocity_x, 551572, -200.0f + t0);
		// self.velocity_y = -200 + 400*random();
		t0 = 400.0f * qbi::random();
		QSETF(G->self, fld::velocity_y, 551577, -200.0f + t0);
		// self.velocity_z = 100 + 100*random();
		t0 = 100.0f * qbi::random();
		QSETF(G->self, fld::velocity_z, 551582, 100.0f + t0);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 551588, t0);
		// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, G->ad_SOUND_REXP3);
		// if (random() > 0.5) ad_cent_die1 ();
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_cent_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_cent_fdie1 ();
		qc::ad_cent_fdie1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_centurion.qc:263
void ad_monster_centurion ()
{
	QCPP_ENTERF(13203, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_centurion.mdl";
	QSETI(G->self, fld::mdl, 551605, QSTR(68883, "progs/mon_centurion.mdl"));
	// self.ad_headmdl = "progs/h_centurion.mdl";
	QSETI(G->self, fld::ad_headmdl, 551607, QSTR(68884, "progs/h_centurion.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_PLASMA);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMA);
	// precache_sound ("enforcer/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55588, "enforcer/death1.wav"));
	// self.ad_pain_sound = "enforcer/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 551617, QSTR(55592, "enforcer/pain1.wav"));
	// self.ad_pain_sound2 = "enforcer/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 551619, QSTR(55593, "enforcer/pain2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// self.ad_idle_sound = "enforcer/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 551625, QSTR(55591, "enforcer/idle1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_sight_sound = "enforcer/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 551629, QSTR(53647, "enforcer/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound ("enforcer/sight2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53648, "enforcer/sight2.wav"));
	// precache_sound ("enforcer/sight3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53649, "enforcer/sight3.wav"));
	// precache_sound ("enforcer/sight4.wav");
	QBUILTIN(qb::precache_sound, QSTR(53650, "enforcer/sight4.wav"));
	// precache_sound ("enforcer/elim_pg_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(68759, "enforcer/elim_pg_load.wav"));
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_FIRE);
	// precache_sound (ad_SOUND_PLASMA_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_HIT);
	// precache_sound ("enforcer/cent_hover.wav");
	QBUILTIN(qb::precache_sound, QSTR(68882, "enforcer/cent_hover.wav"));
	// precache_sound (ad_GIB_SOUND_WOOD);
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_WOOD);
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 551653, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_PLASMAGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMAGRN);
	}
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 551657, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 551659, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 551664, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 120;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 551669, 120.0f);
	}
	// self.ad_gibhealth = -35;
	QSETF(G->self, fld::ad_gibhealth, 551671, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 551673, 0.0f);
	// self.yaw_speed = 35;    // Can turn really fast
	QSETF(G->self, fld::yaw_speed, 551675, 35.0f);
	// self.ad_pain_flinch = 60;    // high pain tolerance
	QSETF(G->self, fld::ad_pain_flinch, 551677, 60.0f);
	// self.ad_pain_longanim = ad_FALSE;   // Not using D pain, too slow
	QSETF(G->self, fld::ad_pain_longanim, 551679, 0.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Silent feet
	QSETF(G->self, fld::ad_steptype, 551681, G->MOVETYPE_BOUNCE_);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (E(G->self)->height < 1.0f)
	{
		QSETF(G->self, fld::height, 551686, G->VR_HANDGUARD_MAIN_);
	}
	// if (!self.ad_exactskin) self.ad_randomskin = 6;
	if (!QI(E(G->self)->ad_exactskin))
	{
		QSETF(G->self, fld::ad_randomskin, 551690, 6.0f);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (E(G->self)->ammo_cells < 0.0f)
	{
		QSETF(G->self, fld::ammo_cells, 551695, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 3;
	}
	else if (E(G->self)->ammo_cells == 0.0f)
	{
		QSETF(G->self, fld::ammo_cells, 551701, 3.0f);
	}
	// self.ad_attack_offset = '28 8.5 24';
	QSETV3(G->self, fld::ad_attack_offset, 551703, glm::vec3(28.0f, 8.5f, 24.0f));
	// self.ad_deathstring = " was vaporized by a Centurion\n";
	QSETI(G->self, fld::ad_deathstring, 551705, QSTR(68888, " was vaporized by a Centurion\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 551707, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 551709, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 551711, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 551713, 0.0f);
	// self.ad_th_checkattack = ad_CenturionCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 551715, G->ad_CenturionCheckAttack);
	// self.ad_th_stand = ad_cent_stand1;
	QSETI(G->self, fld::ad_th_stand, 551717, G->ad_cent_stand1);
	// self.ad_th_walk = ad_cent_walk1;
	QSETI(G->self, fld::ad_th_walk, 551719, G->ad_cent_walk1);
	// self.ad_th_run = ad_cent_run1;
	QSETI(G->self, fld::ad_th_run, 551721, G->ad_cent_run1);
	// self.ad_th_pain = ad_cent_pain;
	QSETI(G->self, fld::ad_th_pain, 551723, G->ad_cent_pain);
	// self.ad_th_die = ad_cent_die;
	QSETI(G->self, fld::ad_th_die, 551725, G->ad_cent_die);
	// self.ad_th_missile = ad_cent_atk1;
	QSETI(G->self, fld::ad_th_missile, 551727, G->ad_cent_atk1);
	// self.ad_classtype = ad_CT_MONCENTURION;
	QSETF(G->self, fld::ad_classtype, 551729, G->ad_CT_MONCENTURION);
	// self.ad_classgroup = ad_CG_ENFORCER;
	QSETF(G->self, fld::ad_classgroup, 551731, G->ad_CG_ENFORCER);
	// self.ad_classmove = ad_MON_MOVEFLY;
	QSETF(G->self, fld::ad_classmove, 551733, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_centurionhover ()
{
	float *const qg = qcvm->globals;
	qc::ad_centurionhover ();
	QCPP_DONEG();
}
void ad_cent_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand1 ();
	QCPP_DONEG();
}
void ad_cent_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand2 ();
	QCPP_DONEG();
}
void ad_cent_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand3 ();
	QCPP_DONEG();
}
void ad_cent_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand4 ();
	QCPP_DONEG();
}
void ad_cent_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand5 ();
	QCPP_DONEG();
}
void ad_cent_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand6 ();
	QCPP_DONEG();
}
void ad_cent_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand7 ();
	QCPP_DONEG();
}
void ad_cent_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand8 ();
	QCPP_DONEG();
}
void ad_cent_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk1 ();
	QCPP_DONEG();
}
void ad_cent_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk2 ();
	QCPP_DONEG();
}
void ad_cent_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk3 ();
	QCPP_DONEG();
}
void ad_cent_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk4 ();
	QCPP_DONEG();
}
void ad_cent_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk5 ();
	QCPP_DONEG();
}
void ad_cent_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk6 ();
	QCPP_DONEG();
}
void ad_cent_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk7 ();
	QCPP_DONEG();
}
void ad_cent_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk8 ();
	QCPP_DONEG();
}
void ad_cent_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run1 ();
	QCPP_DONEG();
}
void ad_cent_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run2 ();
	QCPP_DONEG();
}
void ad_cent_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run3 ();
	QCPP_DONEG();
}
void ad_cent_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run4 ();
	QCPP_DONEG();
}
void ad_cent_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run5 ();
	QCPP_DONEG();
}
void ad_cent_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run6 ();
	QCPP_DONEG();
}
void ad_cent_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run7 ();
	QCPP_DONEG();
}
void ad_cent_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run8 ();
	QCPP_DONEG();
}
void ad_cent_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fire ();
	QCPP_DONEG();
}
void ad_cent_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk1 ();
	QCPP_DONEG();
}
void ad_cent_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk2 ();
	QCPP_DONEG();
}
void ad_cent_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk3 ();
	QCPP_DONEG();
}
void ad_cent_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk4 ();
	QCPP_DONEG();
}
void ad_cent_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk5 ();
	QCPP_DONEG();
}
void ad_cent_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk6 ();
	QCPP_DONEG();
}
void ad_cent_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk7 ();
	QCPP_DONEG();
}
void ad_cent_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk8 ();
	QCPP_DONEG();
}
void ad_cent_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk9 ();
	QCPP_DONEG();
}
void ad_cent_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk10 ();
	QCPP_DONEG();
}
void ad_cent_atk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk11 ();
	QCPP_DONEG();
}
void ad_cent_atk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk12 ();
	QCPP_DONEG();
}
void ad_cent_atk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk13 ();
	QCPP_DONEG();
}
void ad_cent_atk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk14 ();
	QCPP_DONEG();
}
void ad_cent_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paina1 ();
	QCPP_DONEG();
}
void ad_cent_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paina2 ();
	QCPP_DONEG();
}
void ad_cent_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paina3 ();
	QCPP_DONEG();
}
void ad_cent_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paina4 ();
	QCPP_DONEG();
}
void ad_cent_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painb1 ();
	QCPP_DONEG();
}
void ad_cent_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painb2 ();
	QCPP_DONEG();
}
void ad_cent_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painb3 ();
	QCPP_DONEG();
}
void ad_cent_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painb4 ();
	QCPP_DONEG();
}
void ad_cent_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painb5 ();
	QCPP_DONEG();
}
void ad_cent_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc1 ();
	QCPP_DONEG();
}
void ad_cent_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc2 ();
	QCPP_DONEG();
}
void ad_cent_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc3 ();
	QCPP_DONEG();
}
void ad_cent_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc4 ();
	QCPP_DONEG();
}
void ad_cent_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc5 ();
	QCPP_DONEG();
}
void ad_cent_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc6 ();
	QCPP_DONEG();
}
void ad_cent_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc7 ();
	QCPP_DONEG();
}
void ad_cent_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc8 ();
	QCPP_DONEG();
}
void ad_cent_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind1 ();
	QCPP_DONEG();
}
void ad_cent_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind2 ();
	QCPP_DONEG();
}
void ad_cent_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind3 ();
	QCPP_DONEG();
}
void ad_cent_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind4 ();
	QCPP_DONEG();
}
void ad_cent_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind5 ();
	QCPP_DONEG();
}
void ad_cent_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind6 ();
	QCPP_DONEG();
}
void ad_cent_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind7 ();
	QCPP_DONEG();
}
void ad_cent_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind8 ();
	QCPP_DONEG();
}
void ad_cent_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind9 ();
	QCPP_DONEG();
}
void ad_cent_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind10 ();
	QCPP_DONEG();
}
void ad_cent_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind11 ();
	QCPP_DONEG();
}
void ad_cent_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind12 ();
	QCPP_DONEG();
}
void ad_cent_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind13 ();
	QCPP_DONEG();
}
void ad_cent_paind14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind14 ();
	QCPP_DONEG();
}
void ad_cent_paind15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind15 ();
	QCPP_DONEG();
}
void ad_cent_paind16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind16 ();
	QCPP_DONEG();
}
void ad_cent_paind17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind17 ();
	QCPP_DONEG();
}
void ad_cent_paind18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind18 ();
	QCPP_DONEG();
}
void ad_cent_paind19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind19 ();
	QCPP_DONEG();
}
void ad_cent_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_cent_crash ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_crash ();
	QCPP_DONEG();
}
void ad_cent_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die1 ();
	QCPP_DONEG();
}
void ad_cent_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die2 ();
	QCPP_DONEG();
}
void ad_cent_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die3 ();
	QCPP_DONEG();
}
void ad_cent_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die4 ();
	QCPP_DONEG();
}
void ad_cent_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die5 ();
	QCPP_DONEG();
}
void ad_cent_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die6 ();
	QCPP_DONEG();
}
void ad_cent_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die7 ();
	QCPP_DONEG();
}
void ad_cent_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die8 ();
	QCPP_DONEG();
}
void ad_cent_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die9 ();
	QCPP_DONEG();
}
void ad_cent_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die10 ();
	QCPP_DONEG();
}
void ad_cent_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die11 ();
	QCPP_DONEG();
}
void ad_cent_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die12 ();
	QCPP_DONEG();
}
void ad_cent_die13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die13 ();
	QCPP_DONEG();
}
void ad_cent_die14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die14 ();
	QCPP_DONEG();
}
void ad_cent_fdie1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie1 ();
	QCPP_DONEG();
}
void ad_cent_fdie2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie2 ();
	QCPP_DONEG();
}
void ad_cent_fdie3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie3 ();
	QCPP_DONEG();
}
void ad_cent_fdie4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie4 ();
	QCPP_DONEG();
}
void ad_cent_fdie5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie5 ();
	QCPP_DONEG();
}
void ad_cent_fdie6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie6 ();
	QCPP_DONEG();
}
void ad_cent_fdie7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie7 ();
	QCPP_DONEG();
}
void ad_cent_fdie8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie8 ();
	QCPP_DONEG();
}
void ad_cent_fdie9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie9 ();
	QCPP_DONEG();
}
void ad_cent_fdie10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie10 ();
	QCPP_DONEG();
}
void ad_cent_fdie11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie11 ();
	QCPP_DONEG();
}
void ad_cent_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die ();
	QCPP_DONEG();
}
void ad_monster_centurion ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_centurion ();
	QCPP_DONEG();
}
} // namespace qct
