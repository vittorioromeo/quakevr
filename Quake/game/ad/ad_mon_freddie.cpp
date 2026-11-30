// ad_mon_freddie.cpp -- the game code of QuakeC's ad/ad_mon_freddie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_freddie.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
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
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attack_track = 3412;
constexpr int ad_pain_finished = 3035;
constexpr int cnt = 519;
constexpr int ad_attack_chance = 3421;
constexpr int think = 44;
constexpr int ad_attack_timer = 3424;
constexpr int frame = 30;
constexpr int distance = 539;
constexpr int ad_attack_offset = 3428;
constexpr int ad_walkframe = 3033;
constexpr int nextthink = 46;
constexpr int ad_axhitme = 3046;
constexpr int solid = 9;
constexpr int max_health = 79;
constexpr int health = 48;
constexpr int ad_gibtype = 3819;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib1frame = 3791;
constexpr int ad_idle_sound = 3507;
constexpr int ad_death_sound = 3497;
constexpr int ad_death_sound2 = 3498;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_sight_sound = 3512;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_infightextra = 3529;
constexpr int ad_meleerange = 3454;
constexpr int ad_death_dmg = 3499;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_blockudeath = 3820;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_stepc1 = 3563;
constexpr int ad_stepc2 = 3564;
constexpr int ad_stepc3 = 3565;
constexpr int ad_stepc4 = 3566;
constexpr int ad_stepc5 = 3567;
constexpr int ad_steptype = 3559;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_charge = 3387;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_th_gibdie = 3393;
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

// ad/ad_mon_freddie.qc:55
void ad_fred_stand1 ()
{
	QCPP_ENTERF(15400, 2);
	// void() ad_fred_stand1 =[ $stand1, ad_fred_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(149.0f, G->ad_fred_stand2);
	QCPP_CALL(565896, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(565897, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:56
void ad_fred_stand2 ()
{
	QCPP_ENTERF(15401, 2);
	// void() ad_fred_stand2 =[ $stand2, ad_fred_stand3 ] {ad_ai_stand();};
	QCPP_STATE(150.0f, G->ad_fred_stand3);
	QCPP_CALL(565900, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:57
void ad_fred_stand3 ()
{
	QCPP_ENTERF(15402, 2);
	// void() ad_fred_stand3 =[ $stand3, ad_fred_stand4 ] {ad_ai_stand();};
	QCPP_STATE(151.0f, G->ad_fred_stand4);
	QCPP_CALL(565903, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:58
void ad_fred_stand4 ()
{
	QCPP_ENTERF(15403, 2);
	// void() ad_fred_stand4 =[ $stand4, ad_fred_stand5 ] {ad_ai_stand();};
	QCPP_STATE(152.0f, G->ad_fred_stand5);
	QCPP_CALL(565906, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:59
void ad_fred_stand5 ()
{
	QCPP_ENTERF(15404, 2);
	// void() ad_fred_stand5 =[ $stand5, ad_fred_stand6 ] {ad_ai_stand();};
	QCPP_STATE(153.0f, G->ad_fred_stand6);
	QCPP_CALL(565909, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:60
void ad_fred_stand6 ()
{
	QCPP_ENTERF(15405, 2);
	// void() ad_fred_stand6 =[ $stand6, ad_fred_stand7 ] {ad_ai_stand();};
	QCPP_STATE(154.0f, G->ad_fred_stand7);
	QCPP_CALL(565912, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:61
void ad_fred_stand7 ()
{
	QCPP_ENTERF(15406, 2);
	// void() ad_fred_stand7 =[ $stand7, ad_fred_stand8 ] {ad_ai_stand();};
	QCPP_STATE(155.0f, G->ad_fred_stand8);
	QCPP_CALL(565915, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:62
void ad_fred_stand8 ()
{
	QCPP_ENTERF(15407, 2);
	// void() ad_fred_stand8 =[ $stand8, ad_fred_stand1 ] {ad_ai_stand();};
	QCPP_STATE(156.0f, G->ad_fred_stand1);
	QCPP_CALL(565918, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:65
void ad_fred_walk1 ()
{
	QCPP_ENTERF(15408, 2);
	// void() ad_fred_walk1 = [ $run1, ad_fred_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(20);};
	QCPP_STATE(0.0f, G->ad_fred_walk2);
	QCPP_CALL(565921, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(565923, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:66
void ad_fred_walk2 ()
{
	QCPP_ENTERF(15409, 3);
	// void() ad_fred_walk2 = [ $run2, ad_fred_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(16);};
	QCPP_STATE(1.0f, G->ad_fred_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(565927, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(565929, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:67
void ad_fred_walk3 ()
{
	QCPP_ENTERF(15410, 3);
	// void() ad_fred_walk3 = [ $run3, ad_fred_walk4 ] {ad_ai_walk(1);};
	QCPP_STATE(2.0f, G->ad_fred_walk4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(565933, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:68
void ad_fred_walk4 ()
{
	QCPP_ENTERF(15411, 3);
	// void() ad_fred_walk4 = [ $run4, ad_fred_walk5 ] {ad_ai_walk(2);};
	QCPP_STATE(3.0f, G->ad_fred_walk5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(565937, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:69
void ad_fred_walk5 ()
{
	QCPP_ENTERF(15412, 3);
	// void() ad_fred_walk5 = [ $run5, ad_fred_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(4.0f, G->ad_fred_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(565941, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:70
void ad_fred_walk6 ()
{
	QCPP_ENTERF(15413, 3);
	// void() ad_fred_walk6 = [ $run6, ad_fred_walk7 ] {ad_ai_walk(8);};
	QCPP_STATE(5.0f, G->ad_fred_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(565945, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:71
void ad_fred_walk7 ()
{
	QCPP_ENTERF(15414, 3);
	// void() ad_fred_walk7 = [ $run7, ad_fred_walk8 ] {ad_ai_walk(4);};
	QCPP_STATE(6.0f, G->ad_fred_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(565949, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:72
void ad_fred_walk8 ()
{
	QCPP_ENTERF(15415, 3);
	// void() ad_fred_walk8 = [ $run8, ad_fred_walk9 ] {ad_ai_walk(16);};
	QCPP_STATE(7.0f, G->ad_fred_walk9);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(565953, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:73
void ad_fred_walk9 ()
{
	QCPP_ENTERF(15416, 3);
	// void() ad_fred_walk9 = [ $run9, ad_fred_walk10 ] {ad_ai_walk(20);};
	QCPP_STATE(8.0f, G->ad_fred_walk10);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(565957, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:74
void ad_fred_walk10 ()
{
	QCPP_ENTERF(15417, 3);
	// void() ad_fred_walk10 = [ $run10, ad_fred_walk11 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(16);};
	QCPP_STATE(9.0f, G->ad_fred_walk11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(565961, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(565963, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:75
void ad_fred_walk11 ()
{
	QCPP_ENTERF(15418, 3);
	// void() ad_fred_walk11 = [ $run11, ad_fred_walk12 ] {ad_ai_walk(1);};
	QCPP_STATE(10.0f, G->ad_fred_walk12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(565967, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:76
void ad_fred_walk12 ()
{
	QCPP_ENTERF(15419, 3);
	// void() ad_fred_walk12 = [ $run12, ad_fred_walk13 ] {ad_ai_walk(2);};
	QCPP_STATE(11.0f, G->ad_fred_walk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(565971, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:77
void ad_fred_walk13 ()
{
	QCPP_ENTERF(15420, 3);
	// void() ad_fred_walk13 = [ $run13, ad_fred_walk14 ] {ad_ai_walk(4);};
	QCPP_STATE(12.0f, G->ad_fred_walk14);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(565975, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:78
void ad_fred_walk14 ()
{
	QCPP_ENTERF(15421, 3);
	// void() ad_fred_walk14 = [ $run14, ad_fred_walk15 ] {ad_ai_walk(8);};
	QCPP_STATE(13.0f, G->ad_fred_walk15);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(565979, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:79
void ad_fred_walk15 ()
{
	QCPP_ENTERF(15422, 3);
	// void() ad_fred_walk15 = [ $run15, ad_fred_walk16 ] {ad_ai_walk(4);};
	QCPP_STATE(14.0f, G->ad_fred_walk16);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(565983, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:80
void ad_fred_walk16 ()
{
	QCPP_ENTERF(15423, 3);
	// void() ad_fred_walk16 = [ $run16, ad_fred_walk1 ] {ad_ai_walk(16);};
	QCPP_STATE(15.0f, G->ad_fred_walk1);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(565987, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:86
void ad_fred_fireweapon (glm::vec3 ad_weapofs)
{
	QCPP_ENTERF(15424, 3);
	float t0;
	int t1;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 565995, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_FREDDIEPROJ + (ad_skill * ad_SPEED_FREDDIESKILL);
	QSETF(G->self, fld::ad_attack_speed, 565999, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_weapofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_weapofs);
	// if (self.ad_attack_timer && ad_skill > ad_SKILL_NORMAL) {
	t0 = E(G->self)->ad_attack_timer;
	if (t0 && (G->ad_skill > G->TRUE_))
	{
		// if (self.cnt == 1)
		if (E(G->self)->cnt == 1.0f)
		{
			// self.ad_attack_track = ad_SUB_Tracking(self.enemy.origin, ad_weapofs, self.enemy, self.ad_attack_speed);
			QSETV(OFS_RETURN, qc::ad_SUB_Tracking(E(E(G->self)->enemy)->origin, ad_weapofs, QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_speed));
			QSETV3(G->self, fld::ad_attack_track, 566021, QV(OFS_RETURN));
			// else self.ad_attack_track = ad_SUB_Tracking(self.ad_attack_track, ad_weapofs, self.enemy, self.ad_attack_speed);
		}
		else
		{
			QSETV(OFS_RETURN, qc::ad_SUB_Tracking(E(G->self)->ad_attack_track, ad_weapofs, QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_speed));
			QSETV3(G->self, fld::ad_attack_track, 566029, QV(OFS_RETURN));
			// ad_dir = normalize(self.ad_attack_track - ad_org);
		}
		ad_dir = qbi::normalize(E(G->self)->ad_attack_track - ad_org);
		// else {
		// ad_vec = v_right*(ad_crandom()*(20+random()*50));
	}
	else
	{
		t0 = qc::ad_crandom();
		t1 = QI(qbi::random() * 50.0f);
		ad_vec = G->v_right * (t0 * (20.0f + QF(t1)));
		// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
		ad_dir = qbi::normalize((E(E(G->self)->enemy)->origin + ad_vec) - ad_org);
		// if (self.spawnflags & ad_MON_FREDDIE_LASER) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
		// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_LASER, self.ad_attack_speed);
		qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_LASER, E(G->self)->ad_attack_speed);
		// };
		QCPP_LEAVE(); return;
	}
	// sound (self, ad_CHAN_WEAPON, "weapons/rocket1i.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(56741, "weapons/rocket1i.wav"), 1.0f, G->TRUE_);
	// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_MONNG, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_MONNG, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:128
void ad_fred_sfire1 ()
{
	QCPP_ENTERF(15425, 2);
	float t0;
	// void() ad_fred_sfire1 = [ $sfire1, ad_fred_sfire2 ] {ad_ai_face();
	QCPP_STATE(32.0f, G->ad_fred_sfire2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 0.5 + (ad_skill*0.5);
	t0 = (G->time + 0.5f) + (G->ad_skill * 0.5f);
	QSETF(G->self, fld::ad_pain_finished, 566082, t0);
	// sound (self, ad_CHAN_WEAPON, "freddie/stfire.wav", 1, ad_ATTN_NORM);};
	qc::sound(G->self, G->TRUE_, QSTR(69048, "freddie/stfire.wav"), 1.0f, G->TRUE_);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:131
void ad_fred_sfire2 ()
{
	QCPP_ENTERF(15426, 2);
	// void() ad_fred_sfire2 = [ $sfire2, ad_fred_sfire3 ] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_fred_sfire3);
	QCPP_CALL(566092, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:132
void ad_fred_sfire3 ()
{
	QCPP_ENTERF(15427, 2);
	// void() ad_fred_sfire3 = [ $sfire3, ad_fred_sfire4 ] {ad_ai_face();};
	QCPP_STATE(34.0f, G->ad_fred_sfire4);
	QCPP_CALL(566095, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:133
void ad_fred_sfire4 ()
{
	QCPP_ENTERF(15428, 2);
	// void() ad_fred_sfire4 = [ $sfire4, ad_fred_sfire5 ] {ad_ai_face();};
	QCPP_STATE(35.0f, G->ad_fred_sfire5);
	QCPP_CALL(566098, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:134
void ad_fred_sfire5 ()
{
	QCPP_ENTERF(15429, 2);
	// void() ad_fred_sfire5 = [ $sfire5, ad_fred_sfire6 ] {ad_ai_face();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(36.0f, G->ad_fred_sfire6);
	QCPP_CALL(566101, 0, qct::ad_ai_face);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(566103, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:135
void ad_fred_sfire6 ()
{
	QCPP_ENTERF(15430, 2);
	// void() ad_fred_sfire6 = [ $sfire6, ad_fred_sfire7 ] {ad_ai_face();};
	QCPP_STATE(37.0f, G->ad_fred_sfire7);
	QCPP_CALL(566106, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:136
void ad_fred_sfire7 ()
{
	QCPP_ENTERF(15431, 2);
	// void() ad_fred_sfire7 = [ $sfire7, ad_fred_sfire8 ] {ad_ai_face();};
	QCPP_STATE(38.0f, G->ad_fred_sfire8);
	QCPP_CALL(566109, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:137
void ad_fred_sfire8 ()
{
	QCPP_ENTERF(15432, 2);
	// void() ad_fred_sfire8 = [ $sfire8, ad_fred_sfire9 ] {ad_ai_face();
	QCPP_STATE(39.0f, G->ad_fred_sfire9);
	qc::ad_ai_face();
	// self.cnt = 0;
	QSETF(G->self, fld::cnt, 566113, 0.0f);
	// self.ad_attack_chance = 4 + ad_skill*2;
	QSETF(G->self, fld::ad_attack_chance, 566117, 4.0f + (G->ad_skill * 2.0f));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:146
void ad_fred_standfire (glm::vec3 ad_weapofs)
{
	QCPP_ENTERF(15433, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// if (!self.enemy || self.enemy.health < 1) self.cnt = 10;
	t0 = QCPP_ENOT(E(G->self)->enemy);
	if (!QI(t0))
	{
		t1 = QI(E(E(G->self)->enemy)->health < 1.0f);
	}
	if (t0 || QF(t1))
	{
		QSETF(G->self, fld::cnt, 566133, 10.0f);
		// else if (ad_visxray(self.enemy, ad_weapofs, '0 0 0', ad_FALSE))
	}
	else
	{
		t0 = qc::ad_visxray(QI(QF(E(G->self)->enemy)), ad_weapofs, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand) != 0.0f;
		if (QI(t0))
		{
			// self.cnt = self.cnt + 1;
			QSETF(G->self, fld::cnt, 566145, E(G->self)->cnt + 1.0f);
			// else self.cnt = 0;
		}
		else
		{
			QSETF(G->self, fld::cnt, 566148, 0.0f);
			// if (self.cnt > self.ad_attack_chance) self.think = self.ad_th_charge;
		}
	}
	if (E(G->self)->cnt > E(G->self)->ad_attack_chance)
	{
		QSETI(G->self, fld::think, 566155, E(G->self)->ad_th_charge);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_fred_fireweapon(ad_weapofs);
	qc::ad_fred_fireweapon(ad_weapofs);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:169
void ad_fred_sfire9 ()
{
	QCPP_ENTERF(15434, 3);
	// void() ad_fred_sfire9 = [ $sfire9, ad_fred_sfire10 ] {ad_fred_standfire('45 -10 20');};
	QCPP_STATE(40.0f, G->ad_fred_sfire10);
	QSETV(OFS_PARM0, glm::vec3(45.0f, -10.0f, 20.0f));
	QCPP_CALL(566163, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:170
void ad_fred_sfire10 ()
{
	QCPP_ENTERF(15435, 3);
	// void() ad_fred_sfire10 = [ $sfire10, ad_fred_sfire11 ] {ad_fred_standfire('45 -10 20');};
	QCPP_STATE(41.0f, G->ad_fred_sfire11);
	QSETV(OFS_PARM0, glm::vec3(45.0f, -10.0f, 20.0f));
	QCPP_CALL(566167, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:171
void ad_fred_sfire11 ()
{
	QCPP_ENTERF(15436, 3);
	// void() ad_fred_sfire11 = [ $sfire11, ad_fred_sfire12 ] {ad_fred_standfire('45 -10 22');};
	QCPP_STATE(42.0f, G->ad_fred_sfire12);
	QSETV(OFS_PARM0, glm::vec3(45.0f, -10.0f, 22.0f));
	QCPP_CALL(566171, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:172
void ad_fred_sfire12 ()
{
	QCPP_ENTERF(15437, 3);
	// void() ad_fred_sfire12 = [ $sfire12, ad_fred_sfire13 ] {ad_fred_standfire('45 -10 22');};
	QCPP_STATE(43.0f, G->ad_fred_sfire13);
	QSETV(OFS_PARM0, glm::vec3(45.0f, -10.0f, 22.0f));
	QCPP_CALL(566175, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:173
void ad_fred_sfire13 ()
{
	QCPP_ENTERF(15438, 3);
	// void() ad_fred_sfire13 = [ $sfire13, ad_fred_sfire14 ] {ad_fred_standfire('45 -12 23');};
	QCPP_STATE(44.0f, G->ad_fred_sfire14);
	QSETV(OFS_PARM0, glm::vec3(45.0f, -12.0f, 23.0f));
	QCPP_CALL(566179, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:174
void ad_fred_sfire14 ()
{
	QCPP_ENTERF(15439, 3);
	// void() ad_fred_sfire14 = [ $sfire14, ad_fred_sfire15 ] {ad_fred_standfire('42 -12 25');};
	QCPP_STATE(45.0f, G->ad_fred_sfire15);
	QSETV(OFS_PARM0, glm::vec3(42.0f, -12.0f, 25.0f));
	QCPP_CALL(566183, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:175
void ad_fred_sfire15 ()
{
	QCPP_ENTERF(15440, 3);
	// void() ad_fred_sfire15 = [ $sfire15, ad_fred_sfire16 ] {ad_fred_standfire('42 -14 23');
	QCPP_STATE(46.0f, G->ad_fred_sfire16);
	qc::ad_fred_standfire(glm::vec3(42.0f, -14.0f, 23.0f));
	// if (self.health > 0 && ad_skill == ad_SKILL_EASY) self.think = self.ad_th_charge;};
	if ((E(G->self)->health > 0.0f) && (G->ad_skill == G->cVR_OffHand))
	{
		QSETI(G->self, fld::think, 566194, E(G->self)->ad_th_charge);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:178
void ad_fred_sfire16 ()
{
	QCPP_ENTERF(15441, 3);
	// void() ad_fred_sfire16 = [ $sfire16, ad_fred_sfire17 ] {ad_fred_standfire('38 -14 27');};
	QCPP_STATE(47.0f, G->ad_fred_sfire17);
	QSETV(OFS_PARM0, glm::vec3(38.0f, -14.0f, 27.0f));
	QCPP_CALL(566199, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:179
void ad_fred_sfire17 ()
{
	QCPP_ENTERF(15442, 3);
	// void() ad_fred_sfire17 = [ $sfire17, ad_fred_sfire18 ] {ad_fred_standfire('38 -17 26');};
	QCPP_STATE(48.0f, G->ad_fred_sfire18);
	QSETV(OFS_PARM0, glm::vec3(38.0f, -17.0f, 26.0f));
	QCPP_CALL(566203, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:180
void ad_fred_sfire18 ()
{
	QCPP_ENTERF(15443, 3);
	// void() ad_fred_sfire18 = [ $sfire18, ad_fred_sfire19 ] {ad_fred_standfire('36 -17 28');};
	QCPP_STATE(49.0f, G->ad_fred_sfire19);
	QSETV(OFS_PARM0, glm::vec3(36.0f, -17.0f, 28.0f));
	QCPP_CALL(566207, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:181
void ad_fred_sfire19 ()
{
	QCPP_ENTERF(15444, 3);
	// void() ad_fred_sfire19 = [ $sfire19, ad_fred_sfire20 ] {ad_fred_standfire('36 -17 26');
	QCPP_STATE(50.0f, G->ad_fred_sfire20);
	qc::ad_fred_standfire(glm::vec3(36.0f, -17.0f, 26.0f));
	// if (self.health > 0 && ad_skill == ad_SKILL_NORMAL) self.think = self.ad_th_charge;};
	if ((E(G->self)->health > 0.0f) && (G->ad_skill == G->TRUE_))
	{
		QSETI(G->self, fld::think, 566218, E(G->self)->ad_th_charge);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:184
void ad_fred_sfire20 ()
{
	QCPP_ENTERF(15445, 3);
	// void() ad_fred_sfire20 = [ $sfire20, ad_fred_sfire21 ] {ad_fred_standfire('30 -17 28');};
	QCPP_STATE(51.0f, G->ad_fred_sfire21);
	QSETV(OFS_PARM0, glm::vec3(30.0f, -17.0f, 28.0f));
	QCPP_CALL(566223, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:185
void ad_fred_sfire21 ()
{
	QCPP_ENTERF(15446, 3);
	// void() ad_fred_sfire21 = [ $sfire21, ad_fred_sfire22 ] {ad_fred_standfire('30 -18 25');};
	QCPP_STATE(52.0f, G->ad_fred_sfire22);
	QSETV(OFS_PARM0, glm::vec3(30.0f, -18.0f, 25.0f));
	QCPP_CALL(566227, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:186
void ad_fred_sfire22 ()
{
	QCPP_ENTERF(15447, 3);
	// void() ad_fred_sfire22 = [ $sfire22, ad_fred_sfire23 ] {ad_fred_standfire('25 -18 27');};
	QCPP_STATE(53.0f, G->ad_fred_sfire23);
	QSETV(OFS_PARM0, glm::vec3(25.0f, -18.0f, 27.0f));
	QCPP_CALL(566231, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:187
void ad_fred_sfire23 ()
{
	QCPP_ENTERF(15448, 3);
	// void() ad_fred_sfire23 = [ $sfire23, ad_fred_sfire24 ] {ad_fred_standfire('25 -18 27');};
	QCPP_STATE(54.0f, G->ad_fred_sfire24);
	QSETV(OFS_PARM0, glm::vec3(25.0f, -18.0f, 27.0f));
	QCPP_CALL(566235, 1, qct::ad_fred_standfire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:190
void ad_fred_sfire24 ()
{
	QCPP_ENTERF(15449, 2);
	// void() ad_fred_sfire24 = [ $sfire24, ad_fred_sfire25 ] {};
	QCPP_STATE(55.0f, G->ad_fred_sfire25);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:191
void ad_fred_sfire25 ()
{
	QCPP_ENTERF(15450, 2);
	// void() ad_fred_sfire25 = [ $sfire25, ad_fred_sfire26 ] {};
	QCPP_STATE(56.0f, G->ad_fred_sfire26);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:192
void ad_fred_sfire26 ()
{
	QCPP_ENTERF(15451, 2);
	// void() ad_fred_sfire26 = [ $sfire26, ad_fred_sfire27 ] {};
	QCPP_STATE(57.0f, G->ad_fred_sfire27);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:193
void ad_fred_sfire27 ()
{
	QCPP_ENTERF(15452, 2);
	// void() ad_fred_sfire27 = [ $sfire27, ad_fred_run ] {};
	QCPP_STATE(58.0f, G->ad_fred_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:200
void ad_fred_runframe ()
{
	QCPP_ENTERF(15453, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.enemy || self.enemy.health < 1) self.ad_attack_timer = ad_FALSE;
	t0 = QCPP_ENOT(E(G->self)->enemy);
	if (!QI(t0))
	{
		t1 = QI(E(E(G->self)->enemy)->health < 1.0f);
	}
	if (t0 || QF(t1))
	{
		QSETF(G->self, fld::ad_attack_timer, 566257, 0.0f);
	}
	// if (self.ad_attack_timer) self.frame = $rfire1 + self.ad_walkframe;
	if (E(G->self)->ad_attack_timer != 0.0f)
	{
		QSETF(G->self, fld::frame, 566264, 16.0f + E(G->self)->ad_walkframe);
		// else self.frame = $run1 + self.ad_walkframe;
	}
	else
	{
		QSETF(G->self, fld::frame, 566268, E(G->self)->ad_walkframe);
		// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	}
	switch (qcpp_case(E(G->self)->ad_walkframe))
	{
	case 0:
		qc::ad_monster_idle_sound();
		// else if (self.ad_walkframe == 1) ad_monster_footstep(ad_FALSE);
		break;
	case 1:
		qc::ad_monster_footstep(G->cVR_OffHand);
		// else if (self.ad_walkframe == 10) ad_monster_footstep(ad_FALSE);
		break;
	case 10:
		qc::ad_monster_footstep(G->cVR_OffHand);
		break;
	}
	// if (self.ad_walkframe == 0) {self.distance = 24;self.ad_attack_offset = '50 -20 32';}
	switch (qcpp_case(E(G->self)->ad_walkframe))
	{
	case 0:
		QSETF(G->self, fld::distance, 566289, 24.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566291, glm::vec3(50.0f, -20.0f, 32.0f));
		// else if (self.ad_walkframe == 1) {self.distance = 19;self.ad_attack_offset = '43 -18 33';}
		break;
	case 1:
		QSETF(G->self, fld::distance, 566297, 19.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566299, glm::vec3(43.0f, -18.0f, 33.0f));
		// else if (self.ad_walkframe == 2) {self.distance = 1;self.ad_attack_offset = '53 -20 27';}
		break;
	case 2:
		QSETF(G->self, fld::distance, 566305, 1.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566307, glm::vec3(53.0f, -20.0f, 27.0f));
		// else if (self.ad_walkframe == 3) {self.distance = 2;self.ad_attack_offset = '47 -19 31';}
		break;
	case 3:
		QSETF(G->self, fld::distance, 566313, 2.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566315, glm::vec3(47.0f, -19.0f, 31.0f));
		// else if (self.ad_walkframe == 4) {self.distance = 5;self.ad_attack_offset = '54 -17 29';}
		break;
	case 4:
		QSETF(G->self, fld::distance, 566321, 5.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566323, glm::vec3(54.0f, -17.0f, 29.0f));
		// else if (self.ad_walkframe == 5) {self.distance = 10;self.ad_attack_offset = '47 -17 35';}
		break;
	case 5:
		QSETF(G->self, fld::distance, 566329, 10.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566331, glm::vec3(47.0f, -17.0f, 35.0f));
		// else if (self.ad_walkframe == 6) {self.distance = 5;self.ad_attack_offset = '53 -15 32';}
		break;
	case 6:
		QSETF(G->self, fld::distance, 566337, 5.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566339, glm::vec3(53.0f, -15.0f, 32.0f));
		// else if (self.ad_walkframe == 7) {self.distance = 5;self.ad_attack_offset = '47 -15 36';}
		break;
	case 7:
		QSETF(G->self, fld::distance, 566345, 5.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566347, glm::vec3(47.0f, -15.0f, 36.0f));
		// else if (self.ad_walkframe == 8) {self.distance = 24;self.ad_attack_offset = '50 -13 32';}
		break;
	case 8:
		QSETF(G->self, fld::distance, 566353, 24.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566355, glm::vec3(50.0f, -13.0f, 32.0f));
		// else if (self.ad_walkframe == 9) {self.distance = 19;self.ad_attack_offset = '46 -15 33';}
		break;
	case 9:
		QSETF(G->self, fld::distance, 566361, 19.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566363, glm::vec3(46.0f, -15.0f, 33.0f));
		// else if (self.ad_walkframe == 10) {self.distance = 1;self.ad_attack_offset = '51 -14 33';}
		break;
	case 10:
		QSETF(G->self, fld::distance, 566369, 1.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566371, glm::vec3(51.0f, -14.0f, 33.0f));
		// else if (self.ad_walkframe == 11) {self.distance = 2;self.ad_attack_offset = '47 -14 32';}
		break;
	case 11:
		QSETF(G->self, fld::distance, 566377, 2.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566379, glm::vec3(47.0f, -14.0f, 32.0f));
		// else if (self.ad_walkframe == 12) {self.distance = 5;self.ad_attack_offset = '52 -14 33';}
		break;
	case 12:
		QSETF(G->self, fld::distance, 566385, 5.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566387, glm::vec3(52.0f, -14.0f, 33.0f));
		// else if (self.ad_walkframe == 13) {self.distance = 10;self.ad_attack_offset = '47 -14 36';}
		break;
	case 13:
		QSETF(G->self, fld::distance, 566393, 10.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566395, glm::vec3(47.0f, -14.0f, 36.0f));
		// else if (self.ad_walkframe == 14) {self.distance = 5;self.ad_attack_offset = '49 -14 35';}
		break;
	case 14:
		QSETF(G->self, fld::distance, 566401, 5.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566403, glm::vec3(49.0f, -14.0f, 35.0f));
		// else if (self.ad_walkframe == 15) {self.distance = 5;self.ad_attack_offset = '45 -15 34';}
		break;
	case 15:
		QSETF(G->self, fld::distance, 566409, 5.0f);
		QSETV3(G->self, fld::ad_attack_offset, 566411, glm::vec3(45.0f, -15.0f, 34.0f));
		break;
	}
	// if (self.ad_attack_timer) {
	if (E(G->self)->ad_attack_timer != 0.0f)
	{
		// ad_ai_face();
		qc::ad_ai_face();
		// self.cnt = self.cnt + 1;
		QSETF(G->self, fld::cnt, 566419, E(G->self)->cnt + 1.0f);
		// if (self.cnt > 2) self.ad_attack_timer = ad_FALSE;
		if (E(G->self)->cnt > 2.0f)
		{
			QSETF(G->self, fld::ad_attack_timer, 566424, 0.0f);
			// else ad_fred_fireweapon(self.ad_attack_offset);
		}
		else
		{
			qc::ad_fred_fireweapon(E(G->self)->ad_attack_offset);
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
	}
	QSETF(G->self, fld::ad_walkframe, 566431, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 15) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 15.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 566436, 0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 566439, G->time + 0.100000001f);
	// self.think = ad_fred_runframe;
	QSETI(G->self, fld::think, 566441, G->ad_fred_runframe);
	// ad_ai_run(self.distance);
	qc::ad_ai_run(E(G->self)->distance);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:251
void ad_fred_run ()
{
	QCPP_ENTERF(15454, 3);
	// void() ad_fred_run = { self.ad_walkframe = 0; ad_fred_runframe(); };
	QSETF(G->self, fld::ad_walkframe, 566446, 0.0f);
	qc::ad_fred_runframe();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:257
void ad_fred_blade (float ad_side)
{
	QCPP_ENTERF(15455, 2);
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
	// ad_ai_damagebreakable(20);       // Damage any breakables
	qc::ad_ai_damagebreakable(20.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(self.ad_meleerange, ad_MONAI_MELEEZTALL), ad_side != 0, ad_FALSE)) return; // Too far away // AD support: reach and melee arc
	F(OFS_RETURN) = qc::ad_ai_checkmelee(E(G->self)->ad_meleerange, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t0 = QI(qc::VR_MeleeBlow(F(OFS_RETURN), float(ad_side != 0.0f), G->cVR_OffHand));
	if (!t0)
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_CanDamage (self.enemy, self)) return;
	t0 = QI(qc::ad_CanDamage(QI(QF(E(G->self)->enemy)), G->self));
	if (!t0)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(QF(E(G->self)->enemy)));
	}
	// sound (self, ad_CHAN_WEAPON, "freddie/mangle.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69133, "freddie/mangle.wav"), 1.0f, G->TRUE_);
	// ad_ldmg = (random() + random() + random()) * 15;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 15.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray(G->self, QI(QF(E(G->self)->enemy)), ad_side);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray(G->self, QI(QF(E(G->self)->enemy)), ad_side);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:283
void ad_fred_bswing1 ()
{
	QCPP_ENTERF(15456, 3);
	// void() ad_fred_bswing1 = [ $bswing1, ad_fred_bswing2 ] {ad_ai_faceforward(20);
	QCPP_STATE(98.0f, G->ad_fred_bswing2);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(566514, 1, qct::ad_ai_faceforward);
	// sound (self, ad_CHAN_WEAPON, "freddie/sawstart.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(69134, "freddie/sawstart.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(566520, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:285
void ad_fred_bswing2 ()
{
	QCPP_ENTERF(15457, 3);
	// void() ad_fred_bswing2 = [ $bswing2, ad_fred_bswing3 ] {ad_ai_faceforward(12);};
	QCPP_STATE(99.0f, G->ad_fred_bswing3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(566524, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:286
void ad_fred_bswing3 ()
{
	QCPP_ENTERF(15458, 3);
	// void() ad_fred_bswing3 = [ $bswing3, ad_fred_bswing4 ] {ad_ai_faceforward(4);};
	QCPP_STATE(100.0f, G->ad_fred_bswing4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(566528, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:287
void ad_fred_bswing4 ()
{
	QCPP_ENTERF(15459, 3);
	// void() ad_fred_bswing4 = [ $bswing4, ad_fred_bswing5 ] {ad_ai_faceforward(2);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(101.0f, G->ad_fred_bswing5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(566532, 1, qct::ad_ai_faceforward);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(566534, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:288
void ad_fred_bswing5 ()
{
	QCPP_ENTERF(15460, 3);
	// void() ad_fred_bswing5 = [ $bswing5, ad_fred_bswing6 ] {ad_ai_faceforward(6);ad_fred_blade(200);};
	QCPP_STATE(102.0f, G->ad_fred_bswing6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(566538, 1, qct::ad_ai_faceforward);
	F(OFS_PARM0) = 200.0f;
	QCPP_CALL(566540, 1, qct::ad_fred_blade);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:289
void ad_fred_bswing6 ()
{
	QCPP_ENTERF(15461, 3);
	// void() ad_fred_bswing6 = [ $bswing6, ad_fred_bswing7 ] {ad_ai_faceforward(4);};
	QCPP_STATE(103.0f, G->ad_fred_bswing7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(566544, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:290
void ad_fred_bswing7 ()
{
	QCPP_ENTERF(15462, 3);
	// void() ad_fred_bswing7 = [ $bswing7, ad_fred_bswing8 ] {ad_ai_faceforward(4);};
	QCPP_STATE(104.0f, G->ad_fred_bswing8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(566548, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:291
void ad_fred_bswing8 ()
{
	QCPP_ENTERF(15463, 3);
	// void() ad_fred_bswing8 = [ $bswing8, ad_fred_bswing9 ] {ad_ai_faceforward(8);};
	QCPP_STATE(105.0f, G->ad_fred_bswing9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(566552, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:292
void ad_fred_bswing9 ()
{
	QCPP_ENTERF(15464, 3);
	// void() ad_fred_bswing9 = [ $bswing9, ad_fred_bswing10 ] {ad_ai_faceforward(8);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(106.0f, G->ad_fred_bswing10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(566556, 1, qct::ad_ai_faceforward);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(566558, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:293
void ad_fred_bswing10 ()
{
	QCPP_ENTERF(15465, 3);
	// void() ad_fred_bswing10 = [ $bswing10, ad_fred_bswing11 ] {ad_ai_faceforward(8);};
	QCPP_STATE(107.0f, G->ad_fred_bswing11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(566562, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:294
void ad_fred_bswing11 ()
{
	QCPP_ENTERF(15466, 3);
	// void() ad_fred_bswing11 = [ $bswing11, ad_fred_bswing12 ] {ad_ai_faceforward(8);};
	QCPP_STATE(108.0f, G->ad_fred_bswing12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(566566, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:295
void ad_fred_bswing12 ()
{
	QCPP_ENTERF(15467, 3);
	// void() ad_fred_bswing12 = [ $bswing12, ad_fred_bswing13 ] {ad_ai_faceforward(12);};
	QCPP_STATE(109.0f, G->ad_fred_bswing13);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(566570, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:296
void ad_fred_bswing13 ()
{
	QCPP_ENTERF(15468, 3);
	// void() ad_fred_bswing13 = [ $bswing13, ad_fred_bswing14 ] {ad_ai_faceforward(10);};
	QCPP_STATE(110.0f, G->ad_fred_bswing14);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(566574, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:297
void ad_fred_bswing14 ()
{
	QCPP_ENTERF(15469, 3);
	// void() ad_fred_bswing14 = [ $bswing14, ad_fred_run ] {ad_ai_faceforward(10);};
	QCPP_STATE(111.0f, G->ad_fred_run);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(566578, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:301
void ad_fred_fswing1 ()
{
	QCPP_ENTERF(15470, 3);
	// void() ad_fred_fswing1 = [ $fswing1, ad_fred_fswing2 ] {ad_ai_faceforward(8);
	QCPP_STATE(77.0f, G->ad_fred_fswing2);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(566582, 1, qct::ad_ai_faceforward);
	// sound (self, ad_CHAN_WEAPON, "freddie/sawstart.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(69134, "freddie/sawstart.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(566588, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:303
void ad_fred_fswing2 ()
{
	QCPP_ENTERF(15471, 3);
	// void() ad_fred_fswing2 = [ $fswing2, ad_fred_fswing3 ] {ad_ai_faceforward(16); ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(78.0f, G->ad_fred_fswing3);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(566592, 1, qct::ad_ai_faceforward);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(566594, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:304
void ad_fred_fswing3 ()
{
	QCPP_ENTERF(15472, 3);
	// void() ad_fred_fswing3 = [ $fswing3, ad_fred_fswing4 ] {ad_ai_faceforward(10);
	QCPP_STATE(79.0f, G->ad_fred_fswing4);
	qc::ad_ai_faceforward(10.0f);
	// self.nextthink = time + 0.09;};
	QSETF(G->self, fld::nextthink, 566600, G->time + 0.0900000036f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:306
void ad_fred_fswing4 ()
{
	QCPP_ENTERF(15473, 3);
	// void() ad_fred_fswing4 = [ $fswing4, ad_fred_fswing5 ] {ad_ai_faceforward(4);
	QCPP_STATE(80.0f, G->ad_fred_fswing5);
	qc::ad_ai_faceforward(4.0f);
	// self.nextthink = time + 0.08; ad_monster_footstep(ad_FALSE);};
	QSETF(G->self, fld::nextthink, 566607, G->time + 0.0799999982f);
	qc::ad_monster_footstep(G->cVR_OffHand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:308
void ad_fred_fswing5 ()
{
	QCPP_ENTERF(15474, 3);
	// void() ad_fred_fswing5 = [ $fswing5, ad_fred_fswing6 ] {ad_ai_faceforward(2);
	QCPP_STATE(81.0f, G->ad_fred_fswing6);
	qc::ad_ai_faceforward(2.0f);
	// self.nextthink = time + 0.07;};
	QSETF(G->self, fld::nextthink, 566616, G->time + 0.0700000003f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:310
void ad_fred_fswing6 ()
{
	QCPP_ENTERF(15475, 3);
	// void() ad_fred_fswing6 = [ $fswing6, ad_fred_fswing7 ] {ad_ai_faceforward(1);
	QCPP_STATE(82.0f, G->ad_fred_fswing7);
	qc::ad_ai_faceforward(1.0f);
	// self.nextthink = time + 0.07;};
	QSETF(G->self, fld::nextthink, 566623, G->time + 0.0700000003f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:312
void ad_fred_fswing7 ()
{
	QCPP_ENTERF(15476, 3);
	// void() ad_fred_fswing7 = [ $fswing7, ad_fred_fswing8 ] {ad_ai_faceforward(1);
	QCPP_STATE(83.0f, G->ad_fred_fswing8);
	qc::ad_ai_faceforward(1.0f);
	// self.nextthink = time + 0.06;};
	QSETF(G->self, fld::nextthink, 566630, G->time + 0.0599999987f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:314
void ad_fred_fswing8 ()
{
	QCPP_ENTERF(15477, 3);
	// void() ad_fred_fswing8 = [ $fswing8, ad_fred_fswing9 ] {ad_ai_faceforward(2);ad_fred_blade(-200);
	QCPP_STATE(84.0f, G->ad_fred_fswing9);
	qc::ad_ai_faceforward(2.0f);
	qc::ad_fred_blade(-200.0f);
	// self.nextthink = time + 0.05;};
	QSETF(G->self, fld::nextthink, 566639, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:316
void ad_fred_fswing9 ()
{
	QCPP_ENTERF(15478, 3);
	// void() ad_fred_fswing9 = [ $fswing9, ad_fred_fswing10 ] {ad_ai_faceforward(2);};
	QCPP_STATE(85.0f, G->ad_fred_fswing10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(566644, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:317
void ad_fred_fswing10 ()
{
	QCPP_ENTERF(15479, 3);
	// void() ad_fred_fswing10 = [ $fswing10, ad_fred_fswing11 ] {ad_ai_faceforward(2);};
	QCPP_STATE(86.0f, G->ad_fred_fswing11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(566648, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:318
void ad_fred_fswing11 ()
{
	QCPP_ENTERF(15480, 3);
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_fred_fswing11 = [ $fswing11, ad_fred_fswinge1 ] {
	QCPP_STATE(87.0f, G->ad_fred_fswinge1);
	// if (self.enemy && self.enemy.health > 1 && self.health > 0) {
	t0 = E(G->self)->enemy;
	if (t0)
	{
		t1 = QI(E(E(G->self)->enemy)->health > 1.0f);
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(E(G->self)->health > 0.0f);
	}
	if (QF(t0) && QF(t1))
	{
		// if (ad_ai_checkmelee(self.ad_meleerange, ad_MONAI_MELEEZTALL)) self.think = ad_fred_bswing1;
		t0 = QI(qc::ad_ai_checkmelee(E(G->self)->ad_meleerange, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f);
		if (t0)
		{
			QSETI(G->self, fld::think, 566667, G->ad_fred_bswing1);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:328
void ad_fred_fswinge1 ()
{
	QCPP_ENTERF(15481, 3);
	// void() ad_fred_fswinge1 = [ $fswinge1, ad_fred_fswinge2 ] {ad_ai_faceforward(2);};
	QCPP_STATE(88.0f, G->ad_fred_fswinge2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(566672, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:329
void ad_fred_fswinge2 ()
{
	QCPP_ENTERF(15482, 3);
	// void() ad_fred_fswinge2 = [ $fswinge2, ad_fred_fswinge3 ] {ad_ai_faceforward(2);};
	QCPP_STATE(89.0f, G->ad_fred_fswinge3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(566676, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:330
void ad_fred_fswinge3 ()
{
	QCPP_ENTERF(15483, 3);
	// void() ad_fred_fswinge3 = [ $fswinge3, ad_fred_fswinge4 ] {ad_ai_faceforward(3);};
	QCPP_STATE(90.0f, G->ad_fred_fswinge4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(566680, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:331
void ad_fred_fswinge4 ()
{
	QCPP_ENTERF(15484, 3);
	// void() ad_fred_fswinge4 = [ $fswinge4, ad_fred_fswinge5 ] {ad_ai_faceforward(4);};
	QCPP_STATE(91.0f, G->ad_fred_fswinge5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(566684, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:332
void ad_fred_fswinge5 ()
{
	QCPP_ENTERF(15485, 3);
	// void() ad_fred_fswinge5 = [ $fswinge5, ad_fred_fswinge6 ] {ad_ai_faceforward(8);};
	QCPP_STATE(92.0f, G->ad_fred_fswinge6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(566688, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:333
void ad_fred_fswinge6 ()
{
	QCPP_ENTERF(15486, 3);
	// void() ad_fred_fswinge6 = [ $fswinge6, ad_fred_fswinge7 ] {ad_ai_faceforward(12);};
	QCPP_STATE(93.0f, G->ad_fred_fswinge7);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(566692, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:334
void ad_fred_fswinge7 ()
{
	QCPP_ENTERF(15487, 3);
	// void() ad_fred_fswinge7 = [ $fswinge7, ad_fred_fswinge8 ] {ad_ai_faceforward(16);};
	QCPP_STATE(94.0f, G->ad_fred_fswinge8);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(566696, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:335
void ad_fred_fswinge8 ()
{
	QCPP_ENTERF(15488, 3);
	// void() ad_fred_fswinge8 = [ $fswinge8, ad_fred_fswinge9 ] {ad_ai_faceforward(12);};
	QCPP_STATE(95.0f, G->ad_fred_fswinge9);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(566700, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:336
void ad_fred_fswinge9 ()
{
	QCPP_ENTERF(15489, 3);
	// void() ad_fred_fswinge9 = [ $fswinge9, ad_fred_fswinge10 ] {ad_ai_faceforward(16);};
	QCPP_STATE(96.0f, G->ad_fred_fswinge10);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(566704, 1, qct::ad_ai_faceforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:337
void ad_fred_fswinge10 ()
{
	QCPP_ENTERF(15490, 3);
	// void() ad_fred_fswinge10 = [ $fswinge10, ad_fred_run ] {
	QCPP_STATE(97.0f, G->ad_fred_run);
	// ad_ai_faceforward(16);ad_monster_footstep(ad_FALSE);};
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(566708, 1, qct::ad_ai_faceforward);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(566710, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:341
void ad_fred_pain1 ()
{
	QCPP_ENTERF(15491, 2);
	// void() ad_fred_pain1 = [ $pain1, ad_fred_pain2 ] {};
	QCPP_STATE(60.0f, G->ad_fred_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:342
void ad_fred_pain2 ()
{
	QCPP_ENTERF(15492, 3);
	// void() ad_fred_pain2 = [ $pain2, ad_fred_pain3 ] {ad_ai_pain(10);};
	QCPP_STATE(61.0f, G->ad_fred_pain3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(566716, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:343
void ad_fred_pain3 ()
{
	QCPP_ENTERF(15493, 3);
	// void() ad_fred_pain3 = [ $pain3, ad_fred_pain4 ] {ad_ai_pain(9);};
	QCPP_STATE(62.0f, G->ad_fred_pain4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(566720, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:344
void ad_fred_pain4 ()
{
	QCPP_ENTERF(15494, 3);
	// void() ad_fred_pain4 = [ $pain4, ad_fred_pain5 ] {ad_ai_pain(4);};
	QCPP_STATE(63.0f, G->ad_fred_pain5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(566724, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:345
void ad_fred_pain5 ()
{
	QCPP_ENTERF(15495, 2);
	// void() ad_fred_pain5 = [ $pain5, ad_fred_pain6 ] {};
	QCPP_STATE(64.0f, G->ad_fred_pain6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:346
void ad_fred_pain6 ()
{
	QCPP_ENTERF(15496, 2);
	// void() ad_fred_pain6 = [ $pain6, ad_fred_pain7 ] {};
	QCPP_STATE(65.0f, G->ad_fred_pain7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:347
void ad_fred_pain7 ()
{
	QCPP_ENTERF(15497, 2);
	// void() ad_fred_pain7 = [ $pain7, ad_fred_pain8 ] {};
	QCPP_STATE(66.0f, G->ad_fred_pain8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:348
void ad_fred_pain8 ()
{
	QCPP_ENTERF(15498, 2);
	// void() ad_fred_pain8 = [ $pain8, ad_fred_pain9 ] {};
	QCPP_STATE(67.0f, G->ad_fred_pain9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:349
void ad_fred_pain9 ()
{
	QCPP_ENTERF(15499, 2);
	// void() ad_fred_pain9 = [ $pain9, ad_fred_pain10 ] {};
	QCPP_STATE(68.0f, G->ad_fred_pain10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:350
void ad_fred_pain10 ()
{
	QCPP_ENTERF(15500, 2);
	// void() ad_fred_pain10 = [ $pain10, ad_fred_pain11 ] {};
	QCPP_STATE(69.0f, G->ad_fred_pain11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:351
void ad_fred_pain11 ()
{
	QCPP_ENTERF(15501, 2);
	// void() ad_fred_pain11 = [ $pain11, ad_fred_pain12 ] {};
	QCPP_STATE(70.0f, G->ad_fred_pain12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:352
void ad_fred_pain12 ()
{
	QCPP_ENTERF(15502, 2);
	// void() ad_fred_pain12 = [ $pain12, ad_fred_run ] {};
	QCPP_STATE(71.0f, G->ad_fred_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:355
void ad_fred_painb1 ()
{
	QCPP_ENTERF(15503, 2);
	// void() ad_fred_painb1 = [ $painb1, ad_fred_painb2 ] {};
	QCPP_STATE(72.0f, G->ad_fred_painb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:356
void ad_fred_painb2 ()
{
	QCPP_ENTERF(15504, 2);
	// void() ad_fred_painb2 = [ $painb2, ad_fred_painb3 ] {};
	QCPP_STATE(73.0f, G->ad_fred_painb3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:357
void ad_fred_painb3 ()
{
	QCPP_ENTERF(15505, 2);
	// void() ad_fred_painb3 = [ $painb3, ad_fred_painb4 ] {};
	QCPP_STATE(74.0f, G->ad_fred_painb4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:358
void ad_fred_painb4 ()
{
	QCPP_ENTERF(15506, 2);
	// void() ad_fred_painb4 = [ $painb4, ad_fred_painb5 ] {};
	QCPP_STATE(75.0f, G->ad_fred_painb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:359
void ad_fred_painb5 ()
{
	QCPP_ENTERF(15507, 2);
	// void() ad_fred_painb5 = [ $painb5, ad_fred_run ] {};
	QCPP_STATE(76.0f, G->ad_fred_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:363
void ad_fred_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(15508, 3);
	float t0, t1;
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
			// if (self.ad_pain_check == 1) {
		}
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			// self.ad_pain_finished = time + 2 + random()*2;
			t0 = G->time + 2.0f;
			t1 = qbi::random() * 2.0f;
			t0 = t0 + t1;
			QSETF(G->self, fld::ad_pain_finished, 566781, t0);
			// ad_fred_painb1();
			qc::ad_fred_painb1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 3 + random()*2;
			t0 = G->time + 3.0f;
			t1 = qbi::random() * 2.0f;
			t0 = t0 + t1;
			QSETF(G->self, fld::ad_pain_finished, 566792, t0);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 566794, 0.0f);
			// ad_fred_pain1();
			qc::ad_fred_pain1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:387
void ad_fred_death1 ()
{
	QCPP_ENTERF(15509, 2);
	// void() ad_fred_death1 = [ $death1, ad_fred_death2 ] {};
	QCPP_STATE(112.0f, G->ad_fred_death2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:388
void ad_fred_death2 ()
{
	QCPP_ENTERF(15510, 2);
	// void() ad_fred_death2 = [ $death2, ad_fred_death3 ] {ad_monster_check_gib();};
	QCPP_STATE(113.0f, G->ad_fred_death3);
	QCPP_CALL(566801, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:389
void ad_fred_death3 ()
{
	QCPP_ENTERF(15511, 2);
	// void() ad_fred_death3 = [ $death3, ad_fred_death4 ] {ad_monster_check_gib();
	QCPP_STATE(114.0f, G->ad_fred_death4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 566805, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:391
void ad_fred_death4 ()
{
	QCPP_ENTERF(15512, 2);
	// void() ad_fred_death4 = [ $death4, ad_fred_death5 ] {};
	QCPP_STATE(115.0f, G->ad_fred_death5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:392
void ad_fred_death5 ()
{
	QCPP_ENTERF(15513, 2);
	// void() ad_fred_death5 = [ $death5, ad_fred_death6 ] {};
	QCPP_STATE(116.0f, G->ad_fred_death6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:393
void ad_fred_death6 ()
{
	QCPP_ENTERF(15514, 2);
	// void() ad_fred_death6 = [ $death6, ad_fred_death7 ] {};
	QCPP_STATE(117.0f, G->ad_fred_death7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:394
void ad_fred_death7 ()
{
	QCPP_ENTERF(15515, 2);
	// void() ad_fred_death7 = [ $death7, ad_fred_death8 ] {};
	QCPP_STATE(118.0f, G->ad_fred_death8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:395
void ad_fred_death8 ()
{
	QCPP_ENTERF(15516, 2);
	// void() ad_fred_death8 = [ $death8, ad_fred_death9 ] {};
	QCPP_STATE(119.0f, G->ad_fred_death9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:396
void ad_fred_death9 ()
{
	QCPP_ENTERF(15517, 2);
	// void() ad_fred_death9 = [ $death9, ad_fred_death10 ] {};
	QCPP_STATE(120.0f, G->ad_fred_death10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:397
void ad_fred_death10 ()
{
	QCPP_ENTERF(15518, 2);
	// void() ad_fred_death10 = [ $death10, ad_fred_death11 ] {};
	QCPP_STATE(121.0f, G->ad_fred_death11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:398
void ad_fred_death11 ()
{
	QCPP_ENTERF(15519, 2);
	// void() ad_fred_death11 = [ $death11, ad_fred_death12 ] {};
	QCPP_STATE(122.0f, G->ad_fred_death12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:399
void ad_fred_death12 ()
{
	QCPP_ENTERF(15520, 2);
	// void() ad_fred_death12 = [ $death12, ad_fred_death13 ] {};
	QCPP_STATE(123.0f, G->ad_fred_death13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:400
void ad_fred_death13 ()
{
	QCPP_ENTERF(15521, 2);
	// void() ad_fred_death13 = [ $death13, ad_fred_death14 ] {};
	QCPP_STATE(124.0f, G->ad_fred_death14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:401
void ad_fred_death14 ()
{
	QCPP_ENTERF(15522, 2);
	// void() ad_fred_death14 = [ $death14, ad_fred_death15 ] {};
	QCPP_STATE(125.0f, G->ad_fred_death15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:402
void ad_fred_death15 ()
{
	QCPP_ENTERF(15523, 2);
	// void() ad_fred_death15 = [ $death15, ad_fred_death16 ] {};
	QCPP_STATE(126.0f, G->ad_fred_death16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:403
void ad_fred_death16 ()
{
	QCPP_ENTERF(15524, 2);
	// void() ad_fred_death16 = [ $death16, ad_fred_death17 ] {};
	QCPP_STATE(127.0f, G->ad_fred_death17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:404
void ad_fred_death17 ()
{
	QCPP_ENTERF(15525, 2);
	// void() ad_fred_death17 = [ $death17, ad_fred_death18 ] {};
	QCPP_STATE(128.0f, G->ad_fred_death18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:405
void ad_fred_death18 ()
{
	QCPP_ENTERF(15526, 2);
	// void() ad_fred_death18 = [ $death18, ad_fred_death19 ] {};
	QCPP_STATE(129.0f, G->ad_fred_death19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:406
void ad_fred_death19 ()
{
	QCPP_ENTERF(15527, 2);
	// void() ad_fred_death19 = [ $death19, ad_fred_death20 ] {};
	QCPP_STATE(130.0f, G->ad_fred_death20);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:407
void ad_fred_death20 ()
{
	QCPP_ENTERF(15528, 2);
	// void() ad_fred_death20 = [ $death20, ad_fred_death21 ] {};
	QCPP_STATE(131.0f, G->ad_fred_death21);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:408
void ad_fred_death21 ()
{
	QCPP_ENTERF(15529, 2);
	// void() ad_fred_death21 = [ $death21, ad_fred_death22 ] {};
	QCPP_STATE(132.0f, G->ad_fred_death22);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:409
void ad_fred_death22 ()
{
	QCPP_ENTERF(15530, 2);
	// void() ad_fred_death22 = [ $death22, ad_fred_death23 ] {};
	QCPP_STATE(133.0f, G->ad_fred_death23);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:410
void ad_fred_death23 ()
{
	QCPP_ENTERF(15531, 2);
	// void() ad_fred_death23 = [ $death23, ad_fred_death24 ] {};
	QCPP_STATE(134.0f, G->ad_fred_death24);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:411
void ad_fred_death24 ()
{
	QCPP_ENTERF(15532, 2);
	// void() ad_fred_death24 = [ $death24, ad_fred_death25 ] {};
	QCPP_STATE(135.0f, G->ad_fred_death25);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:412
void ad_fred_death25 ()
{
	QCPP_ENTERF(15533, 2);
	// void() ad_fred_death25 = [ $death25, ad_fred_death26 ] {};
	QCPP_STATE(136.0f, G->ad_fred_death26);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:413
void ad_fred_death26 ()
{
	QCPP_ENTERF(15534, 2);
	// void() ad_fred_death26 = [ $death26, ad_fred_death27 ] {};
	QCPP_STATE(137.0f, G->ad_fred_death27);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:414
void ad_fred_death27 ()
{
	QCPP_ENTERF(15535, 2);
	// void() ad_fred_death27 = [ $death27, ad_fred_death28 ] {};
	QCPP_STATE(138.0f, G->ad_fred_death28);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:415
void ad_fred_death28 ()
{
	QCPP_ENTERF(15536, 2);
	// void() ad_fred_death28 = [ $death28, ad_fred_death29 ] {};
	QCPP_STATE(139.0f, G->ad_fred_death29);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:416
void ad_fred_death29 ()
{
	QCPP_ENTERF(15537, 2);
	// void() ad_fred_death29 = [ $death29, ad_fred_death30 ] {};
	QCPP_STATE(140.0f, G->ad_fred_death30);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:417
void ad_fred_death30 ()
{
	QCPP_ENTERF(15538, 2);
	// void() ad_fred_death30 = [ $death30, ad_fred_death31 ] {};
	QCPP_STATE(141.0f, G->ad_fred_death31);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:418
void ad_fred_death31 ()
{
	QCPP_ENTERF(15539, 2);
	// void() ad_fred_death31 = [ $death31, ad_fred_death32 ] {};
	QCPP_STATE(142.0f, G->ad_fred_death32);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:419
void ad_fred_death32 ()
{
	QCPP_ENTERF(15540, 2);
	// void() ad_fred_death32 = [ $death32, ad_fred_death33 ] {};
	QCPP_STATE(143.0f, G->ad_fred_death33);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:420
void ad_fred_death33 ()
{
	QCPP_ENTERF(15541, 2);
	// void() ad_fred_death33 = [ $death33, ad_fred_death34 ] {};
	QCPP_STATE(144.0f, G->ad_fred_death34);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:421
void ad_fred_death34 ()
{
	QCPP_ENTERF(15542, 2);
	// void() ad_fred_death34 = [ $death34, ad_fred_death35 ] {ad_monster_death_postcheck();};
	QCPP_STATE(145.0f, G->ad_fred_death35);
	QCPP_CALL(566869, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:422
void ad_fred_death35 ()
{
	QCPP_ENTERF(15543, 2);
	// void() ad_fred_death35 = [ $death35, ad_fred_death35 ] {ad_monster_deadbody_check();};
	QCPP_STATE(146.0f, G->ad_fred_death35);
	QCPP_CALL(566872, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:426
void ad_fred_explode ()
{
	QCPP_ENTERF(15544, 2);
	int t0;
	// ad_entity_hide (self);
	qc::ad_entity_hide(G->self);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	QSETF(G->self, fld::max_health, 566876, G->CONTENT_WATER_);
	// self.health = -100;
	QSETF(G->self, fld::health, 566878, -100.0f);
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
	// ad_ThrowGib(4, 2 + rint(random()*4));
	t0 = QI(2.0f + qbi::rint(qbi::random() * 4.0f));
	qc::ad_ThrowGib(4.0f, QF(t0));
	// ad_ThrowGib(5, 2 + rint(random()*4));
	t0 = QI(2.0f + qbi::rint(qbi::random() * 4.0f));
	qc::ad_ThrowGib(5.0f, QF(t0));
	// ad_ThrowGib(25, 1);
	qc::ad_ThrowGib(25.0f, 1.0f);
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	QSETF(G->self, fld::ad_gibtype, 566932, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(11, 1 + rint(random()*2));
	t0 = QI(1.0f + qbi::rint(qbi::random() * 2.0f));
	qc::ad_ThrowGib(11.0f, QF(t0));
	// ad_ThrowGib(12, 2 + rint(random()*2));
	t0 = QI(2.0f + qbi::rint(qbi::random() * 2.0f));
	qc::ad_ThrowGib(12.0f, QF(t0));
	// ad_ThrowGib(13, 2 + rint(random()*2));
	t0 = QI(2.0f + qbi::rint(qbi::random() * 2.0f));
	qc::ad_ThrowGib(13.0f, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:459
void ad_fred_die ()
{
	QCPP_ENTERF(15545, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// ad_fred_death1 ();
		qc::ad_fred_death1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:474
void ad_monster_freddie ()
{
	QCPP_ENTERF(15546, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_freddie.mdl";   // was edie.mdl
	QSETI(G->self, fld::mdl, 566971, QSTR(69135, "progs/mon_freddie.mdl"));
	// self.ad_headmdl = "progs/h_ogre.mdl";   // ID ogre
	QSETI(G->self, fld::ad_headmdl, 566973, QSTR(53709, "progs/h_ogre.mdl"));
	// self.ad_gib1mdl = "progs/gib_freddiejunk.mdl"; // wreckage.mdl
	QSETI(G->self, fld::ad_gib1mdl, 566975, QSTR(69136, "progs/gib_freddiejunk.mdl"));
	// self.ad_gib2mdl = "progs/gib_metal1.mdl";  // Breakable metal
	QSETI(G->self, fld::ad_gib2mdl, 566977, QSTR(69037, "progs/gib_metal1.mdl"));
	// self.ad_gib3mdl = "progs/gib_metal3.mdl";  // Breakable metal
	QSETI(G->self, fld::ad_gib3mdl, 566979, QSTR(69038, "progs/gib_metal3.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);  // ID Ogre head
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);  // Multiple chunks of junk
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// self.ad_gib1frame = 3;     // 4 frames choose from
	QSETF(G->self, fld::ad_gib1frame, 566987, 3.0f);
	// precache_model (self.ad_gib2mdl);  // Generic metal1_2
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);  // Generic metal1_2
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// self.ad_idle_sound = "freddie/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 566993, QSTR(69137, "freddie/idle1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound("freddie/sawstart.wav");
	QBUILTIN(qb::precache_sound, QSTR(69134, "freddie/sawstart.wav"));
	// precache_sound("freddie/mangle.wav");
	QBUILTIN(qb::precache_sound, QSTR(69133, "freddie/mangle.wav"));
	// precache_model (ad_MODEL_PROJ_NGRED);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NGRED);
	// precache_sound("freddie/stfire.wav");
	QBUILTIN(qb::precache_sound, QSTR(69048, "freddie/stfire.wav"));
	// if (self.spawnflags & ad_MON_FREDDIE_LASER) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_model (ad_MODEL_PROJ_LASER);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASER);
		// precache_sound (ad_SOUND_LASER_FIRE);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_FIRE);
		// precache_sound (ad_SOUND_LASER_HIT);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_HIT);
	}
	// self.ad_death_sound = "freddie/death.wav";
	QSETI(G->self, fld::ad_death_sound, 567015, QSTR(69138, "freddie/death.wav"));
	// self.ad_death_sound2 = "freddie/explode_major.wav";
	QSETI(G->self, fld::ad_death_sound2, 567017, QSTR(69139, "freddie/explode_major.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound (self.ad_death_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound2));
	// self.ad_pain_sound = "freddie/pain.wav";
	QSETI(G->self, fld::ad_pain_sound, 567023, QSTR(69140, "freddie/pain.wav"));
	// self.ad_pain_sound2 = "freddie/painshrt.wav";
	QSETI(G->self, fld::ad_pain_sound2, 567025, QSTR(69141, "freddie/painshrt.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// self.ad_sight_sound = "freddie/sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 567031, QSTR(69142, "freddie/sight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 567035, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 567037, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_GIANT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 567042, G->FL_CLIENT_);
	}
	// if (self.health < 1) self.health = 500;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 567047, 500.0f);
	}
	// self.ad_gibhealth = -80;    // Hard to gib
	QSETF(G->self, fld::ad_gibhealth, 567049, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 567051, 0.0f);
	// self.ad_pain_flinch = 200;    // takes alot to pain
	QSETF(G->self, fld::ad_pain_flinch, 567053, 200.0f);
	// self.ad_pain_longanim = ad_FALSE;   // cannot be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 567055, 0.0f);
	// if (!self.ad_infightextra) self.ad_infightextra = 2; // 2x infighting dmg
	if (!QI(E(G->self)->ad_infightextra))
	{
		QSETF(G->self, fld::ad_infightextra, 567059, 2.0f);
	}
	// self.ad_meleerange = ad_MONAI_MELEEFREDDIE; // Blade range
	QSETF(G->self, fld::ad_meleerange, 567061, G->VR_SHOVE_MINSPEED_);
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_FREDDIE;
	if (E(G->self)->ad_death_dmg < 1.0f)
	{
		QSETF(G->self, fld::ad_death_dmg, 567066, G->IID_ANTIGRAV_);
	}
	// self.ad_pain_timeout = 2;    // High pain threshold
	QSETF(G->self, fld::ad_pain_timeout, 567068, 2.0f);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 567070, G->TRUE_);
	// self.ad_attack_offset = '0 0 0';  // Run + Gun vector
	QSETV3(G->self, fld::ad_attack_offset, 567072, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	QSETF(G->self, fld::ad_poisonous, 567074, 0.0f);
	// self.ad_deathstring = " was exterminated by Freddie\n";
	QSETI(G->self, fld::ad_deathstring, 567076, QSTR(69143, " was exterminated by Freddie\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 567078, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 567080, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 567082, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 567084, 0.0f);
	// self.ad_stepc1 = "freddie/step.wav";
	QSETI(G->self, fld::ad_stepc1, 567086, QSTR(69144, "freddie/step.wav"));
	// self.ad_stepc2 = "freddie/step2.wav";
	QSETI(G->self, fld::ad_stepc2, 567088, QSTR(69145, "freddie/step2.wav"));
	// self.ad_stepc3 = "freddie/step.wav";
	QSETI(G->self, fld::ad_stepc3, 567090, QSTR(69144, "freddie/step.wav"));
	// self.ad_stepc4 = "freddie/step2.wav";
	QSETI(G->self, fld::ad_stepc4, 567092, QSTR(69145, "freddie/step2.wav"));
	// self.ad_stepc5 = "freddie/step3.wav";
	QSETI(G->self, fld::ad_stepc5, 567094, QSTR(69146, "freddie/step3.wav"));
	// precache_sound (self.ad_stepc1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_stepc1));
	// precache_sound (self.ad_stepc2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_stepc2));
	// precache_sound (self.ad_stepc5);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_stepc5));
	// self.ad_steptype = ad_FS_TYPECUSTOM;
	QSETF(G->self, fld::ad_steptype, 567102, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.ad_th_checkattack = ad_FreddieCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 567104, G->ad_FreddieCheckAttack);
	// self.ad_th_stand = ad_fred_stand1;
	QSETI(G->self, fld::ad_th_stand, 567106, G->ad_fred_stand1);
	// self.ad_th_walk = ad_fred_walk1;
	QSETI(G->self, fld::ad_th_walk, 567108, G->ad_fred_walk1);
	// self.ad_th_run = ad_fred_run;
	QSETI(G->self, fld::ad_th_run, 567110, G->ad_fred_run);
	// self.ad_th_melee = ad_fred_fswing1;  // Blade arm
	QSETI(G->self, fld::ad_th_melee, 567112, G->ad_fred_fswing1);
	// self.ad_th_missile = ad_fred_sfire1;  // Spike/Laser bolts
	QSETI(G->self, fld::ad_th_missile, 567114, G->ad_fred_sfire1);
	// self.ad_th_charge = ad_fred_sfire24;  // End of barrel weapon
	QSETI(G->self, fld::ad_th_charge, 567116, G->ad_fred_sfire24);
	// self.ad_th_pain = ad_fred_pain;
	QSETI(G->self, fld::ad_th_pain, 567118, G->ad_fred_pain);
	// self.ad_th_die = ad_fred_die;
	QSETI(G->self, fld::ad_th_die, 567120, G->ad_fred_die);
	// self.ad_th_gibdie = ad_fred_explode;
	QSETI(G->self, fld::ad_th_gibdie, 567122, G->ad_fred_explode);
	// self.ad_classtype = ad_CT_MONFREDDIE;
	QSETF(G->self, fld::ad_classtype, 567124, G->ad_CT_MONFREDDIE);
	// self.ad_classgroup = ad_CG_OGRE;
	QSETF(G->self, fld::ad_classgroup, 567126, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 567128, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_freddie.qc:573
void ad_monster_edie ()
{
	QCPP_ENTERF(15547, 1);
	// void() ad_monster_edie = { ad_monster_freddie(); }
	QCPP_CALL(567132, 0, qct::ad_monster_freddie);
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_fred_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_stand1 ();
	QCPP_DONEG();
}
void ad_fred_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_stand2 ();
	QCPP_DONEG();
}
void ad_fred_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_stand3 ();
	QCPP_DONEG();
}
void ad_fred_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_stand4 ();
	QCPP_DONEG();
}
void ad_fred_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_stand5 ();
	QCPP_DONEG();
}
void ad_fred_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_stand6 ();
	QCPP_DONEG();
}
void ad_fred_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_stand7 ();
	QCPP_DONEG();
}
void ad_fred_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_stand8 ();
	QCPP_DONEG();
}
void ad_fred_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk1 ();
	QCPP_DONEG();
}
void ad_fred_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk2 ();
	QCPP_DONEG();
}
void ad_fred_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk3 ();
	QCPP_DONEG();
}
void ad_fred_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk4 ();
	QCPP_DONEG();
}
void ad_fred_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk5 ();
	QCPP_DONEG();
}
void ad_fred_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk6 ();
	QCPP_DONEG();
}
void ad_fred_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk7 ();
	QCPP_DONEG();
}
void ad_fred_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk8 ();
	QCPP_DONEG();
}
void ad_fred_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk9 ();
	QCPP_DONEG();
}
void ad_fred_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk10 ();
	QCPP_DONEG();
}
void ad_fred_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk11 ();
	QCPP_DONEG();
}
void ad_fred_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk12 ();
	QCPP_DONEG();
}
void ad_fred_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk13 ();
	QCPP_DONEG();
}
void ad_fred_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk14 ();
	QCPP_DONEG();
}
void ad_fred_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk15 ();
	QCPP_DONEG();
}
void ad_fred_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_walk16 ();
	QCPP_DONEG();
}
void ad_fred_fireweapon ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fireweapon (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_fred_sfire1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire1 ();
	QCPP_DONEG();
}
void ad_fred_sfire2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire2 ();
	QCPP_DONEG();
}
void ad_fred_sfire3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire3 ();
	QCPP_DONEG();
}
void ad_fred_sfire4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire4 ();
	QCPP_DONEG();
}
void ad_fred_sfire5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire5 ();
	QCPP_DONEG();
}
void ad_fred_sfire6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire6 ();
	QCPP_DONEG();
}
void ad_fred_sfire7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire7 ();
	QCPP_DONEG();
}
void ad_fred_sfire8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire8 ();
	QCPP_DONEG();
}
void ad_fred_standfire ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_standfire (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_fred_sfire9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire9 ();
	QCPP_DONEG();
}
void ad_fred_sfire10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire10 ();
	QCPP_DONEG();
}
void ad_fred_sfire11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire11 ();
	QCPP_DONEG();
}
void ad_fred_sfire12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire12 ();
	QCPP_DONEG();
}
void ad_fred_sfire13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire13 ();
	QCPP_DONEG();
}
void ad_fred_sfire14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire14 ();
	QCPP_DONEG();
}
void ad_fred_sfire15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire15 ();
	QCPP_DONEG();
}
void ad_fred_sfire16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire16 ();
	QCPP_DONEG();
}
void ad_fred_sfire17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire17 ();
	QCPP_DONEG();
}
void ad_fred_sfire18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire18 ();
	QCPP_DONEG();
}
void ad_fred_sfire19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire19 ();
	QCPP_DONEG();
}
void ad_fred_sfire20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire20 ();
	QCPP_DONEG();
}
void ad_fred_sfire21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire21 ();
	QCPP_DONEG();
}
void ad_fred_sfire22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire22 ();
	QCPP_DONEG();
}
void ad_fred_sfire23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire23 ();
	QCPP_DONEG();
}
void ad_fred_sfire24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire24 ();
	QCPP_DONEG();
}
void ad_fred_sfire25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire25 ();
	QCPP_DONEG();
}
void ad_fred_sfire26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire26 ();
	QCPP_DONEG();
}
void ad_fred_sfire27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_sfire27 ();
	QCPP_DONEG();
}
void ad_fred_runframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_runframe ();
	QCPP_DONEG();
}
void ad_fred_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_run ();
	QCPP_DONEG();
}
void ad_fred_blade ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_blade (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_fred_bswing1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing1 ();
	QCPP_DONEG();
}
void ad_fred_bswing2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing2 ();
	QCPP_DONEG();
}
void ad_fred_bswing3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing3 ();
	QCPP_DONEG();
}
void ad_fred_bswing4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing4 ();
	QCPP_DONEG();
}
void ad_fred_bswing5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing5 ();
	QCPP_DONEG();
}
void ad_fred_bswing6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing6 ();
	QCPP_DONEG();
}
void ad_fred_bswing7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing7 ();
	QCPP_DONEG();
}
void ad_fred_bswing8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing8 ();
	QCPP_DONEG();
}
void ad_fred_bswing9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing9 ();
	QCPP_DONEG();
}
void ad_fred_bswing10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing10 ();
	QCPP_DONEG();
}
void ad_fred_bswing11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing11 ();
	QCPP_DONEG();
}
void ad_fred_bswing12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing12 ();
	QCPP_DONEG();
}
void ad_fred_bswing13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing13 ();
	QCPP_DONEG();
}
void ad_fred_bswing14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_bswing14 ();
	QCPP_DONEG();
}
void ad_fred_fswing1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswing1 ();
	QCPP_DONEG();
}
void ad_fred_fswing2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswing2 ();
	QCPP_DONEG();
}
void ad_fred_fswing3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswing3 ();
	QCPP_DONEG();
}
void ad_fred_fswing4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswing4 ();
	QCPP_DONEG();
}
void ad_fred_fswing5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswing5 ();
	QCPP_DONEG();
}
void ad_fred_fswing6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswing6 ();
	QCPP_DONEG();
}
void ad_fred_fswing7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswing7 ();
	QCPP_DONEG();
}
void ad_fred_fswing8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswing8 ();
	QCPP_DONEG();
}
void ad_fred_fswing9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswing9 ();
	QCPP_DONEG();
}
void ad_fred_fswing10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswing10 ();
	QCPP_DONEG();
}
void ad_fred_fswing11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswing11 ();
	QCPP_DONEG();
}
void ad_fred_fswinge1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswinge1 ();
	QCPP_DONEG();
}
void ad_fred_fswinge2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswinge2 ();
	QCPP_DONEG();
}
void ad_fred_fswinge3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswinge3 ();
	QCPP_DONEG();
}
void ad_fred_fswinge4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswinge4 ();
	QCPP_DONEG();
}
void ad_fred_fswinge5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswinge5 ();
	QCPP_DONEG();
}
void ad_fred_fswinge6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswinge6 ();
	QCPP_DONEG();
}
void ad_fred_fswinge7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswinge7 ();
	QCPP_DONEG();
}
void ad_fred_fswinge8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswinge8 ();
	QCPP_DONEG();
}
void ad_fred_fswinge9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswinge9 ();
	QCPP_DONEG();
}
void ad_fred_fswinge10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_fswinge10 ();
	QCPP_DONEG();
}
void ad_fred_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain1 ();
	QCPP_DONEG();
}
void ad_fred_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain2 ();
	QCPP_DONEG();
}
void ad_fred_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain3 ();
	QCPP_DONEG();
}
void ad_fred_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain4 ();
	QCPP_DONEG();
}
void ad_fred_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain5 ();
	QCPP_DONEG();
}
void ad_fred_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain6 ();
	QCPP_DONEG();
}
void ad_fred_pain7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain7 ();
	QCPP_DONEG();
}
void ad_fred_pain8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain8 ();
	QCPP_DONEG();
}
void ad_fred_pain9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain9 ();
	QCPP_DONEG();
}
void ad_fred_pain10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain10 ();
	QCPP_DONEG();
}
void ad_fred_pain11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain11 ();
	QCPP_DONEG();
}
void ad_fred_pain12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain12 ();
	QCPP_DONEG();
}
void ad_fred_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_painb1 ();
	QCPP_DONEG();
}
void ad_fred_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_painb2 ();
	QCPP_DONEG();
}
void ad_fred_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_painb3 ();
	QCPP_DONEG();
}
void ad_fred_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_painb4 ();
	QCPP_DONEG();
}
void ad_fred_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_painb5 ();
	QCPP_DONEG();
}
void ad_fred_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_fred_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death1 ();
	QCPP_DONEG();
}
void ad_fred_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death2 ();
	QCPP_DONEG();
}
void ad_fred_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death3 ();
	QCPP_DONEG();
}
void ad_fred_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death4 ();
	QCPP_DONEG();
}
void ad_fred_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death5 ();
	QCPP_DONEG();
}
void ad_fred_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death6 ();
	QCPP_DONEG();
}
void ad_fred_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death7 ();
	QCPP_DONEG();
}
void ad_fred_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death8 ();
	QCPP_DONEG();
}
void ad_fred_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death9 ();
	QCPP_DONEG();
}
void ad_fred_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death10 ();
	QCPP_DONEG();
}
void ad_fred_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death11 ();
	QCPP_DONEG();
}
void ad_fred_death12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death12 ();
	QCPP_DONEG();
}
void ad_fred_death13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death13 ();
	QCPP_DONEG();
}
void ad_fred_death14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death14 ();
	QCPP_DONEG();
}
void ad_fred_death15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death15 ();
	QCPP_DONEG();
}
void ad_fred_death16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death16 ();
	QCPP_DONEG();
}
void ad_fred_death17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death17 ();
	QCPP_DONEG();
}
void ad_fred_death18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death18 ();
	QCPP_DONEG();
}
void ad_fred_death19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death19 ();
	QCPP_DONEG();
}
void ad_fred_death20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death20 ();
	QCPP_DONEG();
}
void ad_fred_death21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death21 ();
	QCPP_DONEG();
}
void ad_fred_death22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death22 ();
	QCPP_DONEG();
}
void ad_fred_death23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death23 ();
	QCPP_DONEG();
}
void ad_fred_death24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death24 ();
	QCPP_DONEG();
}
void ad_fred_death25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death25 ();
	QCPP_DONEG();
}
void ad_fred_death26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death26 ();
	QCPP_DONEG();
}
void ad_fred_death27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death27 ();
	QCPP_DONEG();
}
void ad_fred_death28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death28 ();
	QCPP_DONEG();
}
void ad_fred_death29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death29 ();
	QCPP_DONEG();
}
void ad_fred_death30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death30 ();
	QCPP_DONEG();
}
void ad_fred_death31 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death31 ();
	QCPP_DONEG();
}
void ad_fred_death32 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death32 ();
	QCPP_DONEG();
}
void ad_fred_death33 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death33 ();
	QCPP_DONEG();
}
void ad_fred_death34 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death34 ();
	QCPP_DONEG();
}
void ad_fred_death35 ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_death35 ();
	QCPP_DONEG();
}
void ad_fred_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_explode ();
	QCPP_DONEG();
}
void ad_fred_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_fred_die ();
	QCPP_DONEG();
}
void ad_monster_freddie ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_freddie ();
	QCPP_DONEG();
}
void ad_monster_edie ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_edie ();
	QCPP_DONEG();
}
} // namespace qct
