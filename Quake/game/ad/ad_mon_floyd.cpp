// ad_mon_floyd.cpp -- the game code of QuakeC's ad/ad_mon_floyd.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_floyd.h"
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
constexpr int frame = 30;
constexpr int ad_walkframe = 3033;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_meleeattack = 3453;
constexpr int ad_pain_finished = 3035;
constexpr int lip = 528;
constexpr int max_health = 79;
constexpr int health = 48;
constexpr int ad_gibtype = 3819;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int skin = 31;
constexpr int enemy = 75;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_idle_sound = 3507;
constexpr int ad_death_sound = 3497;
constexpr int ad_death_sound2 = 3498;
constexpr int ad_pain_sound = 3495;
constexpr int ad_sight_sound = 3512;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_steptype = 3559;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_death_dmg = 3499;
constexpr int ad_blockudeath = 3820;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_attack_offset = 3428;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_die = 3029;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int angles_y = 20;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_think1 = 3067;
constexpr int ad_exactskin = 3383;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_floyd.qc:40
void ad_floyd_sleep ()
{
	QCPP_ENTERF(15323, 2);
	// void () ad_floyd_sleep = [$idle1, ad_floyd_sleep] {};
	QCPP_STATE(1.0f, G->ad_floyd_sleep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:44
void ad_floyd_standframe ()
{
	QCPP_ENTERF(15324, 3);
	// if (self.health < 0) return;
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.frame = $idle1;
	QSETF(G->self, fld::frame, 564998, 1.0f);
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 565006, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 9) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 9.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 565011, 0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 565014, G->time + 0.100000001f);
	// self.think = ad_floyd_standframe;
	QSETI(G->self, fld::think, 565016, G->ad_floyd_standframe);
	// ad_ai_stand();
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:64
void ad_floyd_stand1 ()
{
	QCPP_ENTERF(15325, 4);
	// void() ad_floyd_stand1 =[ $idle1, ad_floyd_stand1 ] {
	QCPP_STATE(1.0f, G->ad_floyd_stand1);
	// self.ad_walkframe = 0; ad_floyd_standframe();
	QSETF(G->self, fld::ad_walkframe, 565021, 0.0f);
	qc::ad_floyd_standframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:70
void ad_floyd_walkframe ()
{
	QCPP_ENTERF(15326, 3);
	// if (self.health < 0) return;
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.frame = $walk1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 565031, 2.0f + E(G->self)->ad_walkframe);
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	switch (qcpp_case(E(G->self)->ad_walkframe))
	{
	case 0:
		qc::ad_monster_idle_sound();
		// else if (self.ad_walkframe == 3) ad_monster_footstep(ad_FALSE);
		break;
	case 3:
		qc::ad_monster_footstep(G->cVR_OffHand);
		// else if (self.ad_walkframe == 11) ad_monster_footstep(ad_FALSE);
		break;
	case 11:
		qc::ad_monster_footstep(G->cVR_OffHand);
		break;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 565051, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 15) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 15.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 565056, 0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 565059, G->time + 0.100000001f);
	// self.think = ad_floyd_walkframe;
	QSETI(G->self, fld::think, 565061, G->ad_floyd_walkframe);
	// ad_ai_walk(1.875);
	qc::ad_ai_walk(1.875f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:92
void ad_floyd_walk1 ()
{
	QCPP_ENTERF(15327, 4);
	// void() ad_floyd_walk1 =[ $walk1, ad_floyd_walk1 ] {
	QCPP_STATE(2.0f, G->ad_floyd_walk1);
	// self.ad_walkframe = 0; ad_floyd_walkframe();
	QSETF(G->self, fld::ad_walkframe, 565067, 0.0f);
	qc::ad_floyd_walkframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:98
void ad_floyd_runframe ()
{
	QCPP_ENTERF(15328, 3);
	// if (self.health < 0) return;
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.frame = $run1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 565077, 18.0f + E(G->self)->ad_walkframe);
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	switch (qcpp_case(E(G->self)->ad_walkframe))
	{
	case 0:
		qc::ad_monster_idle_sound();
		// else if (self.ad_walkframe == 1) ad_monster_footstep(ad_FALSE);
		break;
	case 1:
		qc::ad_monster_footstep(G->cVR_OffHand);
		// else if (self.ad_walkframe == 5) ad_monster_footstep(ad_FALSE);
		break;
	case 5:
		qc::ad_monster_footstep(G->cVR_OffHand);
		break;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 565097, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 7) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 7.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 565102, 0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 565105, G->time + 0.100000001f);
	// self.think = ad_floyd_runframe;
	QSETI(G->self, fld::think, 565107, G->ad_floyd_runframe);
	// ad_ai_run(3.75);
	qc::ad_ai_run(3.75f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:120
void ad_floyd_run1 ()
{
	QCPP_ENTERF(15329, 4);
	// void() ad_floyd_run1 =[ $run1, ad_floyd_run1 ] {
	QCPP_STATE(18.0f, G->ad_floyd_run1);
	// self.ad_walkframe = 0; ad_floyd_runframe();
	QSETF(G->self, fld::ad_walkframe, 565113, 0.0f);
	qc::ad_floyd_runframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:123
void ad_floyd_run5 ()
{
	QCPP_ENTERF(15330, 4);
	// void() ad_floyd_run5 =[ $run5, ad_floyd_run5 ] {
	QCPP_STATE(22.0f, G->ad_floyd_run5);
	// self.ad_walkframe = 4; ad_floyd_runframe();
	QSETF(G->self, fld::ad_walkframe, 565118, 4.0f);
	qc::ad_floyd_runframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:129
void ad_floyd_fire (float ad_muzzle)
{
	QCPP_ENTERF(15331, 2);
	glm::vec3 ad_org, ad_targ_org, ad_dir, ad_muzoff, v0;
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 565131, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_FLOYDBOLT + (ad_skill * ad_SPEED_FLOYDSKILL);
	QSETF(G->self, fld::ad_attack_speed, 565135, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// sound (self, ad_CHAN_WEAPON, "floyd/fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69030, "floyd/fire.wav"), 1.0f, G->TRUE_);
	// ad_muzoff = '0 0 0'; ad_muzoff_y = ad_muzzle;
	ad_muzoff = glm::vec3(0.0f, 0.0f, 0.0f);
	ad_muzoff.y = ad_muzzle;
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset + ad_muzoff);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset + ad_muzoff);
	// if (self.enemy.flags & ad_FL_CLIENT) ad_targ_org = self.enemy.origin - '0 0 20';
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		ad_targ_org = E(E(G->self)->enemy)->origin - glm::vec3(0.0f, 0.0f, 20.0f);
		// else ad_targ_org = self.enemy.origin - self.enemy.view_ofs;
	}
	else
	{
		v0 = E(E(G->self)->enemy)->origin;
		ad_targ_org = v0 - E(E(G->self)->enemy)->view_ofs;
		// ad_dir = normalize(ad_targ_org - self.origin);
	}
	ad_dir = qbi::normalize(ad_targ_org - E(G->self)->origin);
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONFLOYD, self.ad_attack_speed);
	qc::ad_launch_plasma(ad_org, ad_dir, G->ad_CT_MONFLOYD, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:154
void ad_floyd_ready1 ()
{
	QCPP_ENTERF(15332, 2);
	// void() ad_floyd_ready1 =[$run1, ad_floyd_ready2] {ad_ai_face();};
	QCPP_STATE(18.0f, G->ad_floyd_ready2);
	QCPP_CALL(565177, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:155
void ad_floyd_ready2 ()
{
	QCPP_ENTERF(15333, 2);
	// void() ad_floyd_ready2 =[$run2, ad_floyd_ready3] {ad_ai_face();};
	QCPP_STATE(19.0f, G->ad_floyd_ready3);
	QCPP_CALL(565180, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:156
void ad_floyd_ready3 ()
{
	QCPP_ENTERF(15334, 2);
	// void() ad_floyd_ready3 =[$run3, ad_floyd_ready4] {ad_ai_face();};
	QCPP_STATE(20.0f, G->ad_floyd_ready4);
	QCPP_CALL(565183, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:157
void ad_floyd_ready4 ()
{
	QCPP_ENTERF(15335, 2);
	float t0;
	// void() ad_floyd_ready4 =[$run4, ad_floyd_attack1] {
	QCPP_STATE(21.0f, G->ad_floyd_attack1);
	// ad_ai_face();
	qc::ad_ai_face();
	// if (ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0'))
	t0 = qc::ad_visblocked_wide(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f)) != 0.0f;
	if (QI(t0))
	{
		// self.think = ad_floyd_run5;
		QSETI(G->self, fld::think, 565193, G->ad_floyd_run5);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:163
void ad_floyd_attack1 ()
{
	QCPP_ENTERF(15336, 3);
	// void() ad_floyd_attack1 =[$attack1, ad_floyd_attack2] {ad_floyd_fire(6);};
	QCPP_STATE(26.0f, G->ad_floyd_attack2);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(565198, 1, qct::ad_floyd_fire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:164
void ad_floyd_attack2 ()
{
	QCPP_ENTERF(15337, 2);
	// void() ad_floyd_attack2 =[$attack2, ad_floyd_attack3] {ad_ai_face();};
	QCPP_STATE(27.0f, G->ad_floyd_attack3);
	QCPP_CALL(565201, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:165
void ad_floyd_attack3 ()
{
	QCPP_ENTERF(15338, 2);
	// void() ad_floyd_attack3 =[$attack3, ad_floyd_attack4] {ad_ai_face();};
	QCPP_STATE(28.0f, G->ad_floyd_attack4);
	QCPP_CALL(565204, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:166
void ad_floyd_attack4 ()
{
	QCPP_ENTERF(15339, 3);
	// void() ad_floyd_attack4 =[$attack4, ad_floyd_attack5] {ad_floyd_fire(0);};
	QCPP_STATE(29.0f, G->ad_floyd_attack5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(565208, 1, qct::ad_floyd_fire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:167
void ad_floyd_attack5 ()
{
	QCPP_ENTERF(15340, 2);
	// void() ad_floyd_attack5 =[$attack5, ad_floyd_attack6] {ad_ai_face();};
	QCPP_STATE(30.0f, G->ad_floyd_attack6);
	QCPP_CALL(565211, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:168
void ad_floyd_attack6 ()
{
	QCPP_ENTERF(15341, 2);
	// void() ad_floyd_attack6 =[$attack6, ad_floyd_attack7] {ad_ai_face();};
	QCPP_STATE(31.0f, G->ad_floyd_attack7);
	QCPP_CALL(565214, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:169
void ad_floyd_attack7 ()
{
	QCPP_ENTERF(15342, 3);
	// void() ad_floyd_attack7 =[$attack7, ad_floyd_attack8] {ad_floyd_fire(-6);};
	QCPP_STATE(32.0f, G->ad_floyd_attack8);
	F(OFS_PARM0) = -6.0f;
	QCPP_CALL(565218, 1, qct::ad_floyd_fire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:170
void ad_floyd_attack8 ()
{
	QCPP_ENTERF(15343, 2);
	// void() ad_floyd_attack8 =[$attack8, ad_floyd_attack9] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_floyd_attack9);
	QCPP_CALL(565221, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:171
void ad_floyd_attack9 ()
{
	QCPP_ENTERF(15344, 2);
	// void() ad_floyd_attack9 =[$attack9, ad_floyd_run1] {ad_ai_face();
	QCPP_STATE(34.0f, G->ad_floyd_run1);
	QCPP_CALL(565224, 0, qct::ad_ai_face);
	// ad_SUB_CheckRefire (ad_floyd_attack1);
	I(OFS_PARM0) = G->ad_floyd_attack1;
	QCPP_CALL(565226, 1, qct::ad_SUB_CheckRefire);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:178
void ad_floyd_paina1 ()
{
	QCPP_ENTERF(15345, 2);
	// void () ad_floyd_paina1 = [$paina1, ad_floyd_paina2] {};
	QCPP_STATE(35.0f, G->ad_floyd_paina2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:179
void ad_floyd_paina2 ()
{
	QCPP_ENTERF(15346, 2);
	// void () ad_floyd_paina2 = [$paina2, ad_floyd_paina3] {};
	QCPP_STATE(36.0f, G->ad_floyd_paina3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:180
void ad_floyd_paina3 ()
{
	QCPP_ENTERF(15347, 2);
	// void () ad_floyd_paina3 = [$paina3, ad_floyd_paina4] {};
	QCPP_STATE(37.0f, G->ad_floyd_paina4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:181
void ad_floyd_paina4 ()
{
	QCPP_ENTERF(15348, 2);
	// void () ad_floyd_paina4 = [$paina4, ad_floyd_paina5] {};
	QCPP_STATE(38.0f, G->ad_floyd_paina5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:182
void ad_floyd_paina5 ()
{
	QCPP_ENTERF(15349, 2);
	// void () ad_floyd_paina5 = [$paina5, ad_floyd_paina6] {};
	QCPP_STATE(39.0f, G->ad_floyd_paina6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:183
void ad_floyd_paina6 ()
{
	QCPP_ENTERF(15350, 2);
	// void () ad_floyd_paina6 = [$paina6, ad_floyd_run1]   {};
	QCPP_STATE(40.0f, G->ad_floyd_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:187
void ad_floyd_painb1 ()
{
	QCPP_ENTERF(15351, 2);
	// void () ad_floyd_painb1 =  [$painb1,  ad_floyd_painb2]  {};
	QCPP_STATE(41.0f, G->ad_floyd_painb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:188
void ad_floyd_painb2 ()
{
	QCPP_ENTERF(15352, 2);
	// void () ad_floyd_painb2 =  [$painb2,  ad_floyd_painb3]  {};
	QCPP_STATE(42.0f, G->ad_floyd_painb3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:189
void ad_floyd_painb3 ()
{
	QCPP_ENTERF(15353, 2);
	// void () ad_floyd_painb3 =  [$painb3,  ad_floyd_painb4]  {};
	QCPP_STATE(43.0f, G->ad_floyd_painb4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:190
void ad_floyd_painb4 ()
{
	QCPP_ENTERF(15354, 2);
	// void () ad_floyd_painb4 =  [$painb4,  ad_floyd_painb5]  {};
	QCPP_STATE(44.0f, G->ad_floyd_painb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:191
void ad_floyd_painb5 ()
{
	QCPP_ENTERF(15355, 2);
	// void () ad_floyd_painb5 =  [$painb5,  ad_floyd_painb6]  {};
	QCPP_STATE(45.0f, G->ad_floyd_painb6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:192
void ad_floyd_painb6 ()
{
	QCPP_ENTERF(15356, 2);
	// void () ad_floyd_painb6 =  [$painb6,  ad_floyd_painb7]  {};
	QCPP_STATE(46.0f, G->ad_floyd_painb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:193
void ad_floyd_painb7 ()
{
	QCPP_ENTERF(15357, 2);
	// void () ad_floyd_painb7 =  [$painb7,  ad_floyd_painb8]  {};
	QCPP_STATE(47.0f, G->ad_floyd_painb8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:194
void ad_floyd_painb8 ()
{
	QCPP_ENTERF(15358, 2);
	// void () ad_floyd_painb8 =  [$painb8,  ad_floyd_painb9]  {};
	QCPP_STATE(48.0f, G->ad_floyd_painb9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:195
void ad_floyd_painb9 ()
{
	QCPP_ENTERF(15359, 2);
	// void () ad_floyd_painb9 =  [$painb9,  ad_floyd_painb10] {};
	QCPP_STATE(49.0f, G->ad_floyd_painb10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:196
void ad_floyd_painb10 ()
{
	QCPP_ENTERF(15360, 2);
	// void () ad_floyd_painb10 = [$painb10,  ad_floyd_run1]   {};
	QCPP_STATE(50.0f, G->ad_floyd_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:200
void ad_floyd_painc1 ()
{
	QCPP_ENTERF(15361, 2);
	// void () ad_floyd_painc1 =  [$painc1,  ad_floyd_painc2]  {};
	QCPP_STATE(51.0f, G->ad_floyd_painc2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:201
void ad_floyd_painc2 ()
{
	QCPP_ENTERF(15362, 2);
	// void () ad_floyd_painc2 =  [$painc2,  ad_floyd_painc3]  {};
	QCPP_STATE(52.0f, G->ad_floyd_painc3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:202
void ad_floyd_painc3 ()
{
	QCPP_ENTERF(15363, 2);
	// void () ad_floyd_painc3 =  [$painc3,  ad_floyd_painc4]  {};
	QCPP_STATE(53.0f, G->ad_floyd_painc4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:203
void ad_floyd_painc4 ()
{
	QCPP_ENTERF(15364, 2);
	// void () ad_floyd_painc4 =  [$painc4,  ad_floyd_painc5]  {};
	QCPP_STATE(54.0f, G->ad_floyd_painc5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:204
void ad_floyd_painc5 ()
{
	QCPP_ENTERF(15365, 2);
	// void () ad_floyd_painc5 =  [$painc5,  ad_floyd_painc6]  {};
	QCPP_STATE(55.0f, G->ad_floyd_painc6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:205
void ad_floyd_painc6 ()
{
	QCPP_ENTERF(15366, 2);
	// void () ad_floyd_painc6 =  [$painc6,  ad_floyd_painc7]  {};
	QCPP_STATE(56.0f, G->ad_floyd_painc7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:206
void ad_floyd_painc7 ()
{
	QCPP_ENTERF(15367, 3);
	// void () ad_floyd_painc7 =  [$painc7,  ad_floyd_painc8]  {ad_ai_painforward(1.25);};
	QCPP_STATE(57.0f, G->ad_floyd_painc8);
	F(OFS_PARM0) = 1.25f;
	QCPP_CALL(565274, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:207
void ad_floyd_painc8 ()
{
	QCPP_ENTERF(15368, 3);
	// void () ad_floyd_painc8 =  [$painc8,  ad_floyd_painc9]  {ad_ai_painforward(1.25);};
	QCPP_STATE(58.0f, G->ad_floyd_painc9);
	F(OFS_PARM0) = 1.25f;
	QCPP_CALL(565278, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:208
void ad_floyd_painc9 ()
{
	QCPP_ENTERF(15369, 3);
	// void () ad_floyd_painc9 =  [$painc9,  ad_floyd_painc10] {ad_ai_painforward(1.25);};
	QCPP_STATE(59.0f, G->ad_floyd_painc10);
	F(OFS_PARM0) = 1.25f;
	QCPP_CALL(565282, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:209
void ad_floyd_painc10 ()
{
	QCPP_ENTERF(15370, 3);
	// void () ad_floyd_painc10 = [$painc10, ad_floyd_painc11] {ad_ai_painforward(1.25);};
	QCPP_STATE(60.0f, G->ad_floyd_painc11);
	F(OFS_PARM0) = 1.25f;
	QCPP_CALL(565286, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:210
void ad_floyd_painc11 ()
{
	QCPP_ENTERF(15371, 3);
	// void () ad_floyd_painc11 = [$painc11, ad_floyd_painc12] {ad_ai_painforward(1.25);};
	QCPP_STATE(61.0f, G->ad_floyd_painc12);
	F(OFS_PARM0) = 1.25f;
	QCPP_CALL(565290, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:211
void ad_floyd_painc12 ()
{
	QCPP_ENTERF(15372, 3);
	// void () ad_floyd_painc12 = [$painc12, ad_floyd_painc13] {ad_ai_painforward(1.25);};
	QCPP_STATE(62.0f, G->ad_floyd_painc13);
	F(OFS_PARM0) = 1.25f;
	QCPP_CALL(565294, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:212
void ad_floyd_painc13 ()
{
	QCPP_ENTERF(15373, 3);
	// void () ad_floyd_painc13 = [$painc13, ad_floyd_painc14] {ad_ai_painforward(1.25);};
	QCPP_STATE(63.0f, G->ad_floyd_painc14);
	F(OFS_PARM0) = 1.25f;
	QCPP_CALL(565298, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:213
void ad_floyd_painc14 ()
{
	QCPP_ENTERF(15374, 3);
	// void () ad_floyd_painc14 = [$painc14, ad_floyd_run1]    {ad_ai_painforward(1.25);};
	QCPP_STATE(64.0f, G->ad_floyd_run1);
	F(OFS_PARM0) = 1.25f;
	QCPP_CALL(565302, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:217
void ad_floyd_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(15375, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.spawnflags & ad_MON_FLOYDROLL) return;
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_meleeattack) {
		if (E(G->self)->ad_meleeattack != 0.0f)
		{
			// self.ad_meleeattack = ad_FALSE;
			QSETF(G->self, fld::ad_meleeattack, 565324, 0.0f);
			// self.ad_pain_finished = time + 1;
			QSETF(G->self, fld::ad_pain_finished, 565327, G->time + 1.0f);
			// };
			QCPP_LEAVE(); return;
		}
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = E(G->self)->ad_pain_check == 1.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_pain_check == 2.0f);
		}
		if (t0 || QF(t1))
		{
			// self.lip = ad_anglemod(self.angles_y - self.ideal_yaw);
			t1 = QI(E(G->self)->ideal_yaw);
			F(OFS_RETURN) = qc::ad_anglemod(E(G->self)->angles.y - QF(t1));
			QSETF(G->self, fld::lip, 565341, F(OFS_RETURN));
			// if (self.lip > 90 && self.lip < 270) {
			t0 = E(G->self)->lip > 90.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->lip < 270.0f);
			}
			if (t0 && QF(t1))
			{
				// ad_floyd_painc1 ();
				qc::ad_floyd_painc1();
				// self.ad_pain_finished = time + 2;
				QSETF(G->self, fld::ad_pain_finished, 565352, G->time + 2.0f);
				// };
				QCPP_LEAVE(); return;
			}
			// else if (random() < 0.4) {
			t0 = qbi::random() < 0.400000006f;
			if (QI(t0))
			{
				// ad_floyd_paina1 ();
				qc::ad_floyd_paina1();
				// self.ad_pain_finished = time + 1;
				QSETF(G->self, fld::ad_pain_finished, 565360, G->time + 1.0f);
				// };
				QCPP_LEAVE(); return;
			}
			// ad_floyd_painb1 ();
			qc::ad_floyd_painb1();
			// self.ad_pain_finished = time + 2;
			QSETF(G->self, fld::ad_pain_finished, 565365, G->time + 2.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:258
void ad_floyd_explode ()
{
	QCPP_ENTERF(15376, 2);
	int t0;
	// ad_entity_hide (self);
	qc::ad_entity_hide(G->self);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	QSETF(G->self, fld::max_health, 565370, G->CONTENT_WATER_);
	// self.health = -100;
	QSETF(G->self, fld::health, 565372, -100.0f);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage(G->self, G->self, E(G->self)->ad_death_dmg, G->world, G->FL_CLIENT_);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, self.ad_death_sound2);
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, QI(QF(E(G->self)->ad_death_sound2)));
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 250.0f, 100.0f);
	// if (self.ad_gibbed) ad_ThrowGib(25, 1);
	if (E(G->self)->ad_gibbed != 0.0f)
	{
		qc::ad_ThrowGib(25.0f, 1.0f);
	}
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	QSETF(G->self, fld::ad_gibtype, 565415, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(11, 2 + rint(random()*2));
	t0 = QI(2.0f + qbi::rint(qbi::random() * 2.0f));
	qc::ad_ThrowGib(11.0f, QF(t0));
	// ad_ThrowGib(12, 4 + rint(random()*2));
	t0 = QI(4.0f + qbi::rint(qbi::random() * 2.0f));
	qc::ad_ThrowGib(12.0f, QF(t0));
	// ad_ThrowGib(13, 4 + rint(random()*2));
	t0 = QI(4.0f + qbi::rint(qbi::random() * 2.0f));
	qc::ad_ThrowGib(13.0f, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:290
void ad_floyd_death2 ()
{
	QCPP_ENTERF(15377, 3);
	// void() ad_floyd_death2 = [ $death2, ad_floyd_death3 ] {ad_ai_painforward(-3.33);};
	QCPP_STATE(66.0f, G->ad_floyd_death3);
	F(OFS_PARM0) = -3.32999992f;
	QCPP_CALL(565441, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:291
void ad_floyd_death3 ()
{
	QCPP_ENTERF(15378, 3);
	// void() ad_floyd_death3 = [ $death3, ad_floyd_death4 ] {ad_ai_painforward(-3.34);};
	QCPP_STATE(67.0f, G->ad_floyd_death4);
	F(OFS_PARM0) = -3.33999991f;
	QCPP_CALL(565445, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:292
void ad_floyd_death4 ()
{
	QCPP_ENTERF(15379, 3);
	// void() ad_floyd_death4 = [ $death4, ad_floyd_death5 ] {ad_ai_painforward(-3.33);};
	QCPP_STATE(68.0f, G->ad_floyd_death5);
	F(OFS_PARM0) = -3.32999992f;
	QCPP_CALL(565449, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:293
void ad_floyd_death5 ()
{
	QCPP_ENTERF(15380, 3);
	// void() ad_floyd_death5 = [ $death5, ad_floyd_death6 ] {ad_ai_painforward(-5);};
	QCPP_STATE(69.0f, G->ad_floyd_death6);
	F(OFS_PARM0) = -5.0f;
	QCPP_CALL(565453, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:294
void ad_floyd_death6 ()
{
	QCPP_ENTERF(15381, 3);
	// void() ad_floyd_death6 = [ $death6, ad_floyd_death7 ] {ad_ai_painforward(-5);};
	QCPP_STATE(70.0f, G->ad_floyd_death7);
	F(OFS_PARM0) = -5.0f;
	QCPP_CALL(565457, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:295
void ad_floyd_death7 ()
{
	QCPP_ENTERF(15382, 3);
	// void() ad_floyd_death7 = [ $death7, ad_floyd_death8 ] {ad_ai_painforward(-8);};
	QCPP_STATE(71.0f, G->ad_floyd_death8);
	F(OFS_PARM0) = -8.0f;
	QCPP_CALL(565461, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:296
void ad_floyd_death8 ()
{
	QCPP_ENTERF(15383, 3);
	// void() ad_floyd_death8 = [ $death8, ad_floyd_death9 ] {ad_ai_painforward(-8);};
	QCPP_STATE(72.0f, G->ad_floyd_death9);
	F(OFS_PARM0) = -8.0f;
	QCPP_CALL(565465, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:297
void ad_floyd_death9 ()
{
	QCPP_ENTERF(15384, 3);
	// void() ad_floyd_death9 = [ $death9, ad_floyd_death10 ] {ad_ai_painforward(-8);};
	QCPP_STATE(73.0f, G->ad_floyd_death10);
	F(OFS_PARM0) = -8.0f;
	QCPP_CALL(565469, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:298
void ad_floyd_death10 ()
{
	QCPP_ENTERF(15385, 3);
	// void() ad_floyd_death10 = [ $death10, ad_floyd_death11 ] {ad_ai_painforward(-8);};
	QCPP_STATE(74.0f, G->ad_floyd_death11);
	F(OFS_PARM0) = -8.0f;
	QCPP_CALL(565473, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:299
void ad_floyd_death11 ()
{
	QCPP_ENTERF(15386, 2);
	// void() ad_floyd_death11 = [ $death11, ad_floyd_death12 ] {};
	QCPP_STATE(75.0f, G->ad_floyd_death12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:300
void ad_floyd_death12 ()
{
	QCPP_ENTERF(15387, 2);
	// void() ad_floyd_death12 = [ $death12, ad_floyd_death13 ] {};
	QCPP_STATE(76.0f, G->ad_floyd_death13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:301
void ad_floyd_death13 ()
{
	QCPP_ENTERF(15388, 2);
	// void() ad_floyd_death13 = [ $death13, ad_floyd_death14 ] {};
	QCPP_STATE(77.0f, G->ad_floyd_death14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:302
void ad_floyd_death14 ()
{
	QCPP_ENTERF(15389, 2);
	// void() ad_floyd_death14 = [ $death14, ad_floyd_death15 ] {};
	QCPP_STATE(78.0f, G->ad_floyd_death15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:303
void ad_floyd_death15 ()
{
	QCPP_ENTERF(15390, 2);
	// void() ad_floyd_death15 = [ $death15, ad_floyd_explode ] {};
	QCPP_STATE(79.0f, G->ad_floyd_explode);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:307
void ad_floyd_die ()
{
	QCPP_ENTERF(15391, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (self.spawnflags & ad_MON_FLOYDROLL) ad_floyd_explode();
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_floyd_explode();
		// };
		QCPP_LEAVE(); return;
	}
	// if ( self.health < -35 || self.ad_gibondeath) self.ad_gibbed = ad_TRUE;
	if ((E(G->self)->health < -35.0f) || E(G->self)->ad_gibondeath)
	{
		QSETF(G->self, fld::ad_gibbed, 565497, G->TRUE_);
	}
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// ad_floyd_death2 ();
		qc::ad_floyd_death2();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_floyd_explode();
	qc::ad_floyd_explode();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:331
void ad_floyd_default_state ()
{
	QCPP_ENTERF(15392, 15);
	// self.ad_pain_timeout = 1.5;
	QSETF(G->self, fld::ad_pain_timeout, 565511, 1.5f);
	// self.ad_pain_flinch = 150;
	QSETF(G->self, fld::ad_pain_flinch, 565513, 150.0f);
	// self.ad_th_stand = ad_floyd_stand1;
	QSETI(G->self, fld::ad_th_stand, 565515, G->ad_floyd_stand1);
	// self.ad_th_walk = ad_floyd_walk1;
	QSETI(G->self, fld::ad_th_walk, 565517, G->ad_floyd_walk1);
	// self.ad_th_run = ad_floyd_run1;
	QSETI(G->self, fld::ad_th_run, 565519, G->ad_floyd_run1);
	// self.ad_th_missile = ad_floyd_ready1;
	QSETI(G->self, fld::ad_th_missile, 565521, G->ad_floyd_ready1);
	// self.ad_th_pain = ad_floyd_pain;
	QSETI(G->self, fld::ad_th_pain, 565523, G->ad_floyd_pain);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:346
void ad_floyd_awake ()
{
	QCPP_ENTERF(15393, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_floyd_default_state(); // Restore default monster states
	qc::ad_floyd_default_state();
	// self.skin = 0;   // Default (light on) skin
	QSETF(G->self, fld::skin, 565531, 0.0f);
	// self.think = self.ad_th_stand;  // Default is idle/stand
	QSETI(G->self, fld::think, 565534, E(G->self)->ad_th_stand);
	// self.nextthink = time + 0.1; // Next frame
	QSETF(G->self, fld::nextthink, 565537, G->time + 0.100000001f);
	// ad_monster_targets();  // Find target (angry/path_corner)
	qc::ad_monster_targets();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:359
void ad_floyd_painawake (int, int ad_attacker, float)
{
	QCPP_ENTERF(15394, 3);
	// if (ad_attacker.ad_classgroup == ad_CG_ROBOT) return;
	if (E(ad_attacker)->ad_classgroup == G->ad_CG_ROBOT)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_floyd_default_state(); // Restore default monster states
	qc::ad_floyd_default_state();
	// self.skin = 0;   // Default (light on) skin
	QSETF(G->self, fld::skin, 565550, 0.0f);
	// self.enemy = ad_attacker; // Attack the inflictor of pain
	QSETI(G->self, fld::enemy, 565552, ad_attacker);
	// self.think = ad_FoundTarget;  // Find the pain attacker
	QSETI(G->self, fld::think, 565554, G->ad_FoundTarget);
	// self.nextthink = time + 0.1; // Next frame
	QSETF(G->self, fld::nextthink, 565557, G->time + 0.100000001f);
	// self.ad_pain_finished = time + 2; // no more pain for a while
	QSETF(G->self, fld::ad_pain_finished, 565560, G->time + 2.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:375
void ad_floyd_roll ()
{
	QCPP_ENTERF(15395, 7);
	float t0;
	int t1;
	// self.frame = self.frame + 1;
	t1 = QCPP_ADDRESS(G->self, fld::frame, 565565);
	QCPP_STOREP(t1, QI(E(G->self)->frame + 1.0f));
	// if (self.frame > $death15 || self.frame < $death10) {
	t0 = E(G->self)->frame > 79.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->frame < 74.0f);
	}
	if (t0 || QF(t1))
	{
		// self.frame = $death10;
		QSETF(G->self, fld::frame, 565574, 74.0f);
		// ad_monster_idle_sound();
		qc::ad_monster_idle_sound();
	}
	// self.think = ad_floyd_roll;
	QSETI(G->self, fld::think, 565577, G->ad_floyd_roll);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 565580, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_floyd.qc:393
glm::vec3 ad_test_moos_angle (glm::vec3 ad_testmoos, float ad_testang, float ad_testradius, float ad_minmax)
{
	QCPP_ENTERF(15396, 5);
	glm::vec3 ad_testangs, ad_floyd_moos;
	// ad_floyd_moos = ad_testmoos;
	ad_floyd_moos = ad_testmoos;
	// ad_testangs = '0 0 0';
	ad_testangs = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_testangs_y = ad_testang;
	ad_testangs.y = ad_testang;
	// makevectors(ad_testangs);
	QBUILTIN(qb::makevectors, ad_testangs);
	// v_forward_y = v_forward_y * ad_testradius;
	G->v_forward.y = G->v_forward.y * ad_testradius;
	// v_forward_x = v_forward_x * ad_testradius;
	G->v_forward.x = G->v_forward.x * ad_testradius;
	// if (ad_minmax == 1) //1 for maxes, 0 for mins
	if (ad_minmax == 1.0f)
	{
		// if (v_forward_y > ad_floyd_moos_y) ad_floyd_moos_y = v_forward_y;
		if (G->v_forward.y > ad_floyd_moos.y)
		{
			ad_floyd_moos.y = G->v_forward.y;
		}
		// if (v_forward_x > ad_floyd_moos_x) ad_floyd_moos_x = v_forward_x;
		if (!(G->v_forward.x > ad_floyd_moos.x)) goto s565605;
		ad_floyd_moos.x = G->v_forward.x;
		// return ad_floyd_moos;
		return QRET(ad_floyd_moos);
	}
	// if (v_forward_y < ad_floyd_moos_y) ad_floyd_moos_y = v_forward_y;
	if (G->v_forward.y < ad_floyd_moos.y)
	{
		ad_floyd_moos.y = G->v_forward.y;
	}
	// if (v_forward_x < ad_floyd_moos_x) ad_floyd_moos_x = v_forward_x;
	if (G->v_forward.x < ad_floyd_moos.x)
	{
		ad_floyd_moos.x = G->v_forward.x;
	}
	// return ad_floyd_moos;
s565605:
	return QRET(ad_floyd_moos);
}

// ad/ad_mon_floyd.qc:414
glm::vec3 ad_get_floyd_mins (int ad_floyd)
{
	QCPP_ENTERF(15397, 3);
	float ad_feetyaw;
	glm::vec3 ad_floyd_mins;
	// ad_floyd_mins = '0 0 -24';
	ad_floyd_mins = glm::vec3(0.0f, 0.0f, -24.0f);
	// ad_feetyaw = ad_anglemod(ad_floyd.angles_y);
	ad_feetyaw = qc::ad_anglemod(E(ad_floyd)->angles.y);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 17.4, 38, 0);  //foot
	ad_floyd_mins = qc::ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 17.3999996f, 38.0f, 0.0f);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 180 - 17.4, 38, 0); //shoulder
	ad_floyd_mins = qc::ad_test_moos_angle(ad_floyd_mins, (ad_feetyaw + 180.0f) - 17.3999996f, 38.0f, 0.0f);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 180, 40, 0);   //head
	ad_floyd_mins = qc::ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 180.0f, 40.0f, 0.0f);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 180 + 17.4, 38, 0); //shoulder
	ad_floyd_mins = qc::ad_test_moos_angle(ad_floyd_mins, (ad_feetyaw + 180.0f) + 17.3999996f, 38.0f, 0.0f);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 360 - 17.4, 38, 0); //foot
	ad_floyd_mins = qc::ad_test_moos_angle(ad_floyd_mins, (ad_feetyaw + 360.0f) - 17.3999996f, 38.0f, 0.0f);
	// return ad_floyd_mins;
	return QRET(ad_floyd_mins);
}

// ad/ad_mon_floyd.qc:433
glm::vec3 ad_get_floyd_maxs (int ad_floyd)
{
	QCPP_ENTERF(15398, 3);
	float ad_feetyaw;
	glm::vec3 ad_floyd_maxs;
	// ad_floyd_maxs = '0 0 12';
	ad_floyd_maxs = glm::vec3(0.0f, 0.0f, 12.0f);
	// ad_feetyaw = ad_anglemod(ad_floyd.angles_y);
	ad_feetyaw = qc::ad_anglemod(E(ad_floyd)->angles.y);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 17.4, 38, 1);   //foot
	ad_floyd_maxs = qc::ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 17.3999996f, 38.0f, 1.0f);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 180 - 17.4, 38, 1); //shoulder
	ad_floyd_maxs = qc::ad_test_moos_angle(ad_floyd_maxs, (ad_feetyaw + 180.0f) - 17.3999996f, 38.0f, 1.0f);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 180, 40, 1);   //head
	ad_floyd_maxs = qc::ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 180.0f, 40.0f, 1.0f);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 180 + 17.4, 38, 1); //shoulder
	ad_floyd_maxs = qc::ad_test_moos_angle(ad_floyd_maxs, (ad_feetyaw + 180.0f) + 17.3999996f, 38.0f, 1.0f);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 360 - 17.4, 38, 1); //foot
	ad_floyd_maxs = qc::ad_test_moos_angle(ad_floyd_maxs, (ad_feetyaw + 360.0f) - 17.3999996f, 38.0f, 1.0f);
	// return ad_floyd_maxs;
	return QRET(ad_floyd_maxs);
}

// ad/ad_mon_floyd.qc:454
void ad_monster_floyd ()
{
	QCPP_ENTERF(15399, 1);
	glm::vec3 v0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.mdl == "") self.mdl = "progs/mon_floyd.mdl";   // Dusty the bin
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 565699, QSTR(69034, "progs/mon_floyd.mdl"));
	}
	// if (self.ad_headmdl == "") self.ad_headmdl = "progs/h_floyd.mdl";  // Top part
	if (QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::ad_headmdl, 565704, QSTR(69035, "progs/h_floyd.mdl"));
	}
	// if (self.ad_gib1mdl == "") self.ad_gib1mdl = "progs/gib_floyd1.mdl"; // wreckage.mdl
	if (QCPP_SEQ(E(G->self)->ad_gib1mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::ad_gib1mdl, 565709, QSTR(69036, "progs/gib_floyd1.mdl"));
	}
	// if (self.ad_gib2mdl == "") self.ad_gib2mdl = "progs/gib_metal1.mdl"; // Breakable metal
	if (QCPP_SEQ(E(G->self)->ad_gib2mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::ad_gib2mdl, 565714, QSTR(69037, "progs/gib_metal1.mdl"));
	}
	// if (self.ad_gib3mdl == "") self.ad_gib3mdl = "progs/gib_metal3.mdl"; // Breakable metal
	if (QCPP_SEQ(E(G->self)->ad_gib3mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::ad_gib3mdl, 565719, QSTR(69038, "progs/gib_metal3.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);  // Large chunk of floyd metal
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);  // Generic metal1_2
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);  // Generic metal1_2
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// self.ad_idle_sound = "floyd/idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 565731, QSTR(69039, "floyd/idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_model (ad_MODEL_PROJ_LASERBLUE);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASERBLUE);
	// precache_sound("floyd/fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(69030, "floyd/fire.wav"));
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_FIRE);
	// precache_sound (ad_SOUND_PLASMA_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_HIT);
	// self.ad_death_sound = "floyd/death.wav";
	QSETI(G->self, fld::ad_death_sound, 565743, QSTR(69040, "floyd/death.wav"));
	// self.ad_death_sound2 = "seeker/explode_major.wav";
	QSETI(G->self, fld::ad_death_sound2, 565745, QSTR(69041, "seeker/explode_major.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound (self.ad_death_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound2));
	// self.ad_pain_sound = "floyd/pain.wav";
	QSETI(G->self, fld::ad_pain_sound, 565751, QSTR(69042, "floyd/pain.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_sight_sound = "floyd/sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 565755, QSTR(69043, "floyd/sight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 565759, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 565761, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_XTALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 565766, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// if (self.health < 1) {
	if (E(G->self)->health < 1.0f)
	{
		// if (self.spawnflags & ad_MON_FLOYDROLL) self.health = 75;
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QSETF(G->self, fld::health, 565775, 75.0f);
			// else self.health = 175;
		}
		else
		{
			QSETF(G->self, fld::health, 565778, 175.0f);
			// self.ad_gibhealth = ad_MON_NEVERGIB;  // Special explosion death
		}
	}
	QSETF(G->self, fld::ad_gibhealth, 565780, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 565782, 0.0f);
	// self.ad_steptype = ad_FS_TYPELARGE;  // Heavy robot feet
	QSETF(G->self, fld::ad_steptype, 565784, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_pain_longanim = ad_FALSE;   // cannot be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 565786, 0.0f);
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_FLOYD;
	if (E(G->self)->ad_death_dmg < 1.0f)
	{
		QSETF(G->self, fld::ad_death_dmg, 565791, G->MG3_BASE_HEALTH_);
	}
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 565793, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	QSETF(G->self, fld::ad_poisonous, 565795, 0.0f);
	// self.ad_deathstring = " was made obsolete by an Automaton\n";
	QSETI(G->self, fld::ad_deathstring, 565797, QSTR(69044, " was made obsolete by an Automaton\n"));
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	QSETF(G->self, fld::ad_no_liquiddmg, 565799, G->TRUE_);
	// self.ad_meleeattack = ad_TRUE;   // Always short pain first
	QSETF(G->self, fld::ad_meleeattack, 565801, G->TRUE_);
	// self.ad_attack_offset = '24 0 30';  // Laser offset
	QSETV3(G->self, fld::ad_attack_offset, 565803, glm::vec3(24.0f, 0.0f, 30.0f));
	// self.frame = 1;      // Frame 0 is special skin version
	QSETF(G->self, fld::frame, 565805, 1.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 565807, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 565809, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 565811, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 565813, 0.0f);
	// self.ad_th_checkattack = ad_FloydCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 565815, G->ad_FloydCheckAttack);
	// self.ad_th_die = ad_floyd_die;
	QSETI(G->self, fld::ad_th_die, 565817, G->ad_floyd_die);
	// self.ad_classtype = ad_CT_MONFLOYD;
	QSETF(G->self, fld::ad_classtype, 565819, G->ad_CT_MONFLOYD);
	// self.ad_classgroup = ad_CG_ROBOT;
	QSETF(G->self, fld::ad_classgroup, 565821, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 565823, G->TRUE_);
	// if (self.spawnflags & ad_MON_FLOYDROLL) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.angles_y < 0) self.angles_y = rint(random()*359);
		if (E(G->self)->angles.y < 0.0f)
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
			QSETF(G->self, fld::angles_y, 565835, F(OFS_RETURN));
		}
		// setsize(self, ad_get_floyd_mins(self), ad_get_floyd_maxs(self));
		QSETV(OFS_RETURN, qc::ad_get_floyd_mins(G->self));
		v0 = QV(OFS_RETURN);
		QSETV(OFS_RETURN, qc::ad_get_floyd_maxs(G->self));
		QBUILTIN(qb::setsize, G->self, v0, QV(OFS_RETURN));
		// self.ad_bbmins = self.mins; self.ad_bbmaxs = self.maxs;
		QSETV3(G->self, fld::ad_bbmins, 565847, E(G->self)->mins);
		QSETV3(G->self, fld::ad_bbmaxs, 565850, E(G->self)->maxs);
		// self.ad_bboxtype = ad_BBOX_CUSTOM; // bbox override
		QSETF(G->self, fld::ad_bboxtype, 565852, G->ad_BBOX_CUSTOM);
		// self.ad_classmove = ad_MON_MOVEFLY; // No drop to floor
		QSETF(G->self, fld::ad_classmove, 565854, G->VR_ATT_DAGGER_);
		// self.ad_th_stand = ad_floyd_roll;
		QSETI(G->self, fld::ad_th_stand, 565856, G->ad_floyd_roll);
		// self.ad_th_walk = ad_floyd_roll;
		QSETI(G->self, fld::ad_th_walk, 565858, G->ad_floyd_roll);
		// self.ad_th_run = ad_floyd_roll;
		QSETI(G->self, fld::ad_th_run, 565860, G->ad_floyd_roll);
		// self.ad_th_pain = ad_floyd_pain;
		QSETI(G->self, fld::ad_th_pain, 565862, G->ad_floyd_pain);
		// self.ad_think1 = ad_floyd_roll;
		QSETI(G->self, fld::ad_think1, 565864, G->ad_floyd_roll);
		// else if (self.spawnflags & ad_MON_FLOYDASLEEP) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = ad_floyd_sleep;
		QSETI(G->self, fld::ad_th_stand, 565871, G->ad_floyd_sleep);
		// self.ad_th_walk = ad_floyd_sleep;
		QSETI(G->self, fld::ad_th_walk, 565873, G->ad_floyd_sleep);
		// self.ad_th_run = ad_floyd_sleep;
		QSETI(G->self, fld::ad_th_run, 565875, G->ad_floyd_sleep);
		// self.ad_th_missile = ad_floyd_sleep;
		QSETI(G->self, fld::ad_th_missile, 565877, G->ad_floyd_sleep);
		// self.ad_th_pain = ad_floyd_painawake;
		QSETI(G->self, fld::ad_th_pain, 565879, G->ad_floyd_painawake);
		// self.ad_think1 = ad_floyd_awake;
		QSETI(G->self, fld::ad_think1, 565881, G->ad_floyd_awake);
		// self.ad_pain_finished = 0;  // Always wakeup on any pain
		QSETF(G->self, fld::ad_pain_finished, 565883, 0.0f);
		// self.ad_pain_timeout = -1;  // Pain finished is never set
		QSETF(G->self, fld::ad_pain_timeout, 565885, -1.0f);
		// self.ad_pain_flinch = -100; // Projectile shotguns are tricky
		QSETF(G->self, fld::ad_pain_flinch, 565887, -100.0f);
		// self.ad_exactskin = 1;   // Lights off Skin
		QSETF(G->self, fld::ad_exactskin, 565889, 1.0f);
		// else ad_floyd_default_state();
	}
	else
	{
		qc::ad_floyd_default_state();
		// ad_monster_start();
	}
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_floyd_sleep ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_sleep ();
	QCPP_DONEG();
}
void ad_floyd_standframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_standframe ();
	QCPP_DONEG();
}
void ad_floyd_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_stand1 ();
	QCPP_DONEG();
}
void ad_floyd_walkframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_walkframe ();
	QCPP_DONEG();
}
void ad_floyd_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_walk1 ();
	QCPP_DONEG();
}
void ad_floyd_runframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_runframe ();
	QCPP_DONEG();
}
void ad_floyd_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_run1 ();
	QCPP_DONEG();
}
void ad_floyd_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_run5 ();
	QCPP_DONEG();
}
void ad_floyd_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_fire (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_floyd_ready1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_ready1 ();
	QCPP_DONEG();
}
void ad_floyd_ready2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_ready2 ();
	QCPP_DONEG();
}
void ad_floyd_ready3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_ready3 ();
	QCPP_DONEG();
}
void ad_floyd_ready4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_ready4 ();
	QCPP_DONEG();
}
void ad_floyd_attack1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_attack1 ();
	QCPP_DONEG();
}
void ad_floyd_attack2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_attack2 ();
	QCPP_DONEG();
}
void ad_floyd_attack3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_attack3 ();
	QCPP_DONEG();
}
void ad_floyd_attack4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_attack4 ();
	QCPP_DONEG();
}
void ad_floyd_attack5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_attack5 ();
	QCPP_DONEG();
}
void ad_floyd_attack6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_attack6 ();
	QCPP_DONEG();
}
void ad_floyd_attack7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_attack7 ();
	QCPP_DONEG();
}
void ad_floyd_attack8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_attack8 ();
	QCPP_DONEG();
}
void ad_floyd_attack9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_attack9 ();
	QCPP_DONEG();
}
void ad_floyd_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_paina1 ();
	QCPP_DONEG();
}
void ad_floyd_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_paina2 ();
	QCPP_DONEG();
}
void ad_floyd_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_paina3 ();
	QCPP_DONEG();
}
void ad_floyd_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_paina4 ();
	QCPP_DONEG();
}
void ad_floyd_paina5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_paina5 ();
	QCPP_DONEG();
}
void ad_floyd_paina6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_paina6 ();
	QCPP_DONEG();
}
void ad_floyd_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painb1 ();
	QCPP_DONEG();
}
void ad_floyd_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painb2 ();
	QCPP_DONEG();
}
void ad_floyd_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painb3 ();
	QCPP_DONEG();
}
void ad_floyd_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painb4 ();
	QCPP_DONEG();
}
void ad_floyd_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painb5 ();
	QCPP_DONEG();
}
void ad_floyd_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painb6 ();
	QCPP_DONEG();
}
void ad_floyd_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painb7 ();
	QCPP_DONEG();
}
void ad_floyd_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painb8 ();
	QCPP_DONEG();
}
void ad_floyd_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painb9 ();
	QCPP_DONEG();
}
void ad_floyd_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painb10 ();
	QCPP_DONEG();
}
void ad_floyd_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc1 ();
	QCPP_DONEG();
}
void ad_floyd_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc2 ();
	QCPP_DONEG();
}
void ad_floyd_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc3 ();
	QCPP_DONEG();
}
void ad_floyd_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc4 ();
	QCPP_DONEG();
}
void ad_floyd_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc5 ();
	QCPP_DONEG();
}
void ad_floyd_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc6 ();
	QCPP_DONEG();
}
void ad_floyd_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc7 ();
	QCPP_DONEG();
}
void ad_floyd_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc8 ();
	QCPP_DONEG();
}
void ad_floyd_painc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc9 ();
	QCPP_DONEG();
}
void ad_floyd_painc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc10 ();
	QCPP_DONEG();
}
void ad_floyd_painc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc11 ();
	QCPP_DONEG();
}
void ad_floyd_painc12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc12 ();
	QCPP_DONEG();
}
void ad_floyd_painc13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc13 ();
	QCPP_DONEG();
}
void ad_floyd_painc14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painc14 ();
	QCPP_DONEG();
}
void ad_floyd_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_floyd_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_explode ();
	QCPP_DONEG();
}
void ad_floyd_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death2 ();
	QCPP_DONEG();
}
void ad_floyd_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death3 ();
	QCPP_DONEG();
}
void ad_floyd_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death4 ();
	QCPP_DONEG();
}
void ad_floyd_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death5 ();
	QCPP_DONEG();
}
void ad_floyd_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death6 ();
	QCPP_DONEG();
}
void ad_floyd_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death7 ();
	QCPP_DONEG();
}
void ad_floyd_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death8 ();
	QCPP_DONEG();
}
void ad_floyd_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death9 ();
	QCPP_DONEG();
}
void ad_floyd_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death10 ();
	QCPP_DONEG();
}
void ad_floyd_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death11 ();
	QCPP_DONEG();
}
void ad_floyd_death12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death12 ();
	QCPP_DONEG();
}
void ad_floyd_death13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death13 ();
	QCPP_DONEG();
}
void ad_floyd_death14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death14 ();
	QCPP_DONEG();
}
void ad_floyd_death15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_death15 ();
	QCPP_DONEG();
}
void ad_floyd_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_die ();
	QCPP_DONEG();
}
void ad_floyd_default_state ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_default_state ();
	QCPP_DONEG();
}
void ad_floyd_awake ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_awake ();
	QCPP_DONEG();
}
void ad_floyd_painawake ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_painawake (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_floyd_roll ()
{
	float *const qg = qcvm->globals;
	qc::ad_floyd_roll ();
	QCPP_DONEG();
}
void ad_test_moos_angle ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_test_moos_angle (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QSETV(OFS_RETURN, r);
}
void ad_get_floyd_mins ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_get_floyd_mins (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_get_floyd_maxs ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_get_floyd_maxs (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_monster_floyd ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_floyd ();
	QCPP_DONEG();
}
} // namespace qct
